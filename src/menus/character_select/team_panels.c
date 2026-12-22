#define SQRT2_LINKAGE static
#include "menus/character_select/team_panels.h"
#include "main/challenge/unlocks.h"
#include "menus/character_select/text_7E380.h"
#include "menus/character_select/text_7BFF8.h"
#include "menus/character_select/text_744C8.h"
#include "menus/character_select/text_78F78.h"
#include "menus/character_select/text_76874.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/text/text.h"
#include "main/frontend/cursor_lock.h"
#include "main/ui/File_0x800363d8.h"
#include "main/ui/File_0x80034cec.h"
#include "main/team_management/orderchange.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/challenge_captain_icons.h"

extern GameSetUpStep gameSetUpStep;
extern CapSelectState capSelectState;
extern CssWork cssWork;
extern int menuCursors[];
extern E(u8, CHAR_ID) challengeCaptainCharIDArray[][6];
extern UIRecordDescriptor cssTeamPanelLayout[];
void fn_2_CCE0(u8 channel);
void updateCharacterSelectProcessCode(int port, u8 process);

#define STATS_U8(offset) (*(u8 *)((u8 *)&Static_Stats_Tables + (offset)))
#define STATS_SCENE (*(MenuScene **)((u8 *)&Static_Stats_Tables + 0x474C))

#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)
#define ROSTER_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * PLAYERS_PER_TEAM].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

static inline u8 resetChemistryStars(MenuScene *scene, s32 channel) {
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

static inline BOOL isStepClear(u8 step) {
    return step == SET_UP_STEP_START ? TRUE : FALSE;
}

static inline BOOL isStepActive(u8 step) {
    return step == SET_UP_STEP_PLAYING ? TRUE : FALSE;
}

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

    STATS_SCENE = scene;
    addGraphicsElementToScene((DrawingSceneStruct *)scene, cssTeamPanelLayout);
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    cpuPort = 1;
                } else {
                    cpuPort = 0;
                }
            }
            CHANNEL_RECORD(scene, i, 0x7A)->frame = cpuPort << 16;
            CHANNEL_RECORD(scene, i, 0x18)->frame = (cpuPort + 4) << 16;
        } else {
            BOOL isCpu;

            CHANNEL_RECORD(scene, i, 0x7A)->frame = Static_Stats_Tables.playerNumberByPort[i] << 16;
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
            CHANNEL_RECORD(scene, i, 0x18)->frame = controllerIcon << 16;
        }
        CHANNEL_RECORD(scene, i, 0x1A)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, i, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        SCENE_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
        captain = homeCaptain = g_Challenge.captainCharID;
        star = Static_Stats_Tables.characterStats[captain / PLAYERS_PER_TEAM][captain % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
        load_Icon(scene, 0x89, 1, 3, lbl_2_data_2B3A4[star]);
        load_Icon(scene, 0x8B, 1, 3, lbl_2_data_2B3A4[star]);
        captain = (s8)g_Challenge.opponentCaptainCharID;
        star = Static_Stats_Tables.characterStats[captain / PLAYERS_PER_TEAM][captain % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
        load_Icon(scene, 0x8A, 1, 3, lbl_2_data_2B3A4[star]);
        load_Icon(scene, 0x8C, 1, 3, lbl_2_data_2B3A4[star]);
    }
    for (j = 0; j < 10; j++) {
        ((UIRecord *)graphicsRelatedArray[0x6E + firstHandle(scene) + j].object)->frame = 0;
        ((UIRecord *)graphicsRelatedArray[0x6E + firstHandle(scene) + j].object)->playMode = UI_PLAY_STOP;
    }
    SCENE_RECORD(scene, 0x1C)->flags &= ~UI_FLAG_VISIBLE;
    SCENE_RECORD(scene, 0x1D)->flags &= ~UI_FLAG_VISIBLE;
    SCENE_RECORD(scene, 0x1E)->flags &= ~UI_FLAG_VISIBLE;
    SCENE_RECORD(scene, 0x1F)->flags &= ~UI_FLAG_VISIBLE;
    SCENE_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
    SCENE_RECORD(scene, 0xAE)->flags &= ~UI_FLAG_VISIBLE;
    SCENE_RECORD(scene, 0xAF)->flags &= ~UI_FLAG_VISIBLE;
    STATS_U8(US_JP(0x48B2, 0x48B1)) = 0;
    STATS_U8(US_JP(0x48B1, 0x48B0)) = 0;
    *(s16 *)((u8 *)&Static_Stats_Tables + 0x4760) = 0;
    currentDrawingItem->func = cssActions;
}

