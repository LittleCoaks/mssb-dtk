#ifndef __GAME_MATCH_SETUP_MATCH_SCENE_H_
#define __GAME_MATCH_SETUP_MATCH_SCENE_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

void manageEventStates(void);
void setHudRecordSlotState(DrawingSceneStruct* node, int slot, int handle, int state);
void unregisterMatchHudObjects(void);
void animateMatchScene(void);
void initMatchHud(void);
void pauseControlsMenu_update(void);
void pauseMenu_ControlsMenu(void);
void pausePageIndicator_update(void);
void pausePageIndicator_init(void);
void pauseOptionList_update(void);
void pauseOptionList_init(void);
void pauseSubPanel_update(void);
void pauseSubPanel_init(void);
void pauseMenu_openTeamManagement(void);
void animatePauseMenu(void);

#endif // !__GAME_MATCH_SETUP_MATCH_SCENE_H_
