#ifndef __MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_H_
#define __MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_H_

#include "mssbTypes.h"

void fn_2_50898(u32 arg0);
void menuMessage_runTask(void);
void menuMessage_setScript(s16 arg0, s16 arg1);
void menuMessage_reload(s16 arg0);
void menuMessage_start(s16 arg0);
void menuMessage_appendNumberBuffer(s32 idx);
void menuMessage_appendToNumberBuffer(s32 idx, s32 arg1, u16 *src);
void menuMessage_clearNumberBuffer(s32 idx);
void menuMessage_appendString(s32 idx, s32 arg1, u16 *src);
void menuMessage_clearComposeBuffer(s32 idx);
void menuMessage_clearComposeBuffers(void);
void fn_2_5118C(void);
void fn_2_51190(u32 arg0, u32 arg1);
void fn_2_512B4(void);
u32 fn_2_512B8(void);
void menuMessage_countGlyphs(s32 idx);
void fn_2_5135C(u8 *arg0, s32 idx);
void fn_2_513DC(void);
void fn_2_513E0(void);
void fn_2_513E4(void);
u16 glyphTextWidthForFont(u16 *p, u16 idx);
u16 menuMessage_getStringWidth(s32 idx, u16 mode);
u32 menuMessage_getString(s32 idx, u16 mode);
void menuMessage_init(u8 arg0);
void saveSelect_loadSavedTeam(void);
void saveSelect_initFileMenu(void);
void saveSelect_insertFileMenuTask(void);
void saveSelect_updateDelete(void);
void saveSelect_chooseFileOption(void);
void saveSelect_updateFileMenu(void);
void saveSelect_insertSceneTasks(void);
void saveSelect_chooseFile(void);
void saveSelect_start(u32 priority);
void fn_2_5268C(void);
void saveSelect_update(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_H_
