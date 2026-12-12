# menus/menus/captain_select/captain_select  (.text 99.99%, 16/17 functions matched)
readability pass pending: captainSelect_setupCameraProjection, fn_2_166CC, fn_2_16664, fn_2_16460, onlySetPort1ToActiveOnInitialCapSSLoad, captainSelectScreenInputs, fn_2_15A90, loadNewCaptainModelOnCapSelectScreen, fn_2_150D0, captainSelect_randomizeCaptainForSlot, captainSelect_handleCursor, fn_2_14BB8, fn_2_14574
| function | status | pct | what is left (one line) |
|---|---|---|---|
| captainSelect_handleInputs | pending | 99.93 | The debug menu reset uses r0 for zero. The original uses r4. |

## captainSelect_handleInputs
dead ends:
- Splitting or caching the three-term guard does not recover the repeated branch.
- Changing the port type, reordering or chaining the two resets, caching their values and moving dispatch to an inline helper all leave the same register difference or lose ground.
worked:
- Use the original repeated newInput test. The target branches twice on one comparison.
- Match the two debug menu paths and the disabled retail reset. All branch destinations now match.
next: Check the input copy before the reset and the lifetime of its temporary values.
