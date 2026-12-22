# main/main/file/character_files  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- Readability pass pending: fn_80021AC8, fn_80021ADC, loadCharacterSelectAnimFile, queueHandItemSecondPart, queueModelVariantPart, fn_80022620, updateCharacterFileLoad, fn_800229CC, fn_80022A24, waitForStadiumFile, fn_80022B68, fn_80022CB4, fn_80022D58.
- Placement: fn_80021AA0 (calls mcardInit, called once from system/main's boot sequence), fn_80021AC0 (empty, (port, state), called from the team-select menus) and fn_80021AC4 (empty) share nothing with the file loader; no data or field evidence either way. The mcardInit call hints at the memory-card code, not this unit (weak).
- teamselect.c and character_select/character_select.c declare fn_80021AC0 with different parameter names; both are (s32, s32).