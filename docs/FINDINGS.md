# Findings

Labels: **[M]** mathematical result (proof or reference in `THEOREMS.md`), **[O]** observation from our runs, **[H]** hypothesis. Museum fiction never appears in this file.
Scope: one-dimensional worlds with the 256 elementary laws, unless a line says 2-D. None of it is evidence about our own universe.

## The question, reformulated
The first version of this idea was rejected because difficulty might only reflect the noise we chose. So there is no noise. Laws are deterministic; the only randomness is the first moment, one fair coin per cell.
The evidence for a past is then an exact count: how many beginnings lead to the present under that past. Whether two pasts can be told apart, given unlimited rock, is a decidable yes or no.
The objection did not vanish. It moved to the choice of creation, where we measured it (F2).

## Your questions

**Which laws leave recognisable fossils, and which erase them?**
- F1 [M] As the first law from fair coins, 226 of the 256 leave a fossil and 30 leave none at all. The 30 are exactly the laws that destroy nothing (the surjective ones). What is remembered is what was made impossible.
- F2 [O] That sentence depends on creation. If the first moment is a biased coin, only three laws, the pure shifts and the identity (170, 204, 240), are traceless, and 194 laws become uniquely identifiable instead of 2.
- F3 [O] The living law decides the fossil's fate more than the dead one does. Of the 88 kinds of living law: 63 alter the fossil but keep a permanent mark, 10 lose it, 4 sink it and bring it back, 1 (the kind of law 180) blurs and refocuses it, 4 make it grow (one of them, law 184, mostly through density, see F13b), 4 keep it whole, 2 sink it out of sight. (Average over 12 dead laws, 1,024 steps, our own cut-offs.)

**Can different laws create identical fossils?**
- F4 [O; identity modulo 2^61-1] Yes, usually. After one step the 256 laws leave 95 distinct presents. Only laws 0 and 255 can be named with certainty. After two steps about 66% can.
- F5 [M] Many twins come from one symmetry: a table read backwards gives the same fossil. One coincidence at first resisted both us and the referee: {28,56,70,98} and {50,76}. It has a reason.
  There is a *dictionary*, an invertible rewriting of beginnings, that turns any universe of law 76 into a universe of law 28 with the same present in every cell (T7; checked by a second referee).

**Can one fossil support several incompatible laws? Could someone infer a law that never existed?**
- F6 [O; identity modulo 2^61-1] Of all 16,777,216 pasts made of two dead laws and one living law, one step each, 1,192,360 (7.1%) are *phantoms*: a single law that never reigned explains the present perfectly, and it is the simpler story. Constant worlds are not counted.
  In 239,032 of them the false explanation became perfect only because of the living law. About two thirds (808,552) are the same function of the first moment under another name: the history is false, the computation is not. The other 383,808 (2.3% of all pasts) are coincidences of statistics only.
  These counts are the sceptic's; ours were 568 too low until we repaired our program.
- F7 [O] The phantom rate barely depends on creation (8.4, 8.3, 8.3, 7.8% in a sampled test with four creations). Identifiability depends on how the world began. The existence of perfect false histories does not seem to.
- F8 [O] In a sealed trial two investigators identified 24 and 23 of 26 pasts up to exact twins. They named the literally true laws in 9 and 10. The rest of the gap cannot be closed by anyone.

**Is there a fundamental limit to historical depth?**
- F9 [O] Not from erasure alone, in most sequences. With the later laws known and unlimited rock, five random later laws reduce the median knowledge of a law from 6.20 to 5.94 bits (mean 5.13; 60 random sequences per depth). A rerun on the sceptic's machinery with 60 other sequences gives a median of 6.05 and a mean of 5.31. In about 8% of sequences nothing at all is left. Eras longer than one step are hardly tested.
- F10 [O] Not mainly from ignorance either. Not knowing the later laws costs about 0.33 bits of 4.
- F11 [O] The limit is rock. To identify the oldest of K unknown laws needs a median of 4, 29, 132, 475 samples of eight cells for K = 1–4 (pool of 16 laws), and 2, 15, 64, 271, 601, 1,820 for K = 1–6 (pool of 8). With a pool of 4 and K up to 8 the cost follows a power of depth (exponent 3.7) far better than an exponential (rms misfit 0.07 against 0.34 in log units); the other pools give 4.3 and 4.0 but cannot separate the two forms.
  [H] So the reach of a historian grows roughly as the fourth root of the rock. We first claimed a logarithm; the sceptic noticed that the ratios were falling. The cost is an information-theoretic scale, not a measured sample size.
