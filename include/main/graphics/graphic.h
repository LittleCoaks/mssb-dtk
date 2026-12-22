#ifndef __GRAPHICS_GRAPHIC_H_
#define __GRAPHICS_GRAPHIC_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

/* One entry of the draw-callback list. `link` is the next entry's address
 * with two flag bits in its low bits. */
typedef struct DrawCallbackNode {
    /* 0x0 */ u32 link;
    /* 0x4 */ void (*func)(void);
} DrawCallbackNode;

/* The game's screen is 640 by 448 pixels. A split screen gives each view half the width. */
#define GAME_SCREEN_WIDTH 640
#define GAME_SCREEN_HEIGHT 448

void drawThreadMain(void);

void initRenderMode(GXRenderModeObj* rmode, u32 fifoSize, s32 overscan);

void addDrawCallback(s32 slot, DrawCallbackNode* node);
void initDrawCallbackList(DrawCallbackNode* first, s32 count);
void waitRetraceAndCopyDisp(void);
void setNtsc480iMode(void);
void applyRenderMode(s32 overscan);

#endif // !__GRAPHICS_GRAPHIC_H_
