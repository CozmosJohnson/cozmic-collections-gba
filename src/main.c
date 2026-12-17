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

#define VIEW_BOARD       0
#define VIEW_DETAILS     1
#define VIEW_FULLART     2
#define VIEW_PAUSE       3

typedef struct {
    int x, y, w, h;
    uint8_t row, occupied, face_down, type, cost, atk, hp, keywords, exhausted;
    uint16_t art, accent, frame;
} Slot;

typedef struct {
    int player_life, opp_life;
    int mana, max_mana, turn;
} DuelState;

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

static uint16_t type_col(uint8_t t) {
    if (t == TYPE_CREATURE) return rgb15(31, 16, 4);
    if (t == TYPE_SPELL)    return rgb15(6, 22, 31);
    if (t == TYPE_GEAR)     return rgb15(10, 28, 16);
    if (t == TYPE_TRAP)     return rgb15(24, 10, 30);
    return rgb15(8, 9, 16);
}

static void clear_slot_data(Slot *s) {
    s->occupied = 0; s->face_down = 0; s->type = TYPE_EMPTY;
    s->cost = 0; s->atk = 0; s->hp = 0; s->keywords = KW_NONE; s->exhausted = 0;
}

static void draw_slot(const Slot *s) {
    if (!s->occupied) {
        uint16_t e_bg = (s->row == 0 || s->row == 3) ? rgb15(8, 5, 14) : rgb15(5, 8, 16);
        uint16_t e_bd = (s->row == 0 || s->row == 3) ? rgb16(16, 9, 24) : rgb15(10, 16, 26);
        rect(s->x, s->y, s->w, s->h, e_bg);
        box(s->x, s->y, s->w, s->h, 1, e_bd);
        return;
    }
    if (s->face_down) {
        rect(s->x, s->y, s->w, s->h, rgb15(16, 10, 26));
        box(s->x + 3, s->y + 3, s->w - 6, s->h - 6, 1, rgb15(26, 16, 31));
        return;
    }
    int ah = (s->h - 10 > 4) ? (s->h - 10) : 4;
    rect(s->x, s->y, s->w, s->h, s->frame);
    rect(s->x + 2, s->y + 2, s->w - 4, ah, s->art);
    if (s->w > 8 && ah > 6) rect(s->x + 4, s->y + 4, s->w - 8, ah - 4, s->accent);
    rect(s->x + 2, s->y + s->h - 6, s->w - 4, 4, type_col(s->type));

    /* Dim top-left corner if creature already acted this turn */
    if (s->type == TYPE_CREATURE && s->exhausted) {
        rect(s->x + 2, s->y + 2, 4, 4, rgb15(10, 10, 14));
    }
    if (s->keywords & KW_SHIELD)      rect(s->x + s->w - 4, s->y + 1, 3, 3, rgb15(8, 28, 31));
    else if (s->keywords & KW_RUSH)   rect(s->x + s->w - 4, s->y + 1, 3, 3, rgb15(31, 10, 8));
    else if (s->keywords & KW_DIRECT) rect(s->x + s->w - 4, s->y + 1, 3, 3, rgb15(31, 26, 6));
}

static void clear_halo(const Slot *s, uint16_t bg) {
    box(s->x - 2, s->y - 2, s->w + 4, s->h + 4, 2, bg);
}

static void draw_halos(const Slot *slots, int cursor, int sel) {
    if (sel >= 0 && sel < TOTAL_SLOTS) {
        box(slots[sel].x - 1, slots[sel].y - 1, slots[sel].w + 2, slots[sel].h + 2, 1, rgb15(8, 31, 16));
    }
    box(slots[cursor].x - 2, slots[cursor].y - 2, slots[cursor].w + 4, slots[cursor].h + 4, 2, rgb15(31, 26, 6));
}

