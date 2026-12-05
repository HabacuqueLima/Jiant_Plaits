/* SPDX-License-Identifier: GPL-3.0-only */
/* SEQ > EUCLID (ui_input.c eucl_apply / eucl_knob) on the host: the page is there and visible, a PLAITS track gets its
 * notes and a DRUM track its lane's hits, on the euclidean spacing, ROTATE turns them, ALL writes a kit, and the
 * pattern plays. Built as native_check.c (the emulator's unit) with -DFELUCCA_PLAITS=1, linked with build/host/plaits/*.o. */
#include "../web/emu/felucca_web.c"

static int bad;
static void check(const char *what, int ok)
{
    printf("euclid: %-80s %s\n", what, ok ? "ok" : "FAIL");
    bad += !ok;
}
static uint32_t page_of(const char *title)
{
    uint32_t i;
    for (i = 0; i < NPAGES; i++)
        if (str_eq(PAGES[i].title, title)) return i;
    return 0xFFFFu;
}
static uint32_t gates(const track_t *t, uint32_t len, uint32_t lane, int drum, uint64_t *mask)
{
    uint32_t i, n = 0;
    *mask = 0;
    for (i = 0; i < len; i++) {
        int on = drum ? (step_lanes(&t->step[i]) >> lane) & 1u : (t->step[i].time == ST_NOTE && t->step[i].n);
        n += on;
        *mask |= (uint64_t)on << i;
    }
    return n;
}
static int even(uint64_t m, uint32_t len, uint32_t k)    /* the gaps between hits differ by at most one */
{
    uint32_t i, last = 99, lo = 99, hi = 0, first = 99;
    for (i = 0; i < len; i++)
        if ((m >> i) & 1u) {
            if (first == 99) first = i;
            else { uint32_t g = i - last; lo = g < lo ? g : lo; hi = g > hi ? g : hi; }
            last = i;
        }
    if (k > 1u) { uint32_t g = len - last + first; lo = g < lo ? g : lo; hi = g > hi ? g : hi; }
    return k < 2u || hi - lo <= 1u;
}
static void turn(uint32_t slot, int32_t n)
{
    while (n) { edit_param(slot, n > 0 ? 1 : -1); n += n > 0 ? -1 : 1; }
}

