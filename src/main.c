#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* =========================================================================
 *  COZMIC COLLECTIONS — GBA SKELETON ENGINE (src/main.c)
 *  Freestanding GBA C (no hosted <string.h> or <stdio.h> required)
 *  Resolution: 240x160 (Mode 3 16-bit bitmap)
 *  Target: mGBA / devkitARM (arm-none-eabi-gcc)
 * ========================================================================= */

/* ---- GBA Hardware Registers ---- */
#define REG_DISPCNT   (*(volatile uint32_t *)0x04000000)
#define REG_VCOUNT    (*(volatile uint16_t *)0x04000006)
#define REG_KEYINPUT  (*(volatile uint16_t *)0x04000130)
#define VRAM_M3       ((volatile uint16_t *)0x06000000)
#define SRAM_PTR      ((volatile uint8_t  *)0x0E000000)

#define SCREEN_W      240
#define SCREEN_H      160
#define MODE_3        0x0003
#define BG2_ENABLE    0x0400

/* ---- Buttons (active-low) ---- */
#define KEY_A         (1 << 0)
#define KEY_B         (1 << 1)
#define KEY_SELECT    (1 << 2)
#define KEY_START     (1 << 3)
#define KEY_RIGHT     (1 << 4)
#define KEY_LEFT      (1 << 5)
#define KEY_UP        (1 << 6)
#define KEY_DOWN      (1 << 7)
#define KEY_R         (1 << 8)
#define KEY_L         (1 << 9)

/* ---- 15-bit BGR Color Helper & Locked 16-Color-Inspired Palette ---- */
#define RGB15(r,g,b)  ((uint16_t)(((r)&31) | (((g)&31)<<5) | (((b)&31)<<10)))

#define COL_BG_DARK    RGB15(2,  2,  5)
#define COL_PLAYMAT    RGB15(4,  6, 10)
#define COL_PLAYMAT_HI RGB15(6,  9, 14)
#define COL_PANEL      RGB15(5,  4,  9)
#define COL_BORDER     RGB15(16, 16, 22)
#define COL_WHITE      RGB15(31, 31, 31)
#define COL_MUTED      RGB15(18, 18, 22)
#define COL_ELEC_BLUE  RGB15(4,  20, 31)
#define COL_PURPLE_90S RGB15(18,  6, 28)
#define COL_GREEN_VIB  RGB15(6,  28, 10)
#define COL_ORANGE_BRT RGB15(31, 16,  3)
#define COL_GOLD       RGB15(31, 26,  4)
#define COL_RED_ALERT  RGB15(30,  6,  6)
#define COL_CYAN       RGB15(4,  30, 30)
#define COL_PRISMATIC  RGB15(31, 18, 31)
#define COL_SHADOW     RGB15(1,   1,  2)

/* ---- Game Constants ---- */
#define NUM_OPPONENTS      4
#define NUM_CREATURE_ZONES 5
#define NUM_TRAP_ZONES     3
#define MAX_HAND           7
#define START_HAND         5
#define START_LIFE         20
#define MAX_MANA           10
#define DECK_SIZE          30
#define PACK_SIZE          10
#define MAX_BATCH_PACKS    3
#define PACK_COST_SINGLE   100u
#define PACK_COST_DOUBLE   190u
#define PACK_COST_TRIPLE   255u
#define NUM_RECORD_PAGES   9
#define NUM_SAMPLE_CARDS   12
#define SHINY_ATOM_ID      11

#define SRAM_MAGIC         0x434F5A4Du
#define SRAM_VERSION       1u

/* ---- ARM EABI Unsigned Division & Modulo Helpers (freestanding link) ---- */
uint32_t __aeabi_uidiv(uint32_t num, uint32_t den) {
    if (den == 0u) return 0u;
    uint32_t q = 0u;
    uint32_t r = 0u;
    for (int bit = 31; bit >= 0; bit--) {
        r = (r << 1) | ((num >> bit) & 1u);
        if (r >= den) {
            r -= den;
            q |= (1u << bit);
        }
    }
    return q;
}

uint32_t __aeabi_uidivmod(uint32_t num, uint32_t den) {
    if (den == 0u) return 0u;
    uint32_t q = 0u;
    uint32_t r = 0u;
    for (int bit = 31; bit >= 0; bit--) {
        r = (r << 1) | ((num >> bit) & 1u);
        if (r >= den) {
            r -= den;
            q |= (1u << bit);
        }
    }
    return r;
}

/* ---- Freestanding Memory & String Helpers ---- */
static void *gba_memset(void *dst, int val, size_t len) {
    uint8_t *p = (uint8_t *)dst;
    for (size_t i = 0; i < len; i++) p[i] = (uint8_t)val;
    return dst;
}

