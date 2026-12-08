/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
 * Copyright (C) 2026 Juan Ignacio Antonucci (Juan Jiant) */
/* (JIANT 0.9.4) Three engines draw their own creature where every other engine draws its being (ui_being.c): EDIT's
 * SOUND (ui_lzedit.c graph_sound_lz, on the left) and HOME's BEING (ui_lzhome.c, large in the middle); DRUM-X's kit
 * on EDIT > KIT and SOUND 1..4 (the whole panel), the colony staying on KIT 2, KIT 3 and X-MOD. Line art only,
 * antialiased (ui_organic.c og_line), in the beings' thermal colours (bg_col: heat_col; GREY and MONO their greys),
 * from small point tables (int8) and the synthesis state the UI already reads; nothing in the audio path. Each moves
 * only with its sound: in silence it rests (its time runs with the level, as the beings').
 *   VOICE   (0.9.9, "Tracto vivo") the vocal tract, close (the mouth and the neck; the crown off the panel): the head's
 *           outline a faint ghost, the tract a glowing tube of two walls from the lips over the palate and the velum
 *           down the pharynx to the glottis, the trachea under it. The tongue (the tube's floor) takes its height from
 *           F1 and its front / back from F2 (the vowel sounding: sing_view's formants with WORDS on, VOWEL / VOWEL2 /
 *           TALK without), the jaw opens down (and forward) with F1, the lips round (o u w sh) or close (p b m), the
 *           lower lip on the teeth (f v), the tongue's tip, blade or body on the place of the consonant (sing.c
 *           PHON[].place), hot where it closes; the velum drops for m n ng and a branch to the nose opens. The voicing
 *           sends glottal pulses up the tube (each a bulge, through the nose with m n ng), shakes the vocal folds (a V
 *           opening and shutting) and sends sound waves out of the mouth (the nose); turbulence at the constriction for
 *           the frication (s sh f x, the bursts) and at the glottis for the aspiration (h, BREATH); a damped nod at each
 *           vowel's onset (WORDS off: a note's), a slow sway and breath with the level.
 *   ANIMAL  a creature between a bird, an insect and a mammal: its outline, legs, wing, antennae / ears / crest are
 *           the same points in the three (VX_AN), mixed by weights that glide (a metamorphosis, ~0.6 s) to the MODE's
 *           animal (CMOS WHSTL a bird, PULSE WING an insect, GLOTT a mammal), leaned by SIZE past its presets' sizes
 *           (smaller: towards the insect; larger: the mammal) and stirred by CHAOS. With the call (each voice's syllable envelope, CMOS's
 *           chirp gate, WHSTL's syrinx amplitude): the beak / jaw opens and the throat (syrinx, larynx) swells, the
 *           wings buzz at the pulse rate (PULSE, WING), the legs stridulate, the ribs breathe (GLOTT).
 *   DRUM-X  the kit as a colony of small beings with eyes and a mouth, standing as a drum kit does: the kick large in
 *           the middle (its core hot), the snare flat on its stand, the toms on little legs, the hi-hat two shells (CH
 *           together, OH the top one lifted, its mouth open), the crash on a long stem and the cowbell a small head (BELL),
 *           the clap two little ones clapping together, the rim (RS) a spark on the snare's edge. A hit squashes its
 *           being (springing back), shuts its eyes and opens its mouth in a shout, as hard as the hit (the lane's own
 *           envelope: its velocity, its accent; it recovers with the sound's DECAY): a GHOST a small squash, a FLAM two
 *           (its hit to come a shadow), a ratchet repeated squashes. On EDIT > KIT (EDIT 1) the sound last struck named
 *           over it; on SOUND 1..4 the sound edited lit and named; HOME's BEING for a DRUM track. KIT 2, KIT 3 and
 *           X-MOD keep the colony of 0.5 (ui_being.c graph_colony: a being per sound, in two rows).
 * (JIANT 0.9.6) Six more, ported from the approved mock-up (the family's): line art in the same thermal colours (the JIANT
 * palette: DRUM-X's ramp, the mock-up's; the others as the beings), each moving only with its sound, the bichos' face
 * (vx_face) and outline (vx_blob) shared with DRUM-X's beings:
 *   ANALOG  CÉLULA: a cell whose membrane (three isotherms) is two cycles of the oscillators (WAVE, MORPH, DETUNE, MIX,
 *           NOISE, INT) through the filter (CUT on the note, RES) and DRIVE, in polar form; spikes where DRIVE clips it, a
 *           ring at CUT glowing and spreading with RES, cilia with NOISE, the two oscillators orbiting at DETUNE's beat
 *   FM6     COLONIA: the six operators as bichos wired as the algorithm (FM6_CELL, fm6_routes: carriers on the output's
 *           floor, modulators above), each as large and hot as its LEVEL times its envelope now (the sounding notes'),
 *           its spikes its RATIO, pulses down the wires, FB a curled tail; on EDIT, on OPERATOR / OPERATOR 2 (the
 *           operator picked in the accent, DETUNE a shimmer) and HOME. OP ENV: the envelope, its bicho riding it
 *   WHEEL   TUBÍCOLAS: nine tube worms, one a drawbar, as tall as its level (the digits under them), their crowns as
 *           many tentacles as the harmonic; the rotor a current bending them (its real phase and speed), PERC the
 *           worm it strikes, CLICK bubbles, DUST motes
 *   NOISE   ENJAMBRE: a swarm of protozoa round a queen with a face: COLOR their walk (white jitter .. brown drift), FREQ
 *           their swirl and the ring they keep, PEAK how tight; DUST's impulses flare them; LFSR / META the register
 *           marching in columns, one a bit
 *   PHASE   CARACOL: a snail whose shell's chambers sit at the bent phase (WAVE / WAVE2 at DCW, crowding where it
 *           rushes), the foot's sole the wave, FB frays the spiral, SUB its outer whorl, the eyestalks pulling in on a
 *           note; the second line a little one following (RING a thread)
 *   LOFI    ORGANISMO DE CIRCUITO: a caterpillar whose two skins are the last 256 samples out (the scope's: nothing more
 *           from the audio), 8 segments the byte's bits (BYTE: the highest next to the head; the legs lift with their bit,
 *           the antennae the two lowest), lit by the wave's level elsewhere (FLOAT, PLS TRI SAW NOIS WRAM). (0.9.10, V1
 *           "DIP") CHIP sets how far it has turned into a chip, gliding there (~0.6 s): 8BIT / FULL the organism, 4BIT and
 *           STEP half way, 4B/2 nearly, 1BIT a DIP seen from above (back and belly the long edges, the back legs the top
 *           row of pins and the front ones the bottom row, each jutting with its bit, the rings the die's pads, the head
 *           folded into the notch with pin 1's dot, the wave two traces on the die), its skins stair-stepped to the bits.
 *           The other knobs: DUTY the rings' width, ALGO the formula's bits on the back (on the chip a ROM), WAV# the
 *           table as spines, CRUSH / GRIT a stutter (the drawing held 1..6 frames) and flat steps on the skin, VAR the
 *           segments scrambled, DECAY (STEP) the rings dimming as the 4-bit volume falls, MOTION the crawl's speed, VIB a
 *           wave and a shiver, FEEDBK two echoes of older samples, BEND the segments crowding to the head, MASK the
 *           picture torn in bands, LOOP the segments repeating and the tail curling; the FILTER: LP as it was, HP the
 *           insides gone and cilia growing with CUT, BP only the body's middle, COMB a double skin, a closed CUT blurring
 *           and swelling it, RES ringing contours and the peak's ring; DIST the skin clipped with spikes, MORPH the head's
 *           species
 * Each takes a rectangle (vx_draw: EDIT's left panel, HOME's middle, or a whole panel) and scales to it.
 * State: vxs (in the pool: no global of the RAM region moves). MENU > ANIM OFF: they rest. */
