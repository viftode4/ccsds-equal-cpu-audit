# ablate-bch idle rerun (vlad-kit, 2 runs each, 8192 frames)  7 Dec 08:40
Files: raw/base*/li* (set 1), raw/fbase*/fli* (set 2); `python3 an.py raw/base1.csv,raw/base2.csv raw/li1.csv,raw/li2.csv`.
Set 1: gate24 641/642 FE @222M ops; Li 647/635 @250M (+13% CPU); gate16 648/651 @320M.
  paired gate24 vs Li: only-gate24-fails 31-34, only-Li-fails 24-39. Run-to-run noise of the SAME decoder: 16/17 and 36/24. => Li vs gate24 is inside noise, and costs 13% more.
Set 2: gate24 635/629 @242M; Li 618/611 @271M (+12% CPU); gate16 619/621 @362M.
  paired: only-gate24-fails 21-26, only-Li-fails 2-10; run-to-run 8/2 and 9/2. => Li ~ -3% FE for +12% CPU; about equal to gate16 at 25% less CPU.
Read: Li is not a clear win over gate24 on BCH; set 2 favours it mildly (not noise-level there), set 1 doesn't. Run-to-run FE swing (timing-gated) is up to ~±10, so judge only paired counts across both runs.