static void gba_str_copy(char *dst, size_t n, const char *src) {
    if (n == 0) return;
    size_t i = 0;
    while (i + 1 < n && src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static void gba_str_cat(char *dst, size_t n, const char *src) {
    if (n == 0) return;
    size_t dlen = 0;
    while (dlen < n && dst[dlen] != '\0') dlen++;
    size_t i = 0;
    while (dlen + i + 1 < n && src[i] != '\0') {
        dst[dlen + i] = src[i];
        i++;
    }
    dst[dlen + i] = '\0';
}

static void gba_u32_to_str(char *buf, size_t n, uint32_t v) {
    if (n == 0) return;
    char tmp[16];
    int idx = 0;
    if (v == 0u) {
        tmp[idx++] = '0';
    } else {
        while (v > 0u && idx < 15) {
            tmp[idx++] = (char)('0' + (v % 10u));
            v /= 10u;
        }
    }
    size_t out = 0;
    while (idx > 0 && out + 1 < n) {
        buf[out++] = tmp[--idx];
    }
    buf[out] = '\0';
}

static void gba_s32_to_str(char *buf, size_t n, int v) {
    if (n == 0) return;
    if (v < 0) {
        if (n > 1) {
            buf[0] = '-';
            gba_u32_to_str(buf + 1, n - 1, (uint32_t)(-v));
        } else {
            buf[0] = '\0';
        }
    } else {
        gba_u32_to_str(buf, n, (uint32_t)v);
    }
}

static void gba_pad2(char *buf, size_t n, uint32_t v) {
    if (n < 3) {
        if (n > 0) buf[0] = '\0';
        return;
    }
    v %= 100u;
    buf[0] = (char)('0' + (v / 10u));
    buf[1] = (char)('0' + (v % 10u));
    buf[2] = '\0';
}

/* ---- Card Definitions ---- */
typedef enum {
    TYPE_CREATURE = 0,
    TYPE_SPELL    = 1,
    TYPE_GEAR     = 2,
    TYPE_TRAP     = 3
} CardType;

typedef enum {
    RAR_COMMON    = 0,
    RAR_RARE      = 1,
    RAR_ULTRA     = 2,
    RAR_PRISMATIC = 3
} Rarity;

typedef struct {
    uint16_t    id;
    const char *name;
    CardType    type;
    Rarity      rarity;
    uint8_t     cost;
    uint8_t     atk;
    uint8_t     hp;
    uint16_t    art_col;
} CardDef;

static const CardDef CARD_DB[NUM_SAMPLE_CARDS] = {
    {  0, "CYBER SLIME",  TYPE_CREATURE, RAR_COMMON,    1, 1, 2, COL_GREEN_VIB  },
    {  1, "RETRO BOT",    TYPE_CREATURE, RAR_COMMON,    2, 2, 3, COL_ELEC_BLUE  },
    {  2, "DINO BYTE",    TYPE_CREATURE, RAR_RARE,      3, 4, 3, COL_ORANGE_BRT },
    {  3, "VOID DRAGON",  TYPE_CREATURE, RAR_ULTRA,     5, 6, 5, COL_PURPLE_90S },
    {  4, "SPARK BOLT",   TYPE_SPELL,    RAR_COMMON,    1, 2, 0, COL_CYAN       },
    {  5, "NOVA SURGE",   TYPE_SPELL,    RAR_RARE,      3, 4, 0, COL_ORANGE_BRT },
    {  6, "STAR BLADE",   TYPE_GEAR,     RAR_COMMON,    2, 2, 1, COL_ELEC_BLUE  },
    {  7, "GOLD SHIELD",  TYPE_GEAR,     RAR_RARE,      2, 0, 4, COL_GOLD       },
    {  8, "SNAP TRAP",    TYPE_TRAP,     RAR_COMMON,    1, 2, 0, COL_RED_ALERT  },
    {  9, "MIRROR VEX",   TYPE_TRAP,     RAR_RARE,      2, 3, 0, COL_PURPLE_90S },
    { 10, "PRISM ORB",    TYPE_SPELL,    RAR_ULTRA,     2, 3, 0, COL_PRISMATIC  },
    { 11, "SHINY ATOM",   TYPE_CREATURE, RAR_PRISMATIC, 4, 5, 5, COL_PRISMATIC  }
};

/* ---- 4 Opponents ---- */
typedef struct {
    const char *name;
    const char *tier;
    uint32_t    gold_reward;
    uint16_t    accent;
} OpponentInfo;

static const OpponentInfo OPPONENTS[NUM_OPPONENTS] = {
    { "MORTY",     "EASY",      35u,  COL_GREEN_VIB  },
    { "OBI-WON",   "MEDIUM",    65u,  COL_ELEC_BLUE  },
    { "BATMAN",    "HARD",      110u, COL_ORANGE_BRT },
    { "YAMI YUGI", "NIGHTMARE", 180u, COL_PURPLE_90S }
};

/* ---- Persistent SRAM Save Structure ---- */
typedef struct {
    uint32_t magic;
    uint32_t version;

    uint32_t gold;
    uint32_t boosters_opened;
    uint32_t cards_collected_ever;
    uint32_t total_chase_pulls;
    uint32_t chase_dry_packs;
    uint32_t chase_dry_cards;

    uint32_t shiny_atom_pulled;
    uint32_t shiny_atom_packs;
    uint32_t shiny_atom_cards;
    uint32_t shiny_atom_time_sec;

    uint32_t total_playtime_sec;
    uint32_t fastest_win_sec;
    uint32_t fastest_win_turns;
    uint32_t longest_match_sec;
    uint32_t longest_match_turns;

    uint32_t opp_wins[NUM_OPPONENTS];
    uint32_t opp_losses[NUM_OPPONENTS];
    uint32_t opp_best_streak[NUM_OPPONENTS];
    uint32_t opp_cur_streak[NUM_OPPONENTS];
    uint32_t global_win_streak;
    uint32_t global_best_streak;
    uint32_t total_gold_earned;

    uint32_t total_damage_dealt;
    uint32_t biggest_single_hit;
    uint32_t creatures_summoned;
    uint32_t traps_set;

    uint32_t player_d20_counts[20];
    uint32_t enemy_d20_counts[20];
    uint32_t d20_ties;
    uint32_t cur_tie_streak;
    uint32_t best_tie_streak;

    uint32_t card_plays[NUM_SAMPLE_CARDS];
} SaveData;

static SaveData g_save;

/* ---- RNG ---- */
static uint32_t g_rng_state = 0xC0231C55u;

static uint32_t rng_next(void) {
    uint32_t x = g_rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_rng_state = x;
    return x;
}

static uint32_t roll_d20(void) {
    return (rng_next() % 20u) + 1u;
}

/* ---- VBlank & Input ---- */
static uint16_t g_keys_prev = 0;
static uint16_t g_keys_curr = 0;
static uint16_t g_keys_down = 0;
static uint32_t g_frame_count = 0;

static void wait_vblank(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}

static void poll_input(void) {
    g_keys_prev = g_keys_curr;
    g_keys_curr = (uint16_t)(~REG_KEYINPUT & 0x03FF);
    g_keys_down = (uint16_t)(g_keys_curr & ~g_keys_prev);
}

/* ---- Drawing Primitives ---- */
static inline void put_px(int x, int y, uint16_t col) {
    if ((unsigned)x < SCREEN_W && (unsigned)y < SCREEN_H) {
        VRAM_M3[y * SCREEN_W + x] = col;
    }
}

static void fill_rect(int x, int y, int w, int h, uint16_t col) {
    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = (x + w) > SCREEN_W ? SCREEN_W : (x + w);
    int y1 = (y + h) > SCREEN_H ? SCREEN_H : (y + h);
    for (int py = y0; py < y1; py++) {
        volatile uint16_t *row = &VRAM_M3[py * SCREEN_W + x0];
        for (int px = x0; px < x1; px++) {
            *row++ = col;
        }
    }
}

static void draw_rect_border(int x, int y, int w, int h, uint16_t col) {
    fill_rect(x, y, w, 1, col);
    fill_rect(x, y + h - 1, w, 1, col);
    fill_rect(x, y, 1, h, col);
    fill_rect(x + w - 1, y, 1, h, col);
}

static void clear_screen(uint16_t col) {
    volatile uint32_t *vram32 = (volatile uint32_t *)VRAM_M3;
    uint32_t pair = (uint32_t)col | ((uint32_t)col << 16);
    for (int i = 0; i < (SCREEN_W * SCREEN_H) / 2; i++) {
        vram32[i] = pair;
    }
}

/* ---- Compact 3x5 Bitmap Font ---- */
static const uint8_t FONT3X5[48][5] = {
    {7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},
    {7,4,7,1,7},{7,4,7,5,7},{7,1,1,2,2},{7,5,7,5,7},{7,5,7,1,7},
    {7,5,7,5,5},{6,5,6,5,6},{7,4,4,4,7},{6,5,5,5,6},{7,4,6,4,7},
    {7,4,6,4,4},{7,4,5,5,7},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,7},
    {5,5,6,5,5},{4,4,4,4,7},{5,7,7,5,5},{5,7,7,7,5},{7,5,5,5,7},
    {7,5,7,4,4},{7,5,5,7,3},{7,5,6,5,5},{7,4,7,1,7},{7,2,2,2,2},
    {5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},{5,5,2,2,2},
    {7,1,2,4,7},
    {0,2,0,2,0},{1,1,2,4,4},{0,0,7,0,0},{0,0,0,0,2},{2,2,2,0,2},
    {7,1,2,0,2},{0,2,7,2,0},{2,4,4,4,2},{2,1,1,1,2},{5,1,2,4,5},
    {0,0,0,2,4},{0,0,0,0,0}
};

static int char_to_glyph(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return 10 + (c - 'A');
    if (c >= 'a' && c <= 'z') return 10 + (c - 'a');
    switch (c) {
        case ':': return 36; case '/': return 37; case '-': return 38;
        case '.': return 39; case '!': return 40; case '?': return 41;
        case '+': return 42; case '(': return 43; case ')': return 44;
        case '%': return 45; case ',': return 46; default:  return 47;
    }
}

static void draw_text(int x, int y, const char *s, uint16_t col, int scale) {
    int cx = x;
    while (*s) {
        if (*s == '\n') {
            cx = x;
            y += 6 * scale;
            s++;
            continue;
        }
        int g = char_to_glyph(*s++);
        for (int r = 0; r < 5; r++) {
            uint8_t row = FONT3X5[g][r];
            for (int c = 0; c < 3; c++) {
                if (row & (1 << (2 - c))) {
                    if (scale == 1) put_px(cx + c, y + r, col);
                    else fill_rect(cx + c * scale, y + r * scale, scale, scale, col);
                }
            }
        }
        cx += 4 * scale;
    }
}

static void fmt_time_hms(char *buf, size_t n, uint32_t sec) {
    char h[4], m[4], s[4];
    gba_pad2(h, sizeof(h), sec / 3600u);
    gba_pad2(m, sizeof(m), (sec % 3600u) / 60u);
    gba_pad2(s, sizeof(s), sec % 60u);
    gba_str_copy(buf, n, h);
    gba_str_cat(buf, n, ":");
    gba_str_cat(buf, n, m);
    gba_str_cat(buf, n, ":");
    gba_str_cat(buf, n, s);
}

static void fmt_time_ms(char *buf, size_t n, uint32_t sec) {
    char m[4], s[4];
    gba_pad2(m, sizeof(m), sec / 60u);
    gba_pad2(s, sizeof(s), sec % 60u);
    gba_str_copy(buf, n, m);
    gba_str_cat(buf, n, ":");
    gba_str_cat(buf, n, s);
}

static void fmt_big_num(char *buf, size_t n, uint32_t v) {
    char a[16], b[16];
    if (v >= 1000000u) {
        gba_u32_to_str(a, sizeof(a), v / 1000000u);
        gba_u32_to_str(b, sizeof(b), (v % 1000000u) / 100000u);
        gba_str_copy(buf, n, a);
        gba_str_cat(buf, n, ".");
        gba_str_cat(buf, n, b);
        gba_str_cat(buf, n, "M");
    } else if (v >= 1000u) {
        char th[4];
        gba_u32_to_str(a, sizeof(a), v / 1000u);
        uint32_t rem = v % 1000u;
        th[0] = (char)('0' + (rem / 100u));
        th[1] = (char)('0' + ((rem / 10u) % 10u));
        th[2] = (char)('0' + (rem % 10u));
        th[3] = '\0';
        gba_str_copy(buf, n, a);
        gba_str_cat(buf, n, ",");
        gba_str_cat(buf, n, th);
    } else {
        gba_u32_to_str(buf, n, v);
    }
}

/* ---- SRAM Save & Load ---- */
static void save_write(void) {
    const uint8_t *src = (const uint8_t *)&g_save;
    for (size_t i = 0; i < sizeof(SaveData); i++) {
        SRAM_PTR[i] = src[i];
    }
}

static void save_init_defaults(void) {
    gba_memset(&g_save, 0, sizeof(SaveData));
    g_save.magic   = SRAM_MAGIC;
    g_save.version = SRAM_VERSION;
    g_save.gold    = 260u;
    save_write();
}

static void save_load(void) {
    uint8_t *dst = (uint8_t *)&g_save;
    for (size_t i = 0; i < sizeof(SaveData); i++) {
        dst[i] = SRAM_PTR[i];
    }
    if (g_save.magic != SRAM_MAGIC || g_save.version != SRAM_VERSION) {
        save_init_defaults();
    }
}

static int find_most_played_by_type(CardType type) {
    int best_id = -1;
    uint32_t best_plays = 0;
    Rarity best_rar = RAR_COMMON;
    for (int i = 0; i < NUM_SAMPLE_CARDS; i++) {
        if (CARD_DB[i].type != type) continue;
        uint32_t p = g_save.card_plays[i];
        if (p == 0) continue;
        if (best_id == -1 || p > best_plays ||
            (p == best_plays && CARD_DB[i].rarity > best_rar)) {
            best_id = i;
            best_plays = p;
            best_rar = CARD_DB[i].rarity;
        }
    }
    if (best_id == -1) {
        for (int i = 0; i < NUM_SAMPLE_CARDS; i++) {
            if (CARD_DB[i].type == type) return i;
        }
    }
    return best_id;
}

/* ---- Game Screens & State ---- */
typedef enum {
    SCR_MENU = 0,
    SCR_OPP_SELECT,
    SCR_INITIATIVE,
    SCR_DUEL,
    SCR_PAUSE,
    SCR_SURRENDER_CONFIRM,
    SCR_DUEL_RESULT,
    SCR_RECORD_BOOK,
    SCR_BOOSTER
} ScreenState;

static ScreenState g_screen = SCR_MENU;
static int g_menu_cursor = 0;
static int g_opp_cursor  = 0;
static int g_book_page   = 0;
static int g_pause_cursor = 0;
static int g_surrender_cursor = 1;
static int g_pack_batch_qty = 1;
static int g_last_pack_pulls[MAX_BATCH_PACKS * PACK_SIZE];
static int g_last_pull_count = 0;
static int g_pull_scroll = 0;
static bool g_showing_pulls = false;

/* ---- Duel State ---- */
typedef struct {
    bool    occupied;
    uint8_t card_id;
    uint8_t atk;
    uint8_t hp;
    bool    can_attack;
} CreatureSlot;

typedef struct {
    int  opp_idx;
    int  p_life, e_life;
    int  p_mana, p_max_mana;
    int  e_mana, e_max_mana;
    int  turn_num;
    bool player_turn;
    uint32_t match_start_sec;
    CreatureSlot p_board[NUM_CREATURE_ZONES];
    CreatureSlot e_board[NUM_CREATURE_ZONES];
    bool p_traps[NUM_TRAP_ZONES];
    bool e_traps[NUM_TRAP_ZONES];
    uint8_t p_hand[MAX_HAND];
    int p_hand_count;
    int cur_zone;
    int cur_idx;
    int last_p_roll, last_e_roll;
    bool last_roll_tie;
    uint32_t roll_timer;
    bool player_won;
    uint32_t last_gold_won;
    uint32_t ai_timer;
    char banner[32];
} DuelState;

static DuelState g_duel;

static void duel_draw_card(void) {
    if (g_duel.p_hand_count < MAX_HAND) {
        g_duel.p_hand[g_duel.p_hand_count++] = (uint8_t)(rng_next() % NUM_SAMPLE_CARDS);
    }
}

static void duel_start_roll(void) {
    g_duel.last_p_roll = (int)roll_d20();
    g_duel.last_e_roll = (int)roll_d20();
    g_save.player_d20_counts[g_duel.last_p_roll - 1]++;
    g_save.enemy_d20_counts[g_duel.last_e_roll - 1]++;

    if (g_duel.last_p_roll == g_duel.last_e_roll) {
        g_duel.last_roll_tie = true;
        g_save.d20_ties++;
        g_save.cur_tie_streak++;
        if (g_save.cur_tie_streak > g_save.best_tie_streak) {
            g_save.best_tie_streak = g_save.cur_tie_streak;
        }
        save_write();
        g_duel.roll_timer = 55;
    } else {
        g_duel.last_roll_tie = false;
        g_save.cur_tie_streak = 0;
        g_duel.player_turn = (g_duel.last_p_roll > g_duel.last_e_roll);
        save_write();
        g_duel.roll_timer = 65;
    }
}

static void start_duel(int opp_idx) {
    gba_memset(&g_duel, 0, sizeof(DuelState));
    g_duel.opp_idx = opp_idx;
    g_duel.p_life  = START_LIFE;
    g_duel.e_life  = START_LIFE;
    g_duel.p_max_mana = 1;
    g_duel.p_mana     = 1;
    g_duel.e_max_mana = 1;
    g_duel.e_mana     = 1;
    g_duel.turn_num   = 1;
    g_duel.match_start_sec = g_save.total_playtime_sec;
    g_duel.cur_zone = 0;
    g_duel.cur_idx  = 0;
    for (int i = 0; i < START_HAND; i++) duel_draw_card();
    g_screen = SCR_INITIATIVE;
    duel_start_roll();
}

static void finish_duel(bool player_won) {
    uint32_t elapsed = g_save.total_playtime_sec - g_duel.match_start_sec;
    if (elapsed == 0) elapsed = 1;

    if ((uint32_t)g_duel.turn_num > g_save.longest_match_turns ||
        ((uint32_t)g_duel.turn_num == g_save.longest_match_turns &&
         elapsed > g_save.longest_match_sec)) {
        g_save.longest_match_turns = (uint32_t)g_duel.turn_num;
        g_save.longest_match_sec   = elapsed;
    }

    int o = g_duel.opp_idx;
    g_duel.player_won = player_won;
    if (player_won) {
        g_save.opp_wins[o]++;
        g_save.opp_cur_streak[o]++;
        if (g_save.opp_cur_streak[o] > g_save.opp_best_streak[o]) {
            g_save.opp_best_streak[o] = g_save.opp_cur_streak[o];
        }
        g_save.global_win_streak++;
        if (g_save.global_win_streak > g_save.global_best_streak) {
            g_save.global_best_streak = g_save.global_win_streak;
        }
        if (g_save.fastest_win_sec == 0 || elapsed < g_save.fastest_win_sec) {
            g_save.fastest_win_sec   = elapsed;
            g_save.fastest_win_turns = (uint32_t)g_duel.turn_num;
        }
        g_duel.last_gold_won = OPPONENTS[o].gold_reward;
        g_save.gold += g_duel.last_gold_won;
        g_save.total_gold_earned += g_duel.last_gold_won;
    } else {
        g_save.opp_losses[o]++;
        g_save.opp_cur_streak[o] = 0;
        g_save.global_win_streak = 0;
        g_duel.last_gold_won = 0;
    }
    save_write();
    g_screen = SCR_DUEL_RESULT;
}

static void begin_player_turn(void) {
    char bt_s[12];
    g_duel.player_turn = true;
    g_duel.turn_num++;
    if (g_duel.p_max_mana < MAX_MANA) g_duel.p_max_mana++;
    g_duel.p_mana = g_duel.p_max_mana;
    duel_draw_card();
    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        if (g_duel.p_board[i].occupied) g_duel.p_board[i].can_attack = true;
    }
    g_duel.cur_zone = 0;
    g_duel.cur_idx  = 0;
    gba_s32_to_str(bt_s, sizeof(bt_s), g_duel.turn_num);
    gba_str_copy(g_duel.banner, sizeof(g_duel.banner), "YOUR TURN ");
    gba_str_cat(g_duel.banner, sizeof(g_duel.banner), bt_s);
}

