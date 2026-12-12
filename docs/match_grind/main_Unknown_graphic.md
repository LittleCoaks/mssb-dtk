# main/Unknown/graphic  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- The linker needs the 0x398-byte g_Graphic common symbol at 0x803C7420. A GraphicState definition with common allocation places it there.
- The .sdata2 pool must put the conversion double before 0.0f and 1.0f. The current object emits the floats first. The DOL differs at the pool and its references, so leave this unit unlinked.
- Draw callbacks receive the current node. Some menu callbacks still use a void parameter list.
