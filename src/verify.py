#!/usr/bin/env python3
"""Exact verification for the #931 census package.

- Every candidate pair in the given files is checked by trial division:
  prime supports of the two blocks must be exactly equal, blocks disjoint
  in the ordered sense n2 >= n1 + k1, and k1 >= k2.
- Validation anchors: the L=3..29, N=10^6 run must reproduce the published
  frontier (EPAD kv2583, verified 2026-12-26): exactly 288 pairs,
  max n2 = 893023, 16 pairs with k1 = k2 = 3.
- Negative controls: perturbed / fabricated pairs must be rejected.
"""
import sys

def support(n, k):
    s = set()
    for m in range(n + 1, n + k + 1):
        x = m
        d = 2
        while d * d <= x:
            if x % d == 0:
                s.add(d)
                while x % d == 0:
                    x //= d
            d += 1 if d == 2 else 2
        if x > 1:
            s.add(x)
    return s

def is_pair(n1, k1, n2, k2):
    return k1 >= k2 and n2 >= n1 + k1 and support(n1, k1) == support(n2, k2)

def load(path):
    out = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if line:
                out.append(tuple(map(int, line.split())))
    return out

def main():
    val_path = sys.argv[1] if len(sys.argv) > 1 else "data/validation_candidates_L3-29_N1e6.txt"
    main_path = sys.argv[2] if len(sys.argv) > 2 else "data/candidates_L30-100_N1e7.txt"

    val = load(val_path)
    assert len(val) == 288, f"validation count {len(val)} != 288"
    assert max(p[2] for p in val) == 893023, "validation max n2 mismatch"
    assert sum(1 for p in val if p[1] == p[3] == 3) == 16, "k1=k2=3 count mismatch"
    bad = [p for p in val if not is_pair(*p)]
    assert not bad, f"validation pairs failing exact check: {bad[:5]}"
    print(f"validation: {len(val)} pairs, all exact, max n2=893023, 16 with k1=k2=3  OK")

    main_pairs = load(main_path)
    bad = [p for p in main_pairs if not is_pair(*p)]
    assert not bad, f"main candidates failing exact check: {bad[:5]}"
    print(f"main: {len(main_pairs)} candidate pairs, all exact  OK")

    # Negative controls: each must be rejected.
    controls = [
        (0, 30, 100, 30),          # fabricated long-block pair
        (18, 4, 54, 4),            # Tijdeman example shifted by one
        (val[0][0], val[0][1], val[0][2] + 1, val[0][3]),  # perturbed real pair
        (0, 10, 13, 30),           # length order violated (k1 < k2)
    ]
    for c in controls:
        assert not is_pair(*c), f"negative control accepted: {c}"
    # Positive control: Tijdeman's example 19,20,21,22 and 54,55,56,57.
    assert is_pair(18, 4, 53, 4), "Tijdeman positive control failed"
    # Positive control: AlphaProof example 1..10 vs 14,15,16.
    assert is_pair(0, 10, 13, 3), "AlphaProof positive control failed"
    print("negative controls rejected; positive controls accepted  OK")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()
