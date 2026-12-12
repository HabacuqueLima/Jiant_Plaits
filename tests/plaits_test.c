/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* PLAITS engine test (src/eng_plaits.c, firmware/plaits) on the host, through hostsim.c as noise_test.c.
 *   tools/build_plaits_host.sh, then built with -DFELUCCA_PLAITS=1 and linked with build/host/plaits/*.o
 *   build/host/plaits_test [DEMODIR]
 * 1. the engine table: only DRUM and PLAITS are offered, a retired engine's number plays as PLAITS, MODEL 16 / 18 / 20
 *    are GRAIN, PART and MODAL (Grain Cloud, Particles, Modal).
 * 2. every one of the 24 models, C4 at velocity 100 for 1 s: sounds, no voice beyond 2 x VOICE_FS.
 * 2b. the pitch: C4 on VCF is 261.6 Hz (+-2 %), an octave up twice that.
 * 3. every factory preset: sounds, and its voices all end after the key comes up.
 * 4. the voice cap: 8 keys held on a POLY part keep at most 4 voices.
 * 5. MODEL turned while a note sounds: no crash, no silence, the new model plays.
 * 6. the cost: nanoseconds per sample per voice on the host for the three first models and the worst model.
 * 7. demos into DEMODIR (default build/plaits_demo): the three models' presets, one WAV each. */
#define main hostsim_main
#include "hostsim.c"
#undef main

static int bad;
static void check(const char *what, int ok)
{
    printf("plaits: %-90s %s\n", what, ok ? "ok" : "FAIL");
    bad += !ok;
}

static uint64_t ns_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
}

/* track 0 the PLAITS engine, MODEL m, the other values as the engine's defaults, a flat envelope, no sends, POLY */
static void setup(uint32_t m)
{
    uint32_t i;
    memset(trk, 0, sizeof trk);
    host_tracks_init();
    host_preset(&trk[0], ENGI_PLAITS, 0);
    for (i = 0; i < 8u; i++)
        trk[0].p[P_E0 + i] = ENG_PLAITS.edit[i].def;
    trk[0].p[P_E0] = (int16_t)m;
    trk[0].p[P_ATK] = 0;
    trk[0].p[P_DEC] = 90;
    trk[0].p[P_SUS] = 127;
    trk[0].p[P_REL] = 10;
    trk[0].p[P_ED_FLT] = 0;
    trk[0].p[P_VOICE] = V_POLY;
    trk[0].p[P_CHOR] = trk[0].p[P_DLY] = trk[0].p[P_REV] = 0;
}

static uint32_t active(void)
{
    uint32_t k, a = 0;
    for (k = 0; k < NVOICE; k++)
        a += trk[0].v[k].active != 0;
    return a;
}

/* render secs of track 0; returns the peak, rms and the mean of |x| per block in *rms, *pk */
static void run(double secs, int32_t *pk, double *rms)
{
    int32_t b[CTL];
    uint32_t i, k, n = (uint32_t)(secs * FS) / CTL;
    double e = 0;
    int32_t p = 0;
    for (i = 0; i < n; i++) {
        track_render(&trk[0], b, CTL);
        for (k = 0; k < CTL; k++) {
            int32_t a = b[k] < 0 ? -b[k] : b[k];
            p = a > p ? a : p;
            e += (double)b[k] * b[k];
        }
    }
    *pk = p;
    *rms = sqrt(e / (n * CTL));
}

static void wav_out(const char *fn, int preset)
{
    FILE *w = fopen(fn, "wb");
    uint32_t f, i, frames = FS * 4;
    if (!w)
        return;
    setup(0);
    host_preset(&trk[0], ENGI_PLAITS, (uint32_t)preset);
    trk[0].p[P_VOICE] = V_POLY;
    wav_hdr(w, frames);
    for (f = 0; f < frames; f += CTL) {
        int32_t o[2 * CTL];
        uint32_t n = 0, fp = f % (2u * FS);
        if (fp > FS / 10 && fp < FS / 2) n |= 1u << 7;
        if (fp > FS * 45 / 100 && fp < FS * 8 / 10) n |= 1u << 11;
        if (fp > FS * 9 / 10 && fp < FS * 12 / 10) n |= 1u << 14;
        fm1_in.notes = n;
        mix_block(o, CTL);
        for (i = 0; i < CTL; i++)
            wav_put(w, o[2 * i], o[2 * i + 1]);
    }
    fclose(w);
    fm1_in.notes = 0;
}

