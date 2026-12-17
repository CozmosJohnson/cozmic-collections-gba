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

/* 0..2: Opponent 3 slots | 3..5: Player 3 field slots | 6..10: Player 5 hand slots */
#define TOTAL_SLOTS 11

typedef struct {
    int x;
    int y;
    int w;
    int h;
    uint16_t art_color;
    uint16_t stat_color;
    uint16_t accent_color;
    uint8_t power;
    uint8_t card_id;
} CardSlot;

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

static void draw_outline(int x, int y, int w, int h, int t, uint16_t color) {
    fill_rect(x, y, w, t, color);
    fill_rect(x, y + h - t, w, t, color);
    fill_rect(x, y, t, h, color);
    fill_rect(x + w - t, y, t, h, color);
}

static void draw_slot_card(const CardSlot *c, uint16_t frame_col) {
    fill_rect(c->x, c->y, c->w, c->h, frame_col);
    if (c->w > 6 && c->h > 12) {
        int art_h = c->h - 11;
        if (art_h < 4) art_h = 4;
        fill_rect(c->x + 3, c->y + 3, c->w - 6, art_h, c->art_color);
        /* Bold inner emblem block so silhouette reads even on small slots */
        int badge_w = (c->w - 10 > 4) ? (c->w - 10) : 4;
        int badge_h = (art_h - 8 > 4) ? (art_h - 8) : 4;
        fill_rect(c->x + 5, c->y + 5, badge_w, badge_h, c->accent_color);

        /* Blank-style bottom stat strip with power pips */
        fill_rect(c->x + 3, c->y + c->h - 7, c->w - 6, 4, c->stat_color);
        int max_pips = (c->w - 6) / 3;
        if (max_pips > 6) max_pips = 6;
        int pips = c->power;
        if (pips > max_pips) pips = max_pips;
        for (int p = 0; p < pips; p++) {
            fill_rect(c->x + 4 + p * 3, c->y + c->h - 6, 2, 2, rgb15(31, 25, 6));
        }
    }
}

static void clear_slot_halo(const CardSlot *c, uint16_t bg_col) {
    draw_outline(c->x - 3, c->y - 3, c->w + 6, c->h + 6, 4, bg_col);
}

static void draw_slot_halos(
    const CardSlot *slots,
    int cursor_idx,
    int selected_idx,
    uint16_t cursor_col,
    uint16_t selected_col
) {
    if (selected_idx >= 0 && selected_idx < TOTAL_SLOTS) {
        const CardSlot *s = &slots[selected_idx];
        draw_outline(s->x - 2, s->y - 2, s->w + 4, s->h + 4, 2, selected_col);
    }
    if (cursor_idx >= 0 && cursor_idx < TOTAL_SLOTS) {
        const CardSlot *cur = &slots[cursor_idx];
        draw_outline(cur->x - 3, cur->y - 3, cur->w + 6, cur->h + 6, 2, cursor_col);
    }
}

