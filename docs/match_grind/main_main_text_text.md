# main/main/text/text  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- The `lbl_` data symbols have known contents but no names: lbl_800E8F60 and lbl_800E90F4 are glyph widths (alternate and normal font), lbl_800E9420 and lbl_800E95B4 their vertical offsets, lbl_800E98E0 the text colours, lbl_800E9920 the disc-error screen's font texture, lbl_800EE5E0 and lbl_800EE610 its display lists and layouts, and lbl_803CB760 the layout for each DVD error.
- fn_8000F3E8 (shows a disc-error screen) and its draw callback fn_8000F150, fn_8000F4B8 (sets which ports can skip typing), fn_8000F534 (updates a record's text block) and fn_8000F8F4 (frees a scene's channels) have clear roles but no names.
- Control codes 0x4023 to 0x4026 index past `ScreenText.substringIndices`. Whether any string uses them is not checked.
- `ScreenText.unk33` and `TextChannel.unk6` (passed to getUIPartRecord) have no known meaning.
