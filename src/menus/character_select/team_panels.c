#define SQRT2_LINKAGE static
#include "menus/character_select/team_panels.h"
#include "main/challenge/unlocks.h"
#include "menus/character_select/text_7E380.h"
#include "menus/character_select/text_7BFF8.h"
#include "menus/character_select/text_744C8.h"
#include "menus/character_select/text_78F78.h"
#include "menus/character_select/lineup_and_z_menu.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/text/text.h"
#include "main/frontend/cursor_lock.h"
#include "main/ui/spani_default.h"
#include "main/team_management/orderchange.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/team_panel_anim.h"
#include "menus/character_select/challenge_captain_icons.h"
#include "menus/character_select/menu_cursors.h"
#include "main/frontend/game_set_up_step.h"

// The rows of cssTeamPanelLayout (text_744C8.c). CHANNEL_RECORD runs take one row per team.
// ROSTER_RECORD runs take nine rows per team, one per lineup position.
enum {
    REC_TEAM_PORT = 0x7A,             // the port number on the team's panel
    REC_TEAM_CONTROLLER_ICON = 0x18,  // the controller icon; a CPU team adds 4
    REC_LINEUP_CURSOR = 0x22,         // the cursor on each lineup slot
    REC_ROSTER_SLOT = 0x34,           // the animation of each roster slot
};


/* Static_Stats_Tables + 0x474C, 0x48B1 and 0x48B2. */
#define TEAM_PANELS_SCENE  (*(MenuScene **)&Static_Stats_Tables._4744[8])
#define REMOVE_TEAM_PANELS (Static_Stats_Tables._48AF[2])
#define REMOVE_TEAM_PANELS_AT_ONCE (Static_Stats_Tables._48AF[3])

static inline u16 firstHandle(MenuScene *scene) {
    return scene->firstHandle;
}

void css_initTeamPanelsTask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s8 cpuPort;
    s32 controllerIcon;
    E(s32, CHAR_ID) captain;
    E(s16, CHAR_ID) homeCaptain;
    u8 star;
    s32 i;
    int j;

    TEAM_PANELS_SCENE = scene;
    addGraphicsElementToScene((DrawingSceneStruct *)scene, cssTeamPanelLayout);
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    cpuPort = 1;
                } else {
                    cpuPort = 0;
                }
            }
            CHANNEL_RECORD(scene, i, REC_TEAM_PORT)->frame = UI_FRAME(cpuPort);
            CHANNEL_RECORD(scene, i, REC_TEAM_CONTROLLER_ICON)->frame = UI_FRAME(cpuPort + 4);
        } else {
            BOOL isCpu;

            CHANNEL_RECORD(scene, i, REC_TEAM_PORT)->frame = UI_FRAME(Static_Stats_Tables.playerNumberByPort[i]);
            isCpu = g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0;
            if (isCpu) {
                if (Static_Stats_Tables.playerNumberByPort[i] == -1) {
                    controllerIcon = (i != 0) + 4;
                } else {
                    controllerIcon = Static_Stats_Tables.playerNumberByPort[i] + 4;
                }
            } else {
                controllerIcon = Static_Stats_Tables.playerNumberByPort[i];
            }
            CHANNEL_RECORD(scene, i, REC_TEAM_CONTROLLER_ICON)->frame = UI_FRAME(controllerIcon);
        }
        CHANNEL_RECORD(scene, i, 0x1A)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, i, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        UI_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
        captain = homeCaptain = g_Challenge.captainCharID;
        star = Static_Stats_Tables.characterStats[captain / CHAR_STATS_PER_ROW][captain % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
        overrideUIPartTexture(scene, 0x89, 1, 3, captainStarIconFrames[star]);
        overrideUIPartTexture(scene, 0x8B, 1, 3, captainStarIconFrames[star]);
        captain = (s8)g_Challenge.opponentCaptainCharID;
        star = Static_Stats_Tables.characterStats[captain / CHAR_STATS_PER_ROW][captain % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
        overrideUIPartTexture(scene, 0x8A, 1, 3, captainStarIconFrames[star]);
        overrideUIPartTexture(scene, 0x8C, 1, 3, captainStarIconFrames[star]);
    }
    for (j = 0; j < 10; j++) {
        ((UIRecord *)graphicsRelatedArray[0x6E + firstHandle(scene) + j].object)->frame = 0;
        ((UIRecord *)graphicsRelatedArray[0x6E + firstHandle(scene) + j].object)->playMode = UI_PLAY_STOP;
    }
    UI_RECORD(scene, 0x1C)->flags &= ~UI_FLAG_VISIBLE;
    UI_RECORD(scene, 0x1D)->flags &= ~UI_FLAG_VISIBLE;
    UI_RECORD(scene, 0x1E)->flags &= ~UI_FLAG_VISIBLE;
    UI_RECORD(scene, 0x1F)->flags &= ~UI_FLAG_VISIBLE;
    UI_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
    UI_RECORD(scene, 0xAE)->flags &= ~UI_FLAG_VISIBLE;
    UI_RECORD(scene, 0xAF)->flags &= ~UI_FLAG_VISIBLE;
    REMOVE_TEAM_PANELS_AT_ONCE = 0;
    REMOVE_TEAM_PANELS = 0;
    *(s16 *)&Static_Stats_Tables.charOnCharacterGridSelected[CHAR_ID_BOWSER] /* and CHAR_ID_WARIO */ = 0;
    currentDrawingItem->func = css_updateTeamPanels;
}

