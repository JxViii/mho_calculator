# MC HBG: Charge Up vs Umbral Ruger vs RBD vs RPR

Analysis from 2027-01-02. Every number is the calculator's own output: a script typed the menu choices into `./mho` and read the combo's TOTAL line, on that day's working tree (uncommitted).

## Setups

Each setup has its own stats file and armor preset:

| Setup | Stats file | Preset |
|---|---|---|
| Charge Up | `stats/hbg_charge.txt` | "Dfl + Charge Up" |
| Umbral Ruger | `stats/hbg_umbral.txt` | "Dfl + Umbral Ruger" |
| RBD | `stats/hbg_rbd.txt` | "RBD 7Charge" |
| RPR | `stats/hbg_rpr.txt` | "RPR 7Charge" |

- **r17** uses the same presets with levels set by hand, because the r17 presets are commented out:
  - Charge Up: Concentration: Reload 5 and Synergic Charge 3
  - Umbral: Concentration: Reload 4 and Crystalshatter Pursuit 4
  - RBD and RPR: Concentration: Reload 4
  - Stats files are unchanged.
- **The same for all four:** SSR Buddy Off Element tier 2, Rad Azure Rathalos + 4 thunder, Reinforced Rifling + Veteran Gunner, average hit.
- **Combos:** a "sticky" is `Special Ammo - First Hit` + `Sticky Ammo`. Every combo starts with Reload.

## Verdict

- **Base presets:**
  - Umbral Ruger is best on combo B at 80/95, +0.30% over Charge Up.
  - Charge Up is best on parts with a low element hitzone, below roughly 80% of the weapon hitzone. Example: below element 65 on a weapon-80 part.
  - RBD (-1.38%) and RPR (-2.66%) trail Charge Up on every hitzone tested.
- **r17:**
  - Umbral Ruger is best almost everywhere, +1.60% at 80/95. Crystalshatter Pursuit 4 adds +30% dmg and +4% affinity.
  - RBD (-5.72%) and RPR (-6.88%) fall further behind, because Charge Up's r17 levels add more than their Concentration: Reload 4.
- **Uptime decides it in real fights.** The conditional skills are Charge Up's Synergic Charge, and Umbral's Skyglow, Disruptor Strike and Crystalshatter Pursuit.
  - The armor list notes no condition for Desperation, Radiant Power Surge, Unshaken Resolve or Radiant Frenzy, so RBD and RPR don't lose damage when uptime drops.
  - With low uptime, the order flips. For base, RBD beats Charge Up below 77.3% uptime and beats Umbral below 85.1%.
  - The ties for both tiers are listed below.
- **The combo barely matters** (±0.2%). Sticky Ammo ignores hitzones (`.setFixed()`), so sticky-heavy combos move least with the hitzone.
- **Stats:**
  - More elemental % or Elemental Attack narrows the gap to Charge Up for all three.
  - More affinity helps Umbral and RPR.
  - More Ele. Crit DMG helps Umbral and RBD.
  - More Physical Attack helps Charge Up.
- **Kojiro tier 2** (+40% elem after the first rupture) helps all three against Charge Up.

## Code issues found along the way

- Fixed by you: both Umbral presets used to say `"Skyglow Supression"` (one p), so Skyglow Suppression's +6% was skipped. The hand simulations from before the fix had Charge Up ahead by about 1.7% for that reason.
- Open: in `mc_hbg_armor_sets.hpp`, the preset list's closing `};` sits inside the comment on the last line, so the file doesn't compile. The analysis used a scratch copy with it added back.

## Results

"vs Charge Up" = that setup ÷ Charge Up − 1 on average damage.

### Base presets

