#!/bin/sh
for f in s0_1.0 s0_2.0 s1_1.0 s1_2.0 s2_1.0 s2_2.0 s3_1.0 s3_2.0; do
 ( ./drv_static 200000 < $f.txt | grep -v '^order' > r2_$f.txt ) &
done
wait
