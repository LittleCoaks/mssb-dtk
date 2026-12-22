# main/main/mcard/save_data  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- mcard callback status 0x11 (ok) / 0xB (bad CRC) have no enum; the same values appear in mcard.c and mcard/mcard_scene.c
- fn_80041150 `mode` bits (0/2 options, 1 Challenge slot) and fn_80041348 limits (difficulty >= 4, captain >= 6, _43BC 0..1000) have no enum or named count
- SaveOptions _000 (0x36 bytes, per character), _036 (0x10), _148 (= g_MinigameRecords, 0x454) have no known meaning
- recruitVariantGroups [10][5] s8 table: rows 0-6 map to a variant family base, rows 7-9 are characters used as-is
