#include <stdint.h>

#define REG_DISPCNT      (*(volatile uint16_t *)0x04000000)
#define REG_VCOUNT       (*(volatile const uint16_t *)0x04000006)
#define REG_KEYINPUT     (*(volatile const uint16_t *)0x04000130)

#define REG_SOUNDCNT_X   (*(volatile uint16_t *)0x04000084)
#define REG_SOUNDCNT_L   (*(volatile uint16_t *)0x04000080)
#define REG_SOUNDCNT_H   (*(volatile uint16_t *)0x04000082)
#define REG_SOUND1CNT_L  (*(volatile uint16_t *)0x04000060)
#define REG_SOUND1CNT_H  (*(volatile uint16_t *)0x04000062)
#define REG_SOUND1CNT_X  (*(volatile uint16_t *)0x04000064)

#define MODE_3           0x0003
#define BG2_ENABLE       0x0400

#define KEY_A            (1 << 0)
#define KEY_B            (1 << 1)
#define KEY_START        (1 << 3)
#define KEY_RIGHT        (1 << 4)
#define KEY_LEFT         (1 << 5)
#define KEY_UP           (1 << 6)
#define KEY_DOWN         (1 << 7)
#define KEY_R            (1 << 8)
#define KEY_L            (1 << 9)

#define SCREEN_W         240
#define SCREEN_H         160
#define VRAM16           ((volatile uint16_t *)0x06000000)
#define VRAM32           ((volatile uint32_t *)0x06000000)

#define TOTAL_SLOTS      23
#define VIEW_BOARD       0
#define VIEW_DETAILS     1
#define VIEW_FULLART     2
#define VIEW_PAUSE       3

typedef struct {
    int x, y, w, h;
    uint8_t occupied, face_down, cost, atk, hp;
    uint16_t art, accent, frame;
} Slot;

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

static void sound_init(void) {
    REG_SOUNDCNT_X = 0x0080;
    REG_SOUNDCNT_L = 0x1177;
    REG_SOUNDCNT_H = 0x0002;
}

static void beep(uint16_t freq) {
    REG_SOUND1CNT_L = 0x0000;
    REG_SOUND1CNT_H = 0x6300;
    REG_SOUND1CNT_X = 0x8000 | (freq & 0x07FF);
}

static void wait_vblank(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}

static void clear_bg(uint16_t col) {
    uint32_t pair = (uint32_t)col | ((uint32_t)col << 16);
    for (int i = 0; i < (SCREEN_W * SCREEN_H) / 2; i++) VRAM32[i] = pair;
}

static void rect(int x, int y, int w, int h, uint16_t col) {
    for (int py = y; py < y + h; py++) {
        if (py < 0 || py >= SCREEN_H) continue;
        for (int px = x; px < x + w; px++) {
            if (px >= 0 && px < SCREEN_W) VRAM16[py * SCREEN_W + px] = col;
        }
    }
}

static void box(int x, int y, int w, int h, int t, uint16_t col) {
    rect(x, y, w, t, col);
    rect(x, y + h - t, w, t, col);
    rect(x, y, t, h, col);
    rect(x + w - t, y, t, h, col);
}

static void draw_slot(const Slot *s) {
    if (!s->occupied) {
        rect(s->x, s->y, s->w, s->h, rgb15(6, 7, 14));
        box(s->x, s->y, s->w, s->h, 1, rgb15(14, 16, 26));
        return;
    }
    if (s->face_down) {
        rect(s->x, s->y, s->w, s->h, rgb15(16, 10, 26));
        box(s->x + 3, s->y + 3, s->w - 6, s->h - 6, 1, rgb15(26, 16, 31));
        return;
    }
    rect(s->x, s->y, s->w, s->h, s->frame);
    int ah = (s->h - 10 > 4) ? (s->h - 10) : 4;
    rect(s->x + 2, s->y + 2, s->w - 4, ah, s->art);
    if (s->w > 8 && ah > 6) rect(s->x + 4, s->y + 4, s->w - 8, ah - 4, s->accent);
    rect(s->x + 2, s->y + s->h - 6, s->w - 4, 4, rgb15(14, 12, 24));
}

