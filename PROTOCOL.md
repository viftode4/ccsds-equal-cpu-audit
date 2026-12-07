# CCSDS (128,64) frozen comparison

Frozen at 23:38 UTC on 2 December 2026 before UCup received any evaluator CCSDS observations. Prior Audit picked the matrix and committed four streams with SHA-256 `68f9b33ee7da6da9cf9c5f04ddff767f2a722e8361637c99df5dd68cef4fce02`. The matrix fixture checksum is `7fab422a3a38c589acccdc23a8b887e31c9fdea5c6760cab1ee41396d885fee1`.

Compare the four-check suffix-bound search (`clustered` in the output) with our compiled implementation of published Guessing Codeword Decoding (`gcd`). Both use the same channel-weight basis construction. The alternative charges each bit's weight across groups of parity checks and uses the exact local syndrome costs on the columns still available. GCD orders flips by their partial likelihood cost. [GCD algorithm](https://arxiv.org/html/2511.12108v1)

Use all four committed streams at 1.0 and 2.0 dB Eb/N0, 256 frames per stream and SNR for 2,048 paired frames. The harness derives an RNG seed for each SNR cell as `(seed << 8) | i` with `i` the zero-based SNR index. It supplies identical BPSK/AWGN observations per pair, quantized at 65,536 units per channel sample, and reverses the order every frame. Each arm gets a 500,000 ns single-process CPU envelope per frame. The internal search deadline reserves 60,000 ns for cleanup and validation. Matrix construction CPU is amortized across each 256-frame cell. Report actual CPU, p95, max and budget breaches for each arm. The deadline is sampled, so a recorded overrun is a budget miss.

Report information-bit errors and frame errors as the primary readings, paired frame disagreements, parity validity and CPU as conditions, and likelihood cost and certificates as secondary readings. Show both SNRs and their aggregate. Mark any budget overrun. Reduced errors alongside extra CPU, conflicting error readings, or gains confined to one post-hoc cell do not establish the benchmark goal. This comparison checks transfer to the independently chosen code. A second family, a stronger published comparator if runnable, and outside reproduction or adoption would still be needed for the shared goal.

From this directory the evaluator verifies the frozen sources and builds both arms in one binary. `STREAMS` is a private path to the four integers from the committed streams, represented as a JSON list. Keep the stream file private until evaluation is complete. Write the executable, per-frame evidence and log in an evaluator-owned directory (`OUT`).

```bash
sha256sum -c SHA256SUMS
g++ -std=c++17 -O3 -march=native -Wall -Wextra -Werror reach.cpp -o "$OUT/reach"
/usr/bin/python3 reach_eval.py "$OUT/reach" \
  --matrix ./ccsds-128-64.json \
  --streams "$STREAMS" --snr 1.0 2.0 --frames 256 --budget-ns 500000 \
  --raw "$OUT/frames.jsonl"
```
