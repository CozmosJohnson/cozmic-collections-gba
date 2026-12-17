#include <stdint.h>

#define REG_DISPCNT  (*(volatile uint16_t *)0x04000000)
#define REG_VCOUNT   (*(volatile const uint16_t *)0x04000006)
#define REG_KEYINPUT (*(volatile const uint16_t *)0x04000130)

#define MODE_3     0x0003
#define BG2_ENABLE 0x0400

#define KEY_A      (1 << 0)
#define KEY_B      (1 << 1)
#define KEY_SELECT (1 << 2)
#define KEY_START  (1 << 3)
#define KEY_RIGHT  (1 << 4)
#define KEY_LEFT   (1 << 5)
#define KEY_UP     (1 << 6)
#define KEY_DOWN   (1 << 7)
#define KEY_R      (1 << 8)
#define KEY_L      (1 << 9)

#define SCREEN_W 240
#define SCREEN_H 160
#define VRAM16   ((volatile uint16_t *)0x06000000)
#define VRAM32   ((volatile uint32_t *)0x06000000)

#define CARD_W 28
#define CARD_H 38
#define NUM_SLOTS 8

typedef struct {
    int x;
    int y;
    uint16_t art_color;
    uint16_t stat_color;
    uint8_t power;
} SlotRect;

__attribute__((naked, section(".init"))) void _start(void) {
    __asm volatile(
        ".arm\n"
        "ldr sp, =0x03007F00\n"
        "b main\n"
    );
}

static inline uint16_t rgb15(uint16_t r, uint16_t g, uint16_t b) {
    return (r & 31) | ((g & 31) << 5) | ((b & 31) << 10);
}

static void wait_vblank(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}

static void fill_screen(uint16_t color) {
    uint32_t pair = (uint32_t)color | ((uint32_t)color << 16);
    for (int i = 0; i < (SCREEN_W * SCREEN_H) / 2; i++) {
        VRAM32[i] = pair;
    }
}

static void fill_rect(int x, int y, int w, int h, uint16_t color) {
    for (int py = y; py < y + h; py++) {
        if (py < 0 || py >= SCREEN_H) continue;
        for (int px = x; px < x + w; px++) {
            if (px < 0 || px >= SCREEN_W) continue;
            VRAM16[py * SCREEN_W + px] = color;
        }
    }
}

static void draw_rect_outline(int x, int y, int w, int h, int t, uint16_t color) {
    fill_rect(x, y, w, t, color);
    fill_rect(x, y + h - t, w, t, color);
    fill_rect(x, y, t, h, color);
    fill_rect(x + w - t, y, t, h, color);
}

static void draw_card_slot(int x, int y, int w, int h, uint16_t frame_col, uint16_t art_col, uint16_t bar_col) {
    fill_rect(x, y, w, h, frame_col);
    if (w > 6 && h > 14) {
        fill_rect(x + 3, y + 3, w - 6, h - 13, art_col);
        fill_rect(x + 3, y + h - 9, w - 6, 6, bar_col);
    }
}

