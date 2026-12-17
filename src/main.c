#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

/* =========================================================================
 *  COZMIC COLLECTIONS — GBA SKELETON ENGINE (src/main.c)
 *  Resolution: 240x160 (Mode 3 16-bit bitmap, clean & warning-free)
 *  Target: mGBA / devkitARM (arm-none-eabi-gcc)
 *
 *  Features:
 *   - Main Menu (START DUEL / RECORD BOOK / BOOSTERS)
 *   - 4 AI Opponents: Morty (Easy), Obi-won (Medium), Batman (Hard), Yami Yugi (Nightmare)
 *   - Wide Hearthstone-style Playmat (no left sidebar): 5 Creature & 3 Trap zones/side
 *   - Middle-guided D-pad cursor movement + auto hand-cursor reset on new turn
 *   - True 50/50 D20 initiative roll with tie tracking & auto re-roll
 *   - Pause Menu (START): RESUME / SURRENDER (with YES/NO confirm) / QUIT TO MENU
 *   - 10-card universal booster pack, max 3-pack batch with bulk discount
 *   - 9-Page Shareable Record Book backed by GBA SRAM (0x0E000000) with uint32_t counters:
 *       1: Rivals Ledger (Morty, Obi-won, Batman, Yami Yugi)
 *       2: D20 Initiative & Ties (1-20 histogram, Nat 20s, Nat 1s, ties, streak)
 *       3: Lifetime Totals, Packs & Timers (Playtime, Fastest Win, Longest Match)
 *       4: The Shiny Atom Shrine (packs/cards/time to pull it)
 *       5: Most Played Monster (Creature)
 *       6: Most Played Spell
 *       7: Most Played Gear
 *       8: Most Played Trap
 *       9: Prismatic / Chase Counter (dry streak + total chase pulls)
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
#define PACK_COST_TRIPLE   255u   /* Bulk discount for max 3-pack bundle */
#define NUM_RECORD_PAGES   9
#define NUM_SAMPLE_CARDS   12
#define SHINY_ATOM_ID      11     /* Single rarest card ID */

#define SRAM_MAGIC         0x434F5A4Du /* "COZM" */
#define SRAM_VERSION       1u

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
    uint16_t    art_col;   /* Placeholder color until 48x64 sprite swap */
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
    { "MORTY",     "EASY",      35u,  COL_GREEN_VIB  }, /* ~0.35 pack per duel */
    { "OBI-WON",   "MEDIUM",    65u,  COL_ELEC_BLUE  },
    { "BATMAN",    "HARD",      110u, COL_ORANGE_BRT },
    { "YAMI YUGI", "NIGHTMARE", 180u, COL_PURPLE_90S }
};

/* ---- Persistent SRAM Save Structure (uint32_t headroom everywhere) ---- */
typedef struct {
    uint32_t magic;
    uint32_t version;

    /* Economy & Lifetime Collection */
    uint32_t gold;
    uint32_t boosters_opened;
    uint32_t cards_collected_ever;
    uint32_t total_chase_pulls;
    uint32_t chase_dry_packs;
    uint32_t chase_dry_cards;

    /* Shiny Atom Shrine (Page 4) */
    uint32_t shiny_atom_pulled;      /* 0 = unclaimed, 1 = pulled */
    uint32_t shiny_atom_packs;       /* Packs opened when pulled */
    uint32_t shiny_atom_cards;       /* Cards opened when pulled */
    uint32_t shiny_atom_time_sec;    /* Playtime seconds when pulled */

    /* Timers (Page 3) */
    uint32_t total_playtime_sec;
    uint32_t fastest_win_sec;        /* 0 = none yet */
    uint32_t fastest_win_turns;
    uint32_t longest_match_sec;
    uint32_t longest_match_turns;

    /* Per-Opponent Records (Page 1) */
    uint32_t opp_wins[NUM_OPPONENTS];
    uint32_t opp_losses[NUM_OPPONENTS];
    uint32_t opp_best_streak[NUM_OPPONENTS];
    uint32_t opp_cur_streak[NUM_OPPONENTS];
    uint32_t global_win_streak;
    uint32_t global_best_streak;
    uint32_t total_gold_earned;

    /* Combat Totals (Page 3) */
    uint32_t total_damage_dealt;
    uint32_t biggest_single_hit;
    uint32_t creatures_summoned;
    uint32_t traps_set;

    /* D20 Initiative & Ties (Page 2) */
    uint32_t player_d20_counts[20];
    uint32_t enemy_d20_counts[20];
    uint32_t d20_ties;
    uint32_t cur_tie_streak;
    uint32_t best_tie_streak;

    /* Per-Card Play Counts for Dynamic Pages 5-8 */
    uint32_t card_plays[NUM_SAMPLE_CARDS];
} SaveData;

