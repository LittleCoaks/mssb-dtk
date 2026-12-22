# main/main/text/text  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- The `lbl_` data symbols have known contents but no names: altFontWidths and fontWidths are glyph widths (alternate and normal font), altFontYOffsets and fontYOffsets their vertical offsets, textRecolorTable the text colours, discErrorTextureFile the disc-error screen's font texture, discErrorDisplayLists and discErrorLayouts its display lists and layouts, and discErrorScreens the layout for each DVD error.
- fn_8000F3E8 (shows a disc-error screen) and its draw callback drawDiscErrorScreen, fn_8000F4B8 (sets which ports can skip typing), updateTextBlockFromRecord (updates a record's text block) and detachSceneText (frees a scene's channels) have clear roles but no names.
- Control codes 0x4023 to 0x4026 index past `ScreenText.substringIndices`. Whether any string uses them is not checked.
- `ScreenText.unk33` and `TextChannel.unk6` (passed to getUIPartRecord) have no known meaning.