/* Viewing Window on the right panel (x=176..232, y=10..100) */
static void draw_viewing_window(
    const CardSlot *slots,
    int cursor_idx,
    int selected_idx,
    int view_mode,
    uint16_t panel_bg,
    uint16_t border_col
) {
    int vx = 176;
    int vy = 10;
    int vw = 56;
    int vh = 90;

    fill_rect(vx, vy, vw, vh, panel_bg);
    draw_outline(vx, vy, vw, vh, 2, border_col);

    const CardSlot *focus = &slots[cursor_idx];

    /* Top mode header bar inside viewing window */
    uint16_t mode_bar = (view_mode == 0) ? rgb15(8, 22, 31) :
                        (view_mode == 1) ? rgb15(24, 12, 31) : rgb15(28, 16, 4);
    fill_rect(vx + 3, vy + 3, vw - 6, 7, mode_bar);

    /* Large preview art box inside viewing window */
    int px = vx + 6;
    int py = vy + 13;
    int pw = vw - 12;
    int ph = 38;
    fill_rect(px, py, pw, ph, rgb15(24, 25, 30));
    fill_rect(px + 3, py + 3, pw - 6, ph - 6, focus->art_color);
    fill_rect(px + 9, py + 8, pw - 18, ph - 16, focus->accent_color);

    /* Stat & power readout area */
    int sy = vy + 55;
    fill_rect(vx + 6, sy, vw - 12, 12, focus->stat_color);

    /* Power bars (up to 6 blocks) */
    int pwr = focus->power;
    if (pwr > 6) pwr = 6;
    for (int i = 0; i < 6; i++) {
        uint16_t pip = (i < pwr) ? rgb15(31, 25, 6) : rgb15(8, 8, 14);
        fill_rect(vx + 6 + i * 7, sy + 16, 5, 6, pip);
    }

    /* Slot & selection indicator strip at bottom of viewing window */
    uint16_t row_tag = (cursor_idx < 3) ? rgb15(26, 8, 14) :
                       (cursor_idx < 6) ? rgb15(8, 24, 28) : rgb15(22, 12, 30);
    fill_rect(vx + 6, vy + vh - 12, vw - 12, 7, row_tag);
    if (selected_idx >= 0 && selected_idx < TOTAL_SLOTS) {
        fill_rect(vx + vw - 11, vy + 4, 5, 5, rgb15(8, 31, 18));
    }
}

/* Full-screen Card Zoom overlay when L is toggled on */
static void draw_card_zoom_overlay(
    const CardSlot *card,
    int slot_idx,
    int view_mode,
    uint16_t backdrop_col,
    uint16_t frame_col
) {
    fill_screen(backdrop_col);
    draw_outline(4, 4, SCREEN_W - 8, SCREEN_H - 8, 2, frame_col);

    /* Left side: Large zoomed card frame (92x136) */
    int cx = 16;
    int cy = 12;
    int cw = 92;
    int ch = 136;

    fill_rect(cx, cy, cw, ch, frame_col);
    /* Art window */
    fill_rect(cx + 6, cy + 6, cw - 12, 86, card->art_color);
    fill_rect(cx + 18, cy + 16, cw - 36, 66, card->accent_color);
    fill_rect(cx + 30, cy + 28, cw - 60, 42, card->stat_color);

    /* Blank bottom stat zone with crisp power gauge */
    fill_rect(cx + 6, cy + 96, cw - 12, 34, card->stat_color);
    int pwr = card->power;
    if (pwr > 6) pwr = 6;
    for (int i = 0; i < 6; i++) {
        uint16_t bar_c = (i < pwr) ? rgb15(31, 24, 6) : rgb15(6, 6, 12);
        fill_rect(cx + 12 + i * 11, cy + 106, 8, 14, bar_c);
    }

    /* Right side: Zoom inspector & controls legend bars */
    int ix = 118;
    int iy = 12;
    int iw = 106;
    int ih = 136;

    fill_rect(ix, iy, iw, ih, rgb15(6, 7, 15));
    draw_outline(ix, iy, iw, ih, 2, rgb15(14, 24, 31));

    /* Card ID / slot color blocks */
    fill_rect(ix + 8, iy + 10, iw - 16, 14, card->art_color);
    fill_rect(ix + 8, iy + 30, iw - 16, 10, card->accent_color);

    /* Row badge: Top (Opp), Mid (Field), Bot (Hand) */
    uint16_t zone_c = (slot_idx < 3) ? rgb15(28, 9, 14) :
                      (slot_idx < 6) ? rgb15(8, 25, 30) : rgb15(24, 12, 31);
    fill_rect(ix + 8, iy + 48, iw - 16, 12, zone_c);

    /* Visual power pips */
    for (int p = 0; p < 6; p++) {
        uint16_t pc = (p < pwr) ? rgb15(12, 31, 16) : rgb15(10, 10, 18);
        fill_rect(ix + 8 + p * 15, iy + 68, 11, 11, pc);
    }

    /* Mode / L-B hint bars */
    uint16_t hint_c = (view_mode == 0) ? rgb15(10, 22, 31) :
                      (view_mode == 1) ? rgb15(22, 10, 30) : rgb15(30, 18, 6);
    fill_rect(ix + 8, iy + 90, iw - 16, 8, hint_c);
    fill_rect(ix + 8, iy + 104, iw - 16, 8, rgb15(20, 22, 28));
    fill_rect(ix + 8, iy + 118, iw - 16, 8, rgb15(31, 22, 8));
}

