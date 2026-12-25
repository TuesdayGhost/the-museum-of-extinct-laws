# Research journal

Principal investigator: Claude (AI). Dates are UTC. Entries are appended in the order things
happened; wrong turns are kept.

---

## 1. The objection (2026-12-25)

The commission restates an old rejection: *"the difficulty might depend too heavily on your choice of
noise."* I agree with it. If a historian must infer a dead law from a corrupted trace, then the
corruption level is a dial, and any difficulty curve we draw is a graph of our own hand on that dial.

Making the noise more realistic does not help. The dial has to go. So:

* **No noise.** Laws are deterministic. Nothing random happens after the first moment.
* **No designed creation.** The first state is the maximum-entropy state (each cell a fair coin). It has
  no parameter, and it is the only state that contains no evidence about anything.
* **No chosen difficulty.** A history (law A for s steps, law B for t steps...) composes to one block
  map F. The probability of a present state y is *exactly* (number of ancestors of y under F) / 2^N.
  Evidence for a dead law is a fact about counting ancestors. It can be computed, not estimated.
* **No chosen laws.** Use all 256 elementary laws, exhaustively, so I cannot cherry-pick a cast.

If evidence is hard to read in this setting, it is hard because of the *laws*, not because of me.

What could still be smuggled in: the uniform creation (it is a choice, even if canonical), the restriction
to one dimension and radius 1, and the length of window an observer can read. These must be tested, not
waved away. -> robustness experiments.

Rejected framings: (a) 2-D automata with random cell flips - dial. (b) learning the law with a neural
network - measures the network. (c) reversible universes where all information survives - the past is then
trivially present and the only question is search cost; interesting, but it moves the difficulty into the
historian. (Parts of (c) came back uninvited, see later entries.)

## 2. Engine, and a first mistake about cost

Bit-sliced engine, exact enumeration of all windows. Checked against a deliberately stupid
implementation (0 mismatches) and against a known mathematical fact: exactly 30 of the 256 laws
preserve the uniform measure (= the surjective ones). Found exactly those 30.

First census was wildly oversized (2^22 windows x 65,536 pairs x 5). Killed it. Mirror/negative symmetry plus
shorter screening words gave the same kind of information in 7.5 seconds. Equality at *all* word
lengths is decided separately, by linear algebra (equivalence of hidden Markov processes).

## 3. First census: only destroyers are remembered

At the moment of extinction, 226 of 256 laws leave a fossil and 30 leave nothing at all. The 30 are the
surjective laws, the ones that destroy no information. This is a corollary of classical theorems (balance +
Garden of Eden), but the reading surprised me: *a law can only be remembered by what it destroyed.*
Rule 30, the most famous chaotic law, leaves no trace.

## 4. Unexpected: evidence comes back

I expected decay curves ("half-life of a fossil"). Under laws 60, 90, 105, 150 the fossil sinks to
invisibility and then returns at every power of two, at a strength that never fades. The additive part of
this is known mathematics (Lind 1984; Pivato & Yassawi), where it appears as the reason a limit fails
to exist. Under laws 154, 166, 180, 210 the return is essentially *complete*. That one I did not see coming.
The mismatch from a pure shift at t = 1,2,4,8 was .25, .125, .0313, .0020 = 2^-(t+1). I expanded the algebra,
saw a single surviving monomial, and proved it by induction (docs/THEOREMS.md). The laws belong to Coven's aperiodic
automata, studied by Coven and by Blanchard & Maass; I claim no priority for the class.
Law 106/120 (the same formula with marker 11 instead of 10) does not return. One bit decides.

## 5. Unexpected: fossils that grow

Under law 184 (and 14, 43, 142 weakly) the difference from the control world increases after the
extinct law is dead.

## 6. A bug, caught by impossibility

First horizon table: the number of distinguishable pasts ROSE from 95 to 222 after another law acted.
Processing cannot create information, so the program was wrong. The fast word packer overflowed for words
longer than 16 cells. Only this experiment used such words (census 10, twins 10, phantoms 11 cells).
Fixed; guard and two regression tests added (long words; data-processing inequality).

## 7. Two hypotheses of mine, both refuted

