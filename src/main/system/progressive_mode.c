#include "mssbTypes.h"
#include "Dolphin/os.h"
#include "main/graphics/graphic.h"
#include "main/system/progressive_mode.h"
#include "main/system/video_rate.h"

#if VERSION >= VERSION_EU
// The European release has no progressive mode. The frame rate's functions are here instead.

int framesAtVideoRate(int framesAt60Hz) {
    if (g_System.is50Hz) {
        return framesAt60Hz * 50 / 60;
    }
    return framesAt60Hz;
}

void setVideoRate(BOOL is50Hz) {
    g_System.is50Hz = is50Hz;
}

#else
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
#endif
