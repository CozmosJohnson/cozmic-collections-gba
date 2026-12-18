#include <stdint.h>

/* GBA Header placed at 0x08000000 (0xC0 bytes) */
__attribute__((section(".gba_header"), used))
const uint8_t gba_header[0xC0] = {
    /* 0x00: ARM branch instruction to 0x080000C0 (b _start) */
    0x2E, 0x00, 0x00, 0xEA,

    /* 0x04..0x9F: Required Nintendo logo bitmap (156 bytes) */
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

    /* 0xA0..0xAB: Game title (12 bytes) */
    'C', 'O', 'Z', 'M', 'I', 'C', 'C', 'O', 'L', 'L', 0, 0,

    /* 0xAC..0xAF: Game code (4 bytes) */
    'A', '0', '0', '1',

    /* 0xB0..0xB1: Maker code (2 bytes) */
    'A', 'C',

    /* 0xB2: Fixed value (0x96) */
    0x96,

    /* 0xB3..0xBC: Unit/device/reserved */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,

    /* 0xBD: Complement checksum (filled by build workflow) */
    0,

    /* 0xBE..0xBF: Reserved */
    0, 0
};

#define REG_DISPCNT  (*(volatile uint16_t *)0x04000000)
#define REG_VCOUNT   (*(volatile uint16_t *)0x04000006)
#define REG_KEYINPUT (*(volatile uint16_t *)0x04000130)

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

#define VRAM        ((volatile uint16_t *)0x06000000)
#define VRAM32      ((volatile uint32_t *)0x06000000)
#define SCREEN_W    240
#define SCREEN_H    160

#define MAX_HP               20
#define OPENING_HAND         5
#define MAX_HAND             7
#define DECK_SIZE            30
#define MAX_COPIES_PER_CARD  2
#define POOL_SIZE            18
#define ZONE_COUNT           5
#define TRAP_COUNT           3
#define CARD_W               26
#define CARD_H               24
#define HAND_BASE_Y          124
#define ELEVATE_PX           5
#define LOAD_MIN_FRAMES      28  /* ~0.47s at ~59.7 Hz VBlank */
#define LOAD_MAX_FRAMES      600 /* ~10.0s ceiling */

#define TITLE_STAR_COUNT     68

#define LOAD_BAR_X           30
#define LOAD_BAR_Y           112
#define LOAD_BAR_W           (SCREEN_W - 60)
#define LOAD_BAR_H           10

#define C_START_X      22
#define C_W            36
#define C_GAP          4
#define C_H            18
#define OPP_CREATURE_Y 47
#define PLR_CREATURE_Y 72

#define T_START_X      58
#define T_W            38
#define T_GAP          5
#define T_H            15
#define OPP_TRAP_Y     22
#define PLR_TRAP_Y     96

#define FLAG_RUSH      (1 << 0)

enum FocusRow {
    FOCUS_HAND = 0,
    FOCUS_PLR_TRAP = 1,
    FOCUS_PLR_CREATURE = 2,
    FOCUS_OPP_CREATURE = 3,
    FOCUS_OPP_TRAP = 4
};

enum ViewMode {
    VIEW_BOARD = 0,
    VIEW_FULL_ART = 1,
    VIEW_DETAILS = 2
};

enum ArtSide {
    ART_FRONT = 0,
    ART_BACK = 1
};

enum DetailSide {
    DETAIL_STATS = 0,
    DETAIL_DESC = 1
};

enum DuelPhase {
    PHASE_TITLE       = 0,
    PHASE_LOADING     = 1,
    PHASE_D20_ROLL    = 2,
    PHASE_PLR_TURN    = 3,
    PHASE_AI_TURN     = 4,
    PHASE_GAME_OVER   = 5,
    PHASE_UNLOADING   = 6
};

enum CardKind {
    CARD_NONE = 0,
    CARD_CREATURE = 1,
    CARD_TRAP = 2,
    CARD_GEAR = 3,
    CARD_SPELL = 4
};

enum SpellEffect {
    SPELL_NONE      = 0,
    SPELL_FIREBOLT  = 1,
    SPELL_HEAL      = 2,
    SPELL_DIRECT    = 3,
    SPELL_BLACKHOLE = 4
};

struct Card {
    uint8_t active;
    uint8_t kind;
    uint8_t card_id;
    int8_t atk;
    int8_t def;
    int8_t hp;
    int8_t origin_hand;
    uint8_t exhausted;
    uint8_t flags;
    int8_t gear_slot;
    uint8_t spell_effect;
};

struct TitleStar {
    uint8_t x;
    uint8_t y;
    uint8_t size;
    uint16_t color;
};

struct LoadBarPalette {
    uint16_t bg;
    uint16_t box_bg;
    uint16_t rim;
    uint16_t accent;
    uint16_t fill;
    uint16_t hi;
    uint16_t fuse;
    uint16_t spark;
};

#define RGB15(r, g, b) \
    ((uint16_t)(((r) & 31) | (((g) & 31) << 5) | (((b) & 31) << 10)))

static inline uint16_t rgb15(uint16_t r, uint16_t g, uint16_t b) {
    return RGB15(r, g, b);
}

static uint32_t udiv_u32(uint32_t num, uint32_t den) {
    if (den == 0) return 0;
    uint32_t q = 0;
    uint32_t r = 0;
    for (int i = 31; i >= 0; i--) {
        r = (r << 1) | ((num >> i) & 1u);
        if (r >= den) {
            r -= den;
            q |= (1u << i);
        }
    }
    return q;
}

static void vsync(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}

static void clear_vram_fast(uint16_t color) {
    uint32_t pair = ((uint32_t)color << 16) | (uint32_t)color;
    int total32 = (SCREEN_W * SCREEN_H) / 2;
    for (int i = 0; i < total32; i++) {
        VRAM32[i] = pair;
    }
}

static void fill_rect(int x, int y, int w, int h, uint16_t color) {
    for (int py = y; py < y + h; py++) {
        if (py < 0 || py >= SCREEN_H) continue;
        int row = py * SCREEN_W;
        for (int px = x; px < x + w; px++) {
            if (px < 0 || px >= SCREEN_W) continue;
            VRAM[row + px] = color;
        }
    }
}

static void draw_rect_outline(int x, int y, int w, int h, uint16_t color) {
    fill_rect(x, y, w, 1, color);
    fill_rect(x, y + h - 1, w, 1, color);
    fill_rect(x, y, 1, h, color);
    fill_rect(x + w - 1, y, 1, h, color);
}

static const uint8_t *glyph_5x7(char ch) {
    static const uint8_t g_space[7] = { 0, 0, 0, 0, 0, 0, 0 };
    static const uint8_t g_bang[7]  = { 4, 4, 4, 4, 4, 0, 4 };
    static const uint8_t g_a[7]     = { 14, 17, 17, 31, 17, 17, 17 };
    static const uint8_t g_c[7]     = { 14, 17, 16, 16, 16, 17, 14 };
    static const uint8_t g_d[7]     = { 30, 17, 17, 17, 17, 17, 30 };
    static const uint8_t g_e[7]     = { 31, 16, 16, 30, 16, 16, 31 };
    static const uint8_t g_f[7]     = { 31, 16, 16, 28, 16, 16, 16 };
    static const uint8_t g_g[7]     = { 14, 17, 16, 23, 17, 17, 15 };
    static const uint8_t g_h[7]     = { 17, 17, 17, 31, 17, 17, 17 };
    static const uint8_t g_i[7]     = { 14, 4, 4, 4, 4, 4, 14 };
    static const uint8_t g_k[7]     = { 17, 18, 20, 24, 20, 18, 17 };
    static const uint8_t g_l[7]     = { 16, 16, 16, 16, 16, 16, 31 };
    static const uint8_t g_m[7]     = { 17, 27, 21, 21, 17, 17, 17 };
    static const uint8_t g_n[7]     = { 17, 25, 21, 19, 17, 17, 17 };
    static const uint8_t g_o[7]     = { 14, 17, 17, 17, 17, 17, 14 };
    static const uint8_t g_p[7]     = { 30, 17, 17, 30, 16, 16, 16 };
    static const uint8_t g_r[7]     = { 30, 17, 17, 30, 20, 18, 17 };
    static const uint8_t g_s[7]     = { 15, 16, 16, 14, 1, 1, 30 };
    static const uint8_t g_t[7]     = { 31, 4, 4, 4, 4, 4, 4 };
    static const uint8_t g_u[7]     = { 17, 17, 17, 17, 17, 17, 14 };
    static const uint8_t g_v[7]     = { 17, 17, 17, 17, 17, 10, 4 };
    static const uint8_t g_w[7]     = { 17, 17, 17, 21, 21, 27, 17 };
    static const uint8_t g_y[7]     = { 17, 17, 17, 14, 4, 4, 4 };
    static const uint8_t g_z[7]     = { 31, 1, 2, 4, 8, 16, 31 };
    static const uint8_t g_0[7]     = { 14, 17, 19, 21, 25, 17, 14 };
    static const uint8_t g_1[7]     = { 4, 12, 4, 4, 4, 4, 14 };
    static const uint8_t g_2[7]     = { 14, 17, 1, 6, 8, 16, 31 };
    static const uint8_t g_3[7]     = { 30, 1, 1, 14, 1, 1, 30 };
    static const uint8_t g_4[7]     = { 2, 6, 10, 18, 31, 2, 2 };
    static const uint8_t g_5[7]     = { 31, 16, 30, 1, 1, 17, 14 };
    static const uint8_t g_6[7]     = { 14, 16, 30, 17, 17, 17, 14 };
    static const uint8_t g_7[7]     = { 31, 1, 2, 4, 8, 8, 8 };
    static const uint8_t g_8[7]     = { 14, 17, 17, 14, 17, 17, 14 };
    static const uint8_t g_9[7]     = { 14, 17, 17, 15, 1, 1, 14 };

    switch (ch) {
        case '!': return g_bang;
        case 'A': return g_a;
        case 'C': return g_c;
        case 'D': return g_d;
        case 'E': return g_e;
        case 'F': return g_f;
        case 'G': return g_g;
        case 'H': return g_h;
        case 'I': return g_i;
        case 'K': return g_k;
        case 'L': return g_l;
        case 'M': return g_m;
        case 'N': return g_n;
        case 'O': return g_o;
        case 'P': return g_p;
        case 'R': return g_r;
        case 'S': return g_s;
        case 'T': return g_t;
        case 'U': return g_u;
        case 'V': return g_v;
        case 'W': return g_w;
        case 'Y': return g_y;
        case 'Z': return g_z;
        case '0': return g_0;
        case '1': return g_1;
        case '2': return g_2;
        case '3': return g_3;
        case '4': return g_4;
        case '5': return g_5;
        case '6': return g_6;
        case '7': return g_7;
        case '8': return g_8;
        case '9': return g_9;
        default:  return g_space;
    }
}

static void draw_text_5x7(int x, int y, const char *str, int scale, uint16_t color) {
    int cx = x;
    for (int i = 0; str[i] != '\0'; i++) {
        const uint8_t *rows = glyph_5x7(str[i]);
        for (int r = 0; r < 7; r++) {
            uint8_t bits = rows[r];
            for (int c = 0; c < 5; c++) {
                if (bits & (1 << (4 - c))) {
                    for (int sy = 0; sy < scale; sy++) {
                        int py = y + r * scale + sy;
                        if (py < 0 || py >= SCREEN_H) continue;
                        int row_off = py * SCREEN_W;
                        for (int sx = 0; sx < scale; sx++) {
                            int px = cx + c * scale + sx;
                            if (px >= 0 && px < SCREEN_W) {
                                VRAM[row_off + px] = color;
                            }
                        }
                    }
                }
            }
        }
        cx += 6 * scale;
    }
}

static void draw_two_digits(int x, int y, int val, int scale, uint16_t color) {
    int v = (val < 0) ? 0 : ((val > 99) ? 99 : val);
    int tens = 0;
    while (v >= 10) {
        v -= 10;
        tens++;
    }
    char buf[3];
    buf[0] = (char)('0' + tens);
    buf[1] = (char)('0' + v);
    buf[2] = '\0';
    draw_text_5x7(x, y, buf, scale, color);
}

static uint32_t lcg_next(uint32_t *state) {
    *state = (*state * 1664525u) + 1013904223u;
    return *state;
}

static int roll_d20_1_to_20(uint32_t seed) {
    unsigned int v = (unsigned int)(seed ^ (REG_VCOUNT * 1103515245u + 12345u));
    unsigned int r0_19 = (v >> 3) & 15u;
    if (v & 1u) r0_19 += 4u;
    if (r0_19 > 19u) r0_19 -= 20u;
    return (int)r0_19 + 1;
}

/* Biased toward fast loads (~0.5s - 2.5s most of the time), rare up to 10s */
static int roll_load_frames(uint32_t *seed) {
    uint32_t r1 = lcg_next(seed) ^ ((uint32_t)REG_VCOUNT * 2654435761u);
    uint32_t r2 = lcg_next(seed);
    uint32_t u1 = r1 >> 16; /* 0..65535 */
    uint32_t u2 = r2 >> 16; /* 0..65535 */
    uint32_t bucket = (u1 * u2) >> 16; /* squared skew toward 0 */
    uint32_t span = (uint32_t)(LOAD_MAX_FRAMES - LOAD_MIN_FRAMES);
    int frames = LOAD_MIN_FRAMES + (int)((bucket * span) >> 16);
    if (frames > LOAD_MAX_FRAMES) frames = LOAD_MAX_FRAMES;
    return frames;
}

