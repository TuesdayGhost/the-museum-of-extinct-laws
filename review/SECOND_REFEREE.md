# Second referee report: T7, T8, and the wall texts

I wrote my own programs (scratch only, nothing imported from the project). I am an AI of the same family as the investigator, so this is not a human check.
`data/` was being regenerated while I read it; the numbers below are those I saw.

| Item | Verdict |
|---|---|
| T7 statement | **Correct.** The proof needs two added lines (below) |
| T7 "not a cellular automaton" | **Correct, and more is true:** no cellular automaton at all can do the job |
| T7 "exhaustively ... 28,352 rings" | **Wrong.** Rings of 14-16 cells were sampled (4,000 each) |
| T8(a), (b), (c) | **Correct, and now provable** (below). 2^(s+1) is a limit, not an exact mean for each s |
| T8(d), 79/92/93 double | Supported. 2^(s+1) holds for 92; 79 and 93 live about 1.25 times longer |
| T8(d), 58/114 "only about 4s" | **False beyond s = 10.** The growth is much faster than linear |

## T7
- *Gap table.* I rederived every row and the coin counts are right: F/U to L/D uses g+2 coins, F/U to F/U uses g+1, L/D to F/U uses g because one 0 is already known. Each source state sums to 1.
- *Conditional independence.* Fine. After F or U the coins to the right are fresh. After L or D the next cell is 0 and the rest are fresh. The text says this only for D; it holds for L too.
- *Gap 1: stationarity alone is not enough.* Add: "the two-state chain is irreducible and the mean gap is finite, so there is only one stationary process with this table."
- *Gap 2: invertibility needs marks in both directions.* This holds with probability 1. On a ring, the all-0 and all-1 rows have no marks and must be mapped to themselves.
- *A shorter proof.* On a ring of N cells the translation is a bijection with F_76(x) = F_28(x'), so both laws give every output row equally often. A word of w cells has the same probability on a ring of N >= w+2 cells as on the line. That proves T7 without renewal theory.
- *Explicit form.* x'=x except: the last cell of a run of two or more 1s becomes 0; a 0 becomes 1 if the next cell is 0 and the nearest run of 1s to its left is a single cell. That run can be arbitrarily far away.
- *No cellular automaton P satisfies F_76 = F_28 P.* Let x have a single 1. F_76(x) has one mark. P(x) equals a constant c far away on both sides. If c=0, F_28(P(x)) has no mark or at least two, so c=1. Now let x have exactly two adjacent 1s: F_76(x) has two adjacent marks and nothing else.
  Under 28, adjacent marks must be U then D, and D is followed by 00. As the row ends in 1s, another U must follow: a third mark. Contradiction. (Brute force over all rules of width 1-4: none.)
- *Tests.* All 131,070 rings of 1 to 16 cells: no mismatch, always a bijection. All six laws agree on every 12-cell word, and so do the six negatives.
- *Known?* The method is standard: a renewal description plus a variable-length recoding that respects a factor map (finitary codings, relative isomorphism of factor maps). I know of no source for this pair of laws. That is memory, not a search. Say "standard method, instance ours as far as we know".

## T8: a proof
**Blocks.** Cut the beginning into blocks 0^z 1^n with z, n >= 1. They are independent and identically distributed, with P(z,n) = 2^-(z+n), mean length 4. Under law 78 the first cell of a block stays 0 (its left neighbour is 1) and the last cell stays 1 (its right neighbour is 0).
So each block evolves alone and *the blocks stay independent for ever*. This settles the worry about dependent fronts. (Checked on 294 block shapes in 16 surroundings, s <= 7: no violation.)

**P(00).** After one step a block's gap z is max(z-1,1), and a run n >= 3 opens a second gap of n-2 zeros. Afterwards runs of 1s have length at most 3; each gap of length >= 2 loses one zero per step from its right end; a run 111 becomes 101. No new gap of length >= 2 ever appears.
After s steps the gaps are max(z-s,1) and max(n-1-s,1). Per cell, a given z or n has density 2^-(k+2). Hence, for every s >= 1,
P(00) = sum_z 2^-(z+2) (z-s-1)^+ + sum_n 2^-(n+2) (n-s-2)^+ = 2^-(s+2) + 2^-(s+3) = **3 * 2^-(s+3)**. []

**Density 9/16.** Gaps of length >= 2 have density R_s = 3*2^-(s+4). Each adds one 1 per step and each 111 removes one. For s >= 2, runs 111 have density 3/4*2^-(s+2) (s even) or 1/4*2^-(s+2) + 2^-(s+3) (s odd), which is again R_s. So the density is constant from s = 2, where a finite count gives 9/16. []

**Fronts.** On a row without 00 and 111, law 40 removes nothing. For s >= 4, 111 is always followed by a single 0. It becomes 110 0 and starts a front, unless it already stands just right of a gap; then the two merge within two steps.
A 111 beside a gap that has just closed has density 3*2^-(s+5) for both parities. Fronts: 3*2^-(s+4) + 3*2^-(s+5) = **(9/32) 2^-s**. []

**Lifetime.** After the transient a front removes exactly one 1 per step. So a 1 dies at a time equal to the number of 1s between it and the nearest front on its left, up to a bounded error. Whether a block carries a front depends on that block only, with probability q = (9/8) 2^-s up to O(4^-s).
The number of blocks between fronts is geometric. A block holds 9/4 ones on average and at most O(s) if it carries no front. So the number of 1s between fronts, divided by (9/4)/q = 2^(s+1), tends to an exponential variable of mean 1, with all moments, and so does the lifetime of a randomly chosen 1. []
**Theorem.** As s grows, lifetime / 2^(s+1) tends to Exp(1) and mean / 2^(s+1) tends to 1.
- *It is a limit.* My means divided by 2^(s+1): 0.93, 0.79, 0.85, 0.91, 0.95, 0.97, 0.98, 1.00, 1.00 for s = 1..9 (one run each). For s = 2 the "mean 8" is really 6.3.
- *Speed 16/9* is an average in the frame that moves with the pattern. On the fixed row it is 7/9 cell per step to the right.
- *79, 92, 93.* The same count, mirrored, gives 9/32 for 92 (sketched only; simulation 0.91-1.02). For 79 and 93 I measure a front density of about 0.219*2^-s, perhaps 7/32. That would mean (18/7)*2^s; measured 1.17-1.34 times 2^(s+1). Not proved.

**58 and 114 are not linear.** The project stopped at s = 10. My half-lives for law 58:

| s | 10 | 20 | 40 | 60 |
|---|---|---|---|---|
| measured | 40 | 129 | about 700 (682 and 726) | 2,420 |
| "4s" | 40 | 80 | 160 | 240 |

P(00) after 58^s: 7.9e-3, 2.7e-3, 6.0e-4, 1.6e-4, 5.8e-5, 1.8e-5 for s = 10, 20, 40, 60, 80, 100. From s = 40 it falls by 5-6% per step, so the lifetime doubles about every 11-13 steps. This looks exponential with a small rate; I cannot prove the form.
*Likely reason (hypothesis).* Without 00 and 111, law 58 is the left shift, so defects run through a frozen sliding pattern and disappear when they meet others. Under 78 a flaw is a gap that closes one cell per step, and gap lengths are geometric with ratio 1/2.
I checked 114 only to s = 6; it is the mirror of 58, so P(00) is the same.

## Wall texts that claim too much, or disagree
1. *Ember Room, FINDINGS F14b, THEOREMS T8(d), FOR_FUTURE_RESEARCHERS 2:* 58 and 114 "add only about four steps" / "linear". False beyond s = 10.
2. *Twins, dictionary:* "These six laws had none." Wrong: 28/56, 70/98 and 50/76 are reversals of each other and 28/70 are mirror images. Only the link *between the two families* had no reason.
3. *README:* phantoms are "exact to the last cell". The identity is between probabilities of words, not between cells. Twins, "traces agree in every detail": same problem.
4. *Hall:* "Evidence rarely decays." The Tide Room says of fading "Many do", and F3 has 10 kinds lost, 2 sunk and 63 altered. "A law is remembered only by what it destroyed" and "those vanish" hold for the *first* law only.
5. *Hall:* "one law ... by an exact rule". Four laws double, and the rule is exact only in the limit.
6. *Ember Room:* "Each white wedge begins at one flaw", with flaw density 3/8. 3/8 is the density of pairs 00. Wedges have density 9/32, and a third of them start at 111.
7. *Ember Room table:* 15.8% for one-cell words; FINDINGS F14 says 15.7%. They come from two different runs. Use one.
8. *Office:* "Five later laws cost little evidence: Confirmed later" stands among the sceptic's verdicts. The sceptic did not test it; the investigator reran it. The sceptic also did not test the rock cost or anything two-dimensional, so "rebuilt our main experiments" is too broad (README too).
9. *Tide Room, law 30:* "The evidence is still conserved in full, by theorem". T2 conserves the deviation from chance and says it is not the same as evidence.
10. *Failures:* "we found no effect" in 9,950 pairs means "no effect above 5 points".
11. *Ember Room:* 17 pairs in "a state that neither control reached". FINDINGS says this category was defined after seeing the data; the wall does not.
12. *Twins:* "Only 2 ... can then be named with certainty" has the mathematical seal; F4 labels it an observation, and it holds before any later law.
13. *README and Hall:* "sixteen times" has no hedge. The fits give powers 3.7, 4.4 and 4.0, i.e. 13 to 20 times, for up to 8 laws.
14. *THEOREMS T7, FINDINGS F5:* "not refereed" can now point here. "Exact counts + heuristic" in T8, and "not a full proof" on the wall, can go once the proof is in.

Checked and in agreement: 7.1%, 239,032, 808,552, 383,808, 66%, 56 pairs, 24/23/9 of 26, 5.9 of 6.2 bits, 8%, 0.3 bits, 50 and 17 pairs, 0.58 to 0.11, the 88 kinds, the half-lives of law 78, 937 bits.
Also checked by my own code: specimen III-08 has exactly one ancestor at each of the 31 backward steps.

## Japanese
| Where | Now | Replace with |
|---|---|---|
| Twins, both buttons | こちらが法則二つの宇宙 (**ambiguous: the other stone also had two laws, one dead and one living**) | 死んだ法則が二つあったのはこちら |
| Twins, dictionary | この六つの法則にはそれがなく、 | この二つの組のあいだにはそれがなく、 |
| Tide, linear laws | 2のべき乗ごとに (**"large" is missing**) | 2の大きなべき乗の歩数ごとに |
| Hall | 余命は倍になります (余命 is the time left to the living) | 死後の影響が続く時間は、ほぼ倍になります |
| Ember, heading | 倍になる余命 | 倍々に延びる死後の影響 |
| Ember | 守り方も同じ倍々です | あとでも、寿命は同じように一歩ごとに倍になります |
| Ember, law 40 | 先に治めていた法則が256のうちのどれであれば生き延びられるかというと、…六つだけです | 先に治めた法則が256のうちどれでも、ほぼ同じです。例外は58、78、79、92、93、114の六つだけです |
| Twins | 法則の66%が唯一のものになります | 法則の66%が、他のどれとも区別できるようになります |
| Twins, verdict | 法則Nを発表することになります | 法則Nの名を挙げることになります |
| Twins, dictionary | 現在は、ひとつも違いません | 現在は、一セルも違いません |
| Lab, button | 一列こする | もう一列こする |
| Gentle | 分け前以上の祖先を持ちます | 均等な割り当てより多くの祖先を持ちます |
| Gentle | (0は無し、1は完全) | (0は差なし、1は完全に別物) |
| Office table | 異なる化石は95、唯一のものは2 | 異なる化石は95種類、一つに特定できる法則は2つ |
| Office table | 568の誤り | 568通りの数え落とし |
| Office | 小さな世界を一万回引いた調査 | 法則の組を一万組選び、小さな世界で試した調査 |
| Office, struck | 歴史は対数的に薄れる (disagrees with the Shaft; the English is loose too) | 遡れる深さは、掘る岩の量の対数でしか伸びない |

井口ら: I could not verify the kanji. "Inokuchi ら" is safer.

## Limits
Law 58 is one ring per s (0.6 to 26 million cells) and half-lives at s = 40 and 60 come from one or two runs. I read the museum source, not the rendered pages. I did not recheck T1-T6, the 2-D work or any citation. My first argument against a cellular automaton covered only c=0; the version above covers both cases.