static void draw_board(
    uint16_t bg_col,
    uint16_t arena_col,
    uint16_t divider_col,
    uint16_t frame_col,
    uint16_t cursor_col,
    uint16_t selected_col,
    const SlotRect *slots,
    int cursor_idx,
    int selected_idx
) {
    fill_screen(bg_col);

    /* Outer arena frame & midfield divider */
    draw_rect_outline(4, 4, SCREEN_W - 8, SCREEN_H - 8, 2, arena_col);
    fill_rect(12, 54, SCREEN_W - 24, 2, divider_col);
    fill_rect(12, 104, SCREEN_W - 24, 2, divider_col);

    /* Opponent 3 slots (top) + opponent deck */
    for (int i = 0; i < 3; i++) {
        int ox = 46 + i * 44;
        draw_card_slot(ox, 10, CARD_W, 38, frame_col, rgb15(10, 6, 18), rgb15(18, 12, 26));
    }
    draw_card_slot(184, 10, 26, 36, rgb15(16, 14, 24), rgb15(8, 10, 22), rgb15(24, 18, 8));

    /* Player 3 field slots (middle) + deck stack on right */
    for (int i = 0; i < 3; i++) {
        draw_card_slot(slots[i].x, slots[i].y, CARD_W, CARD_H, frame_col, slots[i].art_color, slots[i].stat_color);
        /* Power pips along bottom bar */
        int pips = slots[i].power;
        if (pips > 5) pips = 5;
        for (int p = 0; p < pips; p++) {
            fill_rect(slots[i].x + 5 + p * 4, slots[i].y + CARD_H - 7, 2, 2, rgb15(31, 24, 6));
        }
    }
    draw_card_slot(184, 60, 26, 36, rgb15(6, 22, 31), rgb15(4, 14, 26), rgb15(31, 20, 6));

    /* Player 5-card hand (bottom) */
    for (int i = 3; i < NUM_SLOTS; i++) {
        draw_card_slot(slots[i].x, slots[i].y, 32, 42, frame_col, slots[i].art_color, slots[i].stat_color);
        int pips = slots[i].power;
        if (pips > 6) pips = 6;
        for (int p = 0; p < pips; p++) {
            fill_rect(slots[i].x + 5 + p * 4, slots[i].y + 42 - 7, 2, 2, rgb15(12, 31, 16));
        }
    }

    /* Highlight selected slot if any */
    if (selected_idx >= 0 && selected_idx < NUM_SLOTS) {
        int sw = (selected_idx < 3) ? CARD_W : 32;
        int sh = (selected_idx < 3) ? CARD_H : 42;
        draw_rect_outline(slots[selected_idx].x - 2, slots[selected_idx].y - 2, sw + 4, sh + 4, 2, selected_col);
    }

    /* Highlight active cursor slot */
    if (cursor_idx >= 0 && cursor_idx < NUM_SLOTS) {
        int cw = (cursor_idx < 3) ? CARD_W : 32;
        int ch = (cursor_idx < 3) ? CARD_H : 42;
        draw_rect_outline(slots[cursor_idx].x - 3, slots[cursor_idx].y - 3, cw + 6, ch + 6, 2, cursor_col);
    }
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    SlotRect slots[NUM_SLOTS] = {
        /* 0..2: Player 3 board slots */
        { 46, 60, rgb15(6, 20, 31), rgb15(16, 12, 28), 4 },
        { 90, 60, rgb15(30, 14, 4), rgb15(16, 12, 28), 5 },
        { 134, 60, rgb15(10, 26, 12), rgb15(16, 12, 28), 3 },
        /* 3..7: Player 5 hand cards */
        { 16, 111, rgb15(8, 24, 31), rgb15(20, 14, 30), 2 },
        { 56, 111, rgb15(31, 18, 6), rgb15(20, 14, 30), 4 },
        { 96, 111, rgb15(18, 8, 28), rgb15(20, 14, 30), 6 },
        { 136, 111, rgb15(6, 28, 16), rgb15(20, 14, 30), 3 },
        { 176, 111, rgb15(31, 24, 8), rgb15(20, 14, 30), 5 }
    };

    int cursor = 5;
    int selected = -1;
    int theme = 0;
    uint16_t prev_keys = 0;

    int dirty = 1;

    while (1) {
        wait_vblank();

        uint16_t keys = ~REG_KEYINPUT;
        uint16_t pressed = keys & ~prev_keys;
        prev_keys = keys;

        if (pressed & KEY_LEFT) {
            cursor = (cursor + NUM_SLOTS - 1) % NUM_SLOTS;
            dirty = 1;
        }
        if (pressed & KEY_RIGHT) {
            cursor = (cursor + 1) % NUM_SLOTS;
            dirty = 1;
        }
        if (pressed & KEY_UP) {
            if (cursor >= 3) {
                cursor = (cursor - 3 < 3) ? (cursor - 3) : 2;
                dirty = 1;
            }
        }
        if (pressed & KEY_DOWN) {
            if (cursor < 3) {
                cursor = 3 + cursor;
                dirty = 1;
            }
        }

        if (pressed & KEY_A) {
            if (selected == -1) {
                selected = cursor;
            } else if (selected == cursor) {
                /* Boost power pip up to 6 on double-tap */
                if (slots[cursor].power < 6) slots[cursor].power++;
            } else {
                /* Swap or play selected card into cursor slot */
                SlotRect tmp = slots[selected];
                slots[selected].art_color = slots[cursor].art_color;
                slots[selected].stat_color = slots[cursor].stat_color;
                slots[selected].power = slots[cursor].power;

                slots[cursor].art_color = tmp.art_color;
                slots[cursor].stat_color = tmp.stat_color;
                slots[cursor].power = tmp.power;
                selected = -1;
            }
            dirty = 1;
        }

        if (pressed & KEY_B) {
            selected = -1;
            dirty = 1;
        }

        if (pressed & KEY_L) {
            theme = (theme + 2) % 3;
            dirty = 1;
        }
        if (pressed & KEY_R) {
            theme = (theme + 1) % 3;
            dirty = 1;
        }

        if (dirty) {
            uint16_t bg_col = rgb15(3, 3, 9);
            uint16_t arena_col = rgb15(8, 22, 31);
            uint16_t divider_col = rgb15(16, 8, 26);
            uint16_t frame_col = rgb15(24, 25, 30);

            if (theme == 1) {
                bg_col = rgb15(7, 3, 12);
                arena_col = rgb15(31, 16, 4);
                divider_col = rgb15(8, 26, 28);
            } else if (theme == 2) {
                bg_col = rgb15(2, 8, 10);
                arena_col = rgb15(10, 30, 14);
                divider_col = rgb15(31, 20, 6);
            }

            draw_board(
                bg_col,
                arena_col,
                divider_col,
                frame_col,
                rgb15(31, 26, 6),
                rgb15(8, 31, 18),
                slots,
                cursor,
                selected
            );
            dirty = 0;
        }
    }
}
