#ifndef __GRAPHICS_CAMERA_PROJECTION_H_
#define __GRAPHICS_CAMERA_PROJECTION_H_

#include "mssbTypes.h"

// setScissorMode and scissorMode.
typedef enum _SCISSOR_MODE {
    SCISSOR_MODE_FULL = 1,  // one view fills the screen
    SCISSOR_MODE_SPLIT = 2, // two views, one in each half of the screen
} SCISSOR_MODE;

u32 getCurrentDrawView(void);

#endif // !__GRAPHICS_CAMERA_PROJECTION_H_
