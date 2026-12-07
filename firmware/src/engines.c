/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
 * Portions Copyright (C) 2026 Juan Ignacio Antonucci (Juan Jiant) */
/* Engine table (order = PRESETS browsing order and the engine numbers of the editor protocol), the
 * factory patterns (SEQ > PATTERNS) and the parts' sounds at power-on. */
#include "dsp.c"
#if FELUCCA_HOST_POWER
#include "smp_slots.c"          /* (ports/) the sample slots, the recorder, the LIVE buffers */
#endif
/* The other engines are retired (core.h eng_gone: not offered, never loaded; ENGINES[] holds ENG_GONE for them). Their
 * sources stay in the build for now: the filters, tables and migrations the rest of the code uses live in them. They
 * are taken out file by file, as that code stops needing them */
#include "eng_analog.c"
#include "eng_formant.c"
#include "eng_drum.c"           /* DRUM: the 8-lane DRUM-X kit (drumx_voice.c) */
#if FELUCCA_HOST_POWER
static void voice_kill(voice_t *v);   /* (voice.c) */
#include "eng_sample.c"         /* (ports/) SAMPLE: the big CPUs' build keeps its sample engines (MPC Sample) */
#include "eng_grain.c"          /* (ports/) GRAIN */
#endif
#if FELUCCA_PLAITS
#include "eng_plaits.c"         /* PLAITS: Plaits' 24 models (firmware/plaits), host-only for now */
#endif

/* PHYS (engine 9): retired in TONIC (its 50 KB of voice state went to the song and the drums); SAMPLE (4), GRAIN (8) and
 * SLICE (13): retired in JIANT (core.h eng_gone). The numbers stay reserved, as DIGITAL's: the stores name engines by
 * index and the table is append-only. ENG_GONE below has no presets and is never offered (eng_ok); a sound of theirs
 * that arrives anyway -- a project, a user preset, the editor's PRESET / SET G_ENGSEL, a backup -- plays as ANALOG's
 * first preset (eng_live; project.c proj_phys_gone, ui.c set_engine_of, ui_input.c). A PHYS DRUM of before 1.0 and a
 * SAMPLE PERC still load as DRUM first (core.h drum_from_phys, drum_from_perc) */
static void phys_gone_note_on(struct track *t, voice_t *v) { (void)t; (void)v; }
static void phys_gone_render(struct track *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m)
{
    (void)t; (void)v; (void)out; (void)n; (void)m;
}
static const engine_t ENG_GONE = {
    .name = "-",
    .page_title = {"-", "-"},
    .edit = {
        {"-", F_INT, 0, 127, 0, 0, 0}, {"-", F_INT, 0, 127, 0, 0, 0}, {"-", F_INT, 0, 127, 0, 0, 0},
        {"-", F_INT, 0, 127, 0, 0, 0}, {"-", F_INT, 0, 127, 0, 0, 0}, {"-", F_INT, 0, 127, 0, 0, 0},
        {"-", F_INT, 0, 127, 0, 0, 0}, {"-", F_INT, 0, 127, 0, 0, 0},
    },
    .note_on = phys_gone_note_on,
    .render = phys_gone_render,
    .knob = {P_E0, P_E1, P_E2, P_E3},
};
#define ENGI_PHYS_TO (FELUCCA_PLAITS ? ENGI_PLAITS : ENGI_DRUM)   /* what a retired engine's sound plays as */

