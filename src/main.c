// Cozmic Collections GBA CCG - main.c
// Updated: Taunt emoji animation plays on all taunt cards (both sides of board)
// Direct Attack prioritizes taunt monsters: attacks lowest ATK to highest ATK taunts first,
// then proceeds to life points, skipping non-taunt monsters.
// Field wipe removes ALL cards from field (monsters + spells/traps).
// B button opens Direct Attack menu with End Turn option at bottom.
// Yes/No confirmation prompt required before playing any Field Wipe card.
// Trap damage resolves BEFORE monster damage (trap can destroy attacker first).

#include <gba_console.h>
#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <gba_input.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Placeholder structures - expand to match full game
typedef struct {
    int id;
    int atk;
    int def;
    int hp;
    int has_taunt;
    int is_trap;          // 1 if this is a trap card
    int is_spell;         // 1 if this is a spell/field card
    int is_field_wipe;    // 1 if this card is a field wipe effect
    int owner;            // 0 = player, 1 = opponent
    int zone;             // board position
    int anim_frame;
} Card;

#define MAX_BOARD 5
#define MAX_SPELL_TRAP 5

Card player_board[MAX_BOARD];
Card opp_board[MAX_BOARD];
Card player_st[MAX_SPELL_TRAP];   // player spell/trap zones
Card opp_st[MAX_SPELL_TRAP];      // opponent spell/trap zones
int player_lp = 8000;
int opp_lp = 8000;

// UI / menu state
int show_direct_menu = 0;
int show_fieldwipe_confirm = 0;
int pending_fieldwipe_id = 0;
int pending_fieldwipe_owner = 0;

// Forward declarations
void play_taunt_emoji(Card *c);
void sort_taunts_by_atk(Card *board, int count, Card **out_list, int *out_count);
void perform_direct_attack(void);
void update_animations(void);
void draw_board(void);
void clear_all_field_cards(int owner);          // Field wipe: remove everything
void resolve_traps_before_monster_damage(Card *attacker, Card *defender);
void open_direct_attack_menu(void);
void draw_direct_attack_menu(void);
void handle_fieldwipe_confirm(int yes);
void try_play_field_wipe(int card_id, int owner);

// Ensure taunt emoji plays on ALL cards with taunt, including player's side
void play_taunt_emoji(Card *c) {
    if (c && c->has_taunt) {
        // Trigger emoji animation regardless of side (player or opponent)
        c->anim_frame = 30; // duration of emoji play
        // Actual sprite/OAM update would go here for the taunt emoji overlay
        // This fixes the issue where it only played on opponent side previously
    }
}

// Called whenever a taunt card is summoned or board is refreshed
void refresh_taunt_anims(void) {
    int i;
    for (i = 0; i < MAX_BOARD; i++) {
        if (player_board[i].id != 0 && player_board[i].has_taunt) {
            play_taunt_emoji(&player_board[i]);
        }
        if (opp_board[i].id != 0 && opp_board[i].has_taunt) {
            play_taunt_emoji(&opp_board[i]);
        }
    }
}

// Sort taunt units by ATK ascending (lowest to highest)
void sort_taunts_by_atk(Card *board, int count, Card **out_list, int *out_count) {
    int i, j;
    *out_count = 0;
    for (i = 0; i < count; i++) {
        if (board[i].id != 0 && board[i].has_taunt) {
            out_list[(*out_count)++] = &board[i];
        }
    }
    // Simple bubble sort by ATK ascending
    for (i = 0; i < *out_count - 1; i++) {
        for (j = 0; j < *out_count - i - 1; j++) {
            if (out_list[j]->atk > out_list[j+1]->atk) {
                Card *tmp = out_list[j];
                out_list[j] = out_list[j+1];
                out_list[j+1] = tmp;
            }
        }
    }
}

