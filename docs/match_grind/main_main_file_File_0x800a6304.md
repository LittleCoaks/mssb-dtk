# main/main/file/File_0x800a6304  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- `aramStack` is an arena with two stacks of address and size pairs: `values1` grows up from 0x00804000, `values2` grows down from 0x01000000, and `tempValue` is the space left between them. The fields and functions still have placeholder names.
- `-common on` is the original's setting for this struct: it lies in the common `.bss` region (docs/common_bss.md, splits.txt) and `movie.c` reads it too.
