# Struct layout, copy shape, and stack slot lessons
Use this when a function has the right logic but the wrong struct layout, copy form, array shape, or stack slot.

## Index
- Menu descriptor reads use a larger stride than the asset table
- Stack array sits below a matrix local in ours and above it in the target → two smaller arrays, not one
- Vec or struct copy is lwz/stw where the target uses lfs/stfs → copy each float field on its own, or measure scalar temporaries
- Indexed load shape differs (addis/addi/lwzx vs folded lwz) → measure the typed index against the byte-offset form
- Target does `add` then `lhz 0x20(rX)`, ours `addi 0x20` then `lhzx` → offset the pointer before indexing it
- Global access through a cast gives base-in-r0 codegen → declare the global as an array of the struct
- Pointer local for an array element vs plain indexing → measure both
- A float survives a call on the stack → check the fields of the next output object
- Stack slots in the wrong place → declare locals in reverse of the target's slot order
- Small struct locals sit below an Mtx whatever the declaration order, target has them above → one array of them
- Frame size differs but the instructions match → size the highest-addressed local
- GC/1.2.5 frame has unused words below the lowest array → count the slots the source reserves
- GC/1.2.5 frame has unused words above the array → a local declared before the array has no register
- Struct size or padding wrong → fix the shared struct, not each field offset
- A loop or stride walks past a struct's declared size → the field is an array, check the gap to the next field
- Several Vec locals reloaded after each store → one Vec array
- Struct copy of N bytes differs between bl memcpy and an inline loop → measure both forms
- Frame larger or smaller than the target → measure block scope against function-scope hoisting
- Cached local scores worse than re-reading the field → re-read the field at each use
- Struct passed or assigned by value gives a different copy or register → pass or assign by value
- Huge global object load moves past stores, or a just-stored field is forwarded where the target reloads it → file-local view under 0xFFFF bytes
- Stack field loaded ahead of global stores that the target loads after → read it past the end of the local below it
- Stores come out in the wrong order → write the stores in the target's order
- Constant offset folds into the base the wrong way → keep the offset in the load
- Raw byte offset into a struct array reassociates → take the element address, add the field offset, then index
- Second struct view of one block gives the wrong code → derive the second view from the first
- Field displacement differs on the same base → wrong member or padded offset, name it
- Pointer cached from a global takes the higher register, the global's address the lower → point the local at the embedded struct whose fields it reads
- Source-local struct has missing or wrong fields → use the canonical type and the measured offsets
- Pointer chain into a byte array emits separate offset loads → index the byte array with the combined offset
- Object fields through void * are CSE'd into a saved register → use a typed struct pointer
- Indexed byte store or chained element access gives immediate-offset form → flat byte-offset expression or named element local
- Ghidra array bound or layout does not match the code → size from the bytes the code touches
- Array indexed with a subtracted index is CSE'd into a register → declare the static as an array and index at each use
- Nested table lookup computes `idx*4+8` into its own register before loading the table (`addi; lwz; lwzx`) → getter that takes the entry's address, then loads through it
- Table lookup uses the right instructions in the wrong registers just before a count is read from the result → one local for both the index and the count
- Target makes the address of element 0 with `addi rD, rBase, 0` and the rest with `addi rD, rBase, n` → separate static objects, not one array
- Challenge Map model records and the animation set

## Entries
- Frame is larger than ours and a small local sits above a bigger one → the local is a field of a struct local
- Byte loop reads every array as `lbzx base, k`, ours walks a pointer through the stack one → pointer local for each
- Prologue does `mr r29, r3; mr r30, r29`, then r29 takes a local struct's address → reassign the parameter to the local copy
- Target has lwzu on a table element's field → repeat `table[i].field` with a local index, no element pointer