#define VX_POOL __attribute__((section(".pool")))
#define VX_CODE __attribute__((noinline))                 /* (each creature its own function: its size on its own) */
#define VX_NE 9                                          /* the creatures: VOICE ANIMAL DRUM-X ANALOG FM6 WHEEL NOISE PHASE LOFI */
#define VX_NSW 56                                        /* NOISE's swarm (the mock-up's 84: its cost) */
typedef struct { int32_t cx, cy, s; } vxf_t;            /* a unit (Q4: 16) -> Q4 px: c + u * s / 256 */
static struct {
    uint32_t tm[VX_NE], fr[VX_NE];                       /* each one's time (it runs with its sound), the frame it ran */
    int32_t en[VX_NE];                                   /* its level now (0..256) */
    uint32_t mt[VX_NE], ms[VX_NE];                       /* (0.9.6) the mock-up's time (Q8 frames, 30 a second: with the sound), ms */
    uint32_t nage[VX_NE], nms[VX_NE];                    /* .. the newest note seen (voice_t.age), when it came (fm1_ms) */
    int16_t wv[256];                                     /* ANALOG's / PHASE's two cycles; LOFI's last 256 samples out (Q12) */
    int16_t sw[VX_NSW][5];                               /* NOISE: the swarm (x y vx vy Q8 units, its flare Q8) */
    uint32_t rs, swt;                                    /* .. its random state, the mock-up frames it has run */
    uint32_t rph[2], bub[9], fhold;                      /* WHEEL: the rotors as last seen sounding, CLICK's bubbles; OP ENV's hold */
    int16_t bd[8];                                       /* LOFI: the byte's bits, slewed (0..256) */
    uint32_t crawl, cmt;                                 /* .. its crawl (16-bit turns), the time it was taken at */
    int16_t lm;                                          /* .. (0.9.10) the morph to the chip (Q8, gliding to CHIP's; -1 unset) */
    uint8_t lst;                                         /* .. the mock-up frame its samples were last taken (the stutter) */
    int16_t dal, frel;                                   /* lines drawn this much fainter (256 - alpha); OP ENV: the release from */
    int16_t art[11];                                     /* VOICE: the articulation, slewed (vx_voice) */
    int16_t js, jc, hs, hc, hk;                          /* .. the jaw's turn (sin, cos Q15) about the condyle; the head's
                                                          * about the neck (the nod and the sway), its breath (Q15, - 1) */
    int32_t nod, nodv;                                   /* .. the nod (Q15 rad) and its speed: a damped spring, struck at a
                                                          * vowel's onset (WORDS off: a note's) */
    uint32_t vmt, vph;                                   /* .. the mock-up's frames it has stepped; the sway's / breath's phase */
    uint16_t pw[2][4];                                   /* .. the glottal pulses (how far up the tract, Q16; 0 none), the
                                                          * waves leaving (their radius, Q4 units; 0 none) */
    uint8_t wh[4], pwn[2], pwi[2], pwk[2], vow;          /* .. the waves' heat; the pulses' / waves' nose bits, the next slot
                                                          * of each, the frames since the last; a vowel (1), its onset to come (2) */
    int16_t w[3];                                        /* ANIMAL: bird insect mammal weights (0..256) */
    uint8_t age[8], last;                                /* DRUM-X: each lane's age seen; the lane struck last */
    uint32_t hitm[8], tl[8], kms;                        /* .. its last hit (fm1_ms), its being's time; the ms drawn */
    uint8_t kc;                                          /* .. drawing it (its colours: vx_col) */
    uint8_t init;
} vxs VX_POOL;

/* DRUM-X's beings in the thermal ramp of the mock-up the kit was chosen from (cyan blue violet red orange yellow white:
 * the 0.6's, the JIANT palette); every other palette as the beings (bg_col) */
static const uint8_t VK_HP[8] = {0, 26, 51, 82, 118, 154, 200, 255};
static const uint16_t VK_HC[8] = {0x13D4u, 0x2DFCu, 0x4B5Fu, 0x8B7Fu, 0xFA49u, 0xFC43u, 0xFE87u, 0xFFFFu};
static uint16_t vx_col(int32_t h)
{
    uint32_t k = 0;
    if (h < -1)                                          /* (0.9.6: -2 the theme's: the operator picked, the mock-up's) */
        return T_THEME;
    if (h < 0)                                           /* (a muted sound: dim, as the colony's) */
        return ux.mono || settings.palette == UI_BW_INDEX ? ux_gray(ux_luma(T_DIM) >> 3) : T_DIM;
    h = clamp(h, 0, 255);
    if (!vxs.kc || settings.palette != UI_JIANT_INDEX)
        return bg_col(h);
    while (k < 6u && h > VK_HP[k + 1u]) k++;
    return ux_mix(VK_HC[k], VK_HC[k + 1u], (h - VK_HP[k]) * 100 / (VK_HP[k + 1u] - VK_HP[k]));
}
/* (0.9.7) HOME's beings (ui_lzhome.c, variant A): the same ramp on JIANT, every other palette as the beings (bg_col) */
static uint16_t vk_heat(int32_t h)
{
    uint32_t k = 0;
    h = clamp(h, 0, 255);
    if (settings.palette != UI_JIANT_INDEX)
        return bg_col(h);
    while (k < 6u && h > VK_HP[k + 1u]) k++;
    return ux_mix(VK_HC[k], VK_HC[k + 1u], (h - VK_HP[k]) * 100 / (VK_HP[k + 1u] - VK_HP[k]));
}
static void vx_line(const vxf_t *f, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t h)
{
    int32_t X0 = f->cx + ((x0 * f->s) >> 8), Y0 = f->cy + ((y0 * f->s) >> 8);
    int32_t X1 = f->cx + ((x1 * f->s) >> 8), Y1 = f->cy + ((y1 * f->s) >> 8);
    og_line_a(X0, Y0, X1, Y1, vx_col(h), 256 - vxs.dal);
}
/* a smooth curve through n points (Q4 units, x y pairs): quadratic arcs from midpoint to midpoint, each point their
 * control; closed or open (from the first point to the last). vx_bez: its 1 + 3 e points into o (e: its arcs, returned) */