static struct LoadBarPalette roll_load_palette(uint32_t *seed) {
    static const struct LoadBarPalette palettes[6] = {
        /* 0: Black on Pop Cyan */
        { 0x0000, RGB15(2, 3, 5), RGB15(8, 30, 31), RGB15(24, 10, 31),
          RGB15(4, 22, 29), RGB15(16, 31, 31), RGB15(31, 14, 28), 0x7FFF },
        /* 1: Black on Pop Neon Green */
        { 0x0000, RGB15(2, 4, 2), RGB15(10, 31, 14), RGB15(31, 24, 6),
          RGB15(4, 24, 10), RGB15(18, 31, 20), RGB15(8, 28, 31), 0x7FFF },
        /* 2: Black on Pop Purple */
        { 0x0000, RGB15(4, 2, 6), RGB15(24, 10, 31), RGB15(10, 30, 31),
          RGB15(16, 6, 28), RGB15(29, 17, 31), RGB15(31, 24, 6), 0x7FFF },
        /* 3: Black on Pop Orange */
        { 0x0000, RGB15(5, 3, 2), RGB15(31, 16, 4), RGB15(10, 28, 31),
          RGB15(26, 11, 3), RGB15(31, 23, 12), RGB15(26, 10, 31), 0x7FFF },
        /* 4: Black on Pop Magenta */
        { 0x0000, RGB15(5, 2, 4), RGB15(31, 10, 24), RGB15(12, 31, 22),
          RGB15(25, 5, 18), RGB15(31, 18, 29), RGB15(31, 27, 8), 0x7FFF },
        /* 5: Black on Pop Gold */
        { 0x0000, RGB15(5, 4, 1), RGB15(31, 26, 6), RGB15(20, 10, 31),
          RGB15(26, 19, 2), RGB15(31, 30, 16), RGB15(8, 30, 31), 0x7FFF }
    };
    uint32_t r = lcg_next(seed) ^ ((uint32_t)REG_VCOUNT * 1103515245u);
    int idx = (int)(((r >> 16) * 6u) >> 16);
    if (idx < 0 || idx > 5) idx = 0;
    return palettes[idx];
}

static int cos_q15_deg(int deg) {
    static const int16_t tbl[19] = {
            0,  2856,  5692,  8488, 11226, 13888, 16458, 18918, 21253, 23447,
        25486, 27355, 29041, 30532, 31817, 32767, 31817, 30532, 29041
    };
    int a = deg;
    if (a < -90) a = -90;
    if (a > 90)  a = 90;
    int idx = (a + 90) / 5;
    if (idx < 0) idx = 0;
    if (idx > 18) idx = 18;
    return tbl[idx];
}

static uint16_t prismatic_star_color(uint32_t idx, uint8_t tier) {
    static const uint16_t palette[7] = {
        0x7FFF, /* white */
        0x7E1F, /* bright cyan */
        0x7C1F, /* magenta */
        0x03FF, /* gold */
        0x03E0, /* emerald */
        0x7C10, /* violet */
        0x7F40  /* sky/ice */
    };
    uint16_t base = palette[idx % 7u];
    if (tier == 0) {
        return ((base & 0x001Fu) >> 2) |
               (((base >> 5) & 0x001Fu) >> 2) << 5 |
               (((base >> 10) & 0x001Fu) >> 2) << 10;
    }
    if (tier == 1) {
        return ((base & 0x001Fu) >> 1) |
               (((base >> 5) & 0x001Fu) >> 1) << 5 |
               (((base >> 10) & 0x001Fu) >> 1) << 10;
    }
    return base;
}

static const struct TitleStar *get_locked_title_starfield(void) {
    static struct TitleStar stars[TITLE_STAR_COUNT];
    static int initialized = 0;
    if (!initialized) {
        uint32_t s = 0xC021C05Bu ^ 0x9E3779B9u;
        for (int i = 0; i < TITLE_STAR_COUNT; i++) {
            s = s * 1664525u + 1013904223u;
            int x = 4 + (int)(((s >> 16) * (SCREEN_W - 8u)) >> 16);
            s = s * 1664525u + 1013904223u;
            int y = 4 + (int)(((s >> 16) * (SCREEN_H - 8u)) >> 16);

            uint8_t tier = (uint8_t)((i % 7 == 0) ? 2 : ((i % 3 == 0) ? 1 : 0));
            uint8_t size = (tier == 2) ? 2 : 1;

            stars[i].x = (uint8_t)x;
            stars[i].y = (uint8_t)y;
            stars[i].size = size;
            stars[i].color = prismatic_star_color((uint32_t)i * 3u + 1u, tier);
        }
        initialized = 1;
    }
    return stars;
}

static void draw_title_starfield(const struct TitleStar *stars) {
    clear_vram_fast(RGB15(0, 0, 0));
    for (int i = 0; i < TITLE_STAR_COUNT; i++) {
        const struct TitleStar *st = &stars[i];
        fill_rect(st->x, st->y, st->size, st->size, st->color);
        if (st->size == 2) {
            fill_rect(st->x - 2, st->y, 1, 2, st->color);
            fill_rect(st->x + 3, st->y, 1, 2, st->color);
            fill_rect(st->x, st->y - 2, 2, 1, st->color);
            fill_rect(st->x, st->y + 3, 2, 1, st->color);
        }
    }
}

static void draw_glyph_prismatic_arch(
    int cx,
    int cy,
    char ch,
    int scale,
    uint16_t rim_col,
    uint16_t top_col,
    uint16_t mid_col,
    uint16_t bot_col
) {
    const uint8_t *rows = glyph_5x7(ch);
    int gw = 5 * scale;
    int gh = 7 * scale;
    int x0 = cx - gw / 2;
    int y0 = cy - gh / 2;

    for (int r = 0; r < 7; r++) {
        uint8_t bits = rows[r];
        for (int c = 0; c < 5; c++) {
            if (bits & (1 << (4 - c))) {
                fill_rect(x0 + c * scale + 2, y0 + r * scale + 2, scale + 1, scale + 1, RGB15(0, 0, 0));
            }
        }
    }

    for (int r = 0; r < 7; r++) {
        uint8_t bits = rows[r];
        for (int c = 0; c < 5; c++) {
            if (bits & (1 << (4 - c))) {
                int px = x0 + c * scale;
                int py = y0 + r * scale;
                fill_rect(px - 1, py, scale + 2, scale, rim_col);
                fill_rect(px, py - 1, scale, scale + 2, rim_col);
            }
        }
    }

    for (int r = 0; r < 7; r++) {
        uint8_t bits = rows[r];
        uint16_t col = (r < 2) ? top_col : ((r < 5) ? mid_col : bot_col);
        for (int c = 0; c < 5; c++) {
            if (bits & (1 << (4 - c))) {
                fill_rect(x0 + c * scale, y0 + r * scale, scale, scale, col);
            }
        }
    }
}

static void draw_title_arch_banner(void) {
    static const char title[] = "COZMIC COLLECTIONS!";
    const int len = 19;
    const int scale = 2;
    const int advance = 12;
    const int total_w = (len - 1) * advance + (5 * scale);
    const int start_x = (SCREEN_W - total_w) / 2 + (5 * scale) / 2;
    const int base_y = 66;
    const int arch_lift = 16;

    static const uint16_t rims[6] = {
        0x7E1F, /* cyan */
        0x7C1F, /* magenta */
        0x03FF, /* gold */
        0x03E0, /* emerald */
        0x7C10, /* violet */
        0x7F40  /* ice */
    };

    for (int i = 0; i < len; i++) {
        int cx = start_x + i * advance;
        int t_num = (i * 2) - (len - 1);
        int deg = (t_num * 85) / (len - 1);
        int arch_q15 = cos_q15_deg(deg);
        int lift = (int)udiv_u32((uint32_t)(arch_lift * arch_q15), 32767u);
        int cy = base_y - lift;

        uint16_t rim = rims[i % 6];
        uint16_t top_c = RGB15(31, 28, 12);
        uint16_t mid_c = (i & 1) ? RGB15(10, 30, 31) : RGB15(31, 14, 29);
        uint16_t bot_c = (i & 1) ? RGB15(24, 10, 31) : RGB15(8, 24, 31);

        draw_glyph_prismatic_arch(cx, cy, title[i], scale, rim, top_c, mid_c, bot_c);
    }
}

static void draw_title_prompt(int blink_on, int *prompt_bg_saved, uint16_t *saved_prompt_bg) {
    const int px = 52;
    const int py = 122;
    const int pw = 136;
    const int ph = 18;

    if (!(*prompt_bg_saved)) {
        for (int y = 0; y < ph; y++) {
            for (int x = 0; x < pw; x++) {
                saved_prompt_bg[y * pw + x] = VRAM[(py + y) * SCREEN_W + (px + x)];
            }
        }
        *prompt_bg_saved = 1;
    }

    for (int y = 0; y < ph; y++) {
        for (int x = 0; x < pw; x++) {
            VRAM[(py + y) * SCREEN_W + (px + x)] = saved_prompt_bg[y * pw + x];
        }
    }

    if (blink_on) {
        draw_text_5x7(px + 3, py + 3, "PRESS START", 2, RGB15(0, 0, 0));
        draw_text_5x7(px + 2, py + 2, "PRESS START", 2, RGB15(31, 26, 10));
    }
}

static void draw_title_screen_base(int initial_blink_on, int *prompt_bg_saved, uint16_t *saved_prompt_bg) {
    const struct TitleStar *stars = get_locked_title_starfield();
    *prompt_bg_saved = 0;
    draw_title_starfield(stars);
    draw_title_arch_banner();
    draw_title_prompt(initial_blink_on, prompt_bg_saved, saved_prompt_bg);
}

static void draw_loading_bar_init(int reversing, const struct LoadBarPalette *pal) {
    clear_vram_fast(pal->bg);

    draw_rect_outline(56, 24, 128, 74, pal->accent);
    fill_rect(58, 26, 124, 70, pal->box_bg);
    draw_text_5x7(reversing ? 66 : 78, 54, reversing ? "UNLOADING" : "LOADING", 2, pal->rim);

    fill_rect(LOAD_BAR_X, LOAD_BAR_Y, LOAD_BAR_W, LOAD_BAR_H, pal->box_bg);
    draw_rect_outline(LOAD_BAR_X, LOAD_BAR_Y, LOAD_BAR_W, LOAD_BAR_H, pal->rim);
    if (!reversing) {
        draw_rect_outline(LOAD_BAR_X - 1, LOAD_BAR_Y + 1, LOAD_BAR_W + 2, LOAD_BAR_H - 2, pal->accent);
    } else {
        draw_rect_outline(LOAD_BAR_X + 1, LOAD_BAR_Y - 1, LOAD_BAR_W - 2, LOAD_BAR_H + 2, pal->accent);
    }
}

static void draw_loading_bar_step_ex(
    int frame_idx,
    int total_frames,
    int reversing,
    const struct LoadBarPalette *pal,
    int *prev_fill_w
) {
    int max_f = (total_frames < 1) ? 1 : total_frames;
    int clamped = (frame_idx < 0) ? 0 : ((frame_idx > max_f) ? max_f : frame_idx);
    int inner_x = LOAD_BAR_X + 2;
    int inner_y = LOAD_BAR_Y + 2;
    int inner_w = LOAD_BAR_W - 4;
    int inner_h = LOAD_BAR_H - 4;
    int fill_w = (int)udiv_u32((uint32_t)(clamped * inner_w), (uint32_t)max_f);

    fill_rect(inner_x, inner_y, inner_w, inner_h, pal->box_bg);
    if (fill_w > 0) {
        int fuse_len = 14;
        int spark_pulse = (frame_idx >> 1) & 1;

        if (!reversing) {
            fill_rect(inner_x, inner_y, fill_w, inner_h, pal->fill);
            fill_rect(inner_x, inner_y, fill_w, 2, pal->hi);

            int fuse_x = inner_x + fill_w - fuse_len;
            if (fuse_x < inner_x) fuse_x = inner_x;
            int fuse_w = (inner_x + fill_w) - fuse_x;
            fill_rect(fuse_x, inner_y + 1, fuse_w, inner_h - 2, pal->accent);
            fill_rect(fuse_x + (fuse_w / 2), inner_y + 1, fuse_w - (fuse_w / 2), 2, pal->fuse);
            fill_rect(inner_x + fill_w - 3, inner_y, 3, inner_h,
                      spark_pulse ? pal->spark : pal->fuse);
        } else {
            int fill_x = inner_x + inner_w - fill_w;
            fill_rect(fill_x, inner_y, fill_w, inner_h, pal->fill);
            fill_rect(fill_x, inner_y + inner_h - 2, fill_w, 2, pal->hi);

            int fuse_end = fill_x + fuse_len;
            if (fuse_end > inner_x + inner_w) fuse_end = inner_x + inner_w;
            int fuse_w = fuse_end - fill_x;
            fill_rect(fill_x, inner_y + 1, fuse_w, inner_h - 2, pal->accent);
            fill_rect(fill_x, inner_y + inner_h - 3, fuse_w - (fuse_w / 2), 2, pal->fuse);
            fill_rect(fill_x, inner_y, 3, inner_h,
                      spark_pulse ? pal->spark : pal->fuse);
        }
    }
    *prev_fill_w = fill_w;
}

static void draw_d20_overlay(int plr_roll, int ai_roll, enum DuelPhase next_phase) {
    uint16_t bg_dim   = RGB15(4, 5, 11);
    uint16_t box_bg   = RGB15(7, 10, 18);
    uint16_t gold_col = RGB15(31, 24, 6);
    uint16_t plr_col  = RGB15(10, 26, 31);
    uint16_t ai_col   = RGB15(31, 11, 12);
    uint16_t txt_col  = RGB15(28, 30, 31);

    clear_vram_fast(bg_dim);

    int bx = 26;
    int by = 26;
    int bw = SCREEN_W - 52;
    int bh = SCREEN_H - 52;
    fill_rect(bx, by, bw, bh, box_bg);
    draw_rect_outline(bx, by, bw, bh, gold_col);
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, plr_col);

    draw_text_5x7(bx + 46, by + 10, "D20 ROLL", 2, gold_col);

    draw_text_5x7(bx + 22, by + 38, "PLR", 1, plr_col);
    draw_two_digits(bx + 48, by + 36, plr_roll, 2, txt_col);

    draw_text_5x7(bx + 114, by + 38, "AI", 1, ai_col);
    draw_two_digits(bx + 134, by + 36, ai_roll, 2, txt_col);

    if (next_phase == PHASE_PLR_TURN) {
        draw_text_5x7(bx + 26, by + 66, "PLAYER GOES FIRST!", 1, plr_col);
    } else {
        draw_text_5x7(bx + 36, by + 66, "AI GOES FIRST!", 1, ai_col);
    }

    draw_text_5x7(bx + 30, by + 88, "A DUEL   B TITLE", 1, gold_col);
}