### Stack array sits below a matrix local in ours and above it in the target → two smaller arrays, not one
computeShadowBoundsFromFrustum used eight `Vec` values as four points and four directions. One `Vec pts[8]` was placed above the `Mtx` local whatever the declaration order, the target has the vectors at 0x30 to 0x90 and the matrix at 0x90. Two `Vec[4]` locals gave the target's layout and removed 16 bytes of frame (89.52 to 93.37).
seen: main/main/graphics/shadow_map

### Vec or struct copy is lwz/stw where the target uses lfs/stfs → copy each float field on its own, or measure scalar temporaries
A whole-struct VecXYZ copy compiles to integer word copies with another base register. Field-by-field copies fixed fn_3_12FD6C (72.21 to 100), launcher.pos (90.58 to 99.77) and setupStadiumAndPropLights (79.19 to 88.12). Measure both: in camera_script a direct component copy scored 41.43, one vector assignment 48.57, and scalar temporaries loaded in x, y, z order 96.71 (97.43 with reverse declaration).
seen: game/game/fielding/fielder, game/game/minigame/barrel_batter, game/game/stadium/sta_c5, game/game/sound/m_sound and 7 more

### Indexed load shape differs (addis/addi/lwzx vs folded lwz) → measure the typed index against the byte-offset form
Typed indexing folds the offset into `add; lwz 8(rX)`, and a typed extern can fold a displacement into one lwz. Byte-offset forms (`*(T**)((u8*)base + ...)`) give `addi; lwzx` or `lbzx`. A 2-D table `table[a][b]` scored 42.26, a flat offset 84.35 and a byte view 92.90. A typed s16 index on a recruitment table gave 76.4 and the byte form stayed. Mixing the two forms in one function cost points. Pick per function from the target's instructions.
seen: main/main/model/model, menus/menus/challenge/challenge_map_actors, menus/menus/records/records_screen, menus/menus/challenge/challenge_common and 4 more

### Global access through a cast gives base-in-r0 codegen → declare the global as an array of the struct
`(PadInput *)&AtBat_ButtonInput1` scored 86.8. `extern PadInput AtBat_ButtonInput1[4]`, indexed directly, scored 97.4 and matched the target's addressing. An extern struct's fields (`lbl.field`) gave the target's lwz; sth; cmplwi order where a pointer local did not. A store through a cast (`((PadInput *)&g_PadInput)[port].rep |= ...`) also counts as an unknown store: MWCC forgets the values it forwarded from earlier pointer-global stores and reloads them, where the target keeps them in registers. Declaring `g_PadInput` as `PadInput[4]` in `UnknownHomes_Static.h` took fn_2_54BB0 from 88.03 to 95.33 and changed no other unit.
seen: menus/menus/system/menu_camera, menus/menus/records/records_screen, menus/menus/challenge/challenge_shop, file/dvd_cancel_callback2, menus/menus/dictionary/dictionary

### Pointer local for an array element vs plain indexing → measure both
These levers conflict and each won somewhere. Constant indices into one global array: plain access gave 100 and a pointer local per element gave 92.43, because the pointer reloads lis/addi. One element used many times at a variable index: `Runner *r = &g_Runners[i];` was right. `scoutState.entries[i]` indexing took a function from 88.3 to 99.8. A `CharacterStats *` local into inMemRoster did not match, and direct `inMemRoster[team][player]` did.
seen: game/game/baserunning/runner, main/main/team_management/team_management_screens, main/Unknown/File_0x8001f4c0, chunk 2 units (scoutMissionProgress_init)

### A float survives a call on the stack → check the fields of the next output object
The target saves the angle at `0x14(r1)` across a cross product. The rotation call writes a quaternion at `0x08(r1)`.
Use its `w` field at offset 12 for the angle. Pass that field by value to the rotation call.
This removed the last float register difference in randomDirectionInRange. A separate local used f30.
seen: main/main/effects/particle_effects

### Stack slots in the wrong place → declare locals in reverse of the target's slot order
MWCC gives the first-declared local the highest stack address. Declaring four Quaternion locals as c3, c2, c1, c0 matched the target's offsets (99.14 to 99.25). Counter case: runner_base_rounding matched in draft order, so check the offsets before reordering.
seen: game/game/sound/m_sound, game/game/stadium/sta_c5, main/main/text/text, text/sprite_draw and 2 more

