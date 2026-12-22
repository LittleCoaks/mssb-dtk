#ifndef __UI_FILE_0X80035838_H_
#define __UI_FILE_0X80035838_H_

#include "mssbTypes.h"

extern u8 uiContainerLoadStep;
extern u8 loadingContainerSlot;
extern void* loadingContainerFile;
extern s32 loadingContainerTag;

s32 loadUIContainer(void *arg0, s32 arg1);
void relocateUILayout(void *arg0);

#endif // !__UI_FILE_0X80035838_H_