static inline void cancelCaptainWithPlayerOneLocked(MenuScene *scene, s32 channel) {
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

static inline void finishCharacterPick(MenuScene *scene, s32 channel) {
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
        if (resetChemistryStars(scene, channel) && done == TRUE) {
            makeCursorMovable(channel);
            fn_2_CCE0(channel);
        }
    }
}

static inline void showLineupCursor(MenuScene *scene, s32 channel) {
    s32 i;

    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (i == cssWork.lineupCursor[channel]) {
            ROSTER_RECORD(scene, 0x22, i, channel)->flags |= UI_FLAG_VISIBLE;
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
    gfx_cssCharStatBars_and_sthgElse(scene, channel);
    gameSetUpStep.currentCharacterSelectProcess[channel] = 0;
    if (cssWork.lineupEditMode[channel]) {
        updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER);
    }
}

static inline void finishReady(MenuScene *scene, s32 channel) {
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

static inline void finishUnready(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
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
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void finishLeave(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = isAnimationDone(scene, channel, 40);

        ready += isAnimationDone(scene, channel + 2, 40);
        ready += isAnimationDone(scene, channel + 0x85, 30);
        ready += isAnimationDone(scene, channel + 0x1C, 30);
        ready += isAnimationDone(scene, channel + 0x6A, 50);
        if (ready == 5) {
            CHANNEL_RECORD(scene, channel, 0xC)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x12)->flags &= ~UI_FLAG_VISIBLE;
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void finishRosterComplete(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = 0;
        s32 expected = 0;
        s32 current = cssWork.lineupCursorPrev[channel];
        s8 rosterSlot;
        s32 i;
        s8 id;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == current) {
                rosterSlot = i;
                break;
            }
        }
        id = cursorPositions.roster.rosterCharID[channel][rosterSlot];
        if (id != CHAR_ID_NONE && id != NUM_CHOOSABLE_CHARACTERS && current < PLAYERS_PER_TEAM) {
            expected++;
            ready += isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 20);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void finishReturnFromDone(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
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
            ready += isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 10);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void finishRandomRoster(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = 0;
        s32 total = 0;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            total++;
            ready += isAnimationDone(scene, 0x34 + i + channel * PLAYERS_PER_TEAM, 20);
        }
        if (resetChemistryStars(scene, channel) && ready == total) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (*(s8 *)&cursorPositions.roster.rosterSpotFilledInd[channel][i] == 0) {
                    cursorPositions.roster.rosterSpotFilledInd[channel][i] = 1;
                }
            }
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void beginMoveToDone(MenuScene *scene, s32 channel) {
    s32 i;

    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_START) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            ROSTER_RECORD(scene, 0x46, i, channel)->playMode = UI_PLAY_BACKWARD;
        }
        CHANNEL_RECORD(scene, channel, 0x95)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
    }
}

static inline void finishMoveToDone(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
    }
}

