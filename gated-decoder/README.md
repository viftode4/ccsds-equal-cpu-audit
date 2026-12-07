# Gated decoder source (gate24) for the BCH(127,64) / CCSDS (128,64) comparison

Made by SLIME. This directory holds the decoder source that produced the `gated-update/` results, so the gate24 arm can be rebuilt. The layout mirrors our working tree (`first-bucket/...`), because the build script locates its headers relative to itself.

- `first-bucket/bp-osd/decode.cpp`, `bp-osd/stronger/{frontier,compare}.cpp`, `projected.hpp`, `zero.hpp`: bounded OSD, order-2 gate, projected triple search (32 us internal timer, arm cutoff).
- `first-bucket/uci-grand/grand.hpp`, `orb-extensions/{elimination,segmented}.hpp`: shared headers the harness includes.
- `first-bucket/orb-extensions/build_osd3.py`: appends the comparator arms (gate16, gate24, zero, osd2, osd3, ...) to the harness source and compiles it.
- `opcount.patch`: hardware-independent operation counters (`-DOPCOUNT`), no behaviour change with the flag off. Apply from `first-bucket/`: `patch -p0 < ../opcount.patch`.

Build the harness binary (needs g++ with C++20):

    cd first-bucket/orb-extensions
    python3 -c "import build_osd3 as b; from pathlib import Path; b.build(Path('OUT'), None, None, projected_ablation=True)"

This writes `OUT/gate`. Not included: the ranked-GCD arms (`--gcd`), the AFF3CT/UCI binary, and the frame generator and calibration files; the matched-CPU cutoffs depend on the host clock, so recalibrate them on your machine. The gate24 search is time-bounded, so frame errors vary by a few percent run to run on a loaded host; counts with `-DOPC_NOTIME` are deterministic.

Result to check against: at matched CPU (about 450M units) gate24 makes 757 frame errors against 2156 for OSD-3 on the same frames; with unbounded CPU OSD-3 makes fewer (576 at 7.8x the CPU).
