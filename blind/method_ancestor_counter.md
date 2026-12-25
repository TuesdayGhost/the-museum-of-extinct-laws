# Method (dig1, blind)

**Likelihood.** The primordial state is a fair coin, so P(snapshot | history) = (#ancestors) / 2^N. No simulation or
fitted statistic is needed. Zero ancestors means the law is absolutely ruled out.

**Sets I and II** (`lik.cpp`, `post.py`). The reign plus the living age is at most 5 steps, i.e. one composite rule of
width <= 11. Its de Bruijn transfer matrix counts ancestors: an open chain screens every history (768 per specimen in I,
65,536 in II), then the exact ring trace is taken for those within 14-16 bits of the best. Checked against brute
force on 14-cell rings (`check.py`, 300 comparisons, 0 mismatches). Prior: uniform over law and reign.
Histories with equal likelihood were grouped, and `confidence` is the summed posterior of the group holding `best`.

**Set III, excavation.** The living law is too old for a composite rule, so I undid or summed over it exactly.
- 180 and 106 (`inv.cpp`) are permutive on one side: each step has at most 4 ring ancestors, found by walking the ring.
  All of III-02, -05, -07, -08 have exactly ONE ancestor all the way down.
- 150: also exactly one ancestor (1+x+x^2 is invertible on a ring of 4096).
- 90 at age 31 (`r90.cpp`): one more step gives y[i-32]+y[i+32], so y is known up to a period-64 mask (2^62 ancestors).
  64 rows share the mask, so a search over mask bits scores each law. A planted law-178 world was recovered as a test.
- 184 at age 32 (`r184.cpp`): not invertible, but in height form it is a sliding minimum over 32 steps. That gives an
  exact finite transfer matrix (height above the envelope x oldest unsatisfied window x law memory). It matches brute
  force to 4e-16 on small cases.
The excavated state was then scored for all 256 laws (2 steps) against "none".

**Surprises**
- In set I, 30 laws (the surjective ones) times 3 reigns tie exactly. They map coin tosses to coin tosses and leave no trace.
- III-08 (rule 106) passes 3-, 5- and 7-block tests of randomness on the surface, yet its unique ancestor shows law
  212/43 with 937 bits of evidence. The fossil is encrypted, not erased.
- Rule 180 is a clock: from the typical random states I tried it returned to its start, shifted by t cells, at a small power
  of two t. In III-02, -05 and -07 the state at age 64 is exactly the founding state moved 64 cells.
- Ties include non-surjective laws: 98, 76, 70, 56, 50 and 28 tie at 1 step in I-04; law 71 ties with "none" under rule 184
  (III-06), although it is dead in the excavated III-04 and III-07.
- The arrow of history can vanish: II-01 allows both (97, 204) and (204, 97), and 97 or 134 after any of the 30
  surjective laws.

**Not decidable from these specimens**
- III-03, -04, -06, -07: "none" versus a surjective extinct law. All 226 non-surjective laws are impossible for -03, -04
  and -07; for -06 only 71 and 226 survive besides the surjective ones. `best` = [] rests on the prior here.
- I-02, -03, -06 (90 tied histories) and I-09 (102 tied, posterior 0.82): 204 is a placeholder for the whole class.
- Input-complement twins (43/212, 38/100, ...) can never be separated, because the coin is symmetric.
- I-05 and I-12 are thin on evidence; several distinct classes stay in play. II-06 keeps three classes in play.

**Caveats.** The rule that nearly constant worlds were redrawn is ignored (threshold unknown). Open-chain scores were used for rule
184, so wrap-around of a few bits is neglected; the III-01 gap is 131 bits. Set III confidences use a rough 50% prior on "none".
If confidence is scored on the literal law number rather than its equivalence class, the values for large classes are far too high.
