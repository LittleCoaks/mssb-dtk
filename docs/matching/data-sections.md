# Data sections and symbol layout
Mismatches in .data, .bss, .sbss, .sdata, .sdata2 and .rodata: object order, object size, section placement, and relocation names.

## Index
- Several globals reached off one base register → split into objects at the target's offsets; merge only when the target has one object
- .bss or .sbss statics out of order or at wrong offsets → declare the file statics from the highest address down
- dtk split one object, or merged two, so the symbols differ from the target's objects → split or merge the symbol in symbols.txt, whichever the target's addresses show
- symbols.txt size larger than the target object (padding, gap, or extra bytes) → shrink the size to the bytes the code uses
- Relocation names or addends differ while the bytes match → split or merge the labels in symbols.txt at the reloc points
- Table reached as one earlier symbol plus an offset, or a coarse symbol holding several objects → split the symbol at each object start and define each table
- Unreferenced statics or gap bytes in .bss → declare them as file statics, one u8 per byte, in reverse address order
- Switch jump table in .data scores 0% or pairs with the wrong table → match the function size first, then define the unit's .data in C
- Object in .sdata, .sbss or .sdata2 with the wrong section or size → set the section attribute, or keep the array at 8 bytes or less
- Section short or long by alignment padding at a split start or end → move the splits.txt start or end; do not declare the padding
- const, static or extern on a data object changes its section or the load scheduling → match the target's storage class
- Odd-offset .bss object or split that links late → MWCC aligns arrays to 4 and .data to 8; split off a scalar or merge with the preceding unit
- Pointer local, struct view or named global gives different offsets → measure each per function, the winner changes
- Object is 4 or 8 bytes in the target but the declared size differs → fix the declaration or the symbol size, whichever the boundaries show
- Zero-initialised object lands in .bss but the target has it in .data → write it as an initialised object
- Statics in the wrong order even with correct declarations → the first reference or the definition position sets the order
- A .bss or .sbss symbol is larger or typed differently in the target → rule out common-BSS before changing the code
- symbols.txt size smaller than the accessed range → size the symbol to its accesses, or split it by access group
- Field or table type does not match the target's access width → retype it to the width the target uses
- Gap between referenced .bss statics with nothing else touching it → the object before the gap is that much larger

### Several globals reached off one base register → split into objects at the target's offsets; merge only when the target has one object
Split won in most units. A merged struct or u8 blob folds each offset into one displacement. Separate globals each get their own lis/addi. Separate file statics at the target's offsets pool behind one base. MWCC shares one section base only when a function touches three or more objects there. Merge won when the target had one object: rep_74A0 (labels at base+0x18C and base+5) and File_0x8004c9fc. Anchor indexing with literal offsets matched a shared base in rep_7730 (`(GXTexObj *)(base + 0x2cc)`). One containing struct won in text_channel, where the target's @ha/@l pair folds region offsets into the displacement, and any split changed the immediates.
seen: main/Unknown/File_0x800dfdd4, debug/debug/rep_0138, debug/debug/rep_7730, debug/debug/rep_0610, main/Unknown/File_0x80037054, and 23 more

### .bss or .sbss statics out of order or at wrong offsets → declare the file statics from the highest address down
MWCC lays out file-scope .bss and .sbss statics in reverse declaration order, so the last one declared gets the lowest offset. Declaring the set from the highest address down matched the target in fielder_ai (+0xd8 became +0x2c), rep_0610, sta_c0 and sta_c3. .data is the opposite: it follows declaration order, in address order. Two logs (sta_c1, sta_c2) declared split objects in address order and matched, so check the offsets after each change. When a sha1 check fails with every function at 100%, compare section symbol offsets from `dtk elf info` with symbols.txt.
seen: debug/debug/rep_0138, debug/debug/rep_0250, debug/debug/rep_02A8, main/Unknown/File_0x8004617c, and 18 more

