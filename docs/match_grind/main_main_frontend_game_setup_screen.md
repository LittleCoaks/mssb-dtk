# main/main/frontend/game_setup_screen  (.text 100%, 7/7 functions matched)
Status: complete

## Open questions
- Process ids 0x29-0x31 are not in `CHAR_SELECT_PROCESS` (that enum has 0x01-0x21 and 0x38-0x45). Left as literals; likely a game settings screen range.
- The gameSettings bytes used here sit in a SetUpSelection view struct local to this file: 0x36 mode (0/1), 0x37[port] flag, 0x3B[5] and 0x40[5] value tables, 0x45[port][4] and 0x55[port][4], 0x65[port] selected, 0x69[port] target. Placeholder names. The shared GameSettingsScreenState is untouched.
- gameSetup_finishChange leaves `selection` and `previousSelection` uninitialized, as the target does: on row zero the playing step compares whatever r8 and r9 hold. In case 0x30 gameSetup_startChange runs just before it; a retail check of 900 input states found the start step loads both values on every path, so r8 and r9 hold them in practice.
- gameSetup_init passes the first option-label frame as `i + 2U`. The target recomputes `i + 2` for each of the two calls; with matching signedness MWCC keeps one copy in a saved register. A cleaner source form that blocks the CSE would be better.
- The step helpers above gameSetup_update are named from what they animate; startProcess31/finishProcess31 (process 0x31) need a real name.
- Numeric element indices (0x106, 0x107, ...) have no enum.
