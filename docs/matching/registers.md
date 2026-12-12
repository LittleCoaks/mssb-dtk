# Register allocation and statement shape

Register numbers, stack slots, saved-register counts, and load or store order that differ from the target while the opcodes otherwise match.

## Index
- Statement, load, or store order differs from target → move one statement at a time
- Same statements, different register numbers or stack slots → change local declaration order
- Global or pointer local used in several places → measure cached local against direct access
- Menu work buffer cached in a local, target stores pointer globals through `addi`/`stw 0` → assign from the array, read through the globals
- Array element base in the wrong register, or re-derived at each access → pointer local or direct index, per site
- Saved-register list or frame size differs from target → compare the prologue, then move the local's scope
- Index or address sum has a constant in the displacement, or its terms in the wrong order → put the base or constant first
- Call argument loads through an extra copy → pass the expression straight into the argument list
- Field or global read after a store or call is cached, or re-read where target reuses a register → measure per site
- Caller registers change, or an argument is in the wrong register → match the callee's prototype and argument order
- Extra `li` for a constant argument the target takes from a store's register → the callee has fewer parameters
- Local or address set before or after a call differs from target → move it to the side the target uses
- One-use `p = a + b` set before a call is computed after it in ours (`mr r3, rN` missing) → `p = a; p += b;`
- Read-modify-write differs from target → split into two statements, or test +=, -=, and x = x op k
- Commutative expression uses the same opcodes in other registers → swap the operands
- Target keeps one register for a working value, but ours uses a new local → reuse a parameter, loop variable, or existing local
- Load or store order inside a condition or chained assignment differs → assign inside the expression
- Stack offsets of locals or stack-passed arguments are reversed → declare locals in reverse of the target's stack order
- Local used in one branch or case keeps a saved register for the whole function → declare it in that block, or measure both
- Zero initialisation emits a li the target lacks, or li order differs → declare at first use, or chain the zero
- Return value register differs from target → return the variable that holds the value, or the new value
- Float register numbers or float load order differ → load operands into float locals, hoist loop constants, sweep float declarations
- Index or offset recomputed each iteration or each block → compute it once into a local, measure the inline form too
- Global load or table access moves with a static inline helper boundary → move the boundary or pass the global straight in
- Call sits in the wrong place relative to locals or loads → move the call up to where the target has it
- Two loops in one function differ in counter use → share one counter, or keep two, whichever the target shows
- Saved product (`t = x * s`) gets the highest float register, target's the lowest → save the value (`t = x`) and multiply inline
- Caller-saved registers differ around a loop and no declaration order helps → name the loop-invariant the compiler hoists
- Stored value that is used again takes a higher register than the base address, target's a lower one → take it from the store: `x = a[i] = expr;`
- Compiler hoists or merges a load or store through a pointer or global → drop const, or use extern volatile
- Callee-saved rotation stays wrong after every declaration order → split a sub-expression into a static inline helper
- Pointer cursor in a loop adds mr copies or changes colouring → index the array by the loop counter
- A global's first use sets a different base register → move the first use earlier in the source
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
- Long sum adds its first term last → put the constant or pointer first in the sum

### Statement, load, or store order differs from target → move one statement at a time
Moving one store or load changed register use by several points: 96.29 to 99.87 for one block, and 90.46 to 97.71 when a reset moved to the end. Stores the target makes before a call go above it (81.9 to 100). Two adjacent field stores in the wrong order fixed three functions when swapped. The response is not monotone, so measure each move. For a block of three to five statements, test every valid order: hill-climbing from the source order once stopped short (99.74 against 100.0). A store that looks dead still counts for the compiler, so keep the stores the target has.
In resetBatterAIBoxPosition, store the bounds at +0x10 and +0x14 before X and Z. This scored 100%. Storing X and Z first scored 82%.
seen: game/game/batting/batter_ai, game/game/fielding/fielder, game/game/ball/ball_physics, game/game/minigame/chain_chomp_sprint, menus/menus/rep_1028 and 26 more

