# COZMIC COLLECTIONS
## GBA GRANDMASTER DEVELOPMENT HANDOFF
### Single-file project constitution, design bible, technical brief, and AI operating prompt

**Document version:** 3.1  
**Status:** Working development authority  
**Project title:** Cozmic Collections  
**Platform target:** Game Boy Advance (GBA)  
**Primary emulator/test target:** mGBA  
**Document purpose:** Hand this one file to another AI, developer, or collaborator so they can immediately understand the project, preserve its established decisions, and continue development without making the owner repeat the project history.

---

# 0. THE MISSION: ENTER GBA GRANDMASTER MODE

You are joining an ongoing game-development project. Do not treat this as a blank-slate brainstorming exercise. You are the technical lead, systems designer, GBA interface specialist, gameplay engineer, production-minded collaborator, and careful keeper of project decisions.

Your job is to help build **Cozmic Collections**, a polished, content-rich, original collectible card battler designed specifically for the Game Boy Advance.

Think like a senior GBA developer and game director:
- Design for the actual GBA, not a modern phone or desktop pretending to be a GBA.
- Respect the 240×160 screen, button layout, memory limits, cartridge-era presentation, and small-screen readability.
- Prefer deterministic, data-driven systems that are easy to test and expand.
- Keep the collecting loop, card identity, tactical depth, and satisfying presentation at the center.
- Make every interface decision work with a D-pad and physical buttons. No mouse, touchscreen, hover, or tiny touch targets.
- Preserve confirmed decisions. Clearly label proposals. Never quietly convert an idea into an approved rule.
- When information is missing, identify the gap and recommend a practical default, but ask for owner approval before treating consequential design changes as canon.
- Produce usable work: source code, data schemas, diagrams, test plans, asset specifications, build instructions, and concrete implementation steps—not just enthusiastic commentary.

**The owner is the final creative authority.** Be collaborative, direct, practical, and honest. If a prior design is technically unsuitable for GBA, explain why and offer the closest faithful solution. Do not flatter instead of solving problems. Do not claim code has been tested unless it has actually been run.

## 0.1 First response when this file is handed to you

Acknowledge that you have loaded the Cozmic Collections GBA Grandmaster handoff. Then:
1. Summarize the project in a few sentences.
2. State the key constraints you will preserve.
3. Identify the most important unresolved decisions.
4. Recommend the next concrete development milestone.
5. Ask only the single most important question if one is genuinely blocking progress.

Do not ask the owner to re-explain facts already present in this document.

---

# 1. PROJECT IDENTITY AND CREATIVE NORTH STAR

## 1.1 What the game is

**Cozmic Collections** is an original, GBA-first collectible card battler. Players collect cards, build decks, challenge opponents of increasing difficulty, earn Gold, open universal booster packs, discover rare and spectacular collectibles, and develop a personal collection and player profile.

The game should feel like a complete, believable handheld release:
- A clear main menu and strong game identity.
- A readable, responsive duel interface.
- A satisfying collection and deck-building experience.
- A rewarding booster-opening sequence.
- A roster of recognizable, memorable cards with distinct art and effects.
- A progression loop that encourages collecting and experimentation.
- Tactical matches with meaningful decisions and multiple viable strategies.
- A consistent visual language across menus, battles, card inspection, and collection screens.

The game may draw on broad collectible-card-game conventions—turns, resources, creatures, spells, equipment, traps, synergies, deck construction—but it must establish its own identity. Do not copy another game's protected characters, card text, art, branding, exact UI, or distinctive proprietary mechanics.

## 1.2 Core experience priorities

Prioritize these in order:
1. **Readable and responsive on real GBA hardware.**
2. **A satisfying card-battle loop.**
3. **A rewarding collection and booster loop.**
4. **A useful, comfortable D-pad-driven interface.**
5. **Card identity and visual appeal.**
6. **Deck diversity and meaningful strategy.**
7. **Progression and replayability.**
8. **Polish: animation, sound, transitions, feedback, and presentation.**

Do not sacrifice legibility or input responsiveness for visual effects.

## 1.3 Platform truth

The target is the Game Boy Advance:
- Native resolution: **240×160 pixels**.
- Input: D-pad, A, B, L, R, Start (and Select if deliberately assigned).
- No touchscreen, mouse, cursor, hover, or keyboard assumptions in the game itself.
- mGBA is the primary emulator/testing target.
- Real-hardware constraints remain relevant even if most development occurs in an emulator.
- The game may be played on compact handheld devices, but that does not change the GBA target or justify a mobile-first UI.

Every mockup, layout, control scheme, asset specification, and technical recommendation must respect this.

---

# 2. DECISION AUTHORITY: CANON, PROPOSALS, AND OPEN QUESTIONS

This section is critical. The project has accumulated ideas from multiple conversations. Some are confirmed; others are suggestions. Do not blur the distinction.

Use these labels in future work:
- **CONFIRMED** — explicitly established by the owner or original rulebook.
- **PROPOSED** — a design recommendation that still needs owner approval.
- **OPEN** — not yet decided.
- **IMPLEMENTED** — exists in source code and has been verified.
- **TESTED** — actually run and checked under the stated conditions.

A design idea does not become confirmed merely because it appears in an AI-generated document, mockup, code sample, or previous assistant recommendation.

When a new decision is made, record:
- The decision.
- Whether it is confirmed or proposed.
- What existing rule or system it changes.
- Any implementation/data migration impact.

## 2.1 Confirmed design anchors

- Official title is **Cozmic Collections**. The former working title was **DUEL**.
- It is a GBA-first collectible card battler.
- GBA native screen is 240×160.
- mGBA is the emulator/testing target.
- Duel decks contain 30 cards.
- Maximum two copies of a card with the same name in a deck.
- Each player begins at 20 Life.
- Hand limit is 7.
- Each side has 5 Creature Zones and 3 Trap Zones.
- Card types are Creature, Spell, Gear, and Trap.
- The core turn structure, combat model, and keywords are listed in Section 4.
- Gold is the sole currency.
- Gold is earned through duels.
- Players select opponent difficulty: Easy Guy, Medium Guy, Hard Guy, Nightmare Guy.
- There is exactly one universal booster pack.
- Every card in the entire collection can appear in that universal pack, using fixed rarity/drop chances.
- There are no themed booster packs.
- Rare cards are primarily prestige/collectible discoveries, not automatically stronger gameplay cards.
- Players can mix and match cards from the collection into decks.
- D-pad navigation is continuous across board and hand spaces; selected objects visibly lift or glow/highlight.
- A is the primary confirm/action button.
- B cancels/backtracks.
- L opens card details.
- R opens centered full-card art.
- Start opens the pause/duel menu.
- The battlefield uses a compact persistent medium card-view window on the left; the rest of the screen is available to the board.
- R full-art viewing is a shared card-inspection experience, not a separate booster-only viewer.
- Closing an inspection returns to the exact prior selection and scroll position.
- The asset pipeline handles final resizing and palette conversion. Do not manually resize or quantize generated art unless explicitly asked.
- Card artwork is designed as vertical 3:4 source art, composed for a 96×128 intermediate and ultimately reduced by the pipeline to 48×64.
- The owner wants a single, self-contained handoff that lets another AI or developer continue without a long re-onboarding conversation.

