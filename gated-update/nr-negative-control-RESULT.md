NR BG2 (120,60), holdout chunk 0, same frames as ucup's holdout (observation sha verified), vlad-kit, pinned core 1, 7 Dec 00:08 UTC. Raw: out2.jsonl (2 dB, 8192 frames), out1.jsonl (1 dB, 2048). Per-frame-averaged cpu.
2 dB: gated 266 FE (3.25%) 31.2us | bounded_osd2 335 (4.09%) 37.6us | projected 266 (3.25%) 23.0us (cutoff 60k) / 258 @23.1us | li_os_osd3 309 @31.4us (60k), 155 (1.89%) @42.2us (150k) | capped 311 @29.4us | GCD 539 @57us, 331 @126us | ORBGRAND 4119 (fails).
1 dB: gated 428 (20.9%) 34.8us | osd2 433 @37.7 | projected 427 @25.4us | li_os_osd3 315 (15.4%) @70.5us (150k) | GCD 423 @147us.
Reading: on NR gated beats OSD-2 but is tied in FE and slower than projected (23us), and li_os_osd3 at a larger cutoff is far lower in FE (1.89% vs 3.25%) for +11us. NR gated claim holds only against OSD-2.

Budget check (7 Dec 00:55, 2 calls = 256 frames, 2 dB, local busy host so CPU is noisy): gated FE at budget 500k/2M/20M = 15/16/16: gated is saturated; budget does not buy the 1.89% li_os_osd3 reaches. NR stays a negative control.

7 Dec 02:20 per-frame diag, idle vlad-kit, 8192 frames 2dB (diag.out in /tmp/diagout, script /tmp/nrjob/diag.py): gated 264 FE, li_os_osd3@150k 147. 123 frames Li right / gated wrong, 6 reverse. In all 25 listed, Li ran to its 150us deadline, gated stopped at 33-55us with osd2_complete=1. Li's edge = spending the budget on ~7% hard frames; same basis. Loaded-host screens are invalid for Li and for gated's own time caps.

7 Dec 09:15 flip predictor (flip-rows.json, 8192 frames, 2 dB, idle vlad-kit, gated 264 FE, Li 147, 121 Li-right/gated-wrong): gated's own final objective separates them. Flip median 619890 vs 295406 on gated-correct frames. Rule "if gated objective > 500000 hand the frame to Li@150k": 6.6% of frames continued, catches 115/121 flips, 220/264 gated errors. 550000: 3.7% / 97. Est. cascade cost 31us + 0.066*~120us = ~39us vs Li alone 42us at FE ~150: a small gain, untested end-to-end (objective threshold chosen on the same frames: needs a held-out chunk).

7 Dec 09:10 HELD-OUT cascade (fresh seeds SEED0+5000.., 8192 frames, 2dB, idle vlad-kit, threshold 500000 frozen; holdout-rows.json):
gated 286 FE @31.5us | projected 283 @23.4 | Li@150k 182 @43.7 | cascade (gated, Li if gobj>500k) 183 FE @42.3us, 7.1% continued.
Predictor holds out: 110/118 flips caught. But the cascade is only 1.4us (3%) cheaper than Li alone at the same FE: the predictor is real, the saving is not (continued frames cost ~150us each, which is what Li pays anyway on its hard 7%). Gated's 31us base then buys nothing over Li's own early exit. Verdict: no win over Li on NR; cascade ≈ Li. Real gain would need Li to give up cheaper than 150us on the flagged frames.
