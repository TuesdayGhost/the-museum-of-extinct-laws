# Independent replication of C1-C10

Own code only (`review/replication/`); of the project's files I read only `docs/CLAIMS.md`. "Exact" = random-evaluation fingerprint mod 2^61-1
of all words up to length 128 (longer than needed to decide equality of the 3-step presents), checked against brute-force counts of 12-cell words
on 1500 random history pairs (1500 agree) and with two fingerprint seeds.

| Claim | Claimed | Mine | Verdict |
|---|---|---|---|
| C1 | 30 invariant; 226 with forbidden words <=10 cells | 30; 226, shortest forbidden word 1-9 cells | **Confirmed** |
| C2 | s=1: 95 presents, 2 unique; s=2: ~66% | 95, 2 unique; s=2: 195 presents, 170 unique (66.4%) | **Confirmed, restate**: the 2 unique laws are 0 and 255 |
| C3 | 1,191,792 phantoms; 238,668 created by B | **1,192,360; 239,032** | **Size confirmed (7.1%), exact counts not reproduced; weaken** |
| C4 | law 180 formula at t=2^k; 120 has no analogue | 0 violations: exhaustive t=1,2,4,8; 20,000 planted cones each at t=16..256 | **Formula confirmed; "return" is misleading** |
| C5 | B=90: ~0.30 at 8..256, <0.01 at 300; B=30 lost by ~100 | 0.302-0.304 at 8,16,32,64,128,256,512,1024; 0.0044 at 300 (floor 0.0044); B=30 at floor by t=32 | **Confirmed, restate** |
| C6 | A=18: 0.58 -> 0.86; A=232 shrinks | 0.577 -> 0.864 (t=300) -> 0.913 (t=30,000); 232: 0.555 -> 0.040 -> 0.005 | **Numbers confirmed; interpretation must be weakened** |
| C7 | 40 survives "indefinitely" after 78^32; 126 "dies" after 178^32 | True on 2^20-cell rings (8 seeds each); **both false on the infinite line** | **Strike "indefinitely" / "dies"; restate as finite-ring** |
| C8 | only 170, 204, 240 at p=1/4 | same, words up to 8 cells; also p=1/8, 3/8 | **Confirmed (trivial laws)** |
| C9 | medians 4, 29, 130, 475 | - | **Not tested** (desk objection below) |
| C10 | 6.20 -> 5.94 bits | starting value 6.202 reproduced; five-law value not computed | **5.94 not tested** |

## C2
- Laws 0 and 255 are identifiable only because they make a constant row. No non-trivial law is identifiable at s=1.
- Swapping 0/1 in the creation coins and shifting the row already reduce 256 laws to 128 classes. The remaining 128 -> 95 is the non-trivial part.
- 162 of the 170 laws unique at s=2 also differ from every one-step present. s=3: 168 unique, s=4: 170. More time does not help.

## C3
Mine is 568 higher in total: 204 from phantoms that predate B, 364 from those created by B. I do not know the cause, not having seen the
project's code. Truncating word length is not it: cutting at 6-12 cells gives *more* phantoms (12: 1,192,424; 10: 1,192,608; 8: 1,193,800),
and my count is stable from 14 cells up. A numerical problem that splits equal presents is one candidate: an overflow bug in my own first
version did that and gave seed-dependent totals (1,192,228 for one seed). Check the project's count with a second seed or tolerance.

| Category (first that applies) | Phantoms | Share |
|---|---|---|
| A2 is a complement, possibly shifted (51, 15, 85), so C = 255-A1 | 147,168 | 12.3% |
| A2 A1 is literally C or CC (up to shift / swapping the creation coins) | 479,252 | 40.2% |
| A2 A1 has the same distribution as C or CC but is a different map | 326,908 | 27.4% |
| **Subtotal: already existed before the living law B** | **953,328** | **80.0%** |
| Only after B, and B A2 A1 is literally B C or B C C | 157,024 | 13.2% |
| Only after B, a purely distributional coincidence | 82,008 | 6.9% |
| **Subtotal: created by B** | **239,032** | **20.0%** |