static void ai_take_turn(void) {
    if (g_duel.e_max_mana < MAX_MANA) g_duel.e_max_mana++;
    g_duel.e_mana = g_duel.e_max_mana;
    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        if (!g_duel.e_board[i].occupied) {
            uint8_t cid = (uint8_t)(rng_next() % 3u);
            g_duel.e_board[i].occupied   = true;
            g_duel.e_board[i].card_id    = cid;
            g_duel.e_board[i].atk        = CARD_DB[cid].atk + (uint8_t)(g_duel.opp_idx / 2);
            g_duel.e_board[i].hp         = CARD_DB[cid].hp  + (uint8_t)(g_duel.opp_idx / 2);
            g_duel.e_board[i].can_attack = true;
            break;
        }
    }
    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        if (g_duel.e_board[i].occupied && g_duel.e_board[i].can_attack) {
            g_duel.p_life -= g_duel.e_board[i].atk;
            g_duel.e_board[i].can_attack = false;
            if (g_duel.p_life <= 0) {
                g_duel.p_life = 0;
                finish_duel(false);
                return;
            }
            break;
        }
    }
    begin_player_turn();
}

/* ---- Booster Pack Purchase & Opening ---- */
static uint32_t batch_cost(int qty) {
    if (qty == 1) return PACK_COST_SINGLE;
    if (qty == 2) return PACK_COST_DOUBLE;
    return PACK_COST_TRIPLE;
}

