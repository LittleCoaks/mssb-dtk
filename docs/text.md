# On-screen text

How the game stores and draws its text, the two script formats that drive Challenge mode dialogue, which menu words are text and which are textures, and how to write text references in the decomp.

## Where text lives

All text the player reads comes from text bank files in `ZZZZ.dat` (`text/` in `config/GYQE01/assets.txt`). The binaries hold no text of their own in the game's encoding: a scan of `main.dol` and the three RELs for glyph strings (glyph codes ending in `0x4000`) found none. The C strings in the binaries are debug text and file names, which already read as plain strings in the source.

A mode loads a bank file with `ARAMTransfer`, `relocateTextBank` turns its string offsets into pointers, and the result goes in `screenTextArray.textBanks[n]`. The file is a `TextBank` (`include/main/text/text.h`): a `u16` string count, a `u16`, then one offset per string.

| index | `TEXT_BANK_x` | file | loaded by |
|---|---|---|---|
| 0 | `MENUS` | `text/menus.dat` | `rel_loader.c` at boot; stays loaded |
| 1 | `TEST` | `text/test.dat` | `mb_subfunc.c` (`testTextFileDescriptor`) |
| 2 | `RECORDS` | `text/records.dat` | the Records book (`dictionary.c`) and Records screen (`records_screen.c`) |
| 3 | - | - | nothing in the decomp |
| 4 | `CHALLENGE` | `text/challenge_dialogue.dat` | `challenge_loadDialogueTextTask` (`challenge_script.c`) |
| 5 | `PRACTICE` | `text/practice.dat` | `practice_simulation.c` |
| 6 | `MATCH` | `text/match.dat` | `match_loading.c` |
| 7 | `MENUS_SHIFTED` | - | `initTextRendering`: bank 0's string array viewed as a bank, so its string `i` is bank 0's string `i + 1` |
| 8-11 | `FONT` + style | - | the fonts' texture pages |
| 12- | `ICON` | - | the `TEXT_CODE_ICON` textures |

Bank 0's first strings are engine tables, not text: string 1 holds the digit glyphs (`screenTextArray.digitGlyphs`), string 5 the first glyph cell the metrics cover, and string 7 the glyph remap table that `initTextRendering` copies into `glyphRemapTable`.

The files are named after what loads them. They were named `text_strings_<count>` before, after their string count; `docs/asset_renames_2026-12.tsv` maps the old names.

## Text IDs

A text ID is a string index within one bank. The same number means different strings in different banks, so code always passes the bank with it: `text_setPtrToWhereCharsAreStored(block, TEXT_BANK_CHALLENGE, 0x2E0)`.

## Encoding

A string is an array of `u16` codes, ended by `0x4000`.

- **Below `0x4000`**: a glyph, as an index into `glyphRemapTable`. In the table's order, `'!'` is 0 and the rest of printable ASCII follows (ProjectRio-Modding's `docs/text_engine.md` lists the order; the font has no `\`, `_`, `` ` `` or `|`).
- **`0x8000 | n`** (`TEXT_GLYPH_DIRECT_FLAG`): font cell `n` directly, skipping the remap table.
- **`0x4000 | code`** (`TEXT_CONTROL_FLAG`): a control code, the `TextControlCode` enum in `text.h`:

| code | meaning |
|---|---|
| `0x00` `TEXT_CODE_END` | end of string |
| `0x01` `TEXT_CODE_NEWLINE` | new line |
| `0x02` `TEXT_CODE_HALF_SPACE` | half-width space (the ordinary space) |
| `0x03` `TEXT_CODE_SPACE` | full-width space |
| `0x05`-`0x0E` `TEXT_CODE_COLOR` | colour; `0x05` is the block's own colour |
| `0x0F`-`0x12` `TEXT_CODE_NUMBER` | the block's `insertedValues[0..3]` as digits |
| `0x19`-`0x1C` `TEXT_CODE_SUBSTRING` | the bank 0 string in the block's `substringIndices[0..3]` |
| `0x2D`-`0x35` `TEXT_CODE_ICON` | one of 9 icon textures (button icons) |
| `0x37`, `0x38` | large font 2, reset font |
| `0x39`, `0x3A` | alternate font on, off |
| `0x42`-`0x4A` `TEXT_CODE_LETTER_DELAY` | typing speed |
| `0x4B`-`0x72` `TEXT_CODE_SOUND` | play one of 40 sounds when typed (Challenge mode voices) |

