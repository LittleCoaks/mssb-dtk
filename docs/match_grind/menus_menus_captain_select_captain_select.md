# menus/menus/captain_select/captain_select  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- captainSelect_handleInputs: the button that closes the debug camera menu (`INPUT_BUTTON_START`) is a guess. Retail never runs that arm, and its test was deleted after register allocation. The bytes only show that it loaded something, so it was not the flag cleared just before.
- captainSelect_handleInputs: the repeated `input.newInput == 0` test copies the target's second branch on one compare. The original condition behind it is unknown.
- Readability pass not yet done: captainSelect_setupCameraProjection, captainSelect_loadLights, captainSelect_transformLights, captainSelect_updateCamera, onlySetPort1ToActiveOnInitialCapSSLoad, captainSelectScreenInputs, stepCursorLeftRight, captainSelect_requestModelLoadWhenCursorRests, captainSelect_requestModelLoad, captainSelect_randomizeCaptainForSlot, captainSelect_handleCursor, captainSelect_setModelAnim, captainSelect_debugMoveCamera. captainSelect_handleInputs was checked: the menu screen ID (0xA) and the sound IDs (0x1B7, 0x1B9) have no enum yet.