### Small struct locals sit below an Mtx whatever the declaration order, target has them above → one array of them
Four `Quaternion` locals came out below two `Mtx` locals in every declaration order; only the order inside each group changed. The target had the four 16-byte slots above the matrices. `Quaternion c[4]` put them there (98.75 to 98.97, then 100 once a prototype was fixed). Declaration order still ranks the matrices among themselves.
seen: main/main/ui/transition_portrait_draw

### Frame size differs but the instructions match → size the highest-addressed local
Only frame rounding shows a local's size. Sweep the highest local: a 0x20 guess gave a 0x50 frame against the target's 0x40, and 0x14 to 0x1C all match. `char buf[32]` in place of `u8 buf[0x28]` removed a 0x10 overshoot (99.97 to 100). An unused pad local is dropped, so `f32 sc[4]` gives the slot. Also count saved registers: seven give a 0x30 frame, six give 0x20. When the target frame or local offsets are 4 to 8 bytes larger with no extra local in sight, the target expanded a `static inline` helper: each of its locals keeps its own slot even when it lives in a register. HVQM4/hvqm4dec matched by ending two functions with `blockMean(out)` (one `s32 sum` local: block and acc moved up 4) and by reading a Huffman leaf through `getByte` (frame 0x28 to 0x30).
seen: main/HVQM4/hvqm4dec, system/scene_task_run, game/game/stadium/sta_c5, main/main/text/text, debug/debug/character_viewer and 1 more

### GC/1.2.5 frame has unused words below the lowest array → count the slots the source reserves
Under GC/1.2.5 (the HVQM4 and SDK units) words below the lowest array that nothing reads are slots the source reserved, whatever the registers. Measured with that compiler: one per register parameter (stack parameters none), one per unused local, one per inlined call that returns a value. Loops vary: `for (i = 0; i < 16; i++) acc[i] = ...` took two, a fully unrolled `for (j = 0; j < 4; j++)` three, a do/while or a loop over a pointer the source walks none, so swap a loop for a do/while to see its share. In fn_800E3860 the target's 12 words were 8 parameters, 2 `readEscaped` calls and the sum loop. Ours had 3 more from the inner column loop and 2 from locals a rewrite left unused (frame 0x110 against 0x100).
seen: main/HVQM4/hvqm4dec

### GC/1.2.5 frame has unused words above the array → a local declared before the array has no register
Under GC/1.2.5 a local that ends up without a register (unused, or folded into its one use) keeps its stack bytes, and a scalarized struct or array keeps all of its own. Locals declared before the array sit above it. Locals declared after it, the parameters and the inlined helpers' locals sit below it. The frame is `align8(8 + all of these) + align8(saved registers)`, so work out the byte range the target allows before guessing. fn_800E46D4 was 13 to 20 bytes short above its cursor array with every other instruction right. Two 8-byte run-length structs, the same pair its sibling fn_800E423C uses, declared before the array and used for the two tag values, gave the frame (99.98 to 100).
seen: main/HVQM4/hvqm4dec

### Struct size or padding wrong → fix the shared struct, not each field offset
CHANNEL_DEFAULTS was 1 byte, but the target strides 9 (`mulli 9`). Making it 9 bytes moved inpGetChannelDefaults from 34.12 to 97.94. A local 9-byte shadow type helped some functions and hurt others. The target's `mulli 0x2c` means a 0x2C entry; the header had 0x24, which put voices at 0x908 instead of 0xB08. Start and update views overlap, so the size is 0x1C. A padding divide that rounds down moves the next field early, so check each padding divide for exact multiples. `ATTRIBUTE_ALIGN(16)` on a struct the target rounds to 8 gave .bss 880 against 872.
seen: main/Musyx/snd_midictrl, main/Musyx/synth_vsamples, main/main/model/model, main/main/file/disk_read

