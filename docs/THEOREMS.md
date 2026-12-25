# Mathematical results

*Third edition. The second corrected T1, T3, T4(c) and T5 after review/REFEREE.md. The third follows review/REPLICATION.md: T4 is reworded, T7 and T8 are new and have NOT been refereed.*

Setting. Cells x_i in {0,1}, i in Z. A *law* is an elementary cellular automaton F_n (Wolfram number n). A *history* is a word of laws; its present
is the image of the *creation* measure mu under the composite map. Unless said otherwise mu is the uniform (fair-coin) measure.

## T1. A history of gentle laws is invisible [corollary of classical theorems]
Let A be the first law. A mu = mu iff A is surjective, iff A has no Garden of Eden, iff no two distinct configurations differing in finitely many cells share
an image. *Proof.* Surjective CA preserve the uniform measure (balance theorem, Hedlund 1969). If A is not surjective some word has no ancestor: probability 0 instead of 2^-m.
The last equivalence is Moore-Myhill. [] Exactly 30 of the 256 laws are surjective. *Limits:* a surjective law acting after a non-surjective one does change
the present; and everything here needs a uniform creation (FINDINGS F2).

## T2. A budget for deviation from chance [derived]
For every CA F and shift-invariant nu, h(F nu) <= h(nu). So 1-h, the relative-entropy rate to pure chance, never decreases and is at most 1 bit per cell. For a surjective
one-dimensional law it is exactly conserved (such maps are bounded-to-one). This bounds the evidence that *something* happened. It does not bound how well two *particular*
histories can be told apart. Laws 0 and 255 have the same entropy and are perfectly distinguishable.

## T3. Transport of evidence under additive laws [technique: Lind 1984; Pivato-Yassawi]
Let B be additive with polynomial P over GF(2) (rule 90: z^-1+z; rule 60: z^-1+1; rule 150: z^-1+1+z; rule 105 is 150 plus a constant). With
nu^(S)=E[(-1)^{sum_S x}], (B^t nu)^(S) = nu^(P^t S). Evidence is relocated, not attenuated. At t=2^k the pattern P^t S is two (60, 90) or three (150) distant copies of S.
A fossil made from coins in finitely many steps has finite dependence, so once 2^k is large enough, *exactly*,
B^{2^k} nu = law of X+X' (60, 90) or X+X'+X'' (150), with independent copies of nu: a bias b returns as b^2 or b^3.
Rules 60 and 90 therefore lose the *sign* of the bias. At t = m 2^k (m fixed, k large) the number of copies is the number of nonzero coefficients of P^m.
Lind (1984) already showed that rule 90 fails to converge along t=2^n; only the reading as "resurfacing fossils" is ours.

## T4. Law 180 keeps its past in focus at powers of two [KNOWN in substance; see attribution]
For rule 180, x'_i = x_{i-1} + x_i(1+x_{i+1}), and for **every** t:

    (F^t x)_i = x_{i-t} + sum_{j=1..t} C(t,j) x_{i-t+1} x_{i-t+3} ... x_{i-t+2j-1} (1 + x_{i-t+2j})   (mod 2).

