# Pyro

How the calculator models Pyro (Long Sword, Classic moveset). These rules apply on top of the [general damage formula](../../README.md#damage-formula).

| File | What it holds |
|---|---|
| `pyro.hpp` / `pyro.cpp` | His constants (Elemental Specialization, engravings, Spirit Gauge) and his core passive |
| `pyro_skills.hpp` | His full moveset with motion values and Spirit Gauge markings |
| `pyro_visages.hpp` | The visages he can use. **New Pyro visages are added hise** |

---

## Moveset

Motion values are in %. The game shows them rounded to 1 decimal, but **his real motion values are whole numbers × 1.15** (Chain Slash I shows 26.4% but is 23 × 1.15 = 26.45%). `pyro_skills.hpp` writes them as `base * MV_SCALE` so the exact value is used. Every move fits this except Final Curtain's first hit (296.1). See [Validation](#validation) for how this was confirmed. The numbers in the table below are the rounded ones the game shows.

Skill types decide which engraving bonus a move would get (see [Engravings](#engravings)).
---

## Core passive

Added to the Dmg% bucket:

- **+0.2% damage for every 1% Dragon Damage**, capped at **+22.5%** (reached at 115% Ele)
- **+0.025% damage for every point of Elemental Attack above 1000**

Buddy and visage Affinity / Elemental buffs count toward it (not confirmed, see the README).

---

## Elemental Specialization

Multiplies the total damage of every attack by **×1.35** (Fire Specialization VII, 35%), after everything else.

---
## Visages

Only the visages in `pyro_visages.hpp` can be chosen or compared for his. Each one can have a comment, which the menu shows.

| Visage | Cost | Core elem | Elemental % | Note |
|---|---|---|---|---|
| Ruger Aidal | 3 | 0 | +24 | Only the +24% fire on hit; doesn't count the 5% affinity it also gives |
| Kush Base | 3 | 0 | +24 | Only the +24% fire on hit |
| Kush Conditions | 3 | +8 | +31 | Kushala with every condition met |

Fixed elemental bonuses from visages already appear in the character's Elemental % in game, so only the situational ones are entered hise.

---

## Validation

