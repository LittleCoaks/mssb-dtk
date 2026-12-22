# game/game/stadium/sta_c4  (.text 100.00%, 27/27 functions matched)
Status: complete

## Open questions
- The spray pause flag ends at .bss 0xB665. The use of the next four words at 0xB668 is unknown.
- The loader sets objectCount to 52. The placement table holds 50 entries. The last two group reads overlap the object type list and first camera slot.
- The first group reads the entries before boxObjectStarts and hazardData. Confirm how the cleared allocation groups all four arrays.