static SaveData g_save;

/* ---- RNG (Deterministic xorshift32, never tied to animation frames) ---- */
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

/* ---- Minimal Drawing Primitives ---- */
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

/* ---- Compact 3x5 Bitmap Font (uppercase + digits + symbols) ---- */
static const uint8_t FONT3X5[48][5] = {
    /* 0-9 */
    {7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},
    {7,4,7,1,7},{7,4,7,5,7},{7,1,1,2,2},{7,5,7,5,7},{7,5,7,1,7},
    /* A-Z */
    {7,5,7,5,5},{6,5,6,5,6},{7,4,4,4,7},{6,5,5,5,6},{7,4,6,4,7},
    {7,4,6,4,4},{7,4,5,5,7},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,7},
    {5,5,6,5,5},{4,4,4,4,7},{5,7,7,5,5},{5,7,7,7,5},{7,5,5,5,7},
    {7,5,7,4,4},{7,5,5,7,3},{7,5,6,5,5},{7,4,7,1,7},{7,2,2,2,2},
    {5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},{5,5,2,2,2},
    {7,1,2,4,7},
    /* Symbols: : / - . ! ? + ( ) % , space */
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

/* ---- Formatting Helpers ---- */
static void fmt_time_hms(char *buf, size_t n, uint32_t sec) {
    uint32_t h = sec / 3600u;
    uint32_t m = (sec % 3600u) / 60u;
    uint32_t s = sec % 60u;
    snprintf(buf, n, "%02lu:%02lu:%02lu", (unsigned long)h, (unsigned long)m, (unsigned long)s);
}

static void fmt_time_ms(char *buf, size_t n, uint32_t sec) {
    uint32_t m = sec / 60u;
    uint32_t s = sec % 60u;
    snprintf(buf, n, "%02lu:%02lu", (unsigned long)m, (unsigned long)s);
}

static void fmt_big_num(char *buf, size_t n, uint32_t v) {
    if (v >= 1000000u) {
        snprintf(buf, n, "%lu.%luM", (unsigned long)(v / 1000000u),
                 (unsigned long)((v % 1000000u) / 100000u));
    } else if (v >= 1000u) {
        snprintf(buf, n, "%lu,%03lu", (unsigned long)(v / 1000u),
                 (unsigned long)(v % 1000u));
    } else {
        snprintf(buf, n, "%lu", (unsigned long)v);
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
    memset(&g_save, 0, sizeof(SaveData));
    g_save.magic   = SRAM_MAGIC;
    g_save.version = SRAM_VERSION;
    g_save.gold    = 260u; /* Enough to test a 3-pack discounted bundle right away */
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

/* ---- Helper: Most Played Card by Type (rarer card wins ties) ---- */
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
static int g_surrender_cursor = 1; /* Default NO */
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
    int cur_zone;      /* 0=hand, 1=p_board, 2=e_board */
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
    memset(&g_duel, 0, sizeof(DuelState));
    g_duel.opp_idx = opp_idx;
    g_duel.p_life  = START_LIFE;
    g_duel.e_life  = START_LIFE;
    g_duel.p_max_mana = 1;
    g_duel.p_mana     = 1;
    g_duel.e_max_mana = 1;
    g_duel.e_mana     = 1;
    g_duel.turn_num   = 1;
    g_duel.match_start_sec = g_save.total_playtime_sec;
    g_duel.cur_zone = 0; /* Hand */
    g_duel.cur_idx  = 0;
    for (int i = 0; i < START_HAND; i++) duel_draw_card();
    g_screen = SCR_INITIATIVE;
    duel_start_roll();
}

static void finish_duel(bool player_won) {
    uint32_t elapsed = g_save.total_playtime_sec - g_duel.match_start_sec;
    if (elapsed == 0) elapsed = 1;

    /* Longest Match */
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
    g_duel.player_turn = true;
    g_duel.turn_num++;
    if (g_duel.p_max_mana < MAX_MANA) g_duel.p_max_mana++;
    g_duel.p_mana = g_duel.p_max_mana;
    duel_draw_card();
    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        if (g_duel.p_board[i].occupied) g_duel.p_board[i].can_attack = true;
    }
    /* Auto hand-cursor reset on new turn */
    g_duel.cur_zone = 0;
    g_duel.cur_idx  = 0;
    snprintf(g_duel.banner, sizeof(g_duel.banner), "YOUR TURN %d", g_duel.turn_num);
}

