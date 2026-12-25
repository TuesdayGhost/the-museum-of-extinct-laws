> **Historical document.** This is the list handed to the sceptic, unchanged. C3 (counts), C4 ("return"), C6 (interpretation), C7 (infinite line) and C9 ("geometrically") did not survive. See `review/REPLICATION.md` for the verdicts and `docs/FINDINGS.md` for what we claim now.

# Claims under test (self-contained definitions)

World: bi-infinite (or large ring) row of 0/1 cells. Law n (0..255): new[i] = (n >> (4*x[i-1]+2*x[i]+x[i+1])) & 1.
Creation: independent fair coins. "A^s then B^t": law A for s steps, then law B for t steps. "Present" = the probability
distribution of the final row (all finite words). TV = total variation distance between distributions of m-cell words.
"Identical" = equal probabilities of words of every length. "Control" = B^t from creation, without A.

C1. After one step from creation, exactly 30 laws leave the distribution unchanged; the other 226 all have forbidden words (<=10 cells).
C2. With s=1 and no later law, the 256 laws leave exactly 95 distinct presents, and only 2 laws are uniquely identifiable; with s=2, about 66% are.
C3. Over all 256^3 = 16,777,216 histories A1, A2, B (one step each): 1,191,792 (7.1%) are non-constant presents identical to C^1 then B or C^2 then B
    for some single law C, while no such C equals A1 or A2, and the present is not identical to B alone. ("Phantoms": a simpler past that never happened.)
    238,668 of them are created only by B (A2 A1 itself is not identical to any C^1 or C^2).
C4. Law 180 at t=2^k: x_t[i] = x_0[i-t] except when the t cells i-t+1, i-t+3, ..., i+t-1 are all 1 and cell i+t is 0. Law 120 has no analogous return.
C5. Fossils of A under B=90 (e.g. A=200, s=1, m=8): TV to control is ~0.30 at t=8,16,32,...,256 and below 0.01 at t=300. Under B=30 TV falls to the sampling floor by t~100 and never returned up to t=1024.
C6. Under B=184 the 8-cell TV to control GROWS with t for A=18 (0.58 at t=0 to 0.86 at t=300) and shrinks for A=232.
C7. Law 40 from coin flips (or from a Markov chain matched to the 2-cell statistics) goes extinct to all-zero; after 32 steps of law 78 it stays active indefinitely.
    Law 126 from coin flips stays chaotic for ever; after 32 steps of law 178 it dies.
C8. If creation is a biased coin (p=1/4), only laws 170, 204, 240 leave the distribution unchanged after one step.
C9. Take a random pool of 16 laws and K unknown one-step laws from it. The number of 8-cell samples needed to identify the OLDEST law
    (log2(16^K) / min KL to a rival world with a different oldest law) grows roughly geometrically with K: medians ~4, 29, 130, 475 for K=1..4.
C10. Knowing all later laws and with unlimited data, five random later one-step laws reduce the median recoverable information about a law only from 6.20 to 5.94 bits.
Interpretation offered: a past law is hidden mainly not because its traces are erased, but because they are relocated, shared with other laws, or dispersed over more rock than can be dug.