static void draw_left_window(const Slot *s, const DuelState *ds, int sel) {
    rect(4, 6, 50, 112, rgb15(5, 6, 13));
    box(4, 6, 50, 112, 2, rgb15(10, 22, 31));

    if (!s->occupied || s->face_down) {
        rect(11, 12, 36, 48, rgb15(14, 10, 24));
        box(14, 15, 30, 42, 1, rgb15(24, 16, 31));
    } else {
        rect(11, 12, 36, 48, s->frame);
        rect(14, 15, 30, 30, s->art);
        rect(18, 19, 22, 22, s->accent);
        rect(14, 47, 30, 10, type_col(s->type));
    }

    for (int i = 0; i < 6; i++) {
        uint16_t c = (s->occupied && !s->face_down && i < s->cost) ? rgb15(8, 22, 31) : rgb15(8, 9, 15);
        rect(10 + i * 6, 64, 4, 5, c);
    }

    rect(10, 72, 38, 6, rgb15(10, 6, 10));
    rect(10, 80, 38, 6, rgb15(6, 12, 8));
    if (s->occupied && !s->face_down && s->type == TYPE_CREATURE) {
        rect(10, 72, (s->atk * 5 > 38) ? 38 : (s->atk * 5), 6, rgb15(31, 14, 4));
        rect(10, 80, (s->hp * 5 > 38) ? 38 : (s->hp * 5), 6, rgb15(10, 30, 14));
    }

    int pl = (ds->player_life * 38) / 20; if (pl < 0) pl = 0; if (pl > 38) pl = 38;
    int ol = (ds->opp_life * 38) / 20;    if (ol < 0) ol = 0; if (ol > 38) ol = 38;
    int mn = (ds->mana * 38) / 10;        if (mn < 0) mn = 0; if (mn > 38) mn = 38;

    rect(10, 91, 38, 4, rgb15(10, 4, 6));
    rect(10, 91, ol, 4, rgb15(28, 8, 16));
    rect(10, 97, 38, 4, rgb15(10, 4, 6));
    rect(10, 97, pl, 4, rgb15(31, 8, 8));
    rect(10, 103, 38, 5, rgb15(6, 10, 18));
    rect(10, 103, mn, 5, rgb15(6, 24, 31));
    rect(10, 111, 38, 3, (ds->turn & 1) ? rgb15(10, 28, 31) : rgb15(31, 14, 6));
    rect(47, 9, 4, 4, (sel >= 0) ? rgb15(8, 31, 16) : rgb15(5, 6, 13));
}

static void draw_details(const Slot *s) {
    clear_bg(rgb15(3, 3, 9));
    box(4, 4, 232, 152, 2, rgb15(10, 22, 31));
    rect(14, 16, 72, 96, s->occupied ? s->frame : rgb15(14, 14, 22));
    if (s->occupied && !s->face_down) {
        rect(18, 20, 64, 62, s->art);
        rect(26, 28, 48, 46, s->accent);
        rect(18, 86, 64, 22, type_col(s->type));
    }
    rect(96, 16, 130, 128, rgb15(6, 7, 15));
    box(96, 16, 130, 128, 2, rgb15(14, 24, 31));
    rect(104, 24, 114, 14, type_col(s->type));
    for (int i = 0; i < 10; i++) {
        uint16_t c = (s->occupied && !s->face_down && i < s->cost) ? rgb15(8, 24, 31) : rgb15(10, 10, 18);
        rect(104 + i * 11, 44, 8, 8, c);
    }
    rect(104, 60, 52, 16, rgb15(28, 12, 6));
    rect(164, 60, 52, 16, rgb15(8, 26, 14));
    rect(104, 84, 34, 10, (s->keywords & KW_RUSH) ? rgb15(31, 10, 8) : rgb15(10, 10, 18));
    rect(142, 84, 34, 10, (s->keywords & KW_SHIELD) ? rgb15(8, 28, 31) : rgb15(10, 10, 18));
    rect(180, 84, 34, 10, (s->keywords & KW_DIRECT) ? rgb15(31, 26, 6) : rgb15(10, 10, 18));
    rect(104, 102, 114, 28, rgb15(10, 12, 22));
    rect(14, 122, 72, 8, rgb15(20, 22, 30));
    rect(14, 134, 72, 8, rgb15(8, 22, 31));
}

static void draw_fullart(const Slot *s) {
    clear_bg(rgb15(2, 2, 7));
    box(4, 4, 232, 152, 2, rgb15(18, 22, 31));
    if (!s->occupied || s->face_down) {
        rect(69, 12, 102, 136, rgb15(14, 10, 24));
        box(77, 20, 86, 120, 2, rgb15(26, 18, 31));
        return;
    }
    rect(69, 12, 102, 136, s->frame);
    rect(75, 18, 90, 124, s->art);
    rect(87, 32, 66, 96, s->accent);
    rect(99, 48, 42, 64, type_col(s->type));
}

static void draw_pause(void) {
    rect(64, 38, 112, 84, rgb15(6, 7, 16));
    box(64, 38, 112, 84, 2, rgb15(31, 24, 6));
    rect(78, 52, 84, 14, rgb15(10, 24, 31));
    rect(78, 72, 84, 14, rgb15(16, 10, 26));
    rect(78, 92, 84, 14, rgb15(26, 10, 12));
}