- 783,444 (65.7%) are the *same function* as the simpler history: a different description, not a deceptive fossil. 408,916 (34.3%) are
  real statistical coincidences.
- Phantoms give only 22,758 distinct presents (of 655,223 distinct 3-step presents) and come from 28,506 (A1,A2) pairs.
- Of 15,969,544 non-constant histories, 4,144,712 (26%) match some single-law past if C may equal A1 or A2.

## C4
- Law 180 never leaves, so it cannot return. Its mismatch with the pure shift is 2^-(v+1), v = largest power of 2 dividing t, and is
  **never above 1/4** (simulated for every t <= 72, 4M cells, error < 0.0004). At t=100 the correlation with creation is still 0.94.
- Law 120 really does decay: mismatch 0.25, 0.28, 0.32, 0.38, 0.43, 0.48 at t=1, 4, 8, 16, 32, 64.
- Laws 154, 166 and 210 behave like 180 (>0.9 correlation at t=64, 100, 128, 200, 256). 180 is not special.
- The formula is verified, not proved, beyond t=8.

## C5
- t=300 against t=256 is a favourable contrast. TV depends on the binary digits of t: 0.15 at 257, 0.07 at 384, 0.006 at 100.
- What returns is the XOR of two distant copies, x[i-t]^x[i+t], not the fossil: 0.30, against 0.61 at t=0.
- The size depends on A: 0.66 for A=1, 0.095 for A=110. "Below 0.01 at t=300" fails for A=1 (0.016).
- For B=30, A=1 needs until about t=64. I sampled t=128, 256, 512, 1024 and 4096, not every step, so "never returned" is unproved.
- Laws 30 and 90 both preserve the coin measure. This is loss from an 8-cell window, not erasure.

## C6
- Law 184 conserves density. The control sits exactly at the critical density 1/2 and organises itself into 0101...; it is largely
  the *control* that moves away. A=18 has density 1/4 and cannot follow.
- A coin of density 1/4 with **no law A at all** gives 0.887 at t=1000; A=18 gives 0.888. The late signal is density, not law 18.
- Not specific to 18: of the laws with density other than 1/2, TV grew for 182 and shrank for 4 (t=0 to 1000). Of 40 density-1/2 laws, none grew.
  For other laws the same-density coin differs by up to 0.12, so some A-specific trace can remain.
- Not always monotone: A=200 goes 0.61 -> 0.36 -> 0.50. Growth is a property of the fixed 8-cell window, not newly created information.

## C7
- **Law 40, infinite line: extinct.** In the frame moving with the pattern, u[j] <- u[j] AND (u[j-2] XOR u[j-1]). Ones can only die, and any 00 kills
  everything to its right at one cell per step or faster. So one 00 at positive density kills every cell eventually (a proof, given that density).
- After 78^s, P(00) = 3*2^-(s+3) exactly for s=1..10. Extrapolated to s=32 it is 9e-11 per cell: invisible on 2^20 cells, expected about once
  per 1.1e10 cells, so the infinite-line lifetime is of order 1e10 steps.
- Shorter eras show it: on 2^20 cells s=4, 8 and 12 all go extinct (by t=1024, 4096, 65,536; 3 seeds each).
- **Law 126, infinite line: does not die.** After 178^s, P(000) = 2^-(2s+3) exactly for s=1..10, so 2^-67 at s=32. Surviving defects
  re-seed chaos: for s=3 and 5 density is back near 0.5 by t=16,384, for s=7 it is 0.16-0.27 and spreading (3 seeds each). s=32 is inferred from this.
- The memory is just "no 00 and no 111" (law 40) or "no 000 and no 111" (law 126). On such rows law 40 *is* the shift (law 170), so
  "active" means a frozen pattern sliding.
