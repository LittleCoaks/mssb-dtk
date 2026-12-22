# game/game/batting/at_bat_results  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- Enum-shaped values with no enum: infield-fly state 2 and the base numbers.
- `DETAILED_RESULT` follows Ghidra's atBatResult except where the code says otherwise: 0xA and 0xF are hits whose base is not settled (Ghidra: fielder's choice), and 0x14 is a force at another base with the batter safe at first (Ghidra: ground ball, out on the batter).