### A loop or stride walks past a struct's declared size → the field is an array, check the gap to the next field
Stride times count equal to the byte gap to the next known field proves an array. In wall_ball, 7 x 0x2C fits the gap to 0x860. In chain_chomp_sprint, stride 12 over 0..99 gives `VecXYZ[100]`. In ball_physics, indexing `pastCoordinates[i]` past its declared 27 entries matched (98.88 to 100). A base-pointer local was 4 to 10 points worse. Record the real extent in the checkpoint and leave the shared struct alone.
seen: game/game/minigame/wall_ball, game/game/minigame/chain_chomp_sprint, game/game/ball/ball_physics, game/game/fielding/fielder

### Several Vec locals reloaded after each store → one Vec array
When the target reloads fields after each store, the stack Vecs must alias. `Vec pts[4]` in place of four locals took fn_3_67EF0 from 92 to 97. `Vec t[3]` in place of three took one function from 74 to 91. A function-scope Vec mutated in place, as in `PSVECSubtract(&a, &b, &a)`, shrank a frame from 0x40 to 0x30.
seen: game/game/minigame/bobomb_derby, game/game/ball/ball_visuals, debug/debug/stadium_viewer/collision_draw, scene_effects.c (fn_3_C0134)

### Struct copy of N bytes differs between bl memcpy and an inline loop → measure both forms
These conflict. A 0x70-byte template copy by assignment gave an inline word loop at 80.66. `memcpy(&params, &template, sizeof(params))` gave 99.92, because the target calls memcpy. In another unit the target inlines the copy, and a 27-word struct (0x6c bytes) assigned directly matched. Count the words from the target's pointer arithmetic.
seen: main/main/effects/ball_water, thirteen-small pass (handleBallRollInWater), debug/debug/stadium_viewer/stadium_viewer

### Frame larger or smaller than the target → measure block scope against function-scope hoisting
Two loops with their own locals reserve two sets of slots. Block scope gave the target's larger frame in fn_3_C82B4 (0xc0 to 0xf0, 95.30%). Hoisting to function scope gave the smaller frame in castleFireball_updateTrail (0xc0 to 0x90, 86.10 to 94.12). Locals live across calls need more saved GPRs. Scoping them away from the calls matched the target's -0x20 frame in manageFileReadingProcess.
seen: game/game/stadium/sta_c1, main/main/model/body_physics, main/main/file/dvdsys

### Cached local scores worse than re-reading the field → re-read the field at each use
A `hdr` local in bindMorphFile scored worse. Re-reading `act->header` at each use matched. Caching charID and starIdx gave a 0x30 frame and fell from 93.50 to 79.93. Exception: READ_TREE copies the reader into a local at its start, as the target does, and took fn_800E4FF4 from 50 to 97.8.
seen: main/main/model/morph_tracks, main/main/team_management/team_management_screens, main/main/team_management/check_stars_exit_view, main/main/frontend/start_game

### Struct passed or assigned by value gives a different copy or register → pass or assign by value
A by-value Vec parameter is a private copy, so the compiler knows the source cannot alias the destination. `castleFireball_initUpwardExplosion(handle, Vec pos)` went from 98.80 to 100. A GXColor argument must be by value, as in `GXSetTevColor`. A local prototype with the wrong argument type gives the wrong ABI, since a struct argument passes its address.
seen: game/game/stadium/sta_c1, stadium_draw, menus/challenge/challenge_screen, game/game/stadium/sta_c4