| Setup | Affinity | Ele. Crit DMG | Armor skills | Armor dmg % | Combo B at 80/95 | vs Charge Up | Rank |
|---|---|---|---|---|---|---|---|
| Charge Up | 52 | 16.2 | Capacity Boost 7, Charge Up 6, Concentration: Reload 3, Synergic Charge 2 | 93 | 131,133.8 | 0.00% | 2 |
| Umbral Ruger | 54 | 26.2 | Capacity Boost 7, Skyglow Suppression 1, Disruptor Strike 3, Concentration: Reload 3, Crystalshatter Pursuit 2 | 82 (+2% affinity) | 131,529.7 | +0.30% | 1 |
| RBD | 58 | 16.2 | Desperation 1, Radiant Power Surge 1, Capacity Boost 7, Concentration: Reload 3 | 82 | 129,328.4 | -1.38% | 3 |
| RPR | 54 | 31.2 | Unshaken Resolve 3, Radiant Frenzy 1, Capacity Boost 7, Concentration: Reload 3 | 72 | 127,646.9 | -2.66% | 4 |

| Combo (80/95) | Charge Up | Umbral | RBD | RPR | Best |
|---|---|---|---|---|---|
| A: 4 stickies + WH x50 | 84,145.1 | 84,417.3 (+0.32%) | 82,990.8 (-1.37%) | 81,933.0 (-2.63%) | Umbral Ruger |
| B: 4 st + 6 spread + 4 st + WH x50 | 131,133.8 | 131,529.7 (+0.30%) | 129,328.4 (-1.38%) | 127,646.9 (-2.66%) | Umbral Ruger |
| C: 4 st + 12 spread + 4 st + WH x50 | 151,061.6 | 151,537.1 (+0.31%) | 148,986.3 (-1.37%) | 147,071.9 (-2.64%) | Umbral Ruger |
| D: 3x(4 st + 6 spread) + WH x50 | 198,050.3 | 198,649.5 (+0.30%) | 195,323.9 (-1.38%) | 192,785.8 (-2.66%) | Umbral Ruger |
| E: 30 spread | 99,612.2 | 100,008.7 (+0.40%) | 98,262.6 (-1.35%) | 97,097.0 (-2.52%) | Umbral Ruger |
| F: WH x50 only | 57,075.6 | 57,303.1 (+0.40%) | 56,302.5 (-1.35%) | 55,635.0 (-2.52%) | Umbral Ruger |
| G: 12 stickies | 81,182.3 | 81,314.7 (+0.16%) | 80,038.3 (-1.41%) | 78,865.8 (-2.85%) | Umbral Ruger |

Best setup by weapon HZV (combo B):

- weapon 20: Charge Up, then Umbral Ruger from element 12
- weapon 40: Charge Up, then Umbral Ruger from element 30
- weapon 60: Charge Up, then Umbral Ruger from element 47
- weapon 80: Charge Up, then Umbral Ruger from element 65
- weapon 100: Charge Up, then Umbral Ruger from element 83
- weapon 120: Charge Up, then Umbral Ruger from element 101

| Setup | Switched off | Condition noted | Average | vs same setup | vs Charge Up all on |
|---|---|---|---|---|---|
| Charge Up | none | - | 131,133.8 | 0.00% | 0.00% |
| Charge Up | Charge Up | no | 121,089.6 | -7.66% | -7.66% |
| Charge Up | Synergic Charge | yes | 123,182.1 | -6.06% | -6.06% |
| Charge Up | Concentration: Reload | yes | 123,182.1 | -6.06% | -6.06% |
| Umbral Ruger | none | - | 131,529.7 | 0.00% | +0.30% |
| Umbral Ruger | Skyglow Suppression | yes | 128,934.6 | -1.97% | -1.68% |
| Umbral Ruger | Disruptor Strike | yes | 126,339.5 | -3.95% | -3.66% |
| Umbral Ruger | Crystalshatter Pursuit | yes | 124,462.6 | -5.37% | -5.09% |
| Umbral Ruger | Skyglow + Disruptor + Crystalshatter | yes | 116,725.3 | -11.26% | -10.99% |
| Umbral Ruger | Concentration: Reload | yes | 123,312.0 | -6.25% | -5.96% |
| RBD | none | - | 129,328.4 | 0.00% | -1.38% |
| RBD | Desperation | no | 119,541.9 | -7.57% | -8.84% |
| RBD | Radiant Power Surge | no | 125,498.9 | -2.96% | -4.30% |
| RBD | Concentration: Reload | yes | 121,243.9 | -6.25% | -7.54% |
| RPR | none | - | 127,646.9 | 0.00% | -2.66% |
| RPR | Unshaken Resolve | no | 122,434.6 | -4.08% | -6.63% |
| RPR | Radiant Frenzy | no | 123,303.3 | -3.40% | -5.97% |
| RPR | Concentration: Reload | yes | 119,394.1 | -6.47% | -8.95% |