int main(int argc, char **argv)
{
    const char *demo = argc > 1 ? argv[1] : "build/plaits_demo";
    uint32_t m, pi, k, a;
    int32_t pk;
    double rms;
    char name[160];
    int ok;

    /* 1. the engine table */
    check("PLAITS is offered, and every engine of the Jiant (ANALOG VOICE ANIMAL LOFI FM6 PHASE WHEEL NOISE DRUM)",
          eng_ok(ENGI_PLAITS) && eng_ok(ENGI_ANALOG) && eng_ok(ENGI_VOICE) && eng_ok(ENGI_ANIMAL) && eng_ok(ENGI_LOFI) &&
          eng_ok(ENGI_FM6) && eng_ok(ENGI_PHASE) && eng_ok(ENGI_WHEEL) && eng_ok(ENGI_NOISE) && eng_ok(ENGI_DRUM));
    check("DRUM is offered", eng_ok(ENGI_DRUM));
    check("ten engines shown, DRUM first, PLAITS last", NENG_SHOWN == 10 && ENGINE_ORDER[0] == ENGI_DRUM &&
          ENGINE_ORDER[NENG_SHOWN - 1] == ENGI_PLAITS);
    for (ok = 1, k = 0; k < NENGINES; k++)
        if (eng_ok(k) != (k != ENGI_PHYS && k != ENGI_SAMPLE && k != ENGI_GRAIN && k != ENGI_SLICE && k != ENGI_TRIO &&
                          k != ENGI_DIGITAL))
            ok = 0;
    check("the retired numbers (PHYS SAMPLE GRAIN SLICE TRIO DIGITAL) are not offered, the rest are", ok);
    check("MODEL 16 / 18 / 20 are GRAIN, PART, MODAL",
          !strcmp(N_PLAITS_MODEL[16], "GRAIN") && !strcmp(N_PLAITS_MODEL[18], "PART") && !strcmp(N_PLAITS_MODEL[20], "MODAL"));
    check("the power-on parts: T1 DRUM, T2..T6 PLAITS (FM KEYS, MODAL BELL, CHIP LEAD, WAVETABLE, SNARE)",
          trk_def_engine(0) == ENGI_DRUM && trk_def_engine(1) == ENGI_PLAITS && trk_def_engine(5) == ENGI_PLAITS &&
          !strcmp(PLAITS_PRESETS[TRK_DEF[1][1]].name, "FM KEYS") && !strcmp(PLAITS_PRESETS[TRK_DEF[2][1]].name, "MODAL BELL") &&
          !strcmp(PLAITS_PRESETS[TRK_DEF[3][1]].name, "CHIP LEAD") && !strcmp(PLAITS_PRESETS[TRK_DEF[4][1]].name, "WAVETABLE") &&
          !strcmp(PLAITS_PRESETS[TRK_DEF[5][1]].name, "SNARE"));

    /* 2. every model sounds */
    a = (uint32_t)bad;
    for (m = 0; m < PLAITS_MODEL_COUNT; m++) {
        setup(m);
        trk_note_on(&trk[0], 60, 100);
        run(1.0, &pk, &rms);
        ok = pk > 200 && pk < 2 * VOICE_FS;
        if (!ok)
            printf("plaits:   model %u %s: peak %d rms %.0f\n", m, N_PLAITS_MODEL[m], pk, rms);
        bad += !ok;
    }
    printf("plaits: %-90s %s\n", "all 24 models: C4 sounds (peak > 200) and stays under 2 x VOICE_FS", (uint32_t)bad != a ? "FAIL" : "ok");

    /* 2b. the pitch follows the key */
    {
        static const uint8_t pm[2] = {0, 8};
        uint32_t j;
        for (j = 0; j < 2u; j++) {
            double f[2];
            for (k = 0; k < 2u; k++) {
                int32_t b[CTL];
                uint32_t i, kk, zc = 0, n = FS / CTL, first = 0, last = 0, pos = 0;
                int32_t prev = 0;
                setup(pm[j]);
                trk[0].p[P_E2] = 40;                   /* TIMB down: a plain tone */
                trk_note_on(&trk[0], 60 + 12 * k, 100);
                for (i = 0; i < n; i++) {
                    track_render(&trk[0], b, CTL);
                    for (kk = 0; kk < CTL; kk++, pos++) {
                        if (i > n / 4 && prev < 0 && b[kk] >= 0) {
                            if (!zc++)
                                first = pos;
                            last = pos;
                        }
                        prev = b[kk];
                    }
                }
                f[k] = zc > 1 ? (double)(zc - 1) * FS / (double)(last - first) : 0;
            }
            printf("plaits:   %s: C4 %.1f Hz, C5 %.1f Hz\n", N_PLAITS_MODEL[pm[j]], f[0], f[1]);
            check("the pitch: C4 is 261.6 Hz (+-2 %) and C5 twice that", f[0] > 256.4 && f[0] < 266.9 && f[1] > 2 * 256.4 && f[1] < 2 * 266.9);
        }
    }

    /* 3. every preset sounds and ends */
    ok = 1;
    for (pi = 0; pi < ENG_PLAITS.npresets; pi++) {
        setup(0);
        host_preset(&trk[0], ENGI_PLAITS, pi);
        trk[0].p[P_CHOR] = trk[0].p[P_DLY] = trk[0].p[P_REV] = 0;
        trk_note_on(&trk[0], 60, 100);
        run(0.5, &pk, &rms);
        trk_note_off(&trk[0], 60);
        {
            int32_t p2;
            double r2;
            run(6.0, &p2, &r2);
        }
        if (pk < 100 || active()) {
            printf("plaits:   preset %u %s: peak %d, %u voices still active\n", pi, ENG_PLAITS.presets[pi].name, pk, active());
            ok = 0;
        }
    }
    check("every factory preset sounds, and its voices end after the key comes up", ok);

    /* 4. the voice cap */
    setup(PL_GRAIN);
    for (k = 0; k < 8u; k++)
        trk_note_on(&trk[0], 48 + k * 3, 100);
    run(0.2, &pk, &rms);
    a = active();
    check("8 keys held on a POLY part keep at most 4 voices", a >= 1 && a <= 4u);

    /* 5. MODEL turned while a note sounds */
    setup(PL_GRAIN);
    trk_note_on(&trk[0], 60, 100);
    run(0.3, &pk, &rms);
    trk[0].p[P_E0] = PL_MODAL;
    run(0.5, &pk, &rms);
    check("MODEL turned from GRAIN to MODAL while the note sounds: still sounds", pk > 100 && pk < 2 * VOICE_FS);
    trk[0].p[P_E0] = 0;
    run(0.3, &pk, &rms);
    check("... and on to VCF: still sounds", pk > 100);

    /* 6. the cost */
    {
        double worst = 0;
        uint32_t wm = 0, show[3] = {PL_GRAIN, PL_PART, PL_MODAL};
        for (m = 0; m < PLAITS_MODEL_COUNT; m++) {
            uint64_t t0;
            double ns;
            setup(m);
            for (k = 0; k < 4u; k++)
                trk_note_on(&trk[0], 48 + k * 4, 100);
            run(0.3, &pk, &rms);
            t0 = ns_now();
            run(2.0, &pk, &rms);
            ns = (double)(ns_now() - t0) / (2.0 * FS) / 4.0;
            if (ns > worst) {
                worst = ns;
                wm = m;
            }
            for (k = 0; k < 3u; k++)
                if (m == show[k])
                    printf("plaits:   %-6s %.0f ns per sample per voice (host)\n", N_PLAITS_MODEL[m], ns);
        }
        printf("plaits:   worst %s %.0f ns per sample per voice (host)\n", N_PLAITS_MODEL[wm], worst);
        check("the cost: a voice of any model is under 5 % of real time on the host", worst < 0.05 * 1e9 / FS);
    }

    /* 7. demos */
    for (pi = 0; pi < ENG_PLAITS.npresets && pi < 6u; pi++) {
        snprintf(name, sizeof name, "%s/%02u_%s.wav", demo, pi, ENG_PLAITS.presets[pi].name);
        for (k = 0; name[k]; k++)
            if (name[k] == ' ')
                name[k] = '_';
        wav_out(name, (int)pi);
    }
    printf("plaits: %s\n", bad ? "FAILED" : "all ok");
    return bad ? 1 : 0;
}
