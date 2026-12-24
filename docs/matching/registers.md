# Register allocation and statement shape

Register numbers, stack slots, saved-register counts, and load or store order that differ from the target while the opcodes otherwise match.

## Index
- An inlined step's pointer is coloured before, or after, every copy's temporaries → write the pointer expression twice
- Repeated loops swap the index and the entry pointer → give each loop its own index
- A setter uses the wrong registers → name the signed difference in the caller
- A HUD loop swaps its index and leader pointer → separate scene state from record access
- Three registers rotate in a nested search → pass the cursor by address and advance an entry pointer
- Same inlined step lands in one register in the first copy and another in the later ones → one local with an earlier use holds it
- Inlined copies of a value: a constant takes f0 although its live range is short → count the coalesced copies, call the helper one inline level deeper
- One operand of a repeated expression is coloured late, its siblings early → pass the output pointer through a cast
- An inlined sort moves one cursor to the wrong register → pass the local count by address
- Statement, load, or store order differs from target → move one statement at a time
- Same statements, different register numbers or stack slots → change local declaration order
- Global or pointer local used in several places → measure cached local against direct access
- Menu work buffer cached in a local, target stores pointer globals through `addi`/`stw 0` → assign from the array, read through the globals
- Array element base in the wrong register, or re-derived at each access → pointer local or direct index, per site
- Saved-register list or frame size differs from target → compare the prologue, then move the local's scope
- Index or address sum has a constant in the displacement, or its terms in the wrong order → put the base or constant first
- Call argument loads through an extra copy → pass the expression straight into the argument list
- Call's other arguments in the wrong order or registers, one argument is a `x == 0` flag → pass `x ? FALSE : TRUE`
- Field or global read after a store or call is cached, or re-read where target reuses a register → measure per site
- Caller registers change, or an argument is in the wrong register → match the callee's prototype and argument order
- Extra `li` for a constant argument the target takes from a store's register → the callee has fewer parameters
- Local or address set before or after a call differs from target → move it to the side the target uses
- One-use `p = a + b` set before a call is computed after it in ours (`mr r3, rN` missing) → `p = a; p += b;`
- Read-modify-write differs from target → split into two statements, or test +=, -=, and x = x op k
- Commutative expression uses the same opcodes in other registers → swap the operands
- `add` operands swapped in `a + b - 1`, every term order and a split `-= 1` fail → group the constant: `a + (b - 1)`
- Target keeps one register for a working value, but ours uses a new local → reuse a parameter, loop variable, or existing local
- Scaled index takes an early register where the target gives it the last free one (r8) → `p = p * k` on the parameter
- Load or store order inside a condition or chained assignment differs → assign inside the expression
- Stack offsets of locals or stack-passed arguments are reversed → declare locals in reverse of the target's stack order
- Local used in one branch or case keeps a saved register for the whole function → declare it in that block, or measure both
- Zero initialisation emits a li the target lacks, or li order differs → declare at first use, or chain the zero
- Second zero is its own `li` where the target copies the first (`li; mr`) → count with a local that was already used
- A later `= 0` copies an earlier zero register (`mr rX, rZ`), ours has `li` → a local array cleared by a loop
- Saved float register order differs with the same instructions → move the value's first store or use earlier
- One `frsp` on a negated float the target stores, then subtracts → read the stored field back instead of the local
- Return value register differs from target → return the variable that holds the value, or the new value
- Float register numbers or float load order differ → load operands into float locals, hoist loop constants, sweep float declarations
- Stored `(f32)cos()` reused by an inlined helper takes the wrong float register → `static inline f32` cosine wrapper
- Index or offset recomputed each iteration or each block → compute it once into a local, measure the inline form too
- Global load or table access moves with a static inline helper boundary → move the boundary or pass the global straight in
- Call sits in the wrong place relative to locals or loads → move the call up to where the target has it
- Two loops in one function differ in counter use → share one counter, or keep two, whichever the target shows
- Saved product (`t = x * s`) gets the highest float register, target's the lowest → save the value (`t = x`) and multiply inline
- One call of an inlined transform computes its rows in another order than the others → write every call's result to one shared local
- Target computes one call's `&local` argument before the others (`addi r5, r1, X` first) → pass a pointer local set before the loop
- Caller-saved registers differ around a loop and no declaration order helps → name the loop-invariant the compiler hoists
- Stored value that is used again takes a higher register than the base address, target's a lower one → take it from the store: `x = a[i] = expr;`
- Constant before a branch MWCC folds to `b` is in r4/r5, not r0 → the dead arm tested something that needed a load
- Compiler hoists or merges a load or store through a pointer or global → drop const, or use extern volatile
- Callee-saved rotation stays wrong after every declaration order → split a sub-expression into a static inline helper
- Pointer cursor in a loop adds mr copies or changes colouring → index the array by the loop counter
- A global's first use sets a different base register → move the first use earlier in the source
- Stores to `a[p->field]` hoist each element address into a saved register → read the index into a local first
- Two-register swap between a tested field and a later read → read the field into a second pointer temp
- One-use local or temp changes allocation across a routine → remove it and use the field or expression directly
- Target recomputes `x - 1` that ours reuses from an earlier CSE → a no-op cast on one operand, `(u8)x - 1`
- Target zero-extends a parameter twice (index register and again at each call) → index with `p & 0xFF`, pass `(u8)p`
- Local loads into r3 then `mr` to a saved register, target loads it straight into the saved one → move the pointer cast into the declaration
- Target saves a parameter ours drops, every saved register shifted → check the call arguments for a wrong parameter
- Parameter masked into a temp, copied with `mr` to a saved register, then masked again → `u32 a = (u8)p; u8 b = a;`
- Call result stored with `stwu` after the compare, not `stw; lwzu` before it → `if ((s->f = call()) != K)`
- Call result compared with a loaded field, cmplw operands reversed (`cmplw rLoad, rCall`) → assign the result to a narrow local first
- Int-to-float temp slots of `x = a / k; y = s * x;` pairs swap (s before a) → a later compound `x op= ...` on the same float local
- Entry `mr` copies of parameters come after the first loads in the target → `void*` parameters with typed locals
- Parameter is copied to a second saved register before a loop (`mr r31, r30`) → match its type to the callee's, `int` against `s32`
- Saved-register pair swapped in both copies of an inlined helper, instructions identical → an `s32` copy of the `int` parameter for a late use
- Long sum adds its first term last → put the constant or pointer first in the sum
- Strength-reduced walk pointer gets the lowest saved register, target gives it r31 → cast the scene local inside the loop
- Equal call argument kept in a saved register across two calls, target recomputes it → give one copy other signedness
- Saved registers or spill choice differ around a loader's object loops → carry `entry = ++o` beside `o`
- Wrong value spilled in a loader and only a coalesced node fixes the replay → drop table pointer locals, count with one shared counter
- Two floating-point values swap registers in sibling cases → cache one operand inside the subtraction
- Loop counter, count and base pointer in the wrong saved-register order, declaration order changes nothing → reuse an earlier local for the later live range
- Loop pointers and bounds of a record walk take saved registers in the wrong order → index the record and write loop-invariant bounds inline
- Register pairs swap in a loop that passes a cast to an inlined helper → assign the cast to a typed local and pass that
- Ternary result computed in a temp and copied into the local at the join, target writes the local in each arm → make the local a struct field
- Target copies a temp into the local at the join (`mr r30, r3`), ours does not → assign the local on both paths
- Byte loads and the state pointer of an unrolled loop's remainder take each other's registers → read the bytes with `*src++`, not `src[0]`, `src[1]` and `src += 2`
- A one-use value should take a named local's low number, ours folds it into the expression → assign the local twice
- One `li` zeroes two locals in the target, ours has a `li` for each → make them members of a local struct
- Operands of a commutative `fmuls`, `fmadds` or `mullw` swapped, both source orders give one result → change an operand's cost
- Loop cursors take volatile registers after the loop's other values, target before → index with a counter from 0, no cursor locals

### An inlined step's pointer is coloured before, or after, every copy's temporaries → write the pointer expression twice
Two copies of one inline step: the target colours pointer1, count1, pointer2, count2. The count is a CSE temporary, which MWCC numbers below every inline local, so a pointer held only in a local is coloured before both counts (or after both, as a local of the caller). Writing the pointer's expression a second time makes it a CSE temporary too, numbered in program order with the count: `obj = objectPtrs[a + b]; if (find(obj, objectPtrs[a + b]->charId, a + b))`. loadLineupCharacters went from 99.84 to 100. `oracle.regdiff` prints the colouring order that shows this.
seen: main/main/model/model

### A setter uses the wrong registers → name the signed difference in the caller

Check the expression before the call. In `selectFieldersForLowHitNearPitcher`,
read the far fielder's time first. At each shortstop test, store the
pitcher's time minus the shortstop's time in an `s32` before the comparison.
An `int` local gives different registers with this compiler. Keep the same
movement setter for all positions.

### A HUD loop swaps its index and leader pointer → separate scene state from record access

Keep the same counter for setup and update. Read both scores directly by
index. Take a separate view of `currentDrawingItem` for the scratch flags
at function entry. Use the original scene pointer for the records.
In `minigameHudCcsScoreboard` and `minigameHudWallBallScoreboard`, MWCC
shares the scene load and keeps the initial counter copy.

Check nearby state when a different global uses the wrong base.
In `minigameHudBodPitchRoulette`, take the address of the scene timer
at entry. Read the AI flag through `g_Minigame`. The add at +0x574
then uses the same base as the roster ID load.

In `toyFieldHud_slotMachine`, take the address of `sndHandle` from `currentDrawingItem`
at entry. Use that pointer for all sound operations. This keeps the
stadium ID in r28 across the first hazard sound call.

In `dkCannonUpdateFiring`, the launcher choice and both sound calls use
one integer local. Pass it by address to the inline helpers. Read the
launcher count after the random roll. Keep the roll and threshold as
unsigned bytes. Reusing the roll for the stadium ID changes the division.
Check the standalone launcher routine as well as its inlined copy.

