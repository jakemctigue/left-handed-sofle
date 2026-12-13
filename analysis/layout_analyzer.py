
"""layout_analyzer.py - score one-handed 4x6 layouts (Sofle left half).

Model (all assumptions are the author's picks, not measured on the user):
  rows R1..R4 (R3 = home), cols C1..C6. Fingers: C1,C2 pinky; C3 ring;
  C4 middle; C5,C6 index; space on the thumb.
  A combo symbol presses two keys at once. Metrics are over adjacent
  character pairs (bigrams) in the corpus, space included.
"""
import numpy as np, random, glob, sysconfig, re

SYMS = list("abcdefghijklmnopqrstuvwxyz.,';") + [" "]
SI = {s: i for i, s in enumerate(SYMS)}
S = len(SYMS)
SPACE = SI[" "]
FINGER_OF_COL = {1: 0, 2: 0, 3: 1, 4: 2, 5: 3, 6: 3}
FINGER_NAMES = ["pinky", "ring", "middle", "index", "thumb"]
EFFORT_DEFAULT = {  # per-key effort, my pick; home row R3 cheapest
 1: [3.5, 2.6, 2.0, 1.8, 2.2, 3.0],
 2: [2.6, 1.6, 1.2, 1.1, 1.3, 2.0],
 3: [2.2, 1.0, 0.7, 0.6, 0.7, 1.6],
 4: [3.0, 2.0, 1.6, 1.4, 1.5, 2.4]}
# Trained pinky and ring fingers (15 years of guitar): pinky and ring keys cost
# about the same as middle/index; the outer pinky column is a cheap reach.
# The index finger's inner stretch column and the top row stay costly. My pick.
EFFORT_GUITARIST = {
 1: [2.0, 1.7, 1.6, 1.6, 1.8, 2.6],
 2: [1.4, 1.1, 1.0, 1.0, 1.1, 1.8],
 3: [1.0, 0.65, 0.6, 0.6, 0.65, 1.4],
 4: [1.6, 1.3, 1.2, 1.2, 1.3, 2.0]}
EFFORT = EFFORT_GUITARIST
KEYS = [(r, c) for r in range(1, 5) for c in range(1, 7)]
KI = {k: i for i, k in enumerate(KEYS)}
KEY_EFF = np.array([EFFORT[r][c - 1] for r, c in KEYS])
KEY_FIN = np.array([FINGER_OF_COL[c] for r, c in KEYS])
COMBO_PENALTY = 0.5

def bigrams_from_text(text):
    U = np.zeros(S); B = np.zeros((S, S))
    prev = None
    for ch in text:
        i = SI.get(ch)
        if i is None:
            prev = None; continue
        U[i] += 1
        if prev is not None: B[prev, i] += 1
        prev = i
    return U, B

def prose_corpus(n_words=400000, seed=7):
    from wordfreq import top_n_list, word_frequency
    words = [w for w in top_n_list("en", 40000) if re.fullmatch(r"[a-z']+", w)]
    p = np.array([word_frequency(w, "en") for w in words]); p /= p.sum()
    rng = np.random.default_rng(seed)
    picks = rng.choice(len(words), size=n_words, p=p)
    out = []
    for j in picks:
        w = words[j]; r = rng.random()
        if r < 1/14: w += "."          # ~1 sentence end per 14 words (my pick)
        elif r < 1/14 + 1/17: w += ","  # ~1 comma per 17 words (my pick)
        out.append(w)
    return " ".join(out)

def code_corpus(max_chars=3_000_000):
    files = sorted(glob.glob(sysconfig.get_paths()["stdlib"] + "/*.py"))
    buf, n = [], 0
    for f in files:
        try: t = open(f, encoding="utf-8").read().lower()
        except Exception: continue
        buf.append(t); n += len(t)
        if n > max_chars: break
    return "\n".join(buf)

class Layout:
    """singles: {sym: (row, col)}; combos: {sym: ((r,c),(r,c))}"""
    def __init__(self, name, singles, combos, util_combos=()):
        self.name, self.singles, self.combos = name, dict(singles), dict(combos)
        self.util = list(util_combos)   # non-letter combos on base keys
    def arrays(self):
        fk = -np.ones((S, 5), dtype=int)   # key used by each finger, per symbol
        sk = -np.ones(S, dtype=int)        # single key index per symbol
        eff = np.zeros(S); fin_hits = np.zeros((S, 5))
        for s, k in self.singles.items():
            i, ki = SI[s], KI[k]
            sk[i] = ki; fk[i, KEY_FIN[ki]] = ki
            eff[i] = KEY_EFF[ki]; fin_hits[i, KEY_FIN[ki]] += 1
        for s, (k1, k2) in self.combos.items():
            i, a, b = SI[s], KI[k1], KI[k2]
            eff[i] = KEY_EFF[a] + KEY_EFF[b] + COMBO_PENALTY
            fa, fb = KEY_FIN[a], KEY_FIN[b]
            if fa == fb: fk[i, fa] = 100 + a * 30 + b   # one finger on two keys
            else: fk[i, fa] = a; fk[i, fb] = b
            fin_hits[i, fa] += 1; fin_hits[i, fb] += 1
        fk[SPACE, 4] = 99; fin_hits[SPACE, 4] = 1; eff[SPACE] = 0.5
        return fk, sk, eff, fin_hits

