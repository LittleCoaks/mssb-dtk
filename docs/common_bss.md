# Common BSS

When passed the `-common on` flag, `mwcc` will generate global BSS symbols as **common**. The linker deduplicates common symbols with the same name, and allocates an area at the **end** of `.bss` for them.

This is a legacy feature, allowing uninitialized global variables to be defined in headers without linker errors:

```c
// foo.h
int foo;
```

With `-common on`, any TU that includes `foo.h` will define `foo` as a **common** symbol. The linker will deduplicate `foo` across TUs, similar to weak symbols. Common symbols are then generated at the **end** of `.bss`, after all other `.bss` symbols.

With `-common off`, `foo` would be defined as a **global** symbol, and the linker would error out with a duplicate symbol error if `foo.h` was included in multiple TUs.

In `splits.txt`, common BSS can be defined with the `common` attribute:

```yaml
foo.cpp:
	.text       start:0x80047E5C end:0x8004875C
	.ctors      start:0x803A54C4 end:0x803A54C8
	.data       start:0x803B1B40 end:0x803B1B60
	.bss        start:0x803DF828 end:0x803DFA8C
	.bss        start:0x8040D4AC end:0x8040D4D8 common
```

As shown above, a file can contain both regular `.bss` and common `.bss`. Marking common `.bss` appropriately is important for determining the final link order.

## Detection

Example from Pikmin 2:
```
00016e60 00000c 805069c0  1 .bss 	utilityU.a PSMainSide_CreaturePrm.cpp
00016e60 00000c 805069c0  4 @3464 	utilityU.a PSMainSide_CreaturePrm.cpp
00016e6c 000048 805069cc  4 saoVVOutput_direction___Q214JStudio_JStage14TAdaptor_light 	JSystem.a object-light.cpp
00016eb4 0000d0 80506a14  4 saoVVOutput___Q214JStudio_JStage14TAdaptor_actor 	JSystem.a object-actor.cpp
```

In this example, we see a symbol from `utilityU.a PSMainSide_CreaturePrm.cpp`. We know that this file is very close to the _end_ of the link order. Afterwards, there's a symbol from `JSystem.a object-light.cpp`, which is very close to the _beginning_ of the link order.

A file can't be both at the beginning and end of the link order, so it's a strong indication that `saoVVOutput_direction___Q214JStudio_JStage14TAdaptor_light` marks the beginning of the common BSS section.

One other indication from this example is the lack of a `.bss` section symbol from `JSystem.a object-actor.cpp` and any following files in the link order. Section symbols aren't generated for common BSS.

Without a map, it's harder to tell if there's a common BSS section, but guesses can be made. When looking at XREFs in Ghidra, if a symbol is close to the _end_ of `.bss`, but has XREFs from various addresses close to the _beginning_ of `.text`, it could be an indication of common BSS.

For games built with older versions of the linker, the inflation bug (described below) can also be used to detect common BSS.

## Inflation bug

In older versions of the linker (<= GC 2.6?), when calculating the size of common symbols, the linker will accidentally set the size of the first common symbol in a TU to the size of the _entire_ common section in that TU.

Example from Pikmin 2:

```
# Section Addr | Size | Addr | Alignment | Name | File
00017260 000188 80506dc0  4 mPadList__10JUTGamePad 	JSystem.a JUTGamePad.cpp
000173e8 000030 80506f48  4 mPadStatus__10JUTGamePad 	JSystem.a JUTGamePad.cpp
00017418 0000c0 80506f78  4 mPadButton__10JUTGamePad 	JSystem.a JUTGamePad.cpp
000174d8 000040 80507038  4 mPadMStick__10JUTGamePad 	JSystem.a JUTGamePad.cpp
00017518 000040 80507078  4 mPadSStick__10JUTGamePad 	JSystem.a JUTGamePad.cpp
00017558 00000c 805070b8  4 sPatternList__19JUTGamePadLongPress 	JSystem.a JUTGamePad.cpp
```

In this example, `mPadList__10JUTGamePad` is the first common symbol in the TU, and was inflated to include the size of all other common symbols in the TU. In reality, it's only supposed to be `0xC` bytes, given `0x188 - 0x30 - 0xC0 - 0x40 - 0x40 - 0xC`.

This can be useful to determine if symbols are in the same TU without a map: if a `.bss` symbol is much larger than expected, it could be the first common symbol in a TU. One can subtract the sizes of following symbols to find the true size of the symbol, along with the end of the TU's common symbols.

To reproduce this behavior, the `.comment` section must be present in the object. See [`.comment` section](comment_section.md) for more details.

## Using the inflation to group symbols