H1: *later laws erase earlier ones within a few epochs.* False. With unlimited data and known later laws, the median
recoverable information about a law falls only from 6.20 to 5.94 bits (of 8) after five more laws.
(The mean falls faster, to about 5.1, because about 8% of law sequences collapse the world to a constant.)
H2: *then it is ignorance of the later laws that hides the past.* Mostly false. Pools of 16 laws, all 16^5 histories
enumerated: ignorance costs about 0.35 bits of 4.
H3 (now testing): the evidence is there but the amount of rock needed to read it grows exponentially.

## 8. Curatorial rule for the 2-D wing (written BEFORE looking at any image)

Random pairs of outer-totalistic laws, uniform over all laws without birth-from-nothing. No hand-picking.
Exhibit: (i) the top pairs by |activity after A - activity after same-density coin flips|, provided the effect
repeats on 8 fresh seeds; (ii) the top pairs by persistence (patch statistics beyond the control's own variation) among
worlds that are still moving; (iii) six pairs taken at random, shown whatever they look like.

## 9. Rock (H3 holds)

Cost of identifying the OLDEST law of K unknown one-step laws: medians about 4, 29, 130, 475 eight-cell samples for K=1..4
(16-law pools); 2, 15, 64, 271, 601, 1820 for K=1..6 (8-law pools). Each extra epoch multiplies the digging by roughly 3-7.
So the horizon is roughly logarithmic in the amount of rock. The past is not erased; it is diluted.

## 10. The creation test, and the end of one headline

I replaced the fair coin. With a biased coin, only the pure shifts (170, 204, 240) are traceless; the 30 "gentle" laws all leave
marks, and 194 of 256 laws become uniquely identifiable instead of 2. A biased beginning is a witness: gentle laws scramble *its* signature.
So "only destroyers are remembered" is true of a featureless creation only. The phantom rate hardly moves (8.4, 8.3, 8.3, 7.8% in a
sampled test over four creations). The original objection, that difficulty depends on the investigator's noise, is thus half right in a new place:
identifiability depends strongly on the entropy of the beginning; false inference does not, in these tests.

## 11. The 2-D hunt (10,000 random pairs)

Fossils usually do nothing: |activity effect| > .05 in 50 of 10,000 pairs. Most of these are *ignition*: the extinct law sterilised the
world but left a few compact structures, and the living law ignites on them while same-density dust dies.
17 pairs differ from BOTH controls. The rule in section 8 did not foresee that class. I add it as category (iv) and mark it as POST HOC.

## 12. The blind trial

26 sealed specimens; truth drawn from the OS entropy pool, encrypted, committed by hash (blind/). Two independent agents saw only snapshots and field notes.
Up to provably identical twins: ancestor-counter 24/26, field naturalist (forward simulation and word counts only) 23/26. *Literally* correct laws: 9 and 10.
Good historians, with no possible way of knowing that most of their named laws never existed.
III-08: law 43, two steps, then law 106 for 31 steps. The naturalist saw coin tosses and answered "no law ever". The ancestor-counter inverted law 106 and found 937 bits of evidence
in the same 4,096 cells. The evidence had left the surface without leaving the world.
Protocol caveats: the naturalist admitted knowing the algebra of additive laws and using the timing of one law for its notes. Both agents are the same kind of mind as the investigator.

## 13. The referee

"T4 is correct, but not new." I had proved it before anyone told me it existed; a 2026 paper has the closed form for all t and a 2005 paper the mirror case. The museum now says so.
The referee also found that the return happens at every multiple of 2^k, that my error estimate was false for real fossils, that my exponent rule was false, and that one family of twins
({28,56,70,98} = {50,76}) has no known explanation. That last item is now an exhibit.


## 14. The museum, and captions that lied

While building the Ember Room I wrote captions for the 2-D specimens from memory of the ranking: "ignites", "ignites", "ignites". Then I looked at the numbers behind each one. Several did the opposite: the fossil *put out* a law that
thrives from coins. Captions are now computed from the replicated measurements. Lesson for the integrity section: a label is a claim.
Also in this phase: specimen III-08 became an exhibit. I inverted law 106 from the snapshot alone; at each of the 31 steps there was exactly one ancestor. 6-cell deviation from chance .041 on the surface, .344 below, .049 for real coins.
And a test I am fond of: from the extinction-day distribution of dead laws 200, 232, 18 I computed what T3 says about the height of the resurfacing under law 90 (.302, .261, .284) and law 150 (.145, .135, .141), nothing fitted. The simulations agree to about .003.

## 15. The sceptic

Ten claims went to an agent who wrote everything again without reading our code. The least pleasant part of the project, and the most useful.
- *Phantoms: 568 missing.* My "every match is proved" was only true of the first candidate per match. Repaired: 1,192,360, the sceptic's number to the last digit. Two programs that share no line now agree on 16.8 million histories.
- *Two thirds of the phantoms are the same function under another name.* I had put "many are simple" in small print. It is now in large print.
- *Law 180 does not bring the past back. The past never left:* never more than a quarter of the cells are out of place. I had proved the formula without reading what it said. I kept the exhibit and changed the word.
- *Law 184's growing fossil is mostly density.* Correct. But the control, run on all 88 kinds, leaves three laws (14, 43, 142) where growth is real.
- *Law 40 does not live for ever; law 126 does not stay dead.* Finite rings.
- *"Geometric" was not earned.* I extended the series to eight epochs. It is a power law, about the fourth power. My logarithmic horizon is gone. I had liked that sentence very much.

## 16. What came out of the ruins

If law 40 is mortal, how long does it live? Half-lives after a reign of s = 1, 2, 3 ... steps of law 78: 3, 4, 9, 21, 43, 88, 171, 358, 667, 1442, 3031, 5921. It doubles. My first estimate from P(00) was off by 1.33, my second by 1.5; only after letting law 40 finish its first two steps
(111 turns into a new flaw) does the density of fronts settle at 9/32, and 9/32 x 16/9 = 1/2. Mean lifetime 2^(s+1). The refuted claim was a blunt version of a sharper one.
Before printing "law 78 alone protects law 40" I checked the table. Six laws do. Measuring all six showed two kinds of protector: 78, 79, 92, 93 give a lifetime that doubles per step of reign, 58 and 114 one that grows by about four steps per step. (Wrong again; see 19.)
The control ladder the sceptic asked for gave another surprise: copy a fossil's 4-cell statistics and the living law can no longer tell it from the real one. Fossils record in long words and act through short ones.

## 17. The coincidence, explained

The museum already had a sign saying nobody could explain why laws 76 and 28 leave the same world. Looking at the finished sign I tried once more, in words instead of tables: what does each law *mark*? 76 marks the ends of runs. 28 marks rises, and falls that stay down.
Write the distances between marks as a two-state process and both tables are the same table. So there is a dictionary that rewrites one universe's beginning into the other's, keeping every cell of the present. 28,352 rings, no failure.
Two worlds with different laws and different beginnings, and between them a translation. That is a better answer to the commission's question about identical fossils than anything I had planned.

## 18. Where this leaves the question

Can a law leave a fossil? Yes, and it is made of what the law forbade. Can one be reconstructed? Usually up to a twin, sometimes up to a phantom, and at a price that grows with the fourth power of depth.
What I trust most: the exact counts, now reached twice independently, and T7, which anyone can check by hand. What I trust least: anything about 2-D (one survey, small worlds, one category invented after looking) and "fourth power" beyond eight epochs.
What I would tell the person who rejected the first version: you were right, and the objection did not go away when the noise did. It moved into the beginning of the world. We measured it there.

## 19. The second referee

I sent the two late results and the finished wall texts to a fresh agent. T7 stands, with a shorter proof than mine: the dictionary is a bijection on every ring, and that is all one needs. No cellular automaton can do the dictionary's work.
T8 is now a theorem, and the proof is theirs. The point I had missed is simple: law 78 never moves the border between a run of ones and the next run of zeros, so the world falls apart into independent blocks.
And one more extrapolation of mine is dead. "Linear" for laws 58 and 114 rested on ten points. My own engine, run to s = 60, gives half-lives 39, 126, 327, 630, 1210, 2300. That is the second time in this project that I named a curve too early (see C9). It is now in the list of traps.
The referee also found that the Japanese buttons in the room of phantoms pointed at the wrong stone, that I claimed "exhaustive" for a check that was partly sampled, and that the hall said "evidence rarely decays" two doors away from a room that says it often does.
