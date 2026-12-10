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
3. **Choose a buddy** and its tier (1 to 3), or `N` for no buddy.
4. **Choose a visage**, or `N` for no visage. A loadout has one visage, and only the character's own visages are listed.
5. **Enter hitzone values** (HZV) for the weapon and the element. `100` means 1:1.
6. **Build a combo**: pick attacks by number. `U` undoes the last hit, `F` finishes and saves the combo, `C` cancels it. For Midori, `G` sets the Spirit Gauge level and drop stacks by hand (for example, to start a combo on red).
7. Make another combo with the same setup, change the stats, buddy, visage or hitzones, start a new loadout, or list every combo saved in this session.
8. **Compare visages**: reruns your last combo with each of the character's visages (and with none), keeping everything else the same. The results are sorted from most to least damage, with the % difference from your current visage.

### Project layout

| File | What it does |
|---|---|
| `main.cpp` | Entry point, starts the menu |
| `menu.cpp` / `menu.hpp` | Menu, input handling and combo building. **New characters are registered here** in the `CHARACTERS` list |
| `helpers/damage.hpp` | All damage formulas and constants (`mhoMath` namespace) |
| `helpers/stats.cpp` / `stats.hpp` | `Stats` class: the player's stats and outside buffs |
| `helpers/skill.cpp` / `skill.hpp` | `Attack` (name + motion value) and `Skill` (a group of attacks) |
| `buddies/buddy.cpp` / `buddy.hpp` | `Buddy` (a name and 3 tiers) and `BuddyTier` (the buffs at one tier) |
| `buddies/buddies.hpp` | Preloaded buddies with their buffs at each tier. **New buddies are added here** |
| `characters/midori/` | Midori: her core passive (`midori.cpp`), her full moveset with motion values (`midori_skills.hpp`) and the visages she can use (`midori_visages.hpp`). **New Midori visages are added there** |
| `helpers/token.hpp` | Stat index constants (unused for now) |
| `visages/visage.cpp` / `visage.hpp` | `Visage` class: name, cost and buffs |

---

## Damage formula

Each hit is calculated as:

```
damage = (physical × MV%/2 + elemental × MV%/2) × Elemental Specialization × Spirit Gauge

physical  = Physical Attack  × Crit × (1 + Dmg% + Visage phys% + Visage core phys)                        × HZV weapon / 100
elemental = Elemental Attack × Crit × (1 + Dmg% + Elemental% + Buddy core passive + Visage core elem) × HZV element / 100
```

- **Motion value is split 50/50**: the physical and elemental parts each use half of the attack's MV, as found by [Game8's testing](https://x.com/Game8_Reviews/status/2125145987513815361).

- **Every attack shows three numbers**: the **normal** hit (no crit), the **crit** (`× (1 + 0.25 + crit damage%)`), and the **average** over your affinity (`Crit = 1 + p × (0.25 + crit damage%)`, with `p = Affinity / 100` capped at 100%). Compare the normal and crit numbers with single hits in game; the average is what you deal on average. The visage comparison ranks by average.
  - The physical part only uses the base +25%, since physical crit damage isn't tracked yet.
  - The elemental part adds your Elemental Crit Damage.
- **Dmg%** = Food buff + Core Passive + Apex Traveler bonus + Buddy damage buff + the engraving bonus for that kind of move (Skill Boost on skills, the ultimate bonus on the ultimate).
- **Affinity, Elemental Crit Damage and Elemental %** already include the buddy's and visage's buffs (see below).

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
- **Engraving bonuses by move type** (Midori), added to Dmg%:
  - **Skill Boost V**: skills (Skill 1, 2 and 3) deal **+1.8%** damage. VI gives 3.6% and VII 5.4%: change `SKILL_BOOST_PCT` in `midori.hpp` when you engrave it.
  - **Final Curtain VII**: the ultimate deals **+150%** damage.
  - Basic attacks and evades get neither.
  > ⚠️ We assume both bonuses go into the shared Dmg% bucket, following Game8's rule that flat "+X% damage" bonuses usually do. If they multiply separately, skills and especially the ultimate will come out higher in game.
- **Elemental Specialization** (Midori): multiplies the total damage of every attack by **×1.35**, after everything else.
- **Spirit Gauge** (Midori): multiplies the whole hit by the gauge level it lands with: none **×1.00**, white **×1.05**, yellow **×1.10**, red **×1.20**. White and red were tested in game; yellow comes from [GameWith's Long Sword guide](https://gamewith.ai/monster-hunter-outlanders/en/articles/long-sword-guide), which cites the in-game tutorial.
  - Each attack can raise or lower the gauge one level. Mark it in `midori_skills.hpp` with `Gauge::Up` or `Gauge::Down` after the motion value, for example `Attack("Spirit Slash III", 131.1f, Gauge::Up)`. Attacks without it don't change the gauge.
  - An attack's own damage uses the gauge it lands with; the change happens after it hits.
  - A gauge-lowering attack on an empty gauge does nothing: the gauge stays empty and no drop stack is gained.
  - **Gauge drop passive**: each time the gauge drops a level, Midori gets **+5% damage** (Dmg% bucket), up to **3 stacks**. Stacks last for the rest of the combo.
  - Combos start with an empty gauge and no stacks.
- **Hitzone values** (weapon and element), set by hand for now -  Some standard values are: (https://thehunterpedia.com/monster-hunter-outlanders/monsters)
  - Non-Radiants weak to element: 80 / 95
  - Radiants weak to element 80 / 500
  - Radiants **NOT** weak to element 80 / [50-150]
- **Buddy buffs**, at tiers 1 to 3:
  - **Damage buff**: added to Dmg% as an external buff.
  - **Core passive**: an elemental buff, so it only boosts the elemental part (added next to Elemental %).
  - **Affinity, Elemental Damage % and Elemental Crit Damage**: added straight to the character's stats.
    > ⚠️ **Not confirmed.** We assume these count as the character's own stats. That means they also feed into stat-based effects such as the character's core passive. For example, a buddy's Affinity also raises Midori's Affinity → damage conversion. If the game applies them separately, these results will be slightly too high.
- **Visage buffs** (one visage per loadout):
  - **Core elemental buff**: only boosts the elemental part (added next to Elemental %).
  - **Core physical buff** and **Physical damage %**: only boost the physical part.
  - **Affinity and Elemental Damage %**: added straight to the character's stats.
    > ⚠️ **Not confirmed**, same as buddies. We assume these count as the character's own stats, so they also feed into stat-based effects such as Midori's Affinity → damage conversion.
  - **Cost** doesn't change damage. It's only shown so you can compare visages.


## What we do **NOT** take into account yet

- Visage passive buffs
- Skills from armor - *We will do presets for the main options*
- Physical crit damage (only the base +25% crit bonus applies)
- Monster hitzone data (you enter HZV by hand)
- Constellations / Insights, which would make the project much more complex

---

## Developed by

- **JxViii** (EUW server)
- **Yurong0q** (EUW server)