static void draw_game_over_overlay(int player_won, int plr_hp, int ai_hp) {
    uint16_t bg_dim   = RGB15(4, 5, 11);
    uint16_t box_bg   = RGB15(7, 10, 18);
    uint16_t gold_col = RGB15(31, 24, 6);
    uint16_t win_col  = RGB15(12, 31, 18);
    uint16_t lose_col = RGB15(31, 11, 12);
    uint16_t txt_col  = RGB15(28, 30, 31);

    clear_vram_fast(bg_dim);

    int bx = 26;
    int by = 30;
    int bw = SCREEN_W - 52;
    int bh = SCREEN_H - 60;
    fill_rect(bx, by, bw, bh, box_bg);
    draw_rect_outline(bx, by, bw, bh, gold_col);
    draw_rect_outline(bx + 2, by + 2, bw - 4, bh - 4, player_won ? win_col : lose_col);

    draw_text_5x7(bx + 38, by + 14, player_won ? "VICTORY!" : "DEFEAT!", 2,
                  player_won ? win_col : lose_col);

    draw_text_5x7(bx + 24, by + 48, "PLR", 1, win_col);
    draw_two_digits(bx + 50, by + 46, plr_hp, 2, txt_col);

    draw_text_5x7(bx + 114, by + 48, "AI", 1, lose_col);
    draw_two_digits(bx + 134, by + 46, ai_hp, 2, txt_col);

    draw_text_5x7(bx + 30, by + 82, "PRESS START TO RETRY", 1, gold_col);
}

static int hand_gap_for_count(int hand_count) {
    return (hand_count >= 6) ? 2 : 4;
}

static int hand_card_x(int index, int hand_count) {
    if (hand_count <= 0) return (SCREEN_W - CARD_W) / 2;
    int gap = hand_gap_for_count(hand_count);
    int total_w = hand_count * CARD_W + (hand_count - 1) * gap;
    int start_x = (SCREEN_W - total_w) / 2;
    return start_x + index * (CARD_W + gap);
}

static int abs_i(int v) {
    return (v < 0) ? -v : v;
}

static int hand_center_x(int index, int hand_count) {
    return hand_card_x(index, hand_count) + CARD_W / 2;
}

static int creature_center_x(int index) {
    return C_START_X + index * (C_W + C_GAP) + C_W / 2;
}

static int trap_center_x(int index) {
    return T_START_X + index * (T_W + T_GAP) + T_W / 2;
}

static int current_focus_center_x(
    int focus_row,
    int hand_count,
    int hand_sel,
    int plr_trap_sel,
    int plr_cre_sel,
    int opp_cre_sel,
    int opp_trap_sel
) {
    if (focus_row == FOCUS_HAND) return hand_center_x(hand_sel, hand_count);
    if (focus_row == FOCUS_PLR_TRAP) return trap_center_x(plr_trap_sel);
    if (focus_row == FOCUS_PLR_CREATURE) return creature_center_x(plr_cre_sel);
    if (focus_row == FOCUS_OPP_CREATURE) return creature_center_x(opp_cre_sel);
    return trap_center_x(opp_trap_sel);
}

static int pick_aligned_hand(int hand_count, int target_x, int memory_idx) {
    int best_idx = -1;
    int best_score = 999999;
    for (int i = 0; i < hand_count; i++) {
        int dx = abs_i(hand_center_x(i, hand_count) - target_x);
        int mem_bias = (memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0;
        int score = dx * 4 + mem_bias;
        if (score < best_score) {
            best_score = score;
            best_idx = i;
        }
    }
    return best_idx;
}

static int pick_aligned_creature(const struct Card slots[ZONE_COUNT], int target_x, int memory_idx) {
    int best_idx = -1;
    int best_score = 999999;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active) continue;
        int dx = abs_i(creature_center_x(i) - target_x);
        int mem_bias = (memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0;
        int score = dx * 4 + mem_bias;
        if (score < best_score) {
            best_score = score;
            best_idx = i;
        }
    }
    return best_idx;
}

static int count_active_creatures(const struct Card slots[ZONE_COUNT]) {
    int n = 0;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (slots[i].active) n++;
    }
    return n;
}

static int pick_nearest_creature(const struct Card slots[ZONE_COUNT], int src_idx) {
    if (src_idx >= 0 && src_idx < ZONE_COUNT && slots[src_idx].active) {
        return src_idx;
    }
    int best_idx = -1;
    int best_dist = 999999;
    int src_x = creature_center_x(src_idx);
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!slots[i].active) continue;
        int d = abs_i(creature_center_x(i) - src_x);
        if (d < best_dist) {
            best_dist = d;
            best_idx = i;
        }
    }
    return best_idx;
}

static int pick_next_ready_creature(const struct Card slots[ZONE_COUNT], int cur_idx) {
    int idx = cur_idx;
    for (int step = 0; step < ZONE_COUNT; step++) {
        idx++;
        if (idx >= ZONE_COUNT) idx = 0;
        if (slots[idx].active && !slots[idx].exhausted) return idx;
    }
    return cur_idx;
}

static void reset_creature_exhaustion(struct Card slots[ZONE_COUNT]) {
    for (int i = 0; i < ZONE_COUNT; i++) {
        slots[i].exhausted = 0;
    }
}

static void send_trap_to_graveyard(struct Card traps[TRAP_COUNT], int slot, int *gy_count) {
    if (slot < 0 || slot >= TRAP_COUNT) return;
    if (!traps[slot].active) return;
    traps[slot].active = 0;
    traps[slot].kind = CARD_NONE;
    traps[slot].card_id = 0;
    traps[slot].atk = 0;
    traps[slot].def = 0;
    traps[slot].hp = 0;
    traps[slot].origin_hand = -1;
    traps[slot].exhausted = 0;
    traps[slot].flags = 0;
    traps[slot].gear_slot = -1;
    traps[slot].spell_effect = SPELL_NONE;
    (*gy_count)++;
}

static void destroy_creature_and_gear(
    struct Card cre[ZONE_COUNT],
    int cre_slot,
    struct Card traps[TRAP_COUNT],
    int *gy_count
) {
    if (cre_slot < 0 || cre_slot >= ZONE_COUNT || !cre[cre_slot].active) return;
    int gslot = cre[cre_slot].gear_slot;
    if (gslot >= 0 && gslot < TRAP_COUNT) {
        send_trap_to_graveyard(traps, gslot, gy_count);
    }
    cre[cre_slot].active = 0;
    cre[cre_slot].kind = CARD_NONE;
    cre[cre_slot].card_id = 0;
    cre[cre_slot].atk = 0;
    cre[cre_slot].def = 0;
    cre[cre_slot].hp = 0;
    cre[cre_slot].origin_hand = -1;
    cre[cre_slot].exhausted = 0;
    cre[cre_slot].flags = 0;
    cre[cre_slot].gear_slot = -1;
    cre[cre_slot].spell_effect = SPELL_NONE;
    (*gy_count)++;
}

static int can_play_spell(
    const struct Card *spell,
    const struct Card plr_cre[ZONE_COUNT],
    const struct Card opp_cre[ZONE_COUNT]
) {
    if (!spell || spell->kind != CARD_SPELL) return 0;
    switch (spell->spell_effect) {
        case SPELL_FIREBOLT:
            return count_active_creatures(opp_cre) > 0;
        case SPELL_HEAL:
            return count_active_creatures(plr_cre) > 0;
        case SPELL_DIRECT:
            return spell->atk > 0;
        case SPELL_BLACKHOLE:
            return (count_active_creatures(plr_cre) + count_active_creatures(opp_cre)) > 0;
        default:
            return 0;
    }
}

static int pick_aligned_trap(const struct Card slots[TRAP_COUNT], int target_x, int memory_idx) {
    int best_idx = -1;
    int best_score = 999999;
    for (int i = 0; i < TRAP_COUNT; i++) {
        if (!slots[i].active) continue;
        int dx = abs_i(trap_center_x(i) - target_x);
        int mem_bias = (memory_idx >= 0) ? abs_i(i - memory_idx) * 3 : 0;
        int score = dx * 4 + mem_bias;
        if (score < best_score) {
            best_score = score;
            best_idx = i;
        }
    }
    return best_idx;
}

static int pick_center_outward_creature_slot(const struct Card slots[ZONE_COUNT]) {
    static const int order[ZONE_COUNT] = { 2, 1, 3, 0, 4 };
    for (int i = 0; i < ZONE_COUNT; i++) {
        int s = order[i];
        if (!slots[s].active) return s;
    }
    return -1;
}

static int pick_corresponding_open_trap_slot(const struct Card slots[TRAP_COUNT], int src_x) {
    int best_idx = -1;
    int best_dist = 999999;
    for (int i = 0; i < TRAP_COUNT; i++) {
        if (slots[i].active) continue;
        int dist = abs_i(trap_center_x(i) - src_x);
        if (dist < best_dist) {
            best_dist = dist;
            best_idx = i;
        }
    }
    return best_idx;
}

static int step_card_row_wrap(const struct Card *slots, int count, int cur_idx, int dir) {
    if (count <= 0) return cur_idx;
    int idx = cur_idx;
    for (int step = 0; step < count; step++) {
        if (dir > 0) {
            idx++;
            if (idx >= count) idx = 0;
        } else {
            idx--;
            if (idx < 0) idx = count - 1;
        }
        if (slots[idx].active) return idx;
    }
    return cur_idx;
}

static int step_ready_creature_wrap(const struct Card slots[ZONE_COUNT], int cur_idx, int dir) {
    int idx = cur_idx;
    for (int step = 0; step < ZONE_COUNT; step++) {
        if (dir > 0) {
            idx++;
            if (idx >= ZONE_COUNT) idx = 0;
        } else {
            idx--;
            if (idx < 0) idx = ZONE_COUNT - 1;
        }
        if (slots[idx].active && !slots[idx].exhausted) return idx;
    }
    return step_card_row_wrap(slots, ZONE_COUNT, cur_idx, dir);
}

static int step_hand_horizontal_wrap(int hand_count, int cur_idx, int dir) {
    if (hand_count <= 0) return 0;
    if (dir > 0) {
        int next = cur_idx + 1;
        return (next >= hand_count) ? 0 : next;
    } else {
        int next = cur_idx - 1;
        return (next < 0) ? (hand_count - 1) : next;
    }
}

static void copy_card(struct Card *dst, const struct Card *src) {
    dst->active = src->active;
    dst->kind = src->kind;
    dst->card_id = src->card_id;
    dst->atk = src->atk;
    dst->def = src->def;
    dst->hp = src->hp;
    dst->origin_hand = src->origin_hand;
    dst->exhausted = src->exhausted;
    dst->flags = src->flags;
    dst->gear_slot = src->gear_slot;
    dst->spell_effect = src->spell_effect;
}

static uint16_t card_fill_color(uint8_t kind, uint16_t creature_fill) {
    if (kind == CARD_TRAP)  return RGB15(16, 7, 19);
    if (kind == CARD_GEAR)  return RGB15(20, 14, 5);
    if (kind == CARD_SPELL) return RGB15(6, 16, 22);
    return creature_fill;
}

static void build_deck_from_pool(
    const struct Card pool[POOL_SIZE],
    struct Card deck[DECK_SIZE],
    uint32_t *seed
) {
    int filled = 0;
    for (int i = 0; i < POOL_SIZE && filled < DECK_SIZE; i++) {
        for (int c = 0; c < MAX_COPIES_PER_CARD && filled < DECK_SIZE; c++) {
            copy_card(&deck[filled], &pool[i]);
            filled++;
        }
    }

    for (int i = DECK_SIZE - 1; i > 0; i--) {
        uint32_t r = lcg_next(seed);
        int j = (int)(((r >> 16) * (uint32_t)(i + 1)) >> 16);
        if (j > i) j = i;
        struct Card tmp;
        copy_card(&tmp, &deck[i]);
        copy_card(&deck[i], &deck[j]);
        copy_card(&deck[j], &tmp);
    }
}

static void build_legal_30_card_decks(
    struct Card plr_deck[DECK_SIZE],
    struct Card ai_deck_pool[DECK_SIZE],
    uint32_t *seed
) {
    static const struct Card plr_pool[POOL_SIZE] = {
        { 1, CARD_CREATURE,  1, 1, 1, 1, -1, 0, FLAG_RUSH, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  2, 2, 2, 2, -1, 0, FLAG_RUSH, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  3, 3, 3, 3, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  4, 4, 4, 4, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  5, 5, 5, 5, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  6, 6, 4, 5, -1, 0, FLAG_RUSH, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  7, 2, 3, 3, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  8, 3, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE,  9, 4, 5, 6, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 10, 1, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_GEAR,     11, 2, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_GEAR,     12, 3, 3, 3, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_SPELL,    13, 4, 1, 1, -1, 0, 0, -1, SPELL_FIREBOLT },
        { 1, CARD_SPELL,    14, 0, 1, 2, -1, 0, 0, -1, SPELL_HEAL },
        { 1, CARD_SPELL,    15, 3, 1, 1, -1, 0, 0, -1, SPELL_DIRECT },
        { 1, CARD_SPELL,    16, 0, 1, 1, -1, 0, 0, -1, SPELL_BLACKHOLE },
        { 1, CARD_TRAP,     17, 0, 4, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_TRAP,     18, 0, 2, 3, -1, 0, 0, -1, SPELL_NONE }
    };
    static const struct Card ai_pool[POOL_SIZE] = {
        { 1, CARD_CREATURE, 101, 1, 1, 1, -1, 0, FLAG_RUSH, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 102, 2, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 103, 2, 2, 2, -1, 0, FLAG_RUSH, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 104, 3, 3, 3, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 105, 3, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 106, 4, 4, 4, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 107, 1, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 108, 2, 3, 3, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 109, 5, 4, 4, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_CREATURE, 110, 3, 3, 3, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_GEAR,     111, 2, 2, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_GEAR,     112, 2, 3, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_SPELL,    113, 3, 1, 1, -1, 0, 0, -1, SPELL_DIRECT },
        { 1, CARD_SPELL,    114, 2, 1, 1, -1, 0, 0, -1, SPELL_DIRECT },
        { 1, CARD_SPELL,    115, 3, 1, 1, -1, 0, 0, -1, SPELL_FIREBOLT },
        { 1, CARD_SPELL,    116, 0, 1, 2, -1, 0, 0, -1, SPELL_HEAL },
        { 1, CARD_TRAP,     117, 0, 3, 2, -1, 0, 0, -1, SPELL_NONE },
        { 1, CARD_TRAP,     118, 0, 2, 2, -1, 0, 0, -1, SPELL_NONE }
    };

    build_deck_from_pool(plr_pool, plr_deck, seed);
    build_deck_from_pool(ai_pool, ai_deck_pool, seed);
}