Ties by uptime of each set's own conditional skills (same uptime for all): Charge Up = Umbral at 94.2%, Charge Up = RBD at 77.3%, Charge Up = RPR at 56.1%, Umbral = RBD at 85.1%, Umbral = RPR at 73.8%. Below each number, the set with fewer conditional skills wins.

| Step (combo B, 80/95) | Average | Change |
|---|---|---|
| Umbral: Remove Charge Up 6 + Synergic Charge 2 (-43% dmg) | 113,137.9 | -13.72% |
| Umbral: Add Skyglow 1 + Disruptor Strike 3 (+18% dmg) | 120,671.1 | +6.66% |
| Umbral: Add Crystalshatter Pursuit 2 (+14% dmg, +2% affinity) | 127,460.6 | +5.63% |
| Umbral: Umbral gear: +2% affinity | 128,393.3 | +0.73% |
| Umbral: Umbral gear: +10% Ele. Crit DMG | 131,529.7 | +2.44% |
| RBD: Remove Charge Up 6 + Synergic Charge 2 (-43% dmg) | 113,137.9 | -13.72% |
| RBD: Add Desperation 1 + Radiant Power Surge 1 (+32% dmg) | 126,530.2 | +11.84% |
| RBD: RBD gear: +6% affinity | 129,328.4 | +2.21% |
| RPR: Remove Charge Up 6 + Synergic Charge 2 (-43% dmg) | 113,137.9 | -13.72% |
| RPR: Add Unshaken Resolve 3 + Radiant Frenzy 1 (+22% dmg) | 122,345.1 | +8.14% |
| RPR: RPR gear: +2% affinity | 123,252.2 | +0.74% |
| RPR: RPR gear: +15% Ele. Crit DMG | 127,646.9 | +3.57% |

| Change (combo B, 80/95) | Umbral vs Charge | RBD vs Charge | RPR vs Charge | Best |
|---|---|---|---|---|
| As tested (SSR tier 2, visage, both insights) | +0.30% | -1.38% | -2.66% | Umbral Ruger |
| No buddy | +0.30% | -1.38% | -2.66% | Umbral Ruger |
| SSR Buddy Off Element tier 3 | +0.30% | -1.38% | -2.66% | Umbral Ruger |
| Kojiro tier 2 (+40% elem from the first rupture) | +0.63% | -1.18% | -2.08% | Umbral Ruger |
| No visage | +0.12% | -1.54% | -3.02% | Umbral Ruger |
| No insights | +0.31% | -1.37% | -2.65% | Umbral Ruger |

### r17

