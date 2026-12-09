# menus/menus/text_00110 checkpoint (Opus pass)

Unit fuzzy 86.72 -> 94.61.

| function                 | status    | pct            |
|--------------------------|-----------|----------------|
| fn_2_374                 | matched   | 70.63 -> 100   |
| fn_2_4C4 / fn_2_510      | matched   | -> 100         |
| fn_2_328 / bPressOnStadSelectScreen | matched | 93.42 -> 100 |
| fn_2_1A8                 | matched   | 100.0% |
| fn_2_794                 | pending   | 82.46 -> 85.70 |
| fn_2_978                 | pending   | 60.77          |
| fn_2_664                 | pending   | 97.51          |
| fn_2_554                 | pending   | 99.12          |

readability pass: done for the matched ones (cursor-queue helpers called by name).

## Hypothesis log
- fn_2_374 / fn_2_328 / bPressOnStadSelectScreen / fn_2_794 were hand copies of fn_2_510 / fn_2_4C4 / fn_2_A14 / fn_2_978:
  plain calls (MWCC inlines them). fn_2_374 needs a `u8 *` node so the inlined queue read keeps add + 0x17 displacement;
  case 1 falls into case 2 when the dequeued value is 2.
- fn_2_510/4C4: `(obj + obj[0x16])[0x17]` displacement form -> 100.
- fn_2_1A8: switch on mode -> 99.6; left: lis order of AtBat in the mode-2 load (index form variants no change).
- fn_2_794: menuControlVariables re-read at every use (no ctl local) -> 85.7.
- fn_2_978 (and its inlined copy in 794): target dispatches through a 10-entry jump table (cases 2-6, 8 -> end);
  ours builds a compare tree. Tried: no default, separate empty cases, u32/s32/u16 switch variable -> no change.
  Unknown what makes MWCC pick the table here.


## fn_2_1A8 follow-up (2026-12-09)

- fn_2_1A8 (was exhausted @ 99.61): AtBat_ButtonInput1 declared in this file
  as `MenuPadInputs` (a struct holding `MenuPadInput pads[4]`, 0x20 bytes per
  controller: hold 0x0, trg 0x2, rep 0x4, prev 0x6, as PadInput in
  text_3C03C.c) instead of `u8[]`, and the mode 0 / mode 2 reads written
  `AtBat_ButtonInput1.pads[index].hold` / `.rep` -> 100 (304 vs 304). The member-of-struct array is what orders the
  `lis` ahead of the index shift.
  Also measured: the same `MenuPadInput` view through a cast of the `u8[]`
  symbol -> 99.61 (no change); `switch ((s32)mode)` -> 99.61 (no change).
  AT_BAT_U16 now takes the address of the struct; fn_2_794 and the other
  users of the macro are unchanged (whole-report diff: only fn_2_1A8 moved).
- readability pass: done for fn_2_1A8. The button masks use PAD_BUTTON_A / _B /
  _UP / _DOWN / _LEFT / _RIGHT and PAD_TRIGGER_L / _R from Dolphin/pad.h (now
  included), as text_0323C.c does. INPUT_BUTTON itself is out of reach:
  game/UnknownHomes_Game.h cannot be included here because this file declares
  g_d_GameSettings as `u8[]`. Still 100%.