static uint32_t vx_bez(const int32_t *p, uint32_t n, int closed, int32_t *o)
{
    uint32_t i, k, e = closed ? n : n - 1u;
    for (i = 0; i < e; i++, o += 6) {
        const int32_t *a = &p[2u * (i ? i - 1u : (closed ? n - 1u : 0u))], *b = &p[2u * i], *c = &p[2u * ((i + 1u) % n)];
        int32_t x0 = (a[0] + b[0]) / 2, y0 = (a[1] + b[1]) / 2, x1 = (b[0] + c[0]) / 2, y1 = (b[1] + c[1]) / 2;
        if (!closed && i == 0u) { x0 = b[0]; y0 = b[1]; }
        if (!closed && i + 1u == e) { x1 = c[0]; y1 = c[1]; }
        if (i == 0u) { o[0] = x0; o[1] = y0; }
        for (k = 1; k <= 3u; k++) {
            int32_t t = (int32_t)k * 85, u = 256 - t;   /* (t / 256: thirds) */
            o[2u * k] = k == 3u ? x1 : (u * u * x0 + 2 * u * t * b[0] + t * t * x1) >> 16;
            o[2u * k + 1u] = k == 3u ? y1 : (u * u * y0 + 2 * u * t * b[1] + t * t * y1) >> 16;
        }
    }
    return e;
}
static void vx_curve(const vxf_t *f, const int32_t *p, uint32_t n, int closed, int32_t h)
{
    int32_t o[2 * 49];                                   /* (16 points closed at most) */
    uint32_t i, e = 3u * vx_bez(p, n, closed, o);
    for (i = 0; i < e; i++)
        vx_line(f, o[2u * i], o[2u * i + 1u], o[2u * i + 2u], o[2u * i + 3u], h);
}
/* an ellipse (Q4 units), n sides, its top at angle a0 .. a1 (16-bit turns) */
static void vx_arc(const vxf_t *f, int32_t cx, int32_t cy, int32_t rx, int32_t ry, uint32_t a0, uint32_t a1, uint32_t n,
                   int32_t h)
{
    uint32_t i;
    int32_t px = 0, py = 0;
    for (i = 0; i <= n; i++) {
        uint32_t a = a0 + (uint32_t)(((uint64_t)(a1 - a0) * i) / n);
        int32_t x = cx + ((rx * og_cos(a)) >> 15), y = cy + ((ry * og_sin(a)) >> 15);
        if (i) vx_line(f, px, py, x, y, h);
        px = x;
        py = y;
    }
}
static uint32_t vx_rnd(uint32_t *r) { *r ^= *r << 13; *r ^= *r >> 17; *r ^= *r << 5; return *r; }
/* the level of track t now (0..256: its part's peak, slewed: a hit at once, a quick fall), k: which drawing; its time
 * runs with it (once a frame) */
static int32_t vx_level(const track_t *t, uint32_t k, int32_t en_home)
{
    uint32_t dt = ui.frame - vxs.fr[k], dm = fm1_ms - vxs.ms[k];
    int32_t v;
    if (!dt)
        return vxs.en[k];
    if (dt > 8u) dt = 8u;
    vxs.fr[k] = ui.frame;
    vxs.ms[k] = fm1_ms;
    if (dm > 100u) dm = 100u;                            /* (a pause: no jump) */
    if (vxs.en[k])                                       /* (0.9.6) the mock-up's time: 30 frames a second while it sounds */
        vxs.mt[k] += dm * 7680u / 1000u;
    if (ui_prefs & PREF_ANIM_OFF)
        return vxs.en[k] = 0;                            /* (ANIM OFF: at rest) */
    if (en_home >= 0)
        v = en_home;                                     /* (HOME: its own, eco_step's) */
    else {
        v = ((track_t *)t)->peak * 256 / 7000;
        ((track_t *)t)->peak = 0;
        v = v > 256 ? 256 : v;
        v = v > vxs.en[k] ? v : vxs.en[k] + (v - vxs.en[k] - 2) / 3;
    }
    v = v > 4 ? v : 0;                                   /* (HOME's level rests a little above 0: silence) */
    vxs.en[k] = v;
    if (v)
        vxs.tm[k] += dt * (uint32_t)(120 + v * 4);
    return v;
}

static uint32_t vx_age(const track_t *t, uint32_t k, int32_t *note);

/* ------------------------------------------------------------------------------------------------ DRUM-X --- */
/* the kit as a colony of small beings (units ~124 x 90: x right, y down, the floor at 40), each drum one with eyes and
 * a mouth: the kick large in the middle, the snare flat on its stand, the toms on little legs, the hi-hat two shells,
 * the crash on a long stem, the cowbell a small head over the kick, the clap two little ones clapping */
enum { VK_KICK, VK_SNARE, VK_CLAP, VK_HATC, VK_HATO, VK_TOM, VK_RIM, VK_BELL };
/* 256 * 2^(-ms / half), Q8 (the squash's fall) */
static int32_t vx_fall(uint32_t ms, uint32_t half)
{
    uint32_t n = ms / half;
    int32_t v;
    if (n > 8u) return 0;
    v = 256 >> n;
    return v - (int32_t)((uint32_t)v * (ms % half) / (2u * half));
}
/* a being's outline (ui_being.c bg_outline's, its lobes 3, the spikes' sharpness 4), squashed: at (x, y), radius r
 * (Q4 units), x stretched by ax / 256, then scaled sx sy / 256 about x and its foot (by: y's place after the squash) */
typedef struct { int32_t x, y, by, ax, sx, sy, sp, len, wob, rip, lob, shp; } vxb_t;   /* (0.9.6: lob lobes, shp 4 or 1) */
static void vx_blob(const vxf_t *f, const vxb_t *b, int32_t r, int outer, uint32_t t, uint32_t nv, int32_t h)
{
    uint32_t i, lb = (uint32_t)b->lob;
    int32_t px = 0, py = 0;
    for (i = 0; i <= nv; i++) {
        uint32_t th = (i % nv) * 65536u / nv;
        int32_t rr = r + ((((r * b->wob) >> 8) * ((9175 * og_sin(lb * th + t) + 3932 * og_sin((lb + 2u) * th - 2u * t)) >> 15)) >> 15), x, y;
        if (outer) {
            int32_t c2 = og_sin(((uint32_t)b->sp * th >> 1) + 0x4000u), p = c2 > 0 ? c2 : 0;
            if (b->shp > 1) {
                p = (p * p) >> 15;
                p = (p * p) >> 15;                       /* (c2^4) */
            }
            rr += (((((r * b->len) >> 8) * p) >> 15) * 26) >> 4;
            rr += ((((r * b->rip) >> 8) * og_sin(th * 18u + 3u * t)) >> 15) / 14;
        }
        x = b->x + (((((rr * og_cos(th)) >> 15) * b->ax) >> 8) * b->sx >> 8);
        y = b->by + ((((rr * og_sin(th)) >> 15) * b->sy) >> 8);
        if (i) vx_line(f, px, py, x, y, h);
        px = x;
        py = y;
    }
}
/* a small dot at (x, y) (Q4 units), radius r (Q4 px: under 1.5 px a 2 x 2 dot) */
static void vx_dot(const vxf_t *f, int32_t x, int32_t y, int32_t r, int32_t h)
{
    uint16_t c = vx_col(h);
    int32_t X = f->cx + ((x * f->s) >> 8), Y = f->cy + ((y * f->s) >> 8);
    if (r >= 32) {
        og_node(X, Y, r >> 4, c);
        return;
    }
    X = (X - 8) >> 4;
    Y = (Y - 8) >> 4;
    for (r = 0; r < 4; r++)
        og_plot(X + (r & 1), Y + (r >> 1), c, 256);
}
/* the bichos' face (DRUM-X's beings, the 0.9.6 creatures): two eyes ex either side of x at ey (shut: short lines,
 * else dots of er Q4 px), the mouth at my: a line mw either side, or open (mo) an ellipse mx wide; their heats */
