# game/game/sound/m_sound  (.text 100.00%, 39/39 functions matched)
Status: complete

## Open questions
- include/game/UnknownHomes_Game.h, struct SoundCrowdEffects: `_0C` is commented `/* 0x08 */`. It should read `/* 0x0C */`.
- src/game/sound/m_sound.c wraps handleGameSound in `#pragma dont_inline on` / `reset` (known debt, listed in docs/matching/README.md). Not checked whether it is still needed.
- sndEmitter (.bss 0x2138, owned by another TU, declared extern here): the 0x64 gap at 0x1FD0 and the 0xA0 tail at 0x2098 are sized, but their contents are unknown.
- Magic values with no named constant: 0x3f and 0x7f as sound-control arguments, the 0xa0 time argument in fn_3_903B8, the 3000 default in fadeOutMusicOverFrames, 0xff as a volume in fn_3_902FC, and the 0-4 replay command states in processStreamCommandQueue.
- someCountDown (0x33, u8) is named from store order, not confirmed.
- musyx.h has no prototypes for sndRemoveListener, sndUpdateListener, sndAddListener, sndCheckEmitter or sndRemoveEmitter; m_sound.c declares them locally.
