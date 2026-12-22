# game/game/stadium/stadium_draw  (.text 100.00%, 24/24 functions matched)
Status: complete

## Open questions
- drawInningScores walks the two byInning rows with `s16* runs[2]`, indexed 2 and 21 from `(s16*)&g_Scores`. The original spelling is unknown. The spellings through the struct fields (`&g_Scores.scores[t].byInning[i - 1]`) scored 93.78 to 98.64.