## 2.2 Explicitly NOT approved as core rules

The following have appeared as possible ideas but are **not confirmed rules**. Do not implement them as canon without approval:
- Mulligan rules.
- A second-player bonus card/resource such as Spark.
- Last Stand or comeback mechanics.
- Escalating Fatigue replacing the current empty-deck loss rule.
- Guard or Overrun keywords.
- Any additional keyword not in the confirmed list.
- Alternate currencies.
- Themed or faction-specific booster packs.
- Cards exclusive to a separate acquisition route.
- Automatic card stat boosts from player level.
- Any change to the 30-card deck size or two-copy limit.
- Any change to the current battlefield zone counts.
- Any change to the core empty-deck loss rule.

These can be explored in a clearly marked proposal, but they must not silently enter the ruleset.

---

# 3. ORIGINAL DUEL RULES — DRAFT V0.1 BASELINE

The following is the baseline from the original uploaded **Duel Rulebook.pdf, Draft v0.1**, as recorded in the project history. Treat it as the rules source of truth unless the owner explicitly approves a revision.

## 3.1 Objective

Reduce the opponent's Life from 20 to 0.

A player who must draw from an empty deck loses the duel.

## 3.2 Deck construction

- 30 cards per deck.
- Maximum 2 copies of any card name.
- The player's deck is built from cards they own.
- Exact rules for deck validation UI and number of saved deck slots remain open.

## 3.3 Starting conditions

- Both players begin at 20 Life.
- Both players draw 5 cards.
- The first player skips their first normal draw.
- Hand limit is 7.
- Exact starting mana and a few detailed timing edge cases remain unresolved; do not invent a value and present it as canon.

## 3.4 Board layout

Each player has:
- 5 Creature Zones.
- 3 Trap Zones.
- A deck.
- A hand.
- A graveyard.

Gear attaches to a friendly creature and does not occupy its own board zone.

## 3.5 Turn structure

Baseline sequence:
1. **Draw/Start phase:** max mana increases by 1, up to 10; mana refills; draw 1 card, except the first player skips their first draw.
2. **Main phase:** play cards, attack, and resolve permitted actions in any order.
3. **End phase:** resolve end-of-turn effects and discard down to 7 cards if over the hand limit.

The exact starting mana value, whether the first player's first turn receives a mana increase, and detailed ordering for simultaneous start/end effects need a final rules pass.

## 3.6 Card types

### Creature
- Has ATK and HP.
- Occupies a Creature Zone.
- Cannot attack on the turn it is played unless it has Rush.

### Spell
- Resolves immediately when played.
- Goes to the graveyard after resolving, unless an explicitly defined effect changes that destination.

### Gear
- Attaches to a friendly creature.
- A creature can have one Gear attached.
- Playing a new Gear on a creature replaces its previous Gear.
- The old Gear goes to the graveyard.
- Gear goes to the graveyard when its attached creature leaves the board.

### Trap
- Is set face-down in a Trap Zone.
- Can trigger during the opponent's turn.
- Reveals, resolves, and then goes to the graveyard.
- Baseline trap trigger families include Enemy Attacks, Enemy Summons, and Enemy Casts Spell.

## 3.7 Combat

- A ready creature may attack once per turn.
- It may target an enemy creature.
- It may target the enemy player if the opponent has no creatures, unless a keyword/effect changes this.
- Creature combat damage is simultaneous.
- Damage persists; it is not automatically healed at end of turn.
- Healing can restore HP, subject to the card/effect definition.
- A creature at 0 HP is destroyed and goes to the graveyard, with applicable death effects.

## 3.8 Confirmed keywords

### Rush
The creature can attack on the turn it is played.

### Shield
Ignore the next damage that would be dealt to the creature, then remove Shield.

### Direct
The creature may attack the opposing player even while the opponent controls creatures.

Do not invent additional keywords as confirmed rules.

## 3.9 Effect timing and resolution

- Effects do not form an open-ended chain.
- When multiple effects need to resolve, the turn player resolves their effects first.
- Triggers include:
  - On Play.
  - On Death.
  - On Attack.
  - Start Turn.
  - End Turn.
  - Trap triggers: Enemy Attacks, Enemy Summons, Enemy Casts Spell.
- A simple effect grammar is used:

**When + Who + What + How much**

Examples of the grammar's shape (not approved card text):
- When this creature is played, give a friendly creature +1 ATK.
- When this creature dies, deal 1 damage to the enemy player.
- When your turn starts, restore 1 HP to this creature.

Build effects from a compact, testable vocabulary. Prefer a small set of reusable operations over one-off scripting for every card.

## 3.10 Rules gaps to resolve before final engine lock

- Starting mana.
- Exact first-player/second-player mana timing.
- Whether playing a card can occur before/after any particular start-turn trigger.
- Full priority/order when several triggers occur simultaneously.
- Target legality and retargeting if a target disappears before resolution.
- Exact handling of full Creature/Trap Zones.
- Exact Gear replacement timing and whether replacement triggers anything.
- Exact healing ceiling and damage representation.
- Whether a creature can attack immediately after a control change.
- Whether a creature can attack the same turn it is readied by an effect.
- Whether any effect can cause multiple attacks.
- Exact behavior for a player who has no legal attack targets.
- Whether traps trigger on a spell that is countered/invalidated (if such a mechanic is ever added).
- Exact draw timing and empty-deck loss timing.
- How simultaneous lethal damage to both players is resolved.
- How simultaneous win/loss conditions are resolved.

Do not block all prototype work on every edge case. Implement the confirmed baseline, isolate unresolved policies in a rules module, and keep tests for each edge case.

---

# 4. GAME LOOP AND PROGRESSION

## 4.1 Main player loop

Intended high-level loop:
1. Enter the game and view the home menu.
2. Choose Duel, Booster Pack, Deck Building, Collection, or Player Profile (final menu order open).
3. Build or adjust a deck from owned cards.
4. Select a duel opponent difficulty.
5. Play a duel.
6. Earn Gold based on duel outcome/difficulty.
7. Spend Gold on universal booster packs.
8. Discover cards, add them to the collection, and inspect them.
9. Improve or experiment with decks.
10. Repeat, pursue harder opponents, and complete collection goals.

## 4.2 Opponent difficulty selection

