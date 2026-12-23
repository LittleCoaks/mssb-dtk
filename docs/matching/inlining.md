# Inlining
Matches where MWCC does or does not inline a same-file helper, and the source shape that gives the target's call or copy.

## Index
- How MWCC decides: the 30-statement test, the cost limit and the 7,000 budget, with examples
- Target keeps a bl to a helper our build inlines → find the source shape that keeps the call
- Hand-copied helper body scores low at its call sites → call the real helper
- Empty stub callee is inlined away with its call → implement the callee
- Plain call's bl count or byte size differs from target → compare bytes, then copy or keep
- Target repeats a matched function's body → call that function, then score both forms
- Helper gains at one call site and loses at another → score each site and every caller
- Standalone and inlined copies need opposite declaration orders → static inline copy for the caller
- Standalone copy wraps an inline, or `inline` drops a symbol → real function, called by callers
- Our build emits a helper symbol the target lacks → make it static inline
- Constant argument folds in our build but not the target → define before use, or use a macro
- Inlined copy colours registers differently → write the pointer or index as the copy does
- Callee over the auto-inline size limit stays a bl → split it or copy the body
- Helper inlines or stays a bl by its place in the file → move it above or below its caller
- No bl to a function anywhere in the target → call it from the caller that inlines it
- Block shared by several callers, or by one branch → one function or static inline
- Inlined arguments land in swapped registers → declare parameters in the target's order
- Library abs or fabs leaves a bl or changes temps → ABS macro or two-statement form
- Inlined copy differs in statement order or expression form → match the inlined copy
- Zero pair or low stack slots in a block → the target inlined a helper there
- Static inline helper stays a call, or args swap registers → use a macro
- Loop counter or pointer register swapped after inlining → loop inside a static inline
- Helper vanishes into its caller at -inline auto → declare its local inside its loop, or write the loop as for(;;) with break
- Inlined helper hoists an address into an extra register → use the caller's pointer type
- Field stores sit between inlined blocks → split the helper around the stores
- Helper inlines into the next caller because its other callers are stubs → fill stubs in order
- Callee gets a crclr cr1eq marker before its bl → declare the callee variadic
- Search result kept in its own register with the sentinel set before the loop → static inline helper that returns i or the sentinel
- Argument setup before a bl differs from the prototype → match the prototype's type
- Unused call result looks redundant → keep the call
- Predicate or lookup moved into a helper drops the score → keep each test in its branch
- Extra `mr` copies an inline helper's pointer result into the caller's variable → assign NULL to the parameter in the null branch
- Inlined helper re-reads fields its caller already loaded → drop const from the pointer parameter
- Recursive function inlined into itself one level fewer than the target → walk the parameter, not a copy
- Saved value and the address it is stored back to swap r30/r31 → move the block into a static inline taking the struct pointer
- Loop counter sits first in one copy and last in the other → give one copy its own counter, and read the globals directly
- Loop index and element pointer swap r30/r31 in a table loop → one element local, body in a static inline, one test through the array
- Address temp such as `&p[1]` takes the highest register in an inlined copy, the lowest in the standalone → pass it to a static inline helper
- `a->prev->next = a->next` loads next before prev, target loads prev first → read prev through a static inline getter
- `&arr[1]` of a stack array is numbered before the pointer locals, target after → fill it in a static inline
- Each inlined copy of a helper adds its own stack temp, target has one → pass the temp in by pointer
- Array lookup inside a loop gives `addi idx,4; lwzx`, target `add; lwz 4(r)` → getter that returns the array
- Pooled data base and the parameter swap r30/r31 → compute a call argument in a static inline getter
- Two field stores repeated in both arms of an if swap registers → one static inline setter called in each arm
- SDK caller inlines one call to a helper and keeps another as a bl → port the SDK's layer of static helpers
- Last pair of temporaries swaps registers after copy propagation → inline getter with an s32 parameter
- Float registers permuted in one expression → identity inline around it
- Inlined helper copies the caller's variable into r3 before storing it → read the parameter, bump a separate local
- Local coloured after a loop's induction pointer → produce it in a static inline getter or helper
- Getter's pointer still coloured after the induction pointer when the loop starts right after it → take the address of the embedded struct, or cast the getter's return value
- One block's order differs only by a post-allocation reschedule → pass the inlined helper's argument through a typed local

