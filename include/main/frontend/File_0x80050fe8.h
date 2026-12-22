#ifndef __FRONTEND_FILE_0X80050FE8_H_
#define __FRONTEND_FILE_0X80050FE8_H_

#include "mssbTypes.h"

void charGrid_initValues(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void charGrid_init(void);
s32 charGrid_close(s32 arg);
void resetCharGridTransitions(void);
int charGrid_separateCursors(int portA, int portB);
int getCursorCharacter(int team);
void markCharacterUnavailable(int charID);

#endif // !__FRONTEND_FILE_0X80050FE8_H_
