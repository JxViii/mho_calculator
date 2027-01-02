# Monster Hunter Outlanders Calculator

> **Initial version.** We built this to estimate the damage of Midori's combos, as the first project for this calculator. We may add more characters over time.

---

## How it works

The calculator is a C++17 terminal program. You choose a character, enter your stats and the hitzone values of the target, then build combos one attack at a time. It shows the damage of each hit and the running total. Combos are kept for the rest of the session, so you can compare them.

### Build and run

```bash
make          # build ./mho
make run      # build (if needed) and run
make run STATS=stats/midori.txt   # same, using a stats file
make clean    # delete build/ and the binary
```

You need `g++` with C++17 support. The Makefile picks up every `.cpp` in the project automatically, including new character folders.

### Using the menu

1. **Choose a character**: Midori, Mc_bow, MC LS or MC HBG.
2. **Load or enter your stats**: pick a stats file from `stats/` (see [Stats files](#stats-files)) or press `M` to type them by hand. The stats are Physical Attack, Elemental Attack, Affinity, Elemental Crit Damage, Elemental %, Physical %, Food buff % and Apex Traveler level. When typing them, press Enter to keep the value shown in `[brackets]`.
3. **Choose a buddy** and its tier (1 to 3), or `N` for no buddy.
4. **Choose a visage**, or `N` for no visage. A loadout has one visage, and only the character's own visages are listed.
5. **Enter hitzone values** (HZV) for the weapon and the element. `100` means 1:1.
6. **Build a combo**: pick attacks by number. `U` undoes the last hit, `F` finishes and saves the combo, `C` cancels it. For characters with the Spirit Gauge, `G` sets its level by hand (and Midori's drop stacks) (for example, to start a combo on red). Attacks you fire many times in a row (like MC HBG's Wyvernheart) ask how many hits when you pick them; they show up as one entry (`Wyvernheart x50`) and `U` removes them whole.
7. Make another combo with the same setup, change the stats, buddy, visage or hitzones, start a new loadout, or list every combo saved in this session.
8. **Compare visages**: reruns your last combo with each of the character's visages (and with none), keeping everything else the same. The results are sorted from most to least damage, with the % difference from your current visage.

### Stats files

To skip typing your stats every time, save them in a `.txt` file in the `stats/` folder. Every file there shows up in the menu when you start a loadout or choose "Change stats". One stat per line, `#` starts a comment, and any stat you leave out counts as 0:

```
attack = 1531
elemental_attack = 1118
affinity = 69.8         # %
elemental_crit = 11.7   # elemental crit damage %
elemental_pct = 51.6    # elemental damage %
dmg_pct = 0             # damage %, both parts (e.g. visage "Damage" rolls)
physical_pct = 0        # physical damage %, physical part only (e.g. Ink of Might)
food_pct = 0            # food damage %
apex_level = 6
```

To skip the stats screen completely, pass the file when you start the program. It's then used for every new loadout in that session; "Change stats" still lets you switch:

```bash
./mho stats/midori.txt
make run STATS=stats/midori.txt   # same, through make
```

`stats/stats.txt` is a template with every stat explained, and `stats/midori.txt` has real stats. You can keep several files, for example one per build. Run `./mho` from the repo root so it finds the folder. If a file has a typo, the menu tells you the line and lets you pick again.

### Project layout

| File | What it does |
|---|---|
| `main.cpp` | Entry point, starts the menu |
| `menu.cpp` / `menu.hpp` | Menu, input handling and combo building. **New characters are registered here** in the `CHARACTERS` list |
| `helpers/damage.hpp` | All damage formulas and constants (`mhoMath` namespace) |
| `helpers/stats.cpp` / `stats.hpp` | `Stats` class: the player's stats and outside buffs |
| `helpers/skill.cpp` / `skill.hpp` | `Attack` (name + motion value) and `Skill` (a group of attacks) |
| `buddies/buddy.cpp` / `buddy.hpp` | `Buddy` (a name and 3 tiers) and `BuddyTier` (a list of `Buff`s at one tier) |
| `buddies/buddies.hpp` | Preloaded buddies with their buffs at each tier. **New buddies are added here** |
| `characters/long_sword/midori/` | Midori: her core passive (`midori.cpp`), her full moveset with motion values (`midori_skills.hpp`), the visages she can use (`midori_visages.hpp`) and how her mechanics work (`midori.md`). **New Midori visages are added there** |
| `characters/long_sword/mc_ls/` | MC LS (Fated Adventurer, Long Sword): same structure as Midori, with `mc_ls.md` explaining his mechanics |
| `characters/heavy_bowgun/mc_hbg/` | MC HBG (Fated Adventurer, Heavy Bowgun): same structure, no weapon mechanic. Visages, armor presets and the ultimate are still to add |
| `helpers/stats_file.cpp` / `stats_file.hpp` | Reads stats from the `.txt` files in `stats/` |
| `stats/` | Your stats files |
| `visages/visage.hpp` | `Visage` class: name, a list of `Buff`s and a comment |
| `armorSkills/armor_skill.cpp` / `armor_skill.hpp` | `ArmorSkill`: a name and a list of `Buff`s per level |
| `armorSkills/armor_skills_list.hpp` | Every armor skill with its buff at each level. **New armor skills are added here** |
| `armorSkills/armor_set.cpp` / `armor_set.hpp` | `ArmorSet`: a preset of armor skills and levels (each character has its own in `characters/.../*_armor_sets.hpp`) |

---

## Damage formula

Each hit is calculated as:

```
damage = (physical + elemental) × MV% × 0.4 × Elemental Specialization × Spirit Gauge
                                                (character-specific, 1 if the character has none)

physical  = Physical Attack  × Crit × (1 + Dmg% + Physical% + physical buffs)                             × HZV weapon / 100
elemental = Elemental Attack × Crit × (1 + Dmg% + Elemental% + Buddy core passive + Visage core elem) × HZV element / 100
```

- **× 0.4**: the physical and elemental parts are added together and multiplied by the motion value and a flat **0.4**. This replaced the MV ÷ 2 split from [Game8's testing](https://x.com/Game8_Reviews/status/2125145987513815361) (which would be × 0.5), because 0.4 matches in-game damage better.
- **Elemental Specialization and Spirit Gauge** each multiply the whole hit separately. Characters can add their own multipliers on top: see their page (for example, Midori's gauge drop passive).
- **Every attack shows three numbers**: the **normal** hit (no crit), the **crit** (`× (1 + 0.25 + crit damage%)`), and the **average** over your affinity (`(1 − p) × Normal + p × Crit`, with `p = Affinity / 100` capped at 100%). Buffs that only work on crits (`BuffApp::OnCrit`, e.g. Critical Element) only count in the Crit column, so the average weights them by your affinity. Compare the normal and crit numbers with single hits in game; the average is what you deal on average. The visage comparison ranks by average.
  - The physical part only uses the base +25%, since physical crit damage isn't tracked yet.
  - The elemental part adds your Elemental Crit Damage.
- **Dmg%** = Food buff + Damage % (`dmg_pct` in the stats file, e.g. visage "Damage" rolls) + Core Passive + Apex Traveler bonus + Buddy damage buff + Skill Boost (on skills and basic attacks)
- **Physical %** (`physical_pct` in the stats file, e.g. Ink of Might's "Physical damage +12%") only boosts the physical part, and **Elemental %** only the elemental part.
- **Affinity** is the one from the character's stats tab in game, which already includes the buddy's and visage's affinity.

---

## What we take into account

- **Basic damage conversion**, using:
  - Physical Attack
  - Elemental Attack
  - Affinity
  - Elemental Critical Damage
  - Elemental Percentage
- **Food buffs**
- **Apex Traveler levels**, which scale as follows:
  - Level 0: no bonus
  - Level 1: **+20%** damage
  - Each level after that: **+0.1%**, so `Apex bonus = 20% + 0.1% × (level − 1)`. For example, level 7 gives +20.6%.
- **Character mechanics**. Each character has its own page with the full details. For Midori ([`characters/long_sword/midori/midori.md`](characters/long_sword/midori/midori.md)), for example:
  - **Core passive**: Affinity and Elemental Attack above 1000 turn into extra damage, capped at +22.5% from Affinity.
  - **Elemental Specialization**: ×1.35 to the total damage of every hit.
  - **Spirit Gauge**: each attack can raise or lower the gauge (none ×1.00, white ×1.05, yellow ×1.10, red ×1.20). The combo builder tracks it hit by hit, including her exclusive gauge drop passive (+5% per drop, a separate multiplier on the whole hit).
  - **Engravings**: Skill Boost applies to skills and basic attacks (tagged `SkillType::Skill`), not evades or the ultimate. The Final Curtain bonus is already inside the in-game motion values, so it isn't counted twice. We found this by checking the ultimate against in-game damage.
- **Hitzone values** (weapon and element), set by hand for now -  Some standard values are: (https://thehunterpedia.com/monster-hunter-outlanders/monsters)
  - Non-Radiants weak to element: 80 / 95
  - Radiants weak to element 80 / 500
  - Radiants **NOT** weak to element 80 / [50-150]
- **Buddy buffs**, at tiers 1 to 3, written as a list of `Buff`s: `BuddyTier({Buff(3.5, Global), Buff(40, Elemental)})`
  - **Damage buff**: `Global`, ×1.035 on the whole hit, a multiplier of its own (not yet confirmed in game against `External`, added to Dmg%).
  - **Core passive**: `Elemental`, so it only boosts the elemental part (added next to Elemental %).
  - **Elemental Damage %** would be `Elemental`, and **Elemental Crit Damage** `Elemental_Crit`.
  - **Affinity** isn't part of a buddy: it already shows in the character's stats tab in game, so it's in the stats you enter.
- **Visage buffs** (one visage per loadout), written as a list of `Buff`s: `Visage("Name", {Buff(8, Elemental), Buff(6.08, Physical)}, "comment")`
  - **Elemental buffs** (core, elem dmg %...): only boost the elemental part (added next to Elemental %).
  - **Physical buffs**: only boost the physical part.
  - **Affinity** isn't part of a visage: it already shows in the character's stats tab in game, so it's in the stats you enter.
- **Armor skill buffs**, a list of `Buff`s per level: `ArmorSkill("Flawless", {{Buff(3, External)}, {Buff(6, External)}, {Buff(9, External)}})`. A level can have more than one buff: `{Buff(10, External), Buff(5, Elemental)}`
  - `External` is dmg% (both parts), `Physical` only boosts the physical part, `Elemental` only the elemental part.
- **Every `Buff` value is a percentage, `Global` ones too**: `Buff(30, Global)` is +30% on the whole hit.
  - `Global` (Elemental Specialization, buddies): each one **multiplies** the final damage: 25 and 5 = ×1.25 × 1.05.
  - `Global_Bucket` (Spirit Gauge, Midori's drop stacks, insights like Humility): they **add up** into one multiplier: red gauge 20 + Humility 30 = ×1.50.
  - `damage = (phys + elem) × MV × 0.4 × every Global × (1 + Global_Bucket sum)`


## What we do **NOT** take into account yet

- Physical crit damage - *There isn't a single thing that improves it in game for now*
- Monster hitzone data (you enter HZV by hand)
- Constellations / Insights, which would make the project much more complex

---

## Developed by

- **JxViii** (EUW server)
- **Yurong0q** (EUW server)
