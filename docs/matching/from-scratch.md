# From-scratch matching
Problems met when a stub, a function or a whole file is written from nothing, and the lever that fixed each one.

## Index
- Stub `void f(void)` but call sites pass args or use a result → read the signature from entry registers and call sites
- Same body already in the file or inlined elsewhere → write the small copy first, then paste it
- Header prototype disagrees with the real function → audit every caller, then fix the header
- Partial body scores low → decode the asm block by block and draft every branch first
- Caller's return type or callee visibility is wrong → declare the real return type and a visible prototype
- Two functions look alike → diff the target operands and branch targets before cloning
- Caller stuck low because a callee is still a stub → write callees first, leaves before callers
- Ghidra names and types do not fit → check .ghidra_cache and the real headers, then re-map
- Callee reads an argument the caller does not pass → pass the real argument list everywhere
- Many callers blocked by one hub → rank hubs by unblock yield, not caller count
- Scripted replace hits a second copy → make each edit single-site and anchored
- Callee not inlined because of a misnamed prototype → fix the prototype name
### Stub `void f(void)` but call sites pass args or use a result → read the signature from entry registers and call sites
Reads of r3 to r10 or f1 to f8 before any write are arguments. A first `cmpwi r3,0` or `mr rN,r3` is decisive. `li r3,<const>` before `blr` means an int return, and a value left in f1 at `blr` means f32. A `mr r3` before each call, with r3 unread after it, means one argument. A `!!x` before `blr` means BOOL. Adding an int return took one function from 86.90% to 100%. A missing caller does not confirm a signature, and some void stubs in the same family were correct.
seen: debug/debug/test_scenes, debug/debug/bat_sim, game/game/fielding/fielder, game/game/ball/ball_physics and 3 more

### Same body already in the file or inlined elsewhere → write the small copy first, then paste it
An equal-size neighbour that matches instruction for instruction can be pasted in one step: 0.62 to 99.29. A body that repeats an earlier one in the file hits 100% on the draft. Write an inlined helper as its own function first. Zero-caller copies done first turn the large functions into pastes. For a shared tail, copy the scoring sibling's expression forms, and check each branch polarity (`== 0` against `< 0`) against the target.
seen: game/game/stadium/sta_c2, menus/menus/main_menu/main_menu, menus/menus/character_select/character_select, game/game/batting/batter_ai and 4 more

### Header prototype disagrees with the real function → audit every caller, then fix the header
Check every caller before changing a header. `setSpriteZPreset` is void in two .c files and `(int mode)` in the header. Changing `(void)` to `(MenuScene* scene)` moved a draft from 79.93 to 93.50. Local prototypes worked when the header could not compile, such as a stdarg.h redeclaration or stale include/Unknown prototypes. In pitcher, local externs conflicted with the corrected header, so the header was fixed instead. When one function is declared with different parameters in several headers, the definition uses `void*` parameters.
seen: debug/debug/stadium_viewer/stadium_viewer, main/main/model/actor_util, main/main/graphics/sprt, game/game/pitching/pitcher and 2 more

### Partial body scores low → decode the asm block by block and draft every branch first
Score rises with branch coverage. `salBuildCommandList` went from 0.04% as a stub to 16.04% with the top-level flow, then to 23.86% with every branch drafted. A block-by-block decode of the asm scored 42 to 68%, and approximate drafts scored 8 to 34%. For a large body, run a dedicated decode pass before the writer.
seen: main/Musyx/hw_dspctrl, main/Musyx/synthmacros, main/main/effects/particle_effects, main/main/graphics/sprt and 1 more

### Caller's return type or callee visibility is wrong → declare the real return type and a visible prototype
A callee with no prototype is read as int. An int-to-float sequence (`xoris`, `lis`, `lfd`, `fsubs`) right after a call means this. A callee defined later in the file is invisible, so add a file-scope forward declaration. An epilogue that sets r3 to 0 or 1 on some paths means the function returns a value, and MWCC emits those `li r3` only for a returning function. Read the callers' extern declarations before choosing int or void.
seen: main/main/model/model, main/main/ui/match_transition, menus/menus/character_select/character_select, game/game/fielding/fielder

### Two functions look alike → diff the target operands and branch targets before cloning
Same byte size does not mean same body. Fifteen 436-byte functions were identical, while five 380-byte functions were five different bodies. Mnemonic-only comparison gave a false match. A fuzzy body match can over-count, so check one branch target: two 0x1A0 functions differed only in whether a store sat inside the else arm. Also search the source for the first statements.
seen: menus/menus/challenge/challenge_board, game/game/stadium/sta_c5, game/game/fielding/fielder, general

### Caller stuck low because a callee is still a stub → write callees first, leaves before callers
MWCC inlines an empty stub and removes the `bl`, so the caller shows a bare `blr` against a full frame. `css_initScreen` stayed at 11% until its two callees had bodies. A `return 0;` stub folds the caller's test and frame away, which capped `autoMovement19_standStillOnFoul` at 59.17%. Check this with a `dont_inline` bracket around the stub: that check read 23.25% with the stub inlined and 100% with the call kept, so the caller source was right.
seen: game/game/fielding/fielder, menus/menus/character_select/character_select, game/game/baserunning/runner

### Ghidra names and types do not fit → check .ghidra_cache and the real headers, then re-map
The cache gave a 6-entry struct array with a 0x14 stride that matched the asm, and it refuted a guessed field widening. The cache has no function bodies. `tools/ghidra_query.py decomp` runs one batch pass, but its output is a hint. Names with `fn_3_XXXXX` placeholders often return NOT FOUND, so read the .s for those. Rename a global that clashes with an SDK typedef.
seen: game/game/fielding/fielder, game/game/baserunning/runner, Unknown/File_0x800b9974

### Callee reads an argument the caller does not pass → pass the real argument list, and change the header and every caller together
A one-argument cast call to a four-argument callee left r4 to r6 holding stale caller values. The cast version scored 88.11, wrong extra arguments scored 64.05, and the full call reached 100. A target that passes an extra write-cursor argument needs the shared prototype changed first: `aramStoreData` went from 8.97 to 95.47 once the third argument threaded through every caller.
seen: main/Musyx/hw_aramdma, main/main/model/model

### Many callers blocked by one hub → rank hubs by unblock yield, not caller count
Once a callee is too large to inline, its callers' code depends on its call site, so a hub can stay far below 100% and still unblock its callers. Yield is the number of blocked functions whose only stub blocker is that hub. Hubs with 11 callers and yield 0 gained nothing. `assignFielderToPresetLocation`, with 5 callers and yield 5, went from 7.69% to 100% together with two callers once its 484-byte leaf had a body.
seen: game/game/fielding/fielder

### Scripted replace hits a second copy → make each edit single-site and anchored
A scripted replace swapped one body in a 14-function file, but its match string also appeared earlier. It deleted most of a 100% function plus the head of another. Recovery needed a scratchpad backup. Keep a verbatim copy of every function that reaches 100%, and do not assume a match string is unique.
seen: game/game/batting/batter_ai

### Callee not inlined because of a misnamed prototype → fix the prototype name
`running_roundBasePosition` called `fn_3_19B0_`, a header typo, so the helper was not inlined. Renaming it moved the function from 52.18 to 99.77.
seen: game/game/baserunning/runner_base_rounding