### dtk split one object, or merged two, so the symbols differ from the target's objects → split or merge the symbol in symbols.txt, whichever the target's addresses show
Split won in File_0x80069b68 (a 0x10 descriptor and a 0xC request had been merged), in m_sound (`lbl_3_bss_1774` as s32[3] became three s32 statics, 91.5 to 98.6), in main_menu (`lbl_803CBCD0` as three 8-byte objects), and in fielder_ai (`lbl_3_bss_17F8` split into named arrays, 94.9%). Merge won where two symbols were one object: the 0x96000-byte UITexture buffer, which C cannot split because MWCC 4-aligns the second array (File_0x80039aa8), and byte tables where separate arrays grew .data by 4 bytes per pair (data_428C, data_8D88).
seen: main/Unknown/File_0x80069b68, menus/menus/main_menu, m_sound, fielder_ai, and 12 more

### symbols.txt size larger than the target object (padding, gap, or extra bytes) → shrink the size to the bytes the code uses
dtk sizes a symbol up to the next known symbol, so padding and gaps inflate it. Shrinking to the real bytes fixed .sdata or .sbss in graphic (0x8 to 0x4), frustum (0x8 to 0x4), File_0x800a6304 (0x210 to 0x20C, .bss 0 to 100%), synthIdleWaitActive (0x8 to 0x1), voiceListRoot (0x7 to 0x1) and rep_0DE0. A trailing .sdata2 pad shrinks the same way (lbl_803CCF10, 0x8 to 0x4). Declare the array from the byte dump when the code reads fewer bytes than the symbol holds (bobomb_derby). A `mulli` stride gives the element size, not the symbol size (SKAccBuffers, 0xC element in a 0x28 symbol).
Compare the COM sizes and first references in the object with the final ELF. GetAccBuffer references SKAccBuffers (0x18) before SKBuffers (0x10). The linked addresses are 0x803CB6FC and 0x803CB724. Keep two 0x0C entries despite the 0x28 address gap. A single common object such as g_PadInput retains its 0x80 size.
seen: main/C3/skinning/SKNControl, main/Unknown/File_0x800a9520, main/Unknown/graphic, main/C3/control/frustum, main/Unknown/File_0x800a6304, main/Musyx/synth, and 10 more

### Relocation names or addends differ while the bytes match → split or merge the labels in symbols.txt at the reloc points
Rows that differ only in the relocation target have the same instructions. The target keeps one unnamed label with an addend, and ours has named symbols at the same addresses. Splitting the coarse `lbl_*_data_*` entries at real object boundaries fixed charge_effects (99.68 to 99.79, and 99.87 to 100). A target `lbl+0x2` or `lbl+0x8` needs a split symbol at that address, because a local `&lbl[2]` does not change the addend (stadium_select). A constant folded into `lis lbl+0x2@ha` needs the same split (captain_select). Byte equality is not relocation equality: all data bytes in text_8782C matched, but eight switch relocations differed. For two dtk names on .rodata objects that the target copies as one local initialiser, claim both as `scope:local` (File_0x80023b90).
seen: game/game/batting/charge_effects, menus/menus/stadium_select, menus/menus/text_8782C, debug/debug/rep_7BF0, and 5 more

### Table reached as one earlier symbol plus an offset, or a coarse symbol holding several objects → split the symbol at each object start and define each table
Four tables in rep_7A28 have no symbol of their own. The code reaches them as `lbl_1_data_108E8 + 0x154`, `+0x3E8`, `+0x650` and `+0x8B8`. Check the earlier symbol's size and boundaries first. A 0x1000-byte read buffer reached as `lbl_X + 0x1000` belongs to a global label, not a local stack array (File_0x800a64e0, 99.32 to 100). Tables reached as `addi rX, base, 0x360` from one static base lost against extern structs, pointer locals and direct globals (56 to 76%). A static .data split with real initialisers reached 73 to 100% with no other change (actor_transform). A block read only through a pointer table can be defined in C from the target bytes (File_0x8004beb0). A coarse symbol holding 93 descriptors and six labels reached 100% once split at object boundaries (text_8782C). An unused include of a header emitted an 80-byte table that no source owned, and the checksum failed until the include was removed (at_bat_setup).
seen: debug/debug/rep_7A28, game/animation/actor_transform, data_only/rep_3B70, main/Unknown/File_0x800a64e0, and 5 more