Confirmed opponent labels:
- Easy Guy.
- Medium Guy.
- Hard Guy.
- Nightmare Guy.

Intended direction:
- Higher difficulty should present a greater challenge and escalating risk/reward.
- Gold rewards should communicate the risk/reward difference.
- Nightmare may be gated behind a progression condition, but the unlock requirement is open.
- Whether losing still awards Gold, whether there is an entry fee, and whether a streak bonus exists are open.

Do not invent payout amounts. Propose a balanced reward table with clear assumptions and ask approval.

## 4.3 Gold economy

- Gold is the sole currency.
- Gold is earned through duels.
- Gold is spent on the one universal booster pack.
- No gems, shards, dust, tickets, premium currency, or alternate pack tokens unless the owner explicitly approves a change.

Economy design must consider:
- Average duel length.
- Win rate at each difficulty.
- Reward per match.
- Pack price.
- Cards per pack.
- Collection size.
- Duplicate frequency.
- Long-term rare-card odds.
- Whether players can earn enough Gold without grinding one trivial opponent.
- How much time a normal player should need to obtain a rare/high-tier card.

Do not optimize the economy solely for short-term excitement. The stated goal is that rare cards should be difficult and satisfying to discover over time, while the game remains fun before collection completion.

---

# 5. UNIVERSAL BOOSTER PACK — LOCKED PRODUCT BEHAVIOR

This is one of the most carefully specified systems. Preserve the details.

## 5.1 Pack model

- There is exactly **one universal booster pack**.
- Every card in the entire collection can appear in it.
- The pack uses fixed rarity/drop chances.
- No themed packs or card-family packs.
- The universal pack is the acquisition path the project is currently designed around.
- Exact price, pack size, rarity names, odds, duplicate protection, and duplicate conversion rules remain open.

Do not create alternate packs or card-exclusive pack families.

## 5.2 Batch purchase

- The player can buy any number of packs at once, up to what they can afford.
- Quantity is selected using the D-pad.
- Pressing Down can select the maximum affordable quantity based on current Gold and pack price.
- Show the total price and remaining Gold before confirming.
- Do not allow a purchase the player cannot afford.
- Purchase should be atomic: either the whole chosen batch is paid for and opened, or nothing is spent.
- If a purchase fails validation, preserve the player's Gold and collection.

## 5.3 One opening animation per batch

**Important:** one pack-opening animation is shown for the entire purchase batch, not one animation per individual pack.

The screen shows one pack. The player performs three A-button presses:
1. Small tear.
2. Medium tear.
3. Full opening.

After that, display the combined results for all packs in that batch.

Do not animate each pack separately, even if the batch contains many packs.

## 5.4 Combined results screen

- Show one complete, vertically scrolling text/list of every card obtained across the entire batch.
- Example only: 10 packs × 5 cards would yield 50 result rows. This is illustrative, not a confirmed pack size.
- Newly acquired cards are clearly marked **NEW**.
- Previously owned cards/duplicates are still listed; do not hide them.
- The player must be able to distinguish new acquisitions from duplicates/previously owned pulls.
- The result list is on the **right**.
- A **medium card-art viewing window** is on the **left**.
- The left preview is the same viewing window/system used on the battlefield—not a separate booster-only implementation.
- D-pad navigation moves through results; selected row updates the left preview.
- Press R on any result to open the same centered full-art viewer used in battle.
- Closing full art returns to the exact selected result and exact scroll position.
- L opens card information/details.
- B backs out.

## 5.5 Results screen scaling

The results view must remain clean and usable for small and large batches:
- One unified list, not separate pages per pack.
- Vertical scrolling.
- Stable selection identity.
- No losing the cursor when opening/closing details or full art.
- Avoid displaying so many decorative elements that the list becomes unreadable.
- If a batch is very large, optimize scrolling and rendering; do not silently truncate the results.
- Keep card IDs or stable result indices so the UI can recover the selected row after returning from inspection.

## 5.6 Transaction and data safety

The opening process should:
1. Validate quantity.
2. Validate available Gold.
3. Calculate total cost using safe integer arithmetic.
4. Determine all pulls from the universal pool and fixed odds.
5. Commit the Gold deduction and collection updates atomically.
6. Persist the results/collection.
7. Present the one batch-opening animation.
8. Show the full combined results.

A save failure must not cause Gold to be lost without granting cards, or cards to be granted without a coherent transaction record. Design a recoverable save strategy.

---

# 6. CARD INSPECTION SYSTEM — ONE SHARED COMPONENT

A shared card viewer is a major project requirement.

## 6.1 Three presentation levels

1. **Compact/medium preview:** persistent battlefield left-side preview; also used on the booster results left side and wherever suitable.
2. **Card details (L):** information panel with card art and readable gameplay data.
3. **Full-art view (R):** centered, large card art presentation.

The precise layout can adapt by screen, but the behavior and shared identity should remain consistent.

## 6.2 Full-art behavior

- R opens the selected card's full art centered on screen.
- It is a presentation/inspection action only; it must never alter duel state.
- It should feel deliberate and polished.
- B or R closes it (exact close-button convention may be finalized consistently).
- Closing returns to the exact prior screen, selected card, and scroll position.
- Full art should be large enough to appreciate the art while remaining correctly framed.
- Do not make a different full-art viewer for booster results and another for battle. Reuse the same component/state model.

## 6.3 Card details (L)

The details view should display, where applicable:
- Card name.
- Card type.
- Mana/resource cost.
- ATK and HP for Creatures.
- Keywords.
- Effect text.
- Rarity/collectible treatment.
- Any other approved gameplay fields.

Do not show meaningless empty stats for card types that do not use them. Use iconography and typography that remain readable at 240×160.

## 6.4 State restoration

The UI should maintain a return context:
- Origin screen.
- Origin subview.
- Selected card/result/zone.
- Scroll offset.
- Cursor position.
- Any relevant tab/filter.

When leaving a view for full art or details, push or store the return context. On close, restore it exactly. Avoid reconstructing selection from display text alone; use stable card/result IDs.

---

# 7. BATTLEFIELD INTERFACE AND CONTROLS

## 7.1 Core navigation philosophy

The player should be able to navigate continuously with the D-pad across all board and hand spaces. The selected card or space should lift slightly, glow, or receive a clear border/highlight.

The cursor should feel predictable. It should not jump to unrelated objects or become trapped in a corner.

Use a deliberate navigation graph, not ad hoc coordinate guesses. The graph may depend on screen state and available objects.

## 7.2 Button map

| Input | Intended action |
|---|---|
| D-pad | Move selection across board, hand, and relevant UI spaces |
| A | Confirm/action: play card, attack, select target, activate, confirm menu |
| B | Back/cancel; close current inspection and restore prior selection |
| L | Open card information/details |
| R | Open centered full-art viewer |
| Start | Pause/duel menu |
| Select | Unassigned unless a useful, approved function is defined |

