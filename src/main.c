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

#define VRAM        ((volatile uint16_t *)0x06000000)
#define SCREEN_W    240
#define SCREEN_H    160

#define HAND_COUNT  5
#define CARD_W      26
#define CARD_H      24
#define CARD_GAP    4
#define HAND_BASE_Y 128
#define ELEVATE_PX  5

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

static int hand_card_x(int index) {
    int total_w = HAND_COUNT * CARD_W + (HAND_COUNT - 1) * CARD_GAP;
    int start_x = (SCREEN_W - total_w) / 2;
    return start_x + index * (CARD_W + CARD_GAP);
}

static void draw_board_static(
    uint16_t bg_color,
    uint16_t bar_color,
    uint16_t creature_col,
    uint16_t trap_col,
    uint16_t mid_col
) {
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        VRAM[i] = bg_color;
    }

    /* Top & bottom status strips */
    fill_rect(6, 3, SCREEN_W - 12, 10, bar_color);
    fill_rect(6, SCREEN_H - 7, SCREEN_W - 12, 4, bar_color);

    /* Center battle line */
    fill_rect(14, 68, SCREEN_W - 28, 2, mid_col);

    /* 5 Creature Zones closer to center (forward) on both sides */
    int c_start_x = 22;
    int c_w = 36;
    int c_gap = 4;
    int c_h = 18;
    int opp_creature_y = 47; /* forward toward center */
    int plr_creature_y = 73; /* forward toward center */

    /* 3 Trap Zones further back from center on both sides */
    int t_start_x = 58;
    int t_w = 38;
    int t_gap = 5;
    int t_h = 15;
    int opp_trap_y = 24; /* back near top */
    int plr_trap_y = 97; /* back toward hand */

    for (int i = 0; i < 5; i++) {
        int x = c_start_x + i * (c_w + c_gap);
        draw_rect_outline(x, opp_creature_y, c_w, c_h, creature_col);
        draw_rect_outline(x, plr_creature_y, c_w, c_h, creature_col);
    }

    for (int t = 0; t < 3; t++) {
        int tx = t_start_x + t * (t_w + t_gap);
        draw_rect_outline(tx, opp_trap_y, t_w, t_h, trap_col);
        draw_rect_outline(tx, plr_trap_y, t_w, t_h, trap_col);
    }
}

static void draw_hand_card(
    int index,
    int lift_px,
    int selected,
    uint16_t card_fill,
    uint16_t card_border,
    uint16_t glow_outer,
    uint16_t glow_inner
) {
    int x = hand_card_x(index);
    int y = HAND_BASE_Y - lift_px;

    fill_rect(x, y, CARD_W, CARD_H, card_fill);
    draw_rect_outline(x, y, CARD_W, CARD_H, card_border);

    if (selected) {
        /* Outer + inner highlight glow around the elevated card */
        draw_rect_outline(x - 2, y - 2, CARD_W + 4, CARD_H + 4, glow_outer);
        draw_rect_outline(x - 1, y - 1, CARD_W + 2, CARD_H + 2, glow_inner);
    }
}

static void erase_hand_card_area(int index, uint16_t bg_color) {
    int x = hand_card_x(index);
    /* Clear full vertical travel range including glow halo and elevation */
    fill_rect(x - 2, HAND_BASE_Y - ELEVATE_PX - 2, CARD_W + 4, CARD_H + ELEVATE_PX + 4, bg_color);
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t bg_color       = rgb15(3, 4, 9);
    uint16_t bar_color      = rgb15(28, 18, 4);
    uint16_t creature_color = rgb15(10, 22, 30);
    uint16_t trap_color     = rgb15(24, 12, 26);
    uint16_t mid_color      = rgb15(14, 16, 22);

    uint16_t card_fill      = rgb15(7, 10, 18);
    uint16_t card_border    = rgb15(18, 22, 30);
    uint16_t glow_outer     = rgb15(31, 22, 4);
    uint16_t glow_inner     = rgb15(31, 31, 14);

    draw_board_static(bg_color, bar_color, creature_color, trap_color, mid_color);

    /* Start selection on the first available hand card (index 0) */
    int selected = 0;
    int lift[HAND_COUNT] = { ELEVATE_PX, 0, 0, 0, 0 };
    uint16_t prev_keys = 0;
    int repeat_timer = 0;

    for (int i = 0; i < HAND_COUNT; i++) {
        draw_hand_card(
            i, lift[i], (i == selected),
            card_fill, card_border, glow_outer, glow_inner
        );
    }

    while (1) {
        vsync();

        uint16_t keys = ~REG_KEYINPUT;
        uint16_t pressed = keys & ~prev_keys;
        int moved_sel = 0;

        if (pressed & KEY_RIGHT) {
            if (selected < HAND_COUNT - 1) {
                selected++;
                moved_sel = 1;
            }
            repeat_timer = 14;
        } else if (pressed & KEY_LEFT) {
            if (selected > 0) {
                selected--;
                moved_sel = 1;
            }
            repeat_timer = 14;
        } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
            if (repeat_timer > 0) {
                repeat_timer--;
            } else {
                if ((keys & KEY_RIGHT) && selected < HAND_COUNT - 1) {
                    selected++;
                    moved_sel = 1;
                } else if ((keys & KEY_LEFT) && selected > 0) {
                    selected--;
                    moved_sel = 1;
                }
                repeat_timer = 8;
            }
        } else {
            repeat_timer = 0;
        }

        prev_keys = keys;

        int any_anim = moved_sel;
        for (int i = 0; i < HAND_COUNT; i++) {
            int target = (i == selected) ? ELEVATE_PX : 0;
            if (lift[i] != target) {
                any_anim = 1;
            }
        }

        if (any_anim) {
            for (int i = 0; i < HAND_COUNT; i++) {
                int target = (i == selected) ? ELEVATE_PX : 0;
                if (lift[i] < target) lift[i]++;
                else if (lift[i] > target) lift[i]--;

                erase_hand_card_area(i, bg_color);
                draw_hand_card(
                    i, lift[i], (i == selected),
                    card_fill, card_border, glow_outer, glow_inner
                );
            }
        }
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