- The coin-flip controls replicate. The 2-cell Markov control is **not tested**. A control matched to 3-cell statistics would inherit the
  forbidden words and should behave like the fossil; the project should run it.

## C8
The three survivors are the identity and the two shifts, which preserve any shift-invariant creation. One-cell density alone would also pass
172, 184, 202, 216, 226 and 228; two-cell words remove them.

## C9, C10 (desk objections only, no computation)
- C9: the claimed ratios *fall* (7.3, 4.5, 3.7). A power law 4*K^3.45 gives 4, 44, 177, 477, so "geometric" is not established by four points.
  K=5 separates them: about 1,000 for the power law, about 1,700 if the last ratio held. The formula is a heuristic scale, not a measured
  sample size, and a median hides worlds where identification is impossible.
- C10: 6.20 is the s=1 partition entropy, so 1.80 of 8 bits are lost at the law's own first step. A median can hide complete loss; report the
  mean and the fraction at 0 bits. Five one-step laws say nothing about long eras.

## Closing interpretation
"Mainly not erased" does not follow yet. Supported: sharing (C2, C3) and hiding from a finite window (C5). Against or missing: 807,672 of the
16.8M three-step histories (4.8%) end constant, which is full erasure; long later eras are untested here; and the "mainly" rests on C9 and C10,
which I did not test. C6 is mostly a conserved density.

## Suggested wording
- C3: "7.1% of histories have a simpler single-law description. In two thirds of these it is the same function; one third are statistical coincidences."
- C4: "Law 180 stays within a 25% error of a pure shift at all times tested, and almost exactly at t=2^k."
- C6: "Law 184 amplifies a density difference left by A; a lawless coin of equal density gives nearly the same signal for A=18."
- C7: "On rings of a million cells... On an infinite line both outcomes eventually reverse, after astronomically long times for s=32."
- C9: replace "geometrically" with "steeply", unless K=5 supports it.

## My own errors, and limits
- Fingerprint overflow (above): fixed, and the C1-C3 numbers were rerun.
- My first C7 seeds were one random stream offset by a word. Fixed; only reruns with independent seeds are quoted. C5 and C6 used one stream
  per run, so rows within a run are independent, but each number is a single run.
- Not done: C9, C10 beyond the starting value, the C7 Markov control, how many (A,B) pairs behave like the C7 examples (cherry-picking).

Run: `g++ -O3 -march=native -pthread -o OUT FILE.cpp`. C1/C2/C8 `c1c2c8.cpp`; C3 `c3.cpp` (args: seed, word length), `c3check.cpp`;
C4 `c4.py`, `c4b.py`; C5/C6 `c5c6.cpp` (B, m, words of 64 cells, seed, A list, times), `c6all.cpp`; C7 `c7.cpp`, `c7exact.py`.

---
## Response of the principal investigator (added after the report; the text above is the sceptic's, unchanged)
- **C3.** The sceptic was right. Our program proved only one candidate law per match and trusted an 11-cell hash when merging intermediate worlds. With every relation proved it gives exactly 1,192,360 / 953,328 / 239,032.
  Classifying by the final map instead of the intermediate one, 808,552 phantoms are the same function under another name and 383,808 are statistical coincidences (consistent with the table above: 25,108 of the "different map" group become literally equal after B).
- **C4.** "Return" withdrawn. **C5, C6.** Reworded; density control run for all 88 kinds of living law (`data/density.csv`). Laws 14, 43 and 142 still grow against it.
- **C7.** Withdrawn as stated. Measuring the lifetime gave T8, the doubling rule. The 3-cell control requested here was run for all pairs, with 1 to 6 cells (`data/legacy_order.csv`): it behaves like the fossil, as predicted.
- **C9.** Extended to eight epochs with a pool of 4 (`data/rock_pool4.csv`, `data/rock_fit.json`): a power law with exponent about 4, not geometric growth. **C10.** Run with `common.h` and 60 new sequences (`replication/c10.cpp`): median 6.05, mean 5.31, 8.3% of sequences with nothing left.
