# Flip to Matching

Problems that show up when a unit reaches 100% and is flipped to Object(Matching) in objects.py: sha1 failures, missing extab, and link errors.

## Index
- `extab or extabindex at 0% with .text at 100% → add -cpp_exceptions on to the unit's Object`
- `sha1 fails with .rodata 0x50 bytes short in a second flipped unit → define REP_HEADER_DATA_FN per unit`
- `REL unit with out-of-order functions or .rodata → write the definitions in reverse address order`
- `sha1 fails with .data 0x10 bytes short → end the .data split at the last real byte`
- `dtk "Invalid alignment for split" on a split ending at a 2-mod-4 address → end it at the next 8-aligned address`
- `section sizes agree but sha1 fails with relocation addends off by 2 or 4 → check the .bss array type and size`
- `objdiff shows 100% but sha1 fails → the layout is wrong, not the code → diff the linked REL against orig`
- `flipped unit has .rodata 0x60 bytes more than the target → drop the unused include before flipping`
- `mwld warns FORCEACTIVE symbol doesn't exist for dtk string labels → set scope:local in symbols.txt`
- `DOL link fails with undefined symbol from another unit's object → merge the symbols first`
- `sha1 fails with a file-static outside the unit's split → check that all unit data falls inside its split`
- `extab below 100% and extabindex at 0% → define the functions in address order`
- `extab score moves with each function's saved GPR and FPR set → fix the register set, not the extab`
- `old-style mflr and stwu prologues in SDK code → the unit uses mw_version GC/1.2.5n`
- `unit at 100% with the linked build consuming the C object and all four hashes passing → flip to Object(Matching)`
- `link fails with multiply-defined globals from auto_NN_..._bss.o → the unit's .bss is missing from its split`
- `every function at 100% but extabindex at 0% and the flip fails sha1 → two functions are defined in the wrong order`
- `sha1 fails with every common or .bss address after one object off by 4 → a u64 or f64 member over-aligns that object`
- `dtk rel make: "Failed to find symbol X in any module" after a flip → define the split's common object with -common on`
- `objdiff marks loads and stores whose text matches → the target lacks a symbol at that address; report.json and sha1 are unaffected`
- `a function is inlined into one that comes before it in .text → the file was probably built with -inline deferred`

## Procedure
1. Confirm every function and every section (.text, .data, .rodata, .bss, extab) is 100% in objdiff.
   If a section is missing from the unit's split (often `.bss`) or a range covers trailing padding, fix the unit's own entry in splits.txt as part of the flip. Touch no other unit's ranges without approval.
2. DOL units only: if splits.txt gives the unit an extab range, add `extra_cflags=["-cpp_exceptions on"]` to its Object.
3. REL units: the definitions must be in reverse address order (see the entry below).
4. Fix any repHeaderData, .data or .bss issue listed below. Set `scope:local` in symbols.txt for FORCEACTIVE string labels that would otherwise clash.
5. Change the unit's `Object(NonMatching, ...)` to `Object(Matching, ...)` in objects.py and rebuild. The sha1 check must print "4 files OK".
6. If it fails, run `dtk shasum -c` on the four files and binary-diff the failing module against `orig/GYQE01/files/<module>.rel` (or main.dol).

### `extab or extabindex at 0% with .text at 100% → add -cpp_exceptions on to the unit's Object`
The original build used `-cpp_exceptions on` for DOL units with extab. Without it the object emits no exception tables, so extab or extabindex score 0% and the unit cannot flip. Adding the flag to the 51 Unknown units with extab or extabindex in splits.txt changed no .text.
seen: main/Unknown (51 units), text/text_channel, system/scene_task_run, main/main/file/dvd_init, and 1 more