static void open_booster_batch(int qty) {
    uint32_t cost = batch_cost(qty);
    if (g_save.gold < cost) return;
    g_save.gold -= cost;
    g_last_pull_count = 0;
    g_pull_scroll = 0;

    for (int p = 0; p < qty; p++) {
        g_save.boosters_opened++;
        g_save.chase_dry_packs++;
        bool hit_ultra = false;

        for (int c = 0; c < PACK_SIZE; c++) {
            g_save.cards_collected_ever++;
            g_save.chase_dry_cards++;

            uint32_t r = rng_next() % 100000u;
            int cid;
            if (r == 0u) {
                cid = SHINY_ATOM_ID;
                hit_ultra = true;
                g_save.total_chase_pulls++;
                if (g_save.shiny_atom_pulled == 0u) {
                    g_save.shiny_atom_pulled   = 1u;
                    g_save.shiny_atom_packs    = g_save.boosters_opened;
                    g_save.shiny_atom_cards    = g_save.cards_collected_ever;
                    g_save.shiny_atom_time_sec = g_save.total_playtime_sec;
                }
            } else if (r < 4000u) {
                cid = (r & 1u) ? 3 : 10;
                hit_ultra = true;
                g_save.total_chase_pulls++;
            } else if (r < 25000u) {
                static const int rares[4] = { 2, 5, 7, 9 };
                cid = rares[rng_next() % 4u];
            } else {
                static const int commons[5] = { 0, 1, 4, 6, 8 };
                cid = commons[rng_next() % 5u];
            }
            g_last_pack_pulls[g_last_pull_count++] = cid;
        }
        if (hit_ultra) {
            g_save.chase_dry_packs = 0;
            g_save.chase_dry_cards = 0;
        }
    }
    save_write();
    g_showing_pulls = true;
}

/* =========================================================================
 *  RENDERERS
 * ========================================================================= */
static void render_menu(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(8, 8, SCREEN_W - 16, SCREEN_H - 16, COL_PURPLE_90S);
    draw_text(28, 22, "COZMIC COLLECTIONS", COL_GOLD, 2);
    draw_text(68, 38, "GBA SKELETON V3.1", COL_CYAN, 1);

    const char *items[3] = { "START DUEL", "RECORD BOOK", "BOOSTERS" };
    for (int i = 0; i < 3; i++) {
        int y = 66 + i * 22;
        bool sel = (i == g_menu_cursor);
        fill_rect(60, y - 4, 120, 16, sel ? COL_PURPLE_90S : COL_PANEL);
        draw_rect_border(60, y - 4, 120, 16, sel ? COL_GOLD : COL_BORDER);
        draw_text(82, y + 1, items[i], sel ? COL_WHITE : COL_MUTED, 1);
    }

    char gbuf[32], nbuf[16];
    fmt_big_num(nbuf, sizeof(nbuf), g_save.gold);
    gba_str_copy(gbuf, sizeof(gbuf), "GOLD: ");
    gba_str_cat(gbuf, sizeof(gbuf), nbuf);
    draw_text(16, 138, gbuf, COL_GOLD, 1);
    draw_text(142, 138, "A: SELECT", COL_MUTED, 1);
}

static void render_opp_select(void) {
    clear_screen(COL_BG_DARK);
    draw_text(52, 10, "SELECT OPPONENT", COL_GOLD, 1);
    draw_rect_border(10, 22, 220, 114, COL_BORDER);

    for (int i = 0; i < NUM_OPPONENTS; i++) {
        int y = 28 + i * 26;
        bool sel = (i == g_opp_cursor);
        fill_rect(18, y, 204, 22, sel ? COL_PLAYMAT_HI : COL_PANEL);
        draw_rect_border(18, y, 204, 22, sel ? OPPONENTS[i].accent : COL_BORDER);
        draw_text(26, y + 4, OPPONENTS[i].name, COL_WHITE, 1);
        draw_text(26, y + 13, OPPONENTS[i].tier, OPPONENTS[i].accent, 1);

        char rbuf[32], w_s[12], l_s[12], g_s[12];
        gba_u32_to_str(w_s, sizeof(w_s), g_save.opp_wins[i]);
        gba_u32_to_str(l_s, sizeof(l_s), g_save.opp_losses[i]);
        gba_u32_to_str(g_s, sizeof(g_s), OPPONENTS[i].gold_reward);
        gba_str_copy(rbuf, sizeof(rbuf), "W:");
        gba_str_cat(rbuf, sizeof(rbuf), w_s);
        gba_str_cat(rbuf, sizeof(rbuf), " L:");
        gba_str_cat(rbuf, sizeof(rbuf), l_s);
        gba_str_cat(rbuf, sizeof(rbuf), "  +");
        gba_str_cat(rbuf, sizeof(rbuf), g_s);
        gba_str_cat(rbuf, sizeof(rbuf), "G");
        draw_text(114, y + 8, rbuf, sel ? COL_GOLD : COL_MUTED, 1);
    }
    draw_text(18, 144, "A: DUEL   B: BACK", COL_MUTED, 1);
}

static void render_initiative(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(12, 14, 216, 132, COL_ELEC_BLUE);
    draw_text(56, 24, "D20 INITIATIVE ROLL", COL_GOLD, 1);

    fill_rect(34, 48, 60, 52, COL_PANEL);
    draw_rect_border(34, 48, 60, 52, COL_GREEN_VIB);
    draw_text(52, 54, "YOU", COL_GREEN_VIB, 1);
    char pbuf[8], ebuf[8];
    gba_s32_to_str(pbuf, sizeof(pbuf), g_duel.last_p_roll);
    gba_s32_to_str(ebuf, sizeof(ebuf), g_duel.last_e_roll);
    draw_text(52, 70, pbuf, g_duel.last_p_roll == 20 ? COL_GOLD : COL_WHITE, 2);

    fill_rect(146, 48, 60, 52, COL_PANEL);
    draw_rect_border(146, 48, 60, 52, OPPONENTS[g_duel.opp_idx].accent);
    draw_text(154, 54, OPPONENTS[g_duel.opp_idx].name, OPPONENTS[g_duel.opp_idx].accent, 1);
    draw_text(164, 70, ebuf, g_duel.last_e_roll == 20 ? COL_GOLD : COL_WHITE, 2);

    draw_text(112, 72, "VS", COL_MUTED, 1);

    if (g_duel.last_roll_tie) {
        draw_text(48, 114, "TIE! RECORDED & RE-ROLLING", COL_ORANGE_BRT, 1);
    } else if (g_duel.player_turn) {
        draw_text(74, 114, "YOU GO FIRST!", COL_GREEN_VIB, 1);
    } else {
        draw_text(64, 114, "ENEMY GOES FIRST!", COL_RED_ALERT, 1);
    }
}

