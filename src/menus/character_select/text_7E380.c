#define SQRT2_LINKAGE static
#include "menus/character_select/text_7E380.h"
#include "menus/character_select/text_744C8.h"
#include "game/UnknownHomes_Game.h"
#include "main/ui/File_0x80034e20.h"
#include "main/frontend/cursor_lock.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/ui/File_0x800363d8.h"
#include "menus/character_select/css_work.h"

extern GameSetUpStep gameSetUpStep;
extern CssWork cssWork;
BOOL maybeCheckAndResetGrapicsElement(MenuScene *scene, int handle, int frame);
void updateCharacterSelectProcessCode(int port, u8 process);
void captainSelect_setModelVisible(s32 port, s32 flag);
void css_moveToNextEmptySlot(u8 channel);
extern CapSelectState capSelectState;
extern MenuCursors menuCursors;
extern u8 captainStarIconFrames[];

#define SCENE_OBJECT(scene, n) (graphicsRelatedArray[(scene)->firstHandle + (n)].object)
#define SCENE_RECORD(scene, n) ((UIRecord *)SCENE_OBJECT(scene, n))
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)

static inline UIRecord *rosterRecord(MenuScene *scene, s32 channel, s32 position, s32 offset) {
    return (UIRecord *)graphicsRelatedArray[offset + scene->firstHandle + position + channel * PLAYERS_PER_TEAM].object;
}

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

static inline BOOL isStepClear(u8 step) {
    return step == SET_UP_STEP_START ? TRUE : FALSE;
}

static inline BOOL isStepActive(u8 step) {
    return step == SET_UP_STEP_PLAYING ? TRUE : FALSE;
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

static inline void setCaptainStarIcons(MenuScene *scene, s32 channel) {
    E(s32, CHAR_ID) cursorCharacter;
    E(s32, CHAR_ID) previousCharacter;
    u8 cursorStar;
    u8 previousStar;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        cursorCharacter = mapCaptainCursorPositionToCharID[menuCursors.captain[channel]];
        previousCharacter = mapCaptainCursorPositionToCharID[cursorPositions.cursor[channel]];
    } else if (channel != 0) {
        previousCharacter = *(s8 *)&g_Challenge.opponentCaptainCharID;
        cursorCharacter = previousCharacter;
    } else {
        previousCharacter = g_Challenge.captainCharID;
        cursorCharacter = previousCharacter;
    }
    cursorStar = Static_Stats_Tables.characterStats[cursorCharacter / 9][cursorCharacter % 9].stats.CaptainStarHitPitch;
    previousStar = Static_Stats_Tables.characterStats[previousCharacter / 9][previousCharacter % 9].stats.CaptainStarHitPitch;
    CHANNEL_RECORD(scene, channel, 0x82)->frame = captainStarIconFrames[cursorStar] << 16;
    CHANNEL_RECORD(scene, channel, 0x7E)->frame = captainStarIconFrames[cursorStar] << 16;
    load_Icon(scene, channel + 0x89, 1, 3, captainStarIconFrames[cursorStar]);
    load_Icon(scene, channel + 0x8B, 1, 3, captainStarIconFrames[previousStar]);
}

static inline UIRecord *cpuRosterCursorRecord(MenuScene *scene, s32 position) {
    s32 handle = scene->firstHandle;
    handle += position;
    handle += 0x22;
    return (UIRecord *)graphicsRelatedArray[handle + PLAYERS_PER_TEAM].object;
}