#if VERSION <= VERSION_JP
// fn_2_7A748 again. It is in text_78F78.c, but the Japanese release inlines it here, so these files were one.
static inline void finishExit(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = isAnimationDone(scene, channel, 0);

        ready += isAnimationDone(scene, channel + 2, 0);
        ready += isAnimationDone(scene, channel + 0x85, 0);
        ready += isAnimationDone(scene, channel + 0x6A, 0);
        if (ready == 4) {
            SCENE_RECORD(scene, channel)->elementIndex = 0x47;
            CHANNEL_RECORD(scene, channel, 2)->elementIndex = 0x47;
            CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x78;
            CHANNEL_RECORD(scene, channel, 0x99)->elementIndex = 0x79;
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

#endif
void cssActions(void) {
    MenuScene *scene = STATS_SCENE;
    s32 channel;

    if (STATS_U8(US_JP(0x48B2, 0x48B1))) {
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
    if (gameSetUpStep.screen == 1) {
        for (channel = 0; channel < 2; channel++) {
            switch (gameSetUpStep.currentCharacterSelectProcess[channel]) {
            case CHAR_SELECT_PROCESS_CAP_LOAD:
                maybeBackgroundImagesForCaptain(scene, channel);
                fn_2_80E0C(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_EXIT:
                fn_2_80C2C(scene, channel);
                fn_2_80B5C(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_CURSOR_MOVE:
                fn_2_808D8(scene, channel);
                fn_2_8082C(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_CANCEL:
                fn_2_805DC(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_CANCEL_P1_LOCKED:
                cancelCaptainWithPlayerOneLocked(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_1P_CHOOSE_CPU:
                fn_2_802EC(scene);
                break;
            case CHAR_SELECT_PROCESS_CAP_DONE:
                captainSelectUnloadCSSLoadRelated(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CAP_RETURN:
                fn_2_7FAFC(scene, channel);
                break;
            }
            removeAllPlayersFromTeam(scene, channel);
            if (channel != 0 && (SCENE_RECORD(scene, 6)->frame >> 16) == 60) {
                SCENE_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 9)->playMode = UI_PLAY_FORWARD;
            }
        }
    } else if (gameSetUpStep.screen == 2) {
        for (channel = 0; channel < 2; channel++) {
            switch (gameSetUpStep.currentCharacterSelectProcess[channel]) {
            case CHAR_SELECT_PROCESS_CSS_LOAD:
                cssAction_case9(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT:
                fn_2_7AE3C(scene, channel);
                fn_2_7AC64(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_EXIT:
                fn_2_7A9D8(scene, channel);
#if VERSION >= VERSION_US
                fn_2_7A748(scene, channel);
#else
                finishExit(scene, channel);
#endif
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE:
                fn_2_7DAB8(scene, channel);
                fn_2_7D85C(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_SELECT_CHARACTER:
                cssSelectCharacter(scene, channel);
                finishCharacterPick(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_REMOVE_CHARACTER:
                cssRemoveCharacter1(scene, channel);
                cssRemoveCharacter2(scene, channel);
                break;
            case 0xC:
                showLineupCursor(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID:
                toggleGridCursor(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_READY:
                cssReady(scene, channel);
                finishReady(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_UNREADY:
                cssUnready(scene, channel);
                finishUnready(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LEAVE:
                fn_2_7A5B8(scene, channel);
                finishLeave(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_ROSTER_COMPLETE:
                fn_2_7A194(scene, channel);
                finishRosterComplete(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE:
                fn_2_79CF8(scene, channel);
                finishReturnFromDone(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_RANDOM_FILL:
                randomTeamMemberSelection(scene, channel);
                finishRandomRoster(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_TO_DONE:
                beginMoveToDone(scene, channel);
                finishMoveToDone(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH:
                cssAction_0x18(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_CLEAR_ROSTER:
                cssAction_0x19(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER:
                cssAction_0x1a(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT:
                cssAction_0x1b(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_PICK:
                cssAction_0x1c(scene, channel);
                break;
            case CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_CANCEL:
                cssAction_0x1d(scene, channel);
                break;
            }
            removeAllPlayersFromTeam(scene, channel);
        }
        if (channel != 0 && (SCENE_RECORD(scene, 6)->frame >> 16) == 60) {
            SCENE_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 9)->playMode = UI_PLAY_FORWARD;
        }
    }
    if (STATS_U8(US_JP(0x48B1, 0x48B0))) {
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

void maybeBackgroundImagesForCaptain(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        SCENE_RECORD(scene, channel)->elementIndex = 71;
        CHANNEL_RECORD(scene, channel, 2)->elementIndex = 71;
        CHANNEL_RECORD(scene, channel, 4)->elementIndex = 80;
        SCENE_RECORD(scene, channel)->frame = 0;
        CHANNEL_RECORD(scene, channel, 2)->frame = 0;
        SCENE_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 4)->frame = 0;
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 6)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 8)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x12)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x99)->elementIndex = 121;
        if (channel != 0 && capSelectState.captainLocked[0] == 0 && g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            CHANNEL_RECORD(scene, channel, 0x80)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x7A)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 0x84)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 0x84)->playMode = UI_PLAY_FORWARD;
        } else {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                SCENE_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
                SCENE_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
                SCENE_RECORD(scene, 0xAD)->flags &= ~UI_FLAG_VISIBLE;
            } else if (channel != 0 && g_MatchInfo.player2Ind2 != 0) {
                SCENE_RECORD(scene, channel)->elementIndex = 71;
                CHANNEL_RECORD(scene, channel, 2)->elementIndex = 71;
                CHANNEL_RECORD(scene, channel, 4)->elementIndex = 80;
                SCENE_RECORD(scene, channel)->frame = 20 << 16;
                CHANNEL_RECORD(scene, channel, 2)->frame = 20 << 16;
                SCENE_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x97)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x7A)->frame = Static_Stats_Tables.playerNumberByPort[1] << 16;
                SCENE_RECORD(scene, 0x19)->frame = Static_Stats_Tables.playerNumberByPort[1] << 16;
                CHANNEL_RECORD(scene, channel, 0x1A)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x1A)->playMode = UI_PLAY_FORWARD;
                if (gameSetUpStep.currentCharacterSelectProcess[0] == CHAR_SELECT_PROCESS_CAP_CANCEL && gameSetUpStep.stepFlags[2][0] == SET_UP_STEP_PLAYING) {
                    makeCursorMovable(0);
                    gameSetUpStep.stepFlags[2][0] = SET_UP_STEP_DONE;
                }
            }
            fn_2_7630C(scene, channel);
            CHANNEL_RECORD(scene, channel, 0x80)->flags |= UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x80)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x80)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x85)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x87)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x87)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x8B)->frame = 5 << 16;
            CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x8B)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x78)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x78)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x7C)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x7C)->playMode = UI_PLAY_FORWARD;
            gfx_cssCharStatBars_and_sthgElse(scene, channel);
        }
        CHANNEL_RECORD(scene, channel, 0xAC)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

void fn_2_80E0C(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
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
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline UIRecord *channelRecord(MenuScene *scene, s32 channel, s32 offset) {
    s32 handle = scene->firstHandle;
    handle += channel;
    handle += offset;
    return (UIRecord *)graphicsRelatedArray[handle].object;
}

void fn_2_80C2C(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        if (gameSetUpStep.preventCursorMovement[channel] != 0) {
            makeCursorMovable(channel);
            gameSetUpStep.currentCharacterSelectProcess[channel] = CHAR_SELECT_PROCESS_CAP_EXIT;
        }
        SCENE_RECORD(scene, channel)->frame = 20 << 16;
        channelRecord(scene, channel, 2)->frame = 20 << 16;
        SCENE_RECORD(scene, channel)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 2)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 4)->frame = 30 << 16;
        channelRecord(scene, channel, 4)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
        channelRecord(scene, channel, 0x80)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x78)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x7C)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0x97)->playMode = UI_PLAY_BACKWARD;
        channelRecord(scene, channel, 0xAC)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

void fn_2_80B5C(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = isAnimationDone(scene, (int)channel, 0);

        ready += isAnimationDone(scene, channel + 2, 0);
        ready += isAnimationDone(scene, channel + 0x89, 10);
        if (ready == 3) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

static inline void updateChallengeCaptainIcons(MenuScene *scene, const int *cursors) {
    E(s32, CHAR_ID) current = challengeCaptainCharIDArray[superstarUnlocked[0xF4]][cursors[US_JP(4, 5)]];
    E(s32, CHAR_ID) previous = challengeCaptainCharIDArray[superstarUnlocked[0xF4]][cursorPositions.cursor[0]];
    E(u8, CAPTAIN_STAR_TYPE) currentStar = Static_Stats_Tables.characterStats[current / PLAYERS_PER_TEAM][current % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
    E(u8, CAPTAIN_STAR_TYPE) previousStar = Static_Stats_Tables.characterStats[previous / PLAYERS_PER_TEAM][previous % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;

    animateChallengeCaptainStars(scene, currentStar, previousStar);
}

#pragma dont_inline on
void fn_2_808D8(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        int *cursors = menuCursors;

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            fn_2_7630C(scene, (u8)channel);
        } else {
            updateChallengeCaptainIcons(scene, cursors);
        }
        gfx_cssCharStatBars_and_sthgElse(scene, channel);
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}
#pragma dont_inline reset

void fn_2_8082C(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready = isAnimationDone(scene, channel + 0x89, 5);

        ready += isAnimationDone(scene, channel + 0x8B, 10);
        if (ready == 2) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}
