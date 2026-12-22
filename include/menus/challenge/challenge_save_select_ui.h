#ifndef __MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_UI_H_
#define __MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_UI_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

void convertMenuModelArchive(void);
void saveSelect_animateCopied(DrawingSceneStruct *node);
void saveSelect_animateCopyCancel(DrawingSceneStruct *node);
void saveSelect_animateCopyStart(DrawingSceneStruct *node);
void saveSelect_animateCursor(DrawingSceneStruct *node);
void saveSelect_animateSaved(DrawingSceneStruct *node);
void saveSelect_animateClose(DrawingSceneStruct *node);
void saveSelect_animateOpen(DrawingSceneStruct *node);
s32 saveSelect_getOptionRow(u8 useLocal);
void saveSelect_updateFileMenuScene(void);
void saveSelect_initFileMenuScene(void);
void saveSelect_setFileRecords(DrawingSceneStruct *node);
void saveSelect_updateFileScene(void);
void saveSelect_initFileScene(void);
void mapObject_setVisible(s32 slot, s32 flag);
void fn_2_8ACB0(s32 slot, s32 flag);
void fn_2_8ACDC(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_UI_H_
