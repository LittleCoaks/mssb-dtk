# main/main/mcard/mcard_scene  (.text 100.00%, 12/12 functions matched)
Status: complete
readability pass pending: memoryCardTask

## Save helpers
- memoryCardTask step 16 goes through `createSave(task)`: initializeSaveFile, then slot, mask and the
  challengeSlotUsed pointer in locals, passed with the save base to `copySaveBlocks`. storeSaveSlots is the same
  copySaveBlocks call without the initialisation. Passing task fields or the global member directly at either call
  loses the global base registers.
- Check ARQ arguments at 0x8003CFA0 and 0x8003DCA0 for backups. Check 0x8003D334 and 0x8003E0B4 for restores. Only restores pass the ARAM address in r7.

## Save validation
- Start at 0x8003FDB8 in memoryCardCheckTask. Each of the three blocks starts at image offset 0x5F8 + slot * 0x450C. The state follows its four-byte header.
- The flag at image offset 0x8E + slot must be 0 or 1. It does not select the lineup check. The check runs when state byte 0x1606 or 0x441B is nonzero.
- Keep the nine signed IDs at state offset 0x40B8 distinct. The stride is six bytes. This check ignores the other four bytes of each row. It also requires difficulty below 4 and the signed value at 0x43BC in 0..1000.
- Use indexed blocks and read the occupancy flags through the global image. Advancing a separate block pointer changes the order of the inner loop registers.

## Open questions
- Enum-shaped values with no enum in the repo: SceneNode.step (per-task state machines), result1C (scene result: 1 ok, 2 error, 5, 7, 8, 9, 0xA to 0xD), mcardState.status codes, mcardShowMessage message ids.

## Card resources

DTK extracts the icon, banner and text from the local DOL. The include path in configure.py points to the generated headers. The source-only build substitutes placeholders. config.yml blocks relocations over sCardIcon: one pixel word reads as a .bss pointer, and the target object would otherwise carry a relocation there.
