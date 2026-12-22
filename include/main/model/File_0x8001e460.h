#ifndef __MODEL_FILE_0X8001E460_H_
#define __MODEL_FILE_0X8001E460_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void setStadiumDrawHook(void (*func)(Mtx view, int flag, u32 pass));
void clearStadiumDrawHooks(void);

#endif // !__MODEL_FILE_0X8001E460_H_
