#ifndef __MENUS_CHARACTER_SELECT_CHALLENGE_CAPTAIN_ICONS_H_
#define __MENUS_CHARACTER_SELECT_CHALLENGE_CAPTAIN_ICONS_H_

#include "mssbTypes.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x800363d8.h"

extern u8 captainStarIconFrames[];

#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)

static inline void animateChallengeCaptainStars(MenuScene *scene, E(u8, CAPTAIN_STAR_TYPE) currentStar,
                                                E(u8, CAPTAIN_STAR_TYPE) previousStar) {
    SCENE_RECORD(scene, 0x82)->frame = captainStarIconFrames[currentStar] << 16;
    load_Icon(scene, 0x89, 1, 3, captainStarIconFrames[currentStar]);
    load_Icon(scene, 0x8B, 1, 3, captainStarIconFrames[previousStar]);
    SCENE_RECORD(scene, 0x7E)->frame = captainStarIconFrames[currentStar] << 16;
    SCENE_RECORD(scene, 0x80)->frame = 0;
    SCENE_RECORD(scene, 0x89)->frame = 0;
    SCENE_RECORD(scene, 0x8B)->frame = 10 << 16;
    SCENE_RECORD(scene, 0x78)->frame = 0;
    SCENE_RECORD(scene, 0x7C)->frame = 0;
    SCENE_RECORD(scene, 0x80)->playMode = UI_PLAY_FORWARD;
    SCENE_RECORD(scene, 0x89)->playMode = UI_PLAY_FORWARD;
    SCENE_RECORD(scene, 0x8B)->playMode = UI_PLAY_BACKWARD;
    SCENE_RECORD(scene, 0x78)->playMode = UI_PLAY_FORWARD;
    SCENE_RECORD(scene, 0x7C)->playMode = UI_PLAY_FORWARD;
}

#endif // !__MENUS_CHARACTER_SELECT_CHALLENGE_CAPTAIN_ICONS_H_