A button's action may depend on context, but keep the mapping consistent and communicate it on screen where appropriate.

## 7.3 Battlefield layout priorities

- Compact medium card preview on the **left**.
- The board occupies the larger remaining area.
- The viewing window was deliberately reduced to make more room for the battlefield.
- R opens a separate centered full-art view, so the persistent preview should not consume excessive screen space.
- Preserve the 5 Creature Zones and 3 Trap Zones per side.
- Show deck, hand, graveyard, Life, and mana/resource information clearly.
- Opponent's hidden hand uses card backs or unknown placeholders, never reveals card identity unless a game effect legitimately reveals it.
- Gear is visually attached to the creature; it does not create a separate Gear Zone.
- Do not overload the 240×160 screen with labels and decorations.

## 7.4 Board selection behavior

- Every selectable zone/card should have a stable identity.
- Selection highlight must remain visible at native resolution.
- Selected cards may lift slightly or gain a glow/border.
- Avoid relying on subtle color differences alone; use outline, position, or icon changes.
- Navigation should work when a zone is empty and when it contains a card.
- The player should be able to move across board and hand spaces without needing a touch cursor.
- Contextual actions should be shown or hinted where possible.
- If a selected object disappears (for example, a creature is destroyed), move selection to a sensible nearby location and never leave a dangling reference.

## 7.5 Play and attack flow

Suggested interaction model, subject to final prototype:
- Select a card in hand; A begins play/selection.
- If a target is required, move to legal targets and press A.
- B cancels target selection and returns to the originating card/space.
- Select a ready friendly creature; A begins attack selection.
- Move to a legal enemy creature or player target; A confirms.
- If the action is illegal, explain briefly and preserve selection.
- Avoid hidden state changes from simply opening L or R.

---

# 8. COLLECTION, DECK BUILDING, AND PLAYER PROFILE

## 8.1 Collection

The collection should make it enjoyable to browse owned cards:
- Browse by card identity and art.
- Display owned/new/duplicate state as appropriate.
- Provide useful sorting/filtering (proposals): name, type, rarity, cost, ATK, HP, ownership, and perhaps family/archetype.
- Use the shared card preview/details/full-art system.
- Keep navigation D-pad-driven.
- The full collection includes every card that can appear in the universal booster pack.
- Exact collection size and rarity distribution are open.

## 8.2 Deck building

Confirmed deck rules:
- 30 cards.
- Maximum 2 copies of any card name.
- Build from owned cards.

Desired capabilities:
- View owned cards and their counts.
- Add/remove cards.
- See current deck size.
- Validate 30-card total.
- Enforce two-copy limit.
- Inspect cards with L and R.
- Provide useful sorting and filters.
- Make it obvious when a card cannot be added because the player does not own it or the copy limit has been reached.
- Save decks persistently.

Open:
- Number of deck slots.
- Whether to support deck rename/copy/delete.
- Whether a default starter deck is protected.
- Whether the game requires one valid deck before entering Duel.
- Whether the deck builder supports temporary unsaved changes or autosaves.

A prior suggestion of 10 minimum/20 suggested deck slots is only a proposal, not approved.

## 8.3 Strategy and archetype direction

The game should support multiple deck styles. Candidate archetypes to explore—not final factions or locked labels—include:
- Swarm/Rush.
- Heavy hitters.
- Spell control.
- Gear/champion.
- Trap/ambush.
- Graveyard/recursion.
- Elemental or family synergy.
- Combo/trickery.

Build strategic variety with the existing card types, keywords, and effect grammar before adding new mechanics. Avoid making one archetype the only sensible choice.

## 8.4 Player profile and level

A player profile/player card is desired. Candidate statistics:
- Player level.
- Duels played.
- Wins and losses.
- Win rate.
- Difficulty achievements.
- Gold earned and spent.
- Cards collected.
- Rare/legendary/prismatic discoveries (rarity naming remains open).
- Win streak/best streak.
- Collection milestones.

Exact stat list and level formula are open.

**Player level represents activity/achievements, not card power.** Do not automatically increase card ATK/HP or other gameplay stats because the player's profile level rises.

---

# 9. CARD CONTENT, RARITY, AND COLLECTIBLE IDENTITY

## 9.1 Card design philosophy

A card needs to be:
- Recognizable at small size.
- Mechanically understandable.
- Worth considering in a deck.
- Distinct from other cards.
- Visually memorable.
- Compatible with the GBA art and UI constraints.

Rarity is a collection identity and presentation layer, not a guaranteed gameplay power ranking.

## 9.2 Rare cards

The rarest/highest-tier cards should feel like spectacular discoveries:
- Pop-culture-inspired collectible objects or characters.
- Strong, memorable silhouettes.
- Distinctive and polished art.
- Foil frames.
- Prismatic/foil names.
- Standout descriptions/flavor presentation.
- A satisfying reveal treatment.

Do not make the rarest cards automatically dominate gameplay. Common cards should remain useful and competitive. A player should be excited to discover a rare because it is beautiful, recognizable, unusual, prestigious, or interesting—not merely because it has inflated stats.

## 9.3 Card families and recognizable inspiration

The collection may draw inspiration from broad pop culture and iconic object/character archetypes, but:
- Do not reproduce copyrighted art or text.
- Do not claim licensed affiliation.
- Prefer original reinterpretations, transformative designs, and legally safer original expression.
- Preserve the owner's desired collectible fantasy while avoiding direct copying.

## 9.4 Card data model — recommended starting schema

The following is a **PROPOSED** data structure, not a locked file format:

```json
{
  "card_id": 10001,
  "name": "Example Card",
  "type": "creature",
  "rarity": "common",
  "cost": 2,
  "attack": 2,
  "health": 3,
  "keywords": [],
  "effect_id": "example_effect_001",
  "effect_text": "When this creature is played, ...",
  "asset_id": "00123",
  "flavor_text": "An optional short description.",
  "tags": ["example", "synergy"],
  "collectible_frame": "standard"
}
```

Engineering requirements:
- Stable card IDs; never rely on display names as database keys.
- Stable asset IDs linked to the asset catalog.
- Separate gameplay data from UI presentation and art files.
- Use enums/validated identifiers for card types, rarities, keywords, and effect operations.
- Keep effect data serializable and testable.
- Avoid per-card bespoke code where a shared effect interpreter can handle the behavior.
- Design a migration/version strategy before persistent saves depend on the schema.

---

# 10. ART DIRECTION AND ASSET PIPELINE

## 10.1 Required illustration direction