### Same statements, different register numbers or stack slots → change local declaration order
MWCC assigns registers greedily in declaration order. That order also sets callee-saved numbers. Named locals rank in forward declaration order. Try one reversal of the small locals first. A full sweep helped some functions (one of 119 orders gave 100 in fn_3_1045A8) and did nothing in others, so stop after a full sweep of a small set. Each unit can need its own sweep: the same cos/sin pattern differed between camera.c and camera_script.c. A `register` hint had no effect at -O4. Renames and type changes that keep live ranges unchanged gave byte-identical output.
seen: game/game/fielding/fielder, game/game/camera/camera_script, main/Unknown/File_0x800b0a14, game/game/stadium/sta_c6 and 21 more

### Global or pointer local used in several places → measure cached local against direct access
The target re-reads a global at each use, and then a cached local takes a saved register. Other times the target holds one base across several uses, and a cache at function top matches. Caching at the top moved mainMenuScreen from 90.39 to 96.30 and lowered three other functions in the same unit. A cache for only the first access gave 84.67, against 63.03 with no cache (fn_1_66C4). Dropping a cached pointer gave 94.24 to 97.15 in one function and 99.67 to 72.87 in another. Cache a base only where the target keeps it live across several uses. The cache can cover only some uses: in setFielderValues the target kept the `g_GameLogic` address in r30 for the whole function and ours re-formed it with lis and addi at a late use (99.64, two instructions long); a `GameControlsStruct*` local declared with the other pointer locals and used only at that late site gave 100, where operand order, casts and retyping the field did nothing. Naming one piece of a shared address chain promotes that piece, so name only what the target keeps. An `s8` field read once (lbz + extsb) and shared by a table index and the next branch, coloured `lbz r6; extsb r4,r6` where the target had `lbz r4; extsb r4,r4`: an `int` local loaded just before that statement, used only until the next call, fixed it (99.91 to 100); an `s8` local did not.
seen: main/Unknown/File_0x80056f70, menus/menus/main_menu, game/game/batting/batter, game/game/stadium/sta_c1, game/game/fielding/fielder and 17 more

### Menu work buffer cached in a local, target stores pointer globals through `addi`/`stw 0` → assign from the array, read through the globals
In the menus prologue that sets `lbl_2_bss_1A824C = lbl_2_bss_1A8250` and its siblings, the target keeps each pointer global's address in a register (`addi rX, sym@l; stw rV, 0(rX)`), reads the active port only after every store, and reuses the forwarded value inside the switch cases. A `u8 *w = lbl_2_bss_1A8250` local, with accesses through `w`, folded the stores into `stw sym@l(rY)`, hoisted the read above them and took a saved register. Assigning every global straight from `lbl_2_bss_1A8250` and reading through `lbl_2_bss_1A824C` took fn_2_54BB0 from 86.05 to 86.70, and moving the `item`/`tbl`/`st` initialisers to the declarations then gave 88.03.
seen: menus/menus/dictionary

### Array element base in the wrong register, or re-derived at each access → pointer local or direct index, per site
A pointer local keeps one base in a callee-saved register. Indexing makes the target's lis and addi repeat at each access. Where the target keeps one base across a call, a pointer matched (42.4 to 96.83). Where it rebuilds the base at each access, indexing matched. Converting every access in one function gave 43.14, so decide per site. A pointer declared at the top gave 89.86, while assigning it only inside the block that stores through it gave 100. A zero-displacement `lhzx` in the target means no local pointer exists.
seen: game/game/fielding/fielder, game/game/camera/camera_script, game/game/ball/ball_fielder_collision, main/Unknown/File_0x8004617c and 11 more

### Saved-register list or frame size differs from target → compare the prologue, then move the local's scope
The prologue lists the saved registers and frame size. An extra saved register means a value lives longer in the draft, such as a local kept for later use. A function-scope pointer added +3.16 to one function, while the same local at branch scope scored 0.25 lower. Copying a struct into a local and passing its address closed a 16-byte frame gap (0xB0 against 0xC0). Hoisting two locals turned a three-register save into five (stmw r27). A temp used in only one case kept a saved register for the whole function, and moving it into that case lost about 0.75. A base pointer and a walking copy that share one variable shifted the stmw start, so keep them separate. Count the saves before adding another hoist.
seen: game/game/fielding/fielder, menus/menus/dictionary, menus/menus/stadium_select, main/Musyx/hw_dspctrl and 8 more

