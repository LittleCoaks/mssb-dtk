# main/C3/actor/act  (.text 100.00%, 30/30 functions matched)
Status: complete

## Open questions
- `void*` parameters of actorBoneRelated (all three) and fn_800B2DD0 (the second) come from code generation; the original parameter types are unknown.
- fn_800B2DD0 uses `parentMtx` without setting it when the bone has no parent or does not inherit. The target does the same.
- fn_800B3C04 is declared locally as `s32 (s32, void*, Mtx)` in src/menus/challenge/rep_08E8.c and `int (int, void*, Mtx)` in src/debug/character_viewer.c; the definition takes `s32` and returns `int`.
- Enum-shaped values with no enum: the `sBone.unk134` flags (0x3 weight curve, 0x4/0x8/0x10 copy translation x/y/z, 0x20 enables the copy), `Actor.unk98` bits 0x24, the 0xFFFF "no file" value of `geoFileID` and `skinFileID`, and the 0/2/3 result of fn_800B3C04.
