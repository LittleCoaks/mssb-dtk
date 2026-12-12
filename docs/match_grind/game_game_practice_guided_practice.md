# game/game/practice/guided_practice  (.text 100.00%, 15/15 functions matched)
Status: complete

## Open questions
- `practiceCompletionMenu_actions` is two 5-byte rows (entry count, then four action codes) and is typed that way. symbols.txt sizes it 0xC, which includes two bytes of padding before `guidedPracticeThresholds`; `.data` stays 100%.
- Enum-shaped values with no enum: the pause-menu states written to `pauseControl.state` (4, 6, 0xA, 0xC) and the action codes 0..3 in `practiceCompletionMenu_actions`.