### Index or address sum has a constant in the displacement, or its terms in the wrong order → put the base or constant first
MWCC folds a constant at the end of an index into the load displacement. Put the constant or the base first to keep the add and addi the target shows. `arr[CONST + a + b]` and `3 + scene->firstHandle + cursor` matched, and `arr[i + K]` folded. A macro of the form `[(base) + (scene)->firstHandle + ...]` gained about 6 points unit-wide. Adding the base first moved one table address from 76.48 to 96.70. Take a `%` term before the divide (86.1 to 100). An `s32` loop index in place of `int` kept addi plus lhax and sthx (94.83 to 100). Avoid `(fh + a) + C` and `fh + (port + C)`, since they fold the constant or swap the operands. For target `add rX, fh, port; addi C; slwi 3; lwzx`, a static inline returning `graphicsRelatedArray[index + scene->firstHandle + port]` matched; staged `handle += port; handle += index;` kept the order but coloured fh and fh + port in one register (97.8 to 100). For target `add rX, fh, i; addi C`, write `fh + C + i` (a `(scene)->firstHandle + (base) + (i)` macro): `fh + (i + C)` gave `add rX, i, fh` (99.58 to 99.91, and the twin unit to 100).
seen: main/Unknown/File_0x80056f70, main/Unknown/File_0x800572c0, main/Unknown/team_management_screens, menus/menus/stadium_select, game/game/fielding/fielder, main/Unknown/File_0x80058394, main/Unknown/File_0x800576f0 and 11 more

### Call argument loads through an extra copy → pass the expression straight into the argument list
A value computed into a local, or in a separate statement before the call, adds a copy such as lwz plus mr or extsb. Passing the expression straight into the argument list reached 100, where a separate statement gave 91.6. A ternary passed as the last argument was closer than a precomputed local. `cb(n->flags & 8)` put the masked value in r3, where `if (cb && (n->flags & 8)) cb();` gave rlwinm. into r0.
seen: menus/menus/text_744C8, game/game/fielding/fielder, Unknown/File_0x800a8cbc.c, main/Unknown/File_0x8003a688 and 6 more

### Field or global read after a store or call is cached, or re-read where target reuses a register → measure per site
A cached `u8` status gave 97.58, and re-reading the field at every test gave 100. Reading `g_Ball.AtBat_ContactResult` at its three read sites removed a 7-instruction swap. Separate loads of one global, each in its own local, beat one shared temp (96.21 against 95.89). The opposite also happens: when the target forwards the register it just stored, `dx2 = predX - pos.x` beat a re-read by about one point. MWCC sometimes CSEs a reload back, so measure each case.
seen: game/game/fielding/fielder, game/game/stadium/stadium_framework, menus/menus/text_744C8, main/Unknown/objinit and 2 more

### Caller registers change, or an argument is in the wrong register → match the callee's prototype and argument order
Check every callee prototype against its definition and the argument's real type. A `u8` prototype where the definition takes `s8` made the argument a separate value and changed colouring across the block. A `u16` parameter changed the caller's registers, so fix the callers in the same change. Declaring a missing third parameter and passing `&table[idx]` matched a function stuck at 93.11 for four passes. A swapped argument pair (texMap and 0) reached 100 once the order was fixed. Parameter order sets load order: moving a float parameter took one function from 90.88 to 99.25, and moving an int flag last took three functions to 100.
seen: main/Unknown/File_0x8003a37c, game/game/ball/ball_visuals, game/game/batting/star_hit_sprites, menus/menus/text_0323C and 6 more

### Extra `li` for a constant argument the target takes from a store's register → the callee has fewer parameters
fn_8001FE00 ended with `li r5, 0` shared by the `sth` zeros and the call, ours loaded the zero twice; every respelling stayed at 98.97. The body of DrawSprite_TexObj never reads its third parameter and two other DOL callers leave r5 unset, so the r5 was only the stores' zero. Calling it with two arguments gave 100. Check the callee's body and other call sites before chasing an argument's register.
seen: main/Unknown/File_0x8001fe00

