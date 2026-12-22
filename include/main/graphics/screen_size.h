#ifndef __GRAPHICS_SCREEN_SIZE_H_
#define __GRAPHICS_SCREEN_SIZE_H_

#include "mssbTypes.h"
#include "main/system/video_rate.h"

/* The game's screen is 640 by 448 pixels, and 640 by 496 in the European release. A split screen gives each view
 * half the width. */
#define GAME_SCREEN_WIDTH 640
#define GAME_SCREEN_HEIGHT EU_VALUE(496, 448)

/* The top of the 3D view at distance 1. */
#define FRUSTUM_HALF_HEIGHT EU_VALUE(0.19375f, 0.175f)

/* The bottom and top of the orthographic view that sprites are drawn in. */
#if VERSION >= VERSION_EU
extern s32 screenHeights[VIDEO_RATES][3]; // the last index: capture, not used, sprite view
#define UI_VIEW_BOTTOM (f32)(-screenHeights[videoIs50Hz][2] / 2)
#define UI_VIEW_TOP (f32)(screenHeights[videoIs50Hz][2] / 2)
#else
#define UI_VIEW_BOTTOM -240.0f
#define UI_VIEW_TOP 240.0f
#endif

#endif // !__GRAPHICS_SCREEN_SIZE_H_