static void render_duel(void) {
    clear_screen(COL_PLAYMAT);
    fill_rect(0, 74, SCREEN_W, 2, COL_PLAYMAT_HI);

    fill_rect(0, 0, SCREEN_W, 14, COL_PANEL);
    draw_text(6, 4, OPPONENTS[g_duel.opp_idx].name, OPPONENTS[g_duel.opp_idx].accent, 1);

    char hud[48], lp_s[12], m_s[12], mm_s[12], t_s[12];
    gba_s32_to_str(lp_s, sizeof(lp_s), g_duel.e_life);
    gba_s32_to_str(m_s, sizeof(m_s), g_duel.e_mana);
    gba_s32_to_str(mm_s, sizeof(mm_s), g_duel.e_max_mana);
    gba_s32_to_str(t_s, sizeof(t_s), g_duel.turn_num);
    gba_str_copy(hud, sizeof(hud), "LP:");
    gba_str_cat(hud, sizeof(hud), lp_s);
    gba_str_cat(hud, sizeof(hud), "  M:");
    gba_str_cat(hud, sizeof(hud), m_s);
    gba_str_cat(hud, sizeof(hud), "/");
    gba_str_cat(hud, sizeof(hud), mm_s);
    gba_str_cat(hud, sizeof(hud), "  T:");
    gba_str_cat(hud, sizeof(hud), t_s);
    draw_text(110, 4, hud, COL_WHITE, 1);

    for (int i = 0; i < NUM_TRAP_ZONES; i++) {
        int x = 58 + i * 44;
        fill_rect(x, 18, 34, 14, COL_PANEL);
        draw_rect_border(x, 18, 34, 14, g_duel.e_traps[i] ? COL_PURPLE_90S : COL_BORDER);
    }

    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        int x = 14 + i * 44;
        bool sel = (g_duel.cur_zone == 2 && g_duel.cur_idx == i);
        fill_rect(x, 36, 36, 32, g_duel.e_board[i].occupied ? CARD_DB[g_duel.e_board[i].card_id].art_col : COL_PANEL);
        draw_rect_border(x, 36, 36, 32, sel ? COL_GOLD : COL_BORDER);
        if (g_duel.e_board[i].occupied) {
            char sbuf[12], a_s[8], h_s[8];
            gba_u32_to_str(a_s, sizeof(a_s), g_duel.e_board[i].atk);
            gba_u32_to_str(h_s, sizeof(h_s), g_duel.e_board[i].hp);
            gba_str_copy(sbuf, sizeof(sbuf), a_s);
            gba_str_cat(sbuf, sizeof(sbuf), "/");
            gba_str_cat(sbuf, sizeof(sbuf), h_s);
            fill_rect(x + 2, 58, 32, 8, COL_SHADOW);
            draw_text(x + 6, 59, sbuf, COL_WHITE, 1);
        }
    }

    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        int x = 14 + i * 44;
        bool sel = (g_duel.cur_zone == 1 && g_duel.cur_idx == i);
        fill_rect(x, 80, 36, 32, g_duel.p_board[i].occupied ? CARD_DB[g_duel.p_board[i].card_id].art_col : COL_PANEL);
        draw_rect_border(x, 80, 36, 32, sel ? COL_GOLD : COL_BORDER);
        if (g_duel.p_board[i].occupied) {
            char sbuf[12], a_s[8], h_s[8];
            gba_u32_to_str(a_s, sizeof(a_s), g_duel.p_board[i].atk);
            gba_u32_to_str(h_s, sizeof(h_s), g_duel.p_board[i].hp);
            gba_str_copy(sbuf, sizeof(sbuf), a_s);
            gba_str_cat(sbuf, sizeof(sbuf), "/");
            gba_str_cat(sbuf, sizeof(sbuf), h_s);
            fill_rect(x + 2, 102, 32, 8, COL_SHADOW);
            draw_text(x + 6, 103, sbuf, g_duel.p_board[i].can_attack ? COL_GREEN_VIB : COL_MUTED, 1);
        }
    }

    for (int i = 0; i < NUM_TRAP_ZONES; i++) {
        int x = 58 + i * 44;
        fill_rect(x, 115, 34, 10, COL_PANEL);
        draw_rect_border(x, 115, 34, 10, g_duel.p_traps[i] ? COL_PURPLE_90S : COL_BORDER);
    }

    fill_rect(0, 128, SCREEN_W, 32, COL_PANEL);
    char plp_s[12], pm_s[12], pmm_s[12];
    gba_s32_to_str(plp_s, sizeof(plp_s), g_duel.p_life);
    gba_str_copy(hud, sizeof(hud), "LP:");
    gba_str_cat(hud, sizeof(hud), plp_s);
    draw_text(4, 134, hud, COL_GREEN_VIB, 1);

    gba_s32_to_str(pm_s, sizeof(pm_s), g_duel.p_mana);
    gba_s32_to_str(pmm_s, sizeof(pmm_s), g_duel.p_max_mana);
    gba_str_copy(hud, sizeof(hud), "M:");
    gba_str_cat(hud, sizeof(hud), pm_s);
    gba_str_cat(hud, sizeof(hud), "/");
    gba_str_cat(hud, sizeof(hud), pmm_s);
    draw_text(4, 145, hud, COL_ELEC_BLUE, 1);

    for (int i = 0; i < g_duel.p_hand_count; i++) {
        int x = 44 + i * 26;
        bool sel = (g_duel.cur_zone == 0 && g_duel.cur_idx == i);
        int y = sel ? 125 : 131;
        uint8_t cid = g_duel.p_hand[i];
        fill_rect(x, y, 23, 26, CARD_DB[cid].art_col);
        draw_rect_border(x, y, 23, 26, sel ? COL_GOLD : COL_SHADOW);
        char cbuf[4];
        gba_u32_to_str(cbuf, sizeof(cbuf), CARD_DB[cid].cost);
        fill_rect(x + 1, y + 1, 7, 7, COL_SHADOW);
        draw_text(x + 2, y + 2, cbuf, COL_GOLD, 1);
    }

    draw_text(218, 134, "ST:", COL_MUTED, 1);
    draw_text(218, 144, "PAU", COL_MUTED, 1);
}

static void render_pause(void) {
    fill_rect(54, 34, 132, 92, COL_BG_DARK);
    draw_rect_border(54, 34, 132, 92, COL_GOLD);
    draw_text(98, 42, "PAUSED", COL_GOLD, 1);

    const char *opts[3] = { "RESUME", "SURRENDER", "QUIT TO MENU" };
    for (int i = 0; i < 3; i++) {
        int y = 60 + i * 18;
        bool sel = (i == g_pause_cursor);
        fill_rect(68, y - 3, 104, 14, sel ? COL_PURPLE_90S : COL_PANEL);
        draw_rect_border(68, y - 3, 104, 14, sel ? COL_GOLD : COL_BORDER);
        draw_text(78, y + 1, opts[i], (i == 1 && sel) ? COL_RED_ALERT : COL_WHITE, 1);
    }
}

static void render_surrender_confirm(void) {
    fill_rect(44, 46, 152, 68, COL_BG_DARK);
    draw_rect_border(44, 46, 152, 68, COL_RED_ALERT);
    draw_text(60, 56, "SURRENDER THIS DUEL?", COL_WHITE, 1);
    draw_text(62, 68, "COUNTS AS A LOSS", COL_MUTED, 1);

    for (int i = 0; i < 2; i++) {
        int x = 66 + i * 60;
        bool sel = (i == g_surrender_cursor);
        fill_rect(x, 86, 48, 16, sel ? (i == 0 ? COL_RED_ALERT : COL_GREEN_VIB) : COL_PANEL);
        draw_rect_border(x, 86, 48, 16, sel ? COL_GOLD : COL_BORDER);
        draw_text(x + 14, 91, i == 0 ? "YES" : "NO", COL_WHITE, 1);
    }
}

static void render_duel_result(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(20, 20, 200, 120, g_duel.player_won ? COL_GREEN_VIB : COL_RED_ALERT);
    draw_text(74, 40, g_duel.player_won ? "VICTORY!" : "DEFEAT",
              g_duel.player_won ? COL_GOLD : COL_RED_ALERT, 2);

    char buf[40], gw_s[16], tn_s[12];
    gba_u32_to_str(gw_s, sizeof(gw_s), g_duel.last_gold_won);
    gba_s32_to_str(tn_s, sizeof(tn_s), g_duel.turn_num);
    gba_str_copy(buf, sizeof(buf), "GOLD EARNED: +");
    gba_str_cat(buf, sizeof(buf), gw_s);
    draw_text(68, 78, buf, COL_GOLD, 1);

    gba_str_copy(buf, sizeof(buf), "TURNS: ");
    gba_str_cat(buf, sizeof(buf), tn_s);
    draw_text(92, 92, buf, COL_WHITE, 1);
    draw_text(64, 120, "A/B: CONTINUE", COL_MUTED, 1);
}

static void render_card_spotlight_page(const char *title, CardType type) {
    int cid = find_most_played_by_type(type);
    const CardDef *c = &CARD_DB[cid];
    uint32_t plays = g_save.card_plays[cid];

    draw_text(16, 18, title, COL_GOLD, 1);
    fill_rect(22, 34, 60, 80, c->art_col);
    draw_rect_border(22, 34, 60, 80, c->rarity == RAR_PRISMATIC ? COL_PRISMATIC : COL_GOLD);
    draw_text(30, 68, "48X64", COL_SHADOW, 1);

    draw_text(96, 36, c->name, COL_WHITE, 1);
    const char *rnames[4] = { "COMMON", "RARE", "ULTRA", "PRISMATIC" };
    draw_text(96, 48, rnames[c->rarity], c->rarity == RAR_PRISMATIC ? COL_PRISMATIC : COL_CYAN, 1);

    char buf[32], nbuf[16], co_s[8];
    fmt_big_num(nbuf, sizeof(nbuf), plays);
    gba_str_copy(buf, sizeof(buf), "PLAYED: ");
    gba_str_cat(buf, sizeof(buf), nbuf);
    draw_text(96, 68, buf, COL_GREEN_VIB, 1);

    gba_u32_to_str(co_s, sizeof(co_s), c->cost);
    gba_str_copy(buf, sizeof(buf), "COST: ");
    gba_str_cat(buf, sizeof(buf), co_s);
    draw_text(96, 82, buf, COL_ELEC_BLUE, 1);

    if (type == TYPE_CREATURE || type == TYPE_GEAR) {
        char at_s[8], hp_s[8];
        gba_u32_to_str(at_s, sizeof(at_s), c->atk);
        gba_u32_to_str(hp_s, sizeof(hp_s), c->hp);
        gba_str_copy(buf, sizeof(buf), "ATK:");
        gba_str_cat(buf, sizeof(buf), at_s);
        gba_str_cat(buf, sizeof(buf), " HP:");
        gba_str_cat(buf, sizeof(buf), hp_s);
        draw_text(96, 94, buf, COL_ORANGE_BRT, 1);
    }
}

