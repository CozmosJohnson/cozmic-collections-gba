#include <stdint.h>

#define REG_DISPCNT (*(volatile uint16_t *)0x04000000)
#define VRAM        ((volatile uint16_t *)0x06000000)

#define MODE_3      0x0003
#define BG2_ENABLE  0x0400

#define RGB15(r, g, b) ((uint16_t)(((r) & 31) | (((g) & 31) << 5) | (((b) & 31) << 10)))

typedef struct __attribute__((packed, aligned(4))) {
    uint32_t rom_entry;
    uint8_t  nintendo_logo[156];
    char     game_title[12];
    char     game_code[4];
    char     maker_code[2];
    uint8_t  fixed_96h;
    uint8_t  main_unit_code;
    uint8_t  device_type;
    uint8_t  reserved_1[7];
    uint8_t  software_version;
    uint8_t  complement_check;
    uint8_t  reserved_2[2];
} GbaHeader;

/*
 * Branch at 0x08000000 -> 0x080000C0:
 * ARM PC = 0x08000008; offset = (0x080000C0 - 0x08000008) / 4 = 0x2E
 * Opcode = 0xEA00002E (bytes: 2E 00 00 EA)
 */
#define ROM_ENTRY_BRANCH 0xEA00002Eu

__attribute__((section(".gba_header"), used))
const GbaHeader GBA_HEADER = {
    .rom_entry = ROM_ENTRY_BRANCH,
    .nintendo_logo = {
        0x24, 0xFF, 0xAE, 0x51, 0x69, 0x9A, 0xA2, 0x21, 0x3D, 0x84, 0x82, 0x0A, 0x84, 0xE4, 0x09, 0xAD,
        0x11, 0x24, 0x8B, 0x98, 0xC0, 0x81, 0x7F, 0x21, 0xA3, 0x52, 0xBE, 0x19, 0x93, 0x09, 0xCE, 0x20,
        0x10, 0x46, 0x4A, 0x4A, 0xF8, 0x27, 0x31, 0xEC, 0x58, 0xC7, 0xE8, 0x33, 0x82, 0xE3, 0xCE, 0xBF,
        0x85, 0xF4, 0x1F, 0x81, 0xC2, 0x2D, 0x27, 0x1E, 0x22, 0x33, 0xF6, 0x0B, 0x89, 0x2C, 0xE4, 0x16,
        0x71, 0x1D, 0xE4, 0x86, 0x31, 0x0C, 0x18, 0x3A, 0x4E, 0xA8, 0x67, 0x29, 0xA0, 0x84, 0x25, 0x52,
        0x29, 0x58, 0x03, 0xF3, 0x19, 0x3F, 0xEA, 0x1A, 0x70, 0x38, 0x27, 0x33, 0xB2, 0xC9, 0x15, 0x56,
        0x23, 0x8D, 0xA8, 0x66, 0x29, 0x83, 0xB1, 0x37, 0x56, 0x82, 0x2A, 0x44, 0xA4, 0x27, 0x11, 0x24,
        0x8B, 0x98, 0xC0, 0x81, 0x7F, 0x21, 0xA3, 0x52, 0xBE, 0x19, 0x93, 0x09, 0xCE, 0x20, 0x10, 0x46,
        0x4A, 0x4A, 0xF8, 0x27, 0x31, 0xEC, 0x58, 0xC7, 0xE8, 0x33, 0x82, 0xE3, 0xCE, 0xBF, 0x85, 0xF4,
        0x1F, 0x81, 0xC2, 0x2D, 0x27, 0x1E, 0x22, 0x33, 0xF6, 0x0B, 0x89, 0x2C
    },
    .game_title = "COZMIC_CCG\0\0",
    .game_code = "CCGB",
    .maker_code = "01",
    .fixed_96h = 0x96,
    .main_unit_code = 0x00,
    .device_type = 0x00,
    .reserved_1 = {0},
    .software_version = 0x00,
    .complement_check = 0xf0,
    .reserved_2 = {0, 0}
};

static void fill_rect(int x, int y, int w, int h, uint16_t color) {
    for (int py = y; py < y + h; py++) {
        if (py < 0 || py >= 160) continue;
        for (int px = x; px < x + w; px++) {
            if (px < 0 || px >= 240) continue;
            VRAM[py * 240 + px] = color;
        }
    }
}

void app_main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t bg_dark    = RGB15(2, 2, 6);
    uint16_t border_blu = RGB15(6, 16, 31);
    uint16_t card_purp  = RGB15(16, 5, 24);
    uint16_t accent_org = RGB15(31, 16, 2);

    fill_rect(0, 0, 240, 160, bg_dark);

    fill_rect(4, 4, 232, 4, border_blu);
    fill_rect(4, 152, 232, 4, border_blu);
    fill_rect(4, 4, 4, 152, border_blu);
    fill_rect(232, 4, 4, 152, border_blu);

    for (int i = 0; i < 3; i++) {
        int x = 32 + i * 68;
        fill_rect(x, 18, 40, 50, card_purp);
        fill_rect(x + 4, 22, 32, 32, accent_org);

        fill_rect(x, 92, 40, 50, card_purp);
        fill_rect(x + 4, 96, 32, 32, border_blu);
    }

    while (1) {
        __asm__ volatile ("nop");
    }
}

__attribute__((section(".text.start"), naked, used))
void _start(void) {
    __asm__ volatile (
        "ldr sp, =0x03007F00\n"
        "bl app_main\n"
        "1: b 1b\n"
    );
}