### Local or address set before or after a call differs from target → move it to the side the target uses
A local assigned before a call that clobbers registers can take a saved register. Declare it first, then assign it after the call (82 to 97). Address math placed before a call gave 416 bytes against the target's 464 (46.57%). Placed after the calls, it gave 464 bytes (58.30%). A store the target makes before a call goes above it (81.9 to 100). A saved base pointer must be set before the call, since a set after the call is copy-propagated away. Other addresses the target computes after the call, so test both sides.
seen: menus/menus/rep_1028, main/C3/skinning/SKNControl, main/Unknown/File_0x8003ae64, game/game/stadium/sta_c5 and 4 more

### One-use `p = a + b` set before a call is computed after it in ours (`mr r3, rN` missing) → `p = a; p += b;`
MWCC forward-substitutes a local with one definition and one use into that use, even across a call, so `upper = base + off; f(...); g(upper, ...)` computes `add r3` after the call. The target's `add rN` before the call plus `mr r3, rN` after needs a second definition: `upper = base; upper += off;` (also `upper = base + (off = h * n)` with an embedded assignment). Locals, order, casts and types did not stop the substitution. fn_800C07BC went 93 to 99.3, then 100 with declaration order.
seen: main/Unknown/File_0x800c07bc

### Read-modify-write differs from target → split into two statements, or test +=, -=, and x = x op k
`x = (x & ~m) | b;` gave one load and one store, where the target does `x &= ~m;` then `x |= b;`. That split moved one function from 80.4 to 88.2. Writing `delta.y` as one `=` followed by `-=` matched the target's statement shape. For a field, `frameToStartSwing -= 4` emitted an extra store and scored 94.65, while `x = x - 4` did not. But `p->sizeA += 0.38` beat `p->sizeA = p->sizeA + 0.38` by about 4.5 points on two functions. Measure all three forms on each site.
seen: debug/debug/rep_7730, debug/debug/rep_7978, game/game/stadium/sta_c2, game/game/batting/batter_ai

### Commutative expression uses the same opcodes in other registers → swap the operands
For `x = (x & MASK) | value`, the same opcodes landed in other registers. Writing `x = value | (x & MASK)` put the loaded value in an allocatable register. It fixed four functions, from 99.27 to 99.47 up to 100, and an adjacent block with them. Try operand swaps of commutative operators (`|`, `&`, `^`, `+`, `*`) before declaration sweeps. A swap inside a pointer-plus-int subscript made no difference. A common subexpression in a shared inputs block ranked last in the target. Check that block's commutative expressions before a declaration sweep.
seen: menus/menus/rep_0788, menus/rep_0788, game/game/batting/batter

### Target keeps one register for a working value, but ours uses a new local → reuse a parameter, loop variable, or existing local
Reusing the `slot` parameter as the loop counter took one function from 93.97 to 100. Writing `row *= 16` on the parameter, instead of `int i = row * 16;`, gained about one point in a caller. Reassigning a parameter for an offset (`handle = handle * 4 + 8;`) gave 99.04, where a fresh int local gave 84.1. A function-scope local that already has other writes can serve as a loop temp and gave an exact loop. For one value used as an index and as a byte offset, `chan *= sizeof(McardChannel)` inside the expression kept one register. A table index set by a switch and a later loop counter in the same callee-saved register are one variable: reusing `i` for both took two functions from 97.84 and 99.64 to 100 (the debug REL copy of the code does the same).
seen: game/game/batting/charge_effects, game/game/batting/batter, main/Unknown/spani_default, Unknown/mcard.c, main/Unknown/File_0x8004b7f4 and 2 more

### Load or store order inside a condition or chained assignment differs → assign inside the expression
`if (x <= (p = bound))` loads `x` first and keeps `p` in the same register. The embedded form gave 100 where the separate form gave 98.97. The same idea covers `switch (NODE_U16(item = cur, 0x1C))` (100 against 92.98 for a plain initialiser) and `if ((st = g.gameStatus) == X)` with the local declared last. Chained stores match a target that writes one value into two fields: `a->x = a->y = expr;` took one function from 92.74 to 99.28. `count = hugeAnimStruct.effectCount = 30;` kept `count` live and matched the target's `li`, while `count = 30; effectCount = count;` folded the constant away.
seen: game/game/minigame/toy_field_hud, menus/menus/rep_0AB0, debug/debug/rep_7978, game/game/stadium/sta_c2 and 6 more

