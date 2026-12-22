#ifndef __MENUS_CHALLENGE_CHALLENGE_CHARACTER_PROGRESS_H_
#define __MENUS_CHALLENGE_CHALLENGE_CHARACTER_PROGRESS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

s32 challenge_getVariantClass(s32 charID);
BOOL challenge_isPrimaryVariant(s32 charID);
void fn_2_44F64(void);
void fn_2_450E4(void);
void fn_2_45204(void);
void fn_2_45354(void);
void fn_2_454E8(void);
void fn_2_45810(void);
BOOL challenge_isMapCaptainUnrecruited(s32 charIdx);
void fn_2_45978(void);
BOOL fn_2_45A84(void);
void fn_2_45BA4(void);
void fn_2_45D38(void);
void fn_2_45E48(void);
void fn_2_45FDC(void);
void fn_2_460EC(void);
void fn_2_460F0(void);
void fn_2_460F4(void);
void fn_2_460F8(void);
void fn_2_46418(void);
void challenge_setRecruited(s32 charID);
void fn_2_466AC(void);
void fn_2_467FC(void);
void fn_2_468DC(void);
void fn_2_46ADC(void);
BOOL fn_2_46C24(void);
void fn_2_46C2C(s32 unused, Vec *pos);

#endif // !__MENUS_CHALLENGE_CHALLENGE_CHARACTER_PROGRESS_H_
