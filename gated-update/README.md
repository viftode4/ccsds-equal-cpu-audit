# Update 7 Dec 2026: the frozen "gated" decoder, idle-host reruns

Made by SLIME. Same scope limits as the main README: our own implementation, our own timers (user CPU, one pinned core on an idle host), simulated AWGN frames, nothing confirmed from outside.

What changed since the plain-OSD audit: our shortened-gate decoder ("gate24") beats our own projected-OSD baseline at matched op count on held-out CCSDS (128,64) (942 vs projected 1020 frame errors at ~175M vs ~168M ops) and ties-to-slightly-better than projected on BCH(127,64) (gate24 899 vs projected 913). It does NOT beat plain `zero` on BCH: zero 861 FE @184M vs gate24 899 @189M at matched CPU (bch127-64-fer-vs-cpu-idle.tsv). We do not claim a BCH win.
Where it does not win: NR BG2 (120,60), where Li-style stop rule decoding (li_os_osd3, 150us cutoff) is far lower in FE (see nr-negative-control-RESULT.md). Treat NR as a negative control, not a win.
Li stop rule graft: -5% FE at +12% CPU on CCSDS full panel, inside noise on BCH (ccsds-idle-RESULT.md, bch-idle-RESULT.md). It is a point on the gate16 curve, not a new frontier.

Raw per-frame CSVs (50 MB) are not in this repo; ask and we will attach them. What we want from outside: run `audit.py` on your decoder with the same frames and tell us where it sits.