### Statement, load, or store order differs from target → move one statement at a time
Moving one store or load changed register use by several points: 96.29 to 99.87 for one block, and 90.46 to 97.71 when a reset moved to the end. Stores the target makes before a call go above it (81.9 to 100). Two adjacent field stores in the wrong order fixed three functions when swapped. The response is not monotone, so measure each move. For a block of three to five statements, test every valid order: hill-climbing from the source order once stopped short (99.74 against 100.0). A store that looks dead still counts for the compiler, so keep the stores the target has.
In resetBatterAIBoxPosition, store the bounds at +0x10 and +0x14 before X and Z. This scored 100%. Storing X and Z first scored 82%.
seen: game/game/batting/batter_ai, game/game/fielding/fielder, game/game/ball/ball_physics, game/game/minigame/chain_chomp_sprint, menus/menus/challenge/challenge_map_objects and 26 more

### Same statements, different register numbers or stack slots → change local declaration order
MWCC assigns registers greedily in declaration order. That order also sets callee-saved numbers. Named locals rank in forward declaration order. Try one reversal of the small locals first. A full sweep helped some functions (one of 119 orders gave 100 in camera_aimFromRadianAngles) and did nothing in others, so stop after a full sweep of a small set. Each unit can need its own sweep: the same cos/sin pattern differed between camera.c and camera_script.c. A `register` hint had no effect at -O4. Renames and type changes that keep live ranges unchanged gave byte-identical output.
Check the scope of each local before you permute declarations. In fn_800E3E3C, moving the stream pointer from the plane loop to the raw block case puts the pointer in r30 and the signed scale in r20. Passing the address directly to copyRaw loses the match. Read the mode before the destination pointer. Use nested loops for the four rows and four columns.
In applyChargeAnimationEffect, declare one row offset and one alpha byte outside the conditional. In each arm, calculate alpha first, then the row offset. Pass both to chargeTex_writeRow. With separate row variables, the two arms can exchange the saved registers.
seen: game/game/fielding/fielder, game/game/camera/camera_script, main/main/system/scene_task_list, game/game/stadium/sta_c6 and 21 more

### Global or pointer local used in several places → measure cached local against direct access
The target re-reads a global at each use, and then a cached local takes a saved register. Other times the target holds one base across several uses, and a cache at function top matches. Caching at the top moved mainMenuScreen from 90.39 to 96.30 and lowered three other functions in the same unit. A cache for only the first access gave 84.67, against 63.03 with no cache (fn_1_66C4). Dropping a cached pointer gave 94.24 to 97.15 in one function and 99.67 to 72.87 in another. Cache a base only where the target keeps it live across several uses. The cache can cover only some uses: in setFielderValues the target kept the `g_GameLogic` address in r30 for the whole function and ours re-formed it with lis and addi at a late use (99.64, two instructions long); a `GameControlsStruct*` local declared with the other pointer locals and used only at that late site gave 100, where operand order, casts and retyping the field did nothing. Naming one piece of a shared address chain promotes that piece, so name only what the target keeps. An `s8` field read once (lbz + extsb) and shared by a table index and the next branch, coloured `lbz r6; extsb r4,r6` where the target had `lbz r4; extsb r4,r4`: an `int` local loaded just before that statement, used only until the next call, fixed it (99.91 to 100); an `s8` local did not. A global's address set into a saved register in the prologue and used only inside an inlined helper (`lis; addi r31, g_d_GameSettings@l` before the first call) needs a function-top `GameInitVariables *settings = &g_d_GameSettings;` passed to the helper as a parameter. This took records_updateRankingRowRoot from 93.34 to 100. In an unrolled loop that tests and sets `graphicsRelatedArray[...].object->frame`, the array base and the per-iteration handle swapped r6/r7 with a `GraphicsArrayEntry*` local, with a `(UIRecord*)` cast through a record local, and with a direct read through that cast (98.77). Writing the uncast `graphicsRelatedArray[...].object->frame` in full at both uses gave 100 (scoutMissionProgress_update, 99.45). In challenge_buildEndingTeamLists two loops cached `s16 v = LIST_A(i)` (a menu-work array read through a macro) in a block local, and the value and the work-buffer base swapped r11/r12; writing `LIST_A(i)` at each use gave 100 (99.88). The target loaded it once anyway, because nothing between the uses writes memory.
seen: main/main/team_management/check_stars_exit_view, menus/menus/main_menu/main_menu, game/game/batting/batter, game/game/stadium/sta_c1, game/game/fielding/fielder, menus/menus/text_636A4, game/game/hud/hud_scoreboard and 17 more

### Menu work buffer cached in a local, target stores pointer globals through `addi`/`stw 0` → assign from the array, read through the globals
In the menus prologue that sets `lbl_2_bss_1A824C = lbl_2_bss_1A8250` and its siblings, the target keeps each pointer global's address in a register (`addi rX, sym@l; stw rV, 0(rX)`), reads the active port only after every store, and reuses the forwarded value inside the switch cases. A `u8 *w = lbl_2_bss_1A8250` local, with accesses through `w`, folded the stores into `stw sym@l(rY)`, hoisted the read above them and took a saved register. Assigning every global straight from `lbl_2_bss_1A8250` and reading through `lbl_2_bss_1A824C` took fn_2_54BB0 from 86.05 to 86.70, and moving the `item`/`tbl`/`st` initialisers to the declarations then gave 88.03.
seen: menus/menus/dictionary/dictionary

### Array element base in the wrong register, or re-derived at each access → pointer local or direct index, per site
- For a two-dimensional lookup, compute both byte offsets before you adjust the base. In `fielding_setStartingCoordinates`, scale the fielder index by the row size and the hold index by the element size. Subtract two rows after adding the row offset to the base address. Subtracting 2 from the fielder index first swaps r6 and r7 (99.87% to 100% with the late adjustment).
A pointer local keeps one base in a callee-saved register. Indexing makes the target's lis and addi repeat at each access. Where the target keeps one base across a call, a pointer matched (42.4 to 96.83). Where it rebuilds the base at each access, indexing matched. Converting every access in one function gave 43.14, so decide per site. A pointer declared at the top gave 89.86, while assigning it only inside the block that stores through it gave 100. A zero-displacement `lhzx` in the target means no local pointer exists.
If the same registers swap in all branches, check the pointer they share. In fn_800E2C18, advance dst by dstStride after each row in all four cases. A separate destination pointer swapped r8 and r9. In the caller fn_800E32E8, index the plane cursor and keep the horizontal displacement and block width in locals. Check the frame size even when the loop body matches.
A row pointer into a typed table counts as a pointer local. loadLineupCharacters read lineUpInfoStruct through `u8* lineUp = &lineUpInfoStruct[team * 0x24]` with raw offsets, and the lis/addi/mulli of the address came in another order. Declaring the table as roster_data.c defines it (`LineUpInfo[TEAMS_PER_GAME][PLAYERS_PER_TEAM]`) and reading `lineUpInfoStruct[team][k].rosterSlot` at each site matched that block (99.07 to 99.80). A `LineUpInfo*` row local kept the old order.
In sprt flushSpriteLayers, three direct `spriteLayerCallbacks[spriteBufferIndex][i]` uses in place of a `layer` local matched (99.88 to 100). With the local, the address was built before the `currentSpriteList` load and the two swapped r5 and r6.
seen: main/main/model/model, main/HVQM4/hvqm4dec, game/game/fielding/fielder, game/game/camera/camera_script, game/game/ball/ball_fielder_collision, main/main/team_management/team_management and 11 more, main/main/team_management/team_management, main/main/graphics/sprt and 11 more

### Saved-register list or frame size differs from target → compare the prologue, then move the local's scope
The prologue lists the saved registers and frame size. An extra saved register means a value lives longer in the draft, such as a local kept for later use. A function-scope pointer added +3.16 to one function, while the same local at branch scope scored 0.25 lower. Copying a struct into a local and passing its address closed a 16-byte frame gap (0xB0 against 0xC0). Hoisting two locals turned a three-register save into five (stmw r27). A temp used in only one case kept a saved register for the whole function, and moving it into that case lost about 0.75. A base pointer and a walking copy that share one variable shifted the stmw start, so keep them separate. Count the saves before adding another hoist.
seen: game/game/fielding/fielder, menus/menus/dictionary/dictionary, menus/menus/stadium_select/stadium_select, main/Musyx/hw_dspctrl and 8 more

### Index or address sum has a constant in the displacement, or its terms in the wrong order → put the base or constant first
MWCC folds a constant at the end of an index into the load displacement. Put the constant or the base first to keep the add and addi the target shows. `arr[CONST + a + b]` and `3 + scene->firstHandle + cursor` matched, and `arr[i + K]` folded. A macro of the form `[(base) + (scene)->firstHandle + ...]` gained about 6 points unit-wide. Adding the base first moved one table address from 76.48 to 96.70. Take a `%` term before the divide (86.1 to 100). An `s32` loop index in place of `int` kept addi plus lhax and sthx (94.83 to 100). Avoid `(fh + a) + C` and `fh + (port + C)`, since they fold the constant or swap the operands. For target `add rX, fh, port; addi C; slwi 3; lwzx`, a static inline returning `graphicsRelatedArray[index + scene->firstHandle + port]` matched; staged `handle += port; handle += index;` kept the order but coloured fh and fh + port in one register (97.8 to 100). For target `add rX, fh, i; addi C`, write `fh + C + i` (a `(scene)->firstHandle + (base) + (i)` macro): `fh + (i + C)` gave `add rX, i, fh` (99.58 to 99.91, and the twin unit to 100).
seen: main/main/team_management/check_stars_exit_view, main/main/team_management/check_stars_move, main/main/team_management/team_management_screens, menus/menus/stadium_select/stadium_select, game/game/fielding/fielder, main/main/team_management/z_menu, main/main/team_management/check_stars_menu and 11 more

### Call argument loads through an extra copy → pass the expression straight into the argument list
A value computed into a local, or in a separate statement before the call, adds a copy such as lwz plus mr or extsb. Passing the expression straight into the argument list reached 100, where a separate statement gave 91.6. A ternary passed as the last argument was closer than a precomputed local. `cb(n->flags & 8)` put the masked value in r3, where `if (cb && (n->flags & 8)) cb();` gave rlwinm. into r0.
seen: menus/menus/character_select/team_select_ui, game/game/fielding/fielder, Unknown/File_0x800a8cbc.c, main/Unknown/File_0x8003a688 and 6 more