/* css_updateTeamPanels inlines these. Each is the body of the css_ function of the same name in
 * text_78F78.c, text_7BFF8.c or text_7E380.c; those do not match when they call the inline. */
static inline void showLineupCursor(MenuScene *scene, s32 channel) {
    s32 i;

    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (i == cssWork.lineupCursor[channel]) {
            ROSTER_RECORD(scene, REC_LINEUP_CURSOR, i, channel)->flags |= UI_FLAG_VISIBLE;
        }
    }
}

static inline void endUnreadyAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready;
        s32 expected = 2;
        E(s8, FIELDING_POSITION) captainPosition;
        s32 i;

        ready = isAnimationDone(scene, channel + 0x1C, 10);
        ready += isAnimationDone(scene, channel + 0x6A, 10);
        expected++;
        ready += isAnimationDone(scene, channel + 0x89, 5);
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel == 0) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (cursorPositions.roster.rosterCharID[1][i] == Static_Stats_Tables.captainSelectedID[1]) {
                    captainPosition = *(s8 *)&cursorPositions.roster.positionSwapMapping[1][i];
                }
            }
            expected++;
            ready += isAnimationDone(scene, captainPosition + 0x3D, 20);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startCursorToDoneAnim(MenuScene *scene, s32 channel) {
    s32 i;

    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_START) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            ROSTER_RECORD(scene, 0x46, i, channel)->playMode = UI_PLAY_BACKWARD;
        }
        CHANNEL_RECORD(scene, channel, 0x95)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
    }
}

