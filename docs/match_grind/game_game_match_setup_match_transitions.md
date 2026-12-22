# game/game/match_setup/match_transitions  (.text 100.00%, 6/6 functions matched)
Status: complete

## Open questions
- Enum-shaped values with no enum: the object slots 9..12 passed to releaseAnimObject and loadRunnerActor (one per base runner), and slot 12 in championshipScreen_loadCaptain.
- `g_MatchHudState[0x9A]` / `[0x9B]` are per-transition step counters and `[0x9E]`, `[0xA0]`, `[0xA2]` are s16 character IDs. `g_MatchHudState` is still a byte array here.
