#ifndef __MENUS_CHARACTER_SELECT_SCENE_ANIM_H_
#define __MENUS_CHARACTER_SELECT_SCENE_ANIM_H_

#include "mssbTypes.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "static/UnknownHomes_Static.h"

/* Helpers shared by the captain, character and stadium select scene animations. */

/* The UIRecord at an index of the scene's layout. The macros differ in the order of the
 * additions, which the matching code depends on. */
#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)
/* One record per channel (team panel). */
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)
/* One record per fielding position on each channel. */
#define ROSTER_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * PLAYERS_PER_TEAM].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

static inline BOOL isStepClear(u8 step) {
    return step == SET_UP_STEP_START ? TRUE : FALSE;
}

static inline BOOL isStepActive(u8 step) {
    return step == SET_UP_STEP_PLAYING ? TRUE : FALSE;
}

/* The same test as css_chemistryStarsDone (text_744C8.c). */
static inline E(u8, BOOL) chemistryStarsDone(MenuScene *scene, s32 channel) {
    s32 i;
    u8 count = Static_Stats_Tables.startingChemStars[channel];
    s32 ready = 0;
    s32 expected = 0;

    for (i = 0; i < count; i++) {
        expected++;
        ready += maybeCheckAndResetGrapicsElement(scene, 0x6E + i + channel * 5, 30) != 0;
    }
    return ready == expected;
}

#endif // !__MENUS_CHARACTER_SELECT_SCENE_ANIM_H_
