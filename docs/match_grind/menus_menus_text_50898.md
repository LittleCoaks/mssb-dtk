# menus/menus/text_50898  (.text 98.38%, 19/23 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_51470 | pending | 85.24 | no open item recorded; it inlines fn_2_513E8 |
| fn_2_513E8 | pending | 89.09 | no open item recorded |
| fn_2_5135C | pending | 55.78 | lis/addi scheduling of the three tables; target loads before the base addi |
| fn_2_512C0 | pending | 85.39 | base + 0x7294 in a register with idx*2 separate (lhax/sthx); target has an extra dead `b` |

## fn_2_51470
dead ends:
- `textBanks[..]->strings[idx]` typed in both branches: 72.3. Kept the raw form.
next: none recorded.

## fn_2_5135C
worked:
- Direct casts instead of three pointer locals: 46.1 -> 55.3.
next: lis/addi scheduling of the three tables; the target loads before the base addi.

## fn_2_512C0
worked:
- `((u16 **)(STATE_BLOCK + 0x54AC))[idx]` (add and lwz 0x54ac): 71.4 -> 82.5.
dead ends:
- Five address spellings of the 0x7294 counter: no gain. The array-cast form gives add and displacement, 77.3.
- Switch label orders (4 / default / 0): all equal.
next: base + 0x7294 in a register with idx*2 kept separate (lhax/sthx). None of the spellings tried did that.

## Function boundaries
- The nlopez99 rep_09B8 split extends fn_2_512C0, fn_2_513E8, and fn_2_51470 by one instruction each. The next symbol in each case already matches in this tree. Check each boundary before using those bodies.

## Open questions
- Record accesses are raw `*(u8 *)(STATE_BLOCK + off)`. See MenuScriptState in text_4D960.c for the script fields.
- The inningSetting lead also named rep_0788 fn_2_20D08. Not checked here.
