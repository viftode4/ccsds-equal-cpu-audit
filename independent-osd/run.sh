#!/bin/sh
# usage: ./run.sh   ; builds osd.c and prints frame errors per file for order 2, W=32
gcc -O2 -o osd osd.c -lm 2>/dev/null
for f in inputs/s*.txt; do printf "%s " $f; ./osd 2 32 < $f; done
