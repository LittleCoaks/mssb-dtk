# game/game/stadium/sta_c5  (.text 99.93%, 72/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 99.40 | Every source with the target's barrel loop zero copies also spills barrelAnim in the first colouring round. |

## loadDKJungle
dead ends:
- Access to the B154 slots through DKJungleBss adds a spill. A direct barrel index also spills the animation ID.
- A single actor pointer for the bone parameter store and update changes the table loads.
worked:
- Use the barrel launcher, Klaptrap and draw hook tables at .data 0x1B820 to 0x1BA88.
- Add the model counts in s32. Narrow the count before adding the four effect slots.
- Keep the actor index local to each barrel. Use it for both the model and the first animation byte.
- Increment idx before i in the Klaptrap animation loop. The barrel animation loop uses the same order. This matches the instructions at +0x338 and +0x33C without changing the initializers.

dead ends:
- A byte counter for the barrel animation slot can reduce the number of register differences. It adds separate zero loads and lowers the full score. A separate byte offset and an inline actor getter also failed to match.
- Barrel loop zeroes: `objIndex = i = 0` with the actor index set after, in the `for` or from `i` (99.02); the actor index chained with `i` either way (98.93, 98.20); all three chained (98.93); both counters in the `for` initialiser (99.02).
- The actor index reusing klapCount, modelCount or barrelCount (99.03, or 99.06 with no block copy), the block copy removed (98.99) or reusing one of those locals (98.99).
- Changing the barrel counters and the lifetime of the Klaptrap index reduced the raw instruction differences from 51 to 43. The object score fell from 99.36 to 99.25. Compare the register operands before using that count.
- Copy forms for the actor index (`i = 0; usedAnims = i;`, `for (i = 0, usedAnims = i; ...)`, `objIndex = i = 0; usedAnims = i;`): 99.02, barrelAnim spilled.
- The actor index reusing barrelCount plus a new `s32 j` for the cannon loop (fill loop and `objects[objIndex + j]` too): 99.17. Its last colouring round claims the saved registers in the target's order, but barrelAnim is spilled to sp+0xA. A hill climb over its declaration order reached 99.20.
- barrelAnim instead of idx in the four statements after `barrelAnim = idx;`, or the two animation bytes written by a `static inline` helper with a u8 parameter: same code (copy propagation). An `int` parameter adds instructions (97.84, 98.15).
- The entry casts of sta_c1 (`((DKJungleBarrel*)entry)->...`) in place of the b, c and k locals: 98.38, one instruction longer, barrelAnim spilled.
- decomp-permuter, 30 minutes at `-j 4` on the committed source (base score 580, matching objdiff's 51 rows plus the block 15 order): about 19,000 candidates, none below 580.

tracer (2026-12-21):
- GPR colouring takes two rounds. The first spills the same 8 values in ours and in the target: cannonAnim (sp+0x8), klapAnim (0x9), idx + 3 (0xC), hazeAnim * 0x90 (0x10), idx * 0x90 (0x14), &g_d_GameSettings (0x18), &stadiumObjectCollision (0x1C) and the fn_3_F469C address (0x20). barrelAnim stays in a register (r31 in the target).
- Barrel loop zeroes in the target: `li r30,0` is the loop counter i, stored to objIndex, then `mr r28,r30` for the actor index and `mr r14,r30` for the strength-reduced model offset (actor index * 0x90). Ours gives usedAnims its own `li`, because value numbering shares a `li` only between temporaries and usedAnims is a named local's first web. The shared zero then coalesces with the offset (ours, `li r23,0`) instead of with i (target).
- With the target's copies the offset is a node of its own, and barrelAnim gets one more neighbour coloured before it. barrelAnim (spill cost 17: one def, one use in the loop) is the cheapest candidate at its pick (17/38), and by its turn the 18 saved registers are all held by neighbours. In ours the offset is merged with the zero and r14 is still free for barrelAnim.
- The first round can be replayed offline from `views.raw` (`ra.node`, `ra.order`, `ra.select` records; the replay agreed with every traced pick in both rounds). On the barrelCount + j graph, no renumbering keeps barrelAnim out of the spills: no single move of a named local or barrel loop temporary, and none of 3000 random orders of the named locals, of %32-%131, or of all nodes. It works only if barrelAnim's spill cost were 20 or more (a second def or use in the loop would do it), or if one of its neighbours did not interfere with it. So the target's code before colouring must differ in a way the final code does not show.
- The replay does give the target's spill set when the barrel loop holds one more coalesced temporary: any temp live through the loop body that a copy merges into another value (the counter, actor index, offset, launcher pointer, its base copy or the fn_3_F1674 and rodata_2D5C addresses). A coalesced node is never pushed, so every loop value keeps one more neighbour, the loop values are coloured before the cannon loop's values claim r14 and r15, and one of them shares done's register. In ours that node is the offset merged into the zero, which the target cannot have. One form of it is the counter's web numbered above the zero so that the counter is merged into the zero, but the zero comes from `objIndex = 0` (a code generation temporary), so every source counter numbers below it.
- Types of i, barrelCount and the actor index local on that variant: 99.17 when the actor index's type differs from barrelCount's (int against s32), 99.23 when they match or it is dropped. barrelAnim spills in all. A u16 actor index keeps barrelAnim in a register but loses the strength-reduced offset (98.89).
- Separate 3-row gap after the ActorObjectInitTable call: the target computes the loop bound `clrlwi r16,r14,24` and `li r20,0` before `addi r27,hugeAnimStruct@l`. Ours takes the address first: the stw, stb, stb store chain makes it urgent at cycle 1 in the scheduler before colouring.
next: Keep the target's zero copies (i holds the zero, the actor index and offset copy it) and find what adds one coalesced temporary inside the barrel loop without changing the final code: a copy between two temporaries that the allocator merges, such as an inline helper's formal bound to a local, or an IRO temporary assigned in the loop body. Check each candidate's first round with the replay (barrelAnim must not spill) before building. Tried without effect: s32/int/u32 getters for the model entry, a u8 helper for the animation bytes, an aggregate counter (`s32 bi[1]`, 97.6-98.0), a fresh u8 or s32 counter, `!=` and unsigned tests, `barrelCfg[i]` or `barrelCfg[barrelCount]` in place of `barrelCfg++` (98.88-98.97, longer), and i as the model entry index (99.15 on that variant, 98.91 on the committed source).

## Jungle draw order

At game.rel .text+0xF6154, the first shadow test reads byte +0x9D from the incoming view address. At +0xF61F0, the loop sets the base for the next object. The only caller passes the view from getCameraByMode(0). The first read, if the last object has a shadow, is at cameras[1].proj + 0x35 in bytes. It does not identify a stadium object. Keep the incoming address until the loop advances.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
