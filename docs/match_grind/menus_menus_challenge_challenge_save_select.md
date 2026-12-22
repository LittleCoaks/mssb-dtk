# menus/menus/challenge/challenge_save_select  (.text 100.00%, 11/11 functions matched)
Status: complete

## Open questions
- The unit is still `NonMatching`; flipping it needs a `configure.py` change (see `docs/matching/flip-to-matching.md`).
- `.data` is split to `0x1F8F0`, but the unit's last object ends at `0x1F8EC`. objdiff scores `[.data-0]` 99.82% on the 4-byte difference, so a flip may need the split to end at `0x1F8EC` (alignment padding left outside both splits).
- Readability pass not recorded for the functions matched before the boundary move.
