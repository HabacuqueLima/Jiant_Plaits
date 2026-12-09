/* SPDX-License-Identifier: GPL-3.0-only */
/* (J-PLAITS) PLAITS's voices on the FM-1: compact states in a few slots (eng_plaits.c PLAITS_COMPACT, PLAITS_NSLOT).
 * Built as plaits_test.c, with -DPLAITS_COMPACT=1 and -DPLAITS_NSLOT=1u or 4u:
 *   1 slot: a note on T1 sounds; a note on T2 sounds and T1 goes silent; T1 again takes it back.
 *   4 slots: four tracks sound at once; a fifth note takes the oldest one's slot; PART (16 KB) takes two slots. */
#define main hostsim_main
#include "hostsim.c"
#undef main

static int bad;
static void check(const char *what, int ok)
{
    printf("plaits_slot: %-70s %s\n", what, ok ? "ok" : "FAIL");
    bad += !ok;
}

static void setup(track_t *t, uint32_t model)
{
    uint32_t i;
    host_preset(t, ENGI_PLAITS, 0);
    for (i = 0; i < 8u; i++)
        t->p[P_E0 + i] = ENG_PLAITS.edit[i].def;
    t->p[P_E0] = (int16_t)model;
    t->p[P_ATK] = 0;
    t->p[P_DEC] = 90;
    t->p[P_SUS] = 127;
    t->p[P_REL] = 10;
    t->p[P_ED_FLT] = 0;
    t->p[P_VOICE] = V_POLY;
    t->p[P_CHOR] = t->p[P_DLY] = t->p[P_REV] = 0;
}

static double rms_of(track_t *t, double secs)
{
    int32_t b[CTL];
    uint32_t i, k, n = (uint32_t)(secs * FS) / CTL;
    double e = 0;
    for (i = 0; i < n; i++) {
        track_render(t, b, CTL);
        for (k = 0; k < CTL; k++)
            e += (double)b[k] * b[k];
    }
    return sqrt(e / (n * CTL));
}

static int four_slots(void)
{
    double r[6];
    uint32_t k;
    memset(trk, 0, sizeof trk);
    host_tracks_init();
    for (k = 0; k < 5u; k++)
        setup(&trk[k], k == 4u ? 10u : 13u);            /* WTBL x 4, FM2 */
    for (k = 0; k < 4u; k++) {
        trk_note_on(&trk[k], 60 + (int)k * 3, 100);
        rms_of(&trk[k], 0.02);
    }
    for (k = 0; k < 4u; k++)
        r[k] = rms_of(&trk[k], 0.2);
    check("four tracks sound at once", r[0] > 200.0 && r[1] > 200.0 && r[2] > 200.0 && r[3] > 200.0);
    trk_note_on(&trk[4], 72, 100);
    r[4] = rms_of(&trk[4], 0.2);
    for (k = 0; k < 4u; k++)
        r[k] = rms_of(&trk[k], 0.2);
    check("a fifth note sounds", r[4] > 200.0);
    check(".. and takes the oldest one's slot (T1 quiet, T2..T4 on)", r[0] == 0.0 && r[1] > 200.0 && r[2] > 200.0 && r[3] > 200.0);
    setup(&trk[5], 18);                                  /* PART: 16 KB */
    trk_note_on(&trk[5], 64, 100);
    r[5] = rms_of(&trk[5], 0.2);
    for (k = 1; k < 5u; k++)
        r[k] = rms_of(&trk[k], 0.2);
    check("PART sounds", r[5] > 200.0);
    check(".. in two slots: two of the others go quiet",
          (r[1] == 0.0) + (r[2] == 0.0) + (r[3] == 0.0) + (r[4] == 0.0) == 2);
    return 0;
}

int main(void)
{
    double a, b;
    check("compact states", PLAITS_COMPACT == 1);
    if (PLAITS_NSLOT == 4u) {
        four_slots();
        printf("plaits_slot: %s\n", bad ? "FAILED" : "all ok");
        return bad != 0;
    }
    check("one slot (PLAITS_NSLOT 1)", PLAITS_NSLOT == 1u);
    memset(trk, 0, sizeof trk);
    host_tracks_init();
    setup(&trk[0], 13);                                  /* WTBL */
    setup(&trk[1], 20);                                  /* MODAL */
    trk_note_on(&trk[0], 60, 100);
    a = rms_of(&trk[0], 0.2);
    check("a note on T1 sounds", a > 200.0);
    trk_note_on(&trk[1], 67, 100);
    b = rms_of(&trk[1], 0.2);
    a = rms_of(&trk[0], 0.2);
    check("a note on T2 sounds", b > 200.0);
    check("T1 goes silent (its state went to T2)", a == 0.0);
    trk_note_on(&trk[0], 62, 100);
    a = rms_of(&trk[0], 0.2);
    b = rms_of(&trk[1], 0.2);
    check("T1 again: it sounds", a > 200.0);
    check(".. and T2 is silent", b == 0.0);
    printf("plaits_slot: %s\n", bad ? "FAILED" : "all ok");
    return bad != 0;
}
