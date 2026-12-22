# main/main/effects/ball_water  (.text 100.00%, 6/6 functions matched)
Status: complete

## Open questions
- Names kept as placeholders. fn_800639BC is the fielder's water splash (the standing, Toad and ordinary-step cases). `lbl_80108D30` is the small characters and `lbl_80108D3C` the same list again for the Toad foot height; `lbl_803CB8BC` is the large characters, `lbl_803CB8C8` the floating ones that never splash, `lbl_803CB8C4` a one-entry list holding CHAR_ID_NONE.
- List sizes: the loops use 5 entries of `lbl_803CB8BC` and 3 of `lbl_803CB8C8`, and the bytes after them are zero alignment. `lbl_803CB8C8` is still `[8]` in the source because symbols.txt and the .sdata split say so. With `[3]` here, symbols.txt sizes 0x5 and 0x3, and the .sdata split ending at 0x803CB8CB, every section is 100% and all four hashes pass.
- The foot nodes (0x23, 0x1F) and footFlags bits (4, 2) are named A and B: which is left and which is right is not established. scene_effects.c sets the same bits from nodes 0x22 and 0x1E.
- fn_80064534 (resets the mini-game records `g_MinigameRecords` from default tables) has no tie to this unit's code: no shared literal pool, and its tables are in the first .data block (0x800E869C-0x800E8AA8), not this unit's .data. Placement here is the default rule only (docs/splits.md, 2026-12-10); it may belong to its own unit or to minigame code.
- `MinigameRecords` is typedef'd both here and in src/game/minigame/minigame_framework.c; it belongs in include/game/minigame/minigame_framework.h.
