# main/Unknown/objinit  (.text 98.88%, 6/7 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| f_InitActorWithLayout | pending | 95.30 | Retail omits the initial skin pointer clear. The skin stores, descriptor loop registers and size sum still differ. |

## f_InitActorWithLayout

worked:
- Use the same display object allocator for the skin and bone paths. A pointer to the skin field of a local Actor gives the 0x110 frame and the slot at 0x54.
- Use the full matrix stride. The retail multiplies at 0x80022F6C, 0x80022F94, 0x80022FB0 and 0x80022FDC use 48 bytes per bone. MtxPtr arithmetic alone advances one row.
- Walk the palette descriptors by pointer. The descriptor with compCount 6 supplies the skinned positions. Preserve the byte offset from positions to normals.

dead ends:
- A lone skin pointer gives a shorter frame. Removing its initial clear gets 95.81% but reads an uninitialized field on the no-skin path.
- Splitting the aligned size sum into two locals, changing the add order or using a second actor pointer did not fix the instruction order.

next: Check how the original code copies the temporary actor header before the no-skin branch clears the destination. Keep a defined value for the temporary skin pointer.

## Open questions
- `lbl_8017EB40` (.bss, 0x70 = 28 pointers) and `lbl_803CBC58` (.sbss, 4 bytes, the memset size for fn_800238E0) have no declarations in the repo. They are declared extern in objinit.c only.
- `.rodata` scores 97.72%. The three strings are identical in content. The mismatch is ordering or alignment of the strings.
- f_InitActorWithLayout ignores the cursor that f_InitBone returns, in the original. The draft does the same.
- A skin ID of 0xFFFF skips the lookup. For any other ID at or above the palette descriptor count, the retail code reports an error at 0x80023358 and reads the null display object at 0x800233A0. Verify this ID before pairing a skeleton with a palette.
- fn_80023AA4 (gap function placed by default) is a twin of initActorArray in File_0x80023b04.c, which starts right after it: same allocate-and-chain loop over the other .bss pool (lbl_8017EBB0, 0x86A0 each), then ActorObjectInitTable. Both pools sit in this unit's .bss split and are used by fn_800238E0 and characterAndBallDisplayRelated here, so the boundary between the two files is not settled.
- fn_80023AA4 does not set lbl_803CBC58 (the memset size in fn_800238E0), unlike initActorArray, which sets actorSize. OBJ_BUFFER_SIZE (0x1BC0) is a local name; lbl_803CBC58 presumably holds the same value, set elsewhere.
- rep_08E8.c declares `s32 fn_80023AA4(void)`; the definition returns `void*` (the ActorObjectInitTable result), as model.c, rep_0F60.c and captain_model_load.c declare it.
