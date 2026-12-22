# main/main/model/bone_look_at  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- objdiff scores .rodata at 85.71%. boneForwardAxis is defined as a 12-byte Vec, but dtk sized it 0x10 because of the gap. The link is sha1-exact with the 12-byte Vec, so the last 4 bytes are alignment padding before the next unit's .rodata. A `const f32[4]` with a fourth element reaches 100% in objdiff, but it invents an element, so it was not kept.
