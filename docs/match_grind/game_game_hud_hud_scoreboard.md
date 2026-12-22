# game/game/hud/hud_scoreboard  (.text 100.00%, 43/43 functions matched)
Status: complete

## Open questions
- The result HUD at game .text+0x94760 reads the first byte of each captain pair in .data+0xF430. All 12 retail pairs are 00 01. Other HUDs read the second byte. The variant is a separate 16.16 frame.
- The scout HUD sign-extends the achieved byte at .text+0x94D3C. Keep the shared storage unsigned. Changing the shared field to signed moves a load in assignScoutFlagRewardToTarget.
- HudScene unk1A (rows shown) and unk1C (copied from g_HudEventQueue._07; 2 skips the row loop) have no names yet.