static int draw_one_from_deck(
    struct Card deck[DECK_SIZE],
    int *deck_pos,
    struct Card hand[MAX_HAND],
    int *hand_count,
    int *gy_count
) {
    if (*deck_pos >= DECK_SIZE) return 0;
    if (*hand_count >= MAX_HAND) {
        (*deck_pos)++;
        (*gy_count)++;
        return 0;
    }
    copy_card(&hand[*hand_count], &deck[*deck_pos]);
    hand[*hand_count].origin_hand = -1;
    hand[*hand_count].exhausted = 0;
    hand[*hand_count].gear_slot = -1;
    (*deck_pos)++;
    (*hand_count)++;
    return 1;
}

static void init_starter_cards(
    struct Card plr_deck[DECK_SIZE],
    int *plr_deck_pos,
    struct Card hand[MAX_HAND],
    int *hand_count,
    int *plr_gy,
    struct Card ai_deck[DECK_SIZE],
    int *ai_deck_pos,
    struct Card plr_cre[ZONE_COUNT],
    struct Card plr_trap[TRAP_COUNT],
    struct Card opp_cre[ZONE_COUNT],
    struct Card opp_trap[TRAP_COUNT],
    uint32_t *rng_seed
) {
    build_legal_30_card_decks(plr_deck, ai_deck, rng_seed);
    *plr_deck_pos = 0;
    *ai_deck_pos = 0;
    *hand_count = 0;
    for (int i = 0; i < MAX_HAND; i++) {
        hand[i].active = 0;
        hand[i].kind = CARD_NONE;
        hand[i].card_id = 0;
        hand[i].atk = 0;
        hand[i].def = 0;
        hand[i].hp = 0;
        hand[i].origin_hand = -1;
        hand[i].exhausted = 0;
        hand[i].flags = 0;
        hand[i].gear_slot = -1;
        hand[i].spell_effect = SPELL_NONE;
    }
    for (int i = 0; i < OPENING_HAND; i++) {
        draw_one_from_deck(plr_deck, plr_deck_pos, hand, hand_count, plr_gy);
    }

    for (int i = 0; i < ZONE_COUNT; i++) {
        plr_cre[i].active = 0;
        plr_cre[i].kind = CARD_NONE;
        plr_cre[i].card_id = 0;
        plr_cre[i].atk = 0;
        plr_cre[i].def = 0;
        plr_cre[i].hp = 0;
        plr_cre[i].origin_hand = -1;
        plr_cre[i].exhausted = 0;
        plr_cre[i].flags = 0;
        plr_cre[i].gear_slot = -1;
        plr_cre[i].spell_effect = SPELL_NONE;

        opp_cre[i].active = 0;
        opp_cre[i].kind = CARD_NONE;
        opp_cre[i].card_id = 0;
        opp_cre[i].atk = 0;
        opp_cre[i].def = 0;
        opp_cre[i].hp = 0;
        opp_cre[i].origin_hand = -1;
        opp_cre[i].exhausted = 0;
        opp_cre[i].flags = 0;
        opp_cre[i].gear_slot = -1;
        opp_cre[i].spell_effect = SPELL_NONE;
    }

    for (int t = 0; t < TRAP_COUNT; t++) {
        plr_trap[t].active = 0;
        plr_trap[t].kind = CARD_NONE;
        plr_trap[t].card_id = 0;
        plr_trap[t].atk = 0;
        plr_trap[t].def = 0;
        plr_trap[t].hp = 0;
        plr_trap[t].origin_hand = -1;
        plr_trap[t].exhausted = 0;
        plr_trap[t].flags = 0;
        plr_trap[t].gear_slot = -1;
        plr_trap[t].spell_effect = SPELL_NONE;

        opp_trap[t].active = 0;
        opp_trap[t].kind = CARD_NONE;
        opp_trap[t].card_id = 0;
        opp_trap[t].atk = 0;
        opp_trap[t].def = 0;
        opp_trap[t].hp = 0;
        opp_trap[t].origin_hand = -1;
        opp_trap[t].exhausted = 0;
        opp_trap[t].flags = 0;
        opp_trap[t].gear_slot = -1;
        opp_trap[t].spell_effect = SPELL_NONE;
    }
}

static void draw_creature_slot_at(
    int x,
    int y,
    int selected,
    int armed,
    const struct Card *card,
    uint16_t bg_color,
    uint16_t creature_col,
    uint16_t occ_fill,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    uint16_t armed_col = RGB15(31, 10, 10);
    uint16_t tapped_border = RGB15(10, 11, 14);
    uint16_t tapped_fill   = RGB15(5, 6, 9);
    uint16_t outer = armed ? armed_col : (selected ? glow_outer : bg_color);
    uint16_t inner = armed ? glow_inner : (selected ? glow_inner : bg_color);

    uint16_t border_col = (card->active && card->exhausted) ? tapped_border : creature_col;
    uint16_t fill_col   = !card->active ? bg_color : (card->exhausted ? tapped_fill : occ_fill);

    draw_rect_outline(x - 2, y - 2, C_W + 4, C_H + 4, outer);
    draw_rect_outline(x - 1, y - 1, C_W + 2, C_H + 2, inner);
    fill_rect(x + 1, y + 1, C_W - 2, C_H - 2, fill_col);
    draw_rect_outline(x, y, C_W, C_H, border_col);
    if (card->active) {
        uint16_t atk_col = card->exhausted ? RGB15(14, 13, 11) : RGB15(31, 24, 10);
        uint16_t hp_col  = card->exhausted ? RGB15(11, 15, 12) : RGB15(14, 31, 18);
        draw_two_digits(x + 3, y + 5, card->atk, 1, atk_col);
        draw_two_digits(x + 21, y + 5, card->hp, 1, hp_col);
    }
}

static void draw_trap_slot_at(
    int tx,
    int ty,
    int selected,
    const struct Card *card,
    uint16_t bg_color,
    uint16_t trap_col,
    uint16_t occ_fill,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    uint16_t slot_fill = card->active ? card_fill_color(card->kind, occ_fill) : bg_color;
    draw_rect_outline(tx - 2, ty - 2, T_W + 4, T_H + 4,
                      selected ? glow_outer : bg_color);
    draw_rect_outline(tx - 1, ty - 1, T_W + 2, T_H + 2,
                      selected ? glow_inner : bg_color);
    fill_rect(tx + 1, ty + 1, T_W - 2, T_H - 2, slot_fill);
    draw_rect_outline(tx, ty, T_W, T_H, trap_col);
    if (card->active) {
        int stat = (card->kind == CARD_SPELL) ? card->atk : card->def;
        draw_two_digits(tx + 13, ty + 4, stat, 1, RGB15(28, 22, 31));
    }
}

static void draw_hand_card_at(
    int x,
    int y,
    int selected,
    const struct Card *card,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    uint16_t fill = card_fill_color(card->kind, card_fill);

    fill_rect(x, y, CARD_W, CARD_H, fill);
    draw_rect_outline(x, y, CARD_W, CARD_H, card_border);
    if (card->kind == CARD_TRAP) {
        draw_two_digits(x + 7, y + 8, card->def, 1, RGB15(31, 24, 16));
    } else if (card->kind == CARD_GEAR) {
        draw_two_digits(x + 7, y + 8, card->atk, 1, RGB15(31, 26, 12));
    } else if (card->spell_effect == SPELL_HEAL) {
        draw_two_digits(x + 7, y + 8, card->hp, 1, RGB15(14, 31, 18));
    } else if (card->spell_effect == SPELL_BLACKHOLE) {
        draw_text_5x7(x + 9, y + 8, "BH", 1, RGB15(28, 22, 31));
    } else {
        draw_two_digits(x + 7, y + 8, card->atk, 1, RGB15(31, 25, 10));
    }

    if (selected) {
        draw_rect_outline(x - 2, y - 2, CARD_W + 4, CARD_H + 4, glow_outer);
        draw_rect_outline(x - 1, y - 1, CARD_W + 2, CARD_H + 2, glow_inner);
    }
}

static void draw_hand_card(
    int index,
    int hand_count,
    int lift_px,
    int selected,
    const struct Card *card,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    int x = hand_card_x(index, hand_count);
    int y = HAND_BASE_Y - lift_px;
    draw_hand_card_at(x, y, selected, card, card_fill, card_border, glow_outer, glow_inner);
}

static void erase_card_only_bbox(int index, int hand_count, int lift_px, uint16_t bg_color) {
    int x = hand_card_x(index, hand_count);
    int y = HAND_BASE_Y - lift_px;
    fill_rect(x - 2, y - 2, CARD_W + 4, CARD_H + 4, bg_color);
}

static void redraw_hand_row_smooth(
    int new_count,
    int hand_sel,
    int focus_row,
    int lift[MAX_HAND],
    int prev_lift[MAX_HAND],
    const struct Card hand[MAX_HAND],
    uint16_t bg_color,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    fill_rect(0, HAND_BASE_Y - ELEVATE_PX - 3, SCREEN_W, CARD_H + ELEVATE_PX + 7, bg_color);
    for (int i = 0; i < new_count; i++) {
        int sel = (focus_row == FOCUS_HAND && i == hand_sel);
        draw_hand_card(
            i, new_count, lift[i], sel,
            &hand[i], card_fill, card_border, glow_outer, glow_inner
        );
        prev_lift[i] = lift[i];
    }
}

static void draw_hp_hud(int plr_hp, int ai_hp, int plr_gy, int ai_gy, enum DuelPhase phase, uint16_t bg_color) {
    int p_hp = (plr_hp < 0) ? 0 : ((plr_hp > MAX_HP) ? MAX_HP : plr_hp);
    int a_hp = (ai_hp < 0) ? 0 : ((ai_hp > MAX_HP) ? MAX_HP : ai_hp);

    fill_rect(10, 2, 72, 9, bg_color);
    if (phase == PHASE_PLR_TURN) {
        draw_text_5x7(10, 2, "PLR TURN", 1, RGB15(10, 26, 31));
    } else if (phase == PHASE_AI_TURN) {
        draw_text_5x7(10, 2, "AI TURN", 1, RGB15(31, 14, 12));
    } else {
        draw_text_5x7(10, 2, "D20", 1, RGB15(31, 24, 6));
    }

    fill_rect(136, 2, 48, 9, bg_color);
    draw_text_5x7(136, 2, "GY", 1, RGB15(24, 14, 16));
    draw_two_digits(152, 2, ai_gy, 1, RGB15(28, 18, 20));

    fill_rect(192, 2, 40, 9, bg_color);
    draw_text_5x7(192, 2, "HP", 1, RGB15(31, 12, 14));
    draw_two_digits(210, 2, a_hp, 1, RGB15(31, 18, 18));

    fill_rect(10, 151, 56, 8, bg_color);
    draw_text_5x7(10, 151, "GY", 1, RGB15(20, 16, 24));
    draw_two_digits(26, 151, plr_gy, 1, RGB15(24, 20, 28));

    fill_rect(192, 151, 40, 8, bg_color);
    draw_text_5x7(192, 151, "HP", 1, RGB15(12, 28, 16));
    draw_two_digits(210, 151, p_hp, 1, RGB15(20, 31, 22));
}

static void draw_board_inplace_after_ai(
    int focus_row,
    int hand_count,
    int hand_sel,
    const int lift[MAX_HAND],
    const struct Card hand[MAX_HAND],
    int plr_trap_sel,
    int plr_cre_sel,
    int opp_cre_sel,
    int opp_trap_sel,
    int armed_cre_idx,
    const struct Card plr_cre[ZONE_COUNT],
    const struct Card plr_trap[TRAP_COUNT],
    const struct Card opp_cre[ZONE_COUNT],
    const struct Card opp_trap[TRAP_COUNT],
    int plr_hp,
    int ai_hp,
    int plr_gy,
    int ai_gy,
    enum DuelPhase phase,
    uint16_t bg_color,
    uint16_t creature_col,
    uint16_t cre_occ_fill,
    uint16_t trap_col,
    uint16_t trap_occ_fill,
    uint16_t mid_col,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, phase, bg_color);
    fill_rect(14, 68, SCREEN_W - 28, 2, mid_col);

    for (int i = 0; i < ZONE_COUNT; i++) {
        int x = C_START_X + i * (C_W + C_GAP);
        draw_creature_slot_at(
            x, OPP_CREATURE_Y, (focus_row == FOCUS_OPP_CREATURE && i == opp_cre_sel), 0,
            &opp_cre[i], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner
        );
        draw_creature_slot_at(
            x, PLR_CREATURE_Y, (focus_row == FOCUS_PLR_CREATURE && i == plr_cre_sel),
            (armed_cre_idx == i),
            &plr_cre[i], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner
        );
    }

    for (int t = 0; t < TRAP_COUNT; t++) {
        int tx = T_START_X + t * (T_W + T_GAP);
        draw_trap_slot_at(
            tx, OPP_TRAP_Y, (focus_row == FOCUS_OPP_TRAP && t == opp_trap_sel),
            &opp_trap[t], bg_color, trap_col, trap_occ_fill, glow_outer, glow_inner
        );
        draw_trap_slot_at(
            tx, PLR_TRAP_Y, (focus_row == FOCUS_PLR_TRAP && t == plr_trap_sel),
            &plr_trap[t], bg_color, trap_col, trap_occ_fill, glow_outer, glow_inner
        );
    }

    fill_rect(0, HAND_BASE_Y - ELEVATE_PX - 3, SCREEN_W, CARD_H + ELEVATE_PX + 7, bg_color);
    for (int i = 0; i < hand_count; i++) {
        draw_hand_card(
            i, hand_count, lift[i], (focus_row == FOCUS_HAND && i == hand_sel),
            &hand[i], card_fill, card_border, glow_outer, glow_inner
        );
    }
}