static void vx_face(const vxf_t *f, int32_t x, int32_t ey, int32_t ex, int32_t er, int shut, int32_t my, int32_t mw,
                    int32_t mo, int32_t mx, int32_t he, int32_t hm, int32_t hl)
{
    int32_t k;
    for (k = -1; k <= 1; k += 2) {
        if (shut)
            vx_line(f, x + k * ex - 22, ey, x + k * ex + 22, ey, he);
        else
            vx_dot(f, x + k * ex, ey, er, he);
    }
    if (mo)
        vx_arc(f, x, my + mo / 2, mx, mo, 0, 65536u, 12, hm);
    else
        vx_line(f, x - mw, my, x + mw, my, hl);
}
/* .. as the mock-up's bface: at (x, y) for a body of radius r (Q4 units), m its shout (0..256), shut its eyes; hot
 * warms the mouth (0..256) */
static void vx_bface(const vxf_t *f, int32_t x, int32_t y, int32_t r, int32_t m, int shut, int32_t hot)
{
    int32_t ey = y - r / 10, mo = clamp(m, 0, 256) * r * 42 / 25600, er = ((r * f->s) >> 8) / 10;
    vx_face(f, x, ey, r * 36 / 100, er, shut, mo > 8 ? ey + r * 36 / 100 : ey + r * 34 / 100, r * 14 / 100,
            mo > 8 ? mo : 0, r * 16 / 100 + mo * 22 / 100, 243, 205 + hot / 5, 154);
}
/* a drum's being at (x, y), rx x ry (Q4 units): e its hit now (0..256: the lane's envelope), age since it (ms), t its
 * time (it runs with the sound), sp its spikes, len their length, legs (Q4 units, 0: none); lit 1 the sound edited, -1
 * muted. Struck it squashes (springing back with the hit's age), shuts its eyes and shouts (the mouth open) */
