# main/main/sound/sound_setup  (.text 100.00%, 19/19 functions matched)
Status: complete

## Open questions
- `.sbss` scores 50%. `lbl_803CBC40` is a 4-byte pointer that dtk sized 8 because of the gap after it. The link is still sha1-exact.
- Names: all `fn_` names are placeholders. `getFxReverbLevel` returns `lbl_800EFBC0[6]` (a stream or pool size?).
- Left as literals: the audio file sizes and ARAM addresses, the `lbl_800EFBC0` values (200000, 10000, 50000, 100000, 0, 80000, 127, 0, 120, 0), and the `menuFxVolumes` volumes.
- `audioFileDescriptors._399[0]` is an unnamed flag byte (when set, file 1 loads to a fixed ARAM address). `inningSetting._pad_23[0..1]` have no field names. `audioFileDescriptors.soundModeSetting` has no name.
- `fn_80022CB4` is declared with local callback typing, because its definition in `file/character_files.c` uses another callback type.
- `audioFileDescriptors._000` is never accessed. `files` starts at 0x4 and has one pointer per `audioFileTable` entry (48): every indexed read in the DOL and the three RELs uses displacement 4 on `base + index * 4`, the lowest direct access is 0x4, and the index passed to `fn_800216F8` is the index later read from `files`.
- `sndTestPushGroup51` in debug/sound_test reads `files[0x31]` (0xC8) for group 0x33, one word past the 48 entries and inside `reverb`. The game REL reads the same group from `files[0x2E]`. The debug sound test may predate a shorter file list.