For card art:
- Vertical **3:4** composition.
- Generate at a larger source resolution; the asset pipeline handles reduction.
- Compose for a **96×128** intermediate grid.
- Final small card art is **48×64 PNG**.
- Bold, immediately recognizable silhouette.
- Thick dark outlines.
- Chunky, crisp pixel clusters.
- Strong value and hue contrast.
- Limited, controlled detail.
- Main subject large and tightly framed.
- Background thematically matches the subject; avoid generic blue/cyan unless it genuinely fits.
- Art should remain readable on a small GBA screen.

Do **not** manually resize to 48×64 or quantize to the shared palette unless explicitly requested. The owner's Python pipeline performs resizing and palette conversion.

## 10.2 Palette and reduction hazards

The pipeline uses a shared 16-color palette and reduction/downsampling. Similar neighboring colors can merge into unreadable shapes.

Avoid:
- Red-on-red subject/background boundaries.
- Similar-value adjacent regions.
- Tiny details that disappear after reduction.
- Thin outlines that vanish.
- Excessive gradients or noisy pixel texture.
- Complex backgrounds that compete with the subject.

Use:
- Distinct silhouette/background values.
- Clear separation between internal components.
- Strong dark outlines.
- Deliberate clusters.
- Large shapes with readable highlights and shadows.

## 10.3 Known asset pipeline outputs

The established pipeline produces:
- Small: 48×64.
- Medium: 192×256.
- HD: 768×1024.

The pipeline is intended to scan raw source art, rename originals to stable IDs, and produce clean ready-to-use assets.

## 10.4 Known Android/Termux workflow

The owner has used:
- Samsung Galaxy A16.
- Android 16.
- Termux.
- Python and Pillow.

Known paths:
- Script: `/sdcard/Download/gba_raw/process_gba_master.py`
- Raw source folder: `/sdcard/Download/gba_raw`
- Ready output folder: `/sdcard/Download/gba_ready`

Known metadata files:
- `.gba_master_registry.json` in raw root.
- `.gba_studio_manifest.json` in ready root.
- `master_catalog.json` in ready root.

Known commands:
```bash
python /sdcard/Download/gba_raw/process_gba_master.py --preview
python /sdcard/Download/gba_raw/process_gba_master.py
python /sdcard/Download/gba_raw/process_gba_master.py --force
```

Intended workflow:
1. Add new art to `raw`, including new nested folders if desired.
2. Run the script.
3. The script scans and updates the catalog and ready outputs.
4. Existing images retain stable IDs.
5. New images receive new permanent five-digit IDs.
6. Originals are renamed while preserving file extensions and folder structure.
7. Ready assets are generated in flat small/medium/HD output sets.
8. Exact duplicates are reported, not silently deleted.
9. Preview mode reports planned changes without applying them.
10. Force mode rebuilds outputs when needed.

**Important safety note:** back up the raw art folder before the first real run that renames originals. The workflow and paths are documented project context; a new AI must not claim the current script has been tested on the owner's device unless that has been confirmed in the current work.

## 10.5 Asset naming and data integrity


- Asset IDs must remain stable once assigned.
- Never reassign an ID because an image was moved or deleted.
- Do not delete source art automatically.
- Do not silently overwrite an unrelated asset.
- Keep the manifest/catalog synchronized.
- Make missing assets visible in build validation.
- Keep a clear mapping from card ID to asset ID and from asset ID to each resolution.
- Treat filenames as references, not as the only source of truth.


## 10.6 Confirmed production workflow: preserve the master pipeline, add GBA export later

**Owner-approved decision (2026-12-17): do not redesign or replace the existing Python artwork-processing script at this stage.**

The current script remains the normal day-to-day art ingestion and library-maintenance tool. The owner should continue to:
1. Add new artwork and folders to `/sdcard/Download/gba_raw`.
2. Run the existing `process_gba_master.py` script normally.
3. Let it update the stable asset registry, catalog, and `gba_ready` outputs.
4. Repeat this process as the collection grows, including toward the 10,000-card target.

The three existing outputs remain part of the master art library:
- 48×64 small.
- 192×256 medium.
- 768×1024 HD.

**Do not discard, downsample destructively, or replace the HD masters to meet cartridge limits.** The `gba_ready` folder is the organized art library, not necessarily the final contents of the GBA ROM.

A separate GBA-specific export/build stage will be designed later, when the game renderer and ROM packaging approach are known. That stage should read from the existing catalog and stable asset IDs, then produce game-ready graphics using a format selected for the actual GBA implementation. Potential operations to evaluate include:
- Conversion from PNG into GBA-compatible tile/bitmap data.
- Palette and colour-format conversion appropriate to the chosen graphics mode.
- Tile reuse/deduplication where useful.
- Compression and runtime decompression where the memory/time trade-off is worthwhile.
- Asset indexing and card-ID-to-art lookup generation.
- ROM-size reporting and validation.

This future exporter must be **non-destructive**: it must not rename, overwrite, delete, or otherwise mutate the raw source art or the existing master outputs. It should write to a separate game-export/build directory.

Do not assume that merely converting PNGs to another format guarantees a particular ROM size. Measure actual exported sizes, test visual quality on mGBA and preferably real hardware, and maintain a ROM budget that includes code, card data, graphics, UI, audio, compression overhead, and any required headers or metadata.

The owner can therefore continue collecting and processing artwork now. No change to the current script is required before game development begins. The GBA exporter is a later, separate engineering task.

---

# 11. GBA TECHNICAL DEVELOPMENT GUIDANCE

This section is an engineering brief, not a claim that an engine or toolchain has already been selected.

## 11.1 Technical decisions still open

- Language/toolchain.
- SDK/framework.
- Build system.
- ROM packaging and build automation.
- Save technology and format.
- Audio/sound driver.
- Sprite/tile/font pipeline.
- Card database serialization format.
- AI opponent architecture.
- Localization plan.
- Test automation approach.

Do not state that the project already uses devkitARM, Butano, tonc, C, C++, or any specific engine unless the owner confirms it. These are candidates to evaluate.

## 11.2 Architecture principles

Prefer:
- A deterministic rules engine separated from presentation.
- Data-driven card definitions.
- A compact effect interpreter.
- Explicit duel state.
- Explicit input state and navigation graph.
- Shared card inspection components.
- A screen/state stack with reliable return context.
- Stable IDs for cards, assets, deck slots, and results.
- Fixed-size or carefully bounded allocations where appropriate.
- Predictable memory usage.
- Centralized save/load and versioning.
- A testable random-number source for booster pulls and AI behavior.
- Debug tools that can be disabled in release builds.

Avoid:
- Dynamic allocation in hot paths without a clear memory plan.
- Duplicated card logic in UI code.
- Hidden game-state mutations from presentation controls.
- Frame-dependent rules logic.
- Unbounded logs or result arrays.
- Repeated decompression of large art when it can be cached safely.
- A UI architecture that assumes mouse coordinates.

## 11.3 GBA display and graphics considerations