static void vx_bug(const vxf_t *f, int32_t x, int32_t y, int32_t rx, int32_t ry, int32_t e, uint32_t age, uint32_t t,
                   int32_t sp, int32_t len, int32_t legs, int32_t lit)
{
    vxb_t b;
    int32_t sq = e ? (((e * og_cos(age * 229u)) >> 15) * vx_fall(age, 115u)) >> 8 : 0;   /* (22 rad/s, e^-6t) */
    int32_t k, ey, ex, mo, hb = lit > 0 ? 50 : 0, ho = lit < 0 ? -1 : 41 + e * 77 / 256 + hb;
    int32_t hi = lit < 0 ? -1 : 92 + e * 90 / 256 + hb, he = lit < 0 ? -1 : 243;
    uint32_t nv = (uint32_t)clamp(((rx + ry) * f->s >> 12) * 2, 20, 64);
    if (nv < (uint32_t)sp * 3u) nv = (uint32_t)sp * 3u;
    if (sys_load) nv = nv * (sys_load == LOAD_ECO ? 1u : 2u) / (sys_load == LOAD_ECO ? 2u : 3u);   /* (LITE, ECO) */
    b.x = x;
    b.y = y;
    b.sx = 256 + sq * 90 / 256;
    b.sy = 256 - sq * 102 / 256;
    b.by = y + ry * (256 - b.sy) / 256;
    b.ax = rx * 256 / ry;
    b.sp = sp;
    b.len = len + e * 60 / 256;
    b.wob = 40 + e * 120 / 256;
    b.rip = e * 100 / 256;
    b.lob = 3;
    b.shp = 4;
    if (legs)
        for (k = -1; k <= 1; k += 2) {
            int32_t x1 = x + k * rx * 7 / 10, y1 = y + ry + legs * 6 / 10;
            vx_line(f, x + k * rx / 2, y + ry * 7 / 10, x1, y1, lit < 0 ? -1 : 56 + hb);
            vx_line(f, x1, y1, x + k * rx * 6 / 10, y + ry + legs, lit < 0 ? -1 : 56 + hb);
        }
    vx_blob(f, &b, ry, 1, t, nv, ho);                    /* the membrane (cold), the core */
    vx_blob(f, &b, ry * 66 / 100, 0, t, nv * 2u / 3u, hi);
    ey = b.by - ry * 15 * b.sy / 25600;
    ex = rx * 32 * b.sx / 25600;
    mo = e * ry * 4 / 2560;                              /* the eyes shut on a hard hit; the mouth a shout as loud as it */
    vx_face(f, x, ey, ex, ((ry * 12 / 100 * f->s) >> 12) << 4, e > 90, mo > 6 ? ey + ry * 32 * b.sy / 25600 : ey + ry * 3 / 10,
            ry * 15 / 100, mo > 6 ? mo : 0, ry * 18 / 100 + mo / 5, he, 205, lit < 0 ? -1 : 154);
}
/* the kit at (cx, cy) Q4 px, s: a unit's px (Q8); sel: the sound edited (lit), -1 none */
static void vx_kit(const track_t *t, int32_t cx, int32_t cy, int32_t s, int32_t en_home, int32_t sel)
{
    vxf_t f = {cx, cy, s};
    drum_lane_t *K = drum_kit_of(t);
    int32_t e[8], lt[8], en = vx_level(t, 2, en_home), i, k;
    uint32_t ag[8], now = fm1_ms, dt = now - vxs.kms;
    if (dt > 100u) dt = 100u;                            /* (a pause: no jump) */
    vxs.kms = now;
    vxs.kc = 1;
    for (i = 0; i < 8; i++) {                            /* each lane's hit now: its envelope (velocity, accent, decay) */
        int32_t a = K ? K[i].age : 255;
        lt[i] = dx_lane_muted((uint32_t)i) ? -1 : i == sel;
        e[i] = K && K[i].x.live && lt[i] >= 0 && !(ui_prefs & PREF_ANIM_OFF) ? clamp(K[i].x.ea >> 22, 0, 256) : 0;
        if (K && K[i].dm == 2u) e[i] = e[i] * 2 / 3;   /* (GHOST: a small squash) */
        if (K && a < vxs.age[i] && e[i]) {               /* a new hit (a FLAM's two, a ratchet's each) */
            vxs.hitm[i] = now;
            vxs.last = (uint8_t)i;
        }
        vxs.age[i] = (uint8_t)a;
        ag[i] = now - vxs.hitm[i] < 4000u ? now - vxs.hitm[i] : 4000u;
        if (en || e[i])                                  /* (its time runs with the sound: in silence it rests) */
            vxs.tl[i] += dt * (uint32_t)(60 * 256 + e[i] * 300) * 30u / 256000u;
    }
    vx_line(&f, -60 * 16, 40 * 16, 60 * 16, 40 * 16, 26);   /* the floor */
    /* the crash (BELL) on its stem */
    vx_line(&f, 46 * 16, -24 * 16, 48 * 16, 40 * 16, 41);
    vx_bug(&f, 44 * 16, -30 * 16, 16 * 16, 4 * 16, e[VK_BELL], ag[VK_BELL], vxs.tl[VK_BELL] + 3000u, 9, 40, 0, lt[VK_BELL]);
    /* the hi-hat: two shells on their stand, the top one lifting (OH: its mouth open), together on CH */
    {
        int32_t op = e[VK_HATO] > 5 ? 48 + e[VK_HATO] * 80 / 256 : e[VK_HATC] > 5 ? 0 : 24;
        vx_line(&f, -52 * 16, -2 * 16, -52 * 16, 40 * 16, 41);
        vx_bug(&f, -52 * 16, 0, 12 * 16, 54, e[VK_HATC] * 3 / 5, ag[VK_HATC], vxs.tl[VK_HATC], 12, 10, 0, lt[VK_HATC]);
        vx_bug(&f, -52 * 16, -5 * 16 - op, 12 * 16, 54, e[VK_HATC] > e[VK_HATO] ? e[VK_HATC] : e[VK_HATO],
               ag[VK_HATC] < ag[VK_HATO] ? ag[VK_HATC] : ag[VK_HATO], vxs.tl[VK_HATO] + 900u, 12, 10, 0,
               lt[VK_HATO] < 0 && lt[VK_HATC] < 0 ? -1 : lt[VK_HATO] > 0 || lt[VK_HATC] > 0);
    }
    /* the toms (TOM): two on little legs over the kick, the floor tom on longer ones */
    vx_bug(&f, -15 * 16, -14 * 16, 9 * 16, 7 * 16, e[VK_TOM], ag[VK_TOM], vxs.tl[VK_TOM] + 200u, 5, 20, 6 * 16, lt[VK_TOM]);
    vx_bug(&f, 15 * 16, -14 * 16, 9 * 16, 7 * 16, e[VK_TOM] * 3 / 4, ag[VK_TOM] + 30u, vxs.tl[VK_TOM] + 400u, 5, 20, 6 * 16, lt[VK_TOM]);
    vx_bug(&f, 40 * 16, 18 * 16, 11 * 16, 10 * 16, e[VK_TOM] / 2, ag[VK_TOM] + 60u, vxs.tl[VK_TOM] + 600u, 5, 20, 12 * 16, lt[VK_TOM]);
    /* the kick, large in the middle; the snare flat on its stand */
    vx_bug(&f, 0, 16 * 16, 22 * 16, 20 * 16, e[VK_KICK], ag[VK_KICK], vxs.tl[VK_KICK] + 1000u, 4, 14, 4 * 16, lt[VK_KICK]);
    vx_bug(&f, -34 * 16, 10 * 16, 13 * 16, 6 * 16, e[VK_SNARE], ag[VK_SNARE], vxs.tl[VK_SNARE] + 1400u, 14, 12, 22 * 16, lt[VK_SNARE]);
    /* the rim (RS): a spark on the snare's edge, its rays turning as it rings */
    if (e[VK_RIM] > 5 || lt[VK_RIM] > 0)
        for (k = 0; k < 6; k++) {
            uint32_t a = (uint32_t)k * 10923u + ag[VK_RIM] * 63u;
            int32_t r1 = 3 * 16 + e[VK_RIM] * 4 * 16 / 256;
            vx_line(&f, -47 * 16 + ((32 * og_cos(a)) >> 15), 8 * 16 + ((32 * og_sin(a)) >> 15), -47 * 16 + ((r1 * og_cos(a)) >> 15),
                    8 * 16 + ((r1 * og_sin(a)) >> 15), 154 + e[VK_RIM] * 102 / 256);
        }
    og_node(cx + ((-47 * 16 * s) >> 8), cy + ((8 * 16 * s) >> 8), 1, vx_col(lt[VK_RIM] < 0 ? -1 : 102 + e[VK_RIM] * 154 / 256));
    /* the cowbell (BELL): a small head over the kick */
    vx_bug(&f, 0, -30 * 16, 6 * 16, 5 * 16, e[VK_BELL], ag[VK_BELL], vxs.tl[VK_BELL] + 1800u, 3, 30, 0, lt[VK_BELL]);
    /* the clap: two little ones, apart, clapping together */
    {
        int32_t g = 8 * 16 - e[VK_CLAP] * 6 * 16 / 256;
        vx_bug(&f, -27 * 16 - g, -33 * 16, 4 * 16, 4 * 16, e[VK_CLAP], ag[VK_CLAP], vxs.tl[VK_CLAP] + 2200u, 5, 20, 0, lt[VK_CLAP]);
        vx_bug(&f, -27 * 16 + g, -33 * 16, 4 * 16, 4 * 16, e[VK_CLAP], ag[VK_CLAP], vxs.tl[VK_CLAP] + 2600u, 5, 20, 0, lt[VK_CLAP]);
    }
    /* a FLAM's hit to come: the being's shadow, doubled */
    for (i = 1; i < 8; i++)
        if (K && K[i].fl) {
            static const int8_t PX[8] = {0, -34, -27, -52, -52, -15, -47, 44}, PY[8] = {16, 10, -33, 0, -8, -14, 8, -30};
            vx_arc(&f, PX[i] * 16 + 2 * 16, PY[i] * 16 + 16, 6 * 16, 3 * 16, 0, 65536u, 12, 64);
        }
    vxs.kc = 0;
}

/* ============================================================================ (0.9.6) the mock-up's family === */
/* the mock-up's frame (uFrame): its unit space 124 x 94 fitted in the rectangle A (x y w h px), k / 100 larger, lifted
 * dy (Q4 units) */