*Proof (referee).* Work in the drifting frame: G(x)_0 = x_0 + x_1(1+x_2), M_0=x_0, M_j = x_1x_3...x_{2j-1}(1+x_{2j}). Then M_j(Gx) = M_j(x)+M_{j+1}(x): the correction
to the last pair of cells produces M_{j+1}, and every earlier correction is multiplied by a factor that annihilates it. So G acts as 1+N with N the shift M_j -> M_{j+1}, and
(1+N)^t expands binomially. [] At t=2^k only j=0 and j=t survive.
*Consequences.* (a) Let 2^v be the largest power of two dividing t. From fair coins, F^t differs from the pure shift in a fraction exactly 2^-(2^v+1) of cells: at most 1/4, at any time.
The old world never leaves (so "return", our first word, was wrong); it is sharpest at every **multiple** of a large power of two. (b) For a real fossil nu the error is at most nu(x_1=x_3=...=x_{2^(v+1)-1}=1). It still tends to 0 for every coin-made fossil but can be much larger
than for coins (law 254: 0.012 at t=16). (c) *Digging by waiting:* from any age, at most 2^k-1 further steps bring back the day of extinction with error (b).
Rules 166, 210, 154 are the mirror, the negative, and the negative mirror. Rules 45, 75, 30 are not in this family and do not return in our runs. Rule 120 (marker 11 instead of 10): no return seen up to t=1024
[numerical, not proved]. The argument extends to all unbordered markers (review/REFEREE.md, T4').

*Attribution.* Closed form for rule 180 at all t: arXiv:2610.34096, Lemma 8.1. Rule 166 at 2^k: Inokuchi et al. 2005, arXiv:nlin/0504058, Lemma 9.1. The class: Coven 1980; Blanchard & Maass 1996.
We found it by experiment and proved it before finding these. We do not claim it as new. (The referee saw these papers only as search excerpts, because arXiv was not reachable; check wording before citing.)

## T5. Doubles [derived]
If the **first** law A reigns one step from a creation symmetric under complement, it is exactly indistinguishable, under every later history, from A* (table read backwards). More generally
A∘P and A have the same fossil for every surjective P. This does not explain every twin. Laws {28,56,70,98} and {50,76} leave the same fossil for another reason (and so do their negatives {157,185,199,227} and {179,205}): see T7.

## T6. Deciding identity [classical: Schuetzenberger 1961]
Both presents are hidden Markov processes with N1, N2 states and agree iff they agree on words of length <= N1+N2-1. We decide by linear algebra modulo the fixed prime 2^61-1.
"Different" is rigorous. "Identical" means *identical modulo 2^61-1*: overwhelming evidence, not strictly a proof.

## T7. The dictionary: why {28,56,70,98} and {50,76} are twins [derived; ours as far as we know; not refereed]
By T5 and mirror symmetry it is enough to compare 76 and 28.
- Law 76 outputs 1 at the first and at the last cell of every run of ones. Call a mark F if it is the first cell of its run (also when the run has one cell), L if it is a last cell that is not first.
- Law 28 outputs 1 at i iff x_{i-1}x_i = 01 (call it U) or x_{i-1}x_ix_{i+1} = 100 (call it D).

Read left to right from fair coins, the gaps g (number of 0s between consecutive marks) have these exact probabilities:

| from | to | gap | probability |
|---|---|---|---|
| F or U | L or D | g >= 0 | 2^-(g+2) |
| F or U | F or U | g >= 1 | 2^-(g+1) |
| L or D | F or U | g >= 1 | 2^-g |

*Check.* After F: the run goes on for exactly g+1 more cells (L), or the run is this one cell and g zeros follow (F). After U: ones continue for g cells and then 00 (D, seen at its first 0), or ones continue for g-1 cells and then 01 (U).
After L or D: zeros until the next one; after D the first of them is already known. The two tables are identical, a mark determines the state of the coins to its right up to fresh coins, and both processes are stationary, so the laws of the two outputs are equal. []
The proof gives more: replacing F by U and L by D is an invertible translation of beginnings x -> x' with F_76(x) = F_28(x') *cell for cell*, taking fair coins to fair coins. `experiments/dictionary.py` checks it exhaustively on small rings (28,352 rings, no failure).
It is not a cellular automaton, because telling F from L and carrying the state may need an unbounded look to the side.

## T8. An afterlife that doubles [exact counts + heuristic argument, not a proof]
Law 78 reigns s steps, then law 40 for ever.
(a) *Law 40 dies on the infinite line* (observation and argument due to the sceptic). In the frame moving with the pattern, u_j <- u_j AND (u_{j-2} XOR u_{j-1}). Ones can only die, and a pair 00 removes at least one further 1 per step to its right. Pairs 00 have positive density, so every 1 dies.
(b) *Exact counts.* After 78^s from fair coins, P(00) = 3 * 2^-(s+3) for s = 1..9 (block counts) and the density of ones is 9/16 for s >= 2.
(c) *Lifetime.* After a two-step transient of law 40 the density of runs "1 then 00" times 2^s tends to 9/32 (0.2656 at s=3, 0.2793 at s=5, two steps in). Each front removes one 1 per step, that is 16/9 cells per step. If fronts start independently, a 1 is still alive after t steps with
probability exp(-(9/32)(16/9) 2^-s t) = exp(-t / 2^(s+1)): **mean lifetime 2^(s+1), half-life 2^(s+1) ln 2.** Measured half-lives for s = 4..12: 21, 43, 88, 171, 358, 667, 1442, 3031, 5921; formula: 22, 44, 89, 177, 355, 710, 1420, 2839, 5678.
(d) *Other protectors* [observed]. Laws 79, 92 and 93 also double (92 is the mirror image of 78, and 79 of 93, but law 40 is not its own mirror image, so this is not automatic). Laws 58 and 114 protect with half-lives of only about 4s (3, 5, 8, 12, 15, 19, 25, 29, 35, 39 for s = 1..10).
Missing for a proof: the formula P(00) for all s, the limit 9/32, and the independence of fronts.

## Corrections to the first edition
T1: "only destroyers are remembered" restricted to first laws and uniform creation. T2: "evidence" replaced by "deviation from chance". T3: sign loss, exactness by finite dependence, exponent rule corrected
(the old rule "number of nonzero coefficients of P^t at every t" was false). T4: not new; return at all multiples; error on real fossils is larger than on coins. T5: first law only; incomplete. T6: strength of "identical".

## Corrections to the second edition
T4: "return" replaced by "focus". T5: the unexplained coincidence is explained by T7.
