#include <stdint.h>

#define REG_DISPCNT      (*(volatile uint16_t *)0x04000000)
#define REG_VCOUNT       (*(volatile const uint16_t *)0x04000006)
#define REG_KEYINPUT     (*(volatile const uint16_t *)0x04000130)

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

#define VIEW_TITLE       0
#define VIEW_COINFLIP    1
#define VIEW_BOARD       2
#define VIEW_DETAILS     3
#define VIEW_FULLART     4
#define VIEW_PAUSE       5
#define VIEW_GAMEOVER    6
#define VIEW_ENEMYTURN   7

#define EPHASE_THINK     0
#define EPHASE_SUMMON    1
#define EPHASE_ATTACK    2
#define EPHASE_END       3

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
    int mana, max_mana, opp_mana, turn;
    int deck_rem, opp_deck_rem;
    int status;       /* 0 = playing, 1 = win, 2 = lose */
    int coin_heads;   /* 1 = player first, 0 = opp first */
    int coin_step;
    int coin_timer;
    int e_phase;
    int e_timer;
    int e_atk_slot;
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

static uint32_t div10_u32(uint32_t n) {
    uint32_t q = 0;
    while (n >= 10u) {
        uint32_t sub = 10u, mult = 1u;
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
    return n - div10_u32(n) * 10u;
}

static int abs_diff(int a, int b) {
    return (a >= b) ? (a - b) : (b - a);
}

static void fill_screen(uint16_t col) {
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
        case 'X': { static const uint8_t g[7] = {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}; return g[row]; }
        case 'Y': { static const uint8_t g[7] = {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}; return g[row]; }
        case 'Z': { static const uint8_t g[7] = {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}; return g[row]; }
        case ':': { static const uint8_t g[7] = {0x00,0x04,0x04,0x00,0x04,0x04,0x00}; return g[row]; }
        case '/': { static const uint8_t g[7] = {0x01,0x02,0x02,0x04,0x08,0x08,0x10}; return g[row]; }
        case '-': { static const uint8_t g[7] = {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}; return g[row]; }
        case '.': { static const uint8_t g[7] = {0x00,0x00,0x00,0x00,0x00,0x06,0x06}; return g[row]; }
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
    rect(s->x, s->y, s->w, s->h, COL_BG);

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

    if (s->type == TYPE_CREATURE && s->exhausted) {
        int tx = s->x;
        int ty = s->y + 5;
        int tw = s->w;
        int th = s->h - 10;
        if (th < 12) th = 12;
        rect(tx, ty, tw, th, COL_TEXT_DIM);
        box(tx, ty, tw, th, 1, COL_PANEL);
        rect(tx + 2, ty + 2, tw - 10, th - 4, s->art);
        rect(tx + tw - 7, ty + 2, 5, th - 4, type_col(s->type));
        draw_char(tx + 3, ty + (th >> 1) - 3, 'Z', COL_TEXT_WHITE);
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
        draw_int(s->x + s->w - 8, s->y + s->h - 8, s->hp, COL_GREEN_VIB);
    }

    if (s->keywords & KW_SHIELD)      rect(s->x + s->w - 4, s->y + 2, 3, 3, COL_ELEC_BLUE);
    else if (s->keywords & KW_RUSH)   rect(s->x + s->w - 4, s->y + 2, 3, 3, COL_ORANGE_BRT);
    else if (s->keywords & KW_DIRECT) rect(s->x + s->w - 4, s->y + 2, 3, 3, COL_GREEN_VIB);
}

static void clear_halo(const Slot *s) {
    box(s->x - 2, s->y - 2, s->w + 4, s->h + 4, 2, COL_BG);
}

static void draw_halos(const Slot *slots, int cursor, int sel) {
    if (sel >= 0 && sel < TOTAL_SLOTS) {
        box(slots[sel].x - 1, slots[sel].y - 1, slots[sel].w + 2, slots[sel].h + 2, 1, COL_GREEN_VIB);
    }
    box(slots[cursor].x - 2, slots[cursor].y - 2, slots[cursor].w + 4, slots[cursor].h + 4, 2, COL_GOLD_CURSOR);
}

static void draw_left_window(const Slot *s, const DuelState *ds, int sel) {
    rect(4, 6, 50, 112, COL_PANEL);
    box(4, 6, 50, 112, 2, COL_ELEC_BLUE);

    if (!s->occupied || s->face_down) {
        rect(11, 10, 36, 40, COL_PURPLE_DARK);
        box(13, 12, 32, 36, 1, COL_PURPLE_90S);
        draw_text(16, 26, s->face_down ? "TRAP" : "OPEN", COL_TEXT_DIM);
    } else {
        rect(11, 10, 36, 40, s->frame);
        rect(14, 13, 30, 22, s->art);
        rect(18, 16, 22, 16, s->accent);
        rect(14, 36, 30, 11, type_col(s->type));
        draw_text(16, 38, "C:", COL_TEXT_WHITE);
        draw_int(28, 38, s->cost, COL_TEXT_WHITE);
    }

    rect(7, 53, 44, 10, COL_BG);
    if (s->occupied && !s->face_down && s->type == TYPE_CREATURE) {
        draw_char(8, 55, 'A', COL_ORANGE_BRT);
        draw_int(14, 55, s->atk, COL_TEXT_WHITE);
        draw_char(29, 55, 'H', COL_GREEN_VIB);
        draw_int(35, 55, s->hp, COL_TEXT_WHITE);
    } else {
        draw_text(9, 55, "A:- H:-", COL_TEXT_DIM);
    }

    rect(7, 66, 44, 10, COL_BG);
    draw_char(8, 68, 'M', COL_ELEC_BLUE);
    draw_int(14, 68, ds->mana, COL_ELEC_BLUE);
    draw_char(26, 68, '/', COL_TEXT_DIM);
    draw_int(32, 68, ds->max_mana, COL_TEXT_WHITE);

    rect(7, 79, 44, 10, COL_BG);
    draw_char(8, 81, 'P', COL_GREEN_VIB);
    draw_int(14, 81, ds->player_life, COL_TEXT_WHITE);
    draw_char(29, 81, 'O', COL_ORANGE_BRT);
    draw_int(35, 81, ds->opp_life, COL_TEXT_WHITE);

    rect(7, 92, 44, 10, COL_BG);
    draw_char(8, 94, 'T', COL_PURPLE_90S);
    draw_int(14, 94, ds->turn, COL_TEXT_WHITE);
    draw_char(29, 94, 'D', COL_GOLD_CURSOR);
    draw_int(35, 94, ds->deck_rem, COL_TEXT_WHITE);

    rect(7, 105, 44, 9, (sel >= 0) ? COL_GREEN_VIB : COL_PURPLE_DARK);
    draw_text(10, 106, (sel >= 0) ? "TGT" : (s->exhausted ? "TAP" : "RDY"), COL_TEXT_WHITE);
}

static void draw_title_popup(void) {
    fill_screen(COL_BG);
    box(6, 6, 228, 148, 2, COL_ELEC_BLUE);
    rect(28, 34, 184, 92, COL_PANEL);
    box(28, 34, 184, 92, 2, COL_PURPLE_90S);
    rect(36, 42, 168, 20, COL_PURPLE_DARK);
    draw_text(60, 48, "COZMIC COLLECTIONS", COL_GOLD_CURSOR);
    draw_text(66, 74, "DUEL READY!", COL_GREEN_VIB);
    draw_text(54, 96, "PRESS START", COL_ELEC_BLUE);
}

static void draw_coinflip_frame(void) {
    fill_screen(COL_BG);
    box(6, 6, 228, 148, 2, COL_PURPLE_90S);
    rect(34, 28, 172, 104, COL_PANEL);
    box(34, 28, 172, 104, 2, COL_ELEC_BLUE);
    draw_text(78, 38, "COIN FLIP", COL_GOLD_CURSOR);
}

static void draw_coinflip_dynamic(const DuelState *ds) {
    uint16_t coin_c = (ds->coin_step < 6) ?
        ((ds->coin_step & 1) ? COL_ELEC_BLUE : COL_ORANGE_BRT) :
        (ds->coin_heads ? COL_GREEN_VIB : COL_ORANGE_BRT);

    rect(96, 54, 48, 32, coin_c);
    box(96, 54, 48, 32, 2, COL_FRAME_LIGHT);

    rect(46, 92, 148, 30, COL_PANEL);
    if (ds->coin_step < 6) {
        draw_text(90, 66, "FLIPPING", COL_TEXT_WHITE);
        draw_text(52, 108, "A OR START:STOP", COL_TEXT_DIM);
    } else {
        draw_text(102, 66, ds->coin_heads ? "HEADS" : "TAILS", COL_TEXT_WHITE);
        draw_text(54, 94, ds->coin_heads ? "YOU GO FIRST!" : "OPP GOES FIRST",
                  ds->coin_heads ? COL_GREEN_VIB : COL_ORANGE_BRT);
        draw_text(54, 112, "PRESS A / START", COL_ELEC_BLUE);
    }
}

static void draw_enemy_bubble(int dots) {
    rect(96, 12, 48, 22, COL_TEXT_WHITE);
    box(96, 12, 48, 22, 1, COL_ELEC_BLUE);
    rect(104, 34, 6, 4, COL_TEXT_WHITE);
    rect(100, 39, 4, 3, COL_TEXT_WHITE);

    const char *s = (dots == 1) ? "." : (dots == 2) ? ".." : "...";
    draw_text(110, 19, s, COL_BG);
}

static void draw_details(const Slot *s) {
    fill_screen(COL_BG);
    box(4, 4, 232, 152, 2, COL_ELEC_BLUE);

    rect(14, 14, 72, 96, s->occupied ? s->frame : COL_PURPLE_DARK);
    if (s->occupied && !s->face_down) {
        rect(18, 18, 64, 62, s->art);
        rect(26, 26, 48, 46, s->accent);
        rect(18, 84, 64, 22, type_col(s->type));
    }

    rect(96, 14, 130, 132, COL_PANEL);
    box(96, 14, 130, 132, 2, COL_PURPLE_90S);

    draw_text(104, 22, "CARD INFO", COL_GOLD_CURSOR);
    draw_text(104, 36, "COST:", COL_ELEC_BLUE);
    draw_int(138, 36, s->cost, COL_TEXT_WHITE);

    draw_text(104, 50, "ATK:", COL_ORANGE_BRT);
    draw_int(132, 50, s->atk, COL_TEXT_WHITE);
    draw_text(156, 50, "HP:", COL_GREEN_VIB);
    draw_int(178, 50, s->hp, COL_TEXT_WHITE);

    draw_text(104, 66, "KW:", COL_PURPLE_90S);
    if (s->keywords & KW_RUSH)   draw_text(126, 66, "RUSH", COL_ORANGE_BRT);
    if (s->keywords & KW_SHIELD) draw_text(156, 66, "SHD", COL_ELEC_BLUE);
    if (s->keywords & KW_DIRECT) draw_text(180, 66, "DIR", COL_GREEN_VIB);

    rect(104, 82, 114, 36, COL_BG);
    draw_text(108, 88, (s->type == TYPE_CREATURE) ? "CREATURE UNIT" :
                       (s->type == TYPE_SPELL)    ? "SPELL EFFECT" :
                       (s->type == TYPE_TRAP)     ? "SET TRAP" : "CARD", COL_TEXT_WHITE);
    draw_text(108, 102, "R:ART  B:BACK", COL_TEXT_DIM);
    draw_text(14, 120, "L/B:BACK", COL_TEXT_WHITE);
    draw_text(14, 132, "R:FULLART", COL_ELEC_BLUE);
}

static void draw_fullart(const Slot *s) {
    fill_screen(COL_BG);
    box(4, 4, 232, 152, 2, COL_PURPLE_90S);
    if (!s->occupied || s->face_down) {
        rect(69, 12, 102, 136, COL_PURPLE_DARK);
        box(77, 20, 86, 120, 2, COL_PURPLE_90S);
        draw_text(86, 74, "HIDDEN", COL_TEXT_WHITE);
        return;
    }
    rect(69, 12, 102, 136, s->frame);
    rect(75, 18, 90, 124, s->art);
    rect(87, 32, 66, 96, s->accent);
    rect(99, 48, 42, 64, type_col(s->type));
    draw_text(10, 14, "L:INFO", COL_ELEC_BLUE);
    draw_text(182, 14, "B/R:RET", COL_TEXT_WHITE);
}

static void draw_pause(const DuelState *ds) {
    rect(56, 36, 128, 88, COL_PANEL);
    box(56, 36, 128, 88, 2, COL_GOLD_CURSOR);
    draw_text(72, 46, "PAUSE MENU", COL_GOLD_CURSOR);
    draw_text(66, 62, "TURN:", COL_ELEC_BLUE);
    draw_int(102, 62, ds->turn, COL_TEXT_WHITE);
    draw_text(66, 76, "START:NEW DUEL", COL_GREEN_VIB);
    draw_text(66, 90, "B/START:RESUME", COL_TEXT_WHITE);
}

static void draw_gameover(const DuelState *ds) {
    rect(52, 42, 136, 76, COL_PANEL);
    box(52, 42, 136, 76, 2, (ds->status == 1) ? COL_GREEN_VIB : COL_ORANGE_BRT);
    draw_text(74, 56, (ds->status == 1) ? "VICTORY!" : "DEFEAT!",
              (ds->status == 1) ? COL_GREEN_VIB : COL_ORANGE_BRT);
    draw_text(64, 74, "TURN:", COL_ELEC_BLUE);
    draw_int(98, 74, ds->turn, COL_TEXT_WHITE);
    draw_text(64, 92, "START:REMATCH", COL_TEXT_WHITE);
}

static void draw_board(const Slot *slots, const DuelState *ds, int cursor, int sel) {
    fill_screen(COL_BG);
    box(2, 2, SCREEN_W - 4, SCREEN_H - 4, 2, COL_ELEC_BLUE);
    rect(58, 60, 178, 2, COL_PURPLE_90S);
    rect(58, 121, 178, 2, COL_ELEC_BLUE);

    box(210, 8, 24, 20, 1, COL_PURPLE_90S);
    rect(212, 10, 20, 16, COL_PURPLE_DARK);
    draw_int(214, 15, ds->opp_deck_rem, COL_TEXT_WHITE);
    box(210, 32, 24, 20, 1, COL_TEXT_DIM);

    box(210, 68, 24, 20, 1, COL_ELEC_BLUE);
    rect(212, 70, 20, 16, COL_PANEL);
    draw_int(214, 75, ds->deck_rem, COL_TEXT_WHITE);
    box(210, 92, 24, 20, 1, COL_TEXT_DIM);

    for (int i = 0; i < TOTAL_SLOTS; i++) draw_slot(&slots[i]);
    draw_left_window(&slots[cursor], ds, sel);
    draw_halos(slots, cursor, sel);
}

static int opp_has_creatures(const Slot *slots) {
    for (int i = 3; i <= 7; i++) {
        if (slots[i].occupied && slots[i].hp > 0) return 1;
    }
    return 0;
}

static int auto_target_for_selection(const Slot *slots, int sel_idx) {
    const Slot *s = &slots[sel_idx];

    if (sel_idx >= 16) {
        if (s->type == TYPE_TRAP) {
            int order[3] = { 14, 13, 15 };
            for (int k = 0; k < 3; k++) {
                if (!slots[order[k]].occupied) return order[k];
            }
            return 14;
        }
        if (s->type == TYPE_SPELL) {
            for (int i = 3; i <= 7; i++) {
                if (slots[i].occupied && slots[i].type == TYPE_CREATURE) return i;
            }
            for (int i = 8; i <= 12; i++) {
                if (slots[i].occupied && slots[i].type == TYPE_CREATURE) return i;
            }
            return 5;
        }
        int best = -1, best_d = 99;
        for (int i = 8; i <= 12; i++) {
            if (!slots[i].occupied) {
                int d = abs_diff(i, 10);
                if (d < best_d) { best_d = d; best = i; }
            }
        }
        return (best != -1) ? best : 10;
    }

    if (sel_idx >= 8 && sel_idx <= 12) {
        if (!opp_has_creatures(slots) || (s->keywords & KW_DIRECT)) return 1;
        int best = -1, best_d = 99;
        for (int i = 3; i <= 7; i++) {
            if (slots[i].occupied && slots[i].hp > 0) {
                int d = abs_diff(i, 5);
                if (d < best_d) { best_d = d; best = i; }
            }
        }
        return (best != -1) ? best : 1;
    }

    return sel_idx;
}

static void resolve_attack(Slot *slots, DuelState *ds, int atk_idx, int def_idx) {
    Slot *att = &slots[atk_idx];
    if (!att->occupied || att->type != TYPE_CREATURE || att->exhausted) return;

    if (def_idx >= 3 && def_idx <= 7 && slots[def_idx].occupied && slots[def_idx].hp > 0) {
        Slot *def = &slots[def_idx];
        if (def->keywords & KW_SHIELD) def->keywords &= (uint8_t)~KW_SHIELD;
        else def->hp = (def->hp > att->atk) ? (uint8_t)(def->hp - att->atk) : 0;

        if (att->keywords & KW_SHIELD) att->keywords &= (uint8_t)~KW_SHIELD;
        else att->hp = (att->hp > def->atk) ? (uint8_t)(att->hp - def->atk) : 0;

        if (def->hp == 0) clear_slot_data(def);
        if (att->hp == 0) clear_slot_data(att);
        else att->exhausted = 1;
    } else if (!opp_has_creatures(slots) || (att->keywords & KW_DIRECT)) {
        ds->opp_life -= att->atk;
        if (ds->opp_life <= 0) { ds->opp_life = 0; ds->status = 1; }
        att->exhausted = 1;
    }
}

static void draw_one_card(Slot *slots, DuelState *ds, const DeckCard *deck) {
    int open_hand = -1;
    for (int h = 16; h <= 22; h++) {
        if (!slots[h].occupied) { open_hand = h; break; }
    }
    if (ds->deck_rem <= 0) {
        ds->status = 2;
        return;
    }
    ds->deck_rem--;
    if (open_hand != -1) {
        uint32_t idx = mod10_u32((uint32_t)ds->deck_rem);
        const DeckCard *dc = &deck[idx];
        slots[open_hand].occupied = 1;
        slots[open_hand].face_down = 0;
        slots[open_hand].type = dc->type;
        slots[open_hand].cost = dc->cost;
        slots[open_hand].atk = dc->atk;
        slots[open_hand].hp = dc->hp;
        slots[open_hand].keywords = dc->keywords;
        slots[open_hand].exhausted = 0;
        slots[open_hand].art = dc->art;
        slots[open_hand].accent = dc->accent;
        slots[open_hand].frame = COL_FRAME_LIGHT;
    }
}

/* Summon up to 1 opponent creature per turn if open slot & opp_mana allow */
static void enemy_try_summon(Slot *slots, DuelState *ds, const DeckCard *deck) {
    if (ds->opp_deck_rem <= 0) return;

    int open_slot = -1;
    int order[5] = { 5, 4, 6, 3, 7 };
    for (int k = 0; k < 5; k++) {
        if (!slots[order[k]].occupied) { open_slot = order[k]; break; }
    }
    if (open_slot == -1) return;

    const DeckCard *dc = &deck[mod10_u32((uint32_t)(ds->turn + ds->opp_deck_rem))];
    int cost = (dc->cost > 4) ? 4 : (int)dc->cost;
    if (ds->opp_mana >= cost) {
        ds->opp_mana -= cost;
        ds->opp_deck_rem--;
        slots[open_slot].occupied = 1;
        slots[open_slot].face_down = 0;
        slots[open_slot].type = TYPE_CREATURE;
        slots[open_slot].cost = (uint8_t)cost;
        slots[open_slot].atk = (dc->atk < 2) ? 2 : dc->atk;
        slots[open_slot].hp = (dc->hp < 2) ? 2 : dc->hp;
        slots[open_slot].keywords = dc->keywords;
        /* Can attack if it has Rush and turn > 1 */
        slots[open_slot].exhausted = ((dc->keywords & KW_RUSH) && ds->turn > 1) ? 0 : 1;
        slots[open_slot].art = COL_PURPLE_90S;
        slots[open_slot].accent = COL_ORANGE_BRT;
        slots[open_slot].frame = COL_FRAME_LIGHT;
    }
}

/* Step one ready enemy creature attack and return target slot (-1 if none) */
static int enemy_step_one_attack(Slot *slots, DuelState *ds, int *out_att) {
    for (int e = 3; e <= 7; e++) {
        Slot *ec = &slots[e];
        if (!ec->occupied || ec->type != TYPE_CREATURE || ec->exhausted) continue;

        *out_att = e;
        int target = -1;
        for (int p = 8; p <= 12; p++) {
            if (slots[p].occupied && slots[p].hp > 0) { target = p; break; }
        }
        if (target != -1) {
            Slot *pc = &slots[target];
            if (pc->keywords & KW_SHIELD) pc->keywords &= (uint8_t)~KW_SHIELD;
            else pc->hp = (pc->hp > ec->atk) ? (uint8_t)(pc->hp - ec->atk) : 0;

            if (ec->keywords & KW_SHIELD) ec->keywords &= (uint8_t)~KW_SHIELD;
            else ec->hp = (ec->hp > pc->atk) ? (uint8_t)(ec->hp - pc->atk) : 0;

            if (pc->hp == 0) clear_slot_data(pc);
            if (ec->hp == 0) clear_slot_data(ec);
            else ec->exhausted = 1;
        } else {
            ds->player_life -= ec->atk;
            if (ds->player_life <= 0) { ds->player_life = 0; ds->status = 2; }
            ec->exhausted = 1;
        }
        return target;
    }
    *out_att = -1;
    return -1;
}

static void start_next_player_turn(Slot *slots, DuelState *ds, const DeckCard *deck) {
    ds->turn++;
    if (ds->max_mana < 10) ds->max_mana++;
    ds->mana = ds->max_mana;
    ds->opp_mana = (ds->turn < 10) ? ds->turn : 10;
    for (int i = 0; i < TOTAL_SLOTS; i++) slots[i].exhausted = 0;
    draw_one_card(slots, ds, deck);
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
    if (c <= 7) return (c == 3 || c == 4) ? 0 : (c == 5) ? 1 : 2;
    if (c <= 12) return c - 5;
    if (c <= 15) return 8 + (c - 13) * 2;
    return (c <= 18) ? 13 : (c <= 20) ? 14 : 15;
}

static int go_down(int c) {
    if (c <= 2) return (c == 0) ? 3 : (c == 1) ? 5 : 7;
    if (c <= 7) return c + 5;
    if (c <= 12) return (c <= 9) ? 13 : (c <= 11) ? 14 : 15;
    if (c <= 15) return (c == 13) ? 16 : (c == 14) ? 19 : 22;
    return c;
}

static void init_duel(Slot *slots, DuelState *ds, DeckCard *deck) {
    ds->player_life = 20;
    ds->opp_life = 20;
    ds->mana = 2;
    ds->max_mana = 2;
    ds->opp_mana = 2;
    ds->turn = 1;
    ds->deck_rem = 25;
    ds->opp_deck_rem = 25;
    ds->status = 0;
    ds->coin_heads = 1;
    ds->coin_step = 0;
    ds->coin_timer = 0;
    ds->e_phase = EPHASE_THINK;
    ds->e_timer = 0;
    ds->e_atk_slot = -1;

    for (uint32_t i = 0; i < DECK_SIZE; i++) {
        uint32_t m10 = mod10_u32(i);
        uint8_t t = (m10 == 4u || m10 == 9u) ? TYPE_TRAP : (m10 == 5u || m10 == 8u) ? TYPE_SPELL : TYPE_CREATURE;
        uint8_t kw = (m10 == 0u || m10 == 5u) ? KW_RUSH : (m10 == 2u || m10 == 7u) ? KW_SHIELD : (m10 == 4u) ? KW_DIRECT : KW_NONE;
        deck[i] = (DeckCard){
            t, (uint8_t)(1u + (m10 & 3u)), (uint8_t)(2u + (m10 & 3u)), (uint8_t)(2u + ((m10 + 1u) & 3u)), kw,
            (i & 1u) ? COL_ELEC_BLUE : COL_PURPLE_90S,
            (m10 & 1u) ? COL_ORANGE_BRT : COL_GREEN_VIB
        };
    }

    for (int i = 0; i < TOTAL_SLOTS; i++) clear_slot_data(&slots[i]);

    for (int i = 0; i < 3; i++)
        slots[i] = (Slot){ 90 + i * 32, 6, 26, 20, 0, (uint8_t)(i == 1), 1, TYPE_TRAP, 2, 0, 0, KW_NONE, 0, COL_PURPLE_90S, COL_ORANGE_BRT, COL_FRAME_LIGHT };
    for (int i = 0; i < 5; i++)
        slots[3 + i] = (Slot){ 60 + i * 29, 30, 25, 26, 1, (uint8_t)(i >= 1 && i <= 3), 0, TYPE_CREATURE, (uint8_t)(2 + (i & 1)), (uint8_t)(2 + (i & 1)), (uint8_t)(2 + ((i + 1) & 1)), (i == 2) ? KW_SHIELD : KW_NONE, 0, COL_PURPLE_90S, COL_ORANGE_BRT, COL_FRAME_LIGHT };
    for (int i = 0; i < 5; i++)
        slots[8 + i] = (Slot){ 60 + i * 29, 66, 25, 26, 2, (uint8_t)(i == 1 || i == 3), 0, TYPE_CREATURE, (uint8_t)(1 + (i & 1)), (uint8_t)(3 + (i & 1)), 3, (i == 1) ? KW_RUSH : KW_DIRECT, 0, COL_ELEC_BLUE, COL_GREEN_VIB, COL_FRAME_LIGHT };
    for (int i = 0; i < 3; i++)
        slots[13 + i] = (Slot){ 90 + i * 32, 96, 26, 20, 3, (uint8_t)(i == 0), 1, TYPE_TRAP, 2, 0, 0, KW_NONE, 0, COL_PURPLE_90S, COL_ELEC_BLUE, COL_FRAME_LIGHT };

    for (int i = 0; i < 7; i++) {
        const DeckCard *dc = &deck[i];
        slots[16 + i] = (Slot){
            10 + i * 31, 126, 27, 29, 4, 1, 0, dc->type, dc->cost, dc->atk, dc->hp, dc->keywords, 0,
            dc->art, dc->accent, COL_FRAME_LIGHT
        };
    }
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    DuelState ds;
    DeckCard deck[DECK_SIZE];
    Slot slots[TOTAL_SLOTS];
    init_duel(slots, &ds, deck);

    int cursor = 19, prev_c = 19, sel = -1, mode = VIEW_TITLE;
    int saved_c = 19, saved_s = -1;
    uint16_t prev = 0;
    uint32_t rng = 0x5A39B12Du;
    int need_full = 1, need_halo = 0, need_preview = 0;

    draw_title_popup();

    while (1) {
        while (REG_VCOUNT >= 160) {}
        while (REG_VCOUNT < 160) {}

        rng ^= rng << 13;
        rng ^= rng >> 17;
        rng ^= rng << 5;

        uint16_t keys = (uint16_t)(~REG_KEYINPUT);
        uint16_t hit = (uint16_t)(keys & ~prev);
        prev = keys;

        if (mode == VIEW_TITLE) {
            if (hit & KEY_START) {
                ds.coin_step = 0;
                ds.coin_timer = 0;
                ds.coin_heads = (int)(rng & 1u);
                mode = VIEW_COINFLIP;
                draw_coinflip_frame();
                draw_coinflip_dynamic(&ds);
            }
            continue;
        }

        if (mode == VIEW_COINFLIP) {
            if (ds.coin_step < 6) {
                if (hit & (KEY_A | KEY_START)) {
                    ds.coin_step = 6;
                    ds.coin_heads = (int)(rng & 1u);
                    draw_coinflip_dynamic(&ds);
                } else {
                    ds.coin_timer++;
                    if (ds.coin_timer >= 10) {
                        ds.coin_timer = 0;
                        ds.coin_step++;
                        ds.coin_heads = (int)(rng & 1u);
                        draw_coinflip_dynamic(&ds);
                    }
                }
            } else if (hit & (KEY_A | KEY_START)) {
                if (!ds.coin_heads) {
                    draw_board(slots, &ds, cursor, sel);
                    ds.e_phase = EPHASE_THINK;
                    ds.e_timer = 75;
                    draw_enemy_bubble(1);
                    mode = VIEW_ENEMYTURN;
                } else {
                    mode = VIEW_BOARD;
                    need_full = 1;
                }
            }
            continue;
        }

        if (mode == VIEW_ENEMYTURN) {
            ds.e_timer--;
            if (ds.e_phase == EPHASE_THINK) {
                if (ds.e_timer == 50)      draw_enemy_bubble(2);
                else if (ds.e_timer == 25) draw_enemy_bubble(3);
                else if (ds.e_timer <= 0) {
                    draw_board(slots, &ds, cursor, sel);
                    enemy_try_summon(slots, &ds, deck);
                    for (int i = 0; i < TOTAL_SLOTS; i++) draw_slot(&slots[i]);
                    draw_left_window(&slots[cursor], &ds, sel);
                    ds.e_phase = EPHASE_ATTACK;
                    ds.e_timer = 45;
                }
            } else if (ds.e_phase == EPHASE_ATTACK) {
                if (ds.e_timer <= 0) {
                    int att_i = -1;
                    int def_i = enemy_step_one_attack(slots, &ds, &att_i);
                    if (att_i != -1) {
                        for (int i = 0; i < TOTAL_SLOTS; i++) draw_slot(&slots[i]);
                        box(slots[att_i].x - 2, slots[att_i].y - 2, slots[att_i].w + 4, slots[att_i].h + 4, 2, COL_ORANGE_BRT);
                        if (def_i >= 0) {
                            box(slots[def_i].x - 2, slots[def_i].y - 2, slots[def_i].w + 4, slots[def_i].h + 4, 2, COL_ELEC_BLUE);
                        }
                        draw_left_window(&slots[cursor], &ds, sel);
                        if (ds.status != 0) {
                            mode = VIEW_GAMEOVER;
                            draw_gameover(&ds);
                            continue;
                        }
                        ds.e_timer = 45;
                    } else {
                        ds.e_phase = EPHASE_END;
                        ds.e_timer = 20;
                    }
                }
            } else if (ds.e_phase == EPHASE_END && ds.e_timer <= 0) {
                start_next_player_turn(slots, &ds, deck);
                if (ds.status != 0) {
                    mode = VIEW_GAMEOVER;
                    draw_gameover(&ds);
                } else {
                    mode = VIEW_BOARD;
                    need_full = 1;
                }
            }
            continue;
        }

        if (ds.status != 0 && mode != VIEW_GAMEOVER) {
            mode = VIEW_GAMEOVER;
            draw_gameover(&ds);
            continue;
        }

        if (mode == VIEW_GAMEOVER) {
            if (hit & (KEY_START | KEY_A)) {
                init_duel(slots, &ds, deck);
                cursor = 19; prev_c = 19; sel = -1;
                mode = VIEW_COINFLIP;
                draw_coinflip_frame();
                draw_coinflip_dynamic(&ds);
            }
            continue;
        }

        if (mode == VIEW_BOARD) {
            int lo, hi, next = cursor;
            get_bounds(cursor, &lo, &hi);
            if ((hit & KEY_LEFT) && cursor > lo) next = cursor - 1;
            else if ((hit & KEY_RIGHT) && cursor < hi) next = cursor + 1;
            else if (hit & KEY_UP) next = go_up(cursor);
            else if (hit & KEY_DOWN) next = go_down(cursor);

            if (next != cursor) {
                cursor = next;
                need_halo = 1;
                need_preview = 1;
            }
            if (hit & KEY_SELECT) {
                sel = -1;
                ds.e_phase = EPHASE_THINK;
                ds.e_timer = 75;
                draw_enemy_bubble(1);
                mode = VIEW_ENEMYTURN;
                continue;
            }
            if (hit & KEY_A) {
                if (sel == -1) {
                    Slot *cs = &slots[cursor];
                    if (cs->occupied && !cs->face_down && cs->row != 0 && cs->row != 1) {
                        if (cs->type == TYPE_CREATURE && cs->row == 2 && cs->exhausted) {
                            need_preview = 1;
                        } else {
                            sel = cursor;
                            cursor = auto_target_for_selection(slots, sel);
                            need_halo = 1;
                            need_preview = 1;
                        }
                    }
                } else if (sel == cursor) {
                    sel = -1;
                    need_halo = 1;
                    need_preview = 1;
                } else {
                    int ret_cursor = sel;
                    Slot *src = &slots[sel], *dst = &slots[cursor];
                    if (sel >= 16 && ds.mana >= src->cost) {
                        if (src->type == TYPE_SPELL && (dst->row == 1 || dst->row == 2)) {
                            ds.mana -= src->cost;
                            if (dst->occupied && dst->type == TYPE_CREATURE) {
                                if (dst->row == 2) dst->atk += 1;
                                else {
                                    dst->hp = (dst->hp > 1) ? (uint8_t)(dst->hp - 1) : 0;
                                    if (dst->hp == 0) clear_slot_data(dst);
                                }
                            }
                            clear_slot_data(src);
                            draw_slot(src); draw_slot(dst);
                            sel = -1;
                            cursor = ret_cursor;
                            need_halo = 1; need_preview = 1;
                        } else if (!dst->occupied && ((src->type == TYPE_CREATURE && dst->row == 2) ||
                                                        (src->type == TYPE_TRAP && dst->row == 3))) {
                            ds.mana -= src->cost;
                            dst->occupied = 1;
                            dst->face_down = (src->type == TYPE_TRAP) ? 1 : 0;
                            dst->type = src->type; dst->cost = src->cost;
                            dst->atk = src->atk; dst->hp = src->hp;
                            dst->keywords = src->keywords;
                            dst->exhausted = (src->keywords & KW_RUSH) ? 0 : 1;
                            dst->art = src->art; dst->accent = src->accent; dst->frame = src->frame;
                            clear_slot_data(src);
                            draw_slot(src); draw_slot(dst);
                            sel = -1;
                            cursor = ret_cursor;
                            need_halo = 1; need_preview = 1;
                        } else {
                            sel = -1;
                            cursor = ret_cursor;
                            need_halo = 1; need_preview = 1;
                        }
                    } else if (sel >= 8 && sel <= 12 && (dst->row == 1 || dst->row == 0)) {
                        resolve_attack(slots, &ds, sel, cursor);
                        draw_slot(src); draw_slot(dst);
                        sel = -1;
                        cursor = ret_cursor;
                        need_halo = 1; need_preview = 1;
                    } else {
                        sel = -1;
                        cursor = ret_cursor;
                        need_halo = 1; need_preview = 1;
                    }
                }
            } else if ((hit & KEY_B) && sel != -1) {
                cursor = sel;
                sel = -1;
                need_halo = 1; need_preview = 1;
            } else if (hit & KEY_L) {
                saved_c = cursor; saved_s = sel; mode = VIEW_DETAILS; draw_details(&slots[cursor]);
            } else if (hit & KEY_R) {
                saved_c = cursor; saved_s = sel; mode = VIEW_FULLART; draw_fullart(&slots[cursor]);
            } else if (hit & KEY_START) {
                saved_c = cursor; saved_s = sel; mode = VIEW_PAUSE; draw_pause(&ds);
            }
        } else if (mode == VIEW_DETAILS) {
            if (hit & KEY_R) {
                mode = VIEW_FULLART; draw_fullart(&slots[cursor]);
            } else if (hit & (KEY_B | KEY_L)) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; need_full = 1;
            }
        } else if (mode == VIEW_FULLART) {
            if (hit & KEY_L) {
                mode = VIEW_DETAILS; draw_details(&slots[cursor]);
            } else if (hit & (KEY_B | KEY_R)) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; need_full = 1;
            }
        } else if (mode == VIEW_PAUSE) {
            if (hit & KEY_START) {
                init_duel(slots, &ds, deck);
                cursor = 19; prev_c = 19; sel = -1;
                mode = VIEW_COINFLIP;
                draw_coinflip_frame();
                draw_coinflip_dynamic(&ds);
            } else if (hit & KEY_B) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; need_full = 1;
            }
        }

        if (mode == VIEW_BOARD) {
            if (need_full) {
                draw_board(slots, &ds, cursor, sel);
                prev_c = cursor;
                need_full = need_halo = need_preview = 0;
            } else {
                if (need_halo) {
                    clear_halo(&slots[prev_c]); draw_slot(&slots[prev_c]);
                    draw_halos(slots, cursor, sel);
                    prev_c = cursor;
                    need_halo = 0;
                }
                if (need_preview) {
                    draw_left_window(&slots[cursor], &ds, sel);
                    need_preview = 0;
                }
            }
        }
    }
}
