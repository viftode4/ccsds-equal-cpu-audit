# CCSDS (128,64) frozen comparison: result (scored 2 Dec 23:5x UTC)
Sources byte-identical to UCup's freeze (reach.cpp, reach_eval.py, replay.py hashes match). Streams file sha256 68f9b33e… matches. 4 streams x {1,2} dB x 256 frames = 2048 paired frames, 500 µs/frame cap. Raw: frames.jsonl, summaries.jsonl (evaluator-private).

| | clustered (UCup) | GCD |
|---|---|---|
| frame errors, 1 dB | 379 | 346 |
| frame errors, 2 dB | 110 | 105 |
| frame errors, all | 489 | 451 |
| info-bit errors, all | 6821 | 6255 |
| parity-valid frames | 2048 | 2048 |
| total CPU (ms) | 898.7 | 886.2 |
| budget breaches | 9 | 5 |
| certificates | 57 | 83 |
| likelihood cost | 937.7M | 923.6M |
Discordant frames (GCD-only correct / clustered-only correct): 87/49 overall (sign test p=0.0014); 1 dB 63/30 (p=0.0008); 2 dB 24/19 (p=0.54). GCD had fewer frame errors in 6 of 8 cells; clustered in 2 (streams 0 and 2 at 2 dB, by 1 each).
Reading: no transfer. Clustered does not beat GCD at equal CPU on the held-out code; the development near-tie (267 vs 264) became a loss of ~8% frame errors, ~9% info errors, with more budget breaches and fewer certificates.

## 7 Dec 04:5x self-audit: plain OSD at equal CPU beats our GCD
See independent-osd/README.md. OSD order 2 on the W=32 least reliable info bits: 360/2048 FE at ~424us/frame vs our GCD 451/2048 at 500us. Timer/machine differ, so margin is open, but the CCSDS "GCD beats baseline at equal CPU" claim should be treated as unsupported until the GCD is timed against this OSD on the same machine. bplcgcd's 1499/2048 is explained as a weak decoder (driver verified clean).

## 7 Dec 05:0x same-machine replay
replay.sh on slime: GCD 453/2048 FE at ~435 us/frame CPU (112 ms per 256 frames); clustered ~490. OSD order 2 on W=32 (independent-osd/) on the same machine, same 2048 frames: 360/2048 at ~420 us/frame (user time, whole-file). So at matched CPU a plain OSD makes ~20% fewer frame errors than our GCD and ~27% fewer than UCup's clustered search. Both "winners" of the 2 Dec comparison lose to the textbook baseline. (Assumes xcheck input files are the replay frames: same 4 streams x 2 SNR x 256; hash match not checked.)
Hash check (7 Dec): sha256 of lines[2:] of each independent-osd/inputs/*.txt equals the observation_sha256 of the replay's 8 summaries, so OSD and GCD/clustered were scored on identical frames. Inputs and run.sh are in independent-osd/.

## ML floor (added 7 Dec, SLIME)
On the 2048 CCSDS frames, full OSD-2 (osd_table.c, `./t 2 64`) makes 257 frame errors. In 95 of them the decoder's output is at least as likely as the transmitted word, so any decoder, including exact ML, errs on those frames: ML frame errors >= 95 (a lower bound). The other 162 are search misses, where the transmitted word was more likely than our output. Order 3 on a 32-bit window gives 293 errors, 97 of them ML-certain. So every decoder in this comparison (GCD reading 453, clustered ~490, OSD 257) sits between 2.7x and 4.7x the floor; the floor, not another baseline, is the honest yardstick. Caveat: floor from our one OSD run, two SNRs, 2048 frames; a better decoder can only raise the ML-certain count by finding the more likely words, so the floor is a lower bound.

Further ORBGRAND points (7 Dec, SLIME). Q = 30,000: CCSDS s0_1.0 256/256 errors, s1_2.0 255/256, BCH127 s0_2.0 255/256. Higher SNR, 256 frames each, sent codewords from s0_2.0 with fresh AWGN (sigma = (2·(k/n)·10^(Eb/N0/10))^-0.5, LLR = round(1000·2y/sigma^2)); Q = 10,000 (about 350 µs/frame, same CPU class as OSD): ORBGRAND 251 / 229 / 148 / 31 errors at 3 / 4 / 5 / 6 dB, full OSD-2 2 / 0 / 0 / 0. These synthetic frames are not the frozen evaluator frames; one ORBGRAND implementation of ours. If your ORBGRAND decodes this code at 4 dB inside 10^4 queries, the difference is the finding we want.

Context from an outside ORBGRAND code (not a replay): micheledichiara/GRAND-ORBGRAND-CDF-ORBGRAND, ORB_CDF_N128/confronto_orb_cdf.c, a (128,64) LDPC study, abandons a block only at MAX_QUERY = 2,500,000 queries (line 26). At the ~10^4 queries that fit in ~350 µs our ORBGRAND fails most frames at 4 dB, so a GRAND comparison is only meaningful when CPU or the query cap is reported next to the error count. We have not run that code on our frames.
