# Monster Hunter Outlanders Calculator

> **Initial version.** We built this to estimate the damage of Midori's combos, as the first project for this calculator. We may add more characters over time.

---

## How it works

The calculator is a C++17 terminal program. You choose a character, enter your stats and the hitzone values of the target, then build combos one attack at a time. It shows the damage of each hit and the running total. Combos are kept for the rest of the session, so you can compare them.

### Build and run

```bash
make          # build ./mho
make run      # build (if needed) and run
make clean    # delete build/ and the binary
```

You need `g++` with C++17 support. The Makefile picks up every `.cpp` in the project automatically, including new character folders.

### Using the menu

1. **Choose a character** (only Midori for now).
2. **Enter your stats**: Physical Attack, Elemental Attack, Affinity, Elemental Crit Damage, Elemental %, Food buff % and Apex Traveler level. Press Enter to keep the value shown in `[brackets]`.
3. **Enter hitzone values** (HZV) for the weapon and the element. `100` means 1:1.
4. **Build a combo**: pick attacks by number. `U` undoes the last hit, `F` finishes and saves the combo, `C` cancels it.
5. Make another combo with the same stats, change the hitzones, start a new loadout, or list every combo saved in this session.

### Project layout

| File | What it does |
|---|---|
| `main.cpp` | Entry point, starts the menu |
| `menu.cpp` / `menu.hpp` | Menu, input handling and combo building. **New characters are registered here** in the `CHARACTERS` list |
| `damage.hpp` | All damage formulas and constants (`mhoMath` namespace) |
| `stats.cpp` / `stats.hpp` | `Stats` class: the player's stats and outside buffs |
| `skill.cpp` / `skill.hpp` | `Attack` (name + motion value) and `Skill` (a group of attacks) |
| `characters/midori/` | Midori: her core passive (`midori.cpp`) and her full moveset with motion values (`midori_skills.hpp`) |
| `token.hpp` | Stat index constants (unused for now) |

---

## Damage formula

Each hit is calculated as:

```
damage = (physical + elemental) × MV%

physical  = Physical Attack  × Crit × (1 + Dmg%)              × HZV weapon / 100
elemental = Elemental Attack × Crit × (1 + Dmg% + Elemental%) × HZV element / 100
```

- **Crit** is averaged over your affinity: `Crit = 1 + p × (0.25 + crit damage%)`, with `p = Affinity / 100` capped at 100%.
  - The physical part only uses the base +25%, since physical crit damage isn't tracked yet.
  - The elemental part adds your Elemental Crit Damage.
- **Dmg%** = Food buff + Core Passive + Apex Traveler bonus.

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
  - Level 1: **+30%** damage
  - Each level after that: **+0.1%**, so `Apex bonus = 30% + 0.1% × (level − 1)`. For example, level 51 gives +35%.
- **Core Passive** (Midori):
  - **+0.25% damage for every 1% Affinity**, capped at **+22.5%** (reached at 90% Affinity)
  - **+0.025% damage for every point of Elemental Attack above 1000**
- **Hitzone values** (weapon and element), set by hand for now -  Some standard values are: (https://thehunterpedia.com/monster-hunter-outlanders/monsters)
  - Non-Radiants weak to element: 80 / 95
  - Radiants weak to element 80 / 500
  - Radiants **NOT** weak to element 80 / [50-150]


## What we do **NOT** take into account yet

- Buddy buffs
- Visage passive buffs
- Elemental Specialization
- Skill damage multipliers from the left engraving side of the tree. For example, Midori gets +5% damage on each skill and +150% Ultimate damage.
- Physical crit damage (only the base +25% crit bonus applies)
- Monster hitzone data (you enter HZV by hand)
- Constellations / Insights, which would make the project much more complex

---

## Developed by

- **JxViii** (EUW server)
- **Yurong0q** (EUW server)
