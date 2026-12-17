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

static void draw_border(uint16_t color) {
    fill_rect(4, 4, SCREEN_W - 8, 2, color);
    fill_rect(4, SCREEN_H - 6, SCREEN_W - 8, 2, color);
    fill_rect(4, 4, 2, SCREEN_H - 8, color);
    fill_rect(SCREEN_W - 6, 4, 2, SCREEN_H - 8, color);
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    int cursor_x = 112;
    int cursor_y = 72;
    int prev_x = cursor_x;
    int prev_y = cursor_y;
    uint16_t prev_bg = rgb15(3, 4, 10);
    uint16_t prev_box = rgb15(31, 22, 6);

    fill_screen(prev_bg);
    draw_border(rgb15(20, 22, 31));
    fill_rect(cursor_x, cursor_y, 16, 16, prev_box);

    while (1) {
        wait_vblank();

        uint16_t keys = ~REG_KEYINPUT;

        if (keys & KEY_LEFT)  cursor_x -= 2;
        if (keys & KEY_RIGHT) cursor_x += 2;
        if (keys & KEY_UP)    cursor_y -= 2;
        if (keys & KEY_DOWN)  cursor_y += 2;

        if (cursor_x < 16) cursor_x = 16;
        if (cursor_x > SCREEN_W - 32) cursor_x = SCREEN_W - 32;
        if (cursor_y < 16) cursor_y = 16;
        if (cursor_y > SCREEN_H - 32) cursor_y = SCREEN_H - 32;

        uint16_t bg_color = rgb15(3, 4, 10);
        uint16_t box_color = rgb15(31, 22, 6);

        if (keys & KEY_A) box_color = rgb15(8, 30, 12);
        if (keys & KEY_B) box_color = rgb15(31, 8, 8);
        if (keys & KEY_L) bg_color = rgb15(10, 6, 18);
        if (keys & KEY_R) bg_color = rgb15(18, 12, 4);

        if (bg_color != prev_bg) {
            fill_screen(bg_color);
            draw_border(rgb15(20, 22, 31));
            fill_rect(cursor_x, cursor_y, 16, 16, box_color);
            prev_bg = bg_color;
            prev_box = box_color;
            prev_x = cursor_x;
            prev_y = cursor_y;
        } else if (cursor_x != prev_x || cursor_y != prev_y || box_color != prev_box) {
            fill_rect(prev_x, prev_y, 16, 16, bg_color);
            fill_rect(cursor_x, cursor_y, 16, 16, box_color);
            prev_box = box_color;
            prev_x = cursor_x;
            prev_y = cursor_y;
        }
    }
}
