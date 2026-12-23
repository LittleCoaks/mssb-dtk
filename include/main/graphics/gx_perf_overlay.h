#ifndef __MAIN_GRAPHICS_GX_PERF_OVERLAY_H_
#define __MAIN_GRAPHICS_GX_PERF_OVERLAY_H_

#include "mssbTypes.h"

void setGXPerfOverlayEnabled(s32 enable);
void drawGXPerfOverlay(void);
void readGXPerfMetrics(void);
void selectGXPerfCounters(void);
s32 setGXPerfCounter(s32 which, s32 value);
s32 getGXPerfCounter(s32 which);

#endif // !__MAIN_GRAPHICS_GX_PERF_OVERLAY_H_