// .text:0x000805DC size:0x250 mapped:0x806BF670
void captainSelect_updateCancelAnim(MenuScene *scene, s32 channel) {
    u8 ready;

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        u8 isZero;

        SCENE_RECORD(scene, 0x81)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x84)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x84)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x86)->frame = 10 << 16;
        SCENE_RECORD(scene, 0x86)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 0x8A)->frame = 5 << 16;
        SCENE_RECORD(scene, 0x8A)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 0x79)->frame = 20 << 16;
        SCENE_RECORD(scene, 0x79)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 0x7D)->frame = 20 << 16;
        SCENE_RECORD(scene, 0x7D)->playMode = UI_PLAY_BACKWARD;
        isZero = Static_Stats_Tables.playerNumberByPort[0] == 0;
        SCENE_RECORD(scene, 0x7B)->frame = isZero << 16;
        SCENE_RECORD(scene, 0x19)->frame = (isZero + 4) << 16;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        ready = maybeCheckAndResetGrapicsElement(scene, 0x86, 0) != 0;
        if (ready + (maybeCheckAndResetGrapicsElement(scene, 0x8A, 0) != 0) == 2) {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME && capSelectState.captainLocked[0] == 0) {
                captainSelect_setModelVisible(1, 0);
            }
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
            g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
        }
    }
}

// .text:0x00080500 size:0xDC mapped:0x806BF594
void captainSelect_updateCancelP1LockedAnim(MenuScene *scene, s32 channel) {

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        u8 isZero = Static_Stats_Tables.playerNumberByPort[0] == 0;

        SCENE_RECORD(scene, 0x7B)->frame = isZero << 16;
        SCENE_RECORD(scene, 0x19)->frame = (isZero + 4) << 16;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
    }
}

// .text:0x000802EC size:0x214 mapped:0x806BF380
void captainSelect_updateChooseCpuAnim(MenuScene *scene) {
    s32 ready;

    if (isStepClear(gameSetUpStep.stepFlags[2][1])) {
        SCENE_RECORD(scene, 0x81)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x81)->frame = 0;
        SCENE_RECORD(scene, 0x81)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x84)->playMode = UI_PLAY_STOP;
        SCENE_RECORD(scene, 0x7D)->frame = 0;
        SCENE_RECORD(scene, 0x7D)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 0x98)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x86)->frame = 0;
        SCENE_RECORD(scene, 0x86)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 0x8A)->frame = 0;
        SCENE_RECORD(scene, 0x8A)->playMode = UI_PLAY_FORWARD;
        captainSelect_animateCaptainIcons(scene, 1);
        css_showCharacterStats(scene, 1);
        makeCursorUnmovable(1);
        gameSetUpStep.stepFlags[2][1] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][1] == SET_UP_STEP_PLAYING) {
        ready = maybeCheckAndResetGrapicsElement(scene, 0x81, 20) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, 0x7D, 20) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, 0x86, 10) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, 0x8A, 5) != 0;
        if (ready == 4) {
            makeCursorMovable(1);
            gameSetUpStep.stepFlags[2][1] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x000800B0 size:0x23C mapped:0x806BF144
void captainSelect_updateLeaveAnim(MenuScene *scene, s32 channel) {
    s32 ready;

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        SCENE_RECORD(scene, channel)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 2)->frame = 20 << 16;
        SCENE_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x80)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 0x80)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x78)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 0x78)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x7C)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 0x7C)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x77;
        CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        ready = maybeCheckAndResetGrapicsElement(scene, channel, 30) != 0;
        if (ready + (maybeCheckAndResetGrapicsElement(scene, channel + 2, 30) != 0) == 2) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007FAFC size:0x5B4 mapped:0x806BEB90