static vxf_t vx_uf(const int32_t *A, int32_t k, int32_t dy)
{
    vxf_t f;
    int32_t a = A[2] * 256 / 124, b = A[3] * 256 / 94;
    f.s = (a < b ? a : b) * k / 100;
    f.cx = (A[0] * 2 + A[2]) * 8;
    f.cy = (A[1] * 2 + A[3]) * 8 - ((dy * f.s) >> 8);
    return f;
}
/* the angle (16-bit turns) of t * r radians, t the mock-up's frames (mt, Q8), r = r1000 / 1000 */
static uint32_t vx_ang(uint32_t mt, int32_t r1000)
{
    return mt * (uint32_t)r1000 * 2670u >> 16;          /* (mod 2^32: an angle's 16 bits exact) */
}
static int32_t vx_hash(uint32_t n) { n = (n ^ 61u) ^ (n >> 16); n *= 9u; n ^= n >> 4; n *= 668265261u; return (int32_t)((n ^ (n >> 15)) & 255u); }
/* the squash of a hit (Q8): e (0..256) at age ms (22 rad/s, e^-6t) */
static int32_t vx_sq(int32_t e, uint32_t age)
{
    return (((e * og_cos(age * 229u)) >> 15) * vx_fall(age, 115u)) >> 8;
}
/* ms since track t's newest note (k: which creature saw it; 4000 at most); *note: that note */
static uint32_t vx_age(const track_t *t, uint32_t k, int32_t *note)
{
    uint32_t i, a = 0, n = 60;
    for (i = 0; i < NVOICE; i++)
        if (t->v[i].active && t->v[i].age > a) { a = t->v[i].age; n = t->v[i].note; }
    if (a > vxs.nage[k])
        vxs.nms[k] = fm1_ms;
    vxs.nage[k] = a;
    if (note) *note = (int32_t)n;
    return fm1_ms - vxs.nms[k] < 4000u ? fm1_ms - vxs.nms[k] : 4000u;
}
/* a line between two points in polar form about c (cx cy, x y scales / 256): angles (16-bit turns), radii (Q4 units) */
static void vx_pl(const vxf_t *f, const int32_t *c, uint32_t a0, int32_t r0, uint32_t a1, int32_t r1, int32_t h)
{
    vx_line(f, c[0] + (((og_cos(a0) * r0) >> 15) * c[2] >> 8), c[1] + (((og_sin(a0) * r0) >> 15) * c[3] >> 8),
            c[0] + (((og_cos(a1) * r1) >> 15) * c[2] >> 8), c[1] + (((og_sin(a1) * r1) >> 15) * c[3] >> 8), h);
}
/* a ring (Q4 units), its sides as many as its size asks */
static void vx_ring(const vxf_t *f, int32_t x, int32_t y, int32_t rx, int32_t ry, int32_t h)
{
    uint32_t n = (uint32_t)clamp(((rx + ry) * f->s) >> 12, 8, 28);
    vx_arc(f, x, y, rx, ry, 0, 65536u, n, h);
}
/* a bicho's body (isoU): its outer outline (the spikes) of radius r, its inner one ri (0: none); g its features (spikes,
 * their length, wobble, ripple, lobes, sharpness, x stretch) and its place (x, by, squashed sx sy about it) */
static void vx_body(const vxf_t *f, const vxb_t *g, int32_t r, int32_t ri, uint32_t t, int32_t ho, int32_t hi, uint32_t no, uint32_t ni)
{
    if (sys_load) {                                      /* (LITE, ECO) */
        no = no * (sys_load == LOAD_ECO ? 1u : 2u) / (sys_load == LOAD_ECO ? 2u : 3u);
        ni = ni * (sys_load == LOAD_ECO ? 1u : 2u) / (sys_load == LOAD_ECO ? 2u : 3u);
    }
    vx_blob(f, g, r, 1, t, no, ho);
    if (ri) vx_blob(f, g, ri, 0, t, ni, hi);
}
/* text s centred on (x, its capitals' top y) Q4 px */
static void vx_text(int32_t x, int32_t y, const char *s, uint16_t c)
{
    cv_text((x >> 4) - text_w(&AF_X, s) / 2, (y >> 4) - AF_X_CAP_Y, &AF_X, s, c);
}

/* ------------------------------------------------------------------------------------------- ANALOG --- */
/* 2^(l / 256), Q12 */
static int32_t vx_x2(int32_t l)
{
    int32_t i = l >> 8, f = l & 255, m = 4096 + ((f * (2690 + ((f * 1407) >> 8))) >> 8);
    return i >= 0 ? m << i : i > -31 ? m >> -i : 0;
}
/* a wave of ANALOG's at phase q (16 bit): SAW SQR TRI SIN */
static int32_t vx_anb(uint32_t w, uint32_t q)
{
    q &= 65535u;
    w &= 3u;
    return w == 0u ? 32767 - (int32_t)q : w == 1u ? (q < 32768u ? 32767 : -32767) :
           w == 2u ? (q < 32768u ? (int32_t)q * 2 - 32768 : 98303 - (int32_t)q * 2) : og_sin(q);
}
/* two cycles (64 samples each) of ANALOG's oscillators, noise, the filter (CUT on the note, the envelope opening it a
 * little, RES) and DRIVE (tanh), as the mock-up's anTick: into vxs.wv, normalised (Q12) */