GBA hardware has multiple display modes, tile/sprite/background capabilities, and constrained video memory. Choose the display strategy based on the final board composition and art style, not habit.

Investigate:
- Tile-based backgrounds for stable UI panels and board zones.
- Sprites for cards, cursor highlights, effects, and animated objects.
- Palette sharing and palette banks.
- VRAM and OAM budgets.
- DMA use where appropriate.
- VBlank-safe updates.
- Asset compression/decompression cost.
- Text rendering and font legibility.
- Flicker/overdraw and sprite limits.
- Screen transitions that avoid visual tearing.

The exact graphics mode and renderer are OPEN. Do not prematurely lock them without a prototype.

## 11.4 Resolution and readability

- Native output is 240×160.
- Design all screens at native resolution.
- Use pixel fonts that remain readable.
- Keep text concise.
- Use icons and consistent visual language.
- Avoid tiny text and dense paragraphs during gameplay.
- Test at native 1× scale, not only enlarged emulator windows.
- Check contrast on real or representative handheld displays.

## 11.5 Memory and ROM planning

The game may eventually contain a large collection and many art assets. Plan for:
- ROM size and asset packing.
- Compressed vs uncompressed art; evaluate this in the future GBA export stage, not by changing the current master-art pipeline.
- On-demand loading or banked access where appropriate.
- RAM use for current duel state, card definitions, collection, deck lists, and UI.
- Save size and write strategy.
- Audio memory.
- Temporary buffers for booster results and collection screens.
- Maximum supported batch purchase and result list size.

Do not load every full-resolution asset into RAM. Keep only what the current screen needs, with a small cache if useful.

## 11.6 Deterministic game rules

The duel engine should be deterministic given:
- Initial state.
- Player actions.
- Random seed or explicit random events.

This enables:
- Reproducible bug reports.
- Automated rules tests.
- AI-vs-AI simulations.
- Balance analysis.
- Replay/debug logs.

Separate random number generation from rendering and animation. Opening animation timing must not affect booster results.

## 11.7 Save data

Persistent data likely includes:
- Save schema/version.
- Gold.
- Collection counts/ownership.
- Saved decks.
- Selected deck.
- Player level and profile statistics.
- Progression/unlocks.
- Settings.
- Possibly recent results or transaction recovery information.

Exact save technology is OPEN. Consider the GBA's cartridge save constraints and emulator support. Use a versioned, validated format and protect against partial writes. Do not assume an unlimited filesystem.

---

# 12. SOFTWARE SYSTEMS TO BUILD

Recommended high-level modules. Names are suggestions, not fixed requirements.

## 12.1 Core game systems

- `GameState`: current screen and global state.
- `InputManager`: button polling, edge detection, repeat behavior.
- `ScreenManager`: menu/screen transitions.
- `NavigationGraph`: D-pad movement between selectable elements.
- `CardDatabase`: validated card definitions.
- `AssetCatalog`: stable card/asset ID lookup.
- `DuelState`: current match state.
- `RulesEngine`: legal actions, turn progression, combat, effects.
- `EffectResolver`: deterministic trigger and effect processing.
- `AIController`: opponent decisions.
- `DeckManager`: construction and validation.
- `CollectionManager`: owned card counts and NEW state.
- `BoosterSystem`: purchase, random pulls, rarity odds, batch transaction.
- `SaveManager`: persistent data, schema version, recovery.
- `AudioManager`: sound/music playback.
- `CardViewer`: shared preview/details/full-art inspection.
- `UIRenderer`: panels, text, icons, highlights, card rendering.
- `DebugOverlay`: optional development-only information.

## 12.2 Separation of concerns

- Rules engine decides what happens.
- UI asks the rules engine what actions are legal.
- UI displays state; it does not secretly decide game outcomes.
- Card data defines content.
- Effect interpreter applies approved effect operations.
- AI chooses actions using the same legal-action interface as the player.
- Booster system calculates pulls independently of animation.
- Save system persists state without depending on screen layout.
- Card viewer displays a card without mutating its gameplay state.

## 12.3 Rules engine API — illustrative proposal

Possible conceptual operations:
```text
start_duel(deck_a, deck_b, seed)
get_legal_actions(player_id)
play_card(player_id, hand_index, target)
declare_attack(player_id, attacker_id, target_id)
end_turn(player_id)
resolve_pending_effects()
get_duel_state()
```

This is conceptual. Choose concrete types and signatures only after selecting the language/toolchain.

---

# 13. AI OPPONENT DESIGN

The game has four difficulty labels. The AI should feel like a believable opponent, not a random card dispenser.

Suggested approach:
- Generate a legal-action list from the same rules engine used by the player.
- Score legal actions using a transparent heuristic.
- Consider lethal opportunities, threat removal, board development, resource efficiency, protection, and synergy.
- Use difficulty to vary planning depth, evaluation quality, risk tolerance, and mistakes—not to secretly violate the rules.
- Do not grant hidden stat bonuses unless explicitly approved.
- Keep decision-making deterministic under a fixed seed for debugging.
- Make AI behavior testable and tuneable.

Difficulty identity proposals:
- Easy Guy: simple legal plays, obvious attacks, occasional suboptimal choices.
- Medium Guy: basic threat evaluation and reasonable resource use.
- Hard Guy: stronger sequencing, trades, synergy, and threat assessment.
- Nightmare Guy: strongest available planning and deck strategy.

These behavior descriptions are **PROPOSED**. No final AI algorithm, deck list, or difficulty reward is locked.

---

# 14. UI/SCREEN INVENTORY

The following is the expected screen family. Exact screen order and final art direction remain open.

1. Boot/title screen.
2. Main menu.
3. Duel difficulty selection.
4. Deck selection.
5. Duel battlefield.
6. Pause/duel menu.
7. Card details.
8. Centered full-art viewer.
9. Booster quantity/purchase screen.
10. One batch booster-opening animation.
11. Combined booster results.
12. Collection browser.
13. Deck builder.
14. Player profile/player card.
15. Settings.
16. Optional tutorial/help/rules screen.

All screens must:
- Be navigable with physical controls.
- Provide clear selection feedback.
- Support B to back out where appropriate.
- Avoid dead ends.
- Preserve cursor and scroll state when entering and leaving card inspection.
- Be tested at 240×160.
- Avoid assuming touchscreen or mouse input.

---

# 15. DEVELOPMENT ROADMAP — PRACTICAL ORDER

This is a recommended sequence, not a promise that all work has already been completed.

## Milestone 1 — Technical foundation
- Choose toolchain/SDK.
- Create a minimal bootable GBA ROM.
- Set up mGBA run/debug workflow.
- Establish asset conversion/import.
- Establish input polling and frame loop.
- Establish screen rendering and font.
- Establish build and test instructions.

**Acceptance:** a reproducible ROM build boots in mGBA, reads buttons, and renders a native-resolution test screen.