| Setup | Affinity | Ele. Crit DMG | Armor skills | Armor dmg % | Combo B at 80/95 | vs Charge Up | Rank |
|---|---|---|---|---|---|---|---|
| Charge Up | 52 | 16.2 | Capacity Boost 7, Charge Up 6, Concentration: Reload 5, Synergic Charge 3 | 115 | 140,341.0 | 0.00% | 2 |
| Umbral Ruger | 54 | 26.2 | Capacity Boost 7, Skyglow Suppression 1, Disruptor Strike 3, Concentration: Reload 4, Crystalshatter Pursuit 4 | 105 (+4% affinity) | 142,590.7 | +1.60% | 1 |
| RBD | 58 | 16.2 | Desperation 1, Radiant Power Surge 1, Capacity Boost 7, Concentration: Reload 4 | 89 | 132,306.9 | -5.72% | 3 |
| RPR | 54 | 31.2 | Unshaken Resolve 3, Radiant Frenzy 1, Capacity Boost 7, Concentration: Reload 4 | 79 | 130,687.3 | -6.88% | 4 |

| Combo (80/95) | Charge Up | Umbral | RBD | RPR | Best |
|---|---|---|---|---|---|
| A: 4 stickies + WH x50 | 90,048.6 | 91,512.4 (+1.63%) | 84,900.6 (-5.72%) | 83,883.0 (-6.85%) | Umbral Ruger |
| B: 4 st + 6 spread + 4 st + WH x50 | 140,341.0 | 142,590.7 (+1.60%) | 132,306.9 (-5.72%) | 130,687.3 (-6.88%) | Umbral Ruger |
| C: 4 st + 12 spread + 4 st + WH x50 | 161,663.0 | 164,276.3 (+1.62%) | 152,415.9 (-5.72%) | 150,573.4 (-6.86%) | Umbral Ruger |
| D: 3x(4 st + 6 spread) + WH x50 | 211,955.5 | 215,354.6 (+1.60%) | 199,822.1 (-5.72%) | 197,377.7 (-6.88%) | Umbral Ruger |
| E: 30 spread | 106,583.5 | 108,399.6 (+1.70%) | 100,518.1 (-5.69%) | 99,401.8 (-6.74%) | Umbral Ruger |
| F: WH x50 only | 61,069.5 | 62,110.4 (+1.70%) | 57,594.7 (-5.69%) | 56,955.5 (-6.74%) | Umbral Ruger |
| G: 12 stickies | 86,910.8 | 88,177.7 (+1.46%) | 81,891.1 (-5.78%) | 80,754.3 (-7.08%) | Umbral Ruger |

Best setup by weapon HZV (combo B):

- weapon 20: Umbral Ruger
- weapon 40: Umbral Ruger
- weapon 60: Umbral Ruger
- weapon 80: Umbral Ruger
- weapon 100: Umbral Ruger
- weapon 120: Charge Up, then Umbral Ruger from element 1

| Setup | Switched off | Condition noted | Average | vs same setup | vs Charge Up all on |
|---|---|---|---|---|---|
| Charge Up | none | - | 140,341.0 | 0.00% | 0.00% |
| Charge Up | Charge Up | no | 130,296.8 | -7.16% | -7.16% |
| Charge Up | Synergic Charge | yes | 129,041.3 | -8.05% | -8.05% |
| Charge Up | Concentration: Reload | yes | 126,530.2 | -9.84% | -9.84% |
| Umbral Ruger | none | - | 142,590.7 | 0.00% | +1.60% |
| Umbral Ruger | Skyglow Suppression | yes | 139,979.6 | -1.83% | -0.26% |
| Umbral Ruger | Disruptor Strike | yes | 137,368.6 | -3.66% | -2.12% |
| Umbral Ruger | Crystalshatter Pursuit | yes | 127,471.5 | -10.60% | -9.17% |
| Umbral Ruger | Skyglow + Disruptor + Crystalshatter | yes | 119,734.2 | -16.03% | -14.68% |
| Umbral Ruger | Concentration: Reload | yes | 131,276.1 | -7.94% | -6.46% |
| RBD | none | - | 132,306.9 | 0.00% | -5.72% |
| RBD | Desperation | no | 122,520.4 | -7.40% | -12.70% |
| RBD | Radiant Power Surge | no | 128,477.4 | -2.89% | -8.45% |
| RBD | Concentration: Reload | yes | 121,243.9 | -8.36% | -13.61% |
| RPR | none | - | 130,687.3 | 0.00% | -6.88% |
| RPR | Unshaken Resolve | no | 125,475.1 | -3.99% | -10.59% |
| RPR | Radiant Frenzy | no | 126,343.8 | -3.32% | -9.97% |
| RPR | Concentration: Reload | yes | 119,394.1 | -8.64% | -14.93% |

