# Units and splits
Split ranges, TU boundaries, and data ownership that stop a function or its data from matching.

## Index
- Shared pool literals across split units, undefined label on flip → merge the units that share the pool
- Base register reaches several data objects → the unit must define that data
- Jump or switch table outside any split → add a .data range over it
- Split .rodata or .data starts at a 4-aligned address, sha1 fails on flip → merge with the previous split
- Gap .text between split functions → give the gap to the unit whose data it uses
- Data object is extern in the unit → add its split range, then define it
- TU boundary unclear → read the data layout for boundaries
- Gap-sized .bss symbol, base-relative load names the wrong symbol → split symbols.txt at variable boundaries
- Relocs named `...data.0` differ on .data references → widen the .data split to cover the pooled block
- Split bss symbol gives ARG_MISMATCH → change the source and symbols.txt together
- .bss shared with an earlier function → the unit must span both functions
- Strings or path table used by another function → claim only what no other function uses
- Undefined label on flip from an auto split with a pooled string → grep the linked objects for it
- Caller of a stub in another .c keeps its bl → draft the caller now and recheck old "blocked" notes
- Wrong prototype in another unit's header → declare the correct prototype locally
- Dolphin SDK functions in an Unknown split score 57-82% → set mw_version GC/1.2.5n
- TU merge expected to move .text → merges do not change register allocation
- Address-window split lands mid-TU → check sibling callees before naming or moving a unit

### Shared pool literals across split units, undefined label on flip → merge the units that share the pool
MWCC does not share literal pools across TUs. Flipping one split alone fails to link (`undefined: lbl_803CC5A0`). The pool follows first use, so the split with the lowest-address first use goes in the merged unit.
seen: main/Unknown/sub, main/Unknown/File_0x80024bb4, main/Unknown/File_0x80024974, and 4 more

### Base register reaches several data objects → the unit must define that data
One pooled base reaches data in another unit (`lbl_3_data_19018 + offset`, or base + 0x200 and + 0x240). MWCC does that only inside one TU. Casts through the first table scored lower than defining both. Deep-base data (versus_screens, hud_scoreboard) moves into the reaching unit. Data reached only by symbol from several units can stay in a data-only unit.
seen: debug/debug/versus_screens, debug/debug/hud_scoreboard, game/game/stadium/sta_c6, main/Unknown/File_0x800dfdd4, and 2 more

### Jump or switch table outside any split → add a .data range over it
The table is outside the unit's split, so its relocs do not compare and `.data` stays at 0% while the code matches. Once the table is owned, a normal switch works (fn_2_52690 went 42.38% to 52.59%). A `.data` score that moves with code layout (100%, then 0%) reads as reloc offsets, not a regression.
seen: debug/debug/rep_7730, main/Unknown/sub, main/Unknown/File_0x80024bb4, menus/menus/captain_select/teamselect, and 1 more

### Split .rodata or .data starts at a 4-aligned address, sha1 fails on flip → merge with the previous split
MWCC gives string-only .rodata and .data 8-byte alignment. dtk warns `Alignment for <unit> .rodata expected 8`. A split can score 100% alone and still break sha1 when the Matching link moves its section.
seen: main/Unknown/File_0x800b0938, DOGet, stadiumCollisionRelated, File_0x8006c9d8

### Gap .text between split functions → give the gap to the unit whose data it uses
Check which data each gap function uses before assigning it. A gap that touches the unit's data is split in and called as the real function. A static used by a gap function blocks the unit's flip until the gap joins that unit.
seen: debug/debug/rep_3CE0, debug REL, menus

### Data object is extern in the unit → add its split range, then define it
Add the range to the unit's split first. Defining the object with the target's field values gave `.data` 100.00% (DustParams, 0x40 bytes). Function scores did not change.
seen: game/game/ball/ball_fielder_collision, debug/debug/rep_7920, debug/debug/rep_7BA0

