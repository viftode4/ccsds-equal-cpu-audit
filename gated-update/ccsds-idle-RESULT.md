# CCSDS (128,64) idle rerun, vlad-kit pinned core, 2 runs/arm, 8192 frames, 7 Dec 09:40. an.py raw/PANEL-base1.csv,..2 raw/PANEL-li1.csv,..2
FULL panel: gate24 623/621 FE @227-233M | Li 592/594 @259-260M (+12% CPU) | gate16 599/599 @350-357M | projected 928 @175-180M.
  paired gate24 vs Li: only-gate24-fails 33-35, only-Li-fails 4-6 (run-to-run: gate24 6/4, Li 1/3). Clear, outside noise: Li -5% FE.
  Li ~ gate16 quality at 27% less CPU.
MATCHED panel: gate24 641/625 @216M | Li 601/627 @239-248M (+11-15%) | gate16 645/633 @318M. Paired 36-50 vs 10-38; Li runs differ by 12/38: noisy, Li gain ~0-6%.
Read: on CCSDS Li's gain is real on the full panel, small/uncertain on matched (timing cutoffs). Not the -20..-40% predicted; a ~5% FE at +12% CPU, a point on the gate16 curve, not a new frontier.

Idle-host per-frame CPU tail (us, 2 runs pooled, 16384 frames/arm; mean/p99/p99.9):
CCSDS full: projected 22/60/77 | gate24 28/72/86 | Li 32/75/91 | gate16 43/83/105.  CCSDS matched: proj 21/60/78 | gate24 26/62/77 | Li 30/62/78 | gate16 39/64/85.
BCH full: proj 24/64/81 | gate24 30/74/94 | Li 33/78/97 | gate16 44/85/110.  BCH matched: proj 22/59/72 | gate24 27/60/72 | Li 31/60/75 | gate16 39/62/75.
Li tail is ~3-4us above gate24 at p99 (full) and equal at matched: bounded by the cutoff. Max outliers (245-1083us) are single-frame scheduler hiccups, in every arm type.