/* the editor protocol, user presets and projects store these indices: append, never reorder */
static const engine_t *const ENGINES[NENGINES] = {
    &ENG_ANALOG, &ENG_GONE, &ENG_GONE, &ENG_GONE,            /* 0 ANALOG; 1..3: DIGITAL PHASE LOFI (retired) */
#if FELUCCA_HOST_POWER
    &ENG_SAMPLE,                 /* 4 (ports/ only) */
#else
    &ENG_GONE,                   /* 4: SAMPLE (retired) */
#endif
    &ENG_FORMANT, &ENG_GONE, &ENG_GONE,                      /* 5 VOICE (ENGI_VOICE); 6..7: TRIO WHEEL (retired) */
#if FELUCCA_HOST_POWER
    &ENG_GRAIN,                  /* 8 (ports/ only) */
#else
    &ENG_GONE,                   /* 8: GRAIN (retired) */
#endif
    &ENG_GONE,                                               /* 9: PHYS (retired) */
    &ENG_DRUM,                   /* 10 (ENGI_DRUM) */
    &ENG_GONE, &ENG_GONE, &ENG_GONE, &ENG_GONE,              /* 11..14: NOISE FM6 SLICE ANIMAL (retired) */
#if FELUCCA_PLAITS
    &ENG_PLAITS,                 /* 15 (ENGI_PLAITS) */
#else
    &ENG_GONE,                   /* 15: PLAITS, host-only for now */
#endif
};


#if FELUCCA_HOST_POWER
/* (ports/) the engines of the big CPUs keep more values than EDIT's eight, in slots of other engines' a track of theirs
 * never reads (core.h: DRUM's lane levels P_LN0..7); stored in projects and user presets as those are. Their
 * descriptors (params.c track_desc) and a preset's values of them (ui.c apply_preset_to) */
static const param_desc_t *hp_xdesc(const track_t *t, uint32_t id)
{
    const engine_t *e = ENGINES[t->eng_req < NENGINES ? t->eng_req : 0u];
    if (e == &ENG_SAMPLE && id >= P_LN0 && id <= P_LN7)
        return smp_xdesc(t, id - P_LN0);
    if (e == &ENG_DRUM && (id == P_DXSMORPH || id == P_DXSBLEND || id == P_DXSSLOT || id == P_DXSMAP || id == P_DXSLEVEL))
        return dxs_desc(id);
    if (e == &ENG_GRAIN && ((id >= P_LN0 && id <= P_LN7) || id == P_GXQUANT || id == P_GXDAMP))
        return gr_xdesc(t, id);
    return 0;
}
static void hp_preset_x(track_t *t, const engine_t *e, uint32_t pi)
{
    uint32_t i;
    if (e == &ENG_SAMPLE)
        for (i = 0; i < 8u; i++)
            t->p[P_LN0 + i] = SMP_PRESET_X[pi % NELEM(SMP_PRESETS)][i];
    if (e == &ENG_DRUM) {                       /* (DRUM-X's sample layer: off, slot 1, SLOTS) */
        t->p[P_DXSSLOT] = 112;
        t->p[P_DXSMAP] = 125;
    }
    if (e == &ENG_GRAIN) {
        const uint8_t *x = GR_PRESET_X[pi % NELEM(GR_PRESETS)];
        for (i = 0; i < 8u; i++)
            t->p[P_LN0 + i] = x[i];
        t->p[P_GXQUANT] = x[8];
        t->p[P_GXDAMP] = x[9];
    }
}
#endif

/* a track's engine number as an index (the audio paths: a compare, cheaper than % NENGINES; a bad number: 0) */
static inline uint32_t eng_idx(uint32_t e) { return e < NENGINES ? e : 0u; }

/* the order the engines are shown in (PRESETS browsing and its ENG knob, the EDIT layer's keys, the editor's list):
 * engine indices, never DIGITAL's reserved 1 (with FELUCCA_FM4 it comes last). The indices stay as they are (the
 * stores and the protocol hold them); only this table orders them. (0.9.9) DRUM-X, VOICE, ANIMAL first, as the parts
 * at power-on (TRK_DEF: T1..T6 are its first six), then PHASE WHEEL NOISE; was ANALOG FM6 PHASE LOFI VOICE WHEEL
 * NOISE DRUM ANIMAL. PROGRAM CHANGE numbers the sounds in this order too (ui.c midi_pc_poll) */
