#ifndef __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_OVERLAY_H_
#define __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_OVERLAY_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "menus/challenge/challenge_map_actors.h"

void mapActor_walkSlow(MapActor *actor);
void mapActor_hide(MapActor *actor);
void mapActor_update(MapActor *actor);
void mapActors_updateTask(void);
void fn_2_72038(int index, s16 value);
void mapActor_setState(int index, u8 state);
void css_updateOverlay(void);
void css_initOverlay(void);
void css_startOverlayTask(void);
void css_startMenuHeader(void);

#endif // !__MENUS_CHARACTER_SELECT_CHARACTER_SELECT_OVERLAY_H_