### Call's other arguments in the wrong order or registers, one argument is a `x == 0` flag → pass `x ? FALSE : TRUE`
Both forms compile to the same `cntlzw; extrwi`, but they change how MWCC orders and colours the call's other arguments. In mcard_scene's checkCardTask, `mcardCheckFile(node->chan, ..., saveFileName, cardSerials[node->chan], node->mode1A == 0)` put the serial table's `lis` before the filename's and the table base in r6. `node->mode1A ? FALSE : TRUE` gave the target's order and r0 base (98.95 to 100). About 40 respellings of the other arguments and their locals changed nothing.
seen: main/main/mcard/mcard_scene

### Field or global read after a store or call is cached, or re-read where target reuses a register → measure per site
A cached `u8` status gave 97.58, and re-reading the field at every test gave 100. Reading `g_Ball.AtBat_ContactResult` at its three read sites removed a 7-instruction swap. Separate loads of one global, each in its own local, beat one shared temp (96.21 against 95.89). The opposite also happens: when the target forwards the register it just stored, `dx2 = predX - pos.x` beat a re-read by about one point. MWCC sometimes CSEs a reload back, so measure each case.
seen: game/game/fielding/fielder, game/game/stadium/stadium_framework, menus/menus/character_select/team_select_ui, main/main/model/objinit and 2 more

### Caller registers change, or an argument is in the wrong register → match the callee's prototype and argument order
Check every callee prototype against its definition and the argument's real type. A `u8` prototype where the definition takes `s8` made the argument a separate value and changed colouring across the block. A `u16` parameter changed the caller's registers, so fix the callers in the same change. Declaring a missing third parameter and passing `&table[idx]` matched a function stuck at 93.11 for four passes. A swapped argument pair (texMap and 0) reached 100 once the order was fixed. Parameter order sets load order: moving a float parameter took one function from 90.88 to 99.25, and moving an int flag last took three functions to 100.
seen: main/main/graphics/shadow_blob, game/game/ball/ball_visuals, game/game/batting/star_hit_sprites, menus/menus/character_select/character_select and 6 more

### Extra `li` for a constant argument the target takes from a store's register → the callee has fewer parameters
drawLoadingTipTexture ended with `li r5, 0` shared by the `sth` zeros and the call, ours loaded the zero twice; every respelling stayed at 98.97. The body of DrawSprite_TexObj never reads its third parameter and two other DOL callers leave r5 unset, so the r5 was only the stores' zero. Calling it with two arguments gave 100. Check the callee's body and other call sites before chasing an argument's register.
seen: main/main/ui/transition_portrait_draw

### Local or address set before or after a call differs from target → move it to the side the target uses
A local assigned before a call that clobbers registers can take a saved register. Declare it first, then assign it after the call (82 to 97). Address math placed before a call gave 416 bytes against the target's 464 (46.57%). Placed after the calls, it gave 464 bytes (58.30%). A store the target makes before a call goes above it (81.9 to 100). A saved base pointer must be set before the call, since a set after the call is copy-propagated away. Other addresses the target computes after the call, so test both sides.
seen: menus/menus/challenge/challenge_map_objects, main/C3/skinning/SKNControl, main/main/mcard/mcard_scene, game/game/stadium/sta_c5 and 4 more

### One-use `p = a + b` set before a call is computed after it in ours (`mr r3, rN` missing) → `p = a; p += b;`
MWCC forward-substitutes a local with one definition and one use into that use, even across a call, so `upper = base + off; f(...); g(upper, ...)` computes `add r3` after the call. The target's `add rN` before the call plus `mr r3, rN` after needs a second definition: `upper = base; upper += off;` (also `upper = base + (off = h * n)` with an embedded assignment). Locals, order, casts and types did not stop the substitution. fn_800C07BC went 93 to 99.3, then 100 with declaration order.
seen: main/main/system/merge_sort

### Read-modify-write differs from target → split into two statements, or test +=, -=, and x = x op k
`x = (x & ~m) | b;` gave one load and one store, where the target does `x &= ~m;` then `x |= b;`. That split moved one function from 80.4 to 88.2. Writing `delta.y` as one `=` followed by `-=` matched the target's statement shape. For a field, `frameToStartSwing -= 4` emitted an extra store and scored 94.65, while `x = x - 4` did not. But `p->sizeA += 0.38` beat `p->sizeA = p->sizeA + 0.38` by about 4.5 points on two functions. Measure all three forms on each site.
In `_OSAllocFromHeap`, the target adds the rounded size to two values. Use `used = block - lo; used += rounded;` before `rounded += (u32)block;`. A single expression for `used` changes both destination registers. The split keeps the header size in r4 and the new low address in r7.
seen: debug/debug/test_scenes, debug/debug/debug_camera, game/game/stadium/sta_c2, game/game/batting/batter_ai, main/main/system/memory_stack

### Commutative expression uses the same opcodes in other registers → swap the operands
For `x = (x & MASK) | value`, the same opcodes landed in other registers. Writing `x = value | (x & MASK)` put the loaded value in an allocatable register. It fixed four functions, from 99.27 to 99.47 up to 100, and an adjacent block with them. Try operand swaps of commutative operators (`|`, `&`, `^`, `+`, `*`) before declaration sweeps. A swap inside a pointer-plus-int subscript made no difference. A common subexpression in a shared inputs block ranked last in the target. Check that block's commutative expressions before a declaration sweep.
seen: menus/menus/challenge/challenge_board, menus/challenge/challenge_board, game/game/batting/batter

### `add` operands swapped in `a + b - 1`, every term order and a split `-= 1` fail → group the constant: `a + (b - 1)`
The target had `add rD, rLen, rShift` then `subi rD, rD, 1` for `(addr >> 1) + len - 1`. Source order gave the right registers with the add operands swapped. `len + (addr >> 1)` fixed the operand order but swapped r3 and r4, and `len + (addr >> 1) - 1` reassociated into `len + (shift - 1)`. `(addr >> 1) + (len - 1)` gave the target exactly: MWCC moves the `- 1` back out after the add. When a `+ k` or `- k` term is involved, try attaching the constant to each operand in parentheses.
seen: main/Musyx/hw_dspctrl

### Target keeps one register for a working value, but ours uses a new local → reuse a parameter, loop variable, or existing local
Reusing the `slot` parameter as the loop counter took one function from 93.97 to 100. Writing `row *= 16` on the parameter, instead of `int i = row * 16;`, gained about one point in a caller. Reassigning a parameter for an offset (`handle = handle * 4 + 8;`) gave 99.04, where a fresh int local gave 84.1. A function-scope local that already has other writes can serve as a loop temp and gave an exact loop. For one value used as an index and as a byte offset, `chan *= sizeof(McardChannel)` inside the expression kept one register. A table index set by a switch and a later loop counter in the same callee-saved register are one variable: reusing `i` for both took two functions from 97.84 and 99.64 to 100 (the debug REL copy of the code does the same).
A one-use value whose `extsb` lands in its own register instead of r0 (`lbz r6; extsb r6, r6; slwi r0, r6, 16`) is computed before the store address, so it is a local. A local assigned once is propagated back into the expression and changes nothing; reusing one `s32` for the values of both following stores keeps it.
In ballThrownToEmptyBaseCatchAttempt, trace the last use of joggingSpeed. The target loads it in f3. It uses f3 for both axes and then overwrites f3 with the scaled Z velocity. Store the speed in velZ first. Keep the two unscaled components in block locals. Write the scaled results to velX and velZ. This also puts the 1.1f scale in f5.
In sprt initSpriteSystem, `size /= 2; ... size /= count;` on the parameter, in place of a `half` local, gave the target's one register for both (95.87 to 96.76).
seen: game/game/fielding/fielder, game/game/batting/charge_effects, game/game/batting/batter, main/main/ui/spani_default, mcard/mcard.c, main/main/model/hand_items and 2 more, main/main/team_management/team_management_load, main/main/graphics/sprt

### Scaled index takes an early register where the target gives it the last free one (r8) → `p = p * k` on the parameter
Three minigame_models callbacks compute `idx * 0x90` into r8 and load with `lwzx rD, r8, r0`, so the offset is coloured last, as a variable is. `idx *= 0x90` is substituted into its one use by IRO_UseDef (PropagateOtherSelfAssignments takes `op=` with a constant), and a one-use `off = idx * 0x90` local is forward-substituted by expression propagation. Both leave the product as an expression temporary, numbered after the rest of the statement. `idx = idx * sizeof(Entry)` survives both passes, because an assignment that reads its own variable is never available for propagation. IRO_SplitLifetimes then gives the product its own variable with the lowest virtual register number. Read anything that needs the unscaled parameter into a local first. 97.37, 98.00 and 99.57 to 100.
seen: game/game/minigame/minigame_models

### Load or store order inside a condition or chained assignment differs → assign inside the expression
`if (x <= (p = bound))` loads `x` first and keeps `p` in the same register. The embedded form gave 100 where the separate form gave 98.97. The same idea covers `switch (NODE_U16(item = cur, 0x1C))` (100 against 92.98 for a plain initialiser) and `if ((st = g.gameStatus) == X)` with the local declared last. Chained stores match a target that writes one value into two fields: `a->x = a->y = expr;` took one function from 92.74 to 99.28. `count = hugeAnimStruct.effectCount = 30;` kept `count` live and matched the target's `li`, while `count = 30; effectCount = count;` folded the constant away.

Check the stores after a loop when a maximum and the loop counter use the wrong registers. In menus/challenge/challenge_common `allocMenuAnimBank`, declare the maxima in buffer order (2, 1, 3, 0). Set them to zero in the order 1, 0, 3, 2. Use `field = max = OSRoundUp32B(max);` for each buffer. This puts the counter in r8 and max2 in r5 during the scan (99.27% to 100%). Separate rounding and store blocks gave the opposite registers.

Use the same pattern for the five maxima in main/model/model `allocMinigameAnimBanks` (97.72% to 100%). Add the four per-slot sizes before multiplying by four. Add the shared size once. Store the allocator result in `hugeAnimStruct.animBank` and read the cursor from that field. Assigning the cursor first moved the store past the first pointer copy.

