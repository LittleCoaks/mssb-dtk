# game/game/stadium/sta_c5  (.text 100.00%, 73/73 functions matched)
Status: complete (Matching).

## Jungle draw order

At game.rel .text+0xF6154, the first shadow test reads byte +0x9D from the incoming view address. At +0xF61F0, the loop sets the base for the next object. The only caller passes the view from getCameraByMode(0). The first read, if the last object has a shadow, is at cameras[1].proj + 0x35 in bytes. It does not identify a stadium object. Keep the incoming address until the loop advances.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
- `act` in loadDKJungle holds one actor for one call. Writing boneParam through it as well drops the function to 99.07%, so the second statement calls getJungleActor again.
- `barrelBase` is always 0. The barrel loop indexes with `barrelBase + i` in the way the Klaptrap loop uses `klapAnim + i`.