void captainSelect_updateReturnAnim(MenuScene *scene, s32 channel) {
    u8 first;
    s32 ready;

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        SCENE_RECORD(scene, channel)->frame = 30 << 16;
        CHANNEL_RECORD(scene, channel, 2)->frame = 30 << 16;
        SCENE_RECORD(scene, channel)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 4)->elementIndex = 0x50;
        CHANNEL_RECORD(scene, channel, 4)->frame = 0;
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x85)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x82)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x7A)->flags |= UI_FLAG_VISIBLE;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel != 0) {
            if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                CHANNEL_RECORD(scene, channel, 0x7A)->frame = 1 << 16;
            } else {
                CHANNEL_RECORD(scene, channel, 0x7A)->frame = 0;
            }
        } else {
            CHANNEL_RECORD(scene, channel, 0x7A)->frame = Static_Stats_Tables.playerNumberByPort[channel] << 16;
        }
        setCaptainStarIcons(scene, channel);
        CHANNEL_RECORD(scene, channel, 0x80)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x80)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x78)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x78)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x7C)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x7C)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x78;
        CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x99)->elementIndex = 0x79;
        css_showCharacterStats(scene, channel);
        CHANNEL_RECORD(scene, channel, 0xAC)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        first = maybeCheckAndResetGrapicsElement(scene, channel, 20) != 0;
        ready = first + (maybeCheckAndResetGrapicsElement(scene, channel + 2, 20) != 0);
        ready += maybeCheckAndResetGrapicsElement(scene, channel + 0x85, 10) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, channel + 0x89, 5) != 0;
        if (ready == 4) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007F8BC size:0x240 mapped:0x806BE950
void css_startSelectCharacterAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        s8 selected = cssWork.lineupCursor[channel];
        s8 slot;
        E(s32, CHAR_ID) character;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == selected) {
                slot = i;
                break;
            }
        }
        character = cursorPositions.roster.rosterCharID[channel][slot];
        rosterRecord(scene, channel, selected, 0x34)->flags |= UI_FLAG_VISIBLE;
        rosterRecord(scene, channel, selected, 0x34)->frame = 0;
        rosterRecord(scene, channel, selected, 0x34)->playMode = UI_PLAY_FORWARD;
        rosterRecord(scene, channel, selected, 0x58)->frame = character << 16;
        teamSelectionSetChemStars(scene, channel);
        css_showCharacterStats(scene, channel);
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007F714 size:0x1A8 mapped:0x806BE7A8
void css_endSelectCharacterAnim(MenuScene *scene, s32 channel) {
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        s8 selected = cssWork.lineupCursor[channel];
        BOOL ready;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == selected) {
                break;
            }
        }
        ready = isAnimationDone(scene, 0x34 + selected + channel * PLAYERS_PER_TEAM, 10);
        if (resetChemistryStars(scene, channel) && ready == TRUE) {
            makeCursorMovable(channel);
            css_moveToNextEmptySlot((u8)channel);
        }
    }
}