## How MWCC decides
Read from the compiler (GC/2.6, `CInline.c` in mwcc-tools' source) and checked against the tracer in game, menus, debug and DOL units. For each call to a function whose body it has, the compiler makes three tests.

1. **Candidate.** A plain or `static` function is a candidate if it has at most 30 statements and at most 1,024 bytes of locals. The `inline` keyword skips the 30-statement test. A variadic function is never a candidate.
   - Empty statements and labels don't count. The return at the end of the function counts, written or not.
   - Each `&&` or `||` term of an `if` is one statement, so nested ifs and `&&` count the same. An `if` with an `else` has one more. A `for` counts its parts; two parts joined by a comma are one.
   - `x = c ? a : b;` is one statement. The same thing as an `if` is two.
   - `default: break;` counts one, though it emits nothing.
2. **Cost.** About 1 for each expression node and 1 for each statement, plus the cost of every candidate called inside. The call is inlined when the cost is at most the limit, 512. This applies to `static inline` too.
   - A nested candidate counts even when it is itself over the limit and stays a call. So a two-line function that calls a 719-cost candidate stays a call. If the nested function has over 30 statements it is no candidate, and adds nothing.
3. **Budget.** The compiler adds up the caller with everything it would inline. While the sum is over 7,000 it halves the limit (512, 256, 128, ...) and starts again. The lower limit applies to every call in that caller.

Under `-inline deferred` the order of the definitions makes no difference. Under plain `-inline auto` only functions defined above the caller can be inlined.

**The SDK's older compilers.** GC/1.2.5 and GC/1.2.5n decide in another way: they work from the caller down, and the cost and the budget don't count. The 30-statement test still does. A call written in the function itself is inlined if the callee is a candidate. For a call that came in with an inlined function, the callee can have at most 10 statements one level down, 7 two levels down and 3 three levels down. Labels count here.

`DBQueryData` (DebuggerDriver.c) shows it. It calls `checkMailbox`, which is inlined, and the two readers in that have 11 statements, so they stay calls. `DBWrite` calls one of the same readers itself, and there it is inlined. Before `checkMailbox` was split off, the function needed a `dont_inline` pragma.

**Seeing the numbers.** `python tools/match_inline.py SRC` lists the callers whose calls differ from the target. `SRC CALLER` prints the cost of each callee, our decision, the target's and the limit. Add `--total` for the caller's expanded size. `--statements FUNCTION` counts one function as the first test does; the count in the tracer's own output includes labels and empty statements, so it can be higher. `--drop-pragmas` shows what happens without the file's `dont_inline` brackets, and `--variant FILE` measures an edited copy. The cost table needs the mwcc-tools tracer; the rest only needs the compiler.

**Reading the target.** Sort the callees of one caller by cost. The target's limit lies between its most expensive inlined callee and its cheapest call. That gives one of these:

- A call that is cheaper than an inlined callee is no candidate: the original has over 30 statements, or is in another file. `stadiumView_relocateCollision` has 9 statements and a cost of 60, so it had to be another file's: it is now in `collision_draw.c`.
- A limit of 256 means that the original caller's expanded size is over 7,000. Look for a helper written out by hand or a macro that was a helper.
- A callee that is a few statements or nodes off had a slightly different source. Look for the sibling function that does the same job, a repeated block that has a helper, and a difference between the versions.

**Example: 30 statements.** `practiceMenuLogic` (guided_practice.c) is inlined in the Japanese version and a call in the others. Our source had 29 statements for Japan and 30 for the USA, where the function has one more `if`. The original therefore has 30 and 31. The function's `switch` lacked the `default: break;` that the file's other switches have, and adding it gave both results.

**Example: the budget.** `decideScoutFlagMission` (star_missions.c) calls `shouldScoutMissionBeEnabled` (cost 461) twelve times and the target keeps every call, while it inlines a 189-cost callee. So the limit was 256. Our expanded size was 6,623. The file read one table through a macro in ten functions. As a `static inline` in six of them, each use costs more: the size became 7,187 and the limit 256.

**What not to do.** Don't add a statement that only raises the count, such as a local used once or an assignment without effect. If no plausible source reaches the number, leave the bracket and write in [../file_notes.md](../file_notes.md) what is short and by how much. A prototype inside the caller's body (`void f(void);`) also stops the inline, but nothing in the target can confirm it, so treat it like a pragma.

### Target keeps a bl to a helper our build inlines → find the source shape that keeps the call
A `dont_inline` bracket on the helper restores the target's bl, so the original did not inline it. The pragma is only a probe. Run `tools/match_inline.py` on the caller and find which of the three tests above gives the target's result. Things that raised the count or the cost with the same code: an early `return` or `continue` in place of a nested `if`, the same code written with a helper the file already has, a loop written out, `if` in place of `?:`, one more nested candidate. In HVQM4/hvqm4dec the Huffman decode stayed a bl once it ended `value = tree->left[node]; return value;`, and two accumulate helpers stayed a bl once their 16-step loop was written out as 16 statements. The number of callers makes no difference, and neither do `static`, a cast or an extra argument.
seen: main/HVQM4/hvqm4dec, game/game/fielding/fielder, game/game/baserunning/runner, game/game/pitching/pitcher, debug/debug/character_viewer and 21 more

### Hand-copied helper body scores low at its call sites → call the real helper
A hand copy drifts from the real body and can carry a real bug. Calls scored higher in most logged cases. Writing the expression out at each site scored lower than the call. A `static inline` wrapper around other helper calls was not inlined (spline2D), so call those helpers directly. Exceptions are in the call versus copy entry.
seen: game/game/baserunning/runner, game/game/stadium/sta_c5, menus/menus/challenge/challenge_common, menus/menus/system/menu_boot and 8 more

### Empty stub callee is inlined away with its call → implement the callee
An empty `return;` or `return 0;` callee loses its call and test in the caller, and the caller's score falls. MWCC removes a same-file stub as having no effect. A cross-file stub keeps the call. A partial body of about 1.5 KB kept the call and took two callers from 23% and 59% to 100%. Judge callers only after their callees have bodies.
seen: game/game/fielding/fielder, game/game/stadium/sta_c1, game/game/stadium/sta_c3, menus/menus/main_menu/main_menu and 5 more

### Plain call's bl count or byte size differs from target → compare bytes, then copy or keep
Hundreds of bytes short means the target inlined where we kept a bl, so copy the body in. Hundreds of bytes long means we inlined where the target calls. The call form matched every time across five sta_c5 batches, so try it first. A copy can win after other fixes, so measure both per site and again after each change.
seen: game/game/pitching/pitcher, game/game/ball/ball_physics, game/game/batting/batter_ai, game/game/stadium/sta_c5 and 3 more

### Target repeats a matched function's body → call that function, then score both forms
Calls matched in several units. `fn_3_6FFC4` began with `fn_3_6FDA0();` and scored 100, and a call to `fn_3_4597C` matched at 99.01% on the first try. Calls lost in menus: `applyOrClearCharacterAnimation` scored 90.68 with a call and 94.59 with the inlined body. Check each new body against matched siblings first. In sprt the tails of flushSpriteLayers and initSpriteSystem repeat selectSpriteRenderState's stores; `selectSpriteRenderState(spriteLayerCount)`, auto-inlined, fixed the registers of both blocks (98.5 to 99.1, 97.8 to 99.65).
seen: game/game/pitching/pitcher, game/game/stadium/sta_c1, game/game/fielding/fielder, main/main/model/model, main/main/graphics/sprt and 3 more

### Helper gains at one call site and loses at another → score each site and every caller
fielder.c has about 125 identical-looking sites, and about 17 compile differently. One function gained 3.4 points while others dropped. A size change shifts bl immediates in unrelated callers. A helper edit can drop an inlined caller by 16 to 19 points (runner). A function that falls under the inline size limit starts to inline.
seen: game/game/fielding/fielder, game/game/camera/camera_script, game/game/fielding/fielder_ai, game/game/minigame/bobomb_derby and 3 more

### Standalone and inlined copies need opposite declaration orders → static inline copy for the caller
No single declaration order fit both copies, since each order fixed one and broke the other. A `static inline` copy in the order the call site needs, with the standalone left alone, matched both. `static inline` emits no out-of-line symbol. The same fix worked for `_unused` copies (calculateBuntVerticalAngle).
seen: game/game/batting/batter, debug/debug/character_viewer

### Standalone copy wraps an inline, or `inline` drops a symbol → real function, called by callers
A `static inline` copy plus a wrapper for the standalone symbol changed the standalone's registers (character_viewer). The real function, called from its callers, is inlined where needed and keeps both copies right. minigames_fillRoster rose from 98.3 to 100 once it stopped wrapping an inline. Marking a same-file callee `inline` dropped its out-of-line symbol (fn_3_555AC, 98.03% to unmatched). Measure both forms.
seen: debug/debug/character_viewer, debug/debug/test_scenes, game/game/minigame/minigame_framework, game/game/fielding/fielder_ai and 3 more

### Our build emits a helper symbol the target lacks → make it static inline
A plain `static` helper leaves an out-of-line copy or an unreferenced symbol. `static inline` removed it at the same score (97.23%). Helpers with no symbol in the target were inlined in the original, so making them `static inline` matched the symbol set. If the helper's body belongs in its caller, fold it there. clearModelState split into six static helpers, each with its own loop counter, scored 97.65 (98.06 as `static inline`). One body sharing a single `i` across all the loops gave 100: separate counters had changed how the zero constant and the counter were coalesced. When the helper's literals lead the pool (hw_volconv), the original was a plain `static`; see literal-pool.md. The out-of-line copy also adds its own extab/extabindex entry, and its pool constants come first: challenge/cap_application extab 66.7 to 100 and `.sdata2` order fixed by `static inline` alone.
seen: main/Musyx/hw_volconv, main/Musyx/s_data, menus/menus/character_select/team_select_ui, main/main/system/scene_task_list, menus/menus/system/model_state_reset and 5 more

### Constant argument folds in our build but not the target → define before use, or use a macro
Defining fn_1_18E04 before its uses and calling it with `0.0f` reproduced the target's inlined copy. Expanding sin(0) and cos(0) by hand scored lower. A `long` parameter kept an inlined `li; cmpwi` unfolded, and `FADE_OUT_MUSIC(frames)` matched both forms (m_sound). `#pragma opt_propagation off` only probed the difference.
In challenge_map_models, mapModels_loadToadsworthTask loads 0x1C into r25 before the loop. A direct constant store put the load inside the loop. Compare the second caller before changing the loop. In mapModels_loadRecordsCharacterTask the same store reads the selected character. Use one inline for both callers. Select between a local CHAR_ID constant and the record table with a conditional expression. Convert the result to u8 at the store. Both callers match. The saved r25 also accounts for the 0x30 frame.
seen: debug/debug/skin_test, game/game/baserunning/runner, game/game/sound/m_sound, main/Unknown/DisplayObject and 1 more

### Inlined copy colours registers differently → write the pointer or index as the copy does
A store through `g_Fielders[idx]` matched where a local pointer did not. Passing `&arr[idx]` straight in scored 100%, where a local gave 91 to 92%. A standalone loop keeps `entries[i]` in a register, but the inlined copy re-reads it. `static inline bB_getBarrel(int)` matched `barrels[i - 1]`, which folded the offset the wrong way. A `u32` loop whose body is another unit's `(s8 index)` function swapped counter and element pointer (93%) until the body moved into a `static inline` taking the `s8` (model/bone_callbacks). The inliner makes the callee's locals before the copies of its arguments, so a callee local is coloured before an argument copy. In sprt, selectSpriteRenderState's `state` local took r8 ahead of the copy of its global argument; writing `&spriteStates[idx]` twice (one CSE temp, made later) gave the target's order and kept the standalone function at 100 (initSpriteSystem 99.65 to 100).
seen: game/game/fielding/fielder, debug/debug/hand_track, game/game/minigame/barrel_batter, debug/debug/test_scenes, main/main/graphics/sprt and 4 more

### Callee over the auto-inline size limit stays a bl → split it or copy the body
The limits are 30 statements and a cost of 512 (or 256, see "How MWCC decides"), so the size in bytes only hints at the result. Splitting a body into `static inline` pieces lowers the statement count, not the cost (fielder_ai, bobomb_derby). A helper with over 30 statements that the target inlines was a `static inline` (footEffect). A callee can start inlining after its own source shrinks, so retest after each rewrite. Mark a hand copy in the checkpoint.
A debug macro defined as empty without parameters (`#define MUSY_DEBUG`) leaves its arguments behind as a comma expression, which emits nothing but still counts towards the limit; define it as `MUSY_DEBUG(...)`. In s_data.c, seqPlaySong (340 bytes) inlined into sndSeqPlayEx only with that fix and with `if (id == sgid) { ... }` in place of `if (id != sgid) continue;`.
seen: main/Musyx/s_data, game/game/minigame/barrel_batter, game/game/minigame/bobomb_derby, game/game/fielding/fielder_ai, main/main/effects/hand_foot_effects and 2 more

### Helper inlines or stays a bl by its place in the file → move it above or below its caller
This applies to units built with plain `-inline auto`. Under `-inline deferred` the order makes no difference. Auto-inline only sees functions defined earlier. Moving initMirrorBoneMap below its caller stopped an inline the target lacks (setupCharacterModel, 56.21 to 86.51). Defining helpers first let them inline at every call site (sound_test). A later helper that stayed a bl matched once a `static inline` copy was added (updateFielderInBasePath). Units built with `-inline auto` emit in source order, so their functions are defined in ascending address order. If the target inlines a function into a caller at a lower address, the original had that body in a `static inline` helper defined above both: putting model.c in address order dropped drawActorShadow from 94.64 to 53.79 until drawActorEntryInView's body became `drawActorEntry`, called by both. After a reorder, check for callers that shrank.
seen: main/main/model/model, debug/debug/sound_test, game/game/fielding/fielder, main/main/frontend/mb_subfunc and 2 more

### No bl to a function anywhere in the target → call it from the caller that inlines it
Grep `build/GYQE01/*/asm` for no `bl name` and no `.4byte name`, then find the caller whose body holds its code. In fielder_ai, 28 such functions existed, and calling them fixed several functions and removed two hand-written duplicates. Search the whole unit, since a function can inline in its own unit while other units call it with bl.
seen: game/game/fielding/fielder_ai, game/game/baserunning/runner, game/game/match_setup/match_flow and 3 more

### Block shared by several callers, or by one branch → one function or static inline
Flattening a shuffle body into its caller scored 95.31, and separate `static inline` copies scored 96.07 to 99.46. The target used one shared `shuffleIntArray`, so one function won. A camera reset loop shared by two functions matched as a `static inline` with `int i` declared first. A view-update inline shared by two branches needs each statement checked at each site.
seen: game/game/batting/at_bat_results, main/main/graphics/camera_projection, main/Musyx/stream and 2 more

### Inlined arguments land in swapped registers → declare parameters in the target's order
A standalone `mcardCrc16(data, len)` inlined with its arguments swapped. `static inline mcardChecksum(s32 length, u8* data)`, with the parameters reversed, matched. A `u32` return instead of `u8` changed a stuck register (collision_draw). Interleaving int and float parameters changes register numbering, and 34 of 35 orders gave identical bytes.
seen: main/main/mcard/mcard, debug/debug/bat_sim, debug/debug/stadium_viewer/collision_draw and 1 more

### Library abs or fabs leaves a bl or changes temps → ABS macro or two-statement form
The target's abs was branchless (subf, srawi 31, xor, subf). Library `abs()` gave a `bl abs` and a 32-byte frame. `d = a - b; if (d < 0) d = -d;` moved one function from 59.76 to 66.38, and the ABS() macro moved another from 87.23 to 87.67. Where the target branches, `if (x < 0) x = -x;` matched. MSL `fabs` gave different temps than the macro form.
seen: game/game/fielding/fielder, game/game/math/game_math, game/game/batting/at_bat_results, debug/debug/skin_test

### Inlined copy differs in statement order or expression form → match the inlined copy
In ballCollisionLogic the six inlined copies write deadballLastLoc before the reason, and the standalone writes the reason first. The copy's order scored 99.31%, and calls scored 98.74%. A boolean test inlined into an `if` can need a form the standalone does not, and no single form fit both. Check every inlined caller before keeping an order change.
seen: game/game/ball/ball_physics, game/game/ball/ball_fielder_collision, game/game/fielding/fielder_ai, game/game/fielding/fielder

### Zero pair or low stack slots in a block → the target inlined a helper there
One `li 0` passed by `mr` to the loop index and the stored value means an inline helper. A separate `li` for each means the loop was written at the call site. Stack temps at the lowest offsets mark an inlined helper (getOutfieldZoneCode). Write the block as a `static inline` helper and check the zero pattern again.
seen: game/game/fielding/fielder, game/game/fielding/fielder_ai, main/Unknown/File_0x80025c58 and 1 more

### Static inline helper stays a call, or args swap registers → use a macro
`READ_BIT` and `READ_BE32` as `static inline` were not inlined in this unit's build, while the macros matched. A `static inline` `bOD_launchFireworks` left the count and pointer in swapped callee-saved registers, and `BOD_LAUNCH_FIREWORKS(pos, n)` matched. A `do { } while (0)` macro with a local scored lower. `queueStreamCommand` needed a macro.
seen: main/HVQM4/hvqm4dec, game/game/minigame/bobomb_derby, game/game/sound/m_sound

### Loop counter or pointer register swapped after inlining → loop inside a static inline
A `static inline` helper that declared its own counter inside it matched the target's register order (97.20 to 99.25). A search loop that topped out at 99.47% over 120 declaration orders reached 100% once it moved into a helper. The reverse also happened: a helper with its own loop and base register unrolled differently (offence_animation). Measure both forms.
In team_management/team_management_load the counter sat below the three strength-reduced pointers (r24, target r27) whatever the declaration order; the loop in a `static inline` that owns `i` put it above them. Two things must be right at once: the row local also had to be read from an `s8` array into an `s8` (a `u8` array or an `s32` local swaps the registers again). With the old `u8` extern, the same helper had looked like a loss.
Try moving one iteration into the helper. In `model.c`, `resetActorSlot` resets one slot. The caller `initMatchModelMemory` retains both loops over the bank flags. Check the second caller `initMinigameModelsTask` after changing the helper.
In a state-machine callback (scout_flag_menu `scoutFlagMenu_update`) the nested loop's counters and flag took r9 to r11 above the strength-reduced bases, where the target has them in r6 to r8 below; all 120 declaration orders and 48 counter assignments in the host gave the same code. One `static inline` per switch case, as the sibling screen file writes its states, with the case's locals declared in it (`player`, `column`, then the flag) gave 100.00; in the helper the declaration order does matter (other orders 99.61 to 99.79).
seen: debug/debug/viewer_2d, game/game/animation/offence_animation, main/Unknown/File_0x8001d180, main/main/team_management/team_management_load, main/main/model/model, main/main/team_management/scout_flag_menu

### Helper vanishes into its caller at -inline auto → declare its local inside its loop, or write the loop as for(;;) with break
A helper at 98% with its local outside the loop was inlined, and the caller fell to 0%. With the local inside the loop, the call survived. Loops weigh heavily in the auto-inline size. `estimateXAndFrameAtBatterZ` as `for(;;)` with `break` stayed a call, where the `do/while` form was inlined.
seen: game/game/stadium/sta_c5, game/game/pitching/pitcher

### Inlined helper hoists an address into an extra register → use the caller's pointer type
The helpers took `StadiumObject*` while the caller worked on `PalaceChompObj*`. Inlined, the mismatch hoisted `&obj->pos` into an extra callee-saved register (93.06%). Retyping to `PalaceChompObj*` gave 96.60% at the exact size. A `static inline s8` return moved one function from 95.34 to 98.88, since the return type sets the extension.
seen: game/game/stadium/sta_c2, main/main/ui/spani_default

### Field stores sit between inlined blocks → split the helper around the stores
The target ran view setup, then field stores, then projection math. One combined helper did not match. Two helpers, one on each side of the stores, did. A `Vec` copy and a by-value call landed in the wrong stack slot until they had their own `static inline`.
seen: debug/debug/debug_camera, thirteen-small pass (initStadiumLighting)

### Helper inlines into the next caller because its other callers are stubs → fill stubs in order
A stub removes its callees' call sites. A helper whose only caller is a stub has no live callers, so MWCC inlines it into the next implemented caller. Count live in-file callers before judging a near-miss on the helper. A stub that held a register for `source` left the caller two callee-saved GPRs instead of three.
seen: fielder.c, game/game/ball/ball_fielder_collision

### Callee gets a crclr cr1eq marker before its bl → declare the callee variadic
MWCC sets cr1eq before a call to an integer-only variadic function. Declaring the callee variadic reproduced the marker, and the caller reached 100%. A `void(void)` declaration did not. Variadic callees are not purity-analyzed, so their calls survive. A variadic function is never inlined, so a loop with `va_start` cannot move into a helper.
seen: debug/debug/stadium_viewer/stadium_viewer, debug REL

### Argument setup before a bl differs from the prototype → match the prototype's type
The target sets `li r3, 0x40` right before `bl`. An existing `s32` prototype from another unit matched that and took a function from 96.63 to 100. `LITInitColor` takes a pointer in the SDK header, but the target passed the colour by value. A `static inline setLightColor` that takes the struct by value matched, and initMenuModelLights reached 100%.
seen: menus/menus/challenge/challenge_map_objects, menus/menus/challenge/challenge_common

### Unused call result looks redundant → keep the call
The inlined roster-slot search in css_endSelectCharacterAnim has an unused result. The target keeps its otherwise dead comparisons, so removing the call cost points. Check the original assembly before removing such a call.
seen: menus/menus/character_select/team_select_ui

### Predicate or lookup moved into a helper drops the score → keep each test in its branch
An inline helper for the challenge bonus predicate scored 47.19, and a lookup shared by both branches scored 33.39. Both drops were large, so the original most likely keeps each test inside its own branch.
seen: game/game/stats/stat_lookups

### Extra `mr` copies an inline helper's pointer result into the caller's variable → assign NULL to the parameter in the null branch
An inline that ends `return NULL;` on one path gets a result temporary that cannot share a register with its parameter, so the caller pays an `mr`. Writing the helper as `if (g == NULL) { g = NULL; } else { ...body... } return g;` lets the result, the parameter and the caller's variable share one register. In particle_effects this fixed nine spawners (spawnDaisyStarEffect 83.62 to 94.02, spawnBouncingParticles 94.31 to 97.48) and was neutral at the find-then-else spawners. Two sites got worse, so the file keeps both helper forms and picks one per call site.
seen: main/main/effects/particle_effects

### Search result kept in its own register with the sentinel set before the loop → static inline helper that returns i or the sentinel
The target used the loop counter itself as the result (`li r31, 0` before the loop, `li r31, 0xff` on the fall-through exit, and the `break` path branching past it). An open-coded `sb = 0xFF; for (...) if (free) { ...; sb = i; break; }` set the sentinel first and copied `i` with `mr`. A `static inline u8 vsAllocateBuffer()` that does `return i;` inside the loop and `return 0xFF;` after it gave the target's shape (91.81 to 95.31, with the other fixes in that function).
seen: main/Musyx/synth_vsamples

### Recursive function inlined into itself one level fewer than the target → walk the parameter, not a copy
`-inline auto` already unrolls self-recursion, to a depth that depends on the body (probably its size). f_BuildBoneSkinOrientationMatrix copied its parameter into a `node` local and unrolled 5 levels. `for (; root != NULL; root = root->next)` on the parameter itself gave the target's 6 levels (86.05 to 100), and extab followed. `-inline level=5` to `8` did not add a level, so count the levels from the frame size, then drop locals from the body.
seen: main/C3/actor/act

### Inlined helper re-reads fields its caller already loaded → drop const from the pointer parameter
With `const SYNTH_VOICE*` the inlined helper reloaded `svoice->id` and `svoice->prio` right after the caller had read them. A plain pointer let MWCC reuse the registers (voiceSetPriority, 97.72 to 100, three instructions shorter). The `inline` keyword made no difference.
seen: main/Musyx/synthvoice

### Saved value and the address it is stored back to swap r30/r31 → move the block into a static inline taking the struct pointer
The target reads `arr[idx]`, works on it across calls and stores it back through `addi r30, r30, off; stb r31, 0(r30)`. With the block written in the function, member-array indexing gave the addi but put the address in r31 and the value in r30 (99.53), and a row pointer local gave the right registers but no addi (99.61). No type, declaration order or scope moved it. The same member-array code in `static inline void f(controllerInputStruct *in, u8 idx)`, called with `&inputs`, matched. Passing the button mask by value instead scored 96.29, so test the pointer parameter too. Byte-view indexing (`((u8 *)&global)[off + idx]`) in the helper stays at 96.09; index a real array member.
seen: main/main/frontend/control_options_screen

### Loop counter sits first in one copy and last in the other → give one copy its own counter, and read the globals directly
Two functions ran the same search loop. In one the counter took the lowest register (i r6, pointer r7, table r8, value r9), in the other the highest (pointer r7, table r8, value r9, i r10). MWCC numbers an inlined function's named locals before the temporaries it makes itself, and a function's own named locals after its strength-reduced pointers. So the second copy declares its counter itself, and the first gets it from a `static inline`. A shared inline holding the counter puts it first in both. The pointer, table and value must also be MWCC's own temporaries: `arr[i]` and `global.objects[obj->index]->slots[arr[i]]` written out at each use, with no `ptr`, `table` or `id` local. A cast at the use (`*(u16 *)((u8 *)p + 0x162 + id * 2)`) or a `u16 id` parameter swaps table and value, so use a real struct member and pass the index. The loop can still be shared by passing the counter's address (`findBurstBone(obj, &i)`).
seen: main/main/effects/terrain_effects

### Loop index and element pointer swap r30/r31 in a table loop → one element local, body in a static inline, one test through the array
fn_800BD670 draws every entry of a table; the target has `i` in r31 and the entry in r30, ours had them swapped in every form that kept the per-entry body in the loop or took the entry late. Three things are needed together: `u16 i` declared before `entry`, `entry = &table->entries[i]` taken first with the actor tested through it (`entry->actor != NULL && table->entries[i].applyControl`), and the per-entry body in a `static inline (entry, cam)` that loads `actor` itself. `entry->applyControl` folds the second load onto the entry register (5 instructions differ); testing the actor through the array, `entry` declared first, or passing `&table->entries[i]` brings the swap back. A matched debug-REL copy of the loop (fn_1_1A290 in skin_test.c) already had this shape, so grep for loops over the same table first.
seen: main/main/model/actor_draw_table

### Address temp such as `&p[1]` takes the highest register in an inlined copy, the lowest in the standalone → pass it to a static inline helper
A loop fills two neighbouring elements. Standalone, the target has p r7, i r6, zero r5, `&p[1]` r3. Inlined into another function, it has `&p[1]` r7, i r6, p r5, zero r3. A `q = &p[1]` local declared first fixes the inlined copy but breaks the standalone. Move the two-element body into `static inline void initPair(T *head, T *tail)`, call it as `initPair(&p[0], &p[1])`, and declare `int i` before `p`. One body then gives both allocations. An inlined argument gets its register number as a helper local, so it goes ahead of the caller's own.
seen: main/main/system/scene_task_list

### `a->prev->next = a->next` loads next before prev, target loads prev first → read prev through a static inline getter
With `a` a global pointer, MWCC loads the right side first in every plain form: locals for prev or next, casts, field retyping, and helpers that do the store. `getPrev(a)->next = a->next` with `static inline T *getPrev(T *item) { return item->prev; }` loads prev first. The getter must take the item as a parameter; one that reads the global itself changes nothing. Using a getter for next as well swaps the loads back.
seen: main/main/system/scene_task_list

### `&arr[1]` of a stack array is numbered before the pointer locals, target after → fill it in a static inline
fn_8000A0AC picks two source pointers, fills `InterpPoint pts[4]` from them and passes `&pts[0]` to `&pts[3]` to a call. The target has the pointers in r9 and r10 and `&pts[1]` in r11; ours gave the address r9 in every declaration order, with pointer locals for the elements, and with the copies or the call in helpers (99.62). The address is the function's own temporary, and the pointers must be numbered before it, so they belong to an inlined function: `static inline void getPathPoints(pts, from, to)` holds both the selection and the copies. The selection alone in a helper with out-parameters is not enough.
seen: main/main/ui/ui_keyframe

### Each inlined copy of a helper adds its own stack temp, target has one → pass the temp in by pointer
The target blends a colour by channel into one 4-byte stack slot at two places. A helper with its own `UIColor tmp` that returns the word gave every register right but two slots, 4 bytes apart (99.94). `static inline void blendColor(UIColor* out, UIColor* from, UIColor* to, f32 inv, f32 t)`, called with the caller's one `&color`, matched (100). With the four channel blends written out in the caller the registers differed (99.92). Pass `&table->rows[i][j]` straight in; a local for both pointers brings the register difference back.
seen: main/main/ui/ui_keyframe

### Array lookup inside a loop gives `addi idx,4; lwzx`, target `add; lwz 4(r)` → getter that returns the array
`bank->strings[idx]` (array at +4) compiles to `add r3,bank,idx; lwz r0,4(r3)` in straight code, but inside a loop MWCC folds the +4 into the index. `static inline u16** getStrings(TextBank* bank) { return bank->strings; }` used as `getStrings(bank)[idx]` gave the target's form.
seen: main/main/text/text

### Pooled data base and the parameter swap r30/r31 → compute a call argument in a static inline getter
drawDiscErrorScreen was at 97.23 with only that swap left, and declaration orders did not move it. The swap came from one argument: `SetDisplayStateTexture(getTexture(palette), 0, 0)` with `return &palette->textures[palette->textures[0].unk1C];` in the getter matched. Type the file as a header plus a texture array first, so the getter needs no casts.
seen: main/main/text/text

### Two field stores repeated in both arms of an if swap registers → one static inline setter called in each arm
updateTextBlockFromRecord stores x and y to `blocks[channel->blockIndex]` in both arms. With the stores written out the registers differed. `static inline void setBlockPosition(s32 blockIndex, s16 x, s16 y)` called in both arms matched.
seen: main/main/text/text

### SDK caller inlines one call to a helper and keeps another as a bl → port the SDK's layer of static helpers
Which nested calls inline depends on the helper layering, so a hand-flattened body cannot reproduce it. __OSBootDolSimple inlined GetApploaderPosition in one branch and kept two ReadDisc calls out of line. Its body was flattened by hand, so it needed a `dont_inline` bracket and stuck at 99.04%. The dolsdk2004 OSExec.c (doldecomp/ttyd) splits the work into StopStreaming, LoadApploader, LoadDol, IsNewApploader and StartDol. Porting that layout matched at 100% with the pragma removed: ReadDisc stays a bl inside LoadApploader but inlines inside LoadDol. The helpers' own copies are dead-stripped at link, and sha1 passed.
seen: main/Dolphin/os/OSExec

### Last pair of temporaries swaps registers after copy propagation → inline getter with an s32 parameter
An `int` index passed to a `static inline` getter whose parameter is `s32` (`long`) seems to keep a copy of the index that copy propagation does not remove, which changes the register numbering. running_triggerSlideOrBodyCheck read `g_Fielders[fielderIdx].Weight` beside a table address and stayed at 99.85% (99.94% under a pragma) through many statement, type and pragma variants. `bodyCheckProbabilities[weight][getFielder(fielderIdx)->Weight]` with `getFielder(s32)` matched at 100% with no pragma. The same getter with an `int` parameter scored 99.94%, and using it for the following stores too scored 99.91%. When an accessor gets close, try its parameter width.
seen: game/game/baserunning/runner

### Float registers permuted in one expression → inline helper that takes the variable by pointer
MWCC 2.6 merges the two sides of a register copy only when both are compiler temporaries. A by-value parameter of an inlined helper is one, and so is a reused local after its first assignment. A local that is declared and assigned once is not, so a copy into it stays. pitchSetPhysicsConstants had three float registers permuted. It matched in all three releases when the loop helper took the velocity as `f32* veloZ` and changed it in place, because the inliner then works on the caller's own variable. Declared locals get the lowest register numbers, in reverse order of declaration, and here the higher number was coloured first.
An identity inline, `static inline f32 floatIdentity(f32 x) { return x; }`, also moves float registers. decomp-permuter found it for this function, and it matched the USA release but not the European one. Treat it as a hint about which value should be a temporary, not as the source.
seen: game/game/pitching/pitcher

### Inlined helper copies the caller's variable into r3 before storing it → read the parameter, bump a separate local
The target stored a new object straight from the caller's cursor (`stw r24, 0x54(r1)`, then `mr r3, r24` for the call). Ours copied the cursor into r3 first and stored r3 after the cursor update. MWCC's inliner substitutes the caller's argument for a parameter that is never assigned or address-taken, so `*obj = (T*)cursor;` stores the caller's own register. Reading the value back through an address-taken cursor (`*heap`, or an alloc helper on `heap`) gives a forwarded load whose copy still points at the argument register r4, so value numbering cannot fold it and it is coalesced into r3. Read the parameter for the object and for the error path's `return cursor;`, and bump a separate local: `u8* next = cursor; u8** heap = &next;` (f_InitActorWithLayout 97.00 to 100; returning `next` from the error path took f_InitBone to 98.24). f_InitBone's copy matched with both the old and the new helper, because calls in its loop overwrite the argument register first.
seen: main/main/model/objinit
### Local coloured after a loop's induction pointer → produce it in a static inline getter or helper
camera_replay_trackBall caches `g_pCamera` before an averaging loop. With `inMemCamera* cam = g_pCamera;` the local was coloured after the loop's induction pointer (r7 against the target's r5), and no declaration or statement order moved it. `static inline inMemCamera* getCamera(void) { return g_pCamera; }` with `cam = getCamera()` matched. The loop also needed a `p` cursor over `sp8`; the indexed form colours the counter last. The same works for a value set inside the loop: in sprt initSpriteSystem the per-layer size (`sizes[i]` or a default) took r27, after three strength-reduced pointers, where the target has r30. `n = spriteListSize(sizes, i, size);` with a `static inline` if/return helper matched it (97.17 to 97.77). The inliner's temps are numbered above the loop optimizer's, and the higher number is coloured first.
seen: game/game/camera/camera, main/main/graphics/sprt