### Stack offsets of locals or stack-passed arguments are reversed → declare locals in reverse of the target's stack order
In this compiler the first declared local takes the highest stack offset. Declaring `f32 outZ;` before `f32 outX;` fixed two stack-passed rows, and the same swap on register locals changed nothing. Declaring `Mtx local;` before a temp fixed two swapped matrix slots (99.61 to 100). Declaring `toBall` before `fwd` moved one function from 99.82 to 100. For struct arrays, declare `VecXZ a[2]` before `b[2]` to match the pointer offsets.
seen: game/game/fielding/fielder, main/Unknown/File_0x8000ba3c, main/Unknown/model, game/game/stadium/stadium_yoshi_park (now sta_c3)

### Local used in one branch or case keeps a saved register for the whole function → declare it in that block, or measure both
A local used only in one guard moved into it and gained 2.7 points (95.48 to 98.19). The opposite lost points: a `best` temp moved into case 0 of a stadium select lowered the match by about 0.75, so measure each placement. A pointer assigned inside a guard that only gates stores lost a register the target keeps across a call. Computing the pointer before the guard gained 20 points. Two arms that assign one variable from a call share one `mr` in the target. Use an intermediate local set in each arm and one assignment after the merge. When a guard proves a value, write the tested expression, not a literal.
When two saved registers trade places in only one of several similar `case` blocks, one function-scope local is shared between the blocks. In streamHandle the byte offset and the new position were r30/r27 in two cases and r27/r30 in the third. No declaration order fixed it. Declaring the offset inside each `case` block did (99.6 to 100, with the loop index declared before the struct pointer).
seen: game/game/fielding/fielder, menus/menus/stadium_select, menus/captain_select/captain_select and 3 more, main/Musyx/stream

### Zero initialisation emits a li the target lacks, or li order differs → declare at first use, or chain the zero
An explicit `= 0` at block entry emitted a li the target lacks. Declaring the local at its first real use moved one function from 86.44 to 90.60, since the target reuses a register that an earlier value frees. A chained `node->stop = i = 0;` shares one zero register between the store and the index, where separate statements emit two li. `for (i = 0, nCand = 0; ...)` fixed a volatile order. Initialising in the declarations (`int total = 0; u32 i = 0;`) gave 100 on one function, while separate initialisers gave 95.26 to 96.58.
seen: game/game/fielding/fielder, game/pitching/pitcher_stamina.c, game/game/pitching/perfect_pitch_gfx, main/Unknown/File_0x8006c100 and 3 more

### Return value register differs from target → return the variable that holds the value, or the new value
If the target leaves a new value in r3 after a call, return it. Returning the updated global (`return (lbl[0] = lbl[0] * 0x5D588B65 + 1);`) moved one function from 98.89 to 100, where the void version used a dead r0. An argument register reused after a call with no reload means the callee returns that value (88.66 to 99.92). A literal `return -1;` emits li, while the target extends the live register, so return the variable (`return (s8)found;`).
seen: menus/menus/main_menu, menus/menus/text_0323C, game/game/fielding/fielder, debug/debug/rep_7730 and 3 more

### Float register numbers or float load order differ → load operands into float locals, hoist loop constants, sweep float declarations
Comparing `*a < *b` inline gave f0 and f1 swapped (97.78). Loading each into an `f32` local first gave 100. The target keeps loop-invariant `.sdata2` constants in registers across the loop. Hoisting thirteen of them into locals moved one function from 39.20 to 91.48. Long-lived f32 locals take FPR numbers in declaration order, but the best order varies per function. Declaring `dz` before `dx` gave 99.36 to 99.74 on one function and cost another about 0.4, so sweep each function.
seen: game/game/stadium/stadium_framework, game/game/fielding/fielder, game/game/batting/batter_ai, main/Unknown/File_0x8005268c and 3 more