### `sha1 fails with .rodata 0x50 bytes short in a second flipped unit → define REP_HEADER_DATA_FN per unit`
`repHeaderData` in include/header_rep_data.h is a weak local static, named after the enclosing function. mwld folds identically named weak symbols, so one copy vanishes. Moving the include does not help. Add `#define REP_HEADER_DATA_FN getRepHeaderData_<unit>` before the include in each newly flipped unit of a module that already has a Matching unit using the header.
seen: game/game/batting/batter, game/game/minigame/toy_field_hud, game/game/ball/foul_detection, at_bat_setup, and 2 more (incl. game/game/camera/camera)

### `REL unit with out-of-order functions or .rodata → write the definitions in reverse address order`
With `-inline deferred`, MWCC emits functions in reverse source order, and the literal pool follows. objdiff can still score 100% while the linked REL is laid out backwards. Write the definitions highest .text offset first, and keep static inline helpers above their callers. In captain_select, reversing 17 definitions moved .rodata from 58.70% to 97.78% and .text from 91.64% to 92.10%. No function regressed. objdiff.json sets reverse_fn_order for challenge/challenge_board.
seen: menus/captain_select/captain_select, menus/challenge/challenge_board, menus/system/yd_step, debug/particle_editor, and 1 more

### `sha1 fails with .data 0x10 bytes short → end the .data split at the last real byte`
MWCC does not emit trailing alignment padding, and our linker does not insert it. A split that covers the padding comes out 0x10 bytes short. End the split at the last real byte (0x273DC, not 0x273E0) and shrink dtk's gap symbol to match. After the flip, objdiff can stay near 99% because our relocations use `...data.0+off` and the target uses `lbl_3_data_*+off`. Trust the sha1 check.
For adjacent linked objects, leave alignment outside both splits. In game.rel, end star_effect_glow at 0x273DC and start stat_book at 0x273E0. Assigning the four bytes to stat_book scores 99.91% for its .data. The gap gives both objects 100% and all four hashes pass.
seen: data_only/rep_3B70, data_only/rep_3C80, main/main/frontend/game_setup_screen (4-byte gap after its jump table), debug REL (debug_menu), main/Musyx/hw_dspctrl (.data and .rodata in the DOL: shrinking the symbols to 0x12 and ending both splits at the last real byte took them to 100%, sha1 unchanged)

### `dtk "Invalid alignment for split" on a split ending at a 2-mod-4 address → end it at the next 8-aligned address`
dtk starts an auto split where the previous split ends, and that address must be at least 4-aligned. star_dash's last `.bss` object ends at `0xB782`, and chain_chomp_sprint starts at `0xB790`. Ending the split at `0xB782` stopped configure. `align:16` on chain_chomp_sprint passed configure but failed the sha1 check: our compiled object's `.bss` is 8-aligned, so it linked at `0xB788`. Ending the split at `0xB788` left `0xB788-0xB790` to an 8-aligned generated object, and all four hashes passed; the unit now owns those bytes too (docs/splits.md, fifth pass). menus records_trophy_scene ends at `0xB2A8` for the same reason.
seen: game/game/minigame/star_dash, menus records_trophy_scene

### `section sizes agree but sha1 fails with relocation addends off by 2 or 4 → check the .bss array type and size`
The relocation addends are what differs in the linked REL. A `.bss` array that dtk sized from a gap gives this result. In one case the real object was a plain `u16`, and the last 4 bytes were inter-unit padding. The compiler lays `.bss` out in reverse declaration order, so check the declaration order too.
seen: debug REL (debug_menu, hand_track), game/game/batting/batter

### `objdiff shows 100% but sha1 fails → the layout is wrong, not the code → diff the linked REL against orig`
objdiff matches functions by name, so a layout fault can score 100%. If a module .rel fails, binary-diff it against `orig/GYQE01/files/<module>.rel` before guessing. Then fix the layout in source: the end of a .data split, a `.bss` array, a weak fold, or the definition order.
seen: game/game/batting/batter, debug REL (debug_menu)