- F12 [M] Under additive laws (60, 90, 105, 150) evidence is moved and never weakened. At large powers of two a bias b comes back as b² or b³. [O] We predicted the height of the return from the day of extinction with nothing fitted: 0.302 predicted, 0.30 measured.
- F13 [M, known before us] Under laws 154, 166, 180 and 210 the old world never leaves. Starting from coins, at most a quarter of the cells are out of place (apart from a drift), and at every multiple of a large power of two almost none are. There the best excavation is to wait for the focus.
- F13b [O] Under law 184 the difference from a lawless world grows with time, but most of it is a memory of density: against coins of equal density it falls from 0.58 to 0.11 after 1,000 steps. Under laws 14, 43 and 142 fossils grow even against that control (0.31 to 0.40). Over all 88 kinds, matching the density removes about 45% of the average difference (0.25 to 0.14).

**Can traces of extinct laws become functional under new ones?**
- F14 [O] Yes, rarely. In one dimension the fossil changes how lively the present is, compared with coin flips, in 30.8% of pairs. The figure falls to 15.8% against dust of the same density and to 5.7% against dust with the same pair statistics. Matching 3, 4 and 5-cell words leaves 0.8%, 0.2% and 0.1%, where two samples of the same fossil already differ in 0.14%. So fossils *record* in words of any length but *act* through words of about four cells or fewer. (Rings of 4,096 to 32,768 cells, a few hundred steps.)
- F14b [O; the law-78 rule is M] Law 40 soon kills almost every world. Only six predecessors out of 256 keep it active for 300 steps (58, 78, 79, 92, 93, 114). The protection is mortal. After laws 78, 79, 92 and 93 its lifetime doubles with every step of the dead law's reign; after 58 and 114 it is much weaker, about 4s steps up to s = 10, and then grows faster (half-lives near 39, 126, 630, 2,300 at s = 10, 20, 40, 60).
  For law 78 the mean lifetime approaches 2^(s+1) steps after a reign of s. We found this by measurement; the second referee proved it (T8). Nothing is fitted, and measured half-lives agree within about 6% for s = 4 to 10.
  This is not the general rule: most 1-D legacies visible after 300 steps were still there after 20,000.
- F15 [O, 2-D] In 10,000 random pairs of laws, 50 change activity by more than 5 points and 17 differ from both controls. (That second category was defined after seeing the data.) The most frequent kind is ignition: the dead law left a few compact structures, and the living law catches fire on them where scattered dust goes out. The opposite also occurs: a fossil that puts out a law which thrives from pure chance.

## What we would say in one breath
A past law is hidden in three ways. It may have destroyed nothing. It may share its fossil with a law that never was. Or its evidence may be spread over more rock than anyone can dig. Being erased is a fourth way: 4.8% of the three-step histories end in a constant world. In our tests it was not the usual one. **[H]**

## What did not hold
Ten ideas of ours fell. Fossils decay with a half-life. Later laws erase earlier ones within a few epochs. Ignorance of the later laws sets the horizon. "Only destroyers are remembered" as a universal rule. A formula for how many copies return at each time. The "eternal return" of law 180, first as a new theorem and then as a return. An exponential cost of depth. A law that keeps its successor alive for ever. A lifetime that grows linearly. The journal keeps the moment each one fell.

## Priority
We believe the framing, the enumeration of phantoms, the rock cost, the fossil controls, the dictionary (T7, a standard method on what seems to be a new instance) and the doubling afterlife (T8) are ours, but our literature search saw many papers only as excerpts. Known before us: the balance theorem (Hedlund 1969), the Fourier transport argument (Lind 1984; Pivato and Yassawi), the eternal return (Coven 1980; Blanchard and Maass 1996; Inokuchi et al. 2005; arXiv 2610.34096).