static inline void endRandomFillAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = 0;
        s32 expected = 0;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            expected++;
            ready += isAnimationDone(scene, REC_ROSTER_SLOT + i + channel * PLAYERS_PER_TEAM, 20);
        }
        if (chemistryStarsDone(scene, channel) && ready == expected) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (*(s8 *)&cursorPositions.roster.rosterSpotFilledInd[channel][i] == 0) {
                    cursorPositions.roster.rosterSpotFilledInd[channel][i] = 1;
                }
            }
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void endCursorBackFromDoneAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = 0;
        s32 expected = 0;
        s8 current = cssWork.lineupCursor[channel];
        s32 rosterSlot;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (current == *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i]) {
                rosterSlot = i;
                break;
            }
        }
        if (cursorPositions.roster.rosterCharID[channel][rosterSlot] != CHAR_ID_NONE) {
            expected++;
            ready += isAnimationDone(scene, REC_ROSTER_SLOT + current + channel * PLAYERS_PER_TEAM, 10);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void endRosterCompleteAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = 0;
        s32 expected = 0;
        s32 previous = cssWork.lineupCursorPrev[channel];
        s8 rosterSlot;
        s32 i;
        E(s8, CHAR_ID) character;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                rosterSlot = i;
                break;
            }
        }
        character = cursorPositions.roster.rosterCharID[channel][rosterSlot];
        if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS && previous < PLAYERS_PER_TEAM) {
            expected++;
            ready += isAnimationDone(scene, REC_ROSTER_SLOT + previous + channel * PLAYERS_PER_TEAM, 20);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void endLeaveAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = isAnimationDone(scene, channel, 40);

        ready += isAnimationDone(scene, channel + 2, 40);
        ready += isAnimationDone(scene, channel + 0x85, 30);
        ready += isAnimationDone(scene, channel + 0x1C, 30);
        ready += isAnimationDone(scene, channel + 0x6A, 50);
        if (ready == 5) {
            CHANNEL_RECORD(scene, channel, 0xC)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x12)->flags &= ~UI_FLAG_VISIBLE;
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

#if VERSION <= VERSION_JP
// css_endExitAnim again. It is in text_78F78.c, but the Japanese release inlines it here, so these files were one.
static inline void finishExit(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = isAnimationDone(scene, channel, 0);

        ready += isAnimationDone(scene, channel + 2, 0);
        ready += isAnimationDone(scene, channel + 0x85, 0);
        ready += isAnimationDone(scene, channel + 0x6A, 0);
        if (ready == 4) {
            UI_RECORD(scene, channel)->elementIndex = 0x47;
            CHANNEL_RECORD(scene, channel, 2)->elementIndex = 0x47;
            CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x78;
            CHANNEL_RECORD(scene, channel, 0x99)->elementIndex = 0x79;
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

#endif
void css_updateTeamPanels(void) {
    MenuScene *scene = TEAM_PANELS_SCENE;
    s32 channel;

    if (REMOVE_TEAM_PANELS_AT_ONCE) {
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
    if (gameSetUpStep.screen == SET_UP_SCREEN_CAPTAIN_SELECT) {
        for (channel = 0; channel < TEAMS_PER_GAME; channel++) {
            switch (gameSetUpStep.currentCharacterSelectProcess[channel]) {
            case CHAR_SELECT_PROCESS_CAP_LOAD:
                captainSelect_startLoadAnim(scene, channel);
                captainSelect_endLoadAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_EXIT:
                captainSelect_startExitAnim(scene, channel);
                captainSelect_endExitAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_CURSOR_MOVE:
                captainSelect_startCursorMoveAnim(scene, channel);
                captainSelect_endCursorMoveAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_CANCEL:
                captainSelect_updateCancelAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_CANCEL_P1_LOCKED:
                updateCancelP1LockedAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_1P_CHOOSE_CPU:
                captainSelect_updateChooseCpuAnim(scene);
                break;
            case CHAR_SELECT_PROCESS_CAP_DONE:
                captainSelect_updateLeaveAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_RETURN:
                captainSelect_updateReturnAnim(scene, channel);
                break;
            }
            css_updateRosterClearAndZMenu(scene, channel);
            if (channel != 0 && UI_FRAME_NUMBER(UI_RECORD(scene, 6)->frame) == 60) {
                UI_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, 9)->playMode = UI_PLAY_FORWARD;
            }
        }
    } else if (gameSetUpStep.screen == SET_UP_SCREEN_CHARACTER_SELECT) {
        for (channel = 0; channel < TEAMS_PER_GAME; channel++) {
            switch (gameSetUpStep.currentCharacterSelectProcess[channel]) {
            case CHAR_SELECT_PROCESS_CSS_LOAD:
                css_updateLoadAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT:
                css_startLoadFromCaptainSelectAnim(scene, channel);
                css_endLoadFromCaptainSelectAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_EXIT:
                css_startExitAnim(scene, channel);
#if VERSION >= VERSION_US
                css_endExitAnim(scene, channel);
#else
                finishExit(scene, channel);
#endif
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE:
                css_startCursorMoveAnim(scene, channel);
                css_endCursorMoveAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_SELECT_CHARACTER:
                css_startSelectCharacterAnim(scene, channel);
                endSelectCharacterAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_REMOVE_CHARACTER:
                css_startRemoveCharacterAnim(scene, channel);
                css_endRemoveCharacterAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_SHOW_LINEUP_CURSOR:
                showLineupCursor(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID:
                toggleGridCursor(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_READY:
                css_startReadyAnim(scene, channel);
                endReadyAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_UNREADY:
                css_startUnreadyAnim(scene, channel);
                endUnreadyAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LEAVE:
                css_startLeaveAnim(scene, channel);
                endLeaveAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_ROSTER_COMPLETE:
                css_startRosterCompleteAnim(scene, channel);
                endRosterCompleteAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE:
                css_startCursorBackFromDoneAnim(scene, channel);
                endCursorBackFromDoneAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_RANDOM_FILL:
                css_startRandomFillAnim(scene, channel);
                endRandomFillAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_TO_DONE:
                startCursorToDoneAnim(scene, channel);
                endCursorToDoneAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH:
                css_updateDoneRandomSwitchAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CLEAR_ROSTER:
                css_updateClearRosterAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER:
                css_updateLineupEditEnterAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT:
                css_updateLineupEditExitAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_PICK:
                css_updateLineupEditPickAnim(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_CANCEL:
                css_updateLineupEditCancelAnim(scene, channel);
                break;
            }
            css_updateRosterClearAndZMenu(scene, channel);
        }
        if (channel != 0 && UI_FRAME_NUMBER(UI_RECORD(scene, 6)->frame) == 60) {
            UI_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, 9)->playMode = UI_PLAY_FORWARD;
        }
    }
    if (REMOVE_TEAM_PANELS) {
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

void captainSelect_startLoadAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        UI_RECORD(scene, channel)->elementIndex = 71;
        CHANNEL_RECORD(scene, channel, 2)->elementIndex = 71;
        CHANNEL_RECORD(scene, channel, 4)->elementIndex = 80;
        UI_RECORD(scene, channel)->frame = 0;
        CHANNEL_RECORD(scene, channel, 2)->frame = 0;
        UI_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 4)->frame = 0;
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 6)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 8)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x12)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x99)->elementIndex = 121;
        if (channel != 0 && capSelectState.captainLocked[0] == 0 && g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            CHANNEL_RECORD(scene, channel, 0x80)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x7A)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x84)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x84)->playMode = UI_PLAY_FORWARD;
        } else {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                UI_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
                UI_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
                UI_RECORD(scene, 0xAD)->flags &= ~UI_FLAG_VISIBLE;
            } else if (channel != 0 && g_MatchInfo.player2Ind2 != 0) {
                UI_RECORD(scene, channel)->elementIndex = 71;
                CHANNEL_RECORD(scene, channel, 2)->elementIndex = 71;
                CHANNEL_RECORD(scene, channel, 4)->elementIndex = 80;
                UI_RECORD(scene, channel)->frame = UI_FRAME(20);
                CHANNEL_RECORD(scene, channel, 2)->frame = UI_FRAME(20);
                UI_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x97)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x7A)->frame = UI_FRAME(Static_Stats_Tables.playerNumberByPort[1]);
                UI_RECORD(scene, 0x19)->frame = UI_FRAME(Static_Stats_Tables.playerNumberByPort[1]);
                CHANNEL_RECORD(scene, channel, 0x1A)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x1A)->playMode = UI_PLAY_FORWARD;
                if (gameSetUpStep.currentCharacterSelectProcess[0] == CHAR_SELECT_PROCESS_CAP_CANCEL && gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][0] == SET_UP_STEP_PLAYING) {
                    makeCursorMovable(0);
                    gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][0] = SET_UP_STEP_DONE;
                }
            }
            captainSelect_animateCaptainIcons(scene, channel);
            CHANNEL_RECORD(scene, channel, 0x80)->flags |= UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x80)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x80)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x85)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x87)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x87)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x8B)->frame = UI_FRAME(5);
            CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x8B)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x78)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x78)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x7C)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x7C)->playMode = UI_PLAY_FORWARD;
            css_showCharacterStats(scene, channel);
        }
        CHANNEL_RECORD(scene, channel, 0xAC)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

