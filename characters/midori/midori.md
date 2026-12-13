# Midori

How the calculator models Midori (Long Sword, Classic moveset). These rules apply on top of the [general damage formula](../../README.md#damage-formula).

| File | What it holds |
|---|---|
| `midori.hpp` / `midori.cpp` | Her constants (Elemental Specialization, engravings, Spirit Gauge) and her core passive |
| `midori_skills.hpp` | Her full moveset with motion values and Spirit Gauge markings |
| `midori_visages.hpp` | The visages she can use. **New Midori visages are added here** |

---

## Moveset

Motion values are in %. Skill types decide which engraving bonus a move would get (see [Engravings](#engravings)).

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

So the real damage goes as follows when we are talking about multipliers:
> I'll be talking in this notation: "spirit gauge level" | "gauge drop boost stacks"
- Moment of Insight I - yellow | 0
- Moment of Insight II - white | 1
- Moment of Insight III - first hit - none | 2
- Moment of Insight III - second hit - none | 3

If you want to recreate the combo you have to set up the gauge yourself in each step

### Gauge drop passive (Midori exclusive)

**Only Midori has this.** Other Spirit Gauge characters (like MC LS) use the gauge multipliers but get no drop stacks, and the menu doesn't show or ask for stacks for them.

So for Midori the full formula has one more multiplier than the [general one](../../README.md#damage-formula):

```
damage = (physical + elemental) × MV% × 0.4 × Elemental Specialization × Spirit Gauge × Gauge drop stacks
```

Each time the gauge drops a level, Midori gets **+5%**, up to **3 stacks**. Stacks last for the rest of the combo.

The stacks are a **global multiplier** on the whole hit, separate from the Dmg% bucket and from the Spirit Gauge multiplier:

```
damage × (1 + 5% × stacks)
```

For example, red with 2 stacks is ×1.20 (gauge) × 1.10 (stacks) = **×1.32**.

### In the combo builder

- Attacks that change the gauge show `gauge +1` or `gauge -1` next to them.
- The header shows the current gauge level and the drop stacks with their multiplier, for example `Spirit Gauge: red (x1.2) | Gauge drop stacks: 2/3 (x1.1 global)`.
- `G` sets the gauge level and stacks by hand, for example to start a combo on red.
- `U` (undo) also restores the gauge and stacks to what they were before the last hit.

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

Tested on the training dummy (max sliders, 80 / 80 hitzones), with AD 1531, EA 1118, Affinity 69.8%, Elemental Crit 11.7%, Elemental % 51.6, Apex 6, Ruger Aidal:

| Attack | In game | Calculator |
|---|---|---|
| Chain Slash I | 665 normal / 871 crit | 690 / 905 (about 3.7% high) |
| Final Curtain | 16.5k–17k | about 17.5k average |

The remaining ~3.7% gap is not explained yet. Candidates: the Apex bonus at level 6 (30% vs 30.5%), or the visage's 24% already being part of the sheet's Elemental %.
