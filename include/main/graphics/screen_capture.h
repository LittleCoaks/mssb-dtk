#ifndef __GRAPHICS_SCREEN_CAPTURE_H_
#define __GRAPHICS_SCREEN_CAPTURE_H_

#include "mssbTypes.h"

/* State of the overlay drawn by drawBlurOverlay (screenBlurState). */
typedef struct UIBlurState {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 f4;
    /* 0x08 */ f32 jitterX;
    /* 0x0C */ f32 jitterY;
    /* 0x10 */ u16 width;
    /* 0x12 */ u16 height;
    /* 0x14 */ u16 textureHeight;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 alpha;
    /* 0x18 */ u8 textMode;
    /* 0x19 */ u8 repeat;
    /* 0x1A */ u8 red;
    /* 0x1B */ u8 green;
    /* 0x1C */ u8 blue;
    /* 0x1D */ u8 flags;
    /* 0x1E */ u8 _1E[2];
} UIBlurState; // size 0x20

#define UI_BLUR_CAPTURE_ONCE 0x01
#define UI_BLUR_HALF_RES 0x02
#define UI_BLUR_JITTER 0x04
#define UI_BLUR_TINT 0x08
#define UI_BLUR_CAPTURE_EVERY_FRAME 0x10

void* GetUITexture(void);
void* getUITextureObj(void);
void drawBlurOverlay(void);
void captureBlurFrame(void);
void captureFullFrame(void);
void startScreenCaptureTask(void);
void initScreenBlur(void);

#endif // !__GRAPHICS_SCREEN_CAPTURE_H_
