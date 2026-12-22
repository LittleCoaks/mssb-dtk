#ifndef __SYSTEM_FILE_0X80009180_H_
#define __SYSTEM_FILE_0X80009180_H_

#include "mssbTypes.h"

void main(void);
extern u8 drawBufferIndex;

void setBlackScreenCallback(void (*callback)(void));
void enableReset(void);
void* setActiveDecoder(void* p);
u8 isDiscErrorActive(void);
void registerBaseSceneTasks(void);

#endif // !__SYSTEM_FILE_0X80009180_H_