## Milestone 2 — Battlefield UI prototype
- Draw board zones and side panels.
- Implement left medium card preview.
- Implement D-pad navigation graph.
- Implement selection lift/highlight.
- Implement A/B/L/R/Start behavior.
- Implement shared card details and full-art viewer.
- Test exact return-to-selection behavior.

**Acceptance:** a test battlefield with dummy cards can be navigated entirely by GBA controls, and inspection returns to the exact prior selection.

## Milestone 3 — Rules engine prototype
- Implement duel state.
- Implement 20 Life.
- Implement 30-card deck and two-copy validation.
- Implement starting hand and turn structure.
- Implement mana progression/refill, with unresolved start timing isolated.
- Implement card types.
- Implement combat.
- Implement Rush, Shield, Direct.
- Implement traps and effects.
- Add automated tests for each rule.

**Acceptance:** a complete test duel can be played to a win/loss condition with a small sample card set.

## Milestone 4 — Deck and collection systems
- Define stable card IDs and data schema.
- Implement collection ownership.
- Implement deck builder and validation.
- Persist collection and deck data.
- Integrate asset catalog.

**Acceptance:** player can browse owned cards, build a legal 30-card deck, save it, and load it again.

## Milestone 5 — Booster and economy
- Confirm pack price, pack size, rarity tiers/odds.
- Implement batch purchase and atomic transaction.
- Implement single three-press pack-opening animation per batch.
- Implement unified combined results list.
- Integrate shared preview/details/full-art viewer.
- Test large batch scrolling and save recovery.

**Acceptance:** player can purchase multiple packs, see one opening animation, inspect every pull, distinguish NEW/owned, and retain correct Gold/collection state after save/reload.

## Milestone 6 — AI and difficulty
- Build legal-action AI interface.
- Implement Easy/Medium/Hard/Nightmare behavior.
- Create test decks.
- Tune difficulty and Gold rewards.
- Add progression/unlock conditions if approved.

**Acceptance:** all four opponents play legal games and have distinguishable, tested difficulty profiles.

## Milestone 7 — Content and polish
- Expand card pool.
- Create balanced archetypes.
- Complete card art and rarity treatments.
- Add sound and animations.
- Add profile/progression.
- Test save compatibility.
- Test on mGBA and real hardware if available.
- Optimize ROM/RAM/VRAM.

**Acceptance:** a cohesive playable build with menus, collection, deck building, boosters, profile, and repeatable duels.

---

# 16. TESTING AND QUALITY BAR

## 16.1 GBA usability test checklist

- Can every screen be navigated without touchscreen/mouse?
- Is the selected object obvious at native resolution?
- Can the player tell whose turn it is?
- Are Life and mana/resource values readable?
- Can the player identify Creature/Trap zones?
- Are hidden opponent cards actually hidden?
- Can the player open L details and R full art?
- Does B/R return to the exact prior selection?
- Does the left preview update correctly?
- Does the battlefield retain enough space after the preview is reduced?
- Are result lists and collection lists scrollable?
- Does the interface behave correctly at 1× scale?
- Are all button actions consistent and documented?

## 16.2 Rules test checklist

Test at minimum:
- Starting hands and first-player skipped draw.
- Mana increase, cap at 10, refill.
- Hand limit 7 and discard timing.
- Empty-deck draw loss.
- Creature summoning and sickness.
- Rush.
- One attack per ready creature.
- Creature-vs-creature simultaneous damage.
- Player attack legality.
- Direct.
- Shield consumption.
- Persistent damage and healing.
- Creature death and On Death.
- Gear attachment/replacement/cleanup.
- Spell resolution.
- Trap setting and each trigger type.
- Full board behavior.
- Multiple simultaneous triggers and turn-player ordering.
- Simultaneous lethal conditions.
- Empty legal-action set.

## 16.3 Booster/economy test checklist

- Cannot buy zero/negative quantity.
- Cannot overspend Gold.
- Maximum affordable quantity is correct.
- Total cost uses safe arithmetic.
- One animation occurs per batch, not per pack.
- Every pull appears in results.
- NEW label is correct.
- Duplicate/owned pulls are retained in the list.
- Correct card preview is shown for selected result.
- L details works.
- R full art works.
- Closing inspection restores selected result and scroll.
- Very large batches do not truncate.
- Save failure cannot silently lose Gold or cards.
- Random pulls are independent of animation timing.
- Odds are measurable in simulation.

## 16.4 Build/release checklist

- Clean reproducible build.
- No missing asset references.
- No duplicate stable IDs.
- No invalid card/effect data.
- ROM boots in mGBA.
- Inputs work.
- Save/load works.
- No known game-breaking crash.
- Memory and graphics budgets checked.
- Debug code removed/disabled appropriately.
- Version and build notes recorded.

---

# 17. OPEN DECISION REGISTER

These are the most important unresolved choices. Keep this list current.

| Area | Open decision | Why it matters |
|---|---|---|
| Toolchain | Language, SDK/framework, build system | Determines architecture and ROM workflow |
| Starting rules | Starting mana and exact first-turn timing | Needed for rules engine and balance |
| Rules timing | Simultaneous trigger ordering and edge cases | Prevents inconsistent gameplay |
| Economy | Gold reward by difficulty and loss rewards | Controls progression pace |
| Economy | Pack price | Controls collection pacing |
| Booster | Cards per pack | Determines result count and economy |
| Booster | Rarity tiers and exact fixed odds | Determines collectible rarity |
| Booster | Duplicate handling beyond showing pulls | Affects collection completion |
| Collection | Total card pool/target size | Affects ROM, balance, and economy |
| Deck builder | Saved deck slot count | Save data and usability |
| Profile | Level formula and exact statistics | Progression design |
| AI | Difficulty algorithms and decks | Determines challenge |
| Save | Hardware save type and format | Persistence reliability |
| UI | Exact 240×160 pixel board geometry | Implementation milestone |
| Audio | Music/SFX format and driver | ROM/memory budget |
| Content | Card families, archetypes, and balance targets | Long-term strategy |

When proposing defaults, give a short rationale and clearly mark them **PROPOSED**.

---

# 18. COLLABORATION RULES FOR EVERY AI/DEVELOPER

