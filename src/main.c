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

#define KEY_RIGHT   (1 << 4)
#define KEY_LEFT    (1 << 5)
#define KEY_UP      (1 << 6)
#define KEY_DOWN    (1 << 7)

#define VRAM        ((volatile uint16_t *)0x06000000)
#define SCREEN_W    240
#define SCREEN_H    160

#define MAX_HAND    7
#define ZONE_COUNT  5
#define TRAP_COUNT  3
#define CARD_W      26
#define CARD_H      24
#define HAND_BASE_Y 128
#define ELEVATE_PX  5

#define C_START_X      22
#define C_W            36
#define C_GAP          4
#define C_H            18
#define OPP_CREATURE_Y 47
#define PLR_CREATURE_Y 73

#define T_START_X      58
#define T_W            38
#define T_GAP          5
#define T_H            15
#define OPP_TRAP_Y     24
#define PLR_TRAP_Y     97

enum FocusRow {
    FOCUS_HAND = 0,
    FOCUS_PLR_CREATURE = 1,
    FOCUS_PLR_TRAP = 2
};

static inline uint16_t rgb15(uint16_t r, uint16_t g, uint16_t b) {
    return (r & 31) | ((g & 31) << 5) | ((b & 31) << 10);
}

static void vsync(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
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

/* Map a hand index onto a 0..4 creature slot without jumping across the whole board */
static int map_hand_to_creature_pref(int hand_idx, int hand_count) {
    if (hand_count <= 1) return 2;
    int mapped = (hand_idx * (ZONE_COUNT - 1) + (hand_count - 1) / 2) / (hand_count - 1);
    if (mapped < 0) mapped = 0;
    if (mapped >= ZONE_COUNT) mapped = ZONE_COUNT - 1;
    return mapped;
}

/* Map a 0..4 creature index onto a 0..2 trap slot directly above/below */
static int map_creature_to_trap_pref(int cre_idx) {
    if (cre_idx <= 1) return 0;
    if (cre_idx >= 3) return 2;
    return 1;
}

/* Map a 0..2 trap index onto a 0..4 creature slot */
static int map_trap_to_creature_pref(int trap_idx) {
    if (trap_idx == 0) return 0;
    if (trap_idx == 1) return 2;
    return 4;
}

/* Find nearest filled slot (occ[i] != 0) to `pref_idx`; returns -1 if row has no filled slots */
static int find_nearest_filled(const uint8_t *occ, int count, int pref_idx) {
    int best_idx = -1;
    int best_dist = 9999;
    for (int i = 0; i < count; i++) {
        if (!occ[i]) continue;
        int d = abs_i(i - pref_idx);
        /* Tie-break slightly toward earlier index so left-side movement stays predictable */
        if (d < best_dist) {
            best_dist = d;
            best_idx = i;
        }
    }
    return best_idx;
}

/* Step left/right across filled slots in a row; stay put if no other filled slot in that direction */
static int step_filled_horizontal(const uint8_t *occ, int count, int cur_idx, int dir) {
    int idx = cur_idx + dir;
    while (idx >= 0 && idx < count) {
        if (occ[idx]) return idx;
        idx += dir;
    }
    return cur_idx;
}

static void draw_creature_zone_slot(
    int index,
    int selected,
    uint8_t occupied,
    uint16_t bg_color,
    uint16_t creature_col,
    uint16_t occ_fill,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    int x = C_START_X + index * (C_W + C_GAP);
    draw_rect_outline(x - 2, PLR_CREATURE_Y - 2, C_W + 4, C_H + 4,
                      selected ? glow_outer : bg_color);
    draw_rect_outline(x - 1, PLR_CREATURE_Y - 1, C_W + 2, C_H + 2,
                      selected ? glow_inner : bg_color);
    fill_rect(x + 1, PLR_CREATURE_Y + 1, C_W - 2, C_H - 2,
              occupied ? occ_fill : bg_color);
    draw_rect_outline(x, PLR_CREATURE_Y, C_W, C_H, creature_col);
}

static void draw_trap_zone_slot(
    int index,
    int selected,
    uint8_t occupied,
    uint16_t bg_color,
    uint16_t trap_col,
    uint16_t occ_fill,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    int tx = T_START_X + index * (T_W + T_GAP);
    draw_rect_outline(tx - 2, PLR_TRAP_Y - 2, T_W + 4, T_H + 4,
                      selected ? glow_outer : bg_color);
    draw_rect_outline(tx - 1, PLR_TRAP_Y - 1, T_W + 2, T_H + 2,
                      selected ? glow_inner : bg_color);
    fill_rect(tx + 1, PLR_TRAP_Y + 1, T_W - 2, T_H - 2,
              occupied ? occ_fill : bg_color);
    draw_rect_outline(tx, PLR_TRAP_Y, T_W, T_H, trap_col);
}

static void draw_board_static(
    const uint8_t cre_occ[ZONE_COUNT],
    const uint8_t trap_occ[TRAP_COUNT],
    uint16_t bg_color,
    uint16_t bar_color,
    uint16_t creature_col,
    uint16_t cre_occ_fill,
    uint16_t trap_col,
    uint16_t trap_occ_fill,
    uint16_t mid_col,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        VRAM[i] = bg_color;
    }

    fill_rect(6, 3, SCREEN_W - 12, 10, bar_color);
    fill_rect(6, SCREEN_H - 7, SCREEN_W - 12, 4, bar_color);
    fill_rect(14, 68, SCREEN_W - 28, 2, mid_col);

    for (int i = 0; i < ZONE_COUNT; i++) {
        int x = C_START_X + i * (C_W + C_GAP);
        draw_rect_outline(x, OPP_CREATURE_Y, C_W, C_H, creature_col);
        draw_creature_zone_slot(
            i, 0, cre_occ[i], bg_color, creature_col, cre_occ_fill, glow_outer, glow_inner
        );
    }

    for (int t = 0; t < TRAP_COUNT; t++) {
        int tx = T_START_X + t * (T_W + T_GAP);
        draw_rect_outline(tx, OPP_TRAP_Y, T_W, T_H, trap_col);
        draw_trap_zone_slot(
            t, 0, trap_occ[t], bg_color, trap_col, trap_occ_fill, glow_outer, glow_inner
        );
    }
}