### `flipped unit has .rodata 0x60 bytes more than the target → drop the unused include before flipping`
objdiff scores .text only, so the unit showed 100% while our object still carried a `repHeaderData` from an unused `#include "header_rep_data.h"`, plus `_half` and `_three` from dolsqrtf2. Compare the section lists with `llvm-objdump -h`.
seen: game/pitching/pitcher_stamina, at_bat_setup

### `mwld warns FORCEACTIVE symbol doesn't exist for dtk string labels → set scope:local in symbols.txt`
dtk names string literals `lbl_N_rodata_NNN` and FORCEACTIVEs every global. Our object keeps those strings local as `@nnn`, so mwld warns and ignores them. The link output is byte-identical. Add `scope:local` to those data:string entries in the module's symbols.txt. A float pool label (`lbl_2_rodata_890`, data:float) gave the same warning and the same fix.
seen: menus/system/yd_step (applies to all REL units), menus/menus/challenge/challenge_map_warp

### `DOL link fails with undefined symbol from another unit's object → merge the symbols first`
After the unit was set to Matching, the link failed with `undefined: 'lbl_802706FE'`, referenced from mcard/mcard_scene.o. The flip succeeded after the symbols were merged.
seen: main/main/graphics/screen_capture

### `sha1 fails with a file-static outside the unit's split → check that all unit data falls inside its split`
hw_dolphin's `dram_image` is file-static and lies outside the unit's split, so the flip failed.
seen: hw_dolphin

### `extab below 100% and extabindex at 0% → define the functions in address order`
With the functions defined out of address order, extab was 78.57% and extabindex 0%. Reordering into address order gave 100%. REL units use reverse order instead (see the reverse-order entry).
seen: main/main/frontend/boot_scenes

### `extab score moves with each function's saved GPR and FPR set → fix the register set, not the extab`
extab encodes each function's saved GPR and FPR set. A draft with the wrong saved set scored 91.67%, and it fell to 87.50% after the redraft. The extab clears when each function matches register for register.
seen: main/main/graphics/shadow_map

### `old-style mflr and stwu prologues in SDK code → the unit uses mw_version GC/1.2.5n`
Dolphin SDK code shows `mflr; stw r0,4(r1); stwu` prologues in the target. These appear only with `mw_version GC/1.2.5n`. This is a build fact.
seen: main/Dolphin/gd/GDTexture

### `unit at 100% with the linked build consuming the C object and all four hashes passing → flip to Object(Matching)`
After three title-screen stubs matched, title_screen went from 1.28% to 100%. The linked build consumed the C object, and all four hashes passed. The unit was flipped only after `dtk shasum -c` passed on all four files.
seen: menus/main_menu/title_screen

### `link fails with multiply-defined globals from auto_NN_..._bss.o → the unit's .bss is missing from its split`
synth.c defines 13 `.bss` globals (synthInfo, inpAuxA and others, 0x8030E388-0x8030F970), but its splits.txt entry has only .text, .sbss and .sdata2. dtk puts those globals in an auto bss object, so the flipped unit defines them a second time. objdiff still showed 100% because it does not score the missing section. The split needs a `.bss` range before the flip. Adding or trimming the flipping unit's own ranges is part of the flip and needs no approval, as long as no other unit's range moves and the sha1 check passes. Changing another unit's range still needs approval. Before 2026-12-10, a `.bss` range at or above `0x802E9F80` made dtk's link order cyclic. `common_start` in config.yml has fixed that, and synth, hw_aramdma and hw_dolphin now own their `.bss` (docs/splits.md, "the common `.bss` region"). A claim that ends exactly at `0x803297E0` still turns the big auto chunk common and breaks its layout.
If the unit declares those objects `static`, there is no link error: the auto object and the unit each keep a copy, later `.sbss` shifts, and all four sha1 checks fail. `nm main.elf` shows the names twice (`B` and `b`). Unreferenced functions in the object are dead-stripped, so extra functions alone do not break the link.
seen: main/Musyx/synth, main/Musyx/hw_aramdma, main/Musyx/hw_dspctrl

