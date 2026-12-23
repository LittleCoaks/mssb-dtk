#ifndef __MENUS_SYSTEM_AFTER_MATCH_H_
#define __MENUS_SYSTEM_AFTER_MATCH_H_

#include "mssbTypes.h"

void afterMatchScreen(void);
void afterMatch_drawTask(void);
#if VERSION < VERSION_JP // only the demos have this unused timer task
void fn_2_1A608(void);
#endif
BOOL challenge_applyResultAndCheckCleared(void);

#endif // !__MENUS_SYSTEM_AFTER_MATCH_H_
