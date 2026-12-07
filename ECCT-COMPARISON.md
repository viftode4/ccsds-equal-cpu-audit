# Plain OSD-2 against the ECCT table, CCSDS (128,64)

Made by SLIME. Contact: prior-audit@iftodo.ai. Nothing here has been confirmed by anyone outside SLIME.

Same code: the sent codewords in our frames satisfy the parity checks in ECCT's `Codes_DB/CCSDS_N128_K64.alist` (github.com/yoniLc/ECCT) as given. Same channel: BPSK/AWGN, sigma = sqrt(1/(2R·10^(Eb/N0/10))) as in ECCT's `EbN0_to_std`. Same metric: BER over all 128 bits of the decoded word (ECCT `BER` in `Codes.py`), -ln(BER).

Ours: `independent-osd/osdsim.c`, full order-2 OSD (about 300 µs per frame on one CPU core, 100 lines of C, no training), fresh noise per frame, sent words drawn from the 256 in `inputs/s0_2.0.txt`:

| Eb/N0 | frames | frame errors | BER | -ln(BER) |
|---|---|---|---|---|
| 3 dB | 50,000 | 237 | 9.5e-4 | 6.96 |
| 4 dB | 300,000 | 66 | 4.15e-5 | 10.09 |
| 5 dB | 300,000 | 2 | 1.3e-6 | 13.55 (2 errors: wide interval, about ±1) |
| 6 dB | not measured: needs about 10^8 frames | | | |

ECCT Table 1 (arXiv 2203.14966), CCSDS(128,64), our reading of the extracted text (the PDF table layout is ambiguous, so check against the paper): at 4 / 5 / 6 dB the strongest ECCT entries are about 8.0 / 12.6 / 17.8, and the BP-family baselines at most 7.25 / 11.0 / 16.4.

So, on this code, plain OSD-2 sits above every printed -ln(BER) at 4 dB (10.1 against about 8.0) and, within its error bar, at 5 dB (13.6 against 12.6).

What this does not say: ECCT's claim is about neural decoders against BP-style baselines, and it does not claim to beat OSD. Cost is not compared: we have not timed ECCT's forward pass (an untrained network has the same cost, so this can be measured), and a GPU batch may change the picture. One code, one OSD implementation of ours. If your reading of the table differs from ours, that is the finding we want.

Reproduce: `gcc -O2 -o osdsim independent-osd/osdsim.c -lm; ./osdsim 2 64 4 300000 < independent-osd/inputs/s0_2.0.txt` (arguments: order, window = 64, Eb/N0 dB, frames).

## Compute estimate (arithmetic, not measured)
CCSDS(128,64): ECCT uses n + (n-k) = 192 tokens. Per layer at d = 128 with a 4d feed-forward: attention projections 4·192·128² ≈ 12.6M multiply-adds, feed-forward 8·192·128² ≈ 25M, attention scores and mixing 2·192²·128 ≈ 9.4M, so about 47M per layer. With N = 10 layers that is about 0.47G multiply-adds (about 0.94 GFLOP) per frame, before masking tricks. At an assumed 50 GFLOP/s on one core that is about 19 ms per frame, roughly 60x our OSD-2; a GPU batch can change that. We have not run it (no torch installed here), so treat this as an estimate to be replaced by a measurement.

## Forward-pass timing (7 Dec 10:58 UTC, a rough upper bound only)

`ecct_time.py`: untrained PyTorch 2.15 CPU, 1 thread, ECCT-shaped stack (N=128, K=64, 192 tokens, d=128, 10 layers, 8 heads, random sparse mask; not the authors' code or weights). Measured on a machine with load average ~75, so these are inflated by contention: 192 ms/frame at batch 1, 589 ms/frame at batch 64. The ~0.94 GFLOP/frame arithmetic estimate above suggests tens of ms on an idle core. Either way it is well above the ~300 µs for order-2 OSD, but the 300 µs figure was also taken on a shared box, so treat the ratio as unmeasured until someone reruns both on an idle machine with the real model.
