#ifndef __UNKNOWN_DVDSYS_H_
#define __UNKNOWN_DVDSYS_H_

#include "mssbTypes.h"

void manageFileReadingProcess(void);

void* ARAMTransfer(void* file, s32 destination, s32 mode, s32 aram);

#endif // !__UNKNOWN_DVDSYS_H_
