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

extern u8 challengeSelectState[8];
#if VERSION < VERSION_JP // only the demos go back to the title screen after a match
extern s32 returnToMenuAfterMatch;
void setReturnToMenuAfterMatch(int value);
#endif

#endif // !__MAIN_SYSTEM_MAIN_H_
