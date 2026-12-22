#ifndef __GRAPHICS_FILE_0X8003A538_H_
#define __GRAPHICS_FILE_0X8003A538_H_

#include "mssbTypes.h"

s32 getShadowMapSuppressed(void);
void setShadowMapSuppressed(s32 value);
void setFlatDrawStateCallback(void (*func)(void));

#endif // !__GRAPHICS_FILE_0X8003A538_H_
