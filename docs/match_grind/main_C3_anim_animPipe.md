# main/C3/anim/animPipe  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- The target has one 48-byte sIdentityQuat0 symbol covering the three identity quaternions. objdiff marks about eight `lwz 0x10-0x2c(r31)` rows in DoScaleAnimation because of it. The report and the sha1 check are unaffected. A symbols.txt split for sIdentityQuat1 and sIdentityQuat2 would clear those rows.
- DoScaleAnimation never reads `mode`, its fourth parameter. ANIMTick passes its own second parameter there and uses it nowhere else.
- github.com/doldecomp/dolcp-apr2001 has the April 2001 version of this file. It has no licence, so it was not opened or used here.