## Drawing

`screenTextArray` holds 30 `ScreenText` blocks. A block points at one string and has a position, colour, font style, justification and draw group. The scene draw pass calls `DrawText` for every block whose state is `TEXT_STATE_SHOWN` and whose group is being drawn, every frame.

- `initializeTextParameters(bank, string, x, y, group, color, style)` takes the first free block and points it at a bank string.
- `text_initializeNewChannel(scene, record, ..., bank, string, fade)` binds a block to a menu record (a `TextGraphicsObject`), so the text follows the record's matrix and colour. Menus use this.
- `text_setPtrToWhereCharsAreStored(block, bank, string)` points a block at another string.
- `text_setInsertedValues` and `text_setSubstringIndices` fill the values that `TEXT_CODE_NUMBER` and `TEXT_CODE_SUBSTRING` draw.
- `maxLettersToDraw` gives the typing effect; `unk34` is set once the whole string is shown, which is what the message scripts wait for.

## Menu message scripts

`src/menus/challenge/challenge_message.c`, header `include/menus/challenge/menu_message_script.h`.

Challenge mode dialogue runs as bytecode. `menuMessageScriptTable` holds 641 scripts (`menuMessageScript0` to `menuMessageScript640`, named by table index). `menuMessage_start`, `menuMessage_reload` and `menuMessage_setScript` take a table index, copy the script into a work buffer and run it with `menuMessage_step` once a frame. A script is an `s32` array: an opcode, then its operands. Wait opcodes overwrite the opcode under `pc` with an internal opcode and restore it from `savedOpcode` when the wait ends, which is why the script is copied first. Every text operand is a string in the bank `menuMessage_init` selected, always `TEXT_BANK_CHALLENGE`.

The scripts are written with one macro per instruction:

```c
s32 menuMessageScript0[16] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, 6),
    MSG_SHOW_ACCENT(0, 1),
    MSG_TEXT(0, 941),
    MSG_TEXT(0, 942),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};
```

was

```c
s32 lbl_2_data_13460[16] = {
    0, 14, 1, 0, 6, 26, 0, 1,
    11, 0, 941, 11, 0, 942, 16, 1,
};
```

Opcodes the scripts use. Words counts the opcode.

| op | macro | words | effect |
|---|---|---|---|
| `0x00` | `MSG_BEGIN` | 1 | reset the choice, next-page arrows and cancel target |
| `0x01` | `MSG_END` | 1 | stop; `menuMessage_step` returns 1 |
| `0x02` | `MSG_WAIT(frames)` | 2 | pause |
| `0x08` | `MSG_SET_TEXT(text)` | 2 | put a string in window 0 without waiting |
| `0x0B` | `MSG_TEXT(window, text)` | 3 | type a string out in a window, then wait for A |
| `0x0E` | `MSG_OPEN_WINDOWS(w0, w1, portrait)` | 4 | open window 0 and/or 1; `portrait` is window 0's icon |
| `0x10` | `MSG_CLOSE_WINDOWS` | 1 | close the windows and accents |
| `0x12`, `0x13` | `MSG_SHOW_CHOICES`, `MSG_HIDE_CHOICES` | 1 | show or hide the choice list (menu group 14) |
| `0x14`, `0x19` | `MSG_CHOOSE_2`, `MSG_CHOOSE_3` | 1 | pick a line with Up/Down and A; B picks the last |
| `0x18` | `MSG_JUMP(script)` | 2 | run another script |
| `0x1A` | `MSG_SHOW_ACCENT(window, kind)` | 3 | animate in one of a window's accents (menu groups 5-7 or 10-12) |
| `0x1C` | `MSG_TEXT_NO_BUTTON_0(text)` | 2 | type a string out in window 0; don't wait for A |
| `0x1F`, `0x27` | `MSG_BRANCH_3(a, b, c)`, `MSG_BRANCH_2(a, b)` | 4, 3 | jump by the line picked |
| `0x22` | `MSG_START_YES_NO(style)` | 2 | start the left/right two-option prompt |
| `0x23` | `MSG_WAIT_YES_NO` | 1 | wait for it |
| `0x24` | `MSG_BRANCH_YES_NO(yes, no)` | 3 | jump by its result; B counts as no |
| `0x25` | `MSG_TEXT_NO_BUTTON(window, text)` | 3 | type a string out; don't wait for A |
| `0x28` | `MSG_HIDE_ACCENT(window)` | 2 | hide window 0's or 1's accent, both with 2 |
| `0x2E` | `MSG_2E` | 1 | sets `MenuScriptState._1976DE` |
| `0x32` | `MSG_HIDE_ACCENTS` | 1 | hide both accents |
| `0x34` | `MSG_SET_CANCEL(enable, script)` | 3 | with enable 1, Start during a message jumps to `script` |
| `0x39` | `MSG_HIDE_ARROWS` | 1 | hide both next-page arrows |