static void draw_board(const Slot *slots, const DuelState *ds, int cursor, int sel) {
    clear_bg(rgb15(3, 3, 9));
    box(2, 2, SCREEN_W - 4, SCREEN_H - 4, 2, rgb15(10, 22, 31));
    rect(58, 60, 178, 2, rgb15(16, 10, 28));
    rect(58, 121, 178, 2, rgb15(12, 16, 28));

    box(210, 8, 24, 20, 1, rgb15(16, 12, 26));
    rect(212, 10, 20, 16, rgb15(10, 8, 20));
    box(210, 32, 24, 20, 1, rgb15(18, 18, 24));
    box(210, 68, 24, 20, 1, rgb15(8, 22, 31));
    rect(212, 70, 20, 16, rgb15(4, 14, 26));
    box(210, 92, 24, 20, 1, rgb15(18, 18, 24));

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

static void resolve_attack(Slot *slots, DuelState *ds, int atk_idx, int def_idx) {
    Slot *att = &slots[atk_idx];
    if (!att->occupied || att->type != TYPE_CREATURE || att->exhausted) return;

    if (def_idx >= 3 && def_idx <= 7 && slots[def_idx].occupied && slots[def_idx].hp > 0) {
        Slot *def = &slots[def_idx];
        if (def->keywords & KW_SHIELD) {
            def->keywords &= (uint8_t)~KW_SHIELD;
        } else {
            def->hp = (def->hp > att->atk) ? (uint8_t)(def->hp - att->atk) : 0;
        }
        if (att->keywords & KW_SHIELD) {
            att->keywords &= (uint8_t)~KW_SHIELD;
        } else {
            att->hp = (att->hp > def->atk) ? (uint8_t)(att->hp - def->atk) : 0;
        }
        if (def->hp == 0) clear_slot_data(def);
        if (att->hp == 0) clear_slot_data(att);
        else att->exhausted = 1;
    } else if (!opp_has_creatures(slots) || (att->keywords & KW_DIRECT)) {
        ds->opp_life -= att->atk;
        if (ds->opp_life < 0) ds->opp_life = 0;
        att->exhausted = 1;
    }
}

static void run_enemy_turn(Slot *slots, DuelState *ds) {
    /* Ready enemy creatures attack available player creatures or direct life */
    for (int e = 3; e <= 7; e++) {
        Slot *ec = &slots[e];
        if (!ec->occupied || ec->type != TYPE_CREATURE || ec->exhausted) continue;

        int target = -1;
        for (int p = 8; p <= 12; p++) {
            if (slots[p].occupied && slots[p].hp > 0) {
                target = p;
                break;
            }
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
            if (ds->player_life < 0) ds->player_life = 0;
            ec->exhausted = 1;
        }
    }

    /* Advance to player's next turn and refresh ready flags + mana */
    ds->turn++;
    if (ds->max_mana < 10) ds->max_mana++;
    ds->mana = ds->max_mana;
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        slots[i].exhausted = 0;
    }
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

    const uint16_t bg = rgb15(3, 3, 9);
    const uint16_t fr = rgb15(24, 25, 30);
    DuelState ds = { 20, 20, 3, 3, 1 };
    Slot slots[TOTAL_SLOTS];

    for (int i = 0; i < 3; i++)
        slots[i] = (Slot){ 90 + i * 32, 6, 26, 20, 0, i == 1, 1, TYPE_TRAP, 2, 0, 0, KW_NONE, 0, rgb15(18, 8, 28), rgb15(28, 12, 31), fr };
    for (int i = 0; i < 5; i++)
        slots[3 + i] = (Slot){ 60 + i * 29, 30, 25, 26, 1, i >= 1 && i <= 3, 0, TYPE_CREATURE, 2 + i, 2 + (i % 2), 2 + (i % 2), (i == 2) ? KW_SHIELD : KW_NONE, 0, rgb15(16, 6, 20), rgb15(31, 10, 14), fr };
    for (int i = 0; i < 5; i++)
        slots[8 + i] = (Slot){ 60 + i * 29, 66, 25, 26, 2, i == 1 || i == 3, 0, TYPE_CREATURE, 1 + i, 3 + (i % 2), 3, (i == 1) ? KW_RUSH : KW_DIRECT, 0, rgb15(6, 18, 30), rgb15(10, 30, 22), fr };
    for (int i = 0; i < 3; i++)
        slots[13 + i] = (Slot){ 90 + i * 32, 96, 26, 20, 3, i == 0, 1, TYPE_TRAP, 2, 0, 0, KW_NONE, 0, rgb15(20, 8, 28), rgb15(28, 16, 31), fr };

    uint8_t h_types[7] = { TYPE_CREATURE, TYPE_SPELL, TYPE_CREATURE, TYPE_CREATURE, TYPE_TRAP, TYPE_CREATURE, TYPE_SPELL };
    for (int i = 0; i < 7; i++)
        slots[16 + i] = (Slot){ 10 + i * 31, 126, 27, 29, 4, 1, 0, h_types[i], 1 + (i % 3), 2 + (i % 3), 2 + ((i + 1) % 3), (i == 0) ? KW_RUSH : (i == 3) ? KW_SHIELD : (i == 5) ? KW_DIRECT : KW_NONE, 0, rgb15(8 + i * 3, 14 + (i % 3) * 6, 28 - (i % 4) * 4), rgb15(26, 24, 30), fr };

    int cursor = 19, prev_c = 19, sel = -1, mode = VIEW_BOARD;
    int saved_c = 19, saved_s = -1;
    uint16_t prev = 0;
    int need_full = 1, need_halo = 0, need_preview = 0;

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
                need_halo = 1;
                need_preview = 1;
            }
            if (hit & KEY_SELECT) {
                sel = -1;
                run_enemy_turn(slots, &ds);
                beep(1680);
                need_full = 1;
            }
            if (hit & KEY_A) {
                if (sel == -1) {
                    if (slots[cursor].occupied && !slots[cursor].face_down && slots[cursor].row != 0 && slots[cursor].row != 1) {
                        sel = cursor;
                        beep(1820);
                        need_halo = 1;
                        need_preview = 1;
                    }
                } else if (sel == cursor) {
                    sel = -1;
                    beep(1250);
                    need_halo = 1;
                    need_preview = 1;
                } else {
                    Slot *src = &slots[sel], *dst = &slots[cursor];
                    /* Play card from Hand (16..22) to open Player Creature (8..12) or Trap (13..15) */
                    if (sel >= 16 && !dst->occupied && ds.mana >= src->cost) {
                        if ((src->type == TYPE_CREATURE && dst->row == 2) ||
                            (src->type == TYPE_TRAP && dst->row == 3)) {
                            ds.mana -= src->cost;
                            uint8_t fd = (src->type == TYPE_TRAP) ? 1 : 0;
                            uint8_t ex = (src->keywords & KW_RUSH) ? 0 : 1;
                            dst->occupied = 1; dst->face_down = fd; dst->type = src->type;
                            dst->cost = src->cost; dst->atk = src->atk; dst->hp = src->hp;
                            dst->keywords = src->keywords; dst->exhausted = ex;
                            dst->art = src->art; dst->accent = src->accent; dst->frame = src->frame;
                            clear_slot_data(src);
                            sel = -1;
                            beep(1900);
                            need_full = 1;
                        }
                    } else if (sel >= 8 && sel <= 12 && (dst->row == 1 || dst->row == 0)) {
                        resolve_attack(slots, &ds, sel, cursor);
                        sel = -1;
                        beep(1480);
                        need_full = 1;
                    } else {
                        sel = -1;
                        beep(1250);
                        need_halo = 1;
                        need_preview = 1;
                    }
                }
            } else if ((hit & KEY_B) && sel != -1) {
                sel = -1; beep(1250); need_halo = 1; need_preview = 1;
            } else if (hit & KEY_L) {
                saved_c = cursor; saved_s = sel; mode = VIEW_DETAILS; beep(1750); draw_details(&slots[cursor]);
            } else if (hit & KEY_R) {
                saved_c = cursor; saved_s = sel; mode = VIEW_FULLART; beep(1750); draw_fullart(&slots[cursor]);
            } else if (hit & KEY_START) {
                saved_c = cursor; saved_s = sel; mode = VIEW_PAUSE; beep(1600); draw_pause();
            }
        } else if (mode == VIEW_DETAILS) {
            if (hit & KEY_R) {
                mode = VIEW_FULLART; beep(1750); draw_fullart(&slots[cursor]);
            } else if (hit & (KEY_B | KEY_L)) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; beep(1250); need_full = 1;
            }
        } else if (mode == VIEW_FULLART) {
            if (hit & KEY_L) {
                mode = VIEW_DETAILS; beep(1750); draw_details(&slots[cursor]);
            } else if (hit & (KEY_B | KEY_R)) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; beep(1250); need_full = 1;
            }
        } else if (mode == VIEW_PAUSE) {
            if (hit & (KEY_B | KEY_START)) {
                cursor = saved_c; sel = saved_s; mode = VIEW_BOARD; beep(1250); need_full = 1;
            }
        }

        if (mode == VIEW_BOARD) {
            if (need_full) {
                draw_board(slots, &ds, cursor, sel);
                prev_c = cursor;
                need_full = need_halo = need_preview = 0;
            } else {
                if (need_halo) {
                    clear_halo(&slots[prev_c], bg); draw_slot(&slots[prev_c]);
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
