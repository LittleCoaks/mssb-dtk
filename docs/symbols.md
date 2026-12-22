# `symbols.txt`

This file contains all symbols for a module, one per line.

Example line:

```
__dt__13mDoExt_bckAnmFv = .text:0x800DD2EC; // type:function size:0x5C scope:global align:4
```

## Format

Numbers can be written as decimal or hexadecimal. Hexadecimal numbers must be prefixed with `0x`.

Comment lines starting with `//` or `#` are permitted, but are currently **not** preserved when updating the file.

```
symbol_name = section:address; // [attributes]
```

- `symbol_name` - The name of the symbol. (For C++, this is the mangled name, e.g. `__dt__13mDoExt_bckAnmFv`)
- `section` - The section the symbol is in.
- `address` - The address of the symbol. For DOLs, this is the absolute address (e.g. `0x80001234`). For RELs, this is the section-relative address (e.g. `0x1234`).

### Attributes

All attributes are optional, and are separated by spaces.

- `type:` The symbol type. `function`, `object`, or `label`.
- `size:` The size of the symbol.
- `scope:` The symbol's visibility. `global` (default), `local` or `weak`.
- `align:` The symbol's alignment.
- `data:` The data type used when writing disassembly. `byte`, `2byte`, `4byte`, `8byte`, `float`, `double`, `string`, `wstring`, `string_table`, or `wstring_table`.
- `hidden` Marked as "hidden" in the generated object. (Only used for extab)
- `force_active` Marked as ["exported"](comment_section.md) in the generated object, and added to `FORCEACTIVE` in the generated `ldscript.lcf`. Prevents the symbol from being deadstripped.
- `noreloc` Prevents the _contents_ of the symbol from being interpreted as addresses. Used for objects containing data that look like pointers, but aren't.
- `noexport` When `export_all` is enabled, this excludes the symbol from being exported. Used for symbols that are affected by linker `-code_merging`.
- `stripped` Indicates a symbol that was stripped by the linker. Used for symbols that affect the [common BSS inflation bug](common_bss.md), despite not existing in the final binary.

## Names in the other versions

The versions share one source, so they share its names. `tools/carry_symbols.py` writes the other versions' `symbols.txt`, `splits.txt` and `config.yml` from the USA ones, and is the only thing that edits them:

```
python tools/carry_symbols.py GYQJ01
```

Rerun it for each version after a change to the names, sizes or splits in `config/GYQE01`. It analyses the target game from scratch each time, so a hand edit to its output is lost. Put fixes in `config/<VERSION>/carry.txt` (the script's docstring has the format). It writes every pair, with a confidence and a reason, to `build/carry/<VERSION>/pairs.tsv`.

**Placeholders always hold the USA address.** `pitch_updateInFlight` means "the function at `0x73F2C` in the USA `game.rel`", in every version and in the source. In `config/GYQJ01/game/symbols.txt` that name sits on the Japanese counterpart, which has another address, given on the same line. This is what the Ocarina of Time decomp does with its `func_80XXXXXX` names, which all come from one version. The other choice, one placeholder per version, would need a table of `#define`s for each version, because the source can use only one name.

A symbol with no USA counterpart keeps the name dtk gave it, which holds its own address. If USA already uses that name for something else, the version is added to it: `lbl_3_rodata_BE0_GYQJ01`. So a placeholder in another version's config is a USA address if `config/GYQE01` has the same name, and that version's own address if not.
