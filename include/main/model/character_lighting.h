#ifndef __MODEL_CHARACTER_LIGHTING_H_
#define __MODEL_CHARACTER_LIGHTING_H_

#include "mssbTypes.h"

typedef struct {
    /* 0x0 */ u16 height;
    /* 0x2 */ u16 pitch;
    /* 0x4 */ u16 yaw;
    /* 0x6 */ u8 r;
    /* 0x7 */ u8 g;
    /* 0x8 */ u8 b;
} LightParams;

void unpackLightParams(void* input, void* output);

#endif // !__MODEL_CHARACTER_LIGHTING_H_