Ties by uptime of each set's own conditional skills (same uptime for all): Charge Up = Umbral at 80.5%, Charge Up = RBD at 28.9%, Charge Up = RPR at 14.6%, Umbral = RBD at 55.0%, Umbral = RPR at 47.9%. Below each number, the set with fewer conditional skills wins.

| Step (combo B, 80/95) | Average | Change |
|---|---|---|
| Umbral: Remove Charge Up 6 + Synergic Charge 3 (-51% dmg) | 118,997.0 | -15.21% |
| Umbral: Concentration: Reload 5 -> 4 (-7% dmg) | 116,067.5 | -2.46% |
| Umbral: Add Skyglow 1 + Disruptor Strike 3 (+18% dmg) | 123,600.6 | +6.49% |
| Umbral: Add Crystalshatter Pursuit 4 (+30% dmg, +4% affinity) | 138,126.2 | +11.75% |
| Umbral: Umbral gear: +2% affinity | 139,114.9 | +0.72% |
| Umbral: Umbral gear: +10% Ele. Crit DMG | 142,590.7 | +2.50% |
| RBD: Remove Charge Up 6 + Synergic Charge 3 (-51% dmg) | 118,997.0 | -15.21% |
| RBD: Concentration: Reload 5 -> 4 (-7% dmg) | 116,067.5 | -2.46% |
| RBD: Add Desperation 1 + Radiant Power Surge 1 (+32% dmg) | 129,459.8 | +11.54% |
| RBD: RBD gear: +6% affinity | 132,306.9 | +2.20% |
| RPR: Remove Charge Up 6 + Synergic Charge 3 (-51% dmg) | 118,997.0 | -15.21% |
| RPR: Concentration: Reload 5 -> 4 (-7% dmg) | 116,067.5 | -2.46% |
| RPR: Add Unshaken Resolve 3 + Radiant Frenzy 1 (+22% dmg) | 125,274.7 | +7.93% |
| RPR: RPR gear: +2% affinity | 126,198.1 | +0.74% |
| RPR: RPR gear: +15% Ele. Crit DMG | 130,687.3 | +3.56% |

| Change (combo B, 80/95) | Umbral vs Charge | RBD vs Charge | RPR vs Charge | Best |
|---|---|---|---|---|
| As tested (SSR tier 2, visage, both insights) | +1.60% | -5.72% | -6.88% | Umbral Ruger |
| No buddy | +1.60% | -5.72% | -6.88% | Umbral Ruger |
| SSR Buddy Off Element tier 3 | +1.60% | -5.72% | -6.88% | Umbral Ruger |
| Kojiro tier 2 (+40% elem from the first rupture) | +1.89% | -5.30% | -6.10% | Umbral Ruger |
| No visage | +1.47% | -6.08% | -7.42% | Umbral Ruger |
| No insights | +1.61% | -5.72% | -6.87% | Umbral Ruger |

## Assumptions

- Armor skill values are the ones in `armor_skills_list.hpp`, counted as always on unless a table switches one off.
- The uptime ties assume every set's own conditional skills share one uptime, and Concentration: Reload stays on in all four. Damage grows in a straight line with a buff's uptime, so a partial uptime lands between the "on" and "off" results.
- If Desperation, Radiant Power Surge, Unshaken Resolve or Radiant Frenzy have a condition in game, RBD and RPR lose their steady advantage at low uptime.
- "Other stats" runs add the same change to all four stats files.