### Huge global object load moves past stores, or a just-stored field is forwarded where the target reloads it → file-local view under 0xFFFF bytes
MWCC 2.6 schedules a load past stores into a .bss object only when its declared size is 0xFFFF bytes or more. With the full-size struct every shape hoisted the load (68%). Any size from 0xFFFE down gave 100%. In starMenuCursor, `prev = cur; cur -= n;` forwarded `cur` from a register, and the smaller view gave 87.1 to 99.95. The view also changes CSE: with the full g_TeamManagement, `zMenuPageLoaded[port]` came out as `lbzu` and the cursor read re-added the port; with the view both shared one `base + port` register (91.4 to 93.4, 95.6 to 97.6). The reverse symptom has the same cause: where the target stores a g_TeamManagement field and reloads it (`sth; lha` on one address) and ours forwards the register (`extsh`), the view gave the reload (drawStarProgressionMenu 83.56 to 96.02).
seen: game/game/match_setup/createTeamManagementScreen_inGame, team_management/orderchange.c, main/main/team_management/z_menu, main/main/team_management/star_progression_menu

### Stack field loaded ahead of global stores that the target loads after → read it past the end of the local below it
MWCC 2.6 gives a load whose offset lies past the end of its base object no alias of its own (Alias.c, make_alias), so the scheduler keeps it behind every store to a global. A named stack field is tracked and can move ahead of the stores, which also changes the register allocation. In sD_UpdateStar the target loads `probe.src.z` after the inlined reflection's stores to g_Minigame. Reading `probe.src.z` directly, through a cast or a Vec pointer, or as volatile scheduled it into the reflection (96.69). With `probe` directly above `hit` in the frame, `((VecSrcDst*)(&hit + 1))->src.z` gave 100. Check the target's frame offsets before using it.
seen: game/game/minigame/star_dash

### Stores come out in the wrong order → write the stores in the target's order
Reordering record field stores to the target's order took one function from 77.18 to 85.43. A fade record built with raw offsets scored 84, and the same stores in order through a struct view reached 100. A chained `a = b = v` stores the right-hand member first, so `p->_38 = p->_3C = 10.0f` matched.
seen: main/Unknown/File_0x80034f50, main/main/frontend/boot_scenes, game/game/stadium/sta_c5, game/game/stadium/sta_c1

### Constant offset folds into the base the wrong way → keep the offset in the load
`entry += 0xA0` with `+0x24` kept in the load matched. Folding the offset into the pointer advance added an extra addi. An int-parameter helper also blocks the fold the target does, so it stays only where it scores better.
seen: menus/menus/character_select/character_select, menus/menus/character_select/character_select_overlay

### Raw byte offset into a struct array reassociates → take the element address, add the field offset, then index
`((s8 *)c)[idx*0x34 + 9 + row*2]` gave 98.3 because MWCC reassociated the sum. `(T *)((u8 *)&c->characters[idx] + 9)` then `[row]` reached 100 in three functions. A cast on an already typed pointer folds the member offset into the index, which helps only where the target shows that form.
seen: menus/menus/challenge/challenge_board, debug/debug/character_viewer

### Second struct view of one block gives the wrong code → derive the second view from the first
Writing ctxB as `ctxA + 0xD80`, with the stores in the target's order, took a function from 63.33 to 100. A byte-pointer stride store with the 0x120 store first gave 93.33, and a separate offset variable gave 61.67.
seen: main/main/graphics/sprt

### Field displacement differs on the same base → wrong member or padded offset, name it
A `lfs 0x50(rN)` against `0x58(rN)` was a source bug: the code read `joggingSpeed` where the original read `currentVelocity`. Similar bugs: `maybeMovementState` should be `fielderVeloAdjustmentCode`, and `0x248` should be `hitbox[3]`. In runner, `_pad_NN[offset]` hid wrong-field bugs. Name every padded offset the function touches.
seen: game/game/fielding/fielder, game/game/baserunning/runner