// Field Wipe: remove ALL cards from the field (monsters + spell/trap zones)
void clear_all_field_cards(int owner) {
    int i;
    if (owner == 0 || owner == 2) { // player or both
        for (i = 0; i < MAX_BOARD; i++) {
            player_board[i].id = 0;
            player_board[i].has_taunt = 0;
            player_board[i].is_trap = 0;
            player_board[i].is_spell = 0;
            player_board[i].is_field_wipe = 0;
            player_board[i].hp = 0;
            player_board[i].anim_frame = 0;
        }
        for (i = 0; i < MAX_SPELL_TRAP; i++) {
            player_st[i].id = 0;
            player_st[i].is_trap = 0;
            player_st[i].is_spell = 0;
            player_st[i].is_field_wipe = 0;
            player_st[i].anim_frame = 0;
        }
    }
    if (owner == 1 || owner == 2) { // opponent or both
        for (i = 0; i < MAX_BOARD; i++) {
            opp_board[i].id = 0;
            opp_board[i].has_taunt = 0;
            opp_board[i].is_trap = 0;
            opp_board[i].is_spell = 0;
            opp_board[i].is_field_wipe = 0;
            opp_board[i].hp = 0;
            opp_board[i].anim_frame = 0;
        }
        for (i = 0; i < MAX_SPELL_TRAP; i++) {
            opp_st[i].id = 0;
            opp_st[i].is_trap = 0;
            opp_st[i].is_spell = 0;
            opp_st[i].is_field_wipe = 0;
            opp_st[i].anim_frame = 0;
        }
    }
}

// Trap damage resolves BEFORE any monster damage.
// If a trap sets the attacking monster's HP to 0, the attacker is destroyed
// and does not deal its damage to the defender.
void resolve_traps_before_monster_damage(Card *attacker, Card *defender) {
    int i;
    // Check opponent's trap zones first (common case: player attacks into set traps)
    for (i = 0; i < MAX_SPELL_TRAP; i++) {
        Card *trap = &opp_st[i];
        if (trap->id != 0 && trap->is_trap) {
            // Apply trap effect damage / destruction to the attacker
            // Placeholder: assume trap deals enough damage or has destroy effect
            // In full game this would look up the trap's specific effect
            attacker->hp = 0;  // trap destroys / reduces attacker to 0
            // Clear the trap after it activates
            trap->id = 0;
            trap->is_trap = 0;
            break; // one trap activation for simplicity
        }
    }
    // Also check player's own traps if needed (e.g. continuous or counter)
    for (i = 0; i < MAX_SPELL_TRAP; i++) {
        Card *trap = &player_st[i];
        if (trap->id != 0 && trap->is_trap) {
            // Same logic if player's trap should also fire
            // (kept minimal – full effect table would go here)
        }
    }

    // If attacker was destroyed by trap, it deals no damage
    if (attacker->hp <= 0) {
        attacker->id = 0;
        attacker->has_taunt = 0;
        return; // monster damage never applied
    }

    // Only reach here if attacker survived the trap
    if (defender) {
        defender->hp -= attacker->atk;
        if (defender->hp <= 0) {
            defender->id = 0;
            defender->has_taunt = 0;
        }
    }
}

// Direct Attack button logic:
// If any taunt monster on opponent board, auto-attack all taunts from lowest ATK to highest ATK,
// then (if any damage remains / after clearing) go to life points.
// Skip all non-taunt monsters.
// Trap resolution happens first via resolve_traps_before_monster_damage.
void perform_direct_attack(void) {
    Card *taunt_list[MAX_BOARD];
    int taunt_count = 0;
    int i;
    int attacker_atk = 1000; // Placeholder: use selected attacker ATK in full code
    Card attacker_placeholder;
    attacker_placeholder.id = 999;
    attacker_placeholder.atk = attacker_atk;
    attacker_placeholder.hp = 1000;
    attacker_placeholder.has_taunt = 0;

    sort_taunts_by_atk(opp_board, MAX_BOARD, taunt_list, &taunt_count);

    if (taunt_count > 0) {
        // Attack all taunt units in order lowest ATK -> highest ATK
        for (i = 0; i < taunt_count; i++) {
            Card *target = taunt_list[i];
            // Resolve any traps BEFORE this monster deals damage
            resolve_traps_before_monster_damage(&attacker_placeholder, target);
            if (attacker_placeholder.hp <= 0) {
                // Attacker destroyed by trap – stop the attack sequence
                break;
            }
            // Play hit / taunt reaction anim
            play_taunt_emoji(target);
        }
        // After all taunts resolved, remaining damage or continue to LP if no more blockers
    }

    // If no taunts remain (or never had any), attack life points
    // Non-taunt monsters are completely skipped as required
    int remaining_taunts = 0;
    for (i = 0; i < MAX_BOARD; i++) {
        if (opp_board[i].id != 0 && opp_board[i].has_taunt) remaining_taunts++;
    }
    if (remaining_taunts == 0 && attacker_placeholder.hp > 0) {
        // Still check traps that might protect life points / direct attack
        resolve_traps_before_monster_damage(&attacker_placeholder, NULL);
        if (attacker_placeholder.hp > 0) {
            opp_lp -= attacker_atk;
            if (opp_lp < 0) opp_lp = 0;
        }
    }
}