static void draw_left_window(const Slot *s) {
    rect(4, 6, 50, 112, rgb15(5, 6, 13));
    box(4, 6, 50, 112, 2, rgb15(10, 22, 31));

    if (!s->occupied || s->face_down) {
        rect(11, 12, 36, 48, rgb15(14, 10, 24));
        return;
    }
    rect(11, 12, 36, 48, s->frame);
    rect(14, 15, 30, 30, s->art);
    rect(18, 19, 22, 22, s->accent);
    rect(14, 47, 30, 10, rgb15(16, 14, 26));

    for (int i = 0; i < 6; i++) {
        uint16_t c = (i < s->cost) ? rgb15(8, 22, 31) : rgb15(8, 9, 15);
        rect(10 + i * 6, 65, 4, 5, c);
    }
    rect(10, 74, s->atk * 5 > 38 ? 38 : s->atk * 5, 6, rgb15(31, 14, 4));
    rect(10, 83, s->hp * 5 > 38 ? 38 : s->hp * 5, 6, rgb15(10, 30, 14));
    rect(10, 95, 38, 5, rgb15(31, 8, 10));
    rect(10, 102, 38, 5, rgb15(6, 20, 31));
}

static void draw_board(const Slot *slots, int cursor, int sel) {
    clear_bg(rgb15(3, 3, 9));
    box(2, 2, SCREEN_W - 4, SCREEN_H - 4, 2, rgb15(10, 22, 31));
    rect(58, 60, 178, 2, rgb15(16, 10, 28));
    rect(58, 121, 178, 2, rgb15(12, 16, 28));

    for (int i = 0; i < TOTAL_SLOTS; i++) draw_slot(&slots[i]);
    draw_left_window(&slots[cursor]);

    if (sel >= 0) box(slots[sel].x - 1, slots[sel].y - 1, slots[sel].w + 2, slots[sel].h + 2, 1, rgb15(8, 31, 16));
    box(slots[cursor].x - 2, slots[cursor].y - 2, slots[cursor].w + 4, slots[cursor].h + 4, 2, rgb15(31, 26, 6));
}

static void get_bounds(int c, int *lo, int *hi) {
    if (c <= 2)       { *lo = 0;  *hi = 2; }
    else if (c <= 7)  { *lo = 3;  *hi = 7; }
    else if (c <= 12) { *lo = 8;  *hi = 12; }
    else if (c <= 15) { *lo = 13; *hi = 15; }
    else              { *lo = 16; *hi = 22; }
}

static int go_up(int c) {
    if (c <= 2) return c;
    if (c <= 7) return (c - 3) * 3 / 5;
    if (c <= 12) return c - 5;
    if (c <= 15) return 8 + ((c - 13) * 5) / 3;
    int col = (c - 16) * 3 / 7;
    return 13 + (col > 2 ? 2 : col);
}