static void ai_take_turn(void) {
    if (g_duel.e_max_mana < MAX_MANA) g_duel.e_max_mana++;
    g_duel.e_mana = g_duel.e_max_mana;
    /* Simple phased skeleton AI: summon a creature if space exists */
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
    /* Attack player directly with up to 1 ready creature per turn for skeleton pacing */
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
                cid = SHINY_ATOM_ID; /* Extremely rare Shiny Atom */
                hit_ultra = true;
                g_save.total_chase_pulls++;
                if (g_save.shiny_atom_pulled == 0u) {
                    g_save.shiny_atom_pulled   = 1u;
                    g_save.shiny_atom_packs    = g_save.boosters_opened;
                    g_save.shiny_atom_cards    = g_save.cards_collected_ever;
                    g_save.shiny_atom_time_sec = g_save.total_playtime_sec;
                }
            } else if (r < 4000u) {
                cid = (r & 1u) ? 3 : 10; /* Ultra */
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

    char gbuf[32];
    char nbuf[16];
    fmt_big_num(nbuf, sizeof(nbuf), g_save.gold);
    snprintf(gbuf, sizeof(gbuf), "GOLD: %s", nbuf);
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

        char rbuf[24];
        snprintf(rbuf, sizeof(rbuf), "W:%lu L:%lu  +%luG",
                 (unsigned long)g_save.opp_wins[i],
                 (unsigned long)g_save.opp_losses[i],
                 (unsigned long)OPPONENTS[i].gold_reward);
        draw_text(114, y + 8, rbuf, sel ? COL_GOLD : COL_MUTED, 1);
    }
    draw_text(18, 144, "A: DUEL   B: BACK", COL_MUTED, 1);
}

