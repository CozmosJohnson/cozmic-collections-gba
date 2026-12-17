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
#define KEY_SELECT       (1 << 2)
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

#define TYPE_EMPTY       0
#define TYPE_CREATURE    1
#define TYPE_SPELL       2
#define TYPE_GEAR        3
#define TYPE_TRAP        4

#define KW_NONE          0
#define KW_RUSH          (1 << 0)
#define KW_SHIELD        (1 << 1)
#define KW_DIRECT        (1 << 2)

/* 0..2 OppTrap | 3..7 OppCrea | 8..12 PlyCrea | 13..15 PlyTrap | 16..22 Hand */
#define TOTAL_SLOTS      23
#define DECK_SIZE        30

#define VIEW_BOARD       0
#define VIEW_DETAILS     1
#define VIEW_FULLART     2
#define VIEW_PAUSE       3
#define VIEW_GAMEOVER    4

typedef struct {
    int x, y, w, h;
    uint8_t row, occupied, face_down, type, cost, atk, hp, keywords, exhausted;
    uint16_t art, accent, frame;
} Slot;

typedef struct {
    uint8_t type, cost, atk, hp, keywords;
    uint16_t art, accent;
} DeckCard;

typedef struct {
    int player_life, opp_life;
    int mana, max_mana, turn;
    int deck_rem, opp_deck_rem;
    int status; /* 0 = playing, 1 = win, 2 = lose */
} DuelState;

__attribute__((naked, section(".init"))) void _start(void) {
    __asm volatile(
        ".arm\n"
        "ldr sp, =0x03007F00\n"
        "b main\n"
    );
}

static inline uint16_t rgb15(uint16_t r, uint16_t g, uint16_t b) {
    return (uint16_t)((r & 31) | ((g & 31) << 5) | ((b & 31) << 10));
}

/* Signature GBA palette: electric blue, vibrant green, bright orange, 90s purple */
#define COL_BG           rgb15(3, 2, 9)
#define COL_PANEL        rgb15(6, 4, 14)
#define COL_PURPLE_DARK  rgb15(12, 5, 22)
#define COL_PURPLE_90S   rgb15(20, 8, 31)
#define COL_ELEC_BLUE    rgb15(6, 22, 31)
#define COL_GREEN_VIB    rgb15(8, 30, 14)
#define COL_ORANGE_BRT   rgb15(31, 16, 4)
#define COL_GOLD_CURSOR  rgb15(31, 25, 6)
#define COL_FRAME_LIGHT  rgb15(25, 25, 31)
#define COL_TEXT_WHITE   rgb15(31, 31, 31)
#define COL_TEXT_DIM     rgb15(16, 15, 24)

/* Helper division/modulo without calling __aeabi_idiv */
static uint32_t div10_u32(uint32_t n) {
    uint32_t q = 0;
    while (n >= 10) {
        uint32_t sub = 10, mult = 1;
        while ((sub << 1) <= n) {
            sub <<= 1;
            mult <<= 1;
        }
        n -= sub;
        q += mult;
    }
    return q;
}

static uint32_t mod10_u32(uint32_t n) {
    return n - div10_u32(n) * 10;
}

static uint32_t mod_small_u32(uint32_t n, uint32_t d) {
    while (n >= d) n -= d;
    return n;
}

static void sound_init(void) {
    REG_SOUNDCNT_X = 0x0080;
    REG_SOUNDCNT_L = 0x1177;
    REG_SOUNDCNT_H = 0x0002;
}

