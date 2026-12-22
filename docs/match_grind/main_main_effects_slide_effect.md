# main/main/effects/slide_effect  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- The colour table surfaceDustColors is the same table that spawnSlideDust reaches as slideDustParams+0x1EC. The split between units needs checking.
- The symbols.txt split is not applied: walkDustParams (0x198) becomes 0x50 plus objects at 0x800FC8E0 and 0x800FC930 (0x50), and 0x800FC980 and 0x800FC9D4 (0x54).
