#!/usr/bin/env bash
# Regenerates every table in data/. Took 3.5 minutes with T=4 on 4 cores. Independent jobs run side by side.
set -euo pipefail
cd "$(dirname "$0")/.."; make -s -j4 -C engine; B=engine/bin; D=data; export OMP_NUM_THREADS=${T:-2}
$B/selftest | tee $D/selftest.txt
$B/census 4 10 $D/census.csv 2>/dev/null &
( for st in "1 0" "2 0" "3 0" "1 1" "2 1" "1 2" "2 2" "3 1" "1 3"; do set -- $st; $B/twins $1 $2 10 $D/twins_s$1_t$2.csv; done ) 2> $D/twins_log.txt & wait
$B/phantom $D/phantom_examples.csv > $D/phantom.txt 2>/dev/null; $B/return > $D/return.csv
$B/survey 0 1 > $D/survey.csv & $B/survey 0 1 30 45 106 90 150 180 184 22 110 62 > $D/calendar.csv & wait
$B/horizon 0 60 > $D/horizon_all.csv & $B/horizon 1 60 > $D/horizon_gentle.csv & wait
$B/historian 1 1 120 > $D/historian_s1.csv & $B/historian 2 1 100 > $D/historian_s2.csv & wait
$B/legacy 600 > $D/legacy.csv & $B/confound 12 > $D/confound.csv & wait
$B/rock 10 4 16 > $D/rock_pool16.csv & $B/rock 10 6 8 > $D/rock_pool8.csv & python3 experiments/creation.py $D/creation.json & wait
$B/rock 12 8 4 > $D/rock_pool4.csv && python3 experiments/rock_fit.py
$B/legacy_order 300 64 > $D/legacy_order.csv & $B/density > $D/density.csv & $B/lifetime 4096 3 > $D/lifetime.csv & wait
python3 -c "import pandas as pd;l=pd.read_csv('$D/legacy_order.csv');l[(l.d_fossil-l.d2).abs()>.05][['A','B']].to_csv('$D/persist_pairs.csv',index=False,header=False)"
$B/persist 20000 128 < $D/persist_pairs.csv > $D/persist.csv
$B/hunt2d 10000 1000000 > $D/hunt2d.csv
python3 experiments/curate.py $D/hunt2d.csv | $B/specimen2d > $D/specimens2d.json
python3 experiments/dictionary.py > $D/dictionary.txt & python3 experiments/calendar_theory.py > $D/calendar_theory.txt & python3 experiments/blank_stone.py & wait
if [ -n "${SEAL:-}" ]; then python3 blind/score.py; fi   # the passphrase is in docs/FOR_FUTURE_RESEARCHERS.md
python3 experiments/analyse.py