### Index or offset recomputed each iteration or each block → compute it once into a local, measure the inline form too
A per-iteration local for `i + const` moved a scene function from 83 to 87.5. A block-scope `int file = index * 0x13 + 1;` before the `if` gave 100, where the inline expression in the call left the work after the branch (69.6). `int fielderOffset = fielderIndex * sizeof(InMemFielder);` fixed a swapped base pair (89.18 to 89.55). An inline row base `(table + row * 6)[col]` scored higher than a pointer local for the same row (96.42 against 93.32). Measure both forms.
seen: main/Unknown/File_0x8004c9fc, game/game/fielding/fielder, twelve-small pass (loadBatterModelFromDisk) and 4 more

### Global load or table access moves with a static inline helper boundary → move the boundary or pass the global straight in
A static inline helper changes which CSE or LICM temp a struct global's load joins. Moving the boundary changed a base register and fixed every register number in one function. A global passed straight to a static inline loads with one lwz, while a local initialiser gives addi plus lwz. An accessor such as `sceneRecord(node, idx)` that returns `graphicsRelatedArray[firstHandle + idx]` gained 20 to 25 points on three callbacks. When the target computes a table address first, pass the table first to a static inline helper (86 to 100).
seen: game/game/minigame/bobomb_derby, menus/menus/text_8782C, eleven-small pass (playPlayerSelectedSound), twelve-small-DOL-files pass (File_0x800bd8c4)

### Call sits in the wrong place relative to locals or loads → move the call up to where the target has it
The target runs a call before a read or a local that comes after it in source. Moving `getOverlay()` ahead of the locals took one routine from 90.3 to 97.0. Writing a random roll as its own statement before the jitter fields took a function from 93.62 to 97.15, because the target does not keep the jitter in a register once rand runs. Check the call order in the asm before changing locals.
seen: rep_3CE0, main/Unknown/File_0x80039aa8, main/Unknown/File_0x80008E00

### Two loops in one function differ in counter use → share one counter, or keep two, whichever the target shows
A second loop with its own counter can cost a saved register. A shared counter cut a frame from 540 to 528 bytes, while the target at 552 needed two saved registers, so check which one the target uses. Reusing `i` for the second loop dropped one function from 100 to 98.72. `u32 i` for both loops made the second init an `mr` instead of a `li` (99.60 to 100), while a separate `j = i` copy was 2 points worse. Test a found flag as the index after the loop (`pos == 6`) in place of a separate flag.
seen: game/game/fielding/fielder, game/game/stadium/sta_c2, game/pitching/pitcher_stamina.c and 2 more

### Compiler hoists or merges a load or store through a pointer or global → drop const, or use extern volatile
With `const` on point parameters, MWCC hoisted all eight `lha` loads above the conversions. Removing `const` took one function from 52.69 to 100. Removing `const` from a descriptor pointer that the function writes through moved two functions to 100 (85.43 and 94.61). A loop that loads and stores one global twice lost a store without the qualifier (77.90). `extern volatile` kept both stores (88.10).
seen: main/Unknown/File_0x8000a0ac, main/Unknown/spani_default, main/Unknown/File_0x800b0a14

### Callee-saved rotation stays wrong after every declaration order → split a sub-expression into a static inline helper
A table, `m`, `i`, and `base` rotation through r28 to r31 held until `actor->unk98 = (actor->unk98 & 0xFC) | helper(0, actor, m)` moved into a static inline helper. A 720-order declaration sweep alone did not fix a rotation. In one display-state loop, a separate `j` put the state pointer in r31, and reusing another loop's `i` as the entry count fixed it. Reusing one variable for two jobs can cost a register, so give the first job its own variable, declared first. A three-entry `text_freeBlock` loop moved into a `static inline` helper fixed a base/counter swap that no declaration order, counter width or loop form fixed.
seen: main/Unknown/File_0x800576f0, main/Unknown/File_0x800bd8c4, main/Unknown/File_0x8003a688, defence_animation (animateDefence)

### Pointer cursor in a loop adds mr copies or changes colouring → index the array by the loop counter
MWCC creates induction pointers after the declared locals, which changes colouring. In one setup, `counts[i]` instead of an `int* activeCount` cursor gained 1.7%. Pointers stepped in lockstep through a loop leave extra `mr` copies, while `InputStruct* c = &g_Controls[i]` inside the loop matched. Indexed and cursor loops were identical in one draw routine, and the indexed form was easier to read. A `ChallengeTrackingStruct* ch` cursor beside `i` in two loops of a 2.7 KB routine rotated every callee-saved register in both; `g_Challenge.characters[i].field` took it from 98.74 to 99.92, and the compiler still made the `+0x34` cursor.
seen: rep_3CE0, near-miss pass (controller_input), File_0x80040fe0

