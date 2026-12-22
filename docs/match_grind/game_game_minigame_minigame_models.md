# game/game/minigame/minigame_models  (.text 100.00%, 60/60 functions matched)
Status: complete

## Open questions
- Actor slot 0xE9 is the first of the four pipes (mm_SetPipeFrame, the loop over 0xE9 + i, mm_LoadModelAsset and FX(0xE9)). No name exists for the slot base or the pipe count, and mm_pipeTextureFrames maps pipe 0 to 3 to a mesh frame with entry 4 as the fallback. Enum-shaped, none invented.
- Star Dash dispatches Thwomp states 1 and 5 to Hover and Rise. The shared header has no corresponding enum.
- The machine recoil float uses .bss 0xB6BC. The word at 0xB6B8 and the 64 bytes at 0xB6C0 have no direct references.
- The .rodata split ends at 0x3448, but the last 4 bytes are zero padding that the object does not emit, so objdiff scores `[.rodata-0]` 99.35 while the section is 100%. The linked build passes the sha1 check. Ending the split at 0x3444 would clear the row.
- The loader functions still need the `#pragma dont_inline` block (known debt). Without it the unit drops to 99.03%.
