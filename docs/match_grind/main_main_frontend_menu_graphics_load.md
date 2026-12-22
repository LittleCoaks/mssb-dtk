# main/main/frontend/menu_graphics_load  (.text 100.00%, 2/2 functions matched)
Status: complete

## Open questions
- Unit ownership: no file-local data or statics. The pair shares g_TeamManagement bytes 0xCF69-0xCF6F only with team_management/team_management (sets scoutFlagHelpCloseRequested when the challenge resume prompt is dismissed); no other asm touches unkCF69/unkCF6A/scoutFlagHelpTextBlocks. scoutFlagHelpUIRecords (7 UIRecordDescriptors, 0xE0) is in the unowned menu .data block, so the real neighbours are still unknown.
- unkCF69/unkCF6A are set together once by scoutFlagHelp_update and read nowhere in the asm; meaning unknown.
- text_initializeNewChannel string indices 0x1C1-0x1C4 (bank 0) and justify = 1 (center) have no enum.
