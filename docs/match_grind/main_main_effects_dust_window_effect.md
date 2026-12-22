# main/main/effects/dust_window_effect  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- onFireOffsets is 163 words of zeros. It is modelled as 54 EffectOffset entries plus one pad word, and forced into .data with an explicit section attribute.
- spawnOnFireEffect has no named caller. It is probably reached through a function-pointer table.