static void render_record_book(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(6, 6, SCREEN_W - 12, SCREEN_H - 12, COL_PURPLE_90S);

    char buf[64], n1[16], n2[16], tbuf[16];

    switch (g_book_page) {
        case 0: {
            draw_text(16, 14, "1/9  RIVALS LEDGER", COL_GOLD, 1);
            for (int i = 0; i < NUM_OPPONENTS; i++) {
                int y = 30 + i * 24;
                fill_rect(14, y, 212, 20, COL_PANEL);
                draw_rect_border(14, y, 212, 20, OPPONENTS[i].accent);
                draw_text(20, y + 3, OPPONENTS[i].name, COL_WHITE, 1);
                draw_text(20, y + 12, OPPONENTS[i].tier, OPPONENTS[i].accent, 1);

                char ow_s[12], ol_s[12], os_s[12];
                gba_u32_to_str(ow_s, sizeof(ow_s), g_save.opp_wins[i]);
                gba_u32_to_str(ol_s, sizeof(ol_s), g_save.opp_losses[i]);
                gba_u32_to_str(os_s, sizeof(os_s), g_save.opp_best_streak[i]);
                gba_str_copy(buf, sizeof(buf), "W:");
                gba_str_cat(buf, sizeof(buf), ow_s);
                gba_str_cat(buf, sizeof(buf), "  L:");
                gba_str_cat(buf, sizeof(buf), ol_s);
                gba_str_cat(buf, sizeof(buf), "  STRK:");
                gba_str_cat(buf, sizeof(buf), os_s);
                draw_text(94, y + 7, buf, COL_WHITE, 1);
            }
            fmt_big_num(n1, sizeof(n1), g_save.total_gold_earned);
            gba_str_copy(buf, sizeof(buf), "TOTAL GOLD EARNED: ");
            gba_str_cat(buf, sizeof(buf), n1);
            draw_text(16, 129, buf, COL_GOLD, 1);
            break;
        }
        case 1: {
            draw_text(16, 14, "2/9  D20 INITIATIVE & TIES", COL_GOLD, 1);
            uint32_t p_nat20 = g_save.player_d20_counts[19];
            uint32_t p_nat1  = g_save.player_d20_counts[0];
            uint32_t e_nat20 = g_save.enemy_d20_counts[19];
            uint32_t e_nat1  = g_save.enemy_d20_counts[0];

            char a_s[12], b_s[12];
            gba_u32_to_str(a_s, sizeof(a_s), p_nat20);
            gba_u32_to_str(b_s, sizeof(b_s), p_nat1);
            gba_str_copy(buf, sizeof(buf), "YOU  N20:");
            gba_str_cat(buf, sizeof(buf), a_s);
            gba_str_cat(buf, sizeof(buf), "  N1:");
            gba_str_cat(buf, sizeof(buf), b_s);
            draw_text(16, 28, buf, COL_GREEN_VIB, 1);

            gba_u32_to_str(a_s, sizeof(a_s), e_nat20);
            gba_u32_to_str(b_s, sizeof(b_s), e_nat1);
            gba_str_copy(buf, sizeof(buf), "FOE  N20:");
            gba_str_cat(buf, sizeof(buf), a_s);
            gba_str_cat(buf, sizeof(buf), "  N1:");
            gba_str_cat(buf, sizeof(buf), b_s);
            draw_text(124, 28, buf, COL_ORANGE_BRT, 1);

            gba_u32_to_str(a_s, sizeof(a_s), g_save.d20_ties);
            gba_u32_to_str(b_s, sizeof(b_s), g_save.best_tie_streak);
            gba_str_copy(buf, sizeof(buf), "TIES:");
            gba_str_cat(buf, sizeof(buf), a_s);
            gba_str_cat(buf, sizeof(buf), "  BEST CHAIN:");
            gba_str_cat(buf, sizeof(buf), b_s);
            draw_text(16, 40, buf, COL_CYAN, 1);

            uint32_t max_c = 1;
            for (int i = 0; i < 20; i++) {
                if (g_save.player_d20_counts[i] > max_c) max_c = g_save.player_d20_counts[i];
            }
            for (int i = 0; i < 20; i++) {
                int bx = 18 + i * 10;
                int bh = (int)((g_save.player_d20_counts[i] * 60u) / max_c);
                if (bh < 2 && g_save.player_d20_counts[i] > 0) bh = 2;
                uint16_t bcol = (i == 19) ? COL_GOLD : (i == 0 ? COL_RED_ALERT : COL_ELEC_BLUE);
                fill_rect(bx, 118 - bh, 7, bh, bcol);
            }
            draw_text(18, 122, "1", COL_RED_ALERT, 1);
            draw_text(108, 122, "10", COL_MUTED, 1);
            draw_text(204, 122, "20", COL_GOLD, 1);
            break;
        }
        case 2: {
            draw_text(16, 14, "3/9  LIFETIME & TIMERS", COL_GOLD, 1);
            char ft_s[12], lt_s[12], su_s[12], bs_s[12];

            fmt_time_hms(tbuf, sizeof(tbuf), g_save.total_playtime_sec);
            gba_str_copy(buf, sizeof(buf), "PLAYTIME: ");
            gba_str_cat(buf, sizeof(buf), tbuf);
            draw_text(16, 30, buf, COL_WHITE, 1);

            fmt_time_ms(tbuf, sizeof(tbuf), g_save.fastest_win_sec);
            gba_u32_to_str(ft_s, sizeof(ft_s), g_save.fastest_win_turns);
            gba_str_copy(buf, sizeof(buf), "FASTEST WIN: ");
            gba_str_cat(buf, sizeof(buf), tbuf);
            gba_str_cat(buf, sizeof(buf), " (");
            gba_str_cat(buf, sizeof(buf), ft_s);
            gba_str_cat(buf, sizeof(buf), "T)");
            draw_text(16, 44, buf, COL_GREEN_VIB, 1);

            fmt_time_ms(tbuf, sizeof(tbuf), g_save.longest_match_sec);
            gba_u32_to_str(lt_s, sizeof(lt_s), g_save.longest_match_turns);
            gba_str_copy(buf, sizeof(buf), "LONGEST MATCH: ");
            gba_str_cat(buf, sizeof(buf), tbuf);
            gba_str_cat(buf, sizeof(buf), " (");
            gba_str_cat(buf, sizeof(buf), lt_s);
            gba_str_cat(buf, sizeof(buf), "T)");
            draw_text(16, 58, buf, COL_ORANGE_BRT, 1);

            fmt_big_num(n1, sizeof(n1), g_save.boosters_opened);
            fmt_big_num(n2, sizeof(n2), g_save.cards_collected_ever);
            gba_str_copy(buf, sizeof(buf), "PACKS OPENED: ");
            gba_str_cat(buf, sizeof(buf), n1);
            draw_text(16, 78, buf, COL_ELEC_BLUE, 1);

            gba_str_copy(buf, sizeof(buf), "CARDS EVER:   ");
            gba_str_cat(buf, sizeof(buf), n2);
            draw_text(16, 92, buf, COL_CYAN, 1);

            fmt_big_num(n1, sizeof(n1), g_save.total_damage_dealt);
            fmt_big_num(n2, sizeof(n2), g_save.biggest_single_hit);
            gba_str_copy(buf, sizeof(buf), "DMG:");
            gba_str_cat(buf, sizeof(buf), n1);
            gba_str_cat(buf, sizeof(buf), "  MAX HIT:");
            gba_str_cat(buf, sizeof(buf), n2);
            draw_text(16, 110, buf, COL_WHITE, 1);

            gba_u32_to_str(su_s, sizeof(su_s), g_save.creatures_summoned);
            gba_u32_to_str(bs_s, sizeof(bs_s), g_save.global_best_streak);
            gba_str_copy(buf, sizeof(buf), "SUMMONS:");
            gba_str_cat(buf, sizeof(buf), su_s);
            gba_str_cat(buf, sizeof(buf), "  BEST STRK:");
            gba_str_cat(buf, sizeof(buf), bs_s);
            draw_text(16, 122, buf, COL_MUTED, 1);
            break;
        }
        case 3: {
            draw_text(16, 14, "4/9  THE SHINY ATOM", COL_PRISMATIC, 1);
            if (g_save.shiny_atom_pulled) {
                fill_rect(22, 34, 60, 80, COL_PRISMATIC);
                draw_rect_border(22, 34, 60, 80, COL_GOLD);
                draw_text(30, 68, "ATOM!", COL_BG_DARK, 1);
                draw_text(96, 36, "CLAIMED!", COL_GOLD, 1);
                fmt_big_num(n1, sizeof(n1), g_save.shiny_atom_packs);
                fmt_big_num(n2, sizeof(n2), g_save.shiny_atom_cards);
                fmt_time_hms(tbuf, sizeof(tbuf), g_save.shiny_atom_time_sec);
            } else {
                fill_rect(22, 34, 60, 80, COL_SHADOW);
                draw_rect_border(22, 34, 60, 80, COL_MUTED);
                draw_text(44, 68, "?", COL_PRISMATIC, 2);
                draw_text(96, 36, "UNCLAIMED", COL_MUTED, 1);
                fmt_big_num(n1, sizeof(n1), g_save.boosters_opened);
                fmt_big_num(n2, sizeof(n2), g_save.cards_collected_ever);
                fmt_time_hms(tbuf, sizeof(tbuf), g_save.total_playtime_sec);
            }
            gba_str_copy(buf, sizeof(buf), "PACKS: ");
            gba_str_cat(buf, sizeof(buf), n1);
            draw_text(96, 56, buf, COL_WHITE, 1);

            gba_str_copy(buf, sizeof(buf), "CARDS: ");
            gba_str_cat(buf, sizeof(buf), n2);
            draw_text(96, 70, buf, COL_CYAN, 1);

            gba_str_copy(buf, sizeof(buf), g_save.shiny_atom_pulled ? "TIME:  " : "HUNT:  ");
            gba_str_cat(buf, sizeof(buf), tbuf);
            draw_text(96, 84, buf, g_save.shiny_atom_pulled ? COL_GREEN_VIB : COL_ORANGE_BRT, 1);
            break;
        }
        case 4: render_card_spotlight_page("5/9  MOST PLAYED MONSTER", TYPE_CREATURE); break;
        case 5: render_card_spotlight_page("6/9  MOST PLAYED SPELL",   TYPE_SPELL);    break;
        case 6: render_card_spotlight_page("7/9  MOST PLAYED GEAR",    TYPE_GEAR);     break;
        case 7: render_card_spotlight_page("8/9  MOST PLAYED TRAP",    TYPE_TRAP);     break;
        case 8: {
            draw_text(16, 14, "9/9  CHASE COUNTER", COL_PRISMATIC, 1);
            fmt_big_num(n1, sizeof(n1), g_save.chase_dry_packs);
            fmt_big_num(n2, sizeof(n2), g_save.chase_dry_cards);
            gba_str_copy(buf, sizeof(buf), "DRY STREAK PACKS: ");
            gba_str_cat(buf, sizeof(buf), n1);
            draw_text(16, 38, buf, COL_ORANGE_BRT, 1);

            gba_str_copy(buf, sizeof(buf), "DRY STREAK CARDS: ");
            gba_str_cat(buf, sizeof(buf), n2);
            draw_text(16, 54, buf, COL_WHITE, 1);

            fmt_big_num(n1, sizeof(n1), g_save.total_chase_pulls);
            gba_str_copy(buf, sizeof(buf), "TOTAL CHASE PULLS: ");
            gba_str_cat(buf, sizeof(buf), n1);
            draw_text(16, 78, buf, COL_PRISMATIC, 1);
            draw_text(16, 102, "KEEP RIPPING FOR SHINY ATOM!", COL_CYAN, 1);
            break;
        }
    }

    draw_text(16, 140, "L/R OR D-PAD: FLIP   B: BACK", COL_MUTED, 1);
}