### Pointer cached from a global takes the higher register, the global's address the lower → point the local at the embedded struct whose fields it reads
camSpline_sampleCurve read some fields through a cached `ctx = CTX` and others through the global `CTX->`. Ours gave `lis r3; lwzu r4, g_CamScriptContext@l(r3)`, the target `lis r4; lwzu r3, g_CamScriptContext@l(r4)`. Every cached field lay in 0x1C-0x63, which is one embedded struct: `CamSpline* sp = &CTX->spline;` gave the target's registers. The outer pointer is then loaded into a code generator temporary, numbered after the global's address and so coloured before it, and the `addi 0x1C` folds into each load and store, so the instructions still show the outer offsets. A named `ctx` is numbered before the address. The sign to look for: one function mixes a cached pointer and the global, and the two sets of offsets don't overlap. The same local replaced a cast getter in camSpline_findDistanceFrom (inlining.md).
seen: game/game/camera/camera_script

### Source-local struct has missing or wrong fields → use the canonical type and the measured offsets
A drawing node with correct comments but missing fields put timer, frame and phase at the wrong offsets. The measured fields lifted 85.91 to 89.62. The existing `ScreenTextPool.textBanks` and `TextBank.strings` made a pointer helper exact. A typed record hypothesis for records_loadSelectedGrandPrixRecord lowered its score and was dropped.
seen: menus/challenge/challenge_map_events, menus/challenge/challenge_screen, menus/challenge/challenge_save_select

### Pointer chain into a byte array emits separate offset loads → index the byte array with the combined offset
`*(s16 *)&source[off + field]` gives one source-plus-offset address and one field load. `*(s16 *)(source + off + field)` emitted separate offset loads. records_loadSelectedGrandPrixRecord went from 88.2 to 99.66.
seen: menus/records/records_screen

### Object fields through void * are CSE'd into a saved register → use a typed struct pointer
A `RigidBody` struct (size 0x154) with typed `RigidBody *` parameters recomputes member addresses per call, as the target does. `void *` with casts was CSE'd into saved registers.
seen: main/main/model/body_physics

### Indexed byte store or chained element access gives immediate-offset form → flat byte-offset expression or named element local
`((u8 *)base)[idx * 0xBC + 0x2294] = val;` gives the target's mulli, addi, stbx sequence, and two functions went from 30.71 to 100. For `elems[obj->index].field` in a call argument, a named `UnkElem90 *e` local gave the target's indexed load (91.06 to 100).
seen: menus/menus/challenge/challenge_map_objects

### Ghidra array bound or layout does not match the code → size from the bytes the code touches
Ghidra gave `controllerInputs` as `[2]`, but it is indexed by port with stride 6 over 4 ports, so it needs `[4]`. Ghidra's type cache can expand padding into named members with the same offsets and size. Re-diff after each expansion. Offsets and sizes held up. Array bounds did not.
seen: game/game/fielding/fielder, not recorded (in_game.types.txt cache)

### Array indexed with a subtracted index is CSE'd into a register → declare the static as an array and index at each use
`arr[x - k]` becomes `(arr - k*size) + x*size`, and a base used twice is CSE'd into its own register. Declare `T arr[N]` and write `arr[item->n - 1].f` at each use.
seen: debug/debug/test_scenes

### Target does `add` then `lhz 0x20(rX)`, ours `addi 0x20` then `lhzx` → offset the pointer before indexing it
For a field of a 0x20-byte record at `base + 4 + n*0x20`, every form that indexes from `base` (`((u16*)(base + idx*0x20))[0x10]`, `(idx << 5)`, a struct with a header word and `tex[]`) let MWCC fold the 0x20 into the index. `((TextureBody*)(base + 4))[idx].unk1C` gave the target's form: loadParticleTexture 98.59 to 99.95, and +0.16 to +0.75 at seven other sites. Measure each site: at eight sites in the same file the target really uses `lhzx`, and the struct form lost 0.06 to 1.65 there.
The declared form is simpler where the object is a struct: `obj->boneSlots[i]` (a u16 array member at 0x162) gives `add; lhz 0x162`, where `*(u16*)(obj + 0x162 + i * 2)` and every other cast gave `addi 0x162; lhzx` (model/body_physics, 97.75 to 99.90 for the whole function).
seen: main/main/effects/particle_effects, model/body_physics

