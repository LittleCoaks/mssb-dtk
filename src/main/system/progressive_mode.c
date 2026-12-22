#include "mssbTypes.h"
#include "Dolphin/os.h"
#include "main/graphics/graphic.h"

// 0x80023CF4-0x80023D4C: one translation unit by its .sbss word (docs/splits.md,
// 2026-11-21): the progressive-scan setting.

s32 lbl_803CBC60;

void setProgressiveMode(BOOL enable) {
    if (enable) {
        OSSetProgressiveMode(TRUE);
        setNtsc480iMode();
    } else {
        OSSetProgressiveMode(FALSE);
    }
    lbl_803CBC60 = enable;
}

s32 getProgressiveMode(void) {
    return lbl_803CBC60;
}

void setProgressiveModeFlag(s32 value) {
    lbl_803CBC60 = value;
}
