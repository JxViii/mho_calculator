# Midori

How the calculator models Midori (Long Sword, Classic moveset). These rules apply on top of the [general damage formula](../../README.md#damage-formula).

| File | What it holds |
|---|---|
| `midori.hpp` / `midori.cpp` | Her constants (Elemental Specialization, engravings, Spirit Gauge) and her core passive |
| `midori_skills.hpp` | Her full moveset with motion values and Spirit Gauge markings |
| `midori_visages.hpp` | The visages she can use. **New Midori visages are added here** |

---

## Moveset

Motion values are in %. The game shows them rounded to 1 decimal, but **her real motion values are whole numbers × 1.15** (Chain Slash I shows 26.4% but is 23 × 1.15 = 26.45%). `midori_skills.hpp` writes them as `base * MV_SCALE` so the exact value is used. Every move fits this except Final Curtain's first hit (296.1). See [Validation](#validation) for how this was confirmed. The numbers in the table below are the rounded ones the game shows.

Skill types decide which engraving bonus a move would get (see [Engravings](#engravings)).

| Group | Type | Attacks (MV%) |
|---|---|---|
| Chain Slash | Basic (tagged as Skill) | Chain Slash I (26.4), II (14.9), III (24.1), IV (34.5), V (51.7), Sidestep Slash (24.1) |
| Evade | Basic | Sliding Slash (26.4), Side Slash (69.0), Peerless Slash (136.8) |
| Spirit Slash (Skill 1) | Skill | Spirit Slash I (40.3), II (44.8), III (131.1), Spirit Step Slash (44.8), Charged Spirit Blade (58.6) |
| Blade of Truth (Skill 2) | Skill | Blade of Truth - First hit (24.15), Second hit (24.15), Rupture I (101.2), Rupture II (63.2) |
| Moment of Insight (Skill 3) | Skill | Mandatory Gauge Level Down! (0), Moment of Insight I (88.5), II (141.4), Great II (177.1), III (282.9), Great III (354.2) |
| Final Curtain | Ultimate | Final Curtain (296.1), Rupture I (207.0), Rupture II (46.0) |

Ultimate: 110 max energy, starts with 30, 33 s cooldown.

---

## Core passive

Added to the Dmg% bucket:

- **+0.25% damage for every 1% Affinity**, capped at **+22.5%** (reached at 90% Affinity)
- **+0.025% damage for every point of Elemental Attack above 1000**

Buddy and visage Affinity / Elemental buffs count toward it (not confirmed, see the README).

---

## Elemental Specialization

Multiplies the total damage of every attack by **×1.35** (Fire Specialization VII, 35%), after everything else.

---

## Engravings

- **Skill Boost**: skills deal +1.8% damage at V, 3.6% at VI, 5.4% at VII, added to Dmg%. Basic attacks (Chain Slash) count as skills, so they get it too; evades don't. Set `SKILL_BOOST_PCT` in `midori.hpp` to your level (currently 3.6).
- **Final Curtain VII**: the ultimate deals +150% damage, but the in-game skill description already shows Final Curtain's motion values with it, so the calculator adds **+0%** (`ULTIMATE_BONUS_PCT = 0` in `midori.hpp`). Otherwise it would be counted twice.

How we found it: with the +150% added to the Dmg% bucket, Final Curtain came out at about 31.7k on average, while in game it hits 16.5k–17k. With +0% it comes out at about 17.5k, the same ~3–4% over the game that Chain Slash I shows. Treating it as a separate ×2.5 or ×1.5 multiplier, as +50%, or applying it only to some hits or only to the physical part all missed by 30% or more.

---

## Spirit Gauge

Each hit is multiplied by the gauge level it lands with:

| Level | Multiplier | Source |
|---|---|---|
| None | ×1.00 | |
| White | ×1.05 | Tested in game |
| Yellow | ×1.10 | In-game tutorial |
| Red | ×1.20 | Tested in game |

### Raising and lowering the gauge

Each attack can raise or lower the gauge one level. Current markings:

- **Raise the gauge (+1):** Peerless Slash, Spirit Slash III, Charged Spirit Blade, Blade of Truth - First hit
- **Lower the gauge (−1):** Mandatory Gauge Level Down!, Moment of Insight I, Moment of Insight II, Great Moment of Insight II, Moment of Insight III, Great Moment of Insight III

To change them, edit `midori_skills.hpp`: add `Gauge::Up` or `Gauge::Down` after the motion value, for example `Attack("Spirit Slash III", 131.1f, Gauge::Up)`. Attacks without it don't change the gauge. Update the list above too.

- An attack's own damage uses the gauge it lands with; the change happens after it hits.

### Moment of Insight: the windup already spends a level

Each Moment of Insight hit is multiplied by the gauge **one level below** the one you start it with. The windup of the attack already spends the level, so by the time it hits, the gauge has dropped.

To model this, start every Moment of Insight chain with **Mandatory Gauge Level Down!**: it deals 0 damage and only lowers the gauge one level. After it, each Moment of Insight hit uses the right (lower) multiplier.

For example, starting on red:

| Pick | Gauge when it hits |
|---|---|
| Mandatory Gauge Level Down! | red → yellow (0 damage) |
| Moment of Insight I | yellow (×1.10) |
| Moment of Insight II | white (×1.05) |

**Exception: if you parry with Moment of Insight I, skip Mandatory Gauge Level Down!** and start directly with Moment of Insight I.

Her main combo, starting on red, with the gauge level and active drop stacks each hit gets (see the [gauge drop passive](#gauge-drop-passive-midori-exclusive) for why the stacks lag behind):

| Pick | Gauge | Stacks | Multiplier |
|---|---|---|---|
| Mandatory Gauge Level Down! | red → yellow | n/a | 0 damage |
| Moment of Insight I | yellow | 0 | ×1.10 |
| Great Moment of Insight II | white | 1 | ×1.05 × 1.05 |
| Great Moment of Insight III - I | none | 2 | ×1.10 |
| Great Moment of Insight III - II | none | 3 | ×1.15 |

**Great Moment of Insight III** is one attack in game (354.2% = 308 × 1.15), but it lands as two hits, and the second hit already has the stack the first one activated. The calculator splits it as **91 × 1.15 = 104.65%** and **217 × 1.15 = 249.55%** (91 + 217 = 308). See [Validation](#validation) for how the split was found.

The combo builder tracks all of this on its own: press `G`, set red, then pick the attacks in order.

### Gauge drop passive (Midori exclusive)

**Only Midori has this.** Other Spirit Gauge characters (like MC LS) use the gauge multipliers but get no drop stacks, and the menu doesn't show or ask for stacks for them.

So for Midori the full formula has one more multiplier than the [general one](../../README.md#damage-formula):

```
damage = (physical + elemental) × MV% × 0.4 × Elemental Specialization × Spirit Gauge × Gauge drop stacks
```

Each time the gauge drops a level, Midori gets **+5%**, up to **3 stacks**. Stacks last for the rest of the combo.

**A stack doesn't apply right away.** It needs a drop and then a hit:

1. The gauge drops: the stack is **pending**.
2. The next hit that **deals damage** activates it, but doesn't get the bonus itself.
3. Every hit **after** that one gets the stack.

So if attack A drops the gauge, the next damaging hit B activates the stack and the hit after B is the first to get it. A hit that deals no damage (like Mandatory Gauge Level Down!) doesn't activate anything, so pending stacks wait for the next real hit. That's why in the combo above each hit has one stack fewer than the drops before it.

The stacks are a **global multiplier** on the whole hit, separate from the Dmg% bucket and from the Spirit Gauge multiplier:

```
damage × (1 + 5% × stacks)
```

For example, red with 2 stacks is ×1.20 (gauge) × 1.10 (stacks) = **×1.32**.

### In the combo builder

- Attacks that change the gauge show `gauge +1` or `gauge -1` next to them.
- The header shows the current gauge level, the active drop stacks with their multiplier and any pending drops, for example `Spirit Gauge: white (x1.05) | Gauge drop stacks: 1/3 (x1.05 global) +1 pending`.
- `G` sets the gauge level, the active stacks and the pending drops by hand, for example to start a combo on red.
- `U` (undo) also restores the gauge, stacks and pending drops to what they were before the last hit.

---

## Visages

Only the visages in `midori_visages.hpp` can be chosen or compared for her. Each one can have a comment, which the menu shows.

| Visage | Cost | Core elem | Elemental % | Note |
|---|---|---|---|---|
| Ruger Aidal | 3 | 0 | +24 | Only the +24% fire on hit; doesn't count the 5% affinity it also gives |
| Kush Base | 3 | 0 | +24 | Only the +24% fire on hit |
| Kush Conditions | 3 | +8 | +31 | Kushala with every condition met |

Fixed elemental bonuses from visages already appear in the character's Elemental % in game, so only the situational ones are entered here.

---

## Validation

### Current model

Tested on the training dummy with `stats/midori.txt` (AD 1437, EA 720, Affinity 37%, no Elemental Crit or Elemental %, Apex 9, Skill Boost 3.6%), no buddy, no visage, 100 / 100 hitzones, normal hits. Her main combo, starting on red:

| Hit | Gauge | Stacks | Calculator | In game |
|---|---|---|---|---|
| Moment of Insight I | yellow | 0 | 1516.3 | matches |
| Great Moment of Insight II | white | 1 | 3039.6 | matches |
| Great Moment of Insight III - I | none | 2 | 1792.0 | 1792 |
| Great Moment of Insight III - II | none | 3 | 4467.5 | 4468 |

### How we got here

1. **Exact motion values (× 1.15).** The game shows motion values rounded to 1 decimal. Comparing several attacks with the same setup (Chain Slash I, Spirit Slash I, Charged Spirit Blade, Moment of Insight I), damage ÷ motion value should be the same for all of them, but with the rounded values Spirit Slash I and Chain Slash I contradicted each other, so no formula change could fit both. Every one of her shown values is a whole number × 1.15 rounded (26.4 = 23 × 1.15 = 26.45, 40.3 = 35 × 1.15 = 40.25, ...), and with the exact values all attacks agree.
2. **A training ground bug, not a hidden bonus.** Those same tests looked like Midori had an extra +2.23% damage, but it turned out to be a bug in the training ground, so it was removed. Without it the combo above matches.
3. **Gauge drop stacks need a drop and then a hit.** Treating each drop as pending until the next damaging hit (see [Gauge drop passive](#gauge-drop-passive-midori-exclusive)) is what makes Moment of Insight I and Great Moment of Insight II match.
4. **Great Moment of Insight III split.** The first split (101.42 / 252.78) divided 354.2% in the ratio of the in-game hits (1792 : 4468), which assumes both hits get the same multiplier. They don't (2 and 3 stacks), so the first hit came out too low (1736.5) and the second too high (4525.5). Working back from 1792 at ×1.10 and 4468 at ×1.15 gives 104.66% + 249.60% = 354.26%, i.e. **91 × 1.15** and **217 × 1.15**, which add up to the full 308 × 1.15.

### Older test

Tested on the training dummy (max sliders, 80 / 80 hitzones), with AD 1531, EA 1118, Affinity 69.8%, Elemental Crit 11.7%, Elemental % 51.6, Apex 6, Ruger Aidal:

| Attack | In game | Calculator |
|---|---|---|
| Chain Slash I | 665 normal / 871 crit | 690 / 905 (about 3.7% high) |
| Final Curtain | 16.5k–17k | about 17.5k average |

The remaining ~3.7% gap is not explained yet. Candidates: the Apex bonus at level 6 (30% vs 30.5%), or the visage's 24% already being part of the sheet's Elemental %.
