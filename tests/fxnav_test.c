/* SPDX-License-Identifier: GPL-3.0-only */
/* The FX section's chain (ui_lens.c CE_FX): the effects' settings and the sends' mixer per track, nothing else. */
#include "../web/emu/felucca_web.c"

static int bad;
static void check(const char *what, int ok)
{
    printf("fxnav: %-78s %s\n", what, ok ? "ok" : "FAIL");
    bad += !ok;
}
static uint32_t page_of(const char *title)
{
    uint32_t i;
    for (i = 0; i < NPAGES; i++)
        if (PAGES[i].fam == FAM_FX && str_eq(PAGES[i].title, title)) return i;
    return 0xFFFFu;
}

int main(void)
{
    static const char *const WANT[] = {"FX", "DIST", "AUTO PAN", "DLY", "DLY 2", "DLY 3", "REVERB", "REVERB 2", "CHORUS", "SLICER",
                                       "SL BUS", "SL BUS 2", "SL PITCH"};
    static const char *const GONE[] = {"BUSES", "MASTER", "PUNCH"};
    uint32_t i, j, n = 0;
    char seen[24] = {0};
    web_nor_erase();
    web_boot();
    ui.home = 0;
    ui.page = (uint8_t)page_of("FX");
    for (j = 0; j < 20u; j++) {                              /* SELECT right through the whole chain */
        for (i = 0; i < NELEM(WANT); i++)
            if (str_eq(PAGES[ui.page].title, WANT[i]) && PAGES[ui.page].fam == FAM_FX) seen[i] = 1;
        for (i = 0; i < NELEM(GONE); i++)
            check("a dropped page is never reached", !(PAGES[ui.page].fam == FAM_FX && str_eq(PAGES[ui.page].title, GONE[i])));
        nav_select(1);
    }
    for (i = 0; i < NELEM(WANT); i++) n += (uint32_t)seen[i];
    check("every effect page and the sends mixer are on the chain", n == NELEM(WANT));
    check("the chain ends on SL PITCH", str_eq(PAGES[ui.page].title, "SL PITCH"));
    for (i = 0; i < NELEM(GONE); i++)
        check("the dropped page is hidden", !page_visible(page_of(GONE[i])));
    ui.nmem[SEC_FX] = (uint8_t)(14u ^ NAV_DEF[SEC_FX]);      /* a saved memory of the old MASTER entry: no crash, a page of the chain */
    ui.page = (uint8_t)page_of("DIST");
    check("an old memory (MASTER) still lands on a page", nav_cur() < nav_ch(SEC_FX)->n);
    printf("fxnav: %s\n", bad ? "FAILED" : "all ok");
    return bad != 0;
}
