# main/main/model/actor_draw_table  (.text 100.00%, 3/3 functions matched)
Status: complete

## Open questions
- fn_800BD478 (gap function, placed here by default rule) is a per-actor twin of ProcessActorBonesForShadows in libs/C3/src/actor/act.c (same pad16 & 0x18 test, same geoFileID 0xFFFF sentinel, same updateMemoryLocation(.., getShadowState()->unk08) call) but takes an ActorObjectEntry, which fits this unit; placement still unproven.
- ActorBone.pad16 & 0x18 is a shadow flag mask with no enum (also used in act.c).
- sta_c6.c declares `fn_800BD478(void* actor, void* file)`; the real signature is (ActorObjectEntry*, ActorLayoutFile*). No header prototype yet.
- File_0x800bd478.h does not declare fn_800BD670: its prototype needs the other units' externs unified (void* against ActorObjectTable*).