In `setupAnimationModelMemory`, derive the file index from the character index in the scan. Use a separate counter for the four model slots. Test Toy Field mode inside that loop. MWCC moves the test ahead of the loop and reuses one zero register for both paths (85.74% to 100%).
seen: game/game/minigame/toy_field_hud, menus/menus/records/records_screen, debug/debug/debug_camera, game/game/stadium/sta_c2 and 6 more

### Stack offsets of locals or stack-passed arguments are reversed → declare locals in reverse of the target's stack order
In this compiler the first declared local takes the highest stack offset. Declaring `f32 outZ;` before `f32 outX;` fixed two stack-passed rows, and the same swap on register locals changed nothing. Declaring `Mtx local;` before a temp fixed two swapped matrix slots (99.61 to 100). Declaring `toBall` before `fwd` moved one function from 99.82 to 100. For struct arrays, declare `VecXZ a[2]` before `b[2]` to match the pointer offsets.
seen: game/game/fielding/fielder, main/main/ui/ui_draw, main/main/model/model, game/game/stadium/stadium_yoshi_park (now sta_c3)

### Local used in one branch or case keeps a saved register for the whole function → declare it in that block, or measure both
A local used only in one guard moved into it and gained 2.7 points (95.48 to 98.19). The opposite lost points: a `best` temp moved into case 0 of a stadium select lowered the match by about 0.75, so measure each placement. A pointer assigned inside a guard that only gates stores lost a register the target keeps across a call. Computing the pointer before the guard gained 20 points. Two arms that assign one variable from a call share one `mr` in the target. Use an intermediate local set in each arm and one assignment after the merge. When a guard proves a value, write the tested expression, not a literal.
When two saved registers trade places in only one of several similar `case` blocks, one function-scope local is shared between the blocks. In streamHandle the byte offset and the new position were r30/r27 in two cases and r27/r30 in the third. No declaration order fixed it. Declaring the offset inside each `case` block did (99.6 to 100, with the loop index declared before the struct pointer).
seen: game/game/fielding/fielder, menus/menus/stadium_select/stadium_select, menus/captain_select/captain_select and 3 more, main/Musyx/stream

### Zero initialisation emits a li the target lacks, or li order differs → declare at first use, or chain the zero
An explicit `= 0` at block entry emitted a li the target lacks. Declaring the local at its first real use moved one function from 86.44 to 90.60, since the target reuses a register that an earlier value frees. A chained `node->stop = i = 0;` shares one zero register between the store and the index, where separate statements emit two li. `for (i = 0, nCand = 0; ...)` fixed a volatile order. Initialising in the declarations (`int total = 0; u32 i = 0;`) gave 100 on one function, while separate initialisers gave 95.26 to 96.58.
In `fillChallengeOpponentRoster`, initialise the column counter at its declaration. MWCC removes that initial store because the loop starts at column 1. It still assigns the last two counters to r29 and r28 in retail order.
seen: game/game/fielding/fielder, game/pitching/pitcher_stamina.c, game/game/pitching/perfect_pitch_gfx, main/main/frontend/stat_rating, main/main/mcard/save_data and 3 more

### Second zero is its own `li` where the target copies the first (`li; mr`) → count with a local that was already used
- In `starMissionsMinigamesTotalPoints`, reuse the mode index and both mode flags for the opponent search.
  Pass them to the mode check by address. Clear the two counts before the player loop.
  MWCC then copies one zero to the other count and the loop index.
  Fresh counters kept the player pointer in r27 instead of r30.

- If the target loads a model record after storing its three pointers, check the loop over model sources. In `initToyFieldCoins`, the loader processes one model and initializes 30 actors. A loop over the single source record retains all three loads. Reuse the index in the actor loop to get `li r27, 0; mr r28, r27` (95.51% to 100%).
The target loads zero once and copies it (`li r5, 0; mr r6, r5`) into a second counter, or into a strength-reduced offset, where ours loads a second `li`. Give the second counter to a function-scope local that already had a real use earlier in the function (`idx`, `count`) instead of a fresh one: `i = 0; idx = 0;` gave the `mr` in `minigames_pickOpponentsAndLoadStats` (99.57 to 99.75). A fresh local keeps its own `li` at block or function scope, in any declaration order, and with an earlier dead `= 0`. The same reuse changes scheduling too: in `freeFieldingPracticeSetup` a nested index written as one expression computed `mulli team, 0x50` early; `batter = cur[team]; batter = map[team][batter][0];` with one reused local moved it after the first index's address (95.37 to 98.63), where a second local for the slot scored the same as one expression. In `ccs_loadPalaceObjects` a fresh counter for the last loop got its own `li` while the phase's running value reused the previous loop's zero register; counting that loop with the function's `i` gave the target's `mr` for the running value (98.29 to 98.48). In shadow_map `initShadowMaps` the last loop's `i` got its own `li` after three strength-reduced offsets had copied each other's zero; using `i` for the earlier TLUT fill loop as well put `li` for `i` first with three `mr` (98.17 to 98.70). It did not carry to `camScript_runCommands` case 73 (camera_script), where the same macro on the same locals already gives `li` and `mr` in cases 88 and 89, or to `loadDKJungle`. In minigame_hud `minigameHudCcsScoreboard` the reuse gives the `mr` but also moves the counter's colour: sharing the update loop's `i` with the startup loops in another `switch` case brings back `li r19, 0; mr r24, r19`, yet swaps `i` with `scene` across the whole function, so the fresh counter (97.84) and the shared one (99.31) each get half of the target.

