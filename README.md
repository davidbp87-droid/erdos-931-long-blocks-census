# Erdős Problem #931 — no equal-support block pairs with lengths 30–100 up to 10^7

**Bottom line first.** This is a *finite partial result only*. It does not
solve Erdős Problem #931, is not a complete solution, and claims no prize
eligibility (no prize is recorded for #931). The new computation is:

> **There are no pairs (n₁,k₁,n₂,k₂) with 30 ≤ k₂ ≤ k₁ ≤ 100,
> n₂ ≥ n₁+k₁ and 0 ≤ n₁,n₂ ≤ 10⁷ such that the products
> ∏_{i=1..k₁}(n₁+i) and ∏_{j=1..k₂}(n₂+j) have the same prime divisors.**

All 710,000,071 windows (71 lengths × (10⁷+1) starts) were examined; the
number of hash candidates was 0, so the candidate list
`data/candidates_L30-100_N1e7.txt` is empty.

## The problem

Let k₁ ≥ k₂ ≥ 3. Are there only finitely many n₂ ≥ n₁+k₁ such that
∏_{1≤i≤k₁}(n₁+i) and ∏_{1≤j≤k₂}(n₂+j) have the same prime factors?
(erdosproblems.com/931; Guy's UPINT §B35.) Tijdeman's example:
19·20·21·22 and 54·55·56·57. Erdős's stronger separation guess is false
(AlphaProof: 1···10 and 14·15·16 have support {2,3,5,7}).

Status as checked 2026-12-29: OPEN (Erdős Problem a Day board,
2026-12-28: "OPEN LIVE", no prize tag; Formal Conjectures: research
open). December 2026 claims located, none accepted here as a resolution
and none duplicating this census:

- Peilin Liu (2026-12-13): finiteness for each fixed length pair,
  conditional on OpenAI's unrefereed Theorem A (erdosproblems.ai review
  2026-12-22, assuming that theorem).
- Xiru An (2026-12-15): manuscript + Lean claim of fixed-length
  finiteness, building on Liu; unrefereed, not rebuilt by the reviewer.
- Sunay Venkat (Hexagon 2611.00599, 2026-11-18): infinitely many pairs
  of lengths (3,4) in that order (outside the #931 order), and an
  O(X^{2/3+ε}) count for fixed lengths.
- Yi Yu (Zenodo 10.5281/zenodo.24767441, 2026-12-03): prime-interval
  variant for almost all first starts; main problem stated open.
- Sumit Kumar Jha (Palomar 2026-12-25): conditional uniform finiteness
  under a Stewart–Yu radical estimate and a Cramér-type gap bound.
- Lebowitz-Lockard, arXiv:2507.09899: counting bound F_{k,ℓ}(x) for
  equal-radical block pairs; finiteness stated as open conjecture.

## What was already known (frontier, checked 2026-12-29)

- EPAD submission kv2583 (verified 2026-12-26): exactly **288 pairs**
  with 3 ≤ k₂ ≤ k₁ ≤ 29 and n₁,n₂ ≤ 10⁸, all with n₂ ≤ 893,023;
  16 have k₁=k₂=3. This is the length frontier our census extends:
  lengths 30–100 were not covered there.
- OEIS searches (2026-12-29) located no sequence for equal-support
  block pairs in the #931 order (nearest: A343889/A343101, the
  length-2 "same prime divisors for k and k+1" pairs).
- Zenodo/DataCite and web searches (2026-12-29) for a census with
  lengths ≥ 30 located none. A negative search is not a proof of
  priority; the result is offered as a computation not located in the
  sources above.

## Method

For a window (n,L) let supp(n,L) be the set of prime divisors of
∏_{i=1..L}(n+i) and H(n,L) = Σ_{p∈supp} splitmix64(p) mod 2⁶⁴.
Equal supports give equal hashes, so no pair can be missed; hash
collisions would only add candidates, which are then checked exactly
(here there were none).

1. `src/census931.cpp gen` — for each length L, slide n = 0..N
   maintaining prime-multiplicity counts in the window (spf sieve) and
   the support hash incrementally; write 16-byte records (hash, n|L)
   into 256 bucket files by the top byte of the hash. Checkpoint after
   each length (progress file with bucket sizes; rerunning truncates
   partial buckets and resumes). Main run: two workers, L=30..65 and
   L=66..100, N=10⁷, under `nice -n 10`; 360,000,036 + 350,000,035 =
   710,000,071 records (`logs/gen_a.log`, `logs/gen_b.log`).
2. `src/census931.cpp sort` — per bucket, sort all records and emit
   equal-hash pairs satisfying k₁≥k₂ and n₂≥n₁+k₁. Result: 0
   candidates (`logs/sort_main.log`).

## Verification (adversarial)

- **Frontier reproduction.** The same program with L=3..29, N=10⁶
  returns exactly the published 288 pairs (max n₂=893,023; 16 with
  k₁=k₂=3), each verified exactly by trial division
  (`data/validation_candidates_L3-29_N1e6.txt`, `src/verify.py`).
  Since EPAD's census to 10⁸ found all 288 with n₂≤893,023<10⁶, this
  is a full reproduction of the known list, not just a subset.
- **Independent second implementation** (`src/brute.py`, pure Python,
  different factorisation path and different hash): direct-definition
  support sets for N=300, L=3..12 give 195 pairs, identical to the C++
  output; sliding-window version for N=10⁵, L=3..29 gives 286 pairs,
  identical to the corresponding subset of the validation list; for
  N=20,000, L=30..100 it gives 0 pairs, agreeing with the main census
  on that subrange. The second implementation was not rerun over the
  full 710M-window range; completeness there rests on the C++ program
  plus the frontier reproduction above.
- **Controls** (`src/verify.py`): Tijdeman's and AlphaProof's examples
  accepted; four fabricated/perturbed pairs rejected.
- **Clean copy.** `./run.sh` (validation + second-implementation
  checks) was run from a fresh copy before publication;
  `./run.sh main` additionally reruns the full census (~11 GB of
  temporary bucket files, checkpointed per length).

## Signature and disclosures

Signed: David Balsa <davidbp87@gmail.com>. Consent: yes. This package
was produced with Muse (Meta) Spark 1.3. David Balsa authorised the work
but did not personally check the computation. There has been no peer
review.
