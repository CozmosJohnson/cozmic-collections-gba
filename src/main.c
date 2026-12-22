#include <stdint.h>
#include <stddef.h>

/* GBA Header placed at 0x08000000 (0xC0 bytes) */
__attribute__((section(".gba_header"), used))
const uint8_t gba_header[0xC0] = {
    0x2E, 0x00, 0x00, 0xEA,
    0x24, 0xFF, 0xAE, 0x51, 0x69, 0x9A, 0xA2, 0x21,
    0x3D, 0x84, 0x82, 0x0A, 0x84, 0xE4, 0x09, 0xAD,
    0x11, 0x24, 0x8B, 0x98, 0xC0, 0x81, 0x7F, 0x21,
    0xA3, 0x52, 0xBE, 0x19, 0x93, 0x09, 0xCE, 0x20,
    0x10, 0x46, 0x4A, 0x4A, 0xF8, 0x27, 0x31, 0xEC,
    0x58, 0xC7, 0xE8, 0x33, 0x82, 0xE3, 0xCE, 0xBF,
    0x85, 0xF4, 0xDF, 0x94, 0xCE, 0x4B, 0x09, 0xC1,
    0x94, 0x56, 0x8A, 0xC0, 0x13, 0x72, 0xA7, 0xFC,
    0x9F, 0x84, 0x4D, 0x73, 0xA3, 0xCA, 0x9A, 0x61,
    0x58, 0x97, 0xA3, 0x27, 0xFC, 0x03, 0x98, 0x76,
    0x23, 0x1D, 0xC7, 0x61, 0x03, 0x04, 0xAE, 0x56,
    0xBF, 0x38, 0x84, 0x00, 0x40, 0xA7, 0x0E, 0xFD,
    0xFF, 0x52, 0xFE, 0x03, 0x6F, 0x95, 0x30, 0xF1,
    0x97, 0xFB, 0xC0, 0x85, 0x60, 0xD6, 0x80, 0x25,
    0xA9, 0x63, 0xBE, 0x03, 0x01, 0x4E, 0x38, 0xE2,
    0xF9, 0xA2, 0x34, 0xFF, 0xBB, 0x3E, 0x03, 0x44,
    0x78, 0x00, 0x90, 0xCB, 0x88, 0x11, 0x3A, 0x94,
    0x65, 0xC0, 0x7C, 0x63, 0x87, 0xF0, 0x3C, 0xAF,
    0xD6, 0x25, 0xE4, 0x8B, 0x38, 0x0A, 0xAC, 0x72,
    0x21, 0xD4, 0xF8, 0x07,
    'C', 'O', 'Z', 'M', 'I', 'C', 'C', 'O', 'L', 'L', 0, 0,
    'A', '0', '0', '1',
    'A', 'C',
    0x96,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,
    0, 0
};

#define REG_DISPCNT  (*(volatile uint16_t *)0x04000000)
#define REG_VCOUNT   (*(volatile uint16_t *)0x04000006)
#define REG_BLDCNT   (*(volatile uint16_t *)0x04000050)
#define REG_BLDY     (*(volatile uint16_t *)0x04000054)
#define REG_KEYINPUT (*(volatile uint16_t *)0x04000130)
#define REG_TM0CNT_L (*(volatile uint16_t *)0x04000100)
#define REG_TM0CNT_H (*(volatile uint16_t *)0x04000102)
#define REG_WAITCNT  (*(volatile uint16_t *)0x04000204)

#define MODE_3      0x0003
#define BG2_ENABLE  0x0400

/* GBA KEYINPUT bits (active low) */
#define KEY_A       (1 << 0)
#define KEY_B       (1 << 1)
#define KEY_SELECT  (1 << 2)
#define KEY_START   (1 << 3)
#define KEY_RIGHT   (1 << 4)
#define KEY_LEFT    (1 << 5)
#define KEY_UP      (1 << 6)
#define KEY_DOWN    (1 << 7)
#define KEY_R       (1 << 8)
#define KEY_L       (1 << 9)
#define KEY_ANY_MASK (0x03FFu)
#define KEY_DPAD_MASK (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)
#define KEY_NON_DPAD_MASK (KEY_ANY_MASK & ~KEY_DPAD_MASK)

#define VRAM        ((volatile uint16_t *)0x06000000)
#define VRAM32      ((volatile uint32_t *)0x06000000)
#define SCREEN_W    240
#define SCREEN_H    160

#define MAX_HP               30
#define OPENING_HAND         5
#define MAX_HAND             8
#define MAX_NORMAL_HAND      7
#define DECK_SIZE            100   /* player deck capacity */
#define DECK_MIN             40    /* fewest cards a deck needs to be used in a duel */
#define AI_DECK_SIZE         40
#define MAX_COPIES_PER_CARD  2
#define POOL_SIZE            100
#define ZONE_COUNT           7
#define TRAP_COUNT           5
#define CARD_W               26
#define CARD_H               28
#define HAND_BASE_Y          116
#define ELEVATE_PX           4
#define LOAD_MIN_FRAMES      48    /* ~0.8s quick connect */
#define LOAD_MAX_FRAMES      420   /* ~7s full dial-up slog */
#define UNLOAD_FRAMES_MIN    36
#define UNLOAD_FRAMES_MAX    180
#define MAX_MANA             10

#define MENU_BTN_COUNT       6
#define MENU_FILL_MAX        120
#define MENU_FILL_ACC_ADD    9
#define MENU_FILL_ACC_MOD    4
#define MENU_DRAIN_ACC_ADD   1
#define MENU_DRAIN_ACC_MOD   2
#define MENU_SPARK_FRAMES    6
#define MENU_SAND_GRAINS     8

#define TITLE_STAR_COUNT     720
#define DUEL_STAR_COUNT      60  /* fixed star count across the whole game */
#define STAR_PCT_MIN         1
#define STAR_PCT_MAX         1000
/* starfield controls + OSD bars removed; fixed 85% speed / 60 stars */

#define LOAD_BAR_X           26
#define LOAD_BAR_Y           108
#define LOAD_BAR_W           (SCREEN_W - 52)
#define LOAD_BAR_H           16

#define FA_W 112
#define FA_H 148
#define FA_X ((SCREEN_W - FA_W) / 2)
#define FA_Y 6
#define C_W            24
#define C_H            32
#define C_GAP          3
/* Centered between mana HUD (left) and lifepoint hearts (right) */
#define C_START_X      25
#define OPP_CREATURE_Y 22
#define PLR_CREATURE_Y 58

/* Secrets: evenly spaced and centered to the monster slots */
#define T_W            24
#define T_H            16
#define T_GAP          8
#define T_START_X      (C_START_X + (((ZONE_COUNT * C_W + (ZONE_COUNT - 1) * C_GAP) - (TRAP_COUNT * T_W + (TRAP_COUNT - 1) * T_GAP)) / 2))
#define OPP_TRAP_Y     3
#define PLR_TRAP_Y     93

#define FLAG_RUSH      (1 << 0)
#define FLAG_REGEN     (1 << 1)
#define FLAG_TAUNT     (1 << 2)
#define FLAG_SHIELD    (1 << 3)

#define RGB15(r, g, b) \
    ((uint16_t)(((r) & 31) | (((g) & 31) << 5) | (((b) & 31) << 10)))

/* Place large zero-initialized buffers in EWRAM (256 KB) instead of IWRAM (32 KB) */
#define EWRAM_BSS __attribute__((section(".ewram")))

enum FocusRow {
    FOCUS_HAND = 0, FOCUS_PLR_TRAP = 1, FOCUS_PLR_CREATURE = 2, FOCUS_OPP_CREATURE = 3, FOCUS_OPP_TRAP = 4
};
enum ViewMode { VIEW_BOARD = 0, VIEW_FULL_ART = 1, VIEW_DETAILS = 2 };
enum ArtSide { ART_FRONT = 0, ART_BACK = 1 };
enum DetailSide { DETAIL_STATS = 0, DETAIL_DESC = 1 };
enum DuelPhase {
    PHASE_TITLE = 0, PHASE_LOADING = 1, PHASE_MAIN_MENU = 2, PHASE_SUB_MENU = 3,
    PHASE_D20_ROLL = 4, PHASE_PLR_TURN = 5, PHASE_AI_TURN = 6,
    PHASE_GAME_OVER = 7, PHASE_UNLOADING = 8,
    PHASE_OPTIONS = 9, PHASE_CASINO_LOAD = 10, PHASE_CASINO = 11, PHASE_CASINO_50 = 12, PHASE_CASINO_BJ = 13, PHASE_CASINO_SLOTS = 14, PHASE_CASINO_HOLDEM = 15, PHASE_CASINO_WAR = 31, PHASE_SHOP = 16, PHASE_SHOP_PACK = 17,
    PHASE_WIDGET_MENU = 18, PHASE_WIDGET_CALC = 19, PHASE_WIDGET_STOPWATCH = 20, PHASE_WIDGET_TIMER = 21, PHASE_WIDGET_NOTEPAD = 22, PHASE_WIDGET_SLIDESHOW = 23, PHASE_WIDGET_MAGIC8 = 24, PHASE_WIDGET_BTNTEST = 25,
    PHASE_WIDGET_GAMECONSOLE = 26, PHASE_WIDGET_GC_PLACEHOLDER = 27, PHASE_WIDGET_HOURGLASS = 28, PHASE_WIDGET_BOOKCASE = 29, PHASE_WIDGET_METRONOME = 30, PHASE_WIDGET_RECORDS = 32
};
enum SubMenuKind {
    SUB_DECK = 1, SUB_CARDS = 2, SUB_RULES = 3, SUB_OPT = 4
};
enum CardKind { CARD_NONE = 0, CARD_CREATURE = 1, CARD_TRAP = 2, CARD_GEAR = 3, CARD_SPELL = 4 };
enum SpellEffect { SPELL_NONE = 0, SPELL_FIREBOLT = 1, SPELL_HEAL = 2, SPELL_DIRECT = 3, SPELL_BLACKHOLE = 4, SPELL_CONT = 5, SPELL_DRAW = 6 };

struct Card {
    uint8_t active, kind;
    uint16_t card_id;              /* full catalog index + 1 (coin = 1); supports unique names 0..2004 */
    int8_t atk, hp, origin_hand;   /* origin_hand high nibble; summon-turn attacks low bits */
    uint8_t exhausted, flags;
    int8_t gear_slot;
    uint8_t spell_effect;
    uint8_t cost;                  /* mana cost 0..10 */
    /* Compact card metadata byte: bit 0 = PRISMATIC foil; bits 1-2 = Rush level;
     * bits 3-4 = Regen level; bits 5-6 = Shield layers. 0 ability level means
     * legacy level 1 when its matching FLAG_* bit is set. */
    uint8_t foil;
};

/* Shield oval: drawn persistently on field creatures while FLAG_SHIELD
 * is set. Suppressed only for the clean pre-summon-animation redraw, so
 * the summon snapshot does not already contain the finished oval.
 * g_shield_shatter_card is set by damage_creature_shield() so the
 * shatter animation can redraw that exact slot afterwards (oval and
 * shield icon gone if that was the last layer, kept if layers remain)
 * instead of restoring the pre-shatter snapshot with the oval back. */
static int g_suppress_shield_oval = 0;
static const struct Card *g_shield_shatter_card = 0;

#define CARD_META_FOIL_MASK       0x01u
#define CARD_META_RUSH_SHIFT      1
#define CARD_META_REGEN_SHIFT     3
#define CARD_META_SHIELD_SHIFT    5
#define CARD_META_LEVEL_MASK      0x03u

static int card_is_foil(const struct Card *card) {
    return card && (card->foil & CARD_META_FOIL_MASK) != 0;
}
static uint8_t card_rush_level(const struct Card *card) {
    if (!card) return 0;
    uint8_t level = (uint8_t)((card->foil >> CARD_META_RUSH_SHIFT) & CARD_META_LEVEL_MASK);
    if (level == 0 && (card->flags & FLAG_RUSH)) level = 1;
    return level;
}
static uint8_t card_regen_level(const struct Card *card) {
    if (!card) return 0;
    uint8_t level = (uint8_t)((card->foil >> CARD_META_REGEN_SHIFT) & CARD_META_LEVEL_MASK);
    if (level == 0 && (card->flags & FLAG_REGEN)) level = 1;
    return level;
}
static uint8_t card_shield_layers(const struct Card *card) {
    if (!card) return 0;
    uint8_t layers = (uint8_t)((card->foil >> CARD_META_SHIELD_SHIFT) & CARD_META_LEVEL_MASK);
    if (layers == 0 && (card->flags & FLAG_SHIELD)) layers = 1;
    return layers;
}
/* Use this helper when defining future catalog cards. It stores level 0..3
 * compactly and keeps the matching ability flags synchronized for visuals. */
void card_set_ability_levels(struct Card *card, unsigned int rush,
                             unsigned int regen, unsigned int shield) {
    if (!card) return;
    if (rush > 3u) rush = 3u;
    if (regen > 3u) regen = 3u;
    if (shield > 3u) shield = 3u;
    card->foil = (uint8_t)((card->foil & CARD_META_FOIL_MASK) |
        ((rush & CARD_META_LEVEL_MASK) << CARD_META_RUSH_SHIFT) |
        ((regen & CARD_META_LEVEL_MASK) << CARD_META_REGEN_SHIFT) |
        ((shield & CARD_META_LEVEL_MASK) << CARD_META_SHIELD_SHIFT));
    if (rush) card->flags |= FLAG_RUSH; else card->flags &= (uint8_t)~FLAG_RUSH;
    if (regen) card->flags |= FLAG_REGEN; else card->flags &= (uint8_t)~FLAG_REGEN;
    if (shield) card->flags |= FLAG_SHIELD; else card->flags &= (uint8_t)~FLAG_SHIELD;
}
/* origin_hand is retained in four high bits; the two low bits store the
 * remaining summon-turn attacks (0..3). This avoids increasing Card size. */
static int card_origin_hand(const struct Card *card) {
    if (!card) return -1;
    uint8_t value = (uint8_t)card->origin_hand;
    uint8_t origin = (uint8_t)(value >> 4);
    return (origin == 0x0Fu) ? -1 : (int)origin;
}
static void card_set_origin_hand(struct Card *card, int origin) {
    if (!card) return;
    uint8_t value = (uint8_t)card->origin_hand;
    uint8_t encoded = (origin < 0) ? 0x0Fu : (uint8_t)(origin & 0x0F);
    card->origin_hand = (int8_t)((value & 0x03u) | (uint8_t)(encoded << 4));
}
static uint8_t card_attacks_remaining(const struct Card *card) {
    return card ? (uint8_t)((uint8_t)card->origin_hand & 0x03u) : 0;
}
static void card_set_attacks_remaining(struct Card *card, uint8_t remaining) {
    if (!card) return;
    uint8_t value = (uint8_t)card->origin_hand;
    card->origin_hand = (int8_t)((value & 0xF0u) | (remaining & 0x03u));
}
struct Star3D { int16_t x, y, z; uint8_t speed, pad; uint16_t color; };
struct LoadBarPalette { uint16_t bg, tube_dark, glass, rim, gas_core, gas_glow, plasma, spark; };
struct SandGrain { int16_t x, y, vx, vy, prev_x, prev_y; uint8_t life, prev_active; uint16_t col; };
struct MenuSparkPt { int16_t x, y, prev_x, prev_y; uint16_t col; uint8_t active, prev_active; };

/* Forward declarations: defined further down, used by the gallery/deck screens above them */
static uint16_t card_neon_color(uint8_t kind, uint16_t fallback);
static const char *card_type_badge(const struct Card *card);
static void draw_mini_full_card_frame(int x, int y, int w, int h, int selected, int armed, const struct Card *card,
                                      int is_creature_zone, uint16_t bg_color, uint16_t zone_neon, uint16_t glow_outer, uint16_t glow_inner);
static __attribute__((unused)) void draw_card_gallery_screen(int idx);
static void draw_deck_builder_screen(int slot);
static void get_catalog_card(int idx, struct Card *out);
static void pack_generate_cards(struct Card out[5], int out_idx[5], int out_rarity[5], uint32_t *seed, int force_prismatic);
static void restore_rect_from_snapshot(int x, int y, int w, int h);
static void animate_card_float(int sx, int sy, int tx, int ty, int w, int h,
                               const struct Card *card, int is_creature_zone, uint16_t bg_color,
                               uint16_t neon, uint16_t glow_outer, uint16_t glow_inner, int frames);
static void draw_card_back_mini(int x, int y, int w, int h);
static void animate_card_float_face_down(int sx, int sy, int tx, int ty, int w, int h,
                                         uint16_t bg_color, int frames);
static void draw_simple_heart(int x, int y);
static void draw_filled_circle(int cx, int cy, int r, uint16_t col);
static void animate_regen_green_mist(int cx, int cy);
static void animate_shield_shatter_dust(int cx, int cy);
static void draw_color_slash(int x0, int y0, int x1, int y1, int pal_idx, int half_thick, int dim);
static const uint16_t *animate_fireball_volley(int from_x, int from_y, int to_x, int to_y, int power);

/* Defined here, above its first use in tick_continuous_spells(). */
EWRAM_BSS static uint16_t float_bg_snapshot[SCREEN_W * SCREEN_H];

static uint32_t udiv_u32(uint32_t num, uint32_t den) {
    if (den == 0) return 0;
    uint32_t q = 0, r = 0;
    for (int i = 31; i >= 0; i--) { r = (r << 1) | ((num >> i) & 1u); if (r >= den) { r -= den; q |= (1u << i); } }
    return q;
}
static uint32_t umod_u32(uint32_t num, uint32_t den) {
    if (den == 0) return 0;
    return num - udiv_u32(num, den) * den;
}
static int32_t idiv_s32(int32_t num, int32_t den) {
    if (den == 0) return 0;
    int neg = 0;
    uint32_t un = (num < 0) ? (uint32_t)(-(num + 1)) + 1u : (uint32_t)num;
    uint32_t ud = (den < 0) ? (uint32_t)(-(den + 1)) + 1u : (uint32_t)den;
    if ((num < 0) ^ (den < 0)) neg = 1;
    uint32_t q = udiv_u32(un, ud);
    return neg ? -(int32_t)q : (int32_t)q;
}

/* Freestanding helpers (no libc / no libgcc soft-float div). */
void *memcpy(void *dst, const void *src, unsigned int n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    while (n--) *d++ = *s++;
    return dst;
}

/* Freestanding: -O2 may emit memset for struct/array zeroing; no libc. */
void *memset(void *dst, int c, unsigned int n) {
    unsigned char *d = (unsigned char *)dst;
    unsigned char v = (unsigned char)c;
    while (n--) *d++ = v;
    return dst;
}

/* AAPCS: struct {quot,rem} returns in r0/r1 — matches __aeabi_uidivmod. */
typedef struct { unsigned int q; unsigned int r; } aeabi_uldivmod_t;
aeabi_uldivmod_t __aeabi_uidivmod(unsigned int num, unsigned int den) {
    aeabi_uldivmod_t out;
    out.q = udiv_u32(num, den);
    out.r = num - out.q * den;
    return out;
}

unsigned int __aeabi_uidiv(unsigned int num, unsigned int den) {
    return udiv_u32(num, den);
}

typedef struct { int q; int r; } aeabi_idivmod_t;
aeabi_idivmod_t __aeabi_idivmod(int num, int den) {
    aeabi_idivmod_t out;
    if (den == 0) { out.q = 0; out.r = 0; return out; }
    out.q = (int)idiv_s32((int32_t)num, (int32_t)den);
    /* Unsigned math: avoids signed overflow (e.g. INT_MIN / -1) and
       must not use / or % here, or this would call itself. */
    out.r = (int)((uint32_t)num - (uint32_t)out.q * (uint32_t)den);
    return out;
}

int __aeabi_idiv(int num, int den) {
    return (int)idiv_s32((int32_t)num, (int32_t)den);
}

static int8_t clamp_stat_35(int v) {
    if (v < 0) return 0;
    if (v > 35) return 35;
    return (int8_t)v;
}
static void zero_card(struct Card *c) {
    uint8_t *p = (uint8_t *)c;
    for (unsigned int i = 0; i < sizeof(struct Card); i++) p[i] = 0;
}
static void copy_card(struct Card *dst, const struct Card *src) {
    const uint8_t *s = (const uint8_t *)src;
    uint8_t *d = (uint8_t *)dst;
    for (unsigned int i = 0; i < sizeof(struct Card); i++) d[i] = s[i];
}
static void bgs_tick(void);
static void bgs_off(void);
static uint32_t g_coin_anim_frame = 0;
static void vsync(void) { while (REG_VCOUNT >= 160) {} while (REG_VCOUNT < 160) {} g_coin_anim_frame++; bgs_tick(); }
static void wait_frames(int n) { for (int i = 0; i < n; i++) vsync(); }
static void clear_vram_fast(uint16_t color) {
    uint32_t pair = ((uint32_t)color << 16) | (uint32_t)color;
    for (int i = 0; i < (SCREEN_W * SCREEN_H) / 2; i++) VRAM32[i] = pair;
}
static void fill_rect(int x, int y, int w, int h, uint16_t color) {
    /* Clip once, then write pixel pairs. The old version bounds-checked
     * every pixel, so every big fill (card faces, menus, the fireplace
     * static scene) paid two compares and a row multiply per pixel. */
    if (w <= 0 || h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCREEN_W) w = SCREEN_W - x;
    if (y + h > SCREEN_H) h = SCREEN_H - y;
    if (w <= 0 || h <= 0) return;
    uint32_t pair = ((uint32_t)color << 16) | (uint32_t)color;
    for (int py = y; py < y + h; py++) {
        volatile uint16_t *dst = &VRAM[py * SCREEN_W + x];
        int n = w;
        if ((x & 1) && n > 0) { *dst++ = color; n--; }
        volatile uint32_t *dst32 = (volatile uint32_t *)dst;
        while (n >= 2) { *dst32++ = pair; n -= 2; }
        if (n > 0) *(volatile uint16_t *)dst32 = color;
    }
}
static void draw_rect_outline(int x, int y, int w, int h, uint16_t color) {
    fill_rect(x, y, w, 1, color); fill_rect(x, y + h - 1, w, 1, color);
    fill_rect(x, y, 1, h, color); fill_rect(x + w - 1, y, 1, h, color);
}
/* PRISMATIC frame: diagonal blue -> cyan -> green -> yellow -> pink,
 * top-left corner to bottom-right corner. Static pixels (no phase),
 * so redraws never flash. */
static uint16_t prismatic_frame_color(int t, int span) {
    static const int8_t stops[5][3] = {
        {2, 8, 31}, {2, 30, 31}, {4, 31, 10}, {31, 29, 4}, {31, 12, 28}
    };
    if (span <= 0) span = 1;
    if (t < 0) t = 0;
    if (t > span) t = span;
    int seg = (t * 4) / span;
    if (seg > 3) seg = 3;
    int local = t * 4 - seg * span;
    int r = stops[seg][0] + ((stops[seg + 1][0] - stops[seg][0]) * local) / span;
    int g = stops[seg][1] + ((stops[seg + 1][1] - stops[seg][1]) * local) / span;
    int b = stops[seg][2] + ((stops[seg + 1][2] - stops[seg][2]) * local) / span;
    return RGB15(r, g, b);
}
static void draw_prismatic_frame(int x, int y, int w, int h, int thick) {
    if (w <= 0 || h <= 0 || thick <= 0) return;
    int span = (w - 1) + (h - 1);
    if (span < 1) span = 1;
    for (int inset = 0; inset < thick; inset++) {
        int rx0 = inset, ry0 = inset, rx1 = w - 1 - inset, ry1 = h - 1 - inset;
        if (rx0 > rx1 || ry0 > ry1) break;
        for (int rx = rx0; rx <= rx1; rx++) {
            int px = x + rx, py0 = y + ry0, py1 = y + ry1;
            if (px < 0 || px >= SCREEN_W) continue;
            if (py0 >= 0 && py0 < SCREEN_H)
                VRAM[py0 * SCREEN_W + px] = prismatic_frame_color(rx + ry0, span);
            if (py1 >= 0 && py1 < SCREEN_H)
                VRAM[py1 * SCREEN_W + px] = prismatic_frame_color(rx + ry1, span);
        }
        for (int ry = ry0 + 1; ry < ry1; ry++) {
            int py = y + ry, px0 = x + rx0, px1 = x + rx1;
            if (py < 0 || py >= SCREEN_H) continue;
            if (px0 >= 0 && px0 < SCREEN_W)
                VRAM[py * SCREEN_W + px0] = prismatic_frame_color(rx0 + ry, span);
            if (px1 >= 0 && px1 < SCREEN_W)
                VRAM[py * SCREEN_W + px1] = prismatic_frame_color(rx1 + ry, span);
        }
    }
}
static void draw_line_15(int x0, int y0, int x1, int y1, uint16_t col) {
    int dx = x1 - x0, dy = y1 - y0, sx = (dx < 0) ? -1 : 1, sy = (dy < 0) ? -1 : 1;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    int err = dx - dy;
    while (1) {
        if (x0 >= 0 && x0 < SCREEN_W && y0 >= 0 && y0 < SCREEN_H) VRAM[y0 * SCREEN_W + x0] = col;
        if (x0 == x1 && y0 == y1) break;
        int e2 = err * 2;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx)  { err += dx; y0 += sy; }
    }
}
static uint16_t dim_rgb15(uint16_t c, int shift) {
    return RGB15((c & 31) >> shift, ((c >> 5) & 31) >> shift, ((c >> 10) & 31) >> shift);
}
static uint16_t scale_rgb15_pct(uint16_t c, uint32_t pct) {
    uint32_t r = ((c & 31u) * pct + 50u) / 100u;
    uint32_t g = (((c >> 5) & 31u) * pct + 50u) / 100u;
    uint32_t b = (((c >> 10) & 31u) * pct + 50u) / 100u;
    if (r > 31u) r = 31u;
    if (g > 31u) g = 31u;
    if (b > 31u) b = 31u;
    return RGB15(r, g, b);
}

static const uint8_t *glyph_5x7(char ch) {
    static const uint8_t g_space[7]={0},g_bang[7]={4,4,4,4,4,0,4},g_dash[7]={0,0,0,31,0,0,0},
        g_a[7]={14,17,17,31,17,17,17},g_b[7]={30,17,17,30,17,17,30},g_c[7]={14,17,16,16,16,17,14},
        g_d[7]={30,17,17,17,17,17,30},g_e[7]={31,16,16,30,16,16,31},g_f[7]={31,16,16,28,16,16,16},
        g_g[7]={14,17,16,23,17,17,15},g_h[7]={17,17,17,31,17,17,17},g_i[7]={14,4,4,4,4,4,14},
        g_j[7]={7,2,2,2,18,18,12},g_k[7]={17,18,20,24,20,18,17},g_l[7]={16,16,16,16,16,16,31},
        g_m[7]={17,27,21,21,17,17,17},g_n[7]={17,25,21,19,17,17,17},g_o[7]={14,17,17,17,17,17,14},
        g_p[7]={30,17,17,30,16,16,16},g_q[7]={14,17,17,17,21,18,13},
        g_r[7]={30,17,17,30,20,18,17},g_s[7]={15,16,16,14,1,1,30},g_t[7]={31,4,4,4,4,4,4},
        g_u[7]={17,17,17,17,17,17,14},g_v[7]={17,17,17,17,17,10,4},g_w[7]={17,17,17,21,21,27,17},
        g_y[7]={17,17,17,14,4,4,4},g_z[7]={31,1,2,4,8,16,31},
        g_0[7]={14,17,19,21,25,17,14},g_1[7]={4,12,4,4,4,4,14},g_2[7]={14,17,1,6,8,16,31},
        g_3[7]={30,1,1,14,1,1,30},g_4[7]={2,6,10,18,31,2,2},g_5[7]={31,16,30,1,1,17,14},
        g_6[7]={14,16,30,17,17,17,14},g_7[7]={31,1,2,4,8,8,8},g_8[7]={14,17,17,14,17,17,14},
        g_9[7]={14,17,17,15,1,1,14},
        g_plus[7]={0,4,4,31,4,4,0},g_dot[7]={0,0,0,0,0,12,12},
        g_slash[7]={1,2,2,4,8,8,16},g_eq[7]={0,0,31,0,31,0,0},
        g_pct[7]={24,25,2,4,8,19,3},g_x[7]={17,17,10,4,10,17,17},
        g_lt[7]={2,4,8,16,8,4,2},
        g_gt[7]={8,4,2,1,2,4,8},
        g_apos[7]={4,4,8,0,0,0,0},g_comma[7]={0,0,0,0,6,2,4},
        g_quest[7]={14,17,1,6,4,0,4};
    switch (ch) {
        case '!':return g_bang;case '-':return g_dash;case 'A':return g_a;case 'B':return g_b;
        case 'C':return g_c;case 'D':return g_d;case 'E':return g_e;case 'F':return g_f;
        case 'G':return g_g;case 'H':return g_h;case 'I':return g_i;case 'J':return g_j;case 'K':return g_k;
        case 'L':return g_l;case 'M':return g_m;case 'N':return g_n;case 'O':return g_o;
        case 'P':return g_p;case 'Q':return g_q;case 'R':return g_r;case 'S':return g_s;case 'T':return g_t;
        case 'U':return g_u;case 'V':return g_v;case 'W':return g_w;case 'Y':return g_y;
        case 'Z':return g_z;case '0':return g_0;case '1':return g_1;case '2':return g_2;
        case '3':return g_3;case '4':return g_4;case '5':return g_5;case '6':return g_6;
        case '7':return g_7;case '8':return g_8;case '9':return g_9;
        case '+':return g_plus;case '.':return g_dot;case '/':return g_slash;
        case '=':return g_eq;case '%':return g_pct;case 'X':return g_x;
        case '<':return g_lt;case '>':return g_gt;case '\'':return g_apos;case ',':return g_comma;
        case '?':return g_quest;default:return g_space;
    }
}
static void draw_text_5x7(int x, int y, const char *str, int scale, uint16_t color) {
    int cx = x;
    for (int i = 0; str[i] != '\0'; i++) {
        const uint8_t *rows = glyph_5x7(str[i]);
        for (int r = 0; r < 7; r++) {
            uint8_t bits = rows[r];
            for (int c = 0; c < 5; c++) if (bits & (1 << (4 - c)))
                for (int sy = 0; sy < scale; sy++) {
                    int py = y + r * scale + sy;
                    if (py < 0 || py >= SCREEN_H) continue;
                    for (int sx = 0; sx < scale; sx++) {
                        int px = cx + c * scale + sx;
                        if (px >= 0 && px < SCREEN_W) VRAM[py * SCREEN_W + px] = color;
                    }
                }
        }
        cx += 6 * scale;
    }
}
/* Draw text inside max_w: normal 6px step when it fits, otherwise the
 * step (and glyph width) compress evenly so long PRISMATIC names
 * (up to 23 chars) are never truncated. */
static void draw_text_fit(int x, int y, const char *str, int max_w, uint16_t color) {
    int len = 0;
    if (!str || max_w <= 0) return;
    while (str[len] != '\0') len++;
    if (len <= 0) return;
    if (len * 6 <= max_w) { draw_text_5x7(x, y, str, 1, color); return; }
    int glyph_w = max_w / len;
    if (glyph_w > 5) glyph_w = 5;
    if (glyph_w < 2) glyph_w = 2;
    for (int i = 0; i < len; i++) {
        int cx = x + (i * max_w) / len;
        const uint8_t *rows = glyph_5x7(str[i]);
        for (int r = 0; r < 7; r++) {
            uint8_t bits = rows[r];
            int py = y + r;
            if (py < 0 || py >= SCREEN_H) continue;
            for (int c = 0; c < 5; c++) {
                if (!(bits & (1 << (4 - c)))) continue;
                int px = cx + (c * glyph_w) / 5;
                if (px >= 0 && px < SCREEN_W) VRAM[py * SCREEN_W + px] = color;
            }
        }
    }
}
static void draw_two_digits(int x, int y, int val, int scale, uint16_t color) {
    int v = (val < 0) ? 0 : ((val > 99) ? 99 : val), tens = 0;
    while (v >= 10) { v -= 10; tens++; }
    if (tens == 0) {
        char one[2] = { (char)('0' + v), '\0' };
        draw_text_5x7(x + 3 * scale, y, one, scale, color);
        return;
    }
    char buf[3] = { (char)('0' + tens), (char)('0' + v), '\0' };
    draw_text_5x7(x, y, buf, scale, color);
}

static void draw_digit_3x5(int x, int y, int d, uint16_t color) {
    static const uint8_t d3x5[10][5] = {
        {7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},
        {7,4,7,1,7},{7,4,7,5,7},{7,1,1,1,1},{7,5,7,5,7},{7,5,7,1,7}
    };
    if (d < 0) d = 0;
    if (d > 9) d = 9;
    for (int r = 0; r < 5; r++) {
        uint8_t bits = d3x5[d][r];
        for (int c = 0; c < 3; c++) if (bits & (1 << (2 - c))) {
            int px = x + c, py = y + r;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = color;
        }
    }
}
static void draw_two_digits_3x5(int x, int y, int val, uint16_t color) {
    int v = (val < 0) ? 0 : ((val > 99) ? 99 : val), tens = 0;
    while (v >= 10) { v -= 10; tens++; }
    if (tens == 0) { draw_digit_3x5(x + 2, y, v, color); return; }
    draw_digit_3x5(x, y, tens, color);
    draw_digit_3x5(x + 4, y, v, color);
}
/* Board-card digits: 4x6, a step up from the 3x5 mini digits so ATK / HP /
 * cost read at a glance on the 24px-wide board slots. Two digits take a 9px
 * field (4 + 1 gap + 4); callers keep that whole field inside the card. */
static void draw_digit_board(int x, int y, int d, uint16_t color) {
    static const uint8_t d5x7[10][7] = {
        {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},{30,1,1,14,1,1,30},
        {2,6,10,18,31,2,2},{31,16,30,1,1,17,14},{14,16,30,17,17,17,14},{31,1,2,4,8,8,8},
        {14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
    };
    if (d < 0) d = 0;
    if (d > 9) d = 9;
    for (int r = 0; r < 7; r++) {
        uint8_t bits = d5x7[d][r];
        for (int c = 0; c < 5; c++) if (bits & (1 << (4 - c))) {
            int px = x + c, py = y + r;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                VRAM[py * SCREEN_W + px] = color;
        }
    }
}
static void draw_two_digits_board(int x, int y, int val, uint16_t color) {
    int v = (val < 0) ? 0 : ((val > 99) ? 99 : val), tens = 0;
    while (v >= 10) { v -= 10; tens++; }
    if (tens == 0) { draw_digit_board(x + 2, y - 1, v, color); return; }
    draw_digit_board(x - 1, y - 1, tens, color);
    draw_digit_board(x + 5, y - 1, v, color);
}
/* 7x7 stat icons: kind 0 = sword (ATK), 1 = shield (DEF), 2 = heart (HP) */
static void draw_stat_icon(int x, int y, int kind, int scale) {
    static const char *const spr[3][7] = {
        { ".....#.", "....##.", "...##..", ".#.#...", "..#o...", ".o#o...", "o..#..." },
        { "#######", "#o#####", "#o#####", "#o#####", ".#####.", "..###..", "...#..." },
        { ".##.##.", "#o#####", "#######", "#######", ".#####.", "..###..", "...#..." }
    };
    static const uint16_t main_c[3] = { RGB15(26,28,31), RGB15(6,14,31), RGB15(31,6,10) };
    static const uint16_t alt_c[3]  = { RGB15(24,14,4),  RGB15(18,26,31), RGB15(31,24,26) };
    for (int r = 0; r < 7; r++) for (int c = 0; c < 7; c++) {
        char ch = spr[kind][r][c];
        if (ch == '.') continue;
        uint16_t col = (ch == '#') ? main_c[kind] : alt_c[kind];
        for (int sy = 0; sy < scale; sy++) for (int sx = 0; sx < scale; sx++) {
            int px = x + c * scale + sx, py = y + r * scale + sy;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = col;
        }
    }
}


/* 7x7 keyword mark icons: RUSH (lightning), REGEN (plus), TAUNT (shield), SHIELD (diamond).
 * Single ability: full icon. Two abilities: left half of first + right half of second,
 * side-by-side (half-and-half). Three+ still shows the highest-priority single icon;
 * full list lives on the description page. */
static void draw_flag_icon(int x, int y, uint8_t flags, int scale) {
    static const char *const spr_rush[7] = {
        "....##.", "...##..", "..####.", "...###.", "..##...", ".##....", "#......"
    };
    static const char *const spr_regen[7] = {
        "..###..", "..###..", "#######", "#######", "#######", "..###..", "..###.."
    };
    static const char *const spr_taunt[7] = {
        ".#####.", "#######", "###.###", "###.###", ".#####.", "..###..", "...#..."
    };
    static const char *const spr_shield[7] = {
        "...#...", "..###..", ".#####.", "###.###", ".#####.", "..###..", "...#..."
    };
    const char *const *sprs[4] = {0};
    uint16_t cols[4];
    int n = 0;
    if (flags & FLAG_RUSH)   { sprs[n] = spr_rush;   cols[n] = RGB15(4, 30, 31); n++; } /* cyan: distinct from yellow SHIELD in half-and-half */
    if (flags & FLAG_REGEN)  { sprs[n] = spr_regen;  cols[n] = RGB15(6, 31, 14); n++; }
    if (flags & FLAG_TAUNT)  { sprs[n] = spr_taunt;  cols[n] = RGB15(31, 14, 4); n++; }
    if (flags & FLAG_SHIELD) { sprs[n] = spr_shield; cols[n] = RGB15(31, 27, 2); n++; }
    if (n == 0) return;
    if (n == 1) {
        const char *const *spr = sprs[0];
        uint16_t col = cols[0];
        for (int r = 0; r < 7; r++) for (int c = 0; c < 7; c++) {
            if (spr[r][c] == '.') continue;
            for (int sy = 0; sy < scale; sy++) for (int sx = 0; sx < scale; sx++) {
                int px = x + c * scale + sx, py = y + r * scale + sy;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = col;
            }
        }
        return;
    }
    /* Half-and-half: left 3 columns of first icon, right 3 columns of second (middle col from first). */
    {
        const char *const *spr_l = sprs[0];
        const char *const *spr_r = sprs[1];
        uint16_t col_l = cols[0], col_r = cols[1];
        for (int r = 0; r < 7; r++) {
            for (int c = 0; c < 7; c++) {
                const char *const *spr = (c < 4) ? spr_l : spr_r;
                uint16_t col = (c < 4) ? col_l : col_r;
                if (spr[r][c] == '.') continue;
                for (int sy = 0; sy < scale; sy++) for (int sx = 0; sx < scale; sx++) {
                    int px = x + c * scale + sx, py = y + r * scale + sy;
                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = col;
                }
            }
        }
    }
}
/* Gold plus for gear buffs: gear grants +ATK / +HP, so its full-art
 * stat bar shows gold pluses instead of the monster sword / heart.
 * half 4 = 9x9 (full art), half 6 = 13x13 (best-cards screensaver). */
static void draw_gold_plus_icon(int x, int y, int half) {
    int arm = (half >= 6) ? 2 : 1;
    for (int dy = -half; dy <= half; dy++) {
        for (int dx = -half; dx <= half; dx++) {
            int adx = (dx < 0) ? -dx : dx;
            int ady = (dy < 0) ? -dy : dy;
            uint16_t col;
            if (adx <= arm || ady <= arm)
                col = (dx == -arm || dy == -arm) ? RGB15(31, 29, 14) : RGB15(31, 22, 4);
            else if (adx <= arm + 1 || ady <= arm + 1)
                col = RGB15(12, 7, 1);
            else
                continue;
            int px = x + half + dx, py = y + half + dy;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                VRAM[py * SCREEN_W + px] = col;
        }
    }
}
/* 9x9 gold gear cog for the top-left corner of gear full art. */
static void draw_gear_icon(int x, int y) {
    static const char *const spr[9] = {
        "#..###..#", "##.###.##", ".#######.",
        "###...###", "###.#.###", "###...###",
        ".#######.", "##.###.##", "#..###..#"
    };
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (spr[r][c] != '#') continue;
            int px = x + c, py = y + r;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                VRAM[py * SCREEN_W + px] = (r < 3 && c < 3) ? RGB15(31, 28, 12) : RGB15(31, 22, 4);
        }
    }
}
/* Blue infinity mark for continuous cards: 9x5 at scale 1 (duel field
 * and the top-left corner icon), 18x10 at scale 2 (full-art center). */
static void draw_blue_infinity_icon(int x, int y, int scale) {
    static const char *const spr[5] = {
        ".##...##.", "#..#.#..#", "#...#...#", "#..#.#..#", ".##...##."
    };
    if (scale < 1) scale = 1;
    for (int r = 0; r < 5; r++) for (int c = 0; c < 9; c++) {
        if (spr[r][c] != '#') continue;
        uint16_t col = (r == 0) ? RGB15(18, 28, 31) : RGB15(6, 22, 31);
        for (int sy = 0; sy < scale; sy++) for (int sx = 0; sx < scale; sx++) {
            int px = x + c * scale + sx, py = y + r * scale + sy;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                VRAM[py * SCREEN_W + px] = col;
        }
    }
}
/* Shared damage marker for all card views. Single-target damage is a red
 * lightning bolt; area damage is a red hollow ring. size is normally 7
 * (corner badge) or 11 (full-art stats bar). */
static void draw_damage_effect_icon(int x, int y, int size, int is_aoe, uint16_t color) {
    static const char *const bolt[7] = {
        "....##.", "...##..", "..####.", "...###.", "..##...", ".##....", "#......"
    };
    if (size < 7) size = 7;
    if (is_aoe) {
        int center = size / 2;
        int outer = center * center;
        int inner_r = center - 2;
        int inner = inner_r * inner_r;
        for (int dy = -center; dy <= center; dy++) {
            for (int dx = -center; dx <= center; dx++) {
                int d2 = dx * dx + dy * dy;
                if (d2 <= outer && d2 >= inner) {
                    int px = x + center + dx, py = y + center + dy;
                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                        VRAM[py * SCREEN_W + px] = color;
                }
            }
        }
    } else {
        for (int dy = 0; dy < size; dy++) {
            for (int dx = 0; dx < size; dx++) {
                int sr = (dy * 7) / size;
                int sc = (dx * 7) / size;
                if (bolt[sr][sc] != '#') continue;
                int px = x + dx, py = y + dy;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                    VRAM[py * SCREEN_W + px] = color;
            }
        }
    }
}
/* Bright green plus used on the enlarged trap-row healing icon. */
static void draw_heal_effect_icon(int x, int y, uint16_t color, int is_aoe) {
    if (is_aoe) {
        draw_damage_effect_icon(x, y, 7, 1, color);
        return;
    }
    static const char *const plus[7] = {
        "..###..", "..###..", "#######", "#######",
        "#######", "..###..", "..###.."
    };
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 7; col++) {
            if (plus[row][col] != '#') continue;
            int px = x + col, py = y + row;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                VRAM[py * SCREEN_W + px] = color;
        }
    }
}

/* Card type icon only, no letters, shrunk into an 11x11 box for the
 * very top-left corner of the card art. Field wipes keep their single
 * center-bottom swirl, so they get no corner icon. */
static void draw_card_type_icon_corner(const struct Card *card, int x, int y, uint16_t outline_col) {
    if (!card || !card->active) return;
    if (card->spell_effect == SPELL_BLACKHOLE &&
        (card->kind == CARD_SPELL || card->kind == CARD_TRAP)) return;
    fill_rect(x, y, 11, 11, RGB15(1, 2, 4));
    draw_rect_outline(x, y, 11, 11, outline_col);
    if (card->kind == CARD_GEAR) { draw_gear_icon(x + 1, y + 1); return; }
    if (card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT) {
        draw_blue_infinity_icon(x + 1, y + 3, 1);
        return;
    }
    {
        static const char *const spr_monster[7] = {
            "#.....#", "##...##", ".#####.", "#o###o#", "#######", "#.#.#.#", ".#####."
        };
        static const char *const spr_secret[7] = {
            ".#####.", "#######", "##...##", "##.o.##", "##...##", "#######", ".#####."
        };
        static const char *const spr_heal[7] __attribute__((unused)) = {
            "..###..", "..###..", "#######", "###o###", "#######", "..###..", "..###.."
        };
        static const char *const spr_bolt[7] = {
            "....##.", "...##..", "..####.", "...###.", "..##...", ".##....", "#......"
        };
        static const char *const spr_spark[7] = {
            ".......", "...#...", "..###..", ".##o##.", "..###..", "...#...", "......."
        };
        static const char *const spr_coin[7] = {
            ".......", ".#####.", "#.....#", "#..o..#", "#.....#", ".#####.", "......."
        };
        const char *const *spr = spr_spark;
        uint16_t main_col = RGB15(6, 22, 31);
        uint16_t alt_col = RGB15(24, 31, 31);
        static const char *const spr_circle[7] = {
            "..###..", ".#...#.", "#.....#", "#.....#", "#.....#", ".#...#.", "..###.."
        };
        if (card->kind == CARD_CREATURE) {
            spr = spr_monster; main_col = RGB15(18, 11, 5); alt_col = RGB15(31, 24, 6);
        } else if (card->kind == CARD_SPELL && card->card_id == 1 && card->atk == 0 && card->hp == 0) {
            spr = spr_coin; main_col = RGB15(31, 22, 4); alt_col = RGB15(8, 24, 31);
        } else if ((card->kind == CARD_SPELL || card->kind == CARD_TRAP) && card->spell_effect == SPELL_HEAL) {
            if (card->atk > 0) { spr = spr_bolt; main_col = RGB15(6, 31, 12); alt_col = RGB15(20, 31, 22); }
            else { spr = spr_circle; main_col = RGB15(6, 31, 12); alt_col = RGB15(20, 31, 22); }
        } else if ((card->kind == CARD_SPELL || card->kind == CARD_TRAP) &&
                   (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT)) {
            /* Match gameplay and mini-card markers: Firebolt spells are
             * single-target; only Firebolt traps are area damage. */
            int aoe = (card->kind == CARD_TRAP && card->spell_effect == SPELL_FIREBOLT);
            draw_damage_effect_icon(x + 2, y + 2, 7, aoe, RGB15(31, 6, 6));
            return;
        } else if (card->kind == CARD_TRAP) {
            spr = spr_secret; main_col = RGB15(22, 10, 30); alt_col = RGB15(31, 26, 31);
        }
        if ((card->kind == CARD_SPELL || card->kind == CARD_TRAP) && card->spell_effect == SPELL_DIRECT && spr == spr_bolt) {
            /* Red bolt scaled up ~15% (7x7 -> 8x8) */
            for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) {
                int sr = (r * 7) / 8, sc = (c * 7) / 8;
                char ch = spr[sr][sc];
                if (ch == '.') continue;
                int px = x + 2 + c, py = y + 2 + r;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                    VRAM[py * SCREEN_W + px] = (ch == 'o') ? alt_col : main_col;
            }
        } else {
            for (int r = 0; r < 7; r++) for (int c = 0; c < 7; c++) {
                char ch = spr[r][c];
                if (ch == '.') continue;
                int px = x + 2 + c, py = y + 2 + r;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                    VRAM[py * SCREEN_W + px] = (ch == 'o') ? alt_col : main_col;
            }
        }
    }
}
static const char *flag_label(uint8_t flags) {
    if (flags & FLAG_RUSH) return "RUSH";
    if (flags & FLAG_REGEN) return "REGEN";
    if (flags & FLAG_TAUNT) return "TAUNT";
    if (flags & FLAG_SHIELD) return "SHLD";
    return "NONE";
}

static uint32_t lcg_next(uint32_t *state) { *state = (*state * 1664525u) + 1013904223u; return *state; }
/* Gather timing entropy at the start of each duel.  Sampling a running GBA
 * timer while the CPU executes a variable-length mix makes the opening roll
 * and shuffle depend on when the player entered DUEL, not a fixed boot seed. */
static uint32_t duel_entropy_seed(uint32_t seed) {
    volatile uint32_t mix = seed ^ 0xA5C31E27u;
    for (uint32_t i = 0; i < 1024u; i++) {
        uint32_t sample = ((uint32_t)REG_TM0CNT_L << 16)
                        ^ ((uint32_t)REG_VCOUNT << 7)
                        ^ ((uint32_t)REG_KEYINPUT << 23)
                        ^ (i * 0x9E3779B9u);
        mix ^= sample + 0x7F4A7C15u + (mix << 6) + (mix >> 2);
        mix = (mix << 7) | (mix >> 25);
    }
    seed ^= mix;
    for (int i = 0; i < 8; i++) lcg_next(&seed);
    return seed ? seed : 0x6D2B79F5u;
}
static int roll_d20_1_to_20(uint32_t *seed) {
    /* Mix live hardware entropy every roll so the very first match is not deterministic */
    *seed ^= ((uint32_t)REG_TM0CNT_L << 16) ^ ((uint32_t)REG_VCOUNT * 2654435761u)
           ^ ((uint32_t)REG_KEYINPUT * 2246822519u) ^ (g_coin_anim_frame * 0x9E3779B9u);
    lcg_next(seed);
    lcg_next(seed);
    uint32_t v = lcg_next(seed);
    /* Uniform 1..20 without bias toward 20 */
    return 1 + (int)umod_u32(v >> 3, 20u);
}
static int roll_load_frames(uint32_t *seed) {
    /* Weighted dial-up feel: often medium, sometimes instant-ish, sometimes full 7s slog */
    uint32_t r = lcg_next(seed) ^ ((uint32_t)REG_VCOUNT * 2654435761u);
    uint32_t pick = (r >> 16) & 255u;
    int lo, hi;
    if (pick < 40u) {          /* ~16% quick */
        lo = LOAD_MIN_FRAMES; hi = 90;
    } else if (pick < 180u) {  /* ~55% medium 1.5–3.5s */
        lo = 90; hi = 210;
    } else if (pick < 230u) {  /* ~20% slow 3.5–5.5s */
        lo = 210; hi = 330;
    } else {                   /* ~9% full slog almost 7s */
        lo = 330; hi = LOAD_MAX_FRAMES;
    }
    uint32_t span = (uint32_t)(hi - lo);
    uint32_t bucket = ((lcg_next(seed) >> 16) * span) >> 16;
    int frames = lo + (int)bucket;
    if (frames < LOAD_MIN_FRAMES) frames = LOAD_MIN_FRAMES;
    if (frames > LOAD_MAX_FRAMES) frames = LOAD_MAX_FRAMES;
    return frames;
}
static int roll_unload_frames(uint32_t *seed) {
    uint32_t r = lcg_next(seed) ^ ((uint32_t)REG_VCOUNT * 1103515245u);
    uint32_t span = (uint32_t)(UNLOAD_FRAMES_MAX - UNLOAD_FRAMES_MIN);
    int frames = UNLOAD_FRAMES_MIN + (int)(((r >> 16) * span) >> 16);
    if (frames < UNLOAD_FRAMES_MIN) frames = UNLOAD_FRAMES_MIN;
    if (frames > UNLOAD_FRAMES_MAX) frames = UNLOAD_FRAMES_MAX;
    return frames;
}

/* --- Sound disabled --- */
static __attribute__((unused)) int sfx_enabled = 0;
static void sfx_init(void) { }
static __attribute__((unused)) void sfx_tone(uint16_t rate, uint8_t len_ticks, uint8_t duty) { (void)rate; (void)len_ticks; (void)duty; }
static __attribute__((unused)) void sfx_stop(void) { }
static void sfx_dialup_tick(int frame, int total, int reversing) { (void)frame; (void)total; (void)reversing; }

/* Non-linear dial-up progress: stalls, jumps, crawls */
static int dialup_progress_pct(int frame, int total) {
    if (total < 1) return 100;
    if (frame <= 0) return 0;
    if (frame >= total) return 100;
    int t = (frame * 100) / total;
    int p;
    if (t < 12) p = t / 2;
    else if (t < 25) p = 6 + (t - 12);
    else if (t < 40) p = 19;
    else if (t < 55) p = 19 + (t - 40) * 2;
    else if (t < 70) p = 49 + (t - 55);
    else if (t < 78) p = 64;
    else if (t < 92) p = 64 + (t - 78) * 2;
    else p = 92 + (t - 92);
    if (p < 0) p = 0;
    if (p > 100) p = 100;
    return p;
}
static struct LoadBarPalette roll_load_palette(uint32_t *seed) {
    static const struct LoadBarPalette palettes[6] = {
        { RGB15(0,0,1), RGB15(1,3,6), RGB15(12,26,31), RGB15(4,30,31), RGB15(2,24,31), RGB15(18,31,31), RGB15(31,16,31), 0x7FFF },
        { RGB15(0,1,0), RGB15(1,5,3), RGB15(14,30,20), RGB15(8,31,12), RGB15(3,28,10), RGB15(20,31,22), RGB15(31,30,10), 0x7FFF },
        { RGB15(1,0,2), RGB15(4,1,7), RGB15(22,16,31), RGB15(24,10,31), RGB15(16,5,30), RGB15(29,20,31), RGB15(8,31,31), 0x7FFF },
        { RGB15(1,0,0), RGB15(6,2,1), RGB15(31,20,12), RGB15(31,18,4), RGB15(30,11,2), RGB15(31,26,14), RGB15(31,31,22), 0x7FFF },
        { RGB15(1,0,1), RGB15(6,1,5), RGB15(31,14,26), RGB15(31,8,24), RGB15(28,4,19), RGB15(31,20,30), RGB15(12,31,26), 0x7FFF },
        { RGB15(1,1,0), RGB15(6,4,1), RGB15(31,28,14), RGB15(31,26,6), RGB15(28,20,2), RGB15(31,31,18), RGB15(14,30,31), 0x7FFF }
    };
    uint32_t r = lcg_next(seed) ^ ((uint32_t)REG_VCOUNT * 1103515245u);
    int idx = (int)(((r >> 16) * 6u) >> 16);
    return palettes[(idx < 0 || idx > 5) ? 0 : idx];
}
static uint16_t prismatic_star_color(uint32_t idx, int brightness_tier) {
    static const uint16_t palette[7] = {
        0x7FFF, RGB15(6,31,31), RGB15(31,8,31), RGB15(31,26,4),
        RGB15(6,31,14), RGB15(20,10,31), RGB15(31,14,10)
    };
    uint16_t base = palette[umod_u32(idx, 7u)];
    if (brightness_tier <= 0) return scale_rgb15_pct(base, 63u);
    if (brightness_tier == 1) return scale_rgb15_pct(base, 94u);
    return scale_rgb15_pct(base, 125u);
}
static void respawn_star_3d(struct Star3D *st, uint32_t *seed, uint32_t idx) {
    int32_t rx = (int32_t)(((lcg_next(seed) >> 16) * 240u) >> 16) - 120;
    int32_t ry = (int32_t)(((lcg_next(seed) >> 16) * 160u) >> 16) - 80;
    if (rx == 0) rx = (idx & 1u) ? 17 : -19;
    if (ry == 0) ry = (idx & 2u) ? 13 : -11;
    st->x = (int16_t)rx; st->y = (int16_t)ry;
    st->z = (int16_t)(180 + (int)(((lcg_next(seed) >> 16) * 160u) >> 16));
    st->speed = (uint8_t)(3 + (idx & 3u));
    st->color = prismatic_star_color(idx + (lcg_next(seed) & 7u), 2);
}
static struct Star3D *get_starfield_3d(void) {
    EWRAM_BSS static struct Star3D stars[TITLE_STAR_COUNT];
    static int initialized = 0;
    if (!initialized) {
        uint32_t s = 0xC021C05Bu;
        for (int i = 0; i < TITLE_STAR_COUNT; i++) {
            respawn_star_3d(&stars[i], &s, (uint32_t)i);
            stars[i].z = (int16_t)(24 + (int)umod_u32((uint32_t)(i * 29), 300u));
        }
        initialized = 1;
    }
    return stars;
}

/* Fixed starfield: 85% speed, ~60 stars (qty_pct=83 maps to 60 of 720) across whole game */
static int star_speed_pct = 85;
static int star_qty_pct = 83;
static int star_spd_acc = 0;       /* fixed-point speed accumulator */

/* Universal prismatic mana droplets wallet (session-persistent, max display for flex) */
static uint32_t prismatic_mana = 0;
static int hud_plr_mana = 0, hud_plr_max_mana = 0;
static int g_ai_mana = 0, g_ai_max_mana = 0, g_ai_temp_mana = 0;
static int g_ai_has_coin = 0; /* The Coin pending for AI as second player */
static int g_plr_fatigue = 0; /* escalating damage when drawing from an empty deck */
#define MANA_MAX_DISPLAY 999999999u  /* 9 digits, as big as cleanly fits */

static int star_qty_to_count(int pct) {
    if (pct <= STAR_PCT_MIN) return 1;
    if (pct >= STAR_PCT_MAX) return TITLE_STAR_COUNT;
    return 1 + (int)udiv_u32((uint32_t)(pct - 1) * (uint32_t)(TITLE_STAR_COUNT - 1), (uint32_t)(STAR_PCT_MAX - 1));
}

EWRAM_BSS static uint8_t title_fg_mask[(SCREEN_W * SCREEN_H) / 8];
static int title_mask_ready = 0;
static int title_star_prev_valid = 0;
static int title_screensaver_mode = 0;

/* Classic bouncing DVD-disc logo for screensaver.
 * The disc + letters are pre-rendered into a small sprite (with a black margin) and
 * blitted in one pass per frame, so the trail is erased and the letters can never
 * be clipped, half-drawn or lost while it moves. */
#define DVD_LOGO_W 34
#define DVD_LOGO_H 34
#define DVD_SPR_W  (DVD_LOGO_W + 2)
#define DVD_SPR_H  (DVD_LOGO_H + 2)
static int dvd_x = 40, dvd_y = 50, dvd_vx = 1, dvd_vy = 1, dvd_color_idx = 0, dvd_active = 0;
static int dvd_prev_x = -1, dvd_prev_y = -1;
static const uint16_t dvd_palette[8] = {
    RGB15(31, 6, 6), RGB15(31, 20, 4), RGB15(31, 31, 6), RGB15(6, 31, 10),
    RGB15(6, 28, 31), RGB15(10, 10, 31), RGB15(28, 6, 31), RGB15(31, 6, 20)
};
EWRAM_BSS static uint16_t dvd_spr[DVD_SPR_W * DVD_SPR_H];

static void dvd_spr_text(int x0, int y0, const char *s, uint16_t col) {
    for (int i = 0; s[i]; i++) {
        const uint8_t *rows = glyph_5x7(s[i]);
        for (int r = 0; r < 7; r++) for (int c = 0; c < 5; c++) {
            if (!(rows[r] & (1 << (4 - c)))) continue;
            int px = x0 + i * 7 + c, py = y0 + r;           /* double-strike for a bold look */
            for (int b = 0; b < 2; b++) {
                int xx = px + b;
                if (xx >= 0 && xx < DVD_SPR_W && py >= 0 && py < DVD_SPR_H) dvd_spr[py * DVD_SPR_W + xx] = col;
            }
        }
    }
}
static void dvd_build_sprite(void) {
    uint16_t col = dvd_palette[dvd_color_idx & 7];
    uint16_t rim = dim_rgb15(col, 1), hi = RGB15(31, 31, 31);
    hi = RGB15((col & 31) + ((31 - (col & 31)) >> 1), ((col >> 5) & 31) + ((31 - ((col >> 5) & 31)) >> 1), ((col >> 10) & 31) + ((31 - ((col >> 10) & 31)) >> 1));
    const int cx = DVD_SPR_W / 2, cy = DVD_SPR_H / 2;
    for (int i = 0; i < DVD_SPR_W * DVD_SPR_H; i++) dvd_spr[i] = 0;
    for (int y = 0; y < DVD_SPR_H; y++) for (int x = 0; x < DVD_SPR_W; x++) {
        int dx = x - cx, dy = y - cy, d2 = dx * dx + dy * dy;
        if (d2 > 272) continue;                                  /* disc radius ~16.5 */
        uint16_t c = col;
        if (d2 >= 225) c = rim;                                  /* outer rim */
        else if (d2 >= 196 && dx + dy < 0) c = hi;               /* soft highlight on the upper-left edge */
        if (d2 <= 16) c = 0;                                     /* spindle hole */
        else if (d2 <= 30) c = hi;                               /* hub ring */
        dvd_spr[y * DVD_SPR_W + x] = c;
    }
    dvd_spr_text(cx - 10 + 1, cy - 11 + 1, "DVD", RGB15(2, 2, 3));   /* shadow */
    dvd_spr_text(cx - 10, cy - 11, "DVD", RGB15(31, 31, 31));
}
static void dvd_blit(void) {
    int bx = dvd_x - 1, by = dvd_y - 1;
    for (int y = 0; y < DVD_SPR_H; y++) {
        int py = by + y; if (py < 0 || py >= SCREEN_H) continue;
        volatile uint16_t *dst = VRAM + py * SCREEN_W + bx;
        const uint16_t *src = dvd_spr + y * DVD_SPR_W;
        for (int x = 0; x < DVD_SPR_W; x++) if (bx + x >= 0 && bx + x < SCREEN_W) dst[x] = src[x];
    }
    dvd_prev_x = dvd_x; dvd_prev_y = dvd_y;
}
static void dvd_init_logo(void) {
    dvd_x = 36; dvd_y = 48;
    dvd_vx = 1; dvd_vy = 1;
    dvd_color_idx = 0;
    dvd_prev_x = -1; dvd_prev_y = -1;
    dvd_active = 1;
    bgs_off();
    title_screensaver_mode = 0;
    title_star_prev_valid = 0;
    clear_vram_fast(RGB15(0, 0, 0));
    dvd_build_sprite();
    dvd_blit();
}
static void dvd_stop_logo(void) {
    dvd_active = 0;
    dvd_prev_x = -1; dvd_prev_y = -1;
}
static void dvd_tick(void) {
    if (!dvd_active) return;
    bgs_off();
    dvd_x += dvd_vx;
    dvd_y += dvd_vy;
    int hit = 0;
    if (dvd_x <= 2) { dvd_x = 2; dvd_vx = 1; hit = 1; }
    if (dvd_x + DVD_LOGO_W + 2 >= SCREEN_W) { dvd_x = SCREEN_W - DVD_LOGO_W - 2; dvd_vx = -1; hit = 1; }
    if (dvd_y <= 2) { dvd_y = 2; dvd_vy = 1; hit = 1; }
    if (dvd_y + DVD_LOGO_H + 2 >= SCREEN_H) { dvd_y = SCREEN_H - DVD_LOGO_H - 2; dvd_vy = -1; hit = 1; }
    if (hit) { dvd_color_idx = (dvd_color_idx + 1) & 7; dvd_build_sprite(); }
    dvd_blit();
}

static int d20_skip_shell_redraw = 0;
/* Keep the D20 body/facets stable during the roll. Only the number region is
 * refreshed each frame, avoiding repeated full-die writes that can shimmer. */
/* Exact bbox of the scale-2 number incl. shadow/highlight passes:
 * restoring a bigger patch than the glyphs touch only widened the
 * window where scanout could catch the face with no number on it. */
#define D20_NUM_W 23
#define D20_NUM_H 16
EWRAM_BSS static uint16_t d20_number_underlay[2][D20_NUM_W * D20_NUM_H];
/* Joke dial-up stall: ~3% chance bar freezes mid-progress, backs up a bit, then finishes */
static int load_stall_active = 0;
static int load_stall_target_pct = 0;
static int load_stall_phase = 0; /* 0=none 1=hold 2=rewind 3=resume */
static int load_stall_timer = 0;
static int load_stall_rewind_to = 0;
static int load_virtual_frame = 0;


#define BGS_MAX_PX 6
#define BGS_Z_MAX  340
#define BGS_MAX_BG 4
static int bgs_on = 0;
static int bgs_clip_load_bar = 0;
static int bgs_clip_board = 0;   /* duel: stars only drawn in the side borders */
#define BOARD_X0 6
#define BOARD_X1 230
static int bgs_active_count = TITLE_STAR_COUNT;
static uint16_t bgs_bg[BGS_MAX_BG];
static int bgs_bg_count = 0;
EWRAM_BSS static uint8_t bgs_cnt[TITLE_STAR_COUNT];
EWRAM_BSS static uint8_t bgs_skip[TITLE_STAR_COUNT];
EWRAM_BSS static uint16_t bgs_idx[TITLE_STAR_COUNT][BGS_MAX_PX];
EWRAM_BSS static uint16_t bgs_col[TITLE_STAR_COUNT][BGS_MAX_PX];
EWRAM_BSS static uint16_t bgs_under[TITLE_STAR_COUNT][BGS_MAX_PX];
EWRAM_BSS static uint32_t bgs_recip[BGS_Z_MAX + 1];
static uint16_t bgs_lut[7][3];
EWRAM_BSS static uint8_t bgs_mod7[TITLE_STAR_COUNT + 8];
static int bgs_tables_ready = 0;

#define STAR_FRAME_TICKS 274
static int star_period_frames = 2;
static uint16_t star_last_step_tick = 0;
static int star_clock_have_step = 0;
static void star_clock_init(void) {
    REG_TM0CNT_H = 0;
    REG_TM0CNT_L = 0;
    REG_TM0CNT_H = 0x0083u;
    star_last_step_tick = 0;
    star_clock_have_step = 0;
}
static uint16_t star_clock_now(void) { return REG_TM0CNT_L; }
static int star_clock_due(void) {
    if (!star_clock_have_step) return 1;
    uint16_t elapsed = (uint16_t)(star_clock_now() - star_last_step_tick);
    uint16_t period = (uint16_t)(star_period_frames * STAR_FRAME_TICKS);
    return elapsed >= period;
}
static void star_clock_mark_step(void) {
    star_last_step_tick = star_clock_now();
    star_clock_have_step = 1;
}

static void bgs_init_tables(void) {
    if (bgs_tables_ready) return;
    for (int z = 0; z <= BGS_Z_MAX; z++) {
        uint32_t denom = (uint32_t)(z < 9 ? 9 : z);
        bgs_recip[z] = udiv_u32((90u << 16) + denom - 1u, denom);
    }
    for (int k = 0; k < 7; k++) for (int t = 0; t < 3; t++) bgs_lut[k][t] = prismatic_star_color((uint32_t)k, t);
    bgs_lut[0][2] = RGB15(31, 31, 30);
    bgs_lut[1][2] = RGB15(8, 31, 30);
    bgs_lut[4][2] = RGB15(8, 31, 17);
    { int m = 0; for (int i = 0; i < TITLE_STAR_COUNT + 8; i++) { bgs_mod7[i] = (uint8_t)m; m = (m == 6) ? 0 : (m + 1); } }
    bgs_tables_ready = 1;
}
static void bgs_clear_records(void) {
    for (int i = 0; i < TITLE_STAR_COUNT; i++) { bgs_cnt[i] = 0; bgs_skip[i] = 0; }
    bgs_clip_load_bar = 0;
    bgs_clip_board = 0;
    bgs_active_count = TITLE_STAR_COUNT;
}
static void bgs_set(uint16_t bg) { bgs_bg[0] = bg; bgs_bg_count = 1; bgs_on = 1; bgs_clear_records(); }
static void bgs_set2(uint16_t bg, uint16_t panel) { bgs_bg[0] = bg; bgs_bg[1] = panel; bgs_bg_count = 2; bgs_on = 1; bgs_clear_records(); }
__attribute__((unused)) static void bgs_set3(uint16_t bg, uint16_t panel, uint16_t panel2) { bgs_bg[0] = bg; bgs_bg[1] = panel; bgs_bg[2] = panel2; bgs_bg_count = 3; bgs_on = 1; bgs_clear_records(); }
static __attribute__((unused)) void bgs_set4(uint16_t bg, uint16_t panel, uint16_t panel2, uint16_t panel3) { bgs_bg[0] = bg; bgs_bg[1] = panel; bgs_bg[2] = panel2; bgs_bg[3] = panel3; bgs_bg_count = 4; bgs_on = 1; bgs_clear_records(); }
static void bgs_off(void) { bgs_on = 0; bgs_clear_records(); }
static int bgs_is_bg(uint16_t col) {
    for (int i = 0; i < bgs_bg_count; i++) if (col == bgs_bg[i]) return 1;
    return 0;
}
static void bgs_put(int i, int x, int y, uint16_t col) {
    if (bgs_clip_load_bar &&
        x >= LOAD_BAR_X && x < LOAD_BAR_X + LOAD_BAR_W &&
        y >= LOAD_BAR_Y && y < LOAD_BAR_Y + LOAD_BAR_H) return;
    if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return;
    if (bgs_clip_board && x >= BOARD_X0 && x < BOARD_X1) return;
    int idx = y * SCREEN_W + x;
    uint16_t cur = VRAM[idx];
    int n = bgs_cnt[i];
    for (int k = 0; k < n; k++) {
        if (bgs_idx[i][k] != (uint16_t)idx) continue;
        if (cur != col && bgs_is_bg(cur)) { bgs_under[i][k] = cur; bgs_col[i][k] = col; VRAM[idx] = col; }
        return;
    }
    if (n >= BGS_MAX_PX || !bgs_is_bg(cur)) return;
    bgs_idx[i][n] = (uint16_t)idx; bgs_col[i][n] = col; bgs_under[i][n] = cur;
    bgs_cnt[i] = (uint8_t)(n + 1);
    VRAM[idx] = col;
}
static int bgs_project(const struct Star3D *st, int *out_sx, int *out_sy) {
    int z = st->z; if (z > BGS_Z_MAX) z = BGS_Z_MAX; if (z < 9) z = 9;
    int ax = (st->x < 0) ? -st->x : st->x, ay = (st->y < 0) ? -st->y : st->y;
    int ox = (int)(((uint32_t)ax * bgs_recip[z]) >> 16);
    int oy = (int)(((uint32_t)ay * bgs_recip[z]) >> 16);
    int cx = SCREEN_W / 2;
    int cy = SCREEN_H / 2;
    int sx = cx + ((st->x < 0) ? -ox : ox);
    int sy = cy + ((st->y < 0) ? -oy : oy);
    *out_sx = sx; *out_sy = sy;
    return (sx >= 0 && sx < SCREEN_W && sy >= 0 && sy < SCREEN_H);
}
static void bgs_draw_current(void) {
    if (!bgs_on) return;
    bgs_init_tables();
    struct Star3D *stars = get_starfield_3d();
    int limit = star_qty_to_count(star_qty_pct);
    if (limit > bgs_active_count && !title_screensaver_mode) limit = bgs_active_count;
    for (int i = 0; i < limit; i++) {
        if (bgs_skip[i]) continue;
        struct Star3D *st = &stars[i];
        int sx, sy;
        if (!bgs_project(st, &sx, &sy)) continue;
        int z = st->z;
        int tier = (z < 105) ? 2 : ((z < 225) ? 1 : 0), sz = (z < 65) ? 2 : 1;
        uint16_t col = bgs_lut[bgs_mod7[i]][tier];
        for (int dy = 0; dy < sz; dy++) for (int dx = 0; dx < sz; dx++) bgs_put(i, sx + dx, sy + dy, col);
        if (tier >= 1 && sx > 1) bgs_put(i, sx - 1, sy, bgs_lut[bgs_mod7[i + 2]][1]);
        if (tier == 2 && sy > 1) bgs_put(i, sx, sy - 1, bgs_lut[bgs_mod7[i + 4]][2]);
    }
}
static void bgs_tick(void) {
    static uint32_t seed = 0x9E3779B9u;
    if (!bgs_on) return;
    if (!star_clock_due()) return;
    star_clock_mark_step();
    bgs_init_tables();
    struct Star3D *stars = get_starfield_3d();
    for (int i = 0; i < TITLE_STAR_COUNT; i++) {
        int n = bgs_cnt[i];
        for (int k = 0; k < n; k++) { uint16_t ix = bgs_idx[i][k]; if (VRAM[ix] == bgs_col[i][k]) VRAM[ix] = bgs_under[i][k]; }
        bgs_cnt[i] = 0;
        bgs_skip[i] = 0;
    }
    star_spd_acc += star_speed_pct;
    int step_whole = 0;
    while (star_spd_acc >= 100) { star_spd_acc -= 100; step_whole++; }
    int limit = star_qty_to_count(star_qty_pct);
    for (int i = 0; i < limit; i++) {
        struct Star3D *st = &stars[i];
        if (step_whole > 0) st->z -= (int16_t)(st->speed * step_whole);
        if (st->z <= 8) respawn_star_3d(st, &seed, (uint32_t)i);
        else if (st->z > BGS_Z_MAX) st->z = 24;
        int sx, sy;
        if (!bgs_project(st, &sx, &sy)) { respawn_star_3d(st, &seed, (uint32_t)i); bgs_skip[i] = 1; }
    }
    bgs_draw_current();
}

static void title_mask_set(int x, int y) {
    if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return;
    int idx = y * SCREEN_W + x;
    title_fg_mask[idx >> 3] |= (uint8_t)(1u << (idx & 7));
}
static void title_mask_fill_rect(int x, int y, int w, int h) {
    for (int py = y; py < y + h; py++) for (int px = x; px < x + w; px++) title_mask_set(px, py);
}
static int title_mask_test(int x, int y) {
    if (title_screensaver_mode || x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return 0;
    int idx = y * SCREEN_W + x;
    return (title_fg_mask[idx >> 3] >> (idx & 7)) & 1;
}
static __attribute__((unused)) void fill_rect_masked_erase(int x, int y, int w, int h, uint16_t color) {
    for (int py = y; py < y + h; py++) {
        if (py < 0 || py >= SCREEN_H) continue;
        int row = py * SCREEN_W;
        for (int px = x; px < x + w; px++) if (px >= 0 && px < SCREEN_W && !title_mask_test(px, py)) VRAM[row + px] = color;
    }
}
/* Hollow neon-tube glyph: outer glow + bright rim + dark hollow core (no solid balloon fill) */
static void draw_glyph_flat_solid(int x0, int y0, char ch, int scale, uint16_t rim_col, uint16_t top_col, uint16_t mid_col, uint16_t bot_col) {
    const uint8_t *rows = glyph_5x7(ch);
    uint16_t core = RGB15(0, 0, 0); /* heavy pure-black interior */
    (void)top_col; (void)mid_col; (void)bot_col;
    /* Thin neon rim (tight 1px outline, no heavy glow bleed) */
    for (int r = 0; r < 7; r++) {
        uint8_t bits = rows[r];
        for (int c = 0; c < 5; c++) if (bits & (1 << (4 - c))) {
            int px = x0 + c * scale, py = y0 + r * scale;
            fill_rect(px - 1, py, scale + 2, scale, rim_col);
            fill_rect(px, py - 1, scale, scale + 2, rim_col);
        }
    }
    /* Full black interior fill — keeps only the crisp outer neon tube edge */
    for (int r = 0; r < 7; r++) {
        uint8_t bits = rows[r];
        for (int c = 0; c < 5; c++) if (bits & (1 << (4 - c))) {
            int px = x0 + c * scale, py = y0 + r * scale;
            fill_rect(px, py, scale, scale, core);
        }
    }
}

#define TITLE_LINE1 "COZMIC"
#define TITLE_LINE1_LEN 6
#define TITLE_LINE2 "COLLECTIONS"
#define TITLE_LINE2_LEN 11
#define TITLE_SCALE 3
#define TITLE_ADVANCE_1 36
#define TITLE_ADVANCE_2 21
#define TITLE_START_X_1 ((SCREEN_W - (TITLE_LINE1_LEN * TITLE_ADVANCE_1)) / 2)
#define TITLE_START_X_2 ((SCREEN_W - (TITLE_LINE2_LEN * TITLE_ADVANCE_2)) / 2)
#define TITLE_Y_1 26
#define TITLE_Y_2 64
#define PROMPT_STR "PRESS START"
#define PROMPT_SCALE 2
#define PROMPT_W (11 * 6 * PROMPT_SCALE - 2)
#define PROMPT_X ((SCREEN_W - PROMPT_W) / 2)
#define PROMPT_Y 124

static void build_title_text_mask(void) {
    for (int i = 0; i < (int)sizeof(title_fg_mask); i++) title_fg_mask[i] = 0;
    for (int i = 0; i < TITLE_LINE1_LEN; i++) {
        int gx = TITLE_START_X_1 + i * TITLE_ADVANCE_1 + (TITLE_ADVANCE_1 - 5 * TITLE_SCALE) / 2;
        title_mask_fill_rect(gx - 4, TITLE_Y_1 - 4, 5 * TITLE_SCALE + 8, 7 * TITLE_SCALE + 8);
    }
    for (int i = 0; i < TITLE_LINE2_LEN; i++) {
        int gx = TITLE_START_X_2 + i * TITLE_ADVANCE_2 + (TITLE_ADVANCE_2 - 5 * TITLE_SCALE) / 2;
        title_mask_fill_rect(gx - 4, TITLE_Y_2 - 4, 5 * TITLE_SCALE + 8, 7 * TITLE_SCALE + 8);
    }
    title_mask_fill_rect(PROMPT_X - 4, PROMPT_Y - 4, PROMPT_W + 8, 7 * PROMPT_SCALE + 8);
    title_mask_ready = 1;
}
static void draw_title_banner_solid(void) {
    /* Prismatic neon-sign palette — hollow tubes, no solid balloon fill */
    static const uint16_t rims[6] = { RGB15(4,31,31), RGB15(31,6,31), RGB15(31,26,4), RGB15(6,31,14), RGB15(20,10,31), RGB15(10,24,31) };
    for (int i = 0; i < TITLE_LINE1_LEN; i++) {
        int gx = TITLE_START_X_1 + i * TITLE_ADVANCE_1 + (TITLE_ADVANCE_1 - 5 * TITLE_SCALE) / 2;
        draw_glyph_flat_solid(gx, TITLE_Y_1, TITLE_LINE1[i], TITLE_SCALE, rims[umod_u32((uint32_t)i, 6u)], RGB15(31,31,24), RGB15(18,31,31), RGB15(28,22,31));
    }
    for (int i = 0; i < TITLE_LINE2_LEN; i++) {
        int gx = TITLE_START_X_2 + i * TITLE_ADVANCE_2 + (TITLE_ADVANCE_2 - 5 * TITLE_SCALE) / 2;
        draw_glyph_flat_solid(gx, TITLE_Y_2, TITLE_LINE2[i], TITLE_SCALE, rims[umod_u32((uint32_t)(i + 2), 6u)], RGB15(31,31,24), RGB15(18,31,31), RGB15(28,22,31));
    }
    /* Prompt kept solid but with soft under-glow for readability */
    fill_rect(PROMPT_X - 4, PROMPT_Y - 4, PROMPT_W + 8, 7 * PROMPT_SCALE + 8, RGB15(0, 0, 0));
    draw_text_5x7(PROMPT_X, PROMPT_Y, PROMPT_STR, PROMPT_SCALE, RGB15(31, 28, 10));
}

static void step_and_draw_starfield_3d_title(uint32_t *seed) {
    struct Star3D *stars = get_starfield_3d();
    bgs_off();
    EWRAM_BSS static int16_t prev_sx[TITLE_STAR_COUNT], prev_sy[TITLE_STAR_COUNT]; EWRAM_BSS static uint8_t prev_sz[TITLE_STAR_COUNT];
    if (!title_screensaver_mode && !title_mask_ready) build_title_text_mask();
    if (!title_star_prev_valid) {
        clear_vram_fast(RGB15(0, 0, 0));
        for (int i = 0; i < TITLE_STAR_COUNT; i++) { prev_sx[i] = -1; prev_sy[i] = -1; prev_sz[i] = 1; }
        title_star_prev_valid = 1;
        if (!title_screensaver_mode) draw_title_banner_solid();
    }
    int cx = SCREEN_W / 2;
    int cy = SCREEN_H / 2;
    star_spd_acc += star_speed_pct;
    int step_whole = 0;
    while (star_spd_acc >= 100) { star_spd_acc -= 100; step_whole++; }
    int limit = star_qty_to_count(star_qty_pct);
    for (int i = 0; i < limit; i++) {
        int px = prev_sx[i], py = prev_sy[i], psz = prev_sz[i];
        if (px >= 0 && py >= 0) {
            for (int dy = 0; dy < psz; dy++) for (int dx = 0; dx < psz; dx++) {
                int ex = px + dx, ey = py + dy;
                if (ex >= 0 && ex < SCREEN_W && ey >= 0 && ey < SCREEN_H && !title_mask_test(ex, ey))
                    VRAM[ey * SCREEN_W + ex] = RGB15(0, 0, 0);
            }
            if (px > 1 && py >= 0 && py < SCREEN_H && !title_mask_test(px - 1, py))
                VRAM[py * SCREEN_W + (px - 1)] = RGB15(0, 0, 0);
            if (py > 1 && px >= 0 && px < SCREEN_W && !title_mask_test(px, py - 1))
                VRAM[(py - 1) * SCREEN_W + px] = RGB15(0, 0, 0);
        }
        struct Star3D *st = &stars[i];
        if (step_whole > 0) st->z -= (int16_t)(st->speed * step_whole);
        if (st->z <= 8) {
            respawn_star_3d(st, seed, (uint32_t)i);
        } else if (st->z > BGS_Z_MAX) {
            st->z = 24;
        }
        int z = st->z;
        int sx = cx + (int)udiv_u32((uint32_t)(st->x < 0 ? -st->x : st->x) * 90u, (uint32_t)z);
        if (st->x < 0) sx = cx - (sx - cx);
        int sy = cy + (int)udiv_u32((uint32_t)(st->y < 0 ? -st->y : st->y) * 90u, (uint32_t)z);
        if (st->y < 0) sy = cy - (sy - cy);
        if (sx < 0 || sx >= SCREEN_W || sy < 0 || sy >= SCREEN_H) { respawn_star_3d(st, seed, (uint32_t)i); prev_sx[i] = -1; prev_sy[i] = -1; continue; }
        int tier = (z < 105) ? 2 : ((z < 225) ? 1 : 0), sz = (z < 65) ? 2 : 1;
        uint16_t col = prismatic_star_color((uint32_t)i, tier);
        for (int dy = 0; dy < sz; dy++) for (int dx = 0; dx < sz; dx++) {
            int nx = sx + dx, ny = sy + dy;
            if (nx >= 0 && nx < SCREEN_W && ny >= 0 && ny < SCREEN_H && !title_mask_test(nx, ny))
                VRAM[ny * SCREEN_W + nx] = col;
        }
        if (tier >= 1 && sx > 1 && !title_mask_test(sx - 1, sy)) VRAM[sy * SCREEN_W + (sx - 1)] = prismatic_star_color((uint32_t)i + 2u, 1);
        if (tier == 2 && sy > 1 && !title_mask_test(sx, sy - 1)) VRAM[(sy - 1) * SCREEN_W + sx] = prismatic_star_color((uint32_t)i + 4u, 2);
        prev_sx[i] = (int16_t)sx; prev_sy[i] = (int16_t)sy; prev_sz[i] = (uint8_t)sz;
    }
}
static void draw_title_frame(uint32_t *seed) {
    /* BONUS screensaver mode: pure black background, isolated from starfield/masks */
    if (title_screensaver_mode && dvd_active) {
        bgs_off();
        if (!title_star_prev_valid) {
            clear_vram_fast(RGB15(0, 0, 0));
            title_star_prev_valid = 1;
            dvd_prev_x = -1;
            dvd_prev_y = -1;
        }
        dvd_tick();
        return;
    }
    /* Fixed period (no adaptive calibration) so star speed stays consistent
     * across title, duel, and victory. Always clock-gated. */
    if (star_clock_due()) {
        star_clock_mark_step();
        step_and_draw_starfield_3d_title(seed);
    }
}

/* Digit count for mana display (1..9) */
static int mana_digit_count(uint32_t v) {
    if (v > MANA_MAX_DISPLAY) v = MANA_MAX_DISPLAY;
    if (v < 10u) return 1;
    if (v < 100u) return 2;
    if (v < 1000u) return 3;
    if (v < 10000u) return 4;
    if (v < 100000u) return 5;
    if (v < 1000000u) return 6;
    if (v < 10000000u) return 7;
    if (v < 100000000u) return 8;
    return 9;
}

/* Expandable gold capsule: grows sideways with digit count; bold number inside */
/* Returns capsule width for current mana so callers can center it */
static int prismatic_mana_wallet_width(void) {
    uint32_t v = prismatic_mana;
    if (v > MANA_MAX_DISPLAY) v = MANA_MAX_DISPLAY;
    int digits = mana_digit_count(v);
    int text_w = digits * 12 - 2;
    int cap_w = text_w + 16;
    if (cap_w < 36) cap_w = 36;
    return cap_w;
}

static void draw_prismatic_mana_wallet(int x, int y) {
    uint32_t v = prismatic_mana;
    if (v > MANA_MAX_DISPLAY) v = MANA_MAX_DISPLAY;
    char buf[12];
    int pos = 0;
    if (v == 0) {
        buf[pos++] = '0';
    } else {
        char tmp[12]; int t = 0;
        uint32_t n = v;
        while (n > 0 && t < 10) { tmp[t++] = (char)('0' + (n % 10u)); n /= 10u; }
        while (t > 0) buf[pos++] = tmp[--t];
    }
    buf[pos] = '\0';
    int digits = pos > 0 ? pos : 1;
    /* scale-2 glyph width ~12px per digit; pad inside capsule */
    int text_w = digits * 12 - 2;
    int cap_h = 22;
    int cap_w = text_w + 16; /* side padding grows with digits */
    if (cap_w < 36) cap_w = 36;
    int cx = x, cy = y;
    /* Match main-menu cyan border palette */
    uint16_t cyan_hi = RGB15(18, 30, 31);
    uint16_t cyan_md = RGB15(4, 22, 28);
    uint16_t cyan_lo = RGB15(2, 12, 18);
    uint16_t rim_hi  = RGB15(4, 30, 31);
    uint16_t hole    = RGB15(0, 2, 4);
    /* Outer cyan capsule (rounded rect) */
    fill_rect(cx + 2, cy, cap_w - 4, cap_h, cyan_md);
    fill_rect(cx, cy + 2, cap_w, cap_h - 4, cyan_md);
    fill_rect(cx + 1, cy + 1, cap_w - 2, cap_h - 2, cyan_hi);
    /* Bright rim matching menu border */
    draw_rect_outline(cx, cy, cap_w, cap_h, rim_hi);
    draw_rect_outline(cx + 1, cy + 1, cap_w - 2, cap_h - 2, cyan_lo);
    /* Dark well for digits */
    fill_rect(cx + 4, cy + 3, cap_w - 8, cap_h - 6, hole);
    /* Bold number: draw twice offset for thickness, bright cyan-white */
    int tx = cx + (cap_w - text_w) / 2;
    int ty = cy + 4;
    draw_text_5x7(tx + 1, ty, buf, 2, RGB15(2, 10, 14)); /* soft shadow */
    draw_text_5x7(tx, ty, buf, 2, RGB15(28, 31, 31));
    draw_text_5x7(tx, ty + 1, buf, 2, RGB15(12, 28, 31)); /* vertical bold */
}

static void draw_main_menu_shell(void) {
    uint16_t bg_col = RGB15(0,0,1), frame_col = RGB15(4,30,31);
    title_star_prev_valid = 0;
    bgs_set2(bg_col, RGB15(2,1,0));
    clear_vram_fast(bg_col);
    draw_rect_outline(20, 12, SCREEN_W - 40, SCREEN_H - 24, frame_col);
    draw_text_5x7((SCREEN_W - 9 * 6 * 2) / 2, 20, "MAIN MENU", 2, frame_col);
    draw_prismatic_mana_wallet(20, 12);
}

static int menu_fill_width_px(int fill_val) {
    int bw = 148, inner_w = bw - 4;
    int f = (fill_val < 0) ? 0 : ((fill_val > MENU_FILL_MAX) ? MENU_FILL_MAX : fill_val);
    return (int)udiv_u32((uint32_t)(f * inner_w), (uint32_t)MENU_FILL_MAX);
}

__attribute__((unused)) static void erase_menu_particles(struct MenuSparkPt sparks[MENU_BTN_COUNT][3],
                                 struct SandGrain sand[MENU_BTN_COUNT][MENU_SAND_GRAINS]) {
    const uint16_t bg_col = RGB15(0, 0, 1);
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        for (int p = 0; p < 3; p++) {
            struct MenuSparkPt *pt = &sparks[i][p];
            if (pt->prev_active) {
                int x = pt->prev_x, y = pt->prev_y;
                if (x >= 17 && x < SCREEN_W - 17 && y >= 11 && y < SCREEN_H - 11) VRAM[y * SCREEN_W + x] = bg_col;
                pt->prev_active = 0;
            }
        }
        for (int g = 0; g < MENU_SAND_GRAINS; g++) {
            struct SandGrain *gr = &sand[i][g];
            if (gr->prev_active) {
                int x = gr->prev_x, y = gr->prev_y;
                if (x >= 17 && x < SCREEN_W - 17 && y >= 11 && y < SCREEN_H - 11) VRAM[y * SCREEN_W + x] = bg_col;
                gr->prev_active = 0;
            }
        }
    }
}

static void draw_main_menu_row_box(int i, int selected_idx, int fill_val, int draining) {
    (void)draining; (void)fill_val;
    static const char *labels[MENU_BTN_COUNT] = { "DUEL", "DECK", "CARDS", "CASINO", "SHOP", "OPTIONS" };
    int bw = 140, bh = 13, gap = 4, bx = (SCREEN_W - bw) / 2, start_y = 42;
    int by = start_y + i * (bh + gap);
    int is_sel = (i == selected_idx);
    uint16_t neon = is_sel ? RGB15(4,30,31) : RGB15(2,15,16);
    uint16_t rim = is_sel ? RGB15(31,31,20) : dim_rgb15(neon, 1);
    fill_rect(bx, by, bw, bh, RGB15(2,1,0));
    draw_rect_outline(bx, by, bw, bh, rim);
    if (is_sel) draw_rect_outline(bx + 1, by + 1, bw - 2, bh - 2, neon);
    const char *lbl = labels[i];
    int len = 0; while (lbl[len] != '\0') len++;
    draw_text_5x7(bx + (bw - len * 6) / 2, by + 3, lbl, 1, is_sel ? RGB15(31,31,24) : RGB15(20,24,28));
}

__attribute__((unused)) static void update_main_menu_row_fill(int i, int selected_idx, int old_w, int new_w, int fill_val) {
    /* Disabled old sludge/tube fill overlay so old main menu geometry never shows through */
    (void)i; (void)selected_idx; (void)old_w; (void)new_w; (void)fill_val;
}

static __attribute__((unused)) void draw_menu_particles(struct MenuSparkPt sparks[MENU_BTN_COUNT][3], struct SandGrain sand[MENU_BTN_COUNT][MENU_SAND_GRAINS]) {
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        for (int p = 0; p < 3; p++) {
            struct MenuSparkPt *pt = &sparks[i][p];
            if (pt->active) {
                int x = pt->x, y = pt->y;
                if (x >= 17 && x < SCREEN_W - 17 && y >= 11 && y < SCREEN_H - 11 && !(x >= 42 && x < 198 && y >= 38 && y < 144)) {
                    VRAM[y * SCREEN_W + x] = pt->col; pt->prev_x = (int16_t)x; pt->prev_y = (int16_t)y; pt->prev_active = 1;
                }
            }
        }
        for (int g = 0; g < MENU_SAND_GRAINS; g++) {
            struct SandGrain *gr = &sand[i][g];
            if (gr->life > 0) {
                int x = gr->x >> 4, y = gr->y >> 4;
                if (x >= 17 && x < SCREEN_W - 17 && y >= 11 && y < SCREEN_H - 11 && !(x >= 42 && x < 198 && y >= 38 && y < 144)) {
                    VRAM[y * SCREEN_W + x] = gr->col; gr->prev_x = (int16_t)x; gr->prev_y = (int16_t)y; gr->prev_active = 1;
                }
            }
        }
    }
}

static void step_menu_sand(struct SandGrain sand[MENU_SAND_GRAINS], int cap_x, int cap_y, int spawning, uint32_t *seed) {
    for (int g = 0; g < MENU_SAND_GRAINS; g++) {
        struct SandGrain *gr = &sand[g];
        if (gr->life > 0) {
            gr->x += gr->vx; gr->y += gr->vy; gr->vy += 2; gr->life--;
            int px = gr->x >> 4, py = gr->y >> 4;
            if (px < 17 || px >= SCREEN_W - 17 || py < 11 || py >= SCREEN_H - 11) gr->life = 0;
        } else if (spawning && (lcg_next(seed) & 3u) != 0u) {
            gr->x = (int16_t)(cap_x << 4); gr->y = (int16_t)(cap_y << 4);
            gr->vx = (int16_t)(-6 - (int)(lcg_next(seed) & 15u));
            gr->vy = (int16_t)(-6 + (int)(lcg_next(seed) & 7u));
            gr->life = (uint8_t)(6 + (lcg_next(seed) & 5u));
            gr->col = prismatic_star_color(lcg_next(seed), 2);
        }
    }
}

static void step_menu_sparks(struct MenuSparkPt pts[3], int spark_val, int cap_x, int cap_y, uint32_t *seed) {
    if (spark_val <= 0) { for (int p = 0; p < 3; p++) pts[p].active = 0; return; }
    int age = MENU_SPARK_FRAMES - spark_val, bx = cap_x + age * 2;
    pts[0].x = (int16_t)(bx + (int)((lcg_next(seed) >> 30) & 1u)); pts[0].y = (int16_t)(cap_y - 3 - age); pts[0].col = prismatic_star_color(lcg_next(seed), 2); pts[0].active = 1;
    pts[1].x = (int16_t)(bx + 4 + (int)((lcg_next(seed) >> 30) & 1u)); pts[1].y = (int16_t)(cap_y + (int)((lcg_next(seed) >> 29) & 3u) - 1); pts[1].col = prismatic_star_color(lcg_next(seed), 2); pts[1].active = 1;
    pts[2].x = (int16_t)(bx + 2); pts[2].y = (int16_t)(cap_y + 3 + age); pts[2].col = prismatic_star_color(lcg_next(seed), 2); pts[2].active = 1;
}


#define CARD_CATALOG_SIZE 11000
#define PRISMATIC_FIRST_IDX 10000  /* idx 10000..10999 = cards 10001..11000 */
#define DECK_SLOT_COUNT   25

/* ========================================================================
 * BOOSTER PACK RARITY SYSTEM (bones for up to 10,000 future cards)
 * ========================================================================
 * Conceptual pool size: PACK_POOL_MAX = 11000 card IDs (1..11000).
 * Full CARD_CATALOG_SIZE (11000) procedural cards with ability levels 1-3,
 * draw spells, and rich fantasy themes now live in get_catalog_card.
 *
 * Rarity drop chart (weights out of 10000 for precision):
 *   COMMON      ~4500 / 10000  (45.00%)
 *   UNCOMMON    ~3000 / 10000  (30.00%)
 *   RARE        ~1500 / 10000  (15.00%)
 *   EPIC         ~700 / 10000   (7.00%)
 *   LEGENDARY    ~280 / 10000   (2.80%)
 *   PRISMATIC     ~20 / 10000   (0.20%)  <-- extremely rare foil
 *
 * Pack of 5: independent rolls. If any PRISMATIC is rolled, it is forced
 * to the LAST reveal slot so the holographic reveal is always dramatic.
 * ======================================================================== */
#define PACK_POOL_MAX           11000
#define PACK_SIZE               5
#define PACK_UNIT_COST          50
#define RARITY_COMMON           0
#define RARITY_UNCOMMON         1
#define RARITY_RARE             2
#define RARITY_EPIC             3
#define RARITY_LEGENDARY        4
#define RARITY_PRISMATIC        5
#define RARITY_COUNT            6

/* Cumulative rarity weights (out of 10000), per card:
 *   COMMON 82.00%  UNCOMMON 13.50%  RARE 3.40%
 *   EPIC 0.85%     LEGENDARY 0.23%  PRISMATIC 0.02%
 * Per 5-card pack that is roughly: rare-or-better 1 in 6 packs,
 * epic-or-better 1 in 18, legendary-or-better 1 in 80, prismatic
 * 1 in 1000. No forced prismatic: strong cards stay very, very rare. */
static const uint16_t k_rarity_weight_end[RARITY_COUNT] = {
    8200,   /* COMMON ends */
    9550,   /* UNCOMMON ends */
    9890,   /* RARE ends */
    9975,   /* EPIC ends */
    9998,   /* LEGENDARY ends */
    10000   /* PRISMATIC ends */
};

/* Strength band weights (out of 10000). Catalog power grows with the
 * index (power = 1 + idx/500, capped), so the index band is rolled
 * separately and high bands are heavily thinned out: idx 0..999 is
 * 40% of all drops, idx 6000+ (max power) is only 3% combined, and
 * idx 9000+ is 0.35%. A strong card therefore has to win the rarity
 * roll AND the band roll, which is what makes finishing all 10000
 * cards a forever chase instead of a few hundred packs. */
static const uint16_t k_pack_band_weight_end[10] = {
    4000, 6700, 8200, 9000, 9450, 9700, 9840, 9920, 9965, 10000
};

static __attribute__((unused)) const char *const k_rarity_name[RARITY_COUNT] = {
    "COMMON", "UNCOMMON", "RARE", "EPIC", "LEGENDARY", "PRISMATIC"
};

/* Map a known catalog index (0..CARD_CATALOG_SIZE-1) onto a default rarity
 * so existing cards already occupy the tiers. Higher cost / special tiers
 * trend rarer. Future real card defs will carry an explicit rarity field. */
static int catalog_default_rarity(int idx) {
    if (idx <= 0) return RARITY_COMMON;
    if (idx >= PRISMATIC_FIRST_IDX) return RARITY_PRISMATIC;
    /* Spread across 0..9999 with proper rarity distribution matching pack weights */
    int band = idx / 50;          /* 0..199 */
    int sub = idx % 50;
    /* Legendary denser at high indices, still rare overall */
    if (sub == 49 || (band >= 180 && sub % 7 == 0)) return RARITY_LEGENDARY;
    if (sub == 48 || sub == 47) return RARITY_EPIC;
    if (sub >= 40) return RARITY_RARE;
    if (sub >= 25) return RARITY_UNCOMMON;
    return RARITY_COMMON;
}

/* Uniform-ish 0..n-1 from the top bits of the LCG (no software divide). */
static uint32_t pack_rand_below(uint32_t *seed, uint32_t n) {
    if (n <= 1u) return 0u;
    return ((lcg_next(seed) >> 16) * n) >> 16;
}

/* Roll one rarity according to the weight chart */
static int pack_roll_rarity(uint32_t *seed) {
    uint32_t r = pack_rand_below(seed, 10000u);
    for (int i = 0; i < RARITY_COUNT; i++) {
        if (r < (uint32_t)k_rarity_weight_end[i]) return i;
    }
    return RARITY_COMMON;
}

/* Roll one strength band (idx/1000) according to the band chart. */
static int pack_roll_band(uint32_t *seed) {
    uint32_t r = pack_rand_below(seed, 10000u);
    for (int i = 0; i < 10; i++) {
        if (r < (uint32_t)k_pack_band_weight_end[i]) return i;
    }
    return 0;
}

/* Pick a catalog card of the wanted rarity inside a rolled strength
 * band. Rejection sampling inside the band replaces the old reservoir
 * scan over all 10000 indices (which also made every pack lag): every
 * band holds every non-prismatic rarity, so the bounded scan at the
 * end always finds one. PRISMATIC picks uniformly from the 1000
 * prismatic-only indices; their rarity roll is already the gate. */
static int pack_pick_catalog_for_rarity(int want_rarity, uint32_t *seed) {
    if (want_rarity == RARITY_PRISMATIC) {
        return PRISMATIC_FIRST_IDX + (int)pack_rand_below(seed, 1000u);
    }
    int base = pack_roll_band(seed) * 1000;
    for (int tries = 0; tries < 192; tries++) {
        int idx = base + (int)pack_rand_below(seed, 1000u);
        if (idx > 0 && catalog_default_rarity(idx) == want_rarity) return idx;
    }
    {
        int start = (int)pack_rand_below(seed, 1000u);
        for (int k = 0; k < 1000; k++) {
            int off = start + k;
            if (off >= 1000) off -= 1000;
            int idx = base + off;
            if (idx > 0 && catalog_default_rarity(idx) == want_rarity) return idx;
        }
    }
    return 1; /* unreachable: every band contains every non-prismatic rarity */
}

/* Fill a PACK_SIZE array of cards for a booster, with the catalog index
 * and rolled rarity of each card so the shop can add them to the
 * collection and label the reveal. No duplicate index inside one pack.
 * Cards are sorted weakest-first so the best card flips last. */
static void pack_generate_cards(struct Card out[PACK_SIZE], int out_idx[PACK_SIZE],
                                int out_rarity[PACK_SIZE], uint32_t *seed, int force_prismatic) {
    int have_prismatic = 0;
    for (int i = 0; i < PACK_SIZE; i++) {
        int rarity = pack_roll_rarity(seed);
        /* First pack of a new save: if none rolled naturally, the last
         * slot becomes a random Prismatic. */
        if (force_prismatic && !have_prismatic && i == PACK_SIZE - 1) rarity = RARITY_PRISMATIC;
        if (rarity == RARITY_PRISMATIC) have_prismatic = 1;
        int idx = pack_pick_catalog_for_rarity(rarity, seed);
        for (int tries = 0; tries < 8; tries++) {
            int dup = 0;
            for (int j = 0; j < i; j++) if (out_idx[j] == idx) dup = 1;
            if (!dup) break;
            idx = pack_pick_catalog_for_rarity(rarity, seed);
        }
        out_idx[i] = idx;
        out_rarity[i] = rarity;
        get_catalog_card(idx, &out[i]);
        if (rarity == RARITY_PRISMATIC) out[i].foil |= CARD_META_FOIL_MASK;
        else out[i].foil &= (uint8_t)~CARD_META_FOIL_MASK;
    }
    for (int i = 0; i < PACK_SIZE - 1; i++) {
        for (int j = i + 1; j < PACK_SIZE; j++) {
            if (out_rarity[j] < out_rarity[i] ||
                (out_rarity[j] == out_rarity[i] && out_idx[j] < out_idx[i])) {
                struct Card tmp_card;
                int tmp_idx = out_idx[i], tmp_rarity = out_rarity[i];
                copy_card(&tmp_card, &out[i]);
                copy_card(&out[i], &out[j]);
                copy_card(&out[j], &tmp_card);
                out_idx[i] = out_idx[j]; out_idx[j] = tmp_idx;
                out_rarity[i] = out_rarity[j]; out_rarity[j] = tmp_rarity;
            }
        }
    }
}


struct CardDef {
    uint8_t id, kind;
    int8_t atk, def, hp;
    uint8_t flags, spell_effect;
    const char *name;
};


/* 10 save slots: each holds up to DECK_SIZE catalog indices (1..CARD_CATALOG_SIZE-1) */
EWRAM_BSS static uint16_t deck_slots[DECK_SLOT_COUNT][DECK_SIZE];
EWRAM_BSS static uint8_t deck_counts[DECK_SLOT_COUNT];
static int active_deck_slot = 0;   /* which slot is used when a duel starts */
static int deck_slots_inited = 0;
static __attribute__((unused)) int gallery_idx = 0;
static int deck_view_slot = 0;     /* slot currently being edited (0..9) */
static int deck_focus_pane = 0;    /* 0 = deck list, 1 = unlocked card list */
static int deck_list_cursor = 0;   /* row in the deck list (one row per unique card) */
static int deck_pool_cursor = 0;   /* row in the unlocked card list */
static int deck_sort_mode = 0;     /* 0 = SORT OWNED (default), see card_sort_labels */
static int deck_hold_frames = 0;
static int deck_builder_shell_drawn = 0;
static int deck_insp_mode = 0; /* 0=list, 1=full art, 2=details */
static enum ArtSide deck_insp_art = ART_FRONT;
static enum DetailSide deck_insp_detail = DETAIL_DESC;

/* Default legal 40-card starter: catalog indices, incl. 2 continuous
 * spells (2003 Nebula Mend, 2000 Starburn Aura), 4 secrets, 2 gear. */
static const uint16_t k_starter_indices[DECK_MIN] = {
    /* Balanced weak starter: mostly 1/1–2/2 creatures, cheap tools, 1 dmg + 1 heal continuous */
    1, 1, 8, 8, 11, 11, 12, 12, 13, 13,
    14, 14, 21, 21, 22, 22, 23, 23, 24, 24,
    25, 31, 32, 33, 34, 41, 42, 15, 16, 17,
    18, 55, 75, 76, 19, 27, 28, 2000, 2003, 65
};

static void init_deck_slots(void) {
    if (deck_slots_inited) return;
    for (int s = 0; s < DECK_SLOT_COUNT; s++) {
        deck_counts[s] = 0;
        for (int i = 0; i < DECK_SIZE; i++) deck_slots[s][i] = 0;
    }
    /* Slot 0 starts as the 40-card starter deck so duels work out of the box */
    for (int i = 0; i < DECK_MIN; i++) {
        deck_slots[0][i] = k_starter_indices[i];
    }
    deck_counts[0] = DECK_MIN;
    active_deck_slot = 0;
    deck_view_slot = 0;
    deck_slots_inited = 1;
}

static uint8_t compute_balanced_mana_cost(const struct Card *c) {
    if (!c || !c->active) return 0;
    if (c->card_id == 1) return 0; /* The Coin */
    int effect_count = 0;
    if (c->kind == CARD_CREATURE) {
        if (c->flags & FLAG_RUSH) effect_count++;
        if (c->flags & FLAG_REGEN) effect_count++;
        if (c->flags & FLAG_TAUNT) effect_count++;
        if (c->flags & FLAG_SHIELD) effect_count++;
        int stat_sum = (int)c->atk + (int)c->hp;
        int cost;
        if (c->atk <= 1 && c->hp <= 1) {
            cost = (effect_count > 0) ? 1 : 0;
        } else {
            cost = (stat_sum + 1) / 2;
            if (cost < 1) cost = 1;
            if (effect_count > 0) cost += 1;
            if (effect_count >= 2) cost += 1;
        }
        if ((c->flags & FLAG_SHIELD) && cost < 2) cost = 2;
        if (cost < 0) cost = 0;
        if (cost > MAX_MANA) cost = MAX_MANA;
        return (uint8_t)cost;
    }
    if (c->kind == CARD_SPELL) {
        int base;
        if (c->spell_effect == SPELL_BLACKHOLE) base = 6;
        else if (c->spell_effect == SPELL_CONT) base = (c->cost >= 1 && c->cost <= MAX_MANA) ? (int)c->cost : 3;
        else if (c->spell_effect == SPELL_HEAL) base = (c->atk > 0) ? (1 + (int)c->hp / 2) : (2 + (int)c->hp / 2);
        else if (c->spell_effect == SPELL_DRAW) base = (c->atk >= 3) ? 5 : ((c->atk == 2) ? 3 : 1);
        else base = 1 + (int)c->atk / 2;
        if (base < 1) base = 1;
        if (base > MAX_MANA) base = MAX_MANA;
        return (uint8_t)base;
    }
    if (c->kind == CARD_TRAP) {
        int base = 2;
        if (c->spell_effect == SPELL_BLACKHOLE) base = 5;
        else if (c->spell_effect == SPELL_HEAL) base = (c->atk > 0) ? 3 : 2;
        else if (c->spell_effect == SPELL_FIREBOLT) base = 3;
        else if (c->spell_effect == SPELL_DIRECT) base = 2;
        else if (c->spell_effect == SPELL_DRAW) base = 2;
        return (uint8_t)base;
    }
    /* GEAR */
    int gcost = 1 + ((int)c->atk + (int)c->hp) / 3;
    if (gcost < 1) gcost = 1;
    if (gcost > 6) gcost = 6;
    return (uint8_t)gcost;
}

static void get_catalog_card(int idx, struct Card *out) {
    /* Full 0..10999 catalog. Procedural balanced generation with rarity-aware
     * ability levels (Shield/Rush/Regen 1-3), draw spells, and rich themes:
     * Mimics, Goblins, Fairies, Elves, Dwarves, Demons, Spirits, Constructs,
     * Halflings, Knights, Mages, Beasts, Angels, Dragons, etc. */
    zero_card(out);
    if (idx < 0) idx = 0;
    if (idx >= CARD_CATALOG_SIZE) idx = CARD_CATALOG_SIZE - 1;
    out->active = 1;
    out->card_id = (uint16_t)(idx + 1); /* coin stays 1 */
    card_set_origin_hand(out, -1);
    out->gear_slot = -1;
    out->foil = 0;

    if (idx == 0) {
        out->kind = CARD_SPELL;
        out->spell_effect = SPELL_DIRECT;
        out->atk = 0; out->hp = 0; out->cost = 0;
        out->card_id = 1;
        return;
    }

    /* Continuous spells kept at 2000-2004 for compatibility */
    if (idx >= 2000 && idx <= 2004) {
        out->kind = CARD_SPELL;
        out->spell_effect = SPELL_CONT;
        out->card_id = (uint16_t)idx;
        out->flags = (uint8_t)(idx - 2000);
        switch (idx - 2000) {
            case 0: out->atk = 1; out->hp = 0; out->cost = 2; break;
            case 1: out->atk = 0; out->hp = 2; out->cost = 3; break;
            case 2: out->atk = 1; out->hp = 0; out->cost = 3; break;
            case 3: out->atk = 0; out->hp = 1; out->cost = 2; break;
            case 4: out->atk = 1; out->hp = 1; out->cost = 4; break;
        }
        return;
    }

    /* Signature Mimics 1-10 (legacy) */
    if (idx >= 1 && idx <= 10) {
        out->kind = CARD_CREATURE;
        switch (idx) {
            case 1:  out->atk = 1; out->hp = 1; out->flags = 0; break;
            case 2:  out->atk = 2; out->hp = 2; card_set_ability_levels(out, 0, 0, 1); break;
            case 3:  out->atk = 3; out->hp = 2; card_set_ability_levels(out, 0, 1, 0); break;
            case 4:  out->atk = 1; out->hp = 2; card_set_ability_levels(out, 0, 1, 1); break;
            case 5:  out->atk = 5; out->hp = 6; out->flags = FLAG_TAUNT; break;
            case 6:  out->atk = 3; out->hp = 9; out->flags = FLAG_TAUNT; break;
            case 7:  out->atk = 2; out->hp = 3; card_set_ability_levels(out, 0, 1, 0); out->flags |= FLAG_TAUNT; break;
            case 8:  out->atk = 1; out->hp = 1; card_set_ability_levels(out, 1, 0, 0); break;
            case 9:  out->atk = 3; out->hp = 2; card_set_ability_levels(out, 1, 0, 0); break;
            case 10: out->atk = 4; out->hp = 2; card_set_ability_levels(out, 1, 0, 0); break;
        }
        out->cost = compute_balanced_mana_cost(out);
        return;
    }

    /* PRISMATIC cards 10001..11000: idx 10000..10999, all creatures.
     * type = n % 5 (200 each), first word = (n / 5) % 36,
     * middle word = (n / 5) / 36 (power tier 0..5). Names live in
     * catalog_short_name() and use the same fields. */
    if (idx >= PRISMATIC_FIRST_IDX) {
        int n = idx - PRISMATIC_FIRST_IDX;
        int type = n % 5;          /* DRAGON ANGEL DEMON ARCHDEMON ARCHANGEL */
        int q = n / 5;
        int first = q % 36;
        int mid = q / 36;          /* 0..5 */
        static const int8_t base_atk[5] = { 11, 9, 12, 13, 10 };
        static const int8_t base_hp[5]  = { 12, 13, 10, 12, 14 };
        int atk = base_atk[type] - 2 + (mid + 1) / 2 + (((first * 7 + mid * 3 + type) % 3) - 1);
        int hp  = base_hp[type]  - 2 + mid / 2       + (((first * 5 + mid * 11 + type * 2) % 3) - 1);
        unsigned int rush = 0, regen = 0, shield = 0;
        out->kind = CARD_CREATURE;
        out->foil = CARD_META_FOIL_MASK;
        switch (type) {
            case 0:  shield = 2 + (mid >= 5); break;                              /* DRAGON */
            case 1:  regen = 2 + (mid >= 4); shield = 1 + (mid >= 3); break;      /* ANGEL */
            case 2:  rush = 2 + (mid >= 4); shield = 1; break;                    /* DEMON */
            case 3:  rush = 1 + (mid >= 3); shield = 2; break;                    /* ARCHDEMON */
            default: regen = 2 + (mid >= 3); shield = 2; break;                   /* ARCHANGEL */
        }
        out->atk = (int8_t)atk;
        out->hp = (int8_t)hp;
        card_set_ability_levels(out, rush, regen, shield);
        if (type == 0 || type == 3) out->flags |= FLAG_TAUNT;
        out->cost = (uint8_t)(8 + mid / 2 + ((type >= 3 && mid < 4) ? 1 : 0));
        if (out->cost > MAX_MANA) out->cost = MAX_MANA;
        return;
    }

    /* Rarity proxy from index (higher bands = higher potential power) */
    int rarity = catalog_default_rarity(idx); /* 0 Common .. 5 Prismatic */
    int power = 1 + (idx / 500);               /* gentle power curve 1..20 */
    if (power > 12) power = 12;

    int slot_mod = idx % 25; /* expanded cycle for more spell/trap/draw density */

    /* DRAW spells: ~4% of catalog, cost 1-4 based on draw amount */
    if (slot_mod == 20 || slot_mod == 21) {
        out->kind = CARD_SPELL;
        out->spell_effect = SPELL_DRAW;
        int draws = 1 + (idx % 3); /* 1, 2 or 3 */
        if (rarity >= RARITY_EPIC) draws = 2 + (idx % 2); /* 2-3 for epic+ */
        if (draws > 3) draws = 3;
        out->atk = (int8_t)draws; /* reuse atk as draw count */
        out->hp = 0;
        out->cost = (uint8_t)(draws == 1 ? 1 : (draws == 2 ? 3 : 5));
        if (rarity >= RARITY_LEGENDARY && draws >= 2) out->cost = (uint8_t)(out->cost > 1 ? out->cost - 1 : 1);
        return;
    }

    /* Traps / Secrets */
    if (slot_mod == 17 || slot_mod == 18) {
        out->kind = CARD_TRAP;
        out->atk = 0; out->hp = 1;
        int sm = (idx / 25) % 6;
        if (sm == 0) { out->spell_effect = SPELL_DIRECT; out->atk = (int8_t)(2 + power / 4); }
        else if (sm == 1) { out->spell_effect = SPELL_FIREBOLT; out->atk = (int8_t)(2 + power / 5); }
        else if (sm == 2) { out->spell_effect = SPELL_BLACKHOLE; out->atk = 0; }
        else if (sm == 3) { out->spell_effect = SPELL_HEAL; out->hp = (int8_t)(2 + power / 4); }
        else if (sm == 4) { out->spell_effect = SPELL_HEAL; out->atk = 1; out->hp = (int8_t)(2 + power / 5); }
        else { out->spell_effect = SPELL_DRAW; out->atk = 1; } /* trap that draws 1 */
        out->cost = compute_balanced_mana_cost(out);
        return;
    }

    /* Spells */
    if (slot_mod == 15 || slot_mod == 16) {
        out->kind = CARD_SPELL;
        int sm = (idx / 20) % 6;
        if (sm == 0) { out->spell_effect = SPELL_DIRECT; out->atk = (int8_t)(2 + power / 3); out->hp = 0; }
        else if (sm == 1) { out->spell_effect = SPELL_FIREBOLT; out->atk = (int8_t)(1 + power / 3); out->hp = 0; }
        else if (sm == 2) { out->spell_effect = SPELL_BLACKHOLE; out->atk = 0; out->hp = 0; }
        else if (sm == 3) { out->spell_effect = SPELL_HEAL; out->atk = 0; out->hp = (int8_t)(2 + power / 3); }
        else if (sm == 4) { out->spell_effect = SPELL_HEAL; out->atk = 1; out->hp = (int8_t)(2 + power / 4); }
        else { out->spell_effect = SPELL_DRAW; out->atk = (int8_t)(1 + (rarity >= RARITY_RARE ? 1 : 0)); out->hp = 0; }
        out->cost = compute_balanced_mana_cost(out);
        if (out->spell_effect == SPELL_DRAW) out->cost = (uint8_t)(out->atk == 1 ? 1 : 3);
        return;
    }

    /* Gear */
    if (slot_mod == 19 || slot_mod == 24) {
        out->kind = CARD_GEAR;
        out->atk = (int8_t)(1 + (idx % 5) + power / 6);
        out->hp = (int8_t)(1 + ((idx / 7) % 4) + power / 8);
        if (out->atk > 8) out->atk = 8;
        if (out->hp > 8) out->hp = 8;
        out->cost = compute_balanced_mana_cost(out);
        return;
    }

    /* Creatures – full themed generation with ability levels */
    out->kind = CARD_CREATURE;
    int band = (idx / 40) % 16; /* 16 themes */
    int atk = 1 + (power / 3) + (band % 3);
    int hp  = 1 + (power / 2) + ((band / 2) % 3);
    if (atk < 1) atk = 1;
    if (hp < 1) hp = 1;
    if (atk > 12) atk = 12;
    if (hp > 14) hp = 14;

    unsigned int rush = 0, regen = 0, shield = 0;
    uint8_t extra_flags = 0;

    /* Ability distribution by rarity + band */
    int roll = (idx * 17 + band * 3) % 100;
    if (rarity >= RARITY_LEGENDARY) {
        if (roll < 35) shield = 2 + (roll % 2); /* 2-3 */
        else if (roll < 55) rush = 2 + (roll % 2);
        else if (roll < 75) regen = 2 + (roll % 2);
        else if (roll < 90) { shield = 1; rush = 1; }
        else { regen = 1; shield = 1; }
        if (roll % 5 == 0) extra_flags |= FLAG_TAUNT;
    } else if (rarity >= RARITY_EPIC) {
        if (roll < 30) shield = 1 + (roll % 2);
        else if (roll < 50) rush = 1 + (roll % 2);
        else if (roll < 70) regen = 1 + (roll % 2);
        else if (roll < 85) extra_flags |= FLAG_TAUNT;
        else { shield = 1; extra_flags |= FLAG_TAUNT; }
    } else if (rarity >= RARITY_RARE) {
        if (roll < 25) shield = 1;
        else if (roll < 45) rush = 1;
        else if (roll < 60) regen = 1;
        else if (roll < 75) extra_flags |= FLAG_TAUNT;
    } else if (rarity >= RARITY_UNCOMMON) {
        if (roll < 18) shield = 1;
        else if (roll < 35) rush = 1;
        else if (roll < 50) regen = 1;
        else if (roll < 60) extra_flags |= FLAG_TAUNT;
    } else { /* common */
        if (roll < 12) shield = 1;
        else if (roll < 24) rush = 1;
        else if (roll < 32) regen = 1;
        else if (roll < 40) extra_flags |= FLAG_TAUNT;
    }

    /* Theme flavor adjustments (Demons tankier, Fairies rushier, Constructs shieldier, etc.) */
    if (band == 0) { /* Mimics */ }
    else if (band == 1) { /* Goblins */ if (rush < 1 && roll % 3 == 0) rush = 1; }
    else if (band == 2) { /* Fairies */ if (rush < 1) rush = 1; atk = (atk > 1) ? atk - 1 : 1; }
    else if (band == 3) { /* Elves */ if (regen < 1 && roll % 2 == 0) regen = 1; }
    else if (band == 4) { /* Dwarves */ if (shield < 1) shield = 1; hp += 1; }
    else if (band == 5) { /* Demons */ atk += 1; if (shield < 1 && roll % 2) shield = 1; }
    else if (band == 6) { /* Spirits */ if (regen < 1) regen = 1; }
    else if (band == 7) { /* Constructs */ if (shield < 1) shield = 1; if (rarity >= RARITY_RARE && shield < 2) shield = 2; }
    else if (band == 8) { /* Halflings */ if (rush < 1) rush = 1; hp = (hp > 1) ? hp - 1 : 1; }
    else if (band == 9) { /* Knights */ extra_flags |= FLAG_TAUNT; if (shield < 1) shield = 1; }
    else if (band == 10) { /* Mages */ if (regen < 1) regen = 1; }
    else if (band == 11) { /* Beasts */ atk += 1; }
    else if (band == 12) { /* Angels */ if (regen < 1) regen = 1; if (shield < 1) shield = 1; }
    else if (band == 13) { /* Dragons */ atk += 1; hp += 1; if (rarity >= RARITY_EPIC && shield < 2) shield = 2; }
    else if (band == 14) { /* Undead */ if (regen < 1) regen = 1; }
    else { /* Elementals */ if (rush < 1 && roll % 2) rush = 1; if (shield < 1 && roll % 3 == 0) shield = 1; }

    if (shield > 3) shield = 3;
    if (rush > 3) rush = 3;
    if (regen > 3) regen = 3;

    out->atk = clamp_stat_35(atk);
    out->hp = clamp_stat_35(hp);
    card_set_ability_levels(out, rush, regen, shield);
    out->flags |= extra_flags;
    out->cost = compute_balanced_mana_cost(out);
    /* Higher ability levels cost a bit more */
    if (shield >= 2 || rush >= 2 || regen >= 2) {
        if (out->cost < MAX_MANA) out->cost++;
    }
    if (shield >= 3 || rush >= 3 || regen >= 3) {
        if (out->cost < MAX_MANA) out->cost++;
    }
}

static int deck_count_copies(int slot, int cat_idx) {
    int n = 0;
    int lim = deck_counts[slot];
    if (lim > DECK_SIZE) lim = DECK_SIZE;
    for (int i = 0; i < lim; i++) if (deck_slots[slot][i] == cat_idx) n++;
    return n;
}

static __attribute__((unused)) void deck_fill_starter(int slot) {
    if (slot < 0 || slot >= DECK_SLOT_COUNT) return;
    for (int i = 0; i < DECK_MIN; i++) deck_slots[slot][i] = k_starter_indices[i];
    deck_counts[slot] = DECK_MIN;
}

static __attribute__((unused)) void deck_clear(int slot) {
    if (slot < 0 || slot >= DECK_SLOT_COUNT) return;
    deck_counts[slot] = 0;
    deck_list_cursor = 0;
}

/* ---- Card names ----------------------------------------------------
 * Every catalog name is generated from the same index fields that
 * get_catalog_card() uses to build the card, so the name always matches
 * the card: creature names end in their theme-band type (Mimic, Goblin,
 * Fairy, ...), direct spells blast, firebolts hit one target, blackholes
 * wipe, party/single heals use different noun sets, draw spells end in a
 * roman numeral equal to the draw count, traps name what they trigger,
 * and gear is material + item. Roman numerals appear on spells only.
 * The first 10,000 names are unique and at most 15 chars. The 1000
 * PRISMATIC names (idx 10000..10999) are first + middle + type and
 * run up to 23 chars, so name buffers are 24 bytes. Tables are
 * const (ROM): no EWRAM cost.
 *
 * Uniqueness comes from an occurrence count within each subtype (the
 * t / occ values below), never from raw index bits: several subtypes are
 * fed by two different index patterns, and bit fields collide there. */

static const char *const k_sig_names[11] = {
    "MANA COIN", "BABY MIMIC", "ONION MIMIC", "BONSAI MIMIC", "EGG MIMIC", "CHEST MIMIC", "PLANET MIMIC", "PUMPKIN MIMIC",
    "ROOMBA MIMIC", "PITBULL MIMIC", "DRONE MIMIC"
};
static const char *const k_cont_names[5] = {
    "BANE AURA", "MEND AURA", "STORM AURA", "ALLY AURA", "DRAIN AURA"
};
/* PRISMATIC name parts: 36 first words x 6 middle words x 5 types,
 * indexed exactly as in get_catalog_card() so name matches card. */
static const char *const k_prismatic_first[36] = {
    "GRAND", "EPIC", "LEGENDARY", "MYTHIC", "HUGE", "KING",
    "GIANT", "TIME", "SPACE", "QUANTUM", "STAR", "SUN",
    "MOON", "NIGHT", "HELL", "HIGH", "WISH", "COMET",
    "UNDEAD", "SOUL", "MIGHTY", "MIMIC", "PHASE", "LUSTER",
    "EBONY", "IVORY", "GEMSTONE", "FEAR", "WRATHFUL", "FAE",
    "GREEDY", "HATEFUL", "FALLEN", "RISEN", "HOLLOW", "GHOSTLY"
};
static const char *const k_prismatic_mid[6] = {
    "ASH", "ICE", "ORB", "SKY", "EYE", "WAR"
};
static const char *const k_prismatic_type[5] = {
    "DRAGON", "ANGEL", "DEMON", "ARCHDEMON", "ARCHANGEL"
};
static const char *const k_creature_prefix[32] = {
    "OLD", "NEW", "BIG", "RED", "BLUE", "GOLD", "ICE", "FIRE",
    "DARK", "SUN", "MOON", "STAR", "SKY", "SEA", "IRON", "BONE",
    "ASH", "WOOD", "ROCK", "SAND", "WIND", "COLD", "HOT", "WILD",
    "WISE", "FAST", "SLOW", "TINY", "TALL", "DEEP", "PALE", "BOLD"
};
static const char *const k_creature_core[16] = {
    "RED", "BLUE", "GRAY", "GOLD", "DARK", "PALE", "WARM", "COOL",
    "FIRE", "ICE", "WIND", "ROCK", "WOOD", "IRON", "STAR", "MOON"
};
static const char *const k_creature_ending[16] = {
    "OLD", "NEW", "BIG", "IRON", "GOLD", "ROCK", "WOOD", "FIRE",
    "ICE", "DARK", "SKY", "SEA", "ASH", "SAND", "BONE", "STAR"
};
static const char *const k_creature_type[16] = {
    "MIMIC", "GOBLIN", "FAIRY", "ELF", "DWARF", "DEMON", "SPIRIT", "CONSTRUCT",
    "HALFLING", "KNIGHT", "MAGE", "BEAST", "ANGEL", "DRAGON", "UNDEAD", "ELEMENTAL"
};
static const char *const k_roman[8] = {
    "I", "II", "III", "IV", "V", "VI", "VII", "VIII"
};
/* Spell word rows: 0 direct, 1 firebolt, 2 blackhole, 3 party heal, 4 single heal */
static const char *const k_spell_adj[5][16] = {
    { "ACID", "ASH", "BANE", "BONE", "CLAW", "COAL", "DARK", "DOOM",
      "FANG", "FIRE", "HEX", "IRON", "LAVA", "NOX", "PYRE", "VOID" },
    { "ACID", "ASH", "BONE", "CLAW", "COAL", "DARK", "FANG", "FIRE",
      "GRIM", "HEX", "IRON", "LAVA", "NOX", "PYRE", "VOID", "WIND" },
    { "VOID", "DARK", "STAR", "MOON", "DEEP", "GRIM", "NOX", "ASH",
      "COAL", "IRON", "BONE", "HEX", "DOOM", "RUIN", "BANE", "END" },
    { "HOLY", "LIFE", "DAWN", "PURE", "SOFT", "WARM", "CALM", "FAIR",
      "TRUE", "KIND", "GOOD", "LOVE", "HOPE", "GOLD", "JADE", "ROSE" },
    { "HOLY", "LIFE", "DAWN", "PURE", "SOFT", "WARM", "CALM", "FAIR",
      "TRUE", "KIND", "GOOD", "LOVE", "HOPE", "GOLD", "JADE", "ROSE" }
};
static const char *const k_spell_noun[5][16] = {
    { "BLAST", "SMITE", "WRATH", "FALL", "RAIN", "STORM", "PULSE", "BEAM",
      "WAVE", "CURSE", "QUAKE", "ERUPT", "NOVA", "FLOOD", "SHOCK", "SPARK" },
    { "BOLT", "LANCE", "SPIKE", "SHARD", "ARROW", "SPEAR", "DART", "FLAME",
      "BLAZE", "STING", "BITE", "THORN", "VENOM", "BLADE", "SLASH", "SHOT" },
    { "RIFT", "MAW", "HOLE", "GATE", "PURGE", "WIPE", "FALL", "ABYSS",
      "NOVA", "CORE", "CHASM", "GULF", "UMBRA", "SHADE", "GLOOM", "DREAD" },
    { "WAVE", "RAIN", "SONG", "GLOW", "BOON", "GIFT", "TIDE", "LIGHT",
      "BLOOM", "AURA", "HALO", "VEIL", "MIST", "WELL", "CHANT", "HYMN" },
    { "TOUCH", "KISS", "MEND", "CURE", "SEAL", "RUNE", "CHARM", "GRACE",
      "BALM", "SALVE", "PALM", "WORD", "BLESS", "TONIC", "VIAL", "HERB" }
};
static const char *const k_draw_adj[32] = {
    "SAGE", "WISE", "KEEN", "DEEP", "CALM", "PURE", "TRUE", "FAIR",
    "BOLD", "WILD", "SWIFT", "QUICK", "SHARP", "CLEAR", "LUCID", "ELDER",
    "OLD", "NEW", "LOST", "OPEN", "RUNIC", "STAR", "MOON", "DAWN",
    "DUSK", "NIGHT", "ARCANE", "MYSTIC", "SECRET", "HIDDEN", "BRIGHT", "ASTUTE"
};
static const char *const k_draw_noun[32] = {
    "PAGE", "TOME", "BOOK", "LORE", "MARK", "SIGN", "TEXT", "TALE",
    "MYTH", "MAP", "KEY", "DOOR", "PORT", "PATH", "EYE", "MIND",
    "IDEA", "PLAN", "CLUE", "HINT", "SEED", "NOTE", "LIST", "DECK",
    "CARD", "HAND", "DRAW", "LEAF", "ROOT", "STAR", "MOON", "DAWN"
};
/* Trap word rows: spell rows 0..4, plus 5 draw */
static const char *const k_trap_adj[6][16] = {
    { "ACID", "ASH", "BANE", "BONE", "CLAW", "COAL", "DARK", "DOOM",
      "FANG", "FIRE", "HEX", "IRON", "LAVA", "NOX", "PYRE", "VOID" },
    { "EMBER", "FLAME", "ACID", "ASH", "COAL", "FIRE", "LAVA", "PYRE",
      "STORM", "FROST", "VENOM", "THORN", "BLOOD", "BLADE", "SHARD", "SPIKE" },
    { "VOID", "DARK", "STAR", "MOON", "DEEP", "GRIM", "NOX", "ASH",
      "COAL", "IRON", "BONE", "HEX", "DOOM", "RUIN", "BANE", "END" },
    { "HOLY", "LIFE", "DAWN", "PURE", "SOFT", "WARM", "CALM", "FAIR",
      "TRUE", "KIND", "GOOD", "LOVE", "HOPE", "GOLD", "JADE", "ROSE" },
    { "HOLY", "LIFE", "DAWN", "PURE", "SOFT", "WARM", "CALM", "FAIR",
      "TRUE", "KIND", "GOOD", "LOVE", "HOPE", "GOLD", "JADE", "ROSE" },
    { "SAGE", "WISE", "KEEN", "DEEP", "CALM", "PURE", "TRUE", "FAIR",
      "BOLD", "WILD", "SWIFT", "QUICK", "SHARP", "CLEAR", "LUCID", "ELDER" }
};
static const char *const k_trap_noun[6][16] = {
    { "ZAP", "SNAP", "SPIKE", "THORN", "TRAP", "SHOCK", "BOLT", "CURSE",
      "STING", "BITE", "REND", "SLASH", "SHOT", "SNARE", "AMBUSH", "TEETH" },
    { "WAVE", "RAIN", "BLAST", "SURGE", "PULSE", "BLAZE", "SPRAY", "SHOWER",
      "HAIL", "SLEET", "VOLLEY", "TEMPEST", "FLARE", "SPARK", "QUAKE", "ERUPT" },
    { "RIFT", "MAW", "HOLE", "GATE", "PURGE", "WIPE", "FALL", "ABYSS",
      "NOVA", "CORE", "CHASM", "GULF", "UMBRA", "SHADE", "GLOOM", "DREAD" },
    { "MEND", "HEAL", "BOON", "GIFT", "SONG", "HYMN", "AURA", "HALO",
      "VEIL", "BLESS", "GRACE", "MERCY", "PEACE", "GUARD", "AEGIS", "WARD" },
    { "LIFE", "TOUCH", "KISS", "CURE", "SEAL", "RUNE", "CHARM", "BALM",
      "SALVE", "HAND", "WORD", "TONIC", "VIAL", "HERB", "ROOT", "LEAF" },
    { "PAGE", "TOME", "BOOK", "LORE", "IDEA", "SIGN", "CLUE", "TALE",
      "HINT", "MAP", "KEY", "DOOR", "GATE", "PORT", "DECK", "CARD" }
};
static const char *const k_gear_adj[32] = {
    "IRON", "STEEL", "GOLD", "SILVER", "BRONZE", "COPPER", "MITHRIL", "ADAMANT",
    "CRYSTAL", "RUBY", "JADE", "ONYX", "PEARL", "BONE", "WOOD", "LEATHER",
    "SILK", "VELVET", "EMBER", "FROST", "STORM", "VOID", "HOLY", "DARK",
    "MOON", "STAR", "SUN", "ASH", "OAK", "ELM", "PINE", "IVORY"
};
static const char *const k_gear_noun[32] = {
    "BLADE", "SWORD", "AXE", "BOW", "SHIELD", "HELM", "ARMOR", "BOOTS",
    "GLOVE", "RING", "AMULET", "WAND", "STAFF", "ORB", "CROWN", "CAPE",
    "BELT", "DAGGER", "MACE", "FLAIL", "PIKE", "SPEAR", "LANCE", "HAMMER",
    "CLUB", "WHIP", "CHAIN", "PLATE", "MAIL", "ROBE", "HOOD", "MASK"
};
/* Fallback adjectives for non-catalog cards (see card_fallback_name).
 * None appear in the spell/trap adjective rows above; the first five
 * also avoid the draw-trap row. */
static const char *const k_fallback_adj[16] = {
    "RUNIC", "DUSK", "NIGHT", "OLD", "NEW", "ELDER", "SWIFT", "QUICK",
    "SHARP", "CLEAR", "LUCID", "BOLD", "WILD", "SAGE", "WISE", "KEEN"
};

static int catalog_name_append(char *buf, int buflen, int pos, const char *word) {
    if (pos > 0 && pos < buflen - 1) buf[pos++] = ' ';
    while (*word && pos < buflen - 1) buf[pos++] = *word++;
    buf[pos] = 0;
    return pos;
}
static __attribute__((unused)) int catalog_name_append_raw(char *buf, int buflen, int pos, const char *word) {
    while (*word && pos < buflen - 1) buf[pos++] = *word++;
    buf[pos] = 0;
    return pos;
}
/* Occurrence count of a creature within its theme band. A band is one
 * 40-index block per 640-index cycle; how many creature slots a block
 * holds depends on the block number mod 5 because the 25-slot kind
 * cycle and the 40-index band block drift against each other. */
static int creature_name_t(int idx, int *band_out) {
    static const int8_t block_creatures[5] = { 32, 24, 27, 29, 24 };
    int q = idx / 40, band = q % 16, cycle = q / 16, r = idx % 40, t = 0;
    for (int c = 0; c < cycle; c++) t += block_creatures[(16 * c + band) % 5];
    int start_slot = (40 * q) % 25;
    for (int rr = 0; rr < r; rr++) {
        int slot = (start_slot + rr) % 25;
        if (slot < 15 || slot == 22 || slot == 23) t++;
    }
    if (band == 0) t -= 11;                    /* coin + signature mimics */
    else if (band == 2 && idx > 2004) t -= 5;  /* continuous spells */
    *band_out = band;
    return t;
}
/* Occurrence count of a spell-slot spell with sub-effect sm (0..5).
 * The pattern repeats every 600 indices with 8 of each sub-effect. */
static int spell_name_occ(int idx, int sm) {
    int occ = (idx / 600) * 8, r = idx % 600;
    for (int a = 0; a < 24; a++) {
        for (int s = 0; s < 2; s++) {
            int j = 25 * a + 15 + s;
            if (j < r && (j / 20) % 6 == sm) occ++;
        }
    }
    return occ;
}
/* Occurrence count among all draw spells (draw slots + spell-slot
 * draw): 56 per 600 indices. */
static int draw_name_occ(int idx) {
    int occ = (idx / 600) * 56, r = idx % 600;
    for (int a = 0; a < 24; a++) {
        if (25 * a + 20 < r) occ++;
        if (25 * a + 21 < r) occ++;
        for (int s = 0; s < 2; s++) {
            int j = 25 * a + 15 + s;
            if (j < r && (j / 20) % 6 == 5) occ++;
        }
    }
    return occ;
}
static int catalog_draw_count(int idx) {
    int slot = idx % 25, draws;
    if (slot == 20 || slot == 21) {
        draws = 1 + idx % 3;
        if (catalog_default_rarity(idx) >= RARITY_EPIC) draws = 2 + idx % 2;
        if (draws > 3) draws = 3;
    } else {
        draws = 1 + (catalog_default_rarity(idx) >= RARITY_RARE ? 1 : 0);
    }
    return draws;
}
static void catalog_short_name(int idx, char *buf, int buflen) {
    if (buflen < 2) { if (buflen > 0) buf[0] = 0; return; }
    if (idx < 0 || idx >= CARD_CATALOG_SIZE) idx = 0;
    buf[0] = 0;
    if (idx <= 10) { catalog_name_append(buf, buflen, 0, k_sig_names[idx]); return; }
    if (idx >= 2000 && idx <= 2004) {
        catalog_name_append(buf, buflen, 0, k_cont_names[idx - 2000]);
        return;
    }
    if (idx >= PRISMATIC_FIRST_IDX) {
        int n = idx - PRISMATIC_FIRST_IDX;
        int q = n / 5;
        int pos = catalog_name_append(buf, buflen, 0, k_prismatic_first[q % 36]);
        pos = catalog_name_append(buf, buflen, pos, k_prismatic_mid[q / 36]);
        catalog_name_append(buf, buflen, pos, k_prismatic_type[n % 5]);
        return;
    }
    int slot = idx % 25;
    if (slot == 20 || slot == 21 ||
        ((slot == 15 || slot == 16) && (idx / 20) % 6 == 5)) {
        int occ = draw_name_occ(idx);
        int pos = catalog_name_append(buf, buflen, 0, k_draw_adj[occ & 31]);
        pos = catalog_name_append(buf, buflen, pos, k_draw_noun[(occ >> 5) & 31]);
        catalog_name_append(buf, buflen, pos, k_roman[catalog_draw_count(idx) - 1]);
        return;
    }
    if (slot == 17 || slot == 18) {
        int eff = (idx / 25) % 6;
        int occ = ((idx / 25) / 6) * 2 + (slot == 18 ? 1 : 0);
        int v = (occ * 37) & 255; /* scramble: spreads adjective/noun pairs */
        int pos = catalog_name_append(buf, buflen, 0, k_trap_adj[eff][v & 15]);
        catalog_name_append(buf, buflen, pos, k_trap_noun[eff][v >> 4]);
        return;
    }
    if (slot == 15 || slot == 16) {
        int eff = (idx / 20) % 6; /* 0..4 here; 5 is draw, handled above */
        int occ = spell_name_occ(idx, eff);
        int v = (occ * 37) & 2047; /* scramble: spreads roman tiers too */
        int pos = catalog_name_append(buf, buflen, 0, k_spell_adj[eff][v & 15]);
        pos = catalog_name_append(buf, buflen, pos, k_spell_noun[eff][(v >> 4) & 15]);
        catalog_name_append(buf, buflen, pos, k_roman[v >> 8]);
        return;
    }
    if (slot == 19 || slot == 24) {
        int occ = (idx / 25) * 2 + (slot == 24 ? 1 : 0);
        int pos = catalog_name_append(buf, buflen, 0, k_gear_adj[occ & 31]);
        catalog_name_append(buf, buflen, pos, k_gear_noun[(occ >> 5) & 31]);
        return;
    }
    int band, t = creature_name_t(idx, &band);
    int pos = catalog_name_append(buf, buflen, 0, k_creature_prefix[t & 31]);
    catalog_name_append(buf, buflen, pos, k_creature_type[band]);
}
/* Name for a card that is not the catalog card its card_id points at
 * (starter-deck cards): built from the card's real kind/effect, using
 * reserved words/combinations so it cannot duplicate a catalog name. */
static void card_fallback_name(const struct Card *card, char *buf, int buflen) {
    int seed = (int)card->card_id;
    buf[0] = 0;
    if (card->kind == CARD_GEAR) {
        int pos = catalog_name_append(buf, buflen, 0, k_gear_adj[seed & 31]);
        /* Gear nouns 25..31 are unused by the catalog (occ >> 5 <= 24). */
        catalog_name_append(buf, buflen, pos, k_gear_noun[25 + seed % 7]);
        return;
    }
    if (card->kind == CARD_SPELL && card->spell_effect == SPELL_DRAW) {
        int draws = card->atk;
        if (draws < 1) draws = 1;
        if (draws > 3) draws = 3;
        int pos = catalog_name_append(buf, buflen, 0, k_draw_adj[seed & 31]);
        /* Draw nouns 30..31 are unused by the catalog (occ >> 5 <= 29). */
        pos = catalog_name_append(buf, buflen, pos, k_draw_noun[30 + (seed & 1)]);
        catalog_name_append(buf, buflen, pos, k_roman[draws - 1]);
        return;
    }
    if (card->kind == CARD_SPELL || card->kind == CARD_TRAP) {
        int eff;
        switch (card->spell_effect) {
            case SPELL_FIREBOLT:  eff = 1; break;
            case SPELL_BLACKHOLE: eff = 2; break;
            case SPELL_HEAL:      eff = (card->atk > 0) ? 4 : 3; break;
            case SPELL_DRAW:      eff = 5; break; /* draw trap */
            default:              eff = 0; break;
        }
        const char *adj = (eff == 5) ? k_fallback_adj[seed % 5]
                                     : k_fallback_adj[seed & 15];
        int pos = catalog_name_append(buf, buflen, 0, adj);
        if (card->kind == CARD_TRAP) {
            catalog_name_append(buf, buflen, pos, k_trap_noun[eff][(seed >> 4) & 15]);
        } else {
            pos = catalog_name_append(buf, buflen, pos, k_spell_noun[eff][(seed >> 4) & 15]);
            catalog_name_append(buf, buflen, pos, k_roman[(seed >> 8) % 3]);
        }
        return;
    }
    /* Creature: core/ending 14..15 are unused by the catalog (t >> 5 <= 13). */
    int band = seed % 16, core = 14 + (seed & 1);
    int pos = catalog_name_append(buf, buflen, 0, k_creature_prefix[seed & 31]);
    pos = catalog_name_append(buf, buflen, pos,
        (band == 7 || band == 15) ? k_creature_ending[core] : k_creature_core[core]);
    catalog_name_append(buf, buflen, pos, k_creature_type[band]);
}

static __attribute__((unused)) void draw_card_gallery_screen(int idx) {
    struct Card c;
    get_catalog_card(idx, &c);
    uint16_t bg_col = RGB15(0,0,1), cyan = RGB15(4,30,31);
    clear_vram_fast(bg_col);
    draw_rect_outline(10, 8, SCREEN_W - 20, SCREEN_H - 16, cyan);
    draw_text_5x7(18, 14, "CARD GALLERY", 1, RGB15(31,26,6));
    char nbuf[24];
    int v = idx + 1, p = 0;
    char rev[8]; int r = 0;
    nbuf[p++] = '#';
    if (v == 0) rev[r++] = '0';
    while (v > 0) { rev[r++] = (char)('0' + v % 10); v /= 10; }
    while (r > 0) nbuf[p++] = rev[--r];
    nbuf[p++] = '/';
    { int total = CARD_CATALOG_SIZE; char trev[8]; int tr = 0;
      while (total > 0) { trev[tr++] = (char)('0' + total % 10); total /= 10; }
      while (tr > 0) nbuf[p++] = trev[--tr]; }
    nbuf[p] = '\0';
    draw_text_5x7(234 - p * 6, 14, nbuf, 1, cyan);
    draw_mini_full_card_frame(28, 42, 42, 54, 1, 0, &c, 0, bg_col, cyan, cyan, cyan);
    { char gname[24]; catalog_short_name(idx, gname, 24);
      draw_text_fit(86, 44, gname, 140, RGB15(31,31,24)); }
    draw_text_5x7(86, 60, card_type_badge(&c), 1, card_neon_color(c.kind, cyan));
    draw_text_5x7(110, 60, flag_label(c.flags), 1, RGB15(26,28,31));
    if (c.flags && !(c.kind == CARD_SPELL && c.spell_effect == SPELL_CONT)) draw_flag_icon(146, 59, c.flags, 1);
    draw_stat_icon(86, 88, 0, 1);
    draw_two_digits(98, 88, c.atk, 1, RGB15(31,24,6));
    draw_stat_icon(126, 88, 2, 1);
    draw_two_digits(138, 88, c.hp, 1, RGB15(31,24,6));
    draw_text_5x7(20, 132, "L/R CARD  U/D +10  B BACK", 1, RGB15(18,22,31));
}

/* Card collection / discovery: a card is revealed only once it is
 * owned. The starter deck's cards start owned (exactly the copies in
 * k_starter_indices); every other catalog card starts at 0 and stays
 * hidden as ??????? in the Card Index, absent from the Deck Builder
 * pool, until a booster pack pull adds the first copy. Discovery is
 * derived from the owned count, so no extra EWRAM table is needed. */
#define CARD_INV_MAX 255   /* saved as one byte per card */
EWRAM_BSS static uint16_t card_inventory[CARD_CATALOG_SIZE];
static int card_inventory_inited = 0;
static void card_inv_init(void) {
    if (card_inventory_inited) return;
    for (int i = 0; i < CARD_CATALOG_SIZE; i++) card_inventory[i] = 0;
    for (int i = 0; i < DECK_MIN; i++)
        card_inventory[k_starter_indices[i]]++;
    card_inventory_inited = 1;
}
static uint16_t card_inv_count(int idx) {
    card_inv_init();
    if (idx < 0 || idx >= CARD_CATALOG_SIZE) return 0;
    return card_inventory[idx];
}
static int card_is_discovered(int idx) {
    return card_inv_count(idx) > 0;
}
/* Name for collection screens: real name once revealed, ???????
 * (seven question marks) while the card has never been pulled. */
static void card_display_name(int idx, char *buf, int buflen) {
    if (buflen <= 0) return;
    if (card_is_discovered(idx)) {
        catalog_short_name(idx, buf, buflen);
        return;
    }
    {
        const char *hidden = "???????";
        int i = 0;
        while (hidden[i] && i < buflen - 1) { buf[i] = hidden[i]; i++; }
        buf[i] = '\0';
    }
}
static __attribute__((unused)) void card_inv_add(int idx, int amount) {
    card_inv_init();
    if (idx < 0 || idx >= CARD_CATALOG_SIZE || amount <= 0) return;
    int nv = (int)card_inventory[idx] + amount;
    card_inventory[idx] = (uint16_t)(nv > CARD_INV_MAX ? CARD_INV_MAX : nv);
}
static __attribute__((unused)) int card_inv_spend(int idx, int amount) {
    card_inv_init();
    if (idx < 0 || idx >= CARD_CATALOG_SIZE || amount <= 0) return 0;
    if ((int)card_inventory[idx] < amount) return 0;
    card_inventory[idx] = (uint16_t)((int)card_inventory[idx] - amount);
    return 1;
}

/* === WIDGET: RECORDS (lifetime stats, kept in the save) ===
 * Every counter below is fed by a hook at the moment the event happens
 * (duel start/end, card played, attack, pack pull, wager, payout), so
 * the screen itself only formats numbers. Collection totals are read
 * live from card_inventory. Nothing here writes VRAM except the page
 * draw, which runs once on entry and once per page change. */
struct SessionRecords {
    uint32_t duels_played, duels_won, duels_lost;
    uint32_t win_streak, best_win_streak;
    uint32_t wins_by_diff[4], losses_by_diff[4];
    uint32_t flawless_wins, comeback_wins, fastest_win_turns;
    uint32_t player_turns;
    uint32_t cards_played, creatures_summoned, spells_cast;
    uint32_t gear_played, traps_set, attacks_made;
    uint32_t face_damage, best_turn_face_damage, damage_taken;
    uint32_t monsters_destroyed, monsters_lost;
    uint32_t healing_done, fatigue_damage;
    uint32_t packs_opened, cards_pulled, new_cards_found;
    uint32_t rarity_pulled[RARITY_COUNT];
    uint32_t duel_mana_earned, biggest_duel_reward, shop_mana_spent;
    uint32_t casino_bets, casino_wagered, casino_payout, biggest_payout;
};
static struct SessionRecords g_records;
static int g_records_cur_turns = 0;
static uint32_t g_records_cur_turn_face = 0;
static int records_page = 0;
static void rec_add(uint32_t *field, int amt) {
    if (amt <= 0) return;
    if (*field > 4000000000u - (uint32_t)amt) *field = 4000000000u;
    else *field += (uint32_t)amt;
}
static void rec_face_damage(int amt) {
    if (amt <= 0) return;
    rec_add(&g_records.face_damage, amt);
    g_records_cur_turn_face += (uint32_t)amt;
    if (g_records_cur_turn_face > g_records.best_turn_face_damage)
        g_records.best_turn_face_damage = g_records_cur_turn_face;
}
static void rec_damage_taken(int amt) { rec_add(&g_records.damage_taken, amt); }
static void rec_duel_start(void) {
    rec_add(&g_records.duels_played, 1);
    g_records_cur_turns = 0;
    g_records_cur_turn_face = 0;
}
static void rec_player_turn_start(void) {
    rec_add(&g_records.player_turns, 1);
    g_records_cur_turns++;
    g_records_cur_turn_face = 0;
}
static void rec_duel_end(int won, int plr_hp, int difficulty) {
    if (difficulty < 0) difficulty = 0;
    if (difficulty > 3) difficulty = 3;
    if (won) {
        rec_add(&g_records.duels_won, 1);
        rec_add(&g_records.wins_by_diff[difficulty], 1);
        g_records.win_streak++;
        if (g_records.win_streak > g_records.best_win_streak)
            g_records.best_win_streak = g_records.win_streak;
        if (plr_hp >= MAX_HP) rec_add(&g_records.flawless_wins, 1);
        if (plr_hp > 0 && plr_hp <= 5) rec_add(&g_records.comeback_wins, 1);
        if (g_records_cur_turns > 0 &&
            (g_records.fastest_win_turns == 0 ||
             (uint32_t)g_records_cur_turns < g_records.fastest_win_turns))
            g_records.fastest_win_turns = (uint32_t)g_records_cur_turns;
    } else {
        rec_add(&g_records.duels_lost, 1);
        rec_add(&g_records.losses_by_diff[difficulty], 1);
        g_records.win_streak = 0;
    }
}
static void rec_card_played(const struct Card *c) {
    if (!c) return;
    rec_add(&g_records.cards_played, 1);
    if (c->kind == CARD_CREATURE) rec_add(&g_records.creatures_summoned, 1);
    else if (c->kind == CARD_SPELL) rec_add(&g_records.spells_cast, 1);
    else if (c->kind == CARD_GEAR) rec_add(&g_records.gear_played, 1);
    else if (c->kind == CARD_TRAP) rec_add(&g_records.traps_set, 1);
}
static void rec_pack_card(int rarity, int is_new) {
    rec_add(&g_records.cards_pulled, 1);
    if (rarity >= 0 && rarity < RARITY_COUNT)
        rec_add(&g_records.rarity_pulled[rarity], 1);
    if (is_new) rec_add(&g_records.new_cards_found, 1);
}
static void rec_casino_wager(int amt) {
    if (amt <= 0) return;
    rec_add(&g_records.casino_bets, 1);
    rec_add(&g_records.casino_wagered, amt);
}
static void rec_casino_payout(int amt) {
    if (amt <= 0) return;
    rec_add(&g_records.casino_payout, amt);
    if ((uint32_t)amt > g_records.biggest_payout)
        g_records.biggest_payout = (uint32_t)amt;
}
static void rec_fmt_u32(char *buf, uint32_t v) {
    char rev[12]; int rn = 0, p = 0;
    if (v == 0) rev[rn++] = '0';
    while (v > 0) { rev[rn++] = (char)('0' + (v % 10u)); v /= 10u; }
    while (rn > 0) buf[p++] = rev[--rn];
    buf[p] = '\0';
}
static void rec_append(char *buf, const char *s) {
    int p = 0; while (buf[p]) p++;
    while (*s && p < 30) buf[p++] = *s++;
    buf[p] = '\0';
}
static void rec_append_u32(char *buf, uint32_t v) {
    char num[12]; rec_fmt_u32(num, v); rec_append(buf, num);
}
static int rec_text_w(const char *s) {
    int n = 0; while (s[n]) n++; return n * 6;
}
static void rec_row(int y, const char *label, const char *value, uint16_t vcol) {
    draw_text_5x7(26, y, label, 1, RGB15(20, 24, 30));
    draw_text_5x7(214 - rec_text_w(value), y, value, 1, vcol);
}
static void rec_row_u32(int y, const char *label, uint32_t v) {
    char buf[16]; rec_fmt_u32(buf, v);
    rec_row(y, label, buf, RGB15(31, 31, 24));
}
static void records_draw_page(int page) {
    static const char *const tabs[4] = { "DUELS", "BATTLE", "CARDS", "MANA" };
    static const int tab_x[4] = { 26, 76, 132, 182 };
    uint16_t bg = RGB15(0, 0, 1), cyan = RGB15(4, 30, 31), gold = RGB15(31, 26, 6);
    uint16_t white = RGB15(31, 31, 24), dim = RGB15(14, 18, 24);
    char buf[32];
    int y = 36;
    title_star_prev_valid = 0;
    bgs_off();
    clear_vram_fast(bg);
    draw_rect_outline(14, 8, SCREEN_W - 28, SCREEN_H - 16, cyan);
    draw_text_5x7((SCREEN_W - 7 * 6) / 2, 13, "RECORDS", 1, gold);
    draw_text_5x7(24, 13, "ALL TIME", 1, dim);
    for (int i = 0; i < 4; i++) {
        if (i == page) fill_rect(tab_x[i] - 4, 24, rec_text_w(tabs[i]) + 7, 10, RGB15(2, 12, 18));
        draw_text_5x7(tab_x[i], 25, tabs[i], 1, (i == page) ? white : dim);
    }
    if (page == 0) {
        uint32_t decided = g_records.duels_won + g_records.duels_lost;
        rec_row_u32(y, "DUELS PLAYED", g_records.duels_played); y += 10;
        buf[0] = '\0'; rec_append_u32(buf, g_records.duels_won);
        rec_append(buf, " - "); rec_append_u32(buf, g_records.duels_lost);
        rec_row(y, "WON - LOST", buf, white); y += 10;
        buf[0] = '\0';
        rec_append_u32(buf, decided ? (g_records.duels_won * 100u) / decided : 0u);
        rec_append(buf, "%");
        rec_row(y, "WIN RATE", buf, white); y += 10;
        rec_row_u32(y, "WIN STREAK", g_records.win_streak); y += 10;
        rec_row_u32(y, "BEST STREAK", g_records.best_win_streak); y += 10;
        rec_row_u32(y, "FLAWLESS WINS", g_records.flawless_wins); y += 10;
        rec_row_u32(y, "COMEBACK WINS", g_records.comeback_wins); y += 10;
        if (g_records.fastest_win_turns) {
            buf[0] = '\0'; rec_append_u32(buf, g_records.fastest_win_turns);
            rec_append(buf, " TURNS");
            rec_row(y, "FASTEST WIN", buf, white);
        } else rec_row(y, "FASTEST WIN", "-", white);
        y += 10;
        rec_row_u32(y, "PLAYER TURNS", g_records.player_turns); y += 13;
        {
            static const char *const dn[4] = { "EASY", "MED", "HARD", "NIGHT" };
            for (int r = 0; r < 2; r++) {
                for (int cix = 0; cix < 2; cix++) {
                    int d = r * 2 + cix;
                    int x = cix ? 132 : 26;
                    draw_text_5x7(x, y, dn[d], 1, dim);
                    buf[0] = '\0'; rec_append_u32(buf, g_records.wins_by_diff[d]);
                    rec_append(buf, "-"); rec_append_u32(buf, g_records.losses_by_diff[d]);
                    draw_text_5x7(x + 42, y, buf, 1, white);
                }
                y += 10;
            }
        }
    } else if (page == 1) {
        rec_row_u32(y, "CARDS PLAYED", g_records.cards_played); y += 9;
        rec_row_u32(y, "MONSTERS SUMMONED", g_records.creatures_summoned); y += 9;
        rec_row_u32(y, "SPELLS CAST", g_records.spells_cast); y += 9;
        buf[0] = '\0'; rec_append_u32(buf, g_records.gear_played);
        rec_append(buf, " / "); rec_append_u32(buf, g_records.traps_set);
        rec_row(y, "GEAR / TRAPS", buf, white); y += 9;
        rec_row_u32(y, "ATTACKS", g_records.attacks_made); y += 9;
        rec_row_u32(y, "FACE DAMAGE", g_records.face_damage); y += 9;
        rec_row_u32(y, "BEST TURN DAMAGE", g_records.best_turn_face_damage); y += 9;
        rec_row_u32(y, "DAMAGE TAKEN", g_records.damage_taken); y += 9;
        rec_row_u32(y, "ENEMY MONSTERS DOWN", g_records.monsters_destroyed); y += 9;
        rec_row_u32(y, "YOUR MONSTERS DOWN", g_records.monsters_lost); y += 9;
        rec_row_u32(y, "HEALING DONE", g_records.healing_done); y += 9;
        rec_row_u32(y, "FATIGUE DAMAGE", g_records.fatigue_damage); y += 9;
    } else if (page == 2) {
        uint32_t discovered = 0, copies = 0;
        static const uint16_t rcol[RARITY_COUNT] = {
            RGB15(16, 20, 26), RGB15(8, 28, 12), RGB15(10, 18, 31),
            RGB15(24, 8, 31), RGB15(31, 24, 6), RGB15(31, 16, 31)
        };
        card_inv_init();
        for (int i = 1; i < CARD_CATALOG_SIZE; i++) {
            if (card_inventory[i] > 0) discovered++;
            copies += card_inventory[i];
        }
        buf[0] = '\0'; rec_append_u32(buf, discovered);
        rec_append(buf, " / "); rec_append_u32(buf, CARD_CATALOG_SIZE - 1);
        rec_row(y, "DISCOVERED", buf, white); y += 9;
        { uint32_t pct100 = (discovered * 10000u) / (uint32_t)(CARD_CATALOG_SIZE - 1);
          buf[0] = '\0'; rec_append_u32(buf, pct100 / 100u); rec_append(buf, ".");
          if ((pct100 % 100u) < 10u) rec_append(buf, "0");
          rec_append_u32(buf, pct100 % 100u); rec_append(buf, "%"); }
        rec_row(y, "COMPLETE", buf, white); y += 9;
        rec_row_u32(y, "TOTAL COPIES", copies); y += 9;
        rec_row_u32(y, "PACKS OPENED", g_records.packs_opened); y += 9;
        rec_row_u32(y, "CARDS PULLED", g_records.cards_pulled); y += 9;
        rec_row_u32(y, "NEW FOUND", g_records.new_cards_found); y += 9;
        for (int r = 0; r < RARITY_COUNT; r++) {
            char num[16]; rec_fmt_u32(num, g_records.rarity_pulled[r]);
            rec_row(y, k_rarity_name[r], num, rcol[r]); y += 9;
        }
    } else {
        rec_row_u32(y, "WALLET NOW", prismatic_mana); y += 10;
        rec_row_u32(y, "DUEL MANA EARNED", g_records.duel_mana_earned); y += 10;
        rec_row_u32(y, "BEST DUEL REWARD", g_records.biggest_duel_reward); y += 10;
        rec_row_u32(y, "SHOP MANA SPENT", g_records.shop_mana_spent); y += 10;
        rec_row_u32(y, "CASINO BETS", g_records.casino_bets); y += 10;
        rec_row_u32(y, "CASINO WAGERED", g_records.casino_wagered); y += 10;
        rec_row_u32(y, "CASINO PAYOUT", g_records.casino_payout); y += 10;
        buf[0] = '\0';
        if (g_records.casino_payout >= g_records.casino_wagered) {
            rec_append(buf, "+");
            rec_append_u32(buf, g_records.casino_payout - g_records.casino_wagered);
        } else {
            rec_append(buf, "-");
            rec_append_u32(buf, g_records.casino_wagered - g_records.casino_payout);
        }
        rec_row(y, "CASINO NET", buf, white); y += 10;
        rec_row_u32(y, "BIGGEST PAYOUT", g_records.biggest_payout); y += 10;
    }
}

/* === AUTOSAVE (cartridge SRAM) =========================================
 * Saved: wallet, records, all deck slots, active deck and owned cards.
 * SRAM holds two 16 KB copies written in turn. The magic word goes in
 * last, so power lost mid-write leaves the previous copy usable.
 * SRAM has an 8-bit bus: every access here is a single byte. */
#define SRAM_MEM        ((volatile uint8_t *)0x0E000000)
#define SAVE_BANK_SIZE  16384
#define SAVE_HEAD_SIZE  16   /* magic, version, sequence, checksum */
#define SAVE_REC_BYTES  256  /* spare room for future records */
#define SAVE_BODY_SIZE  (8 + SAVE_REC_BYTES + DECK_SLOT_COUNT + \
                         DECK_SLOT_COUNT * DECK_SIZE * 2 + CARD_CATALOG_SIZE)
#define SAVE_MAGIC      0x56535A43u /* "CZSV" */
#define SAVE_VERSION    1u
#define SAVE_HASH_INIT  2166136261u
#define SAVE_HASH_MUL   16777619u

_Static_assert(sizeof(struct SessionRecords) <= SAVE_REC_BYTES, "records outgrew save space");
_Static_assert(SAVE_HEAD_SIZE + SAVE_BODY_SIZE <= SAVE_BANK_SIZE, "save outgrew SRAM");

/* Emulators search the ROM for this text to switch on SRAM saving. */
__attribute__((used, aligned(4))) static const char k_sram_id[] = "SRAM_V113";

static int save_bank = 0;          /* copy holding the newest good save */
static uint32_t save_seq = 0;
static volatile uint8_t *save_wptr = 0;
static uint32_t save_whash = 0;
/* What is currently in SRAM, to notice changes */
static uint32_t save_seen_mana = 0;
static int save_seen_active = 0;
static uint8_t save_seen_counts[DECK_SLOT_COUNT];
static struct SessionRecords save_seen_records;

static void save_put8(uint8_t v) {
    *save_wptr++ = v;
    save_whash = (save_whash ^ v) * SAVE_HASH_MUL;
}
static void save_poke32(volatile uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}
static uint32_t save_peek32(const volatile uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static void save_remember(void) {
    const uint8_t *a = (const uint8_t *)&g_records;
    uint8_t *b = (uint8_t *)&save_seen_records;
    for (unsigned int i = 0; i < sizeof(g_records); i++) b[i] = a[i];
    for (int s = 0; s < DECK_SLOT_COUNT; s++) save_seen_counts[s] = deck_counts[s];
    save_seen_mana = prismatic_mana;
    save_seen_active = active_deck_slot;
}
static int save_has_changes(void) {
    const uint8_t *a = (const uint8_t *)&g_records;
    const uint8_t *b = (const uint8_t *)&save_seen_records;
    if (prismatic_mana != save_seen_mana || active_deck_slot != save_seen_active) return 1;
    for (int s = 0; s < DECK_SLOT_COUNT; s++)
        if (deck_counts[s] != save_seen_counts[s]) return 1;
    for (unsigned int i = 0; i < sizeof(g_records); i++)
        if (a[i] != b[i]) return 1;
    return 0;
}
static void save_write(void) {
    int bank = save_bank ^ 1;
    volatile uint8_t *base = SRAM_MEM + bank * SAVE_BANK_SIZE;
    const uint8_t *rec = (const uint8_t *)&g_records;
    uint32_t seq = save_seq + 1u;

    save_poke32(base, 0u); /* not valid until complete */
    save_wptr = base + SAVE_HEAD_SIZE;
    save_whash = SAVE_HASH_INIT;
    for (int b = 0; b < 32; b += 8) save_put8((uint8_t)(prismatic_mana >> b));
    save_put8((uint8_t)active_deck_slot);
    save_put8(0); save_put8(0); save_put8(0);
    for (unsigned int i = 0; i < SAVE_REC_BYTES; i++)
        save_put8(i < sizeof(g_records) ? rec[i] : 0);
    for (int s = 0; s < DECK_SLOT_COUNT; s++) save_put8(deck_counts[s]);
    for (int s = 0; s < DECK_SLOT_COUNT; s++)
        for (int i = 0; i < DECK_SIZE; i++) {
            save_put8((uint8_t)deck_slots[s][i]);
            save_put8((uint8_t)(deck_slots[s][i] >> 8));
        }
    for (int i = 0; i < CARD_CATALOG_SIZE; i++) save_put8((uint8_t)card_inventory[i]);
    save_poke32(base + 4, SAVE_VERSION);
    save_poke32(base + 8, seq);
    save_poke32(base + 12, save_whash ^ seq);
    save_poke32(base, SAVE_MAGIC);

    save_seq = seq;
    save_bank = bank;
    save_remember();
}
static void autosave_tick(void) {
    if (save_has_changes()) save_write();
}
static int save_bank_valid(int bank, uint32_t *seq_out) {
    const volatile uint8_t *base = SRAM_MEM + bank * SAVE_BANK_SIZE;
    uint32_t h = SAVE_HASH_INIT, seq;
    if (save_peek32(base) != SAVE_MAGIC || save_peek32(base + 4) != SAVE_VERSION) return 0;
    for (int i = 0; i < SAVE_BODY_SIZE; i++)
        h = (h ^ base[SAVE_HEAD_SIZE + i]) * SAVE_HASH_MUL;
    seq = save_peek32(base + 8);
    if ((h ^ seq) != save_peek32(base + 12)) return 0;
    *seq_out = seq;
    return 1;
}
/* Brand new game: starter deck, starter cards, empty wallet and records */
static void save_fresh_state(void) {
    prismatic_mana = 0;
    memset(&g_records, 0, sizeof(g_records));
    deck_slots_inited = 0;
    init_deck_slots();
    card_inventory_inited = 0;
    card_inv_init();
    deck_view_slot = 0;
    deck_list_cursor = 0;
    deck_pool_cursor = 0;
}
static void save_load(void) {
    uint32_t seq0 = 0, seq1 = 0;
    (void)*(const volatile char *)k_sram_id; /* keeps the ID in the ROM */
    save_fresh_state();
    int ok0 = save_bank_valid(0, &seq0);
    int ok1 = save_bank_valid(1, &seq1);
    if (!ok0 && !ok1) {
        save_bank = 1; /* first write goes to copy 0 */
        save_seq = 0;
        save_remember();
        return;
    }
    int bank = (ok1 && (!ok0 || seq1 > seq0)) ? 1 : 0;
    const volatile uint8_t *p = SRAM_MEM + bank * SAVE_BANK_SIZE + SAVE_HEAD_SIZE;

    prismatic_mana = save_peek32(p);
    if (prismatic_mana > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
    active_deck_slot = (p[4] < DECK_SLOT_COUNT) ? p[4] : 0;
    p += 8;
    {
        uint8_t *rec = (uint8_t *)&g_records;
        for (unsigned int i = 0; i < sizeof(g_records); i++) rec[i] = p[i];
    }
    p += SAVE_REC_BYTES;
    const volatile uint8_t *counts = p;
    p += DECK_SLOT_COUNT;
    for (int s = 0; s < DECK_SLOT_COUNT; s++) {
        int n = counts[s], kept = 0;
        if (n > DECK_SIZE) n = DECK_SIZE;
        for (int i = 0; i < DECK_SIZE; i++) {
            int id = p[0] | (p[1] << 8);
            p += 2;
            if (i < n && id >= 1 && id < CARD_CATALOG_SIZE) deck_slots[s][kept++] = (uint16_t)id;
        }
        deck_counts[s] = (uint8_t)kept;
        while (kept < DECK_SIZE) deck_slots[s][kept++] = 0;
    }
    for (int i = 0; i < CARD_CATALOG_SIZE; i++) card_inventory[i] = p[i];
    deck_view_slot = active_deck_slot;
    save_bank = bank;
    save_seq = bank ? seq1 : seq0;
    save_remember();
}
/* RESET SAVE: overwrite both copies so old progress cannot come back */
static void save_reset_all(void) {
    save_fresh_state();
    active_deck_slot = 0;
    save_write();
    save_write();
}

static int card_list_cursor = 0;
static int card_list_sort = 0; /* 0 = SORT OWNED (default), see card_sort_labels */
/* Shared EWRAM storage for the Card Index order and the Deck Builder
 * pool view (deck_pool_view, aliased below): the two screens are never
 * active at the same time, the Card Index order is rebuilt on entry
 * (card_list_order_ready is reset there) and the pool view is rebuilt
 * on Deck Builder entry, so one 20 KB array serves both. */
EWRAM_BSS static uint16_t card_list_order[CARD_CATALOG_SIZE];
static int card_list_order_ready = 0;
static int deck_pool_count = 0;
static int card_list_hold_frames = 0;
static int card_list_hold_dir = 0;
static int card_list_shell_drawn = 0;
static int card_list_view_mode = 0; /* 0=list, 1=full art (R), 2=description (L) */

/* Extensible card type tracker for sorting up to 10,000+ cards */
enum CardSortType {
    CTYPE_UNKNOWN = 0,
    CTYPE_MONSTER = 1,
    CTYPE_SPELL   = 2,
    CTYPE_HEAL    = 3,
    CTYPE_SECRET  = 4,
    CTYPE_WEAPON  = 5
};
static int card_sort_type(const struct Card *c) {
    if (!c || !c->active) return CTYPE_UNKNOWN;
    if (c->kind == CARD_CREATURE) return CTYPE_MONSTER;
    if (c->kind == CARD_TRAP)     return CTYPE_SECRET;
    if (c->kind == CARD_GEAR)     return CTYPE_WEAPON;
    if (c->kind == CARD_SPELL) {
        if (c->spell_effect == SPELL_HEAL) return CTYPE_HEAL;
        return CTYPE_SPELL;
    }
    return CTYPE_UNKNOWN;
}
/* ---- Card sorting (shared by the Card Index and the Deck Builder) ---- */
#define SORT_MODE_COUNT  9
#define SORTABLE_COUNT   (CARD_CATALOG_SIZE - 1)   /* every card except Mana Coin */
enum { SORT_OWNED = 0, SORT_ABC, SORT_COST, SORT_ATK, SORT_HP, SORT_SPELL, SORT_HEAL, SORT_SECRET, SORT_GEAR };
static const char *const card_sort_labels[SORT_MODE_COUNT] = {
    "SORT OWNED", "SORT ABC", "SORT COST", "SORT ATK", "SORT HP", "SORT SPELL", "SORT HEAL", "SORT SECRET", "SORT GEAR"
};
EWRAM_BSS static uint16_t card_name_order[CARD_CATALOG_SIZE]; /* card ids, A to Z */
/* EWRAM budget: the merge-sort scratch and the per-card sort keys are
 * transient (only live inside the sort calls below), and sorting only
 * runs on the Card Index / Deck Builder screens, where
 * float_bg_snapshot holds no live image (both screens fully redraw and
 * the snapshot is re-taken before every later use). They therefore
 * share the snapshot buffer instead of owning 30 KB of EWRAM. The
 * id -> A-Z rank table is likewise rebuilt into the same scratch in
 * deck_apply_sort() instead of owning another 20 KB. */
#define card_sort_scratch float_bg_snapshot
#define card_sort_keys ((uint8_t *)(void *)float_bg_snapshot)
static int card_name_order_ready = 0;

static int card_name_cmp(int a, int b) {
    if (a == b) return 0;
    char abuf[24], bbuf[24];
    catalog_short_name(a, abuf, 24);
    catalog_short_name(b, bbuf, 24);
    const char *x = abuf, *y = bbuf;
    while (*x && *x == *y) { x++; y++; }
    return (int)(unsigned char)*x - (int)(unsigned char)*y;
}
/* Packed 9-char name prefix (5 bits/char: space/end = 0, A-Z = 1-26),
 * 6 bytes per card id in the shared scratch. The first A-Z build used
 * to regenerate both names on every merge-sort comparison (~119k
 * comparisons), which was the bad first-load lag opening the Deck
 * Builder / Card Index. Now each name is generated once to pack its
 * key, comparisons read keys, and only equal prefixes (a few thousand)
 * fall through to a full name compare. */
static __attribute__((unused)) int card_name_key_cmp(int a, int b) {
    if (a == b) return 0;
    const uint8_t *ka = card_sort_keys + a * 6;
    const uint8_t *kb = card_sort_keys + b * 6;
    for (int i = 0; i < 6; i++)
        if (ka[i] != kb[i]) return (int)ka[i] - (int)kb[i];
    return card_name_cmp(a, b);
}
/* A-Z merge sort, done once and reused by every sort mode. The merge
 * destination is card_list_order: this only ever rebuilds before the
 * Card Index order / deck pool view is written into that storage
 * (card_sort_all writes it afterwards), and once built it never
 * rebuilds, so no live list is clobbered. */
static void card_name_order_build(void) {
    if (card_name_order_ready) return;
    for (int id = 1; id < CARD_CATALOG_SIZE; id++) {
        char nbuf[24];
        catalog_short_name(id, nbuf, 24);
        uint32_t hi = 0, lo = 0;
        for (int p = 0; p < 9; p++) {
            char ch = nbuf[p];
            uint32_t v = (ch >= 'A' && ch <= 'Z') ? (uint32_t)(ch - 'A' + 1) : 0;
            if (p < 6) hi = (hi << 5) | v;
            else lo = (lo << 5) | v;
            if (!ch) {
                /* pad the remaining positions with 0 */
                for (p++; p < 9; p++) {
                    if (p < 6) hi <<= 5;
                    else lo <<= 5;
                }
                break;
            }
        }
        uint8_t *k = card_sort_keys + id * 6;
        k[0] = (uint8_t)(hi >> 22); k[1] = (uint8_t)(hi >> 14);
        k[2] = (uint8_t)(hi >> 6);  k[3] = (uint8_t)((hi << 2) | (lo >> 13));
        k[4] = (uint8_t)(lo >> 5);  k[5] = (uint8_t)(lo << 3);
    }
    /* Fast 2-pass bucket sort by first 2 characters (O(N) instead of O(N log N))
     * to eliminate the first-time lag when opening Card Index or Deck Builder. */
    uint16_t bucket_cnt[27];
    for (int b = 0; b < 27; b++) bucket_cnt[b] = 0;
    for (int id = 1; id < CARD_CATALOG_SIZE; id++) {
        uint8_t c0 = (uint8_t)(card_sort_keys[id * 6] >> 3);
        if (c0 > 26) c0 = 0;
        bucket_cnt[c0]++;
    }
    uint16_t bucket_off[27];
    uint16_t running = 0;
    for (int b = 0; b < 27; b++) { bucket_off[b] = running; running += bucket_cnt[b]; }
    for (int id = 1; id < CARD_CATALOG_SIZE; id++) {
        uint8_t c0 = (uint8_t)(card_sort_keys[id * 6] >> 3);
        if (c0 > 26) c0 = 0;
        card_name_order[bucket_off[c0]++] = (uint16_t)id;
    }
    card_name_order_ready = 1;
}
/* Lower key lists first; equal keys stay in A-Z order */
static int card_sort_key(int idx, int mode) {
    if (mode == SORT_OWNED) return (card_inv_count(idx) > 0) ? 0 : 1; /* owned first, A-Z within each group */
    if (mode == SORT_ABC) return 0;
    struct Card c;
    get_catalog_card(idx, &c);
    int type = card_sort_type(&c);
    switch (mode) {
        case SORT_COST:   return c.cost;                                        /* cheapest first */
        case SORT_ATK:    return (type == CTYPE_MONSTER) ? 100 - c.atk : 200;   /* strongest first */
        case SORT_HP:     return (type == CTYPE_MONSTER) ? 100 - c.hp : 200;
        case SORT_SPELL:  return (type == CTYPE_SPELL) ? 0 : 1;
        case SORT_HEAL:   return (type == CTYPE_HEAL) ? 0 : 1;
        case SORT_SECRET: return (type == CTYPE_SECRET) ? 0 : 1;
        case SORT_GEAR:   return (type == CTYPE_WEAPON) ? 0 : 1;
        default:          return 0;
    }
}
/* Write all SORTABLE_COUNT card ids into out[] in the requested order */
static void card_sort_all(int mode, uint16_t *out) {
    uint16_t start[256];
    card_name_order_build();
    for (int k = 0; k < 256; k++) start[k] = 0;
    for (int i = 0; i < SORTABLE_COUNT; i++) {
        int id = card_name_order[i];
        card_sort_keys[id] = (uint8_t)card_sort_key(id, mode);
        start[card_sort_keys[id]]++;
    }
    int total = 0;
    for (int k = 0; k < 256; k++) { int n = start[k]; start[k] = (uint16_t)total; total += n; }
    for (int i = 0; i < SORTABLE_COUNT; i++) {
        int id = card_name_order[i];
        out[start[card_sort_keys[id]]++] = (uint16_t)id;
    }
}
static void card_list_build_order(void) {
    if (card_list_order_ready) return;
    deck_pool_count = 0; /* shared storage: pool view no longer valid */
    card_sort_all(card_list_sort, card_list_order);
    card_list_order[SORTABLE_COUNT] = 0;
    card_list_order_ready = 1;
}

/* ---- Deck Builder lists ---- */
/* Unlocked cards, sorted. Shares card_list_order storage (see above). */
#define deck_pool_view card_list_order

static void deck_build_pool_view(void) {
    card_list_order_ready = 0; /* shared storage: list order no longer valid */
    card_sort_all(deck_sort_mode, deck_pool_view);
    int n = 0;
    for (int i = 0; i < SORTABLE_COUNT; i++)
        if (card_inv_count(deck_pool_view[i]) > 0) deck_pool_view[n++] = deck_pool_view[i];
    deck_pool_count = n;
}
/* Keep a saved deck in the current sort order (copies end up side by side) */
static void deck_apply_sort(int slot) {
    uint32_t key[DECK_SIZE];
    int cnt = deck_counts[slot];
    card_name_order_build();
    /* id -> A-Z rank, rebuilt in shared snapshot scratch (see above):
     * float_bg_snapshot holds no live image in the Deck Builder. */
    uint16_t *name_rank = float_bg_snapshot;
    name_rank[0] = 0;
    for (int i = 0; i < SORTABLE_COUNT; i++) name_rank[card_name_order[i]] = (uint16_t)i;
    for (int i = 0; i < cnt; i++) {
        int id = deck_slots[slot][i];
        uint32_t k = ((uint32_t)card_sort_key(id, deck_sort_mode) << 16) |
                     ((id >= 0 && id < CARD_CATALOG_SIZE) ? name_rank[id] : 0u);
        int j = i;
        while (j > 0 && key[j - 1] > k) {
            key[j] = key[j - 1];
            deck_slots[slot][j] = deck_slots[slot][j - 1];
            j--;
        }
        key[j] = k;
        deck_slots[slot][j] = (uint16_t)id;
    }
}
/* The deck list shows one row per unique card */
static int deck_row_count(int slot) {
    int rows = 0;
    for (int i = 0; i < deck_counts[slot]; i++)
        if (i == 0 || deck_slots[slot][i] != deck_slots[slot][i - 1]) rows++;
    return rows;
}
static int deck_row_start(int slot, int row) {
    for (int i = 0; i < deck_counts[slot]; i++)
        if (i == 0 || deck_slots[slot][i] != deck_slots[slot][i - 1]) {
            if (row == 0) return i;
            row--;
        }
    return -1;
}
static int deck_try_add(int slot, int cat_idx) {
    if (slot < 0 || slot >= DECK_SLOT_COUNT) return 0;
    if (deck_counts[slot] >= DECK_SIZE) return 0;
    if (cat_idx < 1 || cat_idx >= CARD_CATALOG_SIZE) return 0; /* no Mana Coin in decks */
    int copies = deck_count_copies(slot, cat_idx);
    if (copies >= MAX_COPIES_PER_CARD || copies >= (int)card_inv_count(cat_idx)) return 0;
    deck_slots[slot][deck_counts[slot]] = (uint16_t)cat_idx;
    deck_counts[slot]++;
    deck_apply_sort(slot);
    return 1;
}
static int deck_try_remove_row(int slot, int row) {
    if (slot < 0 || slot >= DECK_SLOT_COUNT) return 0;
    int at = deck_row_start(slot, row);
    if (at < 0) return 0;
    for (int i = at; i < deck_counts[slot] - 1; i++)
        deck_slots[slot][i] = deck_slots[slot][i + 1];
    deck_counts[slot]--;
    int rows = deck_row_count(slot);
    if (deck_list_cursor >= rows) deck_list_cursor = (rows > 0) ? rows - 1 : 0;
    return 1;
}
/* Catalog id under the cursor in the focused pane, or -1. The deck
 * cursor is a unique-row index, so go through deck_row_start(). */
static int deck_selected_cat(int slot) {
    if (slot < 0 || slot >= DECK_SLOT_COUNT) return -1;
    if (deck_focus_pane == 0) {
        int at = deck_row_start(slot, deck_list_cursor);
        return (at >= 0) ? (int)deck_slots[slot][at] : -1;
    }
    if (deck_pool_cursor >= 0 && deck_pool_cursor < deck_pool_count)
        return (int)deck_pool_view[deck_pool_cursor];
    return -1;
}
static void draw_card_list_screen(void) {
    uint16_t bg = RGB15(0,0,1), cyan = RGB15(4,30,31), gold = RGB15(31,26,6);
    card_list_build_order();
    if (!card_list_shell_drawn) {
        clear_vram_fast(bg);
        draw_rect_outline(4, 4, 232, 152, cyan);
        draw_text_5x7(10, 8, "CARD INDEX", 1, gold);
        draw_text_5x7(198, 20, "/10999", 1, RGB15(15,18,22));
        draw_text_5x7(10, 140, "R ART  L DESC  SELECT SORT", 1, RGB15(15,19,24));
        draw_text_5x7(10, 148, "B BACK", 1, cyan);
        card_list_shell_drawn = 1;
    }
    /* Update sort mode label & cursor counter only (zero screen blink) */
    fill_rect(10, 19, 70, 9, bg);
    draw_text_5x7(10, 20, card_sort_labels[card_list_sort], 1, cyan);
    fill_rect(164, 19, 34, 9, bg);
    int v = card_list_cursor + 1, rev[6], n = 0;
    do { rev[n++] = v % 10; v /= 10; } while (v && n < 6);
    { char b[8]; int q=0; while(n) b[q++] = (char)('0'+rev[--n]); b[q]=0; draw_text_5x7(198 - q * 6,20,b,1,gold); }
    /* Update 8 visible rows in-place (no full clear -> no flicker) */
    for (int row = 0; row < 8; row++) {
        int pos = card_list_cursor - 3 + row;
        int y = 34 + row * 13;
        fill_rect(8, y - 1, 224, 12, bg);
        if (pos < 0 || pos >= SORTABLE_COUNT) continue;
        int selected = (pos == card_list_cursor);
        if (selected) fill_rect(8, y - 1, 224, 12, RGB15(2,10,16));
        char line[24];
        int discovered = card_is_discovered(card_list_order[pos]);
        card_display_name(card_list_order[pos], line, 24);
        draw_text_5x7(12, y, line, 1, discovered
            ? (selected ? gold : (card_list_order[pos] >= PRISMATIC_FIRST_IDX ? RGB15(31,16,31) : RGB15(20,23,27)))
            : (selected ? RGB15(24,24,18) : RGB15(13,15,19)));
        {
            uint16_t cnt = card_inv_count(card_list_order[pos]);
            char qbuf[8]; int qp = 0;
            qbuf[qp++] = 'X';
            int qv = (int)cnt, qrev[5], qn = 0;
            if (qv == 0) qrev[qn++] = 0;
            while (qv > 0 && qn < 5) { qrev[qn++] = qv % 10; qv /= 10; }
            while (qn > 0) qbuf[qp++] = (char)('0' + qrev[--qn]);
            qbuf[qp] = 0;
            draw_text_5x7(190, y, qbuf, 1, cnt ? (selected ? cyan : RGB15(14,20,24)) : RGB15(10,12,16));
        }
    }
}

/* Text-only number, 0..9999 */
static int draw_number(int x, int y, int val, uint16_t color) {
    char rev[5], out[6];
    int n = 0, p = 0;
    do { rev[n++] = (char)('0' + val % 10); val /= 10; } while (val && n < 4);
    while (n) out[p++] = rev[--n];
    out[p] = '\0';
    draw_text_5x7(x, y, out, 1, color);
    return x + p * 6;
}

#define DB_ROWS    11
#define DB_ROW_H   10
#define DB_LIST_Y  26
#define DB_PANE_W  116

/* One list row: name, stat (cost, or ATK/HP when sorting by it), copy count */
static void draw_deck_row(int x, int y, int id, int copies, int selected) {
    char nm[24];
    struct Card c;
    int discovered = card_is_discovered(id);
    card_display_name(id, nm, 24);
    get_catalog_card(id, &c);
    int stat = (deck_sort_mode == SORT_ATK) ? c.atk : (deck_sort_mode == SORT_HP) ? c.hp : c.cost;
    draw_text_fit(x + 2, y, nm, 92, discovered
        ? (selected ? RGB15(31,31,24) : (id >= PRISMATIC_FIRST_IDX ? RGB15(31,16,31) : RGB15(20,22,26)))
        : (selected ? RGB15(24,24,18) : RGB15(13,15,19)));
    if (discovered)
        draw_two_digits_3x5(x + 96, y + 1, stat, RGB15(14,22,28));
    else
        draw_text_5x7(x + 98, y, "?", 1, RGB15(13,15,19));
    if (copies > 0)
        draw_number(x + 109, y, copies, (copies >= MAX_COPIES_PER_CARD) ? RGB15(31,12,8) : RGB15(4,30,31));
}

/* Flicker-free repaint state. The old screen blanked and redrew the
 * header, both pane titles and all 22 rows on every cursor move, and
 * re-centred the list window on the cursor, so every step shifted and
 * repainted the whole list well past VBlank. Now the window only
 * scrolls when the cursor leaves it, and only rows whose card, copy
 * count or selection actually changed are repainted: a normal cursor
 * move redraws just the old and new selected rows. */
static int16_t deck_pane_first[2] = { 0, 0 }; /* first visible row per pane */
static int16_t db_cache_slot = -1, db_cache_cnt = -1, db_cache_active = -1;
static int16_t db_cache_sort = -1, db_cache_focus = -1, db_cache_pool = -1;
static int16_t db_row_id[2][DB_ROWS];
static uint8_t db_cache_valid = 0;
static uint8_t db_row_copies[2][DB_ROWS];
static uint8_t db_row_selected[2][DB_ROWS];

/* Two-list deck builder: deck on the left, unlocked cards on the right */
static void draw_deck_builder_screen(int slot) {
    init_deck_slots();
    if (slot < 0) slot = 0;
    if (slot >= DECK_SLOT_COUNT) slot = DECK_SLOT_COUNT - 1;
    uint16_t bg_col = RGB15(0,0,1), cyan = RGB15(4,30,31), gold = RGB15(31,26,6), dim = RGB15(14,16,20);
    uint16_t pane_hi = RGB15(4,28,31), pane_lo = RGB15(8,10,14), hint = RGB15(18,22,28);
    if (!deck_builder_shell_drawn) {
        bgs_off(); title_star_prev_valid = 0;
        clear_vram_fast(bg_col);
        fill_rect(119, 14, 1, 122, RGB15(2,14,16));
        fill_rect(0, 137, SCREEN_W, 1, RGB15(2,14,16));
        draw_text_5x7(3, 141, "A ADD/RM  L SLOT  SELECT SORT", 1, hint);
        draw_text_5x7(3, 151, "R ART/DESC  <> LIST  START USE", 1, hint);
        deck_builder_shell_drawn = 1;
        db_cache_valid = 0; /* shell was cleared: repaint everything once */
    }

    /* Header: deck number, size, status, sort mode (only when changed) */
    int cnt = deck_counts[slot];
    if (!db_cache_valid || db_cache_slot != slot || db_cache_cnt != cnt ||
        db_cache_active != active_deck_slot || db_cache_sort != deck_sort_mode) {
        fill_rect(0, 0, SCREEN_W, 12, bg_col);
        draw_text_5x7(3, 3, "DECK", 1, gold);
        draw_number(33, 3, slot + 1, cyan);
        {
            int x = draw_number(54, 3, cnt, (cnt >= DECK_MIN) ? RGB15(8,31,14) : RGB15(31,20,6));
            draw_text_5x7(x, 3, "/100", 1, dim);
        }
        if (cnt < DECK_MIN) draw_text_5x7(102, 3, "NEED 40", 1, RGB15(31,20,6));
        else if (slot == active_deck_slot) draw_text_5x7(102, 3, "ACTIVE", 1, RGB15(8,31,18));
        else draw_text_5x7(102, 3, "START=USE", 1, dim);
        draw_text_5x7(171, 3, card_sort_labels[deck_sort_mode], 1, cyan);
    }

    if (!db_cache_valid || db_cache_focus != deck_focus_pane || db_cache_pool != deck_pool_count) {
        fill_rect(0, 14, 119, 10, bg_col);
        fill_rect(121, 14, 119, 10, bg_col);
        draw_text_5x7(2, 15, (deck_focus_pane == 0) ? ">DECK" : " DECK", 1,
                      (deck_focus_pane == 0) ? pane_hi : pane_lo);
        draw_text_5x7(123, 15, (deck_focus_pane == 1) ? ">CARDS" : " CARDS", 1,
                      (deck_focus_pane == 1) ? pane_hi : pane_lo);
        draw_number(171, 15, deck_pool_count, dim);
    }

    for (int pane = 0; pane < 2; pane++) {
        int x = pane ? 122 : 1;
        int total = pane ? deck_pool_count : deck_row_count(slot);
        int *cursor = pane ? &deck_pool_cursor : &deck_list_cursor;
        if (*cursor >= total) *cursor = total - 1;
        if (*cursor < 0) *cursor = 0;
        /* Stable window: scroll only when the cursor leaves the page */
        int max_first = total - DB_ROWS;
        if (max_first < 0) max_first = 0;
        int first = deck_pane_first[pane];
        if (first > max_first) first = max_first;
        if (first < 0) first = 0;
        if (total > 0 && *cursor < first) first = *cursor;
        if (total > 0 && *cursor >= first + DB_ROWS) first = *cursor - DB_ROWS + 1;
        deck_pane_first[pane] = first;
        for (int r = 0; r < DB_ROWS; r++) {
            int li = first + r, y = DB_LIST_Y + r * DB_ROW_H;
            int selected = (deck_focus_pane == pane && li == *cursor && li < total);
            int id = -1, copies = 0;
            if (li < total) {
                if (pane) {
                    id = deck_pool_view[li];
                } else {
                    int at = deck_row_start(slot, li);
                    if (at >= 0) id = deck_slots[slot][at];
                }
                if (id >= 0) copies = deck_count_copies(slot, id);
            }
            if (db_cache_valid && db_cache_sort == deck_sort_mode &&
                db_row_id[pane][r] == id && db_row_copies[pane][r] == copies &&
                db_row_selected[pane][r] == selected)
                continue; /* row already on screen: do not blank/redraw it */
            fill_rect(x, y - 1, DB_PANE_W, DB_ROW_H - 1, selected ? RGB15(2,8,14) : bg_col);
            if (id >= 0) draw_deck_row(x, y, id, copies, selected);
            db_row_id[pane][r] = id;
            db_row_copies[pane][r] = copies;
            db_row_selected[pane][r] = selected;
        }
    }

    db_cache_slot = slot;
    db_cache_cnt = cnt;
    db_cache_active = active_deck_slot;
    db_cache_sort = deck_sort_mode;
    db_cache_focus = deck_focus_pane;
    db_cache_pool = deck_pool_count;
    db_cache_valid = 1;
}

static void draw_sub_menu_stub(enum SubMenuKind kind) {
    /* Placeholder for submenu kinds without a real screen yet. */
    const char *title = "STUB", *note = "PLACEHOLDER SCREEN";
    uint16_t accent = RGB15(4,30,31);
    if (kind == SUB_DECK) { title = "DECK"; note = "PLACEHOLDER - COMING SOON"; accent = RGB15(4,30,31); }
    else if (kind == SUB_CARDS) { title = "CARDS"; note = "10,000 SLOT CARD INDEX"; accent = RGB15(4,30,31); }
    else if (kind == SUB_RULES) { title = "CASINO"; note = "CASINO LOBBY STUB"; accent = RGB15(4,30,31); }
    else if (kind == SUB_OPT) { title = "OPTIONS"; note = "OPTIONS STUB"; accent = RGB15(4,30,31); }
    title_star_prev_valid = 0;
    bgs_set(RGB15(0,0,1));
    clear_vram_fast(RGB15(0,0,1));
    draw_rect_outline(18, 16, SCREEN_W - 36, SCREEN_H - 32, accent);
    draw_rect_outline(20, 18, SCREEN_W - 40, SCREEN_H - 36, RGB15(2,14,16));
    int tlen = 0; while (title[tlen] != '\0') tlen++;
    draw_text_5x7((SCREEN_W - (tlen * 6 * 2 - 2)) / 2, 34, title, 2, RGB15(4,30,31));
    int nlen = 0; while (note[nlen] != '\0') nlen++;
    draw_text_5x7((SCREEN_W - nlen * 6) / 2, 76, note, 1, RGB15(24,26,30));
    draw_text_5x7((SCREEN_W - 6 * 6) / 2, 124, "B BACK", 1, accent);
    bgs_draw_current();
}

static void draw_loading_bar_init(int reversing, const struct LoadBarPalette *pal) {
    title_star_prev_valid = 0;
    bgs_set2(pal->bg, pal->tube_dark);
    bgs_clip_load_bar = 1;
    clear_vram_fast(pal->bg);
    draw_rect_outline(54, 24, 132, 68, pal->rim);
    fill_rect(56, 26, 128, 64, pal->tube_dark);
    draw_text_5x7(reversing ? 64 : 78, 51, reversing ? "UNLOADING" : "LOADING", 2, pal->gas_glow);
    draw_rect_outline(LOAD_BAR_X, LOAD_BAR_Y, LOAD_BAR_W, LOAD_BAR_H, pal->glass);
    draw_rect_outline(LOAD_BAR_X + 1, LOAD_BAR_Y + 1, LOAD_BAR_W - 2, LOAD_BAR_H - 2, pal->rim);
    fill_rect(LOAD_BAR_X + 2, LOAD_BAR_Y + 2, LOAD_BAR_W - 4, LOAD_BAR_H - 4, pal->tube_dark);
    fill_rect(LOAD_BAR_X - 3, LOAD_BAR_Y + 2, 3, LOAD_BAR_H - 4, pal->glass);
    fill_rect(LOAD_BAR_X + LOAD_BAR_W, LOAD_BAR_Y + 2, 3, LOAD_BAR_H - 4, pal->glass);
}
static void paint_load_bar_segment(int x, int w, int kind, const struct LoadBarPalette *pal) {
    int inner_x = LOAD_BAR_X + 2, inner_y = LOAD_BAR_Y + 2, inner_w = LOAD_BAR_W - 4, inner_h = LOAD_BAR_H - 4;
    if (w <= 0) return;
    fill_rect(x, inner_y, w, 1, pal->tube_dark);
    if (kind == 2) {
        fill_rect(x, inner_y + 1, w, inner_h - 2, pal->plasma);
    } else {
        int gx = x, gw = w;
        fill_rect(x, inner_y + 1, w, 1, pal->tube_dark);
        if (gx < inner_x + 2) { gw -= (inner_x + 2) - gx; gx = inner_x + 2; }
        if (gx + gw > inner_x + inner_w - 2) gw = (inner_x + inner_w - 2) - gx;
        if (gw > 0) fill_rect(gx, inner_y + 1, gw, 1, pal->glass);
        if (kind == 1) { fill_rect(x, inner_y + 2, w, inner_h - 4, pal->gas_core); fill_rect(x, inner_y + 3, w, 3, pal->gas_glow); }
        else { fill_rect(x, inner_y + 2, w, inner_h - 4, pal->tube_dark); }
        fill_rect(x, inner_y + inner_h - 2, w, 1, pal->tube_dark);
    }
    fill_rect(x, inner_y + inner_h - 1, w, 1, pal->tube_dark);
}
static void draw_loading_bar_step_ex(enum DuelPhase phase, int frame_idx, int total_frames, int reversing, const struct LoadBarPalette *pal, int *prev_fill_w) {
    int max_f = (total_frames < 1) ? 1 : total_frames;
    int clamped = (frame_idx < 0) ? 0 : ((frame_idx > max_f) ? max_f : frame_idx);
    int inner_x = LOAD_BAR_X + 2, inner_w = LOAD_BAR_W - 4;
    int fill_w = (int)udiv_u32((uint32_t)(clamped * inner_w), (uint32_t)max_f);
    int prev_w = *prev_fill_w;
    (void)phase;
    if (prev_w == fill_w) return;
    int fill_left = reversing ? (inner_x + inner_w - fill_w) : inner_x;
    int fill_right = fill_left + fill_w;
    int tip_w = (fill_w < 6) ? fill_w : 6;
    int tip_left = reversing ? fill_left : (fill_right - tip_w);
    int tip_right = tip_left + tip_w;
    int dirty_x0, dirty_x1;
    if (prev_w < 0) { dirty_x0 = inner_x; dirty_x1 = inner_x + inner_w; }
    else {
        int prev_left = reversing ? (inner_x + inner_w - prev_w) : inner_x;
        if (!reversing) {
            int edge = (prev_w < fill_w) ? prev_w : fill_w;
            dirty_x0 = inner_x + edge - 6; if (dirty_x0 < inner_x) dirty_x0 = inner_x;
            dirty_x1 = inner_x + ((prev_w > fill_w) ? prev_w : fill_w);
        } else {
            int edge = (prev_left > fill_left) ? prev_left : fill_left;
            dirty_x0 = (prev_left < fill_left) ? prev_left : fill_left;
            dirty_x1 = edge + 6; if (dirty_x1 > inner_x + inner_w) dirty_x1 = inner_x + inner_w;
        }
    }
    int seg_x[3], seg_r[3], seg_kind[3];
    if (!reversing) {
        seg_x[0] = fill_left; seg_r[0] = tip_left; seg_kind[0] = 1;
        seg_x[1] = tip_left; seg_r[1] = tip_right; seg_kind[1] = 2;
        seg_x[2] = fill_right; seg_r[2] = inner_x + inner_w; seg_kind[2] = 0;
    } else {
        seg_x[0] = inner_x; seg_r[0] = fill_left; seg_kind[0] = 0;
        seg_x[1] = tip_left; seg_r[1] = tip_right; seg_kind[1] = 2;
        seg_x[2] = tip_right; seg_r[2] = fill_right; seg_kind[2] = 1;
    }
    for (int s = 0; s < 3; s++) {
        int x0 = (seg_x[s] > dirty_x0) ? seg_x[s] : dirty_x0;
        int x1 = (seg_r[s] < dirty_x1) ? seg_r[s] : dirty_x1;
        if (fill_w == 0 && seg_kind[s] != 0) continue;
        paint_load_bar_segment(x0, x1 - x0, seg_kind[s], pal);
    }
    *prev_fill_w = fill_w;
}

static void wait_vblank_only(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}
static void load_bar_present(enum DuelPhase phase, int frame_idx, int total_frames, int reversing, const struct LoadBarPalette *pal, int *prev_fill_w) {
    wait_vblank_only();
    /* One-shot ~3% stall joke: freeze mid-bar, briefly rewind, then finish */
    if (!load_stall_active && frame_idx == 1 && total_frames > 40) {
        uint32_t r = (uint32_t)REG_VCOUNT * 2654435761u + (uint32_t)total_frames * 1103515245u;
        if ((r % 100u) < 3u) {
            load_stall_active = 1;
            load_stall_target_pct = 25 + (int)((r >> 8) % 50u); /* freeze somewhere 25..74% */
            load_stall_phase = 1;
            load_stall_timer = 28 + (int)((r >> 16) % 40u);
            load_stall_rewind_to = load_stall_target_pct - (8 + (int)((r >> 24) % 12u));
            if (load_stall_rewind_to < 5) load_stall_rewind_to = 5;
            load_virtual_frame = 0;
        }
    }
    int use_frame = frame_idx;
    if (load_stall_active) {
        int mapped_raw = dialup_progress_pct(frame_idx, total_frames);
        if (load_stall_phase == 1) {
            /* Hold at target until timer expires */
            if (mapped_raw >= load_stall_target_pct) {
                use_frame = (total_frames * load_stall_target_pct) / 100;
                load_stall_timer--;
                if (load_stall_timer <= 0) {
                    load_stall_phase = 2;
                    load_stall_timer = 18 + (load_stall_target_pct - load_stall_rewind_to) / 2;
                    load_virtual_frame = use_frame;
                }
            }
        } else if (load_stall_phase == 2) {
            /* Rewind a little */
            load_virtual_frame -= (total_frames / 40) + 1;
            if (load_virtual_frame < (total_frames * load_stall_rewind_to) / 100)
                load_virtual_frame = (total_frames * load_stall_rewind_to) / 100;
            use_frame = load_virtual_frame;
            load_stall_timer--;
            if (load_stall_timer <= 0 || load_virtual_frame <= (total_frames * load_stall_rewind_to) / 100) {
                load_stall_phase = 3;
                load_virtual_frame = use_frame;
            }
        } else if (load_stall_phase == 3) {
            /* Resume from rewind point toward real frame */
            load_virtual_frame += (total_frames / 25) + 2;
            if (load_virtual_frame >= frame_idx) {
                load_virtual_frame = frame_idx;
                load_stall_active = 0;
                load_stall_phase = 0;
            }
            use_frame = load_virtual_frame;
        }
    }
    if (use_frame < 0) use_frame = 0;
    if (use_frame > total_frames) use_frame = total_frames;
    int mapped = dialup_progress_pct(use_frame, total_frames);
    int mapped_frame = (total_frames * mapped) / 100;
    draw_loading_bar_step_ex(phase, mapped_frame, total_frames, reversing, pal, prev_fill_w);
    sfx_dialup_tick(use_frame, total_frames, reversing);
    {
        const char *st;
        int pct = mapped;
        if (pct < 8) st = "DIALING...";
        else if (pct < 20) st = "RINGING...";
        else if (pct < 40) st = "HANDSHAKE..";
        else if (pct < 55) st = "NEGOTIATING";
        else if (pct < 70) st = "TRAINING...";
        else if (pct < 90) st = "CONNECTING.";
        else st = "LINK UP OK ";
        if (reversing) {
            if (pct > 80) st = "DROP LINK..";
            else if (pct > 40) st = "HANGING UP.";
            else st = "OFFLINE    ";
        }
        int tx = LOAD_BAR_X + 8;
        int ty = LOAD_BAR_Y + LOAD_BAR_H + 4;
        fill_rect(tx, ty, 12 * 6, 8, pal->bg);
        draw_text_5x7(tx, ty, st, 1, pal->gas_glow);
    }
    if (star_clock_due()) bgs_tick();
    else bgs_draw_current();
}

static void d20_capture_number_underlay(int cx, int cy, int die_slot) {
    int x0 = cx - 12, y0 = cy - 9;
    for (int y = 0; y < D20_NUM_H; y++) {
        int py = y0 + y;
        for (int x = 0; x < D20_NUM_W; x++) {
            int px = x0 + x;
            d20_number_underlay[die_slot][y * D20_NUM_W + x] =
                (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                    ? VRAM[py * SCREEN_W + px] : RGB15(0, 0, 1);
        }
    }
}

static void d20_draw_number(int cx, int cy, int val, uint16_t num_col) {
    int nx = cx - 12, ny = cy - 8;
    draw_two_digits(nx + 1, ny + 1, val, 2, dim_rgb15(num_col, 2));
    draw_two_digits(nx, ny, val, 2, num_col);
    draw_two_digits(nx, ny - 1, val, 2, scale_rgb15_pct(num_col, 110u));
}

static void d20_redraw_number_only(int cx, int cy, int die_slot, int val, uint16_t num_col) {
    int x0 = cx - 12, y0 = cy - 9;
    for (int y = 0; y < D20_NUM_H; y++) {
        int py = y0 + y;
        if (py < 0 || py >= SCREEN_H) continue;
        for (int x = 0; x < D20_NUM_W; x++) {
            int px = x0 + x;
            if (px >= 0 && px < SCREEN_W)
                VRAM[py * SCREEN_W + px] = d20_number_underlay[die_slot][y * D20_NUM_W + x];
        }
    }
    d20_draw_number(cx, cy, val, num_col);
}

static void draw_d20_die(int cx, int cy, int spin_phase, uint16_t rim_col, uint16_t face_col, int val, uint16_t num_col, uint16_t center_bg, int die_slot) {
    /* 20% larger than previous (r 33->40) */
    const int r = 40, r_inner = 18;
    const int vx[6] = { cx, cx + 34, cx + 34, cx, cx - 34, cx - 34 };
    const int vy[6] = { cy - r, cy - 18, cy + 18, cy + r, cy + 18, cy - 18 };
    for (int dy = -r; dy <= r; dy++) {
        int py = cy + dy; if (py < 0 || py >= SCREEN_H) continue;
        int ady = (dy < 0) ? -dy : dy, span = (ady <= 18) ? 34 : (34 - ((ady - 18) * 34) / 22);
        fill_rect(cx - span, py, span * 2 + 1, 1, (dy < -11) ? face_col : dim_rgb15(face_col, 1));
    }
    for (int i = 0; i < 6; i++) { int ni = (i + 1 == 6) ? 0 : (i + 1); draw_line_15(vx[i], vy[i], vx[ni], vy[ni], rim_col); }
    int rot = (spin_phase / 2) % 6;
    for (int i = 0; i < 6; i++) { int idx = (i + rot) % 6; draw_line_15(cx, cy, vx[idx], vy[idx], dim_rgb15(rim_col, 1)); }
    int t0 = rot % 6, t2 = (rot + 2) % 6, t4 = (rot + 4) % 6;
    draw_line_15(cx + (vx[t0]-cx)*r_inner/r, cy + (vy[t0]-cy)*r_inner/r, cx + (vx[t2]-cx)*r_inner/r, cy + (vy[t2]-cy)*r_inner/r, rim_col);
    draw_line_15(cx + (vx[t2]-cx)*r_inner/r, cy + (vy[t2]-cy)*r_inner/r, cx + (vx[t4]-cx)*r_inner/r, cy + (vy[t4]-cy)*r_inner/r, rim_col);
    draw_line_15(cx + (vx[t4]-cx)*r_inner/r, cy + (vy[t4]-cy)*r_inner/r, cx + (vx[t0]-cx)*r_inner/r, cy + (vy[t0]-cy)*r_inner/r, rim_col);
    (void)center_bg;
    /* Cache the clean face/facet pixels underneath the changing number. */
    d20_capture_number_underlay(cx, cy, die_slot);
    /* Crisper number: soft shadow + bold double-draw at scale 2 */
    d20_draw_number(cx, cy, val, num_col);
}

static void draw_d20_static_shell(enum DuelPhase next_phase) {
    uint16_t bg_black = RGB15(0,0,1);
    bgs_set(bg_black);
    clear_vram_fast(bg_black);
    (void)next_phase;
    bgs_draw_current();
}

static void draw_d20_dynamic_only(int plr_roll, int ai_roll, int cy, int spin, int settled, int apply_outcome_style, enum DuelPhase next_phase) {
    uint16_t bg_black = RGB15(0,0,1), neon_cyan = RGB15(4,30,31), neon_red = RGB15(31,8,12);
    uint16_t neon_gold = RGB15(31,26,6), neon_mint = RGB15(8,31,18);
    uint16_t loser_bg = RGB15(0,0,1), loser_rim = RGB15(9,9,11), loser_face = RGB15(4,4,5), loser_txt = RGB15(12,12,14);
    int left_cx = 64, right_cx = 176;
    int plr_lost = settled && (next_phase == PHASE_AI_TURN), ai_lost = settled && (next_phase != PHASE_AI_TURN);
    uint16_t l_rim = plr_lost ? loser_rim : neon_cyan, l_die_face = plr_lost ? loser_face : RGB15(1, 7, 10), l_die_val = plr_lost ? loser_txt : neon_gold;
    uint16_t r_rim = ai_lost ? loser_rim : neon_red, r_die_face = ai_lost ? loser_face : RGB15(10, 1, 3), r_die_val = ai_lost ? loser_txt : neon_gold;
    (void)apply_outcome_style;
    /* overwrite die directly to eliminate flicker */
    draw_d20_die(left_cx, cy, spin, l_rim, l_die_face, plr_roll, l_die_val, loser_bg, 0);
    draw_d20_die(right_cx, cy, spin + 3, r_rim, r_die_face, ai_roll, r_die_val, loser_bg, 1);
    if (settled) {
        const char *turn_msg = (next_phase == PHASE_PLR_TURN) ? "YOU FIRST" : "AI FIRST";
        int tm_w = (next_phase == PHASE_PLR_TURN ? 9 : 8) * 6 - 1;
        fill_rect((SCREEN_W - tm_w) / 2 - 4, 118, tm_w + 8, 12, bg_black);
        draw_text_5x7((SCREEN_W - tm_w) / 2, 120, turn_msg, 1, (next_phase == PHASE_PLR_TURN) ? neon_mint : neon_red);
    }
    bgs_draw_current();
}

static void draw_d20_numbers_only(int plr_roll, int ai_roll, int cy, int settled, enum DuelPhase next_phase) {
    uint16_t neon_gold = RGB15(31,26,6);
    uint16_t loser_txt = RGB15(12,12,14);
    int plr_lost = settled && (next_phase == PHASE_AI_TURN);
    int ai_lost = settled && (next_phase != PHASE_AI_TURN);
    d20_redraw_number_only(64, cy, 0, plr_roll, plr_lost ? loser_txt : neon_gold);
    d20_redraw_number_only(176, cy, 1, ai_roll, ai_lost ? loser_txt : neon_gold);
    /* No bgs_draw_current() here: the vsync star tick already maintains
     * the starfield, and repainting all 60 stars after the numbers only
     * stretched the redraw further into scanout. */
}

static void animate_d20_drop_and_roll(int plr_final, int ai_final, enum DuelPhase next_phase, uint32_t *seed) {
    /* 33% slower than the original 60-frame roll (60 * 4/3 = 80) */
    int frames = 80, die_cy = 76;
    title_star_prev_valid = 0; vsync();
    if (!d20_skip_shell_redraw) draw_d20_static_shell(next_phase);
    d20_skip_shell_redraw = 0;
    /* Numbers used to reroll every single frame: a 60 Hz strobe of random
     * digits, each one erasing and repainting both number patches, which
     * read as flicker. Hold each value for 3 frames instead, and skip
     * the repaint entirely on frames where neither value changed (the
     * settled tail frames used to erase/redraw the same number). */
    int p_show = plr_final, a_show = ai_final;
    int p_drawn = -1, a_drawn = -1;
    for (int f = 0; f <= frames; f++) {
        if (f < 59) {
            if ((f % 3) == 0) { p_show = (int)umod_u32(lcg_next(seed), 20u) + 1; a_show = (int)umod_u32(lcg_next(seed), 20u) + 1; }
        } else if (f < 73) {
            p_show = plr_final;
            if ((f % 3) == 0) { a_show = (int)umod_u32(lcg_next(seed), 20u) + 1; }
        } else {
            p_show = plr_final; a_show = ai_final;
        }
        vsync();
        if (f == 0 || f == 75) {
            draw_d20_dynamic_only(p_show, a_show, die_cy, f, (f >= 75), (f == 0 || f == 75), next_phase);
            p_drawn = p_show; a_drawn = a_show;
        } else if (p_show != p_drawn || a_show != a_drawn) {
            draw_d20_numbers_only(p_show, a_show, die_cy, (f >= 75), next_phase);
            p_drawn = p_show; a_drawn = a_show;
        }
    }
   
}

__attribute__((unused)) static void play_prismatic_portal_load(uint32_t *seed) {
    const int total_frames = 75;
    int saved_ss = title_screensaver_mode;
    bgs_off(); title_screensaver_mode = 1; title_star_prev_valid = 0;
    for (int frame = 0; frame < total_frames; frame++) {
        vsync();
        if (!star_clock_due()) continue;
        star_clock_mark_step();
        step_and_draw_starfield_3d_title(seed);
    }
    title_screensaver_mode = saved_ss; title_star_prev_valid = 0;
}

/* Tiny prismatic portal (card-back swirl vibe) then The Coin floats out */
__attribute__((unused)) static void draw_prismatic_portal(int cx, int cy, int radius, int frame) {
    static const uint16_t cols[8] = {
        RGB15(31,26,4), RGB15(31,8,12), RGB15(4,28,31), RGB15(8,31,18),
        RGB15(31,14,28), RGB15(20,10,31), RGB15(31,31,12), RGB15(4,18,31)
    };
    for (int a = 0; a < 16; a++) {
        int ang = a * 22 + frame * 12;
        int q = (ang / 90) & 3;
        int d = radius - (a & 3);
        int ox = (q == 0 || q == 3) ? d : -d;
        int oy = (q == 0 || q == 1) ? (d * 2) / 3 : -(d * 2) / 3;
        int px = cx + ox, py = cy + oy;
        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
            VRAM[py * SCREEN_W + px] = cols[(a + frame) & 7];
        if (px + 1 < SCREEN_W && py >= 0 && py < SCREEN_H)
            VRAM[py * SCREEN_W + px + 1] = cols[(a + frame + 2) & 7];
    }
    /* core glow */
    for (int dy = -2; dy <= 2; dy++) for (int dx = -2; dx <= 2; dx++) {
        if (dx * dx + dy * dy <= 4) {
            int px = cx + dx, py = cy + dy;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                VRAM[py * SCREEN_W + px] = cols[(frame + dx + dy + 4) & 7];
        }
    }
}

static __attribute__((unused)) void animate_coin_to_second_player(int player_is_second, uint16_t bg_color) {
    struct Card coin;
    get_catalog_card(0, &coin);
    int from_x = (SCREEN_W - CARD_W) / 2;
    int from_y = 58;
    int to_x = (SCREEN_W - CARD_W) / 2;
    int to_y = player_is_second ? HAND_BASE_Y : 8;
    /* Float The Coin cleanly to the second player (no portal) */
    animate_card_float(from_x, from_y, to_x, to_y, CARD_W, CARD_H, &coin, 0, bg_color,
                       RGB15(31, 26, 6), RGB15(31, 26, 6), RGB15(31, 28, 10), 36);
    const char *msg = player_is_second ? "YOU GET THE COIN" : "AI GETS THE COIN";
    int mw = 0; for (int i = 0; msg[i]; i++) mw += 6;
    fill_rect((SCREEN_W - mw) / 2 - 4, 72, mw + 8, 12, RGB15(0, 0, 0));
    draw_text_5x7((SCREEN_W - mw) / 2, 74, msg, 1, RGB15(31, 28, 10));
    wait_frames(28);
}

static void transition_duel_to_d20_smooth(int plr_final, int ai_final, enum DuelPhase next_phase, uint32_t *seed) {
    (void)seed;
    const int menu_fade_frames = 120, dice_fade_frames = 60;
    title_star_prev_valid = 0;
    REG_BLDCNT = 0x00E4u;
    for (int frame = 0; frame < menu_fade_frames; frame++) { vsync(); REG_BLDY = (uint16_t)((frame * 16) / (menu_fade_frames - 1)); }
    REG_BLDY = 16u; draw_d20_static_shell(next_phase); draw_d20_dynamic_only(plr_final, ai_final, 76, 0, 0, 1, next_phase);
    REG_BLDCNT = 0x00E4u;
    for (int frame = 0; frame < dice_fade_frames; frame++) { vsync(); REG_BLDY = (uint16_t)(16 - ((frame * 16) / (dice_fade_frames - 1))); }
    REG_BLDCNT = 0x0000u; REG_BLDY = 0x0000u;
    /* The caller performs the single roll animation after setup.  Do not
     * animate here as well: the main duel initialization path also starts
     * the roll once, which previously made the settled dice appear to roll
     * a second time with the same final values. */
    d20_skip_shell_redraw = 1;
}

static void animate_victory_mana_and_rockets(uint32_t *seed) {
    (void)seed;
    uint32_t end_v = prismatic_mana;
    uint32_t start_v = (end_v > 0) ? end_v - 1u : 0u;
    int frames = 40;
   
    bgs_set(RGB15(0, 0, 2));
    clear_vram_fast(RGB15(0, 0, 2));
    draw_text_5x7((SCREEN_W - (8 * 6 * 2 - 2)) / 2, 28, "YOU WIN!", 2, RGB15(8, 31, 18));
    {
        uint32_t saved = prismatic_mana;
        prismatic_mana = start_v;
        int ww = prismatic_mana_wallet_width();
        draw_prismatic_mana_wallet((SCREEN_W - ww) / 2, 58);
        prismatic_mana = saved;
    }
    draw_text_5x7((SCREEN_W - 10 * 6) / 2, 148, "B FOR MENU", 1, RGB15(31, 26, 6));
    bgs_draw_current();

    int last_shown = (int)start_v;
    for (int f = 0; f <= frames; f++) {
        vsync();
        uint32_t shown = (f >= 14) ? end_v : start_v;
        if ((int)shown != last_shown) {
            uint32_t saved = prismatic_mana;
            prismatic_mana = shown;
            int ww = prismatic_mana_wallet_width();
            int wx = (SCREEN_W - ww) / 2;
            fill_rect(wx - 4, 54, ww + 8, 28, RGB15(0, 0, 2));
            draw_prismatic_mana_wallet(wx, 58);
            prismatic_mana = saved;
            last_shown = (int)shown;
        }
        bgs_draw_current();
    }
   
}

static void draw_game_over_overlay(int player_won, int plr_hp, int ai_hp) {
    (void)plr_hp; (void)ai_hp;
    uint16_t bg_dim = RGB15(0,0,2);
    bgs_set(bg_dim);
    clear_vram_fast(bg_dim);
    if (player_won) {
        draw_text_5x7((SCREEN_W - (8 * 6 * 2 - 2)) / 2, 36, "YOU WIN!", 2, RGB15(8, 31, 18));
        int ww = prismatic_mana_wallet_width();
        draw_prismatic_mana_wallet((SCREEN_W - ww) / 2, 70);
        draw_text_5x7((SCREEN_W - 10 * 6) / 2, 140, "B FOR MENU", 1, RGB15(31, 26, 6));
    } else {
        draw_text_5x7((SCREEN_W - (10 * 6 * 2 - 2)) / 2, 50, "GAME OVER!", 2, RGB15(31, 8, 16));
        int ww = prismatic_mana_wallet_width();
        draw_prismatic_mana_wallet((SCREEN_W - ww) / 2, 90);
        draw_text_5x7((SCREEN_W - 10 * 6) / 2, 140, "B FOR MENU", 1, RGB15(31, 26, 6));
    }
    bgs_draw_current();
}

static int hand_gap_for_count(int hand_count) { return (hand_count >= 6) ? 2 : 4; }
static int hand_card_x(int index, int hand_count) {
    if (hand_count <= 0) return (SCREEN_W - CARD_W) / 2;
    int gap = hand_gap_for_count(hand_count);
    return (SCREEN_W - (hand_count * CARD_W + (hand_count - 1) * gap)) / 2 + index * (CARD_W + gap);
}
static int abs_i(int v) { return (v < 0) ? -v : v; }
static int hand_center_x(int index, int hand_count) { return hand_card_x(index, hand_count) + CARD_W / 2; }
static int creature_center_x(int index) { return C_START_X + index * (C_W + C_GAP) + C_W / 2; }
static int trap_center_x(int index) { return T_START_X + index * (T_W + T_GAP) + T_W / 2; }
static int current_focus_center_x(int focus_row, int hand_count, int hand_sel, int plr_trap_sel, int plr_cre_sel, int opp_cre_sel, int opp_trap_sel) {
    if (focus_row == FOCUS_HAND) return hand_center_x(hand_sel, hand_count);
    if (focus_row == FOCUS_PLR_TRAP) return trap_center_x(plr_trap_sel);
    if (focus_row == FOCUS_PLR_CREATURE) return creature_center_x(plr_cre_sel);
    if (focus_row == FOCUS_OPP_CREATURE) return creature_center_x(opp_cre_sel);
    return trap_center_x(opp_trap_sel);
}
static int pick_aligned_hand(int hand_count, int target_x, int memory_idx) {
    int best_idx = -1, best_score = 999999;
    for (int i = 0; i < hand_count; i++) {
        int score = abs_i(hand_center_x(i, hand_count) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_idx = i; }
    }
    return best_idx;
}
static int pick_aligned_creature(const struct Card slots[ZONE_COUNT], int target_x, int memory_idx) {
    int best_idx = -1, best_score = 999999;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active) continue;
        int score = abs_i(creature_center_x(i) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_idx = i; }
    }
    return best_idx;
}
/* Gear target: closest ally that does not already carry gear, so a second
 * gear can never stack on (and orphan) the first. */
static int pick_aligned_ungeared_creature(const struct Card slots[ZONE_COUNT], int target_x, int memory_idx) {
    int best_idx = -1, best_score = 999999;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active || slots[i].gear_slot >= 0) continue;
        int score = abs_i(creature_center_x(i) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_idx = i; }
    }
    return best_idx;
}
/* Closest monster that is available to attack (active and not exhausted). */
static int pick_aligned_ready_creature(const struct Card slots[ZONE_COUNT], int target_x, int memory_idx) {
    int best_idx = -1, best_score = 999999;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active || slots[i].exhausted) continue;
        int score = abs_i(creature_center_x(i) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_idx = i; }
    }
    return best_idx;
}
static int count_active_creatures(const struct Card slots[ZONE_COUNT]) { int n = 0; for (int i = 0; i < ZONE_COUNT; i++) if (slots[i].active) n++; return n; }
static int pick_nearest_creature(const struct Card slots[ZONE_COUNT], int src_idx) {
    if (src_idx >= 0 && src_idx < ZONE_COUNT && slots[src_idx].active) return src_idx;
    int best_idx = -1, best_dist = 999999, src_x = creature_center_x(src_idx);
    for (int i = 0; i < ZONE_COUNT; i++) if (slots[i].active) { int d = abs_i(creature_center_x(i) - src_x); if (d < best_dist) { best_dist = d; best_idx = i; } }
    return best_idx;
}
static int pick_taunt_or_aligned_creature(const struct Card slots[ZONE_COUNT], int target_x, int memory_idx) {
    int best_taunt = -1, best_score = 999999;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active || !(slots[i].flags & FLAG_TAUNT)) continue;
        int score = abs_i(creature_center_x(i) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_taunt = i; }
    }
    if (best_taunt >= 0) return best_taunt;
    return pick_aligned_creature(slots, target_x, memory_idx);
}
static int pick_taunt_or_nearest_creature(const struct Card slots[ZONE_COUNT], int src_idx) {
    int best_taunt = -1, best_dist = 999999, src_x = creature_center_x(src_idx);
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active || !(slots[i].flags & FLAG_TAUNT)) continue;
        int d = abs_i(creature_center_x(i) - src_x);
        if (d < best_dist) { best_dist = d; best_taunt = i; }
    }
    if (best_taunt >= 0) return best_taunt;
    return pick_nearest_creature(slots, src_idx);
}
static int pick_next_ready_creature(const struct Card slots[ZONE_COUNT], int cur_idx) {
    int idx = cur_idx;
    for (int step = 0; step < ZONE_COUNT; step++) { idx = (idx + 1 >= ZONE_COUNT) ? 0 : idx + 1; if (slots[idx].active && !slots[idx].exhausted) return idx; }
    return cur_idx;
}
/* ---- Attack prompt targeting helpers ---- */
static int pick_leftmost_creature(const struct Card slots[ZONE_COUNT]) {
    for (int i = 0; i < ZONE_COUNT; i++) if (slots[i].active) return i;
    return -1;
}
static int pick_leftmost_taunt_creature(const struct Card slots[ZONE_COUNT]) {
    for (int i = 0; i < ZONE_COUNT; i++) if (slots[i].active && (slots[i].flags & FLAG_TAUNT)) return i;
    return -1;
}
/* PICK TARGET landing spot: closest taunt if any taunt is up, else leftmost enemy. */
static int pick_prompt_target_start(const struct Card slots[ZONE_COUNT], int src_idx) {
    if (pick_leftmost_taunt_creature(slots) >= 0) return pick_taunt_or_nearest_creature(slots, src_idx);
    return pick_leftmost_creature(slots);
}
/* While targeting, L/R cycles only legal targets: taunts only if a taunt is up. */
static int step_attack_target_wrap(const struct Card slots[ZONE_COUNT], int cur_idx, int dir) {
    int taunts_only = (pick_leftmost_taunt_creature(slots) >= 0);
    int idx = cur_idx;
    for (int step = 0; step < ZONE_COUNT; step++) {
        idx = (dir > 0) ? ((idx + 1 >= ZONE_COUNT) ? 0 : idx + 1) : ((idx - 1 < 0) ? ZONE_COUNT - 1 : idx - 1);
        if (!slots[idx].active) continue;
        if (taunts_only && !(slots[idx].flags & FLAG_TAUNT)) continue;
        return idx;
    }
    return cur_idx;
}
static int pick_cursor_after_attack(const struct Card slots[ZONE_COUNT], int atk_idx) {
    int cand = pick_next_ready_creature(slots, atk_idx);
    if (cand >= 0 && cand < ZONE_COUNT && slots[cand].active && !slots[cand].exhausted) return cand;
    if (atk_idx >= 0 && atk_idx < ZONE_COUNT && slots[atk_idx].active) return atk_idx;
    int any = pick_leftmost_creature(slots);
    return (any >= 0) ? any : atk_idx;
}
static void reset_creature_exhaustion(struct Card slots[ZONE_COUNT]) {
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active) { slots[i].exhausted = 0; card_set_attacks_remaining(&slots[i], 0); continue; }
        slots[i].exhausted = 0;
        card_set_attacks_remaining(&slots[i], 1); /* Rush bonuses apply only on the summon turn. */
    }
}
static void prepare_summoned_creature(struct Card *card) {
    if (!card || !card->active) return;
    uint8_t rush = card_rush_level(card);
    card_set_attacks_remaining(card, rush ? rush : 0);
    card->exhausted = rush ? 0 : 1;
}
static void consume_creature_attack(struct Card *card) {
    if (!card || !card->active) return;
    uint8_t remaining = card_attacks_remaining(card);
    if (remaining > 1) {
        card_set_attacks_remaining(card, (uint8_t)(remaining - 1));
        card->exhausted = 0;
    } else {
        card_set_attacks_remaining(card, 0);
        card->exhausted = 1;
    }
}
static void send_trap_to_graveyard(struct Card traps[TRAP_COUNT], int slot, int *gy_count) {
    if (slot < 0 || slot >= TRAP_COUNT || !traps[slot].active) return;
    zero_card(&traps[slot]); card_set_origin_hand(&traps[slot], -1); traps[slot].gear_slot = -1; (*gy_count)++;
}
static void destroy_creature_and_gear(struct Card cre[ZONE_COUNT], int cre_slot, struct Card traps[TRAP_COUNT], int *gy_count) {
    if (cre_slot < 0 || cre_slot >= ZONE_COUNT || !cre[cre_slot].active) return;
    if (cre[cre_slot].gear_slot >= 0) send_trap_to_graveyard(traps, cre[cre_slot].gear_slot, gy_count);
    zero_card(&cre[cre_slot]); card_set_origin_hand(&cre[cre_slot], -1); cre[cre_slot].gear_slot = -1; (*gy_count)++;
}
/* Apply damage to a creature, popping Divine Shield instead of taking it.
 * Returns 1 when the shield absorbed the hit (caller plays the shatter).
 * Zero damage never pops a shield. Board wipes bypass this on purpose. */
static int damage_creature_shield(struct Card *c, int dmg) {
    if (!c || !c->active || dmg <= 0) return 0;
    uint8_t layers = card_shield_layers(c);
    if (layers > 0) {
        layers--;
        c->foil = (uint8_t)((c->foil & (CARD_META_FOIL_MASK |
                         (CARD_META_LEVEL_MASK << CARD_META_RUSH_SHIFT) |
                         (CARD_META_LEVEL_MASK << CARD_META_REGEN_SHIFT))) |
                         ((layers & CARD_META_LEVEL_MASK) << CARD_META_SHIELD_SHIFT));
        if (layers == 0) c->flags &= (uint8_t)~FLAG_SHIELD;
        g_shield_shatter_card = c;
        return 1; /* One complete hit is absorbed per shield layer. */
    }
    c->hp = (int8_t)(c->hp - dmg);
    return 0;
}
static int available_mana(int mana, int temp) {
    int t = mana + temp;
    if (t > 20) t = 20; /* HS hard ceiling rarely hit */
    return t;
}
static int try_spend_mana(int *mana, int *temp, int cost) {
    int avail = available_mana(*mana, *temp);
    if (cost > avail) return 0;
    /* spend temp first */
    if (*temp >= cost) { *temp -= cost; return 1; }
    cost -= *temp; *temp = 0;
    *mana -= cost;
    if (*mana < 0) *mana = 0;
    return 1;
}
static void start_of_turn_mana(int *mana, int *max_mana, int *temp) {
    if (*max_mana < MAX_MANA) (*max_mana)++;
    *mana = *max_mana;
    *temp = 0;
}

static void apply_regen_to_side(struct Card cre[ZONE_COUNT], int cre_y) {
    for (int z = 0; z < ZONE_COUNT; z++) {
        if (!cre[z].active) continue;
        uint8_t regen = card_regen_level(&cre[z]);
        if (regen == 0) continue;
        int h = cre[z].hp + (int)regen;
        if (h > 35) h = 35;
        cre[z].hp = (int8_t)h;
        animate_regen_green_mist(C_START_X + z * (C_W + C_GAP) + C_W / 2, cre_y + C_H / 2);
    }
}

static void tick_continuous_spells(struct Card traps[TRAP_COUNT],
                                   struct Card owner_cre[ZONE_COUNT], struct Card foe_cre[ZONE_COUNT],
                                   struct Card foe_trap[TRAP_COUNT], int *foe_gy,
                                   int *owner_hp, int *foe_hp, int trap_row_y, int owner_cre_y, int foe_cre_y) {
    for (int t = 0; t < TRAP_COUNT; t++) {
        struct Card *c = &traps[t];
        if (!c->active || c->kind != CARD_SPELL || c->spell_effect != SPELL_CONT) continue;

        uint8_t sub = c->flags;
        int trap_cx = T_START_X + t * (T_W + T_GAP) + T_W / 2;
        int trap_cy = trap_row_y + T_H / 2;

        /* Every continuous effect fires once, at the beginning of its owner's turn. */
        if (sub == 0) { /* STARBURN AURA: 1 damage to foe HP + spinning crackling lightning beam */
            if (*foe_hp > 0) { *foe_hp -= 1; if (owner_cre_y == PLR_CREATURE_Y) rec_face_damage(1); else rec_damage_taken(1); }
            int hp_target_y = (foe_cre_y == OPP_CREATURE_Y) ? 12 : (SCREEN_H - 10);
            int hx = SCREEN_W - 20;
            for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
            for (int f = 0; f < 14; f++) {
                vsync();
                restore_rect_from_snapshot(0, 0, SCREEN_W, SCREEN_H);
                int spin_ox = ((f % 4) - 1) * 2;
                int spin_oy = (((f + 1) % 4) - 1) * 2;
                draw_color_slash(trap_cx + spin_ox, trap_cy + spin_oy, hx - spin_ox, hp_target_y - spin_oy, (f + sub) & 7, 2, f >= 11);
                /* crackling lightning arcs spiraling along beam */
                int segs = 5;
                int px0 = trap_cx, py0 = trap_cy;
                for (int s = 1; s <= segs; s++) {
                    int nx = trap_cx + ((hx - trap_cx) * s) / segs + (s < segs ? (((f * 7 + s * 13) & 7) - 3) * 2 : 0);
                    int ny = trap_cy + ((hp_target_y - trap_cy) * s) / segs + (s < segs ? (((f * 5 + s * 11) & 7) - 3) * 2 : 0);
                    draw_line_15(px0, py0, nx, ny, RGB15(31, 31, 24));
                    px0 = nx; py0 = ny;
                }
            }
            restore_rect_from_snapshot(0, 0, SCREEN_W, SCREEN_H);
        } else if (sub == 1) { /* AETHER WELL: heal owner +2 HP */
            { int before = *owner_hp; *owner_hp += 2;
              if (*owner_hp > MAX_HP) *owner_hp = MAX_HP;
              if (owner_cre_y == PLR_CREATURE_Y) rec_add(&g_records.healing_done, *owner_hp - before); }
            animate_regen_green_mist(trap_cx, trap_cy - 14);
        } else if (sub == 2) { /* ION STORM: 1 damage to every foe unit + spinning crackling lightning beam */
            for (int z = 0; z < ZONE_COUNT; z++) {
                if (!foe_cre[z].active) continue;
                int tx = C_START_X + z * (C_W + C_GAP) + C_W / 2;
                int ty = foe_cre_y + C_H / 2;
                for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
                for (int f = 0; f < 10; f++) {
                    vsync();
                    restore_rect_from_snapshot(0, 0, SCREEN_W, SCREEN_H);
                    int spin_ox = ((f % 4) - 1) * 2;
                    int spin_oy = (((f + 1) % 4) - 1) * 2;
                    draw_color_slash(trap_cx + spin_ox, trap_cy + spin_oy, tx - spin_ox, ty - spin_oy, (z + f) & 7, 2, f >= 8);
                    int segs = 4;
                    int px0 = trap_cx, py0 = trap_cy;
                    for (int s = 1; s <= segs; s++) {
                        int nx = trap_cx + ((tx - trap_cx) * s) / segs + (s < segs ? (((f * 9 + s * 7 + z) & 7) - 3) * 2 : 0);
                        int ny = trap_cy + ((ty - trap_cy) * s) / segs + (s < segs ? (((f * 3 + s * 13 + z) & 7) - 3) * 2 : 0);
                        draw_line_15(px0, py0, nx, ny, RGB15(24, 31, 31));
                        px0 = nx; py0 = ny;
                    }
                }
                restore_rect_from_snapshot(0, 0, SCREEN_W, SCREEN_H);
                if (damage_creature_shield(&foe_cre[z], 1))
                    animate_shield_shatter_dust(tx, ty);
                if (foe_cre[z].active && foe_cre[z].hp <= 0) {
                    if (owner_cre_y == PLR_CREATURE_Y) rec_add(&g_records.monsters_destroyed, 1);
                    else rec_add(&g_records.monsters_lost, 1);
                    destroy_creature_and_gear(foe_cre, z, foe_trap, foe_gy);
                }
            }
        } else if (sub == 3) { /* NEBULA MEND: +1 HP to all allied units */
            animate_regen_green_mist(trap_cx, trap_cy);
            for (int z = 0; z < ZONE_COUNT; z++) {
                if (!owner_cre[z].active) continue;
                int h = owner_cre[z].hp + 1;
                if (h > 35) h = 35;
                if (owner_cre_y == PLR_CREATURE_Y) rec_add(&g_records.healing_done, h - owner_cre[z].hp);
                owner_cre[z].hp = (int8_t)h;
                int mx = C_START_X + z * (C_W + C_GAP) + C_W / 2;
                int my = owner_cre_y + C_H / 2;
                animate_regen_green_mist(mx, my);
            }
        } else if (sub == 4) { /* VOID SIPHON: drain 1 foe HP and heal owner 1 + spinning crackling lightning beam */
            if (*foe_hp > 0) { *foe_hp -= 1; if (owner_cre_y == PLR_CREATURE_Y) rec_face_damage(1); else rec_damage_taken(1); }
            { int before = *owner_hp; *owner_hp += 1;
              if (*owner_hp > MAX_HP) *owner_hp = MAX_HP;
              if (owner_cre_y == PLR_CREATURE_Y) rec_add(&g_records.healing_done, *owner_hp - before); }
            int hp_target_y = (foe_cre_y == OPP_CREATURE_Y) ? 12 : (SCREEN_H - 10);
            int hx = SCREEN_W - 20;
            for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
            for (int f = 0; f < 14; f++) {
                vsync();
                restore_rect_from_snapshot(0, 0, SCREEN_W, SCREEN_H);
                int spin_ox = ((f % 4) - 1) * 2;
                int spin_oy = (((f + 1) % 4) - 1) * 2;
                draw_color_slash(trap_cx + spin_ox, trap_cy + spin_oy, hx - spin_ox, hp_target_y - spin_oy, (f + 5) & 7, 2, f >= 11);
                int segs = 5;
                int px0 = trap_cx, py0 = trap_cy;
                for (int s = 1; s <= segs; s++) {
                    int nx = trap_cx + ((hx - trap_cx) * s) / segs + (s < segs ? (((f * 11 + s * 5) & 7) - 3) * 2 : 0);
                    int ny = trap_cy + ((hp_target_y - trap_cy) * s) / segs + (s < segs ? (((f * 7 + s * 9) & 7) - 3) * 2 : 0);
                    draw_line_15(px0, py0, nx, ny, RGB15(31, 20, 31));
                    px0 = nx; py0 = ny;
                }
            }
            restore_rect_from_snapshot(0, 0, SCREEN_W, SCREEN_H);
            animate_regen_green_mist(trap_cx, trap_cy - 10);
        }
    }
}


static int can_play_spell(const struct Card *spell, const struct Card plr_cre[ZONE_COUNT], const struct Card opp_cre[ZONE_COUNT]) {
    if (!spell || spell->kind != CARD_SPELL) return 0;
    if (spell->spell_effect == SPELL_FIREBOLT) return count_active_creatures(opp_cre) > 0;
    if (spell->spell_effect == SPELL_HEAL) return count_active_creatures(plr_cre) > 0;
    if (spell->card_id == 1) return 1; /* The Coin is always playable (+1 temp mana) */
    if (spell->spell_effect == SPELL_DIRECT) return spell->atk > 0;
    if (spell->spell_effect == SPELL_CONT) return 1;
    if (spell->spell_effect == SPELL_BLACKHOLE) return (count_active_creatures(plr_cre) + count_active_creatures(opp_cre)) > 0;
    if (spell->spell_effect == SPELL_DRAW) return 1; /* always playable */
    return 0;
}
static int pick_aligned_trap(const struct Card slots[TRAP_COUNT], int target_x, int memory_idx) {
    int best_idx = -1, best_score = 999999;
    for (int i = 0; i < TRAP_COUNT; i++) {
        if (!slots[i].active) continue;
        int score = abs_i(trap_center_x(i) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_idx = i; }
    }
    return best_idx;
}
/* Enemy secrets stay secret: only public cards in the enemy trap row
 * (gear) can ever receive focus. Returns -1 if only secrets / empty. */
static int pick_aligned_public_trap(const struct Card slots[TRAP_COUNT], int target_x, int memory_idx) {
    int best_idx = -1, best_score = 999999;
    for (int i = 0; i < TRAP_COUNT; i++) {
        if (!slots[i].active || slots[i].kind == CARD_TRAP) continue;
        int score = abs_i(trap_center_x(i) - target_x) * 4 + ((memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0);
        if (score < best_score) { best_score = score; best_idx = i; }
    }
    return best_idx;
}
static int step_public_trap_row_wrap(const struct Card slots[TRAP_COUNT], int cur_idx, int dir) {
    int idx = cur_idx;
    for (int step = 0; step < TRAP_COUNT; step++) {
        idx = (dir > 0) ? ((idx + 1 >= TRAP_COUNT) ? 0 : idx + 1) : ((idx - 1 < 0) ? TRAP_COUNT - 1 : idx - 1);
        if (slots[idx].active && slots[idx].kind != CARD_TRAP) return idx;
    }
    return cur_idx;
}
static int pick_center_outward_creature_slot(const struct Card slots[ZONE_COUNT]) {
    static const int order[ZONE_COUNT] = { 3, 2, 4, 1, 5, 0, 6 };
    for (int i = 0; i < ZONE_COUNT; i++) if (!slots[order[i]].active) return order[i];
    return -1;
}
static int pick_corresponding_open_trap_slot(const struct Card slots[TRAP_COUNT], int src_x) {
    int best_idx = -1, best_dist = 999999;
    for (int i = 0; i < TRAP_COUNT; i++) if (!slots[i].active) { int d = abs_i(trap_center_x(i) - src_x); if (d < best_dist) { best_dist = d; best_idx = i; } }
    return best_idx;
}
static int step_card_row_wrap(const struct Card *slots, int count, int cur_idx, int dir) {
    if (count <= 0) return cur_idx;
    int idx = cur_idx;
    for (int step = 0; step < count; step++) { idx = (dir > 0) ? ((idx + 1 >= count) ? 0 : idx + 1) : ((idx - 1 < 0) ? count - 1 : idx - 1); if (slots[idx].active) return idx; }
    return cur_idx;
}
static int step_ready_creature_wrap(const struct Card slots[ZONE_COUNT], int cur_idx, int dir) {
    int idx = cur_idx;
    for (int step = 0; step < ZONE_COUNT; step++) { idx = (dir > 0) ? ((idx + 1 >= ZONE_COUNT) ? 0 : idx + 1) : ((idx - 1 < 0) ? ZONE_COUNT - 1 : idx - 1); if (slots[idx].active && !slots[idx].exhausted) return idx; }
    return step_card_row_wrap(slots, ZONE_COUNT, cur_idx, dir);
}
static int step_hand_horizontal_wrap(int hand_count, int cur_idx, int dir) {
    if (hand_count <= 0) return 0;
    return (dir > 0) ? ((cur_idx + 1 >= hand_count) ? 0 : cur_idx + 1) : ((cur_idx - 1 < 0) ? hand_count - 1 : cur_idx - 1);
}
static uint16_t card_neon_color(uint8_t kind, uint16_t fallback) {
    if (kind == CARD_TRAP) return RGB15(20,8,31);
    if (kind == CARD_GEAR) return RGB15(31,22,4);
    if (kind == CARD_SPELL) return RGB15(4,16,31);
    if (kind == CARD_CREATURE) return RGB15(18,11,5);
    return fallback;
}
static const char *card_type_badge(const struct Card *card) {
    if (!card || !card->active) return "--";
    if (card->kind == CARD_CREATURE) return ""; /* no MN text: skill icon top-left instead */
    if (card->kind == CARD_TRAP) return "SC";     /* Secret */
    if (card->kind == CARD_GEAR) return "WP";     /* Weapon */
    if (card->kind == CARD_SPELL) {
        if (card->spell_effect == SPELL_BLACKHOLE) return "SW";
        if (card->spell_effect == SPELL_HEAL) return "HL";
        if (card->spell_effect == SPELL_CONT) return "CT";
        if (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT) return "FB";
        return "SP";
    }
    return "--";
}
static const char *card_name(const struct Card *card) {
    if (!card || !card->active) return "EMPTY";
    static char namebuf[24];
    if (card->card_id == 1 && card->kind == CARD_SPELL && card->atk == 0 && card->hp == 0)
        return "MANA COIN";
    if (card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT && card->flags < 5) {
        catalog_short_name(2000 + card->flags, namebuf, 24);
        return namebuf;
    }
    /* card_id == catalog_idx + 1 for normal cards; cont uses full idx.
     * Starter-deck cards are not always the catalog card their card_id
     * points at: if kind/effect disagree with the catalog entry, name
     * the card from its real kind/effect instead of borrowing a name
     * that describes a different card. */
    int idx = (int)card->card_id;
    if (idx >= 1) idx -= 1;
    if (idx < 0) idx = 0;
    if (idx >= CARD_CATALOG_SIZE) idx = CARD_CATALOG_SIZE - 1;
    {
        struct Card cat;
        get_catalog_card(idx, &cat);
        int mismatch = (cat.kind != card->kind);
        if (!mismatch && (card->kind == CARD_SPELL || card->kind == CARD_TRAP)) {
            if (cat.spell_effect != card->spell_effect) mismatch = 1;
            else if (card->spell_effect == SPELL_HEAL &&
                     (cat.atk > 0) != (card->atk > 0)) mismatch = 1;
            else if (card->kind == CARD_SPELL &&
                     card->spell_effect == SPELL_DRAW &&
                     cat.atk != card->atk) mismatch = 1;
        }
        if (mismatch) {
            card_fallback_name(card, namebuf, 24);
            return namebuf;
        }
    }
    catalog_short_name(idx, namebuf, 24);
    return namebuf;
}
static int str_len_simple(const char *s) {
    int n = 0;
    while (s && s[n] != '\0') n++;
    return n;
}
static void card_short_desc(const struct Card *card, const char **line1, const char **line2) {
    if (!card || !card->active) { *line1 = "EMPTY SLOT"; *line2 = "NO CARD HERE"; return; }
    if (card->card_id == 1) {
        *line1 = "A COIN OVERFLOWING WITH MANA,";
        *line2 = "WILL COME IN HANDY LATER!";
        return;
    }
    if (card->kind == CARD_CREATURE) {
        int f = card->flags;
        int n = 0;
        if (f & FLAG_RUSH) n++;
        if (f & FLAG_REGEN) n++;
        if (f & FLAG_TAUNT) n++;
        if (f & FLAG_SHIELD) n++;
        if (n >= 2) {
            /* Dual (or more) abilities: include ability levels on the description page. */
            static char dual_l1[32];
            static char dual_l2[32];
            int p1 = 0, p2 = 0;
            uint8_t s_lv = card_shield_layers(card);
            uint8_t r_lv = card_rush_level(card);
            uint8_t g_lv = card_regen_level(card);
            int first = 1;
            const char *kw;
            if (f & FLAG_SHIELD) {
                kw = "SHIELD";
                while (*kw && p1 < 30) dual_l1[p1++] = *kw++;
                if (s_lv >= 2 && p1 < 29) { dual_l1[p1++] = ' '; dual_l1[p1++] = (char)('0' + (s_lv > 9 ? 9 : s_lv)); }
                kw = (s_lv >= 2) ? "BLK " : "BLOCK HIT";
                while (*kw && p2 < 30) dual_l2[p2++] = *kw++;
                if (s_lv >= 2 && p2 < 30) dual_l2[p2++] = (char)('0' + (s_lv > 9 ? 9 : s_lv));
                first = 0;
            }
            if (f & FLAG_RUSH) {
                if (!first) {
                    if (p1 < 28) { dual_l1[p1++] = ' '; dual_l1[p1++] = '+'; dual_l1[p1++] = ' '; }
                    if (p2 < 28) { dual_l2[p2++] = ' '; dual_l2[p2++] = '/'; dual_l2[p2++] = ' '; }
                }
                kw = "RUSH";
                while (*kw && p1 < 30) dual_l1[p1++] = *kw++;
                if (r_lv >= 2 && p1 < 29) { dual_l1[p1++] = ' '; dual_l1[p1++] = (char)('0' + (r_lv > 9 ? 9 : r_lv)); }
                kw = (r_lv >= 2) ? "ATK " : "HIT 1ST";
                while (*kw && p2 < 30) dual_l2[p2++] = *kw++;
                if (r_lv >= 2 && p2 < 30) dual_l2[p2++] = (char)('0' + (r_lv > 9 ? 9 : r_lv));
                first = 0;
            }
            if (f & FLAG_REGEN) {
                if (!first) {
                    if (p1 < 28) { dual_l1[p1++] = ' '; dual_l1[p1++] = '+'; dual_l1[p1++] = ' '; }
                    if (p2 < 28) { dual_l2[p2++] = ' '; dual_l2[p2++] = '/'; dual_l2[p2++] = ' '; }
                }
                kw = "REGEN";
                while (*kw && p1 < 30) dual_l1[p1++] = *kw++;
                if (g_lv >= 2 && p1 < 29) { dual_l1[p1++] = ' '; dual_l1[p1++] = (char)('0' + (g_lv > 9 ? 9 : g_lv)); }
                kw = (g_lv >= 2) ? "HEAL " : "HEAL TURN";
                while (*kw && p2 < 30) dual_l2[p2++] = *kw++;
                if (g_lv >= 2 && p2 < 30) dual_l2[p2++] = (char)('0' + (g_lv > 9 ? 9 : g_lv));
                first = 0;
            }
            if (f & FLAG_TAUNT) {
                if (!first) {
                    if (p1 < 28) { dual_l1[p1++] = ' '; dual_l1[p1++] = '+'; dual_l1[p1++] = ' '; }
                    if (p2 < 28) { dual_l2[p2++] = ' '; dual_l2[p2++] = '/'; dual_l2[p2++] = ' '; }
                }
                kw = "TAUNT";
                while (*kw && p1 < 30) dual_l1[p1++] = *kw++;
                kw = "GUARD HP";
                while (*kw && p2 < 30) dual_l2[p2++] = *kw++;
            }
            dual_l1[p1] = '\0';
            dual_l2[p2] = '\0';
            *line1 = dual_l1;
            *line2 = dual_l2;
        } else if (f & FLAG_RUSH) {
            uint8_t level = card_rush_level(card);
            if (level >= 3) { *line1 = "RUSH 3 UNIT"; *line2 = "3 ATTACKS ON ENTRY"; }
            else if (level == 2) { *line1 = "RUSH 2 UNIT"; *line2 = "2 ATTACKS ON ENTRY"; }
            else { *line1 = "RUSH UNIT"; *line2 = "HITS FIRST TURN"; }
        } else if (f & FLAG_REGEN) {
            uint8_t level = card_regen_level(card);
            if (level >= 3) { *line1 = "REGEN 3 UNIT"; *line2 = "HEALS 3 EACH TURN"; }
            else if (level == 2) { *line1 = "REGEN 2 UNIT"; *line2 = "HEALS 2 EACH TURN"; }
            else { *line1 = "REGEN UNIT"; *line2 = "HEALS EACH TURN"; }
        } else if (f & FLAG_TAUNT) { *line1 = "TAUNT UNIT"; *line2 = "GUARDS YOUR HP"; }
        else if (f & FLAG_SHIELD) {
            uint8_t layers = card_shield_layers(card);
            if (layers >= 3) { *line1 = "SHIELD 3 UNIT"; *line2 = "BLOCKS 3 HITS"; }
            else if (layers == 2) { *line1 = "SHIELD 2 UNIT"; *line2 = "BLOCKS 2 HITS"; }
            else { *line1 = "SHIELD UNIT"; *line2 = "BLOCKS 1ST HIT"; }
        }
        else { *line1 = "CREATURE UNIT"; *line2 = "FIGHTS IN LANE"; }
    } else if (card->kind == CARD_GEAR) {
        *line1 = "GEAR ATTACH"; *line2 = "BUFFS ONE ALLY";
    } else if (card->kind == CARD_TRAP) {
        if (card->spell_effect == SPELL_DIRECT) { *line1 = "HP ZAP TRAP"; *line2 = "ZAPS ATTACKER"; }
        else if (card->spell_effect == SPELL_FIREBOLT) { *line1 = "FIRE TRAP"; *line2 = "BURNS ALL FOES"; }
        else if (card->spell_effect == SPELL_BLACKHOLE) { *line1 = "VOID WIPE"; *line2 = "WIPES THE BOARD"; }
        else if (card->spell_effect == SPELL_HEAL && card->atk > 0) { *line1 = "LIFE TRAP"; *line2 = "HEALS YOU+ALLY"; }
        else if (card->spell_effect == SPELL_HEAL) { *line1 = "HEAL TRAP"; *line2 = "HEALS YOUR HP"; }
        else if (card->spell_effect == SPELL_DRAW) { *line1 = "DRAW TRAP"; *line2 = "DRAWS 1 CARD"; }
        else { *line1 = "TRAP CARD"; *line2 = "SET ON TRAP ROW"; }
    } else if (card->kind == CARD_SPELL) {
        if (card->spell_effect == SPELL_CONT) {
            if (card->flags == 0)      { *line1 = "CONT: YOUR TURN"; *line2 = "1 DMG TO ENEMY HP"; }
            else if (card->flags == 1) { *line1 = "CONT: YOUR TURN"; *line2 = "HEAL 2 HP TO YOU"; }
            else if (card->flags == 2) { *line1 = "CONT: YOUR TURN"; *line2 = "1 DMG ALL FOES"; }
            else if (card->flags == 3) { *line1 = "CONT: YOUR TURN";  *line2 = "+1 HP ALL ALLIES"; }
            else                       { *line1 = "CONT: YOUR TURN";  *line2 = "DRAIN 1 HP FOE"; }
        } else if (card->spell_effect == SPELL_FIREBOLT) { *line1 = "FIREBOLT SPELL"; *line2 = "DMG ONE ENEMY"; }
        else if (card->spell_effect == SPELL_HEAL && card->atk > 0) { *line1 = "SINGLE HEAL"; *line2 = "HEALS ONE ALLY"; }
        else if (card->spell_effect == SPELL_HEAL) { *line1 = "PARTY HEAL"; *line2 = "HEALS ALL ALLIES"; }
        else if (card->spell_effect == SPELL_DIRECT) { *line1 = "BLAST SPELL"; *line2 = "DMG ENEMY HP"; }
        else if (card->spell_effect == SPELL_BLACKHOLE) { *line1 = "BLACKHOLE"; *line2 = "CLEARS ALL UNITS"; }
        else if (card->spell_effect == SPELL_DRAW) {
            if (card->atk >= 3) { *line1 = "DRAW 3 SPELL"; *line2 = "DRAWS 3 CARDS"; }
            else if (card->atk == 2) { *line1 = "DRAW 2 SPELL"; *line2 = "DRAWS 2 CARDS"; }
            else { *line1 = "DRAW 1 SPELL"; *line2 = "DRAWS 1 CARD"; }
        }
        else { *line1 = "SPELL CARD"; *line2 = "SINGLE USE CAST"; }
    } else {
        *line1 = "UNKNOWN CARD"; *line2 = "NO EFFECT";
    }
}
static int g_plr_deck_count = DECK_MIN; /* size of the player's deck this duel */
static void shuffle_deck(struct Card *deck, int count, uint32_t *seed) {
    /* Mix hardware timer + vcount + keyinput + frame entropy before every shuffle */
    uint32_t ent = ((uint32_t)REG_TM0CNT_L << 16) ^ ((uint32_t)REG_VCOUNT * 2654435761u)
                 ^ ((uint32_t)REG_KEYINPUT * 1103515245u) ^ (g_coin_anim_frame * 0x85EBCA6Bu);
    *seed ^= ent ^ 0xA5A5A5A5u;
    lcg_next(seed); lcg_next(seed); lcg_next(seed);
    /* Multi-pass Fisher-Yates so the opening hand is never the static table order */
    for (int pass = 0; pass < 4; pass++) {
        *seed ^= ((uint32_t)REG_TM0CNT_L * 2246822519u) ^ ((uint32_t)pass * 0x9E3779B9u);
        for (int i = count - 1; i > 0; i--) {
            uint32_t r = lcg_next(seed);
            int j = (int)umod_u32(r ^ (r >> 11) ^ (r >> 17), (uint32_t)(i + 1));
            struct Card tmp; copy_card(&tmp, &deck[i]); copy_card(&deck[i], &deck[j]); copy_card(&deck[j], &tmp);
        }
    }
}
enum DuelDifficulty {
    DIFF_EASY = 0, DIFF_MEDIUM = 1, DIFF_HARD = 2, DIFF_NIGHTMARE = 3
};
static int g_duel_difficulty = DIFF_EASY;

static void build_legal_40_card_decks(struct Card plr_deck[DECK_SIZE], struct Card ai_deck_pool[AI_DECK_SIZE], uint32_t *seed) {
    /* Balanced 40-card starter decks, each with 2 continuous spells */
    /* Field order must match struct Card: active, kind, card_id, atk, hp,
     * origin_hand, exhausted, flags, gear_slot, spell_effect, cost, foil.
     * (These tables were written cost-first, which zeroed every flag,
     * made creatures/gear free and turned spell effects into 255.) */
    static const struct Card plr_starter[DECK_MIN] = {
        { 1, CARD_CREATURE, 10, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 10, 1, 1, -1, 0, FLAG_REGEN, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 21, 1, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 21, 1, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 21, 1, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 2, 2, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 2, 2, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 2, 2, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 7, 1, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 7, 1, 2, -1, 0, FLAG_REGEN, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 7, 1, 2, -1, 0, FLAG_SHIELD, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 8, 2, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 8, 2, 2, -1, 0, FLAG_SHIELD, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 8, 2, 2, -1, 0, FLAG_TAUNT, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 3, 2, 3, -1, 0, FLAG_TAUNT, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 3, 2, 3, -1, 0, FLAG_TAUNT, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 3, 2, 3, -1, 0, FLAG_TAUNT, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 4, 3, 2, -1, 0, FLAG_RUSH, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 4, 3, 2, -1, 0, FLAG_SHIELD, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 9, 3, 3, -1, 0, FLAG_TAUNT, -1, 0, 4, 0 },
        { 1, CARD_CREATURE, 9, 3, 3, -1, 0, FLAG_REGEN, -1, 0, 4, 0 },
        { 1, CARD_CREATURE, 5, 4, 3, -1, 0, FLAG_SHIELD, -1, 0, 4, 0 },
        { 1, CARD_GEAR, 11, 1, 0, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_GEAR, 11, 1, 0, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_GEAR, 12, 0, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_SPELL, 13, 3, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 0 },
        { 1, CARD_SPELL, 14, 0, 0, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_SPELL, 15, 2, 0, -1, 0, 0, -1, SPELL_DIRECT, 1, 0 },
        { 1, CARD_TRAP, 17, 2, 2, -1, 0, 0, -1, SPELL_DIRECT, 1, 0 },
        { 1, CARD_TRAP, 18, 2, 2, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 0 },
        { 1, CARD_SPELL, 249, 0, 1, -1, 0, 3, -1, SPELL_CONT, 2, 0 }, /* Nebula Mend */
        { 1, CARD_SPELL, 246, 1, 0, -1, 0, 0, -1, SPELL_CONT, 2, 0 }, /* Starburn Aura */
        { 1, CARD_TRAP, 19, 0, 3, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_TRAP, 20, 2, 2, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_GEAR, 11, 1, 0, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_GEAR, 12, 0, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 6, 3, 3, -1, 0, FLAG_TAUNT, -1, 0, 4, 0 },
        { 1, CARD_CREATURE, 5, 4, 3, -1, 0, FLAG_SHIELD, -1, 0, 4, 0 },
        { 1, CARD_CREATURE, 7, 2, 3, -1, 0, FLAG_REGEN, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 4, 3, 2, -1, 0, FLAG_RUSH, -1, 0, 3, 0 }
    };
    static const struct Card ai_starter[AI_DECK_SIZE] = {
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 101, 1, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 101, 1, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 101, 1, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 103, 2, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 103, 2, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 103, 2, 1, -1, 0, FLAG_RUSH, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 102, 2, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 102, 2, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 102, 2, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 105, 2, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 105, 2, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 104, 2, 3, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 104, 2, 3, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 110, 3, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 110, 3, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 106, 3, 3, -1, 0, 0, -1, 0, 4, 0 },
        { 1, CARD_CREATURE, 109, 4, 3, -1, 0, 0, -1, 0, 4, 0 },
        { 1, CARD_GEAR, 111, 1, 0, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_GEAR, 111, 1, 0, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_GEAR, 112, 0, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_SPELL, 115, 3, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 0 },
        { 1, CARD_SPELL, 116, 0, 0, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_SPELL, 113, 2, 0, -1, 0, 0, -1, SPELL_DIRECT, 1, 0 },
        { 1, CARD_TRAP, 117, 2, 2, -1, 0, 0, -1, SPELL_DIRECT, 1, 0 },
        { 1, CARD_TRAP, 118, 2, 2, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 0 },
        { 1, CARD_SPELL, 247, 0, 2, -1, 0, 1, -1, SPELL_CONT, 3, 0 }, /* Aether Well */
        { 1, CARD_SPELL, 248, 1, 0, -1, 0, 2, -1, SPELL_CONT, 3, 0 }, /* Ion Storm */
        { 1, CARD_TRAP, 119, 0, 3, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_TRAP, 120, 2, 2, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_GEAR, 111, 1, 0, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_GEAR, 112, 0, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 109, 4, 3, -1, 0, 0, -1, 0, 4, 0 },
        { 1, CARD_CREATURE, 106, 3, 3, -1, 0, FLAG_TAUNT, -1, 0, 4, 0 },
        { 1, CARD_SPELL, 113, 2, 0, -1, 0, 0, -1, SPELL_DIRECT, 1, 0 },
        { 1, CARD_SPELL, 116, 2, 2, -1, 0, 0, -1, SPELL_HEAL, 2, 0 }
    };
    static const struct Card ai_ez_starter[AI_DECK_SIZE] = {
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 107, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 108, 1, 2, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 102, 2, 1, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 102, 2, 1, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 102, 2, 1, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 102, 2, 1, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_CREATURE, 105, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 105, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 105, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 105, 1, 1, -1, 0, 0, -1, 0, 1, 0 },
        { 1, CARD_CREATURE, 104, 2, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 104, 2, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 104, 2, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_CREATURE, 104, 2, 2, -1, 0, 0, -1, 0, 3, 0 },
        { 1, CARD_GEAR, 111, 1, 0, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_GEAR, 111, 1, 0, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_GEAR, 112, 0, 1, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_GEAR, 112, 0, 1, -1, 0, 0, -1, 0, 2, 0 },
        { 1, CARD_SPELL, 113, 1, 0, -1, 0, 0, -1, SPELL_DIRECT, 2, 0 },
        { 1, CARD_SPELL, 113, 1, 0, -1, 0, 0, -1, SPELL_DIRECT, 2, 0 },
        { 1, CARD_SPELL, 115, 1, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 0 },
        { 1, CARD_SPELL, 115, 1, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 0 },
        { 1, CARD_SPELL, 116, 0, 1, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_SPELL, 116, 0, 1, -1, 0, 0, -1, SPELL_HEAL, 2, 0 },
        { 1, CARD_TRAP, 117, 1, 1, -1, 0, 0, -1, SPELL_DIRECT, 2, 0 },
        { 1, CARD_TRAP, 119, 0, 1, -1, 0, 0, -1, SPELL_HEAL, 2, 0 }
    };
    static const struct Card ai_nightmare_starter[AI_DECK_SIZE] = {
        { 1, CARD_CREATURE, 109, 10, 12, -1, 0, FLAG_SHIELD | FLAG_RUSH | FLAG_REGEN | FLAG_TAUNT, -1, 0, 6, 1 },
        { 1, CARD_CREATURE, 109, 10, 12, -1, 0, FLAG_SHIELD | FLAG_RUSH | FLAG_REGEN | FLAG_TAUNT, -1, 0, 6, 1 },
        { 1, CARD_CREATURE, 106, 9, 10, -1, 0, FLAG_SHIELD | FLAG_RUSH, -1, 0, 5, 1 },
        { 1, CARD_CREATURE, 106, 9, 10, -1, 0, FLAG_SHIELD | FLAG_RUSH, -1, 0, 5, 1 },
        { 1, CARD_CREATURE, 110, 8, 10, -1, 0, FLAG_SHIELD | FLAG_TAUNT | FLAG_REGEN, -1, 0, 5, 1 },
        { 1, CARD_CREATURE, 110, 8, 10, -1, 0, FLAG_SHIELD | FLAG_TAUNT | FLAG_REGEN, -1, 0, 5, 1 },
        { 1, CARD_CREATURE, 104, 8, 8, -1, 0, FLAG_RUSH | FLAG_SHIELD, -1, 0, 4, 1 },
        { 1, CARD_CREATURE, 104, 8, 8, -1, 0, FLAG_RUSH | FLAG_SHIELD, -1, 0, 4, 1 },
        { 1, CARD_CREATURE, 103, 7, 7, -1, 0, FLAG_RUSH | FLAG_REGEN, -1, 0, 3, 1 },
        { 1, CARD_CREATURE, 103, 7, 7, -1, 0, FLAG_RUSH | FLAG_REGEN, -1, 0, 3, 1 },
        { 1, CARD_CREATURE, 102, 6, 8, -1, 0, FLAG_TAUNT | FLAG_SHIELD, -1, 0, 3, 1 },
        { 1, CARD_CREATURE, 102, 6, 8, -1, 0, FLAG_TAUNT | FLAG_SHIELD, -1, 0, 3, 1 },
        { 1, CARD_CREATURE, 101, 5, 5, -1, 0, FLAG_RUSH | FLAG_SHIELD, -1, 0, 2, 1 },
        { 1, CARD_CREATURE, 101, 5, 5, -1, 0, FLAG_RUSH | FLAG_SHIELD, -1, 0, 2, 1 },
        { 1, CARD_CREATURE, 105, 6, 6, -1, 0, FLAG_RUSH | FLAG_TAUNT, -1, 0, 2, 1 },
        { 1, CARD_CREATURE, 105, 6, 6, -1, 0, FLAG_RUSH | FLAG_TAUNT, -1, 0, 2, 1 },
        { 1, CARD_CREATURE, 107, 4, 4, -1, 0, FLAG_RUSH | FLAG_REGEN, -1, 0, 1, 1 },
        { 1, CARD_CREATURE, 107, 4, 4, -1, 0, FLAG_RUSH | FLAG_REGEN, -1, 0, 1, 1 },
        { 1, CARD_CREATURE, 108, 4, 5, -1, 0, FLAG_SHIELD | FLAG_TAUNT, -1, 0, 1, 1 },
        { 1, CARD_CREATURE, 108, 4, 5, -1, 0, FLAG_SHIELD | FLAG_TAUNT, -1, 0, 1, 1 },
        { 1, CARD_GEAR, 111, 6, 4, -1, 0, 0, -1, 0, 2, 1 },
        { 1, CARD_GEAR, 111, 6, 4, -1, 0, 0, -1, 0, 2, 1 },
        { 1, CARD_GEAR, 112, 4, 6, -1, 0, 0, -1, 0, 2, 1 },
        { 1, CARD_GEAR, 112, 4, 6, -1, 0, 0, -1, 0, 2, 1 },
        { 1, CARD_SPELL, 115, 10, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 3, 1 },
        { 1, CARD_SPELL, 115, 10, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 3, 1 },
        { 1, CARD_SPELL, 113, 8, 0, -1, 0, 0, -1, SPELL_DIRECT, 2, 1 },
        { 1, CARD_SPELL, 113, 8, 0, -1, 0, 0, -1, SPELL_DIRECT, 2, 1 },
        { 1, CARD_SPELL, 116, 0, 8, -1, 0, 0, -1, SPELL_HEAL, 2, 1 },
        { 1, CARD_SPELL, 116, 0, 8, -1, 0, 0, -1, SPELL_HEAL, 2, 1 },
        { 1, CARD_SPELL, 248, 1, 0, -1, 0, 2, -1, SPELL_CONT, 3, 1 }, /* Ion Storm */
        { 1, CARD_SPELL, 248, 1, 0, -1, 0, 2, -1, SPELL_CONT, 3, 1 }, /* Ion Storm */
        { 1, CARD_SPELL, 249, 1, 1, -1, 0, 4, -1, SPELL_CONT, 3, 1 }, /* Void Siphon */
        { 1, CARD_SPELL, 247, 0, 2, -1, 0, 1, -1, SPELL_CONT, 2, 1 }, /* Aether Well */
        { 1, CARD_TRAP, 117, 6, 0, -1, 0, 0, -1, SPELL_DIRECT, 2, 1 },
        { 1, CARD_TRAP, 117, 6, 0, -1, 0, 0, -1, SPELL_DIRECT, 2, 1 },
        { 1, CARD_TRAP, 118, 6, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 1 },
        { 1, CARD_TRAP, 118, 6, 0, -1, 0, 0, -1, SPELL_FIREBOLT, 2, 1 },
        { 1, CARD_TRAP, 119, 0, 6, -1, 0, 0, -1, SPELL_HEAL, 2, 1 },
        { 1, CARD_SPELL, 114, 0, 0, -1, 0, 0, -1, SPELL_BLACKHOLE, 4, 1 }
    };
    const struct Card *chosen_ai_deck = ai_starter;
    if (g_duel_difficulty == DIFF_EASY) chosen_ai_deck = ai_ez_starter;
    else if (g_duel_difficulty == DIFF_NIGHTMARE) chosen_ai_deck = ai_nightmare_starter;
    for (int i = 0; i < AI_DECK_SIZE; i++) {
        copy_card(&ai_deck_pool[i], &chosen_ai_deck[i]);
        if (g_duel_difficulty == DIFF_NIGHTMARE) {
            if (ai_deck_pool[i].kind == CARD_CREATURE)
                card_set_ability_levels(&ai_deck_pool[i],
                    (ai_deck_pool[i].flags & FLAG_RUSH) ? 2 : 0,
                    (ai_deck_pool[i].flags & FLAG_REGEN) ? 2 : 0,
                    (ai_deck_pool[i].flags & FLAG_SHIELD) ? 2 : 0);
            if (ai_deck_pool[i].cost > MAX_MANA) ai_deck_pool[i].cost = MAX_MANA;
        } else {
            ai_deck_pool[i].cost = compute_balanced_mana_cost(&ai_deck_pool[i]);
        }
    }
    /* Prefer the player's ACTIVE saved deck (DECK_MIN..DECK_SIZE cards) */
    init_deck_slots();
    if (active_deck_slot >= 0 && active_deck_slot < DECK_SLOT_COUNT &&
        deck_counts[active_deck_slot] >= DECK_MIN && deck_counts[active_deck_slot] <= DECK_SIZE) {
        g_plr_deck_count = deck_counts[active_deck_slot];
        for (int i = 0; i < g_plr_deck_count; i++) {
            get_catalog_card((int)deck_slots[active_deck_slot][i], &plr_deck[i]);
            card_set_origin_hand(&plr_deck[i], -1);
            plr_deck[i].exhausted = 0;
            plr_deck[i].gear_slot = -1;
        }
    } else {
        g_plr_deck_count = DECK_MIN;
        for (int i = 0; i < DECK_MIN; i++) {
            copy_card(&plr_deck[i], &plr_starter[i]);
            plr_deck[i].cost = compute_balanced_mana_cost(&plr_deck[i]);
        }
    }
    shuffle_deck(plr_deck, g_plr_deck_count, seed);
    shuffle_deck(ai_deck_pool, AI_DECK_SIZE, seed);
}
static int hand_has_coin(const struct Card hand[MAX_HAND], int hand_count) {
    for (int i = 0; i < hand_count; i++) if (hand[i].active && hand[i].card_id == 1) return 1;
    return 0;
}
static int draw_one_from_deck(struct Card deck[DECK_SIZE], int *deck_pos, struct Card hand[MAX_HAND], int *hand_count, int *gy_count) {
    if (*deck_pos >= g_plr_deck_count) return 0;
    int max_allowed = hand_has_coin(hand, *hand_count) ? MAX_HAND : MAX_NORMAL_HAND;
    if (*hand_count >= max_allowed) { (*deck_pos)++; (*gy_count)++; return 0; }
    copy_card(&hand[*hand_count], &deck[*deck_pos]);
    card_set_origin_hand(&hand[*hand_count], -1); hand[*hand_count].exhausted = 0; hand[*hand_count].gear_slot = -1;
    (*deck_pos)++; (*hand_count)++; return 1;
}
static void init_starter_cards(struct Card plr_deck[DECK_SIZE], int *plr_deck_pos, struct Card hand[MAX_HAND], int *hand_count, int *plr_gy,
                               struct Card ai_deck[AI_DECK_SIZE], int *ai_deck_pos, struct Card plr_cre[ZONE_COUNT], struct Card plr_trap[TRAP_COUNT],
                               struct Card opp_cre[ZONE_COUNT], struct Card opp_trap[TRAP_COUNT], uint32_t *rng_seed) {
    build_legal_40_card_decks(plr_deck, ai_deck, rng_seed);
    g_plr_fatigue = 0;
    *plr_deck_pos = 0; *ai_deck_pos = 0; *hand_count = 0;
    for (int i = 0; i < MAX_HAND; i++) hand[i].active = 0;
    for (int i = 0; i < OPENING_HAND; i++) draw_one_from_deck(plr_deck, plr_deck_pos, hand, &hand_count[0], plr_gy);
    for (int i = 0; i < ZONE_COUNT; i++) { plr_cre[i].active = 0; opp_cre[i].active = 0; }
    for (int t = 0; t < TRAP_COUNT; t++) { plr_trap[t].active = 0; opp_trap[t].active = 0; }
}

/* Field-wipe mark: the one purple swirl, drawn center-bottom. */
static void draw_field_wipe_swirl(int cx, int cy, int r) {
    static const int8_t sxo[8] = {0, 2, 3, 2, 0, -2, -3, -2};
    static const int8_t syo[8] = {-3, -2, 0, 2, 3, 2, 0, -2};
    for (int k = 0; k < 8; k++) {
        int px = cx + (sxo[k] * r) / 3;
        int py = cy + (syo[k] * r) / 3;
        uint16_t col = (k & 1) ? RGB15(28, 8, 31) : RGB15(18, 4, 26);
        if (r >= 5) fill_rect(px, py, 2, 2, col);
        else if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
            VRAM[py * SCREEN_W + px] = col;
    }
    for (int k = 0; k < 4; k++) {
        int px = cx + (sxo[k * 2] * r) / 6;
        int py = cy + (syo[k * 2] * r) / 6;
        if (r >= 5) fill_rect(px, py, 2, 2, RGB15(24, 12, 31));
        else if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
            VRAM[py * SCREEN_W + px] = RGB15(24, 12, 31);
    }
}

/* Persistent shield oval: exact final frame of the summon animation
 * (rx 7, ry 8, 1px gold rim, same rim colours), sized to sit inside
 * the field card's art window instead of spilling over the whole
 * card, so the animation settles into this and every later field
 * redraw keeps it until the shield pops. */
static void draw_shield_oval(int cx, int cy) {
    const int rx = 7, ry = 8;
    int rx2 = rx * rx, ry2 = ry * ry;
    int outer = rx2 * ry2;
    int irx = rx - 1, iry = ry - 1;
    int inner = (irx * irx) * (iry * iry);
    for (int dy = -ry; dy <= ry; dy++) {
        int py = cy + dy;
        if (py < 0 || py >= SCREEN_H) continue;
        for (int dx = -rx; dx <= rx; dx++) {
            int px = cx + dx;
            if (px < 0 || px >= SCREEN_W) continue;
            int d2 = dx * dx * ry2 + dy * dy * rx2;
            if (d2 <= outer && d2 >= inner) {
                int ang = (dx * 3 + dy * 2 + 33);
                VRAM[py * SCREEN_W + px] = ((ang & 15) < 5)
                    ? RGB15(31, 31, 18) : RGB15(31, 27, 2);
            }
        }
    }
}

/* No prismatic / foil frames — type color only for easy eye-ID */
static void draw_mini_full_card_frame(int x, int y, int w, int h, int selected, int armed, const struct Card *card,
                                  int is_creature_zone, uint16_t bg_color, uint16_t zone_neon, uint16_t glow_outer, uint16_t glow_inner) {
    (void)glow_outer;
    uint16_t tapped_rim = RGB15(9, 10, 13);
    int occupied = (card && card->active);
    uint16_t frame_col = occupied
        ? (card->exhausted ? tapped_rim : card_neon_color(card->kind, zone_neon))
        : zone_neon;

    draw_rect_outline(x - 1, y - 1, w + 2, h + 2,
                      armed ? RGB15(31, 8, 12) : (selected ? RGB15(4, 30, 31) : bg_color));

    if (occupied) {
        uint16_t fill;
        int is_field_wipe = (card->spell_effect == SPELL_BLACKHOLE &&
                             (card->kind == CARD_SPELL || card->kind == CARD_TRAP));
        int is_trap_row_slot = (w == T_W && h == T_H);
        /* On the battlefield: creature slots and secret-row slots
         * (including those exact field sizes while flying/wiping). */
        int is_field_card = (is_creature_zone ||
                             (w == C_W && h == C_H) || is_trap_row_slot);
        if (is_field_wipe) {
            /* Every field wipe is dark purple on the duel field. */
            fill = RGB15(7, 1, 13);
            frame_col = RGB15(17, 4, 25);
        } else if (card->kind == CARD_TRAP || card->kind == CARD_NONE) fill = RGB15(8, 2, 14); /* CARD_NONE: concealed enemy secret back */
        else if (card->kind == CARD_GEAR)  fill = RGB15(12, 8, 1);
        else if (card->kind == CARD_SPELL) {
            if (card->spell_effect == SPELL_CONT) {
                fill = RGB15(1, 5, 16);
                frame_col = RGB15(6, 20, 31);
            } else if (card->spell_effect == SPELL_HEAL) {
                fill = RGB15(1, 9, 3);
                frame_col = RGB15(6, 31, 12);
            } else if (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT) {
                fill = RGB15(10, 1, 2);
                frame_col = RGB15(31, 6, 6);
            } else {
                fill = RGB15(1, 4, 12);
                frame_col = RGB15(4, 16, 31);
            }
        } else {
            fill = card_is_foil(card) ? RGB15(5, 2, 12) : RGB15(6, 3, 1);
        }
        fill_rect(x, y, w, h, fill);
        draw_rect_outline(x, y, w, h, frame_col);

        /* Filled secret-row slots get no black inner art box: the
         * slot fill, frame, icon and value are the whole card. */
        if (h >= 14 && w >= 14 && !is_trap_row_slot) {
            int art_x = x + 2, art_y = y + 2, art_w = w - 4, art_h = h - 10;
            if (art_h > 4) {
                fill_rect(art_x, art_y, art_w, art_h,
                          is_field_wipe ? RGB15(4, 0, 9) : RGB15(2, 3, 6));
                draw_rect_outline(art_x, art_y, art_w, art_h,
                                  is_field_wipe ? RGB15(13, 3, 20) : dim_rgb15(frame_col, 1));
            }
        }

        /* Continuous flags pick the sub-effect, they are not a keyword. */
        if (card->flags && h >= 16 &&
            !(card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT))
            /* Secret-row cards: icon centred now the cost corner is
             * gone. Monsters keep their top-left icon exactly as-is. */
            draw_flag_icon(is_trap_row_slot ? x + (w - 7) / 2 : x + 1,
                           y + 1, card->flags, 1);

        if (card->kind != CARD_NONE && !is_field_card && h >= 16 && w >= 18)
            /* Cost: hand / gallery / pack only. Never on a card that is
             * on the field (monster, secret, gear or continuous):
             * there it is irrelevant visual noise.
             * CARD_NONE is used only for a concealed enemy secret back. */
            draw_digit_board(x + w - 6, y + 1, (int)card->cost, RGB15(18, 26, 31));

        /* The Coin: refined teal-cyan body, purple outer frame, smooth diagonal shimmer */
        if (card->card_id == 1 && w >= 12 && h >= 12) {
            uint16_t coin_cyan = RGB15(3, 18, 22);
            uint16_t coin_cyan_hi = RGB15(14, 27, 29);
            uint16_t coin_purple = RGB15(16, 5, 24);
            uint16_t coin_shim_alt = RGB15(16, 14, 24);
            fill_rect(x + 1, y + 1, w - 2, h - 2, coin_cyan);
            if (h >= 14 && w >= 14 && !is_trap_row_slot) {
                int ax = x + 2, ay = y + 2, aw = w - 4, ah = h - 10;
                if (ah > 4) {
                    fill_rect(ax, ay, aw, ah, RGB15(1, 10, 14));
                    draw_rect_outline(ax, ay, aw, ah, RGB15(6, 20, 24));
                }
            }
            /* Diagonal shimmer band sweeping across the mini card */
            int diag_span = w + h + 8;
            int diag_pos = (int)(((g_coin_anim_frame >> 1) + (uint32_t)x) % (uint32_t)diag_span) - 4;
            for (int ry = 1; ry < h - 1; ry++) {
                int py = y + ry;
                if (py < 0 || py >= SCREEN_H) continue;
                int rx0 = diag_pos - ry;
                for (int d = -1; d <= 2; d++) {
                    int rx = rx0 + d;
                    if (rx < 1 || rx >= w - 1) continue;
                    int px = x + rx;
                    if (px >= 0 && px < SCREEN_W) {
                        VRAM[py * SCREEN_W + px] = (d == 0 || d == 1) ? coin_cyan_hi : coin_shim_alt;
                    }
                }
            }
            /* Thin purple outer frame */
            draw_rect_outline(x, y, w, h, coin_purple);
        }
        /* Holographic / PRISMATIC foil treatment */
        if (card_is_foil(card) && w >= 12 && h >= 12) {
            static const uint16_t foil_shim[8] = {
                RGB15(31,31,28), RGB15(20,31,31), RGB15(28,18,31), RGB15(31,12,24),
                RGB15(31,28,8), RGB15(12,31,20), RGB15(8,20,31), RGB15(31,20,12)
            };
            /* Use frame counter (stable) instead of REG_VCOUNT to eliminate mid-draw flicker */
            uint32_t phase = (g_coin_anim_frame * 3u) + (uint32_t)(x * 3 + y);
            int ax = x + 1, ay = y + 1, aw = w - 2, ah = h - 2;
            for (int i = 0; i < 10; i++) {
                int sx = ax + (int)((phase * 5 + (uint32_t)i * 7) % (uint32_t)(aw > 1 ? aw : 1));
                int sy = ay + (int)((phase * 3 + (uint32_t)i * 11) % (uint32_t)(ah > 1 ? ah : 1));
                if (sx >= x && sx < x + w && sy >= y && sy < y + h)
                    VRAM[sy * SCREEN_W + sx] = foil_shim[(phase + (uint32_t)i) & 7u];
            }
            /* Diagonal gradient frame (field wipes stay dark purple).
             * Inside the card rect so the selected/armed outer outline
             * at x-1 stays visible. */
            if (!is_field_wipe) draw_prismatic_frame(x, y, w, h, 2);
        }

        /* ATK / HP in 9px fields: ATK spans x+1..x+9, HP spans
         * x+w-10..x+w-2, so both sit 1px inside the rim and never hang
         * off the card (board slot w=24 leaves a 4px gap between them).
         * Narrower than w=22 is a pack-flip frame: skip the numbers
         * until the card is wide enough to hold them. */
        if ((card->kind == CARD_CREATURE || is_creature_zone) && w >= 22 && h >= 14) {
            draw_two_digits_board(x + 1, y + h - 7, card->atk,
                                  card->exhausted ? tapped_rim : RGB15(31, 24, 6));
            draw_two_digits_board(x + w - 10, y + h - 7, card->hp,
                                  card->exhausted ? tapped_rim : RGB15(31, 24, 6));
        } else if (card->kind == CARD_GEAR && w >= 22 && h >= 14) {
            draw_two_digits_board(x + 1, y + h - 7, card->atk, RGB15(31, 24, 6));
            draw_two_digits_board(x + w - 10, y + h - 7, card->hp, RGB15(20, 20, 24));
        } else if (card->kind == CARD_TRAP) {
            if (card->spell_effect == SPELL_BLACKHOLE) {
                /* Field: swirl dead-centre, no cost/value to share with. */
                draw_field_wipe_swirl(x + w / 2,
                                      is_trap_row_slot ? y + h / 2 : y + h - 5, 3);
            } else if (card->spell_effect == SPELL_HEAL) {
                int hv = card->hp > 0 ? card->hp : (card->atk > 0 ? card->atk : 2);
                if (is_trap_row_slot)
                    /* Secret slot: number on the right, icon on the
                     * left (below), both centred in the 16px slot:
                     * digits span x+12..x+22, y+4..y+10. */
                    draw_two_digits_board(x + w - 11, y + h / 2 - 3, hv, RGB15(6, 31, 12));
                else if (w >= 22 && h >= 14)
                    draw_two_digits_board(x + (w - 9) / 2, y + h - 7, hv, RGB15(6, 31, 12));
                else
                    draw_two_digits_3x5(x + (w - 7) / 2, y + h - 6, hv, RGB15(6, 31, 12));
            } else if (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT) {
                if (is_trap_row_slot)
                    draw_two_digits_board(x + w - 11, y + h / 2 - 3, card->atk, RGB15(31, 6, 6));
                else if (w >= 22 && h >= 14)
                    draw_two_digits_board(x + (w - 9) / 2, y + h - 7, card->atk, RGB15(31, 6, 6));
                else
                    draw_two_digits_3x5(x + (w - 7) / 2, y + h - 6, card->atk, RGB15(31, 6, 6));
            } else {
                draw_text_5x7(x + (w > 12 ? w / 2 - 3 : 1),
                              is_trap_row_slot ? y + (h - 7) / 2 : y + h - 8,
                              "S", 1, RGB15(28, 14, 31));
            }
        } else if (card->kind == CARD_SPELL) {
            if (card->spell_effect == SPELL_BLACKHOLE) {
                /* Only mark: purple swirl, center-bottom. */
                draw_field_wipe_swirl(x + w / 2, y + h - 5, 3);
            } else if (card->card_id == 1) {
                /* The Coin: blue +1 temporary mana */
                draw_text_5x7(x + 2, y + h - 8, "+", 1, RGB15(8, 24, 31));
                draw_digit_board(x + w / 2 - 2, y + h - 7, 1, RGB15(8, 24, 31));
            } else if (card->spell_effect == SPELL_HEAL) {
                int hv = card->hp > 0 ? card->hp : (card->atk > 0 ? card->atk : 2);
                if (is_trap_row_slot)
                    draw_two_digits_board(x + w - 11, y + h / 2 - 3, hv, RGB15(6, 31, 12));
                else
                    draw_two_digits_board(x + (w - 9) / 2, y + h - 7, hv, RGB15(6, 31, 12));
            } else if (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT) {
                if (is_trap_row_slot)
                    draw_two_digits_board(x + w - 11, y + h / 2 - 3, card->atk, RGB15(31, 6, 6));
                else
                    draw_two_digits_board(x + (w - 9) / 2, y + h - 7, card->atk, RGB15(31, 6, 6));
            } else if (card->spell_effect != SPELL_CONT) {
                if (is_trap_row_slot)
                    draw_two_digits_board(x + w - 11, y + h / 2 - 3, card->atk, RGB15(18, 26, 31));
                else
                    draw_two_digits_board(x + (w - 9) / 2, y + h - 7, card->atk, RGB15(18, 26, 31));
            }
        }
        /* Unified 5x5 effect mark: same anchor, footprint and crisp pixels
         * for small spells and secrets. Single-target = bolt; AOE = hollow ring. */
        if ((card->kind == CARD_SPELL || card->kind == CARD_TRAP) &&
            card->spell_effect != SPELL_BLACKHOLE && card->spell_effect != SPELL_CONT &&
            !(card->kind == CARD_SPELL && card->card_id == 1) &&
            !(is_trap_row_slot && card->spell_effect == SPELL_NONE) && w >= 14 && h >= 10) {
            static const char *const bolt5[5] = {
                "...#.", "..##.", ".####", "..##.", ".#..."
            };
            int is_heal = (card->spell_effect == SPELL_HEAL);
            int is_damage = (card->spell_effect == SPELL_DIRECT ||
                             card->spell_effect == SPELL_FIREBOLT);
            /* FIREBOLT spells hit one selected creature, while FIREBOLT
             * traps hit every enemy creature. DIRECT damage is also
             * single-target (the opposing hero for spells, attacker for traps).
             * Only the FIREBOLT trap uses the AOE hollow-circle marker. */
            int is_aoe = is_heal ? (card->atk == 0) :
                         (card->kind == CARD_TRAP &&
                          card->spell_effect == SPELL_FIREBOLT);
            uint16_t ic = is_heal ? RGB15(6, 31, 12) :
                          (is_damage ? RGB15(31, 6, 6) : RGB15(18, 26, 31));
            if (is_trap_row_slot) {
                /* Secret slot: bold 7x7 icon on the left, value on
                 * the right, both centred in the slot height:
                 * icon x+2..x+8, y+4..y+10. */
                int icon_x = x + 2;
                int icon_y = y + (h - 7) / 2;
                if (is_heal) draw_heal_effect_icon(icon_x, icon_y, ic, is_aoe);
                else draw_damage_effect_icon(icon_x, icon_y, 7, is_aoe, ic);
            } else if (is_aoe) {
                /* Hollow 5x5 ring; keep the center transparent. */
                static const char *const ring5[5] = {
                    ".###.", "#...#", "#...#", "#...#", ".###."
                };
                for (int ir = 0; ir < 5; ir++) for (int ix = 0; ix < 5; ix++) {
                    if (ring5[ir][ix] == '#') {
                        int px = x + 2 + ix, py = y + 2 + ir;
                        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                            VRAM[py * SCREEN_W + px] = ic;
                    }
                }
            } else {
                for (int ir = 0; ir < 5; ir++) for (int ix = 0; ix < 5; ix++) {
                    if (bolt5[ir][ix] == '#') {
                        int px = x + 2 + ix, py = y + 2 + ir;
                        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                            VRAM[py * SCREEN_W + px] = ic;
                    }
                }
            }
        }
        /* Continuous cards: same icon language everywhere.
         * Hand: infinity upper-left, red/green bolt (single target) or
         * hollow circle (AOE) at the bottom left of the effect number.
         * Field secret row (no mana cost there): one centred row,
         * infinity | bolt/circle | number, all in the effect colour
         * for the bolt/circle and number, so what it does each turn
         * reads at a glance without inspecting it:
         *   red bolt 1 = 1 dmg to foe HP / drain 1
         *   green bolt 2 = heal owner 2
         *   red circle 1 = 1 dmg to all foe units
         *   green circle 1 = +1 HP to all allied units */
        if (card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT && w >= 14 && h >= 10) {
            static const char *const bolt5[5] = {
                "...#.", "..##.", ".####", "..##.", ".#..."
            };
            static const char *const ring5[5] = {
                ".###.", "#...#", "#...#", "#...#", ".###."
            };
            int sub = card->flags;
            int healing = (sub == 1 || sub == 3);
            int aoe = (sub == 2 || sub == 3);
            int amount = (sub == 1) ? 2 : 1;
            uint16_t ec = healing ? RGB15(6, 31, 12) : RGB15(31, 6, 6);
            if (is_trap_row_slot) {
                const char *const *effect_icon = aoe ? ring5 : bolt5;
                draw_blue_infinity_icon(x + 1, y + (h - 5) / 2, 1);
                for (int iy = 0; iy < 5; iy++) for (int ix = 0; ix < 5; ix++) {
                    if (effect_icon[iy][ix] == '#') {
                        int px = x + 11 + ix, py = y + (h - 5) / 2 + iy;
                        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                            VRAM[py * SCREEN_W + px] = ec;
                    }
                }
                draw_digit_board(x + 17, y + (h - 7) / 2, amount, ec);
            } else if (w < 22 || h < 16) {
                draw_blue_infinity_icon(x + (w - 9) / 2, y + (h - 5) / 2, 1);
            } else {
                draw_blue_infinity_icon(x + 2, y + 2, 1);
                const char *const *effect_icon = aoe ? ring5 : bolt5;
                /* Hand only. Effect number stays centered along the lower edge (its
                 * single digit spans x+(w-9)/2+2 .. +6, top at y+h-8).
                 * Put the 5x5 bolt/ring immediately left of that digit,
                 * with a 1px gap, vertically centered on the digit. */
                int icon_x = x + (w - 9) / 2 - 4;
                int icon_y = y + h - 7;
                for (int iy = 0; iy < 5; iy++) for (int ix = 0; ix < 5; ix++) {
                    if (effect_icon[iy][ix] == '#') {
                        int px = icon_x + ix, py = icon_y + iy;
                        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                            VRAM[py * SCREEN_W + px] = ec;
                    }
                }
                draw_two_digits_board(x + (w - 9) / 2, y + h - 7, amount, ec);
            }
        }
    } else {
        fill_rect(x, y, w, h, RGB15(1, 2, 4));
        draw_rect_outline(x, y, w, h, dim_rgb15(zone_neon, 2));
        if (h >= 14)
            draw_text_5x7(x + (w > 14 ? (w - 11) / 2 : 1), y + (h - 7) / 2, "--", 1, RGB15(6, 8, 12));
    }
        /* Shield oval stays on the field monster for as long as the
         * shield is up: static pixels, identical on every redraw, so
         * it neither pulses nor disappears after the summon animation.
         * It is gone on the first redraw after the last layer pops. */
        if (occupied && is_creature_zone && card->kind == CARD_CREATURE &&
            (card->flags & FLAG_SHIELD) && !g_suppress_shield_oval &&
            w >= 16 && h >= 16)
            draw_shield_oval(x + w / 2, y + 2 + (h - 10) / 2);
        /* Red crosshair overlay on active Taunt creatures on the board */
        if (occupied && is_creature_zone && card->kind == CARD_CREATURE && (card->flags & FLAG_TAUNT) && w >= 16 && h >= 16) {
            /* Centred in the art window (y+2, h-10 tall), a bit
             * above the whole-card centre. */
            int cx = x + w / 2, cy = y + 2 + (h - 10) / 2;
            uint16_t red_ch = RGB15(31, 4, 4);
            for (int i = -6; i <= 6; i++) {
                if (i >= -1 && i <= 1) continue;
                if (cx + i >= 0 && cx + i < SCREEN_W && cy >= 0 && cy < SCREEN_H) VRAM[cy * SCREEN_W + cx + i] = red_ch;
                if (cx >= 0 && cx < SCREEN_W && cy + i >= 0 && cy + i < SCREEN_H) VRAM[(cy + i) * SCREEN_W + cx] = red_ch;
            }
            draw_rect_outline(cx - 4, cy - 4, 9, 9, red_ch);
        }
    (void)glow_inner;
}

/* Green mist power-up with lots of particles that rise and fade off */
static void animate_regen_green_mist(int cx, int cy) {
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    static const int8_t px_off[16] = { -10,-7,-4,-1,2,5,8,10,-8,-3,1,6,-6,0,4,9 };
    static const int8_t py_off[16] = { 10,8,12,6,11,7,9,13,2,4,1,5,-3,0,-2,3 };
    for (int f = 0; f < 16; f++) {
        vsync();
        restore_rect_from_snapshot(cx - 14, cy - 18, 28, 36);
        uint16_t col = (f < 5) ? RGB15(10, 31, 14) : ((f < 11) ? RGB15(4, 24, 8) : RGB15(1, 12, 3));
        for (int i = 0; i < 16; i++) {
            int px = cx + px_off[i] + (((f + i) & 1) ? 1 : -1);
            int py = cy + py_off[i] - f;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) {
                VRAM[py * SCREEN_W + px] = col;
                if (f < 10 && py + 1 < SCREEN_H) VRAM[(py + 1) * SCREEN_W + px] = dim_rgb15(col, 1);
            }
        }
    }
    restore_rect_from_snapshot(cx - 14, cy - 18, 28, 36);
}

/* Puff of wind animation when a Rush card is summoned */
static void animate_rush_wind_puff(int cx, int cy) {
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    for (int f = 0; f < 12; f++) {
        vsync();
        restore_rect_from_snapshot(cx - 18, cy - 14, 36, 28);
        uint16_t col = (f < 6) ? RGB15(26, 31, 31) : RGB15(12, 18, 22);
        int span = 4 + f;
        for (int s = -1; s <= 1; s++) {
            int y = cy + s * 6;
            draw_line_15(cx - span, y, cx - span / 2, y - 1, col);
            draw_line_15(cx + span / 2, y + 1, cx + span, y, col);
        }
    }
    restore_rect_from_snapshot(cx - 18, cy - 14, 36, 28);
}

/* Red angry emoji face with steaming ears, dispersing into particles */
static void animate_taunt_angry_emoji(int cx, int cy) {
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    for (int f = 0; f < 18; f++) {
        vsync();
        restore_rect_from_snapshot(cx - 22, cy - 22, 44, 44);
        if (f < 10) {
            /* Red angry circle face */
            for (int dy = -6; dy <= 6; dy++) for (int dx = -6; dx <= 6; dx++) {
                if (dx * dx + dy * dy <= 36) {
                    int px = cx + dx, py = cy + dy;
                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                        VRAM[py * SCREEN_W + px] = RGB15(31, 4, 4);
                }
            }
            /* Angry slanted eyes */
            draw_line_15(cx - 4, cy - 2, cx - 2, cy - 1, RGB15(31, 31, 24));
            draw_line_15(cx + 4, cy - 2, cx + 2, cy - 1, RGB15(31, 31, 24));
            /* Frown */
            draw_line_15(cx - 3, cy + 3, cx + 3, cy + 3, RGB15(4, 0, 0));
            /* Steaming white puffs out both ears */
            int st = (f & 3);
            fill_rect(cx - 10 - st, cy - 2 - st, 3, 3, RGB15(31, 31, 31));
            fill_rect(cx + 8 + st, cy - 2 - st, 3, 3, RGB15(31, 31, 31));
        } else {
            int p = f - 10;
            uint16_t col = (p < 4) ? RGB15(31, 10, 8) : RGB15(18, 4, 4);
            for (int i = 0; i < 8; i++) {
                int ox = ((i & 1) ? 1 : -1) * (2 + p * 2);
                int oy = ((i & 2) ? 1 : -1) * (1 + p);
                int px = cx + ox, py = cy + oy;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = col;
            }
        }
    }
    restore_rect_from_snapshot(cx - 22, cy - 22, 44, 44);
}

/* The yellow oval shatters into yellow pixel dust: particles start
 * on the oval rim, fly outward, then drift down and fade. */
static void animate_shield_shatter_dust(int cx, int cy) {
    /* Snapshot once so every frame restores cleanly — prevents leftover pixels */
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    static const int8_t dx_lut[20] = { 0, 5, 9, 12, 13, 12, 9, 5, 0, -5,
                                       -9, -12, -13, -12, -9, -5, 7, -7, 11, -11 };
    static const int8_t dy_lut[20] = { -16, -15, -12, -7, 0, 7, 12, 15, 16, 15,
                                       12, 7, 0, -7, -12, -15, -14, -14, 10, 10 };
    for (int f = 0; f < 14; f++) {
        vsync();
        /* Larger restore rect covers the farthest particle travel */
        restore_rect_from_snapshot(cx - 26, cy - 28, 52, 56);
        uint16_t col = (f < 3) ? RGB15(31, 31, 20)
                     : (f < 7) ? RGB15(31, 27, 2)
                     : (f < 11) ? RGB15(24, 19, 1) : RGB15(13, 10, 0);
        for (int i = 0; i < 20; i++) {
            int px = cx + (dx_lut[i] * (4 + f)) / 12 + (((f + i) & 1) ? 1 : 0);
            /* Oval sits in the art window, 3px above card centre. */
            int py = cy - 3 + (dy_lut[i] * (4 + f)) / 14 + (f * f) / 18;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) {
                VRAM[py * SCREEN_W + px] = col;
                if (f < 6 && px + 1 < SCREEN_W) VRAM[py * SCREEN_W + px + 1] = RGB15(31, 27, 2);
            }
        }
    }
    restore_rect_from_snapshot(cx - 26, cy - 28, 52, 56);
    /* The snapshot still contains the shield oval (and shield icon).
     * Redraw the slot from the card as it is now, so a popped shield
     * stays popped; if a layer remains, the oval is redrawn with it.
     * The 1px outline ring is then put back from the snapshot so a
     * selected/armed outline is preserved exactly. */
    if (g_shield_shatter_card && g_shield_shatter_card->active) {
        int sx = cx - C_W / 2, sy = cy - C_H / 2;
        draw_mini_full_card_frame(sx, sy, C_W, C_H, 0, 0,
                                  g_shield_shatter_card, 1,
                                  RGB15(0, 0, 1), RGB15(18, 11, 5), 0, 0);
        for (int px = sx - 1; px <= sx + C_W; px++) {
            if (px < 0 || px >= SCREEN_W) continue;
            if (sy - 1 >= 0 && sy - 1 < SCREEN_H)
                VRAM[(sy - 1) * SCREEN_W + px] =
                    float_bg_snapshot[(sy - 1) * SCREEN_W + px];
            if (sy + C_H >= 0 && sy + C_H < SCREEN_H)
                VRAM[(sy + C_H) * SCREEN_W + px] =
                    float_bg_snapshot[(sy + C_H) * SCREEN_W + px];
        }
        for (int py = sy - 1; py <= sy + C_H; py++) {
            if (py < 0 || py >= SCREEN_H) continue;
            if (sx - 1 >= 0 && sx - 1 < SCREEN_W)
                VRAM[py * SCREEN_W + sx - 1] =
                    float_bg_snapshot[py * SCREEN_W + sx - 1];
            if (sx + C_W >= 0 && sx + C_W < SCREEN_W)
                VRAM[py * SCREEN_W + sx + C_W] =
                    float_bg_snapshot[py * SCREEN_W + sx + C_W];
        }
    }
    g_shield_shatter_card = 0;
}

static void conceal_enemy_secret_copy(struct Card *hidden) {
    if (!hidden) return;
    hidden->kind = CARD_NONE;
    hidden->card_id = 0;
    hidden->spell_effect = SPELL_NONE;
    hidden->atk = 0;
    hidden->hp = 0;
    hidden->cost = 0;
    hidden->flags = 0;
    hidden->foil = 0;
    hidden->exhausted = 0;
    hidden->gear_slot = -1;
}
static void draw_creature_slot_at(int x, int y, int selected, int armed, const struct Card *card, uint16_t bg_color, uint16_t creature_col, uint16_t occ_fill, uint16_t glow_outer, uint16_t glow_inner) { (void)occ_fill; draw_mini_full_card_frame(x, y, C_W, C_H, selected, armed, card, 1, bg_color, creature_col, glow_outer, glow_inner); }
static void draw_trap_slot_at(int tx, int ty, int selected, const struct Card *card, uint16_t bg_color, uint16_t trap_col, uint16_t occ_fill, uint16_t glow_outer, uint16_t glow_inner) {
    (void)occ_fill;
    /* Only enemy SECRET/TRAP cards are concealed. Enemy continuous spells
     * and gear use the exact same face-up mini-card renderer as player cards. */
    if (ty == OPP_TRAP_Y && card && card->active && card->kind == CARD_TRAP) {
        struct Card hidden;
        copy_card(&hidden, card);
        conceal_enemy_secret_copy(&hidden);
        /* A concealed secret is never a cursor target or inspectable card. */
        draw_mini_full_card_frame(tx, ty, T_W, T_H, 0, 0, &hidden, 0,
                                  bg_color, trap_col, glow_outer, glow_inner);
        return;
    }
    draw_mini_full_card_frame(tx, ty, T_W, T_H, selected, 0, card, 0,
                              bg_color, trap_col, glow_outer, glow_inner);
}
static void draw_hand_card_at(int x, int y, int selected, const struct Card *card, uint16_t card_fill, uint16_t card_border, uint16_t glow_outer, uint16_t glow_inner) { (void)card_fill; draw_mini_full_card_frame(x, y, CARD_W, CARD_H, selected, 0, card, 0, RGB15(0,0,1), card_border, glow_outer, glow_inner); }
static void draw_hand_card(int index, int hand_count, int lift_px, int selected, const struct Card *card, uint16_t card_fill, uint16_t card_border, uint16_t glow_outer, uint16_t glow_inner) { draw_hand_card_at(hand_card_x(index, hand_count), HAND_BASE_Y - lift_px, selected, card, card_fill, card_border, glow_outer, glow_inner); }
static void erase_card_delta_strips(int index, int hand_count, int old_lift, int new_lift, uint16_t bg_color) {
    int x = hand_card_x(index, hand_count) - 2;
    int w = CARD_W + 4;
    int old_y = HAND_BASE_Y - old_lift - 2;
    int new_y = HAND_BASE_Y - new_lift - 2;
    int h = CARD_H + 4;
    if (new_y < old_y) {
        fill_rect(x, new_y + h, w, old_y - new_y, bg_color);
    } else if (new_y > old_y) {
        fill_rect(x, old_y, w, new_y - old_y, bg_color);
    }
}
/* Paint the new hand FIRST, directly over the old one, and only then erase
 * the strips no card covers (gaps, above/below each card). The old order
 * wiped the whole hand band to near-black bg_color before repainting, and
 * because Mode 3 writes go straight to the scanned-out framebuffer, the
 * scanout caught that erased band for a frame whenever the repaint ran past
 * VBlank -- most visibly at start of turn, when mana goes up and the whole
 * board + hand is redrawn after the AI turn. Final pixels are identical;
 * there is just never a moment where the cards are black. */
static void draw_hand_row_no_flash(int hand_count, int hand_sel, int focus_row, const int lift[MAX_HAND], const struct Card hand[MAX_HAND], uint16_t bg_color, uint16_t card_fill, uint16_t card_border, uint16_t glow_outer, uint16_t glow_inner) {
    const int ey = HAND_BASE_Y - ELEVATE_PX - 3;
    const int bottom = 147; /* leave bottom HP/mana HUD intact */
    const int left = BOARD_X0 + 1;
    const int right = SCREEN_W - BOARD_X0 - 1;
    if (hand_count <= 0) {
        fill_rect(left, ey, right - left, bottom - ey, bg_color);
        return;
    }
    for (int i = 0; i < hand_count; i++)
        draw_hand_card(i, hand_count, lift[i], (focus_row == FOCUS_HAND && i == hand_sel), &hand[i], card_fill, card_border, glow_outer, glow_inner);
    /* Cleanup: everything in the band that is not a card footprint
     * (footprint includes the 1px selection outline on every side). */
    const int top_strip_bottom = HAND_BASE_Y - ELEVATE_PX - 1;
    if (top_strip_bottom > ey)
        fill_rect(left, ey, right - left, top_strip_bottom - ey, bg_color);
    int cursor = left;
    for (int i = 0; i < hand_count; i++) {
        int cx = hand_card_x(i, hand_count) - 1;
        if (cx > cursor) fill_rect(cursor, ey, cx - cursor, bottom - ey, bg_color);
        if (cx + CARD_W + 2 > cursor) cursor = cx + CARD_W + 2;
    }
    if (cursor < right) fill_rect(cursor, ey, right - cursor, bottom - ey, bg_color);
    for (int i = 0; i < hand_count; i++) {
        int cx = hand_card_x(i, hand_count) - 1;
        int cy = HAND_BASE_Y - lift[i] - 1;
        if (cy > top_strip_bottom)
            fill_rect(cx, top_strip_bottom, CARD_W + 2, cy - top_strip_bottom, bg_color);
        if (cy + CARD_H + 2 < bottom)
            fill_rect(cx, cy + CARD_H + 2, CARD_W + 2, bottom - (cy + CARD_H + 2), bg_color);
    }
}
static void redraw_hand_row_smooth(int new_count, int hand_sel, int focus_row, int lift[MAX_HAND], int prev_lift[MAX_HAND], const struct Card hand[MAX_HAND], uint16_t bg_color, uint16_t card_fill, uint16_t card_border, uint16_t glow_outer, uint16_t glow_inner) {
    draw_hand_row_no_flash(new_count, hand_sel, focus_row, lift, hand, bg_color, card_fill, card_border, glow_outer, glow_inner);
    for (int i = 0; i < new_count; i++) prev_lift[i] = lift[i];
}
__attribute__((unused)) static void draw_prismatic_heart_big(int x, int y, uint32_t phase) {
    static const char *const spr[7] = {
        ".##.##.",
        "#o#####",
        "#######",
        "#######",
        ".#####.",
        "..###..",
        "...#..."
    };
    static const uint16_t prism[7] = {
        RGB15(31, 6, 12), RGB15(31, 20, 4), RGB15(31, 31, 6),
        RGB15(6, 31, 16), RGB15(4, 28, 31), RGB15(18, 10, 31), RGB15(31, 10, 28)
    };
    for (int r = 0; r < 10; r++) {
        int sr = (r * 7) / 10;
        for (int c = 0; c < 10; c++) {
            int sc = (c * 7) / 10;
            char ch = spr[sr][sc];
            if (ch == '.') continue;
            uint16_t col = (ch == 'o') ? RGB15(31, 31, 28) : prism[(phase + (uint32_t)(r + c)) % 7u];
            int px = x + c, py = y + r;
            if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = col;
        }
    }
}
/* Simple solid heart (no prismatic / no flicker) */
static void draw_simple_heart(int x, int y) {
    static const char *const spr[7] = {
        ".##.##.", "#o#####", "#######", "#######", ".#####.", "..###..", "...#..."
    };
    for (int r = 0; r < 7; r++) for (int c = 0; c < 7; c++) {
        char ch = spr[r][c];
        if (ch == '.') continue;
        uint16_t col = (ch == 'o') ? RGB15(31, 24, 26) : RGB15(31, 6, 10);
        int px = x + c, py = y + r;
        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) VRAM[py * SCREEN_W + px] = col;
    }
}
static void animate_hud_hearts_tick(uint16_t bg_color) {
    /* no animated prismatic hearts — static redraw only when needed */
    (void)bg_color;
}
__attribute__((unused)) static void draw_mana_crystals(int x, int y, int cur, int mx) {
    if (mx < 0) mx = 0;
    if (mx > MAX_MANA) mx = MAX_MANA;
    if (cur < 0) cur = 0;
    if (cur > mx) cur = mx;
    for (int i = 0; i < mx; i++) {
        int px = x + i * 7;
        if (i < cur) {
            fill_rect(px, y, 5, 5, RGB15(4, 18, 31));
            draw_rect_outline(px, y, 5, 5, RGB15(10, 26, 31));
        } else {
            draw_rect_outline(px, y, 5, 5, RGB15(4, 8, 14));
        }
    }
    /* numeric fallback for clarity */
    draw_two_digits_3x5(x + mx * 7 + 2, y, cur, RGB15(14, 24, 31));
    draw_text_5x7(x + mx * 7 + 10, y, "/", 1, RGB15(10, 14, 18));
    draw_two_digits_3x5(x + mx * 7 + 16, y, mx, RGB15(10, 16, 22));
}

static void draw_enemy_mana_hud(int ai_mana, int ai_max_mana, uint16_t bg_color) {
    /* Half-size mana counter (scale-1 glyphs, compact footprint) */
    fill_rect(2, 0, 38, 9, bg_color);
    int cur = ai_mana, mx = ai_max_mana;
    if (mx < 0) mx = 0;
    if (mx > MAX_MANA) mx = MAX_MANA;
    if (cur < 0) cur = 0;
    if (cur > 20) cur = 20;
    draw_two_digits(2, 1, cur, 1, RGB15(10, 26, 31));
    draw_text_5x7(14, 1, "/", 1, RGB15(12, 18, 22));
    draw_two_digits(20, 1, mx, 1, RGB15(10, 20, 26));
}

static void draw_mana_hud(int plr_mana, int plr_max_mana, uint16_t bg_color) {
    /* Half-size mana counter (scale-1 glyphs, compact footprint) */
    fill_rect(2, 150, 38, 9, bg_color);
    int cur = plr_mana, mx = plr_max_mana;
    if (mx < 0) mx = 0;
    if (mx > MAX_MANA) mx = MAX_MANA;
    if (cur < 0) cur = 0;
    if (cur > 20) cur = 20;
    draw_two_digits(2, 151, cur, 1, RGB15(10, 26, 31));
    draw_text_5x7(14, 151, "/", 1, RGB15(12, 18, 22));
    draw_two_digits(20, 151, mx, 1, RGB15(10, 20, 26));
}

static void draw_hp_hud(int plr_hp, int ai_hp, int plr_gy, int ai_gy, enum DuelPhase phase, uint16_t bg_color) {
    (void)phase; (void)ai_gy; (void)plr_gy; /* GY counter removed */
    int p_hp = (plr_hp < 0) ? 0 : ((plr_hp > MAX_HP) ? MAX_HP : plr_hp);
    int a_hp = (ai_hp < 0) ? 0 : ((ai_hp > MAX_HP) ? MAX_HP : ai_hp);

    /* TOP-LEFT: enemy mana */
    draw_enemy_mana_hud(g_ai_mana + g_ai_temp_mana, g_ai_max_mana, bg_color);

    /* TOP-RIGHT: enemy HP — one heart only */
    fill_rect(196, 1, 42, 12, bg_color);
    draw_simple_heart(198, 2);
    draw_two_digits(208, 3, a_hp, 1, RGB15(31, 18, 18));

    /* BOTTOM-LEFT: slim mana only (no GY) */
    draw_mana_hud(hud_plr_mana, hud_plr_max_mana, bg_color);

    /* BOTTOM-RIGHT: player HP — one heart only */
    fill_rect(196, 147, 42, 13, bg_color);
    draw_simple_heart(198, 149);
    draw_two_digits(208, 150, p_hp, 1, RGB15(18, 31, 22));
}

static void draw_hovered_card_name_hud(const struct Card *card, uint16_t bg_color) {
    static const struct Card *last_card = (const struct Card *)-1;
    static uint8_t last_active = 255;
    static uint16_t last_id = 0xFFFF;
    /* Name bar shortened ~10% so it no longer collides with bottom HP */
    const int bw = 140, bh = 11;
    const int bx = (SCREEN_W - bw) / 2, by = 148;
    uint8_t act = (card && card->active) ? 1 : 0;
    uint16_t cid = act ? card->card_id : 0;
    if (card == last_card && act == last_active && cid == last_id) return;
    last_card = card; last_active = act; last_id = cid;
    fill_rect(bx - 2, by, bw + 4, bh, bg_color);
    if (act) {
        uint16_t rim = card_neon_color(card->kind, RGB15(4, 30, 31));
        uint16_t name_col = RGB15(31, 31, 24);
        if (card->kind == CARD_SPELL && card->spell_effect == SPELL_HEAL) {
            rim = RGB15(6, 31, 12); name_col = RGB15(12, 31, 14);
        } else if (card->kind == CARD_SPELL &&
                   (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT)) {
            rim = RGB15(31, 6, 6); name_col = RGB15(31, 13, 13);
        }
        fill_rect(bx, by, bw, bh, RGB15(1, 2, 4));
        draw_rect_outline(bx, by, bw, bh, dim_rgb15(rim, 1));
        if (card_is_foil(card)) draw_prismatic_frame(bx, by, bw, bh, 1);
        const char *nm = card_name(card);
        int len = str_len_simple(nm);
        int tw = len * 6;
        if (tw > 120) tw = 120;
        int tx = bx + (bw - 14 - tw) / 2;
        if (tx < bx + 3) tx = bx + 3;
        draw_text_fit(tx, by + 2, nm, 120, name_col);
        if (card->flags && !(card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT)) draw_flag_icon(bx + bw - 10, by + 2, card->flags, 1);
    }
}
static void draw_board_inplace_after_ai(int focus_row, int hand_count, int hand_sel, const int lift[MAX_HAND], const struct Card hand[MAX_HAND],
                                       int plr_trap_sel, int plr_cre_sel, int opp_cre_sel, int opp_trap_sel, int armed_cre_idx,
                                       const struct Card plr_cre[ZONE_COUNT], const struct Card plr_trap[TRAP_COUNT],
                                       const struct Card opp_cre[ZONE_COUNT], const struct Card opp_trap[TRAP_COUNT],
                                       int plr_hp, int ai_hp, int plr_gy, int ai_gy, enum DuelPhase phase,
                                       uint16_t bg_color, uint16_t creature_col, uint16_t cre_occ_fill,
                                       uint16_t trap_col, uint16_t trap_occ_fill, uint16_t mid_col,
                                       uint16_t card_fill, uint16_t card_border, uint16_t glow_outer, uint16_t glow_inner) {
    (void)mid_col;
    /* Hand first, while still in/near VBlank, and never erased to black:
     * this is the start-of-turn redraw (mana just went up), and painting
     * HUD/zones first is what let scanout reach an erased hand band. */
    draw_hand_row_no_flash(hand_count, hand_sel, focus_row, lift, hand, bg_color, card_fill, card_border, glow_outer, glow_inner);
    draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, phase, bg_color);
    for (int i = 0; i < ZONE_COUNT; i++) {
        int x = C_START_X + i * (C_W + C_GAP);
        draw_creature_slot_at(x, OPP_CREATURE_Y, (focus_row == FOCUS_OPP_CREATURE && i == opp_cre_sel), 0, &opp_cre[i], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
        draw_creature_slot_at(x, PLR_CREATURE_Y, (focus_row == FOCUS_PLR_CREATURE && i == plr_cre_sel), (armed_cre_idx == i), &plr_cre[i], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
    }
    for (int t = 0; t < TRAP_COUNT; t++) {
        int tx = T_START_X + t * (T_W + T_GAP);
        draw_trap_slot_at(tx, OPP_TRAP_Y, (focus_row == FOCUS_OPP_TRAP && t == opp_trap_sel), &opp_trap[t], bg_color, trap_col, trap_occ_fill, glow_outer, glow_inner);
        draw_trap_slot_at(tx, PLR_TRAP_Y, (focus_row == FOCUS_PLR_TRAP && t == plr_trap_sel), &plr_trap[t], bg_color, trap_col, trap_occ_fill, glow_outer, glow_inner);
    }
}
static void draw_full_board_screen(int focus_row, int hand_count, int hand_sel, const int lift[MAX_HAND], const struct Card hand[MAX_HAND],
                                   int plr_trap_sel, int plr_cre_sel, int opp_cre_sel, int opp_trap_sel, int armed_cre_idx,
                                   const struct Card plr_cre[ZONE_COUNT], const struct Card plr_trap[TRAP_COUNT],
                                   const struct Card opp_cre[ZONE_COUNT], const struct Card opp_trap[TRAP_COUNT],
                                   int plr_hp, int ai_hp, int plr_gy, int ai_gy, enum DuelPhase phase,
                                   uint16_t bg_color, uint16_t creature_col, uint16_t cre_occ_fill,
                                   uint16_t trap_col, uint16_t trap_occ_fill, uint16_t mid_col,
                                   uint16_t card_fill, uint16_t card_border, uint16_t glow_outer, uint16_t glow_inner) {
    /* Duels use a clean, flat background: no board-back panels or starfield. */
    bgs_off();
    clear_vram_fast(bg_color);
    draw_board_inplace_after_ai(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                 plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, phase,
                                 bg_color, creature_col, cre_occ_fill, trap_col, trap_occ_fill, mid_col, card_fill, card_border, glow_outer, glow_inner);
    /* Keep the duel background unobstructed and starfield-free. */
}

/* Full-screen snapshot buffer for zero-afterimage card float animations */
EWRAM_BSS static uint16_t float_save_buf[(C_W + 10) * (CARD_H + 10)];

static void save_rect_pixels(int x, int y, int w, int h, uint16_t *buf) {
    for (int ry = 0; ry < h; ry++) {
        int py = y + ry;
        for (int rx = 0; rx < w; rx++) {
            int px = x + rx;
            buf[ry * w + rx] = (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) ? VRAM[py * SCREEN_W + px] : 0;
        }
    }
}
static void restore_rect_pixels(int x, int y, int w, int h, const uint16_t *buf) {
    for (int ry = 0; ry < h; ry++) {
        int py = y + ry;
        if (py < 0 || py >= SCREEN_H) continue;
        for (int rx = 0; rx < w; rx++) {
            int px = x + rx;
            if (px >= 0 && px < SCREEN_W) VRAM[py * SCREEN_W + px] = buf[ry * w + rx];
        }
    }
}
static void restore_rect_from_snapshot(int x, int y, int w, int h) {
    for (int ry = 0; ry < h; ry++) {
        int py = y + ry;
        if (py < 0 || py >= SCREEN_H) continue;
        int row = py * SCREEN_W;
        for (int rx = 0; rx < w; rx++) {
            int px = x + rx;
            if (px >= 0 && px < SCREEN_W) VRAM[row + px] = float_bg_snapshot[row + px];
        }
    }
}

/* Shield forms on summon: a small yellow oval grows out of the
 * landed card, overshoots, then settles into the undulating oval.
 * Snapshots the landed card first so each frame restores cleanly. */
static void animate_shield_summon_oval(int cx, int cy) {
    cy -= 3; /* card centre -> art-window centre, where the oval lives */
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    for (int f = 0; f < 12; f++) {
        vsync();
        /* Larger restore so no spark or rim pixels remain */
        restore_rect_from_snapshot(cx - 22, cy - 24, 44, 48);
        /* Grow to the compact final size that fits the art window */
        int rx = 2 + f;
        int ry = 3 + f;
        if (rx > 7) rx = 7;
        if (ry > 8) ry = 8;
        int rx2 = rx * rx, ry2 = ry * ry;
        int outer = rx2 * ry2;
        int irx = rx - 1; if (irx < 1) irx = 1;
        int iry = ry - 1; if (iry < 1) iry = 1;
        int inner = (irx * irx) * (iry * iry);
        for (int dy = -ry; dy <= ry; dy++) {
            int py = cy + dy;
            if (py < 0 || py >= SCREEN_H) continue;
            for (int dx = -rx; dx <= rx; dx++) {
                int px = cx + dx;
                if (px < 0 || px >= SCREEN_W) continue;
                int d2 = dx * dx * ry2 + dy * dy * rx2;
                if (d2 <= outer && d2 >= inner) {
                    int ang = (dx * 3 + dy * 2 + f * 3);
                    VRAM[py * SCREEN_W + px] = ((ang & 15) < 5)
                        ? RGB15(31, 31, 18) : RGB15(31, 27, 2);
                }
            }
        }
        /* Soft sparks only near the end, short travel so they stay inside restore */
        if (f >= 7) {
            static const int8_t sxo[8] = { 0, 5, 7, 5, 0, -5, -7, -5 };
            static const int8_t syo[8] = { -9, -6, 0, 6, 9, 6, 0, -6 };
            int p = f - 7;
            for (int k = 0; k < 8; k++) {
                int px = cx + sxo[k] + (sxo[k] * p) / 8;
                int py = cy + syo[k] + (syo[k] * p) / 8 - p;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                    VRAM[py * SCREEN_W + px] = RGB15(31, 29, 8);
            }
        }
    }
    vsync();
    restore_rect_from_snapshot(cx - 22, cy - 24, 44, 48);
    /* Settle into the persistent oval instead of erasing it: this is
     * the same oval draw_mini_full_card_frame keeps redrawing while
     * the shield is up, so it no longer shows then disappears. */
    draw_shield_oval(cx, cy);
}

/* Pixel thought bubble with animated "..." while AI draws a card */
EWRAM_BSS static uint16_t bubble_save_buf[58 * 32];
static int bubble_saved = 0;
static void draw_ai_thought_bubble(int dot_count, uint16_t bg_color) {
    int bx = (SCREEN_W - 54) / 2, by = 16, bw = 54, bh = 18;
    if (!bubble_saved) {
        save_rect_pixels(bx - 1, by - 1, 58, 32, bubble_save_buf);
        bubble_saved = 1;
    }
    uint16_t bubble_bg = RGB15(1, 5, 8), rim = RGB15(4, 30, 31), dot_col = RGB15(14, 31, 31);
    fill_rect(bx + 18, by + bh + 1, 5, 5, bubble_bg);
    draw_rect_outline(bx + 18, by + bh + 1, 5, 5, rim);
    fill_rect(bx + 14, by + bh + 7, 3, 3, bubble_bg);
    draw_rect_outline(bx + 14, by + bh + 7, 3, 3, rim);
    fill_rect(bx, by, bw, bh, bubble_bg);
    draw_rect_outline(bx, by, bw, bh, rim);
    for (int d = 0; d < 3; d++) {
        int dx = bx + 11 + d * 12, dy = by + 7 - ((d < dot_count) ? 1 : 0);
        uint16_t col = (d < dot_count) ? dot_col : RGB15(8, 9, 13);
        fill_rect(dx, dy, 4, 4, col);
    }
    (void)bg_color;
}
static void erase_ai_thought_bubble(uint16_t bg_color) {
    int bx = (SCREEN_W - 54) / 2, by = 16;
    if (bubble_saved) {
        restore_rect_pixels(bx - 1, by - 1, 58, 32, bubble_save_buf);
        bubble_saved = 0;
    }
    (void)bg_color;
}

/* Smooth float animation with snapshot-based erase so NO afterimages ever remain */
static void animate_card_float(int sx, int sy, int tx, int ty, int w, int h,
                               const struct Card *card, int is_creature_zone,
                               uint16_t bg_color, uint16_t zone_neon,
                               uint16_t glow_outer, uint16_t glow_inner,
                               int frames) {
    const int pad = 4;
    int save_w = w + pad * 2, save_h = h + pad * 2;
    int px = -999, py = -999;
    int saved_bgs = bgs_on;
    bgs_on = 0;

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];

    for (int f = 1; f <= frames; f++) {
        int inv = frames - f;
        int num = frames * frames - inv * inv;
        int den = frames * frames;
        int cx = sx + (int)idiv_s32((int32_t)(tx - sx) * num, den);
        int cy = sy + (int)idiv_s32((int32_t)(ty - sy) * num, den);
        int arc = (int)idiv_s32(4 * f * (frames - f) * 5, den);
        cy -= arc;

        int nx = cx - pad, ny = cy - pad;
        vsync();
        if (px > -900) restore_rect_from_snapshot(px, py, save_w, save_h);
        draw_mini_full_card_frame(cx, cy, w, h, 1, 0, card, 0, bg_color, zone_neon, glow_outer, glow_inner); (void)is_creature_zone;
        px = nx; py = ny;
    }
    /* Always restore final float rect from snapshot so spells/gear never leave a neon frame.
     * Callers that need the card visible redraw the real board slot immediately after. */
    if (px > -900) restore_rect_from_snapshot(px, py, save_w, save_h);
    (void)float_save_buf;
    (void)save_rect_pixels;
    (void)restore_rect_pixels;
    bgs_on = saved_bgs;
}

/* Single diagonal slash in one rolled colour: bright core of that
 * colour, main colour beside it, dark shade on the tapered edges.
 * Used for monster-vs-monster attacks only; spinning fireballs
 * (animate_fireball_volley) are reserved for direct HP attacks and
 * spell/trap damage. half_thick 1 = thin cut, 2 = full cut.
 * dim fades the whole segment for the after-cut.
 * The cut is filled as one solid horizontal span on every row of
 * the centre line, tapering to a point at both ends. The old
 * version drew separate 1px diagonal lines offset by (-1,+1)
 * steps, which left a background pixel between every pair of
 * lines: black dots all through the coloured slash. */
static void draw_color_slash(int x0, int y0, int x1, int y1,
                             int pal_idx, int half_thick, int dim) {
    /* bright, main, dark for each slash colour */
    static const uint16_t slash_pal[8][3] = {
        { RGB15(24,31,31), RGB15(4,26,31),  RGB15(2,12,24)  }, /* cyan   */
        { RGB15(31,24,31), RGB15(31,8,26),  RGB15(20,3,18)  }, /* magenta*/
        { RGB15(31,31,24), RGB15(31,24,4),  RGB15(24,14,1)  }, /* gold   */
        { RGB15(24,31,24), RGB15(8,31,14),  RGB15(3,20,6)   }, /* green  */
        { RGB15(28,24,31), RGB15(20,10,31), RGB15(12,4,24)  }, /* purple */
        { RGB15(31,26,22), RGB15(31,12,8),  RGB15(22,4,3)   }, /* red    */
        { RGB15(24,28,31), RGB15(8,16,31),  RGB15(3,6,24)   }, /* blue   */
        { RGB15(31,28,24), RGB15(31,18,6),  RGB15(24,8,2)   }  /* orange */
    };
    const uint16_t *pal = slash_pal[pal_idx & 7];
    uint16_t col[3];
    for (int i = 0; i < 3; i++) col[i] = dim ? dim_rgb15(pal[i], 1) : pal[i];
    int dx = x1 - x0, dy = y1 - y0;
    int adx = (dx < 0) ? -dx : dx;
    int ady = (dy < 0) ? -dy : dy;
    int sx = (dx < 0) ? -1 : 1;
    int sy = (dy < 0) ? -1 : 1;
    int steps = (adx > ady) ? adx : ady;
    int max_half_w = half_thick * 2;
    int err = adx - ady;
    int x = x0, y = y0;
    for (int i = 0; i <= steps; i++) {
        int end_dist = (i < steps - i) ? i : steps - i;
        int half_w = (end_dist < max_half_w) ? end_dist : max_half_w;
        if (y >= 0 && y < SCREEN_H) {
            for (int h = -half_w; h <= half_w; h++) {
                int px = x + h;
                if (px < 0 || px >= SCREEN_W) continue;
                int ah = (h < 0) ? -h : h;
                VRAM[y * SCREEN_W + px] =
                    col[(ah == 0) ? 0 : ((ah <= 2) ? 1 : 2)];
            }
        }
        if (x == x1 && y == y1) break;
        int e2 = err * 2;
        if (e2 > -ady) { err -= ady; x += sx; }
        if (e2 < adx)  { err += adx; y += sy; }
    }
}

/* Card fireballs roll a random colour family per launch: core, inner,
 * mid, outer, then three trail shades. The explosion reuses the first
 * four so the burst matches the projectile that delivered it. The mana
 * coin orb has its own blue palette and is deliberately not part of
 * this. Consecutive launches never repeat the previous colour. */
static const uint16_t fireball_pal[8][7] = {
    { RGB15(31,31,16), RGB15(31,28,4),  RGB15(31,14,2),  RGB15(28,4,2),   RGB15(31,24,4),  RGB15(31,12,2),  RGB15(22,3,1)  }, /* classic orange */
    { RGB15(24,31,31), RGB15(8,24,31),  RGB15(4,12,31),  RGB15(2,4,24),   RGB15(12,26,31), RGB15(4,14,28),  RGB15(2,6,20)  }, /* blue */
    { RGB15(24,31,20), RGB15(14,31,6),  RGB15(4,26,4),   RGB15(2,18,2),   RGB15(20,31,10), RGB15(8,24,4),   RGB15(3,16,2)  }, /* green */
    { RGB15(31,24,31), RGB15(24,10,31), RGB15(16,4,28),  RGB15(10,2,20),  RGB15(28,16,31), RGB15(18,6,26),  RGB15(10,3,18) }, /* purple */
    { RGB15(31,28,28), RGB15(31,16,24), RGB15(31,6,18),  RGB15(24,2,12),  RGB15(31,20,24), RGB15(28,8,18),  RGB15(18,3,10) }, /* pink */
    { RGB15(28,31,28), RGB15(10,31,26), RGB15(2,24,20),  RGB15(1,16,14),  RGB15(16,31,26), RGB15(4,24,20),  RGB15(2,16,12) }, /* teal */
    { RGB15(31,31,24), RGB15(31,28,10), RGB15(28,20,2),  RGB15(20,12,1),  RGB15(31,26,8),  RGB15(26,18,3),  RGB15(18,10,1) }, /* gold */
    { RGB15(31,24,20), RGB15(31,10,14), RGB15(26,3,8),   RGB15(18,1,5),   RGB15(31,16,16), RGB15(24,6,10),  RGB15(16,2,6)  }  /* crimson */
};
static uint32_t fireball_rng_state = 0x9E3779B9u;
static int fireball_last_pal = -1;
static const uint16_t *fireball_pick_palette(void) {
    fireball_rng_state ^= (uint32_t)REG_VCOUNT * 2654435761u;
    int idx = (int)(lcg_next(&fireball_rng_state) >> 29);
    if (idx == fireball_last_pal) idx = (idx + 1) & 7;
    fireball_last_pal = idx;
    return fireball_pal[idx];
}


/* EPIC VOLLEY: exactly `power` spinning fireballs, one per point of
 * ATK / spell power (35 ATK = 35 fireballs). Every ball rolls its own
 * random colour, fans out sideways, then tracks back onto the target.
 * Launch spacing starts wide and smooth and tightens as the count
 * grows, so 70 balls stream much faster per ball than 35.
 * Returns the last ball's palette so the caller's big explosion can
 * match the final hit. power <= 0 fires nothing and returns NULL. */
#define FB_VOLLEY_SLOTS 24
/* Restore a rect that is already clamped to the screen, row by row with
 * pointer arithmetic. The old per-pixel bounds-checked version, plus a
 * software division per ball per trail point, overran VBlank: balls were
 * drawn after scanout had already passed their rows and erased at the
 * next VBlank, so whole volleys could be invisible. */
static void restore_rect_fast(int x, int y, int w, int h) {
    for (int ry = 0; ry < h; ry++) {
        int row = (y + ry) * SCREEN_W + x;
        volatile uint16_t *dst = VRAM + row;
        const uint16_t *src = float_bg_snapshot + row;
        int n = w;
        if ((x & 1) && n > 0) { *dst++ = *src++; n--; }
        /* Pair writes: VRAM stores are the slow part, so one 32-bit
         * store per two pixels keeps restores inside VBlank. The
         * pair is composed from two 16-bit snapshot loads, so no
         * alignment is assumed for the snapshot. */
        volatile uint32_t *dst32 = (volatile uint32_t *)dst;
        while (n >= 2) {
            *dst32++ = ((uint32_t)src[1] << 16) | (uint32_t)src[0];
            src += 2;
            n -= 2;
        }
        if (n > 0) *(volatile uint16_t *)dst32 = *src;
    }
}
/* Spinning fireballs that spread out, then seek the target. Positions
 * come from a precomputed ease/curve table, so a frame costs no
 * divisions. If drawing overruns VBlank into scanout, the frame is held
 * for one extra VBlank before being erased, guaranteeing one full
 * scanout. Returns the palette of the last ball for the impact burst,
 * or NULL if power <= 0. */
static const uint16_t *animate_fireball_volley_multi(const int *from_xs, const int *from_ys,
                                                     const int *src_powers, int n_src,
                                                     int to_x, int to_y, int power) {
    if (power <= 0 || n_src <= 0) return NULL;
    if (n_src > ZONE_COUNT) n_src = ZONE_COUNT;
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    int saved_bgs = bgs_on;
    bgs_on = 0;

    int dist = abs_i(to_x - from_xs[0]) + abs_i(to_y - from_ys[0]);
    int flight = 17 + dist / 90;
    if (flight > 22) flight = 22;
    if (power >= 46 && flight > 18) flight = 18;
    else if (power >= 29 && flight > 20) flight = 20;

    /* Frames between launches, as a fraction so spacing can tighten
     * smoothly past one ball every two frames. */
    int gap_num, gap_den;
    if (power <= 2)       { gap_num = 6; gap_den = 1; }
    else if (power <= 3)  { gap_num = 5; gap_den = 1; }
    else if (power <= 5)  { gap_num = 4; gap_den = 1; }
    else if (power <= 8)  { gap_num = 7; gap_den = 2; }
    else if (power <= 12) { gap_num = 3; gap_den = 1; }
    else if (power <= 18) { gap_num = 5; gap_den = 2; }
    else if (power <= 28) { gap_num = 2; gap_den = 1; }
    else if (power <= 45) { gap_num = 3; gap_den = 2; }
    else                  { gap_num = 1; gap_den = 1; }
    int launch_span = (power > 1) ? ((power - 1) * gap_num) / gap_den : 0;
    int total = launch_span + flight + 3;
    int rad = (power >= 46) ? 2 : ((power >= 9) ? 3 : 4);

    /* ease: gentle launch, accelerating homing finish. curve: 0 at both
     * ends, peak mid-flight; drives the sideways fan-out and the bow. */
    int ease_lut[24], curve_lut[24];
    for (int a = 0; a <= flight; a++) {
        int tt = (a * 256) / flight;
        ease_lut[a] = (tt / 2) + ((tt * tt) >> 9);
        curve_lut[a] = (4 * a * (flight - a) * 256) / (flight * flight);
    }
    static const int8_t spin_x[8] = { 0, 3, 4, 3, 0, -3, -4, -3 };
    static const int8_t spin_y[8] = { -4, -3, 0, 3, 4, 3, 0, -3 };

    struct FbShot {
        const uint16_t *pal;
        int sx, sy, tx, ty, dx_n, dy_n;
        int arc, spread, launch, spin, phase;
        int bx, by, bw, bh, drawn;
    };
    struct FbShot shots[FB_VOLLEY_SLOTS];
    for (int s = 0; s < FB_VOLLEY_SLOTS; s++) { shots[s].drawn = 0; shots[s].launch = -999; }

    static uint32_t fb_seed_state = 0xF17EB411u;
    uint32_t seed = lcg_next(&fb_seed_state) ^ ((uint32_t)REG_VCOUNT * 2654435761u)
                  ^ (uint32_t)(from_xs[0] * 131 + from_ys[0] * 17 + to_x * 7 + to_y + power * 101);
    /* Which monster launches ball k: interleaved in proportion to each
     * attacker's ATK, so every monster fires exactly its ATK in balls
     * and a 35 + 35 attack-all loads one 70-ball volley. */
    int src_of[256];
    {
        int assigned[ZONE_COUNT];
        for (int s = 0; s < ZONE_COUNT; s++) assigned[s] = 0;
        int mapped = (power < 256) ? power : 256;
        for (int k = 0; k < mapped; k++) {
            int best = 0, best_score = -1000000;
            for (int s = 0; s < n_src; s++) {
                if (assigned[s] >= src_powers[s]) continue;
                int score = (k + 1) * src_powers[s] - assigned[s] * power;
                if (score > best_score) { best_score = score; best = s; }
            }
            src_of[k] = best;
            assigned[best]++;
        }
    }
    const uint16_t *last_pal = fireball_pal[0];
    int next_slot = 0;

    for (int f = 0; f < total; f++) {
        vsync();
        for (int s = 0; s < FB_VOLLEY_SLOTS; s++) {
            if (!shots[s].drawn) continue;
            restore_rect_fast(shots[s].bx, shots[s].by, shots[s].bw, shots[s].bh);
            shots[s].drawn = 0;
        }
        /* Launch every ball due this frame. */
        for (int k = 0; k < power; k++) {
            int launch_frame = (k * gap_num) / gap_den;
            if (launch_frame != f) continue;
            struct FbShot *sh = &shots[next_slot];
            next_slot++;
            if (next_slot >= FB_VOLLEY_SLOTS) next_slot = 0;
            if (sh->drawn) { restore_rect_fast(sh->bx, sh->by, sh->bw, sh->bh); sh->drawn = 0; }
            uint32_t r = lcg_next(&seed) ^ (uint32_t)(k * 0x9E3779B9u);
            sh->pal = fireball_pick_palette();
            last_pal = sh->pal;
            int src = (k < 256) ? src_of[k] : (k % n_src);
            sh->sx = from_xs[src] + (int)(r % 9u) - 4;
            sh->sy = from_ys[src] + (int)((r >> 4) % 9u) - 4;
            sh->tx = to_x + (int)((r >> 8) % 7u) - 3;
            sh->ty = to_y + (int)((r >> 12) % 7u) - 3;
            int ddx = sh->tx - sh->sx, ddy = sh->ty - sh->sy;
            int dlen = abs_i(ddx) + abs_i(ddy);
            if (dlen < 1) dlen = 1;
            sh->dx_n = (int)idiv_s32((int32_t)ddx * 256, dlen);
            sh->dy_n = (int)idiv_s32((int32_t)ddy * 256, dlen);
            /* Fan out: alternate sides so the volley spreads wide, then
             * the curve term pulls every ball back onto the target. */
            int mag = 12 + (int)((r >> 20) % 17u);
            if (power >= 19) mag += 4;
            if (mag > 30) mag = 30;
            if (power <= 1) mag = 10;
            sh->spread = ((k & 1) || (power <= 1 && (r & 1u))) ? -mag : mag;
            sh->arc = 2 + (int)((r >> 24) % 5u);
            sh->spin = ((r >> 28) & 1u) ? 1 : -1;
            sh->phase = (int)((r >> 5) & 7u);
            sh->launch = f;
            sh->drawn = 0;
        }
        for (int s = 0; s < FB_VOLLEY_SLOTS; s++) {
            struct FbShot *sh = &shots[s];
            int age = f - sh->launch;
            if (age < 0 || age > flight) continue;
            const uint16_t *pal = sh->pal;
            int perp_x = -sh->dy_n, perp_y = sh->dx_n;
            /* Head plus trail samples along the same seeking curve. */
            int px_arr[5], py_arr[5], p_ok[5];
            int smx_arr[5], smy_arr[5]; /* spiral smoke puff per trail step */
            for (int t = 0; t < 5; t++) {
                int a = age - t;
                if (a < 0) { p_ok[t] = 0; px_arr[t] = 0; py_arr[t] = 0; smx_arr[t] = 0; smy_arr[t] = 0; continue; }
                p_ok[t] = 1;
                int ease = ease_lut[a];
                int curve = curve_lut[a];
                int lateral = (sh->spread * curve) >> 8;
                px_arr[t] = sh->sx + (((sh->tx - sh->sx) * ease) >> 8)
                          + ((perp_x * lateral) >> 8);
                py_arr[t] = sh->sy + (((sh->ty - sh->sy) * ease) >> 8)
                          + ((perp_y * lateral) >> 8)
                          - ((sh->arc * curve) >> 8);
                /* Spiral smoke: each trail step's puff orbits the path,
                 * the orbit widening the further back it sits, so the
                 * greyish smoke corkscrews behind the ball. */
                {
                    int ai = (sh->phase + sh->spin * (age - t * 2)) & 7;
                    int sr = t + 2;
                    smx_arr[t] = px_arr[t] + (spin_x[ai] * sr) / 4;
                    smy_arr[t] = py_arr[t] + (spin_y[ai] * sr) / 4;
                }
            }
            int cx = px_arr[0], cy = py_arr[0];
            int bx0 = cx - rad - 5, bx1 = cx + rad + 5;
            int by0 = cy - rad - 5, by1 = cy + rad + 5;
            for (int t = 1; t < 5; t++) {
                if (!p_ok[t]) continue;
                if (px_arr[t] - 3 < bx0) bx0 = px_arr[t] - 3;
                if (px_arr[t] + 3 > bx1) bx1 = px_arr[t] + 3;
                if (py_arr[t] - 3 < by0) by0 = py_arr[t] - 3;
                if (py_arr[t] + 3 > by1) by1 = py_arr[t] + 3;
                if (smx_arr[t] - 2 < bx0) bx0 = smx_arr[t] - 2;
                if (smx_arr[t] + 2 > bx1) bx1 = smx_arr[t] + 2;
                if (smy_arr[t] - 2 < by0) by0 = smy_arr[t] - 2;
                if (smy_arr[t] + 2 > by1) by1 = smy_arr[t] + 2;
            }
            if (bx0 < 0) bx0 = 0;
            if (by0 < 0) by0 = 0;
            if (bx1 >= SCREEN_W) bx1 = SCREEN_W - 1;
            if (by1 >= SCREEN_H) by1 = SCREEN_H - 1;
            sh->bx = bx0; sh->by = by0;
            sh->bw = bx1 - bx0 + 1; sh->bh = by1 - by0 + 1;
            sh->drawn = 1;

            if (age == flight) {
                /* Impact ring in the ball's own colour. */
                int rr = rad + 3;
                for (int k = 0; k < 8; k++) {
                    int px = cx + (spin_x[k] * rr) / 4;
                    int py = cy + (spin_y[k] * rr) / 4;
                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                        VRAM[py * SCREEN_W + px] = (k & 1) ? pal[1] : pal[2];
                }
                if (cx >= 0 && cx < SCREEN_W && cy >= 0 && cy < SCREEN_H)
                    VRAM[cy * SCREEN_W + cx] = pal[0];
                continue;
            }
            /* Spiral greyish smoke puffs, darkest and widest at the
             * back of the trail, drawn under the embers. */
            {
                static const uint16_t smoke_cols[5] = {
                    0, RGB15(19, 19, 20), RGB15(15, 15, 16), RGB15(11, 11, 12), RGB15(8, 8, 9)
                };
                for (int t = 4; t >= 1; t--) {
                    if (!p_ok[t]) continue;
                    int sz = (t >= 3) ? 2 : 1;
                    fill_rect(smx_arr[t], smy_arr[t], sz, sz, smoke_cols[t]);
                    if (t == 4) fill_rect(smx_arr[t] - 1, smy_arr[t] + 1, 1, 1, smoke_cols[t]);
                }
            }
            /* Ember trail in the ball's colour family. */
            for (int t = 4; t >= 1; t--) {
                if (!p_ok[t]) continue;
                int tx = px_arr[t], ty = py_arr[t];
                uint16_t tc = (t <= 2) ? pal[4] : pal[5];
                if (tx >= 0 && tx < SCREEN_W && ty >= 0 && ty < SCREEN_H)
                    VRAM[ty * SCREEN_W + tx] = tc;
                if (t == 1 && tx + 1 < SCREEN_W && tx >= 0 && ty >= 0 && ty < SCREEN_H)
                    VRAM[ty * SCREEN_W + tx + 1] = pal[3];
            }
            /* Spinning flame tongues whipping around the ball. */
            {
                static const int8_t tongue_off[3] = { 0, 3, 5 };
                int base_a = sh->phase + sh->spin * age;
                for (int k = 0; k < 3; k++) {
                    int ai = (base_a + tongue_off[k]) & 7;
                    int dist_o = rad + 2;
                    int px = cx + (spin_x[ai] * dist_o) / 4;
                    int py = cy + (spin_y[ai] * dist_o) / 4;
                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                        VRAM[py * SCREEN_W + px] = pal[2];
                    int qx = cx + (spin_x[ai] * (dist_o - 1)) / 4;
                    int qy = cy + (spin_y[ai] * (dist_o - 1)) / 4;
                    if (qx >= 0 && qx < SCREEN_W && qy >= 0 && qy < SCREEN_H)
                        VRAM[qy * SCREEN_W + qx] = pal[3];
                }
            }
            /* The ball itself: round, hot core, swirling highlight. */
            for (int dy = -rad; dy <= rad; dy++) {
                int py = cy + dy;
                if (py < 0 || py >= SCREEN_H) continue;
                for (int dx = -rad; dx <= rad; dx++) {
                    int d2 = dx * dx + dy * dy;
                    if (d2 > rad * rad + rad / 2) continue;
                    int px = cx + dx;
                    if (px < 0 || px >= SCREEN_W) continue;
                    uint16_t col = (d2 <= 2) ? pal[0]
                                 : ((d2 <= rad) ? pal[1]
                                 : ((d2 <= rad * rad - rad) ? pal[2] : pal[3]));
                    VRAM[py * SCREEN_W + px] = col;
                }
            }
            {
                int ai = (sh->phase + sh->spin * age) & 7;
                int hx = cx + spin_x[ai] / 4;
                int hy = cy + spin_y[ai] / 4;
                if (hx >= 0 && hx < SCREEN_W && hy >= 0 && hy < SCREEN_H)
                    VRAM[hy * SCREEN_W + hx] = pal[0];
            }
            /* Little bitty fireballs orbiting every single ball, in
             * the ball's own colours and spinning the same way as
             * its flame tongues (which now read as each mini's tail),
             * so the spin is visible at a glance. Orbit radius
             * rad+3 plus the mini's own 1px rim stays inside the
             * cx/cy +- (rad+5) dirty box above, so each frame's
             * restore erases them cleanly with no leftover dots. */
            {
                static const int8_t mini_off[3] = { 0, 3, 5 };
                static const int8_t mini_dx[5] = { 0, 1, -1, 0, 0 };
                static const int8_t mini_dy[5] = { 0, 0, 0, 1, -1 };
                int mini_base = sh->phase + sh->spin * age;
                for (int k = 0; k < 3; k++) {
                    int ai = (mini_base + mini_off[k]) & 7;
                    int mx = cx + (spin_x[ai] * (rad + 3)) / 4;
                    int my = cy + (spin_y[ai] * (rad + 3)) / 4;
                    for (int p = 0; p < 5; p++) {
                        int px = mx + mini_dx[p];
                        int py = my + mini_dy[p];
                        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                            VRAM[py * SCREEN_W + px] = (p == 0) ? pal[0] : pal[1];
                    }
                    /* Flame tip on the mini's outer side. */
                    int tip_x = mx + ((spin_x[ai] > 0) ? 1 : ((spin_x[ai] < 0) ? -1 : 0));
                    int tip_y = my + ((spin_y[ai] > 0) ? 1 : ((spin_y[ai] < 0) ? -1 : 0));
                    if (tip_x >= 0 && tip_x < SCREEN_W && tip_y >= 0 && tip_y < SCREEN_H)
                        VRAM[tip_y * SCREEN_W + tip_x] = pal[2];
                }
            }
        }
        if (REG_VCOUNT < 160) vsync();
    }
    vsync();
    for (int s = 0; s < FB_VOLLEY_SLOTS; s++)
        if (shots[s].drawn) restore_rect_fast(shots[s].bx, shots[s].by, shots[s].bw, shots[s].bh);
    bgs_on = saved_bgs;
    return last_pal;
}

static const uint16_t *animate_fireball_volley(int from_x, int from_y, int to_x, int to_y, int power) {
    int xs[1], ys[1], ps[1];
    xs[0] = from_x; ys[0] = from_y; ps[0] = power;
    return animate_fireball_volley_multi(xs, ys, ps, 1, to_x, to_y, power);
}

static void animate_direct_hp_attack_multi(const int *from_xs, const int *from_ys,
                                           const int *src_powers, int n_src,
                                           int is_ai_hp_target,
                                           int old_hp, int new_hp, int power, uint16_t bg_color) {
    /* Match HUD heart positions exactly — never draw a second heart style */
    int hx = 208, hy = is_ai_hp_target ? 3 : 150;
    /* Direct attack: spinning fireballs, reserved for hitting HP.
     * Volley size = ATK / spell power exactly, even on overkill
     * (power is passed in, not derived from old_hp - new_hp). */
    const uint16_t *fpal = animate_fireball_volley_multi(from_xs, from_ys, src_powers, n_src,
                                                         hx + 4, hy + 3, power);
    int saved_bgs = bgs_on;
    bgs_on = 0;

    /* Refined fireball explosion directly on the lifepoint counter */
    if (fpal) {
        const uint16_t *exp_cols = fpal; /* burst matches the fireball */
        int ix = hx + 4, iy = hy + 3; /* centered on HP counter */
        for (int s = 0; s < 7; s++) {
            vsync();
            restore_rect_from_snapshot(hx - 22, hy - 14, 52, 34);
            /* Another 20% smaller than the previous tightening: peak
             * radius 10 -> 8, so the burst stays on the counter. */
            int max_r = ((2 + s * 2) * 4 + 2) / 5;
            if (max_r > 10) max_r = 10;
            max_r = (max_r * 4 + 2) / 5;
            /* layered circular blast */
            for (int dy = -max_r; dy <= max_r; dy++) for (int dx = -max_r; dx <= max_r; dx++) {
                int d2 = dx * dx + dy * dy;
                if (d2 <= max_r * max_r && d2 >= (s > 5 ? (s - 5) * (s - 5) : 0)) {
                    int sx = ix + dx, sy = iy + dy;
                    if (sx >= 0 && sx < SCREEN_W && sy >= 0 && sy < SCREEN_H) {
                        int cidx = (d2 * 4) / (max_r * max_r + 1);
                        if (cidx > 3) cidx = 3;
                        VRAM[sy * SCREEN_W + sx] = exp_cols[cidx];
                    }
                }
            }
            /* radiating embers */
            for (int p = 0; p < 8; p++) {
                int dist = ((((2 + s) * 4 + 2) / 5) * 4 + 2) / 5; /* embers 20% closer too */
                int ox = ((p == 0 || p == 1 || p == 7) ? dist : ((p == 3 || p == 4 || p == 5) ? -dist : 0));
                int oy = ((p == 1 || p == 2 || p == 3) ? dist : ((p == 5 || p == 6 || p == 7) ? -dist : 0));
                int sx = ix + ox, sy = iy + oy;
                if (sx >= 0 && sx < SCREEN_W && sy >= 0 && sy < SCREEN_H)
                    VRAM[sy * SCREEN_W + sx] = exp_cols[(p + s) & 3];
            }
        }
        restore_rect_from_snapshot(hx - 22, hy - 14, 52, 34);
    }

    /* Smooth rolling counter animation down to new_hp */
    int step = (old_hp > new_hp) ? -1 : 1;
    if (old_hp == new_hp) step = 0;
    int rolls = (old_hp > new_hp) ? (old_hp - new_hp) : (new_hp - old_hp);
    if (rolls > 30) rolls = 30;
    int delay = (rolls > 10) ? 1 : 2;
    for (int r = 1; r <= rolls; r++) {
        int show = old_hp + step * r;
        if ((step < 0 && show < new_hp) || (step > 0 && show > new_hp)) show = new_hp;
        vsync();
        fill_rect(196, is_ai_hp_target ? 1 : 147, 42, is_ai_hp_target ? 12 : 13, bg_color);
        draw_simple_heart(198, is_ai_hp_target ? 2 : 149);
        draw_two_digits(208, is_ai_hp_target ? 3 : 150, show, 1, RGB15(31, 26, 6));
        for (int d = 0; d < delay; d++) wait_vblank_only();
        if (show == new_hp) break;
    }
    /* final settle */
    vsync();
    fill_rect(196, is_ai_hp_target ? 1 : 147, 42, is_ai_hp_target ? 12 : 13, bg_color);
    draw_simple_heart(198, is_ai_hp_target ? 2 : 149);
    draw_two_digits(208, is_ai_hp_target ? 3 : 150, new_hp, 1, RGB15(31, 20, 22));
    bgs_on = saved_bgs;
}

static void animate_direct_hp_attack(int from_x, int from_y, int is_ai_hp_target,
                                     int old_hp, int new_hp, int power, uint16_t bg_color) {
    int xs[1], ys[1], ps[1];
    xs[0] = from_x; ys[0] = from_y; ps[0] = power;
    animate_direct_hp_attack_multi(xs, ys, ps, 1, is_ai_hp_target, old_hp, new_hp, power, bg_color);
}

static void animate_mana_coin_boost(int from_x, int from_y, int old_mana, int new_mana, int max_mana, uint16_t bg_color) {
    /* The coin spins in place and fades away, then sends a mana
     * missile from that spot to the player's mana pool. */
    int hx = 18, hy = 152;
    int frames = 34;
    int saved_bgs = bgs_on;
    bgs_on = 0;
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];

    int px = -999, py = -999;
    int prev_tx[3] = { -1, -1, -1 }, prev_ty[3] = { -1, -1, -1 };
    const int pad = 10, pw = 16, ph = 16;
    static const uint16_t orb_blue[8] = {
        RGB15(24,31,31), RGB15(10,26,31), RGB15(4,20,31), RGB15(2,14,31),
        RGB15(6,24,31), RGB15(14,28,31), RGB15(4,30,31), RGB15(18,31,31)
    };
    /* Phase 1: the coin itself, spinning in place on its vertical
     * axis (width follows the cosine, back face is the purple
     * shimmer side) and fading out over the last frames. */
    {
        static const int8_t coin_cos[16] = {
            16, 15, 11, 6, 0, -6, -11, -15, -16, -15, -11, -6, 0, 6, 11, 15
        };
        for (int f = 0; f < 22; f++) {
            vsync();
            restore_rect_from_snapshot(from_x - 14, from_y - 14, 28, 28);
            int fade = (f < 13) ? 100 : 100 - ((f - 12) * 85) / 9;
            if (fade < 15) fade = 15;
            int rad = 11 - ((f >= 13) ? (f - 12) / 3 : 0);
            int cw = coin_cos[f & 15];
            int half_w = ((cw < 0 ? -cw : cw) * rad) / 16;
            if (half_w < 1) half_w = 1;
            uint16_t rim = scale_rgb15_pct(RGB15(16, 5, 24), (uint32_t)fade);
            uint16_t face = scale_rgb15_pct((cw < 0) ? RGB15(16, 14, 24) : RGB15(3, 18, 22), (uint32_t)fade);
            uint16_t face_hi = scale_rgb15_pct(RGB15(14, 27, 29), (uint32_t)fade);
            uint16_t emblem = scale_rgb15_pct(RGB15(18, 31, 31), (uint32_t)fade);
            for (int dy = -rad; dy <= rad; dy++) {
                for (int dx = -half_w; dx <= half_w; dx++) {
                    if (dx * dx * rad * rad + dy * dy * half_w * half_w > rad * rad * half_w * half_w) continue;
                    int px = from_x + dx, py = from_y + dy;
                    if (px < 0 || px >= SCREEN_W || py < 0 || py >= SCREEN_H) continue;
                    uint16_t col = face;
                    if (dx == -half_w || dx == half_w || dy == -rad || dy == rad) col = rim;
                    else if (dx + dy < -rad / 2) col = face_hi;
                    if (half_w > 4 && ((dx == 0 && dy >= -3 && dy <= 3) || (dy == 0 && dx >= -2 && dx <= 2)))
                        col = emblem;
                    VRAM[py * SCREEN_W + px] = col;
                }
            }
        }
        vsync();
        restore_rect_from_snapshot(from_x - 14, from_y - 14, 28, 28);
    }
    /* Phase 2: mana missile from the faded coin to the mana pool. */
    for (int f = 1; f <= frames; f++) {
        int inv = frames - f;
        int num = frames * frames - inv * inv;
        int den = frames * frames;
        int cx = from_x + (int)idiv_s32((int32_t)(hx - from_x) * num, den);
        int cy = from_y + (int)idiv_s32((int32_t)(hy - from_y) * num, den);
        int arc = (int)idiv_s32(6 * f * (frames - f) * 4, den);
        cy -= arc;
        vsync();
        if (px > -900) restore_rect_from_snapshot(px - pad, py - pad, pw + pad * 2, ph + pad * 2);
        for (int t = 0; t < 3; t++) {
            if (prev_tx[t] >= 0 && prev_ty[t] >= 0) {
                restore_rect_from_snapshot(prev_tx[t] - 1, prev_ty[t] - 1, 3, 3);
                prev_tx[t] = -1; prev_ty[t] = -1;
            }
        }
        int rad = 3 + (f & 1);
        for (int dy = -rad; dy <= rad; dy++) for (int dx = -rad; dx <= rad; dx++) {
            int d2 = dx * dx + dy * dy;
            if (d2 <= rad * rad + 1) {
                int qx = cx + dx, qy = cy + dy;
                if (qx >= 0 && qx < SCREEN_W && qy >= 0 && qy < SCREEN_H)
                    VRAM[qy * SCREEN_W + qx] = orb_blue[(f + dx + dy + 4) & 7];
            }
        }
        if (cx >= 0 && cx < SCREEN_W && cy >= 0 && cy < SCREEN_H)
            VRAM[cy * SCREEN_W + cx] = RGB15(28, 31, 31);
        for (int t = 1; t <= 3; t++) {
            int tx = cx - (cx - from_x) * t / 14;
            int ty = cy - (cy - from_y) * t / 14;
            if (tx >= 0 && tx < SCREEN_W && ty >= 0 && ty < SCREEN_H) {
                VRAM[ty * SCREEN_W + tx] = orb_blue[(f + t) & 7];
                prev_tx[t - 1] = tx;
                prev_ty[t - 1] = ty;
            }
        }
        px = cx; py = cy;
    }
    vsync();
    if (px > -900) restore_rect_from_snapshot(px - pad, py - pad, pw + pad * 2, ph + pad * 2);
    for (int t = 0; t < 3; t++) {
        if (prev_tx[t] >= 0 && prev_ty[t] >= 0) {
            restore_rect_from_snapshot(prev_tx[t] - 1, prev_ty[t] - 1, 3, 3);
        }
    }

    /* Blue puff / explode ON the mana pool */
    {
        int ix = hx, iy = hy;
        for (int s = 0; s < 16; s++) {
            vsync();
            restore_rect_from_snapshot(hx - 20, hy - 14, 56, 28);
            int rad = 2 + s;
            for (int a = 0; a < 20; a++) {
                int q = a % 4;
                int ox = (q == 0 || q == 3) ? rad : -rad;
                int oy = (q == 0 || q == 1) ? (rad * 2) / 3 : -(rad * 2) / 3;
                int jitter = (a * 3 + s) % 5 - 2;
                int sx = ix + ox + jitter;
                int sy = iy + oy + ((a & 1) ? 1 : -1);
                if (sx >= 0 && sx < SCREEN_W && sy >= 0 && sy < SCREEN_H)
                    VRAM[sy * SCREEN_W + sx] = orb_blue[(a + s) & 7];
            }
            if (s < 8) {
                int cr = 3 + (s / 2);
                for (int dy = -cr; dy <= cr; dy++) for (int dx = -cr; dx <= cr; dx++) {
                    if (dx * dx + dy * dy <= cr * cr) {
                        int sx = ix + dx, sy = iy + dy;
                        if (sx >= 0 && sx < SCREEN_W && sy >= 0 && sy < SCREEN_H)
                            VRAM[sy * SCREEN_W + sx] = orb_blue[(s + dx + dy + 4) & 7];
                    }
                }
            }
            for (int p = 0; p < 12; p++) {
                int dist = 3 + s + (p & 3);
                int q = p % 4;
                int sx = ix + ((q == 0 || q == 3) ? dist : -dist);
                int sy = iy + ((q == 0 || q == 1) ? dist / 2 : -dist / 2);
                if (sx >= 0 && sx < SCREEN_W && sy >= 0 && sy < SCREEN_H)
                    VRAM[sy * SCREEN_W + sx] = orb_blue[(p + s + 2) & 7];
            }
        }
        restore_rect_from_snapshot(hx - 20, hy - 14, 56, 28);
    }

    (void)old_mana;
    vsync();
    draw_mana_hud(new_mana, max_mana, bg_color);
    bgs_on = saved_bgs;
}

static void restore_center_board(const struct Card opp_cre[ZONE_COUNT], const struct Card opp_trap[TRAP_COUNT],
                                 const struct Card plr_cre[ZONE_COUNT], const struct Card plr_trap[TRAP_COUNT],
                                 uint16_t bg_color, uint16_t creature_col, uint16_t trap_col, uint16_t glow_outer, uint16_t glow_inner) {
    for (int z = 0; z < ZONE_COUNT; z++) {
        int zx = C_START_X + z * (C_W + C_GAP);
        draw_creature_slot_at(zx, OPP_CREATURE_Y, 0, 0, &opp_cre[z], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
        draw_creature_slot_at(zx, PLR_CREATURE_Y, 0, 0, &plr_cre[z], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
    }
    for (int t = 0; t < TRAP_COUNT; t++) {
        int tx = T_START_X + t * (T_W + T_GAP);
        draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[t], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
        draw_trap_slot_at(tx, PLR_TRAP_Y, 0, &plr_trap[t], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
    }
}
/* ---- Field wipe confirmation prompt: NO / YES ---- */
#define WIPE_PROMPT_W 112
#define WIPE_PROMPT_H 52
#define WIPE_PROMPT_X ((SCREEN_W - WIPE_PROMPT_W) / 2)
#define WIPE_PROMPT_Y ((SCREEN_H - WIPE_PROMPT_H) / 2)

static void draw_fieldwipe_prompt(int sel) {
    static const char *opts[2] = { "NO", "YES" };
    uint16_t box_bg = RGB15(1,2,4), rim = RGB15(17,4,25);
    int bx = WIPE_PROMPT_X, by = WIPE_PROMPT_Y, bw = WIPE_PROMPT_W, bh = WIPE_PROMPT_H;
    fill_rect(bx, by, bw, bh, box_bg);
    draw_rect_outline(bx, by, bw, bh, rim);
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(9,2,14));
    draw_text_5x7(bx + (bw - 11 * 6) / 2, by + 6, "FIELD WIPE?", 1, RGB15(31,26,6));
    for (int i = 0; i < 2; i++) {
        int ow = 38, oh = 13;
        int ox = bx + (i == 0 ? 12 : bw - 12 - ow);
        int oy = by + 20;
        int is_sel = (i == sel);
        uint16_t row_bg = is_sel ? (i == 1 ? RGB15(12,2,4) : RGB15(4,16,20)) : box_bg;
        uint16_t fg = is_sel ? RGB15(31,31,24) : RGB15(20,24,28);
        fill_rect(ox, oy, ow, oh, row_bg);
        if (is_sel) draw_rect_outline(ox, oy, ow, oh, (i == 1) ? RGB15(31,8,12) : RGB15(4,30,31));
        int len = (i == 0) ? 2 : 3;
        draw_text_5x7(ox + (ow - len * 6) / 2, oy + 3, opts[i], 1, fg);
    }
    draw_text_5x7(bx + (bw - 12 * 6) / 2, by + bh - 11, "A OK  B BACK", 1, RGB15(18,22,31));
}

/* Returns 1 for YES, 0 for NO / cancel. */

/* Black hole drawn ON the field wipe card: two spiral arms, a glowing rim and a pitch-black core. */
static const int8_t bh_fx_cos[16] = { 16, 15, 11, 6, 0, -6, -11, -15, -16, -15, -11, -6, 0, 6, 11, 15 };
static const int8_t bh_fx_sin[16] = { 0, 6, 11, 15, 16, 15, 11, 6, 0, -6, -11, -15, -16, -15, -11, -6 };
static void draw_black_hole_fx(int cx, int cy, int r, int t) {
    if (r < 1) return;
    for (int arm = 0; arm < 2; arm++) {
        for (int j = 0; j < 7; j++) {
            int rad = r + 2 + j;
            int ai = (t + arm * 8 + j) & 15;
            int px = cx + (bh_fx_cos[ai] * rad) / 16;
            int py = cy + (bh_fx_sin[ai] * rad) / 16;
            uint16_t col = (j < 2) ? RGB15(31, 24, 31) : ((j < 4) ? RGB15(24, 8, 30) : RGB15(13, 3, 20));
            if (px >= 0 && px < SCREEN_W - 1 && py >= 0 && py < SCREEN_H - 1)
                fill_rect(px, py, 2, 2, col);
        }
    }
    draw_filled_circle(cx, cy, r, RGB15(0, 0, 0));
    for (int k = 0; k < 16; k++) {
        int px = cx + (bh_fx_cos[k] * (r + 1)) / 16;
        int py = cy + (bh_fx_sin[k] * (r + 1)) / 16;
        uint16_t col = ((k + t) & 3) ? RGB15(17, 4, 25) : RGB15(28, 14, 31);
        if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
            VRAM[py * SCREEN_W + px] = col;
    }
}

static void animate_field_wipe_blackhole(const struct Card *wipe_card,
                                         struct Card plr_cre[ZONE_COUNT], struct Card opp_cre[ZONE_COUNT],
                                         struct Card plr_trap[TRAP_COUNT], struct Card opp_trap[TRAP_COUNT],
                                         uint16_t bg_color, uint16_t creature_col, uint16_t trap_col,
                                         uint16_t glow_outer, uint16_t glow_inner) {
    int cx = SCREEN_W / 2;
    int cy = (OPP_CREATURE_Y + PLR_CREATURE_Y + C_H) / 2;
    int wx = cx - CARD_W / 2;
    int wy = cy - CARD_H / 2;
    int saved_bgs = bgs_on;
    bgs_on = 0;

    /* Collect ALL active cards in play across all zones (creatures, secrets, gear, continuous spells).
     * px/py/pw/ph is where each card was drawn last frame (pw 0 = not
     * on screen as a moving card), so a frame only erases those rects. */
    struct SuckCard { int sx, sy, w, h, is_trap; int px, py, pw, ph; struct Card card; uint16_t neon; };
    struct SuckCard items[ZONE_COUNT * 2 + TRAP_COUNT * 2];
    int n_items = 0;
    for (int z = 0; z < ZONE_COUNT; z++) {
        if (opp_cre[z].active) {
            items[n_items].sx = C_START_X + z * (C_W + C_GAP);
            items[n_items].sy = OPP_CREATURE_Y;
            items[n_items].w = C_W; items[n_items].h = C_H; items[n_items].is_trap = 0;
            items[n_items].neon = creature_col;
            copy_card(&items[n_items].card, &opp_cre[z]);
            n_items++;
        }
        if (plr_cre[z].active) {
            items[n_items].sx = C_START_X + z * (C_W + C_GAP);
            items[n_items].sy = PLR_CREATURE_Y;
            items[n_items].w = C_W; items[n_items].h = C_H; items[n_items].is_trap = 0;
            items[n_items].neon = creature_col;
            copy_card(&items[n_items].card, &plr_cre[z]);
            n_items++;
        }
    }
    for (int t = 0; t < TRAP_COUNT; t++) {
        if (opp_trap[t].active) {
            items[n_items].sx = T_START_X + t * (T_W + T_GAP);
            items[n_items].sy = OPP_TRAP_Y;
            items[n_items].w = T_W; items[n_items].h = T_H; items[n_items].is_trap = 1;
            items[n_items].neon = trap_col;
            copy_card(&items[n_items].card, &opp_trap[t]);
            /* Field-wipe animation also keeps enemy secrets face-down. */
            if (items[n_items].card.kind == CARD_TRAP)
                conceal_enemy_secret_copy(&items[n_items].card);
            n_items++;
        }
        if (plr_trap[t].active) {
            items[n_items].sx = T_START_X + t * (T_W + T_GAP);
            items[n_items].sy = PLR_TRAP_Y;
            items[n_items].w = T_W; items[n_items].h = T_H; items[n_items].is_trap = 1;
            items[n_items].neon = trap_col;
            copy_card(&items[n_items].card, &plr_trap[t]);
            n_items++;
        }
    }
    for (int k = 0; k < n_items; k++) {
        items[k].px = 0; items[k].py = 0; items[k].pw = 0; items[k].ph = 0;
    }

    /* The hole and the whole animation scale with how much it eats:
     * a couple of cards get a small, quick hole; a full board gets a
     * big one and a longer form / suck / collapse. */
    int bh_r = 5 + n_items / 3;
    if (bh_r > 12) bh_r = 12;
    int form_frames = 12 + (n_items * 2) / 3;
    int suck_dur = 10 + n_items / 2;
    if (suck_dur > 18) suck_dur = 18;
    int stagger = (n_items > 1) ? 2 : 0;
    int shrink_frames = 6 + n_items / 3;
    int collapse_frames = 5 + n_items / 4;
    int pop_frames = 4;
    /* One box that always covers the wipe card, the hole and its arms */
    int box_half = bh_r + 13;
    if (box_half < 20) box_half = 20;
    int bx = cx - box_half, by = cy - box_half, bw = box_half * 2, bh = box_half * 2;

    /* Clean snapshot of the board BEFORE anything is drawn on it */
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];

    /* Phase 1: wipe card hovers and shakes while a black hole forms on it */
    for (int f = 0; f < form_frames; f++) {
        vsync();
        restore_rect_fast(bx, by, bw, bh);
        int sh = (f < form_frames / 3) ? 1 : ((f < (form_frames * 2) / 3) ? 2 : 3);
        int ox = ((f & 1) ? sh : -sh);
        int oy = (((f >> 1) & 1) ? 1 : -1) * (f > form_frames / 2 ? 2 : 1);
        draw_mini_full_card_frame(wx + ox, wy + oy, CARD_W, CARD_H, 1, 0, wipe_card, 0, bg_color, RGB15(17, 4, 25), glow_outer, glow_inner);
        draw_black_hole_fx(cx + ox, cy + oy, (f * bh_r) / (form_frames - 1), f);
        /* Hold an overrun frame for one full scanout before erasing
         * it, so scanout never catches it half-drawn. */
        if (REG_VCOUNT < 160) vsync();
    }

    /* Build the empty-slot board the suck phase restores from, in the
     * snapshot only: VRAM is not touched, so the board on screen
     * never flashes empty between phases. This writes exactly what
     * drawing each empty slot would have written. */
    for (int k = 0; k < n_items; k++) {
        int ex = items[k].sx, ey = items[k].sy, ew = items[k].w, eh = items[k].h;
        for (int py = ey - 1; py <= ey + eh; py++) {
            if (py < 0 || py >= SCREEN_H) continue;
            for (int px = ex - 1; px <= ex + ew; px++) {
                if (px < 0 || px >= SCREEN_W) continue;
                float_bg_snapshot[py * SCREEN_W + px] = bg_color;
            }
        }
        for (int py = ey; py < ey + eh; py++)
            for (int px = ex; px < ex + ew; px++)
                float_bg_snapshot[py * SCREEN_W + px] = RGB15(1, 2, 4);
        {
            uint16_t rim = dim_rgb15(items[k].neon, 2);
            for (int px = ex; px < ex + ew; px++) {
                float_bg_snapshot[ey * SCREEN_W + px] = rim;
                float_bg_snapshot[(ey + eh - 1) * SCREEN_W + px] = rim;
            }
            for (int py = ey; py < ey + eh; py++) {
                float_bg_snapshot[py * SCREEN_W + ex] = rim;
                float_bg_snapshot[py * SCREEN_W + ex + ew - 1] = rim;
            }
        }
        if (eh >= 14) {
            const uint8_t *dash = glyph_5x7('-');
            int tx = ex + (ew > 14 ? (ew - 11) / 2 : 1);
            int ty = ey + (eh - 7) / 2;
            for (int d = 0; d < 2; d++)
                for (int r = 0; r < 7; r++)
                    for (int c = 0; c < 5; c++)
                        if (dash[r] & (1 << (4 - c)))
                            float_bg_snapshot[(ty + r) * SCREEN_W + tx + d * 6 + c] = RGB15(6, 8, 12);
        }
    }

    /* Phase 2: the black hole pulls every card in play into itself.
     * No full-screen restore and no redrawing cards that are still
     * sitting in their slots: that was what made the cards blink,
     * as scanout caught the erased board before they were redrawn.
     * A frame only erases the centre box and where moving cards
     * were last frame, then draws the moving cards (plus a waiting
     * card only if one of those erases cut into it). */
    int total_suck_frames = (n_items > 0) ? ((n_items - 1) * stagger + suck_dur + 4) : 8;
    for (int f = 0; f <= total_suck_frames; f++) {
        int redraw_waiting[ZONE_COUNT * 2 + TRAP_COUNT * 2];
        for (int k = 0; k < n_items; k++) {
            redraw_waiting[k] =
                (items[k].sx - 1 < bx + bw && items[k].sx + items[k].w + 1 > bx &&
                 items[k].sy - 1 < by + bh && items[k].sy + items[k].h + 1 > by);
            for (int j = 0; j < n_items && !redraw_waiting[k]; j++) {
                if (items[j].pw <= 0) continue;
                if (items[k].sx - 1 < items[j].px + items[j].pw &&
                    items[k].sx + items[k].w + 1 > items[j].px &&
                    items[k].sy - 1 < items[j].py + items[j].ph &&
                    items[k].sy + items[k].h + 1 > items[j].py)
                    redraw_waiting[k] = 1;
            }
        }
        vsync();
        restore_rect_fast(bx, by, bw, bh);
        for (int k = 0; k < n_items; k++) {
            if (items[k].pw <= 0) continue;
            int rx = items[k].px, ry = items[k].py, rw = items[k].pw, rh = items[k].ph;
            if (rx < 0) { rw += rx; rx = 0; }
            if (ry < 0) { rh += ry; ry = 0; }
            if (rx + rw > SCREEN_W) rw = SCREEN_W - rx;
            if (ry + rh > SCREEN_H) rh = SCREEN_H - ry;
            if (rw > 0 && rh > 0) restore_rect_fast(rx, ry, rw, rh);
        }
        for (int k = 0; k < n_items; k++) {
            int delay = k * stagger;
            int age = f - delay;
            if (age < 0) {
                if (redraw_waiting[k])
                    draw_mini_full_card_frame(items[k].sx, items[k].sy, items[k].w, items[k].h, 0, 0, &items[k].card, items[k].is_trap ? 0 : 1, bg_color, items[k].neon, glow_outer, glow_inner);
                items[k].pw = 0;
            } else if (age < suck_dur) {
                int p = (age * 256) / suck_dur;
                int ease = (p * p) >> 8;
                int cur_x = items[k].sx + (((cx - items[k].w / 2) - items[k].sx) * ease) / 256;
                int cur_y = items[k].sy + (((cy - items[k].h / 2) - items[k].sy) * ease) / 256;
                int cur_w = items[k].w - (items[k].w * ease) / 300;
                int cur_h = items[k].h - (items[k].h * ease) / 300;
                if (cur_w < 3) cur_w = 3;
                if (cur_h < 3) cur_h = 3;
                draw_mini_full_card_frame(cur_x, cur_y, cur_w, cur_h, 0, 0, &items[k].card, 0, bg_color, RGB15(17, 4, 25), glow_outer, glow_inner);
                items[k].px = cur_x - 1; items[k].py = cur_y - 1;
                items[k].pw = cur_w + 2; items[k].ph = cur_h + 2;
            } else {
                items[k].pw = 0;
            }
        }
        /* Wipe card and hole on top so pulled cards vanish into it */
        draw_mini_full_card_frame(wx, wy, CARD_W, CARD_H, 1, 0, wipe_card, 0, bg_color, RGB15(17, 4, 25), glow_outer, glow_inner);
        draw_black_hole_fx(cx, cy, bh_r + ((f >> 2) & 1), f * 2);
        if (REG_VCOUNT < 160) vsync();
    }

    /* Phase 3: card shrinks into the hole, the hole collapses, then pops */
    for (int f = 0; f < shrink_frames + collapse_frames + pop_frames; f++) {
        vsync();
        restore_rect_fast(bx, by, bw, bh);
        if (f < shrink_frames) {
            int sw = CARD_W - (CARD_W * f) / shrink_frames;
            int shh = CARD_H - (CARD_H * f) / shrink_frames;
            if (sw < 3) sw = 3;
            if (shh < 3) shh = 3;
            draw_mini_full_card_frame(cx - sw / 2, cy - shh / 2, sw, shh, 1, 0, wipe_card, 0, bg_color, RGB15(17, 4, 25), glow_outer, glow_inner);
            draw_black_hole_fx(cx, cy, bh_r, f * 3);
        } else if (f < shrink_frames + collapse_frames) {
            int cf = f - shrink_frames;
            int r = bh_r - (cf * (bh_r - 1)) / collapse_frames;
            if (r < 1) r = 1;
            draw_black_hole_fx(cx, cy, r, f * 3);
        } else {
            int pf = f - shrink_frames - collapse_frames;
            int pr = 2 + pf * (2 + bh_r / 3);
            for (int a = 0; a < 8; a++) {
                int px = cx + (bh_fx_cos[a * 2] * pr) / 16;
                int py = cy + (bh_fx_sin[a * 2] * pr) / 16;
                uint16_t pcol = (pf < 2) ? RGB15(28, 12, 31) : RGB15(14, 2, 22);
                if (px >= 0 && px < SCREEN_W - 1 && py >= 0 && py < SCREEN_H - 1)
                    fill_rect(px, py, 2, 2, pcol);
            }
            if (pf == 0) draw_filled_circle(cx, cy, 2 + bh_r / 4, RGB15(31, 24, 31));
        }
        if (REG_VCOUNT < 160) vsync();
    }
    vsync();
    restore_rect_fast(bx, by, bw, bh);
    bgs_on = saved_bgs;
}

static int fieldwipe_prompt_confirm(void) {
    int sel = 0; /* default to NO */
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    vsync();
    draw_fieldwipe_prompt(sel);
    uint16_t modal_prev = ~REG_KEYINPUT;
    while (1) {
        vsync();
        uint16_t mkeys = ~REG_KEYINPUT;
        uint16_t mpressed = mkeys & ~modal_prev;
        modal_prev = mkeys;
        if (mpressed & (KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) {
            sel = 1 - sel;
            draw_fieldwipe_prompt(sel);
        } else if (mpressed & KEY_B) {
            restore_rect_from_snapshot(WIPE_PROMPT_X - 1, WIPE_PROMPT_Y - 1, WIPE_PROMPT_W + 2, WIPE_PROMPT_H + 2);
            return 0;
        } else if (mpressed & KEY_A) {
            restore_rect_from_snapshot(WIPE_PROMPT_X - 1, WIPE_PROMPT_Y - 1, WIPE_PROMPT_W + 2, WIPE_PROMPT_H + 2);
            return (sel == 1) ? 1 : 0;
        }
    }
}

/* ---- Attack prompt: DIRECT (whole ready board) or PICK TARGET (one monster) ---- */
#define ATK_PROMPT_W 108
#define ATK_PROMPT_H 65
#define ATK_PROMPT_X ((SCREEN_W - ATK_PROMPT_W) / 2)
#define ATK_PROMPT_Y ((SCREEN_H - ATK_PROMPT_H) / 2)

static void draw_attack_prompt(int sel, int can_attack, int can_pick_target) {
    static const char *opts[3] = { "DIRECT", "PICK TARGET", "END TURN" };
    uint16_t box_bg = RGB15(1,2,4), rim = RGB15(4,30,31);
    int bx = ATK_PROMPT_X, by = ATK_PROMPT_Y, bw = ATK_PROMPT_W, bh = ATK_PROMPT_H;
    fill_rect(bx, by, bw, bh, box_bg);
    draw_rect_outline(bx, by, bw, bh, rim);
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(2,14,16));
    draw_text_5x7(bx + (bw - 6 * 6) / 2, by + 5, "ATTACK", 1, RGB15(31,26,6));
    for (int i = 0; i < 3; i++) {
        int oy = by + 16 + i * 13;
        int is_sel = (i == sel);
        int is_disabled = ((i == 0 || i == 1) && !can_attack) || (i == 1 && !can_pick_target);
        /* Disabled attack choices stay visibly grey and never receive the
         * active cyan selection treatment. */
        uint16_t row_bg = (is_sel && !is_disabled) ? RGB15(4,16,20) : box_bg;
        uint16_t fg = is_disabled ? RGB15(9,10,12) : (is_sel ? RGB15(31,31,24) : RGB15(20,24,28));
        fill_rect(bx + 8, oy - 2, bw - 16, 11, row_bg);
        if (is_sel && !is_disabled) draw_rect_outline(bx + 8, oy - 2, bw - 16, 11, rim);
        if (is_sel && !is_disabled) {
            /* Small right-pointing cursor triangle (no '>' glyph in the 5x7 font). */
            for (int r = 0; r < 7; r++) {
                int wdt = (r < 4) ? (r + 1) : (7 - r);
                fill_rect(bx + 12, oy + r, wdt, 1, fg);
            }
        }
        const char *lbl = opts[i]; int len = 0; while (lbl[len] != '\0') len++;
        draw_text_5x7(bx + (bw - len * 6) / 2, oy, lbl, 1, fg);
    }
    draw_text_5x7(bx + (bw - 12 * 6) / 2, by + bh - 10, "A OK  B BACK", 1, RGB15(18,22,31));
}

/* Modal mid-screen prompt. Returns 0 = DIRECT, 1 = PICK TARGET, 2 = END TURN, -1 = cancel.
 * The board under the prompt is snapshotted and restored exactly, so closing
 * it never flashes or leaves a box behind. The A press that opened the prompt
 * is already in modal_prev, so it cannot also confirm a choice. */
static int attack_prompt_choose(int can_attack, int can_pick_target) {
    int sel = can_attack ? 0 : 2;
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];
    vsync();
    draw_attack_prompt(sel, can_attack, can_pick_target);
    uint16_t modal_prev = ~REG_KEYINPUT;
    while (1) {
        vsync();
        uint16_t mkeys = ~REG_KEYINPUT;
        uint16_t mpressed = mkeys & ~modal_prev;
        modal_prev = mkeys;
        if (mpressed & (KEY_DOWN | KEY_RIGHT)) {
            if (can_attack) {
                do { sel = (sel + 1) % 3; } while ((sel == 0 && !can_attack) || (sel == 1 && !can_pick_target));
            } else sel = 2;
            draw_attack_prompt(sel, can_attack, can_pick_target);
        } else if (mpressed & (KEY_UP | KEY_LEFT)) {
            if (can_attack) {
                do { sel = (sel + 2) % 3; } while ((sel == 0 && !can_attack) || (sel == 1 && !can_pick_target));
            } else sel = 2;
            draw_attack_prompt(sel, can_attack, can_pick_target);
        } else if (mpressed & KEY_B) {
            restore_rect_from_snapshot(ATK_PROMPT_X - 1, ATK_PROMPT_Y - 1, ATK_PROMPT_W + 2, ATK_PROMPT_H + 2);
            return -1;
        } else if (mpressed & KEY_A) {
            if ((sel == 0 && !can_attack) || (sel == 1 && (!can_attack || !can_pick_target))) continue;
            restore_rect_from_snapshot(ATK_PROMPT_X - 1, ATK_PROMPT_Y - 1, ATK_PROMPT_W + 2, ATK_PROMPT_H + 2);
            return sel;
        }
    }
}

/* ---- Gear equip prompt: banner over the hand row while the player
 * picks which of their monsters the selected gear goes on. The board
 * under the banner is snapshotted by the caller and restored exactly.
 * mode: 0 = pick a monster, 1 = no monster, 2 = secret row full,
 *       3 = not enough mana. ---- */
#define GEAR_PROMPT_X 28
#define GEAR_PROMPT_Y 110
#define GEAR_PROMPT_W 184
#define GEAR_PROMPT_H 42

static void gear_banner_append(char *buf, int *p, const char *s) {
    while (*s && *p < 38) buf[(*p)++] = *s++;
    buf[*p] = '\0';
}
static void gear_banner_append_bonus(char *buf, int *p, int v) {
    int a = (v < 0) ? -v : v;
    if (*p < 38) buf[(*p)++] = (v < 0) ? '-' : '+';
    if (a >= 10 && *p < 38) buf[(*p)++] = (char)('0' + a / 10);
    if (*p < 38) buf[(*p)++] = (char)('0' + a % 10);
    buf[*p] = '\0';
}
static void draw_gear_equip_banner(const struct Card *gear, const struct Card *monster, int mode) {
    int bx = GEAR_PROMPT_X, by = GEAR_PROMPT_Y, bw = GEAR_PROMPT_W, bh = GEAR_PROMPT_H;
    char gear_name[24], monster_name[24];
    char line1[40], line2[40];
    const char *line3;
    int p;
    /* card_name() returns a shared static buffer: copy each name out
     * before asking for the next one. */
    {
        const char *n = card_name(gear);
        int i = 0;
        while (n[i] && i < 23) { gear_name[i] = n[i]; i++; }
        gear_name[i] = '\0';
    }
    monster_name[0] = '\0';
    if (monster) {
        const char *n = card_name(monster);
        int i = 0;
        while (n[i] && i < 23) { monster_name[i] = n[i]; i++; }
        monster_name[i] = '\0';
    }
    p = 0; line1[0] = '\0';
    if (mode == 0) {
        gear_banner_append(line1, &p, "EQUIP TO ");
        gear_banner_append(line1, &p, monster_name);
    } else if (mode == 1) {
        gear_banner_append(line1, &p, "NO MONSTER TO EQUIP");
    } else if (mode == 2) {
        gear_banner_append(line1, &p, "NO ROOM FOR GEAR");
    } else {
        gear_banner_append(line1, &p, "NOT ENOUGH MANA");
    }
    p = 0; line2[0] = '\0';
    gear_banner_append(line2, &p, gear_name);
    gear_banner_append(line2, &p, " ");
    gear_banner_append_bonus(line2, &p, gear ? (int)gear->atk : 0);
    gear_banner_append(line2, &p, "/");
    gear_banner_append_bonus(line2, &p, gear ? (int)gear->hp : 0);
    if (mode == 0)
        line3 = (monster && monster->gear_slot >= 0) ? "A REPLACE  B CANCEL" : "A EQUIP    B CANCEL";
    else
        line3 = "A / B OK";
    fill_rect(bx, by, bw, bh, RGB15(1, 2, 4));
    draw_rect_outline(bx, by, bw, bh, RGB15(31, 22, 4));
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(12, 8, 2));
    { int tw = str_len_simple(line1) * 6; if (tw > bw - 8) tw = bw - 8;
      draw_text_fit(bx + (bw - tw) / 2, by + 5, line1, bw - 8, RGB15(31, 26, 6)); }
    { int tw = str_len_simple(line2) * 6; if (tw > bw - 8) tw = bw - 8;
      draw_text_fit(bx + (bw - tw) / 2, by + 17, line2, bw - 8, RGB15(31, 31, 24)); }
    draw_text_5x7(bx + (bw - str_len_simple(line3) * 6) / 2, by + 29, line3, 1, RGB15(18, 22, 31));
}

/* ---- Difficulty prompt: shown when DUEL is pressed on the main menu ----
 * All four selectable modes currently use the same opponent and fixed AI
 * starter deck; the selected enum is retained for future difficulty tuning. */
#define DIFF_PROMPT_W 116
#define DIFF_PROMPT_H 80
#define DIFF_PROMPT_X ((SCREEN_W - DIFF_PROMPT_W) / 2)
#define DIFF_PROMPT_Y ((SCREEN_H - DIFF_PROMPT_H) / 2)

static void draw_difficulty_prompt(int sel) {
    static const char *labels[4] = { "EASY", "MEDIUM", "HARD", "NIGHTMARE" };
    static const uint16_t cols[4] = {
        RGB15(8,31,18), RGB15(31,26,6), RGB15(31,13,3), RGB15(31,7,24)
    };
    static const uint16_t dim_cols[4] = {
        RGB15(5,18,10), RGB15(18,15,4), RGB15(18,8,2), RGB15(18,4,14)
    };
    static const uint16_t row_bgs[4] = {
        RGB15(2,10,6), RGB15(12,9,1), RGB15(12,5,1), RGB15(12,2,9)
    };
    uint16_t box_bg = RGB15(1,2,4), rim = RGB15(4,30,31);
    int bx = DIFF_PROMPT_X, by = DIFF_PROMPT_Y, bw = DIFF_PROMPT_W, bh = DIFF_PROMPT_H;
    fill_rect(bx, by, bw, bh, box_bg);
    draw_rect_outline(bx, by, bw, bh, rim);
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(2,14,16));
    draw_text_5x7(bx + (bw - 10 * 6) / 2, by + 5, "DIFFICULTY", 1, RGB15(31,26,6));
    for (int i = 0; i < 4; i++) {
        int oy = by + 18 + i * 13;
        int is_sel = (i == sel);
        uint16_t fg = is_sel ? cols[i] : dim_cols[i];
        fill_rect(bx + 8, oy, bw - 16, 11, is_sel ? row_bgs[i] : box_bg);
        if (is_sel) draw_rect_outline(bx + 8, oy, bw - 16, 11, cols[i]);
        if (is_sel) {
            for (int r = 0; r < 7; r++) {
                int wdt = (r < 4) ? (r + 1) : (7 - r);
                fill_rect(bx + 12, oy + 2 + r, wdt, 1, fg);
            }
        }
        const char *lbl = labels[i]; int len = 0; while (lbl[len] != '\0') len++;
        draw_text_5x7(bx + (bw - len * 6) / 2, oy + 2, lbl, 1, fg);
    }
    draw_text_5x7(bx + (bw - 12 * 6) / 2, by + bh - 10, "A OK  B BACK", 1, RGB15(18,22,31));
}

/* All four difficulty entries are selectable. They currently share the same
 * opponent and the same fixed AI starter deck while difficulty tuning is
 * deferred. The menu is snapshotted and restored exactly. */
static int difficulty_prompt_choose(void) {
    int sel = DIFF_EASY;
    for (int ry = DIFF_PROMPT_Y - 1; ry < DIFF_PROMPT_Y + DIFF_PROMPT_H + 1; ry++) {
        int row = ry * SCREEN_W;
        for (int rx = DIFF_PROMPT_X - 1; rx < DIFF_PROMPT_X + DIFF_PROMPT_W + 1; rx++)
            float_bg_snapshot[row + rx] = VRAM[row + rx];
    }
    vsync();
    draw_difficulty_prompt(sel);
    uint16_t modal_prev = ~REG_KEYINPUT;
    while (1) {
        vsync();
        uint16_t mkeys = ~REG_KEYINPUT;
        uint16_t mpressed = mkeys & ~modal_prev;
        modal_prev = mkeys;
        if (mpressed & (KEY_DOWN | KEY_RIGHT)) {
            sel = (sel + 1 > DIFF_NIGHTMARE) ? DIFF_EASY : sel + 1;
            draw_difficulty_prompt(sel);
        } else if (mpressed & (KEY_UP | KEY_LEFT)) {
            sel = (sel - 1 < DIFF_EASY) ? DIFF_NIGHTMARE : sel - 1;
            draw_difficulty_prompt(sel);
        } else if (mpressed & KEY_B) {
            restore_rect_from_snapshot(DIFF_PROMPT_X - 1, DIFF_PROMPT_Y - 1,
                                       DIFF_PROMPT_W + 2, DIFF_PROMPT_H + 2);
            return -1;
        } else if (mpressed & (KEY_A | KEY_START)) {
            restore_rect_from_snapshot(DIFF_PROMPT_X - 1, DIFF_PROMPT_Y - 1,
                                       DIFF_PROMPT_W + 2, DIFF_PROMPT_H + 2);
            return sel;
        }
    }
}

static void animate_creature_attack_hit(int from_x, int from_y, int to_x, int to_y, int power) {
    /* Monster attacking a monster: one diagonal slash per point of ATK
     * (35 ATK = 35 slashes), every slash rolling its own random colour,
     * with two tiny slashes flanking it, each in its own different
     * colour again, so every cut is a little prismatic fury of three.
     * All cuts share the same diagonal, offset a little each time so
     * they read as separate hits, never an X. Launch spacing is wide
     * and smooth for small ATK and tightens as the count grows, so 70
     * slashes stream much faster per cut than 35 instead of doubling
     * the wait. The counterattack calls this with from/to swapped, so
     * its slashes cut back along the mirrored diagonal. */
    if (power <= 0) return;
    static const uint16_t spark_cols[8] = {
        RGB15(4,26,31), RGB15(31,8,26), RGB15(31,24,4), RGB15(8,31,14),
        RGB15(20,10,31), RGB15(31,12,8), RGB15(8,16,31), RGB15(31,18,6)
    };
    int saved_bgs = bgs_on;
    bgs_on = 0;
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) float_bg_snapshot[i] = VRAM[i];

    int dir_y = (to_y >= from_y) ? 1 : -1;
    int life = (power <= 2) ? 10 : ((power <= 7) ? 9 : ((power <= 18) ? 8 : 7));
    int gap_num, gap_den;
    if (power <= 2)       { gap_num = 6; gap_den = 1; }
    else if (power <= 3)  { gap_num = 5; gap_den = 1; }
    else if (power <= 5)  { gap_num = 4; gap_den = 1; }
    else if (power <= 8)  { gap_num = 7; gap_den = 2; }
    else if (power <= 12) { gap_num = 3; gap_den = 1; }
    else if (power <= 18) { gap_num = 5; gap_den = 2; }
    else if (power <= 28) { gap_num = 2; gap_den = 1; }
    else if (power <= 45) { gap_num = 3; gap_den = 2; }
    else if (power <= 70) { gap_num = 1; gap_den = 1; }
    else                  { gap_num = 1; gap_den = 2; }
    int launch_span = (power > 1) ? ((power - 1) * gap_num) / gap_den : 0;
    int total = launch_span + life + 2;

    struct SlashShot {
        int launch, pal, pal2, pal3, off, along, half_w, half_h;
        uint32_t seed;
    };
    struct SlashShot shots[16];
    for (int s = 0; s < 16; s++) shots[s].launch = -999;

    static uint32_t slash_seed_state = 0x51A51A51u;
    uint32_t seed = lcg_next(&slash_seed_state) ^ ((uint32_t)REG_VCOUNT * 2654435761u)
                  ^ (uint32_t)(from_x * 131 + from_y * 17 + to_x * 7 + to_y + power * 101);
    int last_pal = -1;
    int next_slot = 0;

    /* One clamped dirty rect around the defender for every frame.
     * Sized to the furthest a cut can reach (half_w 18 + shift 7 +
     * thickness 2 across, half_h 20 + shift 7 + thickness 2 down),
     * no larger: every extra restored pixel is VBlank time. */
    int rx = to_x - 28, ry = to_y - 30;
    if (rx < 0) rx = 0;
    if (ry < 0) ry = 0;
    int rw = 57, rh = 61;
    if (rx + rw > SCREEN_W) rw = SCREEN_W - rx;
    if (ry + rh > SCREEN_H) rh = SCREEN_H - ry;

    for (int f = 0; f < total; f++) {
        vsync();
        restore_rect_fast(rx, ry, rw, rh);
        /* Launch every slash due this frame. */
        for (int k = 0; k < power; k++) {
            int launch_frame = (k * gap_num) / gap_den;
            if (launch_frame != f) continue;
            struct SlashShot *sh = &shots[next_slot];
            next_slot = (next_slot + 1) & 15;
            uint32_t r = lcg_next(&seed) ^ (uint32_t)(k * 0x9E3779B9u);
            int pal = (int)((r >> 16) & 7u);
            if (pal == last_pal) pal = (pal + 1 + (int)((r >> 21) & 3u)) & 7;
            last_pal = pal;
            sh->pal = pal;
            /* Tiny flankers: two more colours, both different from
             * the main slash and from each other, rolled per slash. */
            sh->pal2 = (pal + 1 + (int)((r >> 27) % 7u)) & 7;
            sh->pal3 = pal;
            while (sh->pal3 == pal || sh->pal3 == sh->pal2)
                sh->pal3 = (sh->pal3 + 1 + (int)((r >> 6) % 3u)) & 7;
            sh->off = (int)((r >> 8) % 13u) - 6;
            sh->along = (int)((r >> 24) % 7u) - 3;
            sh->half_w = 14 + (int)((r >> 4) % 5u);
            sh->half_h = 16 + (int)((r >> 12) % 5u);
            sh->seed = r;
            sh->launch = f;
        }
        /* Draw oldest first so the newest cut lands on top. */
        for (int age = life - 1; age >= 0; age--) {
            for (int s = 0; s < 16; s++) {
                struct SlashShot *sh = &shots[s];
                if (f - sh->launch != age) continue;
                int shift_x = -(dir_y * sh->off * 3) / 4 + sh->along;
                int shift_y = (sh->off * 2) / 3 + dir_y * sh->along;
                int sx = to_x - sh->half_w + shift_x;
                int sy = to_y - dir_y * sh->half_h + shift_y;
                int ex = to_x + sh->half_w + shift_x;
                int ey = to_y + dir_y * sh->half_h + shift_y;
                int grow = life - 2;
                int prog = age + 1;
                if (prog > grow) prog = grow;
                int tx = sx + (int)idiv_s32((int32_t)(ex - sx) * prog, grow);
                int ty = sy + (int)idiv_s32((int32_t)(ey - sy) * prog, grow);
                int half_thick = (age == 0 || age >= life - 1) ? 1 : 2;
                int dim = (age >= life - 2) ? 1 : 0;
                /* Tiny flankers first (main cut lands on top): half
                 * the length, offset either side of the main slash
                 * along its perpendicular, growing with it. They stay
                 * inside the dirty rect sized for the main slash. */
                {
                    int thw = sh->half_w / 2, thh = sh->half_h / 2;
                    int ccx = to_x + shift_x, ccy = to_y + shift_y;
                    for (int side = -1; side <= 1; side += 2) {
                        int ocx = ccx - dir_y * 5 * side;
                        int ocy = ccy + 5 * side;
                        int osx = ocx - thw, osy = ocy - dir_y * thh;
                        int oex = ocx + thw, oey = ocy + dir_y * thh;
                        int otx = osx + (int)idiv_s32((int32_t)(oex - osx) * prog, grow);
                        int oty = osy + (int)idiv_s32((int32_t)(oey - osy) * prog, grow);
                        draw_color_slash(osx, osy, otx, oty,
                                         (side < 0) ? sh->pal2 : sh->pal3, 1, dim);
                    }
                }
                draw_color_slash(sx, sy, tx, ty, sh->pal, half_thick, dim);
                if (age < grow) {
                    for (int k = 0; k < 4; k++) {
                        uint32_t sr = sh->seed >> (k * 5 + age);
                        int qx = tx + (int)(sr % 7u) - 3;
                        int qy = ty + (int)((sr >> 3) % 7u) - 3;
                        if (qx >= rx && qx < rx + rw && qy >= ry && qy < ry + rh)
                            VRAM[qy * SCREEN_W + qx] = spark_cols[sh->pal];
                    }
                }
            }
        }
        /* If restore + cuts overran VBlank into scanout, hold this
         * frame for one extra VBlank before erasing it, so it gets
         * one full scanout. Without this the enemy row (near the
         * top of the screen) was scanned before its slashes were
         * drawn and erased before the next scanout reached them,
         * so slashes showed on player monsters but never enemies.
         * Same guard the fireball volley already uses. */
        if (REG_VCOUNT < 160) vsync();
    }
    vsync();
    restore_rect_fast(rx, ry, rw, rh);
    bgs_on = saved_bgs;
}

static void redraw_creature_rows(const struct Card plr_cre[ZONE_COUNT], const struct Card opp_cre[ZONE_COUNT],
                                 int focus_row, int plr_cre_sel, int opp_cre_sel, int armed_cre_idx,
                                 uint16_t bg_color, uint16_t creature_col, uint16_t cre_occ_fill,
                                 uint16_t glow_outer, uint16_t glow_inner) {
    for (int z = 0; z < ZONE_COUNT; z++) {
        int x = C_START_X + z * (C_W + C_GAP);
        draw_creature_slot_at(x, OPP_CREATURE_Y, (focus_row == FOCUS_OPP_CREATURE && z == opp_cre_sel), 0, &opp_cre[z], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
        draw_creature_slot_at(x, PLR_CREATURE_Y, (focus_row == FOCUS_PLR_CREATURE && z == plr_cre_sel), (armed_cre_idx == z), &plr_cre[z], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
    }
}


/* Secrets trigger when an enemy creature declares an attack (on a creature
 * or straight at the hero). One secret per attack, leftmost first.
 *   HP ZAP (DIRECT):   atk damage to the attacking creature.
 *   FIRE TRAP (FIREBOLT): atk damage to every attacking-side creature.
 *   VOID WIPE (BLACKHOLE): destroy every creature on both sides.
 *   HEAL TRAP:         heal the defending hero by hp (cap MAX_HP).
 *   LIFE TRAP:         heal the defending hero by hp and the weakest
 *                      defending creature by atk.
 * Shields pop instead of taking secret damage; wipes ignore shields.
 * Returns 1 if the attack may proceed, 0 if the attacker is gone. */
static int resolve_secret_on_attack(struct Card def_trap[TRAP_COUNT], int def_trap_y, int *def_gy, int *def_hp,
                                    struct Card def_cre[ZONE_COUNT],
                                    struct Card atk_cre[ZONE_COUNT], int atk_idx, int atk_y,
                                    struct Card atk_trap[TRAP_COUNT], int *atk_gy,
                                    uint16_t bg_color, uint16_t trap_col, uint16_t glow_outer, uint16_t glow_inner) {
    int slot = -1;
    for (int t = 0; t < TRAP_COUNT; t++) {
        if (def_trap[t].active && def_trap[t].kind == CARD_TRAP && def_trap[t].spell_effect != SPELL_NONE) { slot = t; break; }
    }
    if (slot < 0) return 1;
    int effect = def_trap[slot].spell_effect;
    int power = def_trap[slot].atk;
    int heal = def_trap[slot].hp;
    int trap_cx = trap_center_x(slot);
    send_trap_to_graveyard(def_trap, slot, def_gy);
    vsync();
    draw_trap_slot_at(T_START_X + slot * (T_W + T_GAP), def_trap_y, 0, &def_trap[slot], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
    if (effect == SPELL_DIRECT) {
        int dmg = (power > 0) ? power : 2;
        animate_fireball_volley(trap_cx, def_trap_y + T_H / 2, creature_center_x(atk_idx), atk_y + C_H / 2, dmg);
        if (damage_creature_shield(&atk_cre[atk_idx], dmg))
            animate_shield_shatter_dust(creature_center_x(atk_idx), atk_y + C_H / 2);
        else if (atk_cre[atk_idx].active && atk_cre[atk_idx].hp <= 0)
            destroy_creature_and_gear(atk_cre, atk_idx, atk_trap, atk_gy);
    } else if (effect == SPELL_FIREBOLT) {
        int dmg = (power > 0) ? power : 2;
        for (int z = 0; z < ZONE_COUNT; z++) {
            if (!atk_cre[z].active) continue;
            int target_x = creature_center_x(z);
            int target_y = atk_y + C_H / 2;
            animate_fireball_volley(trap_cx, def_trap_y + T_H / 2, target_x, target_y, dmg);
            if (damage_creature_shield(&atk_cre[z], dmg))
                animate_shield_shatter_dust(target_x, target_y);
        }
        for (int z = 0; z < ZONE_COUNT; z++)
            if (atk_cre[z].active && atk_cre[z].hp <= 0) destroy_creature_and_gear(atk_cre, z, atk_trap, atk_gy);
    } else if (effect == SPELL_BLACKHOLE) {
        struct Card wipe_tmp;
        zero_card(&wipe_tmp);
        wipe_tmp.active = 1;
        wipe_tmp.kind = CARD_TRAP;
        wipe_tmp.spell_effect = SPELL_BLACKHOLE;
        animate_field_wipe_blackhole(&wipe_tmp, def_cre, atk_cre, def_trap, atk_trap,
                                     bg_color, trap_col, trap_col, glow_outer, glow_inner);
        for (int z = 0; z < ZONE_COUNT; z++) {
            if (def_cre[z].active) destroy_creature_and_gear(def_cre, z, def_trap, def_gy);
            if (atk_cre[z].active) destroy_creature_and_gear(atk_cre, z, atk_trap, atk_gy);
        }
        for (int t = 0; t < TRAP_COUNT; t++) {
            if (def_trap[t].active) send_trap_to_graveyard(def_trap, t, def_gy);
            if (atk_trap[t].active) send_trap_to_graveyard(atk_trap, t, atk_gy);
        }
    } else if (effect == SPELL_HEAL) {
        int amt = (heal > 0) ? heal : 3;
        *def_hp += amt; if (*def_hp > MAX_HP) *def_hp = MAX_HP;
        if (power > 0) {
            int weakest = -1;
            for (int z = 0; z < ZONE_COUNT; z++)
                if (def_cre[z].active && (weakest < 0 || def_cre[z].hp < def_cre[weakest].hp)) weakest = z;
            if (weakest >= 0) {
                int h = def_cre[weakest].hp + power; if (h > 35) h = 35;
                def_cre[weakest].hp = (int8_t)h;
            }
        }
        wait_frames(12);
    }
    return atk_cre[atk_idx].active ? 1 : 0;
}

/* One player monster trades blows with one enemy monster (simultaneous damage). */
static void player_creature_attack_target(int atk_idx, int target,
                                          struct Card plr_cre[ZONE_COUNT], struct Card opp_cre[ZONE_COUNT],
                                          struct Card plr_trap[TRAP_COUNT], struct Card opp_trap[TRAP_COUNT],
                                          int *plr_gy, int *ai_gy, int *ai_hp,
                                          uint16_t bg_color, uint16_t creature_col, uint16_t cre_occ_fill,
                                          uint16_t trap_col, uint16_t glow_outer, uint16_t glow_inner) {
    int atk_dmg = plr_cre[atk_idx].atk;
    int def_dmg = opp_cre[target].atk;
    rec_add(&g_records.attacks_made, 1);
    consume_creature_attack(&plr_cre[atk_idx]);
    if (!resolve_secret_on_attack(opp_trap, OPP_TRAP_Y, ai_gy, ai_hp, opp_cre,
                                  plr_cre, atk_idx, PLR_CREATURE_Y, plr_trap, plr_gy,
                                  bg_color, trap_col, glow_outer, glow_inner)) {
        vsync();
        draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y, 0, 0, &opp_cre[target], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
        draw_creature_slot_at(C_START_X + atk_idx * (C_W + C_GAP), PLR_CREATURE_Y, 0, 0, &plr_cre[atk_idx], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
        return;
    }
    def_dmg = opp_cre[target].active ? opp_cre[target].atk : 0;
    vsync();
    draw_creature_slot_at(C_START_X + atk_idx * (C_W + C_GAP), PLR_CREATURE_Y, 1, 1, &plr_cre[atk_idx], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
    draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y, 1, 0, &opp_cre[target], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
    animate_creature_attack_hit(creature_center_x(atk_idx), PLR_CREATURE_Y + C_H / 2,
                                creature_center_x(target), OPP_CREATURE_Y + C_H / 2, atk_dmg);
    /* Simultaneous trade: the defender slashes back with its own ATK. */
    animate_creature_attack_hit(creature_center_x(target), OPP_CREATURE_Y + C_H / 2,
                                creature_center_x(atk_idx), PLR_CREATURE_Y + C_H / 2, def_dmg);
    if (damage_creature_shield(&opp_cre[target], atk_dmg))
        animate_shield_shatter_dust(creature_center_x(target), OPP_CREATURE_Y + C_H / 2);
    if (damage_creature_shield(&plr_cre[atk_idx], def_dmg))
        animate_shield_shatter_dust(creature_center_x(atk_idx), PLR_CREATURE_Y + C_H / 2);
    if (opp_cre[target].active && opp_cre[target].hp <= 0) { rec_add(&g_records.monsters_destroyed, 1); destroy_creature_and_gear(opp_cre, target, opp_trap, ai_gy); }
    if (plr_cre[atk_idx].active && plr_cre[atk_idx].hp <= 0) { rec_add(&g_records.monsters_lost, 1); destroy_creature_and_gear(plr_cre, atk_idx, plr_trap, plr_gy); }
    vsync();
    draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y, 0, 0, &opp_cre[target], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
    draw_creature_slot_at(C_START_X + atk_idx * (C_W + C_GAP), PLR_CREATURE_Y, 0, 0, &plr_cre[atk_idx], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
}

/* DIRECT: every ready monster attacks left to right in one smooth go. Each one
 * hits the leftmost taunt while any taunt is up; once the taunts are gone the
 * remaining monsters go straight to enemy HP (non-taunt monsters are ignored).
 * With no taunt up at all, the whole ready board goes to enemy HP. */
static int pick_lowest_atk_taunt_creature(const struct Card slots[ZONE_COUNT]) {
    int best = -1;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active || !(slots[i].flags & FLAG_TAUNT)) continue;
        if (best < 0 || slots[i].atk < slots[best].atk) best = i;
    }
    return best;
}
static void player_direct_attack_all(struct Card plr_cre[ZONE_COUNT], struct Card opp_cre[ZONE_COUNT],
                                     struct Card plr_trap[TRAP_COUNT], struct Card opp_trap[TRAP_COUNT],
                                     int plr_hp, int *ai_hp, int *plr_gy, int *ai_gy, enum DuelPhase phase,
                                     uint16_t bg_color, uint16_t creature_col, uint16_t cre_occ_fill,
                                     uint16_t trap_col, uint16_t glow_outer, uint16_t glow_inner) {
    /* First resolve any attackers blocked by taunt, then fire ALL remaining
     * ready monsters simultaneously at the enemy HP ("block out the sun"). */
    for (int attack_pass = 0; attack_pass < 3 && *ai_hp > 0; attack_pass++) {
    int xs[ZONE_COUNT], ys[ZONE_COUNT], powers[ZONE_COUNT];
    int n_atk = 0, total_dmg = 0;
    for (int z = 0; z < ZONE_COUNT; z++) {
        if (*ai_hp <= 0) break;
        if (!plr_cre[z].active || plr_cre[z].exhausted) continue;
        int target = pick_lowest_atk_taunt_creature(opp_cre);
        if (target >= 0) {
            player_creature_attack_target(z, target, plr_cre, opp_cre, plr_trap, opp_trap, plr_gy, ai_gy, ai_hp,
                                          bg_color, creature_col, cre_occ_fill, trap_col, glow_outer, glow_inner);
            draw_hp_hud(plr_hp, *ai_hp, *plr_gy, *ai_gy, phase, bg_color);
        } else {
            consume_creature_attack(&plr_cre[z]);
            if (!resolve_secret_on_attack(opp_trap, OPP_TRAP_Y, ai_gy, ai_hp, opp_cre,
                                          plr_cre, z, PLR_CREATURE_Y, plr_trap, plr_gy,
                                          bg_color, trap_col, glow_outer, glow_inner)) {
                draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), PLR_CREATURE_Y, 0, 0, &plr_cre[z],
                                      bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
                continue;
            }
            xs[n_atk] = creature_center_x(z);
            ys[n_atk] = PLR_CREATURE_Y + C_H / 2;
            powers[n_atk] = plr_cre[z].atk;
            total_dmg += plr_cre[z].atk;
            n_atk++;
            rec_add(&g_records.attacks_made, 1);
            draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), PLR_CREATURE_Y, 1, 1, &plr_cre[z],
                                  bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
        }
    }
    draw_hp_hud(plr_hp, *ai_hp, *plr_gy, *ai_gy, phase, bg_color);
    if (n_atk > 0 && *ai_hp > 0) {
        /* One combined volley: every attacker fires exactly its ATK in
         * spinning fireballs at the life points, interleaved, with the
         * launch rate scaled by the total loaded (35 + 35 = 70 balls
         * streaming at the 70 rate, not two separate 35s). */
        int old_hp = *ai_hp;
        rec_face_damage(total_dmg < old_hp ? total_dmg : old_hp);
        *ai_hp -= total_dmg;
        if (*ai_hp < 0) *ai_hp = 0;
        animate_direct_hp_attack_multi(xs, ys, powers, n_atk, 1, old_hp, *ai_hp, total_dmg, bg_color);
        vsync();
        draw_hp_hud(plr_hp, *ai_hp, *plr_gy, *ai_gy, phase, bg_color);
        for (int z = 0; z < ZONE_COUNT; z++) {
            draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), PLR_CREATURE_Y, 0, 0, &plr_cre[z],
                                  bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner);
        }
        vsync();
        draw_hp_hud(plr_hp, *ai_hp, *plr_gy, *ai_gy, phase, bg_color);
        bgs_draw_current();
    }
    }
}

static uint32_t duel_win_mana_reward(void) {
    if (g_duel_difficulty == DIFF_EASY) return 25u;
    if (g_duel_difficulty == DIFF_MEDIUM) return 100u;
    if (g_duel_difficulty == DIFF_HARD) return 1000u;
    if (g_duel_difficulty == DIFF_NIGHTMARE) return 5000u;
    return 25u;
}
static void award_duel_win_mana(void) {
    uint32_t reward = duel_win_mana_reward();
    rec_add(&g_records.duel_mana_earned, (int)reward);
    if (reward > g_records.biggest_duel_reward) g_records.biggest_duel_reward = reward;
    if (prismatic_mana > MANA_MAX_DISPLAY - reward) prismatic_mana = MANA_MAX_DISPLAY;
    else prismatic_mana += reward;
}

static void ai_take_turn(struct Card ai_deck[AI_DECK_SIZE], int *ai_deck_pos, struct Card opp_cre[ZONE_COUNT], struct Card opp_trap[TRAP_COUNT],
                         struct Card plr_cre[ZONE_COUNT], struct Card plr_trap[TRAP_COUNT], int *plr_hp, int *ai_hp, int *plr_gy, int *ai_gy,
                         uint16_t bg_color, uint16_t creature_col, uint16_t trap_col, uint16_t glow_outer, uint16_t glow_inner) {
    /* Fatigue: an empty AI deck no longer reshuffles itself forever.
     * Reset whenever the deck pointer is at the start of a fresh match. */
    static int ai_fatigue = 0;
    if (*ai_deck_pos == 0) ai_fatigue = 0;
    /* Extra safety: if mana was never started this match, force clean state */
    if (g_ai_max_mana == 0 && *ai_deck_pos == 0) ai_fatigue = 0;
    /* Limit total cards played this turn by difficulty:
     * EASY=1, MEDIUM=2, HARD=3, NIGHTMARE=4. Still also respects per-type caps. */
    int ai_played_cre = 0, ai_played_spell = 0, ai_played_gear = 0, ai_played_trap = 0;
    int ai_max_plays = 1;
    if (g_duel_difficulty == DIFF_MEDIUM) ai_max_plays = 2;
    else if (g_duel_difficulty == DIFF_HARD) ai_max_plays = 3;
    else if (g_duel_difficulty == DIFF_NIGHTMARE) ai_max_plays = 4;
    /* EZ and Medium AI: if they already have a Monster on the field, play no cards and end turn. */
    if ((g_duel_difficulty == DIFF_EASY || g_duel_difficulty == DIFF_MEDIUM) &&
        count_active_creatures(opp_cre) > 0) {
        return;
    }
    for (int ai_plays = 0; ai_plays < ai_max_plays; ai_plays++) {
    if (*ai_deck_pos >= AI_DECK_SIZE) {
        ai_fatigue++;
        *ai_hp -= ai_fatigue; if (*ai_hp < 0) *ai_hp = 0;
        draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
        break;
    }
    struct Card c;
    int played_card = 0;
    {
        /* Search the remaining deck for the best affordable legal play.
         * This prevents the AI from passing just because its next five cards
         * are too expensive or temporarily lack a target while a playable
         * card is farther down the deck. Unchosen cards stay in the deck. */
        int found = -1, best_cost = -1;
        for (int look = 0; (*ai_deck_pos + look) < AI_DECK_SIZE; look++) {
            struct Card trial;
            copy_card(&trial, &ai_deck[*ai_deck_pos + look]);
            if ((int)trial.cost > available_mana(g_ai_mana, g_ai_temp_mana)) continue;
            if ((int)trial.cost <= best_cost) continue;
            if (trial.kind == CARD_CREATURE && (ai_played_cre || pick_center_outward_creature_slot(opp_cre) < 0)) continue;
            if (trial.kind == CARD_GEAR && (ai_played_gear || pick_aligned_ungeared_creature(opp_cre, SCREEN_W / 2, -1) < 0 ||
                                            pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2) < 0)) continue;
            if (trial.kind == CARD_TRAP && (ai_played_trap || pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2) < 0)) continue;
            if (trial.kind == CARD_SPELL && (ai_played_spell || !can_play_spell(&trial, opp_cre, plr_cre))) continue;
            if (trial.kind == CARD_SPELL && trial.spell_effect == SPELL_CONT &&
                pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2) < 0) continue;
            best_cost = (int)trial.cost; found = look;
        }
        if (found >= 0) {
            /* rotate found card to front */
            copy_card(&c, &ai_deck[*ai_deck_pos + found]);
            for (int k = found; k > 0; k--) copy_card(&ai_deck[*ai_deck_pos + k], &ai_deck[*ai_deck_pos + k - 1]);
            copy_card(&ai_deck[*ai_deck_pos], &c);
            (*ai_deck_pos)++;
            played_card = 1;
        } else {
            zero_card(&c);
            /* Nothing playable: keep the cards for next turn's bigger mana
             * crystal instead of burning the top of the deck. */
        }
    }
    int opp_start_x = (SCREEN_W - CARD_W) / 2, opp_start_y = -CARD_H - 2;
    if (!played_card) break;
    /* spend mana for the chosen card and mark its type played this turn */
    try_spend_mana(&g_ai_mana, &g_ai_temp_mana, (int)c.cost);
    if (c.kind == CARD_CREATURE) ai_played_cre = 1;
    else if (c.kind == CARD_SPELL) ai_played_spell = 1;
    else if (c.kind == CARD_GEAR) ai_played_gear = 1;
    else if (c.kind == CARD_TRAP) ai_played_trap = 1;

    /* Human-like think: 1..3 seconds with animated ... before every action */
    {
        static uint32_t think_seed = 0xC0FFEE01u;
        uint32_t tr = lcg_next(&think_seed) ^ (uint32_t)REG_VCOUNT;
        int think_frames = (ai_plays == 0) ? 60 + (int)(tr % 121u) : 24 + (int)(tr % 37u);
        for (int f = 0; f < think_frames; f++) {
            vsync();
            draw_ai_thought_bubble(1 + ((f / 12) % 3), bg_color);
        }
        vsync();
        erase_ai_thought_bubble(bg_color);
        /* Single clean redraw of AI rows after bubble erase (no double-paint / black flash) */
        for (int t = 0; t < TRAP_COUNT; t++)
            draw_trap_slot_at(T_START_X + t * (T_W + T_GAP), OPP_TRAP_Y, 0, &opp_trap[t], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
        for (int z = 0; z < ZONE_COUNT; z++)
            draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), OPP_CREATURE_Y, 0, 0, &opp_cre[z], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
    }

    if (c.kind == CARD_CREATURE) {
        int slot = pick_center_outward_creature_slot(opp_cre);
        if (slot >= 0) {
            c.active = 1; c.gear_slot = -1; prepare_summoned_creature(&c);
            int tx = C_START_X + slot * (C_W + C_GAP);
            animate_card_float(opp_start_x, opp_start_y, tx, OPP_CREATURE_Y, C_W, C_H, &c, 1, bg_color, creature_col, glow_outer, glow_inner, 28);
            copy_card(&opp_cre[slot], &c);
            vsync();
            g_suppress_shield_oval = (opp_cre[slot].flags & FLAG_SHIELD) ? 1 : 0;
            draw_creature_slot_at(tx, OPP_CREATURE_Y, 0, 0, &opp_cre[slot], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
            g_suppress_shield_oval = 0;
            if (opp_cre[slot].flags & FLAG_SHIELD) animate_shield_summon_oval(tx + C_W / 2, OPP_CREATURE_Y + C_H / 2);
            if (opp_cre[slot].flags & FLAG_RUSH) animate_rush_wind_puff(tx + C_W / 2, OPP_CREATURE_Y + C_H / 2);
            if (opp_cre[slot].flags & FLAG_TAUNT) animate_taunt_angry_emoji(tx + C_W / 2, OPP_CREATURE_Y + C_H / 2);
            draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
            bgs_draw_current();
            wait_frames(10);
        } else (*ai_gy)++;
    } else if (c.kind == CARD_GEAR) {
        int ally = pick_aligned_ungeared_creature(opp_cre, SCREEN_W / 2, -1);
        int tslot = (ally >= 0) ? pick_corresponding_open_trap_slot(opp_trap, creature_center_x(ally)) : -1;
        if (ally >= 0 && tslot >= 0) {
            c.active = 1; c.exhausted = 0; c.gear_slot = (int8_t)ally;
            int ax = C_START_X + ally * (C_W + C_GAP), tx = T_START_X + tslot * (T_W + T_GAP);
            animate_card_float(opp_start_x, opp_start_y, ax, OPP_CREATURE_Y, C_W, C_H, &c, 0, bg_color, trap_col, glow_outer, glow_inner, 28);
            opp_cre[ally].gear_slot = (int8_t)tslot; opp_cre[ally].atk = clamp_stat_35(opp_cre[ally].atk + c.atk); opp_cre[ally].hp = clamp_stat_35(opp_cre[ally].hp + c.hp);
            vsync();
            draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[ally], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
            draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
            wait_frames(12);
            animate_card_float(ax, OPP_CREATURE_Y, tx, OPP_TRAP_Y, T_W, T_H, &c, 0, bg_color, trap_col, glow_outer, glow_inner, 24);
            copy_card(&opp_trap[tslot], &c);
            vsync();
            draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[ally], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
            draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[tslot], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
            bgs_draw_current();
            wait_frames(8);
        } else (*ai_gy)++;
    } else if (c.kind == CARD_SPELL && c.spell_effect == SPELL_CONT) {
        /* Continuous: stays on the field in the trap row, like the player's. */
        int tslot = pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2);
        if (tslot >= 0) {
            c.active = 1; c.exhausted = 0; c.gear_slot = -1;
            int tx = T_START_X + tslot * (T_W + T_GAP);
            animate_card_float(opp_start_x, opp_start_y, tx, OPP_TRAP_Y, T_W, T_H, &c, 0, bg_color, RGB15(6, 20, 31), glow_outer, glow_inner, 28);
            copy_card(&opp_trap[tslot], &c);
            vsync();
            draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[tslot], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
            draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
            bgs_draw_current();
            wait_frames(8);
        } else (*ai_gy)++;
    } else if (c.kind == CARD_SPELL) {
        /* AI spells originate at the opponent's upper-edge casting point, not center field. */
        int tx = opp_start_x, ty = 0;
        c.active = 1;
        vsync();
        draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
        for (int z = 0; z < ZONE_COUNT; z++) {
            int zx = C_START_X + z * (C_W + C_GAP);
            draw_creature_slot_at(zx, OPP_CREATURE_Y, 0, 0, &opp_cre[z], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
        }
        for (int t = 0; t < TRAP_COUNT; t++) {
            int ttx = T_START_X + t * (T_W + T_GAP);
            draw_trap_slot_at(ttx, OPP_TRAP_Y, 0, &opp_trap[t], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
        }
        if (c.spell_effect == SPELL_BLACKHOLE) {
            /* Board wipe: every card on the field, both sides. */
            animate_field_wipe_blackhole(&c, plr_cre, opp_cre, plr_trap, opp_trap, bg_color, creature_col, trap_col, glow_outer, glow_inner);
            for (int z = 0; z < ZONE_COUNT; z++) {
                if (opp_cre[z].active) { rec_add(&g_records.monsters_destroyed, 1); destroy_creature_and_gear(opp_cre, z, opp_trap, ai_gy); }
                if (plr_cre[z].active) { rec_add(&g_records.monsters_lost, 1); destroy_creature_and_gear(plr_cre, z, plr_trap, plr_gy); }
            }
            for (int t = 0; t < TRAP_COUNT; t++) {
                if (opp_trap[t].active) send_trap_to_graveyard(opp_trap, t, ai_gy);
                if (plr_trap[t].active) send_trap_to_graveyard(plr_trap, t, plr_gy);
            }
        } else if (c.spell_effect == SPELL_HEAL) {
            int heal_amt = (c.hp > 0) ? c.hp : 2;
            animate_regen_green_mist(tx + CARD_W / 2, ty + CARD_H / 2);
            if (c.atk > 0) {
                /* SINGLE HEAL: weakest ally only. PARTY HEAL has atk 0. */
                int weakest = -1;
                for (int z = 0; z < ZONE_COUNT; z++)
                    if (opp_cre[z].active && (weakest < 0 || opp_cre[z].hp < opp_cre[weakest].hp)) weakest = z;
                if (weakest >= 0) {
                    int h = opp_cre[weakest].hp + heal_amt; if (h > 35) h = 35; opp_cre[weakest].hp = (int8_t)h;
                    animate_regen_green_mist(creature_center_x(weakest), OPP_CREATURE_Y + C_H / 2);
                    vsync(); draw_creature_slot_at(C_START_X + weakest * (C_W + C_GAP), OPP_CREATURE_Y, 0, 0, &opp_cre[weakest], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                }
            } else {
                for (int z = 0; z < ZONE_COUNT; z++) if (opp_cre[z].active) {
                    int h = opp_cre[z].hp + heal_amt; if (h > 35) h = 35; opp_cre[z].hp = (int8_t)h;
                    int zx = C_START_X + z * (C_W + C_GAP);
                    animate_regen_green_mist(creature_center_x(z), OPP_CREATURE_Y + C_H / 2);
                    vsync(); draw_creature_slot_at(zx, OPP_CREATURE_Y, 0, 0, &opp_cre[z], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                }
            }
        } else if (c.spell_effect == SPELL_DIRECT) {
            int old = *plr_hp;
            rec_damage_taken(c.atk < old ? c.atk : old);
            *plr_hp -= c.atk; if (*plr_hp < 0) *plr_hp = 0;
            animate_direct_hp_attack(tx + CARD_W / 2, ty + CARD_H / 2, 0, old, *plr_hp, c.atk, bg_color);
        } else if (c.spell_effect == SPELL_FIREBOLT) {
            int t_cre = pick_taunt_or_aligned_creature(plr_cre, SCREEN_W / 2, -1);
            if (t_cre >= 0) {
                /* Spell-power volley: c.atk fireballs into the target.
                 * No target means no cast (selection guarantees one), and
                 * a firebolt never goes face. */
                animate_fireball_volley(tx + CARD_W / 2, ty + CARD_H / 2,
                                        creature_center_x(t_cre), PLR_CREATURE_Y + C_H / 2, c.atk);
                if (damage_creature_shield(&plr_cre[t_cre], c.atk))
                    animate_shield_shatter_dust(creature_center_x(t_cre), PLR_CREATURE_Y + C_H / 2);
                if (plr_cre[t_cre].active && plr_cre[t_cre].hp <= 0) { rec_add(&g_records.monsters_lost, 1); destroy_creature_and_gear(plr_cre, t_cre, plr_trap, plr_gy); }
            }
        }
        restore_rect_from_snapshot(tx - 4, ty - 4, CARD_W + 8, CARD_H + 8);
        restore_center_board(opp_cre, opp_trap, plr_cre, plr_trap, bg_color, creature_col, trap_col, glow_outer, glow_inner);
        (*ai_gy)++;
        vsync(); draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
        bgs_draw_current();
        wait_frames(8);
    } else {
        int tslot = pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2);
        if (tslot >= 0) {
            c.active = 1; c.exhausted = 0; c.gear_slot = -1;
            int tx = T_START_X + tslot * (T_W + T_GAP);
            /* Secret cards stay facedown for the complete hand-to-field flight. */
            animate_card_float_face_down(opp_start_x, opp_start_y, tx, OPP_TRAP_Y,
                                         T_W, T_H, bg_color, 28);
            copy_card(&opp_trap[tslot], &c);
            vsync();
            draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[tslot], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
            draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
            bgs_draw_current();
            wait_frames(8);
        } else (*ai_gy)++;
    }
    } /* end AI play loop */
    for (int t = 0; t < TRAP_COUNT; t++) {
        int tx = T_START_X + t * (T_W + T_GAP);
        draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[t], bg_color, trap_col, RGB15(1,2,4), glow_outer, glow_inner);
    }
    for (int z = 0; z < ZONE_COUNT; z++) {
        int zx = C_START_X + z * (C_W + C_GAP);
        draw_creature_slot_at(zx, OPP_CREATURE_Y, 0, 0, &opp_cre[z], bg_color, creature_col, RGB15(1,2,4), glow_outer, glow_inner);
    }
    bgs_draw_current();

    /* Combat phase */
    if (*plr_hp <= 0 || *ai_hp <= 0) return;
    {
        int plr_has_blockers = 0;
        for (int z = 0; z < ZONE_COUNT; z++) if (plr_cre[z].active) { plr_has_blockers = 1; break; }

        for (int attack_pass = 0; attack_pass < 3 && *plr_hp > 0 && *ai_hp > 0; attack_pass++) {
        if (!plr_has_blockers) {
            /* Empty board: smooth full-wave face attacks, no thought bubbles */
            for (int i = 0; i < ZONE_COUNT; i++) {
                if (!opp_cre[i].active || opp_cre[i].exhausted) continue;
                consume_creature_attack(&opp_cre[i]);
                int ax = C_START_X + i * (C_W + C_GAP);
                vsync();
                draw_creature_slot_at(ax, OPP_CREATURE_Y, 1, 1, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                if (!resolve_secret_on_attack(plr_trap, PLR_TRAP_Y, plr_gy, plr_hp, plr_cre,
                                              opp_cre, i, OPP_CREATURE_Y, opp_trap, ai_gy,
                                              bg_color, trap_col, glow_outer, glow_inner)) {
                    vsync();
                    draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                    draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
                    continue;
                }
                int old = *plr_hp;
                rec_damage_taken(opp_cre[i].atk < old ? opp_cre[i].atk : old);
                *plr_hp -= opp_cre[i].atk; if (*plr_hp < 0) *plr_hp = 0;
                animate_direct_hp_attack(ax + C_W / 2, OPP_CREATURE_Y + C_H / 2, 0, old, *plr_hp, opp_cre[i].atk, bg_color);
                vsync();
                draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
                wait_frames(4);
                if (*plr_hp <= 0) break;
            }
        } else {
            /* Player has minions: respect taunt / targeting rules */
            for (int i = 0; i < ZONE_COUNT; i++) {
                if (!opp_cre[i].active || opp_cre[i].exhausted) continue;
                consume_creature_attack(&opp_cre[i]);
                int ax = C_START_X + i * (C_W + C_GAP);
                vsync(); draw_creature_slot_at(ax, OPP_CREATURE_Y, 1, 1, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                wait_frames(8);
                int has_taunt = (pick_leftmost_taunt_creature(plr_cre) >= 0);
                int total_ai_atk = 0;
                for (int tz = 0; tz < ZONE_COUNT; tz++) if (opp_cre[tz].active) total_ai_atk += opp_cre[tz].atk;
                int target = -1;
                if (g_duel_difficulty == DIFF_EASY) {
                    target = pick_taunt_or_aligned_creature(plr_cre, creature_center_x(i), -1);
                } else if (g_duel_difficulty == DIFF_MEDIUM) {
                    target = has_taunt ? pick_taunt_or_aligned_creature(plr_cre, creature_center_x(i), -1) : -1;
                } else if (g_duel_difficulty == DIFF_HARD) {
                    if (has_taunt) target = pick_taunt_or_aligned_creature(plr_cre, creature_center_x(i), -1);
                    else if (total_ai_atk >= *plr_hp) target = -1; /* lethal: go face */
                    else target = pick_taunt_or_aligned_creature(plr_cre, creature_center_x(i), -1);
                } else { /* DIFF_NIGHTMARE */
                    target = has_taunt ? pick_taunt_or_aligned_creature(plr_cre, creature_center_x(i), -1) : -1;
                }
                if (target >= 0 && !resolve_secret_on_attack(plr_trap, PLR_TRAP_Y, plr_gy, plr_hp, plr_cre,
                                                             opp_cre, i, OPP_CREATURE_Y, opp_trap, ai_gy,
                                                             bg_color, trap_col, glow_outer, glow_inner)) {
                    vsync();
                    draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), PLR_CREATURE_Y, 0, 0, &plr_cre[target], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                    draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                    draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
                    continue;
                }
                if (target >= 0 && plr_cre[target].active) {
                    int px = C_START_X + target * (C_W + C_GAP);
                    /* Diagonal slashes in, defender's diagonal slashes back. */
                    animate_creature_attack_hit(ax + C_W / 2, OPP_CREATURE_Y + C_H / 2,
                                                creature_center_x(target), PLR_CREATURE_Y + C_H / 2,
                                                opp_cre[i].atk);
                    animate_creature_attack_hit(creature_center_x(target), PLR_CREATURE_Y + C_H / 2,
                                                ax + C_W / 2, OPP_CREATURE_Y + C_H / 2,
                                                plr_cre[target].atk);
                    {
                        int atk_dmg = opp_cre[i].atk, def_dmg = plr_cre[target].atk;
                        if (damage_creature_shield(&plr_cre[target], atk_dmg))
                            animate_shield_shatter_dust(creature_center_x(target), PLR_CREATURE_Y + C_H / 2);
                        if (damage_creature_shield(&opp_cre[i], def_dmg))
                            animate_shield_shatter_dust(ax + C_W / 2, OPP_CREATURE_Y + C_H / 2);
                    }
                    if (plr_cre[target].active && plr_cre[target].hp <= 0) { rec_add(&g_records.monsters_lost, 1); destroy_creature_and_gear(plr_cre, target, plr_trap, plr_gy); }
                    if (opp_cre[i].active && opp_cre[i].hp <= 0) { rec_add(&g_records.monsters_destroyed, 1); destroy_creature_and_gear(opp_cre, i, opp_trap, ai_gy); }
                    vsync();
                    draw_creature_slot_at(px, PLR_CREATURE_Y, 0, 0, &plr_cre[target], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                    draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                    draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
                    wait_frames(11);
                } else {
                    if (!resolve_secret_on_attack(plr_trap, PLR_TRAP_Y, plr_gy, plr_hp, plr_cre,
                                                  opp_cre, i, OPP_CREATURE_Y, opp_trap, ai_gy,
                                                  bg_color, trap_col, glow_outer, glow_inner)) {
                        vsync();
                        draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                        draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
                        continue;
                    }
                    int old = *plr_hp;
                    rec_damage_taken(opp_cre[i].atk < old ? opp_cre[i].atk : old);
                    *plr_hp -= opp_cre[i].atk; if (*plr_hp < 0) *plr_hp = 0;
                    animate_direct_hp_attack(ax + C_W / 2, OPP_CREATURE_Y + C_H / 2, 0, old, *plr_hp, opp_cre[i].atk, bg_color);
                    vsync();
                    draw_creature_slot_at(ax, OPP_CREATURE_Y, 0, 0, &opp_cre[i], bg_color, creature_col, RGB15(0,0,0), glow_outer, glow_inner);
                    draw_hp_hud(*plr_hp, *ai_hp, *plr_gy, *ai_gy, PHASE_AI_TURN, bg_color);
                    wait_frames(8);
                    if (*plr_hp <= 0) break;
                }
            }
        }
        }
    }
    reset_creature_exhaustion(opp_cre);
}

static void draw_prismatic_card_back(int art_x, int art_y, int art_w, int art_h) {
    uint16_t bg_brown = RGB15(7, 4, 2);
    uint16_t gold_hi  = RGB15(31, 27, 10);
    uint16_t gold_mid = RGB15(24, 18, 4);
    uint16_t gold_dk  = RGB15(12, 8, 2);
    static const uint16_t spiral_pal[6] = {
        RGB15(31, 30, 18), RGB15(31, 18, 4), RGB15(29, 7, 6),
        RGB15(4, 26, 28),  RGB15(14, 31, 18), RGB15(24, 12, 31)
    };
    /* Base leather-bronze back */
    fill_rect(art_x, art_y, art_w, art_h, bg_brown);
    /* Ornate double gold frame */
    draw_rect_outline(art_x, art_y, art_w, art_h, gold_mid);
    draw_rect_outline(art_x + 2, art_y + 2, art_w - 4, art_h - 4, gold_hi);
    draw_rect_outline(art_x + 5, art_y + 5, art_w - 10, art_h - 10, gold_dk);
    draw_rect_outline(art_x + 6, art_y + 6, art_w - 12, art_h - 12, gold_mid);
    /* Corner flourishes */
    int cx_pts[4] = { art_x + 8, art_x + art_w - 14, art_x + 8, art_x + art_w - 14 };
    int cy_pts[4] = { art_y + 8, art_y + 8, art_y + art_h - 14, art_y + art_h - 14 };
    for (int i = 0; i < 4; i++) {
        draw_rect_outline(cx_pts[i], cy_pts[i], 6, 6, gold_hi);
        fill_rect(cx_pts[i] + 2, cy_pts[i] + 2, 2, 2, gold_mid);
    }
    /* Central prismatic spiral vortex */
    int ox = art_x + art_w / 2;
    int oy = art_y + art_h / 2;
    for (int arm = 0; arm < 6; arm++) {
        uint16_t col = spiral_pal[arm];
        int base_a = arm * 60;
        for (int step = 0; step < 26; step++) {
            int r = 2 + step;
            int ang = (base_a + step * 11) % 360;
            /* Fast quadrant approximation for smooth spiral arm */
            int quad = ang / 90;
            int sub = ang % 90;
            int s_val = sub;
            int c_val = 90 - sub;
            int dx = 0, dy = 0;
            if (quad == 0) { dx = (r * c_val) / 90; dy = (r * s_val) / 90; }
            else if (quad == 1) { dx = -(r * s_val) / 90; dy = (r * c_val) / 90; }
            else if (quad == 2) { dx = -(r * c_val) / 90; dy = -(r * s_val) / 90; }
            else { dx = (r * s_val) / 90; dy = -(r * c_val) / 90; }
            int px = ox + dx;
            int py = oy + dy;
            if (px > art_x + 7 && px < art_x + art_w - 8 && py > art_y + 7 && py < art_y + art_h - 8) {
                VRAM[py * SCREEN_W + px] = col;
                if (step < 16) {
                    VRAM[py * SCREEN_W + (px + 1)] = (step < 7) ? RGB15(31, 31, 24) : col;
                    VRAM[(py + 1) * SCREEN_W + px] = dim_rgb15(col, 1);
                }
            }
        }
    }
    /* Glowing core */
    for (int dy = -3; dy <= 3; dy++) {
        for (int dx = -3; dx <= 3; dx++) {
            if (dx * dx + dy * dy <= 9) {
                VRAM[(oy + dy) * SCREEN_W + (ox + dx)] = (dx * dx + dy * dy <= 4) ? 0x7FFF : RGB15(31, 28, 12);
            }
        }
    }
}
#define MANA_COIN_ART_W 112
#define MANA_COIN_ART_H 148
static const uint16_t k_mana_coin_art[MANA_COIN_ART_W * MANA_COIN_ART_H] = {
    0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x2003,0x2404,0x2824,0x2824,0x2404,0x2003,0x1C03,0x1C03,0x2003,0x2423,0x2424,0x2424,0x2424,0x2424,0x2824,0x2824,0x2825,0x2824,0x2824,0x2424,0x2425,0x2424,0x2424,0x2424,0x2425,0x2425,0x2425,0x2425,0x2824,0x2424,0x2424,0x2425,0x2425,0x2424,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2404,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2404,0x2404,0x2003,0x2003,0x2003,0x2023,0x2004,0x2024,0x2024,0x2424,0x2424,0x2824,0x2825,0x2424,0x2004,0x2004,0x2004,0x2404,0x2024,0x2024,0x2023,0x2424,0x2024,0x2424,0x2424,
    0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x2003,0x2404,0x2824,0x2824,0x2404,0x2003,0x1C03,0x2003,0x2404,0x2424,0x2424,0x2424,0x2824,0x2824,0x2824,0x2825,0x2C25,0x2825,0x2825,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2825,0x2825,0x2824,0x2424,0x2424,0x2424,0x2424,0x2424,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2424,0x2424,0x2824,0x2825,0x2424,0x2424,0x2424,0x2424,0x2404,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2003,0x2003,0x2024,0x2424,0x2424,0x2404,0x2424,0x2424,0x2825,0x2825,0x2424,0x2004,0x2004,0x2404,0x2404,0x2404,0x2004,0x2004,0x2404,0x2424,0x2424,0x2404,
    0x1C03,0x1C23,0x1C23,0x1C03,0x1C03,0x1C03,0x1C03,0x2003,0x2403,0x2824,0x2825,0x2825,0x2824,0x2404,0x2004,0x2404,0x2404,0x2824,0x2824,0x2825,0x2824,0x2825,0x2825,0x2C25,0x2C25,0x2825,0x2824,0x2424,0x2424,0x2424,0x2824,0x2825,0x2824,0x2825,0x2424,0x2424,0x2425,0x2424,0x2424,0x2424,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2C26,0x3026,0x3025,0x3025,0x3026,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2824,0x2825,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2424,0x2424,0x2404,0x2424,0x2424,0x2424,0x2424,0x2424,0x2404,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2824,0x2824,0x2825,0x2424,0x2004,0x2004,0x2024,0x2404,0x2424,0x2424,0x2024,0x2024,0x2404,0x2404,0x2404,0x2404,
    0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C03,0x1C03,0x1C03,0x2003,0x2404,0x2825,0x2C25,0x2C25,0x2825,0x2424,0x2424,0x2824,0x2824,0x2824,0x2825,0x2825,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2824,0x2824,0x2424,0x2825,0x2825,0x2825,0x2824,0x2424,0x2824,0x2824,0x2825,0x2825,0x2824,0x2424,0x2424,0x2424,0x2424,0x2825,0x2825,0x2C25,0x2C26,0x2C26,0x3026,0x3026,0x3026,0x3026,0x3025,0x3025,0x3025,0x2C26,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2824,0x2825,0x2424,0x2824,0x2825,0x2824,0x2424,0x2424,0x2824,0x2424,0x2424,0x2424,0x2424,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2824,0x2824,0x2824,0x2825,0x2424,0x2004,0x2404,0x2404,0x2424,0x2424,0x2424,0x2424,0x2024,0x2004,0x2404,0x2404,0x2404,
    0x1C23,0x1C03,0x1C03,0x1C23,0x1C03,0x1C03,0x1C03,0x1C03,0x2003,0x2003,0x2824,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2824,0x2824,0x2824,0x2825,0x2825,0x2C25,0x2825,0x2825,0x2824,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2424,0x2824,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x3427,0x2C26,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x2C26,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2824,0x2824,0x2824,0x2824,0x2824,0x2424,0x2824,0x2824,0x2824,0x2824,0x2424,0x2424,0x2824,0x2824,0x2825,0x2425,0x2824,0x2824,0x2424,0x2424,0x2424,0x2424,0x2424,0x2825,0x2824,0x2424,0x2424,0x2824,0x2824,0x2825,0x2424,0x2004,0x2424,0x2404,0x2404,0x2424,0x2424,0x2024,0x2024,0x2024,0x2404,0x2424,0x2424,0x2424,
    0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x2003,0x2424,0x2825,0x2C26,0x3026,0x2C26,0x2C25,0x2825,0x2825,0x2824,0x2825,0x2C25,0x2C26,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2824,0x2825,0x2825,0x2825,0x3026,0x3026,0x3026,0x3026,0x2C26,0x2C26,0x2C26,0x2C26,0x2C26,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x2C25,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2C25,0x2825,0x2825,0x2824,0x2824,0x2824,0x2824,0x2825,0x2824,0x2424,0x2424,0x2825,0x2824,0x2424,0x2424,0x2424,0x2824,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2424,0x2424,0x2825,0x2825,0x2825,0x2424,0x2424,0x2824,0x2824,0x2825,0x2424,0x2004,0x2404,0x2404,0x2404,0x2404,0x2424,0x2024,0x2024,0x2024,0x2424,0x2424,0x2404,0x2424,
    0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x2004,0x2424,0x2825,0x2C25,0x3026,0x3026,0x2C26,0x2C25,0x2825,0x2825,0x2825,0x2C26,0x2825,0x2824,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C26,0x3026,0x3026,0x3026,0x3026,0x2C26,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3426,0x3426,0x3426,0x3026,0x3026,0x3026,0x3026,0x3025,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2824,0x2825,0x2825,0x2824,0x2824,0x2825,0x2424,0x2425,0x2425,0x2424,0x2425,0x2824,0x2424,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2424,0x2825,0x2C25,0x2C25,0x2825,0x2424,0x2424,0x2824,0x2825,0x2824,0x2424,0x2404,0x2424,0x2424,0x2424,0x2424,0x2424,0x2404,0x2004,0x2024,0x2424,0x2424,0x2024,0x2404,
    0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x2003,0x2404,0x2824,0x2825,0x2C25,0x3026,0x3026,0x3026,0x2C25,0x2C25,0x2C26,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C26,0x2C26,0x3026,0x3046,0x3447,0x3047,0x3026,0x3026,0x3026,0x3026,0x3026,0x3026,0x3426,0x3426,0x3026,0x3026,0x3426,0x3426,0x3426,0x3426,0x3426,0x3026,0x3026,0x3026,0x3026,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2824,0x2824,0x2424,0x2424,0x2424,0x2824,0x2824,0x2824,0x2825,0x2825,0x2824,0x2825,0x2825,0x2C25,0x2825,0x2825,0x2824,0x2424,0x2824,0x2825,0x2C25,0x2C25,0x2825,0x2424,0x2424,0x2424,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2404,0x2404,0x2404,0x2024,0x2024,0x2024,0x2024,0x2023,
    0x1C03,0x1C03,0x1C03,0x2004,0x2004,0x2004,0x2004,0x2003,0x2003,0x2003,0x2404,0x2424,0x2424,0x2824,0x2C25,0x3026,0x3046,0x3026,0x3046,0x2C46,0x2C26,0x2C26,0x2845,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C26,0x2C26,0x3046,0x3046,0x3046,0x3447,0x3447,0x3047,0x3046,0x3026,0x3026,0x3426,0x3426,0x3427,0x3427,0x3426,0x3426,0x3426,0x3426,0x3426,0x3427,0x3447,0x3426,0x3426,0x3026,0x3026,0x3026,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2824,0x2824,0x2825,0x2824,0x2824,0x2825,0x2825,0x2825,0x2824,0x2424,0x2424,0x2424,0x2824,0x2825,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2424,0x2825,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2824,0x2424,0x2424,0x2424,0x2024,0x2024,0x2024,0x2024,0x2004,0x2003,0x2003,
    0x2004,0x2004,0x2024,0x2024,0x2424,0x2024,0x2023,0x2023,0x2004,0x2003,0x2003,0x2424,0x2424,0x2824,0x2825,0x3026,0x3426,0x3446,0x3046,0x3046,0x2C25,0x2C26,0x2C46,0x2C46,0x2C45,0x2C46,0x2C26,0x2C26,0x2C26,0x2C26,0x2C26,0x3046,0x3046,0x3046,0x3047,0x3047,0x3447,0x3447,0x3447,0x3447,0x3427,0x3446,0x3427,0x3427,0x3427,0x3427,0x3427,0x3427,0x3426,0x3426,0x3426,0x3427,0x3447,0x3426,0x3426,0x3426,0x3026,0x3026,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2824,0x2824,0x2424,0x2424,0x2824,0x2824,0x2824,0x2824,0x2824,0x2825,0x2825,0x2825,0x2824,0x2824,0x2824,0x2824,0x2424,0x2424,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2424,0x2825,0x2825,0x2824,0x2424,0x2424,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2024,0x2024,
    0x2004,0x2024,0x2024,0x2424,0x2424,0x2424,0x2023,0x2023,0x2023,0x2023,0x2023,0x2424,0x2424,0x2825,0x2C25,0x3026,0x3447,0x3447,0x3047,0x3046,0x2C46,0x2C46,0x3046,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C26,0x3046,0x3046,0x3046,0x3046,0x3047,0x3047,0x3047,0x3447,0x3447,0x3447,0x3447,0x3447,0x3447,0x3427,0x3827,0x3827,0x3427,0x3427,0x3426,0x3426,0x3426,0x3426,0x3426,0x3427,0x3446,0x3426,0x3026,0x3026,0x3026,0x2C25,0x2C25,0x2C25,0x2C25,0x2C26,0x2825,0x2424,0x2424,0x2824,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2824,0x2824,0x2824,0x2825,0x2824,0x2824,0x2824,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C26,0x2C26,0x2C25,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,
    0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2023,0x2023,0x2424,0x2024,0x2023,0x2424,0x2424,0x2825,0x3026,0x3046,0x3046,0x3047,0x3046,0x3046,0x3046,0x3046,0x3047,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x3046,0x3047,0x3047,0x3047,0x3447,0x3447,0x3827,0x3827,0x3447,0x3447,0x3447,0x3847,0x3827,0x3827,0x3827,0x3427,0x3426,0x3827,0x3426,0x3426,0x3426,0x3426,0x3447,0x3447,0x3447,0x3446,0x3026,0x3026,0x3026,0x3026,0x3026,0x2C26,0x2C26,0x2825,0x2424,0x2424,0x2C25,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2C45,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2C26,0x2C26,0x2825,0x2825,0x2825,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2425,0x2424,0x2424,0x2424,0x2424,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,
    0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2824,0x2825,0x2C46,0x3046,0x3046,0x3046,0x3046,0x3046,0x3047,0x3067,0x3067,0x3067,0x3066,0x2C46,0x2C46,0x2C46,0x3046,0x3046,0x3046,0x3047,0x3447,0x3447,0x3427,0x3C28,0x3C28,0x3C28,0x3827,0x3847,0x3847,0x3827,0x4469,0x486A,0x3827,0x3827,0x3827,0x3827,0x3827,0x3426,0x3427,0x3427,0x3427,0x3447,0x3446,0x3046,0x3046,0x3046,0x2C26,0x3046,0x3046,0x3046,0x3046,0x2825,0x2825,0x2825,0x2C45,0x3046,0x3066,0x3066,0x2C66,0x3066,0x3046,0x2C46,0x3046,0x3046,0x3046,0x2C46,0x2C25,0x2C26,0x2C26,0x2C26,0x2C25,0x2C25,0x2C25,0x2C26,0x2C46,0x2C26,0x2C25,0x2824,0x2825,0x2C25,0x2C26,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2424,0x2424,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2024,0x2024,
    0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2824,0x2845,0x2C45,0x3046,0x3046,0x3046,0x3046,0x3447,0x3467,0x3467,0x3467,0x3067,0x3066,0x3046,0x3046,0x3046,0x3046,0x3026,0x3026,0x3026,0x3447,0x3447,0x3827,0x4028,0x5C2E,0x4029,0x3C27,0x3847,0x3847,0x3847,0x4048,0x4869,0x3C27,0x3827,0x3827,0x3827,0x3827,0x3827,0x3427,0x3427,0x3427,0x3447,0x3446,0x3046,0x3046,0x3046,0x3026,0x3046,0x3046,0x3046,0x3046,0x2C26,0x2C46,0x2C45,0x2C46,0x3046,0x3067,0x3067,0x3067,0x3066,0x2C46,0x2C46,0x2C46,0x2C46,0x3046,0x3046,0x2C46,0x2C46,0x2C26,0x2C26,0x2C25,0x2C25,0x2C25,0x2C46,0x2C25,0x2825,0x2824,0x2C25,0x2C25,0x2C26,0x2C46,0x2C25,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,
    0x2424,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2825,0x2825,0x2825,0x2424,0x2424,0x2825,0x2845,0x2845,0x2C45,0x3046,0x3046,0x3046,0x3046,0x3467,0x3468,0x3468,0x3468,0x3467,0x3067,0x3047,0x3046,0x3046,0x3046,0x3047,0x3046,0x3027,0x3027,0x3427,0x3828,0x3C28,0x4C2A,0x4028,0x3C48,0x3847,0x3847,0x3847,0x3827,0x3C27,0x3C27,0x3827,0x3827,0x3C27,0x3827,0x3827,0x3827,0x3827,0x3827,0x3427,0x3026,0x3446,0x3047,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x2C46,0x2C45,0x2C45,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2845,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C26,0x2C46,0x2C25,0x2825,0x2824,0x2824,0x2825,0x2825,0x2C25,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2424,0x2424,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,
    0x2424,0x2424,0x2425,0x2425,0x2424,0x2424,0x2825,0x2845,0x2845,0x2845,0x2825,0x2425,0x2845,0x2845,0x2845,0x2C45,0x3066,0x3046,0x3046,0x3447,0x3868,0x3888,0x3868,0x3468,0x3468,0x3467,0x3447,0x3447,0x3447,0x3447,0x3047,0x3447,0x3447,0x3447,0x3427,0x3827,0x3828,0x3827,0x3C28,0x3C28,0x3847,0x3847,0x3847,0x3C47,0x3C28,0x3C28,0x3C27,0x3C28,0x3C28,0x3C28,0x3827,0x3827,0x3827,0x3427,0x3426,0x3026,0x3446,0x3047,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x2C46,0x2C46,0x2C46,0x2C46,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2425,0x2425,0x2425,0x2825,0x2845,0x2C46,0x2C46,0x2C46,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C25,0x2C46,0x2C46,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2824,0x2824,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,
    0x2425,0x2425,0x2425,0x2425,0x2425,0x2825,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2C66,0x2C66,0x3066,0x3066,0x3487,0x3488,0x3488,0x3888,0x3868,0x3468,0x3467,0x3467,0x3467,0x3467,0x3468,0x3447,0x3447,0x3447,0x3447,0x3447,0x3447,0x3828,0x3C28,0x3827,0x3847,0x3847,0x3847,0x3827,0x3C28,0x3C28,0x3C28,0x3C28,0x3C28,0x3C28,0x3C28,0x3827,0x3827,0x3827,0x3427,0x3426,0x3026,0x3447,0x3047,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2825,0x2845,0x2825,0x2425,0x2425,0x2425,0x2424,0x2425,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C45,0x3046,0x3046,0x2C46,0x2C46,0x2C26,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,
    0x2825,0x2425,0x2425,0x2425,0x2825,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2845,0x2C66,0x3066,0x3086,0x3066,0x3087,0x34A7,0x34A8,0x38A9,0x3889,0x3889,0x3869,0x3468,0x3467,0x3467,0x3468,0x3468,0x3C69,0x3848,0x3447,0x3447,0x3447,0x3447,0x3427,0x3827,0x3427,0x3427,0x3427,0x3827,0x3827,0x3828,0x3C48,0x3C28,0x3C28,0x4048,0x3C28,0x3C27,0x3C28,0x3827,0x3827,0x3427,0x3426,0x3046,0x3047,0x3047,0x3047,0x3046,0x3868,0x3C68,0x3046,0x3046,0x3067,0x3067,0x3046,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2824,0x2844,0x2824,0x2425,0x2425,0x2424,0x2424,0x2424,0x2424,0x2825,0x2825,0x2825,0x2825,0x2825,0x2845,0x2C45,0x2C46,0x3046,0x3047,0x3047,0x3047,0x3046,0x2C46,0x2C26,0x2C26,0x2C26,0x2C26,0x2C26,0x2C26,0x2C26,0x2C25,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2425,0x2425,0x2425,
    0x2825,0x2825,0x2825,0x2825,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2846,0x2845,0x2845,0x2845,0x2C66,0x2C66,0x3087,0x3087,0x3087,0x3087,0x3488,0x388A,0x38AA,0x38AA,0x38AA,0x38AB,0x348B,0x3469,0x3468,0x3468,0x3868,0x3889,0x3869,0x3448,0x3448,0x3448,0x3C48,0x3849,0x3447,0x3427,0x3827,0x3827,0x3827,0x3827,0x3828,0x3828,0x3828,0x3C28,0x3C28,0x3C28,0x3C28,0x3828,0x3827,0x3827,0x3427,0x3426,0x3046,0x3046,0x3047,0x3447,0x3047,0x3447,0x3867,0x3047,0x3046,0x3046,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2845,0x2844,0x2824,0x2825,0x2424,0x2825,0x2845,0x2845,0x2845,0x2C45,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x3047,0x3047,0x3047,0x3047,0x3047,0x3046,0x3046,0x3046,0x3046,0x3026,0x3026,0x3026,0x2C26,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2424,0x2425,0x2425,
    0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2C66,0x3067,0x3087,0x3087,0x3087,0x30A7,0x34A8,0x408B,0x3CAB,0x3CCB,0x38CC,0x38CD,0x388E,0x388C,0x386A,0x3869,0x3888,0x3889,0x388B,0x386C,0x3849,0x3848,0x3C48,0x406E,0x3849,0x3827,0x3848,0x3827,0x3827,0x3827,0x3828,0x3827,0x3827,0x3827,0x3827,0x3827,0x3828,0x3827,0x3827,0x3827,0x3447,0x3426,0x3046,0x3046,0x3046,0x3447,0x3447,0x3047,0x3047,0x3046,0x3046,0x2C46,0x2C46,0x2C46,0x2C66,0x3066,0x2C66,0x2C46,0x2C46,0x2C46,0x2C45,0x2C45,0x2C46,0x2C46,0x2C66,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3046,0x3046,0x3046,0x2C46,0x2C46,0x3046,0x3047,0x3047,0x3047,0x3047,0x3047,0x3047,0x3047,0x3047,0x3047,0x3026,0x3026,0x2C26,0x2C26,0x2825,0x2825,0x2825,0x2825,0x2425,0x2425,0x2425,0x2425,
    0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2845,0x2845,0x2845,0x2846,0x2866,0x2C66,0x2C66,0x2C66,0x3087,0x30A7,0x30A7,0x34A7,0x34A7,0x34A7,0x40AA,0x44AD,0x40CC,0x3CCC,0x38EE,0x38D0,0x388F,0x388D,0x388B,0x3889,0x3C89,0x3CAA,0x3C8C,0x386A,0x3848,0x3848,0x3848,0x3847,0x3848,0x3848,0x3847,0x3C28,0x3848,0x3828,0x3847,0x3848,0x3827,0x3427,0x3427,0x3827,0x3827,0x3827,0x3447,0x3447,0x3446,0x3046,0x3046,0x3046,0x3047,0x3067,0x3047,0x3046,0x2C45,0x3046,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3047,0x3047,0x3047,0x3047,0x3067,0x3067,0x3047,0x3047,0x3047,0x3046,0x3046,0x2C46,0x2C46,0x2C46,0x2846,0x2845,0x2825,0x2425,0x2425,0x2425,0x2425,0x2425,
    0x2C46,0x2C46,0x2C46,0x2846,0x2846,0x2845,0x2845,0x2845,0x2845,0x2866,0x2C66,0x2C87,0x2C87,0x2C66,0x3087,0x30A7,0x34A7,0x34A7,0x34A7,0x38C8,0x3CC9,0x44AD,0x44CE,0x3CCD,0x3530,0x3530,0x38D0,0x3CAF,0x3C8C,0x388B,0x3C8A,0x3CA9,0x40C9,0x3CAC,0x3C69,0x3848,0x3847,0x3848,0x3848,0x3848,0x3848,0x3C49,0x3847,0x3848,0x3848,0x3848,0x3848,0x3847,0x3447,0x3427,0x3847,0x3427,0x3447,0x3447,0x3446,0x3046,0x3046,0x3046,0x3047,0x3047,0x3046,0x3046,0x3066,0x3468,0x3488,0x3088,0x3488,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3068,0x3068,0x3068,0x3068,0x3468,0x3468,0x3067,0x3468,0x3067,0x3067,0x3047,0x3047,0x3047,0x3047,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2846,0x2846,0x2825,0x2845,0x2825,0x2425,0x2825,
    0x2845,0x2845,0x2845,0x2C46,0x2C45,0x2C45,0x2C66,0x2C66,0x2C66,0x2C66,0x2C87,0x3087,0x2C88,0x2C87,0x30A7,0x34A8,0x34C8,0x38C8,0x38C8,0x3CC8,0x40E9,0x44CC,0x48CE,0x40ED,0x390E,0x352E,0x3531,0x3513,0x3CB0,0x3C8D,0x3C8B,0x3CAA,0x40C9,0x44EB,0x40AC,0x3C6A,0x3C68,0x3C69,0x3868,0x3868,0x3848,0x3848,0x386B,0x3848,0x3868,0x3868,0x3868,0x3868,0x3848,0x3848,0x3847,0x3447,0x3447,0x3447,0x3447,0x3447,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3468,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3068,0x3068,0x3468,0x3468,0x3468,0x3468,0x3468,0x3468,0x3067,0x3067,0x3047,0x3047,0x2C47,0x2C46,0x2C46,0x2C46,0x2846,0x2846,0x2846,0x2846,0x2846,0x2445,0x2845,0x2825,0x2825,0x2825,
    0x2846,0x2846,0x2845,0x2C45,0x2C46,0x2C66,0x2C66,0x2C66,0x2C86,0x2C87,0x30A8,0x30A8,0x30A9,0x2CA8,0x30A8,0x34A8,0x38C8,0x38C8,0x3CC8,0x40E9,0x44EA,0x490B,0x4D0C,0x512C,0x4D6C,0x3D8F,0x39B1,0x31D4,0x3576,0x3CB3,0x4090,0x488E,0x4CAD,0x50CB,0x4CED,0x48CF,0x488D,0x3C6A,0x3869,0x3869,0x3C69,0x3C68,0x3C8D,0x386A,0x3868,0x3868,0x3868,0x3868,0x406C,0x3C6A,0x3447,0x3447,0x3448,0x3447,0x3868,0x3467,0x3467,0x3867,0x3867,0x3467,0x3067,0x3068,0x3488,0x3488,0x3088,0x3087,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3068,0x3068,0x3068,0x3068,0x3468,0x3068,0x3068,0x3067,0x2C67,0x2C46,0x2C46,0x2C46,0x2C67,0x2866,0x2866,0x2846,0x2846,0x2446,0x2445,0x2445,0x2845,0x2846,0x2425,0x2845,
    0x2C46,0x2C46,0x2C46,0x2C46,0x2C66,0x2C67,0x2C87,0x2C87,0x2C87,0x30A8,0x30A9,0x30A9,0x30C9,0x30C9,0x30C9,0x34C9,0x38C9,0x3CC9,0x44C9,0x4909,0x4D2A,0x512B,0x552C,0x5D6C,0x5D8A,0x520C,0x4630,0x3A54,0x3257,0x3598,0x44D5,0x48B3,0x4CB1,0x50AF,0x5CCE,0x5950,0x5115,0x448D,0x3C8A,0x3C8A,0x388A,0x388A,0x3889,0x3CA9,0x3888,0x3868,0x3868,0x3C6A,0x3C6A,0x3868,0x3868,0x3868,0x3868,0x3868,0x3868,0x3C67,0x4068,0x4448,0x4468,0x3867,0x3468,0x3468,0x3488,0x3488,0x3068,0x3468,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3488,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x3089,0x3089,0x3088,0x3088,0x3088,0x3088,0x3068,0x3068,0x3068,0x3068,0x3067,0x2C67,0x2C66,0x2846,0x2846,0x2846,0x2C46,0x2846,0x2846,0x2846,0x2446,0x2445,0x2445,0x2445,0x2445,0x2845,0x2425,0x2846,
    0x2C46,0x2C46,0x2C46,0x2C66,0x2C67,0x2C87,0x2C88,0x30A7,0x30A8,0x30C8,0x3D08,0x410A,0x34C9,0x34E9,0x3509,0x350A,0x38EB,0x40EB,0x48EB,0x4D2A,0x4D69,0x516A,0x594B,0x616D,0x65AB,0x6229,0x566D,0x4672,0x3676,0x32B9,0x3DB7,0x44F5,0x4CD4,0x50B3,0x6530,0x698E,0x51B2,0x48D0,0x408B,0x3CAA,0x3CAB,0x3CAB,0x3CAB,0x3CA9,0x3CA8,0x3C89,0x3889,0x3868,0x3868,0x3868,0x3C68,0x3868,0x3868,0x3868,0x4069,0x486A,0x5069,0x60CC,0x4C69,0x3868,0x3488,0x3488,0x3488,0x3488,0x3088,0x3888,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x30A8,0x30A8,0x30A9,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3068,0x2C68,0x3068,0x2C68,0x2C67,0x2866,0x2846,0x2846,0x2C46,0x2C46,0x2846,0x2866,0x2846,0x2846,0x2446,0x2446,0x2445,0x2446,0x2445,0x2846,0x2846,
    0x2C46,0x2C46,0x2C46,0x2C67,0x2C87,0x3088,0x30A8,0x30A9,0x30C9,0x30C8,0x51EA,0x65B0,0x38AA,0x38CA,0x3D09,0x3D2A,0x414B,0x412D,0x490C,0x512C,0x516A,0x51A9,0x59AB,0x5D8C,0x658C,0x6609,0x5E6A,0x4EB0,0x3EB4,0x32B8,0x3EF9,0x4E17,0x4936,0x5116,0x5CF4,0x6512,0x61AF,0x5193,0x448E,0x40AC,0x40AC,0x40CC,0x44CC,0x44AB,0x3CAB,0x3CAB,0x40AB,0x3CAB,0x3869,0x3C69,0x3C89,0x3C89,0x3C89,0x3888,0x4089,0x486A,0x5089,0x58AA,0x4869,0x3C88,0x3488,0x3488,0x3488,0x3488,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A9,0x30A8,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x30A9,0x34A9,0x30A9,0x3089,0x3088,0x3088,0x3088,0x3088,0x3088,0x2C87,0x2C87,0x2C67,0x2C67,0x2C67,0x2846,0x2445,0x2846,0x2C46,0x2846,0x2846,0x2846,0x2846,0x2446,0x2846,0x2446,0x2446,0x2445,0x2846,0x2846,0x2866,
    0x2C67,0x2C67,0x2C67,0x2C87,0x3088,0x30A8,0x30A9,0x30C9,0x30C9,0x30E9,0x3929,0x3D0B,0x3CCB,0x3CEB,0x410A,0x412A,0x456A,0x456C,0x494E,0x4D2D,0x512B,0x558A,0x55CA,0x5DEB,0x61CB,0x65CB,0x624A,0x5A8D,0x4AB2,0x3AB6,0x36D9,0x4279,0x4596,0x4D56,0x5935,0x5915,0x5911,0x5990,0x4934,0x44CF,0x40CF,0x40CE,0x48EC,0x5D8E,0x490F,0x40AD,0x48CD,0x40CC,0x3C8A,0x3C8A,0x3C8A,0x3CAA,0x3CA9,0x3CA9,0x3889,0x3C89,0x4489,0x4489,0x4088,0x3888,0x3888,0x3888,0x3888,0x3488,0x3488,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3087,0x2C87,0x2C87,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x30A8,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x3089,0x3088,0x3088,0x3088,0x3088,0x3088,0x2C88,0x2C87,0x2C67,0x2C67,0x2866,0x2445,0x2445,0x2846,0x2846,0x2846,0x2846,0x2846,0x2446,0x2846,0x2866,0x2846,0x2445,0x2445,0x2866,0x2866,0x2C67,
    0x2C88,0x2C88,0x2C88,0x3088,0x30A8,0x30A9,0x30C9,0x30C9,0x30EA,0x30EA,0x310A,0x352B,0x390B,0x3D0B,0x410B,0x452A,0x496B,0x498B,0x4DAE,0x5170,0x514E,0x554C,0x55AB,0x59EA,0x620A,0x65EB,0x65EB,0x624B,0x5E8D,0x4ED2,0x3AD8,0x3E79,0x4217,0x45B6,0x5196,0x4D75,0x4954,0x5172,0x51B4,0x4D54,0x4133,0x4152,0x40EE,0x618D,0x5D50,0x40F1,0x40CE,0x40CD,0x3CCC,0x3CAB,0x3CAB,0x3CAB,0x3CCB,0x3CCB,0x38AB,0x38AA,0x3CAA,0x3CAA,0x3CA9,0x3889,0x3888,0x3888,0x3889,0x3889,0x38A9,0x38A9,0x34A9,0x30A8,0x3088,0x3088,0x3088,0x3087,0x3088,0x2C88,0x2C87,0x30A8,0x30A9,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x2C88,0x2C67,0x2C67,0x2C67,0x2845,0x2445,0x2445,0x2446,0x2846,0x2846,0x2446,0x2445,0x2445,0x2866,0x2846,0x2866,0x2446,0x2846,0x2866,0x2866,0x2867,
    0x2C88,0x2C88,0x2C88,0x3088,0x30A9,0x30C9,0x30C9,0x30E9,0x30EA,0x30EA,0x2D0A,0x2D2B,0x352C,0x3D2D,0x452C,0x494B,0x4D4A,0x4D8B,0x4DAC,0x51CF,0x5591,0x554F,0x596D,0x5DCB,0x620B,0x662B,0x6A0B,0x6A2B,0x668C,0x5EAE,0x56D3,0x3ED7,0x3EB7,0x6B35,0x51F7,0x4997,0x49B7,0x4D97,0x55D5,0x55F4,0x4E79,0x45F7,0x4530,0x514D,0x594F,0x4534,0x40F2,0x40F0,0x40EE,0x40CC,0x40CC,0x40CC,0x3CED,0x3CED,0x38ED,0x38CC,0x3CCB,0x3CCA,0x38A9,0x38A9,0x3888,0x3C89,0x3C89,0x3CA9,0x3CA9,0x38A9,0x34A9,0x34A9,0x34A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x3088,0x30A8,0x3088,0x30A8,0x3088,0x3088,0x30A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x2C87,0x2C67,0x2C67,0x2C66,0x2845,0x2445,0x2445,0x2846,0x2846,0x2846,0x2446,0x2445,0x2846,0x2846,0x2846,0x2866,0x2846,0x2846,0x2866,0x2846,0x2867,
    0x2C88,0x2C88,0x2C88,0x2C88,0x30A8,0x30C9,0x30C9,0x30C9,0x30E9,0x30EA,0x2D0A,0x2D2B,0x354D,0x414D,0x494D,0x4D6C,0x4D6C,0x516B,0x51AC,0x51CE,0x59F1,0x59B2,0x5D90,0x5DAD,0x620C,0x662B,0x6A2B,0x6A2C,0x6A4B,0x66AD,0x66CE,0x56F3,0x3ED7,0x4F35,0x4677,0x45D8,0x49D8,0x4DD8,0x5597,0x5A13,0x5695,0x4574,0x4572,0x4970,0x4991,0x4195,0x4155,0x3D53,0x3D32,0x3D11,0x3D0F,0x3D0F,0x3910,0x3910,0x38EF,0x38ED,0x38EB,0x38CB,0x38AA,0x3488,0x40AA,0x510F,0x3C89,0x40A9,0x3CA9,0x38A9,0x34A9,0x34A9,0x34A9,0x34A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x30A8,0x30A8,0x30A8,0x3089,0x3088,0x3088,0x2C87,0x2C67,0x2C67,0x2C66,0x2846,0x2845,0x2845,0x2846,0x2846,0x2846,0x2846,0x2446,0x2446,0x2846,0x2866,0x2866,0x2846,0x2846,0x2846,0x2867,0x2C67,
    0x2C89,0x2C88,0x2CA8,0x2CA8,0x2CA8,0x2CC9,0x2CC9,0x30E9,0x30E9,0x2CE9,0x2CE9,0x312A,0x354C,0x416D,0x498D,0x4D8C,0x4D8C,0x518C,0x518D,0x55CD,0x59EF,0x5E12,0x5DD3,0x5DB0,0x61CD,0x6A2C,0x6A4C,0x6A2C,0x6E2C,0x6A8C,0x6ACF,0x66CF,0x4AF5,0x32D7,0x36F7,0x3A98,0x45F9,0x49F8,0x4DB8,0x4DB5,0x5613,0x49D4,0x4593,0x4592,0x41B2,0x41B4,0x3DD5,0x39B4,0x39B4,0x3994,0x3973,0x3973,0x3594,0x3193,0x3151,0x350F,0x34EC,0x34CB,0x34AA,0x38A9,0x40A9,0x48AA,0x40A9,0x3CA9,0x3CA9,0x3CA9,0x38A9,0x34A9,0x34A9,0x34A9,0x34A9,0x34A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x3088,0x30A8,0x30A8,0x3088,0x3088,0x2C67,0x2C67,0x2C67,0x2C67,0x2C66,0x2846,0x2846,0x2845,0x2846,0x2846,0x2846,0x2445,0x2445,0x2846,0x2846,0x2846,0x2446,0x2446,0x2846,0x2846,0x2867,0x2C67,
    0x28A8,0x2CA9,0x2CA9,0x2CA8,0x2CA9,0x2CC9,0x2CC9,0x30E9,0x2CE9,0x2CE8,0x2CE8,0x2D0A,0x310B,0x394D,0x498D,0x51AD,0x51AC,0x51AC,0x55AC,0x55AC,0x59CD,0x59EF,0x5DF4,0x5DD3,0x61AF,0x660C,0x6A4B,0x6A4C,0x6A2D,0x6E4C,0x6A8B,0x6ACD,0x5EF1,0x46F6,0x3AF7,0x36F8,0x3ABA,0x463A,0x45F9,0x49D8,0x4DF3,0x5232,0x49D5,0x4993,0x45B2,0x41B3,0x3DF5,0x35F5,0x35F5,0x35D5,0x39B5,0x39B6,0x35D7,0x2E16,0x2DD3,0x2D52,0x310F,0x30CC,0x30CB,0x34A9,0x3CA9,0x44A9,0x44A9,0x40A9,0x3CA9,0x3CA9,0x38A9,0x34A9,0x34A9,0x34A9,0x34A8,0x34A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x3088,0x3088,0x30A8,0x3088,0x3087,0x2C66,0x2866,0x2866,0x2845,0x2C67,0x2C67,0x2C67,0x2C66,0x2866,0x2845,0x2846,0x2846,0x2846,0x2846,0x2446,0x2446,0x2846,0x2846,0x2846,0x2445,0x2446,0x2846,0x2C66,0x2C67,0x2C67,
    0x28A8,0x28A8,0x2CA9,0x2CA9,0x2CA9,0x2CC9,0x2CC9,0x2CE9,0x2CE8,0x2CC8,0x30E8,0x3109,0x310B,0x352D,0x416D,0x4DAD,0x55CD,0x55CD,0x55AC,0x59AC,0x59CD,0x59EE,0x5E10,0x5E13,0x61D2,0x65CF,0x6A2C,0x6E6B,0x6E4C,0x6E4C,0x6E6C,0x6AAC,0x66CE,0x5AF3,0x42F6,0x3EF7,0x3B18,0x3EDB,0x4A3B,0x49F9,0x4DF7,0x5613,0x5234,0x4DB4,0x49B2,0x45B2,0x41D3,0x39F5,0x3616,0x35F5,0x39B6,0x39B6,0x31F7,0x2A16,0x2A15,0x29B5,0x2D31,0x2CED,0x30CB,0x30A9,0x38A9,0x44AA,0x50CB,0x54EA,0x44A9,0x3CA9,0x3CA9,0x38A8,0x34A9,0x34A9,0x3488,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x3088,0x3088,0x3088,0x3088,0x2C67,0x2845,0x2845,0x2845,0x2845,0x2845,0x2C66,0x2C67,0x2C67,0x2C66,0x2C46,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2445,0x2445,0x2446,0x2846,0x2C66,0x2C67,0x2C67,
    0x28A9,0x28A9,0x28A9,0x2CC9,0x2CC9,0x2CC9,0x2CC8,0x2CE8,0x2CE8,0x30C9,0x30E8,0x3108,0x352A,0x352D,0x3D2E,0x456E,0x49CE,0x51EE,0x55CD,0x59CC,0x5DCC,0x5DED,0x5E0E,0x5E4F,0x6211,0x65D1,0x6A0E,0x6E4C,0x6E6C,0x6E6C,0x6E4C,0x6E6C,0x6ACC,0x66EF,0x56F3,0x42F6,0x3F36,0x3F5A,0x46DC,0x4A3B,0x4E19,0x51F6,0x5A32,0x5214,0x4DB4,0x4DD2,0x49D2,0x41F3,0x3E16,0x3616,0x39D6,0x39B7,0x31D5,0x2A16,0x2657,0x2E15,0x2DB4,0x2D11,0x2CCC,0x2CAA,0x34A9,0x40CB,0x4CEC,0x5D4E,0x490F,0x40AA,0x3CA8,0x3888,0x38A9,0x3489,0x3488,0x3088,0x34A9,0x38AA,0x3088,0x3088,0x30A8,0x30A8,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x2C67,0x2866,0x2866,0x2C67,0x3068,0x2C67,0x2845,0x2C67,0x3067,0x2C67,0x2C46,0x2C46,0x2C46,0x2846,0x2846,0x2846,0x2846,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2846,0x2C46,0x2C66,0x2C66,0x2C67,
    0x28A9,0x28C9,0x28C9,0x28C9,0x28C9,0x2CC9,0x2CC8,0x2CC8,0x2CE8,0x2CE9,0x30E9,0x3509,0x3508,0x352B,0x394E,0x3D4F,0x4190,0x49EF,0x560D,0x59EC,0x5DCC,0x61CC,0x61ED,0x624D,0x5E70,0x6212,0x69F0,0x6E2E,0x6E6C,0x6E6C,0x6E6C,0x6E6C,0x6EAC,0x6AED,0x66EF,0x5B13,0x4736,0x4358,0x437C,0x4EDD,0x4E5A,0x5218,0x55F5,0x5A33,0x51F5,0x4DD2,0x4DD1,0x45F1,0x4612,0x3E35,0x3A17,0x35D7,0x2DF5,0x2A15,0x2657,0x2E76,0x3A36,0x31B5,0x2CEE,0x2CCB,0x30CA,0x34EC,0x450E,0x5E9C,0x49FA,0x3C8A,0x3CA8,0x3888,0x3888,0x3488,0x3488,0x3488,0x3489,0x3489,0x3088,0x3088,0x3088,0x30A8,0x3088,0x3088,0x3088,0x3087,0x2C67,0x2C87,0x2C67,0x2C67,0x2C67,0x3088,0x3088,0x2C67,0x2C46,0x2C66,0x2C66,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2445,0x2425,0x2425,0x2445,0x2445,0x2445,0x2445,0x2446,0x2846,0x2C46,0x2C66,0x2C67,0x2C67,
    0x28A9,0x28C9,0x28CA,0x28C9,0x28CA,0x28CA,0x28C9,0x28C8,0x2CE8,0x2CE9,0x30E9,0x3509,0x3508,0x3929,0x3D4C,0x394E,0x396F,0x3DD1,0x4A10,0x560D,0x5DEC,0x61CC,0x65EC,0x662C,0x666E,0x5E71,0x6212,0x6A10,0x6E6D,0x6E8D,0x728C,0x728D,0x726D,0x6EAD,0x6F0D,0x6B0F,0x5B33,0x4B57,0x437A,0x479D,0x531D,0x527A,0x5218,0x5A14,0x5634,0x4DF3,0x4DD0,0x49F0,0x49F0,0x4612,0x3E36,0x3216,0x2E15,0x2A16,0x2637,0x2677,0x52D7,0x5AB7,0x3153,0x2CCD,0x30CB,0x34EB,0x3D10,0x41B9,0x3912,0x3CA9,0x3CA8,0x3CA8,0x3CA9,0x3888,0x38A8,0x3488,0x3088,0x38AB,0x3489,0x3088,0x30A8,0x3088,0x3088,0x3088,0x3088,0x2C66,0x2C66,0x3087,0x3088,0x3068,0x2C67,0x2C67,0x2C67,0x2C66,0x2C46,0x2C46,0x2C47,0x2C46,0x2C46,0x2C46,0x2C46,0x2845,0x2445,0x2425,0x2445,0x2425,0x2425,0x2445,0x2445,0x2445,0x2846,0x2C46,0x3047,0x3067,0x3067,0x3067,
    0x28A9,0x28C9,0x28EA,0x28CA,0x28CA,0x28EA,0x28EA,0x28C9,0x2CC8,0x2CE9,0x30E9,0x34E9,0x390A,0x3909,0x3929,0x3D4C,0x396E,0x3990,0x3DD2,0x4A30,0x5A2D,0x5E0C,0x660C,0x6A0C,0x6A4C,0x66AE,0x6291,0x5E33,0x6A30,0x6E8D,0x6E8D,0x72AC,0x72AD,0x726D,0x6ECD,0x6F0E,0x6B31,0x5B35,0x4B58,0x479C,0x4F9E,0x533D,0x527B,0x5618,0x5634,0x5235,0x49F2,0x49EF,0x49D0,0x4DF0,0x4A13,0x3A35,0x2A36,0x2A36,0x2A16,0x2637,0x32B7,0x46D7,0x35D6,0x3110,0x30CC,0x34CA,0x34CD,0x38EE,0x3CCB,0x3CA9,0x3CA8,0x3C88,0x3CA8,0x38A8,0x3888,0x3888,0x3088,0x40CB,0x34A9,0x3088,0x3488,0x3488,0x3088,0x2C87,0x2C67,0x2C67,0x3067,0x3088,0x3068,0x2C67,0x2C67,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2445,0x2425,0x2445,0x2445,0x2445,0x2425,0x2845,0x2845,0x2845,0x2C46,0x2C47,0x3067,0x3067,0x3067,0x3067,
    0x28A9,0x28C9,0x28EA,0x28EA,0x28EB,0x24EB,0x28EB,0x28EB,0x2CCA,0x30E9,0x30E9,0x34E9,0x390A,0x3D0B,0x3D0B,0x3D2A,0x3D6B,0x3D8C,0x418F,0x3DF3,0x4A31,0x5E4D,0x662B,0x6A2B,0x6E4B,0x6E6C,0x6ACE,0x62B1,0x5E53,0x6A51,0x72AE,0x72AE,0x76CC,0x72CD,0x728E,0x6EED,0x6F2F,0x6B13,0x5757,0x4B7A,0x479D,0x4F9E,0x4F1D,0x4E9B,0x5237,0x5233,0x4E55,0x49F1,0x4DCF,0x51D0,0x4DEF,0x4212,0x3236,0x2E57,0x36B6,0x3257,0x3278,0x36F8,0x3698,0x3595,0x38EE,0x38CC,0x34CB,0x410F,0x3CCD,0x40CD,0x3CA9,0x40A8,0x40A7,0x3C88,0x40A8,0x3CA8,0x3CA8,0x3888,0x3488,0x3488,0x3488,0x3488,0x3067,0x3067,0x3068,0x3067,0x3067,0x2C66,0x2C46,0x2846,0x2845,0x2845,0x2845,0x2845,0x2846,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2845,0x2445,0x2445,0x2445,0x2845,0x2845,0x2845,0x2C45,0x2C46,0x2C46,0x3047,0x3067,0x3067,0x3067,0x3067,0x3067,
    0x28A9,0x28C9,0x24CA,0x24EB,0x24EB,0x24EC,0x250C,0x24EC,0x2CEC,0x30EB,0x30EA,0x34EA,0x3509,0x3909,0x410D,0x450F,0x454B,0x416A,0x418C,0x41B0,0x41F3,0x4E31,0x626D,0x6E6B,0x6E4B,0x6E6B,0x6E8C,0x6AEF,0x62D1,0x5E75,0x6E71,0x72AE,0x72CE,0x76EC,0x72CD,0x72AC,0x730E,0x7330,0x6736,0x5778,0x4F9A,0x4BBD,0x4B7E,0x4B3E,0x4A9B,0x4E56,0x5254,0x4E34,0x4DB1,0x4DAF,0x4DAE,0x49CE,0x3A13,0x3698,0x53BA,0x473D,0x46B9,0x36D8,0x5358,0x3A37,0x3D12,0x44D3,0x3CED,0x3CCD,0x44EF,0x44EF,0x44AB,0x44A8,0x44A8,0x5148,0x5149,0x48C7,0x48EC,0x38B0,0x38AC,0x3889,0x3488,0x3468,0x3067,0x3869,0x3C8D,0x3046,0x3466,0x2C46,0x2825,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2845,0x2C46,0x2846,0x2845,0x2845,0x2445,0x2845,0x2845,0x2845,0x2C46,0x2C46,0x2C45,0x2C46,0x2C46,0x3047,0x3067,0x3067,0x3067,0x3067,0x3067,
    0x28A9,0x28A9,0x24C9,0x24EB,0x24EB,0x250C,0x250C,0x250D,0x250D,0x2D0D,0x30EC,0x34EB,0x350A,0x3509,0x3909,0x4510,0x5113,0x4D4B,0x456A,0x498C,0x4DAF,0x49F3,0x5252,0x668D,0x6E8B,0x6E8B,0x726B,0x72AC,0x6B0F,0x5EF3,0x5E95,0x6A90,0x72CF,0x72EE,0x72CB,0x76CB,0x72CC,0x730E,0x7332,0x6357,0x5777,0x4F9B,0x4FBD,0x5FBD,0x4B1E,0x4A9B,0x5277,0x4E55,0x4DF5,0x4D90,0x4D8E,0x4DAD,0x49EE,0x3A77,0x47DF,0x5BBF,0x3678,0x3A97,0x4739,0x3EFA,0x4177,0x6533,0x6175,0x4534,0x4975,0x5135,0x5D34,0x616D,0x6A4A,0x6EC8,0x6607,0x698C,0x50D5,0x417A,0x35B6,0x3950,0x3CED,0x38AA,0x408B,0x448D,0x3848,0x3848,0x3467,0x2C46,0x2825,0x2425,0x2425,0x2425,0x2425,0x2025,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2445,0x2425,0x2845,0x2845,0x2C46,0x2C46,0x2C45,0x2C45,0x2C46,0x3046,0x3046,0x3066,0x3067,0x3068,0x3067,0x3468,
    0x2889,0x28A9,0x28C9,0x24EA,0x24EB,0x210B,0x252B,0x252D,0x252E,0x292F,0x2D30,0x350E,0x38EB,0x390A,0x3509,0x38E9,0x4512,0x5D17,0x514E,0x458B,0x4DAB,0x51AF,0x51F4,0x5A52,0x66AD,0x72AB,0x728A,0x728C,0x72CC,0x6B10,0x5AF4,0x5EB4,0x6ACF,0x72EF,0x72EE,0x76CA,0x76AA,0x76CC,0x772F,0x6F54,0x6756,0x5B77,0x53BB,0x5FFD,0x539F,0x4B1F,0x4EBB,0x5276,0x4A56,0x45D3,0x458F,0x49AE,0x4DCD,0x4E53,0x3ADB,0x473D,0x4AFA,0x4257,0x42FA,0x43BE,0x42BE,0x75F9,0x6ADC,0x5B3F,0x5B3E,0x673E,0x731E,0x7339,0x73D9,0x6BB7,0x6B53,0x737B,0x5A5C,0x56BE,0x637E,0x66B7,0x61B0,0x4CEE,0x48CC,0x48AF,0x488D,0x446A,0x3C68,0x3046,0x3027,0x2C27,0x2827,0x2426,0x2425,0x2025,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2445,0x2846,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x3046,0x3046,0x3046,0x3468,0x3468,0x3468,0x3468,
    0x2888,0x28A9,0x28A9,0x24C9,0x24CB,0x24EB,0x250B,0x252C,0x254E,0x2570,0x2971,0x3152,0x3910,0x3D0D,0x390A,0x3909,0x3D09,0x4912,0x5D38,0x514F,0x49CB,0x51EC,0x55CF,0x55F4,0x5E32,0x6ACD,0x72EC,0x728C,0x728B,0x72CB,0x6731,0x5B34,0x62F3,0x6EEF,0x7310,0x72ED,0x76C9,0x76AB,0x76CC,0x7751,0x7375,0x6776,0x5B78,0x57BB,0x57DE,0x4B9F,0x4AFE,0x52BB,0x5276,0x4677,0x3DF2,0x45EF,0x59ED,0x5E30,0x5276,0x4ABA,0x5B7E,0x4ADC,0x4F1B,0x5BFE,0x63DF,0x573F,0x4F9F,0x4B7F,0x435E,0x3F5E,0x3B1E,0x32FD,0x2EDE,0x2ADE,0x2EFF,0x477F,0x2F3E,0x331E,0x437F,0x5B9E,0x6B1A,0x6A56,0x61B1,0x4D35,0x5892,0x5C6C,0x506B,0x4449,0x3848,0x3029,0x2C29,0x2828,0x2426,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2825,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x3046,0x3046,0x3047,0x3467,0x3468,0x3468,0x3468,0x3468,
    0x2888,0x2889,0x28A9,0x28A9,0x28CA,0x24CB,0x250B,0x212C,0x254D,0x298F,0x29B2,0x2DB4,0x3574,0x3D32,0x410D,0x3D0A,0x3D0A,0x3D09,0x492F,0x5D56,0x5590,0x51AB,0x55AB,0x55CF,0x55F4,0x5E32,0x6ACE,0x72ED,0x768C,0x768A,0x72ED,0x6752,0x5F74,0x66F2,0x6EEE,0x7330,0x76EC,0x76CA,0x7AAB,0x7AED,0x7B51,0x7374,0x6756,0x5B97,0x5FDB,0x5BFE,0x4F7E,0x4EFF,0x4EBC,0x5298,0x46B9,0x4613,0x75CD,0x75D0,0x7298,0x6EDB,0x577E,0x5FDF,0x5B9F,0x5BBE,0x73FD,0x5B7D,0x36BD,0x2A7C,0x227B,0x1E7B,0x1E7B,0x1A7B,0x1A5B,0x1A5C,0x1A5B,0x1A7C,0x1E7C,0x1A7C,0x1A9C,0x1ABD,0x273F,0x439F,0x5FBF,0x671E,0x7217,0x750D,0x6CAA,0x608D,0x3C4D,0x304E,0x302D,0x2C0A,0x2828,0x2826,0x2826,0x2846,0x2826,0x2825,0x2425,0x2825,0x2825,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x3046,0x3046,0x3046,0x3046,0x3047,0x3467,0x3468,0x3868,0x3468,0x3468,
    0x2888,0x2888,0x2889,0x28A9,0x28A9,0x28CA,0x28EB,0x250C,0x254D,0x258E,0x29D2,0x2DF4,0x2DF5,0x35B6,0x4554,0x450D,0x410A,0x3D09,0x4109,0x494C,0x5552,0x5970,0x55AB,0x59CB,0x59F0,0x55F5,0x5E32,0x6EED,0x774E,0x76ED,0x770D,0x72F3,0x6335,0x5F53,0x6B10,0x730D,0x7330,0x76EC,0x76CB,0x7AAE,0x76EE,0x7751,0x7774,0x6B56,0x6398,0x63DB,0x5BFE,0x4F7E,0x4F1F,0x52BE,0x52FD,0x4AFC,0x6613,0x7A55,0x62DB,0x4B5E,0x375E,0x57BE,0x5B9D,0x4B1E,0x5FBD,0x7FF9,0x52FB,0x329B,0x2A9B,0x2A9B,0x2A9B,0x269C,0x269C,0x26BC,0x2ADD,0x2EFD,0x26BC,0x1E7C,0x1E7C,0x1A5B,0x167C,0x129C,0x22FE,0x439F,0x5BDF,0x731A,0x7DD1,0x64D3,0x3CF3,0x3512,0x344F,0x342E,0x302A,0x2C28,0x2C47,0x3047,0x2C69,0x2C46,0x2846,0x2846,0x2826,0x2845,0x2C46,0x2C46,0x2C46,0x3046,0x3046,0x3046,0x3046,0x3047,0x3447,0x3468,0x3868,0x3868,0x3868,0x3468,
    0x2888,0x2888,0x2889,0x28A8,0x28A9,0x28C9,0x28CA,0x28EC,0x252E,0x2590,0x29B0,0x2DF2,0x2E14,0x2E37,0x39D7,0x4575,0x452D,0x4128,0x4109,0x4109,0x4948,0x554F,0x5971,0x55AC,0x59CB,0x55F1,0x5216,0x6234,0x6F0F,0x7BB0,0x7BD5,0x733A,0x6A97,0x6711,0x6352,0x672E,0x6F0C,0x732E,0x72CB,0x76CE,0x7AB0,0x76F0,0x7771,0x7775,0x6B77,0x63B8,0x67DB,0x5BDF,0x4F9E,0x637F,0x5B1F,0x63BF,0x6BBD,0x5F5C,0x3B3D,0x2F1D,0x32FD,0x431D,0x63BE,0x5B5E,0x577E,0x73BB,0x737A,0x3A7A,0x2A59,0x2617,0x2217,0x2217,0x2218,0x2219,0x263A,0x263A,0x32FD,0x331E,0x229C,0x1A5B,0x1A7C,0x1A7C,0x167C,0x127C,0x1EFD,0x4FDF,0x6BBF,0x627C,0x42B6,0x35B2,0x4051,0x3C30,0x382C,0x302A,0x3048,0x3048,0x3047,0x2C47,0x2C46,0x2C46,0x2846,0x2845,0x2825,0x2C25,0x3046,0x3046,0x3046,0x3046,0x3046,0x3046,0x3447,0x3468,0x3868,0x3868,0x3868,0x3868,
    0x2888,0x2888,0x2888,0x2889,0x28A9,0x28C9,0x28CA,0x2CCB,0x28ED,0x2950,0x29B2,0x2DD1,0x3212,0x3255,0x2E77,0x3639,0x4193,0x4949,0x4927,0x4108,0x4908,0x4D47,0x554D,0x5D71,0x59AC,0x59EC,0x5212,0x5217,0x5A35,0x7330,0x7FF5,0x6FFF,0x5EBC,0x6673,0x672F,0x6351,0x672E,0x730A,0x730D,0x72CD,0x76B1,0x7693,0x7313,0x6F53,0x6B74,0x6796,0x67B8,0x67FC,0x5BFF,0x6BDF,0x6FDF,0x5FDE,0x5BDD,0x371C,0x331D,0x373D,0x3AFD,0x3EDB,0x4EFB,0x633B,0x525B,0x5E9B,0x735B,0x4A77,0x25D3,0x21B2,0x1D91,0x1970,0x154F,0x152E,0x110F,0x1111,0x1595,0x223A,0x225B,0x229C,0x22BD,0x1A7C,0x1A9C,0x1A7B,0x125B,0x26FD,0x53FF,0x67FF,0x6FBA,0x61D3,0x5053,0x4812,0x4031,0x382C,0x3429,0x3449,0x3448,0x3047,0x2C47,0x2C47,0x2C26,0x2826,0x2825,0x2C26,0x3026,0x3026,0x3046,0x3046,0x3026,0x3046,0x3046,0x3447,0x3447,0x3868,0x3868,0x3868,
    0x2889,0x2889,0x2888,0x2888,0x28A8,0x2CA8,0x2CC9,0x2CCA,0x2CEB,0x2CED,0x2971,0x29F3,0x3232,0x3653,0x3296,0x32D8,0x2E98,0x4A0E,0x5586,0x4D28,0x4908,0x4908,0x4D27,0x594B,0x6171,0x5DAE,0x59EC,0x4E11,0x4E16,0x6235,0x7711,0x7377,0x637E,0x5A7A,0x6690,0x672E,0x6352,0x6B2E,0x732C,0x76D3,0x7674,0x76B3,0x76D3,0x6F33,0x6B54,0x6F53,0x7395,0x73DC,0x77FF,0x73FF,0x67DF,0x53BE,0x53BD,0x4B9E,0x32DC,0x367A,0x3658,0x3E57,0x4679,0x5F5C,0x673C,0x62FB,0x6B7D,0x6F9C,0x3AB9,0x2A59,0x2638,0x2238,0x2259,0x2678,0x2637,0x21F3,0x194E,0x110E,0x1153,0x15B8,0x2A9B,0x26DD,0x1A7C,0x1A7C,0x1EBD,0x22DE,0x231E,0x47BF,0x67DF,0x7E78,0x6C57,0x5016,0x4C14,0x402E,0x3C2A,0x3C4A,0x3849,0x3849,0x3028,0x3027,0x2C27,0x2826,0x2C26,0x3427,0x3427,0x3426,0x3426,0x3446,0x3426,0x3046,0x3447,0x3447,0x3447,0x3447,0x3848,0x3868,
    0x2C89,0x2889,0x2C89,0x2C88,0x2CA8,0x2CA8,0x2CA9,0x2CCA,0x2CCB,0x2CEB,0x2CED,0x2D52,0x29F4,0x3654,0x3674,0x3B15,0x3F79,0x32B8,0x564C,0x5D86,0x5527,0x4908,0x4CE9,0x4D28,0x554A,0x6170,0x5DAD,0x5A0D,0x4A32,0x4E15,0x6214,0x6E71,0x6F35,0x5F7C,0x5EB8,0x66CD,0x670E,0x6352,0x6F2E,0x7759,0x7ABA,0x7AB1,0x76F2,0x72F2,0x6F13,0x6F56,0x7B9D,0x7BBF,0x6FDF,0x73FF,0x6FFF,0x67FE,0x4F9C,0x42FA,0x431C,0x3A9A,0x3699,0x3E78,0x4658,0x5279,0x5F39,0x5A77,0x5698,0x6B79,0x5696,0x29B3,0x1D71,0x1970,0x154F,0x1570,0x19B3,0x2238,0x267B,0x2216,0x152D,0x152F,0x1176,0x225A,0x26DD,0x1A7C,0x167B,0x22DD,0x1A9C,0x16DE,0x4BDF,0x6BBF,0x795E,0x643C,0x5815,0x5010,0x442D,0x402B,0x404B,0x3C2A,0x3428,0x3028,0x2C27,0x3026,0x3427,0x3427,0x3427,0x3427,0x3427,0x3447,0x3426,0x3427,0x3447,0x3446,0x3446,0x3446,0x3447,0x3447,
    0x2C89,0x28A9,0x2CA9,0x2CA9,0x2CA8,0x2CA8,0x2CA9,0x2CC9,0x2CCA,0x30CA,0x30EB,0x310D,0x2D51,0x2DF4,0x3673,0x42F3,0x6FD4,0x4359,0x3AF8,0x5E8C,0x61E6,0x5547,0x4D08,0x4909,0x4D28,0x514A,0x596F,0x5DAC,0x5A2C,0x4651,0x4A34,0x6214,0x6A71,0x6B32,0x5F9A,0x5F14,0x66ED,0x672F,0x6751,0x7353,0x7B7D,0x7AD8,0x76B0,0x72F3,0x6B5A,0x679E,0x63BE,0x67DE,0x6BFF,0x6BFF,0x67FF,0x63DE,0x5B9C,0x46FB,0x533B,0x42FA,0x2E16,0x3216,0x3A37,0x4239,0x4EDC,0x5B1B,0x5ADA,0x635B,0x73BA,0x4299,0x2A37,0x2216,0x1DB3,0x1992,0x154F,0x112D,0x1570,0x2259,0x2ADD,0x19B2,0x150E,0x1154,0x1E1A,0x2ADE,0x1A7D,0x1E9D,0x1A5B,0x165B,0x231E,0x5BDF,0x7B3F,0x79BD,0x70F9,0x6055,0x5430,0x4C2E,0x442C,0x3C2A,0x3829,0x3428,0x3427,0x3427,0x3827,0x3827,0x3827,0x3827,0x3427,0x3427,0x3427,0x3447,0x3447,0x3447,0x3426,0x3446,0x3046,0x2C26,
    0x28AA,0x28AA,0x2CA9,0x2CA8,0x2CA8,0x2CA8,0x2CA8,0x2CA9,0x30C9,0x30CA,0x30EA,0x30EB,0x310D,0x3151,0x31D3,0x3674,0x4B14,0x5B76,0x3318,0x46F8,0x66AF,0x65EB,0x552A,0x4909,0x4909,0x4929,0x4D6A,0x596F,0x5DAC,0x5A0C,0x4650,0x4A35,0x5E14,0x6A8F,0x672F,0x5F98,0x5F34,0x66EC,0x6B4F,0x6F50,0x7311,0x7AFA,0x7B39,0x6F7A,0x637F,0x639D,0x67DD,0x5FDE,0x5BBD,0x5FDD,0x63FF,0x6BFF,0x67FE,0x5F9D,0x5EF8,0x5B3A,0x3ABA,0x3A78,0x3A9A,0x42BB,0x4EDD,0x677D,0x675B,0x5B3B,0x73BC,0x677C,0x3699,0x2A79,0x2659,0x2217,0x19B3,0x1570,0x112F,0x110D,0x2216,0x335F,0x2237,0x152E,0x1154,0x267B,0x2AFE,0x1A7C,0x163B,0x163A,0x0E5B,0x3B7F,0x6FDF,0x7F1E,0x7ABF,0x70F7,0x6430,0x5C4F,0x544D,0x502D,0x442B,0x3C29,0x3C28,0x3C48,0x3828,0x3827,0x3827,0x3827,0x3827,0x3827,0x3847,0x3847,0x3847,0x3447,0x3447,0x3446,0x2C25,0x2825,
    0x28CC,0x28CC,0x28AB,0x28A9,0x2CA9,0x2CA9,0x2CA8,0x2CA8,0x2CA9,0x30C9,0x30CA,0x30EA,0x30EC,0x310D,0x3151,0x2DB3,0x2E35,0x36D6,0x3EF5,0x3B15,0x4EF6,0x6638,0x6555,0x550C,0x4D09,0x4D0A,0x4D29,0x514C,0x5970,0x5DAD,0x55EE,0x4632,0x4A35,0x5E13,0x6A8E,0x6B0D,0x5F97,0x5F53,0x72EB,0x770D,0x7730,0x7B59,0x77BF,0x679E,0x675E,0x677D,0x5F3A,0x5B39,0x577C,0x67DC,0x6BDB,0x5BFD,0x63DF,0x73FF,0x737E,0x731B,0x675C,0x52FD,0x5ADB,0x5EDC,0x631D,0x677D,0x6FBD,0x679D,0x67BD,0x77DE,0x5F7C,0x4AFB,0x46DA,0x3EBA,0x431C,0x433C,0x2E78,0x1570,0x110D,0x1DF5,0x3F9F,0x2236,0x110E,0x11B7,0x331D,0x22BD,0x167C,0x163A,0x1219,0x1EDD,0x5FDF,0x779E,0x7F3F,0x7D96,0x708F,0x6C6F,0x6C70,0x6C91,0x586E,0x444B,0x4049,0x3C49,0x3828,0x3827,0x3827,0x3827,0x3847,0x3827,0x3847,0x3847,0x3847,0x3827,0x3847,0x3026,0x2C25,0x2C25,
    0x250E,0x24EE,0x28ED,0x28CB,0x2CAA,0x2CC9,0x2CA9,0x2CA8,0x30A9,0x30A9,0x30CA,0x34EA,0x30EB,0x34EC,0x312F,0x2D71,0x2992,0x2A14,0x36B5,0x42F2,0x4332,0x4EF7,0x621D,0x6958,0x5D2D,0x512A,0x512A,0x512A,0x554D,0x5D70,0x61AD,0x59EE,0x4A33,0x5235,0x6213,0x6A8E,0x66EE,0x6375,0x6B2F,0x7B2E,0x7779,0x6F9D,0x639D,0x6FBF,0x6B5D,0x5AD8,0x5F1A,0x6B9D,0x5F59,0x6756,0x6B96,0x67BC,0x63BF,0x63DE,0x5BBF,0x5B3D,0x66F9,0x56FB,0x42BC,0x429C,0x42BD,0x471E,0x579E,0x5BDC,0x4FBC,0x63DB,0x6F9B,0x56B8,0x5657,0x4A15,0x42DB,0x3B9F,0x2B1D,0x1971,0x114F,0x0D0E,0x2237,0x3F9F,0x19B3,0x0D31,0x225A,0x373F,0x167C,0x165B,0x1619,0x0E7B,0x3F9E,0x73BF,0x77DF,0x7F18,0x7D90,0x74AE,0x746F,0x7595,0x6090,0x482B,0x402A,0x3C28,0x3828,0x3C47,0x3827,0x3827,0x3827,0x3827,0x3C47,0x3C27,0x3827,0x3827,0x3827,0x3426,0x3005,0x3005,
    0x2550,0x2530,0x250F,0x290F,0x2CEE,0x2CCC,0x30CA,0x30A9,0x30A9,0x30A9,0x30A9,0x34C9,0x34CA,0x30EB,0x30EC,0x2D2F,0x2970,0x29B2,0x2A13,0x3673,0x46D2,0x5353,0x5B56,0x627C,0x6D9A,0x612E,0x592A,0x594B,0x594A,0x596E,0x5D8F,0x61CD,0x5A0F,0x5653,0x5A15,0x6613,0x6A8F,0x66AF,0x6776,0x6F9A,0x637D,0x63BE,0x6BBE,0x633B,0x5EFA,0x6B3B,0x6B19,0x5EF8,0x6317,0x6717,0x6759,0x73DE,0x73DF,0x73FF,0x77FF,0x73DF,0x779C,0x7B9C,0x737E,0x6F7E,0x6F7F,0x739F,0x73BF,0x77FF,0x73FF,0x73FE,0x7BFE,0x77DE,0x777C,0x6277,0x42FB,0x2F7F,0x271D,0x1992,0x1151,0x1150,0x094F,0x437D,0x3F1B,0x08ED,0x1195,0x331D,0x1E9C,0x165C,0x165B,0x125B,0x16FE,0x53BF,0x677F,0x73DD,0x7F35,0x7DB0,0x74AE,0x6C6F,0x5C6D,0x504B,0x4C4B,0x444A,0x3C48,0x3C47,0x3C28,0x3C27,0x3C27,0x3C27,0x3C27,0x3C27,0x3C27,0x4028,0x3C27,0x3826,0x3406,0x3806,
    0x2192,0x2192,0x2171,0x2151,0x2572,0x2D31,0x30EE,0x30CB,0x30C9,0x30A9,0x41AC,0x34EB,0x30A9,0x30CB,0x2CEB,0x2CEC,0x292E,0x2970,0x29D1,0x2DD3,0x3A33,0x52D2,0x6731,0x6B72,0x6AB9,0x71DC,0x6DB1,0x65AA,0x618B,0x618B,0x5D8E,0x5DAF,0x620F,0x5A51,0x5E14,0x5E58,0x7258,0x6AF7,0x5F7B,0x5BBE,0x5FDE,0x637C,0x5AD7,0x5AF9,0x5F1B,0x62D8,0x66D7,0x6717,0x66F6,0x671A,0x73BE,0x7BDF,0x5ADF,0x5AFF,0x739F,0x777C,0x7B34,0x7EAE,0x7EB4,0x7259,0x6638,0x6A3B,0x627C,0x571E,0x537F,0x535E,0x579E,0x73FE,0x7BDC,0x5A97,0x471C,0x2F9F,0x2B3D,0x1DD5,0x1572,0x1551,0x0D2F,0x1E56,0x57FF,0x21D3,0x0D0F,0x269B,0x2AFE,0x165C,0x165B,0x125B,0x375F,0x4BBF,0x679E,0x5B7E,0x7FFE,0x7F58,0x79F0,0x6CAE,0x606C,0x5C8C,0x60EB,0x592B,0x44AA,0x3C47,0x3C28,0x3C28,0x4027,0x4028,0x4028,0x4028,0x4027,0x4028,0x4027,0x4028,0x4028,0x4027,
    0x25F3,0x21F3,0x21D3,0x2593,0x2593,0x2994,0x2D94,0x3532,0x3CF0,0x38AB,0x398E,0x30EC,0x30A9,0x30C9,0x30CA,0x2CCB,0x2D0C,0x2D2D,0x2D70,0x31D1,0x35F2,0x4A13,0x6234,0x6EF1,0x736F,0x6F16,0x767D,0x7A33,0x6DC9,0x69CB,0x65CC,0x65CE,0x5DF1,0x5E51,0x5E50,0x6277,0x66DD,0x5B3D,0x4F5D,0x575D,0x5B7C,0x5718,0x5AF9,0x5AD9,0x5656,0x5EFA,0x6739,0x62D5,0x6B19,0x739E,0x7BDF,0x6ABE,0x6E1F,0x6A5F,0x72DF,0x7B7F,0x7F7C,0x7F10,0x7ECF,0x7E78,0x65FA,0x5DDC,0x5A1D,0x56BF,0x5B9F,0x5FDF,0x5FDF,0x77FF,0x7BBB,0x5AB6,0x473C,0x2F9F,0x2B1D,0x1DF6,0x1994,0x1172,0x1150,0x0DB3,0x4BBF,0x36FA,0x08ED,0x2218,0x3B5F,0x1A7C,0x1E9D,0x169C,0x373E,0x63FF,0x67DF,0x579F,0x6BDF,0x7FFF,0x7ED4,0x794E,0x6CCD,0x690C,0x768D,0x76ED,0x554A,0x4068,0x3826,0x3826,0x3C27,0x3C27,0x4027,0x4027,0x3C27,0x4027,0x4428,0x4428,0x4428,0x4428,
    0x4991,0x39F2,0x2A54,0x2615,0x29D4,0x29B4,0x29D5,0x2DD6,0x3A5A,0x4DBB,0x40D0,0x30C9,0x30C9,0x30A9,0x2CAA,0x2CCB,0x2CEB,0x2D0D,0x2D2D,0x2D6F,0x35D0,0x4A11,0x5993,0x65F4,0x72D2,0x736F,0x7333,0x76DB,0x7A94,0x724A,0x6E0A,0x6A0C,0x620F,0x6672,0x6ED2,0x62B8,0x4F3D,0x473D,0x535D,0x4EB9,0x4A77,0x573B,0x56D9,0x5656,0x5AF9,0x5AF8,0x56B6,0x5B3A,0x6F9D,0x7FBF,0x6AFC,0x6E1A,0x79DF,0x7A1F,0x7E7F,0x7EFF,0x7F9F,0x7FB9,0x7F51,0x7ED5,0x7A9D,0x6A1E,0x629F,0x5F5F,0x6FFF,0x7FFF,0x679E,0x77FF,0x7FBC,0x66F5,0x473B,0x2F9F,0x271C,0x1DF6,0x19D5,0x1551,0x1551,0x0D71,0x335D,0x3B5D,0x0D0E,0x19B5,0x371D,0x1A7C,0x1E9C,0x1E9C,0x127C,0x439F,0x5FBF,0x57BF,0x5FDF,0x7BDF,0x7E98,0x79B2,0x7A33,0x716C,0x76AD,0x76CC,0x592A,0x4868,0x3C27,0x3826,0x3826,0x3C26,0x3C27,0x4027,0x4027,0x4428,0x4428,0x4428,0x4428,0x4428,
    0x4591,0x49D1,0x3A53,0x2E95,0x2E96,0x2E35,0x29D5,0x29D6,0x3297,0x3E7B,0x4977,0x38EC,0x30E9,0x30CA,0x2CAA,0x2CCB,0x30CC,0x30ED,0x310D,0x312D,0x314E,0x398F,0x45B0,0x5991,0x69F5,0x6ED5,0x7770,0x774F,0x7718,0x7AF7,0x72AB,0x6E6B,0x666E,0x6692,0x631A,0x475E,0x3F1C,0x4F5D,0x52FA,0x4A97,0x4EDA,0x4A77,0x4EB8,0x533B,0x56F8,0x5275,0x52FA,0x679E,0x7FDF,0x6ABC,0x6A35,0x7DBC,0x7D7F,0x79BF,0x7E3F,0x7EBF,0x7F5F,0x7FFE,0x7FF8,0x7F56,0x7F1E,0x733F,0x6F9F,0x7FDF,0x7FDF,0x7FDF,0x6F5E,0x7FDF,0x739D,0x66F6,0x4B5B,0x2F9F,0x2B1C,0x1DF6,0x1DF7,0x1572,0x1572,0x0D50,0x22DA,0x439E,0x1150,0x1174,0x32FD,0x1E7C,0x1A5B,0x1A7B,0x129C,0x3B7E,0x67BF,0x575F,0x53BF,0x6BDF,0x7F9F,0x7A77,0x7A53,0x75AE,0x712C,0x690B,0x58AA,0x4848,0x3C07,0x3C27,0x4027,0x4427,0x4828,0x4828,0x4428,0x4027,0x4027,0x4027,0x4028,0x4028,
    0x29F3,0x3213,0x3634,0x3274,0x2EB6,0x2AF8,0x32F8,0x3236,0x31D6,0x3A14,0x3DF3,0x3DB1,0x394C,0x350A,0x30CA,0x2CCB,0x2CCC,0x30ED,0x30ED,0x350D,0x350D,0x354E,0x356F,0x4590,0x59B2,0x65D4,0x6ED6,0x7792,0x778E,0x7736,0x7339,0x7351,0x6F10,0x5F39,0x435E,0x431D,0x4F5D,0x4EB9,0x4A98,0x571C,0x4E77,0x4A77,0x4B1B,0x4ED8,0x5274,0x4EF9,0x679E,0x7FDF,0x66FC,0x6276,0x7613,0x7D9E,0x79BE,0x79DC,0x7E5D,0x7E9E,0x7F1E,0x7FBE,0x7FFD,0x7FDE,0x7F9F,0x7FFF,0x7FDF,0x7BBF,0x6FDF,0x67BF,0x737E,0x7FFF,0x6B9C,0x5AF6,0x4B5C,0x2FBF,0x26FC,0x2217,0x1DF8,0x1572,0x1571,0x1150,0x1679,0x3FBF,0x1591,0x0D52,0x3B1D,0x26DD,0x163A,0x163A,0x0E7C,0x3B9F,0x6BBF,0x633E,0x4F9F,0x57BF,0x77DF,0x7FBE,0x7EB2,0x79AE,0x70CD,0x686C,0x584A,0x4829,0x4008,0x4008,0x4428,0x4829,0x4C29,0x4828,0x4027,0x4027,0x4027,0x4007,0x4027,0x3C27,
    0x25D3,0x25F4,0x2A15,0x2E55,0x2E76,0x2AD8,0x3F78,0x4F13,0x3E94,0x35F4,0x39F3,0x3E34,0x3E34,0x3DB0,0x352D,0x30EC,0x2CEB,0x30EC,0x30ED,0x30ED,0x350D,0x350D,0x354E,0x394F,0x4991,0x59B2,0x61D4,0x6E98,0x7773,0x7390,0x6F57,0x73BC,0x77DB,0x4F9E,0x435D,0x537E,0x4ED9,0x4ED9,0x52FB,0x4A15,0x4A98,0x471B,0x4678,0x4A35,0x46D9,0x679E,0x7B9E,0x6ADA,0x7376,0x7710,0x7E18,0x7DBE,0x763A,0x7E57,0x7E78,0x7E5C,0x7EBE,0x7F7E,0x7FFF,0x7FFF,0x7FFF,0x7FFF,0x7FDF,0x63DF,0x4FDF,0x4B7F,0x631E,0x7FFF,0x677A,0x56F7,0x4B5C,0x2F9F,0x26FB,0x1E17,0x1E18,0x1573,0x1572,0x114F,0x0E37,0x2F9F,0x19B2,0x0D31,0x2A7A,0x2EFD,0x121A,0x165B,0x0A7B,0x3B9F,0x63BF,0x4ADC,0x4B7F,0x57BF,0x5F9F,0x7FFF,0x7F77,0x79AC,0x70CC,0x684B,0x582A,0x4C09,0x4409,0x4809,0x4C29,0x4C29,0x4828,0x4427,0x4007,0x4027,0x4027,0x3C27,0x3826,0x3426,
    0x25B3,0x25D4,0x29F4,0x2A16,0x2E37,0x2E58,0x2E97,0x3AD6,0x4B14,0x46F4,0x3A74,0x3A33,0x3E33,0x3A55,0x3E33,0x3D90,0x390E,0x30ED,0x30ED,0x30ED,0x350D,0x3CEF,0x38EF,0x392E,0x414F,0x4D91,0x59D3,0x61D2,0x75F6,0x6F57,0x6FD9,0x73DB,0x6BFF,0x67DF,0x63BE,0x5B38,0x52F9,0x5B1C,0x4E35,0x4A98,0x4AFB,0x4677,0x4236,0x3EDA,0x5F9E,0x7B9E,0x563B,0x66B2,0x7FD2,0x7BF9,0x7AFA,0x7E1C,0x7DDA,0x79DB,0x7DFB,0x7E7E,0x7F5E,0x7FDF,0x7FFF,0x7FFF,0x7FFF,0x7FDD,0x7F9E,0x73BF,0x57BF,0x473F,0x5E5C,0x7FDF,0x6379,0x56F7,0x4F5C,0x339F,0x26FB,0x2217,0x1E18,0x1994,0x1572,0x112F,0x1236,0x2B9F,0x19D3,0x1152,0x1A19,0x22BC,0x163A,0x163A,0x0A5B,0x3F7E,0x5BBF,0x32BC,0x435E,0x5BBF,0x4F9F,0x6FBF,0x7F39,0x79D0,0x74CC,0x688E,0x584D,0x5008,0x4C09,0x4C2A,0x4C29,0x4828,0x4027,0x3C07,0x3C06,0x3C07,0x3827,0x3406,0x3005,0x2C05,
    0x25D4,0x25B4,0x29D4,0x29D6,0x2DD7,0x31F8,0x3618,0x3639,0x3A78,0x3EB7,0x4315,0x42D4,0x4253,0x4233,0x3E35,0x3A76,0x4212,0x454F,0x390F,0x350E,0x30ED,0x5135,0x65F7,0x4D2F,0x412E,0x494F,0x6691,0x6A0F,0x6E15,0x6E9A,0x777D,0x77FD,0x67FE,0x67FF,0x63DC,0x5F78,0x5F5C,0x4E75,0x4AB8,0x4AFB,0x4657,0x4636,0x3EB9,0x579E,0x73BF,0x527E,0x51F8,0x722B,0x7FA6,0x7BF6,0x7BBB,0x7ED4,0x7A55,0x7A58,0x7EFC,0x7FBE,0x7FFF,0x7FFF,0x7FFD,0x7FFD,0x7FFD,0x7FFD,0x7F9C,0x7F7F,0x6FFF,0x4F1F,0x665C,0x7FBE,0x5F5A,0x56F8,0x4B7C,0x339F,0x26DB,0x2217,0x1E18,0x19B5,0x1572,0x112E,0x1237,0x2FBF,0x19D3,0x1152,0x36FC,0x26DD,0x163B,0x163A,0x0A5B,0x439E,0x539F,0x433D,0x3AFC,0x53BF,0x4F9F,0x67BF,0x7FBF,0x75F6,0x74CE,0x688C,0x5C4C,0x5429,0x5029,0x4C29,0x4808,0x4007,0x3C06,0x3406,0x3405,0x3405,0x3005,0x2805,0x2804,0x2804,
    0x2635,0x2216,0x25B6,0x2996,0x2DB7,0x31B8,0x3DB8,0x41B9,0x41D8,0x41F7,0x3E57,0x42D7,0x42F6,0x46B4,0x4633,0x41F5,0x3E37,0x4674,0x51D1,0x4530,0x390F,0x352F,0x4A71,0x69EE,0x5D2C,0x492E,0x65F0,0x69B2,0x6613,0x7297,0x767C,0x6F7F,0x6BFF,0x63FC,0x53DD,0x63FF,0x4F78,0x4F37,0x4F1B,0x4A97,0x4A56,0x42BA,0x579E,0x7B9E,0x5A9C,0x5A38,0x698F,0x718D,0x7AE2,0x7FC4,0x7FF1,0x7F95,0x7F36,0x7F7D,0x7BDF,0x7BFF,0x7FFF,0x7FDD,0x7FDB,0x7FDB,0x7FFD,0x7FFE,0x7FFE,0x7F9E,0x7FDF,0x677E,0x72BB,0x7FBF,0x5F1A,0x5719,0x437E,0x339F,0x26BA,0x2217,0x1E18,0x1594,0x1571,0x112E,0x1A78,0x2F9F,0x1193,0x1153,0x36FC,0x26BC,0x165C,0x163A,0x127B,0x47BF,0x435E,0x433E,0x473D,0x32DB,0x433D,0x63BF,0x7B9F,0x75D7,0x708E,0x686B,0x584A,0x502A,0x4C09,0x4808,0x4007,0x3806,0x3406,0x3005,0x2C05,0x2C04,0x2804,0x2404,0x2804,0x2404,
    0x2D92,0x25F6,0x2618,0x29F8,0x2DB8,0x3578,0x49D8,0x4D98,0x4957,0x4D97,0x4DB7,0x49F8,0x4A58,0x4AD6,0x4AF4,0x4A94,0x41F5,0x39F7,0x4656,0x5653,0x5590,0x4510,0x38EE,0x412E,0x512D,0x554D,0x5931,0x6155,0x7215,0x6A78,0x767D,0x6E7F,0x635C,0x63BA,0x63FD,0x4BDB,0x5FFC,0x5BDB,0x4EF7,0x4E76,0x4ADA,0x5F9E,0x777D,0x61FB,0x65D7,0x764B,0x7628,0x71AD,0x75EB,0x7F8B,0x7FB0,0x7FDA,0x7FFF,0x7FFF,0x7BBE,0x7FDF,0x7FDE,0x7F9E,0x7F9B,0x7FBC,0x7FFE,0x7FFE,0x7FFF,0x7FFD,0x7FFC,0x6F7F,0x7B5A,0x7FFE,0x62FB,0x571A,0x437E,0x339F,0x269A,0x2217,0x1E18,0x19B4,0x1572,0x0D2E,0x22B9,0x2F7F,0x1172,0x1574,0x269C,0x22BC,0x165B,0x123B,0x129C,0x4FDF,0x3B3E,0x32FE,0x4F9F,0x4B3D,0x539E,0x579F,0x7F7E,0x79D8,0x7090,0x646B,0x584B,0x502A,0x4808,0x4407,0x3806,0x3405,0x2C05,0x2804,0x2804,0x2404,0x2404,0x2404,0x2404,0x2404,
    0x3130,0x3132,0x3155,0x2DD7,0x2A39,0x3237,0x41F6,0x4975,0x5136,0x5537,0x5977,0x5DD5,0x55D5,0x5217,0x5277,0x4ED5,0x4AD3,0x4654,0x39F6,0x3E36,0x5293,0x5E11,0x5151,0x4111,0x3D10,0x4530,0x5173,0x65FA,0x569B,0x5A9B,0x763B,0x767C,0x6258,0x5F1B,0x535A,0x57FD,0x5BFD,0x57FB,0x4F79,0x531C,0x639F,0x777E,0x5DDA,0x5978,0x6DD0,0x768A,0x7A88,0x75EB,0x7AB3,0x7FB8,0x7FDE,0x7FFF,0x7FFB,0x7FD6,0x7FDA,0x7FFF,0x7FBF,0x7F9E,0x7F5B,0x7F7C,0x7FDD,0x7FFD,0x7FFE,0x7FFF,0x7FFE,0x671C,0x7FDB,0x7FFF,0x62DA,0x5B5B,0x3B9F,0x337F,0x2679,0x2217,0x2218,0x1994,0x1571,0x112F,0x1AFC,0x1AFD,0x1151,0x15B6,0x229C,0x229C,0x1A5B,0x123B,0x1ABC,0x4FDF,0x373E,0x331E,0x3F5F,0x4F9F,0x4B7F,0x539F,0x7B7F,0x7DB8,0x7493,0x6871,0x582C,0x4C29,0x4408,0x3C07,0x3406,0x2C05,0x2804,0x2404,0x2404,0x2004,0x2004,0x2004,0x2404,0x2404,
    0x2D0D,0x2D2F,0x3112,0x3513,0x3535,0x31F6,0x3697,0x4276,0x51D5,0x6136,0x6594,0x6B15,0x5F58,0x5653,0x55D4,0x5616,0x5276,0x4EF5,0x46F3,0x3E55,0x3A16,0x4A76,0x6234,0x5D73,0x4914,0x4134,0x45B9,0x4ABD,0x3EBB,0x527B,0x729B,0x7217,0x667A,0x6238,0x5E79,0x575D,0x53DB,0x53DA,0x5BFE,0x6BFF,0x7F9F,0x71DC,0x617A,0x6992,0x7190,0x71CF,0x764D,0x7EF2,0x779D,0x7FFF,0x7FBF,0x7BBE,0x7FD6,0x7F72,0x7FDC,0x7FDE,0x7FBE,0x7F9F,0x7F5E,0x7F3C,0x7F9B,0x7FDB,0x7FBD,0x7FDF,0x7BFF,0x7379,0x7FD8,0x7FFF,0x66D9,0x5B5C,0x379F,0x2F7F,0x2678,0x2218,0x1DF7,0x1573,0x1550,0x1150,0x339F,0x1EBA,0x0D30,0x19D7,0x26BC,0x229C,0x1A3A,0x161A,0x1EFE,0x43BF,0x3F5E,0x3F5E,0x4B9F,0x477F,0x435F,0x4F7E,0x775F,0x79DC,0x653B,0x5CD9,0x504E,0x4829,0x4008,0x3807,0x3005,0x2804,0x2404,0x2004,0x2003,0x2003,0x2004,0x2004,0x2404,0x2404,
    0x30C9,0x30CB,0x30ED,0x3110,0x3512,0x3133,0x2D95,0x31F7,0x3E56,0x5A54,0x7270,0x7732,0x639E,0x575A,0x56B6,0x5A12,0x55F4,0x5255,0x52D5,0x4F34,0x46D5,0x3A37,0x4239,0x5E57,0x65D6,0x55B9,0x46BE,0x3EFC,0x3ABC,0x4ABC,0x5E79,0x6A58,0x6A58,0x6DB5,0x6639,0x5657,0x46D9,0x53DD,0x6FFF,0x77FF,0x6B9E,0x727E,0x6598,0x6595,0x6614,0x72EF,0x7750,0x6B17,0x5A7A,0x625C,0x735C,0x7FDF,0x7F9F,0x7EFB,0x7F7D,0x7F9C,0x7F9B,0x7F7D,0x7F7F,0x7F5C,0x7F58,0x7F98,0x7FBA,0x7FBD,0x7BFF,0x6FFE,0x7BDB,0x7FDE,0x66F8,0x577C,0x337F,0x337F,0x2678,0x2218,0x19D6,0x1572,0x112F,0x19D3,0x43DF,0x19D4,0x0D10,0x2A7B,0x2F1D,0x1E9C,0x165A,0x123A,0x2F5E,0x337F,0x371E,0x437F,0x477F,0x477F,0x435F,0x4F5E,0x737F,0x6F3F,0x55BB,0x4CF2,0x4C6C,0x4829,0x3C08,0x3406,0x2C05,0x2804,0x2004,0x2004,0x2003,0x2003,0x2003,0x2004,0x2404,0x2404,
    0x3468,0x3088,0x30A9,0x30CB,0x30ED,0x312E,0x354E,0x3550,0x3592,0x4251,0x56B2,0x66B3,0x6A94,0x5E75,0x52FB,0x56FA,0x5674,0x5632,0x5A53,0x56B5,0x5335,0x4F36,0x42D8,0x3E7A,0x52BB,0x6F3C,0x4F9D,0x371C,0x3ADC,0x4B3D,0x3E38,0x567A,0x6995,0x71D8,0x69B7,0x5618,0x3AFC,0x57DF,0x7FBF,0x6BDC,0x67FC,0x6BBF,0x671D,0x62B8,0x6B11,0x730F,0x62FA,0x4E33,0x5E77,0x559C,0x5A57,0x6FB2,0x7BB4,0x7F9D,0x7F9F,0x7F9D,0x7F7A,0x7F79,0x7F7D,0x7F9E,0x7F7B,0x7F79,0x7FB9,0x7FBB,0x7BDF,0x6FFF,0x7BFF,0x7BDE,0x6AF8,0x5B9D,0x337F,0x377F,0x2658,0x2218,0x19F7,0x1572,0x110E,0x2677,0x3B7E,0x112F,0x1154,0x229C,0x1E9C,0x26BC,0x163A,0x0E7C,0x377F,0x3B5F,0x371D,0x3B1D,0x477E,0x4B7F,0x435F,0x4F5E,0x739E,0x6F7E,0x5DB7,0x50EF,0x4C8B,0x4429,0x3C29,0x3408,0x2C05,0x2404,0x2004,0x2004,0x2004,0x2003,0x2004,0x2004,0x2404,0x2404,
    0x3067,0x3467,0x3067,0x3068,0x3088,0x30C9,0x350A,0x394B,0x3D6D,0x418F,0x45B1,0x4E31,0x5EB1,0x5A92,0x5672,0x56B6,0x5717,0x5B15,0x62B2,0x5E72,0x5A75,0x5AF6,0x5376,0x4B78,0x471C,0x4BBE,0x5FFC,0x53BB,0x3F5D,0x3EBA,0x3E9B,0x4E17,0x55F7,0x65D8,0x75D9,0x62DC,0x577D,0x777D,0x729C,0x5EDE,0x67DD,0x6FDA,0x6FFC,0x73D9,0x7733,0x76FA,0x565A,0x514F,0x6A32,0x61BA,0x5DB9,0x6613,0x666B,0x7727,0x7B8E,0x7FB7,0x7F9F,0x7F7C,0x7F59,0x7F7A,0x7F9A,0x7F9A,0x7F97,0x7FD8,0x73BE,0x5FBE,0x7BFF,0x7BDE,0x6AF8,0x579D,0x337F,0x335E,0x2237,0x1E18,0x19D6,0x1572,0x112E,0x373D,0x2699,0x0CEE,0x15D7,0x1E9C,0x163B,0x26DD,0x165B,0x1ADD,0x339F,0x2F1E,0x4F7E,0x3AFB,0x2A7A,0x4B7F,0x477F,0x4F5E,0x7B7E,0x7235,0x618E,0x592C,0x4CAA,0x4449,0x3808,0x3007,0x2C05,0x2805,0x2404,0x2004,0x2004,0x2004,0x2004,0x2404,0x2404,0x2404,
    0x3047,0x2C46,0x2C46,0x2C66,0x2C67,0x3088,0x30A9,0x34C9,0x38EA,0x410D,0x4510,0x4950,0x49D0,0x4E70,0x5291,0x5294,0x4EB4,0x56F6,0x5F37,0x6315,0x62D4,0x5E96,0x5AB8,0x5359,0x5BFC,0x5FFE,0x5FFC,0x5FFC,0x5FDD,0x473C,0x42BC,0x4617,0x4A58,0x49D7,0x665B,0x779E,0x7BBB,0x7A74,0x7B1A,0x6E79,0x6ED9,0x779A,0x77F8,0x77FA,0x77DD,0x6B3F,0x4D99,0x4D15,0x5D54,0x69B3,0x65B0,0x65AF,0x69AF,0x720A,0x7244,0x76C2,0x7B4A,0x7F76,0x7F9C,0x7F7B,0x7F99,0x7FD9,0x7FB6,0x7FF3,0x6F9A,0x537D,0x77FF,0x7FBE,0x6AF8,0x539E,0x337F,0x2F5E,0x2217,0x1E18,0x19B4,0x112F,0x19B1,0x3B9F,0x1591,0x1110,0x1E5B,0x1E9C,0x163A,0x26BC,0x127C,0x231D,0x479F,0x2EFD,0x3B1D,0x4B7E,0x32BB,0x4B7F,0x477F,0x537E,0x7F5D,0x7631,0x65AE,0x592C,0x50AA,0x4449,0x3808,0x3407,0x2C06,0x2805,0x2805,0x2404,0x2004,0x2004,0x2004,0x2404,0x2404,0x2404,
    0x2C47,0x2847,0x2C48,0x2C68,0x3067,0x3067,0x3088,0x3088,0x3489,0x38AA,0x3CAD,0x40F0,0x4132,0x49AF,0x520C,0x526D,0x52D1,0x5AF4,0x5EB6,0x62F7,0x6357,0x6317,0x5EB9,0x5AFB,0x5BDD,0x6BFE,0x6FFD,0x67FE,0x5BBB,0x57DD,0x473B,0x42DC,0x427A,0x3DF7,0x4A99,0x73FF,0x7F37,0x7E6D,0x7ECE,0x7EEB,0x7ECE,0x7EB5,0x7F5C,0x7BFC,0x77FC,0x5BDF,0x4EBF,0x4D5B,0x5538,0x5D95,0x5970,0x61AF,0x69AD,0x69AD,0x69AB,0x6DC8,0x7203,0x7283,0x7729,0x7FB2,0x7F9B,0x7FBD,0x7FFB,0x7FF9,0x7376,0x6756,0x7FFC,0x77BD,0x62F8,0x4F9F,0x337F,0x2F3E,0x2239,0x1DF7,0x1572,0x110D,0x2AB9,0x2F1C,0x0D0D,0x1594,0x1E7C,0x165B,0x165A,0x26DD,0x0E7C,0x2B5E,0x2F1E,0x3F3E,0x4B5D,0x2A9A,0x32DB,0x4B7F,0x475E,0x537E,0x7F3C,0x75F3,0x6172,0x50EC,0x4889,0x4449,0x3C08,0x3407,0x3006,0x2C06,0x2805,0x2805,0x2405,0x2404,0x2404,0x2404,0x2404,0x2404,
    0x3089,0x28CE,0x28D0,0x30AF,0x30AD,0x348B,0x3489,0x3468,0x3468,0x3889,0x38AA,0x38AC,0x3CCD,0x450D,0x496F,0x49B0,0x4E10,0x5A91,0x62F2,0x66D4,0x62B7,0x5ED9,0x5EFA,0x637B,0x67BE,0x6FFF,0x73FE,0x73DD,0x6FDB,0x5BFB,0x4FF9,0x53DF,0x433E,0x3E59,0x4AFB,0x77FF,0x7F37,0x7AA8,0x7FA3,0x7FC1,0x7F48,0x7ED1,0x7F16,0x7F7C,0x7BDF,0x5FDF,0x4FBF,0x4EDF,0x51BD,0x559A,0x5953,0x5970,0x618F,0x618C,0x61AB,0x658A,0x696A,0x6D49,0x6DC5,0x7284,0x6AAA,0x6EB7,0x6F5F,0x7BFF,0x7379,0x7351,0x7FFB,0x739C,0x5EF8,0x4B7E,0x377F,0x2B3E,0x1E39,0x19D6,0x152F,0x1591,0x335F,0x19D5,0x0CED,0x2218,0x26DD,0x165B,0x165A,0x26DD,0x1AFD,0x335F,0x32FE,0x3F3E,0x4F9F,0x3AB9,0x2E99,0x4B7F,0x477E,0x5B5D,0x7F3C,0x6E78,0x59FA,0x50F4,0x488C,0x4429,0x3C29,0x3808,0x3407,0x3006,0x2C06,0x2805,0x2805,0x2804,0x2804,0x2804,0x2404,0x2404,
    0x44C9,0x454F,0x2DB5,0x31B5,0x3195,0x3556,0x38D2,0x38AE,0x388B,0x3889,0x3889,0x3889,0x34AA,0x38CB,0x3D10,0x3D32,0x3D72,0x41D3,0x4A52,0x56B2,0x5ED4,0x5AB9,0x5ADB,0x6B7D,0x73BF,0x77DF,0x73BF,0x773E,0x7BDE,0x67FA,0x5BFC,0x5BFE,0x4BFD,0x3F3D,0x535E,0x7BFF,0x7717,0x7B2B,0x7FE5,0x7FE0,0x7FA2,0x7F2B,0x7F51,0x723A,0x65FE,0x6BBF,0x5FDF,0x53BF,0x577F,0x525F,0x555A,0x5554,0x5D50,0x6E95,0x620D,0x5D6A,0x61AB,0x65A8,0x5909,0x552A,0x4D0C,0x4530,0x4178,0x4E3C,0x5B1E,0x6F9C,0x7FFE,0x779A,0x5AF8,0x63BF,0x4FBF,0x2F1D,0x19F7,0x1994,0x110E,0x2699,0x26DD,0x110D,0x110F,0x1E17,0x1EBD,0x123A,0x163A,0x271E,0x2F7F,0x2F1E,0x3F3E,0x3F3E,0x371E,0x4B5E,0x3AFB,0x433F,0x3EFC,0x6F9F,0x7EF8,0x6E76,0x59FE,0x50F8,0x488D,0x442A,0x4009,0x3C09,0x3808,0x3408,0x3007,0x2C06,0x3006,0x2C05,0x2805,0x2804,0x2404,0x2404,
    0x4088,0x54EA,0x5190,0x39F6,0x41F4,0x3A36,0x2E1A,0x3178,0x3515,0x38D1,0x38AD,0x34AA,0x34A9,0x30AA,0x34CB,0x390D,0x392F,0x3950,0x3992,0x3DD4,0x4634,0x4A98,0x535C,0x779E,0x73DF,0x77BF,0x733F,0x76BF,0x7B7E,0x6BBB,0x6BFE,0x63FE,0x4FFC,0x3FFA,0x57DE,0x7FFF,0x7318,0x774F,0x7FE7,0x7FE2,0x7FE0,0x7F82,0x7ACF,0x61D1,0x51D6,0x4E7C,0x5B9F,0x63FF,0x67FF,0x5FBF,0x4E7F,0x497C,0x4CF7,0x6A94,0x6FB3,0x558F,0x596C,0x59E9,0x4D4B,0x494B,0x3D10,0x30B2,0x3533,0x39D8,0x427E,0x6F5E,0x7FFE,0x7378,0x675A,0x5F7E,0x435D,0x331E,0x19F7,0x1551,0x1572,0x2B1E,0x15B3,0x0CCC,0x2218,0x227B,0x123A,0x163A,0x165B,0x2F7F,0x2F5F,0x26BD,0x3B1E,0x433E,0x32FE,0x3B1E,0x433D,0x36BC,0x5ADB,0x7F7D,0x7E97,0x7613,0x6156,0x548F,0x504C,0x482B,0x400A,0x3C09,0x3C09,0x3809,0x3408,0x3407,0x3407,0x3006,0x2C05,0x2804,0x2404,0x2404,
    0x3047,0x3888,0x48A9,0x490E,0x4173,0x51B1,0x4654,0x3EDB,0x3A9B,0x31F9,0x39B6,0x3992,0x354E,0x310A,0x34EA,0x34CB,0x350D,0x350C,0x390E,0x3D31,0x4154,0x49D8,0x5EDA,0x731D,0x739F,0x7BFF,0x7B9D,0x771E,0x76DF,0x6F3E,0x6BFF,0x67FE,0x5BFC,0x47FB,0x63FF,0x7FFF,0x733C,0x7777,0x7FEB,0x7FE3,0x7FE0,0x7F84,0x6A69,0x5E25,0x5A2D,0x51D4,0x461A,0x56FF,0x77FF,0x6FFF,0x5BFF,0x4EDF,0x497D,0x4D16,0x5E32,0x52D5,0x666D,0x4DCC,0x456C,0x454E,0x38F1,0x34D4,0x4EDC,0x571C,0x5E79,0x7B7D,0x773B,0x777C,0x4AD9,0x1592,0x1172,0x1993,0x1992,0x1130,0x1E5A,0x229B,0x0CCB,0x1173,0x26BC,0x1A5B,0x121A,0x121A,0x1EDD,0x4FFF,0x2ADC,0x227C,0x331E,0x32DD,0x32FD,0x36FD,0x435E,0x3A7A,0x735D,0x7F1E,0x7EBA,0x7990,0x70ED,0x646C,0x584C,0x502B,0x440A,0x4029,0x3C29,0x3809,0x3808,0x3408,0x3407,0x3406,0x3006,0x2C05,0x2404,0x2404,
    0x3046,0x2C46,0x3047,0x3868,0x3C8B,0x40EF,0x512E,0x55F2,0x3E77,0x2E79,0x32B9,0x36B7,0x3A93,0x3E2E,0x39CD,0x394C,0x3D0C,0x39B3,0x39B5,0x40EE,0x4532,0x5D99,0x6A3A,0x52DC,0x4EDE,0x637F,0x72FC,0x7FFE,0x7B5E,0x6F3F,0x6FBF,0x63BE,0x57DC,0x53DC,0x6FFF,0x7FFF,0x679E,0x77BC,0x7FF2,0x7FE7,0x7FE3,0x6EEC,0x6244,0x62C2,0x5A26,0x518C,0x5172,0x5178,0x625E,0x77BF,0x67FF,0x63FF,0x573F,0x461D,0x4598,0x4A32,0x56D1,0x49AF,0x412F,0x3CF2,0x3536,0x329E,0x4E7D,0x7679,0x7F9D,0x731C,0x6F3D,0x3E77,0x1550,0x1550,0x112F,0x1551,0x110E,0x19D4,0x26DE,0x1550,0x110E,0x267B,0x22BD,0x1A7B,0x1E7B,0x1A9C,0x377F,0x63FF,0x373D,0x26BC,0x371E,0x3B1E,0x371E,0x371D,0x435E,0x4ADB,0x6F3C,0x7EBE,0x79D8,0x7931,0x752F,0x70CE,0x5C4C,0x502C,0x480A,0x402A,0x3C2A,0x3C09,0x3809,0x3408,0x3407,0x3407,0x3006,0x2C05,0x2804,0x2404,
    0x3047,0x3046,0x3046,0x3047,0x3447,0x3468,0x3C8A,0x48AA,0x48ED,0x3D52,0x31D6,0x2A99,0x2EB5,0x3EB1,0x42F1,0x3E8F,0x460D,0x5294,0x4E58,0x4D52,0x5574,0x61B8,0x525A,0x3AFD,0x36FD,0x4B3D,0x563B,0x6F5F,0x72FD,0x73DF,0x73DF,0x733E,0x671D,0x5F7D,0x73FF,0x7FFF,0x639E,0x73DC,0x7FF6,0x7FF1,0x7394,0x5272,0x6722,0x6700,0x5E43,0x55E6,0x55AB,0x594F,0x5553,0x567F,0x6B5F,0x6FFF,0x67FF,0x57BF,0x3EFD,0x3238,0x4612,0x45F3,0x3D12,0x4196,0x46DD,0x525C,0x7A9C,0x779E,0x673C,0x673C,0x2A15,0x1130,0x1550,0x114F,0x1572,0x154F,0x1550,0x2ADD,0x1DF6,0x10EC,0x1E18,0x26DD,0x1E7C,0x1E9C,0x1E9C,0x1ADD,0x43BF,0x57FF,0x3F7F,0x2EFD,0x331D,0x3B3E,0x371D,0x36FD,0x3F3E,0x431D,0x6F5E,0x7E7A,0x7913,0x7490,0x7592,0x6CB0,0x582C,0x4C0B,0x440A,0x402A,0x3C2A,0x3C29,0x3809,0x3408,0x3408,0x3408,0x3407,0x2C06,0x2805,0x2404,
    0x3447,0x3447,0x3447,0x3447,0x3447,0x3447,0x3847,0x3868,0x3C68,0x3C8A,0x38AD,0x34F2,0x2D54,0x2DD4,0x3AB5,0x3AD4,0x3EF3,0x4EEF,0x568D,0x5A50,0x5A13,0x5A79,0x3EFC,0x333D,0x373E,0x4B1C,0x4A7A,0x4EFE,0x463B,0x5B1F,0x6B7F,0x737F,0x72FF,0x6B3F,0x73FF,0x7FFF,0x637D,0x73DD,0x7FF7,0x7BFA,0x573D,0x3F19,0x5BAB,0x6741,0x5A65,0x59E6,0x5DA8,0x5D4A,0x4D0D,0x39F9,0x35FE,0x533F,0x63FF,0x67FF,0x63FF,0x375E,0x2DF9,0x4193,0x4618,0x571D,0x5E5B,0x7AFC,0x737E,0x631C,0x571B,0x21B3,0x1130,0x1550,0x152F,0x1573,0x112F,0x0CEC,0x1E5A,0x1A19,0x0CEC,0x1595,0x22BD,0x165B,0x123B,0x123A,0x061A,0x271D,0x3F9F,0x375E,0x2EFD,0x2EFD,0x331E,0x32FD,0x2EDD,0x2EBD,0x371E,0x46FD,0x7BBF,0x7EDA,0x78D1,0x74F1,0x6C6E,0x602B,0x540A,0x4C0A,0x440A,0x402A,0x3C2A,0x3C2A,0x3C29,0x3428,0x3028,0x3828,0x3427,0x2C06,0x2805,0x2404,
    0x3447,0x3447,0x3448,0x3848,0x3848,0x3848,0x3848,0x3848,0x3848,0x3C48,0x3C48,0x3869,0x346A,0x2C8C,0x2CEE,0x3151,0x35D5,0x3696,0x3B15,0x4312,0x4F53,0x5339,0x3B7D,0x3B9D,0x439E,0x46DB,0x46DB,0x4AFD,0x363A,0x42FE,0x4EBD,0x529E,0x529E,0x6B5F,0x7FFF,0x7FDF,0x6B3D,0x6FDD,0x7FF8,0x633E,0x471F,0x379F,0x3F98,0x6BC6,0x6B23,0x5E29,0x656C,0x612B,0x492C,0x39F5,0x2DB7,0x2ABB,0x339F,0x53FE,0x6BFF,0x6BFF,0x4B3E,0x4ADA,0x4EFC,0x5A7B,0x7B5D,0x6F5D,0x5F3D,0x46B9,0x1951,0x1130,0x1550,0x112F,0x1594,0x1572,0x10EB,0x2679,0x1E5B,0x10EE,0x1552,0x229D,0x1E9C,0x165B,0x165B,0x0E3A,0x16BC,0x43BF,0x331D,0x3B3D,0x1E38,0x2259,0x2659,0x2238,0x2A5A,0x329C,0x3B3D,0x6B7E,0x7FFF,0x7F18,0x790E,0x708C,0x686B,0x5C29,0x546D,0x4C2C,0x440A,0x402A,0x3C2A,0x3C2A,0x3C29,0x3408,0x3428,0x3828,0x3828,0x3006,0x2C05,0x2805,
    0x3447,0x3447,0x3447,0x3848,0x3848,0x3848,0x3C48,0x3C49,0x3C49,0x3C49,0x3848,0x3427,0x3847,0x3447,0x2C47,0x2C49,0x306D,0x30D0,0x31D5,0x3257,0x42F9,0x4F9C,0x5FFF,0x67FC,0x5BFD,0x3F19,0x435C,0x46DC,0x3A7C,0x42DE,0x52BC,0x4E5B,0x41FA,0x5AFD,0x7FDF,0x7FBF,0x6B3E,0x77DB,0x6F9C,0x42DF,0x3B7F,0x377F,0x339F,0x4BFB,0x6BEE,0x6B4A,0x65D1,0x6130,0x492B,0x31F5,0x35F2,0x265A,0x1EBD,0x271C,0x4BBF,0x6FFF,0x77FF,0x637F,0x66BC,0x7B9D,0x6F5B,0x635D,0x3697,0x112F,0x1550,0x1550,0x1550,0x15B5,0x1571,0x0CCB,0x1A17,0x2EFE,0x1130,0x110F,0x1E5B,0x22BD,0x165C,0x165C,0x125B,0x0A7C,0x3FBF,0x373D,0x2ABC,0x439E,0x2278,0x2ABC,0x2659,0x1DF6,0x2E3B,0x369C,0x4F3D,0x7F7F,0x7E36,0x79F3,0x78EC,0x74A9,0x74C9,0x6489,0x542A,0x482A,0x442A,0x402A,0x3C2A,0x3C2A,0x3C29,0x3007,0x3428,0x3828,0x3828,0x3427,0x2C26,0x2C26,
    0x3427,0x3427,0x3447,0x3447,0x3847,0x3848,0x3848,0x3C48,0x3C49,0x3C48,0x3828,0x3427,0x3C6C,0x40F5,0x3427,0x2C26,0x2C27,0x2C48,0x346A,0x3CF0,0x5577,0x3EB8,0x379C,0x53DE,0x6FFE,0x4FB9,0x57FD,0x4B79,0x3F5A,0x477C,0x4EFC,0x567B,0x4619,0x4F3D,0x6FDF,0x737F,0x66DE,0x7BBE,0x4AFF,0x3B3F,0x373F,0x375F,0x43BF,0x43FF,0x4BFF,0x67F2,0x630D,0x49D1,0x394F,0x31D4,0x2DF5,0x1DDC,0x21FB,0x223B,0x271E,0x4BDF,0x5B9F,0x6B9F,0x7FBE,0x6F3B,0x573C,0x2A36,0x0D2F,0x1550,0x154F,0x1571,0x19D6,0x1571,0x0CCB,0x19F6,0x22BE,0x1152,0x110E,0x1A19,0x1E9D,0x165B,0x167C,0x125C,0x0A7C,0x2B5E,0x375D,0x26BC,0x2ADD,0x373E,0x3B1B,0x1A17,0x2238,0x2E9B,0x325B,0x3EBB,0x737E,0x7E9B,0x7935,0x74AF,0x708B,0x7088,0x7DCA,0x7149,0x5028,0x4409,0x402A,0x3C29,0x3C2A,0x3C2A,0x3829,0x2C07,0x3828,0x3828,0x3828,0x3427,0x3027,0x2C26,
    0x3427,0x3026,0x3026,0x3027,0x3427,0x3027,0x3427,0x3C48,0x3C49,0x3C29,0x3C29,0x4029,0x444B,0x48B1,0x444A,0x3026,0x3027,0x3027,0x3428,0x4853,0x6138,0x3637,0x271C,0x1EDA,0x377D,0x2F16,0x57BC,0x77FA,0x77FA,0x6BFC,0x53BA,0x4338,0x36D7,0x4F7D,0x6BFF,0x675F,0x529F,0x4EFE,0x2E9D,0x373F,0x3F3F,0x3F5F,0x4B9F,0x4BBF,0x47FF,0x4BFF,0x47B9,0x2EF6,0x1E39,0x2618,0x1E3A,0x1DFC,0x2578,0x25F7,0x331D,0x36FE,0x67DF,0x7BBD,0x6B3A,0x535C,0x1DD4,0x112F,0x1950,0x154F,0x1572,0x19F7,0x1992,0x152E,0x15F7,0x1E7B,0x1592,0x10EC,0x1DF7,0x26FD,0x165C,0x165C,0x167C,0x0A5B,0x273E,0x3B5E,0x1E7A,0x2ADC,0x2EFD,0x2EFD,0x3F3D,0x2E57,0x2EBB,0x325C,0x369C,0x571C,0x7F1D,0x79D4,0x7636,0x684C,0x644A,0x604A,0x6489,0x6089,0x4828,0x402A,0x402A,0x3C29,0x3C29,0x3C29,0x2C07,0x2C27,0x3428,0x3427,0x3427,0x3427,0x3026,0x3026,
    0x3026,0x3026,0x2C25,0x2C26,0x2C26,0x2C26,0x3027,0x3848,0x3848,0x3828,0x3C29,0x402A,0x442B,0x4429,0x4028,0x3827,0x3C47,0x3C47,0x3C29,0x5871,0x65B5,0x2A37,0x22BD,0x1A5B,0x2B3E,0x2214,0x2AFA,0x3719,0x5B78,0x7BF8,0x7BF9,0x6BF8,0x4FB8,0x5FDC,0x73FF,0x637F,0x427F,0x433D,0x267D,0x261F,0x2E9F,0x433F,0x4F9F,0x479F,0x4BBF,0x43BF,0x33BF,0x2FBF,0x233E,0x231E,0x1B7E,0x1A7C,0x2998,0x1DDB,0x3A5D,0x739F,0x777B,0x6B5A,0x475C,0x15B3,0x112F,0x1550,0x1550,0x1593,0x19D7,0x1572,0x19D4,0x15D5,0x1593,0x112E,0x10C9,0x1130,0x2EBB,0x1EDE,0x165C,0x165A,0x0A3A,0x1EFD,0x375E,0x229B,0x229C,0x2ADC,0x26DC,0x2F1D,0x2A9B,0x3F3D,0x2A5C,0x2E7C,0x42FB,0x779E,0x7E19,0x7CEF,0x706B,0x5C4A,0x542A,0x504A,0x4C2A,0x4409,0x444A,0x448B,0x3809,0x3829,0x3828,0x3027,0x2805,0x3027,0x3427,0x3427,0x3427,0x3427,0x3427,0x3427,
    0x2C25,0x2C25,0x2825,0x2C26,0x3026,0x3027,0x3027,0x3427,0x3427,0x3027,0x3828,0x402A,0x402A,0x402A,0x4029,0x4028,0x4027,0x4028,0x4448,0x5C6E,0x5DF7,0x2A57,0x1E9C,0x1A7C,0x2F3E,0x25F4,0x2EB9,0x227A,0x1E7A,0x32F7,0x4B15,0x5F96,0x63D8,0x7BFD,0x7FFF,0x6FDF,0x46DF,0x3EFE,0x2E7E,0x261E,0x225E,0x2A7E,0x3ADF,0x477F,0x4BBF,0x3F9F,0x3B9F,0x3FBF,0x33BF,0x3FBF,0x3FFF,0x26FE,0x1DFD,0x427E,0x77BF,0x6F7B,0x635B,0x3ADA,0x11B3,0x1550,0x1550,0x1550,0x1594,0x15D6,0x1151,0x15B4,0x439F,0x2ABA,0x0CCC,0x10C9,0x112F,0x1DD6,0x2AFD,0x167C,0x167C,0x0E3A,0x22FD,0x3B7E,0x227A,0x227B,0x26BC,0x26BC,0x229B,0x2EDC,0x225A,0x223A,0x265B,0x2A9C,0x5F5D,0x7EDE,0x7D15,0x788D,0x642A,0x502A,0x4409,0x4009,0x400A,0x3C29,0x3829,0x3828,0x3828,0x3847,0x2806,0x2405,0x2C26,0x3427,0x3427,0x3827,0x3827,0x3827,0x3827,0x3827,
    0x2805,0x2805,0x2825,0x2C26,0x3026,0x3427,0x3427,0x3828,0x3428,0x3027,0x3427,0x3C28,0x4029,0x442A,0x4429,0x4849,0x4429,0x4829,0x5049,0x60AD,0x61B5,0x2A37,0x333E,0x1A7C,0x335F,0x2A15,0x2658,0x267B,0x1E39,0x229B,0x1E17,0x1DF2,0x2A72,0x67BA,0x7BFC,0x77DC,0x6B9B,0x531A,0x3A5B,0x2DDC,0x227C,0x1E5D,0x1E7E,0x22DF,0x373F,0x47BF,0x47BF,0x5BFF,0x43DF,0x4BDF,0x5BFF,0x2B3F,0x4F3F,0x73FF,0x537C,0x5B7D,0x3258,0x1151,0x1550,0x154F,0x1550,0x15B5,0x15B6,0x1130,0x0994,0x2F3E,0x57FF,0x2678,0x08CB,0x1151,0x2A9B,0x1E9C,0x167C,0x165B,0x0E1A,0x1EBC,0x3F9E,0x227A,0x1E7B,0x1E5A,0x26BC,0x269B,0x227A,0x2EBB,0x267B,0x2A5B,0x2EBC,0x46DB,0x7F7F,0x79FD,0x7953,0x6C2B,0x582A,0x4809,0x4409,0x4009,0x3C09,0x3829,0x3428,0x3028,0x3027,0x2826,0x2405,0x2C26,0x3427,0x3427,0x3827,0x3827,0x3C47,0x3C48,0x3C28,0x3827,
    0x2804,0x2805,0x2C25,0x2C25,0x3026,0x3427,0x3427,0x3427,0x3427,0x3427,0x3428,0x3C28,0x4029,0x4429,0x4829,0x4429,0x4829,0x4C29,0x4CAE,0x610C,0x61D4,0x2A38,0x2B3E,0x165C,0x2B1E,0x2E98,0x1DF6,0x26BC,0x15F8,0x229C,0x1DF7,0x1970,0x25D2,0x5BDE,0x6BFF,0x7FFF,0x7FBE,0x7FFD,0x73DC,0x677D,0x56FD,0x469C,0x3A5B,0x323A,0x2E1B,0x2E1C,0x32BE,0x537F,0x3B3F,0x335F,0x435F,0x5F9F,0x67DF,0x477D,0x537D,0x2E18,0x1131,0x1550,0x154F,0x1551,0x15B6,0x1594,0x110E,0x1192,0x1EDD,0x333E,0x2E98,0x112E,0x1593,0x269C,0x2AFD,0x1A7C,0x165B,0x121B,0x1E9B,0x3B7E,0x1E7A,0x1E7B,0x229A,0x1E59,0x26BC,0x269B,0x2A5A,0x3ABB,0x2E7B,0x36BC,0x42BB,0x77BE,0x7A7F,0x75BA,0x74EF,0x682A,0x502A,0x4409,0x4009,0x3C09,0x3829,0x3428,0x3028,0x3027,0x2826,0x2806,0x3427,0x3827,0x3827,0x3C28,0x3C48,0x3C48,0x3C48,0x3827,0x3427,0x3026,
    0x2804,0x2805,0x2825,0x2C25,0x2C26,0x3026,0x3026,0x3427,0x3427,0x3027,0x3427,0x3C28,0x4028,0x4429,0x4429,0x4829,0x4829,0x4C09,0x4CCF,0x5D0C,0x65F5,0x2A37,0x1E9C,0x165B,0x22DE,0x331B,0x1573,0x2ADD,0x15D8,0x225B,0x1DF7,0x152F,0x2591,0x3EFA,0x4F5C,0x639E,0x67BE,0x6BDF,0x73FF,0x7BFF,0x7FFF,0x77FF,0x73FF,0x73BF,0x73BE,0x675E,0x631E,0x5B3E,0x531F,0x4AFF,0x679F,0x63BF,0x477E,0x573C,0x29D5,0x1531,0x1550,0x152F,0x1573,0x19D7,0x1572,0x110F,0x19D5,0x22BC,0x1E3A,0x1171,0x112E,0x19D6,0x2ABD,0x22BD,0x1E9D,0x1A5B,0x121A,0x1E9C,0x3B7E,0x227A,0x1E5A,0x26DC,0x1E58,0x229B,0x1E18,0x2617,0x325A,0x3E9B,0x3EDB,0x36BB,0x675D,0x7FBF,0x7A3E,0x74F5,0x6CAC,0x604A,0x5029,0x4409,0x4009,0x3C28,0x3427,0x3027,0x3027,0x2C26,0x2826,0x3427,0x3C28,0x3827,0x3C28,0x4048,0x4048,0x3C48,0x3847,0x3427,0x3427,0x3827,
    0x2804,0x2805,0x2825,0x2825,0x2825,0x2C25,0x2C26,0x2C26,0x2C26,0x2C26,0x3406,0x3827,0x4028,0x4028,0x4028,0x4028,0x4428,0x482A,0x5049,0x5CCA,0x7255,0x3217,0x229C,0x1219,0x1EBD,0x377E,0x1551,0x269A,0x1E5A,0x19F9,0x19D6,0x152F,0x1992,0x1150,0x1550,0x1971,0x21B2,0x29F4,0x3236,0x3698,0x42FA,0x471B,0x4F9D,0x5BFF,0x57FF,0x5FFF,0x6FFF,0x73FF,0x73FF,0x7FFF,0x6BDF,0x4F5E,0x52FB,0x2593,0x1530,0x194F,0x1550,0x1594,0x19B6,0x1551,0x1531,0x1E39,0x26BD,0x19B6,0x0CED,0x152E,0x2239,0x2ADD,0x22BD,0x1A7C,0x22DD,0x1A7B,0x1E9B,0x3B7E,0x1E7A,0x1E59,0x1E9B,0x26DC,0x1E38,0x229C,0x2617,0x29D6,0x3A5A,0x5B3A,0x3ABA,0x5B1C,0x7BBF,0x7AFE,0x7A1C,0x70D4,0x6C6A,0x6049,0x5029,0x4829,0x4029,0x3827,0x3427,0x3427,0x3027,0x2C26,0x2C26,0x3C28,0x3C28,0x3C28,0x3C28,0x4028,0x3C28,0x3847,0x3847,0x3C48,0x4449,0x4849,
    0x2824,0x2825,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2805,0x2C26,0x3426,0x3427,0x3827,0x3C27,0x3827,0x3807,0x3C27,0x4448,0x4C69,0x5CC9,0x7694,0x3636,0x2ADC,0x165B,0x1A9C,0x379F,0x19B2,0x1DB4,0x1E5A,0x15D8,0x15B5,0x1551,0x1550,0x152F,0x154F,0x154F,0x154F,0x194F,0x194F,0x1D70,0x1D70,0x1D71,0x1DB1,0x2614,0x21F4,0x2614,0x2A56,0x36B9,0x475C,0x579D,0x5FBF,0x56FB,0x1952,0x1550,0x194F,0x1551,0x1994,0x1574,0x1531,0x19B5,0x2ADD,0x229C,0x1553,0x10EC,0x1571,0x223A,0x26BD,0x1A9D,0x22BD,0x1EDD,0x1EFE,0x1EFD,0x22DC,0x1E7A,0x1A5A,0x1E7B,0x163A,0x2AFC,0x1E37,0x19F7,0x25D5,0x3E58,0x6317,0x5B7A,0x52DB,0x7FFE,0x7B9D,0x7A5A,0x7534,0x708F,0x6C6A,0x6029,0x5028,0x4828,0x3C28,0x3427,0x3827,0x3827,0x3427,0x3046,0x2C26,0x3C28,0x3C28,0x3827,0x3827,0x3827,0x3828,0x4048,0x4449,0x4849,0x4849,0x4849,
    0x2825,0x2425,0x2425,0x2425,0x2825,0x2825,0x2425,0x2404,0x2825,0x2C25,0x3026,0x3026,0x3026,0x3428,0x3429,0x3C8D,0x4468,0x3C26,0x4848,0x58AA,0x7F19,0x4255,0x2259,0x1A7C,0x165B,0x271F,0x32FA,0x10ED,0x1A7A,0x15F9,0x15D8,0x15D6,0x15B5,0x1593,0x1572,0x1572,0x1571,0x1971,0x1970,0x1D70,0x1D6F,0x1D4F,0x1D4F,0x192E,0x194E,0x194E,0x194F,0x154F,0x1550,0x1570,0x1D91,0x1971,0x1951,0x1950,0x1551,0x1994,0x1552,0x1573,0x2ABB,0x26BD,0x1E3A,0x1130,0x150D,0x1994,0x267B,0x26DD,0x1E9D,0x1EBD,0x22DD,0x1B1E,0x3BDF,0x339F,0x1A7A,0x227B,0x26BC,0x227B,0x1A5A,0x2ADC,0x3F3C,0x2A36,0x3E79,0x5677,0x5319,0x4EDB,0x7FFD,0x7FFA,0x7B35,0x79D3,0x70F1,0x6CB0,0x6429,0x6029,0x5029,0x4828,0x3C27,0x3827,0x3C28,0x3827,0x3026,0x2C25,0x2805,0x3827,0x3827,0x3427,0x3427,0x3C27,0x4449,0x484A,0x484A,0x4849,0x4449,0x4449,
    0x2424,0x2425,0x2425,0x2425,0x2425,0x2425,0x2404,0x2404,0x2405,0x2825,0x2C05,0x2C06,0x2C06,0x3028,0x3008,0x388C,0x4068,0x3C06,0x4848,0x58AB,0x6DAF,0x5A76,0x19F7,0x1A9D,0x163A,0x167C,0x33BF,0x1DF3,0x1552,0x22BD,0x15F8,0x11D8,0x1619,0x1E5B,0x1E7B,0x1A39,0x1A18,0x19F7,0x19D5,0x1594,0x1993,0x1993,0x1992,0x1992,0x1D91,0x196F,0x1D4E,0x194E,0x192D,0x192D,0x150C,0x152E,0x1972,0x1952,0x1953,0x1532,0x1DF7,0x331D,0x1DF7,0x1574,0x0CED,0x1530,0x1DD7,0x229C,0x26DD,0x1A9D,0x1E9D,0x1E9D,0x1EBD,0x279F,0x43DF,0x333D,0x229B,0x269B,0x26BB,0x26BB,0x227B,0x1E5B,0x32FC,0x32DC,0x3A39,0x3A9A,0x3A7A,0x7BDE,0x7F96,0x7F4C,0x76AE,0x7569,0x7192,0x6910,0x64B0,0x5C4C,0x4C28,0x4428,0x3C27,0x3C28,0x3C28,0x3427,0x3026,0x2C25,0x2805,0x3026,0x3426,0x3427,0x3C28,0x4829,0x4C4A,0x484A,0x4449,0x4449,0x4049,0x3C48,
    0x2424,0x2825,0x2425,0x2424,0x2424,0x2424,0x2004,0x2404,0x2404,0x2825,0x2805,0x2805,0x2C06,0x2C05,0x2C07,0x2C06,0x3008,0x3807,0x4429,0x508D,0x64EE,0x6E37,0x29F6,0x1EBC,0x163A,0x123B,0x2F7F,0x47BE,0x112F,0x19B4,0x1A19,0x15F9,0x11D8,0x1619,0x1A7B,0x1A7C,0x1E9D,0x1EBD,0x1E7C,0x1A5A,0x1A39,0x19F7,0x19D6,0x19D6,0x15B5,0x15B5,0x19B4,0x1993,0x1992,0x1972,0x1972,0x1973,0x1974,0x1973,0x1595,0x1E7A,0x26DD,0x2637,0x10EC,0x10ED,0x1573,0x1E3A,0x1E9C,0x1EBD,0x1A9D,0x167C,0x0E3B,0x1A7C,0x2AFC,0x169B,0x1E9B,0x1A7B,0x163A,0x1A5A,0x1A59,0x1E7A,0x1A3A,0x1E5A,0x1E3A,0x221A,0x2EBC,0x3679,0x739D,0x7F5D,0x7A0F,0x79E9,0x71A6,0x6D26,0x68E7,0x64A8,0x60CF,0x544B,0x4828,0x4428,0x3C27,0x4028,0x3C27,0x3426,0x3026,0x3026,0x2825,0x2C25,0x3827,0x4028,0x4429,0x4829,0x4829,0x4449,0x4049,0x3C48,0x3848,0x3448,
    0x2825,0x2825,0x2825,0x2425,0x2425,0x2425,0x2425,0x2425,0x2825,0x2825,0x2805,0x2805,0x2806,0x2806,0x302D,0x3009,0x3009,0x382B,0x402B,0x442C,0x5871,0x71B9,0x4E58,0x225A,0x1A7C,0x123A,0x1F1E,0x337E,0x2AFB,0x10EB,0x112F,0x26DD,0x1E9C,0x11D7,0x11B7,0x15D8,0x15F9,0x1A5B,0x1A7B,0x1A7C,0x1E9C,0x1E9C,0x1E7B,0x1E5B,0x1A39,0x1A19,0x19D7,0x15B6,0x19B6,0x1996,0x1974,0x1995,0x19F7,0x1E7B,0x1EBD,0x1E39,0x152E,0x10CB,0x152E,0x1DB5,0x2EDC,0x167C,0x165C,0x169D,0x165B,0x123B,0x229C,0x2A9B,0x15F8,0x0DF8,0x1E7A,0x19F6,0x1A39,0x19F7,0x1E59,0x1E5A,0x1A3A,0x225A,0x2219,0x2ADC,0x369A,0x6F7D,0x7F9F,0x7695,0x756B,0x6D0B,0x6D2B,0x64A8,0x6089,0x5C69,0x5849,0x4C28,0x4828,0x4828,0x4028,0x4429,0x4028,0x3C27,0x3C27,0x3C27,0x3026,0x2C25,0x3C27,0x4028,0x4028,0x4029,0x4028,0x3C48,0x3848,0x3848,0x3447,0x3067,
    0x2825,0x2825,0x2425,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2805,0x2805,0x2805,0x2806,0x2C09,0x2C09,0x3009,0x340C,0x3C0D,0x400F,0x4836,0x611A,0x72FC,0x3637,0x1EDD,0x167C,0x16BD,0x167C,0x2B3E,0x2F1C,0x112D,0x10EE,0x1E7A,0x26FE,0x1E9B,0x1A19,0x15B7,0x1196,0x11B7,0x11D8,0x11F8,0x15F8,0x15F9,0x15F8,0x15D8,0x15B7,0x1596,0x1596,0x1995,0x19D7,0x1E5A,0x22DD,0x1A7B,0x19D6,0x110E,0x10CB,0x112F,0x19F7,0x1E39,0x2EDB,0x2F1E,0x0E3B,0x167C,0x169C,0x163A,0x2ABC,0x267A,0x11D7,0x1619,0x1618,0x1A16,0x1A15,0x1593,0x1172,0x1E39,0x1E3A,0x1A1A,0x2A19,0x2E9C,0x3AFC,0x6F7D,0x7F5F,0x7A18,0x7AAF,0x752C,0x6D0B,0x6CA8,0x64A8,0x60CB,0x60AE,0x5429,0x5049,0x5049,0x4829,0x4028,0x4829,0x4008,0x4027,0x4028,0x4028,0x3827,0x2C25,0x3827,0x3C28,0x3C28,0x3C48,0x3847,0x3847,0x3447,0x3467,0x3067,0x3067,
    0x2825,0x2825,0x2825,0x2425,0x2826,0x2826,0x2826,0x2826,0x2825,0x2805,0x2805,0x2806,0x2806,0x2806,0x2C07,0x2C08,0x3009,0x340A,0x3C0D,0x4856,0x4D9E,0x61DA,0x767C,0x5E9B,0x225A,0x273F,0x167D,0x167D,0x125C,0x26DD,0x377E,0x2235,0x10EC,0x1551,0x1E59,0x22DD,0x22FE,0x1E9C,0x1A3A,0x1619,0x15F8,0x11D8,0x11B7,0x11B6,0x19D7,0x19D7,0x1A39,0x229C,0x1EBC,0x1E9C,0x1A17,0x1572,0x110E,0x1550,0x1593,0x15F8,0x1A3B,0x1E9D,0x22DE,0x1ABD,0x125C,0x123B,0x1A7C,0x2EFE,0x32DD,0x1E18,0x11B6,0x1619,0x1A19,0x15B5,0x1E37,0x26BC,0x2EBA,0x2615,0x19D5,0x1E3A,0x223A,0x42BB,0x3E9B,0x739D,0x7F7F,0x75BC,0x79D9,0x75B0,0x70AB,0x758B,0x7A8C,0x6CE7,0x6089,0x586B,0x5449,0x5449,0x5049,0x4829,0x4028,0x4828,0x4028,0x3C27,0x3C27,0x3C07,0x3827,0x3026,0x3026,0x3827,0x3847,0x3847,0x3447,0x3447,0x3467,0x3067,0x3067,0x3067,
    0x2C25,0x2C25,0x2825,0x2425,0x2826,0x2C46,0x2C26,0x2C26,0x2825,0x2805,0x2805,0x2805,0x2806,0x2806,0x2807,0x2C0A,0x302D,0x340B,0x380E,0x4456,0x451C,0x50F6,0x5E9A,0x7B7E,0x4E7A,0x1E7B,0x22DE,0x125C,0x165C,0x121A,0x1A7C,0x2B5F,0x2F1D,0x21F3,0x10ED,0x0CEE,0x1171,0x19F6,0x1E59,0x1E9C,0x1A5B,0x1A5B,0x1A19,0x1E5A,0x227B,0x1E39,0x1A17,0x15B4,0x1130,0x10EE,0x110E,0x1172,0x19F7,0x1E5B,0x1A5C,0x1A7C,0x167C,0x127C,0x127C,0x127C,0x167C,0x1ABD,0x22BC,0x267A,0x19D7,0x11B6,0x19F9,0x15F8,0x15D7,0x15F7,0x229A,0x1A17,0x19F7,0x2ABB,0x227B,0x267C,0x2EFC,0x46FD,0x6F9D,0x7B5D,0x769B,0x7579,0x74F6,0x70F3,0x6CAA,0x756A,0x7F0D,0x7108,0x6068,0x5849,0x544A,0x5049,0x5049,0x4829,0x4028,0x4829,0x4028,0x3827,0x3827,0x3827,0x3426,0x2C26,0x3026,0x3446,0x3046,0x3447,0x3447,0x3067,0x3067,0x3067,0x3067,0x3067,
    0x2825,0x2825,0x2825,0x2425,0x2825,0x2C26,0x2826,0x2825,0x2825,0x2805,0x2805,0x2807,0x2806,0x2806,0x2806,0x2C2A,0x344F,0x300A,0x340D,0x3C10,0x4411,0x4C51,0x5515,0x6217,0x6F5E,0x39F7,0x1E5B,0x1EDD,0x165B,0x161A,0x123B,0x123A,0x1A9C,0x2B1F,0x2F1D,0x2678,0x1DD3,0x154F,0x110D,0x110E,0x110E,0x112F,0x112F,0x110E,0x110E,0x112F,0x1151,0x1593,0x1DF6,0x2239,0x225A,0x229C,0x229C,0x1EBD,0x1ABD,0x167C,0x123B,0x0E1A,0x0E1A,0x125B,0x1EFD,0x1EBB,0x1A1A,0x0D75,0x1595,0x15B6,0x19B6,0x15D6,0x15F7,0x19F7,0x2238,0x2218,0x21F8,0x21F8,0x2639,0x3B1C,0x4F3D,0x77DE,0x7FF9,0x7AD8,0x7AFA,0x7199,0x6CD4,0x6CB1,0x68AB,0x6CA9,0x6CA9,0x6489,0x5C69,0x5849,0x544A,0x5049,0x4C49,0x4829,0x4028,0x4828,0x4008,0x3426,0x3426,0x3426,0x3026,0x2C25,0x2C46,0x3046,0x3046,0x3047,0x3067,0x3067,0x3067,0x3067,0x3067,0x3087,
    0x2825,0x2425,0x2425,0x2424,0x2425,0x2825,0x2825,0x2825,0x2805,0x2805,0x2805,0x2827,0x2827,0x2806,0x2806,0x2806,0x2C07,0x3009,0x340A,0x380C,0x400D,0x4C0F,0x5475,0x6115,0x661B,0x7B1E,0x31D6,0x163A,0x22FE,0x165B,0x121B,0x163B,0x167C,0x127C,0x167C,0x22DE,0x271F,0x2B1E,0x2AFD,0x2ADC,0x269B,0x269A,0x3AFB,0x1DB3,0x15D7,0x229C,0x26BD,0x2ADE,0x2EFE,0x2ADD,0x229C,0x167C,0x127C,0x125B,0x125C,0x167C,0x169D,0x1A9C,0x1EBC,0x1EDC,0x1659,0x121B,0x1A1D,0x1196,0x11B5,0x1593,0x110D,0x1594,0x15B6,0x19B4,0x4637,0x2659,0x2219,0x2E19,0x2E9B,0x5B3C,0x7BBF,0x7F1B,0x7EB1,0x7E36,0x7ADF,0x6D3E,0x6CD4,0x68B0,0x648C,0x648A,0x64AB,0x60AB,0x586A,0x544A,0x5049,0x5049,0x4C29,0x4829,0x3C27,0x4428,0x4028,0x3426,0x3026,0x3026,0x2C26,0x2845,0x2C46,0x2C46,0x3046,0x3067,0x3067,0x3067,0x3067,0x3067,0x3068,0x2C87,
    0x2425,0x2425,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2805,0x2805,0x2806,0x2826,0x2826,0x2805,0x2806,0x2807,0x2C28,0x3008,0x3409,0x380B,0x400B,0x480C,0x4C51,0x58B3,0x5D36,0x69DB,0x737E,0x4279,0x21F9,0x1ABD,0x1EDE,0x1A7C,0x22FE,0x231E,0x169D,0x16BD,0x127C,0x167C,0x167C,0x1A9D,0x1ABE,0x1EDE,0x375F,0x26BD,0x1EBD,0x22DE,0x1EBD,0x1A9C,0x167C,0x125C,0x0E3B,0x0E3B,0x123A,0x167B,0x22FD,0x22FD,0x22DC,0x1E79,0x15F6,0x0D95,0x11D9,0x121A,0x0DB7,0x1194,0x11B5,0x1572,0x15B4,0x1594,0x15B7,0x1DB5,0x4DF3,0x4ED8,0x333D,0x2F1E,0x635E,0x7FBF,0x7EFF,0x79F9,0x7DB0,0x79D4,0x74F8,0x68DD,0x68B8,0x6891,0x606D,0x5C6B,0x608B,0x60EC,0x584A,0x5449,0x5049,0x4C49,0x4C29,0x4829,0x3827,0x3C28,0x3C28,0x3426,0x3026,0x2C26,0x2C26,0x2845,0x2C46,0x2C46,0x3046,0x3067,0x3067,0x3067,0x3067,0x3088,0x3088,0x2C88,
    0x2424,0x2825,0x2825,0x2C25,0x2C25,0x2C26,0x2C26,0x2C26,0x2805,0x2805,0x2805,0x2826,0x2805,0x2C06,0x2826,0x2C29,0x302B,0x3428,0x3409,0x3809,0x400A,0x442B,0x4C4F,0x544F,0x5C6E,0x60D3,0x6DFC,0x779F,0x673C,0x3DFA,0x1E1B,0x271E,0x2B3F,0x1EFE,0x16BE,0x16BD,0x127C,0x127C,0x127C,0x167D,0x167D,0x167C,0x167C,0x165C,0x1A9D,0x167D,0x125C,0x125C,0x125B,0x165B,0x1A7B,0x1EBC,0x26FD,0x2F1D,0x26B9,0x15F6,0x1173,0x0D73,0x1194,0x1195,0x1195,0x0D73,0x1174,0x1194,0x19F6,0x1572,0x1551,0x15B4,0x1DB6,0x29B5,0x49F3,0x5633,0x5AF8,0x73DE,0x7FBF,0x7A5B,0x7E19,0x7DD4,0x7931,0x7930,0x74EF,0x6CD3,0x64B3,0x64D1,0x652F,0x60AC,0x5C4A,0x584A,0x546A,0x544A,0x5049,0x4C49,0x4849,0x4449,0x3827,0x3827,0x3828,0x3026,0x2C26,0x2C46,0x2845,0x2845,0x2C46,0x2C46,0x2C67,0x3067,0x3067,0x3067,0x3088,0x3088,0x3088,0x3088,
    0x2825,0x2C25,0x2C26,0x3026,0x3026,0x3026,0x3026,0x2C26,0x2C06,0x2C05,0x2C06,0x2C26,0x2826,0x2C26,0x2C28,0x2C29,0x304A,0x3428,0x3828,0x3C29,0x402A,0x442C,0x4C2E,0x548E,0x586F,0x5C31,0x5CFA,0x527F,0x633F,0x7FBF,0x5ABB,0x31F8,0x223A,0x1E7B,0x22DD,0x271E,0x22FE,0x22FE,0x1EDE,0x1F5F,0x1AFE,0x167C,0x1A9C,0x1A7C,0x1A9C,0x1EBD,0x22DD,0x22FD,0x22FD,0x2ADC,0x26BA,0x1E38,0x19D5,0x1152,0x0D31,0x1152,0x1173,0x1193,0x1194,0x1174,0x1194,0x19D5,0x1593,0x1173,0x1594,0x1593,0x1551,0x1994,0x1DD7,0x25F8,0x45F6,0x66D8,0x7B9E,0x7F5D,0x7ADA,0x7935,0x7974,0x7911,0x78EF,0x7531,0x7112,0x6CCF,0x64CF,0x60AD,0x5CAC,0x5CAB,0x586B,0x586B,0x544A,0x5049,0x4C49,0x4C49,0x4848,0x4448,0x3C27,0x3427,0x3827,0x3026,0x2C25,0x2C46,0x2846,0x2845,0x2C46,0x2C67,0x2C67,0x3067,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,
    0x2C25,0x3025,0x3026,0x3426,0x3426,0x3006,0x3026,0x3026,0x3026,0x3006,0x3026,0x3026,0x2C26,0x2C26,0x3028,0x3027,0x3427,0x3428,0x3828,0x3C29,0x402A,0x442B,0x484C,0x508D,0x546F,0x5430,0x44F9,0x3E1F,0x497E,0x5A1E,0x7FBE,0x7FDC,0x671C,0x4A5A,0x2DF7,0x25F7,0x1DF8,0x2A9A,0x2EBB,0x22BC,0x26FC,0x2AFC,0x2AFC,0x2ADB,0x229A,0x2259,0x2238,0x1DF6,0x15B4,0x1172,0x0D31,0x0D31,0x0D31,0x0D51,0x1151,0x0D72,0x0D73,0x1152,0x1151,0x1173,0x1172,0x15B5,0x19F6,0x19D5,0x1994,0x1594,0x19B7,0x1996,0x21D8,0x425A,0x6F5D,0x7F5F,0x79FB,0x7954,0x7974,0x7911,0x790F,0x74CF,0x74CE,0x70EF,0x7110,0x716E,0x6DAF,0x64ED,0x5C6B,0x586B,0x586B,0x544A,0x610A,0x58C9,0x4848,0x4848,0x4448,0x4048,0x3C48,0x3827,0x3827,0x3026,0x2C26,0x2C46,0x2C46,0x2845,0x2C66,0x3067,0x2C67,0x2C67,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,
    0x3026,0x3426,0x3827,0x3827,0x3827,0x3807,0x3406,0x3006,0x3406,0x3406,0x3426,0x3026,0x3026,0x3026,0x3026,0x3027,0x3427,0x3428,0x3829,0x3C29,0x402A,0x444A,0x486C,0x4C6D,0x506E,0x5470,0x5076,0x507B,0x4CDB,0x5139,0x665D,0x7B9E,0x7FBD,0x7F5E,0x773D,0x66BA,0x5659,0x41F7,0x35D6,0x2975,0x1D53,0x1953,0x1553,0x1532,0x2173,0x1D53,0x1953,0x1953,0x1952,0x0D31,0x0D52,0x0D30,0x0D0F,0x1151,0x1173,0x0D72,0x1152,0x1174,0x11B5,0x1176,0x1174,0x1152,0x1153,0x1973,0x1993,0x19B6,0x19B8,0x3239,0x5EFA,0x7BBE,0x77BF,0x761A,0x7993,0x79D5,0x78CF,0x74AD,0x74CE,0x74CF,0x70AD,0x6CAD,0x6CEC,0x726E,0x76F2,0x64CC,0x5C8B,0x5C8B,0x586A,0x506A,0x5489,0x5069,0x4848,0x4448,0x4048,0x4048,0x3C48,0x3847,0x3427,0x3026,0x2C46,0x2C46,0x2C46,0x2C46,0x2C67,0x3067,0x2C67,0x3088,0x3088,0x3088,0x3088,0x3088,0x30A8,0x30A8,
    0x3806,0x3C27,0x3C27,0x4028,0x3C28,0x3C07,0x3807,0x3406,0x3407,0x3807,0x3807,0x3807,0x3827,0x3827,0x3827,0x3828,0x3828,0x3C29,0x3C49,0x404A,0x448C,0x486D,0x4C6D,0x50AE,0x548F,0x5891,0x5431,0x5CBA,0x54BA,0x5095,0x559A,0x5F1F,0x6F9F,0x7B9F,0x769B,0x727B,0x729B,0x6E7A,0x529A,0x525B,0x4219,0x39D8,0x2DB6,0x35D6,0x41B4,0x2573,0x1974,0x1173,0x0D52,0x0D52,0x0D51,0x1DF5,0x154F,0x0D30,0x1194,0x1153,0x19D5,0x19F6,0x1195,0x1197,0x1554,0x1573,0x2974,0x2576,0x1976,0x3219,0x5B3D,0x7BBE,0x7F15,0x7657,0x765A,0x7654,0x71D1,0x71D1,0x6CCC,0x6C8C,0x6CAD,0x68AE,0x688D,0x64AD,0x64CC,0x692C,0x692C,0x60CA,0x5469,0x6113,0x5D54,0x5049,0x4C6A,0x4849,0x4849,0x4448,0x4048,0x4048,0x3C48,0x3847,0x3026,0x3026,0x2C26,0x2C46,0x2C46,0x2C66,0x2C67,0x2C67,0x2C67,0x3088,0x3088,0x3088,0x3088,0x30A9,0x30A9,0x30A8,
    0x3C27,0x4028,0x4028,0x4428,0x4028,0x3C27,0x3807,0x3406,0x3807,0x3807,0x3C27,0x4028,0x4029,0x4028,0x4028,0x4029,0x444A,0x486B,0x4C6B,0x4C8C,0x50AD,0x508D,0x54AD,0x506C,0x58D0,0x60D4,0x500E,0x5473,0x5052,0x5473,0x54F8,0x4DBB,0x5DFB,0x733C,0x7FDE,0x72FA,0x6617,0x61F9,0x49FA,0x3598,0x2D96,0x29B6,0x1D95,0x25D5,0x19B5,0x1151,0x1573,0x1173,0x1173,0x1152,0x0D31,0x1593,0x1A17,0x1172,0x1130,0x1152,0x1173,0x1173,0x1594,0x1595,0x1554,0x1D76,0x3157,0x3619,0x56FC,0x7B1C,0x7F19,0x7AB6,0x7674,0x7615,0x75B6,0x7758,0x6E91,0x64ED,0x60EE,0x60CE,0x5C8D,0x60CE,0x5C8C,0x5C8C,0x588C,0x58AB,0x548B,0x506A,0x4C49,0x486D,0x4C91,0x4C8B,0x4CCE,0x4448,0x4449,0x4448,0x4048,0x3C48,0x3C48,0x3848,0x3026,0x2C26,0x2C46,0x2C46,0x2C46,0x2C67,0x2C67,0x2C67,0x2C67,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A9,0x30A8,
    0x4428,0x4428,0x4428,0x4428,0x4428,0x3C27,0x3807,0x3807,0x3807,0x3C07,0x4028,0x4429,0x4429,0x4428,0x4429,0x484A,0x4C6C,0x508C,0x508D,0x50AD,0x54AD,0x54AD,0x4C8C,0x446B,0x446B,0x504C,0x542D,0x5850,0x5471,0x5850,0x6453,0x6073,0x6935,0x71B7,0x76B9,0x7FBD,0x7B9B,0x7F1A,0x7278,0x621A,0x3998,0x2554,0x1D95,0x1953,0x1DB7,0x11F8,0x1152,0x1531,0x1550,0x1173,0x1151,0x1153,0x1195,0x11B5,0x15B4,0x1593,0x1194,0x1554,0x1558,0x1176,0x19B8,0x425A,0x633D,0x7B3E,0x7DF9,0x7933,0x7591,0x71F2,0x7171,0x7255,0x6E17,0x6E18,0x6DD3,0x5510,0x548D,0x548C,0x508C,0x50AD,0x506B,0x508B,0x486B,0x484A,0x444A,0x444A,0x404A,0x4029,0x4028,0x4049,0x4028,0x4049,0x4048,0x4048,0x3C48,0x3C48,0x3C48,0x3848,0x3026,0x2C25,0x2C46,0x2846,0x2C66,0x2C67,0x3087,0x2C67,0x2C67,0x3088,0x3088,0x3088,0x30A8,0x30A9,0x30A9,0x30A8,
    0x4428,0x4829,0x4828,0x4828,0x4428,0x4027,0x3C07,0x3807,0x3807,0x3C07,0x4028,0x4428,0x4429,0x4829,0x484A,0x4C6B,0x506C,0x508C,0x50AD,0x54AD,0x54AD,0x488B,0x406A,0x446B,0x4C8C,0x546D,0x582D,0x5C4D,0x5C4E,0x64AE,0x7150,0x6CF4,0x64B2,0x6CB3,0x75F1,0x7BD6,0x7ADA,0x7F5C,0x7F9B,0x7F19,0x623A,0x45BA,0x25B8,0x1576,0x1979,0x1997,0x15B6,0x1574,0x2192,0x1972,0x1550,0x1551,0x1173,0x0933,0x0D32,0x0D76,0x1197,0x25F7,0x3E7B,0x571C,0x6F5D,0x7F9C,0x7F79,0x7A38,0x7555,0x752E,0x750E,0x6D0F,0x6532,0x59B5,0x6111,0x60F4,0x58F3,0x508C,0x54CD,0x4C8C,0x486B,0x486B,0x404A,0x488B,0x406A,0x446A,0x446A,0x404A,0x4049,0x3C49,0x3C49,0x3C49,0x3C48,0x3C48,0x3C48,0x3C48,0x3C48,0x3C48,0x3C68,0x3868,0x3447,0x2825,0x2845,0x2846,0x2C67,0x2C67,0x3088,0x2C87,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x30A9,0x30A9,0x30A9,
    0x4428,0x4428,0x4428,0x4828,0x4428,0x4028,0x3C27,0x3C27,0x3C27,0x3C27,0x4028,0x4428,0x4429,0x484A,0x486A,0x4C6B,0x4C6B,0x508C,0x54AD,0x50AC,0x448A,0x3C69,0x448B,0x508C,0x4C8C,0x4C4B,0x504C,0x504B,0x542A,0x718E,0x7F33,0x648C,0x546C,0x588B,0x64EE,0x6DCF,0x7152,0x7113,0x7179,0x725D,0x76DB,0x771E,0x5AFE,0x42BB,0x3A3D,0x2DF8,0x2195,0x2195,0x21B3,0x2593,0x35F5,0x2616,0x2637,0x2A59,0x429A,0x571D,0x5F1E,0x6A7E,0x7F9E,0x7F16,0x7A55,0x7F0F,0x7ACB,0x75CD,0x7170,0x712A,0x710C,0x690F,0x58CE,0x54AD,0x58D0,0x54AD,0x4C8C,0x486B,0x486B,0x446B,0x446B,0x488C,0x446A,0x486B,0x446A,0x54EE,0x48AC,0x4049,0x3C49,0x3C49,0x3C49,0x3C49,0x3C48,0x3848,0x3848,0x3C48,0x3C48,0x3C68,0x3C68,0x3868,0x3468,0x2C46,0x2825,0x2846,0x2C67,0x2C87,0x3088,0x2C87,0x3088,0x30A8,0x30A9,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,
    0x4428,0x4428,0x4428,0x4428,0x4428,0x4028,0x3C27,0x3C27,0x3C27,0x3C27,0x3C27,0x4028,0x4028,0x4429,0x444A,0x484A,0x444A,0x4C6B,0x50AC,0x488B,0x3C69,0x3C6A,0x488B,0x50AB,0x488A,0x4C6C,0x484B,0x4469,0x4C69,0x58A9,0x60E9,0x546B,0x4869,0x406B,0x48B1,0x548E,0x6911,0x688E,0x6C52,0x74FC,0x75BA,0x6DDA,0x5E9C,0x635F,0x631F,0x6B3F,0x771A,0x7354,0x6F79,0x739A,0x7B97,0x7B96,0x7F76,0x7EDA,0x76BF,0x639F,0x5D9F,0x60DC,0x71B6,0x721B,0x75F3,0x7F07,0x7227,0x696A,0x64EA,0x64CA,0x60CC,0x5CCC,0x54EF,0x506B,0x54CF,0x4CB1,0x486B,0x446A,0x50CD,0x488B,0x486C,0x486C,0x4C8C,0x4C8C,0x4C6B,0x486B,0x446A,0x404A,0x3C49,0x3C49,0x3C49,0x3C49,0x3848,0x3848,0x3848,0x3848,0x3848,0x3C68,0x3C68,0x3868,0x3067,0x2C46,0x2845,0x2846,0x2C67,0x2C88,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,
    0x4428,0x4428,0x4428,0x4028,0x4028,0x3C27,0x3C27,0x3C27,0x3C27,0x3827,0x3827,0x3827,0x3C27,0x3C28,0x3C28,0x3C48,0x4049,0x446A,0x488B,0x406A,0x3C69,0x3C69,0x446A,0x4489,0x4069,0x446A,0x3847,0x4048,0x4067,0x3C67,0x3C67,0x3C68,0x3868,0x3069,0x3449,0x4069,0x58AF,0x5C4C,0x7051,0x7D17,0x752F,0x5CF2,0x3976,0x3DDC,0x45BE,0x55BE,0x7E95,0x7F07,0x7A2C,0x7A2F,0x7A0C,0x720E,0x698E,0x64D4,0x4D3E,0x455E,0x5919,0x5571,0x65B1,0x69BA,0x5A5F,0x6E0E,0x6546,0x54E8,0x5089,0x4C8A,0x4C69,0x508B,0x54AD,0x4C6B,0x4CB0,0x448D,0x446A,0x446A,0x4CAB,0x4C8C,0x4C8C,0x4C6C,0x508C,0x508C,0x508C,0x4C8C,0x486B,0x446A,0x3C4A,0x3848,0x3848,0x3849,0x3848,0x3848,0x3848,0x3848,0x3868,0x3868,0x3868,0x3868,0x3067,0x2C46,0x2846,0x2845,0x2C67,0x2C87,0x3088,0x3088,0x3088,0x30A8,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,
    0x4028,0x4027,0x4027,0x3C27,0x3C27,0x3807,0x3827,0x3827,0x3827,0x3426,0x3426,0x3426,0x3426,0x3827,0x3827,0x3848,0x3C48,0x408A,0x408A,0x3869,0x3868,0x3468,0x3C68,0x3848,0x3447,0x3046,0x3447,0x3447,0x3046,0x3046,0x3066,0x3066,0x3047,0x2C47,0x3069,0x3449,0x3448,0x444A,0x582C,0x5C2C,0x544B,0x448E,0x3910,0x3555,0x3D58,0x5D5C,0x7A31,0x7A29,0x69AC,0x692B,0x6DAD,0x5DAE,0x50AE,0x4894,0x50B6,0x54D7,0x50F1,0x512B,0x510B,0x5574,0x5579,0x5D0D,0x550E,0x4CED,0x4869,0x5089,0x508A,0x4C6A,0x508C,0x4C8C,0x446C,0x446A,0x446A,0x446A,0x446B,0x486B,0x4C6C,0x508C,0x508C,0x4C6C,0x486B,0x446B,0x406A,0x406A,0x3C69,0x3849,0x3447,0x3447,0x3868,0x3868,0x3868,0x3868,0x3868,0x3868,0x3868,0x3488,0x3067,0x2C66,0x2C67,0x2C66,0x2866,0x2C87,0x2C88,0x3088,0x30A8,0x30A8,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x2CA9,
    0x3C27,0x3827,0x3827,0x3806,0x3406,0x3406,0x3406,0x3406,0x3406,0x3006,0x3025,0x3026,0x3026,0x3426,0x3427,0x3447,0x3868,0x3C89,0x3889,0x3468,0x3067,0x3047,0x3046,0x3046,0x3046,0x2C46,0x2C26,0x2825,0x2845,0x2845,0x2C45,0x2C46,0x2C46,0x2C46,0x2C68,0x2C48,0x2C48,0x382A,0x442C,0x404B,0x408A,0x3CAC,0x30AB,0x30CB,0x388E,0x650E,0x7A31,0x75AA,0x5D8B,0x5509,0x5108,0x4CEC,0x48B2,0x406F,0x506E,0x4C8E,0x488D,0x490B,0x40EC,0x44EC,0x4CAB,0x4CA9,0x50CE,0x4CCD,0x4C69,0x64CB,0x5CAB,0x486A,0x4C8B,0x4C8B,0x446A,0x448B,0x406A,0x406A,0x406A,0x446A,0x446B,0x486B,0x446B,0x446A,0x404A,0x4089,0x3C69,0x3849,0x3848,0x3468,0x3047,0x3046,0x3447,0x3868,0x3868,0x3C69,0x3868,0x3868,0x3888,0x3488,0x2C67,0x2C66,0x2C67,0x2C67,0x2866,0x2C67,0x2C87,0x3088,0x30A8,0x30A9,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,
    0x3426,0x3426,0x3005,0x3005,0x3005,0x3005,0x2C05,0x2C05,0x2C05,0x2C25,0x2C25,0x2C25,0x3026,0x3026,0x3047,0x3447,0x3468,0x3489,0x3488,0x3068,0x3067,0x2C67,0x2846,0x2845,0x2846,0x2825,0x3467,0x3046,0x2825,0x2845,0x2845,0x2846,0x2846,0x2846,0x2846,0x2C47,0x3048,0x3428,0x3829,0x3C49,0x3C69,0x3468,0x2C67,0x3088,0x3087,0x50EB,0x58EF,0x594F,0x48E9,0x3C87,0x3C68,0x3C8D,0x3CAE,0x406C,0x446C,0x406B,0x3C6B,0x3868,0x38CD,0x3CCB,0x3C68,0x4469,0x4C69,0x506A,0x508B,0x546B,0x506B,0x486A,0x486A,0x446A,0x406A,0x4069,0x4069,0x3C69,0x3C49,0x4049,0x406A,0x406A,0x406A,0x406A,0x3C6A,0x3C69,0x3869,0x3868,0x3468,0x3468,0x3047,0x3046,0x3047,0x3468,0x3868,0x3868,0x3888,0x3488,0x3488,0x3088,0x2C66,0x2C66,0x2C67,0x2C67,0x2866,0x2866,0x2C67,0x3088,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,
    0x2C26,0x2C25,0x2C25,0x2C25,0x2805,0x2805,0x2805,0x2805,0x2805,0x2825,0x2825,0x2C25,0x2C26,0x3047,0x3067,0x3068,0x3468,0x3489,0x3088,0x2C68,0x2C67,0x2C66,0x2846,0x2845,0x2845,0x2424,0x44CB,0x44AA,0x2424,0x2845,0x2845,0x2845,0x2846,0x2866,0x2846,0x3468,0x3889,0x2C27,0x3048,0x3449,0x3046,0x2846,0x2846,0x2846,0x2C65,0x3466,0x38AB,0x388A,0x44CB,0x3466,0x3068,0x3049,0x306A,0x3C8B,0x3869,0x3848,0x3468,0x3468,0x3468,0x3468,0x4089,0x4069,0x50AB,0x58CC,0x506B,0x4C6A,0x486A,0x446A,0x446A,0x446B,0x406A,0x4069,0x3C69,0x3C69,0x446B,0x446C,0x3C69,0x3C69,0x3C69,0x3C69,0x3C69,0x3869,0x3868,0x3468,0x3468,0x3468,0x3047,0x2C46,0x2C46,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3087,0x2866,0x2C67,0x2C67,0x2C67,0x2866,0x2866,0x2C87,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x2CC9,
    0x2845,0x2845,0x2825,0x2825,0x2825,0x2824,0x2804,0x2804,0x2824,0x2825,0x2825,0x2825,0x2C46,0x2C47,0x3067,0x3068,0x3068,0x3088,0x3088,0x2C67,0x2C67,0x2866,0x2846,0x2845,0x2445,0x2845,0x2C45,0x2C45,0x2845,0x2845,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2C46,0x2C47,0x3048,0x2C47,0x2445,0x3066,0x2C45,0x2445,0x2845,0x2C89,0x3089,0x3488,0x3067,0x2C46,0x2C47,0x3047,0x3048,0x3047,0x3448,0x3468,0x3067,0x3047,0x3468,0x4089,0x406A,0x486A,0x486A,0x446A,0x446A,0x406A,0x406A,0x4049,0x406A,0x406A,0x3C69,0x3C69,0x3C69,0x406B,0x408D,0x3C69,0x3C69,0x3869,0x3869,0x3869,0x3869,0x3868,0x3468,0x3067,0x3047,0x2C47,0x2C46,0x2C46,0x2C66,0x3488,0x3488,0x3488,0x3488,0x3488,0x2C67,0x2866,0x2C87,0x2C67,0x2866,0x2866,0x2866,0x2C88,0x3088,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x30C9,0x2CC9,
    0x2445,0x2445,0x2445,0x2445,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2445,0x2845,0x2846,0x2847,0x2C67,0x2C67,0x2C67,0x2C68,0x2C67,0x2C67,0x2C67,0x2866,0x2846,0x2445,0x2445,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x2846,0x3449,0x3C4C,0x2847,0x2445,0x2845,0x2865,0x2445,0x2445,0x2445,0x2446,0x2445,0x2C69,0x288A,0x2C46,0x2C47,0x3067,0x3467,0x3047,0x2C46,0x2C66,0x2C67,0x3468,0x3889,0x3C69,0x3C69,0x4069,0x406A,0x406A,0x406A,0x406A,0x5110,0x448B,0x3C69,0x3C69,0x3C69,0x3C69,0x3868,0x3868,0x3869,0x3868,0x3468,0x3468,0x3468,0x3468,0x3468,0x3068,0x3067,0x3047,0x2C46,0x2846,0x2845,0x2C66,0x3088,0x30A8,0x30A8,0x34A8,0x3088,0x2C66,0x2C87,0x2C87,0x2866,0x2866,0x2866,0x2C67,0x2C88,0x3088,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x2CA9,0x2CA9,0x2CC9,
    0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2845,0x2846,0x2866,0x2867,0x2867,0x2C67,0x2C67,0x2C67,0x2C67,0x2867,0x2867,0x2846,0x2845,0x2445,0x2845,0x2846,0x2C46,0x2C46,0x2C46,0x2C46,0x2846,0x2C46,0x2846,0x2C47,0x2C67,0x2846,0x2846,0x2846,0x2C67,0x2C67,0x2446,0x2445,0x2445,0x2444,0x2846,0x2845,0x2045,0x2445,0x2445,0x2446,0x2846,0x2C66,0x2846,0x3086,0x38A5,0x2C46,0x2C46,0x2C47,0x3068,0x3488,0x3888,0x3889,0x3869,0x3C69,0x3C6A,0x3C6A,0x3C6A,0x406A,0x44AC,0x406A,0x3C69,0x3869,0x3869,0x3868,0x3868,0x3868,0x3468,0x3468,0x3468,0x3468,0x3068,0x3068,0x3067,0x3067,0x2C67,0x2C46,0x2C46,0x2C66,0x2845,0x2866,0x3088,0x30A8,0x30A8,0x30A8,0x2C87,0x2C67,0x2C87,0x2C87,0x2866,0x2866,0x2C67,0x2C88,0x2C88,0x2C88,0x3088,0x30A9,0x30A9,0x30A9,0x30C9,0x2CC9,0x2CC9,0x2CC9,
    0x2846,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2446,0x2846,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2866,0x2846,0x2845,0x2846,0x2846,0x2845,0x2846,0x2C47,0x2C47,0x2C67,0x2C47,0x2C47,0x2C67,0x2C47,0x2C47,0x2C47,0x2C46,0x2C66,0x2C66,0x2C66,0x3087,0x2866,0x2445,0x2445,0x2445,0x2445,0x2445,0x2045,0x2045,0x2445,0x2445,0x2C65,0x3066,0x2846,0x2C66,0x38A6,0x2C46,0x2C67,0x3087,0x3489,0x3488,0x3488,0x3888,0x3889,0x3869,0x3C6A,0x3C6A,0x3C6A,0x3C69,0x3869,0x3869,0x3C69,0x3C69,0x3869,0x3468,0x3468,0x3468,0x3468,0x3468,0x3468,0x3068,0x3067,0x3067,0x3067,0x2C67,0x2C66,0x2C66,0x2C67,0x2C67,0x2845,0x2866,0x3088,0x30A8,0x30A8,0x30A8,0x2866,0x2C87,0x2C87,0x2866,0x2866,0x2C87,0x2C88,0x3088,0x2C88,0x2C88,0x2C88,0x30A8,0x30A9,0x30A9,0x2CC9,0x2CC9,0x2CC9,0x2CC9,
    0x2846,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2846,0x2446,0x2866,0x2866,0x2867,0x2C67,0x2C67,0x2C67,0x2867,0x2867,0x2867,0x2846,0x2846,0x2866,0x2866,0x2846,0x2845,0x2845,0x2C46,0x2C67,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C67,0x3067,0x2C47,0x2C67,0x2C67,0x2C66,0x2C66,0x2866,0x2446,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2425,0x2C65,0x2C65,0x2846,0x3487,0x40E7,0x3067,0x3CAB,0x3488,0x3489,0x3488,0x3489,0x3488,0x3889,0x3869,0x3869,0x3869,0x3869,0x3869,0x3869,0x3868,0x3869,0x3869,0x3468,0x3468,0x3468,0x3468,0x3068,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x2C67,0x2866,0x2866,0x2C67,0x2C67,0x2866,0x2866,0x3088,0x30A8,0x30A8,0x2C87,0x2866,0x2C87,0x2886,0x2866,0x2866,0x2C88,0x30A8,0x30A9,0x30A8,0x2C88,0x2C88,0x2C88,0x2CA8,0x30A9,0x30A9,0x2CA9,0x2CA9,0x2CC9,
    0x2866,0x2846,0x2446,0x2445,0x2445,0x2445,0x2446,0x2846,0x2867,0x2867,0x2867,0x2C67,0x2C67,0x2C68,0x2C67,0x2867,0x2867,0x2866,0x2846,0x2867,0x2867,0x2866,0x2846,0x2845,0x2845,0x2C46,0x3067,0x3067,0x3067,0x3067,0x3047,0x3067,0x3067,0x3067,0x2C47,0x3467,0x3487,0x2C66,0x2C67,0x2866,0x2866,0x2846,0x2846,0x2845,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2845,0x3086,0x3087,0x38AA,0x3087,0x3489,0x3489,0x3488,0x3489,0x3489,0x3488,0x38AB,0x388A,0x3869,0x3869,0x3869,0x3468,0x3C8B,0x3869,0x3468,0x3468,0x3468,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C47,0x2C67,0x2C67,0x2C67,0x2867,0x2866,0x2866,0x2866,0x2C67,0x2866,0x2866,0x3088,0x30A8,0x2C88,0x2866,0x2866,0x2866,0x2866,0x2866,0x2C87,0x30A8,0x30A9,0x30A9,0x30A9,0x30A8,0x2CA8,0x2C87,0x2C87,0x2CA8,0x2CA8,0x2CA9,0x2CA9,0x2CC9,
    0x2866,0x2866,0x2466,0x2445,0x2446,0x2446,0x2446,0x2466,0x2867,0x2867,0x2867,0x2C67,0x2C68,0x2868,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2866,0x2846,0x2846,0x2846,0x2C67,0x3067,0x3067,0x3068,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C46,0x3047,0x3067,0x3067,0x2C67,0x2866,0x2866,0x2866,0x2866,0x2866,0x2866,0x2866,0x2846,0x2845,0x2845,0x2445,0x2846,0x2866,0x3087,0x34A8,0x34A9,0x38AA,0x34A9,0x3488,0x3488,0x3488,0x3488,0x3489,0x3488,0x38AB,0x38AB,0x3468,0x3468,0x3468,0x3468,0x3869,0x3468,0x3068,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x2C66,0x2C66,0x2C66,0x2866,0x2866,0x2866,0x2866,0x2866,0x2C67,0x2866,0x2866,0x3088,0x2C87,0x2866,0x2466,0x2866,0x2866,0x2866,0x2C87,0x2CA8,0x30A9,0x30A9,0x30A9,0x30A9,0x30A9,0x2CA9,0x2CA8,0x2CA8,0x2CA8,0x2CA8,0x2CA8,0x2CA8,0x2CC9,
    0x2887,0x2867,0x2466,0x2466,0x2466,0x2466,0x2466,0x2467,0x2867,0x2867,0x2867,0x2C68,0x2C68,0x2867,0x2867,0x2867,0x2867,0x2867,0x2866,0x2867,0x2866,0x2846,0x2846,0x2846,0x2867,0x2C67,0x3067,0x3068,0x3068,0x3067,0x3067,0x3067,0x2C46,0x2C46,0x3046,0x3047,0x3047,0x3067,0x2C67,0x2C67,0x2867,0x2867,0x2C67,0x2C67,0x2866,0x2C88,0x2C67,0x2845,0x2845,0x2C66,0x2C87,0x3088,0x3088,0x34A9,0x38A9,0x3CC9,0x38CA,0x34A9,0x3488,0x3488,0x3488,0x3088,0x3068,0x3067,0x3067,0x3068,0x3068,0x3068,0x3068,0x3067,0x3067,0x3068,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2866,0x2866,0x2866,0x2445,0x2866,0x2887,0x2866,0x2466,0x2866,0x2866,0x2866,0x2C87,0x2C88,0x2CA8,0x30A9,0x30C9,0x2CA9,0x30A9,0x30C9,0x2CA9,0x2CA9,0x2CA9,0x28A8,0x28A8,0x28A8,0x28A8,0x28C9,
    0x2887,0x2887,0x2887,0x2867,0x2867,0x2466,0x2467,0x2867,0x2867,0x2867,0x2867,0x2C67,0x2C67,0x2867,0x2867,0x2466,0x2446,0x2446,0x2846,0x2866,0x2866,0x2866,0x2867,0x2C67,0x2C67,0x2C67,0x3067,0x3067,0x3067,0x3067,0x2C47,0x2C46,0x2C46,0x3067,0x3467,0x3468,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x2C67,0x2C67,0x3087,0x3088,0x2C67,0x2866,0x2866,0x2C87,0x3088,0x3088,0x34A8,0x34A8,0x38A9,0x38A9,0x38A8,0x38A9,0x38A9,0x3489,0x34A8,0x3488,0x3488,0x3488,0x3068,0x3068,0x3067,0x3468,0x3068,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x3067,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2866,0x2445,0x2445,0x2866,0x2C87,0x2C87,0x2887,0x2867,0x2C87,0x2C87,0x2C88,0x30A9,0x30A9,0x30C9,0x2CC9,0x2CA9,0x2CA9,0x2CA9,0x2CA9,0x2CA9,0x2CA9,0x28A8,0x28A8,0x28A9,0x28C9,
    0x2887,0x2887,0x2887,0x2887,0x2887,0x2867,0x2867,0x2467,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2466,0x2446,0x2446,0x2446,0x2866,0x2867,0x2867,0x2867,0x2C67,0x2C67,0x2C67,0x2C67,0x3067,0x3068,0x3068,0x3067,0x2C46,0x3047,0x3067,0x3468,0x3468,0x3468,0x3468,0x3068,0x3068,0x2C67,0x2C67,0x3067,0x2C87,0x2C87,0x2C67,0x2C67,0x2C87,0x30A8,0x30A8,0x34A8,0x34A8,0x34A8,0x34A9,0x34A8,0x3488,0x3489,0x38AA,0x3889,0x3889,0x38A9,0x38A9,0x3488,0x3488,0x3488,0x3468,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x2C67,0x3087,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x3088,0x2C87,0x2866,0x2865,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2C87,0x2C88,0x30A8,0x30A9,0x30A9,0x30A9,0x30A9,0x2CA9,0x2CA9,0x2CC9,0x2CC9,0x2CC9,0x2CC9,0x2CA9,0x28A9,0x28A9,0x28C9,
    0x2887,0x2887,0x2888,0x2887,0x2887,0x2887,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2446,0x2446,0x2446,0x2446,0x2846,0x2867,0x2867,0x2867,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x3068,0x3067,0x3067,0x3067,0x3047,0x3047,0x3468,0x3468,0x3468,0x3468,0x3468,0x3068,0x3068,0x3068,0x3068,0x3067,0x2C66,0x2C67,0x3087,0x3088,0x30A8,0x34A8,0x34A9,0x34A9,0x34A8,0x34A8,0x38A9,0x38A9,0x3488,0x3488,0x38A9,0x3889,0x3CA8,0x38A8,0x3489,0x3488,0x3488,0x3488,0x3488,0x3468,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C67,0x3067,0x2C67,0x2C87,0x2C87,0x2C87,0x2C87,0x2C88,0x2C87,0x2C88,0x2C88,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x2866,0x2865,0x2866,0x2C87,0x2C88,0x30A8,0x2C88,0x2C88,0x30A8,0x30A8,0x30A8,0x30A9,0x30A9,0x30A9,0x2CA9,0x2CA9,0x2CA9,0x2CA9,0x2CA9,0x2CC9,0x2CC9,0x2CC9,0x28C9,0x28C9,
    0x2C87,0x2C87,0x2887,0x2887,0x2887,0x2887,0x2887,0x2867,0x2867,0x2466,0x2446,0x2446,0x2046,0x2045,0x2446,0x2446,0x2867,0x2867,0x2C67,0x2C68,0x2C68,0x2C68,0x2867,0x2867,0x2C67,0x2C67,0x2C67,0x2C47,0x2C47,0x2C47,0x3047,0x3067,0x3468,0x3468,0x3468,0x3468,0x3468,0x3068,0x3068,0x3068,0x3067,0x3067,0x3087,0x3088,0x30A8,0x30A8,0x34A8,0x38A9,0x38A9,0x38A9,0x34A9,0x34A9,0x34A8,0x38AA,0x3488,0x3488,0x3888,0x3488,0x3CA8,0x38A8,0x3488,0x3488,0x3068,0x3068,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C67,0x2C87,0x2C87,0x2C87,0x2C87,0x2C88,0x2C88,0x3088,0x3088,0x3088,0x3088,0x3088,0x3088,0x2C88,0x2866,0x2866,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2CA8,0x30A8,0x30A8,0x30A8,0x30A8,0x30A8,0x2CA8,0x2CA8,0x2CA8,0x2CA9,0x2CA8,0x2CA8,0x2CC9,0x2CC9,0x2CA9,0x28A9,
    0x2C87,0x2C87,0x2C87,0x2887,0x2C87,0x2887,0x2887,0x2867,0x2466,0x2445,0x2446,0x2446,0x2446,0x2446,0x2446,0x2867,0x2C67,0x2C67,0x2C67,0x2C68,0x2C68,0x2C68,0x2C67,0x2867,0x2846,0x2846,0x2846,0x2C46,0x2C47,0x2C46,0x3047,0x3047,0x3468,0x3468,0x3868,0x3869,0x3468,0x3068,0x2C67,0x2C67,0x3067,0x3488,0x3488,0x3488,0x34A8,0x3488,0x34A9,0x38A9,0x38A9,0x38A9,0x34A9,0x34A8,0x3488,0x3488,0x3088,0x3088,0x3488,0x3488,0x3088,0x3488,0x3488,0x3488,0x3067,0x3067,0x3067,0x2C66,0x2C66,0x2C46,0x2C46,0x2C46,0x2C66,0x2C67,0x2C66,0x2C66,0x2C66,0x2C67,0x2C67,0x2C87,0x2C87,0x2C87,0x2C87,0x2C88,0x3088,0x3088,0x2C88,0x3088,0x2C88,0x2C88,0x2866,0x2866,0x2C87,0x2C87,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2CA8,0x2CA8,0x2CA8,0x2CA8,0x2CA8,0x28A8,0x28A8,0x28A8,0x28A8,0x28A8,0x28A8,
    0x2887,0x2C87,0x2887,0x2887,0x2C87,0x2887,0x2887,0x2866,0x2466,0x2466,0x2866,0x2866,0x2846,0x2846,0x2846,0x2C47,0x2C67,0x2C67,0x2C67,0x2C68,0x2C67,0x2C47,0x2846,0x2846,0x2445,0x2445,0x2845,0x2846,0x2846,0x2C46,0x2C46,0x2C46,0x3047,0x3468,0x3468,0x3468,0x3468,0x3067,0x2C67,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x38A9,0x38A9,0x38A9,0x3488,0x3488,0x3488,0x3488,0x3088,0x3087,0x3088,0x3488,0x3488,0x3067,0x2C67,0x3067,0x3067,0x2C66,0x2C66,0x3067,0x2C46,0x2846,0x2C46,0x2845,0x2845,0x2845,0x2845,0x2845,0x2C65,0x2845,0x2866,0x2866,0x2867,0x2867,0x2C87,0x2C87,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2866,0x2866,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2C87,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2C88,0x2888,0x2888,0x2888,0x2CA8,0x2CA8,0x28A8,0x28A8,0x28A8,
    0x2887,0x2887,0x2887,0x2887,0x2887,0x2887,0x2867,0x2866,0x2866,0x2867,0x2867,0x2866,0x2846,0x2846,0x2C46,0x2C47,0x2846,0x2846,0x2846,0x2846,0x2846,0x2445,0x2425,0x2425,0x2445,0x2445,0x2445,0x2425,0x2445,0x2445,0x2845,0x2846,0x2C46,0x3047,0x3068,0x3468,0x3468,0x3067,0x3067,0x3068,0x3488,0x3489,0x34A9,0x3488,0x3488,0x3488,0x34A9,0x3488,0x3488,0x3488,0x3088,0x3088,0x3087,0x3067,0x3087,0x3087,0x3067,0x3067,0x3067,0x2C67,0x2C66,0x2C66,0x2C66,0x2C66,0x2C66,0x2C66,0x2C46,0x2C46,0x2846,0x2845,0x2845,0x2445,0x2445,0x2425,0x2445,0x2445,0x2845,0x2866,0x2866,0x2867,0x2C87,0x2C87,0x2C87,0x2C87,0x2C88,0x2C87,0x2C87,0x2C87,0x2866,0x2866,0x2C87,0x2C88,0x2C88,0x2C87,0x2867,0x2867,0x2C67,0x2C87,0x2C88,0x2C88,0x2C88,0x2C88,0x2888,0x2887,0x2887,0x2887,0x2888,0x2C88,0x2CA8,0x2CA8,0x28A8,0x28A8,
    0x2887,0x2887,0x2887,0x2887,0x2887,0x2867,0x2866,0x2846,0x2866,0x2867,0x2866,0x2846,0x2846,0x2826,0x2846,0x2845,0x2445,0x2425,0x2425,0x2425,0x2025,0x2024,0x2024,0x2024,0x2024,0x2445,0x2024,0x2024,0x2024,0x2425,0x2445,0x2845,0x2846,0x2C46,0x3067,0x3067,0x3068,0x3067,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x34A8,0x34A9,0x34A9,0x3488,0x3488,0x3488,0x3488,0x3087,0x3488,0x3CA9,0x3067,0x3067,0x2C66,0x2C66,0x2C66,0x2C66,0x2C66,0x2C66,0x2C67,0x2C67,0x2C67,0x2C66,0x2C66,0x2C46,0x2C46,0x2846,0x2845,0x2445,0x2445,0x2425,0x2024,0x2024,0x2024,0x2445,0x2445,0x2465,0x2866,0x2887,0x2C87,0x2C87,0x2C87,0x2867,0x2867,0x2866,0x2466,0x2866,0x2C87,0x2C87,0x2867,0x2867,0x2866,0x2867,0x2867,0x2867,0x2C67,0x2C87,0x2888,0x2888,0x2887,0x2887,0x2867,0x2867,0x2887,0x2887,0x2888,0x2888,0x2C88,0x2CA8,
    0x2867,0x2867,0x2867,0x2867,0x2867,0x2866,0x2466,0x2445,0x2866,0x2866,0x2846,0x2845,0x2845,0x2825,0x2825,0x2024,0x1C24,0x2024,0x2024,0x2024,0x1C24,0x1C24,0x1C24,0x2024,0x2024,0x1C24,0x1C24,0x1C23,0x2024,0x2024,0x2445,0x2445,0x2445,0x2846,0x2C46,0x3067,0x3068,0x3067,0x3068,0x3488,0x3488,0x3488,0x3488,0x3488,0x38A9,0x34A9,0x3488,0x3488,0x3488,0x3088,0x3088,0x3067,0x3087,0x3488,0x3067,0x3066,0x2C66,0x2C66,0x2C66,0x2C46,0x2C46,0x2C66,0x2C66,0x2C66,0x3067,0x3067,0x3067,0x3067,0x2C46,0x2C46,0x2845,0x2845,0x2445,0x2445,0x2024,0x2024,0x2024,0x2024,0x2024,0x2044,0x2445,0x2466,0x2866,0x2867,0x2866,0x2866,0x2866,0x2466,0x2445,0x2466,0x2866,0x2866,0x2866,0x2846,0x2866,0x2866,0x2866,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2867,0x2466,0x2466,0x2867,0x2887,0x2887,0x2887,0x2887,0x2888,
    0x2466,0x2866,0x2866,0x2866,0x2466,0x2445,0x2445,0x2866,0x2866,0x2866,0x2845,0x2445,0x2445,0x2425,0x2024,0x1C03,0x1803,0x1803,0x1823,0x1C23,0x1823,0x1C23,0x1C23,0x1C24,0x1C24,0x1C23,0x1C23,0x1C24,0x1C24,0x1C24,0x2025,0x2445,0x2445,0x2845,0x2846,0x2C46,0x3067,0x3067,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3088,0x3087,0x3067,0x3067,0x3067,0x3067,0x3067,0x3066,0x3066,0x2C66,0x2C46,0x2C45,0x2C46,0x2C46,0x2C66,0x2C66,0x2C46,0x2C66,0x2C67,0x3067,0x3067,0x2C46,0x2846,0x2845,0x2445,0x2444,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2044,0x2044,0x2045,0x2445,0x2445,0x2445,0x2465,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2846,0x2866,0x2866,0x2866,0x2866,0x2866,0x2866,0x2866,0x2466,0x2466,0x2466,0x2867,0x2867,0x2887,0x2887,0x2887,0x2887,
    0x2045,0x2445,0x2445,0x2445,0x2045,0x2045,0x2445,0x2846,0x2846,0x2445,0x2845,0x2845,0x2445,0x2024,0x1C03,0x1803,0x1803,0x1803,0x1803,0x1803,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C24,0x1C23,0x1C24,0x1C24,0x2024,0x2024,0x2044,0x2445,0x2445,0x2845,0x2C46,0x2C66,0x2C67,0x3067,0x3088,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3087,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C66,0x2C46,0x2C45,0x2C45,0x2C46,0x2C66,0x2C46,0x2C46,0x3067,0x3067,0x3067,0x3067,0x2C46,0x2C46,0x2845,0x2845,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2044,0x2044,0x2044,0x2044,0x2044,0x2045,0x2045,0x2045,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2445,0x2446,0x2446,0x2445,0x2445,0x2466,0x2445,0x2446,0x2446,0x2466,0x2866,0x2867,0x2867,0x2887,
    0x2044,0x2044,0x2445,0x2445,0x2445,0x2446,0x2846,0x2846,0x2846,0x2446,0x2845,0x2445,0x2024,0x1C03,0x1803,0x1803,0x1803,0x1803,0x1803,0x1803,0x1C23,0x1C03,0x1C03,0x1C23,0x1C24,0x1C24,0x1C23,0x1C23,0x1C23,0x1C24,0x1C24,0x1C24,0x2024,0x2424,0x2445,0x2846,0x2C66,0x2C67,0x3067,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3067,0x3067,0x3066,0x3067,0x3067,0x3066,0x3066,0x3066,0x3067,0x3066,0x2C46,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C66,0x3066,0x3066,0x3067,0x2C46,0x2846,0x2845,0x2425,0x2424,0x2024,0x1C23,0x2024,0x2024,0x2024,0x2024,0x1C24,0x2024,0x2024,0x2024,0x2024,0x2044,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2044,0x2044,0x2045,0x2044,0x2024,0x2024,0x2444,0x2445,0x2445,0x2044,0x2045,0x2044,0x2024,0x2445,0x2445,0x2446,0x2446,0x2866,0x2866,
    0x2445,0x2445,0x2446,0x2866,0x2866,0x2866,0x2846,0x2866,0x2846,0x2445,0x2445,0x2024,0x1C03,0x1803,0x1803,0x1803,0x1803,0x1802,0x1803,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1803,0x1C03,0x1C23,0x1C23,0x1C23,0x1C03,0x1C23,0x1C23,0x2024,0x2444,0x2425,0x2845,0x2C66,0x2C66,0x2C67,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3067,0x2C66,0x3067,0x3067,0x3066,0x2C45,0x3066,0x3067,0x3066,0x2C46,0x2C45,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C66,0x2C66,0x3067,0x3067,0x2C46,0x2845,0x2425,0x2425,0x2024,0x2024,0x1C24,0x1C24,0x2024,0x2024,0x2024,0x1C24,0x1C24,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2425,0x2445,0x2445,0x2446,
    0x2866,0x2866,0x2866,0x2866,0x2866,0x2446,0x2445,0x2445,0x2445,0x2024,0x2024,0x1C23,0x1803,0x1803,0x1803,0x1803,0x1803,0x1803,0x1803,0x1803,0x1C03,0x1C03,0x1C03,0x1C03,0x1803,0x1C03,0x1C03,0x1C23,0x1C23,0x1C24,0x1C23,0x1C23,0x2024,0x2424,0x2424,0x2425,0x2C46,0x2C46,0x2C67,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3489,0x3489,0x3488,0x3067,0x3066,0x3067,0x3067,0x2C46,0x2845,0x3046,0x3067,0x3066,0x2C46,0x2C46,0x2C45,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x3067,0x3067,0x2C46,0x2C46,0x2825,0x2425,0x2024,0x2024,0x2024,0x1C24,0x1C24,0x1C24,0x2024,0x2024,0x2024,0x1C23,0x1C23,0x1C23,0x2023,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2023,0x2023,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,
    0x2866,0x2866,0x2446,0x2446,0x2446,0x2445,0x2445,0x2024,0x2024,0x2024,0x1C23,0x1C23,0x1C03,0x1803,0x1C03,0x1803,0x1803,0x1823,0x1803,0x1C03,0x1803,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C24,0x2023,0x1C23,0x1C03,0x2024,0x2424,0x2425,0x2845,0x2C46,0x3067,0x3067,0x3067,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3888,0x3468,0x3067,0x2C66,0x2C66,0x2845,0x2845,0x2C46,0x3067,0x3046,0x3046,0x3046,0x2C46,0x2845,0x2845,0x2C45,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2845,0x2425,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x1C24,0x2024,0x1C24,0x1C23,0x1C23,0x1C23,0x1C23,0x2023,0x2023,0x2024,0x2023,0x2023,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2024,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,
    0x2866,0x2445,0x2445,0x2445,0x2445,0x2045,0x2045,0x2024,0x1C24,0x1C24,0x2024,0x2024,0x1C23,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C03,0x1C03,0x1803,0x1803,0x1803,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C24,0x2024,0x2024,0x2023,0x1C03,0x2024,0x2445,0x2845,0x2C46,0x3067,0x3067,0x3068,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3468,0x3067,0x2C66,0x2C46,0x2845,0x2825,0x2C46,0x3066,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2C45,0x2C46,0x2C46,0x2846,0x2845,0x2825,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x1C24,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x2023,0x2023,0x2023,0x2023,0x2024,0x2024,0x2424,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2024,0x2424,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,
    0x2845,0x2445,0x2445,0x2445,0x2025,0x2024,0x2024,0x1C24,0x1C24,0x1C23,0x2024,0x2024,0x2024,0x2023,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1802,0x1803,0x1803,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C24,0x2024,0x2023,0x2023,0x2023,0x2023,0x2024,0x2445,0x2845,0x2C46,0x3067,0x3067,0x3067,0x3488,0x3488,0x3488,0x3488,0x3489,0x3488,0x3488,0x3488,0x3067,0x3066,0x2C46,0x2846,0x2445,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2845,0x2825,0x2845,0x2845,0x2825,0x2825,0x2425,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2023,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x2023,0x2023,0x2024,0x2424,0x2424,0x2425,0x2825,0x2824,0x2424,0x2424,0x2425,0x2425,0x2424,0x2425,0x2424,0x2424,0x2024,0x2424,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,
    0x2445,0x2445,0x2445,0x2445,0x2025,0x2024,0x2024,0x1C24,0x1C24,0x1C23,0x1C23,0x2023,0x2024,0x2024,0x2023,0x2023,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1802,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C24,0x1C24,0x2024,0x2024,0x2024,0x1C23,0x2023,0x2424,0x2825,0x2845,0x2C46,0x2C46,0x3067,0x3468,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3888,0x3488,0x3067,0x2C46,0x2846,0x2845,0x2425,0x2825,0x2845,0x2845,0x2845,0x2845,0x2845,0x2825,0x2825,0x2845,0x2825,0x2825,0x2825,0x2825,0x2425,0x2425,0x2424,0x2424,0x2424,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2023,0x1C23,0x1C23,0x2023,0x2023,0x2023,0x2023,0x2424,0x2424,0x2825,0x2825,0x2845,0x2845,0x2825,0x2825,0x2824,0x2825,0x2825,0x2425,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,
    0x2445,0x2445,0x2445,0x2045,0x2045,0x2024,0x2024,0x1C24,0x1C23,0x1C23,0x1C23,0x2024,0x2024,0x2024,0x2024,0x2023,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C03,0x1C23,0x2024,0x2024,0x2024,0x2024,0x2024,0x2424,0x2425,0x2845,0x2C46,0x2C46,0x3067,0x3468,0x3468,0x3488,0x3488,0x3488,0x3488,0x3488,0x3488,0x3468,0x3067,0x2C46,0x2845,0x2425,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2845,0x2825,0x2825,0x2825,0x2825,0x2425,0x2425,0x2424,0x2024,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2023,0x2023,0x1C23,0x2023,0x2023,0x2024,0x2424,0x2825,0x2845,0x2C45,0x2C45,0x2C46,0x2C45,0x2845,0x2825,0x2825,0x2825,0x2425,0x2425,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2425,0x2425,0x2425,0x2024,
    0x2024,0x2025,0x2445,0x2025,0x2024,0x2024,0x1C23,0x1C23,0x2023,0x2023,0x2023,0x2024,0x2424,0x2024,0x2024,0x2024,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C23,0x1C23,0x2023,0x2024,0x2024,0x2024,0x2424,0x2424,0x2425,0x2825,0x2845,0x2846,0x2C46,0x3067,0x3067,0x3468,0x3488,0x3488,0x3488,0x3488,0x3488,0x3468,0x3067,0x2C66,0x2C46,0x2825,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2845,0x2825,0x2425,0x2425,0x2425,0x2425,0x2425,0x2424,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2023,0x2023,0x2023,0x2023,0x2424,0x2424,0x2825,0x2825,0x2C45,0x2C46,0x3046,0x2C46,0x2C46,0x2C25,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2424,0x2424,0x2424,0x2425,0x2425,0x2425,0x2425,0x2425,0x2424,
    0x1C23,0x1C24,0x2024,0x2024,0x2024,0x2024,0x2023,0x2024,0x2023,0x2023,0x2024,0x2024,0x2024,0x2424,0x2024,0x2024,0x2023,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C04,0x2024,0x2024,0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2825,0x2845,0x2845,0x2845,0x2C46,0x2C46,0x2C67,0x3067,0x3467,0x3068,0x3467,0x3467,0x3467,0x3467,0x3467,0x3067,0x2C46,0x2C46,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2424,0x2424,0x2425,0x2825,0x2425,0x2425,0x2425,0x2425,0x2424,0x2024,0x2424,0x2024,0x2024,0x2424,0x2024,0x2024,0x2023,0x2023,0x2024,0x2424,0x2824,0x2825,0x2825,0x2C25,0x2C46,0x3046,0x3046,0x2C46,0x2C26,0x2825,0x2825,0x2424,0x2424,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2825,0x2825,0x2825,0x2825,0x2425,0x2424,
    0x1C23,0x1C23,0x1C24,0x2024,0x2024,0x1C23,0x1C03,0x1C23,0x1C23,0x2024,0x2024,0x2024,0x2024,0x2444,0x2424,0x2424,0x2023,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C03,0x1C24,0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2425,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x3067,0x3067,0x3067,0x3468,0x3467,0x3067,0x3467,0x3067,0x3067,0x2C46,0x2845,0x2845,0x2825,0x2425,0x2425,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2424,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2424,0x2024,0x2424,0x2024,0x2023,0x2024,0x2424,0x2424,0x2825,0x2C45,0x2C45,0x2C45,0x2C46,0x3046,0x3046,0x2C46,0x2C46,0x2825,0x2825,0x2425,0x2424,0x2424,0x2424,0x2024,0x2024,0x2024,0x2424,0x2024,0x2024,0x2424,0x2825,0x2825,0x2825,0x2825,0x2825,0x2424,0x2424,
    0x2024,0x2024,0x2024,0x1C24,0x1C24,0x1C03,0x1C03,0x1C03,0x1C23,0x2024,0x2024,0x2024,0x2024,0x2424,0x2444,0x2424,0x2424,0x2023,0x1C03,0x1C03,0x1C03,0x1C23,0x1C23,0x1C23,0x1C03,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2425,0x2425,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C66,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C46,0x2C45,0x2845,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2424,0x2425,0x2425,0x2425,0x2424,0x2424,0x2425,0x2424,0x2024,0x2024,0x2024,0x2024,0x2424,0x2825,0x2825,0x2825,0x2C46,0x3046,0x3046,0x3046,0x3046,0x3046,0x2C45,0x2825,0x2825,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2024,0x2424,0x2424,0x2824,0x2824,0x2825,0x2825,0x2825,0x2825,0x2825,0x2425,
    0x2024,0x2024,0x2024,0x1C03,0x1C23,0x1C03,0x1C03,0x1C23,0x2024,0x2024,0x2024,0x2024,0x2024,0x2025,0x2424,0x2424,0x2424,0x2023,0x2023,0x1C23,0x1C03,0x1C03,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x1C23,0x2023,0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2824,0x2425,0x2425,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x3067,0x3067,0x3067,0x3067,0x3067,0x3067,0x2C46,0x2C46,0x2845,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2424,0x2425,0x2425,0x2425,0x2425,0x2425,0x2425,0x2424,0x2425,0x2825,0x2424,0x2424,0x2825,0x2825,0x2C25,0x2C46,0x3046,0x3046,0x3046,0x3046,0x2C46,0x2C25,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2824,0x2824,0x2424,0x2424,0x2825,0x2825,0x2825,0x2825,0x2825,0x2425,
    0x1C03,0x1C23,0x1C23,0x1C03,0x1C03,0x1C03,0x1C03,0x1C24,0x2024,0x2024,0x2024,0x2024,0x2024,0x2045,0x2025,0x2424,0x2424,0x2024,0x2023,0x2023,0x1C03,0x1C03,0x1C23,0x1C23,0x1C24,0x1C24,0x1C23,0x2023,0x1C23,0x1C23,0x2024,0x2024,0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2845,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2C45,0x2C46,0x2C46,0x2C66,0x3067,0x3467,0x3067,0x3067,0x3067,0x3066,0x2C46,0x2846,0x2845,0x2425,0x2424,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2425,0x2425,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2C45,0x2C46,0x2C46,0x3046,0x3046,0x3046,0x2C46,0x2C46,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2425,0x2424,0x2424,0x2424,0x2824,0x2824,0x2824,0x2424,0x2424,0x2824,0x2825,0x2825,0x2825,0x2825,0x2424,0x2424,
    0x1C03,0x1C23,0x1C23,0x1C03,0x1C03,0x1C03,0x1C03,0x2024,0x2024,0x2024,0x2024,0x2024,0x2024,0x2045,0x2025,0x2424,0x2424,0x2424,0x2023,0x2023,0x2023,0x1C03,0x1C03,0x1C03,0x1C24,0x1C24,0x1C23,0x1C23,0x2023,0x1C24,0x2024,0x2024,0x2024,0x2024,0x2024,0x2424,0x2424,0x2424,0x2424,0x2424,0x2425,0x2425,0x2845,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C46,0x2C45,0x2845,0x2845,0x2845,0x2C46,0x3067,0x3467,0x3467,0x3067,0x3067,0x3066,0x2C66,0x2C45,0x2845,0x2845,0x2445,0x2444,0x2444,0x2424,0x2425,0x2825,0x2825,0x2825,0x2845,0x2845,0x2846,0x2845,0x2845,0x2825,0x2C45,0x2C46,0x2C46,0x3046,0x3046,0x3046,0x3046,0x2C46,0x2C45,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2825,0x2424,0x2824,0x2825,0x2824,0x2824,0x2824,0x2424,0x2424,0x2424,0x2825,0x2825,0x2425,0x2424,0x2424,0x2424
};

EWRAM_BSS static uint16_t mana_coin_base[FA_W * FA_H];
static int mana_coin_base_ready = 0;
static int mana_coin_prev_diag = -999;
static int mana_coin_cached_x = -1, mana_coin_cached_y = -1;

static void draw_mana_coin_full_art_ex(int art_x, int art_y, int art_w, int art_h, const char *nm, int force_full) {
    uint16_t coin_cyan = RGB15(3, 18, 22);
    uint16_t coin_cyan_hi = RGB15(14, 27, 29);
    uint16_t coin_purple = RGB15(16, 5, 24);
    uint16_t coin_dark = RGB15(1, 10, 14);
    uint16_t coin_rim = RGB15(6, 20, 24);
    uint16_t coin_shim_alt = RGB15(16, 14, 24);
    uint16_t art_bg = 0x30C8u; /* matches attached art edge color */

    if (force_full || !mana_coin_base_ready || art_x != mana_coin_cached_x || art_y != mana_coin_cached_y) {
        if (art_w == MANA_COIN_ART_W && art_h == MANA_COIN_ART_H &&
            (art_x & 1) == 0 && art_x >= 0 && art_y >= 0 &&
            art_x + art_w <= SCREEN_W && art_y + art_h <= SCREEN_H) {
            /* Exact-size art: straight row copy, two pixels per write.
             * The scaled path below divides per pixel, and division here
             * is a software loop, so rebuilding the coin used to stall
             * for a visible chunk of a second. */
            for (int ry = 0; ry < art_h; ry++) {
                volatile uint32_t *dst = (volatile uint32_t *)&VRAM[(art_y + ry) * SCREEN_W + art_x];
                const uint16_t *srow = &k_mana_coin_art[ry * MANA_COIN_ART_W];
                for (int rx = 0; rx < art_w; rx += 2)
                    dst[rx >> 1] = (uint32_t)srow[rx] | ((uint32_t)srow[rx + 1] << 16);
            }
        } else {
            fill_rect(art_x, art_y, art_w, art_h, art_bg);
            /* Slot 3:4 custom Mana Coin art tight into the full art frame */
            for (int ry = 0; ry < art_h; ry++) {
                int py = art_y + ry;
                if (py < 0 || py >= SCREEN_H) continue;
                int sy = (ry * MANA_COIN_ART_H) / art_h;
                if (sy >= MANA_COIN_ART_H) sy = MANA_COIN_ART_H - 1;
                volatile uint16_t *dst = &VRAM[py * SCREEN_W + art_x];
                const uint16_t *srow = &k_mana_coin_art[sy * MANA_COIN_ART_W];
                for (int rx = 0; rx < art_w; rx++) {
                    int px = art_x + rx;
                    if (px < 0 || px >= SCREEN_W) continue;
                    int sx = (rx * MANA_COIN_ART_W) / art_w;
                    if (sx >= MANA_COIN_ART_W) sx = MANA_COIN_ART_W - 1;
                    dst[rx] = srow[sx];
                }
            }
        }
        (void)coin_cyan; (void)coin_dark; (void)coin_rim; (void)art_bg; (void)nm; (void)coin_cyan_hi;
        /* Thin purple outer border */
        draw_rect_outline(art_x, art_y, art_w, art_h, coin_purple);

        /* Cache static base pixels in EWRAM so animation never redraws the whole card */
        if (art_w == FA_W && art_h == FA_H) {
            if (art_w == MANA_COIN_ART_W && art_h == MANA_COIN_ART_H) {
                /* Same pixels as on screen (art + purple border), copied
                 * from ROM instead of reading VRAM back. */
                for (int ry = 0; ry < FA_H; ry++) {
                    const uint16_t *src = &k_mana_coin_art[ry * MANA_COIN_ART_W];
                    uint16_t *dst = &mana_coin_base[ry * FA_W];
                    for (int rx = 0; rx < FA_W; rx++) dst[rx] = src[rx];
                    dst[0] = coin_purple;
                    dst[FA_W - 1] = coin_purple;
                }
                for (int rx = 0; rx < FA_W; rx++) {
                    mana_coin_base[rx] = coin_purple;
                    mana_coin_base[(FA_H - 1) * FA_W + rx] = coin_purple;
                }
            } else {
                for (int ry = 0; ry < FA_H; ry++) {
                    const volatile uint16_t *src = &VRAM[(art_y + ry) * SCREEN_W + art_x];
                    uint16_t *dst = &mana_coin_base[ry * FA_W];
                    for (int rx = 0; rx < FA_W; rx++) dst[rx] = src[rx];
                }
            }
            mana_coin_base_ready = 1;
            mana_coin_cached_x = art_x;
            mana_coin_cached_y = art_y;
            mana_coin_prev_diag = -999;
        }
    }

    /* Fast delta-only diagonal shimmer: erase old stripe, draw new stripe */
    int diag_span = art_w + art_h + 24;
    int diag_pos = (int)((g_coin_anim_frame * 2u) % (uint32_t)diag_span) - 12;
    if (diag_pos == mana_coin_prev_diag) return;

    if (mana_coin_base_ready && art_w == FA_W && art_h == FA_H && mana_coin_prev_diag > -900) {
        /* Wait for full vblank so the delta erase never tears / flickers */
        while (REG_VCOUNT >= 160) {}
        while (REG_VCOUNT < 160) {}
        int old_d = mana_coin_prev_diag;
        for (int ry = 1; ry < art_h - 1; ry++) {
            int py = art_y + ry;
            if (py < 0 || py >= SCREEN_H) continue;
            int rx0 = old_d - ry;
            for (int d = -2; d <= 6; d++) {
                int rx = rx0 + d;
                if (rx < 1 || rx >= art_w - 1 || art_x + rx < 0 || art_x + rx >= SCREEN_W) continue;
                VRAM[py * SCREEN_W + art_x + rx] = mana_coin_base[ry * FA_W + rx];
            }
        }
    }
    /* Upgraded holographic/foil rainbow sheen: blends smoothly with base art */
    static const uint16_t holo_grad[9] = {
        RGB15(10, 22, 31), RGB15(14, 28, 31), RGB15(26, 31, 30),
        RGB15(31, 31, 24), RGB15(31, 24, 30), RGB15(26, 16, 31),
        RGB15(18, 16, 31), RGB15(12, 20, 31), RGB15(10, 22, 31)
    };
    for (int ry = 1; ry < art_h - 1; ry++) {
        int py = art_y + ry;
        if (py < 0 || py >= SCREEN_H) continue;
        int rx0 = diag_pos - ry;
        for (int d = -2; d <= 6; d++) {
            int rx = rx0 + d;
            if (rx < 1 || rx >= art_w - 1 || art_x + rx < 0 || art_x + rx >= SCREEN_W) continue;
            uint16_t base = (mana_coin_base_ready && art_w == FA_W && art_h == FA_H)
                            ? mana_coin_base[ry * FA_W + rx] : VRAM[py * SCREEN_W + art_x + rx];
            uint16_t tint = holo_grad[(d + 2) % 9];
            int br = base & 31, bg = (base >> 5) & 31, bb = (base >> 10) & 31;
            int tr = tint & 31, tg = (tint >> 5) & 31, tb = (tint >> 10) & 31;
            int nr = (br * 5 + tr * 3) >> 3; if (nr > 31) nr = 31;
            int ng = (bg * 5 + tg * 3) >> 3; if (ng > 31) ng = 31;
            int nb = (bb * 5 + tb * 3) >> 3; if (nb > 31) nb = 31;
            if (d >= 1 && d <= 3) { nr = (nr + 3 > 31) ? 31 : nr + 3; ng = (ng + 3 > 31) ? 31 : ng + 3; nb = (nb + 3 > 31) ? 31 : nb + 3; }
            VRAM[py * SCREEN_W + art_x + rx] = RGB15(nr, ng, nb);
        }
    }
    (void)coin_cyan_hi; (void)coin_shim_alt;
    mana_coin_prev_diag = diag_pos;
}
static __attribute__((unused)) void draw_mana_coin_full_art(int art_x, int art_y, int art_w, int art_h, const char *nm) {
    draw_mana_coin_full_art_ex(art_x, art_y, art_w, art_h, nm, 0);
}
/* Refined mana cost bubble: soft shadow, bright rim, shaded blue body,
 * top-left highlight, cost digits with a drop shadow. */
static __attribute__((unused)) void draw_mana_cost_bubble(int cx, int cy, int cost) {
    draw_filled_circle(cx + 1, cy + 2, 8, RGB15(0, 2, 8));
    draw_filled_circle(cx, cy, 9, RGB15(1, 5, 16));
    draw_filled_circle(cx, cy, 8, RGB15(8, 22, 31));
    draw_filled_circle(cx, cy, 7, RGB15(3, 13, 28));
    draw_filled_circle(cx - 1, cy - 1, 6, RGB15(4, 18, 31));
    fill_rect(cx - 4, cy - 5, 3, 2, RGB15(20, 30, 31));
    fill_rect(cx - 5, cy - 3, 2, 2, RGB15(14, 26, 31));
    fill_rect(cx - 3, cy + 5, 7, 1, RGB15(2, 8, 22));
    draw_two_digits(cx - 6, cy - 2, cost, 1, RGB15(1, 4, 14));
    draw_two_digits(cx - 6, cy - 3, cost, 1, 0x7FFF);
}
/* Small mana bubble for full art, matching the mini card's compact
 * top-right cost: 13px across instead of 19px. */
static void draw_mana_cost_bubble_small(int cx, int cy, int cost) {
    /* Slightly larger bubble + scale-1 digits for full-art readability */
    draw_filled_circle(cx + 1, cy + 2, 8, RGB15(0, 2, 8));
    draw_filled_circle(cx, cy, 8, RGB15(1, 5, 16));
    draw_filled_circle(cx, cy, 7, RGB15(8, 22, 31));
    draw_filled_circle(cx, cy, 6, RGB15(3, 13, 28));
    draw_filled_circle(cx - 1, cy - 1, 5, RGB15(4, 18, 31));
    fill_rect(cx - 4, cy - 5, 3, 2, RGB15(20, 30, 31));
    fill_rect(cx - 5, cy - 3, 2, 2, RGB15(14, 26, 31));
    draw_two_digits(cx - 6, cy - 2, cost, 1, RGB15(1, 4, 14));
    draw_two_digits(cx - 6, cy - 3, cost, 1, 0x7FFF);
}
/* Full-art frame colors match the mini cards exactly: same fill and
 * frame color per type (field wipe dark purple, secret purple,
 * heal green, continuous blue, damage red, gear gold, monster brown). */
static void full_art_frame_colors(const struct Card *card, uint16_t *bg, uint16_t *rim, uint16_t *in) {
    *bg = RGB15(6, 3, 1); *rim = RGB15(18, 11, 5); *in = RGB15(12, 7, 3); /* monster mini */
    if (!card || !card->active) return;
    if (card_is_foil(card)) { *bg = RGB15(5, 2, 12); *rim = RGB15(31, 12, 28); *in = RGB15(2, 30, 31); return; }
    if (card->spell_effect == SPELL_BLACKHOLE &&
        (card->kind == CARD_SPELL || card->kind == CARD_TRAP)) {
        *bg = RGB15(7, 1, 13); *rim = RGB15(17, 4, 25); *in = RGB15(11, 2, 19);
    } else if (card->kind == CARD_TRAP) {
        *bg = RGB15(8, 2, 14); *rim = RGB15(20, 8, 31); *in = RGB15(13, 5, 22);
    } else if (card->kind == CARD_GEAR) {
        *bg = RGB15(12, 8, 1); *rim = RGB15(31, 22, 4); *in = RGB15(20, 14, 2);
    } else if (card->kind == CARD_SPELL && card->spell_effect == SPELL_HEAL) {
        *bg = RGB15(1, 9, 3); *rim = RGB15(6, 31, 12); *in = RGB15(3, 20, 7);
    } else if (card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT) {
        *bg = RGB15(1, 5, 16); *rim = RGB15(6, 20, 31); *in = RGB15(3, 12, 24);
    } else if (card->kind == CARD_SPELL &&
               (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT)) {
        *bg = RGB15(10, 1, 2); *rim = RGB15(31, 6, 6); *in = RGB15(18, 3, 4);
    } else if (card->kind == CARD_SPELL) {
        *bg = RGB15(1, 4, 12); *rim = RGB15(4, 16, 31); *in = RGB15(2, 10, 22);
    }
}
static void full_art_outer_colors(const struct Card *card, uint16_t glow_outer, uint16_t glow_inner,
                                  uint16_t *outer, uint16_t *inner) {
    (void)glow_outer; (void)glow_inner;
    *outer = RGB15(12, 7, 3); *inner = RGB15(18, 11, 5); /* monster mini */
    if (!card || !card->active) return;
    if (card_is_foil(card)) { *outer = RGB15(31, 12, 28); *inner = RGB15(2, 30, 31); return; }
    if (card->spell_effect == SPELL_BLACKHOLE &&
        (card->kind == CARD_SPELL || card->kind == CARD_TRAP)) {
        *outer = RGB15(13, 3, 20); *inner = RGB15(17, 4, 25);
    } else if (card->kind == CARD_TRAP) {
        *outer = RGB15(13, 5, 22); *inner = RGB15(20, 8, 31);
    } else if (card->kind == CARD_GEAR) {
        *outer = RGB15(20, 14, 2); *inner = RGB15(31, 22, 4);
    } else if (card->kind == CARD_SPELL && card->spell_effect == SPELL_HEAL) {
        *outer = RGB15(3, 20, 7); *inner = RGB15(6, 31, 12);
    } else if (card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT) {
        *outer = RGB15(3, 12, 24); *inner = RGB15(6, 20, 31);
    } else if (card->kind == CARD_SPELL &&
               (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT)) {
        *outer = RGB15(18, 3, 4); *inner = RGB15(31, 6, 6);
    } else if (card->kind == CARD_SPELL) {
        *outer = RGB15(2, 10, 22); *inner = RGB15(4, 16, 31);
    }
}
static void update_inspection_slot_only(enum ViewMode mode, enum ArtSide art_side, enum DetailSide detail_side, int focus_row, int slot_index, const struct Card *card, uint16_t glow_outer, uint16_t glow_inner) {
    uint16_t art_bg = RGB15(2,4,8), panel_bg = RGB15(1,2,4);
    uint16_t gold_txt = RGB15(31,26,6), soft_txt = RGB15(26,28,31);
    const char *nm = card_name(card);
    if (mode == VIEW_FULL_ART && art_side == ART_FRONT) {
        int art_w = FA_W, art_h = FA_H, art_x = FA_X, art_y = FA_Y;
        if (card && card->active && card->card_id == 1) {
            uint16_t outer_col, inner_col;
            full_art_outer_colors(card, glow_outer, glow_inner, &outer_col, &inner_col);
            draw_rect_outline(art_x - 2, art_y - 2, art_w + 4, art_h + 4, outer_col);
            draw_rect_outline(art_x - 1, art_y - 1, art_w + 2, art_h + 2, inner_col);
            /* Force full coin base whenever cache was invalidated by another card */
            draw_mana_coin_full_art_ex(art_x, art_y, art_w, art_h, nm, !mana_coin_base_ready);
            /* Small mana bubble, top-right, on Mana Coin full art */
            draw_mana_cost_bubble_small(art_x + art_w - 12, art_y + 12, (int)card->cost);
            return;
        }
        /* Leaving Mana Coin (or any non-coin): invalidate so return always rebuilds */
        mana_coin_base_ready = 0;
        mana_coin_prev_diag = -999;
        int is_field_wipe = (card && card->active && card->spell_effect == SPELL_BLACKHOLE &&
                             (card->kind == CARD_SPELL || card->kind == CARD_TRAP));
        int is_secret = (card && card->active && card->kind == CARD_TRAP && !is_field_wipe);
        int is_heal = (card && card->active && card->kind == CARD_SPELL && card->spell_effect == SPELL_HEAL);
        int is_cont = (card && card->active && card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT);
        uint16_t badge_col = (card && card->active) ? card_neon_color(card->kind, glow_outer) : RGB15(12,14,18);
        if (card && card->active && card->kind == CARD_CREATURE) badge_col = RGB15(18, 11, 5);
        else if (is_secret) badge_col = RGB15(20, 8, 31);
        else if (is_heal) badge_col = RGB15(6, 31, 12);
        else if (is_cont) badge_col = RGB15(6, 20, 31);
        else if (card && card->active && card->kind == CARD_SPELL &&
                 (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT))
            badge_col = RGB15(31, 6, 6);
        if (card_is_foil(card)) badge_col = RGB15(31, 16, 31);
        /* Repaint the whole frame so flipping cards in full art also
         * flips the frame color (secret / heal / continuous / wipe). */
        {
            uint16_t fa_bg, fa_rim, fa_in, outer_col, inner_col;
            full_art_frame_colors(card, &fa_bg, &fa_rim, &fa_in);
            full_art_outer_colors(card, glow_outer, glow_inner, &outer_col, &inner_col);
            fill_rect(art_x, art_y, art_w, art_h, fa_bg);
            if (card_is_foil(card)) {
                draw_prismatic_frame(art_x - 2, art_y - 2, art_w + 4, art_h + 4, 4);
            } else {
                draw_rect_outline(art_x - 2, art_y - 2, art_w + 4, art_h + 4, outer_col);
                draw_rect_outline(art_x - 1, art_y - 1, art_w + 2, art_h + 2, inner_col);
                draw_rect_outline(art_x, art_y, art_w, art_h, fa_rim);
                draw_rect_outline(art_x + 1, art_y + 1, art_w - 2, art_h - 2, fa_in);
            }
        }
        uint16_t panel_tint = is_field_wipe ? RGB15(4, 0, 9) : RGB15(2, 3, 6); /* mini art window */
        /* Name banner: fit-compressed so 23-char PRISMATIC names fit
         * clear of the mana bubble. */
        fill_rect(art_x + 3, art_y + 3, art_w - 6, 12,
                  card_is_foil(card) ? RGB15(5, 2, 12) : panel_tint);
        draw_text_fit(art_x + 5, art_y + 5, nm, art_w - 22,
                      card_is_foil(card) ? RGB15(31, 31, 28) : gold_txt);
        /* Art window */
        fill_rect(art_x + 8, art_y + 18, art_w - 16, art_h - 46,
                  (is_field_wipe || is_secret || is_heal || is_cont) ? panel_tint : art_bg);
        draw_rect_outline(art_x + 8, art_y + 18, art_w - 16, art_h - 46,
                          is_field_wipe ? RGB15(13, 3, 20) : badge_col);
        /* No icons in center of any cards — icons appear only on corners and stats bar. */
        /* No type letters anywhere on the art: the type icon alone
         * sits in the very top-left corner, drawn below. */
        /* Bottom stats bar */
        fill_rect(art_x + 4, art_y + art_h - 24, art_w - 8, 20, panel_tint);
        draw_rect_outline(art_x + 4, art_y + art_h - 24, art_w - 8, 20,
                          is_field_wipe ? RGB15(17, 4, 25) : badge_col);
        int atk = (card && card->active) ? card->atk : 0;
        int hp  = (card && card->active) ? card->hp  : 0;
        int by = art_y + art_h - 21;
        if (is_field_wipe) {
            /* Only mark on the card: purple swirl, center-bottom. */
            draw_field_wipe_swirl(art_x + art_w / 2, by + 7, 5);
        } else if (card && card->active && (card->kind == CARD_SPELL || card->kind == CARD_TRAP)) {
            int scx = art_x + art_w / 2;
            if (card->spell_effect == SPELL_HEAL) {
                int hv = (hp > 0) ? hp : ((atk > 0) ? atk : 2);
                if (atk > 0) {
                    /* Green single-target bolt + centered green number. */
                    draw_damage_effect_icon(scx - 22, by + 3, 11, 0, RGB15(6, 31, 12));
                } else {
                    /* Green hollow circle + centered green number */
                    for (int dy = -5; dy <= 5; dy++) for (int dx = -5; dx <= 5; dx++) {
                        int d2 = dx * dx + dy * dy;
                        if (d2 <= 25 && d2 >= 16)
                            VRAM[(by + 7 + dy) * SCREEN_W + (scx - 16 + dx)] = RGB15(6, 31, 12);
                    }
                }
                draw_two_digits(scx - 6, by, hv, 2, RGB15(6, 31, 12));
            } else if (card->spell_effect == SPELL_FIREBOLT || card->spell_effect == SPELL_DIRECT) {
                /* Same meaning as the mini cards: bolt = one target; hollow
                 * ring = area damage (currently the FIREBOLT trap only). */
                int aoe = (card->kind == CARD_TRAP && card->spell_effect == SPELL_FIREBOLT);
                draw_damage_effect_icon(scx - 22, by + 3, 11, aoe, RGB15(31, 6, 6));
                draw_two_digits(scx - 6, by, atk, 2, RGB15(31, 6, 6));
            } else {
                draw_two_digits(scx - 12, by, atk, 2, soft_txt);
            }
        } else if (card && card->active && card->kind == CARD_GEAR) {
            /* Gear buffs: gold pluses, not sword / heart. */
            draw_gold_plus_icon(art_x + 16, by + 4, 3);
            draw_two_digits(art_x + 26, by, atk, 2, gold_txt);
            draw_gold_plus_icon(art_x + 62, by + 4, 3);
            draw_two_digits(art_x + 72, by, hp, 2, gold_txt);
        } else {
            int has_flag = (card && card->active && card->kind == CARD_CREATURE && card->flags);
            if (has_flag) {
                draw_stat_icon(art_x + 7, by + 4, 0, 1);
                draw_two_digits(art_x + 15, by, atk, 2, RGB15(31, 24, 6));
                draw_flag_icon(art_x + (art_w / 2) - 7, by, card->flags, 2);
                draw_stat_icon(art_x + art_w - 43, by + 4, 2, 1);
                draw_two_digits(art_x + art_w - 35, by, hp, 2, RGB15(31, 24, 6));
            } else {
                draw_stat_icon(art_x + 16, by + 4, 0, 1);
                draw_two_digits(art_x + 26, by, atk, 2, RGB15(31, 24, 6));
                draw_stat_icon(art_x + 62, by + 4, 2, 1);
                draw_two_digits(art_x + 72, by, hp, 2, RGB15(31, 24, 6));
            }
        }
        /* Monsters match the mini card: no MN / type icon at all,
         * just the small skill icon in the very top-left corner.
         * Other types keep their small type icon there (gear cog,
         * continuous infinity, secret, spell). Field wipes keep
         * only their center-bottom swirl. */
        /* Top-left icons removed on full art for all card types (monster icon moved to bottom bar). */
        /* Small mana bubble in the very top-right, like the mini card */
        if (card && card->active)
            draw_mana_cost_bubble_small(art_x + art_w - 12, art_y + 12, (int)card->cost);
    } else if (mode == VIEW_DETAILS && detail_side == DETAIL_DESC) {
        int px = 8, py = 6, pw = SCREEN_W - 16;
        const char *d1 = "", *d2 = "";
        card_short_desc(card, &d1, &d2);
        fill_rect(px + 8, py + 8, pw - 16, 14, RGB15(26,16,4));
        int nlen = str_len_simple(nm);
        draw_text_5x7(px + (pw - nlen * 6) / 2, py + 11, nm, 1, 0x7FFF);
        fill_rect(px + 14, py + 28, pw - 28, 48, panel_bg);
        if (card && card->active && card->card_id == 1) {
            draw_text_5x7(px + 18, py + 34, "A COIN OVERFLOWING WITH", 1, gold_txt);
            draw_text_5x7(px + 18, py + 46, "MANA, WILL COME IN HANDY", 1, gold_txt);
            draw_text_5x7(px + 18, py + 58, "LATER!", 1, gold_txt);
            draw_text_5x7(px + 18, py + 76, "+1 MANA THIS TURN ONLY.", 1, RGB15(8, 28, 31));
        } else {
            if (card && card->active && card->card_id == 1) {
                draw_text_5x7(px + 18, py + 34, "A COIN OVERFLOWING WITH", 1, gold_txt);
                draw_text_5x7(px + 18, py + 46, "MANA, WILL COME IN HANDY", 1, gold_txt);
                draw_text_5x7(px + 18, py + 58, "LATER!", 1, gold_txt);
                draw_text_5x7(px + 18, py + 76, "+1 MANA THIS TURN ONLY.", 1, RGB15(8, 28, 31));
            } else {
                draw_text_5x7(px + 18, py + 34, d1, 1, gold_txt);
                draw_text_5x7(px + 18, py + 50, d2, 1, soft_txt);
            }
        }
        if (card && card->flags && !(card->kind == CARD_SPELL && card->spell_effect == SPELL_CONT)) draw_flag_icon(px + pw - 30, py + 36, card->flags, 2);
    } else if (mode == VIEW_DETAILS && detail_side == DETAIL_STATS) {
        int px = 8, py = 6, pw = SCREEN_W - 16, max_bw = pw - 88;
        /* Header with card name */
        fill_rect(px + 8, py + 8, pw - 16, 14, (focus_row >= FOCUS_OPP_CREATURE) ? RGB15(26,6,18) : RGB15(4,16,22));
        int nlen = str_len_simple(nm);
        draw_text_5x7(px + (pw - nlen * 6) / 2, py + 11, nm, 1, 0x7FFF);
        int vals[2] = { (card && card->active) ? card->atk : 0, (card && card->active) ? card->hp : 0 };
        static const int kinds[2] = { 0, 2 };
        uint16_t cols[2] = { RGB15(22,26,31), RGB15(31,6,10) };
        for (int s = 0; s < 2; s++) {
            int sy = py + 40 + s * 40;
            fill_rect(px + 12, sy, pw - 24, 30, panel_bg);
            draw_rect_outline(px + 12, sy, pw - 24, 30, RGB15(2,14,16));
            draw_stat_icon(px + 20, sy + 8, kinds[s], 2);
            draw_two_digits(px + 42, sy + 8, vals[s], 2, 0x7FFF);
            int bw = vals[s] * 12; if (bw < 0) bw = 0; if (bw > max_bw) bw = max_bw;
            if (bw > 0) fill_rect(px + 76, sy + 11, bw, 8, cols[s]);
        }
    }
    (void)focus_row; (void)slot_index;
}
/* inplace: repaint over the inspection page already on screen instead of
 * clearing first, so flipping to the next card never blinks.
 * clear_interior (details only): 0 = same detail side, content boxes
 * repaint themselves; 1 = desc/stats flip, clear the panel interior;
 * 2 = coming from full art, paint the whole panel shell. */
static void draw_inspection_card_body_ex(enum ViewMode mode, enum ArtSide art_side, enum DetailSide detail_side, int focus_row, int slot_index, const struct Card *card, uint16_t bg_color, uint16_t bar_color, uint16_t glow_outer, uint16_t glow_inner, int inplace, int clear_interior) {
    uint16_t panel_bg = RGB15(1,2,4), gold_txt = RGB15(31,26,6), soft_txt = RGB15(26,28,31);
    if (mode == VIEW_FULL_ART) {
        int art_w = FA_W, art_h = FA_H, art_x = FA_X, art_y = FA_Y;
        if (art_side == ART_FRONT) {
            if (!inplace) {
                uint16_t fa_bg, fa_rim, fa_in;
                full_art_frame_colors(card, &fa_bg, &fa_rim, &fa_in);
                fill_rect(art_x, art_y, art_w, art_h, fa_bg);
                draw_rect_outline(art_x, art_y, art_w, art_h, fa_rim);
                draw_rect_outline(art_x + 1, art_y + 1, art_w - 2, art_h - 2, fa_in);
            }
            /* In place, the slot painter below fills the whole card face
             * (frame, banner, art window, stats bar / coin art) itself. */
            mana_coin_base_ready = 0;
            update_inspection_slot_only(mode, art_side, detail_side, focus_row, slot_index, card, glow_outer, glow_inner);
        } else {
            draw_prismatic_card_back(art_x, art_y, art_w, art_h);
        }
    } else {
        int px = 8, py = 6, pw = SCREEN_W - 16, ph = 148;
        if (!inplace) fill_rect(6, 4, SCREEN_W - 12, 152, bg_color);
        if (inplace && clear_interior == 2) {
            /* Full-art outer frame peeks out above/below the panel. */
            fill_rect(6, 4, SCREEN_W - 12, 2, bg_color);
            fill_rect(6, 154, SCREEN_W - 12, 2, bg_color);
        }
        if (!inplace || clear_interior == 2) {
            fill_rect(px, py, pw, ph, panel_bg);
            /* Match the L-button details panel to the gold double frame on the R-button card. */
            draw_rect_outline(px, py, pw, ph, RGB15(24, 18, 4));
            draw_rect_outline(px + 2, py + 2, pw - 4, ph - 4, RGB15(31, 27, 10));
            draw_rect_outline(px + 4, py + 4, pw - 8, ph - 8, RGB15(12, 8, 2));
        } else if (clear_interior == 1) {
            fill_rect(px + 5, py + 5, pw - 10, ph - 10, panel_bg);
        }
        if (detail_side == DETAIL_STATS) {
            update_inspection_slot_only(mode, art_side, detail_side, focus_row, slot_index, card, glow_outer, glow_inner);
        } else {
            const char *d1 = "", *d2 = "";
            const char *nm = card_name(card);
            card_short_desc(card, &d1, &d2);
            fill_rect(px + 8, py + 8, pw - 16, 14, RGB15(26,16,4));
            int nlen = str_len_simple(nm);
            draw_text_5x7(px + (pw - nlen * 6) / 2, py + 11, nm, 1, 0x7FFF);
            fill_rect(px + 14, py + 28, pw - 28, 48, panel_bg);
            draw_text_5x7(px + 18, py + 34, d1, 1, gold_txt);
            draw_text_5x7(px + 18, py + 50, d2, 1, soft_txt);
        }
    }
    (void)bar_color; (void)glow_inner;
}
static void draw_inspection_card_body(enum ViewMode mode, enum ArtSide art_side, enum DetailSide detail_side, int focus_row, int slot_index, const struct Card *card, uint16_t bg_color, uint16_t bar_color, uint16_t glow_outer, uint16_t glow_inner) {
    draw_inspection_card_body_ex(mode, art_side, detail_side, focus_row, slot_index, card, bg_color, bar_color, glow_outer, glow_inner, 0, 0);
}
/* Collection inspection page-to-page repaint: no full-screen clear, so
 * next/prev card, front/back flip and desc/stats flip never blink.
 * prev_view_mode uses the collection encoding: 1 = full art, 2 = details. */
static void draw_inspection_overlay_inplace(enum ViewMode mode, enum ArtSide art_side, enum DetailSide detail_side, int prev_view_mode, enum ArtSide prev_art_side, enum DetailSide prev_detail_side, const struct Card *card) {
    bgs_off();
    if (mode == VIEW_FULL_ART) {
        /* Next card while the back is showing: the back is identical for
         * every card, so there is literally nothing to repaint. */
        if (prev_view_mode == 1 && prev_art_side == ART_BACK && art_side == ART_BACK) return;
        if (prev_view_mode == 2) {
            /* Erase only the details panel sticking out past the card. */
            fill_rect(6, 4, 56, 152, RGB15(0, 0, 1));
            fill_rect(178, 4, 56, 152, RGB15(0, 0, 1));
        }
        if (art_side == ART_BACK) {
            /* Front slot painter draws its own outer frame; the back does not. */
            draw_rect_outline(FA_X - 2, FA_Y - 2, FA_W + 4, FA_H + 4, RGB15(4, 30, 31));
            draw_rect_outline(FA_X - 1, FA_Y - 1, FA_W + 2, FA_H + 2, RGB15(2, 14, 16));
        }
        draw_inspection_card_body_ex(mode, art_side, detail_side, FOCUS_HAND, 0, card,
                                     RGB15(0,0,1), RGB15(4,30,31), RGB15(4,30,31), RGB15(2,14,16), 1, 0);
    } else {
        int clear_interior = (prev_view_mode == 1) ? 2
                           : ((prev_detail_side != detail_side) ? 1 : 0);
        draw_inspection_card_body_ex(mode, art_side, detail_side, FOCUS_HAND, 0, card,
                                     RGB15(0,0,1), RGB15(4,30,31), RGB15(4,30,31), RGB15(2,14,16), 1, clear_interior);
    }
}
static void draw_inspection_tabs_only(enum ViewMode mode, uint16_t bar_color, uint16_t glow_outer) {
    (void)mode; (void)bar_color; (void)glow_outer; /* tab bar removed */
}
static void draw_inspection_overlay_full(enum ViewMode mode, enum ArtSide art_side, enum DetailSide detail_side, int focus_row, int slot_index, const struct Card *card, uint16_t bg_color, uint16_t bar_color, uint16_t glow_outer, uint16_t glow_inner) {
    bgs_off();
    clear_vram_fast(bg_color); draw_inspection_tabs_only(mode, bar_color, glow_outer);
    if (mode == VIEW_FULL_ART) {
        int art_w = FA_W, art_h = FA_H, art_x = FA_X, art_y = FA_Y;
        uint16_t outer_col = glow_outer, inner_col = glow_inner;
        if (art_side == ART_FRONT)
            full_art_outer_colors(card, glow_outer, glow_inner, &outer_col, &inner_col);
        draw_rect_outline(art_x - 2, art_y - 2, art_w + 4, art_h + 4, outer_col);
        draw_rect_outline(art_x - 1, art_y - 1, art_w + 2, art_h + 2, inner_col);
    }
    draw_inspection_card_body(mode, art_side, detail_side, focus_row, slot_index, card, bg_color, bar_color, glow_outer, glow_inner);
}
static int step_active_row_wrap(int focus_row, int hand_count, int dir, int *hand_sel, int *mem_hand_sel, int *plr_trap_sel, int *mem_plr_trap_sel,
                               int *plr_cre_sel, int *mem_plr_cre_sel, int *opp_cre_sel, int *mem_opp_cre_sel, int *opp_trap_sel, int *mem_opp_trap_sel,
                               const struct Card plr_cre[ZONE_COUNT], const struct Card plr_trap[TRAP_COUNT], const struct Card opp_cre[ZONE_COUNT], const struct Card opp_trap[TRAP_COUNT]) {
    if (focus_row == FOCUS_HAND) { *hand_sel = step_hand_horizontal_wrap(hand_count, *hand_sel, dir); *mem_hand_sel = *hand_sel; return *hand_sel; }
    if (focus_row == FOCUS_PLR_TRAP) { *plr_trap_sel = step_card_row_wrap(plr_trap, TRAP_COUNT, *plr_trap_sel, dir); *mem_plr_trap_sel = *plr_trap_sel; return *plr_trap_sel; }
    if (focus_row == FOCUS_PLR_CREATURE) { *plr_cre_sel = step_ready_creature_wrap(plr_cre, *plr_cre_sel, dir); *mem_plr_cre_sel = *plr_cre_sel; return *plr_cre_sel; }
    if (focus_row == FOCUS_OPP_CREATURE) { *opp_cre_sel = step_card_row_wrap(opp_cre, ZONE_COUNT, *opp_cre_sel, dir); *mem_opp_cre_sel = *opp_cre_sel; return *opp_cre_sel; }
    *opp_trap_sel = step_public_trap_row_wrap(opp_trap, *opp_trap_sel, dir); *mem_opp_trap_sel = *opp_trap_sel; return *opp_trap_sel;
}
static const struct Card *resolve_focused_card(int focus_row, int hand_count, const struct Card hand[MAX_HAND], int hand_sel,
                                               const struct Card plr_trap[TRAP_COUNT], int plr_trap_sel, const struct Card plr_cre[ZONE_COUNT], int plr_cre_sel,
                                               const struct Card opp_cre[ZONE_COUNT], int opp_cre_sel, const struct Card opp_trap[TRAP_COUNT], int opp_trap_sel) {
    static const struct Card empty_card = {0};
    if (focus_row == FOCUS_HAND && hand_count > 0 && hand_sel < hand_count) return &hand[hand_sel];
    if (focus_row == FOCUS_PLR_TRAP) return &plr_trap[plr_trap_sel];
    if (focus_row == FOCUS_PLR_CREATURE) return &plr_cre[plr_cre_sel];
    if (focus_row == FOCUS_OPP_CREATURE) return &opp_cre[opp_cre_sel];
    if (focus_row == FOCUS_OPP_TRAP) {
        /* Never expose an enemy secret through the hover name or inspection UI. */
        if (opp_trap[opp_trap_sel].active && opp_trap[opp_trap_sel].kind == CARD_TRAP) return &empty_card;
        return &opp_trap[opp_trap_sel];
    }
    return &empty_card;
}

static int pause_restart_confirm = 0;
static int pause_restart_yes = 0;
static void draw_pause_menu_overlay(int pause_sel, int is_game_over) {
    static const char *opts[3] = { "RESUME", "RESTART", "MAIN MENU" };
    uint16_t box_bg = RGB15(1,2,4), rim_outer = RGB15(4,30,31), rim_inner = RGB15(4,30,31);
    int bw = 116, bh = 74, bx = (SCREEN_W - bw) / 2, by = (SCREEN_H - bh) / 2;
    fill_rect(bx, by, bw, bh, box_bg);
    draw_rect_outline(bx, by, bw, bh, rim_outer);
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(2,14,16));
    draw_text_5x7(bx + (bw - 6 * 6) / 2, by + 8, pause_restart_confirm ? "RESTART?" : "PAUSED", 1, rim_inner);
    if (pause_restart_confirm) {
        draw_text_5x7(bx + 25, by + 34, pause_restart_yes ? "  NO" : "> NO", 1, RGB15(31,31,24));
        draw_text_5x7(bx + 66, by + 34, pause_restart_yes ? "> YES" : "  YES", 1, RGB15(31,26,6));
        draw_text_5x7(bx + 24, by + 52, "A OK  B CANCEL", 1, RGB15(18,22,31));
        return;
    }
    for (int i = 0; i < 3; i++) {
        int oy = by + 24 + i * 14;
        int is_disabled = (is_game_over && i == 0);
        int is_sel = (i == pause_sel && !is_disabled);
        uint16_t bg = is_sel ? RGB15(4,16,20) : box_bg;
        uint16_t fg = is_disabled ? RGB15(9,10,12) : (is_sel ? RGB15(31,31,24) : RGB15(20,24,28));
        fill_rect(bx + 10, oy - 2, bw - 20, 11, bg);
        if (is_sel) draw_rect_outline(bx + 10, oy - 2, bw - 20, 11, rim_outer);
        const char *lbl = opts[i]; int len = 0; while (lbl[len] != '\0') len++;
        draw_text_5x7(bx + (bw - len * 6) / 2, oy, lbl, 1, fg);
    }
}

static int opt_reset_step = 0;      /* 0=normal, 1=first confirm, 2=second confirm, 3=done notice */
static int opt_reset_yes = 0;       /* 0=NO (default), 1=YES */

static int opt_prev_sel = -1;
static int opt_prev_step = -1;

/* === SHOP: booster packs (1 mana base, 1x/3x/5x multipliers) === */
static int shop_sel = 0; /* 0..2 -> 1x 3x 5x */
static int shop_shell_drawn = 0;
static __attribute__((unused)) int shop_pack_frame = 0;
static int shop_pack_mult = 1;

static void draw_shop_booster_pack(int cx, int cy, int open_top) {
    /* Simple prismatic booster pack graphic */
    int pw = 52, ph = 70;
    int px = cx - pw / 2, py = cy - ph / 2;
    uint16_t body = RGB15(4, 8, 18), rim = RGB15(4, 30, 31), gold = RGB15(31, 26, 6);
    fill_rect(px, py + (open_top ? 8 : 0), pw, ph - (open_top ? 8 : 0), body);
    draw_rect_outline(px, py + (open_top ? 8 : 0), pw, ph - (open_top ? 8 : 0), rim);
    if (!open_top) {
        fill_rect(px, py, pw, 10, RGB15(8, 4, 16));
        draw_rect_outline(px, py, pw, 10, gold);
        draw_text_5x7(px + 8, py + 2, "PACK", 1, gold);
    } else {
        /* torn top flaps */
        fill_rect(px - 2, py, 12, 8, RGB15(8, 4, 16));
        fill_rect(px + pw - 10, py, 12, 8, RGB15(8, 4, 16));
        draw_line_15(px, py + 8, px + 14, py, gold);
        draw_line_15(px + pw, py + 8, px + pw - 14, py, gold);
    }
    /* foil stripe */
    fill_rect(px + 6, py + 18, pw - 12, 4, RGB15(18, 8, 28));
    fill_rect(px + 6, py + 28, pw - 12, 22, RGB15(2, 4, 10));
    draw_text_5x7(px + 10, py + 36, "x5", 1, RGB15(28, 31, 31));
}

static void draw_card_back_mini(int x, int y, int w, int h) {
    fill_rect(x, y, w, h, RGB15(2, 4, 12));
    draw_rect_outline(x, y, w, h, RGB15(4, 30, 31));
    draw_rect_outline(x + 2, y + 2, w - 4, h - 4, RGB15(8, 14, 28));
    fill_rect(x + 4, y + 6, w - 8, h - 12, RGB15(4, 6, 16));
    draw_text_5x7(x + (w - 6) / 2, y + (h - 7) / 2, "?", 1, RGB15(18, 28, 31));
}

/* Enemy secrets travel to the opponent's trap row as a card back. Rendering
 * the real card during this animation briefly exposed its effect icon,
 * stat color, and text before the slot's normal concealment took over. */
static void animate_card_float_face_down(int sx, int sy, int tx, int ty, int w, int h,
                                         uint16_t bg_color, int frames) {
    const int pad = 4;
    int save_w = w + pad * 2, save_h = h + pad * 2;
    int px = -999, py = -999;
    int saved_bgs = bgs_on;
    bgs_on = 0;

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        float_bg_snapshot[i] = VRAM[i];

    for (int f = 1; f <= frames; f++) {
        int inv = frames - f;
        int num = frames * frames - inv * inv;
        int den = frames * frames;
        int cx = sx + (int)idiv_s32((int32_t)(tx - sx) * num, den);
        int cy = sy + (int)idiv_s32((int32_t)(ty - sy) * num, den);
        int arc = (int)idiv_s32(4 * f * (frames - f) * 5, den);
        cy -= arc;

        int nx = cx - pad, ny = cy - pad;
        vsync();
        if (px > -900) restore_rect_from_snapshot(px, py, save_w, save_h);
        draw_card_back_mini(cx, cy, w, h);
        px = nx;
        py = ny;
    }

    if (px > -900) restore_rect_from_snapshot(px, py, save_w, save_h);
    bgs_on = saved_bgs;
    (void)bg_color;
}

static void draw_shop_screen(int sel) {
    static const int mults[3] = { 1, 3, 5 };
    uint16_t bg_col = RGB15(0, 0, 0), gold = RGB15(4, 30, 31);
    if (!shop_shell_drawn) {
        title_star_prev_valid = 0;
        bgs_off();
        clear_vram_fast(bg_col);
        draw_rect_outline(10, 6, SCREEN_W - 20, SCREEN_H - 12, gold);
        draw_text_5x7(16, 10, "SHOP", 2, RGB15(31, 26, 6));
        draw_prismatic_mana_wallet(SCREEN_W - 60, 8);
        draw_shop_booster_pack(SCREEN_W / 2, 70, 0);
        draw_text_5x7((SCREEN_W - 11 * 6) / 2, 112, "BOOSTER x5", 1, RGB15(24, 26, 30));
        draw_text_5x7((SCREEN_W - 14 * 6) / 2, 142, "A BUY   B BACK", 1, RGB15(18, 22, 31));
        shop_shell_drawn = 1;
    }
    /* wager row like 50/50 */
    fill_rect(28, 124, SCREEN_W - 56, 12, bg_col);
    for (int i = 0; i < 3; i++) {
        char buf[10];
        buf[0] = (i == sel) ? '>' : ' ';
        buf[1] = ' ';
        int m = mults[i];
        int p = 2;
        buf[p++] = (char)('0' + m);
        buf[p++] = 'x';
        buf[p] = 0;
        draw_text_5x7(48 + i * 56, 124, buf, 1, i == sel ? RGB15(31, 31, 20) : RGB15(18, 20, 22));
    }
    /* cost note */
    fill_rect(70, 100, 100, 10, bg_col);
    {
        char cbuf[16];
        int cost = mults[sel] * PACK_UNIT_COST; /* 50 mana per pack */
        int p = 0;
        const char *pre = "COST ";
        while (pre[p]) { cbuf[p] = pre[p]; p++; }
        {
            char rev[8]; int rn = 0, v = cost;
            if (v <= 0) rev[rn++] = '0';
            while (v > 0 && rn < 8) { rev[rn++] = (char)('0' + (v % 10)); v /= 10; }
            while (rn > 0) cbuf[p++] = rev[--rn];
        }
        cbuf[p] = 0;
        draw_text_5x7((SCREEN_W - p * 6) / 2, 100, cbuf, 1, RGB15(18, 28, 31));
    }
    (void)sel;
}

/* ---- Booster pack opening ----
 * Sealed pack shakes, the top strip tears open left to right and flies
 * off, the five card backs rise out of the pack, fly one by one into
 * the 5-card list, then flip weakest-first. After that the list is
 * browsable: D-pad moves, L = info, R = full art, B = next pack in
 * the queue (or back to the shop when the queue is empty).
 * A / START skips the animation straight to the list. */
#define PACK_CARD_W 38
#define PACK_CARD_H 50
#define PACK_CARD_GAP 6
#define PACK_ROW_Y 54
#define PACK_START_X ((SCREEN_W - (PACK_SIZE * PACK_CARD_W + (PACK_SIZE - 1) * PACK_CARD_GAP)) / 2)

static int pack_slot_x(int i) { return PACK_START_X + i * (PACK_CARD_W + PACK_CARD_GAP); }

static const char *pack_rarity_short(int rarity) {
    static const char *names[RARITY_COUNT] = { "COMN", "UNCM", "RARE", "EPIC", "LGND", "PRSM" };
    if (rarity < 0) rarity = 0;
    if (rarity >= RARITY_COUNT) rarity = RARITY_COUNT - 1;
    return names[rarity];
}
static uint16_t pack_rarity_color(int rarity) {
    static const uint16_t cols[RARITY_COUNT] = {
        RGB15(16, 20, 26), RGB15(8, 28, 12), RGB15(10, 18, 31),
        RGB15(24, 8, 31), RGB15(31, 24, 6), RGB15(31, 16, 31)
    };
    if (rarity < 0) rarity = 0;
    if (rarity >= RARITY_COUNT) rarity = RARITY_COUNT - 1;
    return cols[rarity];
}
static void pack_append(char *buf, int *p, const char *s) {
    while (*s && *p < 38) buf[(*p)++] = *s++;
    buf[*p] = '\0';
}
static void pack_append_int(char *buf, int *p, int v) {
    char rev[8];
    int rn = 0;
    if (v <= 0) rev[rn++] = '0';
    while (v > 0 && rn < 8) { rev[rn++] = (char)('0' + v % 10); v /= 10; }
    while (rn > 0 && *p < 38) buf[(*p)++] = rev[--rn];
    buf[*p] = '\0';
}
static void pack_draw_centered(int y, const char *s, uint16_t col) {
    draw_text_5x7((SCREEN_W - str_len_simple(s) * 6) / 2, y, s, 1, col);
}
static void pack_draw_header(int pack_no, int pack_total) {
    clear_vram_fast(RGB15(0, 0, 0));
    draw_rect_outline(10, 6, SCREEN_W - 20, SCREEN_H - 12, RGB15(4, 30, 31));
    draw_text_5x7(16, 10, "OPENING", 1, RGB15(31, 26, 6));
    draw_text_5x7(16, 22, "A SKIP", 1, RGB15(12, 16, 22));
    if (pack_total > 1) {
        char buf[16];
        int p = 0;
        buf[0] = '\0';
        pack_append(buf, &p, "PACK ");
        pack_append_int(buf, &p, pack_no);
        pack_append(buf, &p, "/");
        pack_append_int(buf, &p, pack_total);
        pack_draw_centered(10, buf, RGB15(24, 26, 30));
    }
    draw_prismatic_mana_wallet(SCREEN_W - 60, 8);
}
static void pack_draw_placeholder(int i) {
    int x = pack_slot_x(i);
    draw_rect_outline(x, PACK_ROW_Y, PACK_CARD_W, PACK_CARD_H, RGB15(6, 10, 16));
    draw_rect_outline(x + 2, PACK_ROW_Y + 2, PACK_CARD_W - 4, PACK_CARD_H - 4, RGB15(3, 5, 9));
}
/* One list card plus its rarity label. Selected card sits raised with
 * a gold frame; only this slot's rect is repainted, so moving the
 * cursor never flashes the whole list. */
/* Flashing NEW above a card pulled for the first time. Only the
 * label rect is repainted when the flash toggles, never the card. */
static void pack_draw_new_label(int i, int selected, int on) {
    int x = pack_slot_x(i);
    int y = (selected ? PACK_ROW_Y - 4 : PACK_ROW_Y) - 11;
    fill_rect(x + 8, y - 1, 22, 9, RGB15(0, 0, 0));
    if (on)
        draw_text_5x7(x + (PACK_CARD_W - 18) / 2, y, "NEW", 1, RGB15(31, 24, 6));
}
static void pack_draw_list_card(int i, const struct Card *card, int rarity, int selected,
                                int is_new, int flash_on) {
    int x = pack_slot_x(i);
    int y = PACK_ROW_Y - (selected ? 4 : 0);
    const char *rn = pack_rarity_short(rarity);
    /* Flicker fix: never blank the whole slot. The card frame fills
     * the card rect itself, so only erase what it will not repaint:
     * the NEW-label strip above (also covers the raised card's old
     * top edge), the rarity strip below (also covers the old bottom
     * edge when the card raises), and the two outline margins. */
    fill_rect(x - 2, PACK_ROW_Y - 16, PACK_CARD_W + 4, 16, RGB15(0, 0, 0));
    fill_rect(x - 2, PACK_ROW_Y + PACK_CARD_H - 4, PACK_CARD_W + 4, 16, RGB15(0, 0, 0));
    fill_rect(x - 2, PACK_ROW_Y, 2, PACK_CARD_H, RGB15(0, 0, 0));
    fill_rect(x + PACK_CARD_W, PACK_ROW_Y, 2, PACK_CARD_H, RGB15(0, 0, 0));
    draw_mini_full_card_frame(x, y, PACK_CARD_W, PACK_CARD_H, selected, 0, card,
                              0, RGB15(0, 0, 0),
                              card_neon_color(card->kind, RGB15(4, 30, 31)),
                              RGB15(4, 30, 31), RGB15(4, 30, 31));
    if (selected)
        draw_rect_outline(x - 2, y - 2, PACK_CARD_W + 4, PACK_CARD_H + 4, RGB15(31, 24, 6));
    draw_text_5x7(x + (PACK_CARD_W - str_len_simple(rn) * 6) / 2,
                  PACK_ROW_Y + PACK_CARD_H + 3, rn, 1, pack_rarity_color(rarity));
    if (is_new) pack_draw_new_label(i, selected, flash_on);
}
static void pack_draw_list_footer(const struct Card *card, int idx, int rarity, int packs_left) {
    char buf[40];
    char name[24];
    int p = 0;
    {
        const char *n = card_name(card);
        int i = 0;
        while (n[i] && i < 23) { name[i] = n[i]; i++; }
        name[i] = '\0';
    }
    fill_rect(12, 116, SCREEN_W - 24, 36, RGB15(0, 0, 0));
    buf[0] = '\0';
    pack_append(buf, &p, "#");
    pack_append_int(buf, &p, idx);
    pack_append(buf, &p, " ");
    pack_append(buf, &p, name);
    pack_append(buf, &p, "  ");
    pack_append(buf, &p, (str_len_simple(name) > 15)
        ? pack_rarity_short(rarity)
        : k_rarity_name[(rarity >= 0 && rarity < RARITY_COUNT) ? rarity : 0]);
    pack_draw_centered(118, buf, RGB15(31, 31, 24));
    pack_draw_centered(130, "L INFO    R ART", RGB15(18, 22, 31));
    if (packs_left > 0) {
        p = 0;
        buf[0] = '\0';
        pack_append(buf, &p, "B NEXT PACK  ");
        pack_append_int(buf, &p, packs_left);
        pack_append(buf, &p, " LEFT");
        pack_draw_centered(142, buf, RGB15(31, 26, 6));
    } else {
        pack_draw_centered(142, "B BACK TO SHOP", RGB15(31, 26, 6));
    }
}
static void pack_draw_list(const struct Card revealed[PACK_SIZE], const int idx[PACK_SIZE],
                           const int rarity[PACK_SIZE], const int is_new[PACK_SIZE],
                           int sel, int packs_left, int pack_no, int pack_total,
                           int flash_on) {
    pack_draw_header(pack_no, pack_total);
    for (int i = 0; i < PACK_SIZE; i++)
        pack_draw_list_card(i, &revealed[i], rarity[i], i == sel, is_new[i], flash_on);
    pack_draw_list_footer(&revealed[sel], idx[sel], rarity[sel], packs_left);
}
/* Pack mid-tear: the strip left of the tear point has ripped free and
 * curls up, the rest is still sealed, with a jagged white cut edge. */
static void pack_draw_tearing(int cx, int cy, int tear_px) {
    const int pw = 52, ph = 70;
    int px = cx - pw / 2, py = cy - ph / 2, seam = py + 10;
    uint16_t body = RGB15(4, 8, 18), rim = RGB15(4, 30, 31), gold = RGB15(31, 26, 6);
    /* Body is static across the tear: paint it on the first step
     * only. Repainting it (after a stage blank) every step is what
     * made the pack flash while tearing. */
    if (tear_px == 0) {
        fill_rect(px, seam, pw, ph - 10, body);
        draw_rect_outline(px, seam, pw, ph - 10, rim);
        fill_rect(px + 6, py + 18, pw - 12, 4, RGB15(18, 8, 28));
        fill_rect(px + 6, py + 28, pw - 12, 22, RGB15(2, 4, 10));
        draw_text_5x7(px + 10, py + 36, "x5", 1, RGB15(28, 31, 31));
    }
    for (int col = 0; col < pw; col += 4) {
        int wcol = (col + 4 <= pw) ? 4 : (pw - col);
        int lift = 0;
        if (col < tear_px) {
            lift = 2 + (tear_px - col) / 3;
            if (lift > 14) lift = 14;
        }
        if (lift > 0) fill_rect(px + col, py - lift + 10, wcol, lift, RGB15(0, 0, 0));
        fill_rect(px + col, py - lift, wcol, 10, RGB15(8, 4, 16));
        fill_rect(px + col, py - lift, wcol, 1, gold);
    }
    for (int x = 0; x < tear_px && x < pw; x++) {
        int jy = ((x * 5) & 3) - 1;
        fill_rect(px + x, seam + jy, 1, 2, RGB15(0, 0, 0));
        VRAM[(seam - 1 + jy) * SCREEN_W + px + x] = RGB15(31, 31, 26);
    }
    if (tear_px > 0 && tear_px < pw) {
        int tx = px + tear_px;
        VRAM[seam * SCREEN_W + tx] = RGB15(31, 31, 31);
        VRAM[(seam - 2) * SCREEN_W + tx] = RGB15(31, 28, 8);
        VRAM[(seam + 2) * SCREEN_W + tx] = RGB15(4, 30, 31);
        VRAM[seam * SCREEN_W + tx - 2] = RGB15(31, 14, 28);
        VRAM[seam * SCREEN_W + tx + 2] = RGB15(31, 14, 28);
    }
}
static int pack_skip_pressed(uint16_t *prev) {
    uint16_t keys = ~REG_KEYINPUT;
    uint16_t pressed = keys & ~*prev;
    *prev = keys;
    return (pressed & (KEY_A | KEY_START)) != 0;
}

static void pack_open_one(const struct Card revealed[PACK_SIZE], const int idx[PACK_SIZE],
                          const int rarity[PACK_SIZE], const int is_new[PACK_SIZE],
                          int pack_no, int pack_total, int packs_left) {
    static const uint16_t spark_cols[4] = {
        RGB15(31, 31, 31), RGB15(31, 28, 8), RGB15(4, 30, 31), RGB15(31, 14, 28)
    };
    const int pcx = SCREEN_W / 2, pcy = 76;
    int sel = 0;
    int view = 0; /* 0 = list, 1 = full art, 2 = details */
    enum ArtSide art_side = ART_FRONT;
    enum DetailSide detail_side = DETAIL_DESC;
    uint16_t anim_prev = ~REG_KEYINPUT;
    title_star_prev_valid = 0;
    bgs_off();
    pack_draw_header(pack_no, pack_total);

    /* 1. Anticipation shake on the sealed pack. Flicker fix: the
     * pack only moves 4px sideways, so erase just the 4px strip it
     * vacates and paint the pack over its old position. Blanking
     * the whole 64x82 stage every frame flashed black. */
    {
        int prev_ox = 0;
        for (int f = 0; f < 6; f++) {
            vsync();
            if (pack_skip_pressed(&anim_prev)) goto browse;
            int ox = (f & 1) ? 2 : -2;
            if (f > 0) {
                if (ox > prev_ox) fill_rect(pcx + prev_ox - 26, pcy - 35, ox - prev_ox, 70, RGB15(0, 0, 0));
                else fill_rect(pcx + ox + 26, pcy - 35, prev_ox - ox, 70, RGB15(0, 0, 0));
            }
            draw_shop_booster_pack(pcx + ox, pcy, 0);
            prev_ox = ox;
        }
        /* Recenter for the tear: erase the strip the shake left. */
        vsync();
        if (pack_skip_pressed(&anim_prev)) goto browse;
        if (prev_ox > 0) fill_rect(pcx + 26, pcy - 35, prev_ox, 70, RGB15(0, 0, 0));
        else if (prev_ox < 0) fill_rect(pcx - 26 + prev_ox, pcy - 35, -prev_ox, 70, RGB15(0, 0, 0));
        draw_shop_booster_pack(pcx, pcy, 0);
    }
    /* 2. Top strip tears open, left to right. Flicker fix: no
     * stage blank. The body stays painted (pack_draw_tearing only
     * repaints the strip columns and their gaps); erase just the
     * band the lifted strip vacated above the pack, and restore
     * last frame's sparkle pixels instead of blanking around them. */
    {
        int prev_sx[6], prev_sy[6];
        uint16_t prev_sc[6];
        int have_prev = 0;
        for (int step = 0; step <= 14; step++) {
            vsync();
            if (pack_skip_pressed(&anim_prev)) goto browse;
            if (have_prev) {
                for (int sp = 0; sp < 6; sp++)
                    VRAM[prev_sy[sp] * SCREEN_W + prev_sx[sp]] = prev_sc[sp];
            }
            fill_rect(pcx - 26, pcy - 50, 52, 15, RGB15(0, 0, 0));
            pack_draw_tearing(pcx, pcy, (52 * step) / 14);
            for (int sp = 0; sp < 6; sp++) {
                int sx = pcx - 26 + (52 * step) / 14 + ((sp * 3 + step * 2) % 9) - 4;
                int sy = pcy - 35 + 6 - ((sp * 5 + step) % 10);
                if (sx < 12) sx = 12;
                if (sx >= SCREEN_W - 12) sx = SCREEN_W - 13;
                if (sy < 20) sy = 20;
                if (sy >= SCREEN_H - 12) sy = SCREEN_H - 13;
                prev_sx[sp] = sx; prev_sy[sp] = sy;
                prev_sc[sp] = VRAM[sy * SCREEN_W + sx];
                VRAM[sy * SCREEN_W + sx] = spark_cols[(step + sp) & 3];
            }
            have_prev = 1;
        }
    }
    /* 3. Torn strip halves fly off, light spills from the mouth.
     * Flicker fix: erase only last frame's two half rects and the
     * ray band above the mouth; the pack body paints over itself. */
    for (int f = 0; f < 8; f++) {
        vsync();
        if (pack_skip_pressed(&anim_prev)) goto browse;
        if (f == 0) {
            /* Lifted tear strip left by stage 2 */
            fill_rect(pcx - 28, pcy - 52, 56, 24, RGB15(0, 0, 0));
        } else {
            int pf = f - 1;
            int pfy = pcy - 35 - 12 - pf;
            fill_rect(pcx - 26 - pf * 2, pfy, 26, 9, RGB15(0, 0, 0));
            fill_rect(pcx + pf * 2, pfy, 26, 9, RGB15(0, 0, 0));
            fill_rect(pcx - 26, pcy - 46, 52, 19, RGB15(0, 0, 0));
        }
        draw_shop_booster_pack(pcx, pcy, 1);
        int fy = pcy - 35 - 12 - f;
        fill_rect(pcx - 26 - f * 2, fy, 26, 9, RGB15(8, 4, 16));
        draw_rect_outline(pcx - 26 - f * 2, fy, 26, 9, RGB15(31, 26, 6));
        fill_rect(pcx + f * 2, fy, 26, 9, RGB15(8, 4, 16));
        draw_rect_outline(pcx + f * 2, fy, 26, 9, RGB15(31, 26, 6));
        for (int r = 0; r < 5; r++) {
            int rx = pcx - 20 + r * 10;
            draw_line_15(rx, pcy - 27, rx + (r - 2) * 3, pcy - 40 - f, spark_cols[(r + f) & 3]);
        }
    }
    /* 4. Card backs rise out of the pack while the empty pack sinks
     * away underneath them. Stack first, pack body over its bottom,
     * so the cards read as coming out of the mouth.
     * Flicker fix: never blank the whole 128x132 stage rect. Mode 3
     * writes go straight to the scanned-out framebuffer, so that
     * erase plus five card backs and the pack ran past VBlank and
     * scanout caught the black rectangle every frame while the pack
     * slid down. Paint the new stack/pack directly over the old
     * frame and erase only what the new frame no longer covers: the
     * torn halves/rays on the first frame, then the old pack top
     * (flaps and the mouth strip above the new body, gold line
     * included) and last frame's sparkles. The old stack's exposed
     * bottom strip needs no erase: the sinking pack body is wider
     * than the stack and paints over it. */
    {
        int prev_pack_cy = pcy;
        int prev_spark_x[5] = { 0, 0, 0, 0, 0 };
        int prev_spark_y[5] = { 0, 0, 0, 0, 0 };
        int have_prev_spark = 0;
        for (int f = 0; f < 14; f++) {
            vsync();
            if (pack_skip_pressed(&anim_prev)) goto browse;
            int rise = (f < 10) ? f : 10;
            int stack_y = PACK_ROW_Y + 12 - rise - ((f > 10) ? (f - 10) / 2 : 0);
            int pack_cy = pcy + f * 3;
            if (f == 0) {
                /* Torn strip halves and light rays left by stage 3 */
                fill_rect(pcx - 42, 20, 84, 30, RGB15(0, 0, 0));
            } else {
                fill_rect(pcx - 28, prev_pack_cy - 35, 56, 11, RGB15(0, 0, 0));
                if (have_prev_spark) {
                    for (int s = 0; s < 5; s++) {
                        int sx = prev_spark_x[s], sy = prev_spark_y[s];
                        if (sx >= 12 && sx < SCREEN_W - 12 && sy >= 20 && sy < SCREEN_H - 12)
                            VRAM[sy * SCREEN_W + sx] = RGB15(0, 0, 0);
                    }
                }
            }
            for (int j = 0; j < PACK_SIZE; j++)
                draw_card_back_mini(pcx - PACK_CARD_W / 2 + j * 3 - 6,
                                    stack_y + j * 2 - 4, PACK_CARD_W, PACK_CARD_H);
            draw_shop_booster_pack(pcx, pack_cy, 1);
            fill_rect(pcx - 24, pack_cy - 27, 48, 2, RGB15(31, 28, 8));
            for (int s = 0; s < 5; s++) {
                int sx = pcx - 20 + ((s * 11 + f * 7) % 41);
                int sy = pack_cy - 30 - ((s * 5 + f * 3) % 12);
                prev_spark_x[s] = sx;
                prev_spark_y[s] = sy;
                if (sx >= 12 && sx < SCREEN_W - 12 && sy >= 20 && sy < SCREEN_H - 12)
                    VRAM[sy * SCREEN_W + sx] = spark_cols[(f + s) & 3];
            }
            prev_pack_cy = pack_cy;
            have_prev_spark = 1;
        }
    }
    /* 5. Cards fly out of the stack, one by one, into the list slots.
     * Flicker fix: this stage used to blank a 216x120 stage rect and
     * repaint placeholders, landed backs and the stack for every
     * card, then restore a 58x70 rect per fly frame. Now the scene
     * is built once (erasing only the sunk pack's remains), each
     * later card erases just the two strips the shrinking stack
     * exposes, the background snapshot covers only the fly region,
     * and each fly frame restores exactly the previous card rect
     * plus its three sparkle pixels. */
    for (int i = 0; i < PACK_SIZE; i++) {
        int rem = PACK_SIZE - i;
        int start_x = pcx - PACK_CARD_W / 2 + (rem - 1) * 3 - 6;
        int start_y = PACK_ROW_Y + (rem - 1) * 2 - 4;
        int end_x = pack_slot_x(i), end_y = PACK_ROW_Y;
        int arc_h = (i == 2) ? 18 : 10;
        int prev_x = -999, prev_y = -999, prev_w = 0, prev_h = 0;
        int prev_sx[3], prev_sy[3];
        uint16_t prev_sc[3];
        int have_prev_spark = 0;
        vsync();
        if (pack_skip_pressed(&anim_prev)) goto browse;
        if (i == 0) {
            /* Sunk pack remains below/behind the stack (stage 4 ends
             * with the pack center at pcy + 39, body bottom ~150). */
            fill_rect(pcx - 28, 80, 12, 8, RGB15(0, 0, 0));
            fill_rect(pcx + 16, 80, 12, 8, RGB15(0, 0, 0));
            fill_rect(pcx - 28, 88, 4, 20, RGB15(0, 0, 0));
            fill_rect(pcx + 24, 88, 4, 20, RGB15(0, 0, 0));
            fill_rect(pcx - 28, 108, 56, 42, RGB15(0, 0, 0));
            for (int j = 0; j < PACK_SIZE; j++) pack_draw_placeholder(j);
            for (int j = 0; j < rem; j++)
                draw_card_back_mini(pcx - PACK_CARD_W / 2 + j * 3 - 6,
                                    PACK_ROW_Y + j * 2 - 4, PACK_CARD_W, PACK_CARD_H);
        } else {
            /* The stack lost its top back: erase the right and
             * bottom strips that back used to cover. Remaining backs
             * keep their old positions, so nothing else repaints. */
            fill_rect(start_x + PACK_CARD_W, start_y, 3, PACK_CARD_H, RGB15(0, 0, 0));
            fill_rect(start_x, start_y + PACK_CARD_H, PACK_CARD_W + 3, 2, RGB15(0, 0, 0));
        }
        /* Snapshot only the region a flying card can cover. */
        for (int ry = 28; ry < 112; ry++)
            for (int rx = 8; rx < SCREEN_W - 8; rx++)
                float_bg_snapshot[ry * SCREEN_W + rx] = VRAM[ry * SCREEN_W + rx];
        for (int f = 1; f <= 11; f++) {
            int num = f * (22 - f), den = 121;
            int cx = (start_x + PACK_CARD_W / 2) +
                     (int)idiv_s32((int32_t)(end_x - start_x) * num, den);
            int cy = (start_y + PACK_CARD_H / 2) +
                     (int)idiv_s32((int32_t)(end_y - start_y) * num, den);
            int w = 34 + (4 * f) / 11, h = 46 + (4 * f) / 11;
            int x, y;
            cy -= (4 * arc_h * f * (11 - f)) / 121;
            x = cx - w / 2;
            y = cy - h / 2;
            vsync();
            if (pack_skip_pressed(&anim_prev)) goto browse;
            if (prev_x > -900) restore_rect_from_snapshot(prev_x, prev_y, prev_w, prev_h);
            if (have_prev_spark) {
                for (int sp = 0; sp < 3; sp++)
                    VRAM[prev_sy[sp] * SCREEN_W + prev_sx[sp]] = prev_sc[sp];
            }
            for (int sp = 0; sp < 3; sp++) {
                int sx = cx - (end_x - start_x) / 8 - sp * 4 + ((f + sp) & 3);
                int sy = cy + h / 2 - 4 - sp * 5;
                if (sx < 12) sx = 12;
                if (sx >= SCREEN_W - 12) sx = SCREEN_W - 13;
                if (sy < 20) sy = 20;
                if (sy >= SCREEN_H - 12) sy = SCREEN_H - 13;
                prev_sx[sp] = sx; prev_sy[sp] = sy;
                prev_sc[sp] = VRAM[sy * SCREEN_W + sx];
                VRAM[sy * SCREEN_W + sx] = spark_cols[(f + sp) & 3];
            }
            have_prev_spark = 1;
            draw_card_back_mini(x, y, w, h);
            prev_x = x; prev_y = y; prev_w = w; prev_h = h;
        }
        vsync();
        if (prev_x > -900) restore_rect_from_snapshot(prev_x, prev_y, prev_w, prev_h);
        if (have_prev_spark) {
            for (int sp = 0; sp < 3; sp++)
                VRAM[prev_sy[sp] * SCREEN_W + prev_sx[sp]] = prev_sc[sp];
        }
        draw_card_back_mini(end_x, end_y, PACK_CARD_W, PACK_CARD_H);
        draw_rect_outline(end_x - 2, end_y - 2, PACK_CARD_W + 4, PACK_CARD_H + 4,
                          (rarity[i] >= RARITY_EPIC) ? pack_rarity_color(rarity[i])
                                                     : RGB15(4, 30, 31));
    }
    /* 6. Flip weakest-first; epic-or-better gets a sparkle burst.
     * Flicker fix: the five backs are already on screen from stage
     * 5, so there is no stage blank and no back repaint. Shrinking
     * flip steps erase only the side strips the card vacates,
     * growing steps paint over them, the landed outline is erased
     * as four thin rects, and the burst moves sparkle pixels over
     * the finished card instead of blanking and redrawing it. */
    vsync();
    for (int i = 0; i < PACK_SIZE; i++) {
        int tx = pack_slot_x(i);
        int prev_w = PACK_CARD_W;
        /* Landed outline from stage 5 */
        fill_rect(tx - 2, PACK_ROW_Y - 2, PACK_CARD_W + 4, 2, RGB15(0, 0, 0));
        fill_rect(tx - 2, PACK_ROW_Y + PACK_CARD_H, PACK_CARD_W + 4, 2, RGB15(0, 0, 0));
        fill_rect(tx - 2, PACK_ROW_Y, 2, PACK_CARD_H, RGB15(0, 0, 0));
        fill_rect(tx + PACK_CARD_W, PACK_ROW_Y, 2, PACK_CARD_H, RGB15(0, 0, 0));
        for (int step = 0; step <= 6; step++) {
            int cur_w;
            vsync();
            if (pack_skip_pressed(&anim_prev)) goto browse;
            if (step <= 3) {
                cur_w = PACK_CARD_W - (PACK_CARD_W * step) / 3;
                if (cur_w < 2) cur_w = 2;
                if (cur_w < prev_w) {
                    int prev_x = tx + (PACK_CARD_W - prev_w) / 2;
                    int cur_x = tx + (PACK_CARD_W - cur_w) / 2;
                    fill_rect(prev_x, PACK_ROW_Y, cur_x - prev_x, PACK_CARD_H, RGB15(0, 0, 0));
                    fill_rect(cur_x + cur_w, PACK_ROW_Y,
                              (prev_x + prev_w) - (cur_x + cur_w), PACK_CARD_H, RGB15(0, 0, 0));
                }
                draw_card_back_mini(tx + (PACK_CARD_W - cur_w) / 2, PACK_ROW_Y, cur_w, PACK_CARD_H);
            } else {
                cur_w = 2 + ((PACK_CARD_W - 2) * (step - 3)) / 3;
                if (cur_w > PACK_CARD_W) cur_w = PACK_CARD_W;
                draw_mini_full_card_frame(tx + (PACK_CARD_W - cur_w) / 2, PACK_ROW_Y,
                                          cur_w, PACK_CARD_H, 0, 0, &revealed[i],
                                          0, RGB15(0, 0, 0),
                                          card_neon_color(revealed[i].kind, RGB15(4, 30, 31)),
                                          RGB15(4, 30, 31), RGB15(4, 30, 31));
            }
            prev_w = cur_w;
        }
        draw_mini_full_card_frame(tx, PACK_ROW_Y, PACK_CARD_W, PACK_CARD_H, 0, 0,
                                  &revealed[i], 0, RGB15(0, 0, 0),
                                  card_neon_color(revealed[i].kind, RGB15(4, 30, 31)),
                                  RGB15(4, 30, 31), RGB15(4, 30, 31));
        {
            const char *rn = pack_rarity_short(rarity[i]);
            draw_text_5x7(tx + (PACK_CARD_W - str_len_simple(rn) * 6) / 2,
                          PACK_ROW_Y + PACK_CARD_H + 3, rn, 1, pack_rarity_color(rarity[i]));
        }
        if (is_new[i]) pack_draw_new_label(i, 0, 1);
        if (rarity[i] >= RARITY_EPIC) {
            int burst = (rarity[i] == RARITY_PRISMATIC) ? 12 : 7;
            int prev_sx[8], prev_sy[8];
            uint16_t prev_sc[8];
            int have_prev = 0;
            draw_rect_outline(tx - 2, PACK_ROW_Y - 2, PACK_CARD_W + 4, PACK_CARD_H + 4,
                              pack_rarity_color(rarity[i]));
            for (int sf = 0; sf < burst; sf++) {
                vsync();
                if (pack_skip_pressed(&anim_prev)) goto browse;
                if (have_prev) {
                    for (int sp = 0; sp < 8; sp++)
                        VRAM[prev_sy[sp] * SCREEN_W + prev_sx[sp]] = prev_sc[sp];
                }
                for (int sp = 0; sp < 8; sp++) {
                    int sx = tx - 3 + ((sp * 13 + sf * 7) % (PACK_CARD_W + 6));
                    int sy = PACK_ROW_Y - 3 + ((sp * 17 + sf * 11) % (PACK_CARD_H + 6));
                    if (sx >= tx && sx < tx + PACK_CARD_W && sy >= PACK_ROW_Y && sy < PACK_ROW_Y + PACK_CARD_H)
                        sx = tx - 3;
                    prev_sx[sp] = sx; prev_sy[sp] = sy;
                    prev_sc[sp] = VRAM[sy * SCREEN_W + sx];
                    VRAM[sy * SCREEN_W + sx] = spark_cols[(sf + sp) & 3];
                }
                have_prev = 1;
                if (is_new[i]) pack_draw_new_label(i, 0, ((sf >> 2) & 1) == 0);
            }
            if (have_prev) {
                for (int sp = 0; sp < 8; sp++)
                    VRAM[prev_sy[sp] * SCREEN_W + prev_sx[sp]] = prev_sc[sp];
            }
            if (is_new[i]) pack_draw_new_label(i, 0, 1);
        } else {
            vsync();
            if (pack_skip_pressed(&anim_prev)) goto browse;
        }
    }

browse:
    /* 7. Browse the 5-card list and inspect with L / R. B opens the
     * next pack in the queue, or returns to the shop if none is left.
     * prev starts from the keys held right now, so a held B can never
     * skip through the whole queue. */
    vsync();
    pack_draw_list(revealed, idx, rarity, is_new, sel, packs_left, pack_no, pack_total, 1);
    {
        uint16_t prev = ~REG_KEYINPUT;
        int idle = 0;
        int browse_frame = 0;
        int new_flash_on = 1;
        while (1) {
            uint16_t keys, pressed;
            vsync();
            idle++;
            browse_frame++;
            if (view == 0) {
                int flash = ((browse_frame >> 4) & 1) == 0;
                if (flash != new_flash_on) {
                    new_flash_on = flash;
                    for (int i = 0; i < PACK_SIZE; i++)
                        if (is_new[i]) pack_draw_new_label(i, i == sel, new_flash_on);
                }
            }
            if (view == 0 && (idle & 3) == 0) {
                for (int i = 0; i < PACK_SIZE; i++)
                    if (card_is_foil(&revealed[i]))
                        pack_draw_list_card(i, &revealed[i], rarity[i], i == sel,
                                            is_new[i], new_flash_on);
            }
            keys = ~REG_KEYINPUT;
            pressed = keys & ~prev;
            prev = keys;
            if (view == 0) {
                if (pressed & (KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) {
                    int dir = (pressed & (KEY_RIGHT | KEY_DOWN)) ? 1 : -1;
                    int old = sel;
                    sel = (sel + dir + PACK_SIZE) % PACK_SIZE;
                    if (sel != old) {
                        pack_draw_list_card(old, &revealed[old], rarity[old], 0,
                                            is_new[old], new_flash_on);
                        pack_draw_list_card(sel, &revealed[sel], rarity[sel], 1,
                                            is_new[sel], new_flash_on);
                        pack_draw_list_footer(&revealed[sel], idx[sel], rarity[sel], packs_left);
                    }
                    idle = 0;
                } else if (pressed & KEY_L) {
                    view = 2;
                    detail_side = DETAIL_DESC;
                    draw_inspection_overlay_full(VIEW_DETAILS, art_side, detail_side,
                                                 FOCUS_HAND, 0, &revealed[sel],
                                                 RGB15(0, 0, 1), RGB15(4, 30, 31),
                                                 RGB15(4, 30, 31), RGB15(2, 14, 16));
                } else if (pressed & (KEY_R | KEY_A)) {
                    view = 1;
                    art_side = ART_FRONT;
                    draw_inspection_overlay_full(VIEW_FULL_ART, art_side, detail_side,
                                                 FOCUS_HAND, 0, &revealed[sel],
                                                 RGB15(0, 0, 1), RGB15(4, 30, 31),
                                                 RGB15(4, 30, 31), RGB15(2, 14, 16));
                } else if (pressed & KEY_B) {
                    break;
                }
            } else {
                if (pressed & KEY_B) {
                    view = 0;
                    art_side = ART_FRONT;
                    detail_side = DETAIL_DESC;
                    pack_draw_list(revealed, idx, rarity, is_new, sel, packs_left, pack_no, pack_total, new_flash_on);
                } else if (pressed & (KEY_LEFT | KEY_RIGHT)) {
                    int dir = (pressed & KEY_RIGHT) ? 1 : -1;
                    sel = (sel + dir + PACK_SIZE) % PACK_SIZE;
                    draw_inspection_overlay_inplace(view == 1 ? VIEW_FULL_ART : VIEW_DETAILS,
                                                    art_side, detail_side,
                                                    view, art_side, detail_side,
                                                    &revealed[sel]);
                } else if (pressed & KEY_R) {
                    if (view == 1) {
                        enum ArtSide old_art = art_side;
                        art_side = (art_side == ART_FRONT) ? ART_BACK : ART_FRONT;
                        draw_inspection_overlay_inplace(VIEW_FULL_ART, art_side, detail_side,
                                                        1, old_art, detail_side, &revealed[sel]);
                    } else {
                        view = 1;
                        art_side = ART_FRONT;
                        draw_inspection_overlay_inplace(VIEW_FULL_ART, art_side, detail_side,
                                                        2, art_side, detail_side, &revealed[sel]);
                    }
                } else if (pressed & KEY_L) {
                    if (view == 2) {
                        enum DetailSide old_detail = detail_side;
                        detail_side = (detail_side == DETAIL_DESC) ? DETAIL_STATS : DETAIL_DESC;
                        draw_inspection_overlay_inplace(VIEW_DETAILS, art_side, detail_side,
                                                        2, art_side, old_detail, &revealed[sel]);
                    } else {
                        view = 2;
                        detail_side = DETAIL_DESC;
                        draw_inspection_overlay_inplace(VIEW_DETAILS, art_side, detail_side,
                                                        1, art_side, detail_side, &revealed[sel]);
                    }
                } else if (pressed & KEY_A) {
                    if (view == 1) {
                        enum ArtSide old_art = art_side;
                        art_side = (art_side == ART_FRONT) ? ART_BACK : ART_FRONT;
                        draw_inspection_overlay_inplace(VIEW_FULL_ART, art_side, detail_side,
                                                        1, old_art, detail_side, &revealed[sel]);
                    } else {
                        enum DetailSide old_detail = detail_side;
                        detail_side = (detail_side == DETAIL_DESC) ? DETAIL_STATS : DETAIL_DESC;
                        draw_inspection_overlay_inplace(VIEW_DETAILS, art_side, detail_side,
                                                        2, art_side, old_detail, &revealed[sel]);
                    }
                }
            }
        }
    }
}

#define SHOP_MAX_PACKS 5
EWRAM_BSS static struct Card shop_cards[SHOP_MAX_PACKS][PACK_SIZE];
EWRAM_BSS static int shop_idx[SHOP_MAX_PACKS][PACK_SIZE];
EWRAM_BSS static int shop_rarity[SHOP_MAX_PACKS][PACK_SIZE];
EWRAM_BSS static int shop_new[SHOP_MAX_PACKS][PACK_SIZE];

static void animate_shop_pack_open(int mult) {
    static uint32_t shop_pack_seed = 0xC021C05Bu;
    if (mult < 1) mult = 1;
    if (mult > SHOP_MAX_PACKS) mult = SHOP_MAX_PACKS;
    /* Every bought card is added and saved first, so closing the game
     * during the reveal cannot lose paid-for packs. */
    for (int p = 0; p < mult; p++) {
        int first_ever = (g_records.packs_opened == 0);
        uint32_t seed = shop_pack_seed
                      ^ (g_coin_anim_frame * 2654435761u)
                      ^ ((uint32_t)REG_VCOUNT << 16)
                      ^ (uint32_t)REG_TM0CNT_L
                      ^ prismatic_mana
                      ^ ((uint32_t)(p + 1) * 97u);
        pack_generate_cards(shop_cards[p], shop_idx[p], shop_rarity[p], &seed, first_ever);
        shop_pack_seed = seed ^ (seed >> 16) ^ 0x9E3779B9u;
        rec_add(&g_records.packs_opened, 1);
        for (int i = 0; i < PACK_SIZE; i++) {
            /* First pull ever (starter cards never count as new);
             * checked before adding, so a repeat is not new again. */
            shop_new[p][i] = !card_is_discovered(shop_idx[p][i]);
            rec_pack_card(shop_rarity[p][i], shop_new[p][i]);
            card_inv_add(shop_idx[p][i], 1);
        }
    }
    save_write();
    for (int p = 0; p < mult; p++)
        pack_open_one(shop_cards[p], shop_idx[p], shop_rarity[p], shop_new[p],
                      p + 1, mult, mult - p - 1);
}

static void draw_options_menu_overlay(int opt_sel) {
    uint16_t box_bg = RGB15(1,2,4), rim_outer = RGB15(4,30,31), rim_inner = RGB15(4,30,31);
    int full = (opt_reset_step != opt_prev_step) || (opt_prev_sel < 0);
    opt_prev_step = opt_reset_step;
    if (opt_reset_step == 1 || opt_reset_step == 2) {
        int bw = 168, bh = 74, bx = (SCREEN_W - bw) / 2, by = (SCREEN_H - bh) / 2;
        fill_rect(bx, by, bw, bh, box_bg);
        draw_rect_outline(bx, by, bw, bh, RGB15(31, 10, 12));
        draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(14, 4, 5));
        const char *hdr = (opt_reset_step == 1) ? "RESET SAVE?" : "REALLY RESET?";
        const char *sub = (opt_reset_step == 1) ? "STEP 1 OF 2" : "FINAL CONFIRM 2/2";
        int hlen = str_len_simple(hdr), slen = str_len_simple(sub);
        draw_text_5x7(bx + (bw - hlen * 6) / 2, by + 10, hdr, 1, RGB15(31, 18, 18));
        draw_text_5x7(bx + (bw - slen * 6) / 2, by + 24, sub, 1, RGB15(24, 24, 28));
        int no_x = bx + 28, yes_x = bx + bw - 68, btn_y = by + 44;
        fill_rect(no_x, btn_y, 40, 14, !opt_reset_yes ? RGB15(4, 18, 22) : box_bg);
        draw_rect_outline(no_x, btn_y, 40, 14, !opt_reset_yes ? RGB15(31, 31, 24) : RGB15(10, 14, 18));
        draw_text_5x7(no_x + 14, btn_y + 3, "NO", 1, !opt_reset_yes ? RGB15(31, 31, 24) : RGB15(18, 20, 24));
        fill_rect(yes_x, btn_y, 40, 14, opt_reset_yes ? RGB15(24, 6, 8) : box_bg);
        draw_rect_outline(yes_x, btn_y, 40, 14, opt_reset_yes ? RGB15(31, 31, 24) : RGB15(14, 8, 8));
        draw_text_5x7(yes_x + 11, btn_y + 3, "YES", 1, opt_reset_yes ? RGB15(31, 31, 24) : RGB15(22, 16, 16));
        return;
    }
    if (opt_reset_step == 3) {
        int bw = 168, bh = 58, bx = (SCREEN_W - bw) / 2, by = (SCREEN_H - bh) / 2;
        fill_rect(bx, by, bw, bh, box_bg);
        draw_rect_outline(bx, by, bw, bh, rim_outer);
        draw_text_5x7(bx + (bw - 10 * 6) / 2, by + 16, "SAVE RESET", 1, RGB15(31, 28, 12));
        draw_text_5x7(bx + (bw - 10 * 6) / 2, by + 34, "A OR B OK", 1, RGB15(20, 24, 28));
        return;
    }
    static const char *opts[5] = { "CONTROLS", "CREDITS", "+1 MANA", "RESET SAVE", "BACK" };
    int bw = 136, bh = 102, bx = (SCREEN_W - bw) / 2, by = (SCREEN_H - bh) / 2;
    if (full) {
        fill_rect(bx, by, bw, bh, box_bg);
        draw_rect_outline(bx, by, bw, bh, rim_outer);
        draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, RGB15(2,14,16));
        draw_text_5x7(bx + (bw - 7 * 6) / 2, by + 8, "OPTIONS", 1, rim_inner);
    }
    for (int i = 0; i < 5; i++) {
        if (!full && i != opt_sel && i != opt_prev_sel) continue;
        int oy = by + 24 + i * 14;
        int is_sel = (i == opt_sel);
        uint16_t bg = is_sel ? (i == 3 ? RGB15(20,6,8) : (i == 2 ? RGB15(4,16,12) : RGB15(4,12,20))) : box_bg;
        uint16_t fg = is_sel ? RGB15(31,31,24) : (i == 3 ? RGB15(31,14,14) : (i == 2 ? RGB15(8,31,18) : RGB15(20,24,28)));
        fill_rect(bx + 10, oy - 2, bw - 20, 11, bg);
        if (is_sel) draw_rect_outline(bx + 10, oy - 2, bw - 20, 11, i == 3 ? RGB15(31,10,12) : rim_outer);
        const char *lbl = opts[i]; int len = 0; while (lbl[len] != '\0') len++;
        draw_text_5x7(bx + (bw - len * 6) / 2, oy, lbl, 1, fg);
    }
    opt_prev_sel = opt_sel;
}

/* Repaint menu + Options so no edge of a larger dialog is left behind
 * and the wallet shows its current value. */
static void redraw_options_screen(int opt_sel, int menu_sel, const int *menu_fill, const int *menu_draining) {
    int step = opt_reset_step;
    draw_main_menu_shell();
    for (int i = 0; i < MENU_BTN_COUNT; i++)
        draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]);
    opt_reset_step = 0;
    opt_prev_sel = -1;
    draw_options_menu_overlay(opt_sel);
    if (step) {
        opt_reset_step = step;
        draw_options_menu_overlay(opt_sel);
    }
    bgs_draw_current();
}

static int casino_menu_shell_drawn = 0;
static int casino_menu_prev_sel = -1;
static int casino_game_force_redraw = 1; /* set when entering any casino minigame */

/* Blackjack, Slots and Hold'em use the same inset casino frame. The wallet
 * is right-aligned by its real width and its previous footprint is cleared,
 * so larger balances never clip at the screen edge or leave white remnants. */
static int casino_wallet_prev_width = 0;
static void draw_casino_wallet_right(void) {
    int width = prismatic_mana_wallet_width();
    int clear_width = (casino_wallet_prev_width > width) ? casino_wallet_prev_width : width;
    int left = SCREEN_W - 12 - clear_width;
    if (left < 104) left = 104;
    fill_rect(left, 5, SCREEN_W - 12 - left, 25, RGB15(0, 0, 0));
    int x = SCREEN_W - 12 - width;
    if (x < 104) x = 104;
    draw_prismatic_mana_wallet(x, 6);
    casino_wallet_prev_width = width;
}
static void draw_casino_chrome(const char *title) {
    uint16_t cyan = RGB15(4, 30, 31);
    clear_vram_fast(RGB15(0, 0, 0));
    draw_rect_outline(8, 4, SCREEN_W - 16, SCREEN_H - 12, cyan);
    draw_text_5x7(14, 8, title, 1, RGB15(31, 26, 6));
    casino_wallet_prev_width = 0;
    draw_casino_wallet_right();
}

/* Slots wallet: identical to blackjack / Hold'em cyan prismatic wallet. */
static __attribute__((unused)) void draw_slots_wallet_right(void) {
    draw_casino_wallet_right();
}
#define CASINO_OPT_COUNT 5
#define CASINO_VISIBLE 4
static int cas_scroll = 0;
static void draw_casino_row_at(int opt_idx, int row_y, int cas_sel) {
    static const char *opts[CASINO_OPT_COUNT] = { "50/50", "BLACKJACK", "SLOTS", "HOLD EM", "WAR" };
    int bw = 140, bh = 16, bx = (SCREEN_W - bw) / 2;
    int by = row_y;
    int is_sel = (opt_idx == cas_sel);
    uint16_t neon = is_sel ? RGB15(4,30,31) : RGB15(2,15,16);
    uint16_t rim = is_sel ? RGB15(31,31,20) : dim_rgb15(neon, 1);
    fill_rect(bx, by, bw, bh, RGB15(0,0,0));
    draw_rect_outline(bx, by, bw, bh, rim);
    if (is_sel) draw_rect_outline(bx + 1, by + 1, bw - 2, bh - 2, neon);
    const char *lbl = opts[opt_idx]; int len = 0; while (lbl[len] != '\0') len++;
    draw_text_5x7(bx + (bw - len * 6) / 2, by + 4, lbl, 1, is_sel ? RGB15(31,31,24) : RGB15(20,24,28));
}
static void draw_casino_menu(int cas_sel) {
    /* Keep selection visible by scrolling window of CASINO_VISIBLE rows */
    if (cas_sel < cas_scroll) cas_scroll = cas_sel;
    if (cas_sel >= cas_scroll + CASINO_VISIBLE) cas_scroll = cas_sel - CASINO_VISIBLE + 1;
    if (cas_scroll < 0) cas_scroll = 0;
    if (cas_scroll > CASINO_OPT_COUNT - CASINO_VISIBLE) cas_scroll = CASINO_OPT_COUNT - CASINO_VISIBLE;
    if (!casino_menu_shell_drawn) {
        uint16_t bg_col = RGB15(0,0,0), frame_col = RGB15(4,30,31), gold = RGB15(4,30,31);
        title_star_prev_valid = 0;
        bgs_off();
        clear_vram_fast(bg_col);
        draw_rect_outline(20, 12, SCREEN_W - 40, SCREEN_H - 24, frame_col);
        draw_text_5x7((SCREEN_W - 6 * 6 * 2) / 2, 20, "CASINO", 2, gold);
        draw_prismatic_mana_wallet(20, 12);
        for (int v = 0; v < CASINO_VISIBLE; v++) {
            int oi = cas_scroll + v;
            if (oi < CASINO_OPT_COUNT) draw_casino_row_at(oi, 48 + v * 20, cas_sel);
        }
        /* subtle scroll hint */
        if (cas_scroll > 0) draw_text_5x7(SCREEN_W/2 - 3, 40, "^", 1, RGB15(4,30,31));
        if (cas_scroll + CASINO_VISIBLE < CASINO_OPT_COUNT) draw_text_5x7(SCREEN_W/2 - 3, 130, "v", 1, RGB15(4,30,31));
        casino_menu_shell_drawn = 1;
        casino_menu_prev_sel = cas_sel;
        return;
    }
    if (casino_menu_prev_sel != cas_sel) {
        /* full visible list redraw for scroll safety */
        fill_rect(40, 40, SCREEN_W - 80, 100, RGB15(0,0,0));
        for (int v = 0; v < CASINO_VISIBLE; v++) {
            int oi = cas_scroll + v;
            if (oi < CASINO_OPT_COUNT) draw_casino_row_at(oi, 48 + v * 20, cas_sel);
        }
        if (cas_scroll > 0) draw_text_5x7(SCREEN_W/2 - 3, 40, "^", 1, RGB15(4,30,31));
        if (cas_scroll + CASINO_VISIBLE < CASINO_OPT_COUNT) draw_text_5x7(SCREEN_W/2 - 3, 130, "v", 1, RGB15(4,30,31));
        casino_menu_prev_sel = cas_sel;
    }
}

static void draw_coin_sprite(int cx, int cy, int side, int spin_frame) {
    /* Round coin using exact circle/ellipse distance check (no square outline) */
    int thin = (spin_frame & 3) == 1 || (spin_frame & 3) == 3;
    uint16_t gold = RGB15(31, 26, 6), gold_hi = RGB15(31, 31, 18), gold_lo = RGB15(18, 12, 2);
    uint16_t face = (side == 0) ? RGB15(31, 28, 10) : RGB15(24, 19, 6);
    int ry = 13;
    int rx = thin ? 3 : 13;
    int rx2 = rx * rx, ry2 = ry * ry;
    int rim_thresh = (ry - 2) * (ry - 2) * rx2;
    for (int dy = -ry; dy <= ry; dy++) {
        int py = cy + dy;
        if (py < 0 || py >= SCREEN_H) continue;
        for (int dx = -rx; dx <= rx; dx++) {
            int px = cx + dx;
            if (px < 0 || px >= SCREEN_W) continue;
            int d2 = dx * dx * ry2 + dy * dy * rx2;
            int limit = rx2 * ry2;
            if (d2 <= limit) {
                uint16_t col;
                if (d2 >= rim_thresh) {
                    col = (dy < 0) ? gold_hi : ((dy > 4) ? gold_lo : gold);
                } else {
                    col = (dx + dy < -6) ? gold_hi : ((dx + dy > 6) ? gold_lo : face);
                }
                VRAM[py * SCREEN_W + px] = col;
            }
        }
    }
    if (!thin) {
        draw_text_5x7(cx - 2, cy - 3, (side == 0) ? "H" : "T", 1, RGB15(10, 5, 0));
    }
}

static void draw_coin_flip_screen(int bet_idx, int side_sel, int phase, int result, int won, int flip_frame) {
    /* phase 0=choose side+bet, 1=flipping, 2=result
     * Universal pure-black casino board; stars disabled to stop bleed-through.
     * Selection changes only touch the affected text rows (no full wipe). */
    static const int bets[4] = {1, 3, 5, 10};
    static int last_phase = -1;
    static int last_side = -1;
    static int last_bet = -1;
    uint16_t bg_col = RGB15(0,0,0), gold = RGB15(4,30,31);
    if (casino_game_force_redraw) {
        last_phase = -1;
        last_side = -1;
        last_bet = -1;
        casino_game_force_redraw = 0;
    }
    int need_full = (phase != last_phase);
    if (need_full) {
        title_star_prev_valid = 0;
        bgs_off();
        /* Soft interior wipe only — keep outer chrome so A/phase transitions don't black-flick */
        if (last_phase < 0) {
            clear_vram_fast(bg_col);
            draw_rect_outline(16, 8, SCREEN_W - 32, SCREEN_H - 16, gold);
            draw_text_5x7((SCREEN_W - 5 * 6 * 2) / 2, 14, "50/50", 2, gold);
            draw_prismatic_mana_wallet(20, 12);
        } else {
            fill_rect(18, 30, SCREEN_W - 36, SCREEN_H - 42, bg_col);
            draw_rect_outline(16, 8, SCREEN_W - 32, SCREEN_H - 16, gold);
            draw_text_5x7((SCREEN_W - 5 * 6 * 2) / 2, 14, "50/50", 2, gold);
            draw_prismatic_mana_wallet(20, 12);
        }
        last_side = -1;
        last_bet = -1;
    }
    if (phase == 0) {
        if (need_full) {
            draw_text_5x7(30, 40, "PICK SIDE", 1, RGB15(24,26,30));
            draw_text_5x7(30, 92, "WAGER", 1, RGB15(24,26,30));
            draw_text_5x7(40, 132, "A FLIP  B BACK", 1, RGB15(18,22,31));
        }
        if (need_full || side_sel != last_side) {
            fill_rect(40, 56, 72, 8, bg_col);
            fill_rect(40, 70, 72, 8, bg_col);
            draw_text_5x7(40, 56, side_sel == 0 ? "> HEADS" : "  HEADS", 1, side_sel == 0 ? RGB15(31,31,20) : RGB15(18,20,22));
            draw_text_5x7(40, 70, side_sel == 1 ? "> TAILS" : "  TAILS", 1, side_sel == 1 ? RGB15(31,31,20) : RGB15(18,20,22));
            last_side = side_sel;
        }
        if (need_full || bet_idx != last_bet) {
            fill_rect(40, 108, 168, 8, bg_col);
            for (int i = 0; i < 4; i++) {
                char buf[8]; buf[0] = (i == bet_idx) ? '>' : ' '; buf[1] = ' ';
                int v = bets[i], p = 2;
                if (v >= 10) { buf[p++] = '1'; buf[p++] = '0'; } else { buf[p++] = (char)('0' + v); }
                buf[p] = '\0';
                draw_text_5x7(40 + i * 42, 108, buf, 1, i == bet_idx ? RGB15(31,31,20) : RGB15(18,20,22));
            }
            last_bet = bet_idx;
        }
    } else if (phase == 1) {
        /* Erase only the coin + status band so the frame / title stay solid */
        fill_rect(SCREEN_W / 2 - 15, 58, 30, 36, bg_col);
        fill_rect(40, 116, SCREEN_W - 80, 14, bg_col);
        int spin_side = (flip_frame / 3) & 1;
        int bob = ((flip_frame % 10) < 5) ? (flip_frame % 5) : (5 - (flip_frame % 5));
        draw_coin_sprite(SCREEN_W / 2, 78 - bob, spin_side, flip_frame);
        draw_text_5x7((SCREEN_W - 11 * 6) / 2, 120, "FLIPPING...", 1, RGB15(4,30,31));
    } else {
        if (need_full) {
            fill_rect(24, 40, SCREEN_W - 48, 110, bg_col);
            draw_coin_sprite(SCREEN_W / 2, 58, result, 0);
            draw_text_5x7((SCREEN_W - 6 * 6) / 2, 88, result == 0 ? "HEADS!" : "TAILS!", 2, gold);
            if (won) {
                draw_text_5x7((SCREEN_W - 8 * 6) / 2, 110, "YOU WIN!", 1, RGB15(8,31,18));
                char buf[16]; int mult = bets[bet_idx] * 3; int p = 0;
                buf[p++] = '+'; if (mult >= 10) { buf[p++] = (char)('0' + mult / 10); buf[p++] = (char)('0' + mult % 10); }
                else buf[p++] = (char)('0' + mult);
                buf[p++] = ' '; buf[p++] = 'M'; buf[p++] = 'A'; buf[p++] = 'N'; buf[p++] = 'A'; buf[p] = '\0';
                draw_text_5x7((SCREEN_W - 9 * 6) / 2, 122, buf, 1, RGB15(31,31,20));
            } else {
                draw_text_5x7((SCREEN_W - 9 * 6) / 2, 110, "YOU LOSE", 1, RGB15(31,10,12));
            }
            draw_text_5x7((SCREEN_W - 10 * 6) / 2, 140, "A CONTINUE", 1, RGB15(18,22,31));
        }
    }
    last_phase = phase;
}



/* === CASINO BLACKJACK (21) WITH GOLD & SPIRAL CARD ART === */
static uint8_t bj_deck[52];
static int bj_deck_pos = 0;
static uint8_t bj_plr[10];
static uint8_t bj_dlr[10];
static int bj_plr_n = 0, bj_dlr_n = 0;
static int bj_bet_idx = 0;
static int bj_phase = 0; /* 0=bet, 1=player turn, 2=result */
static int bj_outcome = 0; /* 0=lose, 1=win, 2=push, 3=blackjack */

static void bj_shuffle(uint32_t *seed) {
    for (int i = 0; i < 52; i++) bj_deck[i] = (uint8_t)i;
    for (int i = 51; i > 0; i--) {
        int j = (int)umod_u32(lcg_next(seed), (uint32_t)(i + 1));
        uint8_t t = bj_deck[i]; bj_deck[i] = bj_deck[j]; bj_deck[j] = t;
    }
    bj_deck_pos = 0;
}
static uint8_t bj_draw(uint32_t *seed) {
    if (bj_deck_pos >= 52) bj_shuffle(seed);
    return bj_deck[bj_deck_pos++];
}
static int bj_hand_value(const uint8_t *h, int n) {
    int total = 0, aces = 0;
    for (int i = 0; i < n; i++) {
        int r = h[i] % 13;
        if (r == 0) { total += 11; aces++; }
        else if (r >= 9) total += 10;
        else total += r + 1;
    }
    while (total > 21 && aces > 0) { total -= 10; aces--; }
    return total;
}
static const char *bj_rank_str(uint8_t c) {
    static const char *ranks[13] = { "A","2","3","4","5","6","7","8","9","10","J","Q","K" };
    return ranks[c % 13];
}
static void draw_suit_symbol(int cx, int cy, int suit, int scale, uint16_t col) {
    static const char *const spr[4][7] = {
        { "...#...", "..###..", ".#####.", "#######", "###.###", "...#...", "..###.." }, /* Spade */
        { ".##.##.", "#######", "#######", "#######", ".#####.", "..###..", "...#..." }, /* Heart */
        { "...#...", "..###..", ".#####.", "#######", ".#####.", "..###..", "...#..." }, /* Diamond */
        { "..###..", "..###..", "##.#.##", "#######", "##.#.##", "...#...", "..###.." }  /* Club */
    };
    int ox = cx - (7 * scale) / 2, oy = cy - (7 * scale) / 2;
    for (int r = 0; r < 7; r++) for (int c = 0; c < 7; c++) {
        if (spr[suit][r][c] == '#') {
            fill_rect(ox + c * scale, oy + r * scale, scale, scale, col);
        }
    }
}
static void draw_bj_card(int x, int y, uint8_t card, int face_down) {
    /* ~15% smaller than original 36x50 */
    const int w = 31, h = 42;
    if (face_down) {
        draw_prismatic_card_back(x, y, w, h);
        return;
    }
    int suit = card / 13; /* 0=Spade, 1=Heart, 2=Diamond, 3=Club */
    uint16_t suit_col = (suit == 1 || suit == 2) ? RGB15(28, 3, 4) : RGB15(2, 2, 4);
    const char *rk = bj_rank_str(card);
    fill_rect(x, y, w, h, RGB15(26, 22, 16));
    draw_rect_outline(x, y, w, h, RGB15(6, 4, 2));
    draw_rect_outline(x + 1, y + 1, w - 2, h - 2, RGB15(20, 16, 11));
    draw_text_5x7(x + 2, y + 2, rk, 1, suit_col);
    draw_suit_symbol(x + w - 6, y + 5, suit, 1, suit_col);
    draw_suit_symbol(x + w / 2, y + h / 2, suit, 1, suit_col);
    draw_suit_symbol(x + 6, y + h - 6, suit, 1, suit_col);
    draw_text_5x7(x + w - (str_len_simple(rk) * 6) - 1, y + h - 9, rk, 1, suit_col);
}
static void draw_blackjack_screen(void) {
    static const int bets[4] = { 1, 3, 5, 10 };
    static int last_bj_phase = -1;
    static int last_bj_bet = -1;
    static int last_bj_plr_n = -1;
    static int last_bj_dlr_n = -1;
    static int last_bj_outcome = -1;
    uint16_t bg_col = RGB15(0, 0, 0);
    if (casino_game_force_redraw) {
        last_bj_phase = -1;
        last_bj_bet = -1;
        last_bj_plr_n = -1;
        last_bj_dlr_n = -1;
        last_bj_outcome = -1;
        casino_game_force_redraw = 0;
    }
    int phase_changed = (last_bj_phase < 0) || (bj_phase != last_bj_phase);
    if (last_bj_phase < 0) {
        title_star_prev_valid = 0;
        bgs_off();
        draw_casino_chrome("BLACKJACK");
        last_bj_bet = -1;
    } else if (phase_changed) {
        /* Soft interior wipe BELOW header/wallet — avoid full-screen black flash */
        fill_rect(12, 30, SCREEN_W - 24, 112, bg_col);
        draw_rect_outline(8, 4, SCREEN_W - 16, SCREEN_H - 12, RGB15(4, 30, 31));
        draw_text_5x7(14, 8, "BLACKJACK", 1, RGB15(31, 26, 6));
        draw_casino_wallet_right();
        last_bj_bet = -1;
        last_bj_plr_n = -1;
        last_bj_dlr_n = -1;
        last_bj_outcome = -1;
    }
    last_bj_phase = bj_phase;
    /* Keep the common casino wallet current without clipping. */
    draw_casino_wallet_right();
    if (bj_phase == 0) {
        if (last_bj_bet < 0) {
            fill_rect(12, 30, SCREEN_W - 24, 112, bg_col);
            draw_text_5x7((SCREEN_W - 9 * 6) / 2, 46, "PICK WAGER", 1, RGB15(24, 26, 30));
            draw_bj_card(78, 92, 0, 1);
            draw_bj_card(122, 92, 12, 0);
            fill_rect(12, 136, SCREEN_W - 24, 15, bg_col);
            draw_text_5x7((SCREEN_W - 15 * 6) / 2, 142, "A DEAL   B BACK", 1, RGB15(18, 22, 31));
        }
        if (bj_bet_idx != last_bj_bet) {
            fill_rect(28, 68, SCREEN_W - 56, 10, bg_col);
            for (int i = 0; i < 4; i++) {
                char buf[8]; buf[0] = (i == bj_bet_idx) ? '>' : ' '; buf[1] = ' ';
                int v = bets[i], p = 2;
                if (v >= 10) { buf[p++] = '1'; buf[p++] = '0'; } else buf[p++] = (char)('0' + v);
                buf[p] = '\0';
                draw_text_5x7(36 + i * 44, 68, buf, 1, i == bj_bet_idx ? RGB15(31, 31, 20) : RGB15(18, 20, 22));
            }
            last_bj_bet = bj_bet_idx;
        }
    } else {
        int hide_hole = (bj_phase == 1);
        int cards_changed = phase_changed || (bj_plr_n != last_bj_plr_n) || (bj_dlr_n != last_bj_dlr_n) || (bj_outcome != last_bj_outcome);
        if (cards_changed) {
            /* Redraw dealer band only when cards/phase actually change — reduces flicker */
            fill_rect(12, 30, SCREEN_W - 24, 50, RGB15(0, 0, 0));
            draw_text_5x7(16, 32, "DLR", 1, RGB15(26, 20, 20));
            if (!hide_hole) draw_two_digits(16, 42, bj_hand_value(bj_dlr, bj_dlr_n), 1, RGB15(31, 26, 6));
            {
                int d_gap = (bj_dlr_n > 1) ? (SCREEN_W - 56 - 31) / (bj_dlr_n - 1) : 36;
                if (d_gap > 36) d_gap = 36;
                for (int i = 0; i < bj_dlr_n; i++) {
                    draw_bj_card(56 + i * d_gap, 30, bj_dlr[i], (hide_hole && i == 1));
                }
            }
            fill_rect(12, 84, SCREEN_W - 24, 52, RGB15(0, 0, 0));
            draw_text_5x7(16, 86, "YOU", 1, RGB15(18, 31, 22));
            {
                int pv = bj_hand_value(bj_plr, bj_plr_n);
                draw_two_digits(15, 95, pv, 1, RGB15(4, 4, 2));
                draw_two_digits(16, 96, pv, 1, RGB15(31, 30, 18));
            }
            {
                int p_gap = (bj_plr_n > 1) ? (SCREEN_W - 56 - 31) / (bj_plr_n - 1) : 36;
                if (p_gap > 36) p_gap = 36;
                for (int i = 0; i < bj_plr_n; i++) {
                    draw_bj_card(56 + i * p_gap, 86, bj_plr[i], 0);
                }
            }
            last_bj_plr_n = bj_plr_n;
            last_bj_dlr_n = bj_dlr_n;
            last_bj_outcome = bj_outcome;
        }
        /* Prompt / result text only when phase or outcome changes — kills blink on A */
        if (cards_changed) {
            if (bj_phase == 1) {
                fill_rect(12, 136, SCREEN_W - 24, 15, RGB15(0, 0, 0));
                draw_text_5x7((SCREEN_W - 15 * 6) / 2, 142, "A HIT   B STAND", 1, RGB15(18, 22, 31));
            } else {
                const char *msg = "YOU LOSE";
                uint16_t mcol = RGB15(31, 10, 12);
                if (bj_outcome == 1) { msg = "YOU WIN!"; mcol = RGB15(8, 31, 18); }
                else if (bj_outcome == 2) { msg = "PUSH"; mcol = RGB15(31, 28, 12); }
                else if (bj_outcome == 3) { msg = "BLACKJACK!"; mcol = RGB15(31, 31, 18); }
                fill_rect(12, 134, SCREEN_W - 24, 17, RGB15(0, 0, 0));
                int mlen = 0; while (msg[mlen]) mlen++;
                draw_text_5x7((SCREEN_W - mlen * 6) / 2, 137, msg, 1, mcol);
                draw_text_5x7((SCREEN_W - 15 * 6) / 2, 144, "A AGAIN  B EXIT", 1, RGB15(18, 22, 31));
            }
        }
    }
}


/* === CASINO TEXAS HOLD'EM POKER === */
static uint8_t he_deck[52];
static int he_deck_pos = 0;
static uint8_t he_plr[2], he_cpu[2], he_board[5];
static int he_board_n = 0;
static int he_phase = 0; /* 0=ante, 1=preflop, 2=flop, 3=turn, 4=river, 5=showdown */
static int he_bet_idx = 0;
static int he_pot = 0;
static int he_outcome = 0; /* 0=lose, 1=win, 2=tie */
static int he_plr_rank = 0, he_cpu_rank = 0;

static void he_shuffle(uint32_t *seed) {
    for (int i = 0; i < 52; i++) he_deck[i] = (uint8_t)i;
    for (int i = 51; i > 0; i--) {
        int j = (int)umod_u32(lcg_next(seed), (uint32_t)(i + 1));
        uint8_t t = he_deck[i]; he_deck[i] = he_deck[j]; he_deck[j] = t;
    }
    he_deck_pos = 0;
}
static uint8_t he_draw(uint32_t *seed) {
    if (he_deck_pos >= 52) he_shuffle(seed);
    return he_deck[he_deck_pos++];
}
static int he_card_val(uint8_t c) {
    int r = c % 13;
    return (r == 0) ? 14 : (r + 1); /* A=14, 2..K=2..13 */
}
static int he_eval_hand(const uint8_t hole[2], const uint8_t board[5], int bn) {
    int cnt[15] = {0}, scnt[4] = {0};
    int present[15] = {0};
    for (int i = 0; i < 2; i++) {
        int v = he_card_val(hole[i]);
        cnt[v]++; present[v] = 1; scnt[hole[i] / 13]++;
    }
    for (int i = 0; i < bn; i++) {
        int v = he_card_val(board[i]);
        cnt[v]++; present[v] = 1; scnt[board[i] / 13]++;
    }
    int flush = 0;
    for (int s = 0; s < 4; s++) if (scnt[s] >= 5) flush = 1;
    int straight = 0, run = 0;
    for (int v = 2; v <= 14; v++) {
        if (present[v]) { run++;
        if (run >= 5) straight = v; }
        else run = 0;
    }
    if (!straight && present[14] && present[2] && present[3] && present[4] && present[5]) straight = 5;
    int quads = 0, trips = 0, pairs = 0, hi1 = 0, hi2 = 0;
    for (int v = 14; v >= 2; v--) {
        if (cnt[v] == 4) quads = v;
        else if (cnt[v] == 3) { if (!trips) trips = v; else pairs = v; }
        else if (cnt[v] == 2) { pairs++; if (!hi1) hi1 = v; else if (!hi2) hi2 = v; }
    }
    if (flush && straight) return 800 + straight;
    if (quads) return 700 + quads;
    if (trips && pairs >= 1) return 600 + trips;
    if (flush) return 500;
    if (straight) return 400 + straight;
    if (trips) return 300 + trips;
    if (pairs >= 2) return 200 + hi1;
    if (pairs == 1) return 100 + hi1;
    for (int v = 14; v >= 2; v--) if (present[v]) return v;
    return 0;
}
static const char *he_rank_name(int score) {
    if (score >= 800) return "STR FLUSH";
    if (score >= 700) return "4 OF KIND";
    if (score >= 600) return "FULL HOUSE";
    if (score >= 500) return "FLUSH";
    if (score >= 400) return "STRAIGHT";
    if (score >= 300) return "3 OF KIND";
    if (score >= 200) return "TWO PAIR";
    if (score >= 100) return "PAIR";
    return "HIGH CARD";
}
static void draw_holdem_mini_card(int x, int y, uint8_t card, int face_down) {
    /* ~15% smaller than previous 28x40 */
    const int w = 24, h = 34;
    if (face_down) {
        draw_prismatic_card_back(x, y, w, h);
        return;
    }
    int suit = card / 13;
    uint16_t suit_col = (suit == 1 || suit == 2) ? RGB15(28, 3, 4) : RGB15(2, 2, 4);
    const char *rk = bj_rank_str(card);
    fill_rect(x, y, w, h, RGB15(26, 22, 16));
    draw_rect_outline(x, y, w, h, RGB15(6, 4, 2));
    draw_rect_outline(x + 1, y + 1, w - 2, h - 2, RGB15(20, 16, 11));
    draw_text_5x7(x + 1, y + 2, rk, 1, suit_col);
    draw_suit_symbol(x + w / 2, y + h / 2 + 1, suit, 1, suit_col);
    draw_suit_symbol(x + 4, y + h - 7, suit, 1, suit_col);
}
static void draw_holdem_screen(void) {
    static const int bets[4] = { 1, 3, 5, 10 };
    static int last_he_phase = -1;
    static int last_he_bet = -1;
    static int last_he_board_n = -1;
    static int last_he_outcome = -1;
    static int last_he_pot = -1;
    uint16_t bg_col = RGB15(0, 0, 0), gold = RGB15(31, 26, 6);
    if (casino_game_force_redraw) {
        last_he_phase = -1;
        last_he_bet = -1;
        last_he_board_n = -1;
        last_he_outcome = -1;
        last_he_pot = -1;
        casino_game_force_redraw = 0;
    }
    int phase_changed = (last_he_phase < 0) || (he_phase != last_he_phase);
    if (last_he_phase < 0) {
        title_star_prev_valid = 0;
        bgs_off();
        clear_vram_fast(RGB15(0, 0, 0));
        draw_casino_chrome("HOLD EM");
        last_he_bet = -1;
    } else if (phase_changed) {
        /* Soft interior BELOW header/wallet so wallet bottom is never cropped */
        fill_rect(10, 30, SCREEN_W - 20, 112, bg_col);
        draw_rect_outline(8, 4, SCREEN_W - 16, SCREEN_H - 12, RGB15(4, 30, 31));
        draw_text_5x7(14, 8, "HOLD EM", 1, RGB15(31, 26, 6));
        draw_casino_wallet_right();
        last_he_bet = -1;
        last_he_board_n = -1;
        last_he_outcome = -1;
        last_he_pot = -1;
    }
    last_he_phase = he_phase;
    /* Always redraw the aligned wallet so pot labels cannot crop it. */
    draw_casino_wallet_right();
    if (he_phase == 0) {
        if (last_he_bet < 0) {
            fill_rect(10, 30, SCREEN_W - 20, 112, bg_col);
            draw_text_5x7((SCREEN_W - 9 * 6) / 2, 46, "PICK ANTE", 1, RGB15(24, 26, 30));
            draw_holdem_mini_card(88, 86, 0, 1);
            draw_holdem_mini_card(124, 86, 12, 0);
            fill_rect(10, 136, SCREEN_W - 20, 15, bg_col);
            draw_text_5x7((SCREEN_W - 15 * 6) / 2, 142, "A DEAL   B BACK", 1, RGB15(18, 22, 31));
        }
        if (he_bet_idx != last_he_bet) {
            fill_rect(28, 68, SCREEN_W - 56, 10, bg_col);
            for (int i = 0; i < 4; i++) {
                char buf[8]; buf[0] = (i == he_bet_idx) ? '>' : ' '; buf[1] = ' ';
                int v = bets[i], p = 2;
                if (v >= 10) { buf[p++] = '1'; buf[p++] = '0'; } else buf[p++] = (char)('0' + v);
                buf[p] = '\0';
                draw_text_5x7(36 + i * 44, 68, buf, 1, i == he_bet_idx ? RGB15(31, 31, 20) : RGB15(18, 20, 22));
            }
            last_he_bet = he_bet_idx;
        }
    } else {
        int need_table = phase_changed || (he_board_n != last_he_board_n) || (he_outcome != last_he_outcome) || (he_pot != last_he_pot);
        if (need_table) {
            /* Pot display — erase first so multi-digit changes never stack */
            fill_rect(86, 6, 50, 14, RGB15(0, 0, 0));
            draw_text_5x7(86, 8, "POT", 1, RGB15(18, 28, 31));
            draw_two_digits(110, 8, he_pot, 1, gold);
            /* CPU hole cards — clear full card height so tops never stick out */
            fill_rect(10, 26, SCREEN_W - 20, 40, bg_col);
            draw_text_5x7(14, 28, "CPU", 1, RGB15(28, 16, 16));
            draw_holdem_mini_card(40, 28, he_cpu[0], he_phase < 5);
            draw_holdem_mini_card(72, 28, he_cpu[1], he_phase < 5);
            if (he_phase == 5) draw_text_5x7(104, 36, he_rank_name(he_cpu_rank), 1, RGB15(28, 16, 16));
            /* Board cards — spacing matches 24x34 mini cards */
            fill_rect(36, 60, SCREEN_W - 50, 40, bg_col);
            for (int i = 0; i < 5; i++) {
                int bx = 40 + i * 30;
                if (i < he_board_n) draw_holdem_mini_card(bx, 64, he_board[i], 0);
                else draw_rect_outline(bx, 64, 24, 34, RGB15(4, 14, 18));
            }
            /* Player hole cards */
            fill_rect(10, 100, SCREEN_W - 20, 36, bg_col);
            draw_text_5x7(14, 110, "YOU", 1, RGB15(16, 31, 20));
            draw_holdem_mini_card(40, 100, he_plr[0], 0);
            draw_holdem_mini_card(72, 100, he_plr[1], 0);
            draw_text_5x7(104, 110, he_rank_name(he_eval_hand(he_plr, he_board, he_board_n)), 1, RGB15(16, 31, 20));
            last_he_board_n = he_board_n;
            last_he_outcome = he_outcome;
            last_he_pot = he_pot;
        }
        /* Only redraw bottom prompt when table/state actually changed — stops card blink */
        if (need_table) {
            if (he_phase < 5) {
                fill_rect(12, 140, SCREEN_W - 24, 11, RGB15(0, 0, 0));
                draw_text_5x7((SCREEN_W - 18 * 6) / 2, 142, "A CALL/NEXT  B FOLD", 1, RGB15(18, 22, 31));
            } else {
                const char *msg = "CPU WINS";
                uint16_t mcol = RGB15(31, 10, 12);
                if (he_outcome == 1) { msg = "YOU WIN!"; mcol = RGB15(8, 31, 18); }
                else if (he_outcome == 2) { msg = "SPLIT POT"; mcol = RGB15(31, 28, 12); }
                fill_rect(10, 134, SCREEN_W - 20, 17, RGB15(0, 0, 0));
                int mlen = 0; while (msg[mlen]) mlen++;
                draw_text_5x7((SCREEN_W - mlen * 6) / 2, 138, msg, 1, mcol);
                draw_text_5x7((SCREEN_W - 15 * 6) / 2, 144, "A AGAIN  B EXIT", 1, RGB15(18, 22, 31));
            }
        }
    }
}



/* === CASINO WAR (classic card war, 2x wager) === */
static uint8_t war_deck[52];
static int war_deck_pos = 0;
static int war_phase = 0; /* 0=bet, 1=play, 2=result */
static int war_bet_idx = 0;
static int war_plr_score = 0, war_cpu_score = 0;
static int war_round = 0;
static int war_outcome = 0; /* 0=lose 1=win 2=tie */
static uint8_t war_plr_card = 0, war_cpu_card = 0;
static const int war_bets[3] = { 100, 500, 1000 };
static int war_total_rounds = 15; /* decisive majority of short war */

static void war_shuffle(uint32_t *seed) {
    for (int i = 0; i < 52; i++) war_deck[i] = (uint8_t)i;
    for (int i = 51; i > 0; i--) {
        int j = (int)umod_u32(lcg_next(seed), (uint32_t)(i + 1));
        uint8_t t = war_deck[i]; war_deck[i] = war_deck[j]; war_deck[j] = t;
    }
    war_deck_pos = 0;
}
static uint8_t war_draw(uint32_t *seed) {
    if (war_deck_pos >= 52) war_shuffle(seed);
    return war_deck[war_deck_pos++];
}
static int war_rank(uint8_t c) {
    int r = c % 13;
    return (r == 0) ? 14 : (r + 1); /* A high */
}
static void draw_war_screen(void) {
    static int last_war_phase = -1;
    static int last_war_bet = -1;
    static int last_war_round __attribute__((unused)) = -1;
    static int last_war_outcome __attribute__((unused)) = -1;
    uint16_t bg_col = RGB15(0, 0, 0), cyan = RGB15(4, 30, 31), gold = RGB15(31, 26, 6);
    if (casino_game_force_redraw) {
        last_war_phase = -1; last_war_bet = -1; last_war_round = -1; last_war_outcome = -1;
        casino_game_force_redraw = 0;
    }
    int phase_changed = (last_war_phase < 0) || (war_phase != last_war_phase);
    if (last_war_phase < 0) {
        title_star_prev_valid = 0;
        bgs_off();
        draw_casino_chrome("WAR");
        last_war_bet = -1;
    } else if (phase_changed) {
        fill_rect(12, 30, SCREEN_W - 24, 112, bg_col);
        draw_rect_outline(8, 4, SCREEN_W - 16, SCREEN_H - 12, cyan);
        draw_text_5x7(14, 8, "WAR", 1, gold);
        draw_casino_wallet_right();
        last_war_bet = -1; last_war_round = -1; last_war_outcome = -1;
    }
    last_war_phase = war_phase;
    draw_casino_wallet_right();
    if (war_phase == 0) {
        if (last_war_bet < 0) {
            fill_rect(12, 30, SCREEN_W - 24, 112, bg_col);
            draw_text_5x7((SCREEN_W - 9 * 6) / 2, 40, "PICK WAGER", 1, RGB15(24, 26, 30));
            draw_text_5x7((SCREEN_W - 22 * 6) / 2, 54, "WIN = 2X  (15 ROUNDS)", 1, RGB15(18, 22, 28));
            draw_bj_card(78, 78, 0, 1);
            draw_bj_card(122, 78, 12, 0);
            fill_rect(12, 136, SCREEN_W - 24, 15, bg_col);
            draw_text_5x7((SCREEN_W - 15 * 6) / 2, 142, "A DEAL   B BACK", 1, RGB15(18, 22, 31));
        }
        if (war_bet_idx != last_war_bet) {
            fill_rect(20, 68, SCREEN_W - 40, 10, bg_col);
            for (int i = 0; i < 3; i++) {
                char buf[12]; int p = 0;
                buf[p++] = (i == war_bet_idx) ? '>' : ' ';
                buf[p++] = ' ';
                int v = war_bets[i];
                if (v >= 1000) { buf[p++] = '1'; buf[p++] = '0'; buf[p++] = '0'; buf[p++] = '0'; }
                else if (v >= 100) { buf[p++] = (char)('0' + v/100); buf[p++] = (char)('0' + (v/10)%10); buf[p++] = '0'; }
                else { buf[p++] = (char)('0' + v); }
                buf[p] = 0;
                draw_text_5x7(40 + i * 60, 68, buf, 1, i == war_bet_idx ? RGB15(31, 31, 20) : RGB15(18, 20, 22));
            }
            last_war_bet = war_bet_idx;
        }
    } else {
        int need = 1; /* always refresh play/result so scores never stick on 0-0 */
        if (need) {
            fill_rect(12, 30, SCREEN_W - 24, 100, bg_col);
            /* scores */
            draw_text_5x7(16, 34, "YOU", 1, RGB15(16, 31, 20));
            draw_two_digits(40, 34, war_plr_score, 1, gold);
            draw_text_5x7(160, 34, "CPU", 1, RGB15(28, 16, 16));
            draw_two_digits(190, 34, war_cpu_score, 1, gold);
            /* cards */
            draw_text_5x7(60, 52, "YOU", 1, RGB15(16, 31, 20));
            draw_bj_card(50, 62, war_plr_card, 0);
            draw_text_5x7(150, 52, "CPU", 1, RGB15(28, 16, 16));
            draw_bj_card(140, 62, war_cpu_card, 0);
            /* round */
            {
                char rbuf[16]; int p = 0;
                rbuf[p++] = 'R'; rbuf[p++] = 'D'; rbuf[p++] = ' ';
                int r = war_round; if (r < 1) r = 1;
                if (r >= 10) { rbuf[p++] = (char)('0' + r/10); rbuf[p++] = (char)('0' + r%10); }
                else rbuf[p++] = (char)('0' + r);
                rbuf[p++] = '/'; rbuf[p++] = '1'; rbuf[p++] = '5'; rbuf[p] = 0;
                draw_text_5x7((SCREEN_W - p * 6) / 2, 110, rbuf, 1, RGB15(20, 24, 28));
            }
            last_war_round = war_round;
            last_war_outcome = war_outcome;
        }
        if (need) {
            if (war_phase == 1) {
                fill_rect(12, 136, SCREEN_W - 24, 15, bg_col);
                draw_text_5x7((SCREEN_W - 12 * 6) / 2, 142, "A NEXT ROUND", 1, RGB15(18, 22, 31));
            } else {
                const char *msg = "YOU LOSE";
                uint16_t mcol = RGB15(31, 10, 12);
                if (war_outcome == 1) { msg = "YOU WIN 2X!"; mcol = RGB15(8, 31, 18); }
                else if (war_outcome == 2) { msg = "TIE"; mcol = RGB15(31, 28, 12); }
                fill_rect(12, 134, SCREEN_W - 24, 17, bg_col);
                int mlen = 0; while (msg[mlen]) mlen++;
                draw_text_5x7((SCREEN_W - mlen * 6) / 2, 137, msg, 1, mcol);
                draw_text_5x7((SCREEN_W - 15 * 6) / 2, 144, "A AGAIN  B EXIT", 1, RGB15(18, 22, 31));
            }
        }
    }
}

/* === CASINO SLOT MACHINE WITH ATTACHED RETRO PIXEL ART === */
#define SLOT_SYM_COUNT 9
static const uint16_t slot_sprites[SLOT_SYM_COUNT][256] = {
    {
        0x2084, 0x2084, 0x2485, 0x24A5, 0x2484, 0x2484, 0x2884, 0x2884, 0x2884, 0x2484, 0x2484, 0x2485, 0x24A5, 0x2085, 0x2084, 0x2084,
        0x2484, 0x2485, 0x2485, 0x2884, 0x28C7, 0x28E9, 0x250A, 0x252C, 0x252C, 0x292B, 0x2909, 0x28C7, 0x2884, 0x2485, 0x24A5, 0x2084,
        0x24A5, 0x2885, 0x28C7, 0x2150, 0x18EF, 0x1933, 0x1535, 0x1555, 0x1577, 0x223C, 0x36FD, 0x2219, 0x2192, 0x28C7, 0x2885, 0x24A5,
        0x28A5, 0x2885, 0x24C8, 0x1DF7, 0x2174, 0x2931, 0x20F1, 0x1891, 0x18B3, 0x1D37, 0x2199, 0x1977, 0x21D5, 0x28C8, 0x2885, 0x28A5,
        0x28A6, 0x28A6, 0x2CA6, 0x1D73, 0x1E79, 0x2EDA, 0x269B, 0x2278, 0x1E36, 0x15F8, 0x1993, 0x1931, 0x1CEE, 0x2CA6, 0x28A6, 0x28A6,
        0x28A6, 0x28A6, 0x30E9, 0x2178, 0x3213, 0x3A54, 0x227A, 0x3219, 0x1D55, 0x1596, 0x2612, 0x1D4D, 0x1CD2, 0x2CA7, 0x2CA6, 0x28A6,
        0x28A6, 0x2CC6, 0x30A6, 0x18CF, 0x31B0, 0x45CC, 0x25F7, 0x28F9, 0x2096, 0x1D53, 0x29EA, 0x216C, 0x20AD, 0x30C6, 0x2CC6, 0x28A6,
        0x28A6, 0x2CC7, 0x30C7, 0x34C7, 0x1D50, 0x1A18, 0x225A, 0x1935, 0x1D35, 0x1595, 0x1111, 0x210C, 0x30C7, 0x30C7, 0x2CC6, 0x28A6,
        0x28A6, 0x2CC6, 0x30C7, 0x34C7, 0x34C7, 0x290A, 0x1930, 0x1594, 0x1132, 0x1CED, 0x2CCA, 0x34C7, 0x34C7, 0x30C7, 0x2CC6, 0x28A6,
        0x28A6, 0x2CA6, 0x30C7, 0x30C7, 0x34C8, 0x34C7, 0x294D, 0x1DF7, 0x1553, 0x24EB, 0x34C7, 0x34C8, 0x30C7, 0x30C7, 0x2CA6, 0x28A6,
        0x28A6, 0x28A6, 0x2CC6, 0x30C7, 0x30C7, 0x34C7, 0x296C, 0x21D6, 0x1D54, 0x290A, 0x30C7, 0x30C7, 0x30C7, 0x2CC6, 0x28A6, 0x28A6,
        0x28A5, 0x28A6, 0x2CA6, 0x2CA6, 0x30C7, 0x28C8, 0x212D, 0x19F7, 0x1153, 0x24CA, 0x30C8, 0x2CA6, 0x2CA6, 0x2CA6, 0x28A6, 0x28A6,
        0x24A5, 0x28A6, 0x28A6, 0x28A6, 0x2130, 0x2DF4, 0x2E78, 0x2EDC, 0x15D8, 0x1D92, 0x214F, 0x1CCD, 0x24A5, 0x2485, 0x28A5, 0x24A5,
        0x2485, 0x24A5, 0x2885, 0x24C8, 0x163A, 0x3A55, 0x36B9, 0x29FB, 0x1D37, 0x1E57, 0x1DAF, 0x1953, 0x20A7, 0x2084, 0x24A5, 0x2485,
        0x2084, 0x2084, 0x24A5, 0x2485, 0x20C9, 0x25F3, 0x2636, 0x1DF5, 0x19B4, 0x1972, 0x18EE, 0x20A7, 0x2485, 0x2485, 0x2484, 0x2084,
        0x2084, 0x2084, 0x2084, 0x2485, 0x2484, 0x2463, 0x2464, 0x2485, 0x2485, 0x2484, 0x2484, 0x2484, 0x2485, 0x2484, 0x2084, 0x2084
    },
    {
        0x1043, 0x1043, 0x1043, 0x1043, 0x1043, 0x1063, 0x1483, 0x1463, 0x2126, 0x2126, 0x18C4, 0x1484, 0x1043, 0x1043, 0x1043, 0x1043,
        0x1043, 0x1043, 0x1043, 0x1063, 0x1043, 0x1905, 0x1925, 0x1D26, 0x2187, 0x2A09, 0x18E4, 0x14C4, 0x1484, 0x1043, 0x1043, 0x1043,
        0x1043, 0x1043, 0x1063, 0x1483, 0x18E5, 0x18C5, 0x2166, 0x32CD, 0x264A, 0x1D66, 0x18E5, 0x1926, 0x14A4, 0x1043, 0x1043, 0x1043,
        0x1043, 0x1043, 0x18C6, 0x1D07, 0x2168, 0x2E0B, 0x326D, 0x3772, 0x3793, 0x2A4B, 0x328D, 0x29A9, 0x1D07, 0x1CC6, 0x1043, 0x1064,
        0x1464, 0x1463, 0x18A5, 0x1CC7, 0x2569, 0x360D, 0x32AF, 0x2ECF, 0x32D0, 0x29EC, 0x2DEA, 0x2969, 0x20C8, 0x18A6, 0x1063, 0x1464,
        0x1464, 0x1464, 0x14A4, 0x1CE5, 0x20E8, 0x294B, 0x294B, 0x2509, 0x1CC7, 0x1CC7, 0x1CA6, 0x1CA6, 0x1CC5, 0x14A4, 0x1464, 0x1464,
        0x1464, 0x1464, 0x14A4, 0x2DC9, 0x2508, 0x2529, 0x294B, 0x1CE8, 0x1CA6, 0x2568, 0x42D0, 0x2928, 0x29A8, 0x18A4, 0x1464, 0x1464,
        0x1464, 0x1464, 0x1884, 0x18C5, 0x1CC6, 0x2109, 0x1CE8, 0x1885, 0x1CC7, 0x2528, 0x3A0D, 0x1CE6, 0x18C5, 0x1884, 0x1464, 0x1865,
        0x1865, 0x1465, 0x1885, 0x18A5, 0x18C5, 0x18C6, 0x1CC7, 0x18A6, 0x1CA6, 0x1885, 0x18A5, 0x18C5, 0x18A5, 0x1885, 0x1865, 0x1C86,
        0x1885, 0x1885, 0x1C86, 0x1885, 0x18A5, 0x1CE6, 0x1CE7, 0x1885, 0x1464, 0x18C5, 0x1D06, 0x18C5, 0x1885, 0x18A5, 0x1885, 0x1C86,
        0x1C86, 0x1CA6, 0x1CC6, 0x1CA5, 0x1CC6, 0x1D06, 0x1D06, 0x298D, 0x210A, 0x1CE6, 0x1D06, 0x1CA5, 0x1CA5, 0x1CE6, 0x1CC6, 0x1CA6,
        0x20A7, 0x1CA6, 0x1CC6, 0x2107, 0x2127, 0x2147, 0x2108, 0x254C, 0x1CC8, 0x1D06, 0x2147, 0x2127, 0x2127, 0x20E7, 0x1CA6, 0x20A6,
        0x20C7, 0x20E7, 0x20E7, 0x2508, 0x2528, 0x2108, 0x2589, 0x2568, 0x252B, 0x18A6, 0x1CC6, 0x1CE7, 0x1CC6, 0x1CC6, 0x1CC6, 0x20A7,
        0x20C7, 0x24C7, 0x24C8, 0x20E8, 0x2109, 0x20E8, 0x29EB, 0x2167, 0x210A, 0x254B, 0x1885, 0x18A6, 0x1485, 0x1465, 0x1C86, 0x20A7,
        0x20A7, 0x24A7, 0x24C8, 0x20A7, 0x1C86, 0x2509, 0x1CE9, 0x1CA6, 0x20C7, 0x20E9, 0x1CE8, 0x1865, 0x20A7, 0x20A7, 0x24A7, 0x24A7,
        0x20A7, 0x20A7, 0x20A7, 0x24C8, 0x24C8, 0x20C7, 0x20A6, 0x24A7, 0x20A7, 0x20A7, 0x20A7, 0x24C8, 0x24C8, 0x24C7, 0x24A7, 0x24A7
    },
    {
        0x1C64, 0x1C63, 0x1C84, 0x2084, 0x2064, 0x2065, 0x24C9, 0x24C6, 0x2D26, 0x24A5, 0x2485, 0x2886, 0x1C64, 0x1C64, 0x1C64, 0x1C64,
        0x1C64, 0x1C64, 0x2084, 0x28C5, 0x28E8, 0x290C, 0x2CEA, 0x30C9, 0x3549, 0x39C9, 0x4109, 0x40EB, 0x24A6, 0x20A4, 0x1C85, 0x1C64,
        0x2064, 0x2486, 0x2886, 0x30E7, 0x39C9, 0x354D, 0x3130, 0x3591, 0x426F, 0x528B, 0x4968, 0x516E, 0x358E, 0x20C8, 0x2086, 0x1C64,
        0x2064, 0x2485, 0x30C9, 0x394C, 0x35D2, 0x3A1B, 0x369B, 0x5397, 0x6751, 0x5273, 0x5E17, 0x5636, 0x29B1, 0x28C8, 0x2484, 0x2064,
        0x2085, 0x2464, 0x2D4C, 0x3A59, 0x421C, 0x469F, 0x435F, 0x4BD9, 0x6790, 0x6F52, 0x6E98, 0x51F8, 0x31D6, 0x290B, 0x2885, 0x2085,
        0x2485, 0x28A6, 0x2CEA, 0x3A36, 0x42B8, 0x4AFA, 0x3ADA, 0x3298, 0x3677, 0x3614, 0x31D4, 0x35B2, 0x3570, 0x2D2A, 0x28E7, 0x24A6,
        0x24A6, 0x2509, 0x318C, 0x56B6, 0x4A79, 0x4ED9, 0x6359, 0x4AD7, 0x3E54, 0x5658, 0x5217, 0x522E, 0x4DD1, 0x3969, 0x28E5, 0x24A5,
        0x24A5, 0x28E6, 0x3506, 0x49CC, 0x5F19, 0x637D, 0x679C, 0x56D7, 0x5236, 0x66B6, 0x6A8F, 0x5A4F, 0x454D, 0x30C6, 0x28A5, 0x2485,
        0x2485, 0x2CA5, 0x30C7, 0x310B, 0x3DB1, 0x4E59, 0x567C, 0x5A58, 0x6293, 0x5AD0, 0x46AF, 0x398D, 0x3CE9, 0x38C9, 0x2CA6, 0x2485,
        0x2085, 0x2486, 0x24C9, 0x2CE9, 0x3107, 0x3128, 0x310D, 0x3592, 0x316F, 0x312B, 0x3508, 0x3947, 0x2D07, 0x2CA6, 0x2886, 0x2485,
        0x2065, 0x2086, 0x2486, 0x28A6, 0x2CE6, 0x30A5, 0x3D6B, 0x52F8, 0x4A12, 0x3D09, 0x30C5, 0x30E6, 0x2CE6, 0x24A6, 0x2485, 0x2065,
        0x2065, 0x2085, 0x2485, 0x28A6, 0x28A6, 0x2886, 0x392B, 0x5EF5, 0x5676, 0x390A, 0x2886, 0x28A7, 0x28A6, 0x2486, 0x2085, 0x2065,
        0x2065, 0x2065, 0x2486, 0x2886, 0x2885, 0x2486, 0x396D, 0x4EB6, 0x45D2, 0x350B, 0x2886, 0x2886, 0x2886, 0x2486, 0x2065, 0x2065,
        0x1C64, 0x2065, 0x2086, 0x2065, 0x396E, 0x6317, 0x5AF9, 0x56FA, 0x4E75, 0x4E13, 0x5E12, 0x352B, 0x1C64, 0x2085, 0x2065, 0x1C64,
        0x1C63, 0x1C64, 0x2065, 0x2065, 0x294E, 0x4ED8, 0x5B1B, 0x52F9, 0x5296, 0x5273, 0x3DB3, 0x28EB, 0x1C64, 0x1C64, 0x1C64, 0x1C64,
        0x1C63, 0x1C63, 0x1C64, 0x2064, 0x1C44, 0x1C86, 0x1CC9, 0x20EA, 0x20CA, 0x1C88, 0x1865, 0x1C64, 0x2064, 0x1C64, 0x1C63, 0x1C64
    },
    {
        0x1485, 0x1885, 0x1465, 0x1465, 0x1886, 0x1486, 0x1887, 0x18A7, 0x18A7, 0x1487, 0x1466, 0x1887, 0x1486, 0x1486, 0x1486, 0x1486,
        0x1885, 0x1465, 0x1CC8, 0x252C, 0x18A8, 0x18C9, 0x1488, 0x1087, 0x1487, 0x1CC9, 0x2D6E, 0x1887, 0x1887, 0x1486, 0x1486, 0x1486,
        0x1486, 0x18A7, 0x18C9, 0x31D2, 0x4EB7, 0x679E, 0x4AD9, 0x4AB8, 0x52FA, 0x31F3, 0x2990, 0x18CA, 0x18A7, 0x1887, 0x1886, 0x1486,
        0x1486, 0x18C8, 0x4696, 0x6BBF, 0x67DF, 0x5F9E, 0x67BF, 0x6FFF, 0x63BF, 0x5FBF, 0x575D, 0x296F, 0x14A8, 0x18A8, 0x1887, 0x1886,
        0x1466, 0x212C, 0x67DF, 0x6BDF, 0x67BE, 0x6BDF, 0x5F9E, 0x4F1C, 0x5F9E, 0x4F1B, 0x3A35, 0x39F2, 0x14A9, 0x18A9, 0x18A8, 0x1887,
        0x1486, 0x210B, 0x3614, 0x3214, 0x63BF, 0x5F7D, 0x29F4, 0x110F, 0x2DF4, 0x2590, 0x0846, 0x18EB, 0x190D, 0x1D4F, 0x18A8, 0x18A7,
        0x1466, 0x296E, 0x31AF, 0x212D, 0x67BF, 0x29D1, 0x192E, 0x192E, 0x214D, 0x254C, 0x1487, 0x150E, 0x192F, 0x192F, 0x14A8, 0x18A7,
        0x1487, 0x18C9, 0x212C, 0x1D0B, 0x46D9, 0x214E, 0x214E, 0x18EA, 0x18C8, 0x18A7, 0x1486, 0x14A7, 0x18C9, 0x152F, 0x190C, 0x1886,
        0x1466, 0x252C, 0x256F, 0x152F, 0x531B, 0x194F, 0x15B3, 0x150E, 0x14EC, 0x150C, 0x1087, 0x18C8, 0x18C9, 0x150D, 0x192E, 0x1886,
        0x1486, 0x18A8, 0x14EB, 0x1950, 0x3656, 0x1D92, 0x19B4, 0x1550, 0x150D, 0x14EC, 0x10A8, 0x18C8, 0x18A8, 0x14EC, 0x150D, 0x1486,
        0x1887, 0x1486, 0x10CA, 0x110E, 0x1131, 0x1571, 0x1972, 0x152F, 0x10ED, 0x10CB, 0x10A8, 0x18A7, 0x18A7, 0x150E, 0x14CA, 0x1886,
        0x18A9, 0x18A8, 0x18E9, 0x1D2D, 0x2616, 0x192F, 0x1550, 0x152E, 0x14EB, 0x10C9, 0x14A7, 0x14A8, 0x14ED, 0x14EC, 0x18A8, 0x18A9,
        0x18EB, 0x18CA, 0x14A8, 0x1D0A, 0x2590, 0x25B0, 0x214C, 0x1CEA, 0x18C8, 0x18C6, 0x14A6, 0x10A9, 0x14A9, 0x1887, 0x18A8, 0x18A8,
        0x18EC, 0x18EB, 0x10CA, 0x10CB, 0x192F, 0x14EB, 0x14EB, 0x14CA, 0x10A9, 0x10A8, 0x1087, 0x1086, 0x1886, 0x1887, 0x18A8, 0x18A8,
        0x18EB, 0x18EC, 0x18EB, 0x14CA, 0x14EB, 0x14CA, 0x14EC, 0x10CB, 0x10A9, 0x14A8, 0x1487, 0x18A8, 0x18A9, 0x18A9, 0x18A9, 0x18A9,
        0x18CA, 0x18EB, 0x18EC, 0x18EC, 0x18EB, 0x18EB, 0x18EB, 0x18EB, 0x18EB, 0x18EB, 0x18EB, 0x18EB, 0x18CA, 0x18CA, 0x18C9, 0x18A9
    },
    {
        0x28A6, 0x28A6, 0x28A6, 0x28A6, 0x28A6, 0x28A6, 0x28A6, 0x2CA6, 0x2CA6, 0x2CA6, 0x2CA6, 0x2CA6, 0x28A6, 0x28A6, 0x28A6, 0x28A6,
        0x28A6, 0x2CA7, 0x2CA7, 0x3087, 0x2CA7, 0x30A7, 0x2CA7, 0x2CA7, 0x30A7, 0x30A7, 0x2CA8, 0x2CA7, 0x2CA7, 0x2CA7, 0x28A6, 0x28A6,
        0x2CA7, 0x30A7, 0x28E8, 0x2569, 0x2907, 0x2CA8, 0x2CA7, 0x30A7, 0x2CA8, 0x30A7, 0x1D0B, 0x20EA, 0x34A7, 0x30C8, 0x2CA7, 0x2CA7,
        0x30A8, 0x30A8, 0x28E8, 0x1DC9, 0x1949, 0x1CA9, 0x20AE, 0x28A9, 0x30C7, 0x3066, 0x2256, 0x1678, 0x2CA8, 0x30A8, 0x30A8, 0x30A8,
        0x30A8, 0x30A8, 0x3086, 0x1CB6, 0x1D1B, 0x1495, 0x107B, 0x1034, 0x2468, 0x25D1, 0x237F, 0x127A, 0x24A7, 0x2926, 0x2528, 0x2CA7,
        0x30A7, 0x30A7, 0x24AB, 0x1496, 0x18DC, 0x149E, 0x14B8, 0x1934, 0x1A78, 0x1B5F, 0x125B, 0x121B, 0x1193, 0x1591, 0x28E7, 0x30A7,
        0x2CA7, 0x252C, 0x18EA, 0x190D, 0x11B5, 0x148F, 0x1616, 0x1F3D, 0x1EBB, 0x19D6, 0x0DBA, 0x0E5F, 0x065F, 0x09DF, 0x1CEF, 0x30A6,
        0x28EA, 0x1D31, 0x18B4, 0x16B9, 0x137C, 0x1295, 0x156E, 0x30CE, 0x38AC, 0x24AA, 0x18CD, 0x1177, 0x1178, 0x1531, 0x1910, 0x28EA,
        0x28C9, 0x2175, 0x18B2, 0x12B8, 0x135D, 0x0B1A, 0x2D6F, 0x40AC, 0x3CCD, 0x30AB, 0x3488, 0x286D, 0x14BC, 0x1CCF, 0x2170, 0x28CA,
        0x2886, 0x1D0E, 0x21B4, 0x1DF4, 0x1676, 0x21B0, 0x388A, 0x38CC, 0x388A, 0x3489, 0x2CA9, 0x28CD, 0x1D14, 0x1D75, 0x1CEC, 0x2886,
        0x28AA, 0x20A9, 0x1511, 0x1953, 0x1D74, 0x2531, 0x38AB, 0x3489, 0x28AB, 0x1D31, 0x1D73, 0x1931, 0x190F, 0x18CC, 0x2088, 0x2488,
        0x28CB, 0x28CB, 0x20CB, 0x1910, 0x1932, 0x1553, 0x28EE, 0x2CAB, 0x1510, 0x1531, 0x14EF, 0x14AD, 0x18AB, 0x2088, 0x2488, 0x2889,
        0x28CB, 0x28CB, 0x28CB, 0x2089, 0x14EF, 0x1910, 0x1910, 0x1910, 0x1910, 0x18EF, 0x14CD, 0x18CC, 0x2088, 0x2466, 0x2487, 0x2889,
        0x28AB, 0x28AB, 0x28CB, 0x24AA, 0x20AA, 0x1CED, 0x18ED, 0x18ED, 0x18CC, 0x18AB, 0x18AA, 0x1C88, 0x2087, 0x2488, 0x24A9, 0x24A9,
        0x28CB, 0x28CC, 0x28CB, 0x28CB, 0x28AB, 0x28AA, 0x24AA, 0x24AA, 0x24AA, 0x24A9, 0x24A9, 0x28AA, 0x28AB, 0x28CB, 0x28CC, 0x28CB,
        0x2488, 0x2488, 0x2488, 0x2488, 0x2488, 0x2488, 0x2489, 0x2488, 0x2488, 0x2488, 0x2489, 0x2488, 0x2488, 0x2488, 0x2488, 0x2488
    },
    {
        0x1863, 0x1863, 0x1C63, 0x1C63, 0x1C64, 0x1C64, 0x1C84, 0x1C86, 0x1C86, 0x1C64, 0x1C64, 0x1C64, 0x1C63, 0x1C63, 0x1863, 0x1C63,
        0x1C63, 0x1C63, 0x1C63, 0x2064, 0x20A6, 0x2086, 0x2086, 0x212B, 0x252B, 0x24C6, 0x2085, 0x1CA7, 0x2064, 0x1C63, 0x1C63, 0x1C63,
        0x1C63, 0x1CA5, 0x20C8, 0x20A7, 0x20C8, 0x254D, 0x298F, 0x2E97, 0x3274, 0x35AB, 0x31CE, 0x2509, 0x20A7, 0x20E8, 0x1C85, 0x1C63,
        0x1C64, 0x2085, 0x1CE9, 0x2E55, 0x3234, 0x2E33, 0x2E98, 0x2ADB, 0x22BA, 0x2A57, 0x2A76, 0x3653, 0x29F2, 0x210B, 0x2085, 0x1C84,
        0x2085, 0x20A7, 0x29D2, 0x2A35, 0x2EB9, 0x371C, 0x439F, 0x3FBF, 0x1F3E, 0x16BC, 0x3B1C, 0x3B3B, 0x3653, 0x254D, 0x20A7, 0x2086,
        0x2086, 0x256D, 0x32D9, 0x2A14, 0x331C, 0x43BF, 0x73FF, 0x53DF, 0x379F, 0x1F3E, 0x22BC, 0x2EDB, 0x3673, 0x2E34, 0x252B, 0x2086,
        0x20A6, 0x210A, 0x2A34, 0x36FB, 0x2B3D, 0x47BF, 0x4FDF, 0x47BF, 0x3B9F, 0x235E, 0x0E3A, 0x11F8, 0x3F19, 0x3E71, 0x210B, 0x20A6,
        0x212C, 0x2E33, 0x3AD7, 0x2EDB, 0x16DD, 0x339F, 0x3B9F, 0x43BF, 0x2B5E, 0x1B1E, 0x169C, 0x0DD8, 0x2E98, 0x3F19, 0x32B8, 0x210B,
        0x20EA, 0x36B7, 0x53BC, 0x2AB9, 0x0E7C, 0x1F1E, 0x233E, 0x233E, 0x1F1E, 0x16DD, 0x123B, 0x0DB7, 0x2EDB, 0x477D, 0x2E33, 0x20EA,
        0x20A7, 0x254C, 0x42F8, 0x435C, 0x1EBC, 0x16BD, 0x16DD, 0x16DD, 0x16DD, 0x127C, 0x11F9, 0x1E9B, 0x373C, 0x3675, 0x294B, 0x2086,
        0x20A7, 0x210B, 0x29D0, 0x2E55, 0x1617, 0x163A, 0x123B, 0x0E1A, 0x0DF9, 0x0DB8, 0x167B, 0x1659, 0x2A14, 0x2E13, 0x258E, 0x2086,
        0x2085, 0x20A6, 0x216F, 0x2237, 0x1571, 0x1194, 0x11B6, 0x0D96, 0x0DB6, 0x11F8, 0x1616, 0x1550, 0x1592, 0x1D2D, 0x2086, 0x2085,
        0x1C64, 0x2086, 0x1D0C, 0x19B3, 0x1E17, 0x2258, 0x269A, 0x2279, 0x2258, 0x2279, 0x1E16, 0x19F6, 0x1571, 0x18CA, 0x2086, 0x1C64,
        0x1C63, 0x2085, 0x1C85, 0x1487, 0x152F, 0x1992, 0x1993, 0x19B3, 0x19D4, 0x19B4, 0x1550, 0x150D, 0x14A8, 0x1C85, 0x1C85, 0x1C63,
        0x1863, 0x1C63, 0x1C63, 0x1C64, 0x1C64, 0x1865, 0x1866, 0x1866, 0x1887, 0x1886, 0x1864, 0x1C64, 0x1C63, 0x1C63, 0x1C63, 0x1863,
        0x1863, 0x1863, 0x1C63, 0x1C63, 0x1C63, 0x2064, 0x2064, 0x2064, 0x2064, 0x2064, 0x1C64, 0x1C63, 0x1C63, 0x1C63, 0x1863, 0x1C63
    },
    {
        0x1800, 0x1400, 0x1400, 0x1C00, 0x1C00, 0x2001, 0x2001, 0x2001, 0x2402, 0x2002, 0x1C01, 0x2001, 0x2001, 0x1C01, 0x1800, 0x1400,
        0x1400, 0x2020, 0x2821, 0x1C01, 0x1C01, 0x2001, 0x2801, 0x3000, 0x2C02, 0x3802, 0x3822, 0x2403, 0x2001, 0x2402, 0x2802, 0x1800,
        0x1800, 0x2841, 0x2840, 0x2C61, 0x3C62, 0x3C02, 0x4948, 0x460E, 0x4547, 0x41AC, 0x41AD, 0x54A3, 0x4885, 0x3909, 0x2844, 0x2001,
        0x2001, 0x1C01, 0x2800, 0x5607, 0x3AEA, 0x4E88, 0x4E6C, 0x2593, 0x08F3, 0x2550, 0x21AD, 0x42EA, 0x2A85, 0x4E05, 0x3842, 0x2001,
        0x2401, 0x2001, 0x2800, 0x5963, 0x2A45, 0x0A22, 0x29C4, 0x252D, 0x046F, 0x1CCD, 0x2181, 0x11E0, 0x3E03, 0x50C3, 0x3405, 0x2402,
        0x2401, 0x4D26, 0x6AB2, 0x6ECE, 0x6DE3, 0x38E4, 0x08E9, 0x1984, 0x190D, 0x10C6, 0x0888, 0x1502, 0x3625, 0x55A2, 0x3C23, 0x2804,
        0x40A2, 0x76CF, 0x7F75, 0x7E24, 0x7E00, 0x7D60, 0x24A2, 0x2EF8, 0x2B3E, 0x09B0, 0x2D8B, 0x2A39, 0x0198, 0x1DB1, 0x5965, 0x3403,
        0x5146, 0x71E5, 0x7DE0, 0x7DE0, 0x7DC0, 0x5966, 0x471B, 0x275F, 0x12FF, 0x0179, 0x3AFF, 0x229F, 0x01BF, 0x01BF, 0x2175, 0x4CE1,
        0x4885, 0x65A7, 0x6D21, 0x6100, 0x5440, 0x192F, 0x177F, 0x1B1F, 0x0EBF, 0x00F6, 0x017F, 0x01BF, 0x01DF, 0x011F, 0x10D7, 0x4D21,
        0x3C06, 0x4083, 0x5DC7, 0x54AC, 0x646D, 0x4807, 0x1532, 0x05B9, 0x0997, 0x1DAB, 0x114B, 0x0917, 0x04BB, 0x14B7, 0x4968, 0x3060,
        0x3005, 0x4083, 0x652B, 0x7491, 0x682B, 0x680A, 0x5004, 0x24C3, 0x5B75, 0x3768, 0x1F00, 0x19E0, 0x3D45, 0x5122, 0x2C20, 0x1C01,
        0x2002, 0x4CC5, 0x5D29, 0x5C08, 0x5C08, 0x4C06, 0x3001, 0x25A3, 0x2B64, 0x1EE0, 0x2300, 0x1200, 0x3582, 0x3C62, 0x1401, 0x1800,
        0x2001, 0x2C02, 0x5946, 0x5106, 0x4063, 0x3862, 0x48E3, 0x4D83, 0x2240, 0x1660, 0x11C0, 0x1D61, 0x5183, 0x2420, 0x1400, 0x2001,
        0x2401, 0x2001, 0x2402, 0x40A5, 0x48E3, 0x4CC4, 0x3C83, 0x3461, 0x4923, 0x4142, 0x4142, 0x4942, 0x2C41, 0x2441, 0x2021, 0x1400,
        0x2001, 0x2C02, 0x2401, 0x1C24, 0x2803, 0x2C03, 0x2C03, 0x2402, 0x2401, 0x2C01, 0x2801, 0x1C00, 0x1801, 0x2861, 0x1C20, 0x1000,
        0x1800, 0x1C00, 0x2001, 0x2000, 0x2001, 0x1C01, 0x2001, 0x2401, 0x2401, 0x1C01, 0x1C01, 0x1C01, 0x1800, 0x1000, 0x1400, 0x1400
    },
    {
        0x1400, 0x1400, 0x1400, 0x1800, 0x1C01, 0x2001, 0x2001, 0x2002, 0x2003, 0x2002, 0x1C01, 0x1C01, 0x1C01, 0x1C01, 0x1800, 0x1400,
        0x1000, 0x2020, 0x2421, 0x2001, 0x1C01, 0x1C01, 0x2401, 0x2800, 0x2C01, 0x2C03, 0x2804, 0x2404, 0x2402, 0x2002, 0x2803, 0x1C01,
        0x1800, 0x2841, 0x2441, 0x1400, 0x3421, 0x50E3, 0x4D66, 0x4DC9, 0x4DA9, 0x4966, 0x4CE2, 0x4042, 0x3005, 0x2CAB, 0x2066, 0x2001,
        0x2001, 0x1801, 0x1800, 0x4904, 0x5670, 0x2699, 0x431D, 0x6BDF, 0x6BDF, 0x471D, 0x1DF7, 0x49AA, 0x4CC1, 0x3406, 0x2C05, 0x2001,
        0x2001, 0x1C01, 0x4D04, 0x46B5, 0x12BF, 0x01DF, 0x5F7F, 0x7FFF, 0x7FFF, 0x6BBF, 0x01DF, 0x017F, 0x398D, 0x50E1, 0x3006, 0x2403,
        0x1C01, 0x3461, 0x5271, 0x025F, 0x01FF, 0x0DFF, 0x0A1F, 0x3ADF, 0x3EFF, 0x163F, 0x09DF, 0x535F, 0x3EDE, 0x4DC8, 0x3C42, 0x2C06,
        0x1C01, 0x5D46, 0x2679, 0x061F, 0x575F, 0x77DF, 0x4B3F, 0x01BF, 0x01BF, 0x019F, 0x269F, 0x7FFF, 0x579F, 0x3A74, 0x4CE2, 0x2C06,
        0x3405, 0x5D88, 0x0DFB, 0x0A1F, 0x77FF, 0x7FFF, 0x6FFF, 0x0A1F, 0x01FF, 0x01FF, 0x09DF, 0x46DE, 0x435F, 0x2A38, 0x4CE2, 0x3005,
        0x3806, 0x5965, 0x2DF6, 0x227F, 0x2E9F, 0x2E5E, 0x0D9A, 0x0118, 0x0118, 0x00F7, 0x00D9, 0x00D9, 0x00FC, 0x256F, 0x54E4, 0x2404,
        0x3407, 0x3824, 0x5DCA, 0x52D8, 0x223B, 0x04F2, 0x2A58, 0x2EBB, 0x2EBB, 0x1E38, 0x0D11, 0x00B5, 0x1D31, 0x5945, 0x3826, 0x1C02,
        0x3406, 0x3005, 0x4007, 0x48E4, 0x4968, 0x533C, 0x4E95, 0x3A56, 0x3E76, 0x3214, 0x1E7A, 0x4D24, 0x50E4, 0x3004, 0x2002, 0x2001,
        0x2803, 0x3405, 0x3006, 0x4004, 0x560C, 0x63BF, 0x4F3B, 0x431C, 0x471C, 0x471B, 0x125E, 0x4967, 0x2C01, 0x1801, 0x1C01, 0x1400,
        0x2001, 0x2C04, 0x2C04, 0x4C83, 0x4E4F, 0x2EFD, 0x375F, 0x375F, 0x373F, 0x22DF, 0x01BB, 0x45AA, 0x3880, 0x1401, 0x1400, 0x2001,
        0x2402, 0x2001, 0x2803, 0x2C25, 0x48C4, 0x4966, 0x3D8A, 0x3D8B, 0x398A, 0x396A, 0x4D45, 0x44C2, 0x1801, 0x2441, 0x2021, 0x1800,
        0x2001, 0x2802, 0x2001, 0x2045, 0x2403, 0x3002, 0x3401, 0x3401, 0x3020, 0x2C20, 0x2000, 0x1801, 0x1C01, 0x2841, 0x2040, 0x1000,
        0x1800, 0x1C01, 0x2001, 0x2000, 0x2001, 0x1C02, 0x1C02, 0x2002, 0x2002, 0x1C02, 0x1C01, 0x1C01, 0x1800, 0x1000, 0x1400, 0x1400
    },
    {
        0x0C00, 0x1800, 0x1C22, 0x1400, 0x2001, 0x2001, 0x2001, 0x1800, 0x1400, 0x1C01, 0x1C01, 0x1C00, 0x1C01, 0x1800, 0x1400, 0x1000,
        0x0C00, 0x1800, 0x2843, 0x3003, 0x3023, 0x2402, 0x2001, 0x2000, 0x2000, 0x2402, 0x2C03, 0x3424, 0x2401, 0x34A3, 0x1C01, 0x1000,
        0x1000, 0x1800, 0x2001, 0x3403, 0x2400, 0x2C02, 0x3880, 0x3946, 0x3525, 0x3480, 0x2401, 0x2C03, 0x3004, 0x2001, 0x2802, 0x1000,
        0x1400, 0x2802, 0x2C01, 0x34A1, 0x3505, 0x40E0, 0x3671, 0x165D, 0x023F, 0x25D1, 0x44C0, 0x3081, 0x3440, 0x2801, 0x2823, 0x1401,
        0x1400, 0x2801, 0x3525, 0x2ED9, 0x0A3D, 0x0DD8, 0x01BB, 0x01DE, 0x019C, 0x0139, 0x3273, 0x1638, 0x19D3, 0x3D03, 0x2842, 0x1400,
        0x1401, 0x2C20, 0x25CF, 0x021F, 0x055A, 0x01BF, 0x08F1, 0x09B8, 0x0136, 0x0D73, 0x065F, 0x019B, 0x01BF, 0x1D90, 0x3040, 0x1401,
        0x1800, 0x2C01, 0x4542, 0x0DB6, 0x019B, 0x0912, 0x1A16, 0x1A3B, 0x01BB, 0x0597, 0x0116, 0x019A, 0x0537, 0x3148, 0x3041, 0x1801,
        0x1C21, 0x3461, 0x3650, 0x1A5B, 0x01BC, 0x0D94, 0x01DC, 0x019C, 0x019C, 0x0139, 0x1DD2, 0x121B, 0x05B9, 0x3D86, 0x3041, 0x1821,
        0x1C41, 0x3903, 0x023F, 0x019C, 0x05BC, 0x015C, 0x08F0, 0x0178, 0x0137, 0x0D52, 0x0E3E, 0x0979, 0x017B, 0x0579, 0x38E1, 0x1C21,
        0x1821, 0x3480, 0x218F, 0x017B, 0x015A, 0x04F2, 0x2E53, 0x123B, 0x01BA, 0x0D73, 0x0138, 0x019D, 0x015C, 0x1153, 0x34A1, 0x1821,
        0x1800, 0x2C02, 0x3460, 0x30E5, 0x3D04, 0x25EE, 0x061F, 0x057A, 0x059B, 0x017D, 0x194E, 0x294C, 0x252B, 0x3CC2, 0x2C01, 0x1801,
        0x1400, 0x2802, 0x3404, 0x2C22, 0x3840, 0x318A, 0x017D, 0x017C, 0x017B, 0x013B, 0x3567, 0x3C60, 0x2820, 0x3804, 0x2802, 0x1400,
        0x1000, 0x2001, 0x2C22, 0x3003, 0x2C03, 0x3880, 0x2D49, 0x1553, 0x1532, 0x2D48, 0x3C81, 0x2803, 0x3425, 0x3825, 0x2001, 0x1400,
        0x1000, 0x2001, 0x3003, 0x2401, 0x2802, 0x2C02, 0x3020, 0x3460, 0x3460, 0x3421, 0x3804, 0x3824, 0x2C02, 0x2001, 0x1C01, 0x1000,
        0x1000, 0x1800, 0x2822, 0x3403, 0x2802, 0x2401, 0x2001, 0x1C01, 0x2401, 0x2802, 0x2C02, 0x2802, 0x1C00, 0x2843, 0x1800, 0x1000,
        0x1000, 0x1400, 0x1800, 0x1800, 0x2001, 0x2001, 0x1C00, 0x1800, 0x1800, 0x1C00, 0x1C00, 0x1C00, 0x1800, 0x1800, 0x1400, 0x1000
    }
};

static int slot_bet_idx = 0;
static int slot_reels[3] = { 0, 1, 2 };
static int slot_phase = 0; /* 0=bet, 1=spinning, 2=result */
static int slot_spin_timer = 0;
static int slot_won_amt = 0;

static void draw_slot_sprite_2x(int x, int y, int sym) {
    if (sym < 0 || sym >= SLOT_SYM_COUNT) sym = 0;
    const uint16_t *sp = slot_sprites[sym];
    for (int r = 0; r < 16; r++) {
        for (int c = 0; c < 16; c++) {
            uint16_t col = sp[r * 16 + c];
            int px = x + c * 2, py = y + r * 2;
            if (px >= 0 && px + 1 < SCREEN_W && py >= 0 && py + 1 < SCREEN_H) {
                VRAM[py * SCREEN_W + px] = col;
                VRAM[py * SCREEN_W + px + 1] = col;
                VRAM[(py + 1) * SCREEN_W + px] = col;
                VRAM[(py + 1) * SCREEN_W + px + 1] = col;
            }
        }
    }
}

static void draw_slots_screen(void) {
    static const int bets[4] = { 1, 3, 5, 10 };
    static int last_slot_phase = -1;
    static int last_slot_bet = -1;
    uint16_t bg_col = RGB15(0, 0, 0), cyan = RGB15(4, 30, 31);
    int need_full = 0;
    if (casino_game_force_redraw) {
        last_slot_phase = -1;
        last_slot_bet = -1;
        casino_game_force_redraw = 0;
        need_full = 1;
    }
    int phase_changed = (last_slot_phase < 0) || (slot_phase != last_slot_phase);
    if (need_full || (slot_phase != 1 && last_slot_phase < 0)) {
        title_star_prev_valid = 0;
        bgs_off();
        draw_casino_chrome("SLOTS");
        fill_rect(34, 42, 172, 54, RGB15(0, 0, 0));
        draw_rect_outline(34, 42, 172, 54, cyan);
        last_slot_bet = -1;
    } else if (phase_changed) {
        /* Soft lower panel only — keep chrome/wallet/reels intact */
        fill_rect(20, 104, SCREEN_W - 40, 44, bg_col);
        draw_rect_outline(8, 4, SCREEN_W - 16, SCREEN_H - 12, cyan);
        draw_text_5x7(14, 8, "SLOTS", 1, RGB15(31, 26, 6));
        draw_casino_wallet_right();
        last_slot_bet = -1;
    }
    /* Keep the common casino wallet current without clipping (matches Blackjack). */
    draw_casino_wallet_right();
    for (int i = 0; i < 3; i++) {
        int rx = 52 + i * 52, ry = 53;
        draw_rect_outline(rx - 2, ry - 2, 36, 36, cyan);
        draw_slot_sprite_2x(rx, ry, slot_reels[i]);
    }
    if (slot_phase == 0) {
        if (last_slot_bet < 0 || last_slot_phase != 0) {
            fill_rect(20, 104, SCREEN_W - 40, 44, bg_col);
            draw_text_5x7((SCREEN_W - 5 * 6) / 2, 106, "WAGER", 1, RGB15(24, 26, 30));
            draw_text_5x7((SCREEN_W - 15 * 6) / 2, 138, "A SPIN   B BACK", 1, RGB15(18, 22, 31));
            last_slot_bet = -1; /* force bet row redraw below */
        }
        if (slot_bet_idx != last_slot_bet) {
            fill_rect(28, 120, SCREEN_W - 56, 10, bg_col);
            for (int i = 0; i < 4; i++) {
                char buf[8]; buf[0] = (i == slot_bet_idx) ? '>' : ' '; buf[1] = ' ';
                int v = bets[i], p = 2;
                if (v >= 10) { buf[p++] = '1'; buf[p++] = '0'; } else buf[p++] = (char)('0' + v);
                buf[p] = '\0';
                draw_text_5x7(36 + i * 44, 120, buf, 1, i == slot_bet_idx ? RGB15(31, 31, 20) : RGB15(18, 20, 22));
            }
            last_slot_bet = slot_bet_idx;
        }
    } else if (slot_phase == 1) {
        if (last_slot_phase != 1) {
            fill_rect(20, 104, SCREEN_W - 40, 44, bg_col);
            draw_text_5x7((SCREEN_W - 11 * 6) / 2, 120, "SPINNING...", 1, RGB15(4, 30, 31));
        }
    } else {
        if (last_slot_phase != 2) {
            fill_rect(20, 104, SCREEN_W - 40, 44, bg_col);
            if (slot_won_amt > 0) {
                draw_text_5x7((SCREEN_W - 8 * 6) / 2, 112, "YOU WIN!", 1, RGB15(8, 31, 18));
                /* show payout amount */
                {
                    char wbuf[16];
                    int p = 0; const char *pre = "+";
                    while (pre[p]) { wbuf[p] = pre[p]; p++; }
                    int amt = slot_won_amt;
                    if (amt >= 100) { wbuf[p++] = (char)('0' + amt / 100); amt %= 100; wbuf[p++] = (char)('0' + amt / 10); wbuf[p++] = (char)('0' + amt % 10); }
                    else if (amt >= 10) { wbuf[p++] = (char)('0' + amt / 10); wbuf[p++] = (char)('0' + amt % 10); }
                    else wbuf[p++] = (char)('0' + amt);
                    wbuf[p] = 0;
                    draw_text_5x7((SCREEN_W - p * 6) / 2, 124, wbuf, 1, RGB15(8, 31, 18));
                }
            } else {
                draw_text_5x7((SCREEN_W - 9 * 6) / 2, 112, "TRY AGAIN", 1, RGB15(31, 10, 12));
            }
            draw_text_5x7((SCREEN_W - 15 * 6) / 2, 138, "A SPIN   B BACK", 1, RGB15(18, 22, 31));
        }
    }
    last_slot_phase = slot_phase;
}

/* === RETRO SCREENSAVER CALCULATOR (SELECT to summon / dismiss) === */
static int calc_open = 0;
static int calc_cursor = 12;
static int calc_prev_cursor = -1;
static int calc_full_redraw = 1;
static int32_t calc_acc = 0;
static int32_t calc_entry = 0;
static char calc_op = 0;
static int calc_new_entry = 1;
static int calc_err = 0;
static int calc_dirty = 1;

static const char *calc_labels[20] = {
    "C", "CE", "%", "/",
    "7", "8",  "9", "X",
    "4", "5",  "6", "-",
    "1", "2",  "3", "+",
    "0", ".",  "=", "<"
};

static void calc_reset_all(void) {
    calc_acc = 0; calc_entry = 0; calc_op = 0;
    calc_new_entry = 1; calc_err = 0; calc_dirty = 1;
}

static void calc_apply_op(void) {
    if (calc_err) return;
    if (calc_op == '+') calc_acc = calc_acc + calc_entry;
    else if (calc_op == '-') calc_acc = calc_acc - calc_entry;
    else if (calc_op == 'X') calc_acc = calc_acc * calc_entry;
    else if (calc_op == '/') {
        if (calc_entry == 0) { calc_err = 1; return; }
        calc_acc = idiv_s32(calc_acc, calc_entry);
    } else if (calc_op == '%') {
        if (calc_entry == 0) { calc_err = 1; return; }
        int32_t q = idiv_s32(calc_acc, calc_entry);
        calc_acc = calc_acc - q * calc_entry;
    } else {
        calc_acc = calc_entry;
    }
    if (calc_acc > 99999999) calc_acc = 99999999;
    if (calc_acc < -9999999) calc_acc = -9999999;
}

static void calc_format_val(int32_t v, char out[12]) {
    if (calc_err) { out[0]='E'; out[1]='R'; out[2]='R'; out[3]='\0'; return; }
    int pos = 0;
    uint32_t mag;
    if (v < 0) { out[pos++] = '-'; mag = (uint32_t)(-(v + 1)) + 1u; }
    else mag = (uint32_t)v;
    char tmp[12]; int t = 0;
    if (mag == 0) tmp[t++] = '0';
    else while (mag > 0 && t < 9) { tmp[t++] = (char)('0' + umod_u32(mag, 10u)); mag = udiv_u32(mag, 10u); }
    while (t > 0) out[pos++] = tmp[--t];
    out[pos] = '\0';
}

static void calc_press_btn(int idx) {
    if (idx < 0 || idx >= 20) return;
    const char *lbl = calc_labels[idx];
    if (lbl[0] == 'C' && lbl[1] == '\0') { calc_reset_all(); return; }
    if (lbl[0] == 'C' && lbl[1] == 'E') { calc_entry = 0; calc_err = 0; calc_new_entry = 1; calc_dirty = 1; return; }
    if (lbl[0] == '<') {
        if (!calc_err) calc_entry = idiv_s32(calc_entry, 10);
        calc_dirty = 1; return;
    }
    if (lbl[0] >= '0' && lbl[0] <= '9') {
        int d = lbl[0] - '0';
        if (calc_err) calc_reset_all();
        if (calc_new_entry) { calc_entry = d; calc_new_entry = 0; }
        else if (calc_entry < 9999999 && calc_entry > -999999) {
            calc_entry = calc_entry * 10 + ((calc_entry < 0) ? -d : d);
        }
        calc_dirty = 1; return;
    }
    if (lbl[0] == '.') { calc_dirty = 1; return; }
    if (lbl[0] == '=') {
        if (calc_op != 0) {
            calc_apply_op();
            calc_entry = calc_acc;
            calc_op = 0;
            calc_new_entry = 1;
        }
        calc_dirty = 1; return;
    }
    /* Operator: + - X / % */
    if (!calc_new_entry && calc_op != 0) {
        calc_apply_op();
    } else if (calc_op == 0) {
        calc_acc = calc_entry;
    }
    calc_op = lbl[0];
    calc_new_entry = 1;
    calc_dirty = 1;
}

static void draw_filled_circle(int cx, int cy, int r, uint16_t col) {
    int r2 = r * r;
    for (int dy = -r; dy <= r; dy++) {
        int py = cy + dy; if (py < 0 || py >= SCREEN_H) continue;
        for (int dx = -r; dx <= r; dx++) {
            int px = cx + dx; if (px < 0 || px >= SCREEN_W) continue;
            if (dx * dx + dy * dy <= r2) VRAM[py * SCREEN_W + px] = col;
        }
    }
}

static void draw_calc_button(int idx, int is_sel) {
    uint16_t c_yellow = RGB15(31, 28, 6);
    uint16_t c_yel_hi = RGB15(31, 31, 20);
    uint16_t c_yel_lo = RGB15(22, 18, 2);
    uint16_t c_white  = 0x7FFF;
    int body_x = 56, body_y = 6;
    int gx0 = body_x + 12, gy0 = body_y + 52;
    int bw = 24, bh = 14, gapx = 3, gapy = 2;
    int r = idx / 4, c = idx % 4;
    int bx = gx0 + c * (bw + gapx);
    int by = gy0 + r * (bh + gapy);
    uint16_t fill = is_sel ? c_yel_hi : c_yellow;
    fill_rect(bx + 2, by, bw - 4, bh, fill);
    fill_rect(bx, by + 2, bw, bh - 4, fill);
    draw_rect_outline(bx + 1, by + 1, bw - 2, bh - 2, is_sel ? c_white : c_yel_lo);
    const char *lbl = calc_labels[idx];
    int llen = 0; while (lbl[llen] != '\0') llen++;
    int lx = bx + (bw - llen * 6 + 1) / 2;
    int ly = by + 4;
    draw_text_5x7(lx, ly, lbl, 1, RGB15(2, 2, 2));
}
static void draw_calc_lcd(void) {
    uint16_t c_lcd = RGB15(19, 25, 17);
    uint16_t c_lcd_rim = RGB15(9, 13, 9);
    uint16_t c_lcd_txt = RGB15(1, 3, 2);
    int body_x = 56, body_y = 6, body_w = 128;
    int lcd_x = body_x + 12, lcd_y = body_y + 18, lcd_w = body_w - 24, lcd_h = 26;
    fill_rect(lcd_x, lcd_y, lcd_w, lcd_h, c_lcd);
    draw_rect_outline(lcd_x, lcd_y, lcd_w, lcd_h, c_lcd_rim);
    if (calc_op != 0 && !calc_err) {
        char opbuf[2] = { calc_op, '\0' };
        draw_text_5x7(lcd_x + 3, lcd_y + 3, opbuf, 1, c_lcd_txt);
    }
    char numbuf[12];
    int32_t show_val = calc_new_entry ? calc_acc : calc_entry;
    calc_format_val(show_val, numbuf);
    int nlen = 0; while (numbuf[nlen] != '\0') nlen++;
    int sc = (nlen <= 8) ? 2 : 1;
    int tw = nlen * 6 * sc - sc;
    int tx = lcd_x + lcd_w - 4 - tw;
    int ty = (sc == 2) ? (lcd_y + 6) : (lcd_y + 9);
    draw_text_5x7(tx, ty, numbuf, sc, c_lcd_txt);
}


static int widget_menu_sel = 0;
static int widget_menu_page = 0; /* 0 = root, 1 = screensavers, 2 = widgets */
static int widget_menu_count(void) {
    if (widget_menu_page == 1) return 7;
    if (widget_menu_page == 2) return 8;
    return 2;
}
/* What the widget menu last painted, so navigation can repaint only
 * what changed. It used to clear the whole screen and redraw everything
 * on every button move; the clear spilled past VBlank into scanout, so
 * the UI flashed black between buttons. Full clear now happens only
 * when the menu is first entered (widget_menu_on_screen cleared by the
 * transitions that leave it for title/calc/slideshow). */
static int widget_menu_on_screen = 0;
static int widget_menu_drawn_page = -1;
static int widget_menu_drawn_sel = -1;
static int widget_menu_scroll = 0;
static int widget_menu_drawn_scroll = -1;
static void draw_widget_menu_row(int i, int sel, const char *label,
                                 int row_step, int start_y, int box_h) {
    uint16_t cyan = RGB15(4,30,31), gold = RGB15(31,26,6);
    int y = start_y + i * row_step;
    int is_sel = (i == sel);
    fill_rect(34, y - 2, SCREEN_W - 68, box_h, is_sel ? RGB15(2, 10, 16) : RGB15(1, 2, 4));
    draw_rect_outline(34, y - 2, SCREEN_W - 68, box_h, is_sel ? cyan : RGB15(2, 10, 14));
    draw_text_5x7(48, y + 1, label, 1, is_sel ? RGB15(31,31,24) : RGB15(22,26,30));
    if (is_sel) draw_text_5x7(38, y + 1, ">", 1, gold);
}

/* === WIDGET: MAGIC 8 BALL (165 hilarious responses) === */
static const char *const k_m8_responses[] = {
    "YES ABSOLUTELY",
    "NO WAY JOSE",
    "ASK YOUR MOM",
    "MAYBE TOMORROW",
    "DEFINITELY YES",
    "HAHA NO CHANCE",
    "SKILLS ISSUE",
    "GG EZ YES",
    "ERROR 404 NO",
    "BLAME THE RNG",
    "OH FOR SURE",
    "DONT COUNT ON",
    "MY CAT SAID YES",
    "NICE TRY BUD",
    "SHAKE HARDER",
    "TOO TIRED ASK",
    "BIG FAT NOPE",
    "100% LEGIT YES",
    "CERTIFIED MAYBE",
    "BET ON IT",
    "SELL YOUR DECK",
    "TOPDECK ENERGY",
    "YES IN OHIO",
    "NOT ON A MONDAY",
    "CONSULT A WIZ",
    "VERY DOUBTFUL",
    "SURE WHY NOT",
    "I AM A BALL",
    "ASK AFTER PIZZA",
    "NO MUSHROOMS",
    "BIG BRAIN YES",
    "OUT TO LUNCH",
    "TRY AGAIN L8R",
    "STARS SAY YES",
    "STARS SAY NO",
    "OUTLOOK CRINGE",
    "SIGNS POINT UP",
    "SIGNS SAY RUN",
    "TRUST THE CUBE",
    "TOTALLY RAD YES",
    "YEAH... NO.",
    "BRO REALLY",
    "COULD BE WORSE",
    "IT IS CERTAIN",
    "REPLY HAZY AF",
    "FLIP A COIN",
    "ASK DOOR DASH",
    "FULL SEND YES",
    "ABORT MISSION",
    "WHOA EASY THERE",
    "YUPPERS!",
    "NOPERS!",
    "PROBABLY IDK",
    "42 IS ANSWER",
    "NEEDS MORE MANA",
    "BUFF YOUR LUCK",
    "NERF THAT IDEA",
    "CRIT FAIL NO",
    "NAT 20 YES!",
    "MAGIC SAYS YES",
    /* 105 new responses */
    "YES CAPTAIN",
    "NOPE NOT TODAY",
    "PURE VIBES YES",
    "HARD PASS BRO",
    "WAIT FOR DLC",
    "RNGESUS SAYS NO",
    "RNGESUS APPROVES",
    "BETTER ASK CHAT",
    "BIG YIKES NO",
    "SLAM DUNK YES",
    "OUT OF MANA NO",
    "HOLD THAT L",
    "TAKE THE W YES",
    "CHECK THE WIKI",
    "PATCH NOTES NO",
    "HOTFIX SAYS YES",
    "LMAO NOPE",
    "FOR REAL YES",
    "SUSPECT AT BEST",
    "MEGA YES!",
    "ULTRA NO!",
    "HYPER MAYBE",
    "NO CAP YES",
    "BIG CAP NO",
    "READ THE ROOM",
    "PRESS F NO",
    "GO TOUCH GRASS",
    "GG GO NEXT",
    "YES MY DUDE",
    "NAH FAM",
    "IT IS SO",
    "WITHOUT A DOUBT",
    "OUTLOOK FIRE",
    "OUTLOOK TRASH",
    "HIGHKEY YES",
    "LOWKEY NO",
    "PROBABLY YES",
    "PROBABLY NOT",
    "TOO EARLY TO SAY",
    "TOO LATE FOR NO",
    "DREAM BIG YES",
    "WAKE UP NO",
    "COIN SAYS YES",
    "DICE SAY NO",
    "ROLL FOR LUCK",
    "CRITICAL YES!",
    "FUMBLE NO!",
    "SAVE SCUM IT",
    "LAG SPIKE MAYBE",
    "PING TOO HIGH",
    "AFK RIGHT NOW",
    "BRB THINKING",
    "YES IN 4K",
    "NO IN 144P",
    "WELL DONE YES",
    "RAW NOPE",
    "EXTRA CHEESE YES",
    "HOLD THE ONIONS",
    "SPICY MAYBE",
    "COOL BEANS YES",
    "NO BEANS FOR U",
    "VIBE CHECK PASS",
    "VIBE CHECK FAIL",
    "YES ON GOD",
    "NO SHOT",
    "MAYBE LATER",
    "DO IT ALREADY",
    "ABORT ABORT",
    "SEND IT NOW",
    "NOT A CHANCE",
    "LOCKED IN YES",
    "COOKED NO",
    "LET HIM COOK",
    "CERTIFIED YES",
    "CERTIFIED NOPE",
    "UNLIKELY BUD",
    "COUNT ON IT",
    "FOGGY OUTLOOK",
    "CRYSTAL CLEAR",
    "ASK A FRIEND",
    "ASK YOUR DOG",
    "MEOW MEANS YES",
    "BARK MEANS NO",
    "COSMIC YES!",
    "VOID SAYS NO",
    "NEBULA MAYBE",
    "ORBIT LOCKED",
    "STARS ALIGNED",
    "PLANET RETRO NO",
    "PRISMATIC YES!",
    "SHINY YES!",
    "FOIL PULL NO",
    "RARE W YES",
    "COMMON L NO",
    "EPIC MAYBE",
    "LEGENDARY YES",
    "SPEEDRUN YES",
    "SOFTLOCK NO",
    "RESPAWN LATER",
    "1UP YES!",
    "GAME OVER NO",
    "PLAYER 1 YES",
    "LEVEL UP YES",
    "BOSS FIGHT NO",
    "LOOT DROP YES"
};
#define M8_RESP_COUNT ((int)(sizeof(k_m8_responses) / sizeof(k_m8_responses[0])))

static int m8_idx = -1;
static int m8_shake_frames = 0;
static int m8_anim_tick = 0;
static int m8_is_infinity = 0;
static int m8_is_beautiful = 0;
static int m8_shell_drawn = 0;
static int m8_prev_ox = 0, m8_prev_oy = 0;
static uint16_t btn_test_prev_keys = 0xFFFF;
static int btn_test_shell_drawn = 0;

/* Offscreen buffer for flicker-free Magic 8-Ball fluid window (53x53) */
#define M8_WIN_IR 26
#define M8_WIN_SZ (M8_WIN_IR * 2 + 1)
EWRAM_BSS static uint16_t m8_win_buf[M8_WIN_SZ * M8_WIN_SZ];

static const uint16_t k_m8_prism_cols[8] = {
    RGB15(31, 6, 12), RGB15(31, 18, 4), RGB15(31, 31, 6),
    RGB15(8, 31, 14), RGB15(4, 30, 31), RGB15(10, 14, 31),
    RGB15(24, 8, 31), RGB15(31, 10, 26)
};

static int m8_response_yes_no(const char *txt) {
    /* Returns 1 if txt contains word YES, -1 if word NO, 0 otherwise */
    if (!txt) return 0;
    for (int i = 0; txt[i] != '\0'; i++) {
        int at_start = (i == 0 || txt[i - 1] == ' ' || txt[i - 1] == '.');
        if (at_start && txt[i] == 'Y' && txt[i + 1] == 'E' && txt[i + 2] == 'S') {
            char next = txt[i + 3];
            if (next == '\0' || next == ' ' || next == '!' || next == '.' || next == '?') return 1;
        }
        if (at_start && txt[i] == 'N' && txt[i + 1] == 'O') {
            char next = txt[i + 2];
            if (next == '\0' || next == ' ' || next == '!' || next == '.' || next == '?') return -1;
        }
    }
    return 0;
}

static void m8_buf_put(int x, int y, uint16_t col) {
    if (x >= 0 && x < M8_WIN_SZ && y >= 0 && y < M8_WIN_SZ)
        m8_win_buf[y * M8_WIN_SZ + x] = col;
}

static void m8_buf_text_5x7(int x, int y, const char *str, uint16_t color) {
    int cx = x;
    for (int i = 0; str[i] != '\0'; i++) {
        const uint8_t *rows = glyph_5x7(str[i]);
        for (int r = 0; r < 7; r++) {
            uint8_t bits = rows[r];
            for (int c = 0; c < 5; c++) {
                if (bits & (1 << (4 - c)))
                    m8_buf_put(cx + c, y + r, color);
            }
        }
        cx += 6;
    }
}

static void m8_buf_draw_infinity(int cx, int cy, uint16_t col) {
    static const char *const spr[7] = {
        ".###.....###.",
        "#...#...#...#",
        "#....#.#....#",
        "#.....#.....#",
        "#....#.#....#",
        "#...#...#...#",
        ".###.....###."
    };
    int ox = cx - 6, oy = cy - 3;
    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 13; c++) {
            if (spr[r][c] == '#')
                m8_buf_put(ox + c, oy + r, col);
        }
    }
}

static void m8_buf_draw_heart(int cx, int cy, uint16_t col, uint16_t hi) {
    static const char *const spr[7] = {
        ".##.##.",
        "#o#####",
        "#######",
        "#######",
        ".#####.",
        "..###..",
        "...#..."
    };
    int ox = cx - 3, oy = cy - 3;
    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {
            char ch = spr[r][c];
            if (ch == '.') continue;
            m8_buf_put(ox + c, oy + r, (ch == 'o') ? hi : col);
        }
    }
}

static void draw_magic8_triangle_window(int cx, int cy) {
    uint16_t ball_dark = RGB15(2, 2, 4);
    uint16_t tri_bg = RGB15(1, 3, 14);
    uint16_t tri_rim = m8_is_beautiful ? k_m8_prism_cols[(m8_anim_tick >> 2) & 7] : RGB15(4, 24, 31);
    uint16_t tri_fill = RGB15(2, 14, 22);
    uint16_t tri_edge = RGB15(6, 31, 31);
    int ir = M8_WIN_IR;

    /* 1. Render fluid window background + rim into offscreen buffer */
    for (int dy = -ir; dy <= ir; dy++) {
        int by = dy + ir;
        int row_off = by * M8_WIN_SZ;
        for (int dx = -ir; dx <= ir; dx++) {
            int d2 = dx * dx + dy * dy;
            uint16_t col;
            if (d2 > ir * ir) {
                col = ball_dark;
            } else if (d2 >= (ir - 2) * (ir - 2)) {
                col = m8_is_beautiful ? k_m8_prism_cols[((m8_anim_tick >> 2) + dx + dy) & 7] : tri_rim;
            } else {
                col = tri_bg;
            }
            m8_win_buf[row_off + dx + ir] = col;
        }
    }

    /* 2. Floating triangle coordinates (local to buffer center ir, ir) */
    static const int8_t bob_y[8] = { 0, -1, -2, -1, 0, 1, 2, 1 };
    static const int8_t bob_x[8] = { 0, 1, 0, -1, 0, -1, 0, 1 };
    int tcx = ir + bob_x[(m8_anim_tick >> 3) & 7];
    int tcy = ir + bob_y[(m8_anim_tick >> 3) & 7];

    int top_y = tcy - 10;
    int tri_h = 24;
    for (int row = 0; row <= tri_h; row++) {
        int half_w = 17 - (row * 17) / tri_h;
        int by = top_y + row;
        if (by < 0 || by >= M8_WIN_SZ) continue;
        for (int dx = -half_w; dx <= half_w; dx++) {
            int bx = tcx + dx;
            if (bx < 0 || bx >= M8_WIN_SZ) continue;
            int is_edge = (row <= 1 || row >= tri_h - 1 || dx <= -half_w + 1 || dx >= half_w - 1);
            if (m8_is_beautiful) {
                uint16_t pcol = k_m8_prism_cols[((m8_anim_tick >> 2) + row + dx) & 7];
                m8_win_buf[by * M8_WIN_SZ + bx] = is_edge ? RGB15(31, 31, 31) : pcol;
            } else {
                m8_win_buf[by * M8_WIN_SZ + bx] = is_edge ? tri_edge : tri_fill;
            }
        }
    }

    /* 3. Prismatic sparkle particles around the triangle when 1% beautiful mode triggers */
    if (m8_is_beautiful) {
        static const int8_t sp_x[12] = { -16, 15, -19, 18, -11, 10, -5, 4, -14, 14, 0, -8 };
        static const int8_t sp_y[12] = { -14, -13, -4, -3, 14, 13, 18, 17, 5, 6, -18, 19 };
        for (int s = 0; s < 12; s++) {
            if (((m8_anim_tick >> 2) + s) & 1) {
                int sx = ir + sp_x[s];
                int sy = ir + sp_y[s];
                uint16_t scol = ((m8_anim_tick + s) & 3) ? k_m8_prism_cols[((m8_anim_tick >> 1) + s) & 7] : RGB15(31, 31, 31);
                m8_buf_put(sx, sy, scol);
                m8_buf_put(sx - 1, sy, scol);
                m8_buf_put(sx + 1, sy, scol);
                m8_buf_put(sx, sy - 1, scol);
                m8_buf_put(sx, sy + 1, scol);
            }
        }
        m8_buf_draw_heart(tcx, tcy - 2, RGB15(31, 31, 31), RGB15(31, 20, 28));
    } else if (m8_is_infinity) {
        m8_buf_draw_infinity(tcx, tcy - 2, RGB15(31, 28, 8));
    } else if (m8_idx >= 0 && m8_idx < M8_RESP_COUNT) {
        int yn = m8_response_yes_no(k_m8_responses[m8_idx]);
        if (yn == 1) {
            m8_buf_text_5x7(tcx - 8, tcy - 6, "YES", RGB15(31, 31, 31));
        } else if (yn == -1) {
            m8_buf_text_5x7(tcx - 5, tcy - 6, "NO", RGB15(31, 31, 31));
        } else {
            m8_buf_text_5x7(tcx - 8, tcy - 6, "IDK", RGB15(31, 31, 31));
        }
    }

    /* 4. Single atomic row-by-row blit into VRAM (zero flicker!) */
    int x0 = cx - ir;
    int y0 = cy - ir;
    for (int r = 0; r < M8_WIN_SZ; r++) {
        int py = y0 + r;
        if (py < 0 || py >= SCREEN_H) continue;
        volatile uint16_t *dst = VRAM + py * SCREEN_W;
        const uint16_t *row_src = m8_win_buf + r * M8_WIN_SZ;
        for (int c = 0; c < M8_WIN_SZ; c++) {
            int px = x0 + c;
            if (px >= 0 && px < SCREEN_W) {
                int dx = c - ir, dy = r - ir;
                if (dx * dx + dy * dy <= ir * ir)
                    dst[px] = row_src[c];
            }
        }
    }
}

static void draw_magic8_ball_banner(int show_resp) {
    uint16_t bg = RGB15(0, 0, 1);
    uint16_t gold = RGB15(31, 26, 6);
    uint16_t tri_rim = RGB15(4, 24, 31);
    fill_rect(12, 20, SCREEN_W - 24, 16, bg);
    if (show_resp && (m8_is_beautiful || m8_is_infinity || (m8_idx >= 0 && m8_idx < M8_RESP_COUNT))) {
        const char *txt = m8_is_beautiful ? "YOU'RE BEAUTIFUL!" : (m8_is_infinity ? "INFINITY" : k_m8_responses[m8_idx]);
        int tlen = str_len_simple(txt);
        int tx = (SCREEN_W - tlen * 6) / 2;
        uint16_t border_col = m8_is_beautiful ? k_m8_prism_cols[(m8_anim_tick >> 2) & 7] : (m8_is_infinity ? gold : tri_rim);
        uint16_t text_col = m8_is_beautiful ? k_m8_prism_cols[((m8_anim_tick >> 2) + 3) & 7] : (m8_is_infinity ? gold : RGB15(24, 31, 31));
        fill_rect(tx - 4, 22, tlen * 6 + 8, 12, RGB15(1, 3, 8));
        draw_rect_outline(tx - 4, 22, tlen * 6 + 8, 12, border_col);
        draw_text_5x7(tx, 24, txt, 1, text_col);
    }
}

static void draw_magic8_ball(int shake_ox, int shake_oy, int show_resp) {
    uint16_t bg = RGB15(0, 0, 1);
    uint16_t cyan = RGB15(4, 30, 31);
    uint16_t gold = RGB15(31, 26, 6);
    uint16_t ball_dark = RGB15(2, 2, 4);
    uint16_t ball_rim = RGB15(8, 8, 12);
    uint16_t ball_hi = RGB15(16, 16, 22);

    int base_cx = SCREEN_W / 2;
    int base_cy = 88;
    int cx = base_cx + shake_ox;
    int cy = base_cy + shake_oy;
    int r = 44;

    if (!m8_shell_drawn) {
        clear_vram_fast(bg);
        draw_rect_outline(8, 4, SCREEN_W - 16, SCREEN_H - 12, cyan);
        draw_text_5x7((SCREEN_W - 12 * 6) / 2, 9, "MAGIC 8 BALL", 1, gold);
        draw_text_5x7((SCREEN_W - 15 * 6) / 2, 144, "A SHAKE  B BACK", 1, RGB15(18, 22, 31));
        m8_shell_drawn = 1;
        m8_prev_ox = shake_ox;
        m8_prev_oy = shake_oy;
    }

    draw_magic8_ball_banner(show_resp);

    /* Single-pass dirty-region update covering union of previous & new ball positions (ZERO flicker on shake!) */
    int old_cx = base_cx + m8_prev_ox;
    int old_cy = base_cy + m8_prev_oy;
    int x0 = (cx < old_cx ? cx : old_cx) - r - 1;
    int x1 = (cx > old_cx ? cx : old_cx) + r + 1;
    int y0 = (cy < old_cy ? cy : old_cy) - r - 1;
    int y1 = (cy > old_cy ? cy : old_cy) + r + 1;
    if (x0 < 0) x0 = 0;
    if (x1 >= SCREEN_W) x1 = SCREEN_W - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= SCREEN_H) y1 = SCREEN_H - 1;

    int ir_8 = 18;
    for (int py = y0; py <= y1; py++) {
        int dy = py - cy;
        volatile uint16_t *row_ptr = VRAM + py * SCREEN_W;
        for (int px = x0; px <= x1; px++) {
            int dx = px - cx;
            int d2 = dx * dx + dy * dy;
            uint16_t col;
            if (d2 > r * r) {
                col = bg;
            } else if (!show_resp && d2 <= ir_8 * ir_8) {
                col = RGB15(29, 29, 30);
            } else if (d2 >= (r - 2) * (r - 2)) {
                col = ball_rim;
            } else if (dx + dy < -34 && dx < -8 && dy < -8) {
                col = ball_hi;
            } else {
                col = ball_dark;
            }
            row_ptr[px] = col;
        }
    }

    m8_prev_ox = shake_ox;
    m8_prev_oy = shake_oy;

    if (!show_resp) {
        draw_text_5x7(cx - 5, cy - 7, "8", 2, RGB15(1, 1, 2));
    } else {
        draw_magic8_triangle_window(cx, cy);
    }
}

/* === WIDGET: BUTTON TESTER (Purple GBA - flicker-free) === */
static void draw_button_tester_screen(uint16_t keys) {
    uint16_t bg        = RGB15(0, 0, 1);
    uint16_t gba_body  = RGB15(12, 5, 22);
    uint16_t gba_hi    = RGB15(18, 9, 28);
    uint16_t gba_lo    = RGB15(7, 2, 14);
    uint16_t gba_edge  = RGB15(21, 12, 31);
    uint16_t bezel     = RGB15(2, 2, 4);
    uint16_t lcd_bg    = RGB15(0, 0, 2);
    uint16_t btn_off   = RGB15(11, 11, 14);
    uint16_t btn_rim   = RGB15(6, 6, 8);
    uint16_t btn_on    = RGB15(31, 30, 14);
    uint16_t btn_on_hi = RGB15(6, 31, 31);

    int gx = 16, gy = 26, gw = 208, gh = 104;

    if (!btn_test_shell_drawn) {
        clear_vram_fast(bg);
        draw_rect_outline(6, 4, SCREEN_W - 12, SCREEN_H - 8, RGB15(16, 8, 28));
        draw_text_5x7((SCREEN_W - 13 * 6) / 2, 10, "BUTTON TESTER", 1, RGB15(24, 16, 31));

        /* Purple GBA shell */
        fill_rect(gx + 6, gy, gw - 12, gh, gba_body);
        fill_rect(gx, gy + 6, gw, gh - 12, gba_body);
        fill_rect(gx + 2, gy + 2, gw - 4, gh - 4, gba_body);
        fill_rect(gx + 8, gy + 1, gw - 16, 3, gba_hi);
        fill_rect(gx + 8, gy + gh - 4, gw - 16, 3, gba_lo);
        draw_rect_outline(gx + 6, gy, gw - 12, gh, gba_edge);
        draw_rect_outline(gx, gy + 6, gw, gh - 12, gba_lo);

        /* Center black bezel + LCD screen */
        int sx = gx + 54, sy = gy + 12, sw = 100, sh = 74;
        fill_rect(sx - 4, sy - 4, sw + 8, sh + 8, bezel);
        draw_rect_outline(sx - 4, sy - 4, sw + 8, sh + 8, RGB15(8, 8, 12));
        fill_rect(sx, sy, sw, sh, lcd_bg);

        /* Still image of the main title name inside the GBA screen */
        draw_text_5x7(sx + (sw - 6 * 12) / 2, sy + 20, "COZMIC", 2, RGB15(4, 31, 31));
        draw_text_5x7(sx + (sw - 11 * 6) / 2, sy + 44, "COLLECTIONS", 1, RGB15(31, 10, 31));

        /* Exit instruction */
        draw_text_5x7((SCREEN_W - 22 * 6) / 2, 142, "START / SELECT TO EXIT", 1, RGB15(18, 22, 31));
        btn_test_shell_drawn = 1;
    }

    /* L and R shoulder buttons (erase small shoulder band only, no full-screen clear) */
    int l_on = (keys & KEY_L) != 0;
    int r_on = (keys & KEY_R) != 0;
    int ly = gy - 7 + (l_on ? 2 : 0);
    int ry = gy - 7 + (r_on ? 2 : 0);
    fill_rect(gx + 10, gy - 7, 36, 11, bg);
    fill_rect(gx + 10, ly, 36, 9, l_on ? btn_on_hi : btn_off);
    draw_rect_outline(gx + 10, ly, 36, 9, l_on ? RGB15(31, 31, 31) : btn_rim);
    draw_text_5x7(gx + 25, ly + 1, "L", 1, l_on ? RGB15(0, 0, 0) : RGB15(24, 24, 28));

    fill_rect(gx + gw - 46, gy - 7, 36, 11, bg);
    fill_rect(gx + gw - 46, ry, 36, 9, r_on ? btn_on_hi : btn_off);
    draw_rect_outline(gx + gw - 46, ry, 36, 9, r_on ? RGB15(31, 31, 31) : btn_rim);
    draw_text_5x7(gx + gw - 31, ry + 1, "R", 1, r_on ? RGB15(0, 0, 0) : RGB15(24, 24, 28));

    /* D-Pad (Left side) */
    int dx = gx + 26, dy = gy + 44;
    int u_on = (keys & KEY_UP) != 0;
    int d_on = (keys & KEY_DOWN) != 0;
    int lt_on = (keys & KEY_LEFT) != 0;
    int rt_on = (keys & KEY_RIGHT) != 0;
    fill_rect(dx - 17, dy - 17, 35, 35, gba_body);
    fill_rect(dx - 5, dy - 5, 10, 10, btn_off);
    fill_rect(dx - 5, dy - 16 + (u_on ? 1 : 0), 10, 12, u_on ? btn_on : btn_off);
    draw_rect_outline(dx - 5, dy - 16 + (u_on ? 1 : 0), 10, 12, u_on ? RGB15(31, 31, 31) : btn_rim);
    fill_rect(dx - 5, dy + 4 + (d_on ? 1 : 0), 10, 12, d_on ? btn_on : btn_off);
    draw_rect_outline(dx - 5, dy + 4 + (d_on ? 1 : 0), 10, 12, d_on ? RGB15(31, 31, 31) : btn_rim);
    fill_rect(dx - 16 + (lt_on ? 1 : 0), dy - 5, 12, 10, lt_on ? btn_on : btn_off);
    draw_rect_outline(dx - 16 + (lt_on ? 1 : 0), dy - 5, 12, 10, lt_on ? RGB15(31, 31, 31) : btn_rim);
    fill_rect(dx + 4 + (rt_on ? 1 : 0), dy - 5, 12, 10, rt_on ? btn_on : btn_off);
    draw_rect_outline(dx + 4 + (rt_on ? 1 : 0), dy - 5, 12, 10, rt_on ? RGB15(31, 31, 31) : btn_rim);

    /* START and SELECT small buttons */
    int st_on = (keys & KEY_START) != 0;
    int sl_on = (keys & KEY_SELECT) != 0;
    fill_rect(gx + 16, gy + 74, 18, 7, gba_body);
    fill_rect(gx + 16, gy + 74 + (st_on ? 1 : 0), 18, 6, st_on ? btn_on : btn_off);
    draw_rect_outline(gx + 16, gy + 74 + (st_on ? 1 : 0), 18, 6, st_on ? RGB15(31, 31, 31) : btn_rim);
    draw_text_5x7(gx + 10, gy + 83, "ST", 1, st_on ? btn_on : RGB15(20, 16, 26));

    fill_rect(gx + 16, gy + 92, 18, 7, gba_body);
    fill_rect(gx + 16, gy + 92 + (sl_on ? 1 : 0), 18, 6, sl_on ? btn_on : btn_off);
    draw_rect_outline(gx + 16, gy + 92 + (sl_on ? 1 : 0), 18, 6, sl_on ? RGB15(31, 31, 31) : btn_rim);
    draw_text_5x7(gx + 36, gy + 91, "SL", 1, sl_on ? btn_on : RGB15(20, 16, 26));

    /* A and B face buttons (right side) */
    int a_on = (keys & KEY_A) != 0;
    int b_on = (keys & KEY_B) != 0;
    int bx = gx + gw - 36, by = gy + 50 + (b_on ? 2 : 0);
    int ax = gx + gw - 18, ay = gy + 42 + (a_on ? 2 : 0);
    fill_rect(bx - 7, gy + 43, 14, 16, gba_body);
    fill_rect(bx - 7, by - 7, 14, 14, b_on ? RGB15(31, 10, 14) : btn_off);
    draw_rect_outline(bx - 7, by - 7, 14, 14, b_on ? RGB15(31, 31, 31) : btn_rim);
    draw_text_5x7(bx - 2, by - 3, "B", 1, b_on ? RGB15(31, 31, 31) : RGB15(24, 24, 28));

    fill_rect(ax - 7, gy + 35, 14, 16, gba_body);
    fill_rect(ax - 7, ay - 7, 14, 14, a_on ? RGB15(8, 31, 18) : btn_off);
    draw_rect_outline(ax - 7, ay - 7, 14, 14, a_on ? RGB15(31, 31, 31) : btn_rim);
    draw_text_5x7(ax - 2, ay - 3, "A", 1, a_on ? RGB15(0, 0, 0) : RGB15(24, 24, 28));
}


/* === WIDGET: METRONOME === */
static int metro_bpm = 120;
static int metro_running = 0;
static int metro_tick_acc = 0;   /* frames until next beat */
static int metro_flash = 0;      /* frames remaining of visual flash */
static int metro_drawn = 0;
static int metro_beat_count = 0;

static void metro_calc_interval(void) {
    /* frames per beat at ~60 fps: 3600 / bpm */
    if (metro_bpm < 30) metro_bpm = 30;
    if (metro_bpm > 300) metro_bpm = 300;
}

static void draw_metronome(void) {
    uint16_t bg = RGB15(0, 0, 1);
    uint16_t cyan = RGB15(4, 30, 31);
    uint16_t gold = RGB15(31, 26, 6);
    uint16_t dim = RGB15(2, 10, 14);
    clear_vram_fast(bg);
    draw_rect_outline(16, 10, SCREEN_W - 32, SCREEN_H - 20, cyan);
    draw_text_5x7((SCREEN_W - 9 * 6) / 2, 18, "METRONOME", 1, gold);

    /* Big BPM number */
    {
        char buf[8];
        int v = metro_bpm;
        int p = 0;
        if (v >= 100) { buf[p++] = (char)('0' + v / 100); v %= 100; buf[p++] = (char)('0' + v / 10); buf[p++] = (char)('0' + v % 10); }
        else if (v >= 10) { buf[p++] = (char)('0' + v / 10); buf[p++] = (char)('0' + v % 10); }
        else { buf[p++] = (char)('0' + v); }
        buf[p] = 0;
        int tw = p * 12 - 2;
        draw_text_5x7((SCREEN_W - tw) / 2, 48, buf, 2, RGB15(31, 31, 28));
        draw_text_5x7((SCREEN_W - 3 * 6) / 2, 70, "BPM", 1, cyan);
    }

    /* Status */
    if (metro_running) {
        draw_text_5x7((SCREEN_W - 7 * 6) / 2, 90, "RUNNING", 1, RGB15(6, 31, 12));
    } else {
        draw_text_5x7((SCREEN_W - 8 * 6) / 2, 90, "STOPPED", 1, RGB15(31, 10, 8));
    }

    /* Visual beat indicator (circle that flashes) */
    {
        int cx = SCREEN_W / 2, cy = 118;
        int r = metro_flash > 0 ? 14 : 10;
        uint16_t col = metro_flash > 0 ? RGB15(31, 28, 8) : dim;
        draw_filled_circle(cx, cy, r, col);
        if (metro_flash > 0) draw_filled_circle(cx, cy, 6, RGB15(31, 31, 24));
        else draw_filled_circle(cx, cy, 4, RGB15(8, 12, 16));
    }

    draw_text_5x7(20, 140, "A START/STOP", 1, RGB15(18, 22, 28));
    draw_text_5x7(140, 140, "<> BPM", 1, RGB15(18, 22, 28));
    draw_text_5x7((SCREEN_W - 6 * 6) / 2, 150, "B BACK", 1, cyan);
    metro_drawn = 1;
}

static void metro_tick(void) {
    if (!metro_running) {
        if (metro_flash > 0) {
            metro_flash--;
            if (metro_flash == 0 || (metro_flash & 1) == 0) {
                /* light update of indicator only */
                int cx = SCREEN_W / 2, cy = 118;
                uint16_t dim = RGB15(2, 10, 14);
                fill_rect(cx - 16, cy - 16, 32, 32, RGB15(0, 0, 1));
                draw_filled_circle(cx, cy, 10, dim);
                draw_filled_circle(cx, cy, 4, RGB15(8, 12, 16));
            }
        }
        return;
    }
    metro_tick_acc--;
    if (metro_tick_acc <= 0) {
        /* beat */
        metro_beat_count++;
        metro_flash = 8;
        /* interval = 3600 / bpm  (approx frames at 60Hz) */
        int interval = (int)udiv_u32(3600u, (uint32_t)metro_bpm);
        if (interval < 4) interval = 4;
        metro_tick_acc = interval;
        /* flash redraw */
        {
            int cx = SCREEN_W / 2, cy = 118;
            fill_rect(cx - 16, cy - 16, 32, 32, RGB15(0, 0, 1));
            draw_filled_circle(cx, cy, 14, RGB15(31, 28, 8));
            draw_filled_circle(cx, cy, 6, RGB15(31, 31, 24));
        }
    } else if (metro_flash > 0) {
        metro_flash--;
        if (metro_flash == 0) {
            int cx = SCREEN_W / 2, cy = 118;
            uint16_t dim = RGB15(2, 10, 14);
            fill_rect(cx - 16, cy - 16, 32, 32, RGB15(0, 0, 1));
            draw_filled_circle(cx, cy, 10, dim);
            draw_filled_circle(cx, cy, 4, RGB15(8, 12, 16));
        }
    }
}

/* === WIDGET: BOOKCASE (100 cases x 100 tall books = 10000 books, 1000 pages) === */
static int bookcase_mode = 0; /* 0 = shelf view, 1 = open book */
static int bookcase_idx = 0;  /* 0..99 */
static int book_sel = 0;      /* 0..9999 global */
static int book_page = 0;     /* 0..999 */
static int book_cursor_x = 0; /* 0..19 */
static int book_cursor_y = 0; /* 0..4 */
static int book_drawn = 0;
static int book_hold_l = 0;   /* frames holding L/LEFT while reading */
static int book_hold_r = 0;   /* frames holding R/RIGHT while reading */
static int book_blink_frames = 0; /* intentional blink on case switch / open-close */

#define BOOK_CASE_COUNT   100
#define BOOKS_PER_CASE    100
#define TOTAL_BOOKS      (BOOK_CASE_COUNT * BOOKS_PER_CASE)
#define BOOK_COLS         20
#define BOOK_ROWS         5
#define BOOK_W            7
#define BOOK_H            19
#define BOOK_GAPX         2
#define BOOK_GAPY         2
/* Centered, shrunk ~15%, resting just above bottom cyan frame */
#define BOOK_ORIGIN_X     ((SCREEN_W - (BOOK_COLS * (BOOK_W + BOOK_GAPX) - BOOK_GAPX)) / 2)
#define BOOK_ORIGIN_Y     42
#define BOOK_PAGES        1000
#define BOOK_HOLD_FRAMES  40   /* ~0.67s at 60fps before rapid page turn */

static uint16_t book_spine_color(int global_idx) {
    /* Fun deterministic prismatic-ish palette from book index */
    uint32_t h = (uint32_t)global_idx * 2654435761u;
    h ^= h >> 16;
    uint32_t r = 6 + ((h >> 0)  & 25u);
    uint32_t g = 4 + ((h >> 8)  & 25u);
    uint32_t b = 4 + ((h >> 16) & 25u);
    /* Bias toward rich leather / jewel tones */
    if ((h & 7u) == 0u) { r = 18 + (h & 7u); g = 6 + ((h >> 3) & 5u); b = 4; }
    else if ((h & 7u) == 1u) { r = 4; g = 8 + ((h >> 2) & 10u); b = 16 + (h & 7u); }
    else if ((h & 7u) == 2u) { r = 14 + (h & 7u); g = 4; b = 16 + ((h >> 4) & 7u); }
    else if ((h & 7u) == 3u) { r = 6; g = 14 + (h & 7u); b = 8; }
    if (r > 31u) r = 31u;
    if (g > 31u) g = 31u;
    if (b > 31u) b = 31u;
    return RGB15((int)r, (int)g, (int)b);
}

static __attribute__((unused)) void book_local_from_global(void) {
    int local = book_sel - bookcase_idx * BOOKS_PER_CASE;
    if (local < 0) local = 0;
    if (local >= BOOKS_PER_CASE) local = BOOKS_PER_CASE - 1;
    book_cursor_y = local / BOOK_COLS;
    book_cursor_x = local % BOOK_COLS;
}

static void book_global_from_cursor(void) {
    int local = book_cursor_y * BOOK_COLS + book_cursor_x;
    if (local < 0) local = 0;
    if (local >= BOOKS_PER_CASE) local = BOOKS_PER_CASE - 1;
    book_sel = bookcase_idx * BOOKS_PER_CASE + local;
}
static void book_redraw_selection(int old_x, int old_y, int new_x, int new_y) {
    /* Repaint only the two books whose selection state changed – no full clear, no blink */
    uint16_t gold = RGB15(31, 26, 6);
    for (int pass = 0; pass < 2; pass++) {
        int c = (pass == 0) ? old_x : new_x;
        int r = (pass == 0) ? old_y : new_y;
        if (c < 0 || r < 0) continue;
        int local = r * BOOK_COLS + c;
        int gidx = bookcase_idx * BOOKS_PER_CASE + local;
        int bx = BOOK_ORIGIN_X + c * (BOOK_W + BOOK_GAPX);
        int by = BOOK_ORIGIN_Y + r * (BOOK_H + BOOK_GAPY);
        uint16_t col = book_spine_color(gidx);
        int selected = (c == new_x && r == new_y);
        /* clear possible old outline margin */
        fill_rect(bx - 1, by - 1, BOOK_W + 2, BOOK_H + 2, RGB15(1, 1, 2));
        fill_rect(bx, by, BOOK_W, BOOK_H, col);
        fill_rect(bx + 1, by + 1, BOOK_W - 2, 1, scale_rgb15_pct(col, 140u));
        fill_rect(bx + 1, by + BOOK_H - 2, BOOK_W - 2, 1, dim_rgb15(col, 1));
        if (selected) {
            draw_rect_outline(bx - 1, by - 1, BOOK_W + 2, BOOK_H + 2, gold);
            draw_rect_outline(bx, by, BOOK_W, BOOK_H, RGB15(31, 31, 20));
        } else {
            draw_rect_outline(bx, by, BOOK_W, BOOK_H, dim_rgb15(col, 1));
        }
        fill_rect(bx + BOOK_W - 2, by + 2, 1, BOOK_H - 4, RGB15(28, 26, 22));
    }
}

static __attribute__((unused)) void draw_book_number(int x, int y, int n, uint16_t col) {
    char buf[8];
    int p = 0;
    if (n >= 1000) { buf[p++] = '1'; buf[p++] = '0'; buf[p++] = '0'; buf[p++] = '0'; }
    else {
        if (n >= 100) { buf[p++] = (char)('0' + n / 100); n %= 100; buf[p++] = (char)('0' + n / 10); buf[p++] = (char)('0' + n % 10); }
        else if (n >= 10) { buf[p++] = (char)('0' + n / 10); buf[p++] = (char)('0' + n % 10); }
        else { buf[p++] = (char)('0' + n); }
    }
    buf[p] = 0;
    draw_text_5x7(x, y, buf, 1, col);
}

static void draw_bookcase_shelf(void) {
    uint16_t bg = RGB15(1, 1, 2);
    uint16_t wood = RGB15(12, 7, 3);
    uint16_t wood_hi = RGB15(18, 11, 5);
    uint16_t wood_lo = RGB15(6, 3, 1);
    uint16_t cyan = RGB15(4, 30, 31);
    uint16_t gold = RGB15(31, 26, 6);
    /* Soft fill only the interior – never full-screen clear – prevents
     * visible blink when switching cases with L/R. Outer frame stays. */
    fill_rect(9, 9, SCREEN_W - 18, SCREEN_H - 18, bg);
    draw_rect_outline(8, 8, SCREEN_W - 16, SCREEN_H - 16, cyan);

    /* Title + case indicator */
    draw_text_5x7(14, 12, "BOOKCASE", 1, gold);
    {
        char tbuf[20];
        int cnum = bookcase_idx + 1;
        int p = 0;
        tbuf[p++]='C'; tbuf[p++]='A'; tbuf[p++]='S'; tbuf[p++]='E'; tbuf[p++]=' ';
        if (cnum >= 100) {
            tbuf[p++] = (char)('0' + cnum / 100); cnum %= 100;
            tbuf[p++] = (char)('0' + cnum / 10);
            tbuf[p++] = (char)('0' + cnum % 10);
        } else {
            tbuf[p++] = (char)('0' + cnum / 10);
            tbuf[p++] = (char)('0' + cnum % 10);
        }
        tbuf[p++]='/'; tbuf[p++]='1'; tbuf[p++]='0'; tbuf[p++]='0'; tbuf[p]=0;
        draw_text_5x7(140, 12, tbuf, 1, cyan);
    }

    /* 5 horizontal shelves (one row of tall books each) */
    int shelf_span = BOOK_COLS * (BOOK_W + BOOK_GAPX);
    for (int s = 0; s < BOOK_ROWS; s++) {
        int sy = BOOK_ORIGIN_Y + s * (BOOK_H + BOOK_GAPY) + BOOK_H;
        fill_rect(BOOK_ORIGIN_X - 4, sy, shelf_span + 4, 3, wood);
        fill_rect(BOOK_ORIGIN_X - 4, sy, shelf_span + 4, 1, wood_hi);
        fill_rect(BOOK_ORIGIN_X - 4, sy + 2, shelf_span + 4, 1, wood_lo);
    }
    /* Side uprights */
    int total_h = BOOK_ROWS * (BOOK_H + BOOK_GAPY) + 6;
    fill_rect(BOOK_ORIGIN_X - 6, BOOK_ORIGIN_Y - 2, 3, total_h, wood);
    fill_rect(BOOK_ORIGIN_X + shelf_span - 1, BOOK_ORIGIN_Y - 2, 3, total_h, wood);

    for (int r = 0; r < BOOK_ROWS; r++) {
        for (int c = 0; c < BOOK_COLS; c++) {
            int local = r * BOOK_COLS + c;
            int gidx = bookcase_idx * BOOKS_PER_CASE + local;
            int bx = BOOK_ORIGIN_X + c * (BOOK_W + BOOK_GAPX);
            int by = BOOK_ORIGIN_Y + r * (BOOK_H + BOOK_GAPY);
            uint16_t col = book_spine_color(gidx);
            int selected = (c == book_cursor_x && r == book_cursor_y);
            /* Tall rectangle spine */
            fill_rect(bx, by, BOOK_W, BOOK_H, col);
            /* Subtle top highlight + bottom shadow for depth */
            fill_rect(bx + 1, by + 1, BOOK_W - 2, 1, scale_rgb15_pct(col, 140u));
            fill_rect(bx + 1, by + BOOK_H - 2, BOOK_W - 2, 1, dim_rgb15(col, 1));
            /* Thin gold edge on left of selected, or dim outline otherwise */
            if (selected) {
                draw_rect_outline(bx - 1, by - 1, BOOK_W + 2, BOOK_H + 2, gold);
                draw_rect_outline(bx, by, BOOK_W, BOOK_H, RGB15(31, 31, 20));
            } else {
                draw_rect_outline(bx, by, BOOK_W, BOOK_H, dim_rgb15(col, 1));
            }
            /* Spine page edge gleam */
            fill_rect(bx + BOOK_W - 2, by + 2, 1, BOOK_H - 4, RGB15(28, 26, 22));
        }
    }

    book_drawn = 1;
}

static void draw_open_book_page_numbers(void) {
    uint16_t page = RGB15(27, 23, 16); /* light tan parchment */
    uint16_t ink = RGB15(0, 0, 0);
    int left_x = 12, right_x = 122, page_y = 16;
    if (book_sel == 0 && (book_page == 2 || book_page == 5 || book_page == 8)) return;
    /* Erase previous header area only (no full-screen clear = no blink) */
    fill_rect(left_x + 6, page_y + 2, 96, 12, page);
    fill_rect(right_x + 6, page_y + 2, 96, 12, page);
    {
        char buf[28];
        int bn = book_sel + 1;
        int pg = book_page + 1;
        int p = 0;
        buf[p++]='B'; buf[p++]='O'; buf[p++]='O'; buf[p++]='K'; buf[p++]=' ';
        if (bn >= 1000) {
            buf[p++]=(char)('0'+(bn/1000)); bn %= 1000;
            buf[p++]=(char)('0'+(bn/100)); bn %= 100;
            buf[p++]=(char)('0'+(bn/10));
            buf[p++]=(char)('0'+(bn%10));
        } else if (bn >= 100) {
            buf[p++]=(char)('0'+bn/100); bn%=100;
            buf[p++]=(char)('0'+bn/10); buf[p++]=(char)('0'+bn%10);
        } else if (bn >= 10) {
            buf[p++]=(char)('0'+bn/10); buf[p++]=(char)('0'+bn%10);
        } else {
            buf[p++]=(char)('0'+bn);
        }
        buf[p] = 0;
        draw_text_5x7(left_x + 8, page_y + 4, buf, 1, ink);

        p = 0;
        buf[p++]='P'; buf[p++]='A'; buf[p++]='G'; buf[p++]='E'; buf[p++]=' ';
        if (pg >= 1000) {
            buf[p++]=(char)('0'+pg/1000); pg%=1000;
            buf[p++]=(char)('0'+pg/100); pg%=100;
            buf[p++]=(char)('0'+pg/10); buf[p++]=(char)('0'+pg%10);
        } else if (pg >= 100) {
            buf[p++]=(char)('0'+pg/100); pg%=100;
            buf[p++]=(char)('0'+pg/10); buf[p++]=(char)('0'+pg%10);
        } else if (pg >= 10) {
            buf[p++]=(char)('0'+pg/10); buf[p++]=(char)('0'+pg%10);
        } else {
            buf[p++]=(char)('0'+pg);
        }
        buf[p++]='/'; buf[p++]='1'; buf[p++]='0'; buf[p++]='0'; buf[p++]='0'; buf[p]=0;
        draw_text_5x7(right_x + 8, page_y + 4, buf, 1, ink);
    }
}
static void draw_book1_page_content(int left_x, int right_x, int page_w, int page_y) {
    /* BOOK ONE: THE MANA COIN.
     * Seven text spreads use enlarged, pure-black type. Three spreads are
     * full-bleed coin illustrations with no captions or decorative text. */
    const uint16_t ink = RGB15(0, 0, 0);
    const uint16_t night = RGB15(1, 1, 5);
    const uint16_t gold = RGB15(31, 24, 7);
    const uint16_t gold_hi = RGB15(31, 30, 19);
    const uint16_t gold_shadow = RGB15(17, 9, 2);
    const uint16_t teal = RGB15(3, 22, 24);
    const uint16_t teal_hi = RGB15(12, 31, 29);
    const uint16_t violet = RGB15(13, 4, 24);
    const uint16_t violet_hi = RGB15(25, 10, 30);
    const int pg = book_page;

    #define BOOK_CIRCLE(cx,cy,r,col) do { \
        int _r = (r); int _cx = (cx); int _cy = (cy); \
        for (int _dy = -_r; _dy <= _r; _dy++) { \
            for (int _dx = -_r; _dx <= _r; _dx++) { \
                if (_dx*_dx + _dy*_dy <= _r*_r) { \
                    int _px = _cx + _dx, _py = _cy + _dy; \
                    if (_px >= left_x && _px < left_x + page_w * 2 + 4 && _py >= page_y && _py < page_y + 128) \
                        VRAM[_py * SCREEN_W + _px] = (col); \
                } \
            } \
        } \
    } while(0)

    if (pg > 9) return;

    /* The book font is 5x7. Scale 2 gives clear, larger 10x14 lettering.
       Eight short lines fit comfortably on each leaf. */
    if (pg == 0 || pg == 1 || pg == 3 || pg == 4 || pg == 6 || pg == 7 || pg == 9) {
        static const char *const text_pages[7][2][8] = {
            {
                { "MANA", "COIN", "", "A SMALL", "TREASURE", "WITH A", "MIGHTY", "PURPOSE" },
                { "THE COIN", "HOLDS A", "BURST OF", "STORED", "MANA.", "USE IT", "TO GAIN", "MORE MANA" }
            },
            {
                { "A MOMENT", "OF POWER", "THE COIN", "GIVES YOU", "ONE MORE", "MANA", "THIS", "TURN." },
                { "MANA", "IS TEMP-", "ORARY.", "SPEND IT", "BEFORE", "THE TURN", "ENDS OR", "LOSE IT." }
            },
            {
                { "WHEN TO", "USE IT", "", "THE BEST", "MOMENT", "DEPENDS", "ON YOUR", "HAND." },
                { "NEED ONE", "MANA", "TO PLAY", "A CARD?", "THE COIN", "CAN OPEN", "A NEW", "OPTION." }
            },
            {
                { "PLAN", "AHEAD.", "", "COUNT", "MANA YOU", "TODAY.", "THEN ADD", "COIN." },
                { "SAVE IT", "UNTIL IT", "MATTERS.", "EXTRA", "MANA CAN", "CHANGE A", "WHOLE", "TURN." }
            },
            {
                { "THE COIN", "AND TURN", "ORDER", "", "SECOND", "PLAYER", "RECEIVES", "COIN." },
                { "IT HELPS", "BALANCE", "FIRST", "MOVE.", "USE THAT", "FLEXIBLE", "MANA TO", "RESPOND." }
            },
            {
                { "USE WITH", "PURPOSE.", "", "DO NOT", "SPEND IT", "JUST TO", "SPEND.", "LOOK FOR" },
                { "A CLEAR", "AN EDGE:", "A STRONG", "CREATURE", "A TIMELY", "SPELL OR", "A SAFER", "DEFENSE." }
            },
            {
                { "A LITTLE", "SPARK", "", "THE MANA", "COIN IS", "SIMPLE.", "ITS", "COMES" },
                { "YOUR", "CHOICE.", "WATCH", "MANA.", "READ THE", "BOARD.", "THEN USE", "COIN." }
            }
        };
        int text_index = (pg == 0) ? 0 : (pg == 1) ? 1 : (pg == 3) ? 2 :
                         (pg == 4) ? 3 : (pg == 6) ? 4 : (pg == 7) ? 5 : 6;
        int side, line;
        for (side = 0; side < 2; side++) {
            int x = (side == 0) ? left_x + 7 : right_x + 7;
            for (line = 0; line < 8; line++) {
                const char *str = text_pages[text_index][side][line];
                if (str[0])
                    draw_text_5x7(x, page_y + 8 + line * 15, str, 2, ink);
            }
        }
        return;
    }

    /* Full-art spreads: one large Mana Coin, painted edge-to-edge across
       both leaves. Each spread has a distinct treatment; no text is drawn. */
    {
        int cx = (left_x + right_x + page_w) / 2;
        int cy = page_y + 64;
        int r = (pg == 2) ? 48 : (pg == 5) ? 45 : 49;
        int i;
        fill_rect(left_x, page_y, page_w * 2 + 4, 128, night);

        /* Distant stars and tiny glints across the complete spread. */
        for (i = 0; i < 64; i++) {
            int sx = left_x + 5 + ((i * 47 + pg * 13) % (page_w * 2 - 6));
            int sy = page_y + 5 + ((i * 31 + pg * 19) % 118);
            uint16_t star = (i % 7 == 0) ? gold_hi : (i % 3 == 0) ? teal_hi : gold;
            fill_rect(sx, sy, (i % 9 == 0) ? 2 : 1, (i % 9 == 0) ? 2 : 1, star);
        }

        if (pg == 2) {
            /* First portrait: a classic golden coin with a mana core. */
            BOOK_CIRCLE(cx, cy, r, gold_shadow);
            BOOK_CIRCLE(cx, cy, r - 4, gold);
            BOOK_CIRCLE(cx, cy, r - 8, gold_hi);
            BOOK_CIRCLE(cx, cy, r - 12, gold_shadow);
            BOOK_CIRCLE(cx, cy, r - 15, teal);
            BOOK_CIRCLE(cx, cy, r - 20, teal_hi);
            BOOK_CIRCLE(cx, cy, 15, violet);
            BOOK_CIRCLE(cx, cy, 9, gold_hi);
            BOOK_CIRCLE(cx, cy, 4, RGB15(31, 31, 31));
            /* Engraved radial marks around the rim. */
            for (i = 0; i < 24; i++) {
                int a = i * 15;
                int dx = (a < 90) ? (a * (r - 10) / 90) :
                         (a < 180) ? ((180 - a) * (r - 10) / 90) :
                         (a < 270) ? (-(a - 180) * (r - 10) / 90) :
                                     (-(360 - a) * (r - 10) / 90);
                int dy = (i % 2) ? 3 : -3;
                fill_rect(cx + dx - 1, cy + dy, 2, 5, gold_shadow);
            }
        } else if (pg == 5) {
            /* Second portrait: the coin suspended in a teal energy halo. */
            BOOK_CIRCLE(cx, cy, r, violet);
            BOOK_CIRCLE(cx, cy, r - 5, teal);
            BOOK_CIRCLE(cx, cy, r - 10, teal_hi);
            BOOK_CIRCLE(cx, cy, r - 14, gold_shadow);
            BOOK_CIRCLE(cx, cy, r - 18, gold);
            BOOK_CIRCLE(cx, cy, r - 22, gold_hi);
            BOOK_CIRCLE(cx, cy, 21, teal);
            BOOK_CIRCLE(cx, cy, 15, violet_hi);
            BOOK_CIRCLE(cx, cy, 8, gold_hi);
            for (i = 0; i < 12; i++) {
                int sx = cx - 62 + ((i * 29) % 125);
                int sy = cy - 54 + ((i * 43) % 109);
                fill_rect(sx, sy, 3, 3, (i & 1) ? teal_hi : violet_hi);
            }
            /* Four bright energy flares. */
            fill_rect(cx - 2, cy - 61, 4, 12, gold_hi);
            fill_rect(cx - 2, cy + 49, 4, 12, gold_hi);
            fill_rect(cx - 61, cy - 2, 12, 4, teal_hi);
            fill_rect(cx + 49, cy - 2, 12, 4, teal_hi);
        } else {
            /* Third portrait: prismatic light reflected through the coin. */
            BOOK_CIRCLE(cx, cy, r, violet);
            BOOK_CIRCLE(cx, cy, r - 4, gold_shadow);
            BOOK_CIRCLE(cx, cy, r - 8, gold);
            BOOK_CIRCLE(cx, cy, r - 12, violet_hi);
            BOOK_CIRCLE(cx, cy, r - 16, teal);
            BOOK_CIRCLE(cx, cy, r - 21, violet);
            BOOK_CIRCLE(cx, cy, 19, gold);
            BOOK_CIRCLE(cx, cy, 13, teal_hi);
            BOOK_CIRCLE(cx, cy, 7, RGB15(31, 31, 31));
            /* Prismatic facets around the medallion. */
            for (i = 0; i < 8; i++) {
                int ox = (i - 4) * 20;
                int oy = ((i & 1) ? -1 : 1) * (30 + (i % 3) * 7);
                fill_rect(cx + ox, cy + oy, 5, 5,
                          (i & 1) ? teal_hi : gold_hi);
            }
        }
    }
    #undef BOOK_CIRCLE
}

static void draw_open_book(void) {
    uint16_t bg = RGB15(2, 1, 0);
    uint16_t page = RGB15(27, 23, 16); /* light tan parchment */
    uint16_t spine = RGB15(10, 5, 2);
    int left_x = 12, right_x = 122, page_w = 106, page_h = 128, page_y = 16;
    /* Soft page redraw only – avoid full-screen clear to stop flash on page turn */
    if (!book_drawn) {
        clear_vram_fast(bg);
        fill_rect(116, page_y, 8, page_h, spine);
        fill_rect(118, page_y + 4, 4, page_h - 8, RGB15(6, 3, 1));
    }
    fill_rect(left_x, page_y, page_w, page_h, page);
    fill_rect(right_x, page_y, page_w, page_h, page);
    /* No notebook lines – clean parchment */
    if (book_sel == 0 && book_page < 10) {
        draw_book1_page_content(left_x, right_x, page_w, page_y);
    }
    draw_open_book_page_numbers();
    book_drawn = 1;
}

static void draw_widget_menu(int sel) {
    static const char *const root_labels[2] = { "SCREENSAVERS", "WIDGETS" };
    static const char *const ss_labels[7] = { "DVD LOGO", "FIREPLACE", "STARGATE", "SNOW", "MANA RAIN", "FAIRY DUST", "BEST CARDS" };
    static const char *const w_labels[8] = { "CALCULATOR", "MAGIC 8 BALL", "BUTTON TESTER", "GAME CONSOLE", "HOURGLASS", "BOOKCASE", "METRONOME", "RECORDS" };
    const char *title = (widget_menu_page == 1) ? "SCREENSAVERS" : ((widget_menu_page == 2) ? "WIDGETS" : "WIDGET MENU");
    const char *const *labels = (widget_menu_page == 1) ? ss_labels : ((widget_menu_page == 2) ? w_labels : root_labels);
    int count = widget_menu_count();
    uint16_t bg = RGB15(0,0,1), cyan = RGB15(4,30,31), gold = RGB15(31,26,6);
    /* Four generously-spaced rows leave enough VBlank time for a clean
     * scroll refresh on real GBA hardware. */
    int visible = 4;
    if (count <= 4) visible = count;
    if (widget_menu_sel < widget_menu_scroll) widget_menu_scroll = widget_menu_sel;
    if (widget_menu_sel >= widget_menu_scroll + visible) widget_menu_scroll = widget_menu_sel - visible + 1;
    if (widget_menu_scroll < 0) widget_menu_scroll = 0;
    int row_step = 24;
    int start_y = 39;
    int box_h = 18;
    title_star_prev_valid = 0;
    if (bgs_on) bgs_off();
    if (widget_menu_on_screen && widget_menu_drawn_page == widget_menu_page) {
        if (widget_menu_drawn_scroll != widget_menu_scroll) {
            /* Scrolling changes the row labels, not the menu shell. Repaint
             * only the four row panels; never clear the whole screen here. */
            for (int i = 0; i < visible; i++) {
                int item = i + widget_menu_scroll;
                if (item < count)
                    draw_widget_menu_row(i, sel - widget_menu_scroll, labels[item], row_step, start_y, box_h);
                else
                    fill_rect(34, start_y + i * row_step - 2, SCREEN_W - 68, box_h, bg);
            }
        } else {
            /* Ordinary navigation repaints only the old and new buttons. */
            if (widget_menu_drawn_sel >= 0 && widget_menu_drawn_sel < count &&
                widget_menu_drawn_sel != sel &&
                widget_menu_drawn_sel >= widget_menu_scroll &&
                widget_menu_drawn_sel < widget_menu_scroll + visible)
                draw_widget_menu_row(widget_menu_drawn_sel - widget_menu_scroll, -1,
                                     labels[widget_menu_drawn_sel], row_step, start_y, box_h);
            draw_widget_menu_row(sel - widget_menu_scroll, sel - widget_menu_scroll,
                                 labels[sel], row_step, start_y, box_h);
        }
        if (count > visible) {
            draw_text_5x7(194, 41, widget_menu_scroll ? "^" : " ", 1, cyan);
            draw_text_5x7(194, 113, (widget_menu_scroll + visible < count) ? "v" : " ", 1, cyan);
        }
        widget_menu_drawn_sel = sel;
        widget_menu_drawn_scroll = widget_menu_scroll;
        return;
    }
    if (widget_menu_on_screen) widget_menu_on_screen = 0;
    clear_vram_fast(bg);
    draw_rect_outline(20, 12, SCREEN_W - 40, SCREEN_H - 24, cyan);
    int tlen = 0; while (title[tlen]) tlen++;
    draw_text_5x7((SCREEN_W - tlen * 6) / 2, 18, title, 1, gold);
    for (int i = 0; i < visible; i++) {
        int item = i + widget_menu_scroll;
        if (item < count) draw_widget_menu_row(i, sel - widget_menu_scroll, labels[item], row_step, start_y, box_h);
    }
    if (count > visible) {
        draw_text_5x7(194, 41, widget_menu_scroll ? "^" : " ", 1, cyan);
        draw_text_5x7(194, 113, (widget_menu_scroll + visible < count) ? "v" : " ", 1, cyan);
    }
    draw_text_5x7((SCREEN_W - 14 * 6) / 2, 138, "A OPEN  B BACK", 1, RGB15(20,24,30));
    widget_menu_on_screen = 1;
    widget_menu_drawn_page = widget_menu_page;
    widget_menu_drawn_sel = sel;
    widget_menu_drawn_scroll = widget_menu_scroll;
}

/* === WIDGET: GAME CONSOLE (menu of placeholder mode cards) === */
static int gc_sel = 0;
static int gc_drawn_sel = -1;
static const char *gc_label(int i) {
    if (i == 0) return "MINI GAMES";
    if (i == 1) return "2-PLAYERS";
    return "ADVENTURE";
}
static void draw_gc_card(int i, int sel) {
    uint16_t cyan = RGB15(4,30,31), gold = RGB15(31,26,6);
    int y = 36 + i * 32;
    int is_sel = (i == sel);
    fill_rect(34, y, SCREEN_W - 68, 26, is_sel ? RGB15(2, 10, 16) : RGB15(1, 2, 4));
    draw_rect_outline(34, y, SCREEN_W - 68, 26, is_sel ? cyan : RGB15(2, 10, 14));
    if (is_sel) draw_rect_outline(36, y + 2, SCREEN_W - 72, 22, RGB15(2, 16, 20));
    draw_text_5x7(48, y + 4, gc_label(i), 1, is_sel ? RGB15(31,31,24) : RGB15(22,26,30));
    draw_text_5x7(48, y + 15, "PLACEHOLDER MENU", 1, is_sel ? gold : RGB15(14,18,24));
    if (is_sel) draw_text_5x7(38, y + 4, ">", 1, gold);
}
static void draw_game_console_menu(int full) {
    uint16_t bg = RGB15(0,0,1), cyan = RGB15(4,30,31), gold = RGB15(31,26,6);
    title_star_prev_valid = 0;
    if (bgs_on) bgs_off();
    if (!full && gc_drawn_sel >= 0) {
        if (gc_drawn_sel != gc_sel) draw_gc_card(gc_drawn_sel, gc_sel);
        draw_gc_card(gc_sel, gc_sel);
        gc_drawn_sel = gc_sel;
        return;
    }
    clear_vram_fast(bg);
    draw_rect_outline(20, 12, SCREEN_W - 40, SCREEN_H - 24, cyan);
    draw_text_5x7((SCREEN_W - 12 * 6) / 2, 18, "GAME CONSOLE", 1, gold);
    for (int i = 0; i < 3; i++) draw_gc_card(i, gc_sel);
    draw_text_5x7((SCREEN_W - 14 * 6) / 2, 138, "A OPEN  B BACK", 1, RGB15(20,24,30));
    gc_drawn_sel = gc_sel;
}
static void draw_game_console_placeholder(void) {
    uint16_t bg = RGB15(0,0,1), cyan = RGB15(4,30,31), gold = RGB15(31,26,6);
    const char *label = gc_label(gc_sel);
    int len = 0; while (label[len]) len++;
    title_star_prev_valid = 0;
    if (bgs_on) bgs_off();
    clear_vram_fast(bg);
    draw_rect_outline(20, 12, SCREEN_W - 40, SCREEN_H - 24, cyan);
    draw_text_5x7((SCREEN_W - 12 * 6) / 2, 18, "GAME CONSOLE", 1, gold);
    /* The placeholder menu card this button leads to. */
    fill_rect(50, 38, 140, 84, RGB15(1, 3, 6));
    draw_rect_outline(50, 38, 140, 84, cyan);
    draw_rect_outline(53, 41, 134, 78, RGB15(2, 14, 18));
    draw_text_5x7((SCREEN_W - (len * 12 - 2)) / 2, 56, label, 2, RGB15(31,31,24));
    draw_text_5x7((SCREEN_W - 16 * 6) / 2, 82, "PLACEHOLDER MENU", 1, gold);
    draw_text_5x7((SCREEN_W - 11 * 6) / 2, 96, "COMING SOON", 1, RGB15(18,22,28));
    draw_text_5x7((SCREEN_W - 6 * 6) / 2, 138, "B BACK", 1, cyan);
    gc_drawn_sel = -1;
}
static __attribute__((unused)) void draw_widget_stub(const char *title) {
    uint16_t bg = RGB15(0,0,1), cyan = RGB15(4,30,31);
    title_star_prev_valid = 0;
    bgs_set(bg);
    clear_vram_fast(bg);
    draw_rect_outline(20, 20, SCREEN_W - 40, SCREEN_H - 40, cyan);
    int len = 0; while (title[len]) len++;
    draw_text_5x7((SCREEN_W - len * 6) / 2, 60, title, 1, RGB15(31,28,10));
    draw_text_5x7((SCREEN_W - 18 * 6) / 2, 88, "PLACEHOLDER WIDGET", 1, RGB15(18,22,28));
    draw_text_5x7((SCREEN_W - 6 * 6) / 2, 120, "B BACK", 1, cyan);
    bgs_draw_current();
}
/* === FIREPLACE SCREENSAVER ===
 * Stone chimney breast, arched firebox, mantel clutter, crossed logs behind
 * an iron grate, and an 80x41 heat grid rendered at 2px per cell (the old
 * fire was 45x22 at 4px, hence the chunky blocks). Seven wandering flame
 * tongues feed the base; advection with height-varying wind, tip pinch-off
 * and low-diffusion tendrils make the tips wisp and detach instead of
 * forming a wall. The body of the flame uses a natural ember-to-white ramp,
 * but as heat falls in the upper fire the color blends into a slowly
 * cycling prismatic hue, so only the wispy tips go prismatic. Sparks,
 * pulsing coals, candle flames, crystal sparkle and firelight spill on the
 * jambs, hearth and rug are layered on top. Unchanged cells are not
 * repainted, and the scene is built unseen behind a fade-in.
 *
 * Why it lagged: one tick simulated and repainted all 80x41 cells, which
 * is more work than one frame, so every update missed vsync and B was
 * only sampled every 2-3 frames. The scene and grid are unchanged; the
 * work is split in half instead. Bottom half sims+renders on one frame,
 * top half on the next (the sim runs bottom-up, so the split step gives
 * exactly the same heat as one full step, just spread over two frames),
 * and B is latched by polling inside the heavy loops so even a short
 * tap during a tick is never lost.
 */
static int fireplace_active = 0;
static uint32_t fireplace_frame = 0;
#define FP_GRID_W 80
#define FP_GRID_H 41
#define FP_X0     40
#define FP_Y0     32
#define FP_SPARKS 40
/* Heat grid in IWRAM (not EWRAM): the sim touches every cell several
 * times a frame, and EWRAM byte accesses were a big part of the fire
 * running slow / dropping frames. Prev-heat stays in EWRAM: it holds
 * the heat each cell was last painted at (0xFF = force repaint). */
EWRAM_BSS static uint8_t fire_heat[FP_GRID_W * FP_GRID_H];
EWRAM_BSS static uint8_t fp_prev[FP_GRID_W * FP_GRID_H];
#define FP_MASK_Y0 96
#define FP_MASK_H 18 /* y96..113: logs, ember bed and grate over the fire */
EWRAM_BSS static uint8_t fp_occl[(FP_GRID_W * 2 * FP_MASK_H) / 8];
EWRAM_BSS static uint8_t fp_occl_cell[9 * FP_GRID_W]; /* per-cell 2x2 occlusion bits, rows y32..40 */
EWRAM_BSS static uint16_t fp_low_pal[FP_GRID_H][36]; /* pre-blended low-heat colours */
static uint32_t fp_sim_frame = 0; /* sim clock: runs a touch faster than frame clock */
static uint8_t fp_base_row[FP_GRID_W];
static uint16_t fp_pal[256];
static uint16_t fp_tip_pal[32];
static uint16_t fp_tip_scaled[14][32]; /* tip hues pre-scaled per heat bucket */
static uint16_t fp_back[FP_GRID_H];
static uint8_t fp_noise[256];
static int fp_tables_ready = 0;
static int fp_phase = 0;        /* 0 = bottom half this frame, 1 = top half */
static int fp_b_latched = 0;    /* B seen by polling inside heavy loops */
static uint32_t fp_spark_tick = 0;
static const int8_t fp_sin[64] = {
    0, 12, 25, 37, 49, 60, 71, 81, 90, 98, 106, 112, 117, 122, 125, 126,
    127, 126, 125, 122, 117, 112, 106, 98, 90, 81, 71, 60, 49, 37, 25, 12,
    0, -12, -25, -37, -49, -60, -71, -81, -90, -98, -106, -112, -117, -122, -125, -126,
    -127, -126, -125, -122, -117, -112, -106, -98, -90, -81, -71, -60, -49, -37, -25, -12
};
struct FpSpark { int16_t x, y; int8_t vx; uint8_t life, hue; };
static struct FpSpark fp_sparks[FP_SPARKS];
static int fp_logs_drawn = 0;
static int fp_grate_drawn = 0;
static int fp_glow_prev_bl = -1;
static uint16_t fp_ember_prev[23];
static uint16_t fp_front_ember_prev[13];
static uint8_t fp_crack_prev[28];
static uint8_t fp_ember_cy[23], fp_ember_dark[23], fp_front_ember_y[13];
static uint8_t fp_crack_x[28], fp_crack_y[28], fp_crack_ok[28];
static int fp_candle_sway_prev[2];
static uint16_t fp_candle_bg[2][49];
static int fp_candle_bg_ready[2];

static uint32_t fp_hash32(int x, int y) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h;
}
static uint32_t fp_hash(int x, int y) { return fp_hash32(x, y) >> 24; }
static uint16_t fp_mix(uint16_t a, uint16_t b, int t) { /* t: 0..256, weight of b */
    int r = ((int)(a & 31) * (256 - t) + (int)(b & 31) * t) >> 8;
    int g = ((int)((a >> 5) & 31) * (256 - t) + (int)((b >> 5) & 31) * t) >> 8;
    int bl = ((int)((a >> 10) & 31) * (256 - t) + (int)((b >> 10) & 31) * t) >> 8;
    return RGB15(r, g, bl);
}
/* Same result as fp_mix, fewer multiplies: red and blue ride in one
 * 32-bit word (fields far enough apart that the scaled sums cannot
 * carry into each other), green on its own. */
static uint16_t fp_mix_fast(uint16_t a, uint16_t b, int t) {
    uint32_t a_rb = (uint32_t)(a & 0x1F) | ((uint32_t)(a & 0x7C00) << 6);
    uint32_t b_rb = (uint32_t)(b & 0x1F) | ((uint32_t)(b & 0x7C00) << 6);
    uint32_t rb = (a_rb * (uint32_t)(256 - t) + b_rb * (uint32_t)t) >> 8;
    int g = ((int)((a >> 5) & 31) * (256 - t) + (int)((b >> 5) & 31) * t) >> 8;
    return (uint16_t)((rb & 0x1F) | ((uint32_t)g << 5) | (((rb >> 16) & 0x1F) << 10));
}
/* Poll B from inside the heavy fireplace loops and latch it, so a tap
 * that starts and ends while a tick is still running still exits. */
static void fp_poll_b(void) {
    if (!(REG_KEYINPUT & KEY_B)) fp_b_latched = 1;
}
static int fireplace_take_b_latch(void) {
    int v = fp_b_latched;
    fp_b_latched = 0;
    return v;
}
static void fp_fill_tri(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t col) {
    int lo_x = x0, hi_x = x0, lo_y = y0, hi_y = y0;
    if (x1 < lo_x) lo_x = x1;
    if (x1 > hi_x) hi_x = x1;
    if (x2 < lo_x) lo_x = x2;
    if (x2 > hi_x) hi_x = x2;
    if (y1 < lo_y) lo_y = y1;
    if (y1 > hi_y) hi_y = y1;
    if (y2 < lo_y) lo_y = y2;
    if (y2 > hi_y) hi_y = y2;
    for (int y = lo_y; y <= hi_y; y++) for (int x = lo_x; x <= hi_x; x++) {
        int d0 = (x - x0) * (y1 - y0) - (y - y0) * (x1 - x0);
        int d1 = (x - x1) * (y2 - y1) - (y - y1) * (x2 - x1);
        int d2 = (x - x2) * (y0 - y2) - (y - y2) * (x0 - x2);
        if ((d0 >= 0 && d1 >= 0 && d2 >= 0) || (d0 <= 0 && d1 <= 0 && d2 <= 0))
            VRAM[y * SCREEN_W + x] = col;
    }
}
static void fp_diamond(int cx, int cy, int r, uint16_t col) {
    for (int dy = -r; dy <= r; dy++) {
        int w = r - (dy < 0 ? -dy : dy);
        fill_rect(cx - w, cy + dy, 2 * w + 1, 1, col);
    }
}
static void fp_open_span(int y, int *x0, int *x1) {
    if (y < 28)      { *x0 = 74; *x1 = 166; }
    else if (y < 30) { *x0 = 62; *x1 = 178; }
    else if (y < 32) { *x0 = 54; *x1 = 186; }
    else if (y < 34) { *x0 = 48; *x1 = 192; }
    else if (y < 36) { *x0 = 43; *x1 = 197; }
    else if (y < 38) { *x0 = 38; *x1 = 202; }
    else if (y < 40) { *x0 = 35; *x1 = 205; }
    else             { *x0 = 34; *x1 = 206; }
}
static uint16_t fp_breast_color_at(int x, int y) {
    int course = y / 11;
    int off = (course & 1) ? 14 : 0;
    if ((y % 11) == 0 || ((x + off) % 28) == 0) return RGB15(5, 5, 8);
    uint32_t h = fp_hash((x + off) / 28, course);
    int r = 10 + (int)(h & 3), g = 9 + (int)((h >> 2) & 3), b = 13 + (int)((h >> 4) & 3);
    if (y > 88) r += 2;
    if (x < 34 || x > 205) r += (y > 60) ? 3 : 1; /* firelight on the pillars */
    int row_in = y % 11;
    if (row_in == 1) { r += 3; g += 3; b += 3; }
    if (row_in == 10) { r -= 3; g -= 3; b -= 2; }
    if (r > 31) r = 31;
    if (r < 0) r = 0;
    if (g > 31) g = 31;
    if (g < 0) g = 0;
    if (b > 31) b = 31;
    if (b < 0) b = 0;
    return RGB15(r, g, b);
}
/* Pixels the logs / ember bed / grate cover. The fire render must never
 * paint these: it used to paint fire over the logs every frame and the
 * logs were repainted right after, so any scanout overlap showed the
 * logs flickering between fire colour and log colour. */
static int fp_log_covers(int x, int y, int x0, int y0, int x1, int y1) {
    if (x >= x0 && x <= x1) {
        int step = ((y1 - y0) << 8) / (x1 - x0);
        int yc = ((y0 << 8) + step * (x - x0)) >> 8;
        if (y >= yc - 3 && y <= yc + 3) return 1;
    }
    int dx = x - x0, dy = y - y0;
    if (dx * dx + dy * dy <= 16) return 1;
    dx = x - x1; dy = y - y1;
    if (dx * dx + dy * dy <= 16) return 1;
    return 0;
}
static int fp_pixel_occluded(int x, int y) {
    if (fp_log_covers(x, y, 56, 108, 184, 106)) return 1;
    if (fp_log_covers(x, y, 50, 114, 126, 104)) return 1;
    if (fp_log_covers(x, y, 114, 104, 190, 114)) return 1;
    if (y >= 112 && x >= 54) { /* pulsing ember bed blocks */
        int bx = 54 + ((x - 54) / 6) * 6;
        if (bx <= 186 && x - bx < 5) {
            int cy = 112 + (int)(fp_hash(bx, 7) & 3u);
            if (y >= cy && y < cy + 2) return 1;
        }
    }
    if (x >= 60 && x <= 180 && y >= 99 && y <= 100) return 1; /* grate top rail */
    if (y >= 100 && x >= 66 && x <= 175 && ((x - 66) % 18) < 2) return 1; /* bars */
    if (y >= 96 && y <= 100) { /* finials */
        for (int k = 0; k < 7; k++) {
            int dx = x - (67 + k * 18), dy = y - 98;
            if (dx * dx + dy * dy <= 4) return 1;
        }
    }
    return 0;
}
static void fireplace_build_occl(void) {
    for (int i = 0; i < (int)sizeof(fp_occl); i++) fp_occl[i] = 0;
    for (int y = 0; y < FP_MASK_H; y++)
        for (int x = 0; x < FP_GRID_W * 2; x++)
            if (fp_pixel_occluded(FP_X0 + x, FP_MASK_Y0 + y)) {
                int idx = y * (FP_GRID_W * 2) + x;
                fp_occl[idx >> 3] |= (uint8_t)(1u << (idx & 7));
            }
    for (int cy = 0; cy < 9; cy++)
        for (int cx = 0; cx < FP_GRID_W; cx++) {
            int mask = 0;
            for (int dy = 0; dy < 2; dy++)
                for (int dx = 0; dx < 2; dx++)
                    if (fp_pixel_occluded(FP_X0 + cx * 2 + dx,
                                          FP_Y0 + (32 + cy) * 2 + dy))
                        mask |= 1 << (dy * 2 + dx);
            fp_occl_cell[cy * FP_GRID_W + cx] = (uint8_t)mask;
        }
}
static int fp_occluded_px(int px, int py) {
    int mx = px - FP_X0, my = py - FP_MASK_Y0;
    if (mx < 0 || mx >= FP_GRID_W * 2 || my < 0 || my >= FP_MASK_H) return 0;
    int idx = my * (FP_GRID_W * 2) + mx;
    return (fp_occl[idx >> 3] >> (idx & 7)) & 1;
}
static void fireplace_build_tables(void) {
    if (fp_tables_ready) return;
    fp_tables_ready = 1;
    static const uint8_t sh[11] = {0, 18, 36, 58, 84, 112, 142, 172, 202, 228, 255};
    static const uint8_t sr[11] = {3, 7, 16, 28, 31, 31, 31, 31, 31, 31, 31};
    static const uint8_t sg[11] = {2, 2, 3, 5, 10, 16, 22, 27, 30, 31, 31};
    static const uint8_t sb[11] = {6, 7, 6, 2, 1, 2, 4, 8, 15, 22, 28};
    for (int h = 0; h < 256; h++) {
        int s = 0;
        while (s < 9 && h > sh[s + 1]) s++;
        int span = sh[s + 1] - sh[s], t = h - sh[s];
        fp_pal[h] = RGB15((sr[s] * (span - t) + sr[s + 1] * t) / span,
                          (sg[s] * (span - t) + sg[s + 1] * t) / span,
                          (sb[s] * (span - t) + sb[s + 1] * t) / span);
    }
    for (int i = 0; i < 32; i++) {
        int h6 = i * 6, sector = h6 >> 5, f = ((h6 & 31) * 31) >> 5;
        int up = f, down = 31 - f, r = 0, g = 0, b = 0;
        if (sector == 0)      { r = 31; g = up; }
        else if (sector == 1) { r = down; g = 31; }
        else if (sector == 2) { g = 31; b = up; }
        else if (sector == 3) { g = down; b = 31; }
        else if (sector == 4) { r = up; b = 31; }
        else                  { r = 31; b = down; }
        /* Lift the floor so hues read prismatic, not neon. */
        fp_tip_pal[i] = RGB15(4 + (r * 27) / 31, 4 + (g * 27) / 31, 4 + (b * 27) / 31);
    }
    /* Tip hues pre-scaled by brightness for each heat bucket, so the
     * render loop is one table read + one packed mix per tip cell
     * instead of scaling three channels and then mixing three more. */
    for (int b = 0; b < 14; b++) {
        int bright = 140 + b * 8; /* 120 + representative heat (20 + b*8) */
        for (int i = 0; i < 32; i++) {
            uint16_t tc = fp_tip_pal[i];
            fp_tip_scaled[b][i] = RGB15(((tc & 31) * bright) >> 8,
                                        (((tc >> 5) & 31) * bright) >> 8,
                                        (((tc >> 10) & 31) * bright) >> 8);
        }
    }
    uint32_t seed = 0x12345678u;
    for (int i = 0; i < 256; i++) {
        seed = seed * 1664525u + 1013904223u;
        fp_noise[i] = (uint8_t)(seed >> 24);
    }
    for (int y = 0; y < FP_GRID_H; y++)
        fp_back[y] = RGB15(2 + y * 11 / 40, 2 + y * 2 / 40, 7 - y * 4 / 40);
    for (int y = 0; y < FP_GRID_H; y++)
        for (int h = 0; h < 36; h++)
            fp_low_pal[y][h] = fp_mix(fp_back[y], fp_pal[h], h * 7);
    fireplace_build_occl();
}

static void fireplace_draw_static(void) {
    /* Room wall with a faint damask dot pattern. */
    for (int y = 0; y < 134; y++) {
        if ((y & 15) == 0) fp_poll_b();
        fill_rect(0, y, SCREEN_W, 1, RGB15(3 + y / 44, 3, 8 - y / 66));
    }
    for (int y = 6; y < 134; y += 12)
        for (int x = ((y / 12) & 1) ? 8 : 16; x < SCREEN_W; x += 16) {
            VRAM[y * SCREEN_W + x] = RGB15(9, 8, 15);
            VRAM[(y + 1) * SCREEN_W + x] = RGB15(7, 6, 12);
        }
    /* Floor planks. */
    static const uint8_t plank_y[5] = {134, 139, 145, 152, 160};
    for (int p = 0; p < 4; p++) {
        for (int y = plank_y[p]; y < plank_y[p + 1]; y++)
            fill_rect(0, y, SCREEN_W, 1, RGB15(7 + p, 4 + p / 2, 3));
        fill_rect(0, plank_y[p], SCREEN_W, 1, RGB15(3, 2, 2));
        for (int x = (p & 1) ? 30 : 74; x < SCREEN_W; x += 88)
            fill_rect(x, plank_y[p], 1, plank_y[p + 1] - plank_y[p], RGB15(3, 2, 2));
    }
    /* Rug, widening toward the viewer. */
    for (int y = 138; y < 159; y++) {
        int half = 58 + (y - 138) * 14 / 20;
        fill_rect(120 - half, y, 2 * half, 1, RGB15(13, 4, 8));
        fill_rect(120 - half, y, 2, 1, RGB15(20, 12, 6));
        fill_rect(120 + half - 2, y, 2, 1, RGB15(20, 12, 6));
    }
    fill_rect(62, 138, 116, 2, RGB15(20, 12, 6));
    fill_rect(48, 157, 144, 2, RGB15(20, 12, 6));
    /* Stone chimney breast, one course at a time. */
    for (int y = 0; y < 120; y++) {
        if ((y & 15) == 0) fp_poll_b();
        int course = y / 11, off = (course & 1) ? 14 : 0, x = 22;
        while (x < 218) {
            int next = ((x + off) / 28 + 1) * 28 - off;
            if (next <= x) next = x + 1;
            if (next > 218) next = 218;
            if (x < 34 && next > 34) next = 34;
            if (x < 206 && next > 206) next = 206;
            fill_rect(x, y, next - x, 1, fp_breast_color_at(x, y));
            x = next;
        }
    }
    /* Firebox interior and warm inner jambs. */
    for (int y = 26; y < 118; y++) {
        int x0, x1, row = y - FP_Y0;
        fp_open_span(y, &x0, &x1);
        if (row < 0) row = 0;
        if (row > FP_GRID_H - 1) row = FP_GRID_H - 1;
        fill_rect(x0, y, x1 - x0, 1, fp_back[row]);
    }
    static const uint8_t jamb_r[6] = {4, 7, 10, 13, 16, 12};
    for (int y = 40; y < 118; y++) {
        int warm = (y - 40) / 14;
        if (warm > 5) warm = 5;
        for (int k = 0; k < 6; k++) {
            uint16_t c = RGB15(jamb_r[k] + warm, 3 + k / 2, 6 - k / 2);
            VRAM[y * SCREEN_W + 34 + k] = c;
            VRAM[y * SCREEN_W + 205 - k] = c;
        }
    }
    /* Arch trim, voussoir ticks and a hanging keystone. */
    for (int y = 26; y < 42; y++) {
        int x0, x1;
        fp_open_span(y, &x0, &x1);
        fill_rect(x0 - 3, y, 3, 1, RGB15(26, 21, 18));
        fill_rect(x1, y, 3, 1, RGB15(26, 21, 18));
    }
    static const int8_t tick_x[8] = {74, 62, 54, 48, 43, 38, 35, 34};
    static const int8_t tick_y[8] = {26, 28, 30, 32, 34, 36, 38, 42};
    for (int k = 0; k < 8; k++) {
        draw_line_15(tick_x[k] - 3, tick_y[k] - 1, tick_x[k] - 7, tick_y[k] - 4, RGB15(10, 9, 12));
        draw_line_15(242 - tick_x[k], tick_y[k] - 1, 246 - tick_x[k], tick_y[k] - 4, RGB15(10, 9, 12));
    }
    fill_rect(113, 23, 14, 7, RGB15(23, 19, 17));
    draw_rect_outline(113, 23, 14, 7, RGB15(5, 5, 8));
    fp_diamond(120, 26, 2, RGB15(10, 24, 28));
    /* Pillar capitals and bases. */
    fill_rect(20, 40, 16, 6, RGB15(16, 13, 14));
    fill_rect(204, 40, 16, 6, RGB15(16, 13, 14));
    fill_rect(20, 110, 16, 10, RGB15(14, 11, 12));
    fill_rect(204, 110, 16, 10, RGB15(14, 11, 12));
    draw_rect_outline(20, 40, 16, 6, RGB15(5, 5, 8));
    draw_rect_outline(204, 40, 16, 6, RGB15(5, 5, 8));
    draw_rect_outline(20, 110, 16, 10, RGB15(5, 5, 8));
    draw_rect_outline(204, 110, 16, 10, RGB15(5, 5, 8));
    /* Hearth slab. */
    fill_rect(18, 118, 204, 7, RGB15(16, 13, 14));
    fill_rect(18, 118, 204, 1, RGB15(26, 20, 17));
    for (int x = 42; x < 222; x += 24) fill_rect(x, 118, 1, 7, RGB15(6, 5, 7));
    fill_rect(14, 125, 212, 8, RGB15(11, 9, 11));
    fill_rect(14, 125, 212, 1, RGB15(22, 17, 15));
    for (int x = 42; x < 226; x += 28) fill_rect(x, 125, 1, 8, RGB15(5, 4, 6));
    draw_rect_outline(14, 125, 212, 8, RGB15(4, 3, 5));
    fill_rect(14, 133, 212, 1, RGB15(2, 2, 3));
    /* Wooden mantel shelf on corbels. */
    fill_rect(28, 23, 9, 8, RGB15(12, 7, 4));
    fill_rect(203, 23, 9, 8, RGB15(12, 7, 4));
    draw_rect_outline(28, 23, 9, 8, RGB15(5, 3, 2));
    draw_rect_outline(203, 23, 9, 8, RGB15(5, 3, 2));
    fill_rect(12, 16, 216, 2, RGB15(24, 15, 8));
    fill_rect(12, 18, 216, 4, RGB15(16, 9, 5));
    for (int x = 16; x < 226; x += 4) {
        if (fp_hash(x, 3) < 90) VRAM[19 * SCREEN_W + x] = RGB15(10, 5, 3);
        if (fp_hash(x, 9) < 70) VRAM[21 * SCREEN_W + x] = RGB15(21, 13, 7);
    }
    fill_rect(12, 22, 216, 1, RGB15(6, 3, 2));
    draw_rect_outline(12, 16, 216, 7, RGB15(5, 3, 2));
    /* Mantel clutter: crystal cluster. */
    fill_rect(27, 13, 26, 3, RGB15(8, 7, 11));
    fp_fill_tri(36, 13, 40, 2, 40, 13, RGB15(20, 12, 31));
    fp_fill_tri(40, 2, 44, 13, 40, 13, RGB15(14, 8, 26));
    fp_fill_tri(29, 13, 31, 6, 35, 13, RGB15(6, 24, 31));
    fp_fill_tri(44, 13, 48, 7, 48, 13, RGB15(28, 8, 24));
    fp_fill_tri(48, 7, 51, 13, 48, 13, RGB15(24, 10, 20));
    fp_fill_tri(33, 13, 36, 8, 38, 13, RGB15(8, 28, 24));
    draw_line_15(36, 13, 40, 2, RGB15(28, 24, 31));
    draw_line_15(29, 13, 31, 6, RGB15(20, 31, 31));
    draw_line_15(44, 13, 48, 7, RGB15(31, 20, 28));
    /* Stack of books. */
    fill_rect(58, 13, 26, 3, RGB15(16, 5, 8));
    fill_rect(60, 10, 22, 3, RGB15(4, 16, 18));
    fill_rect(62, 7, 18, 3, RGB15(14, 6, 20));
    draw_rect_outline(58, 13, 26, 3, RGB15(6, 2, 3));
    draw_rect_outline(60, 10, 22, 3, RGB15(2, 7, 8));
    draw_rect_outline(62, 7, 18, 3, RGB15(6, 3, 9));
    VRAM[14 * SCREEN_W + 62] = RGB15(28, 20, 7);
    VRAM[14 * SCREEN_W + 78] = RGB15(28, 20, 7);
    VRAM[11 * SCREEN_W + 64] = RGB15(28, 20, 7);
    VRAM[8 * SCREEN_W + 66] = RGB15(28, 20, 7);
    fill_rect(74, 10, 2, 6, RGB15(24, 6, 10)); /* bookmark ribbon */
    /* Framed mimic-egg portrait over the mantel. */
    fill_rect(103, 1, 34, 15, RGB15(20, 13, 6));
    fill_rect(106, 4, 28, 9, RGB15(4, 4, 10));
    VRAM[5 * SCREEN_W + 109] = RGB15(24, 26, 28);
    VRAM[11 * SCREEN_W + 130] = RGB15(18, 22, 28);
    VRAM[6 * SCREEN_W + 128] = RGB15(28, 20, 24);
    draw_filled_circle(120, 9, 4, RGB15(27, 24, 20));
    draw_filled_circle(120, 6, 3, RGB15(27, 24, 20));
    VRAM[5 * SCREEN_W + 117] = RGB15(10, 24, 28);
    VRAM[8 * SCREEN_W + 124] = RGB15(24, 8, 22);
    VRAM[11 * SCREEN_W + 118] = RGB15(25, 17, 5);
    for (int k = 0; k < 9; k++)
        VRAM[(10 - (k & 1)) * SCREEN_W + 116 + k] = RGB15(8, 5, 8); /* jagged mouth */
    VRAM[6 * SCREEN_W + 120] = RGB15(24, 18, 4); /* gold eye, glints in tick */
    draw_rect_outline(103, 1, 34, 15, RGB15(28, 20, 7));
    draw_rect_outline(106, 4, 28, 9, RGB15(10, 7, 3));
    /* Potion flasks. */
    draw_filled_circle(160, 11, 4, RGB15(10, 20, 26));
    fill_rect(158, 4, 4, 4, RGB15(16, 24, 28));
    fill_rect(158, 3, 4, 2, RGB15(20, 14, 7));
    VRAM[9 * SCREEN_W + 157] = RGB15(24, 31, 31);
    draw_filled_circle(170, 12, 3, RGB15(22, 7, 24));
    fill_rect(169, 6, 3, 4, RGB15(18, 14, 24));
    fill_rect(169, 5, 3, 2, RGB15(20, 14, 7));
    VRAM[10 * SCREEN_W + 168] = RGB15(31, 22, 28);
    /* Candles in brass holders (flames are drawn per frame). */
    fill_rect(188, 14, 12, 2, RGB15(20, 15, 5));
    fill_rect(201, 14, 12, 2, RGB15(20, 15, 5));
    fill_rect(191, 8, 5, 6, RGB15(28, 25, 20));
    fill_rect(204, 10, 5, 4, RGB15(26, 23, 19));
    fill_rect(191, 8, 1, 6, RGB15(31, 29, 24));
    fill_rect(204, 10, 1, 4, RGB15(29, 27, 22));
    VRAM[10 * SCREEN_W + 195] = RGB15(28, 25, 20); /* wax drips */
    VRAM[11 * SCREEN_W + 195] = RGB15(28, 25, 20);
    VRAM[12 * SCREEN_W + 208] = RGB15(26, 23, 19);
    VRAM[7 * SCREEN_W + 193] = RGB15(5, 4, 4);     /* wicks */
    VRAM[9 * SCREEN_W + 206] = RGB15(5, 4, 4);
}

static void fp_draw_log_diag(int x0, int y0, int x1, int y1, int seed) {
    int step = ((y1 - y0) << 8) / (x1 - x0);
    int yfp = y0 << 8;
    for (int x = x0; x <= x1; x++) {
        int yc = yfp >> 8;
        yfp += step;
        for (int dy = -3; dy <= 3; dy++) {
            uint16_t c;
            uint8_t n = fp_noise[(x * 13 + (dy + 3) * 29 + seed) & 255];
            if (dy == -3)      c = RGB15(24, 13, 6);
            else if (dy == -2) c = RGB15(18, 9, 4);
            else if (dy == 3)  c = RGB15(5, 2, 2);
            else if (dy == 2)  c = RGB15(9, 4, 2);
            else c = (n < 42) ? RGB15(7, 3, 2) : ((n > 228) ? RGB15(22, 12, 6) : RGB15(13, 6, 3));
            VRAM[(yc + dy) * SCREEN_W + x] = c;
        }
    }
    /* Cut ends with growth rings. */
    draw_filled_circle(x0, y0, 4, RGB15(20, 13, 7));
    draw_filled_circle(x0, y0, 3, RGB15(26, 19, 11));
    draw_filled_circle(x0, y0, 2, RGB15(19, 12, 6));
    VRAM[y0 * SCREEN_W + x0] = RGB15(28, 22, 14);
    draw_filled_circle(x1, y1, 4, RGB15(20, 13, 7));
    draw_filled_circle(x1, y1, 3, RGB15(26, 19, 11));
    draw_filled_circle(x1, y1, 2, RGB15(19, 12, 6));
    VRAM[y1 * SCREEN_W + x1] = RGB15(28, 22, 14);
}
static uint16_t fp_ember_color(int x) {
    int pulse = (fp_sin[((fireplace_frame >> 3) + (uint32_t)x) & 63u] + 127) >> 5;
    if (pulse < 2) return RGB15(16, 3, 1);
    if (pulse < 4) return RGB15(26, 7, 1);
    if (pulse < 6) return RGB15(31, 14, 2);
    return RGB15(31, 22, 5);
}
/* Grate pixels, so cached ember/crack updates never paint over the ironwork
 * now that the grate itself is only drawn once. */
static int fp_grate_covers(int x, int y) {
    if (x >= 60 && x <= 180 && ((y >= 99 && y <= 100) || (y >= 115 && y <= 116)))
        return 1; /* top and bottom rails */
    if (y >= 100 && y <= 116 && x >= 66 && x <= 175 && ((x - 66) % 18) < 2)
        return 1; /* bars */
    if (y >= 117 && y <= 118 && ((x >= 58 && x <= 65) || (x >= 174 && x <= 181)))
        return 1; /* feet */
    if (y >= 96 && y <= 100) { /* finials */
        for (int k = 0; k < 7; k++) {
            int dx = x - (67 + k * 18), dy = y - 98;
            if (dx * dx + dy * dy <= 4) return 1;
        }
    }
    return 0;
}
static void fp_fill_ember_rect(int x, int y, int w, int h, uint16_t col,
                               int skip_front_logs) {
    for (int py = y; py < y + h; py++)
        for (int px = x; px < x + w; px++) {
            if (fp_grate_covers(px, py)) continue;
            if (skip_front_logs &&
                (fp_log_covers(px, py, 50, 114, 126, 104) ||
                 fp_log_covers(px, py, 114, 104, 190, 114))) continue;
            VRAM[py * SCREEN_W + px] = col;
        }
}
/* Log bodies are static: draw them once instead of repainting them every
 * frame, which spilled past VBlank and tore against scanout (the remaining
 * log flicker). Ember/crack positions are cached on the first pass (they
 * used to be re-hashed, with software divisions, every single frame), and
 * updates are staggered: each ember is checked once per 8 frames and each
 * crack once per 16, which is exactly how often their pulse levels can
 * change, so the same colours land without a periodic work spike. */
static void fireplace_draw_logs(void) {
    int first = !fp_logs_drawn;
    if (first) fp_draw_log_diag(56, 108, 184, 106, 11); /* back log */
    int bi = 0;
    for (int x = 54; x < 188; x += 6, bi++) {      /* pulsing ember bed */
        if (first) {
            fp_ember_cy[bi] = (uint8_t)(112 + (int)(fp_hash(x, 7) & 3u));
            fp_ember_dark[bi] = (uint8_t)((fp_hash(x, 21) & 3u) == 0);
        }
        if (!first && ((fireplace_frame + (uint32_t)bi) & 7u) != 0) continue;
        uint16_t c = fp_ember_dark[bi] ? RGB15(8, 3, 2) : fp_ember_color(x);
        if (first || fp_ember_prev[bi] != c) {
            fp_fill_ember_rect(x, fp_ember_cy[bi], 5, 2, c, 1);
            fp_ember_prev[bi] = c;
        }
    }
    if (first) {
        fp_draw_log_diag(50, 114, 126, 104, 47);  /* crossed front logs */
        fp_draw_log_diag(114, 104, 190, 114, 83);
    }
    for (int k = 0; k < 28; k++) {            /* glowing cracks */
        if (first) {
            uint32_t h = fp_hash32(k, 19);
            int x = 58 + (int)(h % 124u), y = 106 + (int)((h >> 8) % 9u);
            fp_crack_x[k] = (uint8_t)x;
            fp_crack_y[k] = (uint8_t)y;
            fp_crack_ok[k] = (uint8_t)(fp_log_covers(x, y, 56, 108, 184, 106) ||
                                       fp_log_covers(x, y, 50, 114, 126, 104) ||
                                       fp_log_covers(x, y, 114, 104, 190, 114));
        }
        if (!fp_crack_ok[k]) continue;
        if (!first && ((fireplace_frame + (uint32_t)k) & 15u) != 0) continue;
        int x = fp_crack_x[k], y = fp_crack_y[k];
        int lvl = (fp_sin[((fireplace_frame >> 4) + (uint32_t)k * 9u) & 63u] + 127) >> 6;
        if (!first && fp_crack_prev[k] == (uint8_t)lvl) continue;
        fp_crack_prev[k] = (uint8_t)lvl;
        if (!fp_grate_covers(x, y))
            VRAM[y * SCREEN_W + x] = (lvl >= 2) ? RGB15(31, 18, 3) : RGB15(25, 10, 2);
        if (!fp_grate_covers(x + 1, y))
            VRAM[y * SCREEN_W + x + 1] = (lvl >= 1) ? RGB15(25, 7, 1) : RGB15(18, 5, 1);
    }
    int fi = 0;
    for (int x = 64; x < 178; x += 9, fi++) {        /* front embers */
        if (first)
            fp_front_ember_y[fi] = (uint8_t)(116 + (int)(fp_hash(x, 13) & 1u));
        if (!first && ((fireplace_frame + (uint32_t)fi) & 7u) != 0) continue;
        uint16_t c = fp_ember_color(x + 40);
        if (first || fp_front_ember_prev[fi] != c) {
            fp_fill_ember_rect(x, fp_front_ember_y[fi], 6, 2, c, 0);
            fp_front_ember_prev[fi] = c;
        }
    }
    fp_logs_drawn = 1;
}
static void fireplace_draw_grate(void) {
    if (fp_grate_drawn) return; /* static ironwork, like the logs */
    fp_grate_drawn = 1;
    uint16_t iron = RGB15(3, 3, 5), hi = RGB15(15, 15, 19);
    fill_rect(60, 99, 121, 2, iron);
    fill_rect(60, 99, 121, 1, hi);
    fill_rect(60, 115, 121, 2, iron);
    for (int x = 66; x <= 174; x += 18) {
        fill_rect(x, 100, 2, 17, iron);
        fill_rect(x, 100, 1, 17, hi);
        draw_filled_circle(x + 1, 98, 2, iron);
        VRAM[97 * SCREEN_W + x + 1] = hi;
    }
    fill_rect(58, 117, 8, 2, iron);
    fill_rect(174, 117, 8, 2, iron);
}

static inline int fp_advect_cell(int l, int c, int r, int cool, uint8_t n, int y) {
    /* Low heat diffuses less, so tendrils stay thin and wispy. */
    int avg = (c < 115) ? ((l + c * 6 + r) >> 3) : ((l + c * 2 + r) >> 2);
    avg -= cool + (n >> 6);
    /* Pinch-off: tips break into detached wisps. */
    if (avg > 26 && avg < 92 && y < 25) {
        if (n < 12) avg -= 16;
        else if (n > 244) avg += 9;
    }
    return (avg < 0) ? 0 : ((avg > 255) ? 255 : avg);
}

/* Simulate dst rows y_hi down to y_lo (inclusive). A full step is bottom
 * half then top half with the same fp_sim_frame, which is exactly what
 * the old single-pass loop did (it already ran bottom-up, so row 20 read
 * the just-updated row 21) -- splitting it over two frames changes the
 * timing, not the flame. do_base feeds the seven tongues into row 40. */
static void fireplace_sim_rows(int y_hi, int y_lo, int do_base) {
    uint32_t sf = fp_sim_frame;
    int sf_sh2 = (int)((sf >> 1) & 63u);
    if (do_base) {
        static const int8_t centers[7] = {9, 20, 31, 40, 49, 60, 71};
        static const int8_t drop[7] = {36, 15, 5, 0, 5, 15, 36};
        int cx[7], strength[7];
        int sf_div3 = (int)(sf & 63u);
        for (int k = 0; k < 7; k++) {
            cx[k] = centers[k] + (fp_sin[(sf_div3 + k * 11) & 63] >> 6);
            strength[k] = 238 + (fp_sin[(sf_sh2 + k * 17) & 63] >> 3) - drop[k];
        }
        int base_noise = (int)((sf * 13u) & 255u);
        for (int x = 0; x < FP_GRID_W; x++) {
            int best = 24;
            for (int k = 0; k < 7; k++) {
                int d = x - cx[k];
                if (d < 0) d = -d;
                int v = strength[k] - d * 11;
                if (v > best) best = v;
            }
            best += (fp_noise[base_noise] >> 4) - 8;
            base_noise = (base_noise + 37) & 255;
            if (x < 7) best -= (7 - x) * 11;
            else if (x > FP_GRID_W - 8) best -= (x - (FP_GRID_W - 8)) * 11;
            fp_base_row[x] = (uint8_t)(best < 0 ? 0 : (best > 255 ? 255 : best));
        }
        uint8_t *base = &fire_heat[(FP_GRID_H - 1) * FP_GRID_W];
        base[0] = (uint8_t)((fp_base_row[0] * 3 + fp_base_row[1]) >> 2);
        for (int x = 1; x < FP_GRID_W - 1; x++)
            base[x] = (uint8_t)((fp_base_row[x - 1] + fp_base_row[x] * 2 +
                                 fp_base_row[x + 1]) >> 2);
        base[FP_GRID_W - 1] = (uint8_t)((fp_base_row[FP_GRID_W - 2] +
                                        fp_base_row[FP_GRID_W - 1] * 3) >> 2);
    }
    int adv_noise0 = (int)((sf * 7u) & 255u);
    int wind2_sv = fp_sin[((sf >> 2) + 18u) & 63u];
    for (int y = y_hi; y >= y_lo; y--) {
        if ((y & 7) == 0) fp_poll_b();
        int height = (FP_GRID_H - 1) - y;
        int sv = fp_sin[(sf_sh2 + y * 3) & 63];
        int wind = (sv > 92) ? 1 : ((sv < -92) ? -1 : 0);
        if (y < 14) {
            if (wind2_sv > 100) wind++;
            else if (wind2_sv < -100) wind--;
        }
        uint8_t *src = &fire_heat[(y + 1) * FP_GRID_W];
        uint8_t *dst = &fire_heat[y * FP_GRID_W];
        int noise_idx = (y * 29 + adv_noise0) & 255;
        int cool_base = 3 + (height >> 5) + (y < 10 ? 1 : 0);
        /* Interior columns where sx-1 and sx+1 are both in bounds run
         * clamp-free through pointers; the few edge columns keep the
         * old clamped-neighbour behaviour. */
        int x_start = 1 - wind;
        int x_end = (FP_GRID_W - 2) - wind;
        if (x_start < 0) x_start = 0;
        if (x_end > FP_GRID_W - 1) x_end = FP_GRID_W - 1;
        for (int x = 0; x < x_start; x++) {
            int sx = x + wind;
            if (sx < 0) sx = 0;
            if (sx > FP_GRID_W - 1) sx = FP_GRID_W - 1;
            int xl = (sx > 0) ? sx - 1 : 0;
            int xr = (sx < FP_GRID_W - 1) ? sx + 1 : FP_GRID_W - 1;
            dst[x] = (uint8_t)fp_advect_cell(src[xl], src[sx], src[xr], cool_base,
                                             fp_noise[(noise_idx + x * 17) & 255], y);
        }
        {
            const uint8_t *s = src + x_start + wind;
            uint8_t *d = dst + x_start;
            int nidx = noise_idx + x_start * 17;
            for (int x = x_start; x <= x_end; x++) {
                *d++ = (uint8_t)fp_advect_cell(s[-1], s[0], s[1], cool_base,
                                               fp_noise[nidx & 255], y);
                s++;
                nidx += 17;
            }
        }
        for (int x = x_end + 1; x < FP_GRID_W; x++) {
            int sx = x + wind;
            if (sx < 0) sx = 0;
            if (sx > FP_GRID_W - 1) sx = FP_GRID_W - 1;
            int xl = (sx > 0) ? sx - 1 : 0;
            int xr = (sx < FP_GRID_W - 1) ? sx + 1 : FP_GRID_W - 1;
            dst[x] = (uint8_t)fp_advect_cell(src[xl], src[sx], src[xr], cool_base,
                                             fp_noise[(noise_idx + x * 17) & 255], y);
        }
    }
}
static void fireplace_sim_step(void) {
    fireplace_sim_rows(FP_GRID_H - 2, 21, 1);
    fireplace_sim_rows(20, 0, 0);
    fp_sim_frame++;
}
/* Repaint grid rows y0..y1 (inclusive). A cell is repainted only when
 * its heat moved enough since it was last painted to change the colour
 * visibly: tight in the tips and low glow, where the prismatic blend
 * shifts fast, loose in the saturated core. Tip hue repaint stays
 * staggered one cell in sixteen, so the prismatic cycling never lands
 * as one periodic spike. */
static void fireplace_render_rows(int y0, int y1) {
    int tip_hue_off = (int)(fireplace_frame >> 4);
    for (int y = y0; y <= y1; y++) {
        if ((y & 7) == 0) fp_poll_b();
        int inset = (y == 0) ? 4 : ((y == 1) ? 2 : 0); /* arch curve */
        int py = FP_Y0 + y * 2;
        uint8_t *heat_row = &fire_heat[y * FP_GRID_W];
        uint8_t *prev_row = &fp_prev[y * FP_GRID_W];
        const uint8_t *occl_row = (y >= 32)
            ? &fp_occl_cell[(y - 32) * FP_GRID_W] : (const uint8_t *)0;
        volatile uint32_t *vrow = &VRAM32[(py * SCREEN_W + FP_X0) >> 1];
        int row_hue = (y >> 3) + tip_hue_off;
        int tip_noise = y * 41;
        int fleck_noise = y * 17 + (int)((fireplace_frame * 3u) & 255u);
        for (int x = inset; x < FP_GRID_W - inset; x++) {
            int h = heat_row[x];
            int tip = (h >= 22 && h < 128 && y < 28);
            int ph = prev_row[x];
            if (ph != 0xFF) {
                int d = h - ph;
                if (d < 0) d = -d;
                if (d < ((h < 128) ? 4 : 10) &&
                    !(tip && (((x + y * 3 + (int)fireplace_frame) & 15) == 0)))
                    continue;
            }
            prev_row[x] = (uint8_t)(h > 254 ? 254 : h);
            uint16_t col = (h < 36) ? fp_low_pal[y][h] : fp_pal[h];
            if (tip) {
                /* Prismatic only where the flame is cooling into a tip;
                 * the cap fades the blend out at the bottom of the zone
                 * so there is no visible horizontal seam. */
                int blend = (125 - h) * 2 + (26 - y) * 3;
                int cap = (28 - y) * 11;
                uint8_t n = fp_noise[(x * 23 + tip_noise) & 255];
                if (blend > cap) blend = cap;
                blend += (n >> 4) - 8;
                if (blend < 0) blend = 0;
                if (blend > 215) blend = 215;
                int edge = (x < FP_GRID_W - 1 - x) ? x : FP_GRID_W - 1 - x;
                if (edge < 6) blend = (blend * edge * 43) >> 8;
                uint16_t tc = fp_tip_scaled[(h - 16) >> 3]
                                           [((x >> 2) + row_hue + (n >> 7)) & 31];
                col = fp_mix_fast(col, tc, blend);
            } else if (h > 205 && fp_noise[(x * 31 + fleck_noise) & 255] > 248) {
                col = RGB15(31, 31, 28); /* white-hot fleck in the core */
                prev_row[x] = 0xFF;     /* force repaint next render */
            }
            if (occl_row) {
                int mask = occl_row[x];
                if (mask == 0) {
                    uint32_t pair = ((uint32_t)col << 16) | (uint32_t)col;
                    vrow[x] = pair;
                    vrow[x + SCREEN_W / 2] = pair;
                } else if (mask != 15) {
                    int px = FP_X0 + x * 2;
                    for (int dy = 0; dy < 2; dy++)
                        for (int dx = 0; dx < 2; dx++)
                            if (!(mask & (1 << (dy * 2 + dx))))
                                VRAM[(py + dy) * SCREEN_W + px + dx] = col;
                }
            } else {
                uint32_t pair = ((uint32_t)col << 16) | (uint32_t)col;
                vrow[x] = pair;
                vrow[x + SCREEN_W / 2] = pair;
            }
        }
    }
}
static void fireplace_render(void) {
    fireplace_render_rows(0, FP_GRID_H - 1);
}
/* Same answer as fp_pixel_occluded for spark pixels, from the prebuilt
 * mask: the geometry version ran three software divisions per log, per
 * spark, per frame, which was a large slice of the slowdown. */
static int fp_spark_occluded(int x, int y) {
    if (y < FP_MASK_Y0) return 0;
    if (y < FP_MASK_Y0 + FP_MASK_H) return fp_occluded_px(x, y);
    return fp_pixel_occluded(x, y);
}
/* update=1 moves/respawns the sparks (once per full sim step, on the
 * bottom-half frame); update=0 only redraws them, for the top-half
 * frame whose render may have painted over spark pixels. Respawn used
 * two software divisions per dead spark; masks give the same ranges. */
static void fireplace_draw_sparks(int update) {
    if (update) fp_spark_tick++;
    for (int i = 0; i < FP_SPARKS; i++) {
        struct FpSpark *s = &fp_sparks[i];
        if (update && s->life) {
            int cellx = (s->x - FP_X0) >> 1, celly = (s->y - FP_Y0) >> 1;
            if (cellx >= 0 && cellx < FP_GRID_W && celly >= 0 && celly < FP_GRID_H)
                fp_prev[celly * FP_GRID_W + cellx] = 0xFF; /* erase trail next render */
            int celly2 = ((s->y + 1) - FP_Y0) >> 1;
            if (cellx >= 0 && cellx < FP_GRID_W && celly2 >= 0 && celly2 < FP_GRID_H && celly2 != celly)
                fp_prev[celly2 * FP_GRID_W + cellx] = 0xFF; /* tail pixel cell too */
            s->life--;
            s->y = (int16_t)(s->y - ((s->life & 1) ? 1 : 2));
            if ((fp_spark_tick & 1u) == 0) s->x = (int16_t)(s->x + s->vx);
            int sway = fp_sin[((fireplace_frame >> 2) + s->hue) & 63u];
            if (sway > 96) s->x++;
            else if (sway < -96) s->x--;
            if (s->y < 38 || s->x < 42 || s->x > 198) s->life = 0;
        }
        if (update && !s->life) {
            uint32_t h = fp_hash32(i, (int)fireplace_frame);
            if ((h & 3u) != 0) continue;
            int sx = (int)((h >> 8) & 127u);
            if (sx >= 124) sx -= 124;
            s->x = (int16_t)(58 + sx);
            s->y = (int16_t)(106 + (int)((h >> 16) & 7u));
            int vx = (int)((h >> 20) & 3u);
            s->vx = (int8_t)((vx == 3) ? 0 : vx - 1);
            s->life = (uint8_t)(34 + ((h >> 24) & 31u));
            s->hue = (uint8_t)(h & 31u);
        }
        if (!s->life) continue;
        /* Never in front of the logs/ember bed/grate: a spark there read
         * as a stray coloured orb floating in the foreground. It stays
         * hidden behind them and emerges into the open fire. */
        int show = !fp_spark_occluded(s->x, s->y);
        int show_tail = (s->life > 40 && s->y > 40 &&
                         !fp_spark_occluded(s->x, s->y + 1));
        if (!show && !show_tail) continue;
        uint16_t tc = fp_tip_pal[(s->hue + (fireplace_frame >> 4)) & 31u];
        int bright = 110 + s->life * 2;
        if (bright > 255) bright = 255;
        tc = RGB15(((tc & 31) * bright) >> 8,
                   (((tc >> 5) & 31) * bright) >> 8,
                   (((tc >> 10) & 31) * bright) >> 8);
        if (s->life > 44) tc = fp_mix(tc, RGB15(31, 31, 26), 120);
        if (show)
            VRAM[s->y * SCREEN_W + s->x] = tc;
        if (show_tail)
            VRAM[(s->y + 1) * SCREEN_W + s->x] = fp_mix(tc, RGB15(0, 0, 0), 140);
    }
}
static void fp_candle_flame(int cx, int base_y, int phase) {
    int sway = fp_sin[((fireplace_frame >> 2) + (uint32_t)phase) & 63u] >> 6;
    if (sway > 1) sway = 1;
    int slot = phase ? 1 : 0;
    if (sway == fp_candle_sway_prev[slot]) return; /* flame unchanged */
    fp_candle_sway_prev[slot] = sway;
    if (!fp_candle_bg_ready[slot]) {
        fp_candle_bg_ready[slot] = 1;
        int n = 0;
        for (int y = base_y - 7; y < base_y; y++)
            for (int x = cx - 3; x <= cx + 3; x++)
                fp_candle_bg[slot][n++] = fp_breast_color_at(x, y);
    }
    {
        int n = 0;
        for (int y = base_y - 7; y < base_y; y++)
            for (int x = cx - 3; x <= cx + 3; x++)
                VRAM[y * SCREEN_W + x] = fp_candle_bg[slot][n++];
    }
    static const int8_t wdt[5] = {1, 1, 1, 0, 0};
    for (int r = 0; r < 5; r++) {
        int y = base_y - 1 - r, w = wdt[r];
        uint16_t c = (r < 2) ? RGB15(31, 24, 6) : RGB15(31, 16, 2);
        for (int dx = -w; dx <= w; dx++)
            VRAM[y * SCREEN_W + cx + sway * (r >> 1) + dx] = c;
    }
    VRAM[(base_y - 2) * SCREEN_W + cx] = RGB15(31, 31, 20);
}
static void fireplace_draw_extras(void) {
    int bl = (fp_sin[(fireplace_frame >> 3) & 63u] + 127) >> 6;
    if (bl > 3) bl = 3;
    /* Firelight breathing on the inner jambs and hearth edge, repainted
     * only when the level actually changes. */
    if (bl != fp_glow_prev_bl) {
        fp_glow_prev_bl = bl;
        static const uint16_t jamb_glow[4] = {
            RGB15(11, 5, 3), RGB15(13, 6, 3), RGB15(16, 8, 4), RGB15(19, 10, 4)
        };
        for (int band = 0; band < 3; band++) {
            int lvl = bl + band - 1;
            if (lvl < 0) lvl = 0;
            if (lvl > 3) lvl = 3;
            fill_rect(39, 52 + band * 22, 1, 22, jamb_glow[lvl]);
            fill_rect(200, 52 + band * 22, 1, 22, jamb_glow[lvl]);
        }
        static const uint16_t hearth_glow[4] = {
            RGB15(18, 9, 4), RGB15(22, 12, 5), RGB15(26, 15, 6), RGB15(29, 19, 8)
        };
        for (int x = 64; x < 178; x += 16) {
            int lvl = bl + ((x >> 4) & 1);
            if (lvl > 3) lvl = 3;
            fill_rect(x, 118, 14, 2, hearth_glow[lvl]);
        }
    }
    /* No reflection streaks on the rug: they read as moving lines that
     * do not belong there, so the rug stays plain. */
    fp_candle_flame(193, 7, 0);
    fp_candle_flame(206, 9, 23);
    /* Crystal sparkle, one facet at a time. */
    static const struct { uint8_t x, y; uint16_t col; } pts[6] = {
        {39, 5, RGB15(20, 12, 31)}, {32, 9, RGB15(6, 24, 31)},
        {47, 10, RGB15(28, 8, 24)}, {41, 10, RGB15(14, 8, 26)},
        {35, 11, RGB15(8, 28, 24)}, {49, 12, RGB15(24, 10, 20)}
    };
    static int prev_pt = -1;
    int pt = (int)((fireplace_frame >> 4) % 6u);
    if (prev_pt >= 0 && prev_pt != pt)
        VRAM[pts[prev_pt].y * SCREEN_W + pts[prev_pt].x] = pts[prev_pt].col;
    if ((fireplace_frame & 15u) < 10u) {
        VRAM[pts[pt].y * SCREEN_W + pts[pt].x] = RGB15(31, 31, 28);
        prev_pt = pt;
    } else if (prev_pt >= 0) {
        VRAM[pts[prev_pt].y * SCREEN_W + pts[prev_pt].x] = pts[prev_pt].col;
        prev_pt = -1;
    }
    /* Bubble rising in the blue potion. */
    static int bub_prev_y = -1;
    int bub_y = 13 - (int)((fireplace_frame >> 3) % 5u);
    int bub_x = 160 + (int)((fireplace_frame >> 3) & 1u);
    if (bub_prev_y >= 0) {
        VRAM[bub_prev_y * SCREEN_W + 160] = RGB15(10, 20, 26);
        VRAM[bub_prev_y * SCREEN_W + 161] = RGB15(10, 20, 26);
    }
    VRAM[bub_y * SCREEN_W + bub_x] = RGB15(22, 31, 31);
    bub_prev_y = bub_y;
    /* The portrait's gold eye glints now and then. */
    VRAM[6 * SCREEN_W + 120] = ((fireplace_frame >> 5) & 1u)
        ? RGB15(31, 28, 10) : RGB15(24, 18, 4);
}
static void fireplace_draw_dynamic(void) {
    fireplace_render();
    fireplace_draw_sparks(1); /* behind the logs/grate, not in front */
    fireplace_draw_logs();
    fireplace_draw_grate();
    fireplace_draw_extras();
}
static void fireplace_tick(void);
static void fireplace_init(void) {
    fireplace_active = 1;
    fireplace_frame = 0;
    fp_sim_frame = 0;
    fp_phase = 0;
    fp_b_latched = 0;
    fp_spark_tick = 0;
    fp_candle_sway_prev[0] = 99;
    fp_candle_sway_prev[1] = 99;
    fireplace_build_tables();
    for (int i = 0; i < FP_GRID_W * FP_GRID_H; i++) {
        fire_heat[i] = 0;
        fp_prev[i] = 0xFF;
    }
    for (int i = 0; i < FP_SPARKS; i++) fp_sparks[i].life = 0;
    fp_logs_drawn = 0;
    fp_grate_drawn = 0;
    fp_glow_prev_bl = -1;
    for (int i = 0; i < 23; i++) fp_ember_prev[i] = 0xFFFFu;
    for (int i = 0; i < 13; i++) fp_front_ember_prev[i] = 0xFFFFu;
    for (int i = 0; i < 28; i++) fp_crack_prev[i] = 0xFFu;
    bgs_off();
    title_star_prev_valid = 0;
    /* Fade in from black over ~1 second (60 frames). Go fully black
     * BEFORE any fireplace pixels are drawn, build and warm the
     * scene behind the black, then run fireplace_tick() on every
     * frame of the fade: the fire is already alive as it reveals,
     * and the grey stone / fire pop-ins all happen unseen behind
     * the fade instead of on screen. B during the fade bails out
     * with the blend cleared so the menu is never left dark. */
    REG_BLDCNT = 0x00E4u;
    REG_BLDY = 16u;
    fireplace_draw_static();
    for (int i = 0; i < 12; i++) {
        fireplace_frame += 2;
        fireplace_sim_step();
    }
    fireplace_draw_dynamic();
    for (int f = 0; f < 60 && !fp_b_latched; f++) {
        vsync();
        REG_BLDY = (uint16_t)(16 - ((f * 16) / 59));
        fireplace_tick();
    }
    REG_BLDCNT = 0x0000u;
    REG_BLDY = 0x0000u;
}
static void fireplace_tick(void) {
    if (!fireplace_active) return;
    /* One half of the fire per frame: bottom rows 21..40, then top rows
     * 0..20, so a tick fits in a frame and input is sampled every frame
     * instead of every 2-3. fireplace_frame now advances once per frame
     * (it used to jump by 3 to compensate for the dropped frames), which
     * keeps candle sway, ember pulse and glow breathing at the same
     * speed; the sim still steps at the same rate as before, it is just
     * spread over the two frames. */
    fireplace_frame++;
    if (fp_phase == 0) {
        fireplace_sim_rows(FP_GRID_H - 2, 21, 1);
        fireplace_render_rows(21, FP_GRID_H - 1);
        fireplace_draw_sparks(1);
    } else {
        fireplace_sim_rows(20, 0, 0);
        fireplace_render_rows(0, 20);
        fireplace_draw_sparks(0); /* redraw any the top render painted over */
        fp_sim_frame++;
    }
    fp_phase ^= 1;
    fireplace_draw_logs();
    fireplace_draw_grate();
    fireplace_draw_extras();
}



/* === SCREENSAVER CAMERA (snow / mana rain / fairy dust) ===
 * D-pad Left/Right rotates the view (yaw, wraps all the way around),
 * Up/Down looks up/down (pitch, clamped). World points are rotated
 * into view space before projection, so depth parallax is real:
 * near flakes sweep past faster than far ones. */
static int ss_cam_yaw = 0;    /* 0..63, one full turn */
static int ss_cam_pitch = 0;  /* -10..10 (about -56..56 degrees) */
static int ss_cam_yaw_acc = 0;
static int ss_cam_pitch_acc = 0;
static void ss_cam_reset(void) {
    ss_cam_yaw = 0; ss_cam_pitch = 0;
    ss_cam_yaw_acc = 0; ss_cam_pitch_acc = 0;
    bgs_init_tables(); /* reciprocal table shared with the starfield */
}
static void ss_cam_update(int keys) {
    int yaw_dir = (keys & KEY_RIGHT) ? 1 : ((keys & KEY_LEFT) ? -1 : 0);
    int pitch_dir = (keys & KEY_UP) ? 1 : ((keys & KEY_DOWN) ? -1 : 0);
    if (yaw_dir == 0) ss_cam_yaw_acc = 0;
    else {
        ss_cam_yaw_acc += yaw_dir;
        if (ss_cam_yaw_acc >= 3) { ss_cam_yaw = (ss_cam_yaw + 1) & 63; ss_cam_yaw_acc = 0; }
        else if (ss_cam_yaw_acc <= -3) { ss_cam_yaw = (ss_cam_yaw + 63) & 63; ss_cam_yaw_acc = 0; }
    }
    if (pitch_dir == 0) ss_cam_pitch_acc = 0;
    else {
        ss_cam_pitch_acc += pitch_dir;
        if (ss_cam_pitch_acc >= 3) {
            if (ss_cam_pitch < 10) ss_cam_pitch++;
            ss_cam_pitch_acc = 0;
        } else if (ss_cam_pitch_acc <= -3) {
            if (ss_cam_pitch > -10) ss_cam_pitch--;
            ss_cam_pitch_acc = 0;
        }
    }
}
/* Rotate a world point into view space and project it.
 * Returns 1 when the point is in front of the camera. */
static int ss_cam_project(int x, int y, int z, int *out_sx, int *out_sy, int *out_rz) {
    int vx, vz1, vy, vz;
    if (ss_cam_yaw == 0) {
        vx = x; vz1 = z;
    } else {
        int syaw = fp_sin[ss_cam_yaw & 63];
        int cyaw = fp_sin[(ss_cam_yaw + 16) & 63];
        vx = (x * cyaw - z * syaw) / 127;
        vz1 = (x * syaw + z * cyaw) / 127;
    }
    if (ss_cam_pitch == 0) {
        vy = y; vz = vz1;
    } else {
        int sp = fp_sin[(ss_cam_pitch + 64) & 63];
        int cp = fp_sin[(ss_cam_pitch + 80) & 63];
        vy = (y * cp + vz1 * sp) / 127;
        vz = (-y * sp + vz1 * cp) / 127;
    }
    *out_rz = vz;
    if (vz < 20) { *out_sx = -1; *out_sy = -1; return 0; }
    if (vz <= BGS_Z_MAX) {
        /* No per-flake division: bgs_recip[vz] is ceil((90<<16)/vz), so
         * (|v| * recip) >> 16 is |v|*90/vz and *11/9 rescales the focal
         * length 90 -> 110. Within a pixel of the exact divide, and
         * division here is a 32-step software loop, which is what made
         * snow and mana rain lag (2 divides x 176 flakes a frame). */
        uint32_t recip = bgs_recip[vz];
        int ax = (vx < 0) ? -vx : vx;
        int ay = (vy < 0) ? -vy : vy;
        int ox = ((int)(((uint32_t)ax * recip) >> 16) * 11 + 4) / 9;
        int oy = ((int)(((uint32_t)ay * recip) >> 16) * 11 + 4) / 9;
        *out_sx = (SCREEN_W / 2) + ((vx < 0) ? -ox : ox);
        *out_sy = (SCREEN_H / 2) + ((vy < 0) ? -oy : oy);
    } else {
        *out_sx = (SCREEN_W / 2) + (vx * 110) / vz;
        *out_sy = (SCREEN_H / 2) + (vy * 110) / vz;
    }
    return 1;
}
/* Inverse of ss_cam_project's rotation: place a point that is at
 * view-space (vx, vy, vz) into the world, so respawns always enter
 * through the direction the viewer is currently facing. */
static void ss_cam_unproject(int vx, int vy, int vz, int *out_x, int *out_y, int *out_z) {
    int syaw = fp_sin[ss_cam_yaw & 63];
    int cyaw = fp_sin[(ss_cam_yaw + 16) & 63];
    int sp = fp_sin[(ss_cam_pitch + 64) & 63];
    int cp = fp_sin[(ss_cam_pitch + 80) & 63];
    int y = (vy * cp - vz * sp) / 127;
    int vz1 = (vy * sp + vz * cp) / 127;
    *out_x = (vx * cyaw + vz1 * syaw) / 127;
    *out_y = y;
    *out_z = (-vx * syaw + vz1 * cyaw) / 127;
}

/* === FAIRY DUST SCREENSAVER (stationary twinkling prismatic stars: small diamonds & orbs) === */
#define FD_COUNT 128
struct FairyDust {
    int16_t wx, wy, wz;      /* world position around the viewer */
    int16_t prev_x, prev_y;  /* last drawn screen position */
    uint8_t phase, hue, shape, speed, prev_valid;
};
static int fairy_dust_active = 0;
static uint32_t fairy_dust_frame = 0;
EWRAM_BSS static struct FairyDust fairy_dust[FD_COUNT];
static const uint16_t fd_palette[8] = {
    RGB15(31, 18, 28), RGB15(18, 31, 31), RGB15(31, 30, 14), RGB15(18, 31, 20),
    RGB15(24, 16, 31), RGB15(31, 22, 16), RGB15(14, 24, 31), RGB15(31, 31, 31)
};
static void fd_draw_star(int x, int y, int shape, int bright, uint16_t core, uint16_t halo, uint16_t bg) {
    if (bright <= 0) {
        /* Erase full small 3x3 cross footprint */
        VRAM[y * SCREEN_W + x] = bg;
        VRAM[y * SCREEN_W + (x - 1)] = bg;
        VRAM[y * SCREEN_W + (x + 1)] = bg;
        VRAM[(y - 1) * SCREEN_W + x] = bg;
        VRAM[(y + 1) * SCREEN_W + x] = bg;
        VRAM[(y - 1) * SCREEN_W + (x - 1)] = bg;
        VRAM[(y - 1) * SCREEN_W + (x + 1)] = bg;
        VRAM[(y + 1) * SCREEN_W + (x - 1)] = bg;
        VRAM[(y + 1) * SCREEN_W + (x + 1)] = bg;
        return;
    }
    /* Clear corners first so shape stays crisp */
    VRAM[(y - 1) * SCREEN_W + (x - 1)] = bg;
    VRAM[(y - 1) * SCREEN_W + (x + 1)] = bg;
    VRAM[(y + 1) * SCREEN_W + (x - 1)] = bg;
    VRAM[(y + 1) * SCREEN_W + (x + 1)] = bg;
    VRAM[y * SCREEN_W + x] = core;
    if (bright == 1) {
        VRAM[y * SCREEN_W + (x - 1)] = bg;
        VRAM[y * SCREEN_W + (x + 1)] = bg;
        VRAM[(y - 1) * SCREEN_W + x] = bg;
        VRAM[(y + 1) * SCREEN_W + x] = bg;
    } else if (shape == 1) {
        /* Small diamond (plus arms) */
        VRAM[y * SCREEN_W + (x - 1)] = halo;
        VRAM[y * SCREEN_W + (x + 1)] = halo;
        VRAM[(y - 1) * SCREEN_W + x] = halo;
        VRAM[(y + 1) * SCREEN_W + x] = halo;
    } else {
        /* Small soft orb (2x2 or tiny rounded dot) */
        VRAM[y * SCREEN_W + (x + 1)] = halo;
        VRAM[(y + 1) * SCREEN_W + x] = halo;
        VRAM[(y + 1) * SCREEN_W + (x + 1)] = halo;
        VRAM[y * SCREEN_W + (x - 1)] = bg;
        VRAM[(y - 1) * SCREEN_W + x] = bg;
    }
}
static void fairy_dust_init(void) {
    fairy_dust_active = 1;
    fairy_dust_frame = 0;
    ss_cam_reset();
    bgs_off();
    title_star_prev_valid = 0;
    clear_vram_fast(RGB15(0, 0, 2));
    uint32_t seed = 0xFA12D057u ^ (uint32_t)REG_VCOUNT;
    for (int i = 0; i < FD_COUNT; i++) {
        /* Scatter all the way around the viewer so rotating with
         * Left/Right always reveals more dust, never an empty side. */
        int radius = 55 + (int)umod_u32(lcg_next(&seed), 180u);
        int angle = (int)(lcg_next(&seed) & 63u);
        int sy = 2 + (int)umod_u32(lcg_next(&seed), SCREEN_H - 4);
        fairy_dust[i].wx = (int16_t)((fp_sin[angle] * radius) / 127);
        fairy_dust[i].wz = (int16_t)((fp_sin[(angle + 16) & 63] * radius) / 127);
        fairy_dust[i].wy = (int16_t)(((sy - 80) * radius) / 110);
        fairy_dust[i].prev_x = -1;
        fairy_dust[i].prev_y = -1;
        fairy_dust[i].prev_valid = 0;
        fairy_dust[i].phase = (uint8_t)(lcg_next(&seed) & 63u);
        fairy_dust[i].hue = (uint8_t)(lcg_next(&seed) & 7u);
        fairy_dust[i].shape = (uint8_t)(lcg_next(&seed) & 1u); /* 0 = orb, 1 = diamond */
        fairy_dust[i].speed = (uint8_t)(1 + (lcg_next(&seed) & 1u));
    }
}
static void fairy_dust_tick(void) {
    if (!fairy_dust_active) return;
    fairy_dust_frame++;
    const uint16_t bg = RGB15(0, 0, 2);
    for (int i = 0; i < FD_COUNT; i++) {
        struct FairyDust *d = &fairy_dust[i];
        int sx, sy, rz;
        int in_front = ss_cam_project(d->wx, d->wy, d->wz, &sx, &sy, &rz);
        if (!in_front || sx < 2 || sx > SCREEN_W - 3 || sy < 2 || sy > SCREEN_H - 3) {
            if (d->prev_valid) fd_draw_star(d->prev_x, d->prev_y, d->shape, 0, bg, bg, bg);
            d->prev_valid = 0;
            continue;
        }
        if (d->prev_valid && (d->prev_x != sx || d->prev_y != sy))
            fd_draw_star(d->prev_x, d->prev_y, d->shape, 0, bg, bg, bg);
        int tw = fp_sin[((fairy_dust_frame * d->speed) + d->phase) & 63u];
        uint16_t base = fd_palette[(d->hue + ((fairy_dust_frame >> 6) & 7u)) & 7u];
        if (rz > 180) base = dim_rgb15(base, 1); /* far dust sits back */
        if (tw > 80) {
            fd_draw_star(sx, sy, d->shape, 2, RGB15(31, 31, 31), base, bg);
        } else if (tw > 10) {
            fd_draw_star(sx, sy, d->shape, 2, base, dim_rgb15(base, 1), bg);
        } else if (tw > -55) {
            fd_draw_star(sx, sy, d->shape, 1, dim_rgb15(base, 1), bg, bg);
        } else {
            fd_draw_star(sx, sy, d->shape, 0, bg, bg, bg);
        }
        d->prev_x = (int16_t)sx;
        d->prev_y = (int16_t)sy;
        d->prev_valid = 1;
    }
}

/* === PORTAL RING SCREENSAVER (original ring-gate dial + surge + vortex) ===
 * Flicker-free design: the ring and stars are painted once, then only the pixels
 * that change are touched each frame. Screen shake / punch-in use the BG2 affine
 * registers, so they cost nothing and never tear.                                */
#define REG_BG2PA (*(volatile int16_t *)0x04000020)
#define REG_BG2PB (*(volatile int16_t *)0x04000022)
#define REG_BG2PC (*(volatile int16_t *)0x04000024)
#define REG_BG2PD (*(volatile int16_t *)0x04000026)
#define REG_BG2X  (*(volatile int32_t *)0x04000028)
#define REG_BG2Y  (*(volatile int32_t *)0x0400002C)

#define PR_CX        120
#define PR_CY        80
#define PR_VR        35          /* vortex radius */
#define PR_RING_R    62          /* outer radius of the ring body */
#define PR_TRACK_R   46          /* glyph track radius */
#define PR_GEM_R     56          /* lock-gem orbit radius */
#define PR_UNITS     252         /* ring angle units per full turn (36 glyphs x 7, 7 locks x 36) */
#define PR_GLYPHS    36
#define PR_LOCKS     7
#define PR_CHEVRON_ROT 36   /* rotate the lock pattern so chevron 7 sits at 12 o'clock */
#define PR_STARS     96
#define PR_MAXR      160
#define PR_IDX_W     73
#define PR_PAL_SETS  4

typedef struct {
    uint8_t  isq[25604];
    uint16_t ringlut[3846];
    uint8_t  vang[PR_IDX_W * PR_IDX_W + 3];
    uint8_t  vrad[PR_IDX_W * PR_IDX_W + 3];
    uint16_t pal[PR_PAL_SETS][1152];
} __attribute__((may_alias)) PrMem;
typedef char pr_mem_fits[(sizeof(PrMem) <= sizeof(float_bg_snapshot)) ? 1 : -1];
#define PRM ((PrMem *)(void *)float_bg_snapshot)

static const int8_t pr_sin[PR_UNITS] = { 0,3,6,9,13,16,19,22,25,28,31,34,37,40,43,46,49,52,55,58,61,64,66,69,72,74,77,79,82,84,86,89,91,93,95,97,99,101,103,105,107,108,110,112,113,114,116,117,118,119,120,121,122,123,124,124,125,126,126,126,127,127,127,127,127,127,127,126,126,126,125,124,124,123,122,121,120,119,118,117,116,114,113,112,110,108,107,105,103,101,99,97,95,93,91,89,86,84,82,79,77,74,72,69,66,63,61,58,55,52,49,46,43,40,37,34,31,28,25,22,19,16,13,9,6,3,0,-3,-6,-9,-13,-16,-19,-22,-25,-28,-31,-34,-37,-40,-43,-46,-49,-52,-55,-58,-61,-64,-66,-69,-72,-74,-77,-79,-82,-84,-86,-89,-91,-93,-95,-97,-99,-101,-103,-105,-107,-108,-110,-112,-113,-114,-116,-117,-118,-119,-120,-121,-122,-123,-124,-124,-125,-126,-126,-126,-127,-127,-127,-127,-127,-127,-127,-126,-126,-126,-125,-124,-124,-123,-122,-121,-120,-119,-118,-117,-116,-114,-113,-112,-110,-108,-107,-105,-103,-101,-99,-97,-95,-93,-91,-89,-86,-84,-82,-79,-77,-74,-72,-69,-66,-63,-61,-58,-55,-52,-49,-46,-43,-40,-37,-34,-31,-28,-25,-22,-19,-16,-13,-9,-6,-3 };
static const uint32_t pr_glyph_bits[PR_GLYPHS] = { 0x11DB94E,0x0A57EAA,0x1FAB884,0x158C55F,0x15AFC91,0x0AA92B1,0x11AA895,0x1F8C6A4,0x1B22B75,0x0E76D44,0x112549B,0x1172BEA,0x1F71231,0x0E8ABF1,0x1B246B1,0x0AAD555,0x0E2395F,0x118FEA4,0x1523AAE,0x1B891DB,0x0AA9095,0x0E2136E,0x1B212B5,0x045123F,0x158923B,0x1B27D44,0x158BAAE,0x0E71151,0x15746A4,0x0E76C8E,0x0A74544,0x1B212BF,0x0457DCE,0x11AC7E4,0x0A52BE4,0x1523944 };
static const uint8_t pr_addr[PR_LOCKS] = { 5, 22, 11, 30, 17, 2, 26 };

enum PrState {
    PR_S_INTRO = 0, PR_S_SPIN, PR_S_PAUSE, PR_S_LOCK, PR_S_HOLD, PR_S_SLAM,
    PR_S_OUT, PR_S_FLASH, PR_S_IN, PR_S_FLARE, PR_S_OPEN, PR_S_CLOSE
};

static int portal_active = 0;
static uint32_t portal_frame = 0;
static int pr_fade_frames = 60; /* 0..60: hardware fade-in from black */
static int pr_state, pr_timer, pr_k, pr_rem, pr_dir, pr_vel;
static int pr_off, pr_prev_off, pr_R, pr_amp, pr_zoom, pr_glow, pr_glow_drawn, pr_pal_set;
static int pr_overlay_dirty;
static int pr_spin_acc, pr_tph_acc, pr_star_acc[3]; /* 85%-speed fractional carries */
static uint32_t pr_rng = 12345u;
static int pr_tph = 0;
static uint8_t pr_gem_lvl[PR_LOCKS], pr_gem_drawn[PR_LOCKS], pr_latch[PR_LOCKS], pr_flash[PR_LOCKS];
static uint8_t pr_glyph_lit[PR_GLYPHS];
static uint16_t pr_bcol[25];
/* stars: x in 1/16 px, 3 depth layers drifting at different speeds */
static uint16_t pr_sx[PR_STARS];
static uint8_t  pr_sy[PR_STARS], pr_sl[PR_STARS];
static int16_t  pr_dx_[PR_STARS], pr_dy_[PR_STARS];
static uint16_t pr_dc[PR_STARS];

static __attribute__((unused)) uint32_t pr_rand(void) { pr_rng ^= pr_rng << 13; pr_rng ^= pr_rng >> 17; pr_rng ^= pr_rng << 5; return pr_rng; }
static int pr_wrap(int a) { while (a < 0) a += PR_UNITS; while (a >= PR_UNITS) a -= PR_UNITS; return a; }
static int pr_cos(int a) { return pr_sin[pr_wrap(a + 63)]; }
static int pr_sinv(int a) { return pr_sin[pr_wrap(a)]; }

static void pr_view(int zoom, int sx, int sy) {
    /* Keep mode-3 bitmap sampling at 1:1. Affine zoom/shake can sample beyond
       the 240x160 framebuffer and reveal stale VRAM as a ghost/reflection. The
       Stargate surge itself supplies the motion, so a stable viewport is cleaner. */
    (void)zoom; (void)sx; (void)sy;
    REG_BG2PA = 0x0100; REG_BG2PB = 0; REG_BG2PC = 0; REG_BG2PD = 0x0100;
    REG_BG2X = 0; REG_BG2Y = 0;
}
static void portal_stop(void) {
    portal_active = 0;
    pr_fade_frames = 60;
    REG_BLDCNT = 0x0000u; REG_BLDY = 0x0000u;
    REG_BG2PA = 0x100; REG_BG2PB = 0; REG_BG2PC = 0; REG_BG2PD = 0x100;
    REG_BG2X = 0; REG_BG2Y = 0;
}

static void pr_build_tables(void) {
    PrMem *m = PRM;
    int r = 0;
    for (int v = 0; v <= PR_MAXR * PR_MAXR; v++) { while ((r + 1) * (r + 1) <= v) r++; m->isq[v] = (uint8_t)r; }
    /* ring profile by radius (purely radial so it can be restored from d^2 alone) */
    for (int d2 = 0; d2 <= PR_RING_R * PR_RING_R; d2++) {
        int rr = m->isq[d2]; uint16_t c;
        if (rr <= PR_VR) c = 0;
        else switch (rr) {
            case 36: c = RGB15(2, 3, 5); break;
            case 37: c = RGB15(20, 23, 27); break;
            case 38: c = RGB15(15, 18, 23); break;
            case 39: c = RGB15(10, 12, 17); break;
            case 40: c = RGB15(1, 9, 11); break;
            case 41: c = RGB15(4, 5, 9); break;
            case 52: c = RGB15(1, 9, 11); break;
            case 53: c = RGB15(10, 12, 17); break;
            case 54: c = RGB15(14, 16, 22); break;
            case 55: c = RGB15(15, 18, 24); break;
            case 56: c = RGB15(15, 18, 24); break;
            case 57: c = RGB15(13, 15, 20); break;
            case 58: c = RGB15(10, 12, 16); break;
            case 59: c = RGB15(8, 9, 13); break;
            case 60: c = RGB15(15, 18, 24); break;
            case 61: c = RGB15(21, 24, 29); break;
            case 62: c = RGB15(3, 4, 7); break;
            default: c = (rr <= 51) ? RGB15(1, 2, 6) : RGB15(8, 9, 13); break;
        }
        m->ringlut[d2] = c;
    }
    /* vortex lookup: pseudo-angle (x3) and radius for every pixel of the disc */
    for (int dy = -PR_VR; dy <= PR_VR; dy++) for (int dx = -PR_VR; dx <= PR_VR; dx++) {
        int idx = (dy + 36) * PR_IDX_W + (dx + 36), d2 = dx * dx + dy * dy;
        if (d2 > PR_VR * PR_VR) { m->vang[idx] = 0; m->vrad[idx] = 0; continue; }
        int ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy, s = ax + ay, p = 0;
        if (s) {
            if (dx >= 0 && dy < 0)       p = (int)udiv_u32((uint32_t)ax * 16u, (uint32_t)s);
            else if (dx > 0 && dy >= 0)  p = 16 + (int)udiv_u32((uint32_t)ay * 16u, (uint32_t)s);
            else if (dx <= 0 && dy > 0)  p = 32 + (int)udiv_u32((uint32_t)ax * 16u, (uint32_t)s);
            else                         p = 48 + (int)udiv_u32((uint32_t)ay * 16u, (uint32_t)s);
        }
        m->vang[idx] = (uint8_t)((p * 3) & 63);
        m->vrad[idx] = m->isq[d2];
    }
    /* vortex palettes: 4 sets, set 0 normal, sets 1-3 progressively whiter (flare) */
    static const uint8_t K[4][3] = { {1, 3, 14}, {14, 3, 26}, {2, 21, 29}, {23, 30, 31} };
    static const uint8_t gain[18] = { 16, 16, 15, 15, 14, 14, 13, 13, 12, 12, 13, 13, 14, 14, 15, 16, 16, 16 };
    static const uint8_t wmix[18] = { 10, 8, 6, 5, 3, 2, 1, 0, 0, 0, 0, 0, 1, 1, 2, 4, 7, 10 };
    for (int s = 0; s < PR_PAL_SETS; s++) for (int b = 0; b < 18; b++) for (int p = 0; p < 64; p++) {
        int seg = p >> 4, f = p & 15; const uint8_t *A = K[seg], *B = K[(seg + 1) & 3];
        int c[3];
        for (int i = 0; i < 3; i++) {
            int v = (A[i] * (16 - f) + B[i] * f) >> 4;
            v = (v * gain[b]) >> 4;
            int w = wmix[b] + s * 4; if (w > 16) w = 16;
            v += ((31 - v) * w) >> 4;
            c[i] = v > 31 ? 31 : v;
        }
        m->pal[s][b * 64 + p] = RGB15(c[0], c[1], c[2]);
    }
    /* surge colours by distance behind the front */
    for (int k = 0; k < 25; k++) {
        uint16_t c;
        if (k < 2) c = RGB15(22, 27, 29);
        else if (k < 4) c = RGB15(17, 26, 29);
        else if (k < 7) c = RGB15(7, 24, 28);
        else if (k < 10) c = RGB15(3, 19, 28);
        else if (k < 14) c = RGB15(5, 11, 26);
        else if (k < 19) c = RGB15(10, 5, 21);
        else c = RGB15(6, 2, 13);
        pr_bcol[k] = c;
    }
}

/* ---- stars ---- */
static const uint8_t pr_tint[4][3] = { {31, 31, 31}, {24, 28, 31}, {31, 29, 24}, {27, 31, 29} };
static void pr_stars_init(void) {
    uint32_t s = 0x1234567u; int lay = 0;
    for (int i = 0; i < PR_STARS; i++) {
        int x, y;
        s = s * 1664525u + 1013904223u; x = (int)(((s >> 16) * 240u) >> 16);
        s = s * 1664525u + 1013904223u; y = (int)(((s >> 16) * 160u) >> 16);
        pr_sx[i] = (uint16_t)(x << 4); pr_sy[i] = (uint8_t)y; pr_sl[i] = (uint8_t)lay; if (++lay >= 3) lay = 0;
        pr_dx_[i] = -1; pr_dy_[i] = -1; pr_dc[i] = 0;
    }
}
static uint16_t pr_star_col(int i, int t) {
    int l = pr_sl[i], ph = (t * (1 + l) + i * 7) & 31, tri = ph < 16 ? ph : 31 - ph;
    int f = (l == 0 ? 4 : (l == 1 ? 7 : 9)) + ((tri * (l == 0 ? 5 : 7)) >> 4);
    const uint8_t *tc = pr_tint[i & 3];
    return RGB15((tc[0] * f) >> 4, (tc[1] * f) >> 4, (tc[2] * f) >> 4);
}
static void pr_stars_step(int t, int move) {
    /* Layer speeds 2/4/8 sixteenths per frame at 68% (the old 85%,
     * then another 20% slower), fractional part carried per layer. */
    int step[3] = { 0, 0, 0 };
    if (move) {
        static const uint8_t base_v[3] = { 2, 4, 8 };
        for (int l = 0; l < 3; l++) {
            int tot = base_v[l] * 68 + pr_star_acc[l];
            step[l] = tot / 100; pr_star_acc[l] = tot % 100;
        }
    }
    for (int i = 0; i < PR_STARS; i++) {
        if (move) {
            int nx = (int)pr_sx[i] - step[pr_sl[i]]; if (nx < 0) nx += 240 * 16;
            pr_sx[i] = (uint16_t)nx;
        }
        int x = pr_sx[i] >> 4, y = pr_sy[i];
        int dx = x - PR_CX, dy = y - PR_CY;
        int hidden = (dx * dx + dy * dy <= PR_RING_R * PR_RING_R);
        uint16_t col = pr_star_col(i, t);
        if (hidden) {
            if (pr_dx_[i] >= 0) { VRAM[pr_dy_[i] * SCREEN_W + pr_dx_[i]] = 0; pr_dx_[i] = -1; }
            continue;
        }
        if (pr_dx_[i] == x && pr_dy_[i] == y && pr_dc[i] == col) continue;
        if (pr_dx_[i] >= 0 && (pr_dx_[i] != x || pr_dy_[i] != y)) VRAM[pr_dy_[i] * SCREEN_W + pr_dx_[i]] = 0;
        VRAM[y * SCREEN_W + x] = col;
        pr_dx_[i] = (int16_t)x; pr_dy_[i] = (int16_t)y; pr_dc[i] = col;
    }
}

/* ---- shapes drawn with spans around the gate centre ----
 * mode 0: surge colours by distance behind `front`; mode 1: restore ring/background */
static void pr_band(int rin2, int rout, int front, int mode) {
    const uint8_t *isq = PRM->isq; const uint16_t *lut = PRM->ringlut;
    int rout2 = rout * rout;
    for (int dy = -rout; dy <= rout; dy++) {
        int py = PR_CY + dy; if (py < 0 || py >= SCREEN_H) continue;
        int dyy = dy * dy, hw = isq[rout2 - dyy];
        int ihw = -1;
        if (rin2 >= 0 && rin2 >= dyy) ihw = isq[rin2 - dyy];
        volatile uint16_t *row = VRAM + py * SCREEN_W;
        for (int seg = 0; seg < 2; seg++) {
            int xa, xb;
            if (ihw < 0) { if (seg) break; xa = PR_CX - hw; xb = PR_CX + hw; }
            else if (seg == 0) { xa = PR_CX - hw; xb = PR_CX - ihw - 1; }
            else               { xa = PR_CX + ihw + 1; xb = PR_CX + hw; }
            if (xa < 0) xa = 0;
            if (xb > SCREEN_W - 1) xb = SCREEN_W - 1;
            for (int px = xa; px <= xb; px++) {
                int dx = px - PR_CX, d2 = dx * dx + dyy;
                if (d2 <= rin2 || d2 > rout2) continue;
                if (mode == 0) {
                    int k = front - isq[d2];
                    if (k < 0) k = 0;
                    if (k > 24) k = 24;
                    row[px] = pr_bcol[k];
                }
                else row[px] = (d2 <= PR_RING_R * PR_RING_R) ? lut[d2] : 0;
            }
        }
    }
    if (mode == 1) {   /* stars that sit in the restored area */
        for (int i = 0; i < PR_STARS; i++) {
            if (pr_dx_[i] < 0) continue;
            int dx = pr_dx_[i] - PR_CX, dy = pr_dy_[i] - PR_CY, d2 = dx * dx + dy * dy;
            if (d2 > rin2 && d2 <= rout2) VRAM[pr_dy_[i] * SCREEN_W + pr_dx_[i]] = pr_dc[i];
        }
    }
}
__attribute__((unused)) static void pr_fill_vortex(uint16_t col) {
    const uint8_t *isq = PRM->isq;
    for (int dy = -PR_VR; dy <= PR_VR; dy++) {
        int hw = isq[PR_VR * PR_VR - dy * dy];
        volatile uint16_t *p = VRAM + (PR_CY + dy) * SCREEN_W + PR_CX - hw;
        for (int i = 0; i <= 2 * hw; i++) p[i] = col;
    }
}
static void pr_fill_glow(int g) {
    PrMem *m = PRM; uint16_t gp[PR_VR + 2];
    for (int r = 0; r <= PR_VR; r++) {
        int core = 36 - r; if (core < 0) core = 0;        /* brighter toward the middle */
        int lv = g + ((g * core) >> 5);
        int b = 4 + lv + (lv >> 1); if (b > 31) b = 31;
        int rr = 1 + (lv >> 1) + (r >= PR_VR - 1 ? 3 : 0), gg = 1 + (lv >> 1) + (r >= PR_VR - 1 ? 4 : 0);
        if (rr > 31) rr = 31;
        if (gg > 31) gg = 31;
        gp[r] = RGB15(rr, gg, b);
    }
    for (int dy = -PR_VR; dy <= PR_VR; dy++) {
        int hw = m->isq[PR_VR * PR_VR - dy * dy];
        volatile uint16_t *p = VRAM + (PR_CY + dy) * SCREEN_W + PR_CX - hw;
        const uint8_t *rad = m->vrad + (dy + 36) * PR_IDX_W + (36 - hw);
        for (int i = 0; i <= 2 * hw; i++) p[i] = gp[rad[i]];
    }
}
static void pr_draw_vortex(int t) {
    PrMem *m = PRM;
    int8_t rp[PR_VR + 2]; uint16_t rbw[PR_VR + 2];
    for (int r = 0; r <= PR_VR; r++) {
        int wob = pr_sin[pr_wrap(r * 9 + pr_tph)] >> 5;
        rp[r] = (int8_t)(((r * 3) >> 1) + wob - t * 2);
        rbw[r] = (uint16_t)((r >> 1) << 6);
    }
    const uint16_t *pal = m->pal[pr_pal_set];
    for (int dy = -PR_VR; dy <= PR_VR; dy++) {
        int hw = m->isq[PR_VR * PR_VR - dy * dy];
        volatile uint16_t *p = VRAM + (PR_CY + dy) * SCREEN_W + PR_CX - hw;
        const uint8_t *ang = m->vang + (dy + 36) * PR_IDX_W + (36 - hw);
        const uint8_t *rad = m->vrad + (dy + 36) * PR_IDX_W + (36 - hw);
        for (int i = 0; i <= 2 * hw; i++) {
            int r = rad[i];
            p[i] = pal[rbw[r] + ((ang[i] + rp[r]) & 63)];
        }
    }
}

/* ---- glyph track, locks ---- */
static void pr_glyph_put(int j, int off, uint16_t col, int erase) {
    int a = j * 7 + off; if (a >= PR_UNITS) a -= PR_UNITS;
    int gx = PR_CX + ((pr_sinv(a) * PR_TRACK_R) >> 7), gy = PR_CY - ((pr_cos(a) * PR_TRACK_R) >> 7);
    int q = (a < 32 || a >= 220) ? 0 : (a < 95 ? 1 : (a < 158 ? 2 : 3));
    uint32_t bits = pr_glyph_bits[j];
    for (int v = 0; v < 5; v++) for (int u = 0; u < 5; u++) {
        if (!((bits >> (v * 5 + u)) & 1u)) continue;
        int x, y;
        if (q == 0) { x = u; y = v; } else if (q == 1) { x = 4 - v; y = u; }
        else if (q == 2) { x = 4 - u; y = 4 - v; } else { x = v; y = 4 - u; }
        int px = gx - 2 + x, py = gy - 2 + y;
        uint16_t c = col;
        if (erase) { int dx = px - PR_CX, dy = py - PR_CY; c = PRM->ringlut[dx * dx + dy * dy]; }
        VRAM[py * SCREEN_W + px] = c;
    }
}
static void pr_draw_gem(int k) {
    static const uint16_t body[4] = { RGB15(2, 5, 7), RGB15(3, 24, 27), RGB15(30, 31, 31), RGB15(10, 31, 31) };
    static const uint16_t core[4] = { RGB15(1, 2, 3), RGB15(22, 31, 31), RGB15(31, 31, 31), RGB15(31, 31, 31) };
    int a = pr_wrap(k * 36 + PR_CHEVRON_ROT), lv = pr_gem_lvl[k];
    int gx = PR_CX + ((pr_sinv(a) * PR_GEM_R) >> 7), gy = PR_CY - ((pr_cos(a) * PR_GEM_R) >> 7);
    uint16_t frame = (lv >= 2) ? RGB15(24, 28, 31) : RGB15(11, 13, 18);
    for (int dy = -4; dy <= 4; dy++) for (int dx = -4; dx <= 4; dx++) {
        int d2 = dx * dx + dy * dy; if (d2 > 17) continue;
        VRAM[(gy + dy) * SCREEN_W + gx + dx] = (d2 > 12) ? frame : ((d2 <= 3) ? core[lv] : body[lv]);
    }
    pr_gem_drawn[k] = (uint8_t)(lv + 1);
}
static void pr_draw_latch(int k) {
    int st = pr_latch[k]; if (!st) return;
    int a = pr_wrap(k * 36 + PR_CHEVRON_ROT), sv = pr_sinv(a), cv = pr_cos(a);
    int hx = ((sv < 0 ? -sv : sv) < (cv < 0 ? -cv : cv)) ? 1 : 0;
    for (int r = 51; r >= (st >= 2 ? 46 : 49); r--) {
        int x = PR_CX + ((sv * r) >> 7), y = PR_CY - ((cv * r) >> 7);
        uint16_t c = (r > 47) ? RGB15(5, 27, 29) : RGB15(24, 31, 31);
        VRAM[y * SCREEN_W + x] = c;
        if (hx) VRAM[y * SCREEN_W + x + 1] = c; else VRAM[(y + 1) * SCREEN_W + x] = c;
    }
}
/* rf = radius of any surge front still on screen (0 = nothing in the way) */
static void pr_overlay(int rf, int moved) {
    if (rf < 42) {
        for (int j = 0; j < PR_GLYPHS; j++) {
            if (moved) pr_glyph_put(j, pr_prev_off, 0, 1);
            pr_glyph_put(j, pr_off, pr_glyph_lit[j] ? RGB15(4, 28, 30) : RGB15(15, 20, 26), 0);
        }
        pr_prev_off = pr_off;
    }
    if (rf < 47) for (int k = 0; k < PR_LOCKS; k++) pr_draw_latch(k);
    if (rf < 52) for (int k = 0; k < PR_LOCKS; k++) if (pr_gem_drawn[k] != pr_gem_lvl[k] + 1) pr_draw_gem(k);
}
static void pr_force_overlay(int rf) {
    for (int k = 0; k < PR_LOCKS; k++) pr_gem_drawn[k] = 0;
    pr_overlay(rf, 0);
}
static void pr_draw_scene(void) {
    const uint8_t *isq = PRM->isq; const uint16_t *lut = PRM->ringlut;
    clear_vram_fast(0);
    for (int dy = -PR_RING_R; dy <= PR_RING_R; dy++) {
        int hw = isq[PR_RING_R * PR_RING_R - dy * dy];
        volatile uint16_t *row = VRAM + (PR_CY + dy) * SCREEN_W + PR_CX;
        for (int dx = -hw; dx <= hw; dx++) row[dx] = lut[dx * dx + dy * dy];
    }
    for (int i = 0; i < PR_STARS; i++) { pr_dx_[i] = -1; pr_dy_[i] = -1; }
    pr_stars_step(((int)portal_frame * 68) / 100, 0);
    pr_force_overlay(0);
}

static void pr_reset_sequence(void) {
    for (int k = 0; k < PR_LOCKS; k++) { pr_gem_lvl[k] = 0; pr_latch[k] = 0; pr_flash[k] = 0; }
    for (int j = 0; j < PR_GLYPHS; j++) pr_glyph_lit[j] = 0;
    pr_state = PR_S_INTRO; pr_timer = 0; pr_k = 0; pr_amp = 0; pr_zoom = 256; pr_glow = 0; pr_glow_drawn = -1;
    pr_pal_set = 0; pr_vel = 0; pr_prev_off = pr_off;
    pr_draw_scene();
}
static void pr_start_spin(int k) {
    int g = pr_addr[k], tgt = pr_wrap(k * 36 + PR_CHEVRON_ROT - g * 7);
    pr_dir = (k & 1) ? -1 : 1;
    int d = pr_dir > 0 ? tgt - pr_off : pr_off - tgt;
    d = pr_wrap(d);
    if (d < 70) d += PR_UNITS;
    pr_rem = d; pr_vel = 0; pr_spin_acc = 0; pr_state = PR_S_SPIN; pr_timer = 0;
}

static void portal_init(void) {
    portal_active = 1; portal_frame = 0;
    /* Fade in from black over 60 frames: go black before the scene is
     * built so the menu never flashes the finished gate. */
    pr_fade_frames = 0;
    REG_BLDCNT = 0x00E4u; REG_BLDY = 16u;
    bgs_off(); title_star_prev_valid = 0;
    pr_build_tables();
    pr_stars_init();
    pr_rng = 0xA5C3E1u; pr_off = 0; pr_spin_acc = 0; pr_tph = 0; pr_tph_acc = 0;
    pr_star_acc[0] = pr_star_acc[1] = pr_star_acc[2] = 0;
    pr_view(256, 0, 0);
    pr_reset_sequence();
}

static void portal_tick(void) {
    if (!portal_active) return;
    portal_frame++;
    if (pr_fade_frames < 60) {
        pr_fade_frames++;
        REG_BLDY = (uint16_t)(16 - (pr_fade_frames * 16) / 60);
        if (pr_fade_frames >= 60) { REG_BLDCNT = 0x0000u; REG_BLDY = 0x0000u; }
    }
    /* Whole gate at 68% speed (the old 85%, then another 20% slower):
     * vortex phase and the time handed to vortex/stars are scaled
     * here, ring spin and star drift carry fractional steps, and
     * every state duration below is stretched with its curve
     * coefficients rescaled so each phase lands on the same endpoint. */
    pr_tph_acc += 272; pr_tph += pr_tph_acc / 100; pr_tph_acc %= 100;
    if (pr_tph >= PR_UNITS) pr_tph -= PR_UNITS;
    int t = ((int)portal_frame * 68) / 100;
    int moved = 0, rf = 0, st = pr_state;
    pr_timer++;
    /* Reset BG2 affine viewport during VBlank before heavy bitmap writes. */
    pr_view(256, 0, 0);

    switch (pr_state) {
    case PR_S_INTRO:
        if (pr_timer >= 161) pr_start_spin(0);
        break;
    case PR_S_SPIN: {
        int desired = (pr_rem >> 3) + 1; if (desired > 4) desired = 4;
        if (pr_timer & 1) { if (pr_vel < desired) pr_vel++; else if (pr_vel > desired) pr_vel--; }
        pr_spin_acc += pr_vel * 68;
        int step = pr_spin_acc / 100; pr_spin_acc %= 100;
        if (step > pr_rem) { step = pr_rem; pr_spin_acc = 0; }
        if (step > 0) { pr_off = pr_wrap(pr_off + pr_dir * step); pr_rem -= step; moved = 1; }
        if (pr_k == 6) {
            int a = pr_timer / 6;
            if (a > 2) a = 2;
            pr_amp = a;
            if (pr_timer > 11) pr_glow = pr_timer / 11;
        }
        if (pr_rem <= 0) { pr_state = (pr_k == 6) ? PR_S_HOLD : PR_S_PAUSE; pr_timer = 0; pr_vel = 0; }
    } break;
    case PR_S_PAUSE:
        if (pr_timer >= 11) { pr_state = PR_S_LOCK; pr_timer = 0; }
        break;
    case PR_S_LOCK:
        if (pr_timer == 1) { pr_glyph_lit[pr_addr[pr_k]] = 1; pr_gem_lvl[pr_k] = 2; pr_latch[pr_k] = 1; pr_overlay_dirty = 1; moved = 1; pr_prev_off = pr_off; }
        /* Brief impact rumble as each chevron seats, then settle cleanly. */
        if (pr_timer == 3) pr_amp = 3;
        if (pr_timer == 5) pr_amp = 1;
        if (pr_timer == 6) pr_amp = 3;
        if (pr_timer == 8) { pr_amp = 1; pr_latch[pr_k] = 2; pr_gem_lvl[pr_k] = 3; }
        if (pr_timer == 10) pr_amp = 0;
        if (pr_timer == 14) pr_gem_lvl[pr_k] = 1;
        if (pr_timer >= 26) { pr_k++; pr_start_spin(pr_k); }
        break;
    case PR_S_HOLD: {   /* final lock: everything rumbles and the opening swells with light */
        int ramp = pr_timer < 74 ? (pr_timer * 68) / 100 : 50;
        pr_amp = 2 + (ramp >> 4);
        pr_glow = 5 + (ramp >> 2) + ((pr_timer >> 1) & 1) * 2; if (pr_glow > 15) pr_glow = 15;
        pr_gem_lvl[6] = ((pr_timer / 6) & 1) ? 3 : 0;
        if (pr_timer >= 103) { pr_state = PR_S_SLAM; pr_timer = 0; }
    } break;
    case PR_S_SLAM:
        if (pr_timer == 1) { pr_glyph_lit[pr_addr[6]] = 1; pr_gem_lvl[6] = 2; pr_latch[6] = 2; pr_prev_off = pr_off; moved = 1; }
        pr_amp = 7 - ((pr_timer * 68) / 200); if (pr_amp < 3) pr_amp = 3;
        if (pr_timer == 9) pr_gem_lvl[6] = 1;
        if (pr_timer >= 20) {
            pr_state = PR_S_OUT; pr_timer = 0; pr_R = PR_VR + 1;
            /* Start the burst from a freshly composed gate, not the last
               impact frame; this prevents stale lower-screen afterimages. */
            pr_view(256, 0, 0);
            pr_draw_scene();
        }
        break;
    case PR_S_OUT: {
        /* Burst at 68% speed: OUT 18 -> 23 frames, curve coefficients
         * rescaled so it reaches the same radius/zoom/amp endpoints.
         * The trailing band is wider (34 vs 26) so the surge edge
         * gradient is longer and does not flicker as it expands. */
        int N = 23, f = pr_timer;
        int R = 36 + ((124 * f * (2 * N - f) * 123) >> 16); if (R > 160 || f >= N) R = 160;
        pr_zoom = 256 - ((f * 34 * 178) >> 12); pr_amp = 4 + ((f * 28) >> 8);
        {
            int rin = pr_R - 34;
            if (rin < PR_VR) rin = PR_VR;
            pr_band(rin * rin, R, R, 0);
        }
        pr_draw_vortex(t);
        pr_R = R;
        if (f >= N) { pr_state = PR_S_FLASH; pr_timer = 0; }
    } break;
    case PR_S_FLASH: {
        /* Softer flash: no full-white frame, five gentler steps down
         * so the screen edges do not strobe. */
        static const uint16_t fc[5] = { RGB15(23, 27, 29), RGB15(17, 23, 29), RGB15(11, 18, 27), RGB15(6, 9, 20), RGB15(3, 3, 12) };
        pr_amp = 6;
        clear_vram_fast(fc[pr_timer - 1 < 5 ? pr_timer - 1 : 4]);
        if (pr_timer >= 5) { pr_state = PR_S_IN; pr_timer = 0; pr_pal_set = 3; }
    } break;
    case PR_S_IN: {
        int N = 26, f = pr_timer; /* 21 -> 26 frames, coefficients rescaled */
        int R = 160 - ((125 * f * f * 97) >> 16);
        if (R < PR_VR || f >= N) R = PR_VR;
        pr_band(R * R, pr_R, R, 1);
        {
            int rin = R - 32;
            if (rin < PR_VR) rin = PR_VR;
            pr_band(rin * rin, R, R, 0);
        }
        pr_draw_vortex(t);
        pr_R = R; rf = R;
        pr_zoom = 222 + ((f * 34 * 158) >> 12); if (pr_zoom > 256) pr_zoom = 256; pr_amp = 5 - ((f * 30) >> 8);
        if (f >= N) { pr_state = PR_S_FLARE; pr_timer = 0; pr_R = PR_VR; rf = 0; pr_overlay_dirty = 1; }
    } break;
    case PR_S_FLARE: {
        pr_zoom = 256; pr_amp = (pr_timer < 23) ? 2 - (pr_timer / 9) : 0; if (pr_amp < 0) pr_amp = 0;
        pr_pal_set = 3 - (pr_timer / 18); if (pr_pal_set < 0) pr_pal_set = 0;
        pr_draw_vortex(t);
        if (pr_timer >= 70) { pr_state = PR_S_OPEN; pr_timer = 0; pr_pal_set = 0; }
    } break;
    case PR_S_OPEN:
        pr_draw_vortex(t);
        if (pr_timer >= 2648) { pr_state = PR_S_CLOSE; pr_timer = 0; pr_R = PR_VR; }
        break;
    case PR_S_CLOSE: {
        int N = 44, f = pr_timer; /* 35 -> 44 frames, coefficient rescaled */
        int R = PR_VR - ((PR_VR * f * f * 34) >> 16); if (R < 0 || f >= N) R = 0;
        pr_band(R * R, pr_R, R, 1);
        pr_band((R - 8 < 0) ? -1 : (R - 8) * (R - 8), R, R, 0);
        pr_R = R;
        if (f >= N) { pr_band(-1, PR_VR, 0, 1); pr_reset_sequence(); return; }
    } break;
    default: break;
    }

    /* opening glow while the gate is charging */
    if (pr_state == PR_S_SPIN || pr_state == PR_S_HOLD || pr_state == PR_S_SLAM) {
        if (pr_glow != pr_glow_drawn && pr_glow > 0) {
            int g = pr_glow; pr_glow_drawn = g;
            pr_fill_glow(g);
        }
    }

    /* Viewport already reset at start of VBlank to avoid tearing on lower half. */

    if (st != PR_S_CLOSE && st != PR_S_OUT && st != PR_S_FLASH && st != PR_S_IN) pr_stars_step(t, 1);
    if (st == PR_S_IN) pr_force_overlay(rf);
    else if (st != PR_S_OUT && st != PR_S_FLASH) {
        if (moved || pr_overlay_dirty) pr_overlay(0, moved);
        else for (int k = 0; k < PR_LOCKS; k++) if (pr_gem_drawn[k] != pr_gem_lvl[k] + 1) pr_draw_gem(k);
        pr_overlay_dirty = 0;
    }

    /* Tiny viewport jolt on each chevron impact; identity is restored next tick. */
    if (st == PR_S_LOCK && pr_timer >= 3 && pr_timer <= 8) {
        int sx = ((pr_timer == 3 || pr_timer == 6) ? ((pr_k & 1) ? 1 : -1) : 0);
        int sy = (pr_timer == 5 || pr_timer == 8) ? 1 : 0;
        REG_BG2X = sx * 256;
        REG_BG2Y = sy * 256;
    }
}

/* === 3D SNOWFALL SCREENSAVER === */
#define SNOW_COUNT 176 /* a little more snow, not much */
static int snow_active = 0;
struct SnowFlake { int16_t x, y, z; uint8_t speed, size; };
EWRAM_BSS static struct SnowFlake snowflakes[SNOW_COUNT];
static int16_t snow_prev_sx[SNOW_COUNT];
static int16_t snow_prev_sy[SNOW_COUNT];
static uint8_t snow_prev_sz[SNOW_COUNT];
static uint32_t snow_frame = 0;

/* Spawn inside the view frustum for the flake's depth. The old spawn picked
 * x/y in world units independent of z, so projection squeezed most flakes
 * into the centre columns (edges almost empty), far flakes popped in
 * mid-screen, and near flakes spent ages off-screen above/to the side:
 * the gaps. Picking a screen position first and back-projecting by z
 * fills the whole frame evenly at every depth. */
static void snow_respawn(struct SnowFlake *sf, uint32_t *seed, int from_top) {
    int vz;
    if (from_top) {
        vz = 24 + (int)umod_u32(lcg_next(seed), 220u);
    } else {
        /* Initial flakes biased far (max of two draws), like the steady
         * state where near flakes cross and leave quickly, so the first
         * seconds do not burst with big foreground flakes. */
        int z1 = 24 + (int)umod_u32(lcg_next(seed), 220u);
        int z2 = 24 + (int)umod_u32(lcg_next(seed), 220u);
        vz = (z1 > z2 ? z1 : z2);
    }
    int sx = (int)umod_u32(lcg_next(seed), 240u);
    int vx = ((sx - 120) * vz) / 110;
    int sy = from_top ? (-2 - (int)umod_u32(lcg_next(seed), 18u))
                      : (-20 + (int)umod_u32(lcg_next(seed), 180u));
    int ynum = (sy - 80) * vz;
    int vy = ynum / 110;
    if (ynum < 0 && (ynum % 110) != 0) vy--; /* floor: above, not on, the top edge */
    if (from_top) {
        /* Enter through the top of wherever the viewer is looking now,
         * so rotating never starves the facing direction of snow. */
        int wx, wy, wz;
        ss_cam_unproject(vx, vy, vz, &wx, &wy, &wz);
        sf->x = (int16_t)wx; sf->y = (int16_t)wy; sf->z = (int16_t)wz;
    } else {
        /* Initial field wraps all the way around the viewer. */
        int angle = (int)(lcg_next(seed) & 63u);
        sf->x = (int16_t)((fp_sin[angle] * vz) / 127);
        sf->z = (int16_t)((fp_sin[(angle + 16) & 63] * vz) / 127);
        sf->y = (int16_t)vy;
    }
    sf->speed = (uint8_t)(1 + (lcg_next(seed) & 1u));
    sf->size = (uint8_t)((vz < 90) ? 2 : 1);
}

static void snow_init(void) {
    snow_active = 1;
    snow_frame = 0;
    ss_cam_reset();
    bgs_off();
    title_star_prev_valid = 0;
    clear_vram_fast(RGB15(0, 0, 0));
    uint32_t seed = 0x510FA11u ^ (uint32_t)REG_VCOUNT;
    for (int i = 0; i < SNOW_COUNT; i++) {
        snow_respawn(&snowflakes[i], &seed, 0);
        snow_prev_sx[i] = -1;
        snow_prev_sy[i] = -1;
        snow_prev_sz[i] = 1;
    }
}

/* Direct 1x1 / 2x2 plot: fill_rect's clipping and pair logic cost more
 * than the pixels. Callers guarantee x is on screen and y + sz fits. */
static void snow_plot(int x, int y, int sz, uint16_t col) {
    int idx = y * SCREEN_W + x;
    VRAM[idx] = col;
    if (sz == 2) {
        if (x < SCREEN_W - 1) VRAM[idx + 1] = col;
        VRAM[idx + SCREEN_W] = col;
        if (x < SCREEN_W - 1) VRAM[idx + SCREEN_W + 1] = col;
    }
}

static void snow_tick(void) {
    if (!snow_active) return;
    snow_frame++;
    static uint32_t seed = 0x510FB22u;
    for (int i = 0; i < SNOW_COUNT; i++) {
        int px = snow_prev_sx[i], py = snow_prev_sy[i], psz = snow_prev_sz[i];
        struct SnowFlake *sf = &snowflakes[i];
        sf->y += sf->speed; /* gravity is world-down, whatever the camera does */
        if (((snow_frame + (uint32_t)i) & 7u) == 0u) sf->x += ((i & 1) ? 1 : -1);
        if (sf->y > 270) { /* fell past the world: re-enter in view */
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            snow_respawn(sf, &seed, 1);
            snow_prev_sx[i] = -1; snow_prev_sy[i] = -1;
            continue;
        }
        int sx, sy, rz;
        if (!ss_cam_project(sf->x, sf->y, sf->z, &sx, &sy, &rz) ||
            sx < 0 || sx >= SCREEN_W || sy < 0) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            snow_prev_sx[i] = -1; snow_prev_sy[i] = -1;
            continue;
        }
        if (sy >= SCREEN_H + 18) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            snow_respawn(sf, &seed, 1);
            snow_prev_sx[i] = -1; snow_prev_sy[i] = -1;
            continue;
        }
        int sz = (rz < 90) ? 2 : 1;
        if (sy + sz > SCREEN_H) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            snow_prev_sx[i] = -1; snow_prev_sy[i] = -1; snow_prev_sz[i] = (uint8_t)sz;
            continue;
        }
        if (px == sx && py == sy && psz == sz) continue;
        if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
        uint16_t col = (rz < 90) ? RGB15(31, 31, 31) : ((rz < 170) ? RGB15(21, 22, 26) : RGB15(12, 13, 18));
        snow_plot(sx, sy, sz, col);
        snow_prev_sx[i] = (int16_t)sx;
        snow_prev_sy[i] = (int16_t)sy;
        snow_prev_sz[i] = (uint8_t)sz;
    }
}

/* === 3D MANA RAIN SCREENSAVER (prismatic snow) === */
#define MANA_RAIN_COUNT SNOW_COUNT
static int mana_rain_active = 0;
EWRAM_BSS static struct SnowFlake mana_rain_flakes[MANA_RAIN_COUNT];
static int16_t mana_rain_prev_sx[MANA_RAIN_COUNT];
static int16_t mana_rain_prev_sy[MANA_RAIN_COUNT];
static uint8_t mana_rain_prev_sz[MANA_RAIN_COUNT];
static uint32_t mana_rain_frame = 0;
static uint16_t mana_pal_dim[8][3]; /* [hue][far, mid, near], built once */
static int mana_pal_ready = 0;

static void mana_rain_init(void) {
    mana_rain_active = 1;
    mana_rain_frame = 0;
    ss_cam_reset();
    bgs_off();
    title_star_prev_valid = 0;
    clear_vram_fast(RGB15(0, 0, 0));
    uint32_t seed = 0x4A1A8A1u ^ (uint32_t)REG_VCOUNT;
    for (int i = 0; i < MANA_RAIN_COUNT; i++) {
        snow_respawn(&mana_rain_flakes[i], &seed, 0);
        mana_rain_prev_sx[i] = -1;
        mana_rain_prev_sy[i] = -1;
        mana_rain_prev_sz[i] = 1;
    }
}

static void mana_rain_tick(void) {
    static const uint16_t prism_pal[8] = {
        RGB15(4, 28, 31), RGB15(6, 31, 14), RGB15(31, 18, 4), RGB15(24, 8, 31),
        RGB15(31, 8, 28), RGB15(31, 28, 6), RGB15(10, 18, 31), RGB15(28, 31, 31)
    };
    if (!mana_rain_active) return;
    mana_rain_frame++;
    if (!mana_pal_ready) {
        for (int i = 0; i < 8; i++) {
            mana_pal_dim[i][0] = scale_rgb15_pct(prism_pal[i], 45u);
            mana_pal_dim[i][1] = scale_rgb15_pct(prism_pal[i], 72u);
            mana_pal_dim[i][2] = prism_pal[i];
        }
        mana_pal_ready = 1;
    }
    static uint32_t seed = 0x4A1AB22u;
    for (int i = 0; i < MANA_RAIN_COUNT; i++) {
        int px = mana_rain_prev_sx[i], py = mana_rain_prev_sy[i], psz = mana_rain_prev_sz[i];
        struct SnowFlake *sf = &mana_rain_flakes[i];
        sf->y += sf->speed;
        if (((mana_rain_frame + (uint32_t)i) & 7u) == 0u) sf->x += ((i & 1) ? 1 : -1);
        if (sf->y > 270) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            snow_respawn(sf, &seed, 1);
            mana_rain_prev_sx[i] = -1; mana_rain_prev_sy[i] = -1;
            continue;
        }
        int sx, sy, rz;
        if (!ss_cam_project(sf->x, sf->y, sf->z, &sx, &sy, &rz) ||
            sx < 0 || sx >= SCREEN_W || sy < 0) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            mana_rain_prev_sx[i] = -1; mana_rain_prev_sy[i] = -1;
            continue;
        }
        if (sy >= SCREEN_H + 18) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            snow_respawn(sf, &seed, 1);
            mana_rain_prev_sx[i] = -1; mana_rain_prev_sy[i] = -1;
            continue;
        }
        int sz = (rz < 90) ? 2 : 1;
        if (sy + sz > SCREEN_H) {
            if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
            mana_rain_prev_sx[i] = -1; mana_rain_prev_sy[i] = -1; mana_rain_prev_sz[i] = (uint8_t)sz;
            continue;
        }
        int tier = (rz < 90) ? 2 : ((rz < 170) ? 1 : 0);
        uint16_t col = mana_pal_dim[(i + (int)(mana_rain_frame >> 3)) & 7][tier];
        if (px == sx && py == sy && psz == sz) {
            /* Colour cycles every 8 frames; repaint in place only then,
             * not every frame. */
            if ((mana_rain_frame & 7u) == 0u) snow_plot(sx, sy, sz, col);
            continue;
        }
        if (px >= 0 && py >= 0) snow_plot(px, py, psz, RGB15(0, 0, 0));
        snow_plot(sx, sy, sz, col);
        mana_rain_prev_sx[i] = (int16_t)sx;
        mana_rain_prev_sy[i] = (int16_t)sy;
        mana_rain_prev_sz[i] = (uint8_t)sz;
    }
}


/* === BEST CARDS SCREENSAVER ===
 * Cache the crisp, native-resolution front/back once for the selected card.
 * During the spin only the newly exposed edge columns are copied/cleared;
 * repainting the entire card every tick exceeded the GBA's VBlank budget and
 * caused the persistent visible flicker. */
static int best_card_active = 0;
static uint32_t best_card_frame = 0;
static int best_card_sel = 0;
static int best_card_angle = 0;       /* 0..63: one complete 360-degree turn */
static int best_card_prev_keys = 0;
static int best_card_spin_speed = 2;  /* 0 = still, 1..4 = faster; default is 2 */
static int best_card_spin_acc = 0;
static int best_card_manual_repeat = 0;
static int best_card_cache_valid = 0;
static int best_card_cache_side = -1;
static int best_card_cache_sel = -1;
static int best_card_prev_col0 = -1;
static int best_card_prev_col1 = -1;
/* One 88x116 RGB555 image, reused for both faces as the cosine sign
 * changes. EWRAM budget: it shares float_bg_snapshot instead of owning
 * 20 KB. Best Cards is a standalone slideshow screen (cache validity
 * is reset in best_card_init, leaving it fully redraws the widget
 * menu, and the snapshot is re-taken before every later use), so the
 * snapshot holds no live image while this cache is in use. */
#define BEST_CARD_COUNT 10
#define BEST_CARD_BG RGB15(0, 0, 2)
#define BEST_CARD_W 88
#define BEST_CARD_H 116
#define BEST_CARD_X ((SCREEN_W - BEST_CARD_W) / 2)
#define BEST_CARD_Y 20
#define best_card_cache float_bg_snapshot
static const uint8_t best_card_ids[BEST_CARD_COUNT] = { 91, 93, 92, 83, 97, 96, 86, 85, 15, 0 };

static void best_card_render_source(const struct Card *c, int show_back) {
    int x = BEST_CARD_X, y = BEST_CARD_Y, w = BEST_CARD_W, h = BEST_CARD_H;
    int is_field_wipe = (c->spell_effect == SPELL_BLACKHOLE &&
                         (c->kind == CARD_SPELL || c->kind == CARD_TRAP));
    uint16_t neon = is_field_wipe ? RGB15(17, 4, 25)
                                  : card_neon_color(c->kind, RGB15(4, 30, 31));
    uint16_t gold = is_field_wipe ? RGB15(11, 2, 19) : RGB15(31, 26, 6);
    uint16_t inner_col = gold;
    uint16_t fill = is_field_wipe ? RGB15(7, 1, 13)
                  : (c->kind == CARD_TRAP) ? RGB15(8, 2, 14)
                  : (c->kind == CARD_GEAR) ? RGB15(12, 8, 1)
                  : (c->kind == CARD_SPELL) ? RGB15(1, 4, 12) : RGB15(6, 3, 1);
    uint16_t art_fill = is_field_wipe ? RGB15(4, 0, 9) : RGB15(2, 3, 6);
    uint16_t name_fill = RGB15(1, 2, 4);
    /* Same full-art type colors: secret lighter purple, heal green,
     * continuous blue, damage spells red. */
    if (!is_field_wipe && c->kind == CARD_TRAP) {
        fill = RGB15(8, 2, 14); neon = RGB15(20, 8, 31); inner_col = RGB15(13, 5, 22);
    } else if (!is_field_wipe && c->kind == CARD_SPELL && c->spell_effect == SPELL_HEAL) {
        fill = RGB15(1, 9, 3); neon = RGB15(6, 31, 12); inner_col = RGB15(3, 20, 7);
    } else if (!is_field_wipe && c->kind == CARD_SPELL && c->spell_effect == SPELL_CONT) {
        fill = RGB15(1, 5, 16); neon = RGB15(6, 20, 31); inner_col = RGB15(3, 12, 24);
    } else if (!is_field_wipe && c->kind == CARD_SPELL &&
               (c->spell_effect == SPELL_FIREBOLT || c->spell_effect == SPELL_DIRECT) &&
               !(c->card_id == 1 && c->atk == 0 && c->hp == 0)) {
        fill = RGB15(10, 1, 2); neon = RGB15(31, 6, 6); inner_col = RGB15(18, 3, 4);
    } else if (!is_field_wipe && c->kind == CARD_GEAR) {
        fill = RGB15(12, 8, 1); neon = RGB15(31, 22, 4); inner_col = RGB15(20, 14, 2);
    } else if (!is_field_wipe && c->kind == CARD_CREATURE) {
        fill = RGB15(6, 3, 1); neon = RGB15(18, 11, 5); inner_col = RGB15(12, 7, 3);
    } else if (!is_field_wipe && c->kind == CARD_SPELL) {
        fill = RGB15(1, 4, 12); neon = RGB15(4, 16, 31); inner_col = RGB15(2, 10, 22);
    }

    fill_rect(x, y, w, h, fill);
    draw_rect_outline(x, y, w, h, neon);
    draw_rect_outline(x + 2, y + 2, w - 4, h - 4, inner_col);
    if (card_is_foil(c)) draw_prismatic_frame(x, y, w, h, 3);
    if (show_back) {
        draw_prismatic_card_back(x + 3, y + 3, w - 6, h - 6);
    } else {
        const char *nm = card_name(c);
        uint16_t title_col = gold;
        if (c->kind == CARD_SPELL && c->spell_effect == SPELL_HEAL) title_col = RGB15(12, 31, 14);
        else if (c->kind == CARD_SPELL &&
                 (c->spell_effect == SPELL_FIREBOLT || c->spell_effect == SPELL_DIRECT)) title_col = RGB15(31, 13, 13);
        int nlen = str_len_simple(nm);
        fill_rect(x + 4, y + 4, w - 8, 11, name_fill);
        if (nlen > 0 && nlen * 6 <= w - 10) {
            int tx = x + (w - nlen * 6) / 2;
            if (tx < x + 14 && nlen * 6 <= w - 24) tx = x + 14; /* clear of corner icon */
            draw_text_5x7(tx, y + 6, nm, 1, title_col);
        } else if (nlen > 0) {
            draw_text_fit(x + 14, y + 6, nm, w - 34, title_col);
        }

        int art_y = y + 18, art_h = h - 40;
        fill_rect(x + 5, art_y, w - 10, art_h, art_fill);
        draw_rect_outline(x + 5, art_y, w - 10, art_h, dim_rgb15(neon, 1));
        if (is_field_wipe) {
            /* Only mark: purple swirl, center-bottom. */
            draw_field_wipe_swirl(x + w / 2, y + h - 10, 5);
        } else {
            if (c->kind == CARD_SPELL && c->spell_effect == SPELL_CONT)
                draw_blue_infinity_icon(x + (w - 18) / 2, y + h - 15, 2);
            /* Monsters: no MN / type icon, small skill icon in the
             * very top-left like the mini card. Others: type icon. */
            if (c->kind == CARD_CREATURE) {
                if (c->flags) {
                    fill_rect(x + 2, y + 2, 11, 11, RGB15(1, 2, 4));
                    draw_rect_outline(x + 2, y + 2, 11, 11, neon);
                    draw_flag_icon(x + 4, y + 4, c->flags, 1);
                }
            } else {
                draw_card_type_icon_corner(c, x + 2, y + 2, neon);
            }
        }
        draw_mana_cost_bubble_small(x + w - 11, y + 11, (int)c->cost);
        {
            int by = y + h - 17;
            if (c->kind == CARD_GEAR) {
                /* Gear buffs: gold pluses, not sword / heart. */
                draw_gold_plus_icon(x + 8, by + 4, 3);
                draw_two_digits(x + 22, by, (int)c->atk, 2, RGB15(31, 24, 6));
                draw_gold_plus_icon(x + w - 42, by + 4, 3);
                draw_two_digits(x + w - 28, by, (int)c->hp, 2, RGB15(31, 24, 6));
            } else if (c->kind == CARD_CREATURE) {
                uint16_t stat_col = RGB15(31, 28, 12);
                draw_stat_icon(x + 7, by + 4, 0, 1);
                draw_two_digits(x + 19, by, (int)c->atk, 2, stat_col);
                if (c->flags)
                    draw_flag_icon(x + (w - 14) / 2, by, c->flags, 2);
                draw_stat_icon(x + w - 41, by + 4, 2, 1);
                draw_two_digits(x + w - 29, by, (int)c->hp, 2, stat_col);
            } else if (c->kind == CARD_SPELL && c->card_id != 1 && !is_field_wipe) {
                int v = (c->spell_effect == SPELL_HEAL) ? (int)c->hp : (int)c->atk;
                if (v > 0) draw_two_digits(x + (w - 24) / 2, by, v, 2,
                                          (c->spell_effect == SPELL_HEAL) ? RGB15(6, 31, 12) : RGB15(31, 14, 4));
            }
        }
    }
}

static void best_card_copy_cache_columns(int col0, int col1) {
    if (col0 < 0) col0 = 0;
    if (col1 >= BEST_CARD_W) col1 = BEST_CARD_W - 1;
    if (col0 > col1) return;
    for (int row = 0; row < BEST_CARD_H; row++) {
        volatile uint16_t *dst = VRAM + (BEST_CARD_Y + row) * SCREEN_W + BEST_CARD_X + col0;
        const uint16_t *src = best_card_cache + row * BEST_CARD_W + col0;
        for (int col = col0; col <= col1; col++) *dst++ = *src++;
    }
}

static void best_card_clear_columns(int col0, int col1) {
    if (col0 < 0) col0 = 0;
    if (col1 >= BEST_CARD_W) col1 = BEST_CARD_W - 1;
    if (col0 <= col1)
        fill_rect(BEST_CARD_X + col0, BEST_CARD_Y, col1 - col0 + 1, BEST_CARD_H, BEST_CARD_BG);
}

static void best_card_draw(void) {
    struct Card c;
    get_catalog_card(best_card_ids[best_card_sel], &c);
    int cosv = fp_sin[(best_card_angle + 16) & 63];
    int abs_cos = (cosv < 0) ? -cosv : cosv;
    int visible_w = 8 + (BEST_CARD_W - 8) * abs_cos / 127;
    if (visible_w > BEST_CARD_W) visible_w = BEST_CARD_W;
    int col0 = (BEST_CARD_W - visible_w) / 2;
    int col1 = col0 + visible_w - 1;
    int show_back = (cosv < 0);
    int rebuild = !best_card_cache_valid || best_card_cache_side != show_back || best_card_cache_sel != best_card_sel;
    uint16_t edge_col = show_back ? RGB15(31, 26, 6) : card_neon_color(c.kind, RGB15(4, 30, 31));

    if (rebuild) {
        /* Render/copy only on card changes or when crossing front/back. */
        best_card_render_source(&c, show_back);
        for (int row = 0; row < BEST_CARD_H; row++) {
            const volatile uint16_t *src = VRAM + (BEST_CARD_Y + row) * SCREEN_W + BEST_CARD_X;
            uint16_t *dst = best_card_cache + row * BEST_CARD_W;
            for (int col = 0; col < BEST_CARD_W; col++) dst[col] = src[col];
        }
        best_card_cache_valid = 1;
        best_card_cache_side = show_back;
        best_card_cache_sel = best_card_sel;
        if (col0 > 0) best_card_clear_columns(0, col0 - 1);
        if (col1 < BEST_CARD_W - 1) best_card_clear_columns(col1 + 1, BEST_CARD_W - 1);
    } else {
        /* Copy only columns that have just rotated into view. */
        if (col0 < best_card_prev_col0) best_card_copy_cache_columns(col0, best_card_prev_col0 - 1);
        else if (col0 > best_card_prev_col0) best_card_clear_columns(best_card_prev_col0, col0 - 1);
        if (col1 > best_card_prev_col1) best_card_copy_cache_columns(best_card_prev_col1 + 1, col1);
        else if (col1 < best_card_prev_col1) best_card_clear_columns(col1 + 1, best_card_prev_col1);
        /* Restore the old inner edge strokes from the cache before drawing
         * their new positions; otherwise they could linger as thin marks. */
        if (best_card_prev_col0 >= 0 && best_card_prev_col0 + 2 < BEST_CARD_W)
            best_card_copy_cache_columns(best_card_prev_col0 + 2, best_card_prev_col0 + 2);
        if (best_card_prev_col1 >= 2)
            best_card_copy_cache_columns(best_card_prev_col1 - 2, best_card_prev_col1 - 2);
    }

    best_card_prev_col0 = col0;
    best_card_prev_col1 = col1;
    /* Repaint the thin card outline and shadow only; these small writes stay
     * well inside VBlank and remain perfectly crisp at native pixel scale. */
    draw_rect_outline(BEST_CARD_X + col0, BEST_CARD_Y, visible_w, BEST_CARD_H, edge_col);
    if (visible_w >= 10)
        draw_rect_outline(BEST_CARD_X + col0 + 2, BEST_CARD_Y + 2, visible_w - 4, BEST_CARD_H - 4, RGB15(31, 26, 6));
    fill_rect(BEST_CARD_X - 8, BEST_CARD_Y + BEST_CARD_H + 2, BEST_CARD_W + 16, 6, BEST_CARD_BG);
    fill_rect(BEST_CARD_X + col0 + 4, BEST_CARD_Y + BEST_CARD_H + 3,
              (visible_w > 8) ? visible_w - 8 : 2, 3, RGB15(0, 0, 5));
}

static void best_card_draw_speed_label(void) {
    uint16_t ink = RGB15(18, 22, 31);
    char digit[2];
    digit[0] = (char)('0' + best_card_spin_speed);
    digit[1] = '\0';
    fill_rect(178, 4, 58, 10, BEST_CARD_BG);
    draw_text_5x7(180, 6, "SPD", 1, ink);
    draw_text_5x7(204, 6, digit, 1, RGB15(31, 26, 6));
}

static void best_card_init(void) {
    best_card_active = 1;
    best_card_frame = 0;
    /* Keep the chosen card and speed when the user leaves and re-enters. */
    best_card_angle = 0;
    best_card_spin_acc = 0;
    best_card_manual_repeat = 0;
    best_card_prev_keys = ~REG_KEYINPUT;
    best_card_cache_valid = 0;
    best_card_cache_side = -1;
    best_card_cache_sel = -1;
    best_card_prev_col0 = best_card_prev_col1 = -1;
    /* Best Cards is an isolated black showcase: no starfield underneath. */
    if (bgs_on) bgs_off();
    title_star_prev_valid = 0;
    clear_vram_fast(BEST_CARD_BG);
    draw_text_5x7((SCREEN_W - 10 * 6) / 2, 6, "BEST CARDS", 1, RGB15(31, 26, 6));
    {
        const char *hint = "L/R:CARD  LT/RT:SPD  UP/DN:TURN";
        draw_text_5x7((SCREEN_W - str_len_simple(hint) * 6) / 2, 148, hint, 1, RGB15(18, 22, 31));
    }
    best_card_draw_speed_label();
    best_card_draw();
}

static void best_card_tick(void) {
    if (!best_card_active) return;
    best_card_frame++;
    uint16_t keys = ~REG_KEYINPUT;
    uint16_t pressed = keys & ~(uint16_t)best_card_prev_keys;
    best_card_prev_keys = keys;
    int redraw = 0;

    if (pressed & KEY_R) { best_card_sel = (best_card_sel + 1) % BEST_CARD_COUNT; redraw = 1; }
    else if (pressed & KEY_L) { best_card_sel = (best_card_sel + BEST_CARD_COUNT - 1) % BEST_CARD_COUNT; redraw = 1; }

    /* Each left/right tap changes speed by exactly one notch. */
    int speed_changed = 0;
    if (pressed & KEY_RIGHT) {
        if (best_card_spin_speed < 4) { best_card_spin_speed++; speed_changed = 1; }
    } else if (pressed & KEY_LEFT) {
        if (best_card_spin_speed > 0) { best_card_spin_speed--; speed_changed = 1; }
    }
    if (speed_changed) best_card_draw_speed_label();

    /* Up/down rotate manually in small, repeatable one-step increments. */
    if (pressed & KEY_UP) {
        best_card_angle = (best_card_angle + 63) & 63;
        best_card_manual_repeat = 0;
        redraw = 1;
    } else if (pressed & KEY_DOWN) {
        best_card_angle = (best_card_angle + 1) & 63;
        best_card_manual_repeat = 0;
        redraw = 1;
    } else if (keys & (KEY_UP | KEY_DOWN)) {
        best_card_manual_repeat++;
        if (best_card_manual_repeat >= 8) {
            if (keys & KEY_UP) best_card_angle = (best_card_angle + 63) & 63;
            else best_card_angle = (best_card_angle + 1) & 63;
            best_card_manual_repeat = 0;
            redraw = 1;
        }
    } else {
        best_card_manual_repeat = 0;
    }

    /* Speed 2 advances one angle notch every other frame; zero still stops. */
    if (best_card_spin_speed > 0) {
        best_card_spin_acc += best_card_spin_speed;
        if (best_card_spin_acc >= 4) {
            best_card_spin_acc -= 4;
            best_card_angle = (best_card_angle + 1) & 63;
            redraw = 1;
        }
        if ((best_card_frame % 360u) == 0u) {
            best_card_sel = (best_card_sel + 1) % BEST_CARD_COUNT;
            redraw = 1;
        }
    }
    if (redraw) best_card_draw();
}

/* --- Hourglass widget: walnut, brass and prismatic sand ---
 * A starts the flow, A again flips the whole glass upside down (and
 * again, and again), R cycles the runtime 30 SEC -> 60 SEC -> 60 MIN.
 * Sand left is always measured in the physical top chamber, so a flip
 * swaps remaining <-> elapsed exactly like a real hourglass.
 *
 * Rendering: the clean scene (starfield background + body) lives in
 * the snapshot. Nothing is ever erased-and-redrawn on screen: sand
 * height changes re-render the body off-screen and blit the glass
 * rectangle, flip frames render into a crop buffer and blit that,
 * and per-frame motion (stream, grains, sparkles, twinkling stars)
 * is plotted pixels restored from the snapshot. No blinking. */
#define HG_CY 76
#define HG_TOP_Y 25
#define HG_NECK_TOP 72
#define HG_NECK_BOT 80
#define HG_BOT_Y 127
#define HG_FLIP_FRAMES 20
#define HG_GRAIN_MAX 40
#define HG_STARS 150
#define HG_CROP_X 56
#define HG_CROP_Y 12
#define HG_CROP_W 128
#define HG_CROP_H 128
static const int hg_durations[3] = { 30 * 60, 60 * 60, 60 * 60 * 60 };
static int hg_active = 0;
static int hg_running = 0;
static int hg_flipping = 0;
static int hg_flip_frame = 0;
static int hg_flip_prev_y0 = 12, hg_flip_prev_y1 = 139;
static int hg_orientation = 0;   /* 0 = cyan gem on top, 1 = magenta on top */
static int hg_duration_idx = 0;  /* 0 = 30 SEC, 1 = 60 SEC, 2 = 60 MIN */
static int hg_sand_left = 30 * 60;
static int hg_frame = 0;
static int hg_prev_pct = -1;
static int hg_prev_secs = -1;
struct HgGrain { int16_t x, y, vy; uint8_t life, hue; };
EWRAM_BSS static struct HgGrain hg_grains[HG_GRAIN_MAX];
static uint32_t hg_seed = 0xA5A5C0DEu;
/* Prismatic sand palette: [hue][dark, mid, bright] */
static const uint16_t hg_pal[8][3] = {
    { RGB15(15,4,6),  RGB15(23,6,9),   RGB15(31,8,12) },
    { RGB15(15,9,2),  RGB15(23,13,3),  RGB15(31,18,4) },
    { RGB15(15,14,3), RGB15(23,21,4),  RGB15(31,28,6) },
    { RGB15(5,15,7),  RGB15(7,23,10),  RGB15(10,31,14) },
    { RGB15(2,14,15), RGB15(3,21,23),  RGB15(4,28,31) },
    { RGB15(5,8,15),  RGB15(7,12,23),  RGB15(10,16,31) },
    { RGB15(12,5,15), RGB15(18,7,23),  RGB15(24,10,31) },
    { RGB15(15,5,14), RGB15(23,7,21),  RGB15(31,10,28) }
};
/* Stars: mostly white, a few warm / cyan / rose. [kind][dim..bright] */
static const uint16_t hg_star_pal[4][4] = {
    { RGB15(9,11,15),  RGB15(16,18,22), RGB15(23,25,28), RGB15(31,31,31) },
    { RGB15(12,9,5),   RGB15(19,14,8),  RGB15(26,20,12), RGB15(31,26,17) },
    { RGB15(5,10,13),  RGB15(8,16,20),  RGB15(13,23,27), RGB15(20,29,31) },
    { RGB15(12,7,11),  RGB15(18,11,16), RGB15(24,16,22), RGB15(30,21,27) }
};
static uint8_t hg_star_x[HG_STARS], hg_star_y[HG_STARS];
static uint8_t hg_star_phase[HG_STARS], hg_star_kind[HG_STARS];
static int hg_stars_ready = 0;
/* dynamic plotted pixels, restored from the snapshot each frame */
static uint8_t hg_plot_x[512], hg_plot_y[512];
static int hg_plot_n = 0;
/* off-screen render target: snapshot (full) or flip crop buffer */
static uint16_t *hg_tgt = 0;
static int hg_tgt_stride = SCREEN_W, hg_tgt_ox = 0, hg_tgt_oy = 0;
static int hg_tgt_w = SCREEN_W, hg_tgt_h = SCREEN_H;
static int hg_scale_cur = 100;

static int hg_duration(void) { return hg_durations[hg_duration_idx]; }
static int hg_pct_top(void) {
    int pct = (hg_sand_left * 100) / hg_duration();
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return pct;
}
static uint32_t hg_hash(int x, int y) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u;
    h ^= h >> 13;
    h *= 1274126177u;
    return h ^ (h >> 16);
}
static int hg_map_y(int y) {
    if (hg_scale_cur >= 100) return y;
    return HG_CY + ((y - HG_CY) * hg_scale_cur) / 100;
}
static void hg_span_mapped(int x0, int x1, int my, uint16_t col) {
    int ty = my - hg_tgt_oy;
    if (ty < 0 || ty >= hg_tgt_h) return;
    int tx0 = x0 - hg_tgt_ox, tx1 = x1 - hg_tgt_ox;
    if (tx0 < 0) tx0 = 0;
    if (tx1 >= hg_tgt_w) tx1 = hg_tgt_w - 1;
    if (tx1 < tx0) return;
    uint16_t *row = hg_tgt + ty * hg_tgt_stride;
    for (int x = tx0; x <= tx1; x++) row[x] = col;
}
static void hg_span(int x0, int x1, int y, uint16_t col) {
    hg_span_mapped(x0, x1, hg_map_y(y), col);
}
static void hg_px(int x, int y, uint16_t col) { hg_span(x, x, y, col); }
static void hg_fill(int x, int y, int w, int h, uint16_t col) {
    int y0 = hg_map_y(y), y1 = hg_map_y(y + h);
    if (y1 <= y0) y1 = y0 + 1;
    for (int my = y0; my < y1; my++) hg_span_mapped(x, x + w - 1, my, col);
}
/* Glass half-width by distance from the neck: narrow throat, fat belly,
 * slightly rounded outer end. */
static int hg_half(int d) {
    static const int8_t pts[9] = { 4, 10, 17, 23, 28, 32, 35, 36, 33 };
    if (d <= 0) return 4;
    if (d >= 48) return 33;
    int idx = d / 6, frac = d % 6;
    return pts[idx] + ((pts[idx + 1] - pts[idx]) * frac) / 6;
}
static int hg_glass_half_y(int y) {
    if (y <= HG_NECK_TOP) return hg_half(HG_NECK_TOP - y);
    return hg_half(y - HG_NECK_BOT);
}
static void hg_draw_centered(int y, const char *text, uint16_t col) {
    draw_text_5x7((SCREEN_W - str_len_simple(text) * 6) / 2, y, text, 1, col);
}
static void hg_append(char *buf, int *pos, const char *text) {
    while (*text) buf[(*pos)++] = *text++;
}
static void hg_append_num(char *buf, int *pos, int v) {
    if (v >= 10) buf[(*pos)++] = (char)('0' + v / 10);
    buf[(*pos)++] = (char)('0' + v % 10);
}
static void hg_append_num2(char *buf, int *pos, int v) {
    buf[(*pos)++] = (char)('0' + (v / 10) % 10);
    buf[(*pos)++] = (char)('0' + v % 10);
}
static void hg_restore_span(int y, int x0, int x1) {
    if (y < 0 || y >= SCREEN_H) return;
    if (x0 < 0) x0 = 0;
    if (x1 >= SCREEN_W) x1 = SCREEN_W - 1;
    volatile uint16_t *dst = VRAM + y * SCREEN_W + x0;
    const uint16_t *src = float_bg_snapshot + y * SCREEN_W + x0;
    int n = x1 - x0 + 1;
    if ((x0 & 1) && n > 0) { *dst++ = *src++; n--; }
    volatile uint32_t *dst32 = (volatile uint32_t *)dst;
    while (n >= 2) {
        *dst32++ = ((uint32_t)src[1] << 16) | (uint32_t)src[0];
        src += 2;
        n -= 2;
    }
    if (n > 0) *(volatile uint16_t *)dst32 = *src;
}
static void hg_draw_status(void) {
    char buf[28];
    int p = 0;
    hg_append(buf, &p, (hg_duration_idx == 0) ? "30 SEC" :
                       (hg_duration_idx == 1) ? "60 SEC" : "60 MIN");
    hg_append(buf, &p, "  ");
    if (hg_flipping) {
        hg_append(buf, &p, "FLIP");
    } else if (hg_running) {
        int secs = (hg_sand_left + 59) / 60;
        if (hg_duration_idx == 2) {
            hg_append_num2(buf, &p, secs / 60);
            hg_append(buf, &p, ".");
            hg_append_num2(buf, &p, secs % 60);
        } else {
            hg_append_num(buf, &p, secs);
        }
        hg_append(buf, &p, " LEFT");
    } else if (hg_sand_left <= 0) {
        hg_append(buf, &p, "DONE");
    } else {
        hg_append(buf, &p, "READY");
    }
    buf[p] = '\0';
    for (int y = 141; y <= 150; y++) hg_restore_span(y, 40, 199);
    hg_draw_centered(142, buf, hg_running ? RGB15(31, 28, 12) : RGB15(24, 28, 31));
    hg_prev_secs = (hg_sand_left + 59) / 60;
}

/* --- starfield background --- */
static void hg_build_stars(void) {
    uint32_t seed = 0x57A12u;
    for (int i = 0; i < HG_STARS; i++) {
        int x = 4 + (i % 40), y = 4 + ((i * 37) % 150);
        for (int tries = 0; tries < 24; tries++) {
            int cx = (int)(lcg_next(&seed) % SCREEN_W);
            int cy = (int)(lcg_next(&seed) % SCREEN_H);
            if (cx >= 54 && cx <= 186 && cy >= 9 && cy <= 143) continue;
            if (cy < 13 && cx >= 70 && cx <= 170) continue;
            if (cy >= 138 && cx >= 30 && cx <= 210) continue;
            x = cx; y = cy;
            break;
        }
        hg_star_x[i] = (uint8_t)x;
        hg_star_y[i] = (uint8_t)y;
        hg_star_phase[i] = (uint8_t)(lcg_next(&seed) & 127u);
        int r = (int)(lcg_next(&seed) % 100u);
        hg_star_kind[i] = (uint8_t)((r < 78) ? 0 : ((r < 86) ? 1 :
                                    ((r < 94) ? 2 : 3)));
    }
    hg_stars_ready = 1;
}
static int hg_star_level(int i) {
    int shift = (hg_star_phase[i] >= 64) ? 3 : 2;
    int v = fp_sin[((hg_frame >> shift) + hg_star_phase[i]) & 63];
    return (v > 70) ? 3 : ((v > 0) ? 2 : ((v > -70) ? 1 : 0));
}
static void hg_draw_star(int i) {
    int x = hg_star_x[i], y = hg_star_y[i];
    int lvl = hg_star_level(i);
    int kind = hg_star_kind[i];
    VRAM[y * SCREEN_W + x] = hg_star_pal[kind][lvl];
    if ((i % 17) == 0) {
        /* a few bright stars get a tiny cross glint at peak */
        static const int8_t arm[4][2] = { {-1,0}, {1,0}, {0,-1}, {0,1} };
        for (int a = 0; a < 4; a++) {
            int ax = x + arm[a][0], ay = y + arm[a][1];
            if (ax < 0 || ax >= SCREEN_W || ay < 0 || ay >= SCREEN_H) continue;
            VRAM[ay * SCREEN_W + ax] = (lvl == 3)
                ? hg_star_pal[kind][1]
                : float_bg_snapshot[ay * SCREEN_W + ax];
        }
    }
}
static void hg_draw_all_stars(void) {
    if (!hg_stars_ready) hg_build_stars();
    for (int i = 0; i < HG_STARS; i++) hg_draw_star(i);
}
static void hg_twinkle(void) {
    int start = (hg_frame * 25) % HG_STARS;
    for (int k = 0; k < 25; k++) hg_draw_star((start + k) % HG_STARS);
}
static void hg_render_background(void) {
    for (int y = hg_tgt_oy; y < hg_tgt_oy + hg_tgt_h; y++) {
        int b = 4 - (y >> 6);
        hg_span_mapped(0, SCREEN_W - 1, y, RGB15(0, 0, b));
    }
}

/* --- body: halo, glass, sand, pillars, caps --- */
static void hg_sand_row(int y, int x0, int x1, int shade) {
    int ty = hg_map_y(y) - hg_tgt_oy;
    if (ty < 0 || ty >= hg_tgt_h) return;
    uint16_t *row = hg_tgt + ty * hg_tgt_stride;
    for (int x = x0; x <= x1; x++) {
        int tx = x - hg_tgt_ox;
        if (tx < 0 || tx >= hg_tgt_w) continue;
        uint32_t h = hg_hash(x, y);
        /* golden sand with prismatic glitter mixed through it */
        int hue = ((h & 3u) != 0u) ? 2 : (int)((h >> 8) & 7u);
        int sh = shade;
        if ((h & 7u) == 0u && sh < 2) sh++;
        if ((h & 15u) == 8u && sh > 0) sh--;
        row[tx] = ((h & 127u) == 0u) ? (uint16_t)0x7FFF : hg_pal[hue][sh];
    }
}
static void hg_draw_diamond(int cx, int cy, int r, uint16_t col, uint16_t hi) {
    for (int dy = -r; dy <= r; dy++) {
        int ady = (dy < 0) ? -dy : dy;
        int w = r - ady;
        hg_span(cx - w, cx + w, cy + dy, (dy < 0) ? hi : col);
    }
    hg_px(cx, cy, 0x7FFF);
}
static void hg_draw_cap(int top, int flipped_visual) {
    int y0 = top ? 14 : 128;
    for (int row = 0; row < 11; row++) {
        int y = y0 + row;
        int inset;
        if (top) inset = (row < 3) ? (3 - row) : ((row > 8) ? (row - 8) : 0);
        else     inset = (row < 2) ? (2 - row) : ((row > 7) ? (row - 7) : 0);
        int light = top ? (10 - row) : row;
        uint16_t col = RGB15(8 + light, 5 + (light * 2) / 3, 3 + light / 3);
        hg_span(70 + inset, 169 - inset, y, col);
        for (int x = 70 + inset; x <= 169 - inset; x++) {
            uint32_t h = hg_hash(x, y * 3);
            if ((h & 31u) == 0u) hg_px(x, y, RGB15(6, 4, 2));
            else if ((h & 31u) == 1u) hg_px(x, y, RGB15(21, 14, 7));
        }
        hg_px(94, y, RGB15(5, 3, 2));
        hg_px(120, y, RGB15(5, 3, 2));
        hg_px(146, y, RGB15(5, 3, 2));
    }
    /* brass trim + corner plates with rivets */
    hg_span(72, 167, top ? 24 : 128, RGB15(28, 21, 7));
    hg_span(76, 163, top ? 14 : 138, RGB15(24, 18, 6));
    for (int side = 0; side < 2; side++) {
        int x = side ? 162 : 70;
        hg_fill(x, y0 + 2, 8, 7, RGB15(16, 12, 4));
        hg_span(x, x + 7, y0 + 2, RGB15(26, 20, 7));
        hg_px(x + 2, y0 + 4, RGB15(31, 26, 12));
        hg_px(x + 5, y0 + 6, RGB15(31, 26, 12));
    }
    int magenta = flipped_visual ^ (top ? 0 : 1);
    hg_draw_diamond(120, top ? 19 : 133, 5,
                    magenta ? hg_pal[7][1] : hg_pal[4][1],
                    magenta ? hg_pal[7][2] : hg_pal[4][2]);
    hg_draw_diamond(84, top ? 19 : 133, 3, hg_pal[2][1], hg_pal[2][2]);
    hg_draw_diamond(156, top ? 19 : 133, 3, hg_pal[2][1], hg_pal[2][2]);
}
static void hg_draw_pillars(int flipped_visual) {
    static const uint16_t wood[9] = {
        RGB15(5,3,2), RGB15(9,5,3), RGB15(13,8,4), RGB15(17,11,6),
        RGB15(20,13,7), RGB15(17,11,6), RGB15(13,8,4), RGB15(9,5,3),
        RGB15(5,3,2)
    };
    static const uint16_t brass[5] = {
        RGB15(12,8,2), RGB15(20,14,4), RGB15(28,21,7),
        RGB15(20,14,4), RGB15(12,8,2)
    };
    for (int side = 0; side < 2; side++) {
        int x = side ? 158 : 74;
        for (int s = 0; s < 9; s++) hg_fill(x + s, 24, 1, 104, wood[s]);
        for (int y = 36; y <= 116; y += 16) {
            hg_span(x, x + 8, y, RGB15(4, 2, 1));
            hg_span(x, x + 8, y + 1, RGB15(22, 15, 8));
        }
        /* brass collars */
        static const int collar_y[3] = { 24, 72, 123 };
        static const int collar_h[3] = { 5, 8, 5 };
        for (int c = 0; c < 3; c++)
            for (int r = 0; r < collar_h[c]; r++)
                hg_span(x - 2, x + 10, collar_y[c] + r,
                        brass[(r * 5) / collar_h[c]]);
        int magenta = side ^ flipped_visual;
        hg_draw_diamond(x + 4, HG_CY, 5,
                        magenta ? hg_pal[7][1] : hg_pal[4][1],
                        magenta ? hg_pal[7][2] : hg_pal[4][2]);
        hg_draw_diamond(x + 4, 44, 3, hg_pal[2][1], hg_pal[2][2]);
        hg_draw_diamond(x + 4, 108, 3, hg_pal[2][1], hg_pal[2][2]);
        /* brass claws reaching in to hold the glass */
        int claw_x = side ? 150 : 82;
        for (int r = 0; r < 5; r++) {
            hg_span(claw_x + (side ? r : 0), claw_x + (side ? r : 0) + 7 - r,
                    29 + r, brass[1 + (r & 1)]);
            hg_span(claw_x + (side ? r : 0), claw_x + (side ? r : 0) + 7 - r,
                    123 - r, brass[1 + (r & 1)]);
        }
    }
}
static void hg_render_body(int pct_top, int flipped_visual, int scale) {
    hg_scale_cur = scale;
    /* glass silhouette + interior */
    int last_my = -999;
    for (int y = HG_TOP_Y; y <= HG_BOT_Y; y++) {
        int my = hg_map_y(y);
        if (my == last_my) continue;
        last_my = my;
        int half = hg_glass_half_y(y);
        uint16_t in = (y < HG_CY) ? RGB15(1, 4, 8) : RGB15(1, 3, 7);
        hg_span_mapped(120 - half + 1, 120 + half - 2, my, in);
        hg_span_mapped(120 - half, 120 - half, my, RGB15(20, 28, 30));
        hg_span_mapped(120 - half + 1, 120 - half + 1, my, RGB15(8, 16, 20));
        hg_span_mapped(120 + half - 1, 120 + half - 1, my, RGB15(16, 20, 26));
        hg_span_mapped(120 + half - 2, 120 + half - 2, my, RGB15(6, 10, 16));
    }
    /* upper sand, funnel dip in the surface */
    int h_top = (pct_top * 46) / 100;
    last_my = -999;
    for (int i = 0; i < h_top; i++) {
        int y = (HG_NECK_TOP - 1) - i;
        int my = hg_map_y(y);
        if (my == last_my) continue;
        last_my = my;
        int half = hg_glass_half_y(y) - 2;
        int shade = (i > h_top - 4) ? 2 : ((i > h_top / 2) ? 1 : 0);
        hg_sand_row(y, 120 - half, 120 + half - 1, shade);
    }
    if (h_top > 3) {
        for (int d = 0; d < 3; d++) {
            int w = 5 - d;
            hg_span(120 - w / 2, 120 - w / 2 + w - 1,
                    HG_NECK_TOP - h_top + d, RGB15(1, 4, 8));
        }
    }
    /* lower sand: cone pile */
    int h_bot = ((100 - pct_top) * 46) / 100;
    last_my = -999;
    for (int r = 0; r < h_bot; r++) {
        int y = (HG_BOT_Y - 1) - r;
        int my = hg_map_y(y);
        if (my == last_my) continue;
        last_my = my;
        int max_half = hg_glass_half_y(y) - 2;
        int pile_half = 4 + h_bot - r;
        if (pile_half > max_half) pile_half = max_half;
        int shade = (r > h_bot - 4) ? 2 : ((r > h_bot / 3) ? 1 : 0);
        hg_sand_row(y, 120 - pile_half, 120 + pile_half - 1, shade);
    }
    if (pct_top > 0)
        hg_fill(118, HG_NECK_TOP, 4, HG_NECK_BOT - HG_NECK_TOP, hg_pal[2][1]);
    /* glass specular streaks */
    for (int y = HG_TOP_Y + 3; y <= HG_BOT_Y - 3; y++) {
        if (y > HG_NECK_TOP - 2 && y < HG_NECK_BOT + 2) continue;
        int half = hg_glass_half_y(y);
        if ((y & 3) != 0) hg_px(120 - half + 3, y, RGB15(24, 30, 31));
        if ((y & 1) == 0) hg_px(120 + half - 4, y, RGB15(12, 16, 24));
    }
    hg_draw_pillars(flipped_visual);
    hg_draw_cap(1, flipped_visual);
    hg_draw_cap(0, flipped_visual);
    /* brass collar ring around the throat */
    for (int dx = -7; dx <= 7; dx++) {
        int adx = (dx < 0) ? -dx : dx;
        hg_px(120 + dx, HG_CY - (7 - adx), RGB15(28, 21, 7));
        hg_px(120 + dx, HG_CY + (7 - adx), RGB15(28, 21, 7));
    }
    if (scale < 25) {
        /* edge-on mid-flip: one bright flash */
        hg_span_mapped(68, 171, HG_CY - 1, RGB15(24, 28, 30));
        hg_span_mapped(84, 155, HG_CY, 0x7FFF);
        hg_span_mapped(68, 171, HG_CY + 1, RGB15(16, 19, 22));
    }
    hg_scale_cur = 100;
}
static void hg_set_snapshot_target(void) {
    hg_tgt = float_bg_snapshot;
    hg_tgt_stride = SCREEN_W;
    hg_tgt_ox = 0; hg_tgt_oy = 0;
    hg_tgt_w = SCREEN_W; hg_tgt_h = SCREEN_H;
}
static void hg_render_scene_snapshot(void) {
    hg_set_snapshot_target();
    hg_render_background();
    hg_render_body(hg_pct_top(), hg_orientation, 100);
}
static void hg_blit_full(void) {
    for (int i = 0; i < (SCREEN_W * SCREEN_H) / 2; i++)
        VRAM32[i] = ((uint32_t)float_bg_snapshot[i * 2 + 1] << 16) |
                    (uint32_t)float_bg_snapshot[i * 2];
}
static void hg_blit_crop_from_snapshot(void) {
    for (int y = HG_CROP_Y; y < HG_CROP_Y + HG_CROP_H; y++)
        hg_restore_span(y, HG_CROP_X, HG_CROP_X + HG_CROP_W - 1);
}
static void hg_clear_grains(void) {
    for (int i = 0; i < HG_GRAIN_MAX; i++) hg_grains[i].life = 0;
}
static void hg_spawn_grain(void) {
    for (int i = 0; i < HG_GRAIN_MAX; i++) {
        if (hg_grains[i].life) continue;
        uint32_t r = lcg_next(&hg_seed) >> 16;
        hg_grains[i].x = (int16_t)(119 + (r & 1u));
        hg_grains[i].y = HG_NECK_BOT;
        hg_grains[i].vy = (int16_t)(1 + ((r >> 1) & 1u));
        hg_grains[i].life = 60;
        hg_grains[i].hue = (uint8_t)((r >> 2) & 7u);
        return;
    }
}
static void hg_plot_dyn(int x, int y, uint16_t col) {
    if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return;
    VRAM[y * SCREEN_W + x] = col;
    if (hg_plot_n < 512) {
        hg_plot_x[hg_plot_n] = (uint8_t)x;
        hg_plot_y[hg_plot_n] = (uint8_t)y;
        hg_plot_n++;
    }
}
static void hg_restore_dyn(void) {
    for (int i = 0; i < hg_plot_n; i++) {
        int x = hg_plot_x[i], y = hg_plot_y[i];
        VRAM[y * SCREEN_W + x] = float_bg_snapshot[y * SCREEN_W + x];
    }
    hg_plot_n = 0;
}
static void hg_draw_sparkles(int pct_top) {
    int h_top = (pct_top * 46) / 100;
    int h_bot = ((100 - pct_top) * 46) / 100;
    int pile_top = HG_BOT_Y - h_bot;
    for (int i = 0; i < 18; i++) {
        uint32_t h = hg_hash(i * 13 + 7, hg_frame >> 3);
        int x = 92 + (int)(h % 56u);
        int y = 30 + (int)((h >> 8) % 92u);
        int half = hg_glass_half_y(y) - 3;
        int dx = x - 120;
        if (dx < 0) dx = -dx;
        if (dx > half) continue;
        int in_sand = 0;
        if (y < HG_NECK_TOP && y >= HG_NECK_TOP - h_top) in_sand = 1;
        if (y >= pile_top && y < HG_BOT_Y) {
            int r = (HG_BOT_Y - 1) - y;
            int pile_half = 4 + h_bot - r;
            if (dx <= pile_half) in_sand = 1;
        }
        if (!in_sand) continue;
        hg_plot_dyn(x, y, ((h >> 16) & 3u) ? (uint16_t)0x7FFF
                                            : hg_pal[(h >> 20) & 7u][2]);
    }
}
static void hg_full_redraw(void) {
    hg_render_scene_snapshot();
    vsync();
    hg_blit_full();
    hg_plot_n = 0;
    hg_draw_centered(3, "HOURGLASS", RGB15(31, 26, 6));
    hg_draw_centered(151, "A START/FLIP  R TIME  B BACK", RGB15(18, 22, 28));
    hg_draw_all_stars();
    hg_draw_status();
}
static void hg_reset(void) {
    hg_running = 0;
    hg_flipping = 0;
    hg_flip_frame = 0;
    hg_orientation = 0;
    hg_frame = 0;
    hg_sand_left = hg_duration();
    hg_prev_pct = 100;
    hg_prev_secs = -1;
    hg_clear_grains();
    hg_full_redraw();
}
static void hourglass_init(void) {
    hg_active = 1;
    bgs_off();
    title_star_prev_valid = 0;
    hg_reset();
}
static void hourglass_restart(void) { hg_reset(); }
static void hourglass_cycle_duration(void) {
    hg_duration_idx = (hg_duration_idx + 1) % 3;
    hg_reset();
}
/* A: start the flow, then flip it upside down, then flip it back... */
static void hourglass_press_a(void) {
    if (hg_flipping) return;
    if (!hg_running && hg_sand_left > 0) {
        hg_running = 1;
        hg_draw_status();
        return;
    }
    hg_flipping = 1;
    hg_flip_frame = 0;
    hg_flip_prev_y0 = HG_CROP_Y;
    hg_flip_prev_y1 = HG_CROP_Y + HG_CROP_H - 1;
    hg_running = 0;
    hg_clear_grains();
    hg_restore_dyn();
    hg_draw_status();
}
static void hg_flip_tick(void) {
    hg_flip_frame++;
    if (hg_flip_frame >= HG_FLIP_FRAMES) {
        hg_flipping = 0;
        hg_orientation ^= 1;
        hg_sand_left = hg_duration() - hg_sand_left;
        if (hg_sand_left < 0) hg_sand_left = 0;
        hg_running = (hg_sand_left > 0);
        hg_clear_grains();
        hg_render_scene_snapshot();
        hg_blit_crop_from_snapshot();
        hg_plot_n = 0;
        hg_prev_pct = hg_pct_top();
        hg_draw_status();
        return;
    }
    int half = HG_FLIP_FRAMES / 2;
    int scale = (hg_flip_frame <= half)
              ? 100 - (hg_flip_frame * 100) / half
              : ((hg_flip_frame - half) * 100) / half;
    int after = (hg_flip_frame > half);
    int pct = hg_pct_top();
    if (after) pct = 100 - pct;
    /* render the squashed body off-screen into the mana coin buffer
     * (a different widget, never live at the same time) */
    hg_tgt = mana_coin_base;
    mana_coin_base_ready = 0;
    hg_tgt_stride = HG_CROP_W;
    hg_tgt_ox = HG_CROP_X; hg_tgt_oy = HG_CROP_Y;
    hg_tgt_w = HG_CROP_W; hg_tgt_h = HG_CROP_H;
    hg_render_background();
    hg_render_body(pct, hg_orientation ^ after, scale);
    int y0 = HG_CY - ((64 * scale) / 100) - 2;
    int y1 = HG_CY + ((64 * scale) / 100) + 2;
    if (y0 < HG_CROP_Y) y0 = HG_CROP_Y;
    if (y1 >= HG_CROP_Y + HG_CROP_H) y1 = HG_CROP_Y + HG_CROP_H - 1;
    int uy0 = (y0 < hg_flip_prev_y0) ? y0 : hg_flip_prev_y0;
    int uy1 = (y1 > hg_flip_prev_y1) ? y1 : hg_flip_prev_y1;
    for (int y = uy0; y <= uy1; y++) {
        const uint16_t *src = mana_coin_base + (y - HG_CROP_Y) * HG_CROP_W;
        volatile uint32_t *dst32 =
            (volatile uint32_t *)(VRAM + y * SCREEN_W + HG_CROP_X);
        for (int x = 0; x < HG_CROP_W; x += 2)
            *dst32++ = ((uint32_t)src[x + 1] << 16) | (uint32_t)src[x];
    }
    hg_flip_prev_y0 = y0;
    hg_flip_prev_y1 = y1;
}

static void hourglass_tick(void) {
    if (!hg_active) return;
    hg_frame++;
    hg_twinkle();
    if (hg_flipping) {
        hg_flip_tick();
        return;
    }
    int pct = hg_pct_top();
    if (hg_running) {
        if (hg_sand_left > 0) {
            hg_sand_left--;
            if (hg_sand_left == 0) {
                hg_running = 0;
                hg_clear_grains();
            } else if ((hg_frame & 1) == 0) {
                hg_spawn_grain();
            }
        }
        pct = hg_pct_top();
        int pile_top = HG_BOT_Y - ((100 - pct) * 46) / 100;
        for (int i = 0; i < HG_GRAIN_MAX; i++) {
            if (!hg_grains[i].life) continue;
            hg_grains[i].y = (int16_t)(hg_grains[i].y + hg_grains[i].vy);
            hg_grains[i].life--;
            if (hg_grains[i].y >= pile_top - 1) hg_grains[i].life = 0;
        }
        if (pct != hg_prev_pct) {
            /* sand level moved: re-render off-screen, blit the glass */
            hg_restore_dyn();
            hg_set_snapshot_target();
            hg_render_body(pct, hg_orientation, 100);
            for (int y = 24; y <= 128; y++) hg_restore_span(y, 82, 157);
            hg_prev_pct = pct;
        } else {
            hg_restore_dyn();
        }
        if (hg_running && pct > 0) {
            /* continuous stream with bright pulses running down it */
            for (int y = HG_NECK_BOT; y < pile_top; y++) {
                int pulse = (y - (hg_frame >> 1)) & 7;
                uint16_t col = (pulse < 2)
                    ? hg_pal[((y >> 3) + (hg_frame >> 4)) & 7][2]
                    : hg_pal[(y >> 3) & 7][1];
                hg_plot_dyn(119, y, col);
                hg_plot_dyn(120, y, col);
            }
            for (int dx = -3; dx <= 3; dx++) {
                if (((dx + hg_frame) & 1) == 0) continue;
                int y = pile_top - 1 - ((dx < 0) ? -dx : dx) / 2;
                if (y > HG_NECK_BOT)
                    hg_plot_dyn(120 + dx, y, hg_pal[(hg_frame >> 4) & 7][2]);
            }
        }
        for (int i = 0; i < HG_GRAIN_MAX; i++) {
            if (!hg_grains[i].life) continue;
            uint16_t col = hg_pal[(hg_grains[i].hue + (hg_frame / 6)) & 7][2];
            hg_plot_dyn(hg_grains[i].x, hg_grains[i].y, col);
            hg_plot_dyn(hg_grains[i].x + 1, hg_grains[i].y, col);
        }
        hg_draw_sparkles(pct);
        int secs = (hg_sand_left + 59) / 60;
        if (secs != hg_prev_secs || !hg_running) hg_draw_status();
        return;
    }
    /* idle / done: twinkling stars and settled-sand sparkles only */
    hg_restore_dyn();
    hg_draw_sparkles(pct);
}

static void draw_calc_overlay(void) {
    if (!calc_full_redraw) {
        draw_calc_lcd();
        if (calc_prev_cursor >= 0 && calc_prev_cursor != calc_cursor) {
            draw_calc_button(calc_prev_cursor, 0);
        }
        draw_calc_button(calc_cursor, 1);
        calc_prev_cursor = calc_cursor;
        calc_dirty = 0;
        return;
    }
    /* Palette inspired by retro 90s purple/blue/pink-cloud/yellow/lime calculator */
    uint16_t c_purple   = RGB15(11, 5, 20);
    uint16_t c_purp_hi  = RGB15(17, 9, 28);
    uint16_t c_purp_lo  = RGB15(6, 2, 12);
    uint16_t c_blue     = RGB15(2, 9, 23);
    uint16_t c_pink     = RGB15(27, 7, 14);
    uint16_t c_pink_hi  = RGB15(31, 13, 20);
    uint16_t c_lcd      = RGB15(19, 25, 17);
    uint16_t c_lcd_rim  = RGB15(9, 13, 9);
    uint16_t c_lcd_txt  = RGB15(1, 3, 2);
    uint16_t c_yellow   = RGB15(31, 28, 6);
    uint16_t c_yel_hi   = RGB15(31, 31, 20);
    uint16_t c_yel_lo   = RGB15(22, 18, 2);
    uint16_t c_green    = RGB15(13, 28, 5);
    uint16_t c_orange   = RGB15(31, 14, 2);
    uint16_t c_white    = 0x7FFF;
    (void)c_lcd; (void)c_lcd_rim; (void)c_lcd_txt; (void)c_yellow;
    (void)c_yel_hi; (void)c_yel_lo; (void)c_white; /* palette reserved, not drawn yet */

    int body_x = 56, body_y = 6, body_w = 128, body_h = 148;

    /* Left & right purple ribbed tubes */
    for (int i = 0; i < 8; i++) {
        int ty = body_y + 12 + i * 16;
        draw_filled_circle(body_x - 2, ty, 11, c_purp_lo);
        draw_filled_circle(body_x - 3, ty - 1, 9, c_purple);
        draw_filled_circle(body_x - 5, ty - 3, 4, c_purp_hi);

        draw_filled_circle(body_x + body_w + 1, ty, 10, c_purp_lo);
        draw_filled_circle(body_x + body_w + 1, ty - 1, 8, c_purple);
    }

    /* Main blue body */
    fill_rect(body_x, body_y + 4, body_w, body_h - 8, c_blue);
    draw_rect_outline(body_x, body_y + 4, body_w, body_h - 8, c_purp_hi);

    /* Lime green slime base at bottom with orange splat */
    fill_rect(body_x + 2, body_y + body_h - 16, body_w - 4, 12, c_green);
    draw_filled_circle(body_x + 22, body_y + body_h - 14, 7, c_green);
    draw_filled_circle(body_x + body_w - 22, body_y + body_h - 14, 7, c_green);
    draw_filled_circle(body_x + body_w / 2, body_y + body_h - 10, 6, c_orange);

    /* Decorative red knob + green dial arc on right side */
    draw_filled_circle(body_x + body_w + 4, body_y + 92, 13, c_green);
    draw_filled_circle(body_x + body_w + 4, body_y + 92, 9, c_pink);
    draw_filled_circle(body_x + body_w + 3, body_y + 91, 6, c_pink_hi);

    /* Pink cloud bezel framing big readable LCD */
    int lcd_x = body_x + 12, lcd_y = body_y + 18, lcd_w = body_w - 24, lcd_h = 26;
    draw_filled_circle(lcd_x + 14, lcd_y + 4, 12, c_pink);
    draw_filled_circle(lcd_x + 38, lcd_y + 1, 14, c_pink_hi);
    draw_filled_circle(lcd_x + 64, lcd_y + 2, 14, c_pink);
    draw_filled_circle(lcd_x + 88, lcd_y + 5, 12, c_pink);
    draw_filled_circle(lcd_x + 16, lcd_y + 22, 11, c_pink);
    draw_filled_circle(lcd_x + 48, lcd_y + 24, 12, c_pink);
    draw_filled_circle(lcd_x + 80, lcd_y + 22, 11, c_pink);
    fill_rect(lcd_x - 3, lcd_y - 3, lcd_w + 6, lcd_h + 6, c_pink);

    /* Big readable LCD screen */
    draw_calc_lcd();
    /* 4x5 Yellow Oval Button Grid */
    for (int idx = 0; idx < 20; idx++) {
        draw_calc_button(idx, idx == calc_cursor);
    }
    calc_prev_cursor = calc_cursor;
    calc_full_redraw = 0;
    calc_dirty = 0;
}

static void calc_handle_input(uint16_t pressed) {
    int r = calc_cursor / 4, c = calc_cursor % 4;
    if (pressed & KEY_RIGHT) { c = (c + 1) & 3; calc_cursor = r * 4 + c; calc_dirty = 1; }
    else if (pressed & KEY_LEFT) { c = (c + 3) & 3; calc_cursor = r * 4 + c; calc_dirty = 1; }
    else if (pressed & KEY_DOWN) { r = (r + 1 >= 5) ? 0 : r + 1; calc_cursor = r * 4 + c; calc_dirty = 1; }
    else if (pressed & KEY_UP) { r = (r - 1 < 0) ? 4 : r - 1; calc_cursor = r * 4 + c; calc_dirty = 1; }
    else if (pressed & KEY_A) { calc_press_btn(calc_cursor); }
    else if (pressed & KEY_B) { calc_reset_all(); }
}

int main(void) {
    /* GamePak prefetch + WS0 waitstates 3,1 (boot default is 4,2):
     * sequential ROM instruction fetch is the bottleneck for the heavy
     * screensaver loops, fireplace especially. */
    REG_WAITCNT = (uint16_t)((REG_WAITCNT & ~0x001Fu) | 0x4017u); /* 0x3 = safe SRAM timing */
    star_clock_init();
    bgs_init_tables();
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    sfx_init();
    uint16_t bg_color = RGB15(0,0,1), bar_color = RGB15(4,30,31), creature_color = RGB15(18,11,5);
    uint16_t cre_occ_fill = RGB15(1,2,4), trap_color = RGB15(20,8,31), trap_occ_fill = RGB15(1,2,4), mid_color = RGB15(10,26,31);
    uint16_t card_fill = RGB15(1,2,4), card_border = RGB15(4,30,31), glow_outer = RGB15(4,30,31), glow_inner = RGB15(4,30,31);
    uint32_t rng_seed = 0x5A17C029u;
    static uint32_t duel_sequence = 0;
    int skip_title = 0;
    int unload_to_menu = 0; /* 1 = casino unload lands on main menu instead of title */

    save_load();

reset_duel:
    /* Fresh timing entropy per match; all rolls, deck shuffles and opening
       hands consume this one unpredictable stream. */
    duel_sequence++;
    rng_seed = duel_entropy_seed(rng_seed
              ^ ((uint32_t)g_coin_anim_frame * 0x85EBCA6Bu)
              ^ (duel_sequence * 0x9E3779B9u)
              ^ ((uint32_t)REG_TM0CNT_L << 11));
    /* Full duel-state reset (prevents 2nd match instant-win / leftover mana/coin/fatigue) */
    g_ai_mana = 0; g_ai_max_mana = 0; g_ai_temp_mana = 0;
    g_ai_has_coin = 0; g_plr_fatigue = 0;
    hud_plr_mana = 0; hud_plr_max_mana = 0;
    int plr_hp = MAX_HP, ai_hp = MAX_HP, plr_gy = 0, ai_gy = 0, creatures_summoned_this_turn = 0; (void)creatures_summoned_this_turn;
    int plr_mana = 0, plr_max_mana = 0, ai_mana = 0, ai_max_mana = 0;
    (void)ai_mana; (void)ai_max_mana;
    int plr_temp_mana = 0; /* The Coin / Innervate style temporary mana */
    /* Two independent rolls that each advance the shared seed */
    int plr_d20 = roll_d20_1_to_20(&rng_seed);
    int ai_d20 = roll_d20_1_to_20(&rng_seed);
    /* Guarantee no permanent first-roll ties that always favor the same side */
    if (plr_d20 == ai_d20) {
        ai_d20 = 1 + (int)umod_u32(lcg_next(&rng_seed) >> 4, 20u);
        if (ai_d20 == plr_d20) ai_d20 = (plr_d20 % 20) + 1;
    }
    enum DuelPhase duel_phase = skip_title ? PHASE_D20_ROLL : PHASE_TITLE;
    enum DuelPhase first_turn_phase = (plr_d20 >= ai_d20) ? PHASE_PLR_TURN : PHASE_AI_TURN;
    int plr_first_turn_skip_draw = (first_turn_phase == PHASE_PLR_TURN) ? 1 : 0;

    int hand_count = 0, plr_deck_pos = 0, ai_deck_pos = 0;
    EWRAM_BSS static struct Card plr_deck[DECK_SIZE]; /* 100 cards: kept off the small stack */
    struct Card hand[MAX_HAND], ai_deck[AI_DECK_SIZE];
    struct Card plr_cre[ZONE_COUNT], plr_trap[TRAP_COUNT], opp_cre[ZONE_COUNT], opp_trap[TRAP_COUNT];
    init_starter_cards(plr_deck, &plr_deck_pos, hand, &hand_count, &plr_gy, ai_deck, &ai_deck_pos, plr_cre, plr_trap, opp_cre, opp_trap, &rng_seed);
    if (skip_title) {
        transition_duel_to_d20_smooth(plr_d20, ai_d20, first_turn_phase, &rng_seed);
    }

    enum ViewMode view_mode = VIEW_BOARD, prev_view_mode = VIEW_BOARD;
    enum ArtSide art_side = ART_FRONT; enum DetailSide detail_side = DETAIL_DESC;
    int focus_row = FOCUS_HAND, prev_focus_row = FOCUS_HAND, armed_cre_idx = -1;
    int pending_target = 0, pending_hand_idx = -1; /* 1=gear on ally, 2=firebolt on enemy */
    (void)pending_hand_idx; /* set on cancel, not read yet */
    int hand_sel = 0, mem_hand_sel = 0, prev_hand_sel = 0;
    int lift[MAX_HAND] = {0}, prev_lift[MAX_HAND] = {0};
    lift[0] = ELEVATE_PX;
    int plr_trap_sel = 0, mem_plr_trap_sel = 0, prev_plr_trap_sel = 0, plr_cre_sel = 0, mem_plr_cre_sel = 0, prev_plr_cre_sel = 0;
    int opp_cre_sel = 0, mem_opp_cre_sel = 0, prev_opp_cre_sel = 0, opp_trap_sel = 0, mem_opp_trap_sel = 0, prev_opp_trap_sel = 0;

    uint16_t prev_keys = ~REG_KEYINPUT;
    int repeat_timer = 0, load_frame = 0, active_load_frames = LOAD_MIN_FRAMES, load_prev_fill_w = -1;
    int menu_sel = 0, prev_menu_sel = -1;
    int duel_paused = 0, pause_sel = 0, ui_hidden_ss = 0;
    int opt_sel = 0, cas_sel = 0, coin_bet = 0, coin_side = 0, coin_phase = 0, coin_result = 0, coin_won = 0, coin_flip_timer = 0;
    int menu_fill[MENU_BTN_COUNT] = { 0 };
    int prev_menu_fill_w[MENU_BTN_COUNT] = { -1, -1, -1, -1, -1, -1 };
    int menu_fill_acc[MENU_BTN_COUNT] = { 0 }, menu_drain_acc[MENU_BTN_COUNT] = { 0 }, menu_draining[MENU_BTN_COUNT] = { 0 }, menu_spark[MENU_BTN_COUNT] = { 0 };
    struct MenuSparkPt menu_sparks[MENU_BTN_COUNT][3];
    struct SandGrain menu_sand[MENU_BTN_COUNT][MENU_SAND_GRAINS];
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        for (int p = 0; p < 3; p++) { menu_sparks[i][p].active = 0; menu_sparks[i][p].prev_active = 0; }
        for (int g = 0; g < MENU_SAND_GRAINS; g++) { menu_sand[i][g].life = 0; menu_sand[i][g].prev_active = 0; }
    }

    enum SubMenuKind sub_menu_kind = SUB_DECK;
    struct LoadBarPalette load_pal = roll_load_palette(&rng_seed);

    vsync();
    if (duel_phase == PHASE_TITLE) {
        title_screensaver_mode = 0; title_mask_ready = 0; title_star_prev_valid = 0;
        dvd_stop_logo();
        /* Hardware fade-in from black on game start (2x previous speed) */
        const int title_fade_frames = 30;
        REG_BLDCNT = 0x00E4u;
        REG_BLDY = 16u;
        draw_title_frame(&rng_seed);
        for (int f = 0; f < title_fade_frames; f++) {
            vsync();
            REG_BLDY = (uint16_t)(16 - ((f * 16) / (title_fade_frames - 1)));
            draw_title_frame(&rng_seed);
        }
        REG_BLDCNT = 0x0000u;
        REG_BLDY = 0x0000u;
    } else {
       
        animate_d20_drop_and_roll(plr_d20, ai_d20, first_turn_phase, &rng_seed);
    }

    while (1) {
        /* Autosave: any change outside a running duel is written at once
         * (duel results are saved the moment the duel ends). */
        if (duel_phase != PHASE_D20_ROLL && duel_phase != PHASE_PLR_TURN && duel_phase != PHASE_AI_TURN)
            autosave_tick();
        rng_seed += 0x01010101u;
        uint16_t keys = ~REG_KEYINPUT, pressed = keys & ~prev_keys;
        int need_full_overlay = 0, need_tab_and_body = 0, need_slot_only = 0, need_body_flip = 0, need_hud_refresh = 0, need_hand_redraw = 0;

        if (ui_hidden_ss) {
            if (pressed & KEY_SELECT) {
                calc_open = 0;
                widget_menu_sel = 0;
                duel_phase = PHASE_WIDGET_MENU;
                bgs_off();
                vsync();
                draw_widget_menu(widget_menu_sel);
            } else if (calc_open) {
                calc_handle_input(pressed);
                vsync();
                if (calc_dirty) draw_calc_overlay();
            } else if (pressed & KEY_NON_DPAD_MASK) {
                ui_hidden_ss = 0;
                title_screensaver_mode = 0;
                dvd_stop_logo();
                title_star_prev_valid = 0;
                vsync();
                if (duel_phase == PHASE_GAME_OVER) {
                    duel_paused = 0;
                    draw_game_over_overlay(ai_hp <= 0, plr_hp, ai_hp);
                } else {
                    draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand,
                                           plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                           plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                           bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color,
                                           card_fill, card_border, glow_outer, glow_inner);
                }
            } else {
                vsync();
                draw_title_frame(&rng_seed);
            }
            prev_keys = keys;
            continue;
        }

        if (duel_phase == PHASE_TITLE) {
            if (title_screensaver_mode && (pressed & KEY_SELECT)) {
                calc_open = 0;
                widget_menu_page = 0;
                widget_menu_sel = 0; widget_menu_scroll = 0;
                duel_phase = PHASE_WIDGET_MENU;
                bgs_off();
                vsync();
                draw_widget_menu(widget_menu_sel);
            } else if (title_screensaver_mode && calc_open) {
                calc_handle_input(pressed);
                vsync();
                if (calc_dirty) draw_calc_overlay();
            } else if (title_screensaver_mode && (pressed & KEY_B)) {
                /* B leaves screensaver mode via unloading screen back to Main menu */
                calc_open = 0;
                title_screensaver_mode = 0;
                dvd_stop_logo();
                title_mask_ready = 0; title_star_prev_valid = 0;
                duel_phase = PHASE_UNLOADING;
                load_pal = roll_load_palette(&rng_seed);
                active_load_frames = roll_unload_frames(&rng_seed);
                load_frame = active_load_frames;
                load_prev_fill_w = -1;
                load_stall_active = 0;
                load_stall_phase = 0;
                unload_to_menu = 1;
                vsync(); draw_loading_bar_init(1, &load_pal);
                draw_loading_bar_step_ex(duel_phase, load_frame, active_load_frames, 1, &load_pal, &load_prev_fill_w);
                bgs_draw_current();
            } else if (pressed & (KEY_START | KEY_A)) {
                /* Screensaver / title -> loading bar -> main menu */
                calc_open = 0;
                title_screensaver_mode = 0; duel_phase = PHASE_LOADING;
                dvd_stop_logo();
                load_pal = roll_load_palette(&rng_seed); active_load_frames = roll_load_frames(&rng_seed);
                load_frame = 0; load_prev_fill_w = -1; load_stall_active = 0; load_stall_phase = 0;
                vsync(); draw_loading_bar_init(0, &load_pal);
                draw_loading_bar_step_ex(duel_phase, 0, active_load_frames, 0, &load_pal, &load_prev_fill_w);
                bgs_draw_current();
            } else {
                vsync(); draw_title_frame(&rng_seed);
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_LOADING) {
            if (pressed & KEY_ANY_MASK) load_frame = active_load_frames; /* any button skips */
            load_frame++;
            load_bar_present(duel_phase, load_frame, active_load_frames, 0, &load_pal, &load_prev_fill_w);
            if (load_frame >= active_load_frames) {
                duel_phase = PHASE_MAIN_MENU; menu_sel = 0; prev_menu_sel = -1;
                for (int i = 0; i < MENU_BTN_COUNT; i++) {
                    menu_fill[i] = 0; prev_menu_fill_w[i] = -1; menu_fill_acc[i] = 0;
                    menu_drain_acc[i] = 0; menu_draining[i] = 0; menu_spark[i] = 0;
                    for (int p = 0; p < 3; p++) { menu_sparks[i][p].active = 0; menu_sparks[i][p].prev_active = 0; }
                    for (int g = 0; g < MENU_SAND_GRAINS; g++) { menu_sand[i][g].life = 0; menu_sand[i][g].prev_active = 0; }
                }
                vsync(); draw_main_menu_shell();
                for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                prev_menu_sel = menu_sel; bgs_draw_current();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_MAIN_MENU) {
           
            if (pressed & KEY_DOWN) menu_sel = (menu_sel + 1 >= MENU_BTN_COUNT) ? 0 : menu_sel + 1;
            else if (pressed & KEY_UP) menu_sel = (menu_sel - 1 < 0) ? (MENU_BTN_COUNT - 1) : menu_sel - 1;
            else if (pressed & KEY_B) {
                duel_phase = PHASE_UNLOADING; load_pal = roll_load_palette(&rng_seed);
                active_load_frames = roll_unload_frames(&rng_seed); load_frame = active_load_frames; load_prev_fill_w = -1;
                vsync(); draw_loading_bar_init(1, &load_pal);
                draw_loading_bar_step_ex(duel_phase, load_frame, active_load_frames, 1, &load_pal, &load_prev_fill_w);
                bgs_draw_current(); prev_keys = keys; continue;
            } else if (pressed & (KEY_A | KEY_START)) {
                if (menu_sel == 0) {
                    int diff = difficulty_prompt_choose();
                    if (diff < 0) {
                        /* B backed out: swallow the held keys so the same
                         * B press does not unload the menu next frame. */
                        prev_keys = ~REG_KEYINPUT; continue;
                    }
                    g_duel_difficulty = diff;
                    /* Re-enter the complete duel initializer. Reusing the
                       previous stack state caused old dice/results/board to
                       survive after returning to the menu. */
                    skip_title = 1;
                    goto reset_duel;
                } else if (menu_sel == 3) {
                    /* Direct to casino — no loading screen */
                    duel_phase = PHASE_CASINO;
                    casino_menu_shell_drawn = 0;
                    cas_sel = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else if (menu_sel == 4) {
                    duel_phase = PHASE_SHOP; shop_sel = 0; shop_shell_drawn = 0;
                    vsync(); draw_shop_screen(shop_sel);
                } else if (menu_sel == 5) {
                    duel_phase = PHASE_OPTIONS; opt_sel = 0; opt_prev_sel = -1; opt_prev_step = -1;
                    vsync(); draw_options_menu_overlay(opt_sel);
                } else {
                    sub_menu_kind = (enum SubMenuKind)menu_sel;
                    duel_phase = PHASE_SUB_MENU;
                    if (sub_menu_kind == SUB_DECK) {
                        init_deck_slots();
                        deck_focus_pane = 1; /* start on the card list, A adds */
                        deck_insp_mode = 0; deck_insp_art = ART_FRONT; deck_insp_detail = DETAIL_DESC;
                        deck_builder_shell_drawn = 0;
                        deck_hold_frames = 0;
                        deck_sort_mode = 0; /* default SORT OWNED */
                        deck_build_pool_view();
                        deck_apply_sort(deck_view_slot);
                        vsync(); draw_deck_builder_screen(deck_view_slot);
                    }
                    else if (sub_menu_kind == SUB_CARDS) { card_list_cursor = 0; card_list_sort = 0; card_list_order_ready = 0; card_list_hold_frames = 0; card_list_shell_drawn = 0; card_list_view_mode = 0; vsync(); draw_card_list_screen(); }
                    else { vsync(); draw_sub_menu_stub(sub_menu_kind); }
                }
                prev_keys = keys; continue;
            }

            int bw = 140, bh = 13, gap = 4, bx = (SCREEN_W - bw) / 2, start_y = 42;
            for (int i = 0; i < MENU_BTN_COUNT; i++) {
                if (menu_spark[i] > 0) menu_spark[i]--;
                int left_cap_x = bx - 5, right_cap_x = bx + bw + 5, cap_y = start_y + i * (bh + gap) + bh / 2;
                if (i == menu_sel) {
                    menu_drain_acc[i] = 0; menu_draining[i] = 0; step_menu_sand(menu_sand[i], left_cap_x, cap_y, 0, &rng_seed);
                    if (menu_fill[i] < MENU_FILL_MAX) {
                        menu_fill_acc[i] += MENU_FILL_ACC_ADD;
                        while (menu_fill_acc[i] >= MENU_FILL_ACC_MOD && menu_fill[i] < MENU_FILL_MAX) {
                            menu_fill_acc[i] -= MENU_FILL_ACC_MOD; menu_fill[i]++;
                            if (menu_fill[i] == MENU_FILL_MAX) menu_spark[i] = MENU_SPARK_FRAMES;
                        }
                    }
                } else {
                    menu_spark[i] = 0; menu_fill_acc[i] = 0;
                    if (menu_fill[i] > 0) {
                        menu_draining[i] = 1; step_menu_sand(menu_sand[i], left_cap_x, cap_y, 0, &rng_seed);
                        menu_drain_acc[i] += MENU_DRAIN_ACC_ADD;
                        while (menu_drain_acc[i] >= MENU_DRAIN_ACC_MOD && menu_fill[i] > 0) { menu_drain_acc[i] -= MENU_DRAIN_ACC_MOD; menu_fill[i]--; }
                    } else { menu_draining[i] = 0; step_menu_sand(menu_sand[i], left_cap_x, cap_y, 0, &rng_seed); }
                }
                step_menu_sparks(menu_sparks[i], menu_spark[i], right_cap_x, cap_y, &rng_seed);
            }
            vsync();
            for (int i = 0; i < MENU_BTN_COUNT; i++) {
                int fw = menu_fill_width_px(menu_fill[i]);
                int selection_changed = (menu_sel != prev_menu_sel && (i == menu_sel || i == prev_menu_sel));
                if (selection_changed || prev_menu_fill_w[i] < 0) draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]);
                prev_menu_fill_w[i] = fw;
            }
            prev_menu_sel = menu_sel; bgs_draw_current();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_SUB_MENU) {
            if (sub_menu_kind == SUB_CARDS) {
                if (card_list_view_mode != 0) {
                    static enum ArtSide card_list_art_side = ART_FRONT;
                    static enum DetailSide card_list_detail_side = DETAIL_DESC;
                    if (pressed & KEY_B) {
                        card_list_view_mode = 0;
                        card_list_art_side = ART_FRONT;
                        mana_coin_base_ready = 0;
                        mana_coin_prev_diag = -999;
                        card_list_detail_side = DETAIL_DESC;
                        card_list_shell_drawn = 0;
                        vsync(); draw_card_list_screen();
                    } else if ((pressed & KEY_R) && card_list_cursor < (CARD_CATALOG_SIZE - 1)) {
                        int prev_mode = card_list_view_mode;
                        enum ArtSide prev_art = card_list_art_side;
                        enum DetailSide prev_detail = card_list_detail_side;
                        struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                        if (card_list_view_mode == 1) {
                            card_list_art_side = (card_list_art_side == ART_FRONT) ? ART_BACK : ART_FRONT;
                        } else {
                            card_list_view_mode = 1;
                            card_list_art_side = ART_FRONT;
                        }
                        mana_coin_base_ready = 0;
                        mana_coin_prev_diag = -999;
                        vsync(); draw_inspection_overlay_inplace(VIEW_FULL_ART, card_list_art_side, card_list_detail_side, prev_mode, prev_art, prev_detail, &cc);
                    } else if ((pressed & KEY_L) && card_list_cursor < (CARD_CATALOG_SIZE - 1)) {
                        int prev_mode = card_list_view_mode;
                        enum ArtSide prev_art = card_list_art_side;
                        enum DetailSide prev_detail = card_list_detail_side;
                        struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                        if (card_list_view_mode == 2) {
                            card_list_detail_side = (card_list_detail_side == DETAIL_DESC) ? DETAIL_STATS : DETAIL_DESC;
                        } else {
                            card_list_view_mode = 2;
                            card_list_detail_side = DETAIL_DESC;
                        }
                        vsync(); draw_inspection_overlay_inplace(VIEW_DETAILS, card_list_art_side, card_list_detail_side, prev_mode, prev_art, prev_detail, &cc);
                    } else if (pressed & KEY_A) {
                        int prev_mode = card_list_view_mode;
                        enum ArtSide prev_art = card_list_art_side;
                        enum DetailSide prev_detail = card_list_detail_side;
                        struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                        if (card_list_view_mode == 1) {
                            card_list_art_side = (card_list_art_side == ART_FRONT) ? ART_BACK : ART_FRONT;
                            mana_coin_base_ready = 0;
                            mana_coin_prev_diag = -999;
                            vsync(); draw_inspection_overlay_inplace(VIEW_FULL_ART, card_list_art_side, card_list_detail_side, prev_mode, prev_art, prev_detail, &cc);
                        } else {
                            card_list_detail_side = (card_list_detail_side == DETAIL_DESC) ? DETAIL_STATS : DETAIL_DESC;
                            vsync(); draw_inspection_overlay_inplace(VIEW_DETAILS, card_list_art_side, card_list_detail_side, prev_mode, prev_art, prev_detail, &cc);
                        }
                    } else if (pressed & (KEY_UP | KEY_DOWN)) {
                        int prev_mode = card_list_view_mode;
                        enum ArtSide prev_art = card_list_art_side;
                        enum DetailSide prev_detail = card_list_detail_side;
                        int max_idx = CARD_CATALOG_SIZE - 2;
                        int dir = (pressed & KEY_DOWN) ? 1 : -1;
                        int next = card_list_cursor;
                        /* Undiscovered cards stay ???????: inspection
                         * browsing only lands on revealed cards. */
                        for (int tries = 0; tries < CARD_CATALOG_SIZE - 1; tries++) {
                            next += dir;
                            if (next > max_idx) next = 0;
                            if (next < 0) next = max_idx;
                            if (card_is_discovered(card_list_order[next])) break;
                        }
                        card_list_cursor = next;
                        struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                        if (card_list_view_mode == 1) {
                            mana_coin_base_ready = 0;
                            mana_coin_prev_diag = -999;
                            vsync(); draw_inspection_overlay_inplace(VIEW_FULL_ART, card_list_art_side, card_list_detail_side, prev_mode, prev_art, prev_detail, &cc);
                        } else {
                            vsync(); draw_inspection_overlay_inplace(VIEW_DETAILS, card_list_art_side, card_list_detail_side, prev_mode, prev_art, prev_detail, &cc);
                        }
                    } else {
                        vsync();
                        if (card_list_view_mode == 1 && card_list_art_side == ART_FRONT && card_list_cursor < (CARD_CATALOG_SIZE - 1)) {
                            struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                            if (cc.card_id == 1)
                                update_inspection_slot_only(VIEW_FULL_ART, ART_FRONT, DETAIL_STATS, FOCUS_HAND, 0, &cc, RGB15(4,30,31), RGB15(2,14,16));
                        }
                    }
                } else if (pressed & KEY_B) {
                    duel_phase = PHASE_MAIN_MENU; prev_menu_sel = -1;
                    for (int i = 0; i < MENU_BTN_COUNT; i++) prev_menu_fill_w[i] = -1;
                    vsync(); draw_main_menu_shell();
                    for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                    prev_menu_sel = menu_sel; bgs_draw_current();
                } else {
                    if (pressed & KEY_SELECT) {
                        card_list_sort = (card_list_sort + 1) % SORT_MODE_COUNT;
                        card_list_order_ready = 0;
                        card_list_cursor = 0;
                        card_list_hold_frames = 0;
                        vsync(); draw_card_list_screen();
                    } else if ((pressed & KEY_R) && card_list_cursor < (CARD_CATALOG_SIZE - 1)
                               && card_is_discovered(card_list_order[card_list_cursor])) {
                        struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                        card_list_view_mode = 1;
                        vsync(); draw_inspection_overlay_full(VIEW_FULL_ART, ART_FRONT, DETAIL_STATS, FOCUS_HAND, 0, &cc, RGB15(0,0,1), RGB15(4,30,31), RGB15(4,30,31), RGB15(2,14,16));
                    } else if ((pressed & KEY_L) && card_list_cursor < (CARD_CATALOG_SIZE - 1)
                               && card_is_discovered(card_list_order[card_list_cursor])) {
                        struct Card cc; get_catalog_card(card_list_order[card_list_cursor], &cc);
                        card_list_view_mode = 2;
                        vsync(); draw_inspection_overlay_full(VIEW_DETAILS, ART_FRONT, DETAIL_DESC, FOCUS_HAND, 0, &cc, RGB15(0,0,1), RGB15(4,30,31), RGB15(4,30,31), RGB15(2,14,16));
                    } else {
                        int step = 0;
                        int dir = 0;
                        if (pressed & KEY_UP) { dir = -1; step = 1; card_list_hold_frames = 0; card_list_hold_dir = -1; }
                        else if (pressed & KEY_DOWN) { dir = 1; step = 1; card_list_hold_frames = 0; card_list_hold_dir = 1; }
                        else if (keys & (KEY_UP | KEY_DOWN)) {
                            dir = (keys & KEY_DOWN) ? 1 : -1;
                            if (dir != card_list_hold_dir) { card_list_hold_frames = 0; card_list_hold_dir = dir; }
                            else {
                                card_list_hold_frames++;
                                if (card_list_hold_frames >= 10) {
                                    step = 1 + (card_list_hold_frames - 10) / 8;
                                    if (step > 50) step = 50;
                                }
                            }
                        } else {
                            card_list_hold_frames = 0;
                            card_list_hold_dir = 0;
                        }
                        if (step > 0) {
                            card_list_cursor += dir * step;
                            if (card_list_cursor < 0) card_list_cursor = 0;
                            if (card_list_cursor > SORTABLE_COUNT - 1) card_list_cursor = SORTABLE_COUNT - 1;
                            vsync(); draw_card_list_screen();
                        } else {
                            vsync();
                        }
                    }
                }
            } else if (sub_menu_kind == SUB_DECK) {
                if (deck_insp_mode != 0) {
                    /* Inspection overlay: R toggles full art <-> description,
                     * A flips front/back or desc/stats, B closes to the list. */
                    int cat = deck_selected_cat(deck_view_slot);
                    if (cat < 0 || (pressed & KEY_B)) {
                        deck_insp_mode = 0;
                        deck_insp_art = ART_FRONT;
                        deck_insp_detail = DETAIL_DESC;
                        deck_builder_shell_drawn = 0;
                        vsync(); draw_deck_builder_screen(deck_view_slot);
                    } else if (pressed & KEY_R) {
                        int prev_mode = deck_insp_mode;
                        enum ArtSide prev_art = deck_insp_art;
                        enum DetailSide prev_detail = deck_insp_detail;
                        struct Card ic; get_catalog_card(cat, &ic);
                        if (deck_insp_mode == 1) {
                            /* R in full art switches to the description */
                            deck_insp_mode = 2;
                            deck_insp_detail = DETAIL_DESC;
                            vsync();
                            draw_inspection_overlay_inplace(VIEW_DETAILS, deck_insp_art, deck_insp_detail,
                                prev_mode, prev_art, prev_detail, &ic);
                        } else {
                            /* R in the description switches back to full art */
                            deck_insp_mode = 1;
                            deck_insp_art = ART_FRONT;
                            vsync();
                            draw_inspection_overlay_inplace(VIEW_FULL_ART, deck_insp_art, deck_insp_detail,
                                prev_mode, prev_art, prev_detail, &ic);
                        }
                    } else if (pressed & KEY_A) {
                        int prev_mode = deck_insp_mode;
                        enum ArtSide prev_art = deck_insp_art;
                        enum DetailSide prev_detail = deck_insp_detail;
                        struct Card ic; get_catalog_card(cat, &ic);
                        if (deck_insp_mode == 1) {
                            deck_insp_art = (deck_insp_art == ART_FRONT) ? ART_BACK : ART_FRONT;
                            vsync();
                            draw_inspection_overlay_inplace(VIEW_FULL_ART, deck_insp_art, deck_insp_detail,
                                prev_mode, prev_art, prev_detail, &ic);
                        } else {
                            deck_insp_detail = (deck_insp_detail == DETAIL_DESC) ? DETAIL_STATS : DETAIL_DESC;
                            vsync();
                            draw_inspection_overlay_inplace(VIEW_DETAILS, deck_insp_art, deck_insp_detail,
                                prev_mode, prev_art, prev_detail, &ic);
                        }
                    } else if (pressed & (KEY_UP | KEY_DOWN)) {
                        int prev_mode = deck_insp_mode;
                        enum ArtSide prev_art = deck_insp_art;
                        enum DetailSide prev_detail = deck_insp_detail;
                        int total = deck_focus_pane ? deck_pool_count : deck_row_count(deck_view_slot);
                        int *cur = deck_focus_pane ? &deck_pool_cursor : &deck_list_cursor;
                        if (total > 0) {
                            if (pressed & KEY_DOWN) *cur = (*cur >= total - 1) ? 0 : (*cur + 1);
                            else *cur = (*cur <= 0) ? (total - 1) : (*cur - 1);
                            int ncat = deck_selected_cat(deck_view_slot);
                            if (ncat >= 0) {
                                struct Card ic; get_catalog_card(ncat, &ic);
                                mana_coin_base_ready = 0;
                                mana_coin_prev_diag = -999;
                                vsync();
                                draw_inspection_overlay_inplace(
                                    (deck_insp_mode == 1) ? VIEW_FULL_ART : VIEW_DETAILS,
                                    deck_insp_art, deck_insp_detail,
                                    prev_mode, prev_art, prev_detail, &ic);
                            } else {
                                vsync();
                            }
                        } else {
                            vsync();
                        }
                    } else {
                        vsync();
                    }
                } else if (pressed & KEY_B) {
                    deck_insp_mode = 0; deck_insp_art = ART_FRONT; deck_insp_detail = DETAIL_DESC;
                    duel_phase = PHASE_MAIN_MENU; prev_menu_sel = -1;
                    for (int i = 0; i < MENU_BTN_COUNT; i++) prev_menu_fill_w[i] = -1;
                    vsync(); draw_main_menu_shell();
                    for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                    prev_menu_sel = menu_sel; bgs_draw_current();
                } else {
                    int redraw = 0;
                    if (pressed & KEY_SELECT) {
                        /* SELECT cycles the sort mode */
                        deck_sort_mode = (deck_sort_mode + 1) % SORT_MODE_COUNT;
                        deck_build_pool_view();
                        deck_apply_sort(deck_view_slot);
                        deck_list_cursor = 0;
                        deck_pool_cursor = 0;
                        deck_hold_frames = 0;
                        redraw = 1;
                    } else if (pressed & KEY_L) {
                        /* L cycles deck slots */
                        deck_view_slot = (deck_view_slot + 1) % DECK_SLOT_COUNT;
                        deck_list_cursor = 0;
                        deck_hold_frames = 0;
                        deck_apply_sort(deck_view_slot);
                        redraw = 1;
                    } else if (pressed & KEY_R) {
                        /* R shows full art (R again there shows the description) */
                        int cat = deck_selected_cat(deck_view_slot);
                        if (cat >= 0 && card_is_discovered(cat)) {
                            struct Card ic; get_catalog_card(cat, &ic);
                            deck_insp_mode = 1; deck_insp_art = ART_FRONT; deck_insp_detail = DETAIL_DESC;
                            vsync();
                            draw_inspection_overlay_full(VIEW_FULL_ART, ART_FRONT, DETAIL_DESC,
                                FOCUS_HAND, 0, &ic, RGB15(0,0,1), RGB15(4,30,31), RGB15(4,30,31), RGB15(2,14,16));
                            prev_keys = keys; continue;
                        }
                    } else if (pressed & KEY_START) {
                        /* A deck needs at least DECK_MIN cards to be the duel deck */
                        if (deck_counts[deck_view_slot] >= DECK_MIN) active_deck_slot = deck_view_slot;
                        redraw = 1;
                    } else if (pressed & KEY_LEFT) {
                        deck_focus_pane = 0; redraw = 1;
                    } else if (pressed & KEY_RIGHT) {
                        deck_focus_pane = 1; redraw = 1;
                    } else if (pressed & KEY_A) {
                        if (deck_focus_pane == 0) redraw = deck_try_remove_row(deck_view_slot, deck_list_cursor);
                        else if (deck_pool_count > 0) redraw = deck_try_add(deck_view_slot, deck_pool_view[deck_pool_cursor]);
                    } else if (keys & (KEY_UP | KEY_DOWN)) {
                        /* Tap moves one row; holding scrolls and speeds up */
                        int dir = (keys & KEY_DOWN) ? 1 : -1, step = 0;
                        int tapped = (pressed & (KEY_UP | KEY_DOWN)) != 0;
                        if (tapped) { deck_hold_frames = 0; step = 1; }
                        else if (++deck_hold_frames >= 14) {
                            if (deck_hold_frames >= 60) step = 1 + (deck_hold_frames - 60) / 8;
                            else if ((deck_hold_frames & 3) == 0) step = 1;
                            if (step > 25) step = 25;
                        }
                        if (step > 0) {
                            int *cursor = deck_focus_pane ? &deck_pool_cursor : &deck_list_cursor;
                            int total = deck_focus_pane ? deck_pool_count : deck_row_count(deck_view_slot);
                            if (total > 0) {
                                *cursor += dir * step;
                                if (*cursor < 0) *cursor = tapped ? total - 1 : 0;
                                if (*cursor >= total) *cursor = tapped ? 0 : total - 1;
                                redraw = 1;
                            }
                        }
                    } else {
                        deck_hold_frames = 0;
                    }
                    if (redraw) { vsync(); draw_deck_builder_screen(deck_view_slot); }
                    else vsync();
                }
            } else if (pressed & KEY_B) {
                duel_phase = PHASE_MAIN_MENU; prev_menu_sel = -1;
                for (int i = 0; i < MENU_BTN_COUNT; i++) prev_menu_fill_w[i] = -1;
                vsync(); draw_main_menu_shell();
                for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                prev_menu_sel = menu_sel; bgs_draw_current();
            } else vsync();
            prev_keys = keys; continue;
        }

        if (duel_phase == PHASE_SHOP) {
            if (pressed & KEY_LEFT) {
                shop_sel = (shop_sel - 1 < 0) ? 2 : shop_sel - 1;
                vsync(); draw_shop_screen(shop_sel);
            } else if (pressed & KEY_RIGHT) {
                shop_sel = (shop_sel + 1 > 2) ? 0 : shop_sel + 1;
                vsync(); draw_shop_screen(shop_sel);
            } else if (pressed & KEY_B) {
                duel_phase = PHASE_MAIN_MENU; prev_menu_sel = -1;
                for (int i = 0; i < MENU_BTN_COUNT; i++) prev_menu_fill_w[i] = -1;
                vsync(); draw_main_menu_shell();
                for (int i = 0; i < MENU_BTN_COUNT; i++) {
                    draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]);
                    prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]);
                }
                prev_menu_sel = menu_sel; bgs_draw_current();
            } else if (pressed & (KEY_A | KEY_START)) {
                static const int mults[3] = { 1, 3, 5 };
                int cost = mults[shop_sel] * PACK_UNIT_COST;
                if (prismatic_mana >= (uint32_t)cost) {
                    prismatic_mana -= (uint32_t)cost;
                    rec_add(&g_records.shop_mana_spent, cost);
                    shop_pack_mult = mults[shop_sel];
                    duel_phase = PHASE_SHOP_PACK;
                    animate_shop_pack_open(shop_pack_mult);
                    /* B closed the last pack: refresh the held-key state
                     * so that same B press cannot exit the shop. */
                    keys = ~REG_KEYINPUT;
                    /* return to shop after reveal */
                    duel_phase = PHASE_SHOP;
                    shop_shell_drawn = 0;
                    vsync(); draw_shop_screen(shop_sel);
                } else {
                    vsync(); draw_shop_screen(shop_sel);
                }
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_SHOP_PACK) {
            /* animation is blocking; should not linger here */
            duel_phase = PHASE_SHOP;
            shop_shell_drawn = 0;
            vsync(); draw_shop_screen(shop_sel);
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_OPTIONS) {
           
            if (opt_reset_step == 1 || opt_reset_step == 2) {
                if (pressed & (KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) {
                    opt_reset_yes = 1 - opt_reset_yes;
                    vsync(); draw_options_menu_overlay(opt_sel);
                } else if (pressed & KEY_B) {
                    opt_reset_step = 0; opt_reset_yes = 0;
                    vsync(); redraw_options_screen(opt_sel, menu_sel, menu_fill, menu_draining);
                } else if (pressed & (KEY_A | KEY_START)) {
                    if (!opt_reset_yes) {
                        opt_reset_step = 0; opt_reset_yes = 0;
                        vsync(); redraw_options_screen(opt_sel, menu_sel, menu_fill, menu_draining);
                    } else if (opt_reset_step == 1) {
                        opt_reset_step = 2; opt_reset_yes = 0; /* default 2nd prompt to NO */
                        vsync(); draw_options_menu_overlay(opt_sel);
                    } else {
                        save_reset_all();
                        opt_reset_step = 3; opt_reset_yes = 0;
                        vsync(); redraw_options_screen(opt_sel, menu_sel, menu_fill, menu_draining);
                    }
                } else vsync();
                prev_keys = keys; continue;
            } else if (opt_reset_step == 3) {
                if (pressed & (KEY_A | KEY_B | KEY_START)) {
                    opt_reset_step = 0; opt_reset_yes = 0;
                    vsync(); redraw_options_screen(opt_sel, menu_sel, menu_fill, menu_draining);
                } else vsync();
                prev_keys = keys; continue;
            }
            if (pressed & KEY_UP) { opt_sel = (opt_sel - 1 < 0) ? 4 : opt_sel - 1; vsync(); draw_options_menu_overlay(opt_sel); }
            else if (pressed & KEY_DOWN) { opt_sel = (opt_sel + 1 > 4) ? 0 : opt_sel + 1; vsync(); draw_options_menu_overlay(opt_sel); }
            else if (pressed & (KEY_B | KEY_A | KEY_START)) {
                if (opt_sel == 4 || (pressed & KEY_B)) {
                    opt_reset_step = 0; opt_reset_yes = 0;
                    duel_phase = PHASE_MAIN_MENU; prev_menu_sel = -1;
                    for (int i = 0; i < MENU_BTN_COUNT; i++) prev_menu_fill_w[i] = -1;
                    vsync(); draw_main_menu_shell();
                    for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                    prev_menu_sel = menu_sel; bgs_draw_current();
                } else if (opt_sel == 2) {
                    if (prismatic_mana < MANA_MAX_DISPLAY) prismatic_mana++;
                    vsync(); draw_options_menu_overlay(opt_sel);
                    draw_prismatic_mana_wallet(20, 12);
                } else if (opt_sel == 3) {
                    opt_reset_step = 1; opt_reset_yes = 0; /* default to NO */
                    vsync(); draw_options_menu_overlay(opt_sel);
                } else {
                    vsync(); draw_options_menu_overlay(opt_sel);
                }
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_CASINO_LOAD) {
            /* Loading removed: jump straight into casino lobby */
            duel_phase = PHASE_CASINO;
            cas_sel = 0; casino_menu_shell_drawn = 0;
            vsync(); draw_casino_menu(cas_sel);
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_CASINO) {
           
            if (pressed & KEY_DOWN) { cas_sel = (cas_sel + 1 >= CASINO_OPT_COUNT) ? 0 : cas_sel + 1; vsync(); draw_casino_menu(cas_sel); }
            else if (pressed & KEY_UP) { cas_sel = (cas_sel - 1 < 0) ? (CASINO_OPT_COUNT - 1) : cas_sel - 1; vsync(); draw_casino_menu(cas_sel); }
            else if (pressed & KEY_B) {
                /* Direct back to main menu — no unload screen */
                duel_phase = PHASE_MAIN_MENU; menu_sel = 0; prev_menu_sel = -1;
                for (int i = 0; i < MENU_BTN_COUNT; i++) {
                    menu_fill[i] = 0; prev_menu_fill_w[i] = -1; menu_fill_acc[i] = 0;
                    menu_drain_acc[i] = 0; menu_draining[i] = 0; menu_spark[i] = 0;
                }
                vsync(); draw_main_menu_shell();
                for (int i = 0; i < MENU_BTN_COUNT; i++) {
                    draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]);
                    prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]);
                }
                prev_menu_sel = menu_sel; bgs_draw_current();
            } else if (pressed & (KEY_A | KEY_START)) {
                if (cas_sel == 0) {
                    coin_phase = 0; coin_bet = 0; coin_side = 0; coin_result = 0; coin_won = 0;
                    duel_phase = PHASE_CASINO_50;
                    casino_game_force_redraw = 1;
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                } else if (cas_sel == 1) {
                    bj_phase = 0; bj_plr_n = 0; bj_dlr_n = 0; bj_outcome = 0;
                    bj_shuffle(&rng_seed);
                    duel_phase = PHASE_CASINO_BJ;
                    casino_game_force_redraw = 1;
                    vsync(); draw_blackjack_screen();
                } else if (cas_sel == 2) {
                    slot_phase = 0; slot_bet_idx = 0; slot_won_amt = 0; slot_spin_timer = 0;
                    slot_reels[0] = 0; slot_reels[1] = 1; slot_reels[2] = 2;
                    duel_phase = PHASE_CASINO_SLOTS;
                    casino_game_force_redraw = 1;
                    vsync(); draw_slots_screen();
                } else if (cas_sel == 3) {
                    he_phase = 0; he_board_n = 0; he_pot = 0; he_outcome = 0;
                    he_shuffle(&rng_seed);
                    duel_phase = PHASE_CASINO_HOLDEM;
                    casino_game_force_redraw = 1;
                    vsync(); draw_holdem_screen();
                } else if (cas_sel == 4) {
                    war_phase = 0; war_bet_idx = 0; war_plr_score = 0; war_cpu_score = 0;
                    war_round = 0; war_outcome = 0; war_plr_card = 0; war_cpu_card = 0;
                    war_shuffle(&rng_seed);
                    duel_phase = PHASE_CASINO_WAR;
                    casino_game_force_redraw = 1;
                    vsync(); draw_war_screen();
                } else {
                    vsync(); draw_casino_menu(cas_sel);
                }
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_CASINO_50) {
           
            static const int bets[4] = {1, 3, 5, 10};
            if (coin_phase == 0) {
                if ((pressed & KEY_UP) || (pressed & KEY_DOWN)) {
                    coin_side = 1 - coin_side;
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                } else if (pressed & KEY_LEFT) {
                    coin_bet = (coin_bet - 1 < 0) ? 3 : coin_bet - 1;
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                } else if (pressed & KEY_RIGHT) {
                    coin_bet = (coin_bet + 1 > 3) ? 0 : coin_bet + 1;
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                } else if (pressed & KEY_B) {
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0; vsync(); draw_casino_menu(cas_sel);
                } else if (pressed & KEY_A) {
                    int wager = bets[coin_bet];
                    if (prismatic_mana >= (uint32_t)wager) {
                        prismatic_mana -= (uint32_t)wager; rec_casino_wager(wager);
                        coin_phase = 1; coin_flip_timer = 48;
                        vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                    } else {
                        vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                    }
                } else vsync();
            } else if (coin_phase == 1) {
                coin_flip_timer--;
                int flip_frame = 48 - coin_flip_timer;
                if (coin_flip_timer <= 0) {
                    /* Fair 50/50 — high bits of LCG, not low bits */
                    uint32_t r = lcg_next(&rng_seed);
                    coin_result = (int)((r >> 16) & 1u);
                    coin_won = (coin_result == coin_side);
                    if (coin_won) {
                        int payout = bets[coin_bet] * 3;
                        if (prismatic_mana + (uint32_t)payout > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
                        else { prismatic_mana += (uint32_t)payout; rec_casino_payout(payout); }
                    }
                    coin_phase = 2;
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                } else {
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, flip_frame);
                }
            } else {
                if (pressed & KEY_B) {
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else if (pressed & (KEY_A | KEY_START)) {
                    coin_phase = 0; coin_result = 0; coin_won = 0;
                    casino_game_force_redraw = 0;
                    vsync(); draw_coin_flip_screen(coin_bet, coin_side, coin_phase, coin_result, coin_won, 0);
                } else vsync();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_CASINO_BJ) {
            static const int bets[4] = { 1, 3, 5, 10 };
            if (bj_phase == 0) {
                if (pressed & KEY_LEFT) { bj_bet_idx = (bj_bet_idx - 1 < 0) ? 3 : bj_bet_idx - 1; vsync(); draw_blackjack_screen(); }
                else if (pressed & KEY_RIGHT) { bj_bet_idx = (bj_bet_idx + 1 > 3) ? 0 : bj_bet_idx + 1; vsync(); draw_blackjack_screen(); }
                else if (pressed & KEY_B) { duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0; vsync(); draw_casino_menu(cas_sel); }
                else if (pressed & KEY_A) {
                    int wager = bets[bj_bet_idx];
                    if (prismatic_mana >= (uint32_t)wager) {
                        prismatic_mana -= (uint32_t)wager; rec_casino_wager(wager);
                        bj_plr_n = 0; bj_dlr_n = 0;
                        bj_plr[bj_plr_n++] = bj_draw(&rng_seed);
                        bj_dlr[bj_dlr_n++] = bj_draw(&rng_seed);
                        bj_plr[bj_plr_n++] = bj_draw(&rng_seed);
                        bj_dlr[bj_dlr_n++] = bj_draw(&rng_seed);
                        int pv = bj_hand_value(bj_plr, bj_plr_n);
                        int dv = bj_hand_value(bj_dlr, bj_dlr_n);
                        if (pv == 21) {
                            if (dv == 21) { bj_outcome = 2; prismatic_mana += (uint32_t)wager; rec_casino_payout(wager); }
                            else { bj_outcome = 3; prismatic_mana += (uint32_t)(wager * 2 + wager / 2); rec_casino_payout(wager * 2 + wager / 2); }
                            bj_phase = 2;
                        } else {
                            bj_phase = 1;
                        }
                    }
                    vsync(); draw_blackjack_screen();
                } else vsync();
            } else if (bj_phase == 1) {
                if (pressed & KEY_A) {
                    if (bj_plr_n < 10) bj_plr[bj_plr_n++] = bj_draw(&rng_seed);
                    if (bj_hand_value(bj_plr, bj_plr_n) > 21) {
                        bj_outcome = 0;
                        bj_phase = 2;
                    }
                    vsync(); draw_blackjack_screen();
                } else if (pressed & KEY_B) {
                    int wager = bets[bj_bet_idx];
                    while (bj_hand_value(bj_dlr, bj_dlr_n) < 17 && bj_dlr_n < 10) {
                        bj_dlr[bj_dlr_n++] = bj_draw(&rng_seed);
                    }
                    int pv = bj_hand_value(bj_plr, bj_plr_n);
                    int dv = bj_hand_value(bj_dlr, bj_dlr_n);
                    if (dv > 21 || pv > dv) { bj_outcome = 1; prismatic_mana += (uint32_t)(wager * 2); rec_casino_payout(wager * 2); }
                    else if (pv == dv) { bj_outcome = 2; prismatic_mana += (uint32_t)wager; rec_casino_payout(wager); }
                    else { bj_outcome = 0; }
                    bj_phase = 2;
                    vsync(); draw_blackjack_screen();
                } else vsync();
            } else {
                if (pressed & KEY_A) { bj_phase = 0; bj_plr_n = 0; bj_dlr_n = 0; bj_outcome = 0; casino_game_force_redraw = 0; vsync(); draw_blackjack_screen(); }
                else if (pressed & KEY_B) { duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0; vsync(); draw_casino_menu(cas_sel); }
                else vsync();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_CASINO_SLOTS) {
            static const int bets[4] = { 1, 3, 5, 10 };
            if (slot_phase == 0) {
                if (pressed & KEY_LEFT) {
                    slot_bet_idx = (slot_bet_idx - 1 < 0) ? 3 : slot_bet_idx - 1;
                    vsync(); draw_slots_screen();
                } else if (pressed & KEY_RIGHT) {
                    slot_bet_idx = (slot_bet_idx + 1 > 3) ? 0 : slot_bet_idx + 1;
                    vsync(); draw_slots_screen();
                } else if (pressed & KEY_B) {
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else if (pressed & (KEY_A | KEY_START)) {
                    int wager = bets[slot_bet_idx];
                    if (prismatic_mana >= (uint32_t)wager) {
                        prismatic_mana -= (uint32_t)wager; rec_casino_wager(wager);
                        slot_phase = 1;
                        slot_spin_timer = 45;
                        slot_won_amt = 0;
                        /* force lower panel + wallet refresh on next draw */
                        casino_game_force_redraw = 0;
                    }
                    vsync(); draw_slots_screen();
                } else {
                    vsync(); draw_slots_screen();
                }
            } else if (slot_phase == 1) {
                slot_spin_timer--;
                if ((slot_spin_timer & 3) == 0) {
                    if (slot_spin_timer > 24) slot_reels[0] = (int)umod_u32(lcg_next(&rng_seed) >> 16, SLOT_SYM_COUNT);
                    if (slot_spin_timer > 12) slot_reels[1] = (int)umod_u32(lcg_next(&rng_seed) >> 16, SLOT_SYM_COUNT);
                    if (slot_spin_timer > 0)  slot_reels[2] = (int)umod_u32(lcg_next(&rng_seed) >> 16, SLOT_SYM_COUNT);
                }
                if (slot_spin_timer <= 0) {
                    int wager = bets[slot_bet_idx];
                    if (slot_reels[0] == slot_reels[1] && slot_reels[1] == slot_reels[2]) {
                        slot_won_amt = wager * 10;
                    } else if (slot_reels[0] == slot_reels[1] || slot_reels[1] == slot_reels[2] || slot_reels[0] == slot_reels[2]) {
                        slot_won_amt = wager * 2;
                    } else {
                        slot_won_amt = 0;
                    }
                    if (slot_won_amt > 0) {
                        if (prismatic_mana + (uint32_t)slot_won_amt > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
                        else { prismatic_mana += (uint32_t)slot_won_amt; rec_casino_payout(slot_won_amt); }
                    }
                    slot_phase = 2;
                }
                vsync(); draw_slots_screen();
            } else {
                if (pressed & (KEY_A | KEY_START)) {
                    slot_phase = 0;
                    slot_won_amt = 0;
                    /* soft return to bet — no full black clear */
                    casino_game_force_redraw = 0;
                    vsync(); draw_slots_screen();
                } else if (pressed & KEY_B) {
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else vsync();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_CASINO_HOLDEM) {
            static const int bets[4] = { 1, 3, 5, 10 };
            if (he_phase == 0) {
                if (pressed & KEY_LEFT) { he_bet_idx = (he_bet_idx - 1 < 0) ? 3 : he_bet_idx - 1; vsync(); draw_holdem_screen(); }
                else if (pressed & KEY_RIGHT) { he_bet_idx = (he_bet_idx + 1 > 3) ? 0 : he_bet_idx + 1; vsync(); draw_holdem_screen(); }
                else if (pressed & KEY_B) { duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0; vsync(); draw_casino_menu(cas_sel); }
                else if (pressed & (KEY_A | KEY_START)) {
                    int ante = bets[he_bet_idx];
                    if (prismatic_mana >= (uint32_t)ante) {
                        prismatic_mana -= (uint32_t)ante; rec_casino_wager(ante);
                        he_pot = ante * 2;
                        he_shuffle(&rng_seed);
                        he_plr[0] = he_draw(&rng_seed); he_cpu[0] = he_draw(&rng_seed);
                        he_plr[1] = he_draw(&rng_seed); he_cpu[1] = he_draw(&rng_seed);
                        he_board_n = 0;
                        he_phase = 1;
                    }
                    vsync(); draw_holdem_screen();
                } else vsync();
            } else if (he_phase >= 1 && he_phase <= 4) {
                if (pressed & KEY_B) {
                    he_phase = 0; he_pot = 0; he_board_n = 0;
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else if (pressed & (KEY_A | KEY_START)) {
                    int bet = bets[he_bet_idx];
                    if (prismatic_mana >= (uint32_t)bet) {
                        prismatic_mana -= (uint32_t)bet; rec_add(&g_records.casino_wagered, bet);
                        he_pot += bet * 2;
                    }
                    if (he_phase == 1) {
                        he_board[0] = he_draw(&rng_seed);
                        he_board[1] = he_draw(&rng_seed);
                        he_board[2] = he_draw(&rng_seed);
                        he_board_n = 3;
                        he_phase = 2;
                    } else if (he_phase == 2) {
                        he_board[3] = he_draw(&rng_seed);
                        he_board_n = 4;
                        he_phase = 3;
                    } else if (he_phase == 3) {
                        he_board[4] = he_draw(&rng_seed);
                        he_board_n = 5;
                        he_phase = 4;
                    } else if (he_phase == 4) {
                        he_plr_rank = he_eval_hand(he_plr, he_board, 5);
                        he_cpu_rank = he_eval_hand(he_cpu, he_board, 5);
                        if (he_plr_rank > he_cpu_rank) {
                            he_outcome = 1;
                            if (prismatic_mana + (uint32_t)he_pot > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
                            else { prismatic_mana += (uint32_t)he_pot; rec_casino_payout(he_pot); }
                        } else if (he_plr_rank == he_cpu_rank) {
                            he_outcome = 2;
                            uint32_t half = (uint32_t)(he_pot / 2);
                            if (prismatic_mana + half > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
                            else { prismatic_mana += half; rec_casino_payout((int)half); }
                        } else {
                            he_outcome = 0;
                        }
                        he_phase = 5;
                    }
                    vsync(); draw_holdem_screen();
                } else vsync();
            } else {
                if (pressed & (KEY_A | KEY_START)) { he_phase = 0; he_pot = 0; he_board_n = 0; he_outcome = 0; casino_game_force_redraw = 0; vsync(); draw_holdem_screen(); }
                else if (pressed & KEY_B) { duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0; vsync(); draw_casino_menu(cas_sel); }
                else vsync();
            }
            prev_keys = keys; continue;
        }

        if (duel_phase == PHASE_CASINO_WAR) {
            if (war_phase == 0) {
                if (pressed & KEY_LEFT) { war_bet_idx = (war_bet_idx - 1 < 0) ? 2 : war_bet_idx - 1; vsync(); draw_war_screen(); }
                else if (pressed & KEY_RIGHT) { war_bet_idx = (war_bet_idx + 1 > 2) ? 0 : war_bet_idx + 1; vsync(); draw_war_screen(); }
                else if (pressed & KEY_B) { duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0; vsync(); draw_casino_menu(cas_sel); }
                else if (pressed & (KEY_A | KEY_START)) {
                    int wager = war_bets[war_bet_idx];
                    if (prismatic_mana >= (uint32_t)wager) {
                        prismatic_mana -= (uint32_t)wager; rec_casino_wager(wager);
                        war_shuffle(&rng_seed);
                        war_plr_score = 0; war_cpu_score = 0; war_round = 0;
                        war_plr_card = war_draw(&rng_seed);
                        war_cpu_card = war_draw(&rng_seed);
                        war_round = 1;
                        /* first comparison */
                        int pr = war_rank(war_plr_card), cr = war_rank(war_cpu_card);
                        if (pr > cr) war_plr_score++;
                        else if (cr > pr) war_cpu_score++;
                        war_phase = 1;
                    }
                    vsync(); draw_war_screen();
                } else vsync();
            } else if (war_phase == 1) {
                if (pressed & KEY_B) {
                    war_phase = 0;
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else if (pressed & (KEY_A | KEY_START)) {
                    if (war_round >= war_total_rounds) {
                        /* resolve */
                        if (war_plr_score > war_cpu_score) {
                            war_outcome = 1;
                            int payout = war_bets[war_bet_idx] * 2;
                            if (prismatic_mana + (uint32_t)payout > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
                            else { prismatic_mana += (uint32_t)payout; rec_casino_payout(payout); }
                        } else if (war_plr_score == war_cpu_score) {
                            war_outcome = 2;
                            /* return wager on tie */
                            int w = war_bets[war_bet_idx];
                            if (prismatic_mana + (uint32_t)w > MANA_MAX_DISPLAY) prismatic_mana = MANA_MAX_DISPLAY;
                            else { prismatic_mana += (uint32_t)w; rec_casino_payout(w); }
                        } else {
                            war_outcome = 0;
                        }
                        war_phase = 2;
                    } else {
                        war_plr_card = war_draw(&rng_seed);
                        war_cpu_card = war_draw(&rng_seed);
                        war_round++;
                        int pr = war_rank(war_plr_card), cr = war_rank(war_cpu_card);
                        if (pr > cr) war_plr_score++;
                        else if (cr > pr) war_cpu_score++;
                        /* on exact tie ranks, no point */
                    }
                    vsync(); draw_war_screen();
                } else vsync();
            } else {
                if (pressed & (KEY_A | KEY_START)) {
                    war_phase = 0; war_plr_score = 0; war_cpu_score = 0; war_round = 0; war_outcome = 0;
                    casino_game_force_redraw = 0;
                    vsync(); draw_war_screen();
                } else if (pressed & KEY_B) {
                    duel_phase = PHASE_CASINO; casino_menu_shell_drawn = 0;
                    vsync(); draw_casino_menu(cas_sel);
                } else vsync();
            }
            prev_keys = keys; continue;
        }

        if (duel_phase == PHASE_WIDGET_MENU) {
            int max_i = widget_menu_count() - 1;
            if (pressed & KEY_UP) {
                widget_menu_sel = (widget_menu_sel - 1 < 0) ? max_i : widget_menu_sel - 1;
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & KEY_DOWN) {
                widget_menu_sel = (widget_menu_sel + 1 > max_i) ? 0 : widget_menu_sel + 1;
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & KEY_B) {
                if (widget_menu_page != 0) {
                    widget_menu_page = 0;
                    widget_menu_sel = 0; widget_menu_scroll = 0;
                    widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                    prev_keys = ~REG_KEYINPUT;
                    vsync(); draw_widget_menu(widget_menu_sel);
                } else {
                    widget_menu_on_screen = 0;
                    duel_phase = PHASE_TITLE;
                    title_screensaver_mode = 1;
                    title_star_prev_valid = 0;
                    bgs_off();
                    vsync(); draw_title_frame(&rng_seed);
                }
            } else if (pressed & (KEY_A | KEY_START)) {
                if (widget_menu_page == 0) {
                    widget_menu_page = (widget_menu_sel == 0) ? 1 : 2;
                    widget_menu_sel = 0; widget_menu_scroll = 0;
                    vsync(); draw_widget_menu(widget_menu_sel);
                } else if (widget_menu_page == 2) {
                    widget_menu_on_screen = 0;
                    widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                    if (widget_menu_sel == 0) {
                        duel_phase = PHASE_WIDGET_CALC;
                        calc_open = 1; calc_full_redraw = 1; calc_dirty = 1;
                        vsync(); draw_calc_overlay();
                    } else if (widget_menu_sel == 1) {
                        duel_phase = PHASE_WIDGET_MAGIC8;
                        m8_idx = -1;
                        m8_is_infinity = 0;
                        m8_is_beautiful = 0;
                        m8_shell_drawn = 0;
                        m8_prev_ox = 0; m8_prev_oy = 0;
                        m8_shake_frames = 0;
                        m8_anim_tick = 0;
                        vsync(); draw_magic8_ball(0, 0, 0);
                    } else if (widget_menu_sel == 2) {
                        duel_phase = PHASE_WIDGET_BTNTEST;
                        btn_test_shell_drawn = 0;
                        btn_test_prev_keys = 0xFFFF;
                        prev_keys = ~REG_KEYINPUT;
                        vsync(); draw_button_tester_screen(0);
                    } else if (widget_menu_sel == 3) {
                        duel_phase = PHASE_WIDGET_GAMECONSOLE;
                        gc_sel = 0; gc_drawn_sel = -1;
                        prev_keys = ~REG_KEYINPUT;
                        vsync(); draw_game_console_menu(1);
                    } else if (widget_menu_sel == 4) {
                        duel_phase = PHASE_WIDGET_HOURGLASS;
                        vsync(); hourglass_init();
                    } else if (widget_menu_sel == 5) {
                        duel_phase = PHASE_WIDGET_BOOKCASE;
                        bookcase_mode = 0;
                        bookcase_idx = 0;
                        book_sel = 0;
                        book_page = 0;
                        book_cursor_x = 0;
                        book_cursor_y = 0;
                        book_drawn = 0;
                        prev_keys = ~REG_KEYINPUT;
                        vsync(); draw_bookcase_shelf();
                    } else if (widget_menu_sel == 6) {
                        duel_phase = PHASE_WIDGET_METRONOME;
                        metro_bpm = 120;
                        metro_running = 0;
                        metro_tick_acc = 0;
                        metro_flash = 0;
                        metro_drawn = 0;
                        metro_beat_count = 0;
                        prev_keys = ~REG_KEYINPUT;
                        vsync(); draw_metronome();
                    } else if (widget_menu_sel == 7) {
                        duel_phase = PHASE_WIDGET_RECORDS;
                        records_page = 0;
                        prev_keys = ~REG_KEYINPUT;
                        vsync(); records_draw_page(records_page);
                    }
                } else {
                    widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                    prev_keys = ~REG_KEYINPUT;
                    fp_b_latched = 0;
                    fireplace_active = 0;
                    portal_stop();
                    snow_active = 0;
                    mana_rain_active = 0;
                    fairy_dust_active = 0;
                    best_card_active = 0;
                    dvd_stop_logo();
                    if (widget_menu_sel == 0) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); dvd_init_logo();
                    } else if (widget_menu_sel == 1) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); fireplace_init();
                    } else if (widget_menu_sel == 2) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); portal_init();
                    } else if (widget_menu_sel == 3) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); snow_init();
                    } else if (widget_menu_sel == 4) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); mana_rain_init();
                    } else if (widget_menu_sel == 5) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); fairy_dust_init();
                    } else if (widget_menu_sel == 6) {
                        duel_phase = PHASE_WIDGET_SLIDESHOW;
                        vsync(); best_card_init();
                    }
                }
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_HOURGLASS) {
            if (pressed & KEY_B) {
                hg_active = 0;
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                bgs_off();
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & KEY_A) {
                vsync(); hourglass_press_a();
            } else if (pressed & KEY_R) {
                vsync(); hourglass_cycle_duration();
            } else if (pressed & KEY_START) {
                /* Full restart of the hourglass */
                vsync(); hourglass_restart();
            } else {
                vsync();
                hourglass_tick();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_BOOKCASE) {
            if (bookcase_mode == 0) {
                if (pressed & KEY_B) {
                    duel_phase = PHASE_WIDGET_MENU;
                    widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                    prev_keys = ~REG_KEYINPUT;
                    bgs_off();
                    vsync(); draw_widget_menu(widget_menu_sel);
                } else if (pressed & KEY_L) {
                    /* Previous bookcase – no blink, soft redraw */
                    if (bookcase_idx > 0) bookcase_idx--;
                    else bookcase_idx = BOOK_CASE_COUNT - 1;
                    book_global_from_cursor();
                    book_drawn = 0;
                    book_blink_frames = 0;
                    vsync();
                    draw_bookcase_shelf();
                } else if (pressed & KEY_R) {
                    /* Next bookcase – no blink, soft redraw */
                    if (bookcase_idx < BOOK_CASE_COUNT - 1) bookcase_idx++;
                    else bookcase_idx = 0;
                    book_global_from_cursor();
                    book_drawn = 0;
                    book_blink_frames = 0;
                    vsync();
                    draw_bookcase_shelf();
                } else if (pressed & KEY_LEFT) {
                    int ox = book_cursor_x, oy = book_cursor_y;
                    if (book_cursor_x > 0) book_cursor_x--;
                    else book_cursor_x = BOOK_COLS - 1;
                    book_global_from_cursor();
                    vsync(); book_redraw_selection(ox, oy, book_cursor_x, book_cursor_y);
                } else if (pressed & KEY_RIGHT) {
                    int ox = book_cursor_x, oy = book_cursor_y;
                    if (book_cursor_x < BOOK_COLS - 1) book_cursor_x++;
                    else book_cursor_x = 0;
                    book_global_from_cursor();
                    vsync(); book_redraw_selection(ox, oy, book_cursor_x, book_cursor_y);
                } else if (pressed & KEY_UP) {
                    int ox = book_cursor_x, oy = book_cursor_y;
                    if (book_cursor_y > 0) book_cursor_y--;
                    else book_cursor_y = BOOK_ROWS - 1;
                    book_global_from_cursor();
                    vsync(); book_redraw_selection(ox, oy, book_cursor_x, book_cursor_y);
                } else if (pressed & KEY_DOWN) {
                    int ox = book_cursor_x, oy = book_cursor_y;
                    if (book_cursor_y < BOOK_ROWS - 1) book_cursor_y++;
                    else book_cursor_y = 0;
                    book_global_from_cursor();
                    vsync(); book_redraw_selection(ox, oy, book_cursor_x, book_cursor_y);
                } else if (pressed & (KEY_A | KEY_START)) {
                    book_global_from_cursor();
                    bookcase_mode = 1;
                    book_page = 0;
                    book_hold_l = 0;
                    book_hold_r = 0;
                    book_drawn = 0;
                    book_blink_frames = 0;
                    vsync();
                    draw_open_book();
                } else {
                    vsync();
                    if (!book_drawn) draw_bookcase_shelf();
                }
            } else {
                if (pressed & KEY_B) {
                    bookcase_mode = 0;
                    book_hold_l = 0;
                    book_hold_r = 0;
                    book_drawn = 0;
                    book_blink_frames = 0;
                    vsync();
                    draw_bookcase_shelf();
                } else {
                    int held_l = (keys & (KEY_L | KEY_LEFT)) != 0;
                    int held_r = (keys & (KEY_R | KEY_RIGHT)) != 0;
                    int page_changed = 0;
                    if (held_l) {
                        book_hold_l++;
                        book_hold_r = 0;
                        if (pressed & (KEY_L | KEY_LEFT)) {
                            /* initial press: single step */
                            if (book_page > 0) book_page--;
                            else book_page = BOOK_PAGES - 1;
                            page_changed = 1;
                        } else if (book_hold_l >= BOOK_HOLD_FRAMES) {
                            /* held ~2s+: rapid turn (every 3 frames) */
                            if ((book_hold_l % 2) == 0) {
                                if (book_page > 0) book_page--;
                                else book_page = BOOK_PAGES - 1;
                                page_changed = 1;
                            }
                        }
                    } else if (held_r) {
                        book_hold_r++;
                        book_hold_l = 0;
                        if (pressed & (KEY_R | KEY_RIGHT)) {
                            if (book_page < BOOK_PAGES - 1) book_page++;
                            else book_page = 0;
                            page_changed = 1;
                        } else if (book_hold_r >= BOOK_HOLD_FRAMES) {
                            if ((book_hold_r % 2) == 0) {
                                if (book_page < BOOK_PAGES - 1) book_page++;
                                else book_page = 0;
                                page_changed = 1;
                            }
                        }
                    } else {
                        book_hold_l = 0;
                        book_hold_r = 0;
                    }
                    if (page_changed) {
                        vsync();
                        /* Book 1 sample pages need full redraw for content */
                        if (book_sel == 0 && book_page < 10) draw_open_book();
                        else if (book_drawn) draw_open_book_page_numbers();
                        else draw_open_book();
                    } else {
                        vsync();
                        if (!book_drawn) draw_open_book();
                    }
                }
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_METRONOME) {
            if (pressed & KEY_B) {
                metro_running = 0;
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                bgs_off();
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & KEY_A) {
                metro_running = !metro_running;
                if (metro_running) {
                    int interval = (int)udiv_u32(3600u, (uint32_t)metro_bpm);
                    if (interval < 4) interval = 4;
                    metro_tick_acc = interval;
                    metro_flash = 8;
                } else {
                    metro_flash = 0;
                }
                vsync(); draw_metronome();
            } else if (pressed & KEY_LEFT) {
                if (metro_bpm > 30) metro_bpm--;
                metro_calc_interval();
                if (metro_running) {
                    int interval = (int)udiv_u32(3600u, (uint32_t)metro_bpm);
                    if (interval < 4) interval = 4;
                    metro_tick_acc = interval;
                }
                vsync(); draw_metronome();
            } else if (pressed & KEY_RIGHT) {
                if (metro_bpm < 300) metro_bpm++;
                metro_calc_interval();
                if (metro_running) {
                    int interval = (int)udiv_u32(3600u, (uint32_t)metro_bpm);
                    if (interval < 4) interval = 4;
                    metro_tick_acc = interval;
                }
                vsync(); draw_metronome();
            } else {
                vsync();
                metro_tick();
                if (!metro_drawn) draw_metronome();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_RECORDS) {
            if (pressed & KEY_B) {
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                bgs_off();
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & (KEY_L | KEY_LEFT | KEY_UP)) {
                records_page = (records_page + 3) & 3;
                vsync(); records_draw_page(records_page);
            } else if (pressed & (KEY_R | KEY_RIGHT | KEY_DOWN)) {
                records_page = (records_page + 1) & 3;
                vsync(); records_draw_page(records_page);
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_CALC) {
            if (pressed & KEY_SELECT) {
                /* Select closes calculator back to widget menu */
                calc_open = 0;
                duel_phase = PHASE_WIDGET_MENU;
                vsync(); draw_widget_menu(widget_menu_sel);
            } else {
                /* B clears (handled inside calc_handle_input); A activates button */
                calc_handle_input(pressed);
                vsync();
                if (calc_dirty) draw_calc_overlay();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_MAGIC8) {
            if (pressed & KEY_B) {
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & (KEY_A | KEY_START)) {
                m8_shake_frames = 18;
                m8_anim_tick = 0;
                rng_seed ^= ((uint32_t)REG_VCOUNT * 2654435761u) ^ ((uint32_t)REG_TM0CNT_L << 8);
                {
                    uint32_t r100 = umod_u32(lcg_next(&rng_seed), 100u);
                    m8_is_infinity = (r100 == 0u) ? 1 : 0;
                    m8_is_beautiful = (r100 == 1u) ? 1 : 0;
                }
                m8_idx = (int)umod_u32(lcg_next(&rng_seed), (uint32_t)M8_RESP_COUNT);
            } else if (m8_shake_frames > 0) {
                m8_shake_frames--;
                int ox = (m8_shake_frames & 1) ? 4 : -4;
                int oy = (m8_shake_frames & 2) ? 2 : -2;
                vsync();
                if (m8_shake_frames == 0) draw_magic8_ball(0, 0, 1);
                else draw_magic8_ball(ox, oy, 0);
            } else if (m8_idx >= 0 || m8_is_infinity || m8_is_beautiful) {
                m8_anim_tick++;
                vsync();
                if (m8_is_beautiful && (m8_anim_tick & 3) == 0) {
                    draw_magic8_ball_banner(1);
                    draw_magic8_triangle_window(SCREEN_W / 2, 88);
                } else if ((m8_anim_tick & 7) == 0) {
                    draw_magic8_triangle_window(SCREEN_W / 2, 88);
                }
            } else {
                vsync();
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_BTNTEST) {
            if (pressed & (KEY_START | KEY_SELECT)) {
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                vsync(); draw_widget_menu(widget_menu_sel);
            } else {
                vsync();
                if (keys != btn_test_prev_keys) {
                    draw_button_tester_screen(keys);
                    btn_test_prev_keys = keys;
                }
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_GAMECONSOLE) {
            if (pressed & KEY_UP) {
                gc_sel = (gc_sel + 2) % 3;
                vsync(); draw_game_console_menu(0);
            } else if (pressed & KEY_DOWN) {
                gc_sel = (gc_sel + 1) % 3;
                vsync(); draw_game_console_menu(0);
            } else if (pressed & KEY_B) {
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                vsync(); draw_widget_menu(widget_menu_sel);
            } else if (pressed & (KEY_A | KEY_START)) {
                duel_phase = PHASE_WIDGET_GC_PLACEHOLDER;
                prev_keys = ~REG_KEYINPUT;
                vsync(); draw_game_console_placeholder();
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_GC_PLACEHOLDER) {
            if (pressed & KEY_B) {
                duel_phase = PHASE_WIDGET_GAMECONSOLE;
                gc_drawn_sel = -1;
                prev_keys = ~REG_KEYINPUT;
                vsync(); draw_game_console_menu(1);
            } else vsync();
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_WIDGET_NOTEPAD || duel_phase == PHASE_WIDGET_SLIDESHOW) {
            int fireplace_b_latched = fireplace_take_b_latch();
            if ((pressed & KEY_B) || fireplace_b_latched) {
                fireplace_active = 0;
                REG_BLDCNT = 0x0000u; REG_BLDY = 0x0000u; /* never leave a fade on the menu */
                portal_stop();
                snow_active = 0;
                mana_rain_active = 0;
                fairy_dust_active = 0;
                best_card_active = 0;
                dvd_stop_logo();
                duel_phase = PHASE_WIDGET_MENU;
                widget_menu_on_screen = 0; widget_menu_drawn_page = -1; widget_menu_drawn_sel = -1; widget_menu_drawn_scroll = -1;
                prev_keys = ~REG_KEYINPUT;
                bgs_off();
                vsync(); draw_widget_menu(widget_menu_sel);
            } else {
                if (snow_active || mana_rain_active || fairy_dust_active)
                    ss_cam_update(keys); /* D-pad: Left/Right rotate, Up/Down look */
                vsync();
                if (dvd_active) dvd_tick();
                else if (fireplace_active) fireplace_tick();
                else if (portal_active) portal_tick();
                else if (snow_active) snow_tick();
                else if (mana_rain_active) mana_rain_tick();
                else if (fairy_dust_active) fairy_dust_tick();
                else if (best_card_active) best_card_tick();
            }
            prev_keys = keys; continue;
        }

        if (duel_phase == PHASE_UNLOADING) {
            title_star_prev_valid = 0;
            if (pressed & KEY_ANY_MASK) load_frame = 0; /* any button skips unload */
            load_frame--; if (load_frame < 0) load_frame = 0;
            load_bar_present(duel_phase, load_frame, active_load_frames, 1, &load_pal, &load_prev_fill_w);
            if (load_frame <= 0) {
                if (unload_to_menu) {
                    unload_to_menu = 0;
                    duel_phase = PHASE_MAIN_MENU; menu_sel = 0; prev_menu_sel = -1;
                    for (int i = 0; i < MENU_BTN_COUNT; i++) {
                        menu_fill[i] = 0; prev_menu_fill_w[i] = -1; menu_fill_acc[i] = 0;
                        menu_drain_acc[i] = 0; menu_draining[i] = 0; menu_spark[i] = 0;
                    }
                    vsync(); draw_main_menu_shell();
                    for (int i = 0; i < MENU_BTN_COUNT; i++) {
                        draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]);
                        prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]);
                    }
                    prev_menu_sel = menu_sel; bgs_draw_current();
                } else {
                    title_screensaver_mode = 1; duel_phase = PHASE_TITLE; skip_title = 0;
                    title_mask_ready = 0; title_star_prev_valid = 0; bgs_off();
                    vsync(); draw_title_frame(&rng_seed);
                }
            }
            prev_keys = keys; continue;
        }
        if (duel_phase == PHASE_GAME_OVER && (pressed & KEY_B)) {
            duel_paused = 0;
            pause_restart_confirm = 0;
            duel_phase = PHASE_MAIN_MENU; menu_sel = 0; prev_menu_sel = -1;
            for (int i = 0; i < MENU_BTN_COUNT; i++) {
                menu_fill[i] = 0; prev_menu_fill_w[i] = -1; menu_fill_acc[i] = 0;
                menu_drain_acc[i] = 0; menu_draining[i] = 0; menu_spark[i] = 0;
            }
            vsync(); draw_main_menu_shell();
            for (int i = 0; i < MENU_BTN_COUNT; i++) {
                draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]);
                prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]);
            }
            prev_menu_sel = menu_sel; bgs_draw_current();
            prev_keys = keys; continue;
        }

        if (duel_paused) {
            if (pause_restart_confirm) {
                if (pressed & (KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) { pause_restart_yes = !pause_restart_yes; vsync(); draw_pause_menu_overlay(pause_sel, 0); }
                else if (pressed & KEY_B) { pause_restart_confirm = 0; vsync(); draw_pause_menu_overlay(pause_sel, 0); }
                else if (pressed & KEY_A) { if (pause_restart_yes) { pause_restart_confirm = 0; duel_paused = 0; skip_title = 1; goto reset_duel; } pause_restart_confirm = 0; vsync(); draw_pause_menu_overlay(pause_sel, 0); }
                prev_keys = keys; continue;
            }
            int is_game_over = (duel_phase == PHASE_GAME_OVER);
            int min_sel = is_game_over ? 1 : 0, max_sel = 2;
           
            if (pressed & KEY_UP) { pause_sel = (pause_sel - 1 < min_sel) ? max_sel : pause_sel - 1; vsync(); draw_pause_menu_overlay(pause_sel, is_game_over); }
            else if (pressed & KEY_DOWN) { pause_sel = (pause_sel + 1 > max_sel) ? min_sel : pause_sel + 1; vsync(); draw_pause_menu_overlay(pause_sel, is_game_over); }
            else if (pressed & (KEY_B | KEY_START)) {
                duel_paused = 0; vsync();
                if (is_game_over) {
                    draw_game_over_overlay(ai_hp <= 0, plr_hp, ai_hp);
                } else {
                    draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                           plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                           bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
                }
            } else if (pressed & KEY_A) {
                if (pause_sel == 0 && !is_game_over) {
                    duel_paused = 0; vsync();
                    draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                           plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                           bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
                } else if (pause_sel == 1) { pause_restart_confirm = 1; pause_restart_yes = 0; vsync(); draw_pause_menu_overlay(pause_sel, is_game_over); }
                else if (pause_sel == 2) {
                    duel_paused = 0; duel_phase = PHASE_MAIN_MENU; menu_sel = 0; prev_menu_sel = -1;
                    for (int i = 0; i < MENU_BTN_COUNT; i++) { menu_fill[i] = 0; prev_menu_fill_w[i] = -1; menu_fill_acc[i] = 0; menu_drain_acc[i] = 0; menu_draining[i] = 0; menu_spark[i] = 0; }
                    vsync(); draw_main_menu_shell();
                    for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                    prev_menu_sel = menu_sel; bgs_draw_current();
                } else vsync();
            } else vsync();
            prev_keys = keys; continue;
        }
        if (pressed & KEY_START) {
            if (duel_phase == PHASE_GAME_OVER) {
                duel_paused = 1; pause_sel = 1;
                vsync(); draw_game_over_overlay(ai_hp <= 0, plr_hp, ai_hp);
                draw_pause_menu_overlay(pause_sel, 1);
                prev_keys = keys; continue;
            }
            if (duel_phase == PHASE_PLR_TURN || duel_phase == PHASE_AI_TURN) {
                duel_paused = 1; pause_sel = 0;
                vsync(); draw_pause_menu_overlay(pause_sel, 0);
                prev_keys = keys; continue;
            }
        }
        if (duel_phase == PHASE_GAME_OVER) { vsync(); prev_keys = keys; continue; }

        if (duel_phase == PHASE_D20_ROLL) {
           
            if (pressed & KEY_B) {
                REG_BLDCNT = 0x00E4u;
                for (int frame = 0; frame < 60; frame++) { vsync(); REG_BLDY = (uint16_t)((frame * 16) / 59); }
                REG_BLDY = 16u; duel_phase = PHASE_MAIN_MENU; menu_sel = 0; prev_menu_sel = -1;
                for (int i = 0; i < MENU_BTN_COUNT; i++) {
                    menu_fill[i] = 0; prev_menu_fill_w[i] = -1; menu_fill_acc[i] = 0; menu_drain_acc[i] = 0; menu_draining[i] = 0; menu_spark[i] = 0;
                    for (int p = 0; p < 3; p++) { menu_sparks[i][p].active = 0; menu_sparks[i][p].prev_active = 0; }
                    for (int g = 0; g < MENU_SAND_GRAINS; g++) { menu_sand[i][g].life = 0; menu_sand[i][g].prev_active = 0; }
                }
                vsync(); draw_main_menu_shell();
                for (int i = 0; i < MENU_BTN_COUNT; i++) { draw_main_menu_row_box(i, menu_sel, menu_fill[i], menu_draining[i]); prev_menu_fill_w[i] = menu_fill_width_px(menu_fill[i]); }
                prev_menu_sel = menu_sel; bgs_draw_current();
                REG_BLDCNT = 0x00E4u;
                for (int frame = 0; frame < 60; frame++) { vsync(); REG_BLDY = (uint16_t)(16 - ((frame * 16) / 59)); }
                REG_BLDCNT = 0x0000u; REG_BLDY = 0u; prev_keys = keys; continue;
            }
            wait_frames(90);
            if (1 || (pressed & KEY_A)) {
                /* Auto-start match after winner is shown (no loading bar) */
                /* Hearthstone start-of-duel rules:
                 * - Starting hand is 5 cards no matter who goes first (OPENING_HAND == 5).
                 * - Dice loser (goes second) receives the animated prismatic Coin on the duel board.
                 * - When player goes second: 5 opening + 1 turn draw = 6, Coin = 7th card.
                 */
                rec_duel_start();
                int duel_player_second = (first_turn_phase == PHASE_AI_TURN);
                g_ai_has_coin = duel_player_second ? 0 : 1;
                if (first_turn_phase == PHASE_PLR_TURN) {
                    rec_player_turn_start();
                    start_of_turn_mana(&plr_mana, &plr_max_mana, &plr_temp_mana);
                    apply_regen_to_side(plr_cre, PLR_CREATURE_Y);
                    hud_plr_mana = plr_mana + plr_temp_mana; hud_plr_max_mana = plr_max_mana;
                    /* Player goes first: skip turn-1 draw so opening hand stays 5 cards */
                } else {
                    start_of_turn_mana(&g_ai_mana, &g_ai_max_mana, &g_ai_temp_mana);
                    apply_regen_to_side(opp_cre, OPP_CREATURE_Y);
                    ai_mana = g_ai_mana; ai_max_mana = g_ai_max_mana;
                }
                duel_phase = first_turn_phase; creatures_summoned_this_turn = 0;
                REG_BLDCNT = 0x0000u; REG_BLDY = 0x0000u;
                if (duel_phase == PHASE_AI_TURN) {
                    reset_creature_exhaustion(plr_cre);
                    vsync();
                    draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                           plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                           bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
                    /* The AI now takes its actual opening turn when it wins
                     * the D20 roll, using the same shared opponent deck as
                     * every other difficulty setting. */
                    ai_take_turn(ai_deck, &ai_deck_pos, opp_cre, opp_trap, plr_cre, plr_trap, &plr_hp, &ai_hp, &plr_gy, &ai_gy,
                                 bg_color, creature_color, trap_color, glow_outer, glow_inner);
                    if (plr_hp <= 0 || ai_hp <= 0) {
                        int won = (ai_hp <= 0);
                        rec_duel_end(won, plr_hp, g_duel_difficulty);
                        if (won) award_duel_win_mana();
                        autosave_tick();
                        duel_phase = PHASE_GAME_OVER; duel_paused = 0;
                        if (won) animate_victory_mana_and_rockets(&rng_seed);
                        else { vsync(); draw_game_over_overlay(0, plr_hp, ai_hp); }
                        prev_keys = keys; continue;
                    }
                    duel_phase = PHASE_PLR_TURN; creatures_summoned_this_turn = 0;
                    rec_player_turn_start();
                    start_of_turn_mana(&plr_mana, &plr_max_mana, &plr_temp_mana);
                    apply_regen_to_side(plr_cre, PLR_CREATURE_Y);
                    hud_plr_mana = plr_mana + plr_temp_mana; hud_plr_max_mana = plr_max_mana;
                    /* Player goes second: Coin is inserted as 1st card in hand */
                    if (hand_count < MAX_HAND) {
                        for (int hi = hand_count; hi > 0; hi--)
                            copy_card(&hand[hi], &hand[hi - 1]);
                        get_catalog_card(0, &hand[0]);
                        {
                            int cx = hand_card_x(0, hand_count);
                            int cy = HAND_BASE_Y - ELEVATE_PX;
                            /* Hold briefly facedown showing the card back */
                            for (int hold = 0; hold < 12; hold++) {
                                vsync();
                                fill_rect(cx - 2, cy - 2, CARD_W + 4, CARD_H + 4, RGB15(0, 0, 1));
                                draw_card_back_mini(cx, cy, CARD_W, CARD_H);
                            }
                            /* Flip over to the custom cyan/purple Mana Coin front */
                            for (int st = 0; st <= 6; st++) {
                                vsync();
                                int cw = (st <= 3) ? (CARD_W - (CARD_W * st) / 3) : (2 + ((CARD_W - 2) * (st - 3)) / 3);
                                if (cw < 2) cw = 2;
                                int ox = cx + (CARD_W - cw) / 2;
                                fill_rect(cx - 2, cy - 2, CARD_W + 4, CARD_H + 4, RGB15(0, 0, 1));
                                if (st <= 3) draw_card_back_mini(ox, cy, cw, CARD_H);
                                else draw_mini_full_card_frame(ox, cy, cw, CARD_H, 1, 0, &hand[0], 0, RGB15(0,0,1), RGB15(20,6,31), RGB15(20,6,31), RGB15(18,31,31));
                            }
                            /* Show diagonal shimmer sweep on the revealed card */
                            for (int sf = 0; sf < 10; sf++) {
                                vsync();
                                draw_mini_full_card_frame(cx, cy, CARD_W, CARD_H, 1, 0, &hand[0], 0, RGB15(0,0,1), RGB15(20,6,31), RGB15(20,6,31), RGB15(18,31,31));
                            }
                        }
                        card_set_origin_hand(&hand[0], -1);
                        hand_count++;
                        hand_sel = 0; mem_hand_sel = 0;
                    }
                }
                plr_first_turn_skip_draw = 0;
                if (hand_count > 0) { focus_row = FOCUS_HAND; hand_sel = 0; mem_hand_sel = 0; }
                for (int i = 0; i < MAX_HAND; i++) lift[i] = (i < hand_count && focus_row == FOCUS_HAND && i == hand_sel) ? ELEVATE_PX : 0;
                vsync();
                if (duel_player_second) {
                    /* AI just ended its first turn and the board is already
                     * drawn: redraw in place, never clear to black. */
                    draw_board_inplace_after_ai(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                                plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                                bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
                    hud_plr_mana = plr_mana + plr_temp_mana;
                    hud_plr_max_mana = plr_max_mana;
                    draw_mana_hud(hud_plr_mana, hud_plr_max_mana, bg_color);
                    draw_enemy_mana_hud(g_ai_mana + g_ai_temp_mana, g_ai_max_mana, bg_color);
                } else {
                    draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                           plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                           bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
                }
                REG_BLDCNT = 0x0000u; REG_BLDY = 0x0000u;

                for (int i = 0; i < MAX_HAND; i++) prev_lift[i] = lift[i];
                prev_view_mode = VIEW_BOARD; prev_focus_row = focus_row; prev_hand_sel = hand_sel; prev_plr_trap_sel = plr_trap_sel;
                prev_plr_cre_sel = plr_cre_sel; prev_opp_cre_sel = opp_cre_sel; prev_opp_trap_sel = opp_trap_sel;
            } else vsync();
            prev_keys = keys; continue;
        }

       

        int b_end_turn = 0;
        if (view_mode == VIEW_BOARD && armed_cre_idx < 0 && (pressed & KEY_B)) {
            int has_ready_monster = 0;
            for (int ri = 0; ri < ZONE_COUNT; ri++)
                if (plr_cre[ri].active && !plr_cre[ri].exhausted) { has_ready_monster = 1; break; }
            /* PICK TARGET is available whenever at least one friendly creature
             * can attack and an enemy creature exists. Do not require the cursor
             * to already be sitting on a ready creature: B opens this attack menu
             * from any board row. The selected attacker is resolved after choice. */
            int can_pick = has_ready_monster && (count_active_creatures(opp_cre) > 0);
            int choice = attack_prompt_choose(has_ready_monster, can_pick);
            if (choice == 0) {
                armed_cre_idx = -1;
                player_direct_attack_all(plr_cre, opp_cre, plr_trap, opp_trap, plr_hp, &ai_hp, &plr_gy, &ai_gy, duel_phase,
                                         bg_color, creature_color, cre_occ_fill, trap_color, glow_outer, glow_inner);
                focus_row = FOCUS_PLR_CREATURE;
                plr_cre_sel = mem_plr_cre_sel = pick_cursor_after_attack(plr_cre, plr_cre_sel);
                vsync();
                redraw_creature_rows(plr_cre, opp_cre, focus_row, plr_cre_sel, opp_cre_sel, armed_cre_idx,
                                     bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                need_hud_refresh = 1;
            } else if (choice == 1 && can_pick) {
                /* Pick a legal ready attacker nearest the current cursor, even
                 * when the cursor was on the hand, a trap, or an exhausted card. */
                int cursor_x = current_focus_center_x(focus_row, hand_count, hand_sel,
                                                      plr_trap_sel, plr_cre_sel,
                                                      opp_cre_sel, opp_trap_sel);
                int attacker = -1;
                if (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel >= 0 &&
                    plr_cre_sel < ZONE_COUNT && plr_cre[plr_cre_sel].active &&
                    !plr_cre[plr_cre_sel].exhausted) {
                    attacker = plr_cre_sel;
                } else {
                    attacker = pick_aligned_ready_creature(plr_cre, cursor_x, mem_plr_cre_sel);
                }
                if (attacker < 0) {
                    for (int ri = 0; ri < ZONE_COUNT; ri++) {
                        if (plr_cre[ri].active && !plr_cre[ri].exhausted) {
                            attacker = ri;
                            break;
                        }
                    }
                }
                int target = (attacker >= 0) ? pick_prompt_target_start(opp_cre, attacker) : -1;
                if (attacker >= 0 && target >= 0) {
                    plr_cre_sel = mem_plr_cre_sel = attacker;
                    armed_cre_idx = attacker;
                    opp_cre_sel = mem_opp_cre_sel = target;
                    focus_row = FOCUS_OPP_CREATURE;
                    vsync();
                    draw_creature_slot_at(C_START_X + attacker * (C_W + C_GAP), PLR_CREATURE_Y, 0, 1, &plr_cre[attacker], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                    draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y, 1, 0, &opp_cre[target], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                    bgs_draw_current();
                }
            } else if (choice == 2) {
                b_end_turn = 1;
            }
            keys = ~REG_KEYINPUT;
            pressed = 0;
            prev_keys = keys;
        }
        if (view_mode == VIEW_BOARD && ((pressed & KEY_SELECT) || b_end_turn)) {
            armed_cre_idx = -1; reset_creature_exhaustion(plr_cre); duel_phase = PHASE_AI_TURN;
            reset_creature_exhaustion(opp_cre); /* AI minions wake up at start of AI turn */
            start_of_turn_mana(&g_ai_mana, &g_ai_max_mana, &g_ai_temp_mana);
            apply_regen_to_side(opp_cre, OPP_CREATURE_Y);
            tick_continuous_spells(opp_trap, opp_cre, plr_cre, plr_trap, &plr_gy, &ai_hp, &plr_hp, OPP_TRAP_Y, OPP_CREATURE_Y, PLR_CREATURE_Y);
            restore_center_board(opp_cre, opp_trap, plr_cre, plr_trap, bg_color, creature_color, trap_color, glow_outer, glow_inner);
            if (g_ai_has_coin) { g_ai_temp_mana += 1; g_ai_has_coin = 0; }
            ai_mana = g_ai_mana; ai_max_mana = g_ai_max_mana;
            vsync(); draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color); bgs_draw_current();
            ai_take_turn(ai_deck, &ai_deck_pos, opp_cre, opp_trap, plr_cre, plr_trap, &plr_hp, &ai_hp, &plr_gy, &ai_gy,
                         bg_color, creature_color, trap_color, glow_outer, glow_inner);
            if (plr_hp <= 0 || ai_hp <= 0) {
                int won = (ai_hp <= 0);
                rec_duel_end(won, plr_hp, g_duel_difficulty);
                if (won) award_duel_win_mana();
                autosave_tick();
                duel_phase = PHASE_GAME_OVER; duel_paused = 0;
                if (won) animate_victory_mana_and_rockets(&rng_seed);
                else { vsync(); draw_game_over_overlay(0, plr_hp, ai_hp); }
                prev_keys = keys; continue;
            }
            duel_phase = PHASE_PLR_TURN; creatures_summoned_this_turn = 0;
            rec_player_turn_start();
            start_of_turn_mana(&plr_mana, &plr_max_mana, &plr_temp_mana);
            apply_regen_to_side(plr_cre, PLR_CREATURE_Y);
            tick_continuous_spells(plr_trap, plr_cre, opp_cre, opp_trap, &ai_gy, &plr_hp, &ai_hp, PLR_TRAP_Y, PLR_CREATURE_Y, OPP_CREATURE_Y);
            hud_plr_mana = plr_mana + plr_temp_mana; hud_plr_max_mana = plr_max_mana;
            if (plr_first_turn_skip_draw) plr_first_turn_skip_draw = 0;
            else if (plr_deck_pos >= g_plr_deck_count) { g_plr_fatigue++; rec_add(&g_records.fatigue_damage, g_plr_fatigue < plr_hp ? g_plr_fatigue : plr_hp); rec_damage_taken(g_plr_fatigue < plr_hp ? g_plr_fatigue : plr_hp); plr_hp -= g_plr_fatigue; if (plr_hp < 0) plr_hp = 0; }
            else draw_one_from_deck(plr_deck, &plr_deck_pos, hand, &hand_count, &plr_gy);
            if (hand_count > 0) { focus_row = FOCUS_HAND; hand_sel = 0; mem_hand_sel = 0; }
            for (int i = 0; i < MAX_HAND; i++) { lift[i] = (i < hand_count && focus_row == FOCUS_HAND && i == hand_sel) ? ELEVATE_PX : 0; prev_lift[i] = lift[i]; }
            vsync();
            draw_board_inplace_after_ai(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                        plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                        bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
            hud_plr_mana = plr_mana + plr_temp_mana;
            hud_plr_max_mana = plr_max_mana;
            draw_mana_hud(hud_plr_mana, hud_plr_max_mana, bg_color);
            draw_enemy_mana_hud(g_ai_mana + g_ai_temp_mana, g_ai_max_mana, bg_color);
            bgs_draw_current();
            /* Board was just fully redrawn above; sync the partial-redraw
             * trackers so the fallthrough below does not repaint the hand
             * a second time against stale pre-AI-turn selection/lift. */
            prev_view_mode = VIEW_BOARD; prev_focus_row = focus_row; prev_hand_sel = hand_sel;
            prev_plr_trap_sel = plr_trap_sel; prev_plr_cre_sel = plr_cre_sel;
            prev_opp_cre_sel = opp_cre_sel; prev_opp_trap_sel = opp_trap_sel;
        } else if ((pressed & KEY_R) && !(focus_row == FOCUS_OPP_TRAP && opp_trap[opp_trap_sel].active && opp_trap[opp_trap_sel].kind == CARD_TRAP)) {
            if (view_mode == VIEW_FULL_ART) { art_side = (art_side == ART_FRONT) ? ART_BACK : ART_FRONT; need_body_flip = 1; }
            else { view_mode = VIEW_FULL_ART; art_side = ART_FRONT; need_full_overlay = 1; }
        } else if ((pressed & KEY_L) && !(focus_row == FOCUS_OPP_TRAP && opp_trap[opp_trap_sel].active && opp_trap[opp_trap_sel].kind == CARD_TRAP)) {
            if (view_mode == VIEW_DETAILS) { detail_side = (detail_side == DETAIL_DESC) ? DETAIL_STATS : DETAIL_DESC; need_body_flip = 1; }
            else if (view_mode == VIEW_FULL_ART) { view_mode = VIEW_DETAILS; detail_side = DETAIL_DESC; need_tab_and_body = 1; }
            else { view_mode = VIEW_DETAILS; detail_side = DETAIL_DESC; need_full_overlay = 1; }
        } else if ((pressed & KEY_B) && view_mode != VIEW_BOARD) {
            view_mode = VIEW_BOARD; art_side = ART_FRONT; detail_side = DETAIL_DESC;
        } else if (view_mode != VIEW_BOARD) {
            int dir = (pressed & KEY_RIGHT) ? +1 : ((pressed & KEY_LEFT) ? -1 : 0);
            if (dir != 0) { step_active_row_wrap(focus_row, hand_count, dir, &hand_sel, &mem_hand_sel, &plr_trap_sel, &mem_plr_trap_sel, &plr_cre_sel, &mem_plr_cre_sel, &opp_cre_sel, &mem_opp_cre_sel, &opp_trap_sel, &mem_opp_trap_sel, plr_cre, plr_trap, opp_cre, opp_trap); need_slot_only = 1; }
            else if (view_mode == VIEW_FULL_ART && art_side == ART_FRONT) {
                const struct Card *fc = resolve_focused_card(focus_row, hand_count, hand, hand_sel, plr_trap, plr_trap_sel, plr_cre, plr_cre_sel, opp_cre, opp_cre_sel, opp_trap, opp_trap_sel);
                if (fc && fc->active && fc->card_id == 1)
                    update_inspection_slot_only(VIEW_FULL_ART, ART_FRONT, detail_side, focus_row, 0, fc, glow_outer, glow_inner);
            }
        } else {
            int cur_x = current_focus_center_x(focus_row, hand_count, hand_sel, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel);
            if ((pressed & KEY_B) && pending_target != 0) {
                pending_target = 0; pending_hand_idx = -1;
                focus_row = FOCUS_HAND;
                vsync();
                draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                                       plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                                       bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
            } else if ((pressed & KEY_B) && armed_cre_idx >= 0) {
                /* Cancel PICK TARGET: cursor returns to the armed monster. */
                int old_armed = armed_cre_idx, old_target = opp_cre_sel; armed_cre_idx = -1;
                plr_cre_sel = mem_plr_cre_sel = old_armed; focus_row = FOCUS_PLR_CREATURE;
                vsync();
                draw_creature_slot_at(C_START_X + old_target * (C_W + C_GAP), OPP_CREATURE_Y, 0, 0, &opp_cre[old_target], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                draw_creature_slot_at(C_START_X + old_armed * (C_W + C_GAP), PLR_CREATURE_Y, 1, 0, &plr_cre[old_armed], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                bgs_draw_current();
            } else if (pressed & KEY_A) {
                if (focus_row == FOCUS_HAND && hand_count > 0) {
                    struct Card played; copy_card(&played, &hand[hand_sel]);
                    int start_card_x = hand_card_x(hand_sel, hand_count);
                    int start_card_y = HAND_BASE_Y - lift[hand_sel];
                    int src_x = hand_center_x(hand_sel, hand_count), placed = 0, touched_opp = -1, touched_plr = -1, touched_trap = -1, healed_all = 0, heal_party = 0;
                    int anim_tx = start_card_x, anim_ty = start_card_y, anim_w = CARD_W, anim_h = CARD_H, anim_is_cre = 0;
                    int gear_tap_ally = -1;
                    uint16_t anim_neon = card_border;

                    if (played.kind == CARD_CREATURE && available_mana(plr_mana, plr_temp_mana) >= (int)played.cost) {
                        int slot = pick_center_outward_creature_slot(plr_cre);
                        if (slot >= 0) {
                            card_set_origin_hand(&played, hand_sel); played.gear_slot = -1; prepare_summoned_creature(&played);
                            anim_tx = C_START_X + slot * (C_W + C_GAP); anim_ty = PLR_CREATURE_Y; anim_w = C_W; anim_h = C_H; anim_is_cre = 1; anim_neon = creature_color;
                            copy_card(&plr_cre[slot], &played); try_spend_mana(&plr_mana, &plr_temp_mana, (int)played.cost); creatures_summoned_this_turn++; plr_cre_sel = mem_plr_cre_sel = slot; touched_plr = slot; placed = 1;
                        }
                    } else if (played.kind == CARD_GEAR) {
                        /* Selecting a gear always asks which monster it
                         * goes on, even with only one monster out. A
                         * monster that already carries gear can be picked
                         * to replace it (old gear goes to the graveyard),
                         * which also works when the secret row is full. */
                        int open_tslot = pick_corresponding_open_trap_slot(plr_trap, src_x);
                        int any_monster = 0, any_valid = 0;
                        for (int z = 0; z < ZONE_COUNT; z++) {
                            if (!plr_cre[z].active) continue;
                            any_monster = 1;
                            if (plr_cre[z].gear_slot >= 0 || open_tslot >= 0) any_valid = 1;
                        }
                        int ally = -1;
                        if (available_mana(plr_mana, plr_temp_mana) < (int)played.cost || !any_valid) {
                            int mode = (available_mana(plr_mana, plr_temp_mana) < (int)played.cost) ? 3
                                     : (any_monster ? 2 : 1);
                            for (int ry = GEAR_PROMPT_Y; ry < GEAR_PROMPT_Y + GEAR_PROMPT_H; ry++)
                                for (int rx = GEAR_PROMPT_X; rx < GEAR_PROMPT_X + GEAR_PROMPT_W; rx++)
                                    float_bg_snapshot[ry * SCREEN_W + rx] = VRAM[ry * SCREEN_W + rx];
                            vsync();
                            draw_gear_equip_banner(&played, 0, mode);
                            {
                                uint16_t gp_prev = ~REG_KEYINPUT;
                                while (1) {
                                    vsync();
                                    uint16_t gk = ~REG_KEYINPUT;
                                    uint16_t gpr = gk & ~gp_prev;
                                    gp_prev = gk;
                                    if (gpr & (KEY_A | KEY_B)) break;
                                }
                            }
                            restore_rect_from_snapshot(GEAR_PROMPT_X, GEAR_PROMPT_Y, GEAR_PROMPT_W, GEAR_PROMPT_H);
                            bgs_draw_current();
                        } else {
                            int pick = pick_aligned_ungeared_creature(plr_cre, src_x, mem_plr_cre_sel);
                            if (pick < 0 || (plr_cre[pick].gear_slot < 0 && open_tslot < 0))
                                pick = pick_aligned_creature(plr_cre, src_x, mem_plr_cre_sel);
                            if (pick < 0 || !plr_cre[pick].active ||
                                (plr_cre[pick].gear_slot < 0 && open_tslot < 0)) {
                                pick = -1;
                                for (int z = 0; z < ZONE_COUNT; z++)
                                    if (plr_cre[z].active && (plr_cre[z].gear_slot >= 0 || open_tslot >= 0)) { pick = z; break; }
                            }
                            for (int ry = GEAR_PROMPT_Y; ry < GEAR_PROMPT_Y + GEAR_PROMPT_H; ry++)
                                for (int rx = GEAR_PROMPT_X; rx < GEAR_PROMPT_X + GEAR_PROMPT_W; rx++)
                                    float_bg_snapshot[ry * SCREEN_W + rx] = VRAM[ry * SCREEN_W + rx];
                            vsync();
                            draw_gear_equip_banner(&played, &plr_cre[pick], 0);
                            for (int z = 0; z < ZONE_COUNT; z++) {
                                int zx = C_START_X + z * (C_W + C_GAP);
                                fill_rect(zx - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4, bg_color);
                                draw_creature_slot_at(zx, PLR_CREATURE_Y, (z == pick), 0, &plr_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                                if (z == pick)
                                    draw_rect_outline(zx - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4, RGB15(31, 22, 4));
                            }
                            /* Next slot's clear can clip the gold frame's
                             * right edge: repaint it once the row is done. */
                            draw_rect_outline(C_START_X + pick * (C_W + C_GAP) - 2, PLR_CREATURE_Y - 2,
                                              C_W + 4, C_H + 4, RGB15(31, 22, 4));
                            {
                                uint16_t gp_prev = ~REG_KEYINPUT;
                                while (1) {
                                    vsync();
                                    uint16_t gk = ~REG_KEYINPUT;
                                    uint16_t gpr = gk & ~gp_prev;
                                    gp_prev = gk;
                                    if (gpr & (KEY_LEFT | KEY_RIGHT)) {
                                        int dir = (gpr & KEY_RIGHT) ? 1 : -1;
                                        int next = pick;
                                        for (int st = 0; st < ZONE_COUNT; st++) {
                                            next = (next + dir + ZONE_COUNT) % ZONE_COUNT;
                                            if (plr_cre[next].active &&
                                                (plr_cre[next].gear_slot >= 0 || open_tslot >= 0)) break;
                                        }
                                        if (next != pick) {
                                            int ox = C_START_X + pick * (C_W + C_GAP);
                                            int nx = C_START_X + next * (C_W + C_GAP);
                                            fill_rect(ox - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4, bg_color);
                                            draw_creature_slot_at(ox, PLR_CREATURE_Y, 0, 0, &plr_cre[pick], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                                            pick = next;
                                            fill_rect(nx - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4, bg_color);
                                            draw_creature_slot_at(nx, PLR_CREATURE_Y, 1, 0, &plr_cre[pick], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                                            draw_rect_outline(nx - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4, RGB15(31, 22, 4));
                                            draw_gear_equip_banner(&played, &plr_cre[pick], 0);
                                        }
                                    } else if (gpr & KEY_B) {
                                        ally = -1;
                                        break;
                                    } else if (gpr & KEY_A) {
                                        ally = pick;
                                        break;
                                    }
                                }
                            }
                            restore_rect_from_snapshot(GEAR_PROMPT_X, GEAR_PROMPT_Y, GEAR_PROMPT_W, GEAR_PROMPT_H);
                            for (int z = 0; z < ZONE_COUNT; z++) {
                                int zx = C_START_X + z * (C_W + C_GAP);
                                fill_rect(zx - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4, bg_color);
                                draw_creature_slot_at(zx, PLR_CREATURE_Y, (z == plr_cre_sel && focus_row == FOCUS_PLR_CREATURE), 0, &plr_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            }
                            bgs_draw_current();
                        }
                        if (ally >= 0) {
                            int old_slot = (int)plr_cre[ally].gear_slot;
                            int slot = -1;
                            int new_atk = (int)plr_cre[ally].atk + (int)played.atk;
                            int new_hp = (int)plr_cre[ally].hp + (int)played.hp;
                            if (old_slot >= 0 && old_slot < TRAP_COUNT &&
                                plr_trap[old_slot].active && plr_trap[old_slot].kind == CARD_GEAR) {
                                /* Replace: swap the bonuses, old gear to graveyard. */
                                slot = old_slot;
                                new_atk -= (int)plr_trap[slot].atk;
                                new_hp -= (int)plr_trap[slot].hp;
                                plr_gy++;
                            } else {
                                slot = pick_corresponding_open_trap_slot(plr_trap, creature_center_x(ally));
                            }
                            if (slot >= 0) {
                                card_set_origin_hand(&played, hand_sel); played.exhausted = 0; played.gear_slot = (int8_t)ally;
                                anim_tx = T_START_X + slot * (T_W + T_GAP); anim_ty = PLR_TRAP_Y; anim_w = T_W; anim_h = T_H; anim_is_cre = 0; anim_neon = trap_color;
                                gear_tap_ally = ally;
                                copy_card(&plr_trap[slot], &played); try_spend_mana(&plr_mana, &plr_temp_mana, (int)played.cost);
                                plr_cre[ally].gear_slot = (int8_t)slot;
                                plr_cre[ally].atk = clamp_stat_35(new_atk);
                                plr_cre[ally].hp = clamp_stat_35(new_hp);
                                if (plr_cre[ally].hp < 1) plr_cre[ally].hp = 1;
                                plr_cre_sel = mem_plr_cre_sel = ally;
                                plr_trap_sel = mem_plr_trap_sel = slot; touched_trap = slot; touched_plr = ally; placed = 1;
                            }
                        }
                    } else if (played.kind == CARD_SPELL && played.spell_effect == SPELL_CONT && available_mana(plr_mana, plr_temp_mana) >= (int)played.cost) {
                        int slot = pick_corresponding_open_trap_slot(plr_trap, src_x);
                        if (slot >= 0) {
                            card_set_origin_hand(&played, hand_sel); played.exhausted = 0; played.gear_slot = -1;
                            anim_tx = T_START_X + slot * (T_W + T_GAP); anim_ty = PLR_TRAP_Y; anim_w = T_W; anim_h = T_H; anim_is_cre = 0; anim_neon = RGB15(6, 20, 31);
                            copy_card(&plr_trap[slot], &played); try_spend_mana(&plr_mana, &plr_temp_mana, (int)played.cost); plr_trap_sel = mem_plr_trap_sel = slot; touched_trap = slot; placed = 1;
                        }
                    } else if (played.kind == CARD_SPELL && can_play_spell(&played, plr_cre, opp_cre) && available_mana(plr_mana, plr_temp_mana) >= (int)played.cost) {
                        /* Single-use spells cast from their hand position; they never fly to center field. */
                        anim_tx = start_card_x; anim_ty = start_card_y; anim_w = CARD_W; anim_h = CARD_H; anim_is_cre = 0; anim_neon = RGB15(4,16,31);
                        if (played.spell_effect == SPELL_FIREBOLT) { int target = pick_taunt_or_aligned_creature(opp_cre, src_x, mem_opp_cre_sel);
                        if (target >= 0) { /* target selection is independent of the card's hand-position cast origin */ opp_cre_sel = mem_opp_cre_sel = target; touched_opp = target; } }
                        else if (played.spell_effect == SPELL_HEAL) {
                            int heal_amt = (played.hp > 0) ? played.hp : 2;
                            if (played.atk > 0) {
                                /* SINGLE HEAL: weakest ally only. PARTY HEAL has atk 0. */
                                int weakest = -1;
                                for (int z = 0; z < ZONE_COUNT; z++) if (plr_cre[z].active && (weakest < 0 || plr_cre[z].hp < plr_cre[weakest].hp)) weakest = z;
                                if (weakest >= 0) {
                                    int h = plr_cre[weakest].hp + heal_amt; if (h > 35) h = 35;
                                    rec_add(&g_records.healing_done, h - plr_cre[weakest].hp);
                                    plr_cre[weakest].hp = (int8_t)h;
                                    touched_plr = weakest;
                                }
                            } else {
                                for (int z = 0; z < ZONE_COUNT; z++) if (plr_cre[z].active) { int h = plr_cre[z].hp + heal_amt; if (h > 35) h = 35; rec_add(&g_records.healing_done, h - plr_cre[z].hp); plr_cre[z].hp = (int8_t)h; }
                                heal_party = 1;
                            }
                            healed_all = 1;
                        }
                        else if (played.spell_effect == SPELL_DIRECT) { /* damage applied after float anim */ }
                        else if (played.kind == CARD_SPELL && played.spell_effect == SPELL_BLACKHOLE) { if (!fieldwipe_prompt_confirm()) { prev_keys = keys; continue; } animate_field_wipe_blackhole(&played, plr_cre, opp_cre, plr_trap, opp_trap, bg_color, creature_color, trap_color, glow_outer, glow_inner); for (int z = 0; z < ZONE_COUNT; z++) { if (plr_cre[z].active) { rec_add(&g_records.monsters_lost, 1); destroy_creature_and_gear(plr_cre, z, plr_trap, &plr_gy); } if (opp_cre[z].active) { rec_add(&g_records.monsters_destroyed, 1); destroy_creature_and_gear(opp_cre, z, opp_trap, &ai_gy); } } for (int t = 0; t < TRAP_COUNT; t++) { if (plr_trap[t].active) send_trap_to_graveyard(plr_trap, t, &plr_gy); if (opp_trap[t].active) send_trap_to_graveyard(opp_trap, t, &ai_gy); } }
                                                else if (played.spell_effect == SPELL_DRAW) {
                            int draws = (played.atk > 0) ? (int)played.atk : 1;
                            if (draws > 3) draws = 3;
                            for (int d = 0; d < draws; d++) {
                                if (hand_count >= MAX_HAND) break;
                                if (plr_deck_pos >= g_plr_deck_count) { g_plr_fatigue++; rec_add(&g_records.fatigue_damage, g_plr_fatigue < plr_hp ? g_plr_fatigue : plr_hp); rec_damage_taken(g_plr_fatigue < plr_hp ? g_plr_fatigue : plr_hp); plr_hp -= g_plr_fatigue; if (plr_hp < 0) plr_hp = 0; break; }
                                draw_one_from_deck(plr_deck, &plr_deck_pos, hand, &hand_count, &plr_gy);
                            }
                        }
                        /* The Coin: grant +1 temporary mana instead of a normal effect */
                        if (played.card_id == 0 || played.card_id == 1 || (played.cost == 0 && played.atk == 0 && played.spell_effect == SPELL_DIRECT)) {
                            /* The Coin: +1 mana this turn only */
                            plr_temp_mana += 1;
                            hud_plr_mana = plr_mana + plr_temp_mana;
                            hud_plr_max_mana = plr_max_mana;
                        } else {
                            try_spend_mana(&plr_mana, &plr_temp_mana, (int)played.cost);
                        }
                        plr_gy++; placed = 1; need_hud_refresh = 1;
                    } else if (played.kind == CARD_TRAP && available_mana(plr_mana, plr_temp_mana) >= (int)played.cost) {
                        int slot = pick_corresponding_open_trap_slot(plr_trap, src_x);
                        if (slot >= 0) {
                            card_set_origin_hand(&played, hand_sel); played.exhausted = 0; played.gear_slot = -1;
                            anim_tx = T_START_X + slot * (T_W + T_GAP); anim_ty = PLR_TRAP_Y; anim_w = T_W; anim_h = T_H; anim_is_cre = 0; anim_neon = trap_color;
                            copy_card(&plr_trap[slot], &played); try_spend_mana(&plr_mana, &plr_temp_mana, (int)played.cost); plr_trap_sel = mem_plr_trap_sel = slot; touched_trap = slot; placed = 1;
                        }
                    }

                    if (placed) {
                        rec_card_played(&played);
                        for (int i = hand_sel; i < hand_count - 1; i++) copy_card(&hand[i], &hand[i + 1]);
                        hand_count--;
                        if (hand_count == 0) {
                            int first_monster = -1;
                            hand_sel = mem_hand_sel = 0;
                            for (int z = 0; z < ZONE_COUNT; z++) {
                                if (plr_cre[z].active && !plr_cre[z].exhausted) { first_monster = z; break; }
                            }
                            if (first_monster < 0) first_monster = pick_leftmost_creature(plr_cre);
                            if (first_monster < 0) first_monster = 0;
                            plr_cre_sel = mem_plr_cre_sel = first_monster;
                            focus_row = FOCUS_PLR_CREATURE;
                        } else {
                            if (hand_sel >= hand_count) hand_sel = hand_count - 1;
                            mem_hand_sel = hand_sel;
                        }
                        for (int i = 0; i < MAX_HAND; i++) lift[i] = 0;
                        if (hand_count > 0 && focus_row == FOCUS_HAND) lift[hand_sel] = ELEVATE_PX;
                        vsync();
                        redraw_hand_row_smooth(hand_count, hand_sel, focus_row, lift, prev_lift, hand, bg_color, card_fill, card_border, glow_outer, glow_inner);
                        if (gear_tap_ally >= 0) {
                            int ax = C_START_X + gear_tap_ally * (C_W + C_GAP);
                            animate_card_float(start_card_x, start_card_y, ax, PLR_CREATURE_Y, C_W, C_H, &played, 0, bg_color, anim_neon, glow_outer, glow_inner, 26);
                            vsync(); draw_creature_slot_at(ax, PLR_CREATURE_Y, 1, 0, &plr_cre[gear_tap_ally], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            wait_frames(16);
                            animate_card_float(ax, PLR_CREATURE_Y, anim_tx, anim_ty, anim_w, anim_h, &played, 0, bg_color, anim_neon, glow_outer, glow_inner, 22);
                        } else {
                            animate_card_float(start_card_x, start_card_y, anim_tx, anim_ty, anim_w, anim_h, &played, anim_is_cre, bg_color, anim_neon, glow_outer, glow_inner, 30);
                        }
                        vsync();
                        if (played.kind == CARD_CREATURE && (played.flags & FLAG_SHIELD)) {
                            g_suppress_shield_oval = 1;
                            draw_creature_slot_at(anim_tx, anim_ty, 0, 0, &plr_cre[touched_plr], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            g_suppress_shield_oval = 0;
                            animate_shield_summon_oval(anim_tx + C_W / 2, anim_ty + C_H / 2);
                        }
                        if (played.kind == CARD_CREATURE && (played.flags & FLAG_TAUNT)) {
                            draw_creature_slot_at(anim_tx, anim_ty, 0, 0, &plr_cre[touched_plr], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            animate_taunt_angry_emoji(anim_tx + C_W / 2, anim_ty + C_H / 2);
                        }
                        /* Spells: brief fire-fall then fade away (never stay on board).
                         * Do NOT paint large solid bg rects over inter-slot board space —
                         * that left temporary black boxes between minion slots. */
                        /* Mana Coin skips the fire-fall fade: it spins
                         * in place and fades in animate_mana_coin_boost. */
                        if (played.kind == CARD_SPELL &&
                            !(played.spell_effect == SPELL_DIRECT &&
                              (played.card_id == 0 || played.card_id == 1 ||
                               (played.cost == 0 && played.atk == 0)))) {
                            int scx = anim_tx + anim_w / 2, scy = anim_ty + anim_h / 2;
                            int erase_x = anim_tx - 6;
                            int erase_y = anim_ty - 6;
                            int erase_w = anim_w + 12;
                            int erase_h = anim_h + 14;
                            if (erase_x < BOARD_X0) erase_x = BOARD_X0;
                            if (erase_y < 8) erase_y = 8;
                            if (erase_x + erase_w > BOARD_X1) erase_w = BOARD_X1 - erase_x;
                            static const int8_t ox[8] = {0, 3, 5, 3, 0, -3, -5, -3};
                            static const int8_t oy[8] = {-5, -3, 0, 3, 5, 3, 0, -3};
                            for (int ff = 0; ff < 12; ff++) {
                                vsync();
                                restore_rect_from_snapshot(erase_x, erase_y, erase_w, erase_h);
                                int rad = 2 + ff;
                                for (int dy = -2; dy <= 2; dy++) for (int dx = -2; dx <= 2; dx++) {
                                    if (dx*dx + dy*dy > 5) continue;
                                    int px = scx + dx, py = scy + dy - ff / 3;
                                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                                        VRAM[py * SCREEN_W + px] = RGB15(31, 28, 12);
                                }
                                for (int k = 0; k < 8; k++) {
                                    int px = scx + (ox[k] * rad) / 5;
                                    int py = scy + (oy[k] * rad) / 5 - ff / 3;
                                    uint16_t col = (k & 1) ? RGB15(31, 14, 2) : RGB15(31, 22, 4);
                                    if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                                        VRAM[py * SCREEN_W + px] = col;
                                    if (px + 1 < SCREEN_W && py >= 0 && py < SCREEN_H)
                                        VRAM[py * SCREEN_W + (px + 1)] = RGB15(31, 8, 0);
                                }
                            }
                            restore_rect_from_snapshot(erase_x, erase_y, erase_w, erase_h);
                            restore_center_board(opp_cre, opp_trap, plr_cre, plr_trap, bg_color, creature_color, trap_color, glow_outer, glow_inner);
                            redraw_hand_row_smooth(hand_count, hand_sel, focus_row, lift, prev_lift, hand, bg_color, card_fill, card_border, glow_outer, glow_inner);
                        }
                        if (played.kind == CARD_SPELL && played.spell_effect == SPELL_BLACKHOLE) {
                            for (int z = 0; z < ZONE_COUNT; z++) { int x = C_START_X + z * (C_W + C_GAP); draw_creature_slot_at(x, OPP_CREATURE_Y, 0, 0, &opp_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner); draw_creature_slot_at(x, PLR_CREATURE_Y, 0, 0, &plr_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner); }
                            for (int t = 0; t < TRAP_COUNT; t++) { int tx = T_START_X + t * (T_W + T_GAP); draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[t], bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner); draw_trap_slot_at(tx, PLR_TRAP_Y, 0, &plr_trap[t], bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner); }
                        } else if (healed_all) {
                            int heal_sx = start_card_x + CARD_W / 2;
                            int heal_sy = start_card_y + CARD_H / 2;
                            animate_regen_green_mist(heal_sx, heal_sy);
                            if (heal_party) {
                                for (int z = 0; z < ZONE_COUNT; z++) if (plr_cre[z].active)
                                    animate_regen_green_mist(creature_center_x(z), PLR_CREATURE_Y + C_H / 2);
                            } else if (touched_plr >= 0) {
                                animate_regen_green_mist(creature_center_x(touched_plr), PLR_CREATURE_Y + C_H / 2);
                            }
                            for (int z = 0; z < ZONE_COUNT; z++) draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), PLR_CREATURE_Y, (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel == z), (armed_cre_idx == z), &plr_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            restore_center_board(opp_cre, opp_trap, plr_cre, plr_trap, bg_color, creature_color, trap_color, glow_outer, glow_inner);
                        } else if (played.kind == CARD_SPELL && played.spell_effect == SPELL_DIRECT) {
                            if (played.card_id == 0 || played.card_id == 1 || (played.cost == 0 && played.atk == 0)) {
                                int new_m = plr_mana + plr_temp_mana;
                                animate_mana_coin_boost(anim_tx + CARD_W / 2, anim_ty + CARD_H / 2, new_m - 1, new_m, plr_max_mana, bg_color);
                            } else {
                                int old = ai_hp;
                                rec_face_damage(played.atk < old ? played.atk : old);
                                ai_hp -= played.atk; if (ai_hp < 0) ai_hp = 0;
                                animate_direct_hp_attack(anim_tx + CARD_W / 2, anim_ty + CARD_H / 2, 1, old, ai_hp, played.atk, bg_color);
                            }
                            {
                                /* Snapshot restore only — avoid solid black boxes between slots */
                                int dx0 = anim_tx - 4; if (dx0 < BOARD_X0) dx0 = BOARD_X0;
                                int dy0 = anim_ty - 4; if (dy0 < 8) dy0 = 8;
                                int dw = CARD_W + 8; if (dx0 + dw > BOARD_X1) dw = BOARD_X1 - dx0;
                                restore_rect_from_snapshot(dx0, dy0, dw, CARD_H + 12);
                            }
                            restore_center_board(opp_cre, opp_trap, plr_cre, plr_trap, bg_color, creature_color, trap_color, glow_outer, glow_inner);
                            redraw_hand_row_smooth(hand_count, hand_sel, focus_row, lift, prev_lift, hand, bg_color, card_fill, card_border, glow_outer, glow_inner);
                        } else if (played.kind == CARD_SPELL) {
                            if (played.spell_effect == SPELL_FIREBOLT && touched_opp >= 0) {
                                /* Spell-power volley: played.atk fireballs, then damage. */
                                animate_fireball_volley(anim_tx + CARD_W / 2, anim_ty + CARD_H / 2,
                                                        creature_center_x(touched_opp), OPP_CREATURE_Y + C_H / 2,
                                                        played.atk);
                                if (damage_creature_shield(&opp_cre[touched_opp], played.atk))
                                    animate_shield_shatter_dust(creature_center_x(touched_opp), OPP_CREATURE_Y + C_H / 2);
                                if (opp_cre[touched_opp].active && opp_cre[touched_opp].hp <= 0) { rec_add(&g_records.monsters_destroyed, 1); destroy_creature_and_gear(opp_cre, touched_opp, opp_trap, &ai_gy); }
                            }
                            /* FIREBOLT / other targeted spells: wipe residue + redraw touched slots */
                            restore_center_board(opp_cre, opp_trap, plr_cre, plr_trap, bg_color, creature_color, trap_color, glow_outer, glow_inner);
                            if (touched_opp >= 0) draw_creature_slot_at(C_START_X + touched_opp * (C_W + C_GAP), OPP_CREATURE_Y, (focus_row == FOCUS_OPP_CREATURE && opp_cre_sel == touched_opp), 0, &opp_cre[touched_opp], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            if (touched_plr >= 0) draw_creature_slot_at(C_START_X + touched_plr * (C_W + C_GAP), PLR_CREATURE_Y, (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel == touched_plr), (armed_cre_idx == touched_plr), &plr_cre[touched_plr], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            if (touched_trap >= 0) draw_trap_slot_at(T_START_X + touched_trap * (T_W + T_GAP), PLR_TRAP_Y, (focus_row == FOCUS_PLR_TRAP && plr_trap_sel == touched_trap), &plr_trap[touched_trap], bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner);
                        } else {
                            if (touched_opp >= 0) draw_creature_slot_at(C_START_X + touched_opp * (C_W + C_GAP), OPP_CREATURE_Y, (focus_row == FOCUS_OPP_CREATURE && opp_cre_sel == touched_opp), 0, &opp_cre[touched_opp], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            if (touched_plr >= 0) draw_creature_slot_at(C_START_X + touched_plr * (C_W + C_GAP), PLR_CREATURE_Y, (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel == touched_plr), (armed_cre_idx == touched_plr), &plr_cre[touched_plr], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            if (touched_trap >= 0) draw_trap_slot_at(T_START_X + touched_trap * (T_W + T_GAP), PLR_TRAP_Y, (focus_row == FOCUS_PLR_TRAP && plr_trap_sel == touched_trap), &plr_trap[touched_trap], bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner);
                        }
                        if (need_hud_refresh) draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                        bgs_draw_current();
                    }
                } else if (focus_row == FOCUS_PLR_CREATURE && plr_cre[plr_cre_sel].active && !plr_cre[plr_cre_sel].exhausted) {
                    /* A on a ready monster: DIRECT / PICK TARGET prompt, unless
                     * no enemy monster is on the field: then skip the prompt
                     * entirely and direct-attack with every ready monster. */
                    int atk_idx = plr_cre_sel;
                    int choice = (count_active_creatures(opp_cre) == 0)
                               ? 0 : attack_prompt_choose(1, 1);
                    if (choice == 0) {
                        armed_cre_idx = -1;
                        player_direct_attack_all(plr_cre, opp_cre, plr_trap, opp_trap, plr_hp, &ai_hp, &plr_gy, &ai_gy, duel_phase,
                                                 bg_color, creature_color, cre_occ_fill, trap_color, glow_outer, glow_inner);
                        focus_row = FOCUS_PLR_CREATURE;
                        plr_cre_sel = mem_plr_cre_sel = pick_cursor_after_attack(plr_cre, atk_idx);
                        vsync();
                        redraw_creature_rows(plr_cre, opp_cre, focus_row, plr_cre_sel, opp_cre_sel, armed_cre_idx,
                                             bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                        draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                        need_hud_refresh = 1;
                    } else if (choice == 1) {
                        int target = pick_prompt_target_start(opp_cre, atk_idx);
                        if (target >= 0) {
                            armed_cre_idx = atk_idx;
                            opp_cre_sel = mem_opp_cre_sel = target;
                            focus_row = FOCUS_OPP_CREATURE;
                            vsync();
                            draw_creature_slot_at(C_START_X + atk_idx * (C_W + C_GAP), PLR_CREATURE_Y, 0, 1, &plr_cre[atk_idx], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y, 1, 0, &opp_cre[target], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            bgs_draw_current();
                        }
                    } else {
                        vsync();
                        draw_creature_slot_at(C_START_X + atk_idx * (C_W + C_GAP), PLR_CREATURE_Y, 1, 0, &plr_cre[atk_idx], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                    }
                    keys = ~REG_KEYINPUT; /* Swallow buttons held through the prompt / animation. */
                } else if (armed_cre_idx >= 0 && focus_row == FOCUS_OPP_CREATURE && opp_cre[opp_cre_sel].active) {
                    /* A on the picked target: only the armed monster attacks it. */
                    int atk_idx = armed_cre_idx, target = opp_cre_sel;
                    if (!plr_cre[atk_idx].active || plr_cre[atk_idx].exhausted) {
                        armed_cre_idx = -1;
                        focus_row = FOCUS_PLR_CREATURE;
                        plr_cre_sel = mem_plr_cre_sel = pick_cursor_after_attack(plr_cre, atk_idx);
                        vsync();
                        redraw_creature_rows(plr_cre, opp_cre, focus_row, plr_cre_sel, opp_cre_sel, armed_cre_idx,
                                             bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                    } else if (pick_leftmost_taunt_creature(opp_cre) >= 0 && !(opp_cre[target].flags & FLAG_TAUNT)) {
                        /* A taunt is up (cursor may have wandered while inspecting): snap to the closest taunt. */
                        int snap = pick_prompt_target_start(opp_cre, atk_idx);
                        vsync();
                        draw_creature_slot_at(C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y, 0, 0, &opp_cre[target], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                        opp_cre_sel = mem_opp_cre_sel = snap;
                        draw_creature_slot_at(C_START_X + snap * (C_W + C_GAP), OPP_CREATURE_Y, 1, 0, &opp_cre[snap], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                        bgs_draw_current();
                    } else {
                        armed_cre_idx = -1;
                        player_creature_attack_target(atk_idx, target, plr_cre, opp_cre, plr_trap, opp_trap, &plr_gy, &ai_gy, &ai_hp,
                                                      bg_color, creature_color, cre_occ_fill, trap_color, glow_outer, glow_inner);
                        focus_row = FOCUS_PLR_CREATURE;
                        plr_cre_sel = mem_plr_cre_sel = pick_cursor_after_attack(plr_cre, atk_idx);
                        vsync();
                        redraw_creature_rows(plr_cre, opp_cre, focus_row, plr_cre_sel, opp_cre_sel, armed_cre_idx,
                                             bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                        draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                        need_hud_refresh = 1;
                    }
                    keys = ~REG_KEYINPUT; /* Swallow buttons held through the animation. */
                }
            } else if ((pressed & KEY_UP) && armed_cre_idx < 0) {
                int idx;
                /* UP skips empty rows all the way to the enemy field, so enemy
                 * units are reachable (and L/R-inspectable) even with nothing
                 * of your own in play. With no secret/gear of yours in play,
                 * UP from hand lands on the closest monster that can attack.
                 * Enemy secrets are never a focus target; enemy gear is. */
                if (focus_row == FOCUS_HAND) {
                    if ((idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel)) >= 0) { plr_trap_sel = mem_plr_trap_sel = idx; focus_row = FOCUS_PLR_TRAP; }
                    else if ((idx = pick_aligned_ready_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel)) >= 0) { opp_cre_sel = mem_opp_cre_sel = idx; focus_row = FOCUS_OPP_CREATURE; }
                    else if ((idx = pick_aligned_public_trap(opp_trap, cur_x, mem_opp_trap_sel)) >= 0) { opp_trap_sel = mem_opp_trap_sel = idx; focus_row = FOCUS_OPP_TRAP; }
                }
                else if (focus_row == FOCUS_PLR_TRAP) {
                    if ((idx = pick_aligned_ready_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel)) >= 0) { opp_cre_sel = mem_opp_cre_sel = idx; focus_row = FOCUS_OPP_CREATURE; }
                    else if ((idx = pick_aligned_public_trap(opp_trap, cur_x, mem_opp_trap_sel)) >= 0) { opp_trap_sel = mem_opp_trap_sel = idx; focus_row = FOCUS_OPP_TRAP; }
                }
                else if (focus_row == FOCUS_PLR_CREATURE) {
                    if ((idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel)) >= 0) { opp_cre_sel = mem_opp_cre_sel = idx; focus_row = FOCUS_OPP_CREATURE; }
                    else if ((idx = pick_aligned_public_trap(opp_trap, cur_x, mem_opp_trap_sel)) >= 0) { opp_trap_sel = mem_opp_trap_sel = idx; focus_row = FOCUS_OPP_TRAP; }
                }
                else if (focus_row == FOCUS_OPP_CREATURE) {
                    if ((idx = pick_aligned_public_trap(opp_trap, cur_x, mem_opp_trap_sel)) >= 0) { opp_trap_sel = mem_opp_trap_sel = idx; focus_row = FOCUS_OPP_TRAP; }
                }
                repeat_timer = 14;
            } else if ((pressed & KEY_DOWN) && armed_cre_idx < 0) {
                int idx;
                if (focus_row == FOCUS_OPP_TRAP) {
                    if ((idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel)) >= 0) { opp_cre_sel = mem_opp_cre_sel = idx; focus_row = FOCUS_OPP_CREATURE; }
                    else if ((idx = pick_aligned_ready_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel)) >= 0) { plr_trap_sel = mem_plr_trap_sel = idx; focus_row = FOCUS_PLR_TRAP; }
                    else if (hand_count > 0) { hand_sel = mem_hand_sel = pick_aligned_hand(hand_count, cur_x, mem_hand_sel); focus_row = FOCUS_HAND; }
                }
                else if (focus_row == FOCUS_OPP_CREATURE) {
                    if ((idx = pick_aligned_ready_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel)) >= 0) { plr_cre_sel = mem_plr_cre_sel = idx; focus_row = FOCUS_PLR_CREATURE; }
                    else if ((idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel)) >= 0) { plr_trap_sel = mem_plr_trap_sel = idx; focus_row = FOCUS_PLR_TRAP; }
                    else if (hand_count > 0) { hand_sel = mem_hand_sel = pick_aligned_hand(hand_count, cur_x, mem_hand_sel); focus_row = FOCUS_HAND; }
                }
                else if (focus_row == FOCUS_PLR_CREATURE) { if ((idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel)) >= 0) { plr_trap_sel = mem_plr_trap_sel = idx; focus_row = FOCUS_PLR_TRAP; } else if (hand_count > 0) { int oh = card_origin_hand(&plr_cre[plr_cre_sel]); hand_sel = mem_hand_sel = (oh >= 0 && oh < hand_count) ? oh : pick_aligned_hand(hand_count, cur_x, mem_hand_sel); focus_row = FOCUS_HAND; } }
                else if (focus_row == FOCUS_PLR_TRAP && hand_count > 0) { int oh = card_origin_hand(&plr_trap[plr_trap_sel]); hand_sel = mem_hand_sel = (oh >= 0 && oh < hand_count) ? oh : pick_aligned_hand(hand_count, cur_x, mem_hand_sel); focus_row = FOCUS_HAND; }
                repeat_timer = 14;
            } else {
                int dir = 0;
                if (pressed & KEY_RIGHT) { dir = +1; repeat_timer = 14; } else if (pressed & KEY_LEFT) { dir = -1; repeat_timer = 14; }
                else if (keys & (KEY_LEFT | KEY_RIGHT)) { if (repeat_timer > 0) repeat_timer--; else { dir = (keys & KEY_RIGHT) ? +1 : -1; repeat_timer = 8; } }
                else repeat_timer = 0;
                if (dir != 0) {
                    if (armed_cre_idx >= 0 && focus_row == FOCUS_OPP_CREATURE) opp_cre_sel = mem_opp_cre_sel = step_attack_target_wrap(opp_cre, opp_cre_sel, dir);
                    else step_active_row_wrap(focus_row, hand_count, dir, &hand_sel, &mem_hand_sel, &plr_trap_sel, &mem_plr_trap_sel, &plr_cre_sel, &mem_plr_cre_sel, &opp_cre_sel, &mem_opp_cre_sel, &opp_trap_sel, &mem_opp_trap_sel, plr_cre, plr_trap, opp_cre, opp_trap);
                }
            }
        }

        if (ai_hp <= 0 || plr_hp <= 0) {
            int won = (ai_hp <= 0);
            rec_duel_end(won, plr_hp, g_duel_difficulty);
            if (won) award_duel_win_mana();
            autosave_tick();
            duel_phase = PHASE_GAME_OVER; duel_paused = 0;
           
            if (won) animate_victory_mana_and_rockets(&rng_seed);
            else { vsync(); draw_game_over_overlay(0, plr_hp, ai_hp); }
            prev_keys = keys; continue;
        }
        prev_keys = keys;

        for (int i = 0; i < MAX_HAND; i++) { int target = (i < hand_count && view_mode == VIEW_BOARD && focus_row == FOCUS_HAND && i == hand_sel) ? ELEVATE_PX : 0; if (lift[i] < target) lift[i]++; else if (lift[i] > target) lift[i]--; }

        int active_slot = hand_sel;
        if (focus_row == FOCUS_PLR_TRAP) active_slot = plr_trap_sel; else if (focus_row == FOCUS_PLR_CREATURE) active_slot = plr_cre_sel;
        else if (focus_row == FOCUS_OPP_CREATURE) active_slot = opp_cre_sel; else if (focus_row == FOCUS_OPP_TRAP) active_slot = opp_trap_sel;
        const struct Card *active_card = resolve_focused_card(focus_row, hand_count, hand, hand_sel, plr_trap, plr_trap_sel, plr_cre, plr_cre_sel, opp_cre, opp_cre_sel, opp_trap, opp_trap_sel);

        vsync();
        if (view_mode != VIEW_BOARD) {
            if (need_full_overlay) draw_inspection_overlay_full(view_mode, art_side, detail_side, focus_row, active_slot, active_card, bg_color, bar_color, glow_outer, glow_inner);
            else if (need_tab_and_body) { draw_inspection_tabs_only(view_mode, bar_color, glow_outer); draw_inspection_card_body(view_mode, art_side, detail_side, focus_row, active_slot, active_card, bg_color, bar_color, glow_outer, glow_inner); }
            else if (need_body_flip) draw_inspection_card_body(view_mode, art_side, detail_side, focus_row, active_slot, active_card, bg_color, bar_color, glow_outer, glow_inner);
            else if (need_slot_only) update_inspection_slot_only(view_mode, art_side, detail_side, focus_row, active_slot, active_card, glow_outer, glow_inner);
        } else {
            if (prev_view_mode != VIEW_BOARD) {
                draw_full_board_screen(focus_row, hand_count, hand_sel, lift, hand, plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx, plr_cre, plr_trap, opp_cre, opp_trap, plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color, creature_color, cre_occ_fill, trap_color, trap_occ_fill, mid_color, card_fill, card_border, glow_outer, glow_inner);
                for (int i = 0; i < MAX_HAND; i++) prev_lift[i] = lift[i];
            } else if (need_hand_redraw) {
                redraw_hand_row_smooth(hand_count, hand_sel, focus_row, lift, prev_lift, hand, bg_color, card_fill, card_border, glow_outer, glow_inner);
                if (need_hud_refresh) draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
            } else {
                if (need_hud_refresh) draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                for (int z = 0; z < ZONE_COUNT; z++) {
                    if (focus_row != prev_focus_row || opp_cre_sel != prev_opp_cre_sel) { int was_a = (prev_focus_row == FOCUS_OPP_CREATURE && z == prev_opp_cre_sel), now_a = (focus_row == FOCUS_OPP_CREATURE && z == opp_cre_sel);
                    if (was_a != now_a) draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), OPP_CREATURE_Y, now_a, 0, &opp_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner); }
                    if (focus_row != prev_focus_row || plr_cre_sel != prev_plr_cre_sel) { int was_a = (prev_focus_row == FOCUS_PLR_CREATURE && z == prev_plr_cre_sel), now_a = (focus_row == FOCUS_PLR_CREATURE && z == plr_cre_sel);
                    if (was_a != now_a) draw_creature_slot_at(C_START_X + z * (C_W + C_GAP), PLR_CREATURE_Y, now_a, (armed_cre_idx == z), &plr_cre[z], bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner); }
                }
                for (int t = 0; t < TRAP_COUNT; t++) {
                    if (focus_row != prev_focus_row || opp_trap_sel != prev_opp_trap_sel) { int was_a = (prev_focus_row == FOCUS_OPP_TRAP && t == prev_opp_trap_sel), now_a = (focus_row == FOCUS_OPP_TRAP && t == opp_trap_sel);
                    if (was_a != now_a) draw_trap_slot_at(T_START_X + t * (T_W + T_GAP), OPP_TRAP_Y, now_a, &opp_trap[t], bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner); }
                    if (focus_row != prev_focus_row || plr_trap_sel != prev_plr_trap_sel) { int was_a = (prev_focus_row == FOCUS_PLR_TRAP && t == prev_plr_trap_sel), now_a = (focus_row == FOCUS_PLR_TRAP && t == plr_trap_sel);
                    if (was_a != now_a) draw_trap_slot_at(T_START_X + t * (T_W + T_GAP), PLR_TRAP_Y, now_a, &plr_trap[t], bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner); }
                }
                /* Shielded cards are no longer periodically repainted; their
                 * static shield icon remains visible without causing frame tearing. */
                for (int i = 0; i < hand_count; i++) {
                    int was_sel = (prev_focus_row == FOCUS_HAND && i == prev_hand_sel), now_sel = (focus_row == FOCUS_HAND && i == hand_sel);
                    if (lift[i] != prev_lift[i] || was_sel != now_sel) {
                        erase_card_delta_strips(i, hand_count, prev_lift[i], lift[i], bg_color);
                        draw_hand_card(i, hand_count, lift[i], now_sel, &hand[i], card_fill, card_border, glow_outer, glow_inner);
                        prev_lift[i] = lift[i];
                    }
                }
            }
        }
        if (view_mode == VIEW_BOARD) {
            hud_plr_mana = plr_mana + plr_temp_mana;
            hud_plr_max_mana = plr_max_mana;
            draw_hovered_card_name_hud(active_card, bg_color);
            animate_hud_hearts_tick(bg_color);
            draw_enemy_mana_hud(g_ai_mana + g_ai_temp_mana, g_ai_max_mana, bg_color);
            draw_mana_hud(hud_plr_mana, hud_plr_max_mana, bg_color);
        }
        bgs_draw_current();
        prev_view_mode = view_mode; prev_focus_row = focus_row; prev_hand_sel = hand_sel; prev_plr_trap_sel = plr_trap_sel;
        prev_plr_cre_sel = plr_cre_sel; prev_opp_cre_sel = opp_cre_sel; prev_opp_trap_sel = opp_trap_sel;
    }
}

/* Entry point placed at 0x080000C0 by gba.ld */
__attribute__((section(".text.start"), naked, used))
void _start(void) {
    __asm__ volatile (
        "mov sp, #0x03000000\n"
        "add sp, sp, #0x7F00\n"
        "b main\n"
    );
}