// .text:0x0007F2BC size:0x458 mapped:0x806BE350
void css_startRemoveCharacterAnim(MenuScene *scene, s32 channel) {
    s32 oldSlot;
    s32 selected;
    s32 previous;
    s32 i;
    s32 slot;
    E(s8, CHAR_ID) character;

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        selected = cssWork.lineupCursor[channel];
        previous = cssWork.lineupCursorPrev[channel];
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == selected) slot = i;
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == previous) oldSlot = i;
        }
        if (selected != CSS_LINEUP_CURSOR_DONE && selected != CSS_LINEUP_CURSOR_RANDOM) {
            character = cursorPositions.roster.rosterCharID[channel][slot];
            if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS) {
                rosterRecord(scene, channel, selected, 0x34)->frame = 0;
                rosterRecord(scene, channel, selected, 0x34)->playMode = UI_PLAY_FORWARD;
            }
            rosterRecord(scene, channel, selected, 0x46)->frame = 0;
            rosterRecord(scene, channel, selected, 0x46)->playMode = UI_PLAY_FORWARD;
            rosterRecord(scene, channel, selected, 0x22)->flags |= UI_FLAG_VISIBLE;
        }
        if (previous != CSS_LINEUP_CURSOR_DONE && previous != CSS_LINEUP_CURSOR_RANDOM) {
            if (cssWork.lineupCursorPrev[channel] != cssWork.lineupCursor[channel]) {
                rosterRecord(scene, channel, previous, 0x46)->frame = 15 << 16;
                rosterRecord(scene, channel, previous, 0x46)->playMode = UI_PLAY_BACKWARD;
                if (Static_Stats_Tables.captainSelectedID[channel] == cursorPositions.roster.rosterCharID[channel][oldSlot]) {
                    rosterRecord(scene, channel, previous, 0x34)->playMode = UI_PLAY_FORWARD;
                } else {
                    rosterRecord(scene, channel, previous, 0x34)->playMode = UI_PLAY_BACKWARD;
                }
            }
            rosterRecord(scene, channel, previous, 0x22)->flags &= ~UI_FLAG_VISIBLE;
        }
        teamSelectionSetChemStars(scene, channel);
        css_showCharacterStats(scene, channel);
        if ((CHANNEL_RECORD(scene, channel, 0x93)->frame >> 16) == 10 &&
            Static_Stats_Tables.captainSelectedID[channel] != cursorPositions.roster.rosterCharID[channel][oldSlot]) {
            CHANNEL_RECORD(scene, channel, 0x93)->frame = 10 << 16;
            CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_BACKWARD;
            CHANNEL_RECORD(scene, channel, 0x95)->frame = 10 << 16;
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_BACKWARD;
        } else if ((CHANNEL_RECORD(scene, channel, 0x8F)->frame >> 16) == 10 && selected == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0x91)->frame = 10 << 16;
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
        }
        if (selected == previous) {
            rosterRecord(scene, channel, selected, 0x34)->playMode = UI_PLAY_BACKWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007F030 size:0x28C mapped:0x806BE0C4
void css_endRemoveCharacterAnim(MenuScene *scene, s32 channel) {
    s32 ready;
    s32 expected;
    s32 i;
    s32 selected;
    s32 previous;
    s32 oldSlot;
    s32 slot;
    E(s8, CHAR_ID) character;

    selected = cssWork.lineupCursor[channel];
    previous = cssWork.lineupCursorPrev[channel];

    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        ready = 0;
        expected = 0;
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == selected) slot = i;
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == previous) oldSlot = i;
        }
        if (selected == previous) {
            expected++;
            ready += maybeCheckAndResetGrapicsElement(scene, 0x34 + selected + channel * PLAYERS_PER_TEAM, 0) != 0;
        } else {
            character = cursorPositions.roster.rosterCharID[channel][slot];
            if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS) {
                expected++;
                ready += maybeCheckAndResetGrapicsElement(scene, 0x34 + selected + channel * PLAYERS_PER_TEAM, 10) != 0;
            }
        }
        if (Static_Stats_Tables.captainSelectedID[channel] == cursorPositions.roster.rosterCharID[channel][oldSlot]) {
            expected++;
            ready += maybeCheckAndResetGrapicsElement(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20) != 0;
        }
        if (resetChemistryStars(scene, channel) && ready == expected) {
            if (selected == previous) {
                rosterRecord(scene, channel, selected, 0x34)->flags &= ~UI_FLAG_VISIBLE;
            }
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007EF68 size:0xC8 mapped:0x806BDFFC
void css_showLineupCursor(MenuScene *scene, s32 channel) {
    s32 k;

    for (k = 0; k < PLAYERS_PER_TEAM; k++) {
        if (k == cssWork.lineupCursor[channel]) {
            rosterRecord(scene, channel, k, 0x22)->flags |= UI_FLAG_VISIBLE;
        }
    }
}

// .text:0x0007EE7C size:0xEC mapped:0x806BDF10
void css_toggleGridCursor(MenuScene *scene, s32 channel) {
    s32 k = cssWork.lineupCursor[channel];

    if (cssWork.onCharacterGrid[channel]) {
        s32 handle = scene->firstHandle + k;
        handle += channel * PLAYERS_PER_TEAM;
        handle += 0x22;
        graphicsRelatedArray[handle].object->flags &= ~UI_FLAG_VISIBLE;
    } else {
        s32 handle = scene->firstHandle + k;
        handle += channel * PLAYERS_PER_TEAM;
        handle += 0x22;
        graphicsRelatedArray[handle].object->flags |= UI_FLAG_VISIBLE;
    }
    css_showCharacterStats(scene, channel);
    gameSetUpStep.currentCharacterSelectProcess[channel] = 0;
    if (cssWork.lineupEditMode[channel]) {
        updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER);
    }
}

