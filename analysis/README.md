# Layout analysis

`layout_analyzer.py` scores a one-handed 4×6 layout and searches for better ones. `layout_analysis.json` holds the full results of the run summarized below.

## Model

- **Fingers:** C1 and C2 pinky, C3 ring, C4 middle, C5 and C6 index; space on the thumb.
- **Prose corpus:** 400,000 words sampled by frequency from the `wordfreq` English list (top 40,000), with a period about every 14 words and a comma about every 17.
- **Code corpus:** about 3 MB of the Python standard library, lowercased. Characters that are not on BASE break the bigram chain.
- **Scoring mix:** "mix" weights prose 75% and code 25%.
- **Effort grid:** per-key effort values are a judgement call (home row cheapest, outer columns and top row dearest), not measurements of anyone's hand.

All of these are adjustable at the top of the script.

## Metrics

- **SFB:** same-finger bigram. Two consecutive characters typed by the same finger on different keys, as a percentage of all bigrams. This is the main speed limit for any layout.
- **Combo collision:** how often two consecutive characters, typed as normal single keys, are the two keys of a combo. A fast roll of such a pair can fire the combo by mistake.
- **Effort:** average key cost per character, using the grid above.

## Results (mix corpus)

| Layout | SFB | Combo collisions | Effort | Index-finger load |
|---|---|---|---|---|
| Current firmware | 15.0% | 5.7% all 30 letter-key combos (2.3% for the 6 letter combos) | 1.21 | 30% |
| Light touch (3 changes) | 8.5% | 0.7% (letter combos) | 1.20 | 25% |
| Fully re-optimized | 4.0% | 0.07% (letter combos) | 1.23 | 21% |

The current combos that most often collide with ordinary typing are:

- E+N (K): 1.2% of bigrams
- E+T (Enter): 1.1%
- T+N (Left): 0.5%
- A+E (V): 0.45%
- R+U (Paste): 0.43%
- H+I (J): 0.42%

### Light-touch candidate

Three changes, chosen greedily by the optimizer:

1. Swap O and M.
2. Swap L and I.
3. Move K to N+M.

```
 ;  B  W  F  G  Y
 ,  D  I  S  H  L
 '  A  E  T  N  M   <- home
 .  P  O  C  R  U
combos: J=H+L  K=N+M  Q=;+B  V=A+E  X=S+H  Z=.+P
```

### Fully re-optimized candidate

The six rarest symbols in the mix (`; q z j x '`) become combos; V and K become single keys.

```
 K  Y  L  A  G  W
 .  ,  S  O  F  C
 M  H  N  E  T  P   <- home
 V  U  R  I  D  B
combos: '=F+C  ;=D+B  J=H+N  Q=S+F  X=M+N  Z=M+H
```

## Caveats

- The optimizer's layout reflects the effort grid; for example, it places A on the top row. Treat it as a starting point, not a finished design.
- Neither candidate has been typed by a person.
- The candidates only re-place letters and letter combos. The utility, editing, bracket and navigation combos would also need moving to low-collision pairs.
