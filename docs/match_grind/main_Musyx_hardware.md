# main/Musyx/hardware  (.text 100.00%, 43/43 functions matched)
Status: complete

## Open questions
- lbl_803CC35C is a 4-byte .sbss flag that hwEnableCompressor sets to 1. No repo name.
- sndCos and sndSqrt are declared locally as f32(f32). snd_service.c defines `asm f64 sndSqrt(register f64 v)`, so the prototypes disagree. Proposal: one shared prototype in a snd_service header.
- Enum-shaped values with no enum: DSPvoice.state (0 off, 1 startup, 2 playing), the `changed[]` bit masks (0x1..0x800), the 0x80000000 ITD flag in DSPvoice.flags, and the smp_info.compType cases.