static VX_CODE void vx_an_wave(const track_t *t, int32_t en, uint32_t mt, int32_t note)
{
    const int16_t *p = t->p;
    uint32_t w = (uint32_t)p[P_E0] & 7u, i, rep, r = 4096, rs = (mt >> 8) * 2654435761u + 1u;
    int32_t det = p[P_E1], mix = (p[P_E2] * 516 >> 8), nz = (p[P_E3] * 361 >> 8), mo = clamp(t->mo_cur / 127, 0, 256), k;
    int32_t pos = (int32_t)w * 256 + mo * 3, fr = pos & 255, i0 = pos >> 8, g, a1, a2, a3, ic1 = 0, ic2 = 0, mx = 1, dg;
    int32_t r5 = 256 + det * 2022 / 127 * (256 - mo / 2) / 256 + mo * 3, d3 = det * 218 * (256 + 4 * mo) >> 8;
    uint32_t dr = mt * (uint32_t)det * 2642u >> 16, inc2, wd;
    for (k = p[P_E7]; k > 0; k--) r = (r * 4340u) >> 12;   /* INT: osc 2 semitones away, DETUNE cents */
    for (k = p[P_E7]; k < 0; k++) r = (r * 3866u) >> 12;
    r += r * (uint32_t)det / 1200u;
    inc2 = 1024u * r >> 12;
    wd = (uint32_t)(32768 - (mo * 27525 >> 8) - ((og_sin(vx_ang(mt, 50)) * 3932) >> 15));   /* PWM's width */
    g = vx_x2(-992 - 1536 + ((p[P_E4] * 4851) >> 8) - (note - 69) * 256 / 12 + (en * 82 >> 8));   /* CUT / the note / 64 */
    g = clamp(g, 4, 1843);
    g = (g * 12868) >> 12;                               /* (tan (pi fc)) */
    g = clamp(g + (((((g * g) >> 12) * g) >> 12) / 3), 1, 12288);
    k = 8192 - (p[P_E5] * 16017 >> 8);
    a1 = (4096 * 4096) / (4096 + ((g * (g + k)) >> 12));
    a2 = (g * a1) >> 12;
    a3 = (g * a2) >> 12;
    dg = 256 + (p[P_E6] * 3612 >> 8);
    for (rep = 0; rep < 2u; rep++)                       /* (a cycle for the filter to settle, then the two) */
        for (i = rep ? 0u : 64u; i < 128u; i++) {
            uint32_t P = i * 1024u, q = P & 65535u, q2 = (i * inc2 + dr) & 65535u;
            int32_t s, v1, v2, v3, u;
            if (w < 4u) {
                int32_t x1 = (vx_anb((uint32_t)i0, q) * (256 - fr) + vx_anb((uint32_t)i0 + 1u, q) * fr) >> 8;
                int32_t x2 = (vx_anb((uint32_t)i0, q2) * (256 - fr) + vx_anb((uint32_t)i0 + 1u, q2) * fr) >> 8;
                s = (x1 * (256 - mix / 2) + x2 * (mix / 2)) >> 8;
            } else if (w == 4u)
                s = ((q < wd ? 32767 : -32767) * (256 - mix / 2) + (q2 < wd ? 32767 : -32767) * (mix / 2)) >> 8;
            else if (w == 5u)
                s = (vx_anb(0, q) * (256 - mix) + vx_anb(0, (q * (uint32_t)r5) >> 8) * mix) >> 8;
            else if (w == 6u)
                s = (vx_anb(0, q) * (256 - mix) + ((vx_anb(0, q) * og_sin((P * (uint32_t)r5) >> 8)) >> 15) * mix) >> 8;
            else
                s = (vx_anb(0, P) + vx_anb(0, P + (((P >> 4) * (uint32_t)d3) >> 12) + dr) +
                     vx_anb(0, P - (((P >> 4) * (uint32_t)d3) >> 12) - dr * 13u / 10u)) / 3;
            rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5;
            s = (s + ((((int32_t)(rs >> 16) - 32768) * nz) >> 7)) >> 3;   /* (NOISE) Q12 */
            v3 = s - ic2;
            v1 = (a1 * ic1 + a2 * v3) >> 12;
            v2 = ic2 + ((a2 * ic1 + a3 * v3) >> 12);
            ic1 = clamp(2 * v1 - ic1, -150000, 150000);
            ic2 = clamp(2 * v2 - ic2, -150000, 150000);
            if (!rep) continue;
            u = clamp(((v2 * dg) >> 8) >> 4, -768, 768);   /* DRIVE: tanh, Q8 */
            u = u * (1769472 + u * u) / (1769472 + 9 * u * u);
            vxs.wv[i] = (int16_t)(u << 4);
            mx = u << 4 > mx ? u << 4 : -(u << 4) > mx ? -(u << 4) : mx;
        }
    if (mx > 205)
        for (i = 0; i < 128u; i++) vxs.wv[i] = (int16_t)(vxs.wv[i] * 4096 / mx);
}
/* CÉLULA */
static VX_CODE void vx_analog(const track_t *t, const int32_t *A, int32_t en_home)
{
    const int16_t *p = t->p;
    int32_t en = vx_level(t, 3, en_home), note, j, i, cy = 32;
    uint32_t mt = vxs.mt[3], age = vx_age(t, 3, &note), a0 = vx_ang(mt, 4), a1 = vx_ang(mt, 100);
    vxf_t f = vx_uf(A, 112, 32);
    int32_t dr = (p[P_E6] * 516 >> 8), cut = (p[P_E4] * 516 >> 8), res = (p[P_E5] * 516 >> 8), hb = (dr * 56 >> 8), nz = (p[P_E3] * 516 >> 8);
    int32_t sq = vx_sq(102 + (en * 154 >> 8), age), R = 432 + (en * 52 >> 8), am = 72 + (en * 64 >> 8);
    int32_t sx = 256 + (sq * 56 >> 8), sy = 256 - (sq * 56 >> 8), rc, beat, det = p[P_E1], c[4] = {0, cy, sx, sy};
    vxs.kc = 1;
    vx_an_wave(t, en, mt, note);
    for (j = 0; j < 3; j++) {                            /* the membrane: three isotherms, the outer cold */
        static const int16_t SC[3] = {256, 184, 118};
        uint32_t pa = 0, n = 96u - (uint32_t)j * 24u;     /* (the inner ones in fewer lines) */
        int32_t pr = 0;
        for (i = 0; i <= (int32_t)n; i++) {
            uint32_t th = (uint32_t)i % n * 65536u / n + a0;
            int32_t r = (R * SC[j] >> 8) + ((vxs.wv[(uint32_t)i % n * 256u / n & 127u] * am) >> 12) * SC[j] / 256 * (j ? 205 : 256) / 256 +
                        ((og_sin(3u * th + a1) * 10) >> 15);
            if (i) vx_pl(&f, c, pa, pr, th, r, 36 + j * 54 + (en * 61 >> 8) + hb);
            pa = th; pr = r;
        }
    }
    for (i = 0; dr > 26 && i < 96; i += 2) {             /* DRIVE: spikes where the wave clips */
        int32_t s = vxs.wv[i * 8 / 3 & 127], r = R + ((s * am) >> 12);
        if (s > 3686 || s < -3686)
            vx_pl(&f, c, (uint32_t)i * 65536u / 96u + a0, r, (uint32_t)i * 65536u / 96u + a0, r + 32 + dr / 4, 179 + (dr * 77 >> 8));
    }
    rc = R * (56 + (cut * 141 >> 8)) / 256;               /* RES: a ring at CUT, glowing and spreading */
    if (res > 10) {
        vx_ring(&f, 0, cy, rc * sx >> 8, rc * sy >> 8, 102 + (res * 154 >> 8));
        if (res > 154) vx_ring(&f, 0, cy, (rc + 6) * sx >> 8, (rc + 6) * sy >> 8, 102 + (res * 154 >> 8));
        for (i = 0; i < 2; i++) {
            int32_t ph = (int32_t)((mt * (uint32_t)(256 + res) / 12800u + (uint32_t)i * 128u) & 255u);
            vxs.dal = (int16_t)(256 - (256 - ph) * res / 256);
            vx_ring(&f, 0, cy, (rc + ph / 2) * sx >> 8, (rc + ph / 2) * sy >> 8, 154 + (res * 102 >> 8));
        }
        vxs.dal = 0;
    }
    for (i = 0; nz > 8 && i < 48; i++)                   /* NOISE: cilia */
        vx_pl(&f, c, (uint32_t)i * 65536u / 48u, R + am + 16, (uint32_t)i * 65536u / 48u + 1043u,
              R + am + 32 + nz * vx_hash((uint32_t)i + (mt >> 8)) / 1024, 64 + (nz * 77 >> 8));
    beat = (int32_t)vx_ang(mt, 10 + (det * 202 >> 8));    /* the two oscillators, orbiting at the beat */
    for (i = 0; i < 2; i++) {
        uint32_t a = i ? 32768u - (uint32_t)beat : (uint32_t)beat;
        int32_t sep = 32 + (det * 258 >> 8), r = i ? 24 + (p[P_E2] * 71 >> 8) : 42;
        vx_ring(&f, (og_cos(a) * sep) >> 15, cy + 144 + ((og_sin(a) * sep * 2 / 5) >> 15), r, r, 200 + en / 5);
    }
    vx_bface(&f, 0, cy - 80, 240, (en * 294 >> 8), age < 90u, dr);
    vxs.kc = 0;
}

/* the shell's spiral: its radius at u (Q16 turns from the centre), Q4 units: 2.5 e^(0.19 th) */
static int32_t vx_rs(int32_t u) { return 40 * vx_x2(u * 441 >> 16) >> 12; }

/* --------------------------------------------------------------------------------------------- LOFI --- */
/* (0.9.10) V1 "DIP": what each knob does to the drawing (lofi_desc's slots, as WAVE / CHIP make them: the knobs 0..127,
 * -1 where the slot is another's), its frame and the bits now */