static void render_initiative(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(12, 14, 216, 132, COL_ELEC_BLUE);
    draw_text(56, 24, "D20 INITIATIVE ROLL", COL_GOLD, 1);

    /* Player die */
    fill_rect(34, 48, 60, 52, COL_PANEL);
    draw_rect_border(34, 48, 60, 52, COL_GREEN_VIB);
    draw_text(52, 54, "YOU", COL_GREEN_VIB, 1);
    char pbuf[8], ebuf[8];
    snprintf(pbuf, sizeof(pbuf), "%d", g_duel.last_p_roll);
    snprintf(ebuf, sizeof(ebuf), "%d", g_duel.last_e_roll);
    draw_text(52, 70, pbuf, g_duel.last_p_roll == 20 ? COL_GOLD : COL_WHITE, 2);

    /* Enemy die */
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
    /* Wide Hearthstone-style Playmat (no left sidebar) */
    clear_screen(COL_PLAYMAT);
    fill_rect(0, 74, SCREEN_W, 2, COL_PLAYMAT_HI);

    /* Top bar: Enemy Info */
    fill_rect(0, 0, SCREEN_W, 14, COL_PANEL);
    draw_text(6, 4, OPPONENTS[g_duel.opp_idx].name, OPPONENTS[g_duel.opp_idx].accent, 1);
    char hud[48];
    snprintf(hud, sizeof(hud), "LP:%d  M:%d/%d  T:%d",
             g_duel.e_life, g_duel.e_mana, g_duel.e_max_mana, g_duel.turn_num);
    draw_text(110, 4, hud, COL_WHITE, 1);

    /* Enemy Trap Zones (3) */
    for (int i = 0; i < NUM_TRAP_ZONES; i++) {
        int x = 58 + i * 44;
        fill_rect(x, 18, 34, 14, COL_PANEL);
        draw_rect_border(x, 18, 34, 14, g_duel.e_traps[i] ? COL_PURPLE_90S : COL_BORDER);
    }

    /* Enemy Creature Zones (5) */
    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        int x = 14 + i * 44;
        bool sel = (g_duel.cur_zone == 2 && g_duel.cur_idx == i);
        fill_rect(x, 36, 36, 32, g_duel.e_board[i].occupied ? CARD_DB[g_duel.e_board[i].card_id].art_col : COL_PANEL);
        draw_rect_border(x, 36, 36, 32, sel ? COL_GOLD : COL_BORDER);
        if (g_duel.e_board[i].occupied) {
            char sbuf[12];
            snprintf(sbuf, sizeof(sbuf), "%d/%d", g_duel.e_board[i].atk, g_duel.e_board[i].hp);
            fill_rect(x + 2, 58, 32, 8, COL_SHADOW);
            draw_text(x + 6, 59, sbuf, COL_WHITE, 1);
        }
    }

    /* Player Creature Zones (5) */
    for (int i = 0; i < NUM_CREATURE_ZONES; i++) {
        int x = 14 + i * 44;
        bool sel = (g_duel.cur_zone == 1 && g_duel.cur_idx == i);
        fill_rect(x, 80, 36, 32, g_duel.p_board[i].occupied ? CARD_DB[g_duel.p_board[i].card_id].art_col : COL_PANEL);
        draw_rect_border(x, 80, 36, 32, sel ? COL_GOLD : COL_BORDER);
        if (g_duel.p_board[i].occupied) {
            char sbuf[12];
            snprintf(sbuf, sizeof(sbuf), "%d/%d", g_duel.p_board[i].atk, g_duel.p_board[i].hp);
            fill_rect(x + 2, 102, 32, 8, COL_SHADOW);
            draw_text(x + 6, 103, sbuf, g_duel.p_board[i].can_attack ? COL_GREEN_VIB : COL_MUTED, 1);
        }
    }

    /* Player Trap Zones (3) */
    for (int i = 0; i < NUM_TRAP_ZONES; i++) {
        int x = 58 + i * 44;
        fill_rect(x, 115, 34, 10, COL_PANEL);
        draw_rect_border(x, 115, 34, 10, g_duel.p_traps[i] ? COL_PURPLE_90S : COL_BORDER);
    }

    /* Bottom Bar: Player Hand + Corner Badges */
    fill_rect(0, 128, SCREEN_W, 32, COL_PANEL);
    snprintf(hud, sizeof(hud), "LP:%d", g_duel.p_life);
    draw_text(4, 134, hud, COL_GREEN_VIB, 1);
    snprintf(hud, sizeof(hud), "M:%d/%d", g_duel.p_mana, g_duel.p_max_mana);
    draw_text(4, 145, hud, COL_ELEC_BLUE, 1);

    for (int i = 0; i < g_duel.p_hand_count; i++) {
        int x = 44 + i * 26;
        bool sel = (g_duel.cur_zone == 0 && g_duel.cur_idx == i);
        int y = sel ? 125 : 131;
        uint8_t cid = g_duel.p_hand[i];
        fill_rect(x, y, 23, 26, CARD_DB[cid].art_col);
        draw_rect_border(x, y, 23, 26, sel ? COL_GOLD : COL_SHADOW);
        char cbuf[4];
        snprintf(cbuf, sizeof(cbuf), "%d", CARD_DB[cid].cost);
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
    char buf[40];
    snprintf(buf, sizeof(buf), "GOLD EARNED: +%lu", (unsigned long)g_duel.last_gold_won);
    draw_text(68, 78, buf, COL_GOLD, 1);
    snprintf(buf, sizeof(buf), "TURNS: %d", g_duel.turn_num);
    draw_text(92, 92, buf, COL_WHITE, 1);
    draw_text(64, 120, "A/B: CONTINUE", COL_MUTED, 1);
}