### TU boundary unclear → read the data layout for boundaries
A TU's `.data` starts with a debug-menu string table and ends with its jump tables, in function order. Jump tables at the end of `.data` mark boundaries that `.rodata` does not. Code on both sides of a unit with no rodata of its own was one TU.
seen: menus, debug REL (rep_0010)

### Gap-sized .bss symbol, base-relative load names the wrong symbol → split symbols.txt at variable boundaries
objdiff names a base-relative load by its containing symbol and addend (`lbz 0x7(r31)` as `lbl_1_bss_2FAC+3`). A 0xD or 0x13 byte symbol covering several variables makes that name differ even when the code matches.
seen: debug/debug/rep_0250, debug/debug/rep_02A8

### Relocs named `...data.0` differ on .data references → widen the .data split to cover the pooled block
Code and data bytes match. The TU's pooled static block is wider than the split, so the names differ until the split covers it.
seen: debug/debug/rep_0250, debug/debug/rep_02A8

### Split bss symbol gives ARG_MISMATCH → change the source and symbols.txt together
Each new scalar split leaves a pool-marker reloc naming the new symbol. The target names the old symbol plus an addend. The access matches only after symbols.txt has the same split.
seen: debug/debug/rep_0610 (also the 3084, 5F7C, and 60xx splits)

### .bss shared with an earlier function → the unit must span both functions
`lbl_802EAF80` is also used by `manageFileReadingProcess`, earlier in `.text`. The unit must span at least 0x800A6900..0x800A77A0.
seen: main/Unknown/File_0x800a76bc

### Strings or path table used by another function → claim only what no other function uses
Strings written as C literals stayed at 4 files OK only where no other function used them. The next strings and the jump table belonged to the next function.
seen: twelve-small pass (PrepFilesToBeLoaded, handleLoadingProcess)

### Undefined label on flip from an auto split with a pooled string → grep the linked objects for it
A unit linked as `undefined: lbl_800E69A8` because an auto split used the same pooled string. Grep the `main.elf` inputs in build.ninja before flipping the unit.
seen: twelve-small-DOL-files pass (startMenuMusic)

### Caller of a stub in another .c keeps its bl → draft the caller now and recheck old "blocked" notes
A caller of an empty stub in another file keeps its real call (initializeMiniGameCharacters 1.5% to 100%). An old note called initFielders blocked, and this result conflicts with it. The stub's call passes two live arguments, so `void setFielderValues(void)` was the wrong prototype.
seen: game/game/fielding/fielder

### Wrong prototype in another unit's header → declare the correct prototype locally
Three headers carried `void f(void)` for functions that take arguments. Local extern declarations avoid editing those headers. Check each prototype against the asm, since two others were correct.
Check all declarations in the header before replacing a local extern. In rep_0B08, fn_2_4A1E8 takes two floats. Including rep_08E8.h also imports an incompatible declaration of fn_2_46C88. The local declaration keeps all 132 functions exact.
seen: menus/menus/rep_0B08, game/game/fielding/fielder

### Dolphin SDK functions in an Unknown split score 57-82% → set mw_version GC/1.2.5n
Names such as DS* and TEX* point to SDK code. Under GC/2.6 the init functions schedule `li 0`/`subf` differently and fold indexed addressing. GC/1.2.5n reached 98%. Not every charPipeline function needs it: ANIMGetTrackFromSeq matched under 2.6.
seen: main/Unknown/File_0x80091450 (TEXGet, DSInitList, and 3 more)

### TU merge expected to move .text → merges do not change register allocation
MWCC has no interprocedural register allocation. A merge changes same-TU inlining, data layout, and symbol names, not register choice inside a function. Treat a merge as a data and naming step.
seen: main/text/text

### Address-window split lands mid-TU → check sibling callees before naming or moving a unit
`fn_2_112F4` in the 0x110B0 window is a sibling of `text_initializeNewChannel`. The window cut in the menus REL spans more than one original TU.
seen: menus/menus/stadium_select