// .text:0x0007E974 size:0x508 mapped:0x806BDA08
void css_startReadyAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        s8 cpuPort;
        int i;

        CHANNEL_RECORD(scene, channel, 0xC)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x12)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xC)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xE)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xE)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x10)->frame = Static_Stats_Tables.teamName[channel] << 16;
        CHANNEL_RECORD(scene, channel, 0x12)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x14)->frame = Static_Stats_Tables.teamName[channel] << 16;
        CHANNEL_RECORD(scene, channel, 0xB6)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x1C)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x93)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x8F)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = 5 << 16;
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xAC)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                cpuPort = 1;
            } else {
                cpuPort = 0;
            }
            if (cssWork.rosterComplete[1] != 0) {
                SCENE_RECORD(scene, 0x98)->playMode = UI_PLAY_BACKWARD;
            }
        }
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && cssWork.rosterComplete[0] != 0 && channel == 0) {
            for (i = 0; i < (s32)PLAYERS_PER_TEAM; i++) {
                CHANNEL_RECORD(scene, i, 0x4F)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, i, 0x4F)->elementIndex = cpuPort + 0x11;
                CHANNEL_RECORD(scene, i, 0x4F)->frame = 0;
                CHANNEL_RECORD(scene, i, 0x4F)->playMode = UI_PLAY_STOP;
            }
            CHANNEL_RECORD(scene, cpuPort, 0x8F)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, cpuPort, 0x91)->frame = 0;
            CHANNEL_RECORD(scene, cpuPort, 0x91)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007E860 size:0x114 mapped:0x806BD8F4
void css_endReadyAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready;

        ready = maybeCheckAndResetGrapicsElement(scene, channel + 0xC, 0xA) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, channel + 0xE, 0xE) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, channel + 0x12, 0xA) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, channel + 0x1C, 0x14) != 0;
        ready += maybeCheckAndResetGrapicsElement(scene, channel + 0x6A, 0x1E) != 0;
        if (ready == 5) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007E380 size:0x4E0 mapped:0x806BD414
void css_startUnreadyAnim(MenuScene *scene, s32 channel) {
    s32 captainPosition;
    s32 i;

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        CHANNEL_RECORD(scene, channel, 0xC)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x12)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xE)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x12)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xB6)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x1C)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->frame = 30 << 16;
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x8F)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = 10 << 16;
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xAC)->playMode = UI_PLAY_FORWARD;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel == 0) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (cursorPositions.roster.rosterCharID[1][i] == Static_Stats_Tables.captainSelectedID[1]) {
                    captainPosition = cursorPositions.roster.positionSwapMapping[1][i];
                }
            }
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (channel == 0) {
                    if (i != (s8)captainPosition) {
                        CHANNEL_RECORD(scene, i, 0x4F)->flags &= ~UI_FLAG_VISIBLE;
                    } else {
                        CHANNEL_RECORD(scene, (s8)captainPosition, 0x3D)->playMode = UI_PLAY_FORWARD;
                        CHANNEL_RECORD(scene, (s8)captainPosition, 0x4F)->playMode = UI_PLAY_BACKWARD;
                        CHANNEL_RECORD(scene, (s8)captainPosition, 0x4F)->flags |= UI_FLAG_VISIBLE;
                    }
                }
                cpuRosterCursorRecord(scene, i)->flags &= ~UI_FLAG_VISIBLE;
            }
            SCENE_RECORD(scene, 0x94)->playMode = UI_PLAY_BACKWARD;
            SCENE_RECORD(scene, 0x96)->playMode = UI_PLAY_BACKWARD;
            SCENE_RECORD(scene, 0x90)->playMode = UI_PLAY_BACKWARD;
            SCENE_RECORD(scene, 0x92)->playMode = UI_PLAY_BACKWARD;
            SCENE_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 0xAD)->flags &= ~UI_FLAG_VISIBLE;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}
