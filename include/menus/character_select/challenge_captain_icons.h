#ifndef __MENUS_CHARACTER_SELECT_CHALLENGE_CAPTAIN_ICONS_H_
#define __MENUS_CHARACTER_SELECT_CHALLENGE_CAPTAIN_ICONS_H_

#include "mssbTypes.h"
#include "main/text/text.h"
#include "main/ui/ui_records.h"
#include "main/ui/spani_default.h"
#include "menus/character_select/scene_anim.h"
#include "menus/character_select/text_744C8.h"


static inline void animateChallengeCaptainStars(MenuScene *scene, E(u8, CAPTAIN_STAR_TYPE) currentStar,
                                                E(u8, CAPTAIN_STAR_TYPE) previousStar) {
    SCENE_RECORD(scene, 0x82)->frame = captainStarIconFrames[currentStar] << 16;
    overrideUIPartTexture(scene, 0x89, 1, 3, captainStarIconFrames[currentStar]);
    overrideUIPartTexture(scene, 0x8B, 1, 3, captainStarIconFrames[previousStar]);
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