static void draw_hand_card(
    int index,
    int hand_count,
    int lift_px,
    int selected,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    int x = hand_card_x(index, hand_count);
    int y = HAND_BASE_Y - lift_px;

    fill_rect(x, y, CARD_W, CARD_H, card_fill);
    draw_rect_outline(x, y, CARD_W, CARD_H, card_border);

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

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t bg_color       = rgb15(3, 4, 9);
    uint16_t bar_color      = rgb15(28, 18, 4);
    uint16_t creature_color = rgb15(10, 22, 30);
    uint16_t cre_occ_fill   = rgb15(6, 14, 22);
    uint16_t trap_color     = rgb15(24, 12, 26);
    uint16_t trap_occ_fill  = rgb15(16, 7, 19);
    uint16_t mid_color      = rgb15(14, 16, 22);

    uint16_t card_fill      = rgb15(7, 10, 18);
    uint16_t card_border    = rgb15(18, 22, 30);
    uint16_t glow_outer     = rgb15(31, 22, 4);
    uint16_t glow_inner     = rgb15(31, 31, 14);

    /* Demo layout: 7 cards in hand (set to 5 to test 5-or-lower spacing), all creature & trap slots full */
    int hand_count = 7;
    uint8_t cre_occ[ZONE_COUNT] = { 1, 1, 1, 1, 1 };
    uint8_t trap_occ[TRAP_COUNT] = { 1, 1, 1 };

    draw_board_static(
        cre_occ, trap_occ,
        bg_color, bar_color, creature_color, cre_occ_fill,
        trap_color, trap_occ_fill, mid_color, glow_outer, glow_inner
    );

    int focus_row = FOCUS_HAND;
    int prev_focus_row = FOCUS_HAND;

    int hand_sel = 0;
    int prev_hand_sel = 0;
    int lift[MAX_HAND] = { ELEVATE_PX, 0, 0, 0, 0, 0, 0 };
    int prev_lift[MAX_HAND] = { ELEVATE_PX, 0, 0, 0, 0, 0, 0 };

    int zone_sel = 0;
    int prev_zone_sel = 0;

    int trap_sel = 0;
    int prev_trap_sel = 0;

    uint16_t prev_keys = 0;
    int repeat_timer = 0;

    for (int i = 0; i < hand_count; i++) {
        draw_hand_card(
            i, hand_count, lift[i], (focus_row == FOCUS_HAND && i == hand_sel),
            card_fill, card_border, glow_outer, glow_inner
        );
    }

    while (1) {
        uint16_t keys = ~REG_KEYINPUT;
        uint16_t pressed = keys & ~prev_keys;

        if (pressed & KEY_UP) {
            if (focus_row == FOCUS_HAND) {
                int target_c = find_nearest_filled(
                    cre_occ, ZONE_COUNT, map_hand_to_creature_pref(hand_sel, hand_count)
                );
                if (target_c >= 0) {
                    zone_sel = target_c;
                    focus_row = FOCUS_PLR_CREATURE;
                } else {
                    int target_t = find_nearest_filled(
                        trap_occ, TRAP_COUNT, map_creature_to_trap_pref(zone_sel)
                    );
                    if (target_t >= 0) {
                        trap_sel = target_t;
                        focus_row = FOCUS_PLR_TRAP;
                    }
                }
            } else if (focus_row == FOCUS_PLR_CREATURE) {
                int target_t = find_nearest_filled(
                    trap_occ, TRAP_COUNT, map_creature_to_trap_pref(zone_sel)
                );
                if (target_t >= 0) {
                    trap_sel = target_t;
                    focus_row = FOCUS_PLR_TRAP;
                }
            }
            repeat_timer = 14;
        } else if (pressed & KEY_DOWN) {
            if (focus_row == FOCUS_PLR_TRAP) {
                int target_c = find_nearest_filled(
                    cre_occ, ZONE_COUNT, map_trap_to_creature_pref(trap_sel)
                );
                if (target_c >= 0) {
                    zone_sel = target_c;
                    focus_row = FOCUS_PLR_CREATURE;
                } else if (hand_count > 0) {
                    focus_row = FOCUS_HAND;
                }
            } else if (focus_row == FOCUS_PLR_CREATURE) {
                if (hand_count > 0) {
                    focus_row = FOCUS_HAND;
                } else {
                    int target_t = find_nearest_filled(
                        trap_occ, TRAP_COUNT, map_creature_to_trap_pref(zone_sel)
                    );
                    if (target_t >= 0) {
                        trap_sel = target_t;
                        focus_row = FOCUS_PLR_TRAP;
                    }
                }
            }
            repeat_timer = 14;
        } else if (pressed & KEY_RIGHT) {
            if (focus_row == FOCUS_HAND && hand_sel < hand_count - 1) hand_sel++;
            else if (focus_row == FOCUS_PLR_CREATURE) zone_sel = step_filled_horizontal(cre_occ, ZONE_COUNT, zone_sel, +1);
            else if (focus_row == FOCUS_PLR_TRAP) trap_sel = step_filled_horizontal(trap_occ, TRAP_COUNT, trap_sel, +1);
            repeat_timer = 14;
        } else if (pressed & KEY_LEFT) {
            if (focus_row == FOCUS_HAND && hand_sel > 0) hand_sel--;
            else if (focus_row == FOCUS_PLR_CREATURE) zone_sel = step_filled_horizontal(cre_occ, ZONE_COUNT, zone_sel, -1);
            else if (focus_row == FOCUS_PLR_TRAP) trap_sel = step_filled_horizontal(trap_occ, TRAP_COUNT, trap_sel, -1);
            repeat_timer = 14;
        } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
            if (repeat_timer > 0) {
                repeat_timer--;
            } else {
                if ((keys & KEY_RIGHT)) {
                    if (focus_row == FOCUS_HAND && hand_sel < hand_count - 1) hand_sel++;
                    else if (focus_row == FOCUS_PLR_CREATURE) zone_sel = step_filled_horizontal(cre_occ, ZONE_COUNT, zone_sel, +1);
                    else if (focus_row == FOCUS_PLR_TRAP) trap_sel = step_filled_horizontal(trap_occ, TRAP_COUNT, trap_sel, +1);
                } else if ((keys & KEY_LEFT)) {
                    if (focus_row == FOCUS_HAND && hand_sel > 0) hand_sel--;
                    else if (focus_row == FOCUS_PLR_CREATURE) zone_sel = step_filled_horizontal(cre_occ, ZONE_COUNT, zone_sel, -1);
                    else if (focus_row == FOCUS_PLR_TRAP) trap_sel = step_filled_horizontal(trap_occ, TRAP_COUNT, trap_sel, -1);
                }
                repeat_timer = 8;
            }
        } else {
            repeat_timer = 0;
        }

        prev_keys = keys;

        for (int i = 0; i < hand_count; i++) {
            int target = (focus_row == FOCUS_HAND && i == hand_sel) ? ELEVATE_PX : 0;
            if (lift[i] < target) lift[i]++;
            else if (lift[i] > target) lift[i]--;
        }

        vsync();

        if (focus_row != prev_focus_row || zone_sel != prev_zone_sel) {
            for (int z = 0; z < ZONE_COUNT; z++) {
                int was_active = (prev_focus_row == FOCUS_PLR_CREATURE && z == prev_zone_sel);
                int now_active = (focus_row == FOCUS_PLR_CREATURE && z == zone_sel);
                if (was_active != now_active) {
                    draw_creature_zone_slot(
                        z, now_active, cre_occ[z], bg_color, creature_color,
                        cre_occ_fill, glow_outer, glow_inner
                    );
                }
            }
        }

        if (focus_row != prev_focus_row || trap_sel != prev_trap_sel) {
            for (int t = 0; t < TRAP_COUNT; t++) {
                int was_active = (prev_focus_row == FOCUS_PLR_TRAP && t == prev_trap_sel);
                int now_active = (focus_row == FOCUS_PLR_TRAP && t == trap_sel);
                if (was_active != now_active) {
                    draw_trap_zone_slot(
                        t, now_active, trap_occ[t], bg_color, trap_color,
                        trap_occ_fill, glow_outer, glow_inner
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
                    card_fill, card_border, glow_outer, glow_inner
                );
                prev_lift[i] = lift[i];
            }
        }

        prev_focus_row = focus_row;
        prev_hand_sel = hand_sel;
        prev_zone_sel = zone_sel;
        prev_trap_sel = trap_sel;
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