### Frame is larger than ours and a small local sits above a bigger one → the local is a field of a struct local
MWCC places smaller locals lower, and drops unused ones. In maybeProcessActLayout an output pointer sat at 0x50, above a Mtx at 0xC, with 0xA0 bytes unexplained. It was `temp.skinObject` (offset 0x14) of an `Actor temp` at 0x3C, and sizeof(Actor) is 0xA0. Subtract candidate field offsets from the slot address. The score barely moves when only the frame is wrong, so read the `stwu`.
seen: main/C3/actor/act

### Nested table lookup computes `idx*4+8` into its own register before loading the table (`addi; lwz; lwzx`) → getter that takes the entry's address, then loads through it
`table->entries[a]->entries[b]` on `{u32 count; u32 unk; void *entries[]}` tables. Typed indexing, byte offsets, reused parameters and about 600 plain value or address getters all left 3 to 10 register differences in setUIPartTextureFromElement. `static inline void *getTableEntry(Table *table, int i) { void *entry = &table->entries[i]; entry = *(void **)entry; return entry; }`, used for both levels, matched it and fixed the same lookup in setUIPartColorFromElement and updateAndDrawUIRecords. The local must be assigned twice: `void **p = &...; return *p;` is folded and changes nothing. setUIPartColorFromElement also needed the call that fills a stack struct moved into a helper returning one field (`color = getFrameColor(slot, element, frame)`), which gives `lwzu r3; mr r30, r3` in place of `lwzu r30; mr r3, r30`.
seen: main/main/ui/spani_default

### Table lookup uses the right instructions in the wrong registers just before a count is read from the result → one local for both the index and the count
setUIPartTexture and getUIPartFrame look up an element by a record's index, then walk its parts down from the last. `n = rec->elementIndex; element = table->entries[n]; n = element->count; n--;` matched. An `index` local of its own is folded away, and an offset kept in the pointer local (`elem = (u8 *)(i * 4 + 8)`) gets the order but not the registers. `n--` as its own statement matters too. In getUIPartFrame, the early-return branch also needed its own block-scope `part` and `count`.
seen: main/main/ui/spani_default

### Target makes the address of element 0 with `addi rD, rBase, 0` and the rest with `addi rD, rBase, n` → separate static objects, not one array
updateAndDrawUIRecords picks one of four matrices. dtk shows them as one 0xC0-byte symbol, but an array gives either four separate addresses or `mr rD, rBase` for element 0 and puts the base in the wrong saved register. Four `static Mtx` objects make MWCC address them all from the start of the section: the base becomes a compiler temporary (r31, set after the `stmw`), and element 0 keeps its `addi ..., 0`. objdiff shows the base as `...data.0`.
seen: main/main/ui/spani_default

### Byte loop reads every array as `lbzx base, k`, ours walks a pointer through the stack one → pointer local for each
fn_8000A3EC blends four colours by channel, k from 3 to 0. The target computes `addi r5, rowA, 0x1c; addi r6, rowB, 0x1c` for each colour and indexes those and the stack colour with k. Indexing the stack union directly strength-reduced it into its own pointer. `blended = color.channels; fromColor = row->colors[0].channels; toColor = ..`, all indexed with k, with two record pointers stepped by the stride, gave the target's instructions; one direct read `color.channels[3]` stays a stack load. The caller-saved registers then ascended in declaration order (r3 blended, r5 fromColor, r6 toColor, r7 and r8 rows, r9 i, r10 k), so the target's numbers give the declaration order. `colors[i * stride]` without the row pointers scored 98.04.
seen: main/main/ui/ui_keyframe

### Prologue does `mr r29, r3; mr r30, r29`, then r29 takes a local struct's address → reassign the parameter to the local copy
fn_80037BAC works on a stack copy of its argument. `RigidBody* st = &buf;` left the parameter in one register and dropped the second copy (99.39, 4 bytes short). `RigidBody* saved = obj; ... obj = &buf; memcpy(obj, saved, N);` gave the target's three moves.
seen: main/main/model/body_physics