/* ---- 9-Page Record Book Renderer ---- */
static void render_card_spotlight_page(const char *title, CardType type) {
    int cid = find_most_played_by_type(type);
    const CardDef *c = &CARD_DB[cid];
    uint32_t plays = g_save.card_plays[cid];

    draw_text(16, 18, title, COL_GOLD, 1);
    /* Vertical 3:4 art frame (48x64 exact GBA target ratio) */
    fill_rect(22, 34, 60, 80, c->art_col);
    draw_rect_border(22, 34, 60, 80, c->rarity == RAR_PRISMATIC ? COL_PRISMATIC : COL_GOLD);
    draw_text(30, 68, "48X64", COL_SHADOW, 1);

    draw_text(96, 36, c->name, COL_WHITE, 1);
    const char *rnames[4] = { "COMMON", "RARE", "ULTRA", "PRISMATIC" };
    draw_text(96, 48, rnames[c->rarity], c->rarity == RAR_PRISMATIC ? COL_PRISMATIC : COL_CYAN, 1);

    char buf[32], nbuf[16];
    fmt_big_num(nbuf, sizeof(nbuf), plays);
    snprintf(buf, sizeof(buf), "PLAYED: %s", nbuf);
    draw_text(96, 68, buf, COL_GREEN_VIB, 1);
    snprintf(buf, sizeof(buf), "COST: %d", c->cost);
    draw_text(96, 82, buf, COL_ELEC_BLUE, 1);
    if (type == TYPE_CREATURE || type == TYPE_GEAR) {
        snprintf(buf, sizeof(buf), "ATK:%d HP:%d", c->atk, c->hp);
        draw_text(96, 94, buf, COL_ORANGE_BRT, 1);
    }
}

