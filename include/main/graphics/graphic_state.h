#ifndef __GRAPHICS_GRAPHIC_STATE_H_
#define __GRAPHICS_GRAPHIC_STATE_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "main/graphics/graphic.h"

/* g_Graphic (0x803C7420): display setup and the draw thread's state.
 * Kept out of graphic.h because that header's includers declare OS functions
 * locally with signatures that clash with Dolphin/os.h. Several units still
 * declare g_Graphic as u8[0x398]. */
typedef struct GraphicState {
    /* 0x000 */ void* xfb;
    /* 0x004 */ void* xfbEnd;
    /* 0x008 */ GXFifoObj* fifo;
    /* 0x00C */ GXRenderModeObj* renderMode;
    /* 0x010 */ GXRenderModeObj renderModeOverscan;
    /* 0x04C */ DrawCallbackNode* callbacks;
    /* 0x050 */ void* stackStart; /* the range last given to setMemoryStackRange */
    /* 0x054 */ void* stackEnd;
    /* 0x058 */ u32 stackSize;
    /* 0x05C */ OSThreadQueue retraceQueue; /* woken at the vertical blank; waitRetraceAndCopyDisp sleeps on it */
    /* 0x064 */ u8 _064[0x68 - 0x64];
    /* 0x068 */ OSThread drawThread;
    /* 0x380 */ OSThreadQueue wakeQueue;
    /* 0x388 */ OSSemaphore doneSemaphore;
    /* 0x394 */ u8 retraceInterval;  /* retraces between retraceQueue wakeups, minus one */
    /* 0x395 */ s8 retraceCountdown;
    /* 0x396 */ u8 drawing;
    /* 0x397 */ u8 drawPhase; /* drawThreadMain runs the callbacks whose (link & 2) equals this */
} GraphicState;

extern GraphicState g_Graphic;

#endif // !__GRAPHICS_GRAPHIC_STATE_H_