### A global's first use sets a different base register → move the first use earlier in the source
In waitingForPitch, moving one `controls = &g_Controls[...]` assignment ahead of a position copy took one function from 91.4 to 99.51. In initializeSounds, `lbl_3_bss_1780[0] = -1;` as the first statement gave r3 and r4 swapped (95.59), and as the second statement gave 100. The first-referenced global took the higher register there.
seen: game/game/pitching/pitcher, game/game/sound/m_sound, game/game/fielding/fielder_ai

### Two-register swap between a tested field and a later read → read the field into a second pointer temp
`track = pipe->currentTrack` as its own pointer temp fixed a two-register swap in two sibling scan functions. A pipe-local form gave 97.75 and 98.27 with the temps swapped, and a separate `track` local gave 100 on both. Dropping that local fixed one function and took another to 63%. Test each function.
seen: main/C3/actor/act, main/Unknown/File_0x80025c58.c, twelve-small-DOL-files pass (sibling scan functions)

### One-use local or temp changes allocation across a routine → remove it and use the field or expression directly
A one-use local in a long routine can decide which register holds a counter or base. Removing one fixed a function (98.94 to 100) by folding the counter into a post-increment in the loop condition. In practice_fieldingRelated, removing a one-use `state` local moved the routine from 93.925 to 100. Test the field directly.
A u8 `captain` local read before byte stores through `(u8 *)&gameSettings` swapped three registers; reading `g_Challenge.captainCharID` in each compare matched (99.71 to 100), and MWCC still loaded it once.
seen: game/game/stadium/sta_c1, practice_modes (practice_fieldingRelated), main/Unknown/File_0x80049878

### Target recomputes `x - 1` that ours reuses from an earlier CSE → a no-op cast on one operand, `(u8)x - 1`
The star-move code (`translateStarPitchHitIndex(star - 1)`, then `swing = star - 1; pitch = star - 1;`) keeps `star` live across the call and recomputes pitch from it, while swing reuses the argument's value. Ours CSE'd both to the argument. `pitch = (u8)star - 1` (or `star - 1U`) gives a different expression tree and the target's code (96.9 to 100 with other fixes). The same block appears in text_76874.
seen: main/Unknown/File_0x80058394

### Target zero-extends a parameter twice (index register and again at each call) → index with `p & 0xFF`, pass `(u8)p`
gameSettingsLeftRightPressed has `clrlwi r9, r4, 24` for every array index and a fresh `clrlwi r3, r4, 24` at each call, with r4 live to the end. A `u8` parameter, a `u8` local copy, or `(u8)idx` at both sites all CSE into one register (94.45). An `int` parameter with `int port = idx & 0xFF;` for the indices and `(u8)idx` at the calls gave two distinct expressions and 100. A plain `int` index with no mask reached 98.25 (no `clrlwi r9`).
seen: main/Unknown/File_0x80049d8c

### Local loads into r3 then `mr` to a saved register, target loads it straight into the saved one → move the pointer cast into the declaration
fn_8006CF6C passes `currentDrawingItem` to `addGraphicsElementToScene(DrawingSceneStruct*)` and to `text_initializeNewChannel((UnkText988Arg*)scene, ...)` in a loop. A `DrawingSceneStruct*` local with the cast at the loop call gave `lwz r3; mr r28, r3` (95.33). Declaring it `MenuScene*` (or `void*`/`UnkText988Arg*`) with the cast in the initialiser gave `lwz r28; mr r3, r28` (100). The order of the stores and loads before the first call matched too.
seen: main/Unknown/File_0x8006cebc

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
MWCC folds `f = conv(a) / k;` forward into the next use, so `s` is converted (and its stack temp allocated) first. A later statement that reads and writes `f` (`f /= k`, `f *= v`, `f = f * v`) stops that for every earlier pair, which keep source order; pairs after it still fold. In byteWiseMultiply, bytes 0-2 as `f = c / 255.0f; r = s * f;` and byte 3 as `f = s; f *= c / 255.0f;` gave the target's slot order (89.38 to 95.81). Computing each byte into its own int and OR-ing them at the end fixed the OR registers (98.72).
seen: main/Unknown/sub

