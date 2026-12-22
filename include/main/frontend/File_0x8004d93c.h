#ifndef __FRONTEND_FILE_0X8004D93C_H_
#define __FRONTEND_FILE_0X8004D93C_H_

#include "mssbTypes.h"

BOOL challengeCaptainGrid_close(BOOL arg0);
void challengeCaptainGrid_initValues(u8 arg0, BOOL arg1, u8 arg2);
void challengeCaptainGrid_init(void);
void challengeCaptainGrid_setCursor(s32 isCharID, s32 value);
void challengeCaptainGrid_setSlotTeam(int team, int charID, BOOL add);

#endif // !__FRONTEND_FILE_0X8004D93C_H_
