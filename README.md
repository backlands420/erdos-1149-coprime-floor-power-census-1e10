# Erdős #1149 — coprimality census gcd(n, ⌊n^α⌋)=1 extended to N = 10^10 for α = 1/2 and 3/2

Finite computational partial result for Erdős problem #1149 (for non-integer α>0 the density of n with gcd(n,⌊n^α⌋)=1 is 6/π²; settled by Bergelson–Richter, 2017). This repository does **not** solve anything and claims no prize. It extends the exact census of David Balsa (erdos-1149-coprime-floor-power-census-1e9, N ≤ 10^9) by a factor 10 for α = 1/2 and α = 3/2.

## Results (exact)

C(α,N) = #{1 ≤ n ≤ N : gcd(n, ⌊n^α⌋) = 1}; full list of checkpoints in `data/census_1149_to_1e10.txt`.

| α | N | C(α,N) | C/N − 6/π² |
|---|---|---|---|
| 1/2 | 10^9 | 607,912,025 | −1.5077e-5 |
| 1/2 | 10^10 | **6,079,221,509** | −4.9510e-6 |
| 3/2 | 10^9 | 606,920,377 | −1.0067e-3 |
| 3/2 | 10^10 | **6,073,608,365** | −5.6627e-4 |

The values for N ≤ 10^9 (all powers of 10) are identical to Balsa's. For α=3/2 the deviation is much larger than for α=1/2 but shrinks by a factor of about 1.8 from 10^9 to 10^10.

## Method

`src/c1149.c` (C, OpenMP): ⌊n^(e/2)⌋ = isqrt(n^e) in exact `unsigned __int128` arithmetic (e=1 or 3; n^3 ≤ 10^30), long-double seed corrected by integer steps so the seed cannot affect the result; binary gcd. `./c1149 1 10000000000` and `./c1149 3 10000000000` (about 8 min and 15 min on 4 cores). `src/w1149_window_check.c` counts a window [A,B] with a plain Euclid gcd.

## Verification

- All checkpoints for N ≤ 10^9 reproduce the original submission.
- A separate Claude instance, given only the definition, wrote its own Python program (exact math.isqrt, validated against a binary-search floor) and reproduced exactly the counts on two windows of 10^6 integers, [1.999·10^9, 2·10^9] and [9.999·10^9, 10^10], for both α (review/blind_results.txt).
- Not independently checked: the cumulative counts to 10^10 (the windows cover 0.02% of the range).

## Authorship

backlands420. Programs and text by Claude (Anthropic, via Claude Code); the submitter did not check the mathematics personally. No human referee. Not a priority claim: Balsa's census above is the previous table.

## Second check before publishing

A second Claude session wrote review/check2_1149.py from the definition. Output: review/check2_1149_output.txt.
- **α = 1/2, every power of 10 up to 10^10: all match.** The check uses a different method from c1149.c: ⌊√n⌋ = m on [m², (m+1)²−1], and the n there coprime to m are counted by Möbius inversion over the squarefree divisors of m. So the cumulative count C(1/2, 10^10) = 6,079,221,509 is now checked independently over the whole range, not only on windows.
- **α = 3/2, up to 10^6: all match** (direct count with math.isqrt). The α = 3/2 counts from 10^7 to 10^10 still rest on c1149.c plus the two blind windows.
