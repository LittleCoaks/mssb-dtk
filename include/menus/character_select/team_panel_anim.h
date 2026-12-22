#ifndef __MENUS_CHARACTER_SELECT_TEAM_PANEL_ANIM_H_
#define __MENUS_CHARACTER_SELECT_TEAM_PANEL_ANIM_H_

#include "menus/character_select/css_work.h"
#include "menus/character_select/scene_anim.h"
#include "menus/character_select/text_744C8.h"

/* Bodies of team panel animation steps. css_updateTeamPanels inlines them, although each one
 * also exists as a function in text_78F78.c, text_7BFF8.c or text_7E380.c. */

extern GameSetUpStep gameSetUpStep;
extern CssWork cssWork;

void css_moveToNextEmptySlot(u8 channel);
void updateCharacterSelectProcessCode(int port, u8 process);

static inline void updateCancelP1LockedAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        u8 cpuPort = Static_Stats_Tables.playerNumberByPort[0] == 0;

        SCENE_RECORD(scene, 0x7B)->frame = cpuPort << 16;
        SCENE_RECORD(scene, 0x19)->frame = (cpuPort + 4) << 16;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
    }
}

static inline void endSelectCharacterAnim(MenuScene *scene, s32 channel) {
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        s8 current = cssWork.lineupCursor[channel];
        BOOL done;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == current) {
                break;
            }
        }
        done = isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 10);
        if (chemistryStarsDone(scene, channel) && done == TRUE) {
            makeCursorMovable(channel);
            css_moveToNextEmptySlot(channel);
        }
    }
}

static inline void toggleGridCursor(MenuScene *scene, s32 channel) {
    s32 current = cssWork.lineupCursor[channel];

    if (cssWork.onCharacterGrid[channel]) {
        ROSTER_RECORD(scene, 0x22, current, channel)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        ROSTER_RECORD(scene, 0x22, current, channel)->flags |= UI_FLAG_VISIBLE;
    }
    css_showCharacterStats(scene, channel);
    gameSetUpStep.currentCharacterSelectProcess[channel] = 0;
    if (cssWork.lineupEditMode[channel]) {
        updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER);
    }
}

static inline void endReadyAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = isAnimationDone(scene, channel + 0xC, 10);

        ready += isAnimationDone(scene, channel + 0xE, 14);
        ready += isAnimationDone(scene, channel + 0x12, 10);
        ready += isAnimationDone(scene, channel + 0x1C, 20);
        ready += isAnimationDone(scene, channel + 0x6A, 30);
        if (ready == 5) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void endCursorToDoneAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
    }
}

#endif // !__MENUS_CHARACTER_SELECT_TEAM_PANEL_ANIM_H_
