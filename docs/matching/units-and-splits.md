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
- Functions mid-unit look like their own file → test the string base and the data order before splitting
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
- Function moved between units drops → match the destination's extern types and data shapes

### Shared pool literals across split units, undefined label on flip → merge the units that share the pool
MWCC does not share literal pools across TUs. Flipping one split alone fails to link (`undefined: lbl_803CC5A0`). The pool follows first use, so the split with the lowest-address first use goes in the merged unit.
seen: main/main/system/sub, main/Unknown/File_0x80024bb4, main/Unknown/File_0x80024974, and 4 more

### Base register reaches several data objects → the unit must define that data
One pooled base reaches data in another unit (`toyFieldPanelColors + offset`, or base + 0x200 and + 0x240). MWCC does that only inside one TU. Casts through the first table scored lower than defining both. Deep-base data (versus_screens, hud_scoreboard) moves into the reaching unit. Data reached only by symbol from several units can stay in a data-only unit.
seen: debug/debug/versus_screens, debug/debug/hud_scoreboard, game/game/stadium/sta_c6, main/HVQM4/hvqm4dec, and 2 more

### Jump or switch table outside any split → add a .data range over it
The table is outside the unit's split, so its relocs do not compare and `.data` stays at 0% while the code matches. Once the table is owned, a normal switch works (saveSelect_update went 42.38% to 52.59%). A `.data` score that moves with code layout (100%, then 0%) reads as reloc offsets, not a regression.
seen: debug/debug/test_scenes, main/main/system/sub, main/Unknown/File_0x80024bb4, menus/menus/captain_select/teamselect, and 1 more

### Split .rodata or .data starts at a 4-aligned address, sha1 fails on flip → merge with the previous split
MWCC gives string-only .rodata and .data 8-byte alignment. dtk warns `Alignment for <unit> .rodata expected 8`. A split can score 100% alone and still break sha1 when the Matching link moves its section.
seen: main/Unknown/File_0x800b0938, DOGet, getStadiumSurface, File_0x8006c9d8

### Gap .text between split functions → give the gap to the unit whose data it uses
Check which data each gap function uses before assigning it. A gap that touches the unit's data is split in and called as the real function. A static used by a gap function blocks the unit's flip until the gap joins that unit.
The same goes for a unit's first functions. fn_2_5135C was stuck at 55% in challenge_save_select because it stores to three file statics at the start of challenge/challenge_message's `.bss`, reached through that unit's section base. Moving the boundary up to the first function that does not read challenge/challenge_message's data, and declaring the statics in challenge/challenge_message, matched it.
seen: debug/debug/rep_3CE0, debug REL, menus, menus challenge/challenge_message

### Data object is extern in the unit → add its split range, then define it
Add the range to the unit's split first. Defining the object with the target's field values gave `.data` 100.00% (DustParams, 0x40 bytes). Function scores did not change.
seen: game/game/ball/ball_fielder_collision, debug/debug/hand_track, debug/debug/movie_player

### TU boundary unclear → read the data layout for boundaries
A TU's `.data` starts with a debug-menu string table and ends with its jump tables, in function order. Jump tables at the end of `.data` mark boundaries that `.rodata` does not. Code on both sides of a unit with no rodata of its own was one TU.
Each TU reads its own copy of the debug-menu table. A function that reads a field of one copy belongs to that copy's TU (captainSelect_setCaptainIcons reads `css_main_menu_and_stats`'s `0x2B3A4`). Between functions that read no data, the link cannot decide (`0x7265C` and `0x72814` both gave `4 files OK`). Use the screen's shape instead: per-state handlers, then the dispatcher, the init that loads the UI list, and the exit.
seen: menus, debug REL (debug_menu), menus character_select/character_select_overlay/text_72814/css_main_menu_and_stats

### Functions mid-unit look like their own file → test the string base and the data order before splitting
MWCC reaches a unit's string literals from the start of its own `.rodata` (`...rodata.0` plus an offset), even strings the function never reads: dvdsys.o's ARAMTransfer loads offset 0 and adds 0x2C, 0x38 and 0x68. So a later function whose base register holds an earlier function's string shares its unit. In movie.c, MovStreamThread's base is 0x800E7B50, YUV2RGB's error string, and the `.data` runs movie_audioDMACallback's table, the converters' table, then movie_draw's and movie_update's, so a three-way split would make each outer part define the other's tables. The converters stayed in movie.c; their odd code came from an asm statement (diagnostics.md).
seen: main/main/movie/movie

### Gap-sized .bss symbol, base-relative load names the wrong symbol → split symbols.txt at variable boundaries
objdiff names a base-relative load by its containing symbol and addend (`lbz 0x7(r31)` as `gPage10Part+3`). A 0xD or 0x13 byte symbol covering several variables makes that name differ even when the code matches.
seen: debug/debug/viewer_2d, debug/debug/sound_test

### Relocs named `...data.0` differ on .data references → widen the .data split to cover the pooled block
Code and data bytes match. The TU's pooled static block is wider than the split, so the names differ until the split covers it.
seen: debug/debug/viewer_2d, debug/debug/sound_test

### Split bss symbol gives ARG_MISMATCH → change the source and symbols.txt together
Each new scalar split leaves a pool-marker reloc naming the new symbol. The target names the old symbol plus an addend. The access matches only after symbols.txt has the same split.
seen: debug/debug/character_viewer (also the 3084, 5F7C, and 60xx splits)

### .bss shared with an earlier function → the unit must span both functions
`lbl_802EAF80` is also used by `manageFileReadingProcess`, earlier in `.text`. The unit must span at least 0x800A6900..0x800A77A0.
seen: main/main/file/dvd_init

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
Check all declarations in the header before replacing a local extern. In challenge/challenge_map_actors, fn_2_4A1E8 takes two floats. Including challenge_common.h also imports an incompatible declaration of challengeMap_spawnActorBurst. The local declaration keeps all 132 functions exact.
seen: menus/menus/challenge/challenge_map_actors, game/game/fielding/fielder

### Dolphin SDK functions in an Unknown split score 57-82% → set mw_version GC/1.2.5n
Names such as DS* and TEX* point to SDK code. Under GC/2.6 the init functions schedule `li 0`/`subf` differently and fold indexed addressing. GC/1.2.5n reached 98%. Not every charPipeline function needs it: ANIMGetTrackFromSeq matched under 2.6.
seen: main/Unknown/File_0x80091450 (TEXGet, DSInitList, and 3 more)

### TU merge expected to move .text → merges do not change register allocation
MWCC has no interprocedural register allocation. A merge changes same-TU inlining, data layout, and symbol names, not register choice inside a function. Treat a merge as a data and naming step.
seen: main/main/text/text

### Address-window split lands mid-TU → check sibling callees before naming or moving a unit
`setElementIndexOnLastFrame` in the 0x110B0 window is a sibling of `text_initializeNewChannel`. The window cut in the menus REL spans more than one original TU.
seen: menus/menus/stadium_select/stadium_select

### Function moved between units drops → match the destination's extern types and data shapes
A moved function compiles against the destination's declarations. `extern int mainMenuCursorShown` in css_main_menu_and_stats (`s32` is `long`) changed MWCC's alias assumptions: the moved fn_2_73CBC fell from 100 to 97.12 and fn_2_73EFC to 99.46, and `s32` restored both. Reading a field of a `DebugMenuText` struct (`tbl.unk2A8[i]`) where the source used a standalone array dropped captainSelect_startOverlayShowAnim to 79.32. A separate `static u8[12]` matched. Compare every extern and data object that the moved code touches.
seen: menus captain_select/captain_select_overlay, menus css_main_menu_and_stats