### Unreferenced statics or gap bytes in .bss → declare them as file statics, one u8 per byte, in reverse address order
The target keeps unreferenced objects, and MWCC emits them when they are declared. Declare a gap byte as `static u8`, one per byte, because an array gets 4-byte alignment and the wrong symbol size. An `= 0` initialiser moved one static to the front (batter). A dtk `gap_*` label over a real gap becomes a named `scope:local` symbol. Before naming a pad, check the stores of the largest function that writes near it: pad_A028 and pad_A029 were the ring base and count in sta_c2.
seen: game/game/batting/batter, game/game/match_setup/versus_screens, game/game/stadium/sta_c2, game/game/stadium/stadium_framework, and 4 more

### Switch jump table in .data scores 0% or pairs with the wrong table → match the function size first, then define the unit's .data in C
Each jump table entry points at a case label, so the table cannot match until its function is the exact target size. A plain switch over seven dense cases produced the whole .data table with no declaration (stadium_framework, .data 0 to 100%). A 4-case switch in File_0x8004abd8 paired with the wrong table because the unit's .data held only the table, so the table sat at offset 0, not 0x75C. Defining every .data object in C put it at 0x75C. A new 38-entry table moved the tables after it by 152 bytes (rep_0788). A menus unit with no .data range leaves each switch about 3 instructions off (lis, addi, lwzx). The stadium_select log calls that a config limit, but main_menu reached 100% after getting a .data range that ends at its last table. With every function at 100% and the table still low, a case label is wrong: .text does not score which case value reaches a body. Subtract the two objects' `.rela.data` addends entry by entry; the odd ones out name the case values (synthmacros had 0x5B/0x5C for 0x5E/0x5F, .data 58.17 to 100).
seen: game/game/stadium/stadium_framework, main/Unknown/File_0x8004abd8, rep_0788, menus/menus/main_menu, and 4 more

### Object in .sdata, .sbss or .sdata2 with the wrong section or size → set the section attribute, or keep the array at 8 bytes or less
Objects of 8 bytes or less go to small data by default. An array over 8 bytes is addressed with lis/@l, not sda21, so a scalar is right when the target uses sda21 (`extern u8 lbl;` for a 0xA-byte symbol in small DOL files). A plain 12-byte array left .sdata at 85.7%. `__declspec(section ".sdata") u8 lbl[12]` gave 100% (File_0x80020278, File_0x80048c14). An uninitialised const goes to .sbss2 by default. `__declspec(section ".sdata2") const u32` keeps it in .sdata2 (File_0x80008E00). A table reached with lis/addi belongs in .data, not .sdata (File_0x800a1a70). A `u8[8]` extern that matched a sda21 access means the original was 8 bytes or less (File_0x8004617c).
seen: main/Unknown/File_0x80020278, main/Unknown/File_0x80048c14, main/Unknown/File_0x8004beb0, main/Unknown/File_0x80008E00, and 3 more

### Section short or long by alignment padding at a split start or end → move the splits.txt start or end; do not declare the padding
The target's .rodata-0 was 0xA0 bytes and ours 0x9C. The extra 4 bytes are alignment before an 8-aligned object, and dtk gives them to the previous split. Do not declare them (batter). Start a .data split at the pool base symbol, since the base offsets depend on it (stadium_draw: FrameCountOfEntireGame at 0x228, 0x14 bytes before the old start). A split that starts 4-aligned can link late: moving the start from 0x428C to 0x4290 linked byte-identically (data_428C). A unit that ends 0x1C bytes early may have its zero bytes taken by the next unit's `align:32` .data (File_0x800097a0). Widen a .data split to its real end when the region belongs to this unit (sta_c2, 0x182C0 to 0x188E4).
In Bob-omb Derby, the two bytes at .bss+0xB698 and +0xB699 need a split through 0xB6A0. Leave the next 0x18 bytes in the generated object until a reference identifies the owner. All four hashes pass.
seen: game/game/minigame/bobomb_derby, game/game/batting/batter, stadium_draw, File_0x800097a0, rep_7BF0, and 2 more