The header also defines the opcodes the interpreter handles but no script uses (compose buffers, `MSG_APPEND_NUMBER`, portrait show and hide, arrows), and the internal wait opcodes. `0x0A` and `0x31` are not handled: the interpreter would stop on them.

The `portrait` operand of `MSG_OPEN_WINDOWS` and `MSG_SHOW_PORTRAIT` goes to `overrideUIPartTexture(..., 0x54, id)`. Window 1's portrait is always `challengeState->captain` through the same call, so ids 0-5 are `CHALLENGE_CAPTAIN` values and the scripts write them that way. Ids 6-9 are other characters, not yet identified. `MSG_NO_PORTRAIT` (10) shows none.

## Challenge scripts

`src/menus/challenge/challenge_script.c`, header `include/menus/challenge/challenge_script.h`.

A second interpreter, `challengeScript_step`, runs a Challenge mode event: a story scene, a match result, a map event. `challengeScriptTable` holds 55 scripts (`challengeScript0` to `challengeScript54`); `challengeScript_load` takes an index. Most opcodes start a menu task and the next opcode waits for it. Those opcodes keep the task function's address in their name (`CS_START_PLAYER_BEATS_HOST`, `CS_WAIT_PLAYER_BEATS_HOST`) until the function gets a real name. The text-related opcodes:

| op | macro | effect |
|---|---|---|
| 5 | `CS_MESSAGE(script)` | start a menu message script |
| 6 | `CS_WAIT_MESSAGE` | wait for it |
| 27-32, 72, 73, 84 | `CS_MESSAGE_N` | start a message script whose index the opcode computes from the captain and opponent, e.g. `364 + captain * 6 + opponent` |
| 63, 65 | `CS_SHOW_TEXT_4(text)`, `CS_SHOW_TEXT_5(text)` | show a `TEXT_BANK_CHALLENGE` string in menu group 4 or 5 (the story scene captions) |
| 64, 85 | `CS_HIDE_TEXT_4`, `CS_HIDE_TEXT_5` | hide it |
| 66-68 | `CS_PLAY_ANIM(anim)`, `CS_WAIT_ANIM`, `CS_WAIT_ANIM_FRAME(frame)` | play a scene animation and wait for its end or a frame |

The header's enum lists every opcode with its effect.

## Menu text

Menus put words on screen in two ways. Only one of them is the text engine above.

### Font text

The same engine as the Challenge dialogue: a `ScreenText` block pointed at a bank string. Menus bind the block to a UI record with `text_initializeNewChannel`, so the text moves and fades with that record. Font text in the menus:

| what | code | bank, text ID |
|---|---|---|
| the ticker, the help line that scrolls along the bottom of most menus | `menu_header.c` | `TEXT_BANK_MENUS`, a range per screen from `menuHeaderScreens` (below) |
| the message box: quit prompts, MVP recorded, unlocks, memory card messages | `messageBox_open` opens it and `messageBox_draw` draws it (`main/frontend/character_select.c`, state `messageBox`); callers include `match_scene.c`, `match_end.c`, `minigame_framework.c`, `mcard_message_box.c` | the caller passes bank and string: `TEXT_MENUS_QUIT_PROMPT` and the other message box IDs in `text.h`, or `mcardMessageBoxEntries[].textId` |
| the loading screen caption | `scene_transition.c`, `transition_portrait_draw.c` | `TEXT_MENUS_LOADING_CAPTION_BASE` + loading picture |
| star menus: character name, star rank, mission text | `star_progression_menu.c`, `team_management_screens.c`, `challenge_star_menu1.c`/`2.c` | `TEXT_MENUS_CHARACTER_NAME_BASE` + `CHAR_ID`, `starRankTextIDs`, `starMissionDisplayRules[].textID`, `TEXT_MENUS_STAR_MISSION_*` |
| the scout flag help panel | `scoutFlagHelp_open` (`menu_graphics_load.c`) | `TEXT_MENUS_SCOUT_FLAG_HELP` to `+ 3`, one per record |
| Records: character profiles and the book's rows | `records_screen.c`, `dictionary.c` | `TEXT_BANK_RECORDS`, `TEXT_RECORDS_CHARACTER_PROFILE_BASE` + character |
| practice menus | `practice_scene.c` | `TEXT_BANK_PRACTICE` tables |

### Texture text

Most fixed words in the menus are pictures: textures in the menu containers, drawn by UI records (`menuGraphicsStructures`, `include/main/ui/File_0x80034e20.h`). A record's frame, or a part texture set with `overrideUIPartTexture`, picks which picture it shows. The decomp can name the layout element and frame, but the words exist only as pixels, so there is nothing to decode into source. Examples:

- **The header's title plate.** Record 5 of the menu header is layout element `0xF0`. `overrideUIPartTexture(node, 5, 1, 0xEF, titleFrame)` gives it the texture at frame `titleFrame` of element `0xEF`, so each screen's title is a picture chosen by `MenuScreenInfo.titleFrame`. ProjectRio-Modding's `docs/menu_scenes.md` found the same element (240) as the Options screen's title text.
- **Main menu buttons.** Each label is a 156x21 texture (ProjectRio-Modding `docs/menu_scenes.md`).
- **Help and options pages.** `ASSET_TEX_HELP_TEXT_PAGES` and `ASSET_TEX_OPTIONS_SCREEN_TEXT` are texture files, loaded by the character, captain and stadium select units.
- **Minigame help pages.** HUD record 4's frame comes from `minigameHelpPageIDs` (`minigame_hud.c`).
- **The Challenge item shop list** (ProjectRio-Modding `docs/text_engine.md`).

There is no third system. The ticker is font text whose records are animated.

### The menu header and its ticker

`menu_header.c` builds the header scene (`initMenuHeaderScene`, then `menuHeader_update` once a frame). A screen picks its header by writing a `MenuHeaderScreen` (`include/main/frontend/menu_header.h`) to `menuNumber` byte 0 and that entry's `label` to byte 8. `menuHeaderScreens` holds 93 `MenuScreenInfo` entries, one per id: the category (0 exhibition, 1 Challenge, 2 Toy Field, 3 minigames, 4 practice, 5 Records, 6 dictionary, 7 options), the title frame, the label and the ticker range `firstString` to `endString - 1` in `TEXT_BANK_MENUS` (`NO_TICKER` for none).

When `menuHeader_update` sees the screen change, it points up to `TICKER_MAX` (10) text blocks at the screen's strings, one per text record `22 + i`. `menuHeader_updateTicker` then runs the ticker: state 0 waits for the box's open animation (record 21), state 1 waits for its frame `0x73`, and state 2 scrolls. Each string's text record hangs under scroll record `10 + i`, so playing that record forward slides the string across. When string i's scroll frame passes its width (`calculateTextBlockWidth`), string i + 1 starts, and after the last string the first starts again. A string that has left is stopped at frame `0x500`. The strings carry their own colour code and `TEXT_CODE_ICON` button icons.