### `sha1 fails with every common or .bss address after one object off by 4 → a u64 or f64 member over-aligns that object`
objdiff scored 100%, but the DOL had `DSS_Head1` and all later common objects 4 bytes too high. Its struct had u64 members, so the compiler aligned the array to 8, and the target address (`0x803C7A24`) is only 4-aligned. A struct in an object at such an address has no u64 or f64 member. The target's low-word-first store pairs, which had suggested `u64 x = 0`, also come from `x[0] = x[1] = 0` on a `u32 x[2]`. Check the address of every object of the type before typing a field as 8 bytes.
seen: main/main/system/scene_task_list

### `every function at 100% but extabindex at 0% and the flip fails sha1 → two functions are defined in the wrong order`
objdiff pairs functions by name, so it does not see their order. file/character_files stayed unlinked with all 20 functions at 100% because `waitForStadiumFile` was defined above `fn_80022A24`. Compare the relocations: `objdump -r -j extabindex` on the target and our object lists the functions in order. Put the definitions in address order and declare the later one above its caller.
seen: main/main/file/character_files

### `dtk rel make: "Failed to find symbol X in any module" after a flip → define the split's common object with -common on`
scene_effects declared `extern SceneFx g_SceneEffects;`, but its split owns the common `.bss` range that holds it (0x35154-0x355D4). After the flip no object defined the symbol, and `dtk rel make` failed while resolving game.plf. Defining `SceneFx g_SceneEffects;` in the unit and adding `extra_cflags=["-common on"]`, as its neighbours stadium_framework and minigame_framework have, linked with all four hashes passing. First check that the unit's other uninitialised globals are `static`: `-common on` would move the rest to the common area. See data-sections.md on common ranges. splits.txt gives stadium_draw a `common` .bss range, 0xD714-0xDE94, which is exactly `g_StadiumDetails` (0x780 bytes). The NonMatching build links dtk's split object, which defines it. Our C object only declared it through a header, so after the flip no module defined it and `dtk rel make` stopped. Define the global in the unit and add `extra_cflags=["-common on"]`, as the other common owners in game.rel do. In a REL, `-common on` makes every uninitialised non-static global common, so make the unit's other `.bss` globals `static` (`crowdTextureSwapFunc`, already `scope:local` in symbols.txt). All four hashes passed.
seen: game/game/animation/scene_effects, game/game/stadium/stadium_draw

### `objdiff marks loads and stores whose text matches → the target lacks a symbol at that address; report.json and sha1 are unaffected`
dtk tags each base-register access (`0x10(r30)`) to a known symbol with an R_PPC_NONE relocation naming it. A byte with no symbols.txt entry gets no tag in the target, while our object names its static, so objdiff's function view marks the row although the instruction is the same. loadWarioPalace had four such rows for palaceFirstNadoRing and A029; report.json scored it 100, and the flip linked with all four hashes passing. Adding the symbols with `scope:local` clears the rows.
seen: game/game/stadium/sta_c2

### `a function is inlined into one that comes before it in .text → the file was probably built with -inline deferred`
At `-inline auto` MWCC inlines only a function that is already defined. In movie.c the body of movie_getStatus (0x800AD490) is inlined into movie_update (0x800AD070). Defining them in address order loses the inlining, and defining movie_getStatus first swaps the two in the linked DOL. objdiff scores 100% either way, extab and extabindex included. A shared `static inline` helper with a wrapper fails when the function returns early: the wrapper is 16 bytes longer. An `inline` definition is not emitted at all. With `-inline deferred` and the functions in reverse address order, the DOL is byte-identical. terrain_effects shows the same evidence. In sprt setCurrentSpriteProjection and setSpriteZMode are inlined into clearSpriteLayerZ, before them in `.text`. Shared `static inline` helpers match that at `-inline auto`, so the .bss order settled it (data-sections.md, "Statics in the wrong order").
seen: main/main/movie/movie, main/main/effects/terrain_effects, main/main/graphics/sprt
