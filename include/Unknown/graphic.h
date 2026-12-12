#ifndef __UNKNOWN_GRAPHIC_H_
#define __UNKNOWN_GRAPHIC_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

/* One entry of the draw-callback list. `link` is the next entry's address
 * with two flag bits in its low bits. */
typedef struct DrawCallbackNode {
    /* 0x0 */ u32 link;
    /* 0x4 */ void (*func)(void);
} DrawCallbackNode;

void drawThreadMain(void);

void initRenderMode(GXRenderModeObj* rmode, u32 fifoSize, s32 overscan);

void addDrawCallback(s32 slot, DrawCallbackNode* node);
void initDrawCallbackList(DrawCallbackNode* first, s32 count);
void waitRetraceAndCopyDisp(void);
void fn_800A7E00(void);
void fn_800A7F10(s32 overscan);

#endif // !__UNKNOWN_GRAPHIC_H_
