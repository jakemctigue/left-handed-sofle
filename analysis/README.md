# Layout analysis

`layout_analyzer.py` scores one-handed 4×6 layouts and searches for better ones. The current firmware layout and its numbers are in `final_layout.json`. `layout_analysis.json` holds the first round, scored with the default effort grid on a 75% prose / 25% code mix.

## Model

- **Fingers:** C1 and C2 pinky, C3 ring, C4 middle, C5 and C6 index; space on the thumb.
- **Corpus:** 400,000 English words sampled by frequency from the `wordfreq` list (top 40,000), with a period about every 14 words and a comma about every 17. The symbol layer uses about 3 MB of the Python standard library, since English prose has too few symbols to count.
- **Effort grid (`EFFORT_GUITARIST`):** pinky and ring keys cost about the same as middle and index keys, reflecting strong, trained pinky and ring fingers. The outer pinky column is a cheap reach. The index finger's inner stretch column and the top row stay costly. These values are a judgement call, not measurements.
- **Cost:** average effort per character, plus 0.06 per percent of same-finger pairs, plus 0.10 per percent of combo-colliding pairs.
- **Search:** simulated annealing from 26 random starts (60,000–100,000 steps each), then four low-temperature refinement passes. All refinement passes converged on the same layout.

## Metrics

- **Same-finger pairs:** two consecutive characters typed by one finger on two different keys, as a percentage of all character pairs. This is the main speed limit for any layout.
- **Combo collisions:** how often two consecutive characters, typed as normal single keys, are the two keys of a combo. A fast roll of such a pair can fire the combo by mistake.
- **Effort:** average key cost per character.

## Results (English prose)

| Layout | Same-finger pairs | Combo collisions | Effort | Home row |
|---|---|---|---|---|
| Original firmware | 15.4% | 5.8% (all combos) | 1.03 | 36% |
| First-round candidate (mix corpus, default grid) | 3.9% | 0.06% (letter combos) | 1.02 | 30% |
| **Current firmware** | **3.3%** | **0.09% (all combos)** | **0.97** | **35%** |

The six rarest symbols in English (`; z q x j '`) are combos; every other letter has its own key.

## Combo placement

Letter combos come from the optimizer. Utility combos were then placed only on key pairs that English types back to back less than once in 5,000 pairs. Only 11 such pairs remain, so 13 of the original 24 utility combos were replaced by keys that already exist elsewhere:

- **Backspace:** the T5 thumb tap.
- **Home, End, arrows, Delete, Caps Lock:** the NAV layer.
- **Undo, copy, paste, cut, select-all:** Ctrl plus a letter.
- **Colon:** Shift plus `;`.

## Symbol layer

Symbols are placed by frequency in Python code. Each bracket pair, and `/` with `\`, sits side by side on two different fingers. A second optimization pass added same-finger repeats to the cost. That cut same-finger symbol pairs from 17.6% to 1.4% at the same effort; the biggest win was separating `)` from `:` and `_` from `=`.

## Caveats

- The effort grid is an estimate of one person's hand. Adjust `EFFORT_GUITARIST` if some keys feel harder than the model assumes.
- The number layer keeps conventional digit order (1–5 home row, 6–0 bottom row). Its same-finger repeat rate in code is about 15%; reordering it is possible, but it would trade away familiarity.