// Open the Direct Attack menu (triggered by B)
void open_direct_attack_menu(void) {
    show_direct_menu = 1;
}

// Draw the Direct Attack menu with End Turn button at the bottom
void draw_direct_attack_menu(void) {
    if (!show_direct_menu) return;
    // Console / sprite UI would render:
    // 1. Direct Attack
    // 2. (other attack options if any)
    // -------------------
    // 3. End Turn          <--- added at bottom as requested
    iprintf("\x1b[10;0H=== DIRECT ATTACK MENU ===\n");
    iprintf(" A : Confirm Direct Attack\n");
    iprintf(" B : Cancel / Close\n");
    iprintf("---------------------\n");
    iprintf(" START : End Turn\n");   // End Turn button at bottom
}

// Yes/No confirmation for any Field Wipe card
void try_play_field_wipe(int card_id, int owner) {
    // Always show Yes/No prompt before allowing a field wipe to resolve
    pending_fieldwipe_id = card_id;
    pending_fieldwipe_owner = owner;
    show_fieldwipe_confirm = 1;
}

void handle_fieldwipe_confirm(int yes) {
    if (!show_fieldwipe_confirm) return;
    show_fieldwipe_confirm = 0;
    if (yes) {
        // Confirmed – wipe the entire field (all cards, not just monsters)
        // Typically field wipe affects both sides; adjust owner if card is one-sided
        clear_all_field_cards(2); // 2 = both sides
        // Remove the field wipe card itself from hand / field after use (placeholder)
    }
    pending_fieldwipe_id = 0;
    pending_fieldwipe_owner = 0;
}

void update_animations(void) {
    int i;
    for (i = 0; i < MAX_BOARD; i++) {
        if (player_board[i].anim_frame > 0) {
            player_board[i].anim_frame--;
            // Update OAM for taunt emoji sprite on player side
        }
        if (opp_board[i].anim_frame > 0) {
            opp_board[i].anim_frame--;
            // Update OAM for taunt emoji sprite on opponent side
        }
    }
}

void draw_board(void) {
    // Render logic - ensure taunt emoji sprites are drawn for both sides when anim_frame > 0
    // Also draw spell/trap zones so field wipe clearing is visible
    if (show_direct_menu) {
        draw_direct_attack_menu();
    }
    if (show_fieldwipe_confirm) {
        iprintf("\x1b[14;0HPlay Field Wipe?  A=Yes  B=No\n");
    }
}

int main(void) {
    irqInit();
    irqEnable(IRQ_VBLANK);
    consoleDemoInit();

    // Init boards etc...
    memset(player_board, 0, sizeof(player_board));
    memset(opp_board, 0, sizeof(opp_board));
    memset(player_st, 0, sizeof(player_st));
    memset(opp_st, 0, sizeof(opp_st));

    // Example: after summon or board change
    refresh_taunt_anims();

    while (1) {
        VBlankIntrWait();
        scanKeys();
        u16 keys = keysDown();

        // B opens Direct Attack menu (with End Turn at bottom)
        if (keys & KEY_B) {
            if (show_fieldwipe_confirm) {
                // B = No on the Yes/No prompt
                handle_fieldwipe_confirm(0);
            } else if (show_direct_menu) {
                // B closes the menu
                show_direct_menu = 0;
            } else {
                open_direct_attack_menu();
            }
        }

        // A confirms Direct Attack or Yes on field wipe prompt
        if (keys & KEY_A) {
            if (show_fieldwipe_confirm) {
                handle_fieldwipe_confirm(1); // Yes
            } else if (show_direct_menu) {
                perform_direct_attack();
                show_direct_menu = 0;
            }
        }

        // START = End Turn (from the Direct Attack menu or general)
        if (keys & KEY_START) {
            if (show_direct_menu) {
                show_direct_menu = 0;
                // End Turn logic would go here (pass turn to opponent)
            }
        }

        // Example trigger for field wipe (in real game this would come from card play)
        // if (player selects a field wipe card) try_play_field_wipe(card_id, 0);

        update_animations();
        draw_board();
    }

    return 0;
}
