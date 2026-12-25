# Referee report on docs/THEOREMS.md (T1-T6) and the mathematical claims in docs/CLAIMS.md

Evidence labels: **[proved]** proof given or checked here; **[exact]** exhaustive computation; **[numeric]** sampled;
**[excerpt]** literature known to me only through search-engine excerpts; **[memory]** cited from memory, not re-checked.
Limit of this report: arxiv.org was blocked by the session's network settings, so **no cited paper was read in full**.
Exact statements must be checked against the papers before publication.

## Verdict

| | Status | Action |
|---|---|---|
| T1 | correct as an equivalence | the title over-claims; restrict to the first law |
| T2 | correct | "evidence" is the wrong word for what is bounded |
| T3 | identity correct; three qualifications missing | higher-order mixing, sign loss, exponent rule |
| T4 | identity and proof **correct**, but **not new**, and much weaker than what is true | replace by T4' |
| T5 | correct only for the *first* law; does not cover all twins | restrict and add mirror twins |
| T6 | correct | state length bound; "rigorous up to a coincidence" is not rigorous |

## T1
- The equivalences hold (balance theorem; Moore-Myhill). Say "two *distinct* configurations". The 30 surjective laws are confirmed [exact].
- Missing hypothesis: A must act on the uniform measure, i.e. be the first law, or follow only surjective laws. After a destroyer, a
  surjective law does leave evidence (90 after 200 changes the present; T3 says how). The slogan should read "a history consisting only
  of surjective laws is invisible", not "only destroyers are remembered".
- Easy strengthening: the uniform measure is the unique measure of maximal entropy, so a non-surjective first law always costs strictly
  positive entropy rate.

## T2
- Correct for shift-invariant nu. A 1-D surjective CA is bounded-to-one, and a finite-to-one factor map preserves measure entropy (the fibre
  entropy vanishes: Abramov-Rokhlin / Ledrappier-Walters [memory]). Cite this; "finite-to-one" alone is not the argument. It fails in 2-D.
- 1-h is the relative-entropy rate **to the uniform measure**. It bounds evidence that *something* happened, not evidence about *which*
  history: laws 0 and 255 both have h=0 and are perfectly distinguishable. The "budget" does not bound distinguishability between histories.
- 1-h never decreases under *any* law; under surjective laws it is constant. The text suggests that only the second case is protected.