### Call result compared with a loaded field, cmplw operands reversed (`cmplw rLoad, rCall`) → assign the result to a narrow local first
`if (mcardCrc16(p, n) != hdr->crc)` gave `cmplw r0, r3` whatever the operand order or casts; the target's `clrlwi r3; cmplw r3, r0` came from `u16 crc = mcardCrc16(p, n); if (crc != hdr->crc)` (99.64 to 100). Prototyping the callee as u32 made it worse (93.27).
seen: File_0x80040fe0

### Saved product (`t = x * s`) gets the highest float register, target's the lowest → save the value (`t = x`) and multiply inline
Instruction order identical, but a named product temp living across several statements gets f7 where the target has f1: MWCC colours named locals last. In a rotation `m11s = m[1][1] * s; ... m[0][1] = m[0][1] * c - m11s;`, saving the element instead (`f32 m11 = m[1][1]; ... - m11 * s`) keeps the same schedule and gives the products expression-temp registers (99.33 to 100 for two functions). Operand order still matters: `s * m11` gave 99.87. Declaration order and which variable holds the product changed nothing.
seen: main/Unknown/File_0x80063028

### Entry `mr` copies of parameters come after the first loads in the target → `void*` parameters with typed locals
A typed parameter is copied to its saved register ahead of the first loads. A `void*` parameter assigned to a typed local (`sBone* bone = node;`) is copied as an ordinary statement, so the loads schedule first. actorBoneRelated went from 97.82 to 100 with all three parameters `void*`, the locals declared last in the order mtx, bone, actor. In fn_800B2DD0 only the second parameter is `void*`, and the first field read goes through the parameter itself (`flags = ((sBone*)node)->unk134;`), which put the `lhz` ahead of the `lfs` (99.04 to 100). Same-typed copies are folded and change nothing.
seen: main/C3/actor/act

### Parameter is copied to a second saved register before a loop (`mr r31, r30`) → match its type to the callee's, `int` against `s32`
fn_800B3C04 passed an `int slot` to `checkObjectVisibility(s32 slot, ...)`. `s32` is `long`, so MWCC makes a converted copy with its own register and hoists it out of the loop. Declaring the parameter `s32` removed the copy (98.69 to 99.77), and swapping two initialised declarations finished it.
seen: main/C3/actor/act

### Long sum adds its first term last → put the constant or pointer first in the sum
MWCC holds back the first term of `a + b + c + ...` and adds it at the end. In the target's `a + b + ... + f + round + sizeof(Actor)`, `sizeof(Actor)` is the first term in the source. A pointer plus several sizes needs no parentheses: `(u8*)base + a + b + c` gives `(a + b + c) + base`. A rounded size computed in the middle of the sum went into its own local first (maybeProcessActLayout, 96.64 to 98.11; moving the pointer assignment above a store gave 100).
seen: main/C3/actor/act

### Caller-saved registers differ around a loop and no declaration order helps → name the loop-invariant the compiler hoists
`if ((f >> 12) < (1 << (no + 1)))` in a counted loop hoists `f >> 12` into a compiler temporary, which is coloured apart from the locals: DoSetPitch had every instruction right and stayed at 97.74 over all 720 declaration orders. Assigning it to a local before the loop moved the other values into the target's registers, and the declaration order then settled the rest. The last r0/r4 swap there came from a `(u16)` cast on both uses of a shared `x >> 24`, which emits no mask.
seen: main/Musyx/synthmacros

### Stored value that is used again takes a higher register than the base address, target's a lower one → take it from the store: `x = a[i] = expr;`
fn_800A6354 had every instruction right, with the base, the array address and the new value in r5/r6/r7 against the target's r6/r7/r5. About 700 declaration orders, helpers, types and index forms did not fix it. `new_val = data.values2[data.count2]._00 = base - size;` did: the value of an assignment is a compiler temporary, numbered after the base address, and new_val becomes a copy of it. The reverse chain, `a[i]._00 = new_val = ...`, computes into the local and changes nothing.
seen: main/Unknown/File_0x800a6304
