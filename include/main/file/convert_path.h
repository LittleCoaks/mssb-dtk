#ifndef __FILE_CONVERT_PATH_H_
#define __FILE_CONVERT_PATH_H_

#include "mssbTypes.h"
#include "Dolphin/dvd.h"

s32 ConvertPathToEntryNum(char** path);
BOOL openFileByEntryNum(char** path, DVDFileInfo* fileInfo);

#endif // !__FILE_CONVERT_PATH_H_