## T3
- The identity (B^t nu)^(S) = nu^(P^t S) is correct, with P(z) = sum of z^j over the neighbourhood offsets j. Rule 60 is z^-1+1; the text leaves it unfinished.
- **Mixing.** For rules 60 and 90, 2-mixing suffices. For rule 150 the limit nu^(S)^3 needs **3-fold mixing** (whether mixing implies this is
  Rokhlin's open problem). Neither is needed here: every fossil made from coins by finitely many steps is finitely dependent, so the equality
  is **exact** once 2^k exceeds a constant. State it that way.
- **Sign is lost** for rules 60 and 90 (b^2): at large powers of two, biases +b and -b look the same. Rule 150 keeps the sign. For rule 105,
  F^t = B^t + (t mod 2), so nothing changes at even t.
- **"Between them the exponent is the number of nonzero coefficients of P^t" is false in general.** It needs S to be a single cell or all copies
  of S to be disjoint and independent. Counterexample: rule 90, t=1, S={0,2}: P*S = z^-1+z^3 has 2 terms, not 4. For A=200 the observed bias
  of S={0} under rule 90 at t=1 is 0.125, not 0.25^2 [numeric]. Correct form: at t = m*2^k with m fixed and k large, the exponent is the number
  of nonzero coefficients of P^m. So partial returns occur near all such t, not only at powers of two.
- Clean restatement: for rules 60 and 90, B^(2^k) nu -> law of X xor X' (independent copies); for rule 150, X xor X' xor X''.
- Checked for rules 60, 90, 150, 105 with A=200, four sets S, t up to 32, 4M cells: agreement to about 1e-3 [numeric].
- Prior art: Lind (1984) already showed for rule 90 and Bernoulli measures that convergence to uniform fails along t=2^n
  (as reported in Pivato-Yassawi II [excerpt]). The recurrence is his; only the "fossil" reading is this project's.

## T4: the identity is right
I checked the proof line by line, including index ranges and both cases: **no error**. Symbolic check for t=1,2,4,8 [exact]. Numeric check of 180, 166,
210, 154 at every power of two up to 256, with planted long marker runs so that the correction term fires (about 270,000 corrected cells per
law at t>=64): no mismatch. Images are right: 166 = mirror, 210 = negative, 154 = negative of mirror. Explicitly:
- 166: x_{i+t} + x_{i+t-1}x_{i+t-3}...x_{i-t+1}(1+x_{i-t})
- 210: x_{i-t} + (1+x_{i-t+1})(1+x_{i-t+3})...(1+x_{i+t-1}) x_{i+t}
- 154: x_{i+t} + (1+x_{i+t-1})(1+x_{i+t-3})...(1+x_{i-t+1}) x_{i-t}

### T4' (all times, all unbordered markers, short proof) [proved]
Let B=b_1..b_r be **unbordered** (no proper prefix equals a suffix; Coven's "aperiodic") and G(x)_0 = x_0 + 1[x_1..x_r = B]. Put M_0=x_0 and, for j>=1,
M_j = 1[ x_{lr+1}..x_{lr+r-1} = b_1..b_{r-1} for l=0..j-2, and x_{(j-1)r+1}..x_{jr} = B ]. Then for **every** t

    (G^t x)_0 = sum_{j=0..t} C(t,j) M_j(x)  mod 2.

*Proof.* It suffices that M_j(Gx) = M_j(x)+M_{j+1}(x): composition with G then acts on span(M_j) as 1+N with N the shift M_j -> M_{j+1}, and
(1+N)^t is the binomial sum. For rule 180 (B=10) M_j = x_1x_3...x_{2j-1}(1+x_{2j}). Substitute x_i -> x_i + x_{i+1}(1+x_{i+2}) and work from
the right. The correction of x_{2j-1} contains x_{2j}(1+x_{2j+1}) and is killed by the last factor (1+x_{2j}) + x_{2j+1}(1+x_{2j+2}). The
correction of each earlier x_{2i-1} contains (1+x_{2i+1}) and is killed by x_{2i+1}. What is left is x_1x_3...x_{2j-1}[(1+x_{2j}) +
x_{2j+1}(1+x_{2j+2})] = M_j+M_{j+1}. For general B: if a cell at position q<r of some block flips, B starts just after it. Matching the
next block then forces either a border of B or a flip at position q of that next block; the chain ends at the last block, where it forces a border. So only
the last letter of the last block can flip, which gives M_{j+1}. []
Rule 180 is F(x)_i = (Gx)_{i-1}, i.e. (F^t x)_i = (G^t x)_{i-t}. At t=2^k only j=0 and j=t survive, which is T4.
Checked against simulation for all unbordered B with r<=4 and all t<=40; it fails for every bordered B with r<=4 [numeric].

### Consequences that replace (a)-(c)
1. **The return time is every multiple of 2^k, not only powers of two.** Let 2^v be the largest power of two dividing t. From fair coins the fraction
   of cells where F_180^t differs from the shift is **exactly 2^-(2^v+1)**, for every t [proved]. Seen: t=12: 0.0310 (0.03125); t=24: 0.00194
   (0.00195); t=6: 0.1252 (0.125). For general unbordered B it is (1/2)*2^-((r-1)2^v).
2. **(c) understates the result.** One need not wait for the next power of two: from age t, at most 2^k-1 more steps reach a multiple of 2^k.
   More generally F^(m*2^k + s) nu -> F^s nu (up to translation) as k grows, uniformly in m.
3. **"Only that error" in (c) is wrong for real fossils.** 2^-(t+1) holds for fair coins. For the extinction-day state nu the error is at most
   nu(x_1=x_3=...=x_{2^(v+1)-1}=1), which can be far larger: for A=254 it is 0.0121 at t=16 against 7.6e-6 for coins; A=126: 0.0017 [numeric].
4. **(b) needs a precise hypothesis.** Sufficient: nu gives probability 0 to configurations in which one parity class of cells is all 1 (a point mass on all-1
   is also fine). Every coin-made fossil satisfies this. It is not vacuous: on the orbit of ...1010... F gives all-1 for ever, so there is no return.
5. On a ring of **odd** size N, shift^-1 F_180 has order dividing the least 2^m >= (N+1)/2 (equality for N=3..17 [exact]), so return is exact.
6. **r=1 is the additive case** (rule 60 plus a constant): M_j = x_j + const and the error is 1/2. T3 and T4 are two ends of one binomial formula.

### Which markers return?
- Unbordered: always, by T4'. Constant markers with r>=2 (11 = rule 120; 00 = rule 225; 111; ...): the disagreement at t=2^k *grows* to 1/2 (120: 0.25,
  0.25, 0.28, 0.32, 0.38, 0.43, 0.48, 0.50 for k=0..7). Bordered non-constant markers (010, 0110, 0101, ...): the disagreement still
  falls to 0, more slowly, with no such formula. **Conjecture:** return at 2^k from fair coins iff B is non-constant [numeric: r<=4, t<=1024].
- "Rule 120 has no such identity" / C4 "no analogous return" is numerical, not proved. Mark it so.
- The complemented laws 75 and 45 do *not* return (disagreement tends to 1/2 [numeric]); nor do 30 and 135. Do not extend T4 to them by "symmetry".

## T5
- Wrong as worded: "a law that reigned a single step is indistinguishable from A*" needs A to be the **first** law (or the state before it to be
  invariant under complement). It fails for later laws in general.
- P may be any surjective CA, so preprocessing by any of the 30 surjective laws gives twins, not only complement and shifts.
- **It does not cover all twins.** The one-step laws give exactly 95 presents (C2 confirmed). Words of <=7 cells decide equality; I used 9 [exact].
  Classes found: shift + complement gives 128; + all surjective ECA preprocessing 107; + mirror pairs whose present is reversal-symmetric
  (e.g. 2 and 16) 97. **Two coincidences remain unexplained by any of these:** {28,56,70,98} with {50,76}, and its negative {157,185,199,227}
  with {179,205}. They are true identities; I have no structural reason for them.

## T6
- State the bound: two such processes with N1 and N2 states agree iff they agree on words of length <= N1+N2-1. R is the total number of steps.
  The creation must itself be Markov or hidden Markov.
- "Different" is rigorous. "Identical" modulo one *fixed* prime is strong evidence, not proof. Either finish over the integers/rationals for the pairs exhibited, or
  say "identical modulo 2^61-1". Cite Schuetzenberger 1961; Tzeng 1992 for the polynomial-time version [memory].

## Claims file
C1 confirmed (9 cells already suffice). C2: 95 presents confirmed, the 2 unique laws are 0 and 255; the 66% was not checked. C4 confirmed, see above. C8 confirmed for p=1/4
and 0.3 [exact on 4-cell words]. C3, C5-C7, C9, C10 were not checked. C9 is a KL-based *estimate* of sample size, not a count of samples needed.

## Literature
**T4 is known and must be attributed.**
- arXiv:2610.34096 (Oct 2026), *Computing functions through the orbits of dynamical systems: the case of cellular automata*, sec. 8.1, Lemma 8.1: closed form of the
  t-th iterate of rule 180 for **all t** ("Pascal's triangle mod 2, truncated at the first odd zero") in the same diagonal frame [excerpt]. This
  is the r=2 case of T4'. https://arxiv.org/pdf/2610.34096
- Inokuchi, Honda, Lee, Sato, Mizoguchi, Kawahara, *On Reversible Cellular Automata with Triplet Local Rules* (2005), Lemma 9.1: a formula for rule 166 after 2^k
  steps in cells m-2^k, m+2^k and an odd-indexed product, by induction on k; used for "reversible iff n odd" [excerpt]. This is T4 up to mirror. https://arxiv.org/abs/nlin/0504058
- Rules 154/166/180/210 (and 45/75/89/101) reversible on odd rings: https://arxiv.org/pdf/2501.06648 [excerpt].
- Coven 1980 (topological entropy log 2 for aperiodic B): https://www.ams.org/proc/1980-078-04/S0002-9939-1980-0556638-1/ . Blanchard-Maass, TCS 163 (1996) 291-302: these
  automata have equicontinuous points, as reported by Tisseur, https://arxiv.org/pdf/math/0312136 [excerpt]. Consistent with T4'. I could not see whether either states an iterate formula.
- Not resolved: Coven's 1979 *Periods of some nonlinear shift registers* (doi 10.1016/0097-3165(79)90045-1) and Dartnell-Maass-Schwartz, TCS 304 (2003) 485. Contents not
  seen; check both before calling the general-B form of T4' new.
**T3:** Lind, Physica D 10 (1984) 36-44; Pivato-Yassawi, https://arxiv.org/abs/math/0108082 and https://arxiv.org/abs/math/0108083 (II reports Lind's 2^n failure).
**Inferring past rules after a rule change:** I found **no** paper that infers a changed or extinct rule from the present state only. This is a failure to find in a few searches,
not evidence of novelty. Nearest: one fixed rule from observations at nonconsecutive times, https://arxiv.org/abs/2012.02179 ; CA with a rule varying in time,
forward dynamics and reversibility only, https://arxiv.org/abs/2411.17421 .