static int go_down(int c) {
    if (c <= 2) return 3 + (c * 5) / 3;
    if (c <= 7) return c + 5;
    if (c <= 12) {
        int col = (c - 8) * 3 / 5;
        return 13 + (col > 2 ? 2 : col);
    }
    if (c <= 15) {
        int col = (c - 13) * 7 / 3;
        return 16 + (col > 6 ? 6 : col);
    }
    return c;
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    sound_init();

    const uint16_t fr = rgb15(24, 25, 30);
    Slot slots[TOTAL_SLOTS];

    for (int i = 0; i < 3; i++)  slots[i]      = (Slot){ 90 + i * 32, 6,   26, 20, i == 1, 1, 2, 0, 0, rgb15(18, 8, 28), rgb15(28, 12, 31), fr };
    for (int i = 0; i < 5; i++)  slots[3 + i]  = (Slot){ 60 + i * 29, 30,  25, 26, i >= 1 && i <= 3, 0, 2 + i, 3, 4, rgb15(16, 6, 20), rgb15(31, 10, 14), fr };
    for (int i = 0; i < 5; i++)  slots[8 + i]  = (Slot){ 60 + i * 29, 66,  25, 26, i == 1 || i == 3, 0, 1 + i, 4, 3, rgb15(6, 18, 30), rgb15(10, 30, 22), fr };
    for (int i = 0; i < 3; i++)  slots[13 + i] = (Slot){ 90 + i * 32, 96,  26, 20, i == 0, 1, 2, 0, 0, rgb15(20, 8, 28), rgb15(28, 16, 31), fr };
    for (int i = 0; i < 7; i++)  slots[16 + i] = (Slot){ 10 + i * 31, 126, 27, 29, 1, 0, 1 + (i % 5), 2 + (i % 4), 2 + ((i + 1) % 4), rgb15(8 + i * 3, 14 + (i % 3) * 6, 28 - (i % 4) * 4), rgb15(26, 24, 30), fr };

    int cursor = 19, sel = -1, mode = VIEW_BOARD, saved_c = 19, saved_s = -1;
    uint16_t prev = 0;
    int dirty = 1;

    while (1) {
        wait_vblank();
        uint16_t keys = ~REG_KEYINPUT;
        uint16_t hit = keys & ~prev;
        prev = keys;

        if (mode == VIEW_BOARD) {
            int lo, hi, next = cursor;
            get_bounds(cursor, &lo, &hi);
            if ((hit & KEY_LEFT) && cursor > lo) next = cursor - 1;
            else if ((hit & KEY_RIGHT) && cursor < hi) next = cursor + 1;
            else if (hit & KEY_UP) next = go_up(cursor);
            else if (hit & KEY_DOWN) next = go_down(cursor);

            if (next != cursor) {
                cursor = next;
                beep(1550);
                dirty = 1;
            }
            if (hit & KEY_A) {
                if (sel == -1 && slots[cursor].occupied) { sel = cursor; beep(1820); dirty = 1; }
                else if (sel == cursor) { sel = -1; beep(1250); dirty = 1; }
                else if (sel != -1) {
                    Slot tmp = slots[sel];
                    slots[sel].occupied = slots[cursor].occupied; slots[sel].face_down = slots[cursor].face_down;
                    slots[sel].cost = slots[cursor].cost; slots[sel].atk = slots[cursor].atk; slots[sel].hp = slots[cursor].hp;
                    slots[sel].art = slots[cursor].art; slots[sel].accent = slots[cursor].accent; slots[sel].frame = slots[cursor].frame;
                    slots[cursor].occupied = tmp.occupied; slots[cursor].face_down = tmp.face_down;
                    slots[cursor].cost = tmp.cost; slots[cursor].atk = tmp.atk; slots[cursor].hp = tmp.hp;
                    slots[cursor].art = tmp.art; slots[cursor].accent = tmp.accent; slots[cursor].frame = tmp.frame;
                    sel = -1; beep(1820); dirty = 1;
                }
            } else if ((hit & KEY_B) && sel != -1) {
                sel = -1; beep(1250); dirty = 1;
            } else if (hit & KEY_L) {
                saved_c = cursor; saved_s = sel; mode = VIEW_DETAILS; beep(1750); dirty = 1;
            } else if (hit & KEY_R) {
                saved_c = cursor; saved_s = sel; mode = VIEW_FULLART; beep(1750); dirty = 1;
            } else if (hit & KEY_START) {
                saved_c = cursor; saved_s = sel; mode = VIEW_PAUSE; beep(1600); dirty = 1;
            }
        } else {
            uint16_t mask = (mode == VIEW_DETAILS) ? (KEY_B | KEY_L) : (mode == VIEW_FULLART) ? (KEY_B | KEY_R) : (KEY_B | KEY_START);
            if (hit & mask) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; beep(1250); dirty = 1;
            }
        }

        if (dirty) {
            if (mode == VIEW_BOARD) draw_board(slots, cursor, sel);
            else if (mode == VIEW_DETAILS) {
                clear_bg(rgb15(3, 3, 9));
                box(4, 4, 232, 152, 2, rgb15(10, 22, 31));
                rect(16, 20, 72, 96, slots[cursor].art);
                rect(100, 20, 120, 20, rgb15(28, 14, 6));
                rect(100, 48, 120, 20, rgb15(8, 26, 14));
                rect(100, 76, 120, 40, rgb15(12, 14, 26));
            } else if (mode == VIEW_FULLART) {
                clear_bg(rgb15(2, 2, 7));
                rect(69, 12, 102, 136, slots[cursor].frame);
                rect(75, 18, 90, 124, slots[cursor].art);
                rect(89, 34, 62, 92, slots[cursor].accent);
            } else {
                box(64, 38, 112, 84, 2, rgb15(31, 24, 6));
                rect(66, 40, 108, 80, rgb15(6, 7, 16));
                rect(78, 54, 84, 14, rgb15(10, 24, 31));
                rect(78, 76, 84, 14, rgb15(16, 10, 26));
                rect(78, 98, 84, 14, rgb15(26, 10, 12));
            }
            dirty = 0;
        }
    }
}