static void render_booster(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(8, 8, SCREEN_W - 16, SCREEN_H - 16, COL_ELEC_BLUE);
    if (!g_showing_pulls) {
        draw_text(22, 20, "UNIVERSAL BOOSTER (10 CARDS)", COL_GOLD, 1);
        char buf[48], yg_s[16];
        gba_u32_to_str(yg_s, sizeof(yg_s), g_save.gold);
        gba_str_copy(buf, sizeof(buf), "YOUR GOLD: ");
        gba_str_cat(buf, sizeof(buf), yg_s);
        draw_text(22, 42, buf, COL_GREEN_VIB, 1);

        for (int q = 1; q <= MAX_BATCH_PACKS; q++) {
            int y = 62 + (q - 1) * 20;
            bool sel = (q == g_pack_batch_qty);
            fill_rect(22, y, 196, 16, sel ? COL_PURPLE_90S : COL_PANEL);
            draw_rect_border(22, y, 196, 16, sel ? COL_GOLD : COL_BORDER);

            char qs_s[8], qc_s[12], qg_s[16];
            gba_s32_to_str(qs_s, sizeof(qs_s), q);
            gba_s32_to_str(qc_s, sizeof(qc_s), q * PACK_SIZE);
            gba_u32_to_str(qg_s, sizeof(qg_s), batch_cost(q));
            gba_str_copy(buf, sizeof(buf), qs_s);
            gba_str_cat(buf, sizeof(buf), q > 1 ? " PACKS (" : " PACK (");
            gba_str_cat(buf, sizeof(buf), qc_s);
            gba_str_cat(buf, sizeof(buf), " CARDS)  ");
            gba_str_cat(buf, sizeof(buf), qg_s);
            gba_str_cat(buf, sizeof(buf), "G");
            if (q == 3) gba_str_cat(buf, sizeof(buf), " SAVE!");
            draw_text(28, y + 5, buf, sel ? COL_WHITE : COL_MUTED, 1);
        }
        draw_text(22, 134, "A: OPEN BATCH   B: BACK", COL_MUTED, 1);
    } else {
        draw_text(18, 16, "BATCH PULLS", COL_GOLD, 1);
        int visible = 10;
        for (int i = 0; i < visible && (g_pull_scroll + i) < g_last_pull_count; i++) {
            int idx = g_pull_scroll + i;
            const CardDef *c = &CARD_DB[g_last_pack_pulls[idx]];
            uint16_t col = c->rarity == RAR_PRISMATIC ? COL_PRISMATIC :
                           c->rarity == RAR_ULTRA ? COL_ORANGE_BRT :
                           c->rarity == RAR_RARE ? COL_CYAN : COL_WHITE;
            char line[36], num_s[8];
            gba_s32_to_str(num_s, sizeof(num_s), idx + 1);
            if (idx + 1 < 10) gba_str_copy(line, sizeof(line), " ");
            else line[0] = '\0';
            gba_str_cat(line, sizeof(line), num_s);
            gba_str_cat(line, sizeof(line), ". ");
            gba_str_cat(line, sizeof(line), c->name);
            draw_text(20, 30 + i * 10, line, col, 1);
        }
        draw_text(18, 136, "UP/DN: SCROLL   B: DONE", COL_MUTED, 1);
    }
}

/* =========================================================================
 *  MAIN LOOP
 * ========================================================================= */
/* ---- GBA ROM Header (192 bytes at 0x08000000) & Startup Entry (_start at 0x080000C0) ---- */
/* Offset 0x00: ARM branch instruction to 0x080000C0 -> offset = (0xC0 - 0x08) / 4 = 0x2E -> 0xEA00002E */
/* Offset 0x04..0x9F: Standard GBA Nintendo logo bytes (required by BIOS/emulators) */
__attribute__((section(".gba_header"), used))
const uint8_t GBA_HEADER[192] = {
    0x2E, 0x00, 0x00, 0xEA,
    0x24,0xFF,0xAE,0x51,0x69,0x9A,0xA2,0x21,0x3D,0x84,0x82,0x0A,0x84,0xE4,0x09,0xAD,
    0x11,0x24,0x8B,0x98,0xC0,0x81,0x7F,0x21,0xA3,0x52,0xBE,0x19,0x93,0x09,0xCE,0x20,
    0x10,0x46,0x4A,0x4A,0xF8,0x27,0x31,0xEC,0x58,0xC7,0xE8,0x33,0x82,0xE3,0xCE,0xBF,
    0x85,0xF4,0x1F,0x1A,0x2C,0x65,0xD8,0x38,0x1E,0x5B,0x9B,0x83,0xE5,0x2A,0x58,0x9D,
    0x11,0xD9,0x6F,0xE6,0x62,0x5A,0x84,0x6A,0x0E,0x4E,0x7C,0xB2,0x7C,0x43,0x58,0xF8,
    0xA3,0x1A,0x9A,0xE0,0x7C,0x1E,0x55,0xCE,0x79,0x09,0x9C,0x07,0x55,0x16,0xAD,0x2B,
    0x4F,0x12,0x39,0x64,0xD3,0x2B,0x9E,0x1A,0x33,0x39,0xB7,0x1E,0x61,0x6E,0xC3,0x3A,
    0x12,0xB0,0x65,0xF8,0x56,0x1B,0x9A,0x3E,0x09,0x7A,0x9E,0x1C,0x77,0x1E,0x4E,0x72,
    0x19,0x39,0x2D,0x6B,0xD4,0x31,0x7A,0x5C,0xD0,0x55,0x83,0xB2,0x77,0x74,0x8A,0xD8,
    0xB6,0x58,0xDF,0xB5,0x3C,0x79,0x97,0xDF,0x59,0x4D,0x64,0x2D,0x74,0x5E,0xC3,0x5B,
    /* Game title (12 bytes: 0xA0..0xAB) + Game code (4 bytes: 0xAC..0xAF) + Maker (2 bytes: 0xB0..0xB1) */
    'C','O','Z','M','I','C','G','B','A','0','0','1',
    'A','C','Z','E', '0','1',
    /* Fixed byte 0x96, Main unit code, Device type, 7 reserved zeros, Version, Complement (0xBD), 2 reserved zeros */
    0x96, 0x00, 0x00, 0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00, 0x6E, 0x00, 0x00
};

extern uint8_t __data_start[];
extern uint8_t __data_end[];
extern uint8_t __data_load[];
extern uint8_t __bss_start[];
extern uint8_t __bss_end[];

