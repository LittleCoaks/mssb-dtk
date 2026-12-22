# game/game/camera/camera_script  (.text 100.00%, 54/54 functions matched)
Status: complete

## Open questions
- Check camera tracking in a replay with cloned Bowser or Petey. The table at game.rel .data+0x3B4C holds 54 part IDs. Character 9 uses part 78. Character 38 uses part 52. The other 52 slots use part 9. Slots 0 through 8 use the fielder ID at +0x17A. Slots 9 through 12 use the runner ID at +0xE2. If the model has no bone for the selected part, the camera retries with part 4.
- `#pragma dont_inline` still guards camDebug_drawRect. Check the translation unit boundary first.
- CamSpline is embedded in CamScript at 0x1C. camSpline_sampleCurve builds its samples: control points from the script keys at CamScript +0x9C, steps per segment from the table at +0x128, B-spline weights when curveType is 0 and Catmull-Rom weights otherwise. The meanings of its fields at 0x08, 0x24 and 0x2C to 0x44 are unknown. Nothing in this file sets curveType to anything but 0.
- The readability pass was not recorded per function. Check each function before relying on it.