def score(lay, U, B, combo_sets=("letters", "util")):
    fk, sk, eff, fin_hits = lay.arrays()
    tot_b = B.sum(); tot_u = U.sum()
    a = fk[:, None, :]; b = fk[None, :, :]
    sfb_m = ((a >= 0) & (b >= 0) & (a != b)).any(-1)
    np.fill_diagonal(sfb_m, False)
    sfb = (B * sfb_m).sum() / tot_b * 100
    P = np.zeros((24, 24))
    pairs = []
    if "letters" in combo_sets: pairs += [(KI[k1], KI[k2]) for k1, k2 in lay.combos.values()]
    if "util" in combo_sets: pairs += [(KI[k1], KI[k2]) for k1, k2 in lay.util]
    for x, y in pairs: P[x, y] = P[y, x] = 1
    ok = sk >= 0
    coll_m = np.zeros((S, S))
    idx = np.where(ok)[0]
    coll_m[np.ix_(idx, idx)] = P[np.ix_(sk[idx], sk[idx])]
    coll = (B * coll_m).sum() / tot_b * 100
    effort = (U * eff).sum() / tot_u
    load = (U[:, None] * fin_hits).sum(0); load = load / load.sum() * 100
    home = sum(U[SI[s]] for s, k in lay.singles.items() if k[0] == 3) / tot_u * 100
    stretch = sum(U[SI[s]] for s, k in lay.singles.items() if k[1] in (1, 6)) / tot_u * 100
    return dict(sfb_pct=sfb, combo_collision_pct=coll, effort=effort,
                home_row_pct=home, outer_col_pct=stretch,
                finger_load_pct=dict(zip(FINGER_NAMES, np.round(load, 1).tolist())))

def cost(m, w_sfb=0.06, w_coll=0.10):
    return m["effort"] + w_sfb * m["sfb_pct"] + w_coll * m["combo_collision_pct"]

COMBO_PAIRS = [((r, c), (r, c + 1)) for r in range(1, 5) for c in range(1, 6)] + \
              [((r, c), (r, c + 2)) for r in range(1, 5) for c in range(1, 5)]

def anneal(U, B, combo_syms, iters=60000, seed=1, t0=0.3, start=None):
    rng = random.Random(seed)
    singles_syms = [s for s in SYMS if s != " " and s not in combo_syms]
    assert len(singles_syms) == 24
    if start is None:
        keys = KEYS[:]; rng.shuffle(keys)
        singles = dict(zip(singles_syms, keys))
        combos = dict(zip(combo_syms, rng.sample(COMBO_PAIRS, len(combo_syms))))
    else:
        singles, combos = dict(start.singles), dict(start.combos)
    cur = Layout("cand", singles, combos); cur_c = cost(score(cur, U, B, ("letters",)))
    best, best_c = cur, cur_c
    for it in range(iters):
        T = t0 * (1 - it / iters) + 1e-4
        s2, c2 = dict(cur.singles), dict(cur.combos)
        if rng.random() < 0.8:
            x, y = rng.sample(singles_syms, 2); s2[x], s2[y] = s2[y], s2[x]
        else:
            z = rng.choice(combo_syms)
            used = {p for q, p in c2.items() if q != z}
            c2[z] = rng.choice([p for p in COMBO_PAIRS if p not in used])
        cand = Layout("cand", s2, c2); cc = cost(score(cand, U, B, ("letters",)))
        if cc < cur_c or rng.random() < np.exp((cur_c - cc) / T):
            cur, cur_c = cand, cc
            if cc < best_c: best, best_c = cand, cc
    return best, best_c

def render(lay):
    grid = [["  "] * 6 for _ in range(4)]
    for s, (r, c) in lay.singles.items(): grid[r - 1][c - 1] = s.upper()
    rows = ["  ".join(f"{g:>2}" for g in row) + ("   <- home" if i == 2 else "") for i, row in enumerate(grid)]
    rows.append("combos: " + ", ".join(f"{s.upper()}={lay.singles_at(k1)}+{lay.singles_at(k2)}" for s, (k1, k2) in sorted(lay.combos.items())))
    return "\n".join(rows)

def _at(self, k):
    for s, kk in self.singles.items():
        if kk == k: return s.upper()
    return "?"
Layout.singles_at = _at
