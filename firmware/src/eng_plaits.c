/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
 * Portions Copyright (C) 2026 Juan Ignacio Antonucci (Juan Jiant) */
/* PLAITS: Emilie Gillet's Plaits, all 24 models, as one engine (the package is firmware/plaits, JamesOS Plaits,
 * MIT sources under GPL-3.0). The Jiant parts around it do the rest: the track's ADSR, filter, LFOs, modulation
 * matrix, sequencer, effects.
 *
 * MODEL picks the Plaits engine (0..23, in Plaits 1.2's order: 16 GRAIN is Grain Cloud, 18 PART Particles,
 * 20 MODAL Modal). HARM / TIMB / MORPH are Plaits' three knobs; AUX crossfades the engine's main output into its
 * second one (the models that have one). TUNE (semitones) and FINE (cents) move the key; LEVEL trims the engine.
 * The track's FLT moves TIMB, SHP moves MORPH.
 *
 * Plaits keeps about 23 KB of state a voice: this engine is host-only for now (the browser emulator and the host
 * tests, FELUCCA_PLAITS 1), a pool of states beside the voices. On the FM-1 it is off (engines.c: reserved slot)
 * until the state is made compact, as JamesOS does (plaits_compact_state_init).
 *
 * State: s[0] the model the voice's Plaits state was built for (+ 1, 0 = none), s[1] the gate as last given to Plaits. */
#include "plaits/plaits_c_api.h"

extern int fm1_plaits_waves_init(uint32_t *crc32_out);

/* (J-PLAITS) the voices' Plaits states live in a pool of slots, lent to the voices that sound. On the host every voice has
 * a full state of its own. On the FM-1 (PLAITS_COMPACT) the RAM holds PLAITS_NSLOT compact slots (JamesOS's compact
 * state: the header and an 8 KB working space); PART and STRNG need 16 KB (two slots side by side). A note takes a free
 * slot, else the one whose newest note is the oldest: the voice that had it goes quiet (its envelope runs on, silent). */
#ifndef PLAITS_COMPACT
#ifdef FM1_DEVICE
#define PLAITS_COMPACT 1
#else
#define PLAITS_COMPACT 0
#endif
#endif
#if PLAITS_COMPACT
#ifdef FM1_DEVICE
#define PL_SLOT_BYTES 14080u                             /* 5548 B of header measured on 32 bits + 8 KB; checked at init */
#else
#define PL_SLOT_BYTES ((PLAITS_SPLIT_HEADER_BYTES + 8192u + 15u) & ~15u)
#endif
#ifndef PLAITS_NSLOT
#define PLAITS_NSLOT 4u
#endif
#else
#define PL_SLOT_BYTES PLAITS_STATE_BYTES
#ifndef PLAITS_NSLOT
#define PLAITS_NSLOT (NPART * NVOICE)
#endif
#endif
#ifdef FM1_DEVICE
static uint8_t plaits_pool[PLAITS_NSLOT][PL_SLOT_BYTES] __attribute__((aligned(16), section(".pool")));
#else
static uint8_t plaits_pool[PLAITS_NSLOT][PL_SLOT_BYTES] __attribute__((aligned(16)));
#endif
static const voice_t *plaits_owner[PLAITS_NSLOT];       /* the voice each slot is lent to (0: none) */
static uint32_t plaits_stamp[PLAITS_NSLOT], plaits_clock;   /* .. when it was last taken or played */
static uint8_t plaits_ready;

static const char *const N_PLAITS_MODEL[] = {
    "VCF", "PD", "FM6A", "FM6B", "FM6C", "TERR", "STRMC", "CHIP", "DUAL", "FOLD", "FM2", "FORM",
    "HARM", "WTBL", "CHRD", "SPCH", "GRAIN", "NOISE", "PART", "STRNG", "MODAL", "KICK", "SNARE", "HAT", 0};
