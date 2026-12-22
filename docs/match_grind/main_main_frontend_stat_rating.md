# main/main/frontend/stat_rating  (.text 100.00%, 4/4 functions matched)
Status: complete

## Open questions
- The record is probably a character or team stat block. Field names are unknown, so raw offsets stay.
- grandPrixTotalFactor is 8 bytes (s16 15, then zeros), but only [0] is read. It is modelled as s16[4] to fill the sdata slot.
