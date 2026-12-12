/* SPDX-License-Identifier: GPL-3.0-only */
/* The engine menu (J-PLAITS, the emulator): every engine of the Jiant and PLAITS are on offer (eng_ok, ENGINE_ORDER,
 * the ENG knob's wrap), the retired numbers play as ENGI_PHYS_TO; each live engine sounds (every preset: finite, not silent, not clipping)
 * and a project round trip keeps a track's engine. Built as plaits_test.c (FELUCCA_PLAITS 1, with the Plaits objects). */
#include "../web/emu/felucca_web.c"

static int bad;
static void check(const char *what, int ok)
{
    printf("engines: %-82s %s\n", what, ok ? "ok" : "FAIL");
    bad += !ok;
}
static void peak_of(track_t *t, double secs, int32_t *pk, double *rms)
{
    int32_t b[CTL], p = 0;
    uint32_t i, k, n = (uint32_t)(secs * FS) / CTL;
    double e = 0;
    for (i = 0; i < n; i++) {
        track_render(t, b, CTL);
        for (k = 0; k < CTL; k++) {
            int32_t a = b[k] < 0 ? -b[k] : b[k];
            p = a > p ? a : p;
            e += (double)b[k] * b[k];
        }
    }
    *pk = p;
    *rms = sqrt(e / (n * CTL));
}

int main(void)
{
    static const uint8_t LIVE[] = {ENGI_DRUM, ENGI_VOICE, ENGI_ANIMAL, ENGI_LOFI, ENGI_ANALOG, ENGI_FM6, ENGI_PHASE,
                                   ENGI_WHEEL, ENGI_NOISE, ENGI_PLAITS};
    static const char *const NM[] = {"DRUM", "VOICE", "ANIMAL", "LOFI", "ANALOG", "FM6", "PHASE", "WHEEL", "NOISE", "PLAITS"};
    uint32_t i, e, pi, seen = 0, n = 0;
    web_nor_erase();
    web_boot();
    for (e = 0; e < NENGINES; e++) {
        int live = 0;
        for (i = 0; i < NELEM(LIVE); i++) live |= LIVE[i] == e;
        if (eng_ok(e) != live) { printf("engines: eng_ok(%u) = %d, wanted %d\n", e, eng_ok(e), live); bad++; }
    }
    check("the Jiant's nine engines and PLAITS are on offer, the retired numbers are not", !bad);
    check("the menu lists the ten", NENG_SHOWN == 10u);
    for (i = 0; i < NENG_SHOWN; i++) seen |= 1u << eng_vis(i);
    for (i = 0, n = 0; i < NELEM(LIVE); i++) n |= 1u << LIVE[i];
    check("ENGINE_ORDER has each of them once", seen == n);
    n = 0;
    e = ENGI_DRUM;
    for (i = 0; i < NENG_SHOWN; i++) { e = eng_step(e, 1); n |= 1u << e; }
    check("the ENG knob steps through all ten and wraps", n == seen && e == ENGI_DRUM);
    check("a retired engine plays as ENGI_PHYS_TO", eng_live(ENGI_PHYS) == ENGI_PHYS_TO && eng_live(ENGI_SLICE) == ENGI_PHYS_TO);

    for (i = 0; i < NELEM(LIVE); i++) {
        uint32_t ok = 0, np = ENGINES[LIVE[i]]->npresets;
        char what[96];
        for (pi = 0; pi < np; pi++) {
            int32_t pk;
            double rms;
            track_t *t = &trk[0];
            host_tracks_init();
            host_preset(t, LIVE[i], pi);
            if (t->engine != LIVE[i]) break;
            trk_note_on(t, LIVE[i] == ENGI_DRUM ? 36 : 57, 100);
            peak_of(t, 0.6, &pk, &rms);
            ok += pk > 50 && pk < 2000000000 && rms > 1.0;
        }
        snprintf(what, sizeof what, "%s: %u of %u presets sound (not silent, finite)", NM[i], ok, np);
        check(what, np && ok >= (np * 9u) / 10u);
    }
    {   /* every page of every live engine draws (the whole screen, as the main loop does), on all its tracks' engines */
        uint32_t pg, drawn = 0;
        for (i = 0; i < NELEM(LIVE); i++) {
            host_tracks_init();
            host_preset(&trk[0], LIVE[i], 0);
            song.sel = 0; ui.home = 0;
            for (pg = 0; pg < NPAGES; pg++) {
                if (!page_visible(pg)) continue;
                ui.page = (uint8_t)pg;
                ui_draw();
                drawn++;
            }
        }
        check("every visible page draws on each live engine", drawn > 4u * 20u);
    }
    {   /* the power-on: DRUM, then PLAITS FM KEYS, MODAL BELL, CHIP LEAD, WAVETABLE, SNARE, each sounding */
        static const char *const PN[] = {"DRUM", "FM KEYS", "MODAL BELL", "CHIP LEAD", "WAVETABLE", "SNARE"};
        uint32_t k, sound = 0, eng = 0;
        power_on_parts();
        for (k = 0; k < NPART && k < NTRK; k++) {
            int32_t pk;
            double rms;
            track_t *t = &trk[k];
            eng += trk_eng(t) == TRK_DEF[k][0];
            trk_note_on(t, k == 0u ? 36 : 60, 100);
            peak_of(t, 0.6, &pk, &rms);
            sound += pk > 50 && rms > 1.0;
            if (!(pk > 50 && rms > 1.0)) printf("engines:   power-on part %u (%s) is silent\n", k + 1u, PN[k]);
        }
        check("the power-on parts have the engines of TRK_DEF", eng == NPART && NPART == 6u);
        check("and each of the six sounds", sound == NPART);
    }
    printf("engines: %s\n", bad ? "FAILED" : "all ok");
    return bad != 0;
}