__attribute__((naked, noreturn, section(".text.start")))
void _start(void) {
    __asm volatile (
        "ldr sp, =0x03007F00\n"
        /* Copy .data from ROM (__data_load) to IWRAM (__data_start..__data_end) */
        "ldr r0, =__data_load\n"
        "ldr r1, =__data_start\n"
        "ldr r2, =__data_end\n"
        "1:\n"
        "cmp r1, r2\n"
        "bhs 2f\n"
        "ldr r3, [r0], #4\n"
        "str r3, [r1], #4\n"
        "b 1b\n"
        "2:\n"
        /* Zero .bss (__bss_start..__bss_end) */
        "ldr r0, =__bss_start\n"
        "ldr r1, =__bss_end\n"
        "mov r2, #0\n"
        "3:\n"
        "cmp r0, r1\n"
        "bhs 4f\n"
        "str r2, [r0], #4\n"
        "b 3b\n"
        "4:\n"
        "bl main\n"
        "5: b 5b\n"
    );
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    save_load();

    while (1) {
        wait_vblank();
        poll_input();
        g_frame_count++;
        if (g_keys_down) g_rng_state ^= (g_frame_count * 2654435761u) ^ g_keys_down;
        if ((g_frame_count % 60u) == 0u) g_save.total_playtime_sec++;

        switch (g_screen) {
            case SCR_MENU:
                if (g_keys_down & KEY_UP)   g_menu_cursor = (g_menu_cursor + 2) % 3;
                if (g_keys_down & KEY_DOWN) g_menu_cursor = (g_menu_cursor + 1) % 3;
                if (g_keys_down & KEY_A) {
                    if (g_menu_cursor == 0) g_screen = SCR_OPP_SELECT;
                    else if (g_menu_cursor == 1) { g_book_page = 0; g_screen = SCR_RECORD_BOOK; }
                    else { g_showing_pulls = false; g_screen = SCR_BOOSTER; }
                }
                render_menu();
                break;

            case SCR_OPP_SELECT:
                if (g_keys_down & KEY_UP)   g_opp_cursor = (g_opp_cursor + NUM_OPPONENTS - 1) % NUM_OPPONENTS;
                if (g_keys_down & KEY_DOWN) g_opp_cursor = (g_opp_cursor + 1) % NUM_OPPONENTS;
                if (g_keys_down & KEY_B)    g_screen = SCR_MENU;
                if (g_keys_down & KEY_A)    start_duel(g_opp_cursor);
                render_opp_select();
                break;

            case SCR_INITIATIVE:
                render_initiative();
                if (g_duel.roll_timer > 0) g_duel.roll_timer--;
                else {
                    if (g_duel.last_roll_tie) duel_start_roll();
                    else {
                        g_screen = SCR_DUEL;
                        if (!g_duel.player_turn) g_duel.ai_timer = 35;
                    }
                }
                break;

            case SCR_DUEL:
                if (g_keys_down & KEY_START) {
                    g_pause_cursor = 0;
                    g_screen = SCR_PAUSE;
                    break;
                }
                if (!g_duel.player_turn) {
                    if (g_duel.ai_timer > 0) g_duel.ai_timer--;
                    else ai_take_turn();
                } else {
                    if (g_keys_down & KEY_LEFT) {
                        if (g_duel.cur_idx > 0) g_duel.cur_idx--;
                    }
                    if (g_keys_down & KEY_RIGHT) {
                        int max_i = (g_duel.cur_zone == 0) ? g_duel.p_hand_count - 1 : NUM_CREATURE_ZONES - 1;
                        if (g_duel.cur_idx < max_i) g_duel.cur_idx++;
                    }
                    if (g_keys_down & KEY_UP && g_duel.cur_zone < 2) {
                        g_duel.cur_zone++;
                        if (g_duel.cur_idx >= NUM_CREATURE_ZONES) g_duel.cur_idx = 2;
                    }
                    if (g_keys_down & KEY_DOWN && g_duel.cur_zone > 0) {
                        g_duel.cur_zone--;
                        if (g_duel.cur_zone == 0 && g_duel.cur_idx >= g_duel.p_hand_count) {
                            g_duel.cur_idx = g_duel.p_hand_count > 0 ? g_duel.p_hand_count - 1 : 0;
                        }
                    }
                    if (g_keys_down & KEY_A) {
                        if (g_duel.cur_zone == 0 && g_duel.p_hand_count > 0) {
                            uint8_t cid = g_duel.p_hand[g_duel.cur_idx];
                            const CardDef *cd = &CARD_DB[cid];
                            if (g_duel.p_mana >= cd->cost) {
                                g_duel.p_mana -= cd->cost;
                                g_save.card_plays[cid]++;
                                if (cd->type == TYPE_CREATURE) {
                                    for (int s = 0; s < NUM_CREATURE_ZONES; s++) {
                                        if (!g_duel.p_board[s].occupied) {
                                            g_duel.p_board[s].occupied   = true;
                                            g_duel.p_board[s].card_id    = cid;
                                            g_duel.p_board[s].atk        = cd->atk;
                                            g_duel.p_board[s].hp         = cd->hp;
                                            g_duel.p_board[s].can_attack = true;
                                            g_save.creatures_summoned++;
                                            break;
                                        }
                                    }
                                } else if (cd->type == TYPE_SPELL) {
                                    g_duel.e_life -= cd->atk;
                                    g_save.total_damage_dealt += cd->atk;
                                    if (cd->atk > g_save.biggest_single_hit) g_save.biggest_single_hit = cd->atk;
                                } else if (cd->type == TYPE_TRAP) {
                                    for (int s = 0; s < NUM_TRAP_ZONES; s++) {
                                        if (!g_duel.p_traps[s]) {
                                            g_duel.p_traps[s] = true;
                                            g_save.traps_set++;
                                            break;
                                        }
                                    }
                                }
                                for (int h = g_duel.cur_idx; h < g_duel.p_hand_count - 1; h++) {
                                    g_duel.p_hand[h] = g_duel.p_hand[h + 1];
                                }
                                g_duel.p_hand_count--;
                                if (g_duel.cur_idx >= g_duel.p_hand_count && g_duel.p_hand_count > 0) {
                                    g_duel.cur_idx = g_duel.p_hand_count - 1;
                                }
                                if (g_duel.e_life <= 0) {
                                    g_duel.e_life = 0;
                                    finish_duel(true);
                                }
                            }
                        } else if (g_duel.cur_zone == 1) {
                            CreatureSlot *sl = &g_duel.p_board[g_duel.cur_idx];
                            if (sl->occupied && sl->can_attack) {
                                g_duel.e_life -= sl->atk;
                                g_save.total_damage_dealt += sl->atk;
                                if (sl->atk > g_save.biggest_single_hit) g_save.biggest_single_hit = sl->atk;
                                sl->can_attack = false;
                                if (g_duel.e_life <= 0) {
                                    g_duel.e_life = 0;
                                    finish_duel(true);
                                }
                            }
                        }
                    }
                    if (g_keys_down & KEY_B) {
                        g_duel.player_turn = false;
                        g_duel.ai_timer = 30;
                    }
                }
                render_duel();
                break;

            case SCR_PAUSE:
                render_duel();
                render_pause();
                if (g_keys_down & KEY_UP)   g_pause_cursor = (g_pause_cursor + 2) % 3;
                if (g_keys_down & KEY_DOWN) g_pause_cursor = (g_pause_cursor + 1) % 3;
                if (g_keys_down & (KEY_B | KEY_START)) g_screen = SCR_DUEL;
                if (g_keys_down & KEY_A) {
                    if (g_pause_cursor == 0) g_screen = SCR_DUEL;
                    else if (g_pause_cursor == 1) {
                        g_surrender_cursor = 1;
                        g_screen = SCR_SURRENDER_CONFIRM;
                    } else {
                        save_write();
                        g_screen = SCR_MENU;
                    }
                }
                break;

            case SCR_SURRENDER_CONFIRM:
                render_duel();
                render_surrender_confirm();
                if (g_keys_down & (KEY_LEFT | KEY_RIGHT)) g_surrender_cursor ^= 1;
                if (g_keys_down & KEY_B) g_screen = SCR_PAUSE;
                if (g_keys_down & KEY_A) {
                    if (g_surrender_cursor == 0) finish_duel(false);
                    else g_screen = SCR_PAUSE;
                }
                break;

            case SCR_DUEL_RESULT:
                render_duel_result();
                if (g_keys_down & (KEY_A | KEY_B)) g_screen = SCR_OPP_SELECT;
                break;

            case SCR_RECORD_BOOK:
                if (g_keys_down & (KEY_R | KEY_RIGHT)) g_book_page = (g_book_page + 1) % NUM_RECORD_PAGES;
                if (g_keys_down & (KEY_L | KEY_LEFT))  g_book_page = (g_book_page + NUM_RECORD_PAGES - 1) % NUM_RECORD_PAGES;
                if (g_keys_down & KEY_B) { save_write(); g_screen = SCR_MENU; }
                render_record_book();
                break;

            case SCR_BOOSTER:
                if (!g_showing_pulls) {
                    if (g_keys_down & KEY_UP   && g_pack_batch_qty > 1) g_pack_batch_qty--;
                    if (g_keys_down & KEY_DOWN && g_pack_batch_qty < MAX_BATCH_PACKS) g_pack_batch_qty++;
                    if (g_keys_down & KEY_A) open_booster_batch(g_pack_batch_qty);
                    if (g_keys_down & KEY_B) g_screen = SCR_MENU;
                } else {
                    if (g_keys_down & KEY_UP   && g_pull_scroll > 0) g_pull_scroll--;
                    if (g_keys_down & KEY_DOWN && g_pull_scroll + 10 < g_last_pull_count) g_pull_scroll++;
                    if (g_keys_down & KEY_B) g_showing_pulls = false;
                }
                render_booster();
                break;
        }
    }
    return 0;
}
