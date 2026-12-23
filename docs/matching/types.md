# Types, signedness and width

Problems where a C type (signedness, width, or a callee's return type) makes MWCC emit a different load, extension, compare or truncation.

## Index
- Signed slot used as a subscript and a byte → widen only the index for the large array
- Compare opcode differs from the target (cmpwi or cmpw, cmplwi or cmplw) → take the operand's signedness from the target's compare
- Store of li -1 where the target has li -1, not li 0xff → declare the field s8, or cast the destination if the global stays u8
- Bool materialised before a branch (cntlzw, srwi., neg, or) → return (cond) ? TRUE : FALSE from a static inline helper, or write an if form
- Byte compared with cmpwi, or read through extsb, in the target → make the byte s8, or cast the read to (s8)
- Byte or halfword local typed u8, s8, int or s32 → match the type the target loads and extends
- clrlwi at parameter entry, present or missing → set the parameter width from the target's entry code; measure u8, u16, s32 and int
- Callee return width shows as extsh, extsb or clrlwi in callers → prototype the callee to match the target
- u8 or BOOL result tested in the caller → measure both; u8 keeps clrlwi, BOOL can drop it, and a flag tested later can need u8
- clrlwi at the assignment, or at each use → the local's declared width
- Narrow local extended before every read, or once at the assignment → measure int and s16 for the local
- Field read through lhz, lha, lhax or an (s16) cast → the load's opcode sets the field's signedness
- clrlwi on an argument at each call site → declare the callee parameter u8, not casts at the call sites
- slwi or clrlslwi on an index or slot → int for slwi, u8 for clrlslwi; check each site
- Vestigial loop guard (li r0,0; cmpwi; bge) missing from an unrolled loop → make the counter s32, not int
- Target divides by 125000, or multiplies a 64-bit value by 1000000 → SDK time macros on an OSTime
- Signed or unsigned divide or shift by a constant gives srawi or srwi → write / on the signed value, or the unsigned shift, that the target shows
- Pointer compared with cmplwi, pointer difference folded to a constant, or pointer declared with a cast → void *, u32 casts, or a typed pointer declaration
- Loop counter or index signedness changes the loop compare → u32 for cmplwi bounds, s32 for index forms; measure each
- Flag bits tested one at a time (extrwi, rlwinm, rlwimi) → declare the byte as bitfields, or add byte and nibble views
- Same value, different instructions (n -= n / 1000 * 1000, 1 - x * 2, x ^ 1) → write the form the target shows
- Declared size, prototype or type differs from a shared header and changes codegen → declare the real size or header prototype, and check every user
- Operand or statement order differs (add, subf, store) → write the operands and statements in the target's order
- Mask written as ~N, or as shift then mask → write the literal or the mask form the target shows (andi. or rlwinm)
- Unsigned value converted to float or double → add (s32) or (int) for the signed xoris sequence, and drop a cast that adds an unsigned one
- Two extsb on one byte, or a folded extsb where the target has two → cast at each use, or assign one local
- Mode or flag parameter, narrow or wide → measure u32, s32, BOOL, or the numeric value the target tests
- Same code, scheduling of address loads differs after an inlined `!= -1` test on a u32 → compare against 0xFFFFFFFF (the SDK sentinel)
- Narrow index or id parameter (u8, s8, u16, s16) → keep it int-sized, u32, or enum-typed
- Second use of an index, or a narrowing cast, changes CSE or the lookup → cast the second use, or drop the narrowing cast
- Global or field reloaded before each compare, or a load kept after a store → declare it volatile, or drop const from the pointer parameter
- Flag built from compares with branches, where the target is branchless → accumulate with |= into a u8, or write the if/else in the target's order
- u64 field read as f32 calls __cvt routines, or a u64 argument → raw f32 pointer read, or a u64 parameter
- Sign-bit or negative test (< 0, >= 0, >> 31) → write the test the target shows, since the spellings are not interchangeable
- Stores of one byte to two tables schedule or colour differently in every statement order → make one table's field u8 and chain the stores
- Field read again after a store, or a global read in each test → re-read the struct field at each use
- Inlined helper re-forms an address its caller already holds (`buf + 0`) → give the helper's loop counter the caller's counter type
- Byte copies match but one load or store is scheduled a slot off → check the signedness of the destination field
- Table or array read signed by the target → type the table s8, or read it through an s8 row
- Sentinel compare on an unsigned value (-1, 0xFF, 0xFFFF) → compare the target's immediate form, and return BOOL
- Signed value compared with an unsigned frame, global or threshold → keep the threshold signed, or sign-extend the stored value
- Inlined helper leaves a clrlwi, or changes parameter registers → return BOOL, E(u8, BOOL), or u32 from a u8 local
- ABS or sign-bit idiom (srawi, xor, subf) differs → choose the operand type, or use __abs
- Byte-offset read of a global, or raw byte reads → name the member, or read through a raw s8 pointer
- Prologue, address-load and loop-setup order all differ around one byte field the source reads as `(s8)p[off]` → declare the field s8
- Prototype width differs between a REL and the DOL → test a u16 prototype with a project-wide report diff
- Named enumerator's value differs from the .s immediate → check the enumerator's numeric value
- cmpw operands reversed against a halfword field, and swapping them in the source changes nothing → read the field into an s16 local before the compare
- u16 local reused through `&=` and `%=` → compound assignments, not one expression or a cast
- Value assigned once is folded into its later use and swaps the divides → give the variable two assignments
- Packed pixels or fields differ only in registers and order → cast each packed value to its width in the packing macro

### Signed slot used as a subscript and a byte → widen only the index for the large array
In `pP_AIThrow`, copy the signed byte argument to an `int` for `players[index]`. Use the original slot for character and strength. This resolves the last register swap. Check every use before changing the parameter type.
seen: game/game/minigame/piranha_panic

### Compare opcode differs from the target (cmpwi or cmpw, cmplwi or cmplw) → take the operand's signedness from the target's compare
A bare `u8` compare gives `cmplwi`. An `int` gives `cmpw`, and a `u32` counter gives `cmplwi`. An unsigned literal `0x10U` gives `cmplwi` on a u8 flag. Read the opcode first. An int colour moved bB_connectingBarrels from 76.38% to 78.99%. `lbz; cmpwi` against a constant (no `extsb`) is a `u8` field cast to `(int)`, e.g. `(int)g_Challenge.opponentCaptainCharID == CHAR_ID_BOWSERJR`.
seen: debug/debug/bat_sim, debug/debug/test_scenes, game/game/ball/ball_physics, game/game/minigame/barrel_batter, and 15 more

### Store of li -1 where the target has li -1, not li 0xff → declare the field s8, or cast the destination if the global stays u8
A `u8` field assigned -1 compiles to `li 0xff`. Retyping a shared header field broke a sibling (98.18% to 97.52%). Adding s8 views to five fields took them from 95.36% to 97.28%. One retype in bobomb_derby moved 98.18% to 95.60%, so measure each.
seen: game/game/baserunning/play_result_tracking, game/game/baserunning/runner, game/game/fielding/fielder, game/game/minigame/bobomb_derby, and 12 more

### Bool materialised before a branch (cntlzw, srwi., neg, or) → return (cond) ? TRUE : FALSE from a static inline helper, or write an if form
The target builds `x == k` with `cntlzw; srwi.`. A helper returning `(x == k) ? TRUE : FALSE` matched: mainMenu_startStepWithoutAnim went from 91.32% to 100%. An explicit if form gave `return x == 0` a branch (castleFireball_updateExplosion 94.02% to 98.16%). A plain `==` or a pointer alias folds back to `cmplwi`.
`neg; or; srwi 31; cmpwi 1` after a call (a done-test compared with 1) came from a count of finished animations: `int n = 0; n += f() != FALSE; if (n == 1)`, the one-call form of `n += a != FALSE; n += b != FALSE; if (n == 2)`. `if ((f() != FALSE) == TRUE)` folded back to `cmpwi r3,0`; a separate local `a` gave the same compare but coloured `a` in the wrong register in the two-call case (95.56 to 100 with the case reorder and a loop helper).
`lbz; neg; or; srwi.; beq` straight on a u8 flag (no compare) came from `if (flagSet(x))` with `static inline BOOL flagSet(u8 f) { return f != 0 ? TRUE : FALSE; }`; `(x != 0) != FALSE` and a BOOL cast folded to `cmplwi` (menuHeader_update 99.47 to 100).
seen: main/main/frontend/menu_header, game/game/match_setup/versus_screens, game/game/stadium/sta_c1, main/main/frontend/game_setup_screen, main/main/team_management/team_management_screens, main/main/team_management/check_stars_menu, and 11 more

### Byte compared with cmpwi, or read through extsb, in the target → make the byte s8, or cast the read to (s8)
`lbz` then `cmpwi` means a signed byte. A `(s8)` cast on a `== 1` test gave `cmpwi` (97.3% to 100%), and fillChallengeOpponentRoster went from 77.15% to 80.33%. Non-negative constants hide the sign, so check a `-1` compare on the same field.
`lbz; extsb.` on a truth test is an s8 read: `(s8)u8field` folds to `cmplwi`, a read through an `s8` view (`((s8 *)&gameSettings)[0x3F]`) keeps the `extsb.` (exitGameSettings).
seen: debug/debug/stadium_viewer/stadium_viewer, debug/debug/character_viewer, debug/debug/test_scenes, game/game/baserunning/runner, main/main/frontend/start_game, and 10 more

### Byte or halfword local typed u8, s8, int or s32 → match the type the target loads and extends
A u8 local with `(s8)` casts at each use scored 76.5, and an s8 local scored 80.58. When every use casts, retype the field to s8 and drop the casts. Identical code with only the extsb register swapped can also mean an s8 field: `int vol = field; vol = (s8)vol;` scored 99.82, and an s8 field assigned to the int local scored 100 (m_sound). An int local gives lbz and cmpwi, and s8 adds extsb. A u8 flag tested in each branch gave 100%, while s32 and BOOL gave 98.1%.
In fn_800E2AB0 the plane width is u16. Test the type of the local that passes the stride to IpicLineDec separately. With GC/1.2.5, u16 scored 91.27%, s32 scored 92.55% and int matched. In this project s32 is signed long. Both long and int occupy four bytes.
seen: main/HVQM4/hvqm4dec, game/pitching/pitcher, game/game/stadium/sta_c4, game/game/stats/stat_lookups, main/Unknown/File_0x80012b90, and 10 more

### clrlwi at parameter entry, present or missing → set the parameter width from the target's entry code; measure u8, u16, s32 and int
A u16 parameter dropped a clrlwi the target has (70.81% to 75.97% as s32). A parameter masked at every use is narrow. A raw parameter is wide (css_returnToCaptainSelect 97.06% to 100% as s32). Two texture dimensions as int gave 99.67%.
seen: debug/debug/sound_test, debug/debug/test_scenes, debug/debug/bat_sim, game/game/stadium/stadium_framework, and 8 more

### Callee return width shows as extsh, extsb or clrlwi in callers → prototype the callee to match the target
A callee returning int removed an extsh at its callers, where the shared header said s16. A local s16 prototype added extsh for an s32-returning function. Declare a file-local prototype when the header is too narrow, and say why in a comment. MWCC always re-extends a u8 call result, so a u8 result stored to a u16 field with no clrlwi means the caller saw an int return, even when the definition must stay u8 to match (translateStarSwing: 93.4 to 100 with `int translateStarSwing(u8)` declared in the caller).
Check pointer types too. In `particle_effects.c`, the result of `allocParticleNodes` points to a `ParticleGroup`. The typed return lets `allocParticleEffect` use one implementation for all callers. Compare the allocator and all inlined copies together.
seen: team_management/star_progression_menu, debug/debug/test_scenes, main/main/frontend/character_select, main/main/model/model, main/main/team_management/z_menu, and 8 more

### u8 or BOOL result tested in the caller → measure both; u8 keeps clrlwi, BOOL can drop it, and a flag tested later can need u8
A `u8` return whose caller tests `old != new` got a clrlwi, and BOOL removed it. A BOOL flag tested later emitted `mfcr; extrwi`, where `u8` gave `clrlwi.`. The CLZ idiom needed an int BOOL for its first two tests, and u8 scored worse in bobomb_derby.
seen: debug/debug/test_scenes, debug/debug/movie_player, game/game/minigame/bobomb_derby, game/game/stadium/sta_c2, and 7 more

### clrlwi at the assignment, or at each use → the local's declared width
A clrlwi at the assignment marks a u8 local. A mr there, with clrlwi at each use, marks an int local with `(u8)` casts at the uses. `u8 base` added a clrlwi after `currentBase - 1`, and int moved it from 99.12% to 100%. Where the target compares `clrlwi` of an earlier load and ours reloads the field with `lbz`, the source compared a saved u8 local (`u8 old = f; prev = old; ... old != f`), 99.82 to 100 (options_screen).
seen: game/game/baserunning/play_result_tracking, game/game/sound/m_sound, menus/menus/main_menu/main_menu, menus/captain_select/captain_select, and 6 more

### Narrow local extended before every read, or once at the assignment → measure int and s16 for the local
An int local takes one extension at the assignment. An s16 local takes one per use. Five s16 locals changed to int moved SelectBetterFielder from 79.61% to 98.71%, but two other functions regressed. An s16 angle local gave 100% where the target extends after each assignment. The width also moves the schedule with no extension in sight: a switch-assigned class value used once as `x << 16` emitted its `slwi` too early as s32 and in the target's slot as s16 (97.51 to 100); s8 and u8 scored 98.76 and 98.64.
seen: game/game/fielding/fielder, game/game/stadium/sta_c2, game/game/stadium/sta_c5, game/game/stadium/stadium_yoshi_park, main/main/team_management/star_progression_menu, and 5 more

### Field read through lhz, lha, lhax or an (s16) cast → the load's opcode sets the field's signedness
`lhz` means u16 and `lha` means s16. Retyping InputStruct._08 to u16 took atBat_Fielders from 98.95% to 100%. An `(s16)` cast gave `lhax` on starRankTextIDs. An s16 array subscript did not give `lhax` on dictionary.
seen: game/game/fielding/fielder, main/main/file/character_files, main/main/team_management/star_progression_menu, main/main/team_management/check_stars_exit_view, and 5 more

### clrlwi on an argument at each call site → declare the callee parameter u8, not casts at the call sites
Call-site `(u8)` casts made castleFireball_explode worse (98.76% to 98.32%). A u8 parameter raised thwomp_slamControl from 96.78% to 97.28%. A cast on a call result matched in sta_c2, so check which side the target truncates.
seen: game/game/stadium/sta_c2, game/game/stadium/sta_c1, main/main/mcard/mcard_scene, main/main/team_management/team_management, and 4 more

### slwi or clrlslwi on an index or slot → int for slwi, u8 for clrlslwi; check each site
`slwi` means a 32-bit zero-extended value. `clrlslwi 16,3` means a u16 index. A u8 slot re-extends at every word index, and `int slot` matched in captain_select. The same int change gave an inlined reader a clrlslwi in kinoko (70.87% to 99.67%).
seen: game/game/minigame/kinoko, game/game/stadium/sta_c5, game/game/stadium/sta_c1, main/main/ui/scene_transition, and 4 more

### Vestigial loop guard (li r0,0; cmpwi; bge) missing from an unrolled loop → make the counter s32, not int
With `int i`, MWCC drops the guard. `s32 j` restored it and moved an unrolled loop from 74.03% to 87.57%. An s32 `count` scored 94.77 against 99.76 for int in spline3D_evaluate, so measure both.
seen: game/game/baserunning/runner_base_rounding, game/game/match_setup/versus_screens, main/Unknown/File_0x80034e20, main/main/frontend/process_code_update, and 5 more

### Signed or unsigned divide or shift by a constant gives srawi or srwi → write / on the signed value, or the unsigned shift, that the target shows
Signed `/` by a power of two gave srawi and addze, and `>>` gave another form (tileAnim_setup 79.5% to 87.2%). `(s32)(field / 2U)` avoids srwi on a u8 field. A bare `srwi` straight after `lbz` came from `u8field / 2` stored into an s8 byte (`((s8 *)&gameSettings)[0x3E]`); into a u8 byte, `>> 1` gave srawi and `/ 2U` gave `extrwi` (initGameSettingsScreenState 79.24 to 79.48, then 79.94 with all four sites). The magic 0x2AAAAAAB means divide by 12, not 3. A divisor of 20 came from the multiply-high sequence where the source had 40.
seen: debug/debug/test_scenes, game/game/fielding/fielder, game/game/stadium/sta_c1, main/HVQM4/hvqm4dec, main/main/frontend/game_settings_init, and 4 more

### Pointer compared with cmplwi, pointer difference folded to a constant, or pointer declared with a cast → void *, u32 casts, or a typed pointer declaration
A bss word compared with cmplwi needed `void *` (94.55% to 95.45%). A char pointer difference folds to `li 6`, so cast both sides to u32. A struct pointer declared `T *` gives slwi, add and lwz with displacement, where a cast gives slwi and addi.
seen: debug/debug/character_viewer, main/main/ui/spani_default, menus/menus/captain_select/captain_select, menus/menus/system/menu_boot, and 4 more

### Loop counter or index signedness changes the loop compare → u32 for cmplwi bounds, s32 for index forms; measure each
A `u32` counter matched `cmplwi 0x64` in chain_chomp_sprint. A signed `%` kept a toggle loop exact (58.19% to 98.25%). An `(s32)` cast on a counter fixed a register but moved a later `li`. An `int` index gave `add` and `lhau` where `s32` gave the shared base with `lhax`.
seen: game/game/minigame/chain_chomp_sprint, game/game/practice/practice_scene, main/main/ui/spani_default, main/main/graphics/sprt, and 3 more

### Flag bits tested one at a time (extrwi, rlwinm, rlwimi) → declare the byte as bitfields, or add byte and nibble views
`u8 isVisible : 1;` as the first member moved drawStadiumObjectShadows from 99.26% to 99.89%. A single high bit as a 1-bit field raised updateModelAnimations from 92.34% to 94.58%. A low nibble read as unsigned needs its own view.
seen: debug/debug/hand_track, main/main/ui/ui_keyframe, main/main/ui/ui_draw, main/Unknown/File_0x80025ddc, and 3 more

### Same value, different instructions (n -= n / 1000 * 1000, 1 - x * 2, x ^ 1) → write the form the target shows
`n %= 1000` matched where `n -= n / 1000 * 1000` scored 56.7. `rand() % 2 * -2 + 1` moved fn_3_16C878 from 98.04% to 98.71%. `x ^ 1` gives xori and `1 - x` gives subfic. `a += k` dropped a redundant extsh that `a = a + k` kept. `!(a < b)` took fn_3_AABF8 from 89.71% to 100%.
seen: debug/debug/stadium_viewer/stadium_viewer, debug/debug/viewer_2d, game/game/ball/ball_fielder_collision, game/game/fielding/fielder, and 3 more

### Declared size, prototype or type differs from a shared header and changes codegen → declare the real size or header prototype, and check every user
`highLevelSimulationFlag` was declared u8[2] but the code stores [3], and [4] fixed the store order. A file-local `extern f(void)` hid the arguments the header passes. Retyping minigameFielderIndex to s8 broke two matched functions. FrameCountOfEntireGame was declared four ways in seven files.
seen: game/batting/batter_ai, game/game/fielding/fielder_ai, game/game/stadium/sta_c2, stadium_draw, and 3 more

### Operand or statement order differs (add, subf, store) → write the operands and statements in the target's order
`lo + heap + 7` kept the target's add order, while `lo + (heap + 7)` dropped _OSAllocFromHeap to 73.7. `winnerCd == humanTeamNumber` and the reverse gave different subf operands. `*p = old + 1` left a dead zero-extend, unlike `*p += 1`.
seen: main/main/graphics/screen_capture, main/main/effects/hand_foot_effects, main/main/system/memory_stack, menus/menus/main_menu/main_menu, and 3 more

### Mask written as ~N, or as shift then mask → write the literal or the mask form the target shows (andi. or rlwinm)
`&= ~0x20` gave rlwinm, and the literal 0xFFDF gave the target's andi. `obj->_99 &= 0xFB` took chomp_ballHit from 93.72% to 99.71%. A halfword shifted by 16 after a load folds to zero, so mask first. `& 0xFF` matched clrlwi where a `(u8)` cast did not.
The order can matter when the final instructions are the same. `(c >> 16) & 0xFF` and `(c & 0xFF0000) >> 16` both end as one extrwi, but the second leaves a dead mask instruction in the block until register allocation, which moves the schedule and the registers. In ui_draw's modulateColors, masking the r, g and b channels first finished the loop in all three callers (97.00, 98.37 and 94.02 to 99.89, 100 and 99.71), after 384 orders of the statements with the shift first had failed. A `(u8)` cast leaves a dead instruction in another place and scored lower. When a colour-unpacking loop has the right instructions in the wrong order, try mask first, shift first and the cast before reordering statements.
seen: main/main/ui/ui_draw, debug/debug/viewer_2d, game/game/stadium/sta_c2, game/game/stadium/sta_c6, main/C3/actor/act, and 2 more

### Unsigned value converted to float or double → add (s32) or (int) for the signed xoris sequence, and drop a cast that adds an unsigned one
The signed conversion uses xoris with 0x43300000. Without `(s32)` on a u32 field, calculateHorizontalPower stayed at 99.96%. `(f32)(int)u8_field` matched a signed target (96.9% to 97.90%). Dropping a triple cast before `rand() % N` took castleFlame_init from 95.58% to 98.49%.
seen: game/game/batting/batter, game/game/stadium/sta_c2, game/game/stadium/sta_c1, game/game/match_setup/replay_inputs, and 2 more

### Two extsb on one byte, or a folded extsb where the target has two → cast at each use, or assign one local
MWCC does not CSE two casts of a register variable. Casting at both uses, or assigning an `s8` local, folds to one `extsb.` (97.53% to 98.41%). A `u8 >= 0` test folds away, so cast it to s8 at the compare. Casting a field that is already s8 merges the extensions.
seen: game/game/minigame/toy_field_offscreen, game/game/baserunning/runner, toy_field_offscreen, minigame_fielder_anim, and 3 more

### Mode or flag parameter, narrow or wide → measure u32, s32, BOOL, or the numeric value the target tests
A mode parameter as u8 or s8 scored 87.9, while s32, u32 and BOOL scored 96.16. A `u32 mode` matched the target's cmplwi. A BOOL kept and tested as a parameter is a flag passed in. Flags the target tests as 0, 1 and 2 stay numeric.
seen: game/game/fielding/fielder, game/game/pitching/pitcher_fire_effect, main/main/ui/ui_keyframe, menus/text_5E84C, and 2 more

### Narrow index or id parameter (u8, s8, u16, s16) → keep it int-sized, u32, or enum-typed
A `charIdA` parameter as u8, s8, u16 or s16 scored 62.26, and int or u32 scored 92.90. An enum-typed parameter ties int. An int index parameter gave slwi once, then addi per step. Measure per function, since int and s32 are not interchangeable.
seen: game/game/stats/stat_lookups, main/main/effects/ball_water, main/main/model/model, stadium_draw, and 2 more

### Second use of an index, or a narrowing cast, changes CSE or the lookup → cast the second use, or drop the narrowing cast
`[(u16)buffer]` on the second use kept the table address from being reused across memset (83% to 99.85%). Removing a narrowing cast on a loop-bounded parameter lifted captainSelect_updateCursors from 44.11% to 97.08%.
seen: game/game/stadium/sta_c4, main/Unknown/File_0x8002399c, menus/menus/captain_select/teamselect, twelve-small pass, and 2 more

### Global or field reloaded before each compare, or a load kept after a store → declare it volatile, or drop const from the pointer parameter
Without volatile, jukeboxStateBeforeSkip was loaded once and jukeboxTryCmd stayed at 89.8%. Flags set by async callbacks kept their loads only as volatile views. A `const T *` parameter let MWCC hoist loads, and dropping const took allocateGraphicsSlot from 85 to 100.
seen: main/main/sound/jukebox, twelve-small pass, practice_loadingRelated, debug REL, and 1 more

### Flag built from compares with branches, where the target is branchless → accumulate with |= into a u8, or write the if/else in the target's order
`u8 f = 0; f |= (a == b);` matched the target's rlwimi pattern (fn_3_12EE68 86.39% to 99.87%). `x = (y != 0)` gave neg, or and srwi. Combined `((a) | (b)) != 0` matched at 100%, while `||` with a BOOL return gave 88.36%.
seen: game/game/ball/ball_fielder_collision, game/game/minigame/barrel_batter, main/main/graphics/screen_capture, menus/menus/captain_select/captain_select

### u64 field read as f32 calls __cvt routines, or a u64 argument → raw f32 pointer read, or a u64 parameter
A u64 field used as f32 called `__cvt_dbl_usll` and `__cvt_ull_flt`. `*(f32 *)((u8 *)p + off)` removed them (44.86% to 50.20%). A u64 argument takes register pair r5:r6, so the prototype has no extra int. `(s64)(4 << shiftAmt)` matched where the 64-bit shift form did not.
seen: debug/debug/test_scenes, game/game/fielding/fielder, main/main/mcard/mcard_scene, twelve-small pass

### Sign-bit or negative test (< 0, >= 0, >> 31) → write the test the target shows, since the spellings are not interchangeable
`t < 0` gave the target's sign-bit insert where a `& 0x8000` test did not. `(u32)x >> 31` gave extsb and srwi when the if body falls through. `*(s32 *)(S + 0x78)` gave one cmpwi for `< 0` and `== 0`. `x--; if ((s8)x < 0)` needs two statements.
seen: main/main/model/morph_tracks, main/main/model/body_physics, captainSelectScreenInputs, debug REL

### Field read again after a store, or a global read in each test → re-read the struct field at each use
Deleting a cached local and reading the field after the store took calculateHitVariables from 98.36% to 100%. A global read in each test gave the repeated extsb (challenge_applyOpponentMinigameResult to 99.94%). A cached local gets one extension, and each re-read gets its own.
seen: game/game/batting/batter, menus/menus/challenge/challenge_common, animation_dispatch, pitcher

### Table or array read signed by the target → type the table s8, or read it through an s8 row
A table typed `s8` and read through an `s8 *` row matched runCharacterAnimEffect at 100%, while a plain index gave 99.62%. An s8 array for g_DiskLoader re-extends at the store, and fn_80009028 reached 100%.
seen: game/game/minigame/barrel_batter, main/main/system/main, main/main/effects/terrain_effects, menus/menus/text_5E84C

### Sentinel compare on an unsigned value (-1, 0xFF, 0xFFFF) → compare the target's immediate form, and return BOOL
`val != -1` on an unsigned byte is a different compare from `val != 0xFF`. An int helper returning 0xFFFF on a miss matched cmplwi 0xffff (99.87%, against 98.96% for a u16 helper).
seen: main/main/effects/terrain_effects, main/main/frontend/boot_scenes, menus/menus/character_select/character_select, sound/menu_sound.c

### Signed value compared with an unsigned frame, global or threshold → keep the threshold signed, or sign-extend the stored value
The frame comparison promotes a signed threshold to unsigned, as the target does. Recruitment compares a sign-extended stored captain with an unsigned global. A u16 cast truncated negative limits, so the signed table load stayed.
seen: main/main/team_management/scout_flag_menu, menus/challenge/challenge_common, menus/challenge/challenge_window_ui, challenge/challenge_board

### Inlined helper leaves a clrlwi, or changes parameter registers → return BOOL, E(u8, BOOL), or u32 from a u8 local
A `u8` return from an inlined callee left a clrlwi after the call. E(u8, BOOL) removed it (98.04% to 99.25%). An int return from an inlined helper matched a 16-bit compare before truncation (85.04% to 99.93%).
seen: game/game/stadium/stadium_yoshi_park, main/Unknown/File_0x8001b80c, Unknown/DisplayObject.c

### ABS or sign-bit idiom (srawi, xor, subf) differs → choose the operand type, or use __abs
ABS of an int local gives srawi, and ABS of an s16 field gives the branch form. `__abs(angle - 0x400)` matched at 99.53%, where `x < 0 ? -x : x` gave 86.05%. The signed int kept the srawi, xor, subf sequence.
seen: game/game/batting/at_bat_results, game/game/match_setup/versus_screens, game/game/ball/foul_detection

### Byte-offset read of a global, or raw byte reads → name the member, or read through a raw s8 pointer
`*((u8 *)&g + 0x70)` aliases every store. Naming the member `g._70` let the scheduler order the loads. `((s8*)obj)[off]` loaded straight into the register, and effects/dust_window_effect reached 100%.
seen: main/main/effects/dust_window_effect, debug REL

### Prologue, address-load and loop-setup order all differ around one byte field the source reads as `(s8)p[off]` → declare the field s8
A cast on a u8 read is a conversion on top of the load, so MWCC shares one `extsb` across all the tests and sets list pointers (`li rP, list`) before the byte load. A real s8 load sets them after it, and each loop over a list extends the byte again. updateFielderSplash read `(s8)obj[0x252]` through a `u8*` and stayed at 97.93 through a permuter sweep and many loop, switch and local rewrites; an `s8 charId` member gave 100 at once, fixing the prologue, the loop setups and the registers together. `*(s8*)&obj[0x252]` also gives 100; a u8 member with the cast, or a u8 local with casts, does not (97.93, 97.70). Operand order counts too: `list[i] == obj->charId` gave 98.06. Before any register work, grep src/ for other structs that name the same offset: five files already had 0x252 as an s8 character id.
seen: main/main/effects/ball_water

### Prototype width differs between a REL and the DOL → test a u16 prototype with a project-wide report diff
insertGraphicDrawingFunction's priority is u32 in the definition and for the DOL callers. With u16, the definition dropped from 100 to 96.5. An SND_FXID id in a u16 local matched (92 to 100). Change the header and definition together.
The REL and the DOL can also disagree for real. ACTGetVisibility is defined in C3 act.c returning int (u8 drops it to 99.70), but sta_c6 toyField_updatePanelMatrices only matches with a u8 prototype (99.79 to 100: the target restores r31..r28 before r0). The shared header declaration was removed; game files declare it u8, DOL files int, each with a comment.
seen: debug REL, game, game/game/stadium/sta_c6

### Named enumerator's value differs from the .s immediate → check the enumerator's numeric value
A draft used BALL_COLLISION_TYPE_CHOMP_HAZARD (0xB) where the target compared 3, which is BALL_COLLISION_TYPE_STRUCTURE. A named constant does not check its own value, so compare it with the immediate.
seen: game/game/ball/ball_physics

### Same code, scheduling of address loads differs after an inlined `!= -1` test on a u32 → compare against 0xFFFFFFFF (the SDK sentinel)
fn_2_E84 inlines stopMenuMusicSlot, which tests a u32 sequence ID. With `!= -1` every instruction matched but the lis/addi address chains were scheduled around the stmw differently (88.75%). Writing the musyx `SND_SEQ_ERROR_ID` (0xFFFFFFFF) gave 100%; the standalone helper scored the same both ways, and stores of -1 made no difference. The two literals have the same value but a different type (int vs unsigned), which moves the expression tree. Try the header's unsigned sentinel before reordering statements.
The same kind of swap in inpSetMidiCtrl came from a masked byte compare: `table[i] != (value & 0x7f)` loaded the table address one or two instructions early (98.78), and `table[i] != (u8)(value & 0x7f)` gave 100.
seen: menus/menus/system/menu_music, main/Musyx/snd_midictrl

### Target divides by 125000, or multiplies a 64-bit value by 1000000 → SDK time macros on an OSTime
`lwz 0xF8(0x80000000); srwi 2; mulhwu 0x431BDE83; srwi 15; bl __div2i` is `ticks * 8 / (OS_TIMER_CLOCK / 125000)`, which is `OSTicksToMicroseconds(ticks)`. Write the macro on an OSTime local or expression. Two u32 fields that are added with a manual carry are one u64. Fixing both in movie.c took MovDecodeThread 30.87 to 53.73 and showed a term the draft had left out. `tools/match_divisors.py` finds these.
seen: main/main/movie/movie

### u16 local reused through `&=` and `%=` → compound assignments, not one expression or a cast
calculateTextBlockWidth masks, remaps and wraps a glyph code in place: the target keeps raw load, masked value and cell in one saved register. `glyph = table[(u16)glyph] & 0x7FFF` splits them. `glyph = table[glyph]; glyph &= 0x7FFF; glyph %= 0x844;` on one `u16` gave the target's shape and frame. The control code needs the same form, `code = glyph; code &= 0x3FFF;`, so that it masks the raw register. The same form fixed DrawText.
seen: main/main/text/text

### Value assigned once is folded into its later use and swaps the divides → give the variable two assignments
DrawText computes `col = cell % 46; t = cell / 46 * h; s = col * w;` in three blocks. With `col` local to a block (one assignment) MWCC moves the `%` past the next statement into `s`. One function-scope `u16 col` assigned in all three blocks is not folded.
seen: main/main/text/text

### Byte copies match but one load or store is scheduled a slot off → check the signedness of the destination field
A u8 to s8 copy emits the same lbz/stb as u8 to u8, but the implicit conversion changes MWCC's scheduling. Two settings setters in challenge_common kept one lis or one stb a slot off through every statement order; declaring GameInitVariables.bJMatchRelated s8 (it is copied from a u8) took both from 96.69 and 94.70 to 100 and changed no other function in the project. An `(s8)` cast on any one byte copy in the block had the same effect, which pointed at a field type.
seen: menus/menus/challenge/challenge_common

### cmpw operands reversed against a halfword field, and swapping them in the source changes nothing → read the field into an s16 local before the compare
css_fillSlotRandomly compares `inMemRoster[k][j].stats.CharID` (an s16 field, `lha`) with an s32 pick. `field == pick`, `pick == field`, `(s32)field == pick` and an s32 local all gave `cmpw r3, r0` (pick first); the target has `cmpw r0, r3`. `s16 id = field; if (id == pick)` gave the target's order (93.73 to 93.85) with no extra instruction. MWCC canonicalises the operand order, so only a change of type on the loaded side moves it.
seen: menus/menus/character_select/character_select

### Inlined helper re-forms an address its caller already holds (`buf + 0`) → give the helper's loop counter the caller's counter type
camera_getViewPathAngles is inlined twice into camera_updateViewPath. Strength reduction starts its `arg2[i]` loop at `buf + 0`, and IRO's CSE (`CheckCommonSub` in mwcc-tools `gc2/src/optimizer/IroCSE.c`) reuses an expression only when the types are equal, constants included. With an `int` counter the constant was `int 0` against the caller's `s32` loops' `long 0`, so the second inlined copy formed the address again instead of reusing r26. `s32 i` in the helper fixed it (97.35 to 97.47), and the helper stayed at 100%.
seen: game/game/camera/camera

### Stores of one byte to two tables schedule or colour differently in every statement order → make one table's field u8 and chain the stores
css_fillSlotRandomly stores a u8 slot into two lineup tables. No statement order matched while both tables were s8. A chain such as `a.s8 = b.u8 = c.s8 = slot` converts the value at each step (s8, u8, s8). The forward peephole removes only one conversion level per pass, so a store can still read a converted copy when the first scheduler runs. That changes the pick order, and the final code shows plain `stb slot`. Making `lbl_80353B98[].rosterSlot` u8 and chaining the stores took it from 94.46 to 100. To find such a case, try nested casts on the stored value in a probe build (`(u8)(s8)x`); if one fixes the order, look for the field types and chain that give the same conversions.
seen: menus/menus/character_select/character_select

### Packed pixels or fields differ only in registers and order → cast each packed value to its width in the packing macro
YUV2RGB_ writes two RGB565 pixels per word. `((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3)` for each half, joined with `<< 16` and `|`, scored 93 to 94.7 in every term order. Casting each pixel to `(u16)`, as an `RGB565` macro does, matched it. The casts fold into the final `rlwimi`, but their `rlwinm rX, rY, 0, 16, 31` masks stay in the block, dead, until register allocation. Dead instructions take issue slots in the first scheduling pass, and that changed the colouring of the two bottom rows. The cast on the shifted (left) pixel is the one that matters: without it the score is 94.72 whether or not the right pixel has one. ui_draw's tint loop is the same effect with the mask written before the shift (`(x & 0x00FF0000) >> 16`). When a block differs only in registers and order, sweep the casts and the mask and shift orders that end in the same instructions.
seen: main/main/movie/movie, main/main/ui/ui_draw
