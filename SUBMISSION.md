Subject: Erdős Problem #931 — finite partial: no equal-support block pairs with lengths 30–100 and starts up to 10^7

Hello,

Finite partial result for Erdős Problem #931 (disjoint consecutive
products with the same prime factors, k1 >= k2 >= 3, n2 >= n1 + k1).
This does not solve the problem, which remains open as far as I could
check on 2026-12-29, and no prize is recorded for #931.

New computation: there are no pairs (n1,k1,n2,k2) with
30 <= k2 <= k1 <= 100, n2 >= n1 + k1 and 0 <= n1,n2 <= 10^7 such that
prod_{i=1..k1}(n1+i) and prod_{j=1..k2}(n2+j) have the same prime
divisors. All 710,000,071 windows were examined via a sliding-window
64-bit support hash (equal supports give equal hashes, so no pair can
be missed; collisions would only add candidates for exact checking).
Hash candidates: 0.

Context: the published census frontier (EPAD kv2583, verified
2026-12-26) is exactly 288 pairs with lengths 3..29 and n1,n2 <= 10^8,
all n2 <= 893,023. The same program here reproduces that full list
(run at N=10^6, since all 288 have n2 < 10^6), including max n2 and
the 16 pairs with k1=k2=3, each pair verified exactly by trial
division. An independent pure-Python second implementation agrees on
N=300/L=3..12 by direct definition (195 pairs), on N=10^5/L=3..29
(286 pairs), and finds no pairs for L=30..100, N=20,000. It was not
rerun over the full range. December 2026 fixed-length finiteness
claims (Liu, conditional on an unrefereed theorem; An, manuscript +
Lean) and other partial results are noted in the README; a novelty
search on 2026-12-29 (EPAD, OEIS, Zenodo/DataCite, erdosproblems.ai,
web) located no census with lengths >= 30. A negative search is not a
proof of priority.

Code, data, logs, SHA256SUMS and reproduction script (./run.sh;
./run.sh main reruns the full census, checkpointed per length) are in
the repository:

  https://github.com/davidbp87-droid/erdos-931-long-blocks-census

Signed: David Balsa <davidbp87@gmail.com>
Consent: yes. Produced with Muse (Meta) Spark 1.3. David Balsa
authorised the work but did not personally check the computation.
No peer review.
