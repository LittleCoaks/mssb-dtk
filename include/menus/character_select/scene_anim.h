#ifndef __MENUS_CHARACTER_SELECT_SCENE_ANIM_H_
#define __MENUS_CHARACTER_SELECT_SCENE_ANIM_H_

#include "mssbTypes.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "main/text/text.h"
#include "main/ui/ui_records.h"
#include "main/frontend/game_set_up_step.h"

/* Helpers shared by the captain, character and stadium select scene animations. */

/* One record per channel (team panel). */
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)
/* One record per fielding position on each channel. */
#define ROSTER_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * PLAYERS_PER_TEAM].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!stopUIRecordAtFrame(scene, handle, frame);
}

static inline BOOL isStepClear(u8 step) {
    return step == SET_UP_STEP_START ? TRUE : FALSE;
}

static inline BOOL isStepActive(u8 step) {
    return step == SET_UP_STEP_PLAYING ? TRUE : FALSE;
}

#endif // !__MENUS_CHARACTER_SELECT_SCENE_ANIM_H_