### Getter's pointer still coloured after the induction pointer when the loop starts right after it → take the address of the embedded struct, or cast the getter's return value
The getter works because the inliner puts its result in an early temp (EFORCELOAD), and early temps are coloured before the loop's strength-reduced pointer. When a `while` loop follows the getter call directly, the block that holds the getter's load also ends in the loop's `goto`, so the loop optimizer puts the hoisted loads there. On the second IRO pass, expression propagation sees `temp = global` in the same block and rewrites those loads to read the global, and CSE then gives the global a new temp, which is coloured last. camSpline_findDistanceFrom (two seek loops over `ctx`) stayed at 98.33 through every helper, local and count spelling. `static inline CamScript* camCtx(void) { return (CamScript*)CTX; }` matched it, although the cast does not change the type. An explicit cast stays in the IR as ETYPCON, so the temp's value is no longer a plain variable and propagation leaves it alone. The same cast on a local in the function (no getter) changed nothing, and the cast did not change camSpline_findDistance, which already had a guard between the call and its loop. `for (;;)` with a break also kept the temp (the loop optimizer then makes its own preheader block), with the right registers but the wrong loop shape.
The cast was a stand-in. Both functions read only CamScript's embedded spline, and `CamSpline* sp = &CTX->spline;` matches them with no getter (structs.md, "Pointer cached from a global takes the higher register"). Look for an embedded struct before you add a cast.
To check: `unit.compile` with `trace.iro_dump`, `iro_phases: all` and `functions` writes the IRO dump; compare node 0 in the pass-1 `Copy and constant propagation` dump with the one after `After IRO_FindLoops`.
seen: game/game/camera/camera_script