Some ranges, from the table:

| screen | strings |
|---|---|
| `MENU_HEADER_CAPTAIN_SELECT` | 241-244 |
| `MENU_HEADER_CHALLENGE_CAPTAIN_SELECT` | 336-338 |
| `MENU_HEADER_CHARACTER_SELECT` | 245-251 |
| `MENU_HEADER_CHARACTER_SELECT_SUPERSTARS` | 437-445 |
| `MENU_HEADER_CHALLENGE_CHARACTER_SELECT` | 341-344 |
| `MENU_HEADER_BATTING_ORDER` | 420-425 |
| `MENU_HEADER_STADIUM_SELECT` | 258-260 |
| `MENU_HEADER_GAME_SETTINGS` | 261-269 |
| `MENU_HEADER_MINIGAME_SELECT` | 301 |
| `MENU_HEADER_PRACTICE_MENU` | 307 |
| `MENU_HEADER_RECORDS` | 313 |
| `MENU_HEADER_OPTIONS` | 321 |

The table itself is still assembly (`auto_08_800FEF70_data`): it sits between `menu_header.c`'s and `game_setup_screen.c`'s `.data`, and units in main.dol, game.rel and menus.rel read it, so no single unit owns it (docs/splits.md).

**Captain select and character select.** The line on captain select that asks for captains is the first ticker string of `MENU_HEADER_CAPTAIN_SELECT` (string 241) or, in Challenge mode, `MENU_HEADER_CHALLENGE_CAPTAIN_SELECT` (336): font text, the same engine as the dialogue. The title plate in the header above it is a texture. The scrolling text at the bottom of character select is the same ticker, with the character select screen's range.

**What the captain swap mod changes.** `Gecko Codes/Rio Built-in/Captain Swap.c` changes no text: it swaps the roster arrays, `captainSelectedID` and the captain background (a texture override on UI records 176 and 177). The bottom text comes from a separate code, "Captain Swap CSS Text", from an older Rio Gecko code list (it is not in ProjectRio-Modding). It is a Gecko `06` write of 0x4C bytes of glyph codes to RAM `0x80515E52`: it overwrites a string of the loaded `TEXT_BANK_MENUS` in place. From the bank's string lengths the target is most likely string 246, the second ticker string of `MENU_HEADER_CHARACTER_SELECT`; the patch is two bytes longer than that string, so its end code lands on string 247's first code and string 247 draws empty. This depends on where the bank is loaded and was not checked live. In decomp terms, the clean way to change a ticker is a new range in `menuHeaderScreens` or a new bank string.

## Writing text references

- Pass a bank as `TEXT_BANK_x`, never a bare number.
- Write a text ID as its number. Never copy a string from a bank file into source or comments: the bank files are game assets, and AGENTS.md forbids committing them.
- Name a text ID, or a range of them, only from what the code shows (which screen draws it, which table indexes it), and say which bank it belongs to in the name or a comment.
- Write a menu message script with the `MSG_` macros and a Challenge script with the `CS_` macros. A script ID in code is a table index: `menuMessage_setScript(0x26C, 0)` runs `menuMessageScript620`.
- A string the game builds at run time (a number, a name) goes through the compose buffers or `insertedValues`; it is still made of bank glyphs.

## Open questions

- **Accents.** `MSG_SHOW_ACCENT` animates one of three pieces of a window (kinds 0, 1 and 2; 3 acts as 2). What they look like is not known from the code.
- **Portrait ids 6-9** and the yes/no prompt styles (`yesNoPromptStyles`).
- **Text ID names.** `text.h` names the menu text IDs whose meaning the code shows (`TEXT_MENUS_*`, `TEXT_RECORDS_*`); `starRankTextIDs`, `practiceMenu_subMenuTextIds` and `practiceGuidedMessage_textIds` are text ID tables already named. A full per-bank enum would need each ID's meaning from code, not from the file's contents.
- **Header labels and Records sub-screens.** `MenuScreenInfo.label` (records 7 and 8's frame) is not understood, and header ids `0x54`-`0x5A` (Records sub-screens) wait for their setters' names.