static void draw_full_board_screen(
    int focus_row,
    int hand_count,
    int hand_sel,
    const int lift[MAX_HAND],
    const struct Card hand[MAX_HAND],
    int plr_trap_sel,
    int plr_cre_sel,
    int opp_cre_sel,
    int opp_trap_sel,
    int armed_cre_idx,
    const struct Card plr_cre[ZONE_COUNT],
    const struct Card plr_trap[TRAP_COUNT],
    const struct Card opp_cre[ZONE_COUNT],
    const struct Card opp_trap[TRAP_COUNT],
    int plr_hp,
    int ai_hp,
    int plr_gy,
    int ai_gy,
    enum DuelPhase phase,
    uint16_t bg_color,
    uint16_t creature_col,
    uint16_t cre_occ_fill,
    uint16_t trap_col,
    uint16_t trap_occ_fill,
    uint16_t mid_col,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    clear_vram_fast(bg_color);
    draw_board_inplace_after_ai(
        focus_row, hand_count, hand_sel, lift, hand,
        plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
        plr_cre, plr_trap, opp_cre, opp_trap,
        plr_hp, ai_hp, plr_gy, ai_gy, phase,
        bg_color, creature_col, cre_occ_fill,
        trap_col, trap_occ_fill, mid_col,
        card_fill, card_border, glow_outer, glow_inner
    );
}

static int rects_overlap(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh) {
    return (ax < bx + bw) && (ax + aw > bx) && (ay < by + bh) && (ay + ah > by);
}

static void animate_deal_opening_hand(
    int hand_count,
    int hand_sel,
    int focus_row,
    const int lift[MAX_HAND],
    const struct Card hand[MAX_HAND],
    uint16_t bg_color,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    for (int i = 0; i < hand_count; i++) {
        int target_x = hand_card_x(i, hand_count);
        int target_y = HAND_BASE_Y - ((focus_row == FOCUS_HAND && i == hand_sel) ? lift[i] : 0);
        int start_x = -CARD_W - 4;
        int prev_x = start_x;
        int steps = 10;

        for (int s = 1; s <= steps; s++) {
            int cur_x = start_x + ((target_x - start_x) * s) / steps;
            vsync();
            fill_rect(prev_x - 2, target_y - 2, CARD_W + 4, CARD_H + 4, bg_color);
            for (int prev = 0; prev < i; prev++) {
                int px = hand_card_x(prev, hand_count);
                int p_lift = (focus_row == FOCUS_HAND && prev == hand_sel) ? lift[prev] : 0;
                int py = HAND_BASE_Y - p_lift;
                if (rects_overlap(prev_x - 2, target_y - 2, CARD_W + 4, CARD_H + 4,
                                  px - 2, py - 2, CARD_W + 4, CARD_H + 4) ||
                    rects_overlap(cur_x - 2, target_y - 2, CARD_W + 4, CARD_H + 4,
                                  px - 2, py - 2, CARD_W + 4, CARD_H + 4)) {
                    draw_hand_card(
                        prev, hand_count, p_lift, 0,
                        &hand[prev], card_fill, card_border, glow_outer, glow_inner
                    );
                }
            }
            draw_hand_card_at(cur_x, target_y, 0, &hand[i],
                              card_fill, card_border, glow_outer, glow_inner);
            prev_x = cur_x;
        }
        vsync();
        fill_rect(target_x - 3, target_y - 3, CARD_W + 6, CARD_H + 6, bg_color);
        draw_hand_card_at(
            target_x, target_y,
            (focus_row == FOCUS_HAND && i == hand_sel),
            &hand[i], card_fill, card_border, glow_outer, glow_inner
        );
    }
}

static void ai_take_turn(
    struct Card ai_deck[DECK_SIZE],
    int *ai_deck_pos,
    struct Card opp_cre[ZONE_COUNT],
    struct Card opp_trap[TRAP_COUNT],
    struct Card plr_cre[ZONE_COUNT],
    struct Card plr_trap[TRAP_COUNT],
    int *plr_hp,
    int *ai_hp,
    int *plr_gy,
    int *ai_gy
) {
    if (*ai_deck_pos >= DECK_SIZE) *ai_deck_pos = 0;
    struct Card c = ai_deck[*ai_deck_pos];
    (*ai_deck_pos)++;

    if (c.kind == CARD_CREATURE) {
        int slot = pick_center_outward_creature_slot(opp_cre);
        if (slot >= 0) {
            c.active = 1;
            c.exhausted = (c.flags & FLAG_RUSH) ? 0 : 1;
            c.gear_slot = -1;
            copy_card(&opp_cre[slot], &c);
        } else {
            (*ai_gy)++;
        }
    } else if (c.kind == CARD_GEAR) {
        int ally = pick_aligned_creature(opp_cre, SCREEN_W / 2, -1);
        int tslot = pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2);
        if (ally >= 0 && tslot >= 0) {
            c.active = 1;
            c.exhausted = 0;
            c.gear_slot = (int8_t)ally;
            copy_card(&opp_trap[tslot], &c);
            opp_cre[ally].gear_slot = (int8_t)tslot;
            opp_cre[ally].atk = (int8_t)(opp_cre[ally].atk + c.atk);
            opp_cre[ally].def = (int8_t)(opp_cre[ally].def + c.def);
            opp_cre[ally].hp  = (int8_t)(opp_cre[ally].hp + c.hp);
            if (opp_cre[ally].atk > 99) opp_cre[ally].atk = 99;
            if (opp_cre[ally].hp > 99) opp_cre[ally].hp = 99;
        } else {
            (*ai_gy)++;
        }
    } else if (c.kind == CARD_SPELL) {
        if (c.spell_effect == SPELL_HEAL) {
            int heal_amt = (c.hp > 0) ? c.hp : 2;
            for (int z = 0; z < ZONE_COUNT; z++) {
                if (!opp_cre[z].active) continue;
                int healed = opp_cre[z].hp + heal_amt;
                if (healed > MAX_HP) healed = MAX_HP;
                opp_cre[z].hp = (int8_t)healed;
            }
        } else {
            *plr_hp -= c.atk;
            if (*plr_hp < 0) *plr_hp = 0;
        }
        (*ai_gy)++;
    } else {
        int tslot = pick_corresponding_open_trap_slot(opp_trap, SCREEN_W / 2);
        if (tslot >= 0) {
            c.active = 1;
            c.exhausted = 0;
            c.gear_slot = -1;
            copy_card(&opp_trap[tslot], &c);
        } else {
            (*ai_gy)++;
        }
    }

    if (*plr_hp <= 0 || *ai_hp <= 0) return;

    for (int i = 0; i < ZONE_COUNT; i++) {
        if (!opp_cre[i].active || opp_cre[i].exhausted) continue;
        int target = pick_aligned_creature(plr_cre, creature_center_x(i), -1);
        if (target >= 0) {
            int opp_dmg = opp_cre[i].atk;
            int plr_dmg = plr_cre[target].atk;
            plr_cre[target].hp = (int8_t)(plr_cre[target].hp - opp_dmg);
            opp_cre[i].hp = (int8_t)(opp_cre[i].hp - plr_dmg);
            if (plr_cre[target].hp <= 0) {
                destroy_creature_and_gear(plr_cre, target, plr_trap, plr_gy);
            }
            if (opp_cre[i].hp <= 0) {
                destroy_creature_and_gear(opp_cre, i, opp_trap, ai_gy);
            }
        } else {
            *plr_hp -= opp_cre[i].atk;
            if (*plr_hp < 0) *plr_hp = 0;
            if (*plr_hp <= 0) break;
        }
    }
    reset_creature_exhaustion(opp_cre);
}

static void update_inspection_slot_only(
    enum ViewMode mode,
    enum ArtSide art_side,
    enum DetailSide detail_side,
    int focus_row,
    int slot_index,
    const struct Card *card,
    uint16_t glow_outer
) {
    uint16_t art_bg   = RGB15(12, 18, 28);
    uint16_t panel_bg = RGB15(5, 7, 14);

    if (mode == VIEW_FULL_ART && art_side == ART_FRONT) {
        int art_w = 72;
        int art_x = (SCREEN_W - art_w) / 2;
        int art_y = 28;
        int max_w = art_w - 12;
        int stat_val = 1;
        if (card && card->active) {
            stat_val = (card->kind == CARD_TRAP) ? card->def : card->atk;
        }
        int badge_w = 12 + (stat_val * 6);
        if (badge_w > max_w) badge_w = max_w;
        fill_rect(art_x + 6, art_y + 8, badge_w, 8, glow_outer);
        if (badge_w < max_w) {
            fill_rect(art_x + 6 + badge_w, art_y + 8, max_w - badge_w, 8, art_bg);
        }
    } else if (mode == VIEW_DETAILS && detail_side == DETAIL_STATS) {
        int px = 16;
        int py = 26;
        int pw = SCREEN_W - 32;
        int max_bw = pw - 28;
        int atk_v = (card && card->active) ? card->atk : 0;
        int def_v = (card && card->active) ? card->def : 0;
        int hp_v  = (card && card->active) ? card->hp  : 0;
        int widths[3] = {
            16 + atk_v * 14,
            16 + def_v * 14,
            16 + hp_v * 14
        };
        uint16_t stat_cols[3] = {
            RGB15(10, 22, 31),
            RGB15(31, 14, 8),
            RGB15(10, 28, 14)
        };
        for (int s = 0; s < 3; s++) {
            int sy = py + 32 + s * 20;
            int bw = widths[s];
            if (bw < 0) bw = 0;
            if (bw > max_bw) bw = max_bw;
            fill_rect(px + 14, sy + 2, bw, 8, stat_cols[s]);
            if (bw < max_bw) {
                fill_rect(px + 14 + bw, sy + 2, max_bw - bw, 8, panel_bg);
            }
        }
    }
    (void)focus_row;
    (void)slot_index;
}

static void draw_inspection_card_body(
    enum ViewMode mode,
    enum ArtSide art_side,
    enum DetailSide detail_side,
    int focus_row,
    int slot_index,
    const struct Card *card,
    uint16_t bg_color,
    uint16_t bar_color,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    uint16_t panel_bg = RGB15(5, 7, 14);
    uint16_t art_bg   = RGB15(12, 18, 28);
    uint16_t back_bg  = RGB15(18, 9, 26);
    uint16_t accent_b = RGB15(10, 24, 28);
    uint16_t gold_txt = RGB15(31, 25, 8);
    uint16_t soft_txt = RGB15(24, 26, 31);

    if (mode == VIEW_FULL_ART) {
        int art_w = 72;
        int art_h = 96;
        int art_x = (SCREEN_W - art_w) / 2;
        int art_y = 28;

        if (art_side == ART_FRONT) {
            fill_rect(art_x, art_y, art_w, art_h, art_bg);
            fill_rect(art_x + 12, art_y + 24, art_w - 24, art_h - 40,
                      (focus_row >= FOCUS_OPP_CREATURE) ? RGB15(24, 10, 14) : RGB15(14, 22, 30));
            update_inspection_slot_only(mode, art_side, detail_side, focus_row, slot_index, card, glow_outer);
        } else {
            fill_rect(art_x, art_y, art_w, art_h, back_bg);
            draw_rect_outline(art_x + 8, art_y + 8, art_w - 16, art_h - 16, gold_txt);
        }
    } else {
        int px = 16;
        int py = 26;
        int pw = SCREEN_W - 32;
        int ph = 104;

        fill_rect(14, 24, SCREEN_W - 28, 108, bg_color);

        fill_rect(px, py, pw, ph, panel_bg);
        draw_rect_outline(px, py, pw, ph, (detail_side == DETAIL_DESC) ? glow_outer : accent_b);

        if (detail_side == DETAIL_STATS) {
            fill_rect(px + 8, py + 10, pw - 16, 12,
                      (focus_row >= FOCUS_OPP_CREATURE) ? RGB15(26, 9, 12) : bar_color);
            for (int s = 0; s < 3; s++) {
                int sy = py + 32 + s * 20;
                fill_rect(px + 12, sy, pw - 24, 12, panel_bg);
                draw_rect_outline(px + 12, sy, pw - 24, 12, RGB15(16, 20, 28));
            }
            update_inspection_slot_only(mode, art_side, detail_side, focus_row, slot_index, card, glow_outer);
        } else {
            fill_rect(px + 8, py + 10, pw - 16, 12, RGB15(26, 16, 6));
            fill_rect(px + 14, py + 30, pw - 28, 52, panel_bg);
            draw_text_5x7(px + 18, py + 36, "THE ONE RING", 1, gold_txt);
            draw_text_5x7(px + 18, py + 52, "TO RULE THEM ALL!", 1, soft_txt);
        }
    }
    (void)glow_inner;
}

static void draw_inspection_tabs_only(
    enum ViewMode mode,
    uint16_t bar_color,
    uint16_t glow_outer
) {
    uint16_t panel_bg = RGB15(5, 7, 14);
    uint16_t accent_b = RGB15(10, 24, 28);

    fill_rect(8, 6, SCREEN_W - 16, 14, panel_bg);
    draw_rect_outline(8, 6, SCREEN_W - 16, 14, glow_outer);

    fill_rect(14, 9, 98, 8, (mode == VIEW_FULL_ART) ? bar_color : RGB15(8, 10, 16));
    fill_rect(128, 9, 98, 8, (mode == VIEW_DETAILS) ? accent_b : RGB15(8, 10, 16));
}

static void draw_inspection_overlay_full(
    enum ViewMode mode,
    enum ArtSide art_side,
    enum DetailSide detail_side,
    int focus_row,
    int slot_index,
    const struct Card *card,
    uint16_t bg_color,
    uint16_t bar_color,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    uint16_t panel_bg = RGB15(5, 7, 14);

    clear_vram_fast(bg_color);
    draw_inspection_tabs_only(mode, bar_color, glow_outer);

    if (mode == VIEW_FULL_ART) {
        int art_w = 72;
        int art_h = 96;
        int art_x = (SCREEN_W - art_w) / 2;
        int art_y = 28;
        draw_rect_outline(art_x - 2, art_y - 2, art_w + 4, art_h + 4, glow_outer);
        draw_rect_outline(art_x - 1, art_y - 1, art_w + 2, art_h + 2, glow_inner);
    }

    draw_inspection_card_body(
        mode, art_side, detail_side, focus_row, slot_index, card,
        bg_color, bar_color, glow_outer, glow_inner
    );

    fill_rect(12, SCREEN_H - 18, SCREEN_W - 24, 10, panel_bg);
    draw_rect_outline(12, SCREEN_H - 18, SCREEN_W - 24, 10, RGB15(20, 22, 28));
}

