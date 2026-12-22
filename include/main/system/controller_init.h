#ifndef __SYSTEM_CONTROLLER_INIT_H_
#define __SYSTEM_CONTROLLER_INIT_H_

#include "mssbTypes.h"

void initInputDevices(void);
void recalibrateControllers(void);
void readControllers(void);
void setStickDeadZone(s32 shift, s32 threshold);
void startRumble(s32 chan, u32 frames, u32 stop);

#endif // !__SYSTEM_CONTROLLER_INIT_H_