void captainSelect_endLoadAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready;
        s32 expected = 0;

        ready = isAnimationDone(scene, (int)channel, 20);
        expected += 2;
        ready += isAnimationDone(scene, channel + 2, 20);
        if (channel == 0 || capSelectState.captainLocked[0] != 0 || g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME) {
            ready += isAnimationDone(scene, channel + 0x85, 10);
            ready += isAnimationDone(scene, channel + 0x87, 10);
            ready += isAnimationDone(scene, channel + 0x89, 5);
            expected += 4;
            ready += isAnimationDone(scene, channel + 0x8B, 10);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

/* CHANNEL_RECORD in place of this makes css_updateTeamPanels inline a caller, which does not match. */
static inline UIRecord *channelRecord(MenuScene *scene, s32 channel, s32 offset) {
    s32 handle = scene->firstHandle;
    handle += channel;
    handle += offset;
    return (UIRecord *)graphicsRelatedArray[handle].object;
}

void captainSelect_startExitAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        if (gameSetUpStep.preventCursorMovement[channel] != 0) {
            makeCursorMovable(channel);
            gameSetUpStep.currentCharacterSelectProcess[channel] = CHAR_SELECT_PROCESS_CAP_EXIT;
        }
        UI_RECORD(scene, channel)->frame = UI_FRAME(20);
        channelRecord(scene, channel, 2)->frame = UI_FRAME(20);
        UI_RECORD(scene, channel)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 2)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 4)->frame = UI_FRAME(30);
        channelRecord(scene, channel, 4)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
        channelRecord(scene, channel, 0x80)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x78)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x7C)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x97)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0xAC)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