static int step_active_row_wrap(
    int focus_row,
    int hand_count,
    int dir,
    int *hand_sel,
    int *mem_hand_sel,
    int *plr_trap_sel,
    int *mem_plr_trap_sel,
    int *plr_cre_sel,
    int *mem_plr_cre_sel,
    int *opp_cre_sel,
    int *mem_opp_cre_sel,
    int *opp_trap_sel,
    int *mem_opp_trap_sel,
    const struct Card plr_cre[ZONE_COUNT],
    const struct Card plr_trap[TRAP_COUNT],
    const struct Card opp_cre[ZONE_COUNT],
    const struct Card opp_trap[TRAP_COUNT]
) {
    if (focus_row == FOCUS_HAND) {
        *hand_sel = step_hand_horizontal_wrap(hand_count, *hand_sel, dir);
        *mem_hand_sel = *hand_sel;
        return *hand_sel;
    }
    if (focus_row == FOCUS_PLR_TRAP) {
        *plr_trap_sel = step_card_row_wrap(plr_trap, TRAP_COUNT, *plr_trap_sel, dir);
        *mem_plr_trap_sel = *plr_trap_sel;
        return *plr_trap_sel;
    }
    if (focus_row == FOCUS_PLR_CREATURE) {
        *plr_cre_sel = step_ready_creature_wrap(plr_cre, *plr_cre_sel, dir);
        *mem_plr_cre_sel = *plr_cre_sel;
        return *plr_cre_sel;
    }
    if (focus_row == FOCUS_OPP_CREATURE) {
        *opp_cre_sel = step_card_row_wrap(opp_cre, ZONE_COUNT, *opp_cre_sel, dir);
        *mem_opp_cre_sel = *opp_cre_sel;
        return *opp_cre_sel;
    }
    *opp_trap_sel = step_card_row_wrap(opp_trap, TRAP_COUNT, *opp_trap_sel, dir);
    *mem_opp_trap_sel = *opp_trap_sel;
    return *opp_trap_sel;
}

