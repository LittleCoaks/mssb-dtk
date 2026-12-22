# main/main/frontend/menu_header  (.text 100.00%, 3/3 functions matched)
Status: complete

## Open questions
- `menuNumber` (0x8034E978, 0x28 bytes) is typed as the `MenuNumber` struct in this unit only; every other unit declares it `u8[0x28]`. A shared header would let the others use field names (`[5]` closeRequest, `[0x24]` closing, `[0x26]` removeNow).
- `menuHeaderScreens` entries are typed `MenuScreenInfo` here and `MenuLabel` in other units; fields +0x0, +0x4, +0x6, +0xE have no names yet.
- Records 0-8 of `menuHeaderUIRecords` (banner, icon, label records) have no names; only the ticker records have defines.