enum { PL_GRAIN = 16, PL_PART = 18, PL_MODAL = 20, PL_CHIP = 7, PL_SNARE = 22 };
/* (J-PLAITS) TERR (5), HARM (12) and SPCH (15) are cut (their code and tables are not built: the FM-1 is short of flash): the knob skips
 * them (params.c enum_orig) and a stored one plays as its neighbour */
static int32_t pl_model_orig(int32_t m) { return m == 5 || m == 12 ? 13 : m == 15 ? 14 : m; }

/* a voice's slots: v->s[2] the first + 1 (0: none), v->s[3] how many. It still has them while every one is lent to it */
static int pl_owns(const voice_t *v)
{
    uint32_t a = (uint32_t)v->s[2], k = (uint32_t)v->s[3], i;
    if (!a || !k || a - 1u + k > PLAITS_NSLOT)
        return 0;
    for (i = 0; i < k; i++)
        if (plaits_owner[a - 1u + i] != v)
            return 0;
    return 1;
}
static uint32_t pl_span(uint32_t model)                  /* the slots model needs */
{
#if PLAITS_COMPACT
    uint32_t need = plaits_compact_state_bytes(model);
    return need <= PL_SLOT_BYTES ? 1u : need <= 2u * PL_SLOT_BYTES ? 2u : PLAITS_NSLOT + 1u;
#else
    (void)model;
    return 1u;
#endif
}
static void pl_play(const voice_t *v)                    /* the voice's slots: played now (the newest) */
{
    uint32_t i, a = (uint32_t)v->s[2] - 1u;
    plaits_clock++;
    for (i = 0; i < (uint32_t)v->s[3]; i++)
        plaits_stamp[a + i] = plaits_clock;
}
/* k slots for v (a free run, else the run whose newest note is the oldest); 0: none can hold it */
static int pl_take(const track_t *t, voice_t *v, uint32_t k)
{
    uint32_t a, i, best = PLAITS_NSLOT, best_new = 0;
    for (i = 0; i < PLAITS_NSLOT; i++)                   /* (what it had: given back) */
        if (plaits_owner[i] == v)
            plaits_owner[i] = 0;
    v->s[2] = 0;
#if PLAITS_COMPACT
    (void)t;
    if (k > PLAITS_NSLOT)
        return 0;
    for (a = 0; a + k <= PLAITS_NSLOT; a++) {
        uint32_t busy = 0, newest = 0;
        for (i = 0; i < k; i++) {
            const voice_t *o = plaits_owner[a + i];
            if (o && o->active) {
                uint32_t age = plaits_clock - plaits_stamp[a + i];   /* (how long ago it played) */
                if (!busy || age < newest)
                    newest = age;
                busy = 1;
            }
        }
        if (!busy) {
            best = a;
            break;
        }
        if (best == PLAITS_NSLOT || newest > best_new) {
            best = a;
            best_new = newest;
        }
    }
#else
    k = 1u;
    best = ((uint32_t)(t - trk) * NVOICE + (uint32_t)(v - t->v)) % PLAITS_NSLOT;
#endif
    for (i = 0; i < k; i++)
        plaits_owner[best + i] = v;
    v->s[2] = (int32_t)(best + 1u);
    v->s[3] = (int32_t)k;
    pl_play(v);
    return 1;
}
static int pl_init(voice_t *v, uint32_t model)           /* a fresh state for model in the voice's slots */
{
    void *st = plaits_pool[v->s[2] - 1];
    uint32_t seed = (uint32_t)(v->note + 1u) * 0x9E3779B9u;
#if PLAITS_COMPACT
    if (!plaits_compact_state_init(st, (uint32_t)v->s[3] * PL_SLOT_BYTES, model, seed))
        return 0;
#else
    plaits_state_init(st, seed);
#endif
    v->s[0] = (int32_t)(model + 1u);
    return 1;
}

static void plaits_init_once(void)
{
    uint32_t crc;
    if (!plaits_ready) {
        fm1_plaits_waves_init(&crc);
        plaits_ready = 1;
    }
}

