#ifndef __MENUS_CHARACTER_SELECT_TEAM_PANEL_ANIM_H_
#define __MENUS_CHARACTER_SELECT_TEAM_PANEL_ANIM_H_

#include "game/challenge/challenge_state.h"
#include "main/ui/spani_default.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/menu_cursors.h"
#include "menus/character_select/scene_anim.h"
#include "menus/character_select/css_main_menu_and_stats.h"

/* Bodies of team panel animation steps. css_updateTeamPanels inlines them, although each one
 * also exists as a function in css_roster_and_exit_anims.c, css_cursor_and_load_anims.c or css_character_and_captain_anims.c. */

extern GameSetUpStep gameSetUpStep;
extern u8 captainStarIconFrames[];

void css_moveToNextEmptySlot(u8 channel);
void updateCharacterSelectProcessCode(int port, u8 process);

static inline void setCaptainIcons(MenuScene *scene, s32 channel) {
    E(s32, CHAR_ID) current;
    E(s32, CHAR_ID) previous;
    u8 currentStar;
    u8 previousStar;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        current = mapCaptainCursorPositionToCharID[menuCursors.captain[channel]];
        previous = mapCaptainCursorPositionToCharID[cursorPositions.cursor[channel]];
    } else if (channel != 0) {
        current = previous = *(s8 *)&g_Challenge.opponentCaptainCharID;
    } else {
        current = previous = g_Challenge.captainCharID;
    }
    currentStar = Static_Stats_Tables.characterStats[current / CHAR_STATS_PER_ROW][current % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    previousStar = Static_Stats_Tables.characterStats[previous / CHAR_STATS_PER_ROW][previous % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    CHANNEL_RECORD(scene, channel, 0x82)->frame = UI_FRAME(captainStarIconFrames[currentStar]);
    CHANNEL_RECORD(scene, channel, 0x7E)->frame = UI_FRAME(captainStarIconFrames[currentStar]);
    overrideUIPartTexture(scene, channel + 0x89, 1, 3, captainStarIconFrames[currentStar]);
    overrideUIPartTexture(scene, channel + 0x8B, 1, 3, captainStarIconFrames[previousStar]);
}

static inline void updateCancelP1LockedAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        u8 cpuPort = Static_Stats_Tables.playerNumberByPort[0] == 0;

        UI_RECORD(scene, 0x7B)->frame = UI_FRAME(cpuPort);
        UI_RECORD(scene, 0x19)->frame = UI_FRAME((cpuPort + 4));
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
    }
}

static inline void endSelectCharacterAnim(MenuScene *scene, s32 channel) {
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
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
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = isAnimationDone(scene, channel + 0xC, 10);

        ready += isAnimationDone(scene, channel + 0xE, 14);
        ready += isAnimationDone(scene, channel + 0x12, 10);
        ready += isAnimationDone(scene, channel + 0x1C, 20);
        ready += isAnimationDone(scene, channel + 0x6A, 30);
        if (ready == 5) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void endCursorToDoneAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
    }
}

#endif // !__MENUS_CHARACTER_SELECT_TEAM_PANEL_ANIM_H_