static void render_record_book(void) {
    clear_screen(COL_BG_DARK);
    draw_rect_border(6, 6, SCREEN_W - 12, SCREEN_H - 12, COL_PURPLE_90S);

    char buf[64], n1[16], n2[16], tbuf[16];

    switch (g_book_page) {
        case 0: { /* Page 1: Rivals Ledger */
            draw_text(16, 14, "1/9  RIVALS LEDGER", COL_GOLD, 1);
            for (int i = 0; i < NUM_OPPONENTS; i++) {
                int y = 30 + i * 24;
                fill_rect(14, y, 212, 20, COL_PANEL);
                draw_rect_border(14, y, 212, 20, OPPONENTS[i].accent);
                draw_text(20, y + 3, OPPONENTS[i].name, COL_WHITE, 1);
                draw_text(20, y + 12, OPPONENTS[i].tier, OPPONENTS[i].accent, 1);
                snprintf(buf, sizeof(buf), "W:%lu  L:%lu  STRK:%lu",
                         (unsigned long)g_save.opp_wins[i],
                         (unsigned long)g_save.opp_losses[i],
                         (unsigned long)g_save.opp_best_streak[i]);
                draw_text(94, y + 7, buf, COL_WHITE, 1);
            }
            fmt_big_num(n1, sizeof(n1), g_save.total_gold_earned);
            snprintf(buf, sizeof(buf), "TOTAL GOLD EARNED: %s", n1);
            draw_text(16, 129, buf, COL_GOLD, 1);
            break;
        }
        case 1: { /* Page 2: D20 Initiative & Ties */
            draw_text(16, 14, "2/9  D20 INITIATIVE & TIES", COL_GOLD, 1);
            uint32_t p_nat20 = g_save.player_d20_counts[19];
            uint32_t p_nat1  = g_save.player_d20_counts[0];
            uint32_t e_nat20 = g_save.enemy_d20_counts[19];
            uint32_t e_nat1  = g_save.enemy_d20_counts[0];
            snprintf(buf, sizeof(buf), "YOU  N20:%lu  N1:%lu", (unsigned long)p_nat20, (unsigned long)p_nat1);
            draw_text(16, 28, buf, COL_GREEN_VIB, 1);
            snprintf(buf, sizeof(buf), "FOE  N20:%lu  N1:%lu", (unsigned long)e_nat20, (unsigned long)e_nat1);
            draw_text(124, 28, buf, COL_ORANGE_BRT, 1);
            snprintf(buf, sizeof(buf), "TIES:%lu  BEST CHAIN:%lu",
                     (unsigned long)g_save.d20_ties, (unsigned long)g_save.best_tie_streak);
            draw_text(16, 40, buf, COL_CYAN, 1);

            /* 1-20 Bar Histogram (Player rolls) */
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
        case 2: { /* Page 3: Lifetime Totals, Packs & Timers */
            draw_text(16, 14, "3/9  LIFETIME & TIMERS", COL_GOLD, 1);
            fmt_time_hms(tbuf, sizeof(tbuf), g_save.total_playtime_sec);
            snprintf(buf, sizeof(buf), "PLAYTIME: %s", tbuf);
            draw_text(16, 30, buf, COL_WHITE, 1);

            fmt_time_ms(tbuf, sizeof(tbuf), g_save.fastest_win_sec);
            snprintf(buf, sizeof(buf), "FASTEST WIN: %s (%luT)",
                     tbuf, (unsigned long)g_save.fastest_win_turns);
            draw_text(16, 44, buf, COL_GREEN_VIB, 1);

            fmt_time_ms(tbuf, sizeof(tbuf), g_save.longest_match_sec);
            snprintf(buf, sizeof(buf), "LONGEST MATCH: %s (%luT)",
                     tbuf, (unsigned long)g_save.longest_match_turns);
            draw_text(16, 58, buf, COL_ORANGE_BRT, 1);

            fmt_big_num(n1, sizeof(n1), g_save.boosters_opened);
            fmt_big_num(n2, sizeof(n2), g_save.cards_collected_ever);
            snprintf(buf, sizeof(buf), "PACKS OPENED: %s", n1);
            draw_text(16, 78, buf, COL_ELEC_BLUE, 1);
            snprintf(buf, sizeof(buf), "CARDS EVER:   %s", n2);
            draw_text(16, 92, buf, COL_CYAN, 1);

            fmt_big_num(n1, sizeof(n1), g_save.total_damage_dealt);
            fmt_big_num(n2, sizeof(n2), g_save.biggest_single_hit);
            snprintf(buf, sizeof(buf), "DMG:%s  MAX HIT:%s", n1, n2);
            draw_text(16, 110, buf, COL_WHITE, 1);
            snprintf(buf, sizeof(buf), "SUMMONS:%lu  BEST STRK:%lu",
                     (unsigned long)g_save.creatures_summoned,
                     (unsigned long)g_save.global_best_streak);
            draw_text(16, 122, buf, COL_MUTED, 1);
            break;
        }
        case 3: { /* Page 4: THE SHINY ATOM SHRINE */
            draw_text(16, 14, "4/9  THE SHINY ATOM", COL_PRISMATIC, 1);
            if (g_save.shiny_atom_pulled) {
                fill_rect(22, 34, 60, 80, COL_PRISMATIC);
                draw_rect_border(22, 34, 60, 80, COL_GOLD);
                draw_text(30, 68, "ATOM!", COL_BG_DARK, 1);
                draw_text(96, 36, "CLAIMED!", COL_GOLD, 1);
                fmt_big_num(n1, sizeof(n1), g_save.shiny_atom_packs);
                fmt_big_num(n2, sizeof(n2), g_save.shiny_atom_cards);
                fmt_time_hms(tbuf, sizeof(tbuf), g_save.shiny_atom_time_sec);
                snprintf(buf, sizeof(buf), "PACKS: %s", n1);
                draw_text(96, 56, buf, COL_WHITE, 1);
                snprintf(buf, sizeof(buf), "CARDS: %s", n2);
                draw_text(96, 70, buf, COL_CYAN, 1);
                snprintf(buf, sizeof(buf), "TIME:  %s", tbuf);
                draw_text(96, 84, buf, COL_GREEN_VIB, 1);
            } else {
                fill_rect(22, 34, 60, 80, COL_SHADOW);
                draw_rect_border(22, 34, 60, 80, COL_MUTED);
                draw_text(44, 68, "?", COL_PRISMATIC, 2);
                draw_text(96, 36, "UNCLAIMED", COL_MUTED, 1);
                fmt_big_num(n1, sizeof(n1), g_save.boosters_opened);
                fmt_big_num(n2, sizeof(n2), g_save.cards_collected_ever);
                fmt_time_hms(tbuf, sizeof(tbuf), g_save.total_playtime_sec);
                snprintf(buf, sizeof(buf), "PACKS: %s", n1);
                draw_text(96, 56, buf, COL_WHITE, 1);
                snprintf(buf, sizeof(buf), "CARDS: %s", n2);
                draw_text(96, 70, buf, COL_CYAN, 1);
                snprintf(buf, sizeof(buf), "HUNT:  %s", tbuf);
                draw_text(96, 84, buf, COL_ORANGE_BRT, 1);
            }
            break;
        }
        case 4: render_card_spotlight_page("5/9  MOST PLAYED MONSTER", TYPE_CREATURE); break;
        case 5: render_card_spotlight_page("6/9  MOST PLAYED SPELL",   TYPE_SPELL);    break;
        case 6: render_card_spotlight_page("7/9  MOST PLAYED GEAR",    TYPE_GEAR);     break;
        case 7: render_card_spotlight_page("8/9  MOST PLAYED TRAP",    TYPE_TRAP);     break;
        case 8: { /* Page 9: Prismatic / Chase Counter */
            draw_text(16, 14, "9/9  CHASE COUNTER", COL_PRISMATIC, 1);
            fmt_big_num(n1, sizeof(n1), g_save.chase_dry_packs);
            fmt_big_num(n2, sizeof(n2), g_save.chase_dry_cards);
            snprintf(buf, sizeof(buf), "DRY STREAK PACKS: %s", n1);
            draw_text(16, 38, buf, COL_ORANGE_BRT, 1);
            snprintf(buf, sizeof(buf), "DRY STREAK CARDS: %s", n2);
            draw_text(16, 54, buf, COL_WHITE, 1);
            fmt_big_num(n1, sizeof(n1), g_save.total_chase_pulls);
            snprintf(buf, sizeof(buf), "TOTAL CHASE PULLS: %s", n1);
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
        char buf[40];
        snprintf(buf, sizeof(buf), "YOUR GOLD: %lu", (unsigned long)g_save.gold);
        draw_text(22, 42, buf, COL_GREEN_VIB, 1);

        for (int q = 1; q <= MAX_BATCH_PACKS; q++) {
            int y = 62 + (q - 1) * 20;
            bool sel = (q == g_pack_batch_qty);
            fill_rect(22, y, 196, 16, sel ? COL_PURPLE_90S : COL_PANEL);
            draw_rect_border(22, y, 196, 16, sel ? COL_GOLD : COL_BORDER);
            snprintf(buf, sizeof(buf), "%d PACK%s (%d CARDS)  %luG%s",
                     q, q > 1 ? "S" : "", q * PACK_SIZE,
                     (unsigned long)batch_cost(q),
                     q == 3 ? " SAVE!" : "");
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
            char line[36];
            snprintf(line, sizeof(line), "%2d. %s", idx + 1, c->name);
            draw_text(20, 30 + i * 10, line, col, 1);
        }
        draw_text(18, 136, "UP/DN: SCROLL   B: DONE", COL_MUTED, 1);
    }
}

/* =========================================================================
 *  MAIN LOOP
 * ========================================================================= */
int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    save_load();

    while (1) {
        wait_vblank();
        poll_input();
        g_frame_count++;
        /* Mix RNG lightly with frame activity on user presses */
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
                    /* Middle-guided D-pad movement */
                    if (g_keys_down & KEY_LEFT) {
                        if (g_duel.cur_idx > 0) g_duel.cur_idx--;
                    }
                    if (g_keys_down & KEY_RIGHT) {
                        int max_i = (g_duel.cur_zone == 0) ? g_duel.p_hand_count - 1 : NUM_CREATURE_ZONES - 1;
                        if (g_duel.cur_idx < max_i) g_duel.cur_idx++;
                    }
                    if (g_keys_down & KEY_UP && g_duel.cur_zone < 2) {
                        g_duel.cur_zone++;
                        if (g_duel.cur_idx >= NUM_CREATURE_ZONES) g_duel.cur_idx = 2; /* middle-guided */
                    }
                    if (g_keys_down & KEY_DOWN && g_duel.cur_zone > 0) {
                        g_duel.cur_zone--;
                        if (g_duel.cur_zone == 0 && g_duel.cur_idx >= g_duel.p_hand_count) {
                            g_duel.cur_idx = g_duel.p_hand_count > 0 ? g_duel.p_hand_count - 1 : 0;
                        }
                    }
                    /* Play card from hand or attack from board */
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
                                /* Remove card from hand */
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
                    /* B ends turn quickly in skeleton build */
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
                        g_surrender_cursor = 1; /* Default NO */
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
