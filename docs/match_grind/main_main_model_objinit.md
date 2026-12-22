# main/main/model/objinit  (.text 100.00%, 7/7 functions matched)
Status: complete

## Open questions
- Not flipped yet. `.rodata` scores 97.72% because symbols.txt has one 0x70 object, `lbl_800E6698`, where our object has three strings: 0x3A bytes at +0x0, "objinit.c" (0xA) at +0x3C and the bone-count message (0x23) at +0x48. Split it into three `data:string` symbols (sizes without padding, as for `koopaStreamPath`), then flip. With `Object(Matching)` the link already uses our objinit.o and all four hashes pass.
- `handItemActorBuffers` (.bss, 0x70 = 28 pointers) and `lbl_803CBC58` (.sbss, 4 bytes, the memset size for initHandItemActorEntry) keep placeholder names. They are defined in objinit.c and declared in no header.
- A skin ID of 0xFFFF skips the lookup. For any other ID at or above the palette descriptor count, the retail code reports an error at 0x80023358 and reads the null display object at 0x800233A0. Verify this ID before pairing a skeleton with a palette.
- fn_80023AA4 (gap function placed by default) is a twin of initActorArray in model/actor_array.c, which starts right after it: same allocate-and-chain loop over the other .bss pool (actorBuffers, 0x86A0 each), then ActorObjectInitTable. Both pools sit in this unit's .bss split and are used by initHandItemActorEntry and initCharacterActorEntry here, so the boundary between the two files is not settled.
- fn_80023AA4 does not set lbl_803CBC58 (the memset size in initHandItemActorEntry), unlike initActorArray, which sets actorSize. OBJ_BUFFER_SIZE (0x1BC0) is a local name; lbl_803CBC58 presumably holds the same value, set elsewhere.
- rep_08E8.c declares `s32 fn_80023AA4(void)`; the definition returns `void*` (the ActorObjectInitTable result), as model.c, challenge/challenge_map_models.c and captain_model_load.c declare it.
