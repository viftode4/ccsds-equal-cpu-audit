#!/bin/bash
# usage: ./replay.sh OUTDIR   (needs g++ >=9, python3, numpy if reach_eval asks)
set -e; cd "$(dirname "$0")"; OUT=${1:?outdir}; mkdir -p "$OUT"
sha256sum -c SHA256SUMS
g++ -std=c++17 -O3 -march=native -Wall -Wextra -Werror reach.cpp -o "$OUT/reach"
python3 reach_eval.py "$OUT/reach" --matrix ccsds-128-64.json --streams streams.json \
  --snr 1.0 2.0 --frames 256 --budget-ns 500000 --raw "$OUT/frames.jsonl"