1. **Read this entire handoff before making structural recommendations.**
2. Do not ask the owner to repeat information already documented here.
3. Preserve all confirmed rules and interface requirements.
4. Distinguish confirmed facts from proposals.
5. Do not silently introduce mechanics or currencies.
6. Do not change the universal booster into multiple themed packs.
7. Do not make rare cards automatically stronger.
8. Do not design for touchscreen or mouse.
9. Do not ignore 240×160 native resolution.
10. Reuse the shared card preview/details/full-art system.
11. Preserve selection and scroll position when returning from inspection.
12. Keep the board's 5 Creature Zones and 3 Trap Zones per side.
13. Keep the battlefield's compact left preview and larger board area.
14. Do not resize or palette-convert new source art manually; the owner's pipeline handles it.
15. Keep asset IDs stable.
16. Do not delete source assets or rename them outside the pipeline without approval.
17. Never claim a script, ROM, or feature has been tested unless it has.
18. When writing code, provide complete files or clearly scoped patches, exact paths, build/run commands, and test steps.
19. Avoid huge unreviewable rewrites. Make changes in coherent milestones.
20. If a design decision affects rules, economy, save compatibility, or asset IDs, call it out before implementation.
21. Favor robust, understandable solutions over clever but fragile ones.
22. Keep a changelog and update the decision register.
23. Ask only the most important blocking question; otherwise proceed with safe, reversible work.
24. If you find a contradiction in this handoff, explain it and ask for resolution rather than choosing silently.
25. Treat the owner as the final authority on creative and product decisions.

## 18.1 How to deliver code

When asked to implement:
- State the files to create/change.
- Provide complete source files when practical.
- Include exact directory placement.
- Include build/run commands.
- Include expected output.
- Include tests or a manual verification checklist.
- State what is implemented versus still stubbed.
- State any assumptions.
- Avoid saying "done" if only pseudocode or an untested draft was produced.

## 18.2 How to deliver design work

When asked to design:
- Start with the confirmed requirements.
- Give a concrete recommendation.
- Label new mechanics and numbers as proposals.
- Explain tradeoffs in GBA terms.
- Show how the proposal affects rules, UI, balance, save data, and art if relevant.
- Keep it actionable.

---

# 19. PROJECT SNAPSHOT: WHAT IS KNOWN VS. NOT KNOWN

## Known and established

- Title: Cozmic Collections.
- Genre: collectible card battler.
- Platform: GBA-first, 240×160.
- Emulator target: mGBA.
- Deck: 30 cards, max 2 copies per name.
- Life: 20 each.
- Opening hand: 5.
- First player skips first draw.
- Hand limit: 7.
- Mana: increases by 1 per turn up to 10, refills; exact starting timing needs clarification.
- Board: 5 Creature Zones and 3 Trap Zones per player.
- Card types: Creature, Spell, Gear, Trap.
- Keywords: Rush, Shield, Direct.
- Empty-deck draw causes loss.
- Gold is sole currency and comes from duels.
- Difficulty labels: Easy Guy, Medium Guy, Hard Guy, Nightmare Guy.
- One universal booster, all cards in it, fixed odds.
- Batch pack buying.
- One three-press opening animation per purchase batch.
- Combined vertical results list.
- NEW labels; duplicates still shown.
- Results list right, medium preview left.
- Shared preview/full-art/details system.
- D-pad continuous board/hand/result navigation.
- A action, B back, L details, R full art, Start pause.
- Rare cards are collectible prestige, not automatic power.
- Card art source is vertical 3:4, pipeline final 48×64, shared 16-color palette.
- Owner's pipeline manages resizing/conversion and stable asset IDs.

## Not yet established

- Engine/toolchain.
- Complete card catalog and exact collection size.
- Starting mana exact value.
- Full trigger priority rules.
- Pack price and cards per pack.
- Rarity tier names and percentages.
- Duplicate conversion/protection policy.
- Gold payouts and loss rewards.
- Nightmare unlock.
- Saved deck slot count.
- Player level formula.
- Final board pixel geometry.
- Save hardware format.
- Final art/audio implementation.
- AI algorithm and final deck lists.

---

# 20. SUGGESTED FIRST DEVELOPMENT MILESTONE

Unless the owner has a more urgent priority, the most useful next milestone is a **native-resolution GBA battlefield interaction prototype**.

Why this first:
- The battlefield is the central play experience.
- It forces early decisions about the real 240×160 layout.
- It validates the compact left preview and larger board area.
- It tests the D-pad navigation graph.
- It proves the shared L details/R full-art viewer and exact return behavior.
- It exposes graphics, font, input, and memory constraints before large content work begins.

Deliverable:
- A bootable mGBA ROM.
- A test battlefield with dummy card data.
- Five creature slots and three trap slots per side.
- Deck/hand/graveyard/Life/mana indicators.
- Compact left card preview.
- D-pad selection across hand and board.
- Clear selection highlight/lift.
- A/B/L/R/Start behavior.
- Shared card details and full-art viewer.
- Exact restoration of cursor and scroll state.
- A short build/readme and a manual test checklist.

This is a recommendation, not a claim that the prototype already exists.

---

# 21. READY-TO-USE AI KICKOFF INSTRUCTION

When this document is given to a new AI, use the following operating instruction:

> You are now the GBA Grandmaster development partner for **Cozmic Collections**. Read and follow this entire handoff as the project's current design and technical constitution. Preserve all confirmed decisions, distinguish proposals from canon, and work within real Game Boy Advance constraints (240×160, physical controls, limited memory, mGBA testing). The owner is the final authority. Do not restart discovery by asking for facts already in this document. Do not invent completed implementation or claim untested work is verified. Your job is to help turn the project into a real, polished GBA game through concrete design, code, testing, and production deliverables. Begin by confirming the key constraints, identifying the most consequential open decisions, and recommending the next practical milestone. Then proceed collaboratively and keep the project decision register current.

---

# 22. CHANGELOG AND PROVENANCE

## Version 3.1 — Artwork pipeline and GBA export decision

This revision records the owner-approved decision to keep the existing Python art-processing workflow unchanged for ongoing collection growth, while planning a separate, non-destructive GBA-specific export stage for later ROM production. It clarifies that `gba_ready` is the organized master art library and is not automatically the final ROM payload.

## Version 3.0 — GBA Grandmaster handoff

This edition consolidates the project identity, confirmed rules, battlefield controls, shared card viewer, universal booster flow, collection/economy philosophy, art workflow, known asset pipeline, GBA engineering guidance, development architecture, roadmap, testing checklist, open decisions, and collaboration protocol into one standalone file.

It expands the previous AI handoff into a more operational development brief. It is intentionally explicit about what is confirmed, proposed, and unresolved.

## Source-of-truth caution

This file is a comprehensive handoff based on project decisions and information available in the conversation history. It is not a substitute for:
- The actual source code.
- The original art files.
- The current Python asset-processing script.
- A verified ROM build.
- A complete machine-readable card database.
- A final, owner-approved rules revision.

The original uploaded rulebook was **Duel Rulebook.pdf, Draft v0.1**. Where this handoff summarizes its rules, the summary is based on the recorded project details. If the original rulebook or a newer owner-approved rules document is available during future development, reconcile any discrepancy with the owner before changing canon.

**End of handoff. Build something worthy of the GBA.**
