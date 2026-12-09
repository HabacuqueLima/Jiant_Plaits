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

#ifdef FM1_DEVICE
#define PLAITS_NSLOT 1u                                  /* on the unit (a first measurement): one state, in the pool */
static uint8_t plaits_pool[PLAITS_NSLOT][PLAITS_STATE_BYTES] __attribute__((aligned(16), section(".pool")));
#else
#define PLAITS_NSLOT (NPART * NVOICE)
static uint8_t plaits_pool[PLAITS_NSLOT][PLAITS_STATE_BYTES] __attribute__((aligned(16)));
#endif
static uint8_t plaits_ready;

static const char *const N_PLAITS_MODEL[] = {
    "VCF", "PD", "FM6A", "FM6B", "FM6C", "TERR", "STRMC", "CHIP", "DUAL", "FOLD", "FM2", "FORM",
    "HARM", "WTBL", "CHRD", "SPCH", "GRAIN", "NOISE", "PART", "STRNG", "MODAL", "KICK", "SNARE", "HAT", 0};
enum { PL_GRAIN = 16, PL_PART = 18, PL_MODAL = 20, PL_CHIP = 7, PL_SNARE = 22 };
/* (J-PLAITS) TERR (5), HARM (12) and SPCH (15) are cut (their code and tables are not built: the FM-1 is short of flash): the knob skips
 * them (params.c enum_orig) and a stored one plays as its neighbour */
static int32_t pl_model_orig(int32_t m) { return m == 5 || m == 12 ? 13 : m == 15 ? 14 : m; }

static void *plaits_state(const track_t *t, const voice_t *v)
{
    return plaits_pool[((uint32_t)(t - trk) * NVOICE + (uint32_t)(v - t->v)) % PLAITS_NSLOT];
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
    uint32_t model = (uint32_t)pl_model_orig(clamp(p[P_E0], 0, PLAITS_MODEL_COUNT - 1));
    void *st = plaits_state(t, v);
    plaits_init_once();
    if (v->s[0] != (int32_t)(model + 1u)) {            /* a new voice, or the MODEL changed: a fresh state */
        plaits_state_init(st, (uint32_t)(v->note + 1u) * 0x9E3779B9u);
        v->s[0] = (int32_t)(model + 1u);
    }
    plaits_note_on(st, model, (v->pitch16 << 3) + p[P_E5] * 128 + (p[P_E6] * 128) / 100, pl_q15(p[P_E2] << 8),
                   pl_q15(p[P_E3] << 8), pl_q15(p[P_E1] << 8), v->vel);
    v->s[1] = 1;
}

static void plp_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m)
{
    const int16_t *p = t->p;
    uint32_t model = (uint32_t)pl_model_orig(clamp(p[P_E0], 0, PLAITS_MODEL_COUNT - 1)), i, done = 0;
    void *st = plaits_state(t, v);
    int16_t buf[64];
    int32_t pitch_q7 = (m->pitch16 << 3) + p[P_E5] * 128 + (p[P_E6] * 128) / 100 + (m->fine >> 5);
    uint16_t harm = pl_q15(p[P_E1] << 8), timb = pl_q15((p[P_E2] << 8) + m->cutoff),
             morph = pl_q15((p[P_E3] << 8) + m->shape - (64 << 8)), aux = pl_q15(p[P_E4] << 8);
    int32_t lvl = 8192 + p[P_E7] * 128;                /* LEVEL 64 = unity (Q13 .. x 3) */
    if (v->s[0] != (int32_t)(model + 1u)) {            /* MODEL turned while the voice sounds: retrigger it */
        plaits_state_init(st, (uint32_t)(v->note + 1u) * 0x9E3779B9u);
        v->s[0] = (int32_t)(model + 1u);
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
