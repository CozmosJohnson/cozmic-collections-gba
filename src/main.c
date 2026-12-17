#include <stdint.h>

#define REG_DISPCNT (*(volatile uint16_t *)0x04000000)
#define MODE_3      0x0003
#define BG2_ENABLE  0x0400

#define VRAM        ((volatile uint16_t *)0x06000000)
#define SCREEN_W    240
#define SCREEN_H    160

static inline uint16_t rgb15(uint16_t r, uint16_t g, uint16_t b) {
    return (r & 31) | ((g & 31) << 5) | ((b & 31) << 10);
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

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t bg_color  = rgb15(3, 4, 9);
    uint16_t bar_color = rgb15(28, 18, 4);

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        VRAM[i] = bg_color;
    }

    fill_rect(8, 8, SCREEN_W - 16, 18, bar_color);

    while (1) {
        /* Safe idle loop for initial boot check */
    }
}
