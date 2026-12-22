# main/main/effects/dust  (.text 100.00%, 4/4 functions matched)
Status: complete

## Open questions
- `spawnActorFlareBurst` has no prototype anywhere. It is declared locally as `(void*, f32)`, and its callers and arguments are unknown.
- The FootDustData fields phase, end, period and limit are named from how the frame is compared and reduced. The names are inferred.
- Left as literals: animation ids 0x12 and 0x48, node 4, and byte +0x25D.
- Not done: a symbols.txt split would make the .data row 100%. `defaultDustParamsData` goes from 0x170 to 0x50. Objects are added at 0x800FC770, 0x800FC77C, 0x800FC788 and 0x800FC794 (0xC each), and at 0x800FC7A0 (0xF0).