static void beep(uint16_t freq) {
    REG_SOUND1CNT_L = 0x0000;
    REG_SOUND1CNT_H = 0x6300;
    REG_SOUND1CNT_X = (uint16_t)(0x8000 | (freq & 0x07FF));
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
    if (w <= 0 || h <= 0) return;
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

static uint8_t glyph5x7(char ch, int row) {
    static const uint8_t digits[10][7] = {
        { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E },
        { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E },
        { 0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F },
        { 0x1F, 0x02, 0x04, 0x06, 0x01, 0x11, 0x0E },
        { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 },
        { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E },
        { 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E },
        { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 },
        { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E },
        { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C }
    };
    if (ch >= '0' && ch <= '9') return digits[ch - '0'][row];
    switch (ch) {
        case 'A': { static const uint8_t g[7] = {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}; return g[row]; }
        case 'B': { static const uint8_t g[7] = {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}; return g[row]; }
        case 'C': { static const uint8_t g[7] = {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}; return g[row]; }
        case 'D': { static const uint8_t g[7] = {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}; return g[row]; }
        case 'E': { static const uint8_t g[7] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}; return g[row]; }
        case 'F': { static const uint8_t g[7] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}; return g[row]; }
        case 'G': { static const uint8_t g[7] = {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}; return g[row]; }
        case 'H': { static const uint8_t g[7] = {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}; return g[row]; }
        case 'I': { static const uint8_t g[7] = {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}; return g[row]; }
        case 'K': { static const uint8_t g[7] = {0x11,0x12,0x14,0x18,0x14,0x12,0x11}; return g[row]; }
        case 'L': { static const uint8_t g[7] = {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}; return g[row]; }
        case 'M': { static const uint8_t g[7] = {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}; return g[row]; }
        case 'N': { static const uint8_t g[7] = {0x11,0x19,0x15,0x13,0x11,0x11,0x11}; return g[row]; }
        case 'O': { static const uint8_t g[7] = {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}; return g[row]; }
        case 'P': { static const uint8_t g[7] = {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}; return g[row]; }
        case 'R': { static const uint8_t g[7] = {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}; return g[row]; }
        case 'S': { static const uint8_t g[7] = {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}; return g[row]; }
        case 'T': { static const uint8_t g[7] = {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}; return g[row]; }
        case 'U': { static const uint8_t g[7] = {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}; return g[row]; }
        case 'V': { static const uint8_t g[7] = {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}; return g[row]; }
        case 'W': { static const uint8_t g[7] = {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}; return g[row]; }
        case ':': { static const uint8_t g[7] = {0x00,0x04,0x04,0x00,0x04,0x04,0x00}; return g[row]; }
        case '/': { static const uint8_t g[7] = {0x01,0x02,0x02,0x04,0x08,0x08,0x10}; return g[row]; }
        case '-': { static const uint8_t g[7] = {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}; return g[row]; }
        default:  { static const uint8_t g[7] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00}; return g[row]; }
    }
}

static void draw_char(int x, int y, char ch, uint16_t fg) {
    for (int r = 0; r < 7; r++) {
        uint8_t bits = glyph5x7(ch, r);
        for (int c = 0; c < 5; c++) {
            if (bits & (1 << (4 - c))) {
                int px = x + c, py = y + r;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) {
                    VRAM16[py * SCREEN_W + px] = fg;
                }
            }
        }
    }
}

static void draw_text(int x, int y, const char *s, uint16_t fg) {
    int cx = x;
    while (*s) {
        draw_char(cx, y, *s, fg);
        cx += 6;
        s++;
    }
}

static void draw_int(int x, int y, int val, uint16_t fg) {
    char buf[8];
    uint32_t u = (val < 0) ? 0u : (uint32_t)val;
    if (u == 0u) {
        draw_char(x, y, '0', fg);
        return;
    }
    int n = 0;
    while (u > 0u && n < 7) {
        buf[n++] = (char)('0' + mod10_u32(u));
        u = div10_u32(u);
    }
    for (int i = n - 1; i >= 0; i--) {
        draw_char(x, y, buf[i], fg);
        x += 6;
    }
}

static uint16_t type_col(uint8_t t) {
    if (t == TYPE_CREATURE) return COL_ORANGE_BRT;
    if (t == TYPE_SPELL)    return COL_ELEC_BLUE;
    if (t == TYPE_GEAR)     return COL_GREEN_VIB;
    if (t == TYPE_TRAP)     return COL_PURPLE_90S;
    return COL_PANEL;
}

static void clear_slot_data(Slot *s) {
    s->occupied = 0; s->face_down = 0; s->type = TYPE_EMPTY;
    s->cost = 0; s->atk = 0; s->hp = 0; s->keywords = KW_NONE; s->exhausted = 0;
}

static void draw_slot(const Slot *s) {
    if (!s->occupied) {
        uint16_t e_bg = (s->row == 0 || s->row == 3) ? COL_PURPLE_DARK : COL_PANEL;
        uint16_t e_bd = (s->row == 0 || s->row == 3) ? COL_PURPLE_90S : COL_ELEC_BLUE;
        rect(s->x, s->y, s->w, s->h, e_bg);
        box(s->x, s->y, s->w, s->h, 1, e_bd);
        return;
    }
    if (s->face_down) {
        rect(s->x, s->y, s->w, s->h, COL_PURPLE_DARK);
        box(s->x + 3, s->y + 3, s->w - 6, s->h - 6, 1, COL_PURPLE_90S);
        draw_char(s->x + (s->w >> 1) - 2, s->y + (s->h >> 1) - 3, 'T', COL_TEXT_WHITE);
        return;
    }

    int ah = (s->h - 11 > 4) ? (s->h - 11) : 4;
    rect(s->x, s->y, s->w, s->h, s->frame);
    rect(s->x + 2, s->y + 2, s->w - 4, ah, s->art);
    if (s->w > 8 && ah > 6) rect(s->x + 4, s->y + 4, s->w - 8, ah - 4, s->accent);

    draw_int(s->x + 2, s->y + 2, s->cost, COL_TEXT_WHITE);

    rect(s->x + 2, s->y + s->h - 8, s->w - 4, 6, type_col(s->type));
    if (s->type == TYPE_CREATURE) {
        draw_int(s->x + 3, s->y + s->h - 8, s->atk, COL_TEXT_WHITE);
        draw_int(s->x + s->w - 8, s->y +