static uint16_t pl_q15(int32_t x)                    /* 0 .. 127 << 8 -> 0 .. 32767 */
{
    x = clamp(x, 0, 127 << 8);
    return (uint16_t)((x * 258) >> 8);
}

static void plp_note_on(track_t *t, voice_t *v)
{
    const int16_t *p = t->p;
    uint32_t model = (uint32_t)pl_model_orig(clamp(p[P_E0], 0, PLAITS_MODEL_COUNT - 1)), k = pl_span(model);
    void *st;
    plaits_init_once();
    if (!pl_owns(v) || (uint32_t)v->s[3] < k) {        /* (slots taken, or too few for this model: others, afresh) */
        v->s[0] = 0;
        if (!pl_take(t, v, k))
            return;
    } else {
        pl_play(v);
    }
    if (v->s[0] != (int32_t)(model + 1u) && !pl_init(v, model)) {   /* a new voice, or the MODEL changed: a fresh state */
        plaits_owner[v->s[2] - 1] = 0;                 /* (cannot: silent) */
        return;
    }
    st = plaits_pool[v->s[2] - 1];
    plaits_note_on(st, model, (v->pitch16 << 3) + p[P_E5] * 128 + (p[P_E6] * 128) / 100, pl_q15(p[P_E2] << 8),
                   pl_q15(p[P_E3] << 8), pl_q15(p[P_E1] << 8), v->vel);
    v->s[1] = 1;
}

static void plp_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m)
{
    const int16_t *p = t->p;
    uint32_t model = (uint32_t)pl_model_orig(clamp(p[P_E0], 0, PLAITS_MODEL_COUNT - 1)), i, done = 0;
    void *st;
    int16_t buf[64];
    int32_t pitch_q7 = (m->pitch16 << 3) + p[P_E5] * 128 + (p[P_E6] * 128) / 100 + (m->fine >> 5);
    uint16_t harm = pl_q15(p[P_E1] << 8), timb = pl_q15((p[P_E2] << 8) + m->cutoff),
             morph = pl_q15((p[P_E3] << 8) + m->shape - (64 << 8)), aux = pl_q15(p[P_E4] << 8);
    int32_t lvl = 8192 + p[P_E7] * 128;                /* LEVEL 64 = unity (Q13 .. x 3) */
    if (!pl_owns(v))                                   /* (its slots went to a newer note: silent) */
        return;
    st = plaits_pool[v->s[2] - 1];
    if (v->s[0] != (int32_t)(model + 1u)) {            /* MODEL turned while the voice sounds: retrigger it */
        if (pl_span(model) > (uint32_t)v->s[3] || !pl_init(v, model))
            return;                                    /* (too big for its slots: quiet until its next note) */
        plaits_note_on(st, model, pitch_q7, timb, morph, harm, v->vel);
        v->s[1] = 1;
    }
    if (!v->gate && v->s[1]) {                         /* the key came up: Plaits' own release */
        plaits_note_off(st, v->note);
        v->s[1] = 0;
    }
    while (done < n) {
        uint32_t c = n - done < 64u ? n - done : 64u;
        plaits_render(st, model, pitch_q7, timb, morph, harm, aux, buf, c);
        for (i = 0; i < c; i++)                        /* Plaits peaks at full scale: half, as the half-scale engines */
            out[done + i] += voice_amp(((buf[i] >> 1) * lvl) >> 13, m, done + i);
        done += c;
    }
}

