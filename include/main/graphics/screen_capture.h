#ifndef __GRAPHICS_SCREEN_CAPTURE_H_
#define __GRAPHICS_SCREEN_CAPTURE_H_

#include "mssbTypes.h"

void* GetUITexture(void);
void* getUITextureObj(void);
void drawBlurOverlay(void);
void captureBlurFrame(void);
void captureFullFrame(void);
void startScreenCaptureTask(void);
void initScreenBlur(void);

#endif // !__GRAPHICS_SCREEN_CAPTURE_H_
