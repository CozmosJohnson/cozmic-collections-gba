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
        for (int px = x; px < x + w; px++) {
            if (px < 0 || px >= SCREEN_W) continue;
            VRAM[py * SCREEN_W + px] = color;
        }
    }
}

static void draw_rect_outline(int x, int y, int w, int h, uint16_t color) {
    fill_rect(x, y, w, 1, color);
    fill_rect(x, y + h - 1, w, 1, color);
    fill_rect(x, y, 1, h, color);
    fill_rect(x + w - 1, y, 1, h, color);
}

static void draw_board_grid(uint16_t creature_col, uint16_t trap_col, uint16_t mid_col) {
    /* 5 Creature Zones across (w=36, gap=4 -> 5*36 + 4*4 = 196px wide, centered at x=22) */
    int start_x = 22;
    int slot_w = 36;
    int gap = 4;
    int slot_h = 22;

    /* Opponent Creature Zones (top half) and Player Creature Zones (bottom half) */
    int opp_creature_y = 26;
    int plr_creature_y = 104;

    /* 3 Trap Zones centered under/above Creature Zones */
    int trap_start_x = 58;
    int trap_w = 38;
    int trap_gap = 5;
    int trap_h = 18;
    int opp_trap_y = 52;
    int plr_trap_y = 82;

    /* Center divider line */
    fill_rect(12, 76, SCREEN_W - 24, 2, mid_col);

    for (int i = 0; i < 5; i++) {
        int x = start_x + i * (slot_w + gap);
        draw_rect_outline(x, opp_creature_y, slot_w, slot_h, creature_col);
        draw_rect_outline(x, plr_creature_y, slot_w, slot_h, creature_col);
    }

    for (int t = 0; t < 3; t++) {
        int tx = trap_start_x + t * (trap_w + trap_gap);
        draw_rect_outline(tx, opp_trap_y, trap_w, trap_h, trap_col);
        draw_rect_outline(tx, plr_trap_y, trap_w, trap_h, trap_col);
    }
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t bg_color       = rgb15(3, 4, 9);
    uint16_t bar_color      = rgb15(28, 18, 4);
    uint16_t creature_color = rgb15(10, 22, 30);
    uint16_t trap_color     = rgb15(24, 12, 26);
    uint16_t mid_color      = rgb15(14, 16, 22);
    uint16_t cursor_color   = rgb15(31, 31, 10);

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        VRAM[i] = bg_color;
    }
    fill_rect(6, 4, SCREEN_W - 12, 14, bar_color);
    fill_rect(6, SCREEN_H - 18, SCREEN_W - 12, 14, bar_color);
    draw_board_grid(creature_color, trap_color, mid_color);

    int cx = 112;
    int cy = 72;
    int size = 16;

    draw_rect_outline(cx, cy, size, size, cursor_color);

    while (1) {
        vsync();

        uint16_t keys = ~REG_KEYINPUT;
        int nx = cx;
        int ny = cy;

        if (keys & KEY_LEFT)  nx -= 2;
        if (keys & KEY_RIGHT) nx += 2;
        if (keys & KEY_UP)    ny -= 2;
        if (keys & KEY_DOWN)  ny += 2;

        if (nx < 2) nx = 2;
        if (ny < 20) ny = 20;
        if (nx > SCREEN_W - size - 2) nx = SCREEN_W - size - 2;
        if (ny > SCREEN_H - size - 20) ny = SCREEN_H - size - 20;

        if (nx != cx || ny != cy) {
            /* Repaint board zones cleanly before drawing updated cursor */
            fill_rect(0, 18, SCREEN_W, SCREEN_H - 36, bg_color);
            draw_board_grid(creature_color, trap_color, mid_color);
            cx = nx;
            cy = ny;
            draw_rect_outline(cx, cy, size, size, cursor_color);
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