static const struct Card *resolve_focused_card(
    int focus_row,
    int hand_count,
    const struct Card hand[MAX_HAND],
    int hand_sel,
    const struct Card plr_trap[TRAP_COUNT],
    int plr_trap_sel,
    const struct Card plr_cre[ZONE_COUNT],
    int plr_cre_sel,
    const struct Card opp_cre[ZONE_COUNT],
    int opp_cre_sel,
    const struct Card opp_trap[TRAP_COUNT],
    int opp_trap_sel
) {
    static const struct Card empty_card = { 0, CARD_NONE, 0, 0, 0, 0, -1, 0, 0, -1, SPELL_NONE };
    if (focus_row == FOCUS_HAND && hand_count > 0 && hand_sel < hand_count) return &hand[hand_sel];
    if (focus_row == FOCUS_PLR_TRAP) return &plr_trap[plr_trap_sel];
    if (focus_row == FOCUS_PLR_CREATURE) return &plr_cre[plr_cre_sel];
    if (focus_row == FOCUS_OPP_CREATURE) return &opp_cre[opp_cre_sel];
    if (focus_row == FOCUS_OPP_TRAP) return &opp_trap[opp_trap_sel];
    return &empty_card;
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t bg_color       = RGB15(3, 4, 9);
    uint16_t bar_color      = RGB15(28, 18, 4);
    uint16_t creature_color = RGB15(10, 22, 30);
    uint16_t cre_occ_fill   = RGB15(6, 14, 22);
    uint16_t trap_color     = RGB15(24, 12, 26);
    uint16_t trap_occ_fill  = RGB15(16, 7, 19);
    uint16_t mid_color      = RGB15(14, 16, 22);

    uint16_t card_fill      = RGB15(7, 10, 18);
    uint16_t card_border    = RGB15(18, 22, 30);
    uint16_t glow_outer     = RGB15(31, 22, 4);
    uint16_t glow_inner     = RGB15(31, 31, 14);

    uint32_t rng_seed = 0x5A17C029u;
    int skip_title = 0;

reset_duel:
    rng_seed ^= (uint32_t)REG_VCOUNT * 2654435761u + 1u;
    int plr_hp = MAX_HP;
    int ai_hp  = MAX_HP;
    int plr_gy = 0;
    int ai_gy  = 0;
    int creatures_summoned_this_turn = 0;
    int plr_d20 = roll_d20_1_to_20(rng_seed);
    int ai_d20  = roll_d20_1_to_20(rng_seed ^ 0x9E3779B9u);
    enum DuelPhase duel_phase = skip_title ? PHASE_D20_ROLL : PHASE_TITLE;
    enum DuelPhase first_turn_phase = (plr_d20 >= ai_d20) ? PHASE_PLR_TURN : PHASE_AI_TURN;
    int plr_first_turn_skip_draw = (first_turn_phase == PHASE_PLR_TURN) ? 1 : 0;

    int hand_count = 0;
    int plr_deck_pos = 0;
    int ai_deck_pos = 0;
    struct Card plr_deck[DECK_SIZE];
    struct Card hand[MAX_HAND];
    struct Card ai_deck[DECK_SIZE];
    struct Card plr_cre[ZONE_COUNT];
    struct Card plr_trap[TRAP_COUNT];
    struct Card opp_cre[ZONE_COUNT];
    struct Card opp_trap[TRAP_COUNT];
    init_starter_cards(plr_deck, &plr_deck_pos, hand, &hand_count, &plr_gy,
                       ai_deck, &ai_deck_pos, plr_cre, plr_trap, opp_cre, opp_trap,
                       &rng_seed);

    enum ViewMode view_mode = VIEW_BOARD;
    enum ViewMode prev_view_mode = VIEW_BOARD;

    enum ArtSide art_side = ART_FRONT;
    enum DetailSide detail_side = DETAIL_STATS;

    int focus_row = FOCUS_HAND;
    int prev_focus_row = FOCUS_HAND;
    int armed_cre_idx = -1;

    int hand_sel = 0;
    int mem_hand_sel = 0;
    int prev_hand_sel = 0;
    int lift[MAX_HAND] = { ELEVATE_PX, 0, 0, 0, 0, 0, 0 };
    int prev_lift[MAX_HAND] = { ELEVATE_PX, 0, 0, 0, 0, 0, 0 };

    int plr_trap_sel = 0;
    int mem_plr_trap_sel = 0;
    int prev_plr_trap_sel = 0;

    int plr_cre_sel = 0;
    int mem_plr_cre_sel = 0;
    int prev_plr_cre_sel = 0;

    int opp_cre_sel = 0;
    int mem_opp_cre_sel = 0;
    int prev_opp_cre_sel = 0;

    int opp_trap_sel = 0;
    int mem_opp_trap_sel = 0;
    int prev_opp_trap_sel = 0;

    uint16_t prev_keys = ~REG_KEYINPUT;
    int repeat_timer = 0;
    int title_blink_timer = 0;
    int title_blink_on = 1;
    int prompt_bg_saved = 0;
    uint16_t saved_prompt_bg[136 * 18];
    int load_frame = 0;
    int active_load_frames = LOAD_MIN_FRAMES;
    int load_prev_fill_w = 0;
    struct LoadBarPalette load_pal = roll_load_palette(&rng_seed);

    vsync();
    if (duel_phase == PHASE_TITLE) {
        draw_title_screen_base(title_blink_on, &prompt_bg_saved, saved_prompt_bg);
    } else {
        draw_d20_overlay(plr_d20, ai_d20, first_turn_phase);
    }

    while (1) {
        rng_seed += 0x01010101u;
        uint16_t keys = ~REG_KEYINPUT;
        uint16_t pressed = keys & ~prev_keys;
        int need_full_overlay = 0;
        int need_tab_and_body = 0;
        int need_slot_only = 0;
        int need_body_flip = 0;
        int need_hud_refresh = 0;
        int need_hand_redraw = 0;

        if (duel_phase == PHASE_TITLE) {
            if (pressed & (KEY_START | KEY_A)) {
                duel_phase = PHASE_LOADING;
                load_pal = roll_load_palette(&rng_seed);
                active_load_frames = roll_load_frames(&rng_seed);
                load_frame = 0;
                load_prev_fill_w = 0;
                vsync();
                draw_loading_bar_init(0, &load_pal);
                draw_loading_bar_step_ex(0, active_load_frames, 0, &load_pal, &load_prev_fill_w);
            } else {
                vsync();
                title_blink_timer++;
                if (title_blink_timer >= 44) {
                    title_blink_timer = 0;
                    title_blink_on = !title_blink_on;
                    draw_title_prompt(title_blink_on, &prompt_bg_saved, saved_prompt_bg);
                }
            }
            prev_keys = keys;
            continue;
        }

        if (duel_phase == PHASE_LOADING) {
            load_frame++;
            vsync();
            draw_loading_bar_step_ex(load_frame, active_load_frames, 0, &load_pal, &load_prev_fill_w);
            if (load_frame >= active_load_frames) {
                duel_phase = PHASE_D20_ROLL;
                skip_title = 1;
                vsync();
                draw_d20_overlay(plr_d20, ai_d20, first_turn_phase);
            }
            prev_keys = keys;
            continue;
        }

        if (duel_phase == PHASE_UNLOADING) {
            load_frame--;
            if (load_frame < 0) load_frame = 0;
            vsync();
            draw_loading_bar_step_ex(load_frame, active_load_frames, 1, &load_pal, &load_prev_fill_w);
            if (load_frame <= 0) {
                duel_phase = PHASE_TITLE;
                skip_title = 0;
                title_blink_timer = 0;
                title_blink_on = 1;
                vsync();
                draw_title_screen_base(title_blink_on, &prompt_bg_saved, saved_prompt_bg);
            }
            prev_keys = keys;
            continue;
        }

        if (pressed & KEY_START) {
            skip_title = 1;
            goto reset_duel;
        }

        if (duel_phase == PHASE_GAME_OVER) {
            prev_keys = keys;
            continue;
        }

        if (duel_phase == PHASE_D20_ROLL) {
            if (pressed & KEY_B) {
                duel_phase = PHASE_UNLOADING;
                load_pal = roll_load_palette(&rng_seed);
                active_load_frames = roll_load_frames(&rng_seed);
                load_frame = active_load_frames;
                load_prev_fill_w = 0;
                vsync();
                draw_loading_bar_init(1, &load_pal);
                draw_loading_bar_step_ex(load_frame, active_load_frames, 1, &load_pal, &load_prev_fill_w);
                prev_keys = keys;
                continue;
            }
            if (pressed & KEY_A) {
                duel_phase = first_turn_phase;
                creatures_summoned_this_turn = 0;
                if (duel_phase == PHASE_AI_TURN) {
                    reset_creature_exhaustion(plr_cre);
                    ai_take_turn(ai_deck, &ai_deck_pos, opp_cre, opp_trap,
                                 plr_cre, plr_trap, &plr_hp, &ai_hp, &plr_gy, &ai_gy);
                    if (plr_hp <= 0 || ai_hp <= 0) {
                        duel_phase = PHASE_GAME_OVER;
                        vsync();
                        draw_game_over_overlay(ai_hp <= 0, plr_hp, ai_hp);
                        prev_keys = keys;
                        continue;
                    }
                    duel_phase = PHASE_PLR_TURN;
                    creatures_summoned_this_turn = 0;
                    if (!plr_first_turn_skip_draw) {
                        draw_one_from_deck(plr_deck, &plr_deck_pos, hand, &hand_count, &plr_gy);
                    }
                }
                plr_first_turn_skip_draw = 0;
                for (int i = 0; i < MAX_HAND; i++) {
                    lift[i] = (i < hand_count && focus_row == FOCUS_HAND && i == hand_sel)
                              ? ELEVATE_PX : 0;
                }
                vsync();
                draw_full_board_screen(
                    focus_row, 0, hand_sel, lift, hand,
                    plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                    plr_cre, plr_trap, opp_cre, opp_trap,
                    plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                    bg_color, creature_color, cre_occ_fill,
                    trap_color, trap_occ_fill, mid_color,
                    card_fill, card_border, glow_outer, glow_inner
                );
                animate_deal_opening_hand(
                    hand_count, hand_sel, focus_row, lift, hand,
                    bg_color, card_fill, card_border, glow_outer, glow_inner
                );
                for (int i = 0; i < MAX_HAND; i++) prev_lift[i] = lift[i];
                prev_view_mode = VIEW_BOARD;
                prev_focus_row = focus_row;
                prev_hand_sel = hand_sel;
                prev_plr_trap_sel = plr_trap_sel;
                prev_plr_cre_sel = plr_cre_sel;
                prev_opp_cre_sel = opp_cre_sel;
                prev_opp_trap_sel = opp_trap_sel;
            }
            prev_keys = keys;
            continue;
        }

        if (view_mode == VIEW_BOARD && (pressed & KEY_SELECT)) {
            armed_cre_idx = -1;
            reset_creature_exhaustion(plr_cre);
            duel_phase = PHASE_AI_TURN;
            vsync();
            draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
            ai_take_turn(ai_deck, &ai_deck_pos, opp_cre, opp_trap,
                         plr_cre, plr_trap, &plr_hp, &ai_hp, &plr_gy, &ai_gy);
            if (plr_hp <= 0 || ai_hp <= 0) {
                duel_phase = PHASE_GAME_OVER;
                vsync();
                draw_game_over_overlay(ai_hp <= 0, plr_hp, ai_hp);
                prev_keys = keys;
                continue;
            }
            duel_phase = PHASE_PLR_TURN;
            creatures_summoned_this_turn = 0;
            if (plr_first_turn_skip_draw) {
                plr_first_turn_skip_draw = 0;
            } else {
                draw_one_from_deck(plr_deck, &plr_deck_pos, hand, &hand_count, &plr_gy);
            }
            for (int i = 0; i < MAX_HAND; i++) {
                lift[i] = (i < hand_count && focus_row == FOCUS_HAND && i == hand_sel)
                          ? ELEVATE_PX : 0;
                prev_lift[i] = lift[i];
            }
            vsync();
            draw_board_inplace_after_ai(
                focus_row, hand_count, hand_sel, lift, hand,
                plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                plr_cre, plr_trap, opp_cre, opp_trap,
                plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                bg_color, creature_color, cre_occ_fill,
                trap_color, trap_occ_fill, mid_color,
                card_fill, card_border, glow_outer, glow_inner
            );
        } else if (pressed & KEY_R) {
            if (view_mode == VIEW_FULL_ART) {
                art_side = (art_side == ART_FRONT) ? ART_BACK : ART_FRONT;
                need_body_flip = 1;
            } else {
                view_mode = VIEW_FULL_ART;
                art_side = ART_FRONT;
                need_full_overlay = 1;
            }
        } else if (pressed & KEY_L) {
            if (view_mode == VIEW_DETAILS) {
                detail_side = (detail_side == DETAIL_STATS) ? DETAIL_DESC : DETAIL_STATS;
                need_body_flip = 1;
            } else if (view_mode == VIEW_FULL_ART) {
                view_mode = VIEW_DETAILS;
                detail_side = DETAIL_STATS;
                need_tab_and_body = 1;
            } else {
                view_mode = VIEW_DETAILS;
                detail_side = DETAIL_STATS;
                need_full_overlay = 1;
            }
        } else if ((pressed & KEY_B) && view_mode != VIEW_BOARD) {
            view_mode = VIEW_BOARD;
            art_side = ART_FRONT;
            detail_side = DETAIL_STATS;
        } else if (view_mode != VIEW_BOARD) {
            if (pressed & KEY_RIGHT) {
                step_active_row_wrap(
                    focus_row, hand_count, +1,
                    &hand_sel, &mem_hand_sel,
                    &plr_trap_sel, &mem_plr_trap_sel,
                    &plr_cre_sel, &mem_plr_cre_sel,
                    &opp_cre_sel, &mem_opp_cre_sel,
                    &opp_trap_sel, &mem_opp_trap_sel,
                    plr_cre, plr_trap, opp_cre, opp_trap
                );
                need_slot_only = 1;
                repeat_timer = 14;
            } else if (pressed & KEY_LEFT) {
                step_active_row_wrap(
                    focus_row, hand_count, -1,
                    &hand_sel, &mem_hand_sel,
                    &plr_trap_sel, &mem_plr_trap_sel,
                    &plr_cre_sel, &mem_plr_cre_sel,
                    &opp_cre_sel, &mem_opp_cre_sel,
                    &opp_trap_sel, &mem_opp_trap_sel,
                    plr_cre, plr_trap, opp_cre, opp_trap
                );
                need_slot_only = 1;
                repeat_timer = 14;
            } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                if (repeat_timer > 0) {
                    repeat_timer--;
                } else {
                    int dir = (keys & KEY_RIGHT) ? +1 : -1;
                    step_active_row_wrap(
                        focus_row, hand_count, dir,
                        &hand_sel, &mem_hand_sel,
                        &plr_trap_sel, &mem_plr_trap_sel,
                        &plr_cre_sel, &mem_plr_cre_sel,
                        &opp_cre_sel, &mem_opp_cre_sel,
                        &opp_trap_sel, &mem_opp_trap_sel,
                        plr_cre, plr_trap, opp_cre, opp_trap
                    );
                    need_slot_only = 1;
                    repeat_timer = 8;
                }
            } else {
                repeat_timer = 0;
            }
        } else if (view_mode == VIEW_BOARD) {
            int cur_x = current_focus_center_x(
                focus_row, hand_count, hand_sel,
                plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel
            );

            if ((pressed & KEY_B) && armed_cre_idx >= 0) {
                int old_armed = armed_cre_idx;
                armed_cre_idx = -1;
                vsync();
                draw_creature_slot_at(
                    C_START_X + old_armed * (C_W + C_GAP), PLR_CREATURE_Y,
                    (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel == old_armed), 0,
                    &plr_cre[old_armed], bg_color, creature_color, cre_occ_fill,
                    glow_outer, glow_inner
                );
            } else if (pressed & KEY_A) {
                if (focus_row == FOCUS_HAND && hand_count > 0) {
                    struct Card played;
                    copy_card(&played, &hand[hand_sel]);
                    int src_x = hand_center_x(hand_sel, hand_count);
                    int placed = 0;
                    int next_row_on_empty = FOCUS_HAND;
                    int touched_opp_cre = -1;
                    int touched_plr_cre = -1;
                    int touched_plr_trap = -1;
                    int healed_all_plr = 0;

                    if (played.kind == CARD_CREATURE) {
                        if (creatures_summoned_this_turn < 1) {
                            int slot = pick_center_outward_creature_slot(plr_cre);
                            if (slot >= 0) {
                                played.origin_hand = (int8_t)hand_sel;
                                played.exhausted = (played.flags & FLAG_RUSH) ? 0 : 1;
                                played.gear_slot = -1;
                                copy_card(&plr_cre[slot], &played);
                                creatures_summoned_this_turn++;
                                plr_cre_sel = slot;
                                mem_plr_cre_sel = slot;
                                next_row_on_empty = FOCUS_PLR_CREATURE;
                                touched_plr_cre = slot;
                                placed = 1;
                            }
                        }
                    } else if (played.kind == CARD_GEAR) {
                        int ally = pick_aligned_creature(plr_cre, src_x, mem_plr_cre_sel);
                        int slot = pick_corresponding_open_trap_slot(plr_trap, src_x);
                        if (ally >= 0 && slot >= 0) {
                            played.origin_hand = (int8_t)hand_sel;
                            played.exhausted = 0;
                            played.gear_slot = (int8_t)ally;
                            copy_card(&plr_trap[slot], &played);
                            plr_cre[ally].gear_slot = (int8_t)slot;
                            plr_cre[ally].atk = (int8_t)(plr_cre[ally].atk + played.atk);
                            plr_cre[ally].def = (int8_t)(plr_cre[ally].def + played.def);
                            plr_cre[ally].hp  = (int8_t)(plr_cre[ally].hp + played.hp);
                            if (plr_cre[ally].atk > 99) plr_cre[ally].atk = 99;
                            if (plr_cre[ally].hp > 99) plr_cre[ally].hp = 99;
                            plr_trap_sel = slot;
                            mem_plr_trap_sel = slot;
                            next_row_on_empty = FOCUS_PLR_TRAP;
                            touched_plr_trap = slot;
                            touched_plr_cre = ally;
                            placed = 1;
                        }
                    } else if (played.kind == CARD_SPELL) {
                        if (can_play_spell(&played, plr_cre, opp_cre)) {
                            if (played.spell_effect == SPELL_FIREBOLT) {
                                int target = pick_aligned_creature(opp_cre, src_x, mem_opp_cre_sel);
                                if (target >= 0) {
                                    opp_cre[target].hp = (int8_t)(opp_cre[target].hp - played.atk);
                                    if (opp_cre[target].hp <= 0) {
                                        destroy_creature_and_gear(opp_cre, target, opp_trap, &ai_gy);
                                    }
                                    opp_cre_sel = target;
                                    mem_opp_cre_sel = target;
                                    next_row_on_empty = FOCUS_OPP_CREATURE;
                                    touched_opp_cre = target;
                                }
                            } else if (played.spell_effect == SPELL_HEAL) {
                                int heal_amt = (played.hp > 0) ? played.hp : 2;
                                for (int z = 0; z < ZONE_COUNT; z++) {
                                    if (!plr_cre[z].active) continue;
                                    int healed = plr_cre[z].hp + heal_amt;
                                    if (healed > MAX_HP) healed = MAX_HP;
                                    plr_cre[z].hp = (int8_t)healed;
                                }
                                healed_all_plr = 1;
                                next_row_on_empty = FOCUS_PLR_CREATURE;
                            } else if (played.spell_effect == SPELL_DIRECT) {
                                ai_hp -= played.atk;
                                if (ai_hp < 0) ai_hp = 0;
                                next_row_on_empty = FOCUS_PLR_CREATURE;
                            } else if (played.spell_effect == SPELL_BLACKHOLE) {
                                for (int z = 0; z < ZONE_COUNT; z++) {
                                    if (plr_cre[z].active) {
                                        destroy_creature_and_gear(plr_cre, z, plr_trap, &plr_gy);
                                    }
                                    if (opp_cre[z].active) {
                                        destroy_creature_and_gear(opp_cre, z, opp_trap, &ai_gy);
                                    }
                                }
                                next_row_on_empty = FOCUS_PLR_CREATURE;
                            }
                            plr_gy++;
                            placed = 1;
                            need_hud_refresh = 1;
                        }
                    } else {
                        int slot = pick_corresponding_open_trap_slot(plr_trap, src_x);
                        if (slot >= 0) {
                            played.origin_hand = (int8_t)hand_sel;
                            played.exhausted = 0;
                            played.gear_slot = -1;
                            copy_card(&plr_trap[slot], &played);
                            plr_trap_sel = slot;
                            mem_plr_trap_sel = slot;
                            next_row_on_empty = FOCUS_PLR_TRAP;
                            touched_plr_trap = slot;
                            placed = 1;
                        }
                    }

                    if (placed) {
                        for (int i = hand_sel; i < hand_count - 1; i++) {
                            copy_card(&hand[i], &hand[i + 1]);
                        }
                        hand_count--;
                        if (hand_count == 0) {
                            hand_sel = 0;
                            focus_row = next_row_on_empty;
                        } else {
                            if (hand_sel >= hand_count) hand_sel = hand_count - 1;
                            mem_hand_sel = hand_sel;
                        }
                        for (int i = 0; i < MAX_HAND; i++) lift[i] = 0;
                        if (hand_count > 0 && focus_row == FOCUS_HAND) lift[hand_sel] = ELEVATE_PX;

                        vsync();
                        if (played.spell_effect == SPELL_BLACKHOLE) {
                            for (int z = 0; z < ZONE_COUNT; z++) {
                                int x = C_START_X + z * (C_W + C_GAP);
                                draw_creature_slot_at(x, OPP_CREATURE_Y, 0, 0, &opp_cre[z],
                                                      bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                                draw_creature_slot_at(x, PLR_CREATURE_Y, 0, 0, &plr_cre[z],
                                                      bg_color, creature_color, cre_occ_fill, glow_outer, glow_inner);
                            }
                            for (int t = 0; t < TRAP_COUNT; t++) {
                                int tx = T_START_X + t * (T_W + T_GAP);
                                draw_trap_slot_at(tx, OPP_TRAP_Y, 0, &opp_trap[t],
                                                  bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner);
                                draw_trap_slot_at(tx, PLR_TRAP_Y, 0, &plr_trap[t],
                                                  bg_color, trap_color, trap_occ_fill, glow_outer, glow_inner);
                            }
                        } else if (healed_all_plr) {
                            for (int z = 0; z < ZONE_COUNT; z++) {
                                int x = C_START_X + z * (C_W + C_GAP);
                                draw_creature_slot_at(
                                    x, PLR_CREATURE_Y,
                                    (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel == z),
                                    (armed_cre_idx == z),
                                    &plr_cre[z], bg_color, creature_color, cre_occ_fill,
                                    glow_outer, glow_inner
                                );
                            }
                        } else {
                            if (touched_opp_cre >= 0) {
                                draw_creature_slot_at(
                                    C_START_X + touched_opp_cre * (C_W + C_GAP), OPP_CREATURE_Y,
                                    (focus_row == FOCUS_OPP_CREATURE && opp_cre_sel == touched_opp_cre), 0,
                                    &opp_cre[touched_opp_cre], bg_color, creature_color, cre_occ_fill,
                                    glow_outer, glow_inner
                                );
                            }
                            if (touched_plr_cre >= 0) {
                                draw_creature_slot_at(
                                    C_START_X + touched_plr_cre * (C_W + C_GAP), PLR_CREATURE_Y,
                                    (focus_row == FOCUS_PLR_CREATURE && plr_cre_sel == touched_plr_cre),
                                    (armed_cre_idx == touched_plr_cre),
                                    &plr_cre[touched_plr_cre], bg_color, creature_color, cre_occ_fill,
                                    glow_outer, glow_inner
                                );
                            }
                            if (touched_plr_trap >= 0) {
                                draw_trap_slot_at(
                                    T_START_X + touched_plr_trap * (T_W + T_GAP), PLR_TRAP_Y,
                                    (focus_row == FOCUS_PLR_TRAP && plr_trap_sel == touched_plr_trap),
                                    &plr_trap[touched_plr_trap], bg_color, trap_color, trap_occ_fill,
                                    glow_outer, glow_inner
                                );
                            }
                        }
                        need_hand_redraw = 1;
                    }
                } else if (focus_row == FOCUS_PLR_CREATURE) {
                    if (plr_cre[plr_cre_sel].active && !plr_cre[plr_cre_sel].exhausted) {
                        int attacker_idx = plr_cre_sel;
                        int atk_dmg = plr_cre[attacker_idx].atk;
                        int target = pick_nearest_creature(opp_cre, attacker_idx);
                        plr_cre[attacker_idx].exhausted = 1;
                        armed_cre_idx = -1;

                        int next_ready = pick_next_ready_creature(plr_cre, attacker_idx);
                        plr_cre_sel = next_ready;
                        mem_plr_cre_sel = next_ready;

                        vsync();
                        if (target >= 0) {
                            int opp_dmg = opp_cre[target].atk;
                            opp_cre[target].hp = (int8_t)(opp_cre[target].hp - atk_dmg);
                            plr_cre[attacker_idx].hp = (int8_t)(plr_cre[attacker_idx].hp - opp_dmg);
                            if (opp_cre[target].hp <= 0) {
                                destroy_creature_and_gear(opp_cre, target, opp_trap, &ai_gy);
                                need_hud_refresh = 1;
                            }
                            if (plr_cre[attacker_idx].hp <= 0) {
                                destroy_creature_and_gear(plr_cre, attacker_idx, plr_trap, &plr_gy);
                                need_hud_refresh = 1;
                            }
                            draw_creature_slot_at(
                                C_START_X + target * (C_W + C_GAP), OPP_CREATURE_Y,
                                (focus_row == FOCUS_OPP_CREATURE && opp_cre_sel == target), 0,
                                &opp_cre[target], bg_color, creature_color, cre_occ_fill,
                                glow_outer, glow_inner
                            );
                        } else {
                            ai_hp -= atk_dmg;
                            if (ai_hp < 0) ai_hp = 0;
                            need_hud_refresh = 1;
                        }
                        draw_creature_slot_at(
                            C_START_X + attacker_idx * (C_W + C_GAP), PLR_CREATURE_Y,
                            (plr_cre_sel == attacker_idx), 0,
                            &plr_cre[attacker_idx], bg_color, creature_color, cre_occ_fill,
                            glow_outer, glow_inner
                        );
                        if (plr_cre_sel != attacker_idx) {
                            draw_creature_slot_at(
                                C_START_X + plr_cre_sel * (C_W + C_GAP), PLR_CREATURE_Y, 1, 0,
                                &plr_cre[plr_cre_sel], bg_color, creature_color, cre_occ_fill,
                                glow_outer, glow_inner
                            );
                        }
                    }
                }
            } else if (pressed & KEY_UP) {
                if (focus_row == FOCUS_HAND) {
                    int idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel);
                    if (idx >= 0) {
                        plr_trap_sel = idx;
                        mem_plr_trap_sel = idx;
                        focus_row = FOCUS_PLR_TRAP;
                    } else {
                        idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel);
                        if (idx >= 0) {
                            plr_cre_sel = idx;
                            mem_plr_cre_sel = idx;
                            focus_row = FOCUS_PLR_CREATURE;
                        }
                    }
                } else if (focus_row == FOCUS_PLR_TRAP) {
                    int idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel);
                    if (idx >= 0) {
                        plr_cre_sel = idx;
                        mem_plr_cre_sel = idx;
                        focus_row = FOCUS_PLR_CREATURE;
                    } else {
                        idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel);
                        if (idx >= 0) {
                            opp_cre_sel = idx;
                            mem_opp_cre_sel = idx;
                            focus_row = FOCUS_OPP_CREATURE;
                        }
                    }
                } else if (focus_row == FOCUS_PLR_CREATURE) {
                    int idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel);
                    if (idx >= 0) {
                        opp_cre_sel = idx;
                        mem_opp_cre_sel = idx;
                        focus_row = FOCUS_OPP_CREATURE;
                    } else {
                        idx = pick_aligned_trap(opp_trap, cur_x, mem_opp_trap_sel);
                        if (idx >= 0) {
                            opp_trap_sel = idx;
                            mem_opp_trap_sel = idx;
                            focus_row = FOCUS_OPP_TRAP;
                        }
                    }
                } else if (focus_row == FOCUS_OPP_CREATURE) {
                    int idx = pick_aligned_trap(opp_trap, cur_x, mem_opp_trap_sel);
                    if (idx >= 0) {
                        opp_trap_sel = idx;
                        mem_opp_trap_sel = idx;
                        focus_row = FOCUS_OPP_TRAP;
                    }
                }
                repeat_timer = 14;
            } else if (pressed & KEY_DOWN) {
                if (focus_row == FOCUS_OPP_TRAP) {
                    int idx = pick_aligned_creature(opp_cre, cur_x, mem_opp_cre_sel);
                    if (idx >= 0) {
                        opp_cre_sel = idx;
                        mem_opp_cre_sel = idx;
                        focus_row = FOCUS_OPP_CREATURE;
                    } else {
                        idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel);
                        if (idx >= 0) {
                            plr_cre_sel = idx;
                            mem_plr_cre_sel = idx;
                            focus_row = FOCUS_PLR_CREATURE;
                        }
                    }
                } else if (focus_row == FOCUS_OPP_CREATURE) {
                    int idx = pick_aligned_creature(plr_cre, cur_x, mem_plr_cre_sel);
                    if (idx >= 0) {
                        plr_cre_sel = idx;
                        mem_plr_cre_sel = idx;
                        focus_row = FOCUS_PLR_CREATURE;
                    } else {
                        idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel);
                        if (idx >= 0) {
                            plr_trap_sel = idx;
                            mem_plr_trap_sel = idx;
                            focus_row = FOCUS_PLR_TRAP;
                        } else if (hand_count > 0) {
                            int h_idx = pick_aligned_hand(hand_count, cur_x, mem_hand_sel);
                            if (h_idx >= 0) {
                                hand_sel = h_idx;
                                mem_hand_sel = h_idx;
                            }
                            focus_row = FOCUS_HAND;
                        }
                    }
                } else if (focus_row == FOCUS_PLR_CREATURE) {
                    int idx = pick_aligned_trap(plr_trap, cur_x, mem_plr_trap_sel);
                    if (idx >= 0) {
                        plr_trap_sel = idx;
                        mem_plr_trap_sel = idx;
                        focus_row = FOCUS_PLR_TRAP;
                    } else if (hand_count > 0) {
                        int origin_h = plr_cre[plr_cre_sel].origin_hand;
                        int h_idx = (origin_h >= 0 && origin_h < hand_count)
                                    ? origin_h
                                    : pick_aligned_hand(hand_count, cur_x, mem_hand_sel);
                        if (h_idx >= 0) {
                            hand_sel = h_idx;
                            mem_hand_sel = h_idx;
                        }
                        focus_row = FOCUS_HAND;
                    }
                } else if (focus_row == FOCUS_PLR_TRAP) {
                    if (hand_count > 0) {
                        int origin_h = plr_trap[plr_trap_sel].origin_hand;
                        int h_idx = (origin_h >= 0 && origin_h < hand_count)
                                    ? origin_h
                                    : pick_aligned_hand(hand_count, cur_x, mem_hand_sel);
                        if (h_idx >= 0) {
                            hand_sel = h_idx;
                            mem_hand_sel = h_idx;
                        }
                        focus_row = FOCUS_HAND;
                    }
                }
                repeat_timer = 14;
            } else if (pressed & KEY_RIGHT) {
                step_active_row_wrap(
                    focus_row, hand_count, +1,
                    &hand_sel, &mem_hand_sel,
                    &plr_trap_sel, &mem_plr_trap_sel,
                    &plr_cre_sel, &mem_plr_cre_sel,
                    &opp_cre_sel, &mem_opp_cre_sel,
                    &opp_trap_sel, &mem_opp_trap_sel,
                    plr_cre, plr_trap, opp_cre, opp_trap
                );
                repeat_timer = 14;
            } else if (pressed & KEY_LEFT) {
                step_active_row_wrap(
                    focus_row, hand_count, -1,
                    &hand_sel, &mem_hand_sel,
                    &plr_trap_sel, &mem_plr_trap_sel,
                    &plr_cre_sel, &mem_plr_cre_sel,
                    &opp_cre_sel, &mem_opp_cre_sel,
                    &opp_trap_sel, &mem_opp_trap_sel,
                    plr_cre, plr_trap, opp_cre, opp_trap
                );
                repeat_timer = 14;
            } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                if (repeat_timer > 0) {
                    repeat_timer--;
                } else {
                    int dir = (keys & KEY_RIGHT) ? +1 : -1;
                    step_active_row_wrap(
                        focus_row, hand_count, dir,
                        &hand_sel, &mem_hand_sel,
                        &plr_trap_sel, &mem_plr_trap_sel,
                        &plr_cre_sel, &mem_plr_cre_sel,
                        &opp_cre_sel, &mem_opp_cre_sel,
                        &opp_trap_sel, &mem_opp_trap_sel,
                        plr_cre, plr_trap, opp_cre, opp_trap
                    );
                    repeat_timer = 8;
                }
            } else {
                repeat_timer = 0;
            }
        }

        if (ai_hp <= 0 || plr_hp <= 0) {
            duel_phase = PHASE_GAME_OVER;
            vsync();
            draw_game_over_overlay(ai_hp <= 0, plr_hp, ai_hp);
            prev_keys = keys;
            continue;
        }

        prev_keys = keys;

        for (int i = 0; i < MAX_HAND; i++) {
            int target = (i < hand_count && view_mode == VIEW_BOARD && focus_row == FOCUS_HAND && i == hand_sel)
                         ? ELEVATE_PX : 0;
            if (lift[i] < target) lift[i]++;
            else if (lift[i] > target) lift[i]--;
        }

        int active_slot = hand_sel;
        if (focus_row == FOCUS_PLR_TRAP) active_slot = plr_trap_sel;
        else if (focus_row == FOCUS_PLR_CREATURE) active_slot = plr_cre_sel;
        else if (focus_row == FOCUS_OPP_CREATURE) active_slot = opp_cre_sel;
        else if (focus_row == FOCUS_OPP_TRAP) active_slot = opp_trap_sel;

        const struct Card *active_card = resolve_focused_card(
            focus_row, hand_count, hand, hand_sel,
            plr_trap, plr_trap_sel, plr_cre, plr_cre_sel,
            opp_cre, opp_cre_sel, opp_trap, opp_trap_sel
        );

        vsync();

        if (view_mode != VIEW_BOARD) {
            if (need_full_overlay) {
                draw_inspection_overlay_full(
                    view_mode, art_side, detail_side, focus_row, active_slot, active_card,
                    bg_color, bar_color, glow_outer, glow_inner
                );
            } else if (need_tab_and_body) {
                draw_inspection_tabs_only(view_mode, bar_color, glow_outer);
                draw_inspection_card_body(
                    view_mode, art_side, detail_side, focus_row, active_slot, active_card,
                    bg_color, bar_color, glow_outer, glow_inner
                );
            } else if (need_body_flip) {
                draw_inspection_card_body(
                    view_mode, art_side, detail_side, focus_row, active_slot, active_card,
                    bg_color, bar_color, glow_outer, glow_inner
                );
            } else if (need_slot_only) {
                update_inspection_slot_only(
                    view_mode, art_side, detail_side, focus_row, active_slot, active_card,
                    glow_outer
                );
            }
        } else {
            if (prev_view_mode != VIEW_BOARD) {
                draw_full_board_screen(
                    focus_row, hand_count, hand_sel, lift, hand,
                    plr_trap_sel, plr_cre_sel, opp_cre_sel, opp_trap_sel, armed_cre_idx,
                    plr_cre, plr_trap, opp_cre, opp_trap,
                    plr_hp, ai_hp, plr_gy, ai_gy, duel_phase,
                    bg_color, creature_color, cre_occ_fill,
                    trap_color, trap_occ_fill, mid_color,
                    card_fill, card_border, glow_outer, glow_inner
                );
                for (int i = 0; i < MAX_HAND; i++) prev_lift[i] = lift[i];
            } else if (need_hand_redraw) {
                redraw_hand_row_smooth(
                    hand_count, hand_sel, focus_row,
                    lift, prev_lift, hand,
                    bg_color, card_fill, card_border, glow_outer, glow_inner
                );
                if (need_hud_refresh) {
                    draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                }
            } else {
                if (need_hud_refresh) {
                    draw_hp_hud(plr_hp, ai_hp, plr_gy, ai_gy, duel_phase, bg_color);
                }
                if (focus_row != prev_focus_row || opp_cre_sel != prev_opp_cre_sel) {
                    for (int z = 0; z < ZONE_COUNT; z++) {
                        int was_a = (prev_focus_row == FOCUS_OPP_CREATURE && z == prev_opp_cre_sel);
                        int now_a = (focus_row == FOCUS_OPP_CREATURE && z == opp_cre_sel);
                        if (was_a != now_a) {
                            draw_creature_slot_at(
                                C_START_X + z * (C_W + C_GAP), OPP_CREATURE_Y, now_a, 0,
                                &opp_cre[z], bg_color, creature_color, cre_occ_fill,
                                glow_outer, glow_inner
                            );
                        }
                    }
                }
                if (focus_row != prev_focus_row || opp_trap_sel != prev_opp_trap_sel) {
                    for (int t = 0; t < TRAP_COUNT; t++) {
                        int was_a = (prev_focus_row == FOCUS_OPP_TRAP && t == prev_opp_trap_sel);
                        int now_a = (focus_row == FOCUS_OPP_TRAP && t == opp_trap_sel);
                        if (was_a != now_a) {
                            draw_trap_slot_at(
                                T_START_X + t * (T_W + T_GAP), OPP_TRAP_Y, now_a,
                                &opp_trap[t], bg_color, trap_color, trap_occ_fill,
                                glow_outer, glow_inner
                            );
                        }
                    }
                }
                if (focus_row != prev_focus_row || plr_cre_sel != prev_plr_cre_sel) {
                    for (int z = 0; z < ZONE_COUNT; z++) {
                        int was_a = (prev_focus_row == FOCUS_PLR_CREATURE && z == prev_plr_cre_sel);
                        int now_a = (focus_row == FOCUS_PLR_CREATURE && z == plr_cre_sel);
                        if (was_a != now_a) {
                            draw_creature_slot_at(
                                C_START_X + z * (C_W + C_GAP), PLR_CREATURE_Y, now_a,
                                (armed_cre_idx == z),
                                &plr_cre[z], bg_color, creature_color, cre_occ_fill,
                                glow_outer, glow_inner
                            );
                        }
                    }
                }
                if (focus_row != prev_focus_row || plr_trap_sel != prev_plr_trap_sel) {
                    for (int t = 0; t < TRAP_COUNT; t++) {
                        int was_a = (prev_focus_row == FOCUS_PLR_TRAP && t == prev_plr_trap_sel);
                        int now_a = (focus_row == FOCUS_PLR_TRAP && t == plr_trap_sel);
                        if (was_a != now_a) {
                            draw_trap_slot_at(
                                T_START_X + t * (T_W + T_GAP), PLR_TRAP_Y, now_a,
                                &plr_trap[t], bg_color, trap_color, trap_occ_fill,
                                glow_outer, glow_inner
                            );
                        }
                    }
                }
                for (int i = 0; i < hand_count; i++) {
                    int was_sel = (prev_focus_row == FOCUS_HAND && i == prev_hand_sel);
                    int now_sel = (focus_row == FOCUS_HAND && i == hand_sel);
                    if (lift[i] != prev_lift[i] || was_sel != now_sel) {
                        erase_card_only_bbox(i, hand_count, prev_lift[i], bg_color);
                    }
                }
                for (int i = 0; i < hand_count; i++) {
                    int was_sel = (prev_focus_row == FOCUS_HAND && i == prev_hand_sel);
                    int now_sel = (focus_row == FOCUS_HAND && i == hand_sel);
                    if (lift[i] != prev_lift[i] || was_sel != now_sel) {
                        draw_hand_card(
                            i, hand_count, lift[i], now_sel,
                            &hand[i], card_fill, card_border, glow_outer, glow_inner
                        );
                        prev_lift[i] = lift[i];
                    }
                }
            }
        }

        prev_view_mode = view_mode;
        prev_focus_row = focus_row;
        prev_hand_sel = hand_sel;
        prev_plr_trap_sel = plr_trap_sel;
        prev_plr_cre_sel = plr_cre_sel;
        prev_opp_cre_sel = opp_cre_sel;
        prev_opp_trap_sel = opp_trap_sel;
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