The inflation also works the other way: it can prove that several symbols
are one TU's commons. If a symbol's slot equals its real size plus the sizes
of the symbols after it, those symbols are one object, and the first one
carries its real size in `symbols.txt`. A pointer is the best case, since
its real size is 4. In menus.rel `hugeAnimStructPtr` is a pointer whose slot
is `0x7C = 4 + 4 + 0x74`, so it and the next two symbols are one TU
(`challenge_map_models.c`). The same check groups `stadiumRampTexObj` +
`stadiumRampTlutObj` (a `GXTexObj`, `0x2C = 0x20 + 0xC`),
`framesUntilCursorMovable` + `gameSetUpStep` (`s32[4]`, `0x74 = 0x10 + 0x64`)
and game.rel's `g_pCutsceneState` + `134C4` (a pointer,
`0x288 = 4 + 0x284`). A symbol whose slot is exactly its own size shows
nothing either way.

Commons are placed in link order, so a common's owner sits between the
owners of the commons around it. A reader linked before the previous
common's owner reads it as an `extern`.

## What MWCC and mwld do with commons in this game

Tested on 2026-12-20 with the project's compilers (small test files and
builds of the real units).

- Order of one object's commons. The DOL compiler (`-inline auto`, every
  version from 1.2.5 to 2.7) lists them in the order the compiled code
  first uses them; commons the code never uses come last, in reverse
  definition order. `extern` declarations, in a header or not, change
  nothing, and neither does the order of the definitions. With
  `-inline deferred` (the REL flags, and a few DOL files) the commons come
  out in reverse definition order, used or not. A DOL file whose commons
  are not in first-use order therefore had a function that mwld stripped,
  or was built with `-inline deferred`.
- Inflation goes to the first common in the object's symbol table, even
  when that common is defined for real in another object. The inflation is
  then lost, and the next common keeps its own size. In `team_management.c`
  tentative definitions of `inMemRoster` and `lineUpInfoStruct` (both
  defined in `roster_data.c`, and both used before `swapCharacterStats`) left
  `swapCharacterStats` at `0x140` with no inflation. A tentative definition that
  counts toward a common's inflation must come after it in the symbol table.
  The same happens when the first common was already placed by an earlier
  object: the object's other commons keep their own sizes.
- The inflated slot is the laid-out size of all the object's commons in
  symbol-table order, alignment padding included. It counts commons an
  earlier object already placed and commons that any object, earlier or
  later, defines for real. A real definition anywhere drops the common, and
  a duplicate common goes to the first object in link order. This explains
  menus `cssWork`'s slot: `0x68` plus the `0xBE4` of the `savedLineUpInfo`
  group, which `character_select` placed earlier.
- Unreferenced commons count twice in the gap after an object's first
  common: once in the inflated slot, and once as the objects themselves. If
  the first common really takes `R` bytes and nothing after it is
  referenced, the gap to the next object is `R + 2 * P`. menus
  `menuRelBootStartTick` is `4 + 2 * 0x1188 = 0x2314`.
- The demo builds' symbol lists (`config/US_DEMO`, `config/JP_DEMO`) test an
  inflation formula without a disc: where a type changed size between
  builds, the right formula holds in all of them.
- A common's alignment is its `st_value` in the object: 4 for arrays and
  structs (a `u8` array too), 2 for `u16`, 1 for `u8`, 8 for `double`.
  mwld places commons at that alignment.
- In the DOL, mwld strips commons that nothing references, but still counts
  them in the inflated slot. A tentative definition that a file never uses can
  therefore add to its first common's slot and leave no other trace.
- `config/US_DEMO` and `config/JP_DEMO` hold the symbol lists of two other
  builds. An inflation formula has to hold there too, with that build's sizes.
  That ruled out a wrong set of objects for `swapCharacterStats` that fitted retail
  exactly, and gave the right one (docs/splits.md, "Fifth pass: main DOL").
- objdiff counts no common symbols. Moving a matched ordinary `.bss` range
  into common takes its bytes out of both the data total and the matched
  data, so the matched figure drops without anything getting worse.
- Ordinary `.bss` with the DOL compiler: objects defined before their users
  come out in first-use order; objects defined after all their users come
  out in reverse definition order. A `static` defined after its users needs
  an earlier declaration, and MWCC accepts `extern` followed by `static`
  for the same object (no diagnostic), which keeps reverse definition
  order (`mcard.c`'s card buffers). Two `static` tentative definitions, one
  at the top and one at the end, give first-use order.
- With `-inline deferred`, ordinary `.bss` comes out in reverse definition
  order, used or not (`sprt.c`, whose third object no code references).
- With `-common on`, initialised data stays where it was, except that the
  REL compiler (`-sdata 0`) makes a zero-initialised scalar such as
  `short x = 0;` common too. In the DOL, globals of 8 bytes or less stay in
  `.sbss`.
- Before treating a gap after a unit's last object as someone else's data,
  check that object's real type size. debug.rel's "4 unreferenced bytes"
  before `gStadiumView` were the callback field of `gBatSimCamera`, a
  `DbgCam` (`0xDC`) that had been declared as `0xD8` bytes.
