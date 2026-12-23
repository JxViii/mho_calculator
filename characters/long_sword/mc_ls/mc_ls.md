# MC LS

The Fated Adventurer with the Long Sword (Classic moveset). These rules apply on top of the [general damage formula](../../README.md#damage-formula).

| File | What it holds |
|---|---|
| `mc_ls.hpp` / `mc_ls.cpp` | His constants (Elemental Specialization, engravings, Spirit Gauge) and his core passive |
| `mc_ls_skills.hpp` | His moveset with motion values and Spirit Gauge markings |
| `mc_ls_visages.hpp` | The visages he can use (none yet). **New MC LS visages are added here** |

---

## Moveset

| Group | Type | Attacks (MV%) |
|---|---|---|
| Chain Slash | Basic (tagged as Skill) | Chain Slash I (23), II (13), III (20), IV (28), V (39), Sidestep Slash (21) |
| Evade | Basic | Reverse Slash (46) |
| Spirit Slash (Skill 1) | Skill | Spirit Slash I (44), II (49), III (142), Spirit Step Slash (42) |
| Iai Slash (Skill 2) | Skill | Foresight Slash (34), Spirit Roundslash (74), Iai Spirit Slash (19), Iai Spirit Parry (0), Iai Spirit Slash - Rupture (104), Iai Slash (30) |
| Spirit Thrust (Skill 3) | Skill | Spirit Thrust (26), Spirit Helm Breaker - Rupture I (133), II (203), III (315), Spirit Armor Cleave (10), Spirit Armor Parry (0), Spirit Armor Cleave - Rupture (259) |
| Ultimate | Ultimate | **Missing** |

---

## Core passive (Hunting Technique IV)

Only active with an elemental specialization. Added to the Dmg% bucket:

- **+0.25% damage for every 1% Affinity**, capped at **+22.5%**
- **+2.5% damage for every 100 Elemental Attack above 1000**

Same as Midori's.

---

## Elemental Specialization

All Elemental Specialization Bonus VII: **×1.35** to the total damage with any elemental weapon (fire, water, thunder, ice or dragon).

---

## Engravings

**Skill Boost VII**: skills deal +5.4% damage. As with Midori, this is treated as already included in the motion values, so the calculator adds **+0%**.

---

## Spirit Gauge

Same multipliers as Midori: none ×1.00, white ×1.05, yellow ×1.10, red ×1.20.

Current markings:

- **Raise the gauge (+1):** Spirit Slash III, Spirit Roundslash, Iai Spirit Parry, Spirit Armor Parry
- **Lower the gauge (−1):** Spirit Helm Breaker - Rupture I, II and III, Spirit Armor Cleave

From the Spirit Thrust skill info:

- It needs at least 1 gauge level.
- The thrust sends him airborne on hit into a downward slash (Spirit Helm Breaker) that consumes 1 level and deals rupture damage. The game lists three Helm Breaker ruptures (I, II, III); pick the one you actually get. Each one consumes a level in the calculator. Which one you get probably depends on the gauge level, but that isn't confirmed.
- Tapping again consumes 1 level for a forward thrust (Spirit Armor Cleave) whose rupture deals the damage. The level is consumed on the Armor Cleave hit, so its Rupture uses the lower gauge. (insane work CAPCOM)
- The start of the action parries; a successful parry raises the gauge 1 level (Spirit Armor Parry, 0 damage). Iai Spirit Parry works the same for Iai Spirit Slash.
- On hit, the gauge rises automatically for a set duration. **This is not modelled.**

**Not confirmed:** Spirit Slash III raising the gauge mirrors Midori's Spirit Slash III. Check it in game.

---

## TODO

- The ultimate: name, motion values, energy
- Visages
- Confirm which attacks raise the gauge