### One block's order differs only by a post-allocation reschedule → pass the inlined helper's argument through a typed local
The final scheduling pass only reschedules blocks whose fScheduled flag was cleared, and only deletepcode and insertpcode clear it (gc2 Scheduler.c, PCode.c). ccs_loadPalaceObjects's first-object block kept its pre-allocation order in ours; the target's order was a second pass on physical registers. The inliner substitutes a plain local argument for a parameter that is never assigned (CInline_SetupArgsExpression), so `ccsChompModel_reset((PalaceChompObj*)obj)` put no copy in the caller. With `chomp = (PalaceChompObj*)obj; ccsChompModel_reset(chomp);` the block has a copy; the allocator gives both values one register and deletes the copy, and the block is rescheduled (99.85 to 100). Copying the parameter into a local inside the helper (`PalaceChompObj* obj = chomp;`) has the same effect here, but it changes every caller, and in loadWarioPalace only the caller-side local matched (registers.md). A `StadiumObject*` parameter with a cast into the local broke the helper's standalone copy (98.57).
To check: the trace's `AFTER REGISTER COLORING` and `FINAL CODE AFTER INSTRUCTION SCHEDULING` listings (views.stages=listing streams.stages=true) differ in that block's order only when it was rescheduled. decomp-permuter found the effect with `((0, obj))->field`: a comma whose right operand is a variable marks it address-taken (makecommaexpression calls getnodeaddress), which also makes the inliner copy the argument.
seen: game/game/stadium/sta_c2
