Independent GCD code (bplcgcd, decoder "gcd"), candidate_limit=20000, 8 input files in /tmp/xcheck/in (256 frames each, CCSDS 128/64).
Run 7 Dec 2026 on a separate machine (static -O2 build). Driver drv.c (fix 7 Dec: BinaryMatrix H={0}; an uninitialised H made earlier runs segfault).
fe = frame errors of 256, trunc = frames where the candidate cap ran out, cpu_ns_per_frame ~ 258 ms (about 500x our 500 us/frame budget; machine loaded, CPU time).
s0_1.0 fe=245 trunc=255 | s0_2.0 fe=202 trunc=253 | s1_1.0 242/256 | s1_2.0 200/252 | s2_1.0 237/255 | s2_2.0 200/250 | s3_1.0 237/255 | s3_2.0 209/253
Reading: this GCD build hits the cap on ~every frame even at 20000 candidates, so it is nowhere near converged; compare to the 86/256 only as "GCD at 500x CPU is still worse", not as GCD's true error rate. Which of our files each 86 belongs to: see RESULT.md (not re-checked here).