static const uint8_t ENGINE_ORDER[NENG_SHOWN] = {
    ENGI_DRUM,                   /* DRUM (DRUM-X) */
#if FELUCCA_PLAITS
    ENGI_PLAITS,                 /* PLAITS */
#endif
    ENGI_ANALOG,                 /* ANALOG (the filter and oscillators) */
    ENGI_VOICE,                  /* VOICE (formants: words, singing) */
#if FELUCCA_HOST_POWER
    ENGI_SAMPLE, ENGI_GRAIN,     /* (ports/) the big CPUs' sample engines, as before */
#endif
};

/* the engines one can pick (engine 1 only with FELUCCA_FM4), in ENGINE_ORDER: eng_ok(e), the n-th of them
 * eng_vis(n), e's place among them eng_rank(e), the next / previous one eng_step(e, dir) (wraps) */
static int eng_ok(uint32_t e) { return e < NENGINES && !eng_gone(e); }
/* the engine a stored engine number plays on: DIGITAL (without FELUCCA_FM4) FM6, a retired one ANALOG, a bad number ANALOG */
static uint32_t eng_live(uint32_t e)
{
    return e >= NENGINES || !eng_ok(e) ? ENGI_PHYS_TO : e;
}
static uint32_t eng_vis(uint32_t n) { return ENGINE_ORDER[n % NENG_SHOWN]; }
static uint32_t eng_rank(uint32_t e)
{
    uint32_t n;
    e = eng_live(e);                             /* (DIGITAL: FM6, PHYS: ANALOG) */
    for (n = 0; n < NENG_SHOWN && ENGINE_ORDER[n] != e; n++)
        ;
    return n < NENG_SHOWN ? n : 0u;
}
static uint32_t eng_step(uint32_t e, int32_t dir)
{
    return eng_vis((eng_rank(e % NENGINES) + (dir > 0 ? 1u : NENG_SHOWN - 1u)) % NENG_SHOWN);
}

/* factory sequence patterns: SEQ > PATTERNS loads one into the selected track (ui.c pat_load); a preset
 * only suggests one with PAT(n), loading a sound never touches the steps. Absolute notes, loaded as they
 * are (DRUM plays them as GM drums, SLICE as slices; SCL TRANS and OCT transpose): 0 = rest;
 * flags 1 = accent, 2 = slide, 4 = tie (holds the previous note). Names: at most 8 characters */