### const, static or extern on a data object changes its section or the load scheduling → match the target's storage class
`const` on six coordinate tables let MWCC hoist a load above a store through an out-parameter, because the store could not alias. Those tables were .data in the target, so dropping const moved one function from 90.60 to 99.05% (fielder). A `static` definition gives the file its own .data copy, so check the symbols.txt scope. An undefined symbol in the built .o (shndx=0) confirms an extern (sta_c1). A non-const static adds a .data section the target lacks, and that costs the whole section match (sta_c1). A global that another unit owns goes in the header as `extern`, not `static` (synth_vsamples). A non-const `f32 = 20.0f` compared against a value loads from .sdata, so declare it non-const (File_0x800bde8c). Separate objects and a cast pointer did not stop a hoisted load, but merging 41 dtk symbols into one `DbgTexEntry` array did (rep_7A28). An `extern f32 lbl[]` inside the unit's own .data range emits nothing, so define it with real initialisers (stadium_framework).
seen: game/game/fielding/fielder, game/game/stadium/sta_c1, main/Unknown/File_0x800bde8c, main/Musyx/synth_vsamples, and 2 more

### Odd-offset .bss object or split that links late → MWCC aligns arrays to 4 and .data to 8; split off a scalar or merge with the preceding unit
A dtk label at a 2-mod-4 offset, declared as an array, lands 2 bytes late and grows the section, even though objdiff still scores 100%. Split off the first element as a scalar (lbl_3_bss_B67A, lbl_3_bss_9CFE). Byte flags at odd offsets need one u8 each, which the .o symbol table confirmed (sta_c6, AE52 and AE7B/AE7C). A 4-aligned .data split linked late in mb_subfunc and grew main.dol .data by 0x20. Merging it with the preceding unit, which starts 8-aligned, linked byte-identically. text_5597C (.data of jump tables only, at 0x208F4) linked 8 bytes long for the same reason; its preceding unit, dictionary.c, calls into it, and merging the two gave .data the target's size.
seen: game/game/stadium/camera_script, scene_effects, sta_c6, mb_subfunc, and 1 more

### Pointer local, struct view or named global gives different offsets → measure each per function, the winner changes
In pitcher_fire_effect a local `slots` pointer scored 99.78, direct `lbl[N]` 95.3, and `slots[N].field` 86.1. In text_82CF0 a cached `u8 *step` local lost the repeated lis/addi and the BOOL test, so the global won. `(lbl_2_data_2D998 + 0x2EC)[i]` scored 93.92 against 91.45 for a pointer local. In sta_c5 named statics gained in dkBarrelAdvanceMotion (83 to 97) and lost in fn_3_EDFAC (-12 to -30). A store through `common_bss_4BC30[idx].src.*` scored 92.54, against 82.16 through a local entry pointer (rep_7920).
seen: pitcher_fire_effect, text_82CF0, sta_c5, rep_7920, and 1 more

### Object is 4 or 8 bytes in the target but the declared size differs → fix the declaration or the symbol size, whichever the boundaries show
Two opposite fixes both worked. In hardware.c, dspSRCType and dspCoefSel went from [3] to [4] (a trailing zero), so each is 8 bytes like the target's .sdata objects. In frustum.c, the symbols.txt size of lbl_803CCFD0 went from 0x8 to 0x4, and .sdata2 went from 90.91 to 100. lbl_803CB8E8 is 8 bytes in the target with only [0] read, so it is modelled as s16[4]. The next object's address decides which fix applies.
seen: main/Musyx/hardware, main/C3/control/frustum, main/Unknown/File_0x80048c14, main/Unknown/File_0x8006c100

### Zero-initialised object lands in .bss but the target has it in .data → write it as an initialised object
A zero scalar in .bss shifts every later .data object. Six zero s32 globals left .data 24 bytes short in rep_7BF0. The target kept them in .data, so declare them as initialised data. In rep_7A28, `void *x[1] = {0};` kept a zero scalar in .data. A pragma reproduces the layout but shows nothing about the source shape. A `gap_* = 0` filler in a data-only file is a .bss object to MWCC, so delete it.
seen: rep_7BF0, rep_7A28, data-only units (last-function sweep)

