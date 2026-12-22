# main/main/mcard/mcard_message_box  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- Flip to Matching pending: needs `Object(Matching, ...)` in configure.py (kept `-cpp_exceptions on`: the unit has extab/extabindex). The target .data split ends at 0x800FB798 but the table is 0x1D4 bytes (78 six-byte entries) plus 4 bytes of alignment padding; if the sha1 check fails after the flip, end the .data split at 0x800FB794.
- lbl_800FB5C0 entry fields: `style` 10 shows the message without a box task; `type` 0..3 picks the task (mcardMessageBox_buttonTask / mcardMessageBox_yesNoTask / mcardMessageBox_okTask / mcardMessageBox_yesNoTask at priority 1). Both are enum-shaped with no enum in the repo.
- cardCheck is declared as `u8[0x5C]` in the menus units; this unit uses a field view (MessageBoxOwner). Fields 0x3E..0x50 and the owner's `port` at 0x03 are named from this unit only.
- MessageBoxOwner.unk3E states 0/1/2 are enum-shaped (idle / open / claimed by fn_8004A328) with no enum.