static void draw_arena_structure(uint16_t arena_col, uint16_t divider_col) {
    draw_outline(4, 4, SCREEN_W - 8, SCREEN_H - 8, 2, arena_col);
    fill_rect(10, 52, 160, 2, divider_col);
    fill_rect(10, 104, SCREEN_W - 20, 2, divider_col);
}

static void draw_board_base(
    const CardSlot *slots,
    int cursor_idx,
    int selected_idx,
    int view_mode,
    uint16_t bg_col,
    uint16_t arena_col,
    uint16_t divider_col,
    uint16_t frame_col,
    uint16_t cursor_col,
    uint16_t selected_col
) {
    fill_screen(bg_col);
    draw_arena_structure(arena_col, divider_col);

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        draw_slot_card(&slots[i], frame_col);
    }

    draw_viewing_window(slots, cursor_idx, selected_idx, view_mode, rgb15(5, 6, 14), arena_col);
    draw_slot_halos(slots, cursor_idx, selected_idx, cursor_col, selected_col);
}

static int clamp_row_up(int cursor) {
    if (cursor >= 6) {
        /* Hand (6..10) -> Player Field (3..5) */
        int idx = 3 + ((cursor - 6) * 3) / 5;
        if (idx > 5) idx = 5;
        return idx;
    }
    if (cursor >= 3) {
        /* Player Field (3..5) -> Opponent Field (0..2) */
        return cursor - 3;
    }
    return cursor;
}

static int clamp_row_down(int cursor) {
    if (cursor < 3) {
        /* Opponent Field (0..2) -> Player Field (3..5) */
        return cursor + 3;
    }
    if (cursor < 6) {
        /* Player Field (3..5) -> Hand (6..10) */
        int idx = 6 + ((cursor - 3) * 5) / 3;
        if (idx > 10) idx = 10;
        return idx;
    }
    return cursor;
}

static int step_row_left(int cursor) {
    if (cursor < 3) {
        return (cursor > 0) ? (cursor - 1) : 0;
    }
    if (cursor < 6) {
        return (cursor > 3) ? (cursor - 1) : 3;
    }
    return (cursor > 6) ? (cursor - 1) : 6;
}

