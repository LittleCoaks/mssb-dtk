#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_OBJECT_STATES_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_OBJECT_STATES_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "menus/challenge/challenge_map_objects.h"

void mapObject_loopAnim(MapObject *obj);
void mapObject_show_idle2(MapObject *obj);
void mapObject_show_idle(MapObject *obj);
void mapObject_show_start(MapObject *obj);
void mapObject_show(MapObject *obj);
void mapObject_hide_idle(MapObject *obj);
void mapObject_hide_start(MapObject *obj);
void mapObject_hide(MapObject *obj);
void mapObject_runState(MapObject *obj);
void mapObjects_updateTask(void);
void mapObject_setState(s32 idx, u8 state);
void springToDistance(Vec *out, Vec *a, Vec *b, Vec *c, f32 t, f32 kA, f32 kB, f32 kC);

#endif // !__MENUS_CHALLENGE_CHALLENGE_MAP_OBJECT_STATES_H_