/* {MODEL, HARM, TIMB, MORPH, AUX, TUNE, FINE, LEVEL}: the three the owner asked for first */
static const preset_t PLAITS_PRESETS[] = {
    {"GRAIN CLOUD", {PL_GRAIN, 64, 70, 60, 0, 0, 0, 64}, {20, 90, 110, 100}, 0, TAG(PAD), FX(0, 30, 30, 70), PAT(5)},
    {"GRAIN SWARM", {PL_GRAIN, 100, 90, 110, 0, 0, 0, 64}, {10, 90, 100, 90}, 0, TAG(FX), FX(0, 20, 40, 80), PAT(5)},
    {"MODAL BELL", {PL_MODAL, 80, 70, 60, 0, 0, 0, 64}, {0, 100, 0, 90}, 0, TAG(BELL), FX(0, 10, 30, 60), PAT(7)},
    {"MODAL PLUCK", {PL_MODAL, 40, 50, 30, 0, 0, 0, 64}, {0, 70, 0, 40}, 0, TAG(PLUCK), FX(0, 0, 20, 40), PAT(3)},
    {"PARTICLES", {PL_PART, 70, 80, 64, 0, 0, 0, 64}, {10, 90, 110, 100}, 0, TAG(FX), FX(0, 20, 30, 60), PAT(5)},
    {"DUST CHORD", {PL_PART, 40, 100, 90, 0, 0, 0, 64}, {30, 90, 110, 110}, 0, TAG(PAD), FX(0, 30, 40, 80), PAT(5)},
    {"STRING", {19, 60, 60, 60, 0, 0, 0, 64}, {0, 100, 0, 60}, 0, TAG(PLUCK), FX(0, 0, 20, 40), PAT(3)},
    {"WAVETABLE", {13, 60, 60, 50, 0, 0, 0, 64}, {5, 90, 100, 80}, 0, TAG(LEAD), FX(0, 20, 30, 40), PAT(4)},
    {"FM KEYS", {2, 60, 60, 60, 0, 0, 0, 64}, {0, 90, 90, 70}, 0, TAG(KEYS), FX(0, 20, 20, 40), PAT(6)},
    {"CHORDS", {14, 60, 60, 60, 0, 0, 0, 64}, {10, 90, 100, 80}, 0, TAG(PAD), FX(0, 30, 30, 60), PAT(5)},
    {"KICK", {21, 50, 60, 60, 0, 0, 0, 64}, {0, 60, 0, 30}, 0, TAG(DRUM), FX(0, 0, 0, 10), PAT(12)},
    {"HAT", {23, 60, 60, 60, 0, 0, 0, 64}, {0, 50, 0, 20}, 0, TAG(DRUM), FX(0, 0, 10, 20), PAT(12)},
    {"CHIP LEAD", {PL_CHIP, 60, 60, 60, 0, 0, 0, 64}, {0, 90, 90, 70}, 0, TAG(LEAD), FX(0, 10, 20, 30), PAT(4)},
    {"SNARE", {PL_SNARE, 55, 60, 60, 0, 0, 0, 64}, {0, 60, 0, 30}, 0, TAG(DRUM), FX(0, 0, 10, 20), PAT(12)},
};

static const engine_t ENG_PLAITS = {
    .name = "PLAITS",
    .page_title = {"MODEL", "TUNE"},
    .edit = {
        {"MODEL", F_ENUM, 0, PLAITS_MODEL_COUNT - 1, PL_GRAIN, N_PLAITS_MODEL, 0},
        {"HARM", F_PCT, 0, 127, 64, 0, 0},
        {"TIMBRE", F_PCT, 0, 127, 64, 0, 0},
        {"MORPH", F_PCT, 0, 127, 64, 0, 0},
        {"AUX", F_PCT, 0, 127, 0, 0, 0},
        {"TUNE", F_INT, -24, 24, 0, 0, "st"},
        {"FINE", F_INT, -50, 50, 0, 0, "ct"},
        {"LEVEL", F_PCT, 0, 127, 64, 0, 0},
    },
    .presets = PLAITS_PRESETS,
    .npresets = NELEM(PLAITS_PRESETS),
    .note_on = plp_note_on,
    .render = plp_render,
    .knob = {P_E1, P_E2, P_E3, P_E4},
    .poly = 4,
};