void captainSelect_endExitAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = isAnimationDone(scene, (int)channel, 0);

        ready += isAnimationDone(scene, channel + 2, 0);
        ready += isAnimationDone(scene, channel + 0x89, 10);
        if (ready == 3) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void updateChallengeCaptainIcons(MenuScene *scene, const int *cursors) {
    E(s32, CHAR_ID) current = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]][cursors[US_JP(4, 5)]];
    E(s32, CHAR_ID) previous = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]][cursorPositions.cursor[0]];
    E(u8, CAPTAIN_STAR_TYPE) currentStar = Static_Stats_Tables.characterStats[current / CHAR_STATS_PER_ROW][current % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    E(u8, CAPTAIN_STAR_TYPE) previousStar = Static_Stats_Tables.characterStats[previous / CHAR_STATS_PER_ROW][previous % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;

    animateChallengeCaptainStars(scene, currentStar, previousStar);
}

/* Kept out of line: its caller would otherwise inline it. */
#pragma dont_inline on
void captainSelect_startCursorMoveAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        int *cursors = (int *)&menuCursors;

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            captainSelect_animateCaptainIcons(scene, (u8)channel);
        } else {
            updateChallengeCaptainIcons(scene, cursors);
        }
        css_showCharacterStats(scene, channel);
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}
#pragma dont_inline reset

void captainSelect_endCursorMoveAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = isAnimationDone(scene, channel + 0x89, 5);

        ready += isAnimationDone(scene, channel + 0x8B, 10);
        if (ready == 2) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}
