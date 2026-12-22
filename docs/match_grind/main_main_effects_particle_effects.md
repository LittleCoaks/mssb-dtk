# main/main/effects/particle_effects  (.text 100.00%, 69/69 functions matched)

Status: complete

## Open questions
- Particle group type ids (0xF, 0xC, 0xA, 9, 6, 5, 4, ...) and priorities (0x80, 0x11, 0x12, 0x10) are enum-shaped; no enum exists.
- ParticleNode field names beyond pos/vel/acc/size/color are guesses from use; _28.._34 are unknown. The type-9 and type-0xA groups have no payload struct (raw +0x18/+0x24/+0x30/+0x40).
- `((u8*)&g_d_GameSettings)[0x55]` has no named field.
- screenBlurState (updateFireworkLight) is the fog/lighting block that debug/character_viewer.c views as a local `DbgFog`; no shared type.
- Caller prototypes differ from the definitions in harmless ways: spawnChargeParticles and spawnParticleRing take s32 where callers pass pointers; debug/character_viewer.c declares spawnBouncingParticles's float parameters in another order.
