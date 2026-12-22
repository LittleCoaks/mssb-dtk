#ifndef __GRAPHICS_FILE_0X80052734_H_
#define __GRAPHICS_FILE_0X80052734_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

/* scissorMode: one view on the full screen, or two views side by side. setScissorMode clamps to these. */
typedef enum SCISSOR_MODE {
    SCISSOR_MODE_FULL = 1,  // one view fills the screen
    SCISSOR_MODE_SPLIT = 2, // two views, one in each half of the screen
} SCISSOR_MODE;

camera_803c639c_s* getDrawCamera(int mode);
camera_803c639c_s* getCameraByMode(int mode);
void setScissorMode(int mode);
int getScissorMode(void);

#endif // !__GRAPHICS_FILE_0X80052734_H_
