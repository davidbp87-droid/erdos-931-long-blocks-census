#!/usr/bin/env python3
"""Independent second implementation (pure Python, different hash seed and
different factorisation path from the C++ census).

Modes:
  brute.py tiny            direct definition check, N=300, L=3..12:
                           support sets by trial division, all window pairs.
  brute.py slide N Lmin Lmax
                           sliding-window support hash (sum of per-prime
                           random 64-bit values, seed 999331) with dict
                           matching; prints candidate pairs n1 k1 n2 k2.
"""
import sys, random
from collections import Counter, defaultdict

def support_td(n, k):
    s = set()
    for m in range(n + 1, n + k + 1):
        x = m; d = 2
        while d * d <= x:
            if x % d == 0:
                s.add(d)
                while x % d == 0: x //= d
            d += 1 if d == 2 else 2
        if x > 1: s.add(x)
    return frozenset(s)

def tiny():
    N, Lmin, Lmax = 300, 3, 12
    wins = []
    for L in range(Lmin, Lmax + 1):
        for n in range(N + 1):
            wins.append((n, L, support_td(n, L)))
    pairs = []
    by_sup = defaultdict(list)
    for n, L, s in wins:
        by_sup[s].append((n, L))
    for s, lst in by_sup.items():
        for n1, k1 in lst:
            for n2, k2 in lst:
                if k1 >= k2 and n2 >= n1 + k1:
                    pairs.append((n1, k1, n2, k2))
    for p in sorted(pairs):
        print(*p)
    print(f"# tiny pairs: {len(pairs)}", file=sys.stderr)

def slide(N, Lmin, Lmax):
    M = N + Lmax + 1
    # distinct prime factors by sieve marking (independent of C++ spf path)
    fac = [[] for _ in range(M + 1)]
    is_composite = bytearray(M + 1)
    for p in range(2, M + 1):
        if not is_composite[p]:
            for multiple in range(p, M + 1, p):
                fac[multiple].append(p)
                if multiple > p:
                    is_composite[multiple] = 1
    rng = random.Random(999331)
    hval = {}
    def hv(p):
        v = hval.get(p)
        if v is None:
            v = rng.getrandbits(64)
            hval[p] = v
        return v
    table = defaultdict(list)
    for L in range(Lmin, Lmax + 1):
        cnt = Counter()
        h = 0
        for m in range(1, L + 1):
            for p in fac[m]:
                if cnt[p] == 0: h ^= hv(p)
                cnt[p] += 1
        for n in range(N + 1):
            table[h].append((n, L))
            if n == N: break
            for p in fac[n + 1]:
                cnt[p] -= 1
                if cnt[p] == 0: h ^= hv(p)
            for p in fac[n + L + 1]:
                if cnt[p] == 0: h ^= hv(p)
                cnt[p] += 1
    pairs = []
    for h, lst in table.items():
        if len(lst) < 2: continue
        for n1, k1 in lst:
            for n2, k2 in lst:
                if (n1, k1) != (n2, k2) and k1 >= k2 and n2 >= n1 + k1:
                    pairs.append((n1, k1, n2, k2))
    for p in sorted(set(pairs)):
        print(*p)
    print(f"# slide pairs: {len(set(pairs))}", file=sys.stderr)

if __name__ == "__main__":
    if sys.argv[1] == "tiny":
        tiny()
    else:
        slide(int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]))