### Statics in the wrong order even with correct declarations → the first reference or the definition position sets the order
In File_0x800a76bc, declaration order had no effect. Referencing thread2Stack before readThreadStack moved the pool offsets to exact values. A split that is part of a larger TU cannot reproduce the whole TU's pool order alone, so merge it with its earlier users (initializeDVDSystem). A definition's position relative to its last user sets .bss order: the tags array came first unless its definition sat after its last user and before fn_800369DC (spani_default). A .data object out of address order left .data at 50% until moved (File_0x8003a37c).
In hw_aramdma, swapping the declarations of aramQueueLo and aramQueueHi changed nothing; .bss followed the first reference in emitted code. aramQueueInit (Lo, then Hi) was `static inline`, so aramQueueCallback (Hi first) set the order. A plain `static` helper is still inlined at its call site and gets an out-of-line copy, which mwld dead-strips; its references come first and gave Lo, Hi, buffers. In hw_dolphin, `= 0` statics came out in declaration order ahead of the one uninitialised static. With all of them uninitialised and declared last-to-first, .sbss matched. The same fix placed a small struct between scalars in stream: with `= {0, 0}` the struct moved to .sdata, and without it the struct came after every `= 0` static.
seen: main/Unknown/File_0x800a76bc, main/Unknown/spani_default, main/Unknown/File_0x8003a37c, main/Musyx/hw_aramdma, main/Musyx/hw_dolphin, main/Musyx/stream

### A .bss or .sbss symbol is larger or typed differently in the target → rule out common-BSS before changing the code
Run four checks, all negative for batter lbl_3_bss_34. No split in config/GYQE01 uses `common`. `scope:local` rules common out. The inflation needs two other common candidates in the same TU. The project default is common off. The extra 8 bytes stayed unexplained. For DebugMacroSteps at .sbss 50% (size 8), run the same check before any other change (docs/common_bss.md). Since 2026-12-10, `common_start: 0x803297E0` is set in config.yml and the region's tail is split per TU (docs/splits.md). The GC/1.3.2 linker inflates the first common symbol of every object, so a common split must hold exactly one TU's commons, and its first symbol must carry its true size. A `Matching` unit can own a common range only if its C defines those objects as commons (`-common on`). Otherwise leave the range to an auto object and keep the declaration `extern` (mcard, DisplayObject).
seen: game/game/batting/batter, main/Musyx/synthmacros, Unknown/mcard

### symbols.txt size smaller than the accessed range → size the symbol to its accesses, or split it by access group
The code reads past the end of the symbol, so the access lands in the neighbour. lbl_803C7A00 is 0x10 in symbols.txt, but the code reads up to +0x20, so MovieRingB was declared at the size its accesses need (movie). starMissionCompletionTracker is 0x4508 in symbols.txt but typed 0xAF8, with accesses at 0x40B8, 0x441D, 0x4445 and 0x44EF. Split the symbol by access group. A local extern cannot match it (text_0323C).
seen: main/Unknown/movie, menus/menus/text_0323C

### Field or table type does not match the target's access width → retype it to the width the target uses
lbl_80108B90 was typed u8[0x2C] and u8[0xC]. Retyping them to s32[11] and s32[3] let the record be initialised by word, with the same layout, and .data reached 100% (File_0x80062be4). An incomplete outer dimension, `extern s16 variantPairs[][5];`, matched an over-merged table (text_0323C). A typed definition moved generated tables in text_35EC0, so that trial was dropped. Check the generated tables before typing the data.
seen: main/Unknown/File_0x80062be4, menus/menus/text_35EC0

### Gap between referenced .bss statics with nothing else touching it → the object before the gap is that much larger
An unreferenced static declared in the gap is emitted after every referenced static, not in place, so it cannot fill a gap between two referenced ones. In File_0x800a7ad8 the target reaches statics at base+0x0, +0x150 and +0x15C, and the 0x180 block leaves no room for a trailing gap object, so the first array is 0x150 bytes although its code fills 0xEE and flushes 0x100. The tell that the target uses file statics at all is `addi rBase, r3, sym@l` followed by `addi rX, rBase, 0x0`; an extern global reloads its own lis/addi per use.
seen: main/Unknown/File_0x800a7ad8