### Target has lwzu on a table element's field → repeat `table[i].field` with a local index, no element pointer
updateTextBlockFromRecord reads `textureContainerSlots[slot].layout` three times. A pointer to the slot gives plain `lwz 0x38(r)`. `int slot = graphics->textureSlot;` with the full expression at each use makes MWCC share the address and load the first with `lwzu`.
seen: main/main/text/text

### Menu descriptor reads use a larger stride than the asset table
The retail menus REL stores 54 consecutive 0x10-byte asset descriptors at .data 0x12EC0 through 0x1321F. Each descriptor has a size and flags at +4. The next two words at 0x13220 are zero.

The loop in allocMenuModelData reads 54 words at 0x12EC4 + i * 0x130. Retail uses nine iterations with six reads each. The fourth read lands outside that list at 0x13254. It reads 0x18ED7000 and keeps 0x08ED7000 after the mask. Keep the stride for the code match. Do not use this loop to infer the spacing of character descriptors.

The same allocation code appears inline in initMenuPreviewSlots and menuPreview_loadCharacterTask. No named call sites for these three functions appeared in the retail menus disassembly. Runtime use remains unverified.
seen: menus/menus/challenge/challenge_common

### Challenge Map model records and the animation set

Use the common symbol sizes to check the end of a struct. In menus.rel, the map pointer at 0x340140 occupies 0x7C bytes in the link map. Subtract its four bytes and the four-byte pointer at 0x3401BC. The animation set at 0x3401C0 takes the remaining 0x74 bytes. Its last known control byte is at offset 0x6C. The purpose of the last seven bytes is unknown.

Use `-common on` for this unit. The REL compiler emits these three objects in reverse definition order. Keep the orientation float at 0xB2B8 static so it stays in ordinary .bss. See [common symbol layout](../common_bss.md).

#### Loading

- mapModels_allocActors passes modelCount to initActorArray. The final loop comparison in mapModels_allocAnimBanks leaves that signed halfword in r3. The allocator uses the count to reserve one 0x86A0-byte buffer per actor.
- In mapModels_unpackMap the 19 model triples precede three animation groups of 7, 2 and 7. Use an int source index and s32 indices for the last six offsets.
- mapModels_setupActor relocates up to 15 nonzero archive words. A null layout at word 1 stops the load. A present word 5 initializes the animation state. The code uses that state without another null check.
- Each model record at +0xC04 has a 0x27C stride. The lookup table at +0x162 stores 120 u16 indices. Read each bone ID through the bone pointer array. Skip 0xFFFF. The code has no upper-bound check on the other IDs.
- The character byte at +0x252 selects attached hands. Monty uses 4 and 5. Petey uses 2 and 3. Goomba and Paragoomba use 6 and 7. Other characters use 1 and 0. Paragoomba also calls setParagoombaMirrorCallback before initSpecialHandBones.
- mapModels_queueActorAnim writes the sequence ID at +0x64 even if the transition mode is not 3. Mode 3 becomes 1.

#### Orientation

- The pointer at +0x2D94 addresses 0x28-byte actor entries. Position starts at +4 and rotation at +0x10. The setup loop also clears the callback at +0 and a byte at +0x26.
- mapModels_updateObjects negates the X and Z deltas. It passes Z in f1 and X in f2 to fn_2_4A1E8. The caller reloads only f1 after the zero tests. The X product remains live in f2. The same code appears inline in mapModels_drawObjects.

#### Open questions
- The item node (currentDrawingItem) is read through raw offsets: +0x14 s16 counter, +0x16 s16 file index, +0x28 s8 phase. MenuTableTask (menu_tables.h) has the same +0x28 phase but a u16 at +0x14, so it does not fit.
- characterHandFiles_mapModels and handPoseFiles_mapModels hold CharacterHandFiles and HandPoseEventSetFiles. Nothing in menus.rel references them; captain_model_load.c defines the same pair. Whether they are two pointers or one 2-element array is not known.