When the copied zero is a constant hoisted out of an inlined callee (`li r30, 0; mr r31, r30` where r31 is the callee's `p->life = 0` and r30 the caller's loop counter), no scalar spelling of the counter worked in `starDash_stopAllSparks` (about 40 forms, see its git history). Two forms reach 100. The one in the source (#164) moves the loop into a `static inline` helper that calls the `s8` callee `starDash_stopSparks2`, with the counter copied to an `s8 index` local. The permuter also found that a counter held in an aggregate (`u32 i[1];` with `i[0]` everywhere) gives the copy, because MWCC promotes the element to a register later than a scalar. Try the inline-helper form first.
seen: game/game/minigame/minigame_framework, game/game/practice/free_fielding_practice, game/game/stadium/sta_c2, main/main/graphics/shadow_map

### Saved float register order differs with the same instructions → move the value's first store or use earlier
computeShadowBoundsFromFrustum (shadow_map) had the right instructions with zero in f29 and two parameters in f31 and f30; the target has zero in f31. The values' first uses decided it: one zero store (`pts[0].y = 0.0f;`) written before the four products put zero in f31, and the products then had to be computed in the order near x, near y, far x, far y (24 orders tried, one gave 100). Declaration order and a named zero local changed nothing.
seen: main/main/graphics/shadow_map

### One `frsp` on a negated float the target stores, then subtracts → read the stored field back instead of the local
The target stores `-d` into two points directly, then stores `frsp(-d)` into a third and subtracts that from another value. Writing the third point as a copy of the second (`pts[3].z = pts[2].z;`) and the difference as `c - pts[1].z` gave exactly one `frsp` (93.37 to 96.28). A double local, a cast or reading both operands back gave none or two.
seen: main/main/graphics/shadow_map

### Return value register differs from target → return the variable that holds the value, or the new value
If the target leaves a new value in r3 after a call, return it. Returning the updated global (`return (lbl[0] = lbl[0] * 0x5D588B65 + 1);`) moved one function from 98.89 to 100, where the void version used a dead r0. An argument register reused after a call with no reload means the callee returns that value (88.66 to 99.92). A literal `return -1;` emits li, while the target extends the live register, so return the variable (`return (s8)found;`).
seen: menus/menus/main_menu/main_menu, menus/menus/character_select/character_select, game/game/fielding/fielder, debug/debug/test_scenes and 3 more

### Float register numbers or float load order differ → load operands into float locals, hoist loop constants, sweep float declarations
Comparing `*a < *b` inline gave f0 and f1 swapped (97.78). Loading each into an `f32` local first gave 100. The target keeps loop-invariant `.sdata2` constants in registers across the loop. Hoisting thirteen of them into locals moved one function from 39.20 to 91.48. Long-lived f32 locals take FPR numbers in declaration order, but the best order varies per function. Declaring `dz` before `dx` gave 99.36 to 99.74 on one function and cost another about 0.4, so sweep each function.
seen: game/game/stadium/stadium_framework, game/game/fielding/fielder, game/game/batting/batter_ai, main/main/graphics/camera_projection and 3 more

### Stored `(f32)cos()` reused by an inlined helper takes the wrong float register → `static inline f32` cosine wrapper
`state->rotCos = cos(-angle);` followed by an inlined helper that reads `rotSin` and `rotCos` back: the target keeps the cosine in f4 and loads the sine into f5. With the plain call, a cast or the `COSF` macro the cosine takes f3 or f5 (99.96 to 99.97 over a local at seven positions, chained stores and a double local). `static inline f32 sD_Cosf(f32 x) { return cos(x); }` used for the store gave 100.00, with or without a matching sine wrapper. A helper that does both stores, or takes the angle, did not (98.84 to 99.96).
seen: game/game/minigame/star_dash

### Index or offset recomputed each iteration or each block → compute it once into a local, measure the inline form too
A per-iteration local for `i + const` moved a scene function from 83 to 87.5. A block-scope `int file = index * 0x13 + 1;` before the `if` gave 100, where the inline expression in the call left the work after the branch (69.6). `int fielderOffset = fielderIndex * sizeof(InMemFielder);` fixed a swapped base pair (89.18 to 89.55). An inline row base `(table + row * 6)[col]` scored higher than a pointer local for the same row (96.42 against 93.32). Measure both forms.
seen: main/main/frontend/character_select, game/game/fielding/fielder, twelve-small pass (preloadBatterSecondaryModel) and 4 more

### Global load or table access moves with a static inline helper boundary → move the boundary or pass the global straight in
A static inline helper changes which CSE or LICM temp a struct global's load joins. Moving the boundary changed a base register and fixed every register number in one function. A global passed straight to a static inline loads with one lwz, while a local initialiser gives addi plus lwz. An accessor such as `sceneRecord(node, idx)` that returns `graphicsRelatedArray[firstHandle + idx]` gained 20 to 25 points on three callbacks. When the target computes a table address first, pass the table first to a static inline helper (86 to 100).
In `challenge_showDifficultyAndLineupMissions`, the signed pause-menu flag test needs `extsb.`. A cast alone changes the saved registers. Return the requirement row from one inline helper and the display rule for the character and mission from another. Check the relocations too. Two row pointers can give the correct test but reverse the table loads.
seen: game/game/minigame/bobomb_derby, menus/menus/challenge/challenge_save_select_ui, eleven-small pass (playPlayerSelectedSound), twelve-small-DOL-files pass (model/actor_object), menus/menus/challenge/challenge_common

### Call sits in the wrong place relative to locals or loads → move the call up to where the target has it
The target runs a call before a read or a local that comes after it in source. Moving `getOverlay()` ahead of the locals took one routine from 90.3 to 97.0. Writing a random roll as its own statement before the jitter fields took a function from 93.62 to 97.15, because the target does not keep the jitter in a register once rand runs. Check the call order in the asm before changing locals.
seen: rep_3CE0, main/main/graphics/screen_capture, main/main/system/main

### Two loops in one function differ in counter use → share one counter, or keep two, whichever the target shows
A second loop with its own counter can cost a saved register. A shared counter cut a frame from 540 to 528 bytes, while the target at 552 needed two saved registers, so check which one the target uses. Reusing `i` for the second loop dropped one function from 100 to 98.72. `u32 i` for both loops made the second init an `mr` instead of a `li` (99.60 to 100), while a separate `j = i` copy was 2 points worse. Test a found flag as the index after the loop (`pos == 6`) in place of a separate flag.
MWCC gives a counter shared by several loops a separate register range per loop, and the ranges after the first get their registers before the declared locals. In loadPeachGarden the block loop shared `i` with four other loops and took r17. Its own counter `j`, declared right after `cfg`, took the target's r25. Declared last, `j` scored 99.27.
seen: game/game/fielding/fielder, game/game/stadium/sta_c2, game/pitching/pitcher_stamina.c, game/game/stadium/sta_c4 and 2 more

### Compiler hoists or merges a load or store through a pointer or global → drop const, or use extern volatile
With `const` on point parameters, MWCC hoisted all eight `lha` loads above the conversions. Removing `const` took one function from 52.69 to 100. Removing `const` from a descriptor pointer that the function writes through moved two functions to 100 (85.43 and 94.61). A loop that loads and stores one global twice lost a store without the qualifier (77.90). `extern volatile` kept both stores (88.10).
seen: main/main/ui/ui_keyframe, main/main/ui/spani_default, main/main/system/scene_task_list

### Callee-saved rotation stays wrong after every declaration order → split a sub-expression into a static inline helper
A table, `m`, `i`, and `base` rotation through r28 to r31 held until `actor->drawFlags = (actor->drawFlags & 0xFC) | helper(0, actor, m)` moved into a static inline helper. A 720-order declaration sweep alone did not fix a rotation. In one display-state loop, a separate `j` put the state pointer in r31, and reusing another loop's `i` as the entry count fixed it. Reusing one variable for two jobs can cost a register, so give the first job its own variable, declared first. A three-entry `text_freeBlock` loop moved into a `static inline` helper fixed a base/counter swap that no declaration order, counter width or loop form fixed.
seen: main/main/team_management/check_stars_menu, main/main/model/actor_object, main/Unknown/File_0x8003a688, defence_animation (animateDefence)

### Pointer cursor in a loop adds mr copies or changes colouring → index the array by the loop counter
MWCC creates induction pointers after the declared locals, which changes colouring. In one setup, `counts[i]` instead of an `int* activeCount` cursor gained 1.7%. Pointers stepped in lockstep through a loop leave extra `mr` copies, while `InputStruct* c = &g_Controls[i]` inside the loop matched. Indexed and cursor loops were identical in one draw routine, and the indexed form was easier to read. A `ChallengeTrackingStruct* ch` cursor beside `i` in two loops of a 2.7 KB routine rotated every callee-saved register in both; `g_Challenge.characters[i].field` took it from 98.74 to 99.92, and the compiler still made the `+0x34` cursor.
seen: rep_3CE0, near-miss pass (controller_input), mcard/save_data

### A global's first use sets a different base register → move the first use earlier in the source
In waitingForPitch, moving one `controls = &g_Controls[...]` assignment ahead of a position copy took one function from 91.4 to 99.51. In initializeSounds, `lbl_3_bss_1780[0] = -1;` as the first statement gave r3 and r4 swapped (95.59), and as the second statement gave 100. The first-referenced global took the higher register there.
seen: game/game/pitching/pitcher, game/game/sound/m_sound, game/game/fielding/fielder_ai

### Two-register swap between a tested field and a later read → read the field into a second pointer temp
`track = pipe->currentTrack` as its own pointer temp fixed a two-register swap in two sibling scan functions. A pipe-local form gave 97.75 and 98.27 with the temps swapped, and a separate `track` local gave 100 on both. Dropping that local fixed one function and took another to 63%. Test each function.
seen: main/C3/actor/act, main/Unknown/File_0x80025c58.c, twelve-small-DOL-files pass (sibling scan functions)

### One-use local or temp changes allocation across a routine → remove it and use the field or expression directly
A one-use local in a long routine can decide which register holds a counter or base. Removing one fixed a function (98.94 to 100) by folding the counter into a post-increment in the loop condition. In fieldingPracticeCheckPlayEnd, removing a one-use `state` local moved the routine from 93.925 to 100. Test the field directly.
A u8 `captain` local read before byte stores through `(u8 *)&gameSettings` swapped three registers; reading `g_Challenge.captainCharID` in each compare matched (99.71 to 100), and MWCC still loaded it once.
A `bit = 1 << i` local used for the test and two `|=` in an inlined mask-check helper took a register ahead of the mask (mask r8 and bit r7, target r7 and r9); all 48 declaration and initialisation orders gave the same code. Writing `1 << i` at each use gave 100 (readSaveTask, 99.38 to 100), and MWCC still computes the shift once per pass.
seen: game/game/stadium/sta_c1, practice_modes (fieldingPracticeCheckPlayEnd), main/main/frontend/game_settings_init, main/main/mcard/mcard_scene

### Target recomputes `x - 1` that ours reuses from an earlier CSE → a no-op cast on one operand, `(u8)x - 1`
The star-move code (`translateStarPitchHitIndex(star - 1)`, then `swing = star - 1; pitch = star - 1;`) keeps `star` live across the call and recomputes pitch from it, while swing reuses the argument's value. Ours CSE'd both to the argument. `pitch = (u8)star - 1` (or `star - 1U`) gives a different expression tree and the target's code (96.9 to 100 with other fixes). The same block appears in team_select_ui.
seen: main/main/team_management/z_menu

### Target zero-extends a parameter twice (index register and again at each call) → index with `p & 0xFF`, pass `(u8)p`
gameSettingsLeftRightPressed has `clrlwi r9, r4, 24` for every array index and a fresh `clrlwi r3, r4, 24` at each call, with r4 live to the end. A `u8` parameter, a `u8` local copy, or `(u8)idx` at both sites all CSE into one register (94.45). An `int` parameter with `int port = idx & 0xFF;` for the indices and `(u8)idx` at the calls gave two distinct expressions and 100. A plain `int` index with no mask reached 98.25 (no `clrlwi r9`).
seen: main/main/frontend/game_settings_values

### Local loads into r3 then `mr` to a saved register, target loads it straight into the saved one → move the pointer cast into the declaration
scoutFlagHelp_open passes `currentDrawingItem` to `addGraphicsElementToScene(DrawingSceneStruct*)` and to `text_initializeNewChannel((UnkText988Arg*)scene, ...)` in a loop. A `DrawingSceneStruct*` local with the cast at the loop call gave `lwz r3; mr r28, r3` (95.33). Declaring it `MenuScene*` (or `void*`/`UnkText988Arg*`) with the cast in the initialiser gave `lwz r28; mr r3, r28` (100). The order of the stores and loads before the first call matched too.
seen: main/main/frontend/menu_graphics_load

### Target saves a parameter ours drops, every saved register shifted → check the call arguments for a wrong parameter
synthStartSound saved its `sourceID` parameter (`mr r31, r6`) in the target and later passed `mr r6, r31` to macStart. The draft passed `id` twice, so `sourceID` was dead and every saved register shifted by one (98.04). Passing `sourceID` fixed the registers. A leftover `clrlwi r6, r31, 16` then showed the callee parameter (`allocId`) was u32, not u16 (100). An extra or missing `mr` from a parameter at entry is a hint that the draft uses the wrong argument somewhere.
seen: main/Musyx/synth, main/Musyx/synthmacros

### Parameter masked into a temp, copied with `mr` to a saved register, then masked again → `u32 a = (u8)p; u8 b = a;`
The target had `clrlwi r7, p, 24; mr r27, r7`, used r7 in the first loop, and later `clrlwi r30, r27, 24` for the array index and the call arguments, with r27 kept for a byte store and an `rlwimi` return. One u8 local gives a single `clrlwi`. `u32 voiceIndex = (u8)voice; u8 hwVoice = voiceIndex;`, with the loop compare on the u32 and the other uses on the u8, matched (99.78 to 100). A u16 or s32 first local gave 99.66, and `v = w = voice` with two u8 locals gave 99.61.
seen: main/Musyx/synth_vsamples

### Call result stored with `stwu` after the compare, not `stw; lwzu` before it → `if ((s->f = call()) != K)`
`s->f = call(); if (s->f != K)` stored, then reloaded with `lwzu` before `addis; cmplwi`. Comparing the assignment's value, `if ((s->f = call()) != K)`, gave the target's `addis; cmplwi; stwu` (95.95 to 98.74).
seen: main/Musyx/synth_vsamples

### Int-to-float temp slots of `x = a / k; y = s * x;` pairs swap (s before a) → a later compound `x op= ...` on the same float local
MWCC folds `f = conv(a) / k;` forward into the next use, so `s` is converted (and its stack temp allocated) first. A later statement that reads and writes `f` (`f /= k`, `f *= v`, `f = f * v`) stops that for every earlier pair, which keep source order; pairs after it still fold. In byteWiseMultiply this fixed the slot order (89.38 to 95.81) but was not the original source: reusing one int and one float local for every block matched it fully. Try that first when the blocks repeat (see "Repeated int→float→int blocks" in [floats.md](floats.md)).
seen: main/main/system/sub

### Call result compared with a loaded field, cmplw operands reversed (`cmplw rLoad, rCall`) → assign the result to a narrow local first
`if (mcardCrc16(p, n) != hdr->crc)` gave `cmplw r0, r3` whatever the operand order or casts; the target's `clrlwi r3; cmplw r3, r0` came from `u16 crc = mcardCrc16(p, n); if (crc != hdr->crc)` (99.64 to 100). Prototyping the callee as u32 made it worse (93.27).
seen: mcard/save_data

### Saved product (`t = x * s`) gets the highest float register, target's the lowest → save the value (`t = x`) and multiply inline
Instruction order identical, but a named product temp living across several statements gets f7 where the target has f1: MWCC colours named locals last. In a rotation `m11s = m[1][1] * s; ... m[0][1] = m[0][1] * c - m11s;`, saving the element instead (`f32 m11 = m[1][1]; ... - m11 * s`) keeps the same schedule and gives the products expression-temp registers (99.33 to 100 for two functions). Operand order still matters: `s * m11` gave 99.87. Declaration order and which variable holds the product changed nothing.
seen: main/main/model/bone_matrix

### Entry `mr` copies of parameters come after the first loads in the target → `void*` parameters with typed locals
A typed parameter is copied to its saved register ahead of the first loads. A `void*` parameter assigned to a typed local (`sBone* bone = node;`) is copied as an ordinary statement, so the loads schedule first. ACTBuildBoneChainMatrices went from 97.82 to 100 with all three parameters `void*`, the locals declared last in the order mtx, bone, actor. In ACTBuildBoneMatrices only the second parameter is `void*`, and the first field read goes through the parameter itself (`flags = ((sBone*)node)->blendFlags;`), which put the `lhz` ahead of the `lfs` (99.04 to 100). Same-typed copies are folded and change nothing.
The same lever fixes a parameter that takes a saved register below a loop counter when the target has it above (table r28 and counter r29, target r29 and r28, same instructions; about 90 declaration, loop and inline forms gave the same code). A typed local declared before the counter and initialised through a cast that is not a no-op (`ActorObjectTable* actorTable = (ActorObjectTable*)(void*)table; s32 i;`) is a new variable, so it is coloured in declaration order: drawActorTableShadows 95.00 to 100. Declared after the counter, or as `&table[0]`, `table + 0` or a plain copy, it changes nothing. It suggests the original parameter was `void*` or another type; where the prototype is in a shared header, the cast in the local keeps the header as it is.
seen: main/C3/actor/act, main/main/graphics/shadow_map

### Parameter is copied to a second saved register before a loop (`mr r31, r30`) → match its type to the callee's, `int` against `s32`
ACTGetVisibility passed an `int slot` to `checkObjectVisibility(s32 slot, ...)`. `s32` is `long`, so MWCC makes a converted copy with its own register and hoists it out of the loop. Declaring the parameter `s32` removed the copy (98.69 to 99.77), and swapping two initialised declarations finished it.
The same split shows on a `u8` parameter passed to several callees: its zero-extension is reused only between uses converted to the same type. In mapModels_setupActor, prototyping setHandModelAttached and bindObjectHandPose with `int` (bindObjectHandPose is defined with `int index`) let one `clrlwi` serve the last three calls, 99.79 to 99.96.
seen: main/C3/actor/act, menus/menus/challenge/challenge_map_models

### Saved-register pair swapped in both copies of an inlined helper, instructions identical → an `s32` copy of the `int` parameter for a late use
loadPoolCharacter inlines one effect loader twice (index 0 and index `slot`) and had r29/r30 swapped in both copies. The tracer's search found one exact edit: one more neighbour for a temporary in the first copy. The matched twin loadSingleCharacter has that neighbour: a fourth parameter used only by its last call. `s32 objIndex;`, assigned `objIndex = slot;` after the first early return and passed to that last call, is a separate value that lives through both copies, shares slot's register and leaves no instruction: 99.58 to 100. An `int` copy folds into the parameter and changes nothing; assigned as the first statement, it swaps the entry `mr` copies (99.93).
seen: main/main/model/model

### Long sum adds its first term last → put the constant or pointer first in the sum
MWCC holds back the first term of `a + b + c + ...` and adds it at the end. In the target's `a + b + ... + f + round + sizeof(Actor)`, `sizeof(Actor)` is the first term in the source. A pointer plus several sizes needs no parentheses: `(u8*)base + a + b + c` gives `(a + b + c) + base`. A rounded size computed in the middle of the sum went into its own local first (ACTCreate, 96.64 to 98.11; moving the pointer assignment above a store gave 100).
seen: main/C3/actor/act

### Caller-saved registers differ around a loop and no declaration order helps → name the loop-invariant the compiler hoists
`if ((f >> 12) < (1 << (no + 1)))` in a counted loop hoists `f >> 12` into a compiler temporary, which is coloured apart from the locals: DoSetPitch had every instruction right and stayed at 97.74 over all 720 declaration orders. Assigning it to a local before the loop moved the other values into the target's registers, and the declaration order then settled the rest. The last r0/r4 swap there came from a `(u16)` cast on both uses of a shared `x >> 24`, which emits no mask.
seen: main/Musyx/synthmacros

### Stored value that is used again takes a higher register than the base address, target's a lower one → take it from the store: `x = a[i] = expr;`
allocAramHigh had every instruction right, with the base, the array address and the new value in r5/r6/r7 against the target's r6/r7/r5. About 700 declaration orders, helpers, types and index forms did not fix it. `new_val = data.values2[data.count2]._00 = base - size;` did: the value of an assignment is a compiler temporary, numbered after the base address, and new_val becomes a copy of it. The reverse chain, `a[i]._00 = new_val = ...`, computes into the local and changes nothing.
seen: main/main/file/aram_stack

### Constant before a branch MWCC folds to `b` is in r4/r5, not r0 → the dead arm tested something that needed a load
MWCC folds `li rZ, 0; cmplwi rZ, 0; beq` to `b` and deletes the dead arm's code after register allocation, so a load the arm made into r0 is gone but still pushed the zero off r0. captainSelect_handleInputs clears two debug-menu flags and then tests them. When the dead arm tested the flag it had just cleared, the test reused the zero's compare and the zero stayed in r0 (99.93). Testing a button on the input there instead gave the target's r4 (100). The bytes cannot show which value was tested.
seen: menus/menus/captain_select/captain_select

### Stores to `a[p->field]` hoist each element address into a saved register → read the index into a local first
drawUIRing closes its ring with six stores like `arrA[block->discSegments].y = arrA[0].y`. Ours hoisted `&arrA[0].y` and the other bases to the prologue and kept them in saved registers (`stmw r14` against the target's `r18`). `segments = block->discSegments;` followed by `arrA[segments].y = ...` computed them in place (89.46 to 93.01, and drawUIAnimRing the same way).
seen: main/main/ui/ui_draw

### Strength-reduced walk pointer gets the lowest saved register, target gives it r31 → cast the scene local inside the loop
gameSetup_update loops over two ports and reads `gameSetUpStep` at `+0x5d` and `+0x31` through one walk pointer. The target gives the walk r31, then the scene r30 and the port r29, with the hoisted global bases below them. Every order of the function-scope declarations left the walk at the bottom (99.19). Keeping `DrawingSceneStruct *item = currentDrawingItem;` outside the loop and declaring `MenuScene *scene = (MenuScene *)item;` at the top of the loop body, with the case bodies as `static inline` step helpers, matched it (100). A decomp-permuter run found it as two copies of the scene pointer made inside the loop.
seen: main/main/frontend/game_setup_screen

### Equal call argument kept in a saved register across two calls, target recomputes it → give one copy other signedness
gameSetup_init passes `i + 2` to two `overrideUIPartTexture` calls in a row. Ours computed it once into a saved register; the target has `addi r7, r15, 2` before each call. Operand order, `2 + i` and splitting the loop did not change it. Writing one of them `i + 2U` (or `(u32)(i + 2)`) keeps MWCC from merging them (99.23 to 100). Both unsigned merges them again. Look for a cleaner source that gives the two expressions different types before using this.
seen: main/main/frontend/game_setup_screen

### Saved-register rotation from a long-lived cached local → read the global directly in one branch
characterSelectBPress cached `Static_Stats_Tables.captainSelectedID[port]` in `cap` and used it again in a late branch, so `cap` lived across most of the function and pushed `port` out of r31. Reading the global directly in that branch shortened `cap`'s live range and fixed the whole rotation (98.67 to 99.67). When a rotation survives every declaration order, look for a cached value whose last use is far from its others.
seen: menus/menus/character_select/character_select

### A later `= 0` copies an earlier zero register (`mr rX, rZ`), ours has `li` → a local array cleared by a loop
stadiumSelectControls' right wrap `if (v == 6) v = 0;` copies the zero from a `li r6, 0` in the block before it. The function copies its input into `u16 pad[3]` after clearing it with `for (i = 0; i < ARRAY_COUNT(pad); i++) pad[i] = 0;`. The variable index keeps the global optimizer from making `pad` scalars. The backend then unrolls the loop and moves the array into registers after its constant propagation, so the cleared elements' `li` is still live when the second value numbering turns the wrap's `li` into `mr` (99.84 to 100). The dead load of the unread `pad[0]` survives for the same reason until the peephole pass after colouring deletes it, and it moves the input address `add` from r3 to the target's r5. Without that load, or without the loop, the `add` stays in r3.
A zero in a scalar is folded into a `li` in every form, also under `#pragma opt_propagation off`. Two reaching definitions give the `mr` but a `li` on each path. A clear with constant indexes is dropped as dead, both as three stores and as characterSelectControls' `pad[0] = pad[1] = pad[2] = 0;`. A `u32 i[1]` counter promoted late gave the copy in starDash_stopAllSparks (second-zero entry above).
seen: menus/menus/stadium_select/stadium_select

### Float load order and registers far off in a function that casts a `void*` parameter → type the parameter instead
drawUIAnimDisc took `void*` parameters and cast them into locals (`Mtx` and a draw-block pointer). Typing the parameters as `Mtx mtx, UIDrawBlock* block` and dropping the cast locals moved it from 87.58 to 98.30, because the extra copies changed float load order and allocation. In setUIPartField, using the data parameter directly instead of a local copy put the parameters in the target's registers. Before chasing registers, check that parameters have their real types and are used directly.
seen: main/main/ui/ui_draw

### Two floating-point values swap registers in sibling cases → cache one operand inside the subtraction
In cases 5 and 7 of `camScript_updateView` and `camScript_snapView`, the target keeps the depth in f3 and the contact X coordinate in f4. Use `stepX = (hitX = g_Ball.ballPosition.x) - g_Ball.pastCoordinates[0].x;`. Reuse `hitX` in the projection. A separate assignment to `hitX` leaves seven instruction differences per case. Compare each case independently. A candidate can fix one pair and move a different pair.

Use the same pattern for a shared divisor. In `wallJumpInitialization`, store the apex coordinates first. Keep X in a block local. Assign the path distance inside the X division and use it again for Z. Keep the two quotients in locals on the left of the scale products. Reversing the multiply operands changes two `fmadds` instructions. Reading every apex value straight from `getBallFuturePath()[frame]` also matches (floats.md), and that is the form in the source.
seen: game/game/camera/camera_script, game/game/fielding/fielder

### An inlined sort moves one cursor to the wrong register → pass the local count by address

In `updateAndDrawSparkParticles`, typed particle nodes fixed most differences. The sort cursor still used r22 instead of r26. A static inline sort with a count parameter moved the cursor to r26 but moved the count to r29. Pass the address of the caller's local count instead. The countdown then uses r21. Keep the live group count separate. Only the particle removal loop changes that field.

### Same inlined step lands in one register in the first copy and another in the later ones → one local with an earlier use holds it
IRO_SplitLifetimes (mwcc-tools `gc2/src/optimizer/IROUseDef.c`) gives a local's earliest range the local's own object, and every other range a new temporary, latest first, one variable at a time. Three copies of an inlined helper therefore number copy 1's last range, copy 1's middle range, copy 2's last range and so on, below every other inline local. In DoScaleAnimation the opposite-branch step took f31 in the first copy and f29 in the other two, and the arc step took f29 everywhere. That is the order above, so both steps had to be later ranges of a local that already held something: the cosine of the angle. A separate `step` local, a modified by-value parameter and a step stored through the caller's pointer each gave another order. `x = x * k` becomes `x *= k` and joins the two ranges, so a parameter scaled in place does not split there.
seen: main/C3/anim/animPipe

### Inlined copies of a value: a constant takes f0 although its live range is short → count the coalesced copies, call the helper one inline level deeper
Copies of one value merge in program order, and the lower virtual register number stays as the group's node. Each node that led the group at some point still counts in the degree of every value live across it, so a chain of falling numbers (time 103, weight 101, weight 91, eased time 81, weight 71) costs five neighbours. In DoScaleAnimation that left 1.0f at degree 32 in one copy, one too many, so it missed the first simplify pass and was coloured first. Inline levels are numbered one after the other: calling the quaternion helper through a wrapper moved its locals below the eased time and dropped one link. A helper that returns each result directly, in place of a result local, drops one more. Mind the other direction too: wrapping the time or easing helper instead put the group below another second-pass value and swapped those two.
seen: main/C3/anim/animPipe

### One operand of a repeated expression is coloured late, its siblings early → pass the output pointer through a cast
The opposite branch of SlerpQuat stores -y, x, -w, z of `to` into `out` after a dot product has read all four. In the target only `to->y` behaves as a common-subexpression temporary (coloured last). The other three are ordinary loads, so the optimizer saw the first store to `out` as able to change `to`. With `&resultQuat` substituted for `out` it knows the object and keeps all four. A pointer cast in the wrapper, `(Quaternion*)result` on an `f32*` parameter, stays in the inlined tree and hides the object, and the backend's value numbering removes the extra loads again. A local copy of the pointer does the same but has no reason to exist in the source.
seen: main/C3/anim/animPipe

### Two scout flag counts trade registers in a loop → separate the byte input from the signed difference

In `teamManagementGraphics_battingOrderScreen`, keep the required flag count as an s8 in the caller. Pass it and the tracking record to an inline helper. Copy the count to an s32 local, then subtract the signed achieved count. This keeps the required count in r19 and the difference in r26. Moving the subtraction into the caller changes the registers for the global addresses as well.
seen: main/main/team_management/team_management_screens

### Three registers rotate in a nested search → pass the cursor by address and advance an entry pointer
In `minigames_pickOpponentsAndLoadStats`, the outer loop assigns each slot.
The middle loop skips opponents that the inner loop finds in the list of used characters.
Inlining only the duplicate check gave the duplicate index r8.
The entry pointer and the pool index used r9 and r10.

Put the middle loop in a second inline helper. Pass the pool cursor by address.
Keep a local index and advance an entry pointer with it.
Pass that pointer to the duplicate check. Return the index to the slot loop.
This gives the entry pointer r8, the pool index r9 and the duplicate index r10.
seen: game/game/minigame/minigame_framework

## Repeated loops swap the index and the entry pointer

Check the type of the outer counter before moving the inner locals.
In `drawScene3D`, use an `int` for the scissor mode. Give each overlay
loop its own `u16` index. Share the entry pointer across all three loops.
A shared index swaps r24 and r25 in the last two loops.
seen: main/main/model/model

## A byte load and a later word temporary

In `teamManagement_animateSwap`, the stance and the game mode have separate lifetimes.
One word local holds each in turn. Keep the fielding arm in a separate
word and cast it to `u8` at the multiply. This gives the combined mask
and shift. For the superstar icons, pass the selected base and the player
index separately to the inline record lookup.

## Signed loop bounds in an inline helper

In `teamManagementShowScoutFlags`, the compiler loads the flag count
and extends its sign in the same register. Read the byte through an
`s8` view and store it in an `s8` local. Casting the value after an
unsigned read uses a second register. Declare the two loop indices
before the flag and the count to keep the outer loop registers in order.

### Loop counter, count and base pointer in the wrong saved-register order, declaration order changes nothing → reuse an earlier local for the later live range

MWCC gives a local's second, separate live range its saved register before the function's other locals. When several locals have a second live range, those ranges go in the order of each local's first use in the function. Their declaration order and the order of the second ranges do not matter. Locals with one live range follow in declaration order. The first live range of a reused local comes after them and takes the lowest saved register that is free. Scratch tests with two to four locals, each used twice, showed this.

In ui_draw's two element updaters, the target keeps case 3's destination, the keyframe loop counter and case 3's count in r23, r22 and r21 (drawUIKeyframeElement), above `frameVal`, `curTime` and `part`. Writing the case 2 and case 3 copies in the loop with one function-scope `n` put the count in that group. It also removed an `mr`: with a count used only in case 3, the count was loaded into r4 and copied. Counting the keyframe loop with `i` from the earlier key search put the counter in the group, above the count. Case 3's destination needs a local whose first use comes before `i`. The `keys` pointer, free after the key search, gave the target's order: 97.62 to 98.04 in drawUIKeyframeElement, 96.39 to 97.00 in runUIElementAttachCallbacks. The destination recomputed as `(u8*)&frames[i] + 4` at each use gave 94.03.
seen: main/main/ui/ui_draw

### Loop pointers and bounds of a record walk take saved registers in the wrong order → index the record and write loop-invariant bounds inline

MWCC gives its own temporaries saved registers before the declared locals: strength-reduced pointers and loop-invariant values moved out of a loop. A walking pointer (`idx += 2`) or a bound (`end = start + size`) declared as a local is coloured with the locals, so it lands below them. In setUIPartField (ui_draw), the target colours the index pointer, the value pointer and `start + size` above the hoisted parameter sums. Each of these changes gave one of them its register:
- Read the record by index, `((u16*)rec)[k + 4]`, in place of a walking pointer. The code is the same (`mr rX, rec` and a load at offset 8); only the register differs.
- Write `start + size` at each use in place of an `end` local.
- Index the value array off the record, `&((u32*)(rec + sizeof(UILayoutDelta) + indexBytes))[k]`, with only the byte count in a local. A `u32* values` local adds an `mr` that copies it into the loop pointer.
- Count the second loop with its own counter. A shared counter's second live range is coloured early (the section above), and the target colours this counter late.
- For `memcpy(blk, src + (word - start), end - word)`, the target computes the size first and keeps `word` in r4. `n = end - word; word -= start; memcpy(blk, (const u8*)src + word, n);` gives that order. Computing the size into `n` before the call without changing `word` still computes it last.
setUIPartField went from 96.92 to 100.
seen: main/main/ui/ui_draw

### Saved registers or spill choice differ around a loader's object loops → carry `entry = ++o` beside `o`
The stadium loaders write type fields through a second pointer: `entry = o;` before the loops, `((CastleHazardObj*)entry)->hazardType = ...` inside them, and `entry = ++o;` at the end of each object (loadWarioPalace, loadDKJungle). entry never interferes with o, so it takes o's register and its copy disappears, but it adds a neighbour to every value live across the loops' calls, which changes the simplify order and the spill choice. In loadBowserCastle, carrying entry through the thwomp, fire and pad loops gave 99.85, and a u32 padSlot that had been spilled (97.12) then kept a register while the settings address spilled as in the target (100). Carrying entry through the first two objects or the tail loop as well scored 95.16 to 99.72. A pointer used only before the loop's calls takes a volatile register and changes nothing.
seen: game/game/stadium/sta_c1

### Wrong value spilled in a loader and only a coalesced node fixes the replay → drop table pointer locals, count with one shared counter
loadDKJungle spilled a one-use u8 local that the target keeps, and no declaration order, helper or typed copy helped. The draft had one pointer local per config table (`barrelCfg++`, `klapCfg++`), a separate induction variable for the actor index and loops that counted with the result itself. The match has none of them. `barrelPlacements[i].usedFlag` written out in each loop lets IRO make the table address and the walk; those temporaries coalesce, stay in the interference graph as extra neighbours, and take the registers between the loop's other temporaries. `entries[barrelBase + i]` with a u8 base set from `idx = 0` gives the actor index its own register. `for (i = 0; ...) { if (end) break; count++; }`, as in loadYoshiPark, makes later uses of `i` compiler temporaries, so a loop zero is shared with a store (`li; stb; mr`).
How it was found: score candidates by instructions that differ with register numbers masked, ahead of the match percent, and replay the first colouring round for each. The percent went down (99.40 to 98.29) on the way, because one spill renumbers the whole function. When a spill is one neighbour short, look for a local the compiler would have made itself before adding one. A replay that needs one more or one fewer temporary in a block range can also be met by a one-use pointer local there (`act = getJungleActor(idx);`).
seen: game/game/stadium/sta_c5

### Register pairs swap in a loop that passes a cast to an inlined helper → assign the cast to a typed local and pass that
The simplify pass in gc2 Coloring.c scans vregs in number order, so a value's number decides in which pass it releases its neighbours. In loadWarioPalace the locals and their per-loop splits were numbered from r33 to r96, the IRO's temporaries after them, and the inlined chomp_resetForInning's local (`PalaceChompObj* obj = chomp;`) came out as r213, between i (r82) and the hoisted chomp_update address (r476). It released the two hoisted addresses one pass before i and the effect walker, so two register pairs came out swapped. A typed local in the caller (`chomp = (PalaceChompObj*)entry;`, the Chomp fields written through it, and `chomp_resetForInning(chomp);`) makes the same copy r34, and the function matched (99.95 to 100). Where the local is declared made no difference.
To find such a value: replay the round from the raw trace (diagnostics.md), move one vreg at a time to other scan positions, and compare the whole colouring with the target's. Only the copy's move gave all 1,127 colours.
seen: game/game/stadium/sta_c2

### Ternary result computed in a temp and copied into the local at the join, target writes the local in each arm → make the local a struct field
fn_800E423C stores its spilled mode flag in each arm of `bit ? 1 : 0` (`li 1; stw` before the test, `li 0; stw` in the zero arm) and reloads the 1 as the mask shift. A plain local takes the value in r5 and stores it at the join, whatever the form: ternary, if/else, getBit, an out-parameter inline. A field of a local struct coalesces: `struct { BOOL flag; } mode; mode.flag = readTagBit(...)` gave 98.48 to 100. MWCC scalarizes the struct, and the field's temp takes the result directly.
Under GC/1.2.5 a struct whose second field is `s32` (signed long here) is not scalarized and stays in memory; `int`, `u32` and a single `s32` field are. The struct's bytes still count in the frame: a two-field `{int value; int count;}` left every spill slot 4 bytes high, the one-field struct did not.
seen: main/HVQM4/hvqm4dec

### Target copies a temp into the local at the join (`mr r30, r3`), ours does not → assign the local on both paths
GC 2.6 coalesces two virtual registers only when both are compiler temporaries, so a copy into a named local or parameter stays as `mr` (the reverse of the entry above). An if/else that assigns one local on both paths becomes `local = c ? a : b`, which computes into a temp and copies it at the join. A value returned through an inline (`dirty = check(dirty | changed, v)`) became a split-lifetime temp instead (r6, no copy). In DrawSprite, `check(&dirty, changed, v)` with `*dirty |= changed;` on both paths gave the target's `or r3, r30, r3 ... mr r30, r3`. A later test that also returned `dirty` split it again, so it passes the vertex count; with a second header pointer, 99.76 to 100.
seen: main/main/graphics/sprt

### Byte loads and the state pointer of an unrolled loop's remainder take each other's registers → read the bytes with `*src++`, not `src[0]`, `src[1]` and `src += 2`
fn_800DFDD4 (GC/1.2.5) reads a two-byte header for each channel. With `u8 lo = src[1];`, `src[0] << 8` and `src += 2;` the eight-times unrolled part matched, but the remainder loop gave the state pointer r10 and the bytes r9/r6, where the target has r6 and r10/r9. `u8 hi = *src++; u8 lo = *src++;` compiles to the same instructions (`lbz` at 1, then at 0, one `addi r3, r3, 2`) with the target's numbering (99.88 to 100). A walking state pointer, the byte locals at function scope and other byte types changed nothing. A combined `s32 v = (src[0] << 8) | src[1]` gave the target's pointer register with other instructions.
A test file holding only that loop reproduced the difference and compiled in under a second, so it was faster to try forms there than in the unit.
seen: main/HVQM4/hvqm4dec

### One call of an inlined transform computes its rows in another order than the others → write every call's result to one shared local
The IRO forwards `x = expr` into the statement that reads `x` when nothing between them kills what `expr` reads and `x` has one read left in the block (`IRO_ExpressionPropagation` in mwcc-tools `gc2/src/optimizer/IroPropagate.c`). The count takes in every later read of the variable in the block, also reads after `x` is set again. A forwarded row is computed at its store, after the rows that were not forwarded. drawUIAnimDisc transforms three points with MultVecRound. With `s32 x, y, z` locals inside the inline, each call's `x` was forwarded (the `dst->x` store kills `y` and `z`), so every call computed rows 1, 2, 0. In the target only the second call and the loop do that; the first computes rows 0, 1, 2 and stores after all three. Writing every call's result to one function-scope `Vec3i r` gives the first call's `r.x` two reads in the block, its own store and the second call's, so it is not forwarded; the second call's is. Out-parameters or the rows written out into shared `s32` locals gave the same code. Setting `pt` after the first call's stores, the order drawUIDisc uses, then moved the 128.0f load after the transform and gave it f3 as in the target. 98.63 to 100.
seen: main/main/ui/ui_draw

### Target computes one call's `&local` argument before the others (`addi r5, r1, X` first) → pass a pointer local set before the loop
For a call, the code generator sets the argument registers in order, so `f(quad, m1, (s32*)&block)` gives `addi r3`, `addi r4`, `addi r5`, and the scheduler keeps that order. In drawUIKeyframeElement the target sets r5 (the block) first in case 1, and r6 first for SetSpriteRect in cases 4-7, while case 2 passes `&block` in order. A local can't do it in the same block: the IRO forwards `p = &block` into its use. A function-scope `corners = (s32*)block.corners` set before the part loop and passed to those two calls is live across the loop, so the first colouring round spills it. Its value comes from one `addi` from r1, so the spill code puts a copy of that `addi` before each use instead of a load (`rematerialize_spilled_register` in gc2 SpillCode.c). The call then copies the value with an `mr`, which the scheduler takes before an `addi` of the same height (opcode rank), and the rematerialized `addi` takes its place. 98.04 to 98.37. Where the assignment goes changes the schedule of its block: at the top of the function it moved two stores in block 1 (98.34).
seen: main/main/ui/ui_draw

### A one-use value should take a named local's low number, ours folds it into the expression → assign the local twice
Named locals are numbered below the code generator's temporaries and coloured after them. IRO pastes a local that is set once and used once into its use, so its value becomes a temporary. In movie_getWorkSize `texSize = pixels << (format + 1); size += ALIGN32(texSize) * 2;` gave the shift a new temporary (77.1). `texSize = pixels << (format + 1); texSize = ALIGN32(texSize); size += texSize * 2;` kept the shift in `texSize` and matched. The statements must also follow the target's running sum: video, texture, audio, blocks, frames.
seen: main/main/movie/movie

### One `li` zeroes two locals in the target, ours has a `li` for each → make them members of a local struct
Value numbering reuses a `li` only when both registers are compiler temporaries (`isCSEop` in mwcc-tools `gc2/src/optimizer/ValueNumbering.c` tests `first_fe_temporary_register`), so a named local always gets its own `li`, chained or not. The members of a local struct or array are made into temporaries, and so are an inlined helper's locals. In applyMorphTrack (`li r3, 0; stw; stw`) `u32 extraVal; Node* nodes;` as locals gave two `li` in every spelling, and as members of a `MorphSource src` filled by a `static inline` helper gave the target's one. The spill slots showed the same thing: they are handed out in ascending virtual register order, so in one spill round the named locals come first and the temporaries after them. There `size` had a slot above two loop temporaries, so it was a struct member too.
seen: main/main/model/morph_tracks

### Operands of a commutative `fmuls`, `fmadds` or `mullw` swapped, both source orders give one result → change an operand's cost
`optimizecomm` (mwcc-tools `gc2/src/frontend/CExpr.c`) puts the operand with the lower cost on the left, and swaps nothing when they are equal. A variable or a constant costs 1 or less, `*p` costs 1, and an operation costs one more than its operands when those are equal, otherwise the higher of the two. So `*(u16*)(srcB + off) * w` always becomes `fmuls f0, w, x`, whichever way it is written, and the target's `fmuls f0, x, w` means that x was cheap: `u16* b = (u16*)(srcB + off);` and then `*b * w`. In applyMorphTrack the same rule gave `ratio` a local (`fmadds ratio, diff, a`), `start` a local, and `elemSize * comps` written out in each product. The right operand is evaluated first when the costs are equal, which also gives the order of two loads or products in a sum.
seen: main/main/model/morph_tracks

### Loop cursors take volatile registers after the loop's other values, target before → index with a counter from 0, no cursor locals
A pointer or index local that the source steps itself (`*pa++`, `dst[di++]`) is a named local: low number, coloured after the loop's temporaries. When the source indexes with a counter (`a[i]`, `dst[comps * (start + j) + i]`), the loop optimizer makes the cursors, and its temporaries are coloured first; the inner loop's are the oldest. The counter itself vanishes. In applyMorphTrack both forms gave the same instructions. The cursors were also the nodes whose removal let the saved registers simplify, so this change moved eight saved registers to the target's (244 to 199 rows). To keep the backend's 2x or 4x unrolling, count another local down: `for (i = 0, c = comps; c > 0; c--, i++)`. `i < comps` gives the optimizer's 8x unrolling.
seen: main/main/model/morph_tracks
