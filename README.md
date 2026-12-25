# The Museum of Extinct Laws / 絶滅法則博物館

*Can a law of nature leave a fossil? Could someone living later work out a law that no longer exists?*

**To visit:** open [`museum/museum.html`](museum/museum.html) in a browser. It is one file, works offline, and speaks English and Japanese.

**見学するには:** [`museum/museum.html`](museum/museum.html) をブラウザで開いてください。ファイルは一つだけで、ネット接続は不要です。右上のボタンで日本語と英語を切り替えられます。

## What this is
A computational research project and the museum that shows its results. Universes here are rows of cells with one deterministic law at a time. A law reigns, dies, and is replaced. We ask what can still be known about it.
There is no noise anywhere, because an earlier version of the idea was rejected on the grounds that difficulty might only reflect the noise an investigator chose.

Three things worth the visit:
- **7.1% of the pasts we enumerated are perfectly explained by a simpler law that never existed.** A third of these are pure coincidence, yet the two pasts give every pattern, of every length, the same probability. (Twins and Phantoms)
- **An afterlife that doubles.** Law 40 soon dies, except on ground prepared by one of six other laws. After four of them, every further step of the dead law's reign doubles the time law 40 survives. (The Ember Room)
- **The past is not forbidden, only expensive.** Seeing twice as deep takes roughly 13 to 20 times the rock. (The Shaft)

## これは何か
計算機の中の宇宙を使った研究と、その結果を展示する博物館です。宇宙は一列のセルで、決定論的な法則がひとつずつ治めます。法則は死に、別の法則に替わります。死んだ法則について、何を知ることができるかを調べました。
雑音は一切使いません。「難しさは、研究者が選んだ雑音を映しているだけではないか」という理由で、この着想が一度却下されたためです。展示はすべて実際の計算結果で、観測・数学的結果・仮説・館の創作を札で区別しています。

## Reading order
| | |
|---|---|
| [`docs/FINDINGS.md`](docs/FINDINGS.md) | every question of the commission, answered with evidence labels |
| [`docs/THEOREMS.md`](docs/THEOREMS.md) | proofs and attributions |
| [`review/`](review) | two referees, and the sceptic who rebuilt most of the one-dimensional experiments |
| [`journal/JOURNAL.md`](journal/JOURNAL.md) | what happened in order, with failures and changes of mind |
| [`docs/FOR_FUTURE_RESEARCHERS.md`](docs/FOR_FUTURE_RESEARCHERS.md) | engine guide, traps, open problems, how to run another blind trial |
| [`blind/`](blind) | sealed trial: specimens, commitment, frozen answers, scoring |

## Reproduce
Needs g++ (C++17, OpenMP), Python 3 with numpy and pandas, and Node for the tests.

```bash
make -C engine && engine/bin/selftest
```

```bash
experiments/run_all.sh
```

```bash
node tests/museum_engine_test.js
```

The first takes seconds, the second about 4 minutes on four cores (T=4). Every random choice has a fixed seed, except the sealed truth of the blind trial, which came from the operating system's entropy.

## Integrity
The investigators in the blind trial saw only the present-day snapshots and a handbook. The truth was encrypted and committed by hash beforehand. The reviewers were separate AI agents of the same family as the principal investigator, which limits their independence. No human has yet checked the mathematics.

Fonts: Kaisei Tokumin and Zen Kaku Gothic New, SIL Open Font License (texts in `museum/fonts/`).
