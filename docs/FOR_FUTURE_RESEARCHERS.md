# For future researchers

## Start here (10 minutes)
1. Open `museum/museum.html`. It is one file and needs no network.
2. Read `docs/FINDINGS.md`, then the three reports in `review/`. The reviews are more useful than the findings if you intend to disagree.
3. `make -C engine && engine/bin/selftest` (seconds). Then `experiments/run_all.sh` for everything (about 4 minutes on four cores).

## The engine
`engine/laws.hpp` holds everything the 1-D programs share.
- `block_counts(history, m)`: exact number of ancestors of every m-cell word. From fair coins, probability = count / 2^(ancestor length). Refuses m > 24.
- `same_measure(h1, h2)`: are two pasts equal for words of *every* length? Weighted-automaton equivalence modulo 2^61-1. "Different" is rigorous.
- `Ring`: 64 cells per machine word, for simulation.

Ask a single question from the command line, history as `law steps` pairs, two pasts separated by `|`:

```bash
echo "200 1 90 4 | 232 1 90 4" | engine/bin/same
```

A result of 1 means exact twins.

| Program | Question | Table |
|---|---|---|
| census | which first laws leave a trace, and of what kind | census.csv |
| twins | which pasts are exactly equal | twins_*.csv |
| phantom | which two-law pasts look exactly like one law | phantom.txt |
| survey, burial, return | where evidence goes with time | survey.csv, calendar.csv, return.csv |
| horizon, historian, rock | how much can be known, and at what cost | horizon_*, historian_*, rock_* |
| confound | cost of not knowing the later laws | confound.csv |
| legacy, legacy_order, persist | does the past change the present's behaviour, through how long a word, and for how long | legacy.csv, legacy_order.csv, persist.csv |
| lifetime | how long the afterlife of a law lasts | lifetime.csv |
| density | how much of a fossil is only density | density.csv |
| hunt2d, specimen2d | the 2-D survey and the exhibits | hunt2d.csv, specimens2d.json |

## Traps we fell into
- **Matching short words is not identity.** At 9 cells, 96 false phantom relations looked perfect. Even after we knew that, proving one candidate per match instead of all of them cost us 568 phantoms. 56 pairs of pasts agree on every 10-cell word and still differ. Prove identity, or say "up to m cells".
- **Overflow looks like discovery.** Our first horizon table showed knowledge *increasing* with burial. Check the data-processing inequality in every pipeline.
- **"Fossil changes behaviour" needs three controls:** coin flips, coin flips at the fossil's density, and a chain matching its 2-cell statistics. Most effects die at the second or third. For slow changes add a density control as well: law 184 fooled us.
- **A finite ring is not a universe.** Two of our showpieces reverse on an infinite row, after a time that grows exponentially with the first reign. Ask for the lifetime before writing "for ever".
- **Ten points are not a law.** We called a cost geometric from four points and a lifetime linear from ten. Both were wrong. Extend the range before naming the curve.
- **Creation is a parameter.** It replaced noise as the place where the investigator's choice can hide. Vary it (`experiments/creation.py`).
- **Captions are claims.** We first labelled 2-D exhibits by guess and several were wrong. Labels are now computed from measurements.

## Open problems, roughly by how much we want the answer
1. **Dictionaries.** T7 explains one pair of twin families by an invertible rewriting of beginnings. The census found 383,808 coincidental phantoms. How many have a dictionary of this kind? Is there always one? A general theory would say when two laws are the same law in different words.
2. **Protectors.** T8 settles law 78. Laws 79 and 93 also double but live about 1.25 times longer (front density perhaps 7/32): prove it. After laws 58 and 114 the half-life starts near 4s and then speeds up; from s = 40 it seems to double every 11 to 13 steps. What is its form? Which other laws have protectors?
3. **Phantoms in general.** For a random pair of maps in a larger family (4 neighbours, 3 states), does the phantom rate fall to zero, and how fast? Our 7.1% is one family and one-step reigns only.
4. **Longer reigns.** We enumerated reigns of one step (a few experiments go to 4). Everything about the phantom rate for long reigns is unknown.
5. **The rock law.** The cost of naming the oldest law grows roughly as K^4 up to K = 8. Why four? Does it stay a power law? (If the number of possible worlds keeps growing exponentially, an exponential must probably win in the end.)
6. **When does evidence come back into focus?** Unbordered markers and additive laws do so at powers of two. Is there a law outside both classes with exact recurrence? Rule 120 loses correlation with its past steadily; prove that it never regains it.
7. **Fossils that grow.** Rules 14, 43 and 142 amplify a past difference beyond its density. Why these three?
8. **A theory of ignition.** In 2-D, why do some extinct laws leave nuclei on which another law ignites? Can the critical nucleus be computed from the two rule tables?

## Running another blind trial
`blind/seal.py` draws the truth from the operating system's entropy, encrypts it with the passphrase in `SEAL`, and writes the SHA-256 commitment and the public snapshots. Give investigators only `specimens.json` and `handbook.txt`,
freeze their answers, then run `blind/score.py`. For the finished trial the passphrase is now public so that you can check the commitment:

```bash
SEAL=pangolin-orrery-7731-basalt python3 blind/score.py
```

Weak points of our protocol, worth fixing: both investigators were the same kind of AI as the principal investigator; blinding relied on instructions and file separation, not on a separate machine; 26 specimens is few.
`blind/workings/` holds the investigators' own scripts, unedited (paths inside them point to a machine that no longer exists).

## Changing the museum
Edit `museum/*.js`. Each room is one object with `html()` and `init()`, and every sentence is a pair `t(English, Japanese)`. Numbers come from `museum/data.js`, written by `experiments/analyse.py`: do not type results by hand.
`python3 museum/build.py` makes the single file. If you add characters that the bundled fonts lack, set `FONT_DIR` to a folder with the original TTF files (Kaisei Tokumin 800, Zen Kaku Gothic New 400 and 700; both SIL OFL, licences in `museum/fonts/`).
`node tests/museum_engine_test.js` checks the browser engine against the C++ engine; `node tests/visit.js shots 1360` walks every room in both languages (needs Playwright).