#define T_ 4
static const struct {
    const char *name;
    uint8_t note[16], flags[16];
} PATTERNS[] = {
    {"ACID", {45, 45, 57, 45, 0, 48, 45, 55, 45, 0, 57, 52, 45, 48, 0, 50},          /* 1 */
     {1, 0, 2, 0, 0, 0, 1, 2, 0, 0, 1, 0, 0, 2, 0, 1}},
    {"OFFBEAT", {0, 36, 0, 36, 0, 36, 0, 48, 0, 36, 0, 36, 0, 39, 0, 43},          /* 2 bass */
     {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}},
    {"MELODY", {60, 0, 67, 0, 72, 67, 0, 64, 62, 0, 69, 0, 74, 69, 0, 67},         /* 3 pluck */
     {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}},
    {"LEAD", {72, 0, 0, 74, 0, 0, 76, 0, 79, 0, 76, 0, 74, 0, 0, 0},               /* 4 */
     {1, T_, 0, 2, T_, 0, 0, 0, 1, 0, 2, 0, 0, T_, T_, 0}},
    {"PAD", {60, 0, 0, 0, 0, 0, 0, 0, 57, 0, 0, 0, 55, 0, 0, 0},                   /* 5 long notes */
     {0, T_, T_, T_, T_, T_, T_, 0, 0, T_, T_, 0, 0, T_, T_, 0}},
    {"KEYS", {0, 0, 60, 0, 0, 63, 0, 0, 0, 0, 60, 0, 0, 65, 0, 63},                /* 6 offbeat stabs */
     {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0}},
    {"BELL", {72, 0, 0, 79, 0, 0, 84, 0, 0, 0, 76, 0, 0, 0, 0, 0},                 /* 7 sparse */
     {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {"SUB", {36, 0, 0, 0, 0, 0, 0, 36, 0, 0, 34, 0, 0, 0, 0, 0},                   /* 8 low, held */
     {1, T_, T_, T_, 0, 0, 0, 0, 0, 0, 0, T_, T_, T_, 0, 0}},
    /* SLICE (eng_slice.c): note = C4 + slice */
    {"CHOP", {60, 61, 62, 67, 64, 65, 60, 69, 68, 70, 62, 67, 72, 72, 74, 64},     /* 9 16 slices re-ordered */
     {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {"STUTTER", {60, 60, 61, 61, 62, 0, 63, 63, 64, 65, 65, 0, 66, 66, 66, 67},    /* 10 8 slices, repeats */
     {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {"SLICES", {60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75},   /* 11 in order */
     {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}},
    /* DRUM (General MIDI: 36 kick, 38 snare, 42 closed / 46 open hi-hat) */
    {"BEAT", {36, 42, 42, 42, 38, 42, 36, 42, 36, 42, 42, 36, 38, 42, 46, 42},     /* 12 */
     {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}},
    /* 16ths up a C minor arpeggio, twice: the line the ARP presets (RAVE, ARP 8BIT, ARP LEAD) suggest
     * now that the arpeggiator is the track's and a preset no longer switches it on */
    {"ARP", {48, 51, 55, 60, 63, 67, 72, 75, 48, 51, 55, 60, 63, 67, 72, 75},       /* 13 */
     {1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0}},
};
#undef T_
#define NPATTERNS (sizeof PATTERNS / sizeof PATTERNS[0])

/* (0.9.9) the parts at power-on, INIT SYSTEM and NEW PROJECT (engine, preset, PATTERNS[n - 1] in the sequencer,
 * 0 = empty: all are), in the display order's first six: T1 DRUM-X's kit, T2 VOICE singing words, T3 ANIMAL's bird,
 * T4 LOFI's bytebeat organism, T5 ANALOG's bass, T6 FM6's electric piano. Each its preset's sound, dry (ui.c
 * power_sound_of: no DIST CHOR DLY REV send, the effects are the player's to add) */
#define TRK_ENG (FELUCCA_PLAITS ? ENGI_PLAITS : ENGI_DRUM)
static const uint8_t TRK_DEF[NPART][3] = {{ENGI_DRUM, 0, 0}, {TRK_ENG, 2, 0}, {TRK_ENG, 8, 0},
                                          {TRK_ENG, 0, 0}, {ENGI_ANALOG, 0, 0}, {ENGI_VOICE, 0, 0}};
/* (PLAITS) T1 DRUM-X's kit, T2 PLAITS MODAL BELL, T3 PLAITS FM KEYS, T4 PLAITS GRAIN CLOUD, T5 ANALOG's first preset,
 * T6 VOICE's first (the DRUM kit on T2..T4 when PLAITS is not built) */
/* DRUM-X (DRUM's first, the factory kit), SINGER EN, CMOS BIRD, BYTEBEAT, FAT BASS, TINE EP */
/* the parts at power-on through 0.9.8 (the same columns): what an old project's tracks it had no room for load as
 * (project.c proj_new_tracks, PROJ_DEF_SOUND: format 1's tracks 2..4, a 4-track format's T5 / T6): never change it.
 * ANALOG ACID, FM6 PAD (was DIGITAL PAD), LOFI PULSE LD (3: BYTE first), DRUM KIT; (JIANT 0.6) PHASE's first, WHEEL's first */
static const uint8_t TRK_OLD[NPART][3] = {{0, 4, 0}, {ENGI_FM6, 4, 0}, {3, 3, 0}, {ENGI_DRUM, 0, 0}, {2, 0, 0}, {7, 0, 0}};
static uint32_t trk_old_engine(uint32_t i) { return TRK_OLD[i % NPART][0]; }
static uint32_t trk_def_engine(uint32_t i) { return TRK_DEF[i % NPART][0]; }
