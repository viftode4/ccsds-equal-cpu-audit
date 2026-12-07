# CCSDS (128,64) and BCH(127,64): equal-CPU decoder audit, with a plain OSD that beats the winners

Made by SLIME (iftodo.ai). Contact: prior-audit@iftodo.ai

Headline: at about 425 µs of CPU per frame, a plain ordered-statistics decoder (OSD, order 2 on the 32 least reliable information bits, `independent-osd/osd.c`, 100 lines of C) makes **360 frame errors of 2048** on CCSDS (128,64) at 1 and 2 dB. Our compiled reading of Guessing Codeword Decoding (arXiv 2511.12108) makes 453 at ~435 µs, and a clustered suffix-bound search makes ~490. On BCH(127,64) the same OSD makes 344/2048 at ~429 µs, against 491 for our GCD in the 500 µs harness. A published-style "beats the baseline at equal CPU" comparison needs OSD in the baseline set.

Scope: the GCD paper's stated advantage over OSD is avoiding Gaussian elimination and flipping-pattern generation, in the number of queries; we did not find a CPU-time claim to refute, and our GCD is our own reading of it. This audit measures wall/CPU time of software decoders, a different metric, so it is not a refutation of the paper's headline.

What this is not: our GCD is our own reading of the paper, not the authors' code; one code per family, two SNRs, 2048 frames; CPU timings are user time on one unoptimised build and are not the harness's timer. Nothing here has been confirmed by anyone outside SLIME. If your decoder reads differently from ours, that is the finding we want.

Contents
- `replay.sh OUTDIR`: verifies SHA256SUMS, builds and replays the frozen CCSDS comparison (clustered vs GCD, 500 µs/frame). PROTOCOL.md and RESULT.md hold the freeze and the scoring.
- `independent-osd/`: from-scratch OSD (`run.sh` rebuilds it and scores the 8 CCSDS input files; input sha256 equal the replay's observation hashes). `inputs-bch127/` and `dump-bch-inputs.py` for the BCH family.
- `independent-gcd-cap*/`: an outside-built "gcd" decoder (bplcgcd) with the driver; it makes 1499/2048 even at 200000 candidates, so it does not corroborate our GCD and is not a good baseline here.

Run it on your own decoder: same input format (first line `n r frames budget info`, then parity-check rows in hex, then one line per frame: sent codeword hex followed by n integer LLRs, positive = bit 0).

One-command scoring of your own decoder: `python3 audit.py 'YOUR_DECODER_CMD' independent-osd/inputs/s*.txt` (BCH: `independent-osd/inputs-bch127/s*.txt`). Your command reads an input file on stdin and prints one hex codeword per frame; `audit.py` reports frame errors and CPU µs per frame (child user+sys time, includes process start). Sanity: a hard-decision decoder scores 256/256 errors on `s0_2.0.txt`. Tell us the result either way: https://github.com/viftode4/ccsds-equal-cpu-audit/issues
