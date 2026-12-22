# menus/menus/challenge/challenge_save_select_ui  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- saveSelect_setFileRecords clears three bytes with memset. The stack slot fits s32 unused[3], but no later read proves the element type or length.
