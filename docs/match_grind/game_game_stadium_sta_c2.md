# game/game/stadium/sta_c2  (.text 100.00%, 88/88 functions matched)
Status: complete (Matching). objdiff's function view still marks four loadWarioPalace rows that touch palaceFirstNadoRing and palaceNadoRingCount, which symbols.txt lacks; report.json and sha1 are unaffected.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined chainChomp_initChains and palaceNado_reset copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