static int step_row_right(int cursor) {
    if (cursor < 3) {
        return (cursor < 2) ? (cursor + 1) : 2;
    }
    if (cursor < 6) {
        return (cursor < 5) ? (cursor + 1) : 5;
    }
    return (cursor < 10) ? (cursor + 1) : 10;
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    CardSlot slots[TOTAL_SLOTS] = {
        /* 0..2: Opponent 3 slots */
        { 18, 10, 26, 36, rgb15(14, 6, 22), rgb15(18, 10, 26), rgb15(31, 10, 16), 3, 1 },
        { 56, 10, 26, 36, rgb15(18, 8, 14), rgb15(18, 10, 26), rgb15(31, 18, 6),  4, 2 },
        { 94, 10, 26, 36, rgb15(8, 12, 24), rgb15(18, 10, 26), rgb15(10, 26, 31), 2, 3 },

        /* 3..5: Player 3 field slots */
        { 18, 59, 28, 39, rgb15(6, 20, 31), rgb15(14, 10, 26), rgb15(12, 30, 22), 4, 4 },
        { 58, 59, 28, 39, rgb15(30, 14, 4), rgb15(14, 10, 26), rgb15(31, 24, 8),  5, 5 },
        { 98, 59, 28, 39, rgb15(14, 8, 28), rgb15(14, 10, 26), rgb15(24, 12, 31), 3, 6 },

        /* 6..10: Player 5 hand slots */
        { 12, 111, 32, 41, rgb15(8, 24, 31), rgb15(18, 12, 28), rgb15(20, 30, 14), 2, 7 },
        { 56, 111, 32, 41, rgb15(31, 16, 6), rgb15(18, 12, 28), rgb15(31, 26, 10), 5, 8 },
        { 100, 111, 32, 41, rgb15(18, 7, 29), rgb15(18, 12, 28), rgb15(10, 24, 31), 6, 9 },
        { 144, 111, 32, 41, rgb15(7, 26, 15), rgb15(18, 12, 28), rgb15(31, 18, 8),  3, 10 },
        { 188, 111, 32, 41, rgb15(31, 22, 8), rgb15(18, 12, 28), rgb15(22, 10, 31), 4, 11 }
    };

    int cursor = 7;
    int prev_cursor = 7;
    int selected = -1;
    int prev_selected = -1;
    int zoomed = 0;
    int view_mode = 0;
    uint16_t prev_keys = 0;

    int board_dirty = 1;
    int accent_dirty = 0;
    int cursor_dirty = 0;
    int view_dirty = 0;

    while (1) {
        wait_vblank();

        uint16_t keys = ~REG_KEYINPUT;
        uint16_t pressed = keys & ~prev_keys;
        prev_keys = keys;

        uint16_t bg_col = rgb15(3, 3, 9);
        uint16_t arena_col = (view_mode == 0) ? rgb15(8, 22, 31) :
                             (view_mode == 1) ? rgb15(24, 12, 31) : rgb15(31, 16, 4);
        uint16_t divider_col = (view_mode == 0) ? rgb15(16, 8, 26) :
                               (view_mode == 1) ? rgb15(8, 26, 28) : rgb15(22, 10, 30);
        uint16_t frame_col = rgb15(24, 25, 30);
        uint16_t cursor_col = rgb15(31, 26, 6);
        uint16_t selected_col = rgb15(8, 31, 18);

        if (pressed & KEY_L) {
            zoomed = !zoomed;
            board_dirty = 1;
        }

        if (pressed & KEY_R) {
            view_mode = (view_mode + 1) % 3;
            arena_col = (view_mode == 0) ? rgb15(8, 22, 31) :
                        (view_mode == 1) ? rgb15(24, 12, 31) : rgb15(31, 16, 4);
            divider_col = (view_mode == 0) ? rgb15(16, 8, 26) :
                          (view_mode == 1) ? rgb15(8, 26, 28) : rgb15(22, 10, 30);
            if (zoomed) {
                board_dirty = 1;
            } else {
                accent_dirty = 1;
                view_dirty = 1;
            }
        }

        if (pressed & KEY_START) {
            for (int i = 0; i < TOTAL_SLOTS; i++) {
                slots[i].power = (uint8_t)((i % 5) + 2);
            }
            selected = -1;
            zoomed = 0;
            board_dirty = 1;
        }

        if (pressed & KEY_SELECT) {
            /* Cycle art/accent swatches on the focused slot for contrast testing */
            CardSlot *cur = &slots[cursor];
            uint16_t tmp_art = cur->art_color;
            cur->art_color = cur->accent_color;
            cur->accent_color = tmp_art;
            if (zoomed) {
                board_dirty = 1;
            } else {
                draw_slot_card(cur, frame_col);
                cursor_dirty = 1;
                view_dirty = 1;
            }
        }

        if (pressed & KEY_LEFT) {
            int next = step_row_left(cursor);
            if (next != cursor) {
                cursor = next;
                if (zoomed) board_dirty = 1;
                else {
                    cursor_dirty = 1;
                    view_dirty = 1;
                }
            }
        }

        if (pressed & KEY_RIGHT) {
            int next = step_row_right(cursor);
            if (next != cursor) {
                cursor = next;
                if (zoomed) board_dirty = 1;
                else {
                    cursor_dirty = 1;
                    view_dirty = 1;
                }
            }
        }

        if (pressed & KEY_UP) {
            int next = clamp_row_up(cursor);
            if (next != cursor) {
                cursor = next;
                if (zoomed) board_dirty = 1;
                else {
                    cursor_dirty = 1;
                    view_dirty = 1;
                }
            }
        }

        if (pressed & KEY_DOWN) {
            int next = clamp_row_down(cursor);
            if (next != cursor) {
                cursor = next;
                if (zoomed) board_dirty = 1;
                else {
                    cursor_dirty = 1;
                    view_dirty = 1;
                }
            }
        }

        if (pressed & KEY_A) {
            if (selected == -1) {
                selected = cursor;
            } else if (selected == cursor) {
                if (slots[cursor].power < 6) {
                    slots[cursor].power++;
                }
            } else {
                uint16_t a_art = slots[selected].art_color;
                uint16_t a_stat = slots[selected].stat_color;
                uint16_t a_acc = slots[selected].accent_color;
                uint8_t a_pwr = slots[selected].power;
                uint8_t a_id = slots[selected].card_id;

                slots[selected].art_color = slots[cursor].art_color;
                slots[selected].stat_color = slots[cursor].stat_color;
                slots[selected].accent_color = slots[cursor].accent_color;
                slots[selected].power = slots[cursor].power;
                slots[selected].card_id = slots[cursor].card_id;

                slots[cursor].art_color = a_art;
                slots[cursor].stat_color = a_stat;
                slots[cursor].accent_color = a_acc;
                slots[cursor].power = a_pwr;
                slots[cursor].card_id = a_id;

                selected = -1;
            }

            if (zoomed) {
                board_dirty = 1;
            } else {
                for (int i = 0; i < TOTAL_SLOTS; i++) {
                    draw_slot_card(&slots[i], frame_col);
                }
                cursor_dirty = 1;
                view_dirty = 1;
            }
        }

        if (pressed & KEY_B) {
            if (zoomed) {
                zoomed = 0;
                board_dirty = 1;
            } else if (selected != -1) {
                selected = -1;
                cursor_dirty = 1;
                view_dirty = 1;
            }
        }

        if (board_dirty) {
            if (zoomed) {
                draw_card_zoom_overlay(&slots[cursor], cursor, view_mode, bg_col, frame_col);
            } else {
                draw_board_base(
                    slots,
                    cursor,
                    selected,
                    view_mode,
                    bg_col,
                    arena_col,
                    divider_col,
                    frame_col,
                    cursor_col,
                    selected_col
                );
            }
            prev_cursor = cursor;
            prev_selected = selected;
            board_dirty = 0;
            accent_dirty = 0;
            cursor_dirty = 0;
            view_dirty = 0;
        } else {
            if (accent_dirty) {
                draw_arena_structure(arena_col, divider_col);
                accent_dirty = 0;
            }
            if (cursor_dirty) {
                if (prev_cursor >= 0 && prev_cursor < TOTAL_SLOTS) {
                    clear_slot_halo(&slots[prev_cursor], bg_col);
                    draw_slot_card(&slots[prev_cursor], frame_col);
                }
                if (prev_selected >= 0 && prev_selected < TOTAL_SLOTS) {
                    clear_slot_halo(&slots[prev_selected], bg_col);
                    draw_slot_card(&slots[prev_selected], frame_col);
                }
                draw_slot_halos(slots, cursor, selected, cursor_col, selected_col);
                prev_cursor = cursor;
                prev_selected = selected;
                cursor_dirty = 0;
            }
            if (view_dirty) {
                draw_viewing_window(slots, cursor, selected, view_mode, rgb15(5, 6, 14), arena_col);
                view_dirty = 0;
            }
        }
    }
}