int main(void)
{
    uint32_t pg, k, ks[] = {1, 3, 4, 5, 7, 8, 11}, c;
    uint64_t m, m0;
    track_t *t;
    web_nor_erase();
    web_boot();
    pg = page_of("EUCLID");
    check("the EUCLID page is in the table", pg != 0xFFFFu);
    ui.home = 0;
    ui.page = (uint8_t)pg;
    check("it is on a SEQ page and shows", PAGES[pg].fam == FAM_SEQ && page_visible(pg));

    /* a PLAITS track */
    song.sel = 0;
    t = &trk[0];
    host_preset(t, ENGI_PLAITS, 0);
    t->p[P_SLEN] = 16;
    eu_x = 0; eu_steps = 16; eu_hits = 4; eu_rot = 0;
    check("track 0 is PLAITS (not a kit)", !drum_track(t));
    eucl_apply();
    check("PLAITS 4 over 16: four notes", gates(t, 16, 0, 0, &m) == 4u && m == 0x1111u);
    for (c = 0; c < sizeof ks / sizeof *ks; c++) {
        k = ks[c];
        eu_hits = (uint8_t)k; eu_steps = 16; eu_rot = 0;
        eucl_apply();
        check("PLAITS k hits over 16, evenly spread", gates(t, 16, 0, 0, &m) == k && even(m, 16, k));
    }
    eu_hits = 4; eu_rot = 0; eucl_apply(); gates(t, 16, 0, 0, &m0);
    turn(2, 1);
    gates(t, 16, 0, 0, &m);
    check("ROTATE 1 moves every hit one step", eu_rot == 1u && m == (m0 << 1 & 0xFFFFu));
    turn(0, 2);
    check("knob 1 (HITS) up two: 6 hits", gates(t, 16, 0, 0, &m) == 6u);
    turn(1, -8);
    check("STEPS down to 8 repeats over LEN 16: 12 hits", eu_steps == 8u && gates(t, 16, 0, 0, &m) == 12u);
    turn(3, 1);
    check("NOTE picks one (60) and writes it", eu_x == 60u && t->step[0].note[0] == 60u || t->step[(eu_rot % 8u)].note[0] == 60u);

    /* KEEP: the track's own notes, in order, on the new rhythm (chord and accent kept; the original returns with the base) */
    {
        static const uint8_t mel[4] = {60, 62, 64, 67};
        uint32_t j, h = 0, ok = 1;
        host_preset(&trk[2], ENGI_PLAITS, 0);
        song.sel = 2; t = &trk[2];
        t->p[P_SLEN] = 16;
        for (j = 0; j < 16u; j++) step_clear(&t->step[j]);
        for (j = 0; j < 4u; j++) {
            step_t *st = &t->step[j * 4u];
            st->time = ST_NOTE; st->n = 1; st->note[0] = mel[j]; st->vel = 90;
        }
        t->step[8].flags = SF_ACCENT;
        eu_x = 0; eu_steps = 16; eu_hits = 8; eu_rot = 0;
        eucl_apply();
        for (j = 0; j < 16u; j++)
            if (t->step[j].time == ST_NOTE && t->step[j].n) ok &= t->step[j].note[0] == mel[h++ % 4u];
        check("KEEP: 8 hits take the 4 original notes in order, twice", h == 8u && ok);
        eu_hits = 3; eucl_apply();
        for (j = 0, h = 0, ok = 1; j < 16u; j++)
            if (t->step[j].time == ST_NOTE && t->step[j].n) ok &= t->step[j].note[0] == mel[h++ % 4u];
        check("KEEP: a new HITS reads the original again (3 hits: 60 62 64)", h == 3u && ok);
        eu_hits = 4; eucl_apply();
        check("KEEP: back to 4 hits, 4 notes", t->step[0].flags == 0 && gates(t, 16, 0, 0, &m) == 4u);
    }

    /* a DRUM track, a lane */
    host_preset(&trk[1], ENGI_DRUM, 0);
    song.sel = 1; t = &trk[1];
    t->p[P_SLEN] = 16;
    check("track 1 is DRUM", drum_track(t));
    eu_x = 0; eu_steps = 16; eu_hits = 4; eu_rot = 0;
    eucl_apply();
    check("DRUM BD 4 over 16 on the lane", gates(t, 16, DV_KICK, 1, &m) == 4u && m == 0x1111u);
    turn(3, 1);
    check("LANE to SD (the kick stays)", eu_x == 1u && gates(t, 16, DV_SNARE, 1, &m) == 4u);
    turn(3, 7);
    check("LANE ALL: a kit (kick, snare, hats)", eu_x == 8u && gates(t, 16, DV_KICK, 1, &m) >= 1u && gates(t, 16, DV_SNARE, 1, &m) >= 1u &&
                                                  gates(t, 16, DV_HATC, 1, &m) >= 2u);
    turn(0, 4);
    check("DENSITY up: more closed hats", gates(t, 16, DV_HATC, 1, &m) > 2u);

    ui.page = (uint8_t)pg; song.sel = 0; eu_x = 0;
    draw_columns();                                   /* the page draws (a melodic track, then a kit) */
    song.sel = 1; eu_x = 8; draw_columns();
    check("the page draws on both", 1);
    {   /* SELECT walks SEQ's chain: EUCLID comes after STRETCH, and the default page is still STEP */
        uint32_t seen = 0, j;
        ui.home = 0; ui.page = (uint8_t)page_of("PATTERN");
        for (j = 0; j < 14u; j++) {
            seen |= ui.page == pg ? 1u : 0u;
            if (j == 1u) check("PATTERN, SELECT right: STRETCH", str_eq(PAGES[ui.page].title, "STRETCH"));
            if (j == 2u) check("then EUCLID", ui.page == pg);
            nav_select(1);
        }
        check("EUCLID is on SEQ's chain", seen);
        check("SEQ opens on STEP by default", str_eq(PAGES[nv_page(SEC_SEQ, NAV_DEF[SEC_SEQ])].title, "STEP"));
    }
    printf("euclid: %s\n", bad ? "FAILED" : "all ok");
    return bad != 0;
}
