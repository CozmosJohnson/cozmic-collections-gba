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

#define MAX_HP      20
#define MAX_HAND    7
#define ZONE_COUNT  5
#define TRAP_COUNT  3
#define CARD_W      26
#define CARD_H      24
#define HAND_BASE_Y 124
#define ELEVATE_PX  5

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
    PHASE_D20_ROLL = 0,
    PHASE_PLR_TURN = 1,
    PHASE_AI_TURN  = 2
};

enum CardKind {
    CARD_NONE = 0,
    CARD_CREATURE = 1,
    CARD_TRAP = 2,
    CARD_GEAR = 3,
    CARD_SPELL = 4
};

struct Card {
    uint8_t active;
    uint8_t kind;
    int8_t atk;
    int8_t def;
    int8_t hp;
    int8_t origin_hand;
};

static inline uint16_t rgb15(uint16_t r, uint16_t g, uint16_t b) {
    return (r & 31) | ((g & 31) << 5) | ((b & 31) << 10);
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
    static const uint8_t g_w[7]     = { 17, 17, 17, 21, 21, 27, 17 };
    static const uint8_t g_y[7]     = { 17, 17, 17, 14, 4, 4, 4 };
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
        case 'W': return g_w;
        case 'Y': return g_y;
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

static int roll_d20_1_to_20(uint32_t seed) {
    unsigned int v = (unsigned int)(seed ^ (REG_VCOUNT * 1103515245u + 12345u));
    unsigned int r0_19 = (v >> 3) & 15u;
    if (v & 1u) r0_19 += 4u;
    if (r0_19 > 19u) r0_19 -= 20u;
    return (int)r0_19 + 1;
}

static void draw_d20_overlay(int plr_roll, int ai_roll, enum DuelPhase next_phase) {
    uint16_t bg_dim   = rgb15(4, 5, 11);
    uint16_t box_bg   = rgb15(7, 10, 18);
    uint16_t gold_col = rgb15(31, 24, 6);
    uint16_t plr_col  = rgb15(10, 26, 31);
    uint16_t ai_col   = rgb15(31, 11, 12);
    uint16_t txt_col  = rgb15(28, 30, 31);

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

    draw_text_5x7(bx + 40, by + 88, "PRESS A TO DUEL", 1, gold_col);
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

static int pick_corresponding_open_creature_slot(const struct Card slots[ZONE_COUNT], int src_x) {
    int best_idx = -1;
    int best_dist = 999999;
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (slots[i].active) continue;
        int dist = abs_i(creature_center_x(i) - src_x);
        if (dist < best_dist) {
            best_dist = dist;
            best_idx = i;
        }
    }
    return best_idx;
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

static int has_any_active_creature(const struct Card slots[ZONE_COUNT]) {
    for (int i = 0; i < ZONE_COUNT; i++) {
        if (slots[i].active) return 1;
    }
    return 0;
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
    dst->atk = src->atk;
    dst->def = src->def;
    dst->hp = src->hp;
    dst->origin_hand = src->origin_hand;
}

static uint16_t card_fill_color(uint8_t kind, uint16_t creature_fill) {
    if (kind == CARD_TRAP)  return rgb15(16, 7, 19);
    if (kind == CARD_GEAR)  return rgb15(20, 14, 5);
    if (kind == CARD_SPELL) return rgb15(6, 16, 22);
    return creature_fill;
}

static void init_starter_cards(
    struct Card hand[MAX_HAND],
    int *hand_count,
    struct Card plr_cre[ZONE_COUNT],
    struct Card plr_trap[TRAP_COUNT],
    struct Card opp_cre[ZONE_COUNT],
    struct Card opp_trap[TRAP_COUNT]
) {
    static const int8_t hand_kind[MAX_HAND] = {
        CARD_CREATURE, CARD_GEAR, CARD_SPELL, CARD_CREATURE,
        CARD_TRAP, CARD_GEAR, CARD_CREATURE
    };
    static const int8_t hand_atk[MAX_HAND] = { 6, 3, 5, 8, 0, 2, 7 };
    static const int8_t hand_def[MAX_HAND] = { 4, 4, 1, 2, 3, 5, 3 };
    static const int8_t hand_hp[MAX_HAND]  = { 5, 2, 1, 4, 2, 3, 4 };

    *hand_count = MAX_HAND;
    for (int i = 0; i < MAX_HAND; i++) {
        hand[i].active = 1;
        hand[i].kind = (uint8_t)hand_kind[i];
        hand[i].atk = hand_atk[i];
        hand[i].def = hand_def[i];
        hand[i].hp = hand_hp[i];
        hand[i].origin_hand = -1;
    }

    for (int i = 0; i < ZONE_COUNT; i++) {
        plr_cre[i].active = 1;
        plr_cre[i].kind = CARD_CREATURE;
        plr_cre[i].atk = (int8_t)(4 + (i % 3));
        plr_cre[i].def = 3;
        plr_cre[i].hp = 4;
        plr_cre[i].origin_hand = -1;

        opp_cre[i].active = 1;
        opp_cre[i].kind = CARD_CREATURE;
        opp_cre[i].atk = (int8_t)(3 + (i % 3));
        opp_cre[i].def = 3;
        opp_cre[i].hp = 4;
        opp_cre[i].origin_hand = -1;
    }

    for (int t = 0; t < TRAP_COUNT; t++) {
        plr_trap[t].active = 1;
        plr_trap[t].kind = CARD_TRAP;
        plr_trap[t].atk = 0;
        plr_trap[t].def = 3;
        plr_trap[t].hp = 2;
        plr_trap[t].origin_hand = -1;

        opp_trap[t].active = 1;
        opp_trap[t].kind = CARD_TRAP;
        opp_trap[t].atk = 0;
        opp_trap[t].def = 3;
        opp_trap[t].hp = 2;
        opp_trap[t].origin_hand = -1;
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
    uint16_t armed_col = rgb15(31, 10, 10);
    uint16_t outer = armed ? armed_col : (selected ? glow_outer : bg_color);
    uint16_t inner = armed ? glow_inner : (selected ? glow_inner : bg_color);

    draw_rect_outline(x - 2, y - 2, C_W + 4, C_H + 4, outer);
    draw_rect_outline(x - 1, y - 1, C_W + 2, C_H + 2, inner);
    fill_rect(x + 1, y + 1, C_W - 2, C_H - 2,
              card->active ? occ_fill : bg_color);
    draw_rect_outline(x, y, C_W, C_H, creature_col);
    if (card->active) {
        draw_two_digits(x + 3, y + 5, card->atk, 1, rgb15(31, 24, 10));
        draw_two_digits(x + 21, y + 5, card->hp, 1, rgb15(14, 31, 18));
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
        draw_two_digits(tx + 13, ty + 4, stat, 1, rgb15(28, 22, 31));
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
    uint16_t fill = card_fill_color(card->kind, card_fill);

    fill_rect(x, y, CARD_W, CARD_H, fill);
    draw_rect_outline(x, y, CARD_W, CARD_H, card_border);
    if (card->kind == CARD_TRAP || card->kind == CARD_GEAR) {
        draw_two_digits(x + 7, y + 8, card->def, 1, rgb15(31, 24, 16));
    } else {
        draw_two_digits(x + 7, y + 8, card->atk, 1, rgb15(31, 25, 10));
    }

    if (selected) {
        draw_rect_outline(x - 2, y - 2, CARD_W + 4, CARD_H + 4, glow_outer);
        draw_rect_outline(x - 1, y - 1, CARD_W + 2, CARD_H + 2, glow_inner);
    }
}

static void erase_card_only_bbox(int index, int hand_count, int lift_px, uint16_t bg_color) {
    int x = hand_card_x(index, hand_count);
    int y = HAND_BASE_Y - lift_px;
    fill_rect(x - 2, y - 2, CARD_W + 4, CARD_H + 4, bg_color);
}

static void redraw_hand_row_smooth(
    int old_count,
    const int old_lift[MAX_HAND],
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
    for (int i = 0; i < old_count; i++) {
        erase_card_only_bbox(i, old_count, old_lift[i], bg_color);
    }
    for (int i = 0; i < new_count; i++) {
        int sel = (focus_row == FOCUS_HAND && i == hand_sel);
        draw_hand_card(
            i, new_count, lift[i], sel,
            &hand[i], card_fill, card_border, glow_outer, glow_inner
        );
        prev_lift[i] = lift[i];
    }
}

static void draw_hp_hud(int plr_hp, int ai_hp, enum DuelPhase phase, uint16_t bg_color) {
    int p_hp = (plr_hp < 0) ? 0 : ((plr_hp > MAX_HP) ? MAX_HP : plr_hp);
    int a_hp = (ai_hp < 0) ? 0 : ((ai_hp > MAX_HP) ? MAX_HP : ai_hp);

    fill_rect(10, 2, 72, 9, bg_color);
    if (phase == PHASE_PLR_TURN) {
        draw_text_5x7(10, 2, "PLR TURN", 1, rgb15(10, 26, 31));
    } else if (phase == PHASE_AI_TURN) {
        draw_text_5x7(10, 2, "AI TURN", 1, rgb15(31, 14, 12));
    } else {
        draw_text_5x7(10, 2, "D20", 1, rgb15(31, 24, 6));
    }

    fill_rect(192, 2, 40, 9, bg_color);
    draw_text_5x7(1
