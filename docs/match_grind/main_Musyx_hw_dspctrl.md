# main/Musyx/hw_dspctrl  (.text 51.51%, 14/15 functions matched)
readability pass pending: salInitHRTFBuffer, salExitDspCtrl, salActivateStudio, salCheckVolErrorAndResetDelta, sal_setup_dspvol, sal_update_hostplayinfo, DoDepopFade, HandleDepopVoice, SortVoices, salSynthSendMessage, salActivateVoice, salDeactivateVoice, salHandleAuxProcessing

| function | status | pct | what is left (one line) |
|---|---|---|---|
| salBuildCommandList | pending | 30.48 | 0x32/0x33 ADSR emission in the slot loop; over-budget voice-kill path; r23 cycle accumulation; state-2 path |

## salBuildCommandList
dead ends:
- Raw address 0x801133E0 replaced by extern lbl_801133E0: 23.86 to 23.39 (register noise). Undone; apply it when the function is reworked.
next: Check the 0x32 and 0x33 ADSR commands at 0x800D5F00..0x800D5F94. Use the filter fields below in both voice paths.

## Voice and parameter block fields

- At 0x800D52F8, the DSP code copies the voice filter switch at 0xD4 into the parameter block at 0xBA. It clears the history at 0xBC when the filter starts.
- At 0x800D5310 and 0x800D5318, it copies the coefficients at 0xD6 and 0xD8 to 0xBE and 0xC0.
- At 0x800D5D14, voice change flags 0x400 and 0x800 update the switch and coefficients separately.
- At 0x800D520C, it clears the stream loop counter at 0xC2. It reads the counter at 0x800D5518 and 0x800D5598.

## Open questions
- The .sbss layout is at 56.25%. Target offsets are measured from 0x803CC330. Unnamed lbl_803CC330, lbl_803CC338 and lbl_803CC35C need symbol names. Our .c places dspARAMZeroBuffer at offset 0, so the layout does not line up.
- salReconnectVoice, salAddStudioInput and salRemoveStudioInput have bodies in src but no symbols.txt entry. The unit asm has no .fn for them. They may belong to another unit or be dead.
- In salBuildCommandList, `cycles` is computed but not used by the emission code yet. The asm keeps r23 across the whole function.
- salBuildCommandList's static `voices[64]` is the bss array lbl_8031E2D0 in the target. Renaming it to the target symbol would turn a function-local static into a placeholder global, so this was not done.
