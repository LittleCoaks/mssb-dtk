#include "mssbTypes.h"
#include "Dolphin/os.h"
#include "main/graphics/graphic.h"
#include "main/system/progressive_mode.h"

// 0x80023CF4-0x80023D4C: one translation unit by its .sbss word (docs/splits.md,
// 2026-11-21): the progressive-scan setting.

s32 progressiveModeOn;

void setProgressiveMode(BOOL enable) {
    if (enable) {
        OSSetProgressiveMode(TRUE);
        setNtsc480iMode();
    } else {
        OSSetProgressiveMode(FALSE);
    }
    progressiveModeOn = enable;
}

s32 getProgressiveMode(void) {
    return progressiveModeOn;
}

void setProgressiveModeFlag(s32 value) {
    progressiveModeOn = value;
}
