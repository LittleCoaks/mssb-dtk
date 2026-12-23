#ifndef __MAIN_SYSTEM_MAIN_H_
#define __MAIN_SYSTEM_MAIN_H_

#include "mssbTypes.h"

void PostRetraceCallback(u32 retraceCount);

void main(void);
extern u8 drawBufferIndex;

void setBlackScreenCallback(void (*callback)(void));
void enableReset(void);
void* setActiveDecoder(void* p);
u8 isDiscErrorActive(void);
void registerBaseSceneTasks(void);
#if VERSION < VERSION_JP // only the demos have this one; nothing reads the variable that it sets
void setReturnToMenuAfterMatch(int value);
#endif

extern u8 challengeSelectState[8];

#endif // !__MAIN_SYSTEM_MAIN_H_