typedef struct {
    vxf_t f;
    int32_t B, F, vb, half, duty, algo, wav, cg, varv, decay, vib, bend, tr, sd, loop, lp, ft, cut, res, dist, morph, fbk;
    int32_t en, vol, fx, bc[8];
} vxlf_t;
#define VX_LERP(a, b, e) ((a) + ((((b) - (a)) * (e)) >> 8))   /* a .. b at e (Q8) */
#define VX_CX0 (-46 * 16)                                /* the package: its ends, its long edges, its middle (Q4 units) */
#define VX_CX1 (46 * 16)
#define VX_CT (-6 * 16)
#define VX_CB (18 * 16)
#define VX_CYM (6 * 16)
/* a skin drawn point by point: its last point, its sample, COMB's second skin, RES's contours */
typedef struct { int32_t x, y, s, cx, cy, rx[3], ry[3]; } vxsk_t;

#if FELUCCA_HOST_POWER
#include "ui_smpvis.c"           /* (ports/) SAMPLE's and GRAIN's picture */
#endif
/* ------------------------------------------------------------------------------------------------ the glue --- */
/* the engine's own creature in the rectangle x y w h (px: EDIT's left panel 8 14 108 112, HOME's middle 146 x 112, or a
 * whole panel: each fits itself to it), en_home: HOME's level for the track (-1: its own); 0 when the engine has none
 * (its being then) */
static int32_t vx_fit(int32_t w, int32_t h, int32_t uw, int32_t uh)   /* a unit's px (Q8): uw x uh units in w x h px */
{
    return w * 256 / uw < h * 256 / uh ? w * 256 / uw : h * 256 / uh;
}
/* (J-PLAITS) METAESQUEMA, after Hélio Oiticica (1957-58): gouache on cardboard, rows of quadrilaterals a little out of
 * square, solid colour or an empty outline, on the plain ground. A field of cols x rows cells in a rectangle: each cell
 * sized, sheared and tilted by one value (0..127), its colours from the palette (ACCENT, THEME, TEXT, hollow); with the
 * level (lv, 0..256) the cells swell, tilt and drift, in time tm. off: a dim outline at rest. seed: the colours' order */
static void meta_cell(int32_t cx, int32_t cy, int32_t hw, int32_t hh, uint32_t ang, int32_t sk, uint16_t c, int fill)
{
    static const int8_t SX[4] = {-1, 1, 1, -1}, SY[4] = {-1, -1, 1, 1};
    int32_t cs = og_cos(ang), sn = og_sin(ang), X[4], Y[4], i;
    for (i = 0; i < 4; i++) {
        int32_t lx = SX[i] * hw + SY[i] * sk, ly = SY[i] * hh;
        X[i] = cx + ((lx * cs - ly * sn) >> 15);
        Y[i] = cy + ((lx * sn + ly * cs) >> 15);
    }
    if (fill) {
        cv_quad(X, Y, c);
    } else {
        for (i = 0; i < 4; i++)
            cv_line_t(X[i], Y[i], X[(i + 1) & 3], Y[(i + 1) & 3], c, 2);
    }
}
static void meta_field(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t cols, uint32_t rows, uint32_t seed,
                       const int16_t *v, int32_t lv, uint32_t tm, int off, int hollow)
{
    uint32_t a, b;
    int32_t pw = w / (int32_t)cols, ph = h / (int32_t)rows;
    for (b = 0; b < rows; b++)
        for (a = 0; a < cols; a++) {
            uint32_t i = b * cols + a, hs = (i + 1u + seed * 7u) * 2654435761u;
            int32_t vi = clamp(v[i & 7u], 0, 127), cx = x + pw * (int32_t)a + pw / 2, cy = y + ph * (int32_t)b + ph / 2;
            int32_t fw = 42 + vi * 34 / 127 + lv * 14 / 256, fh = 46 + (int32_t)((hs >> 20) % 28u) + lv * 10 / 256;
            int32_t hw = pw * fw / 200, hh = ph * fh / 200, sk = ((int32_t)((hs >> 9) % 9u) - 4) * pw / 40;
            uint32_t ang = (uint32_t)(((int32_t)((hs >> 4) % 9u) - 4) * 200);
            uint16_t c;
            int fill = 1;
            if (!off) {
                ang += (uint32_t)((bg_sin(tm / 5u + i * 7919u) >> 6) * (lv + 24) / 256);
                cx += (bg_sin(tm / 7u + i * 4001u) >> 5) * pw * (lv + 16) / (256 * 16 * 2048);
                cy += (bg_sin(tm / 9u + i * 6007u) >> 5) * ph * (lv + 16) / (256 * 24 * 2048);
            }
            switch ((hs >> 13) % 7u) {
            case 0: case 4: c = T_ACCENT; break;
            case 1: case 3: c = T_THEME; break;
            case 2: c = T_TEXT; break;
            default: c = (hs >> 17) & 1u ? T_THEME : T_TEXT; fill = 0; break;
            }
            if (hollow)
                fill = 0;                               /* (behind HOME's numbers and cards: outlines only) */
            if (off) {
                c = T_DIM;
                fill = 0;
            }
            meta_cell(cx, cy, hw, hh, ang, sk, c, fill);
        }
}
/* an engine's page: its eight EDIT values the cells' sizes and shears (the engine and its first value pick the colours),
 * the part's level the swell and drift. EDIT's rectangle, HOME's middle, a whole panel */
static void meta_engine(const track_t *t, int32_t x, int32_t y, int32_t w, int32_t h, int32_t en_home)
{
    int32_t lv = vx_level(t, 3, en_home);
    int16_t v[8];
    uint32_t i;
    for (i = 0; i < 8u; i++)
        v[i] = t->p[P_E0 + i];
    meta_field(x, y, w, h, 4u, 2u, trk_eng(t) * 5u + (uint32_t)(t->p[P_E0] >> 4), v, lv, vxs.tm[3], 0, 0);
}
static int vx_draw(const track_t *t, int32_t x, int32_t y, int32_t w, int32_t h, int32_t en_home)
{
    meta_engine(t, x, y, w, h, en_home);
    return 1;
}
/* EDIT > KIT (lane -1) and SOUND 1..4 (a DRUM track): the kit large on the panel, KIT over it on the left; on the right
 * the sound last struck (KIT) or the sound edited, lit (SOUND: lane) */
static void vx_kit_page(const track_t *t, int32_t lane)
{
    char b[16];
    uint32_t l;
    meta_engine(t, 8, 14, 224, 100, -1);
    l = lane < 0 ? vxs.last & 7u : (uint32_t)lane & 7u;
    str_cpy(b, drum_lane_abbr(t, l), sizeof b);
    str_cpy(b + str_len(b), " \xB7 ", sizeof b - str_len(b));
    str_cpy(b + str_len(b), drum_lane_name(t, l), sizeof b - str_len(b));
    cv_text(8, 6 - AF_X_CAP_Y, &AF_X, "KIT", T_THEME);
    cv_text_r(232, 6 - AF_X_CAP_Y, &AF_X, b, lane < 0 ? T_TEXT : T_THEME, T_SURF);
}
