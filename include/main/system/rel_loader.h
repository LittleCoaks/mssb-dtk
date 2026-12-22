#ifndef __SYSTEM_REL_LOADER_H_
#define __SYSTEM_REL_LOADER_H_

#include "mssbTypes.h"

// Path records handed to ConvertPathToEntryNum, which reads the leading path.
typedef struct {
    /* 0x0 */ char* path;
    /* 0x4 */ u32 unk4[3];
} FileEntry;

extern FileEntry aaaaDatFileDescriptor;
extern FileEntry zzzzDatFileDescriptor;
extern const char aaaaDatPath[];
extern const char zzzzDatPath[];

void handleLoadingProcess(void);

#endif // !__SYSTEM_REL_LOADER_H_
