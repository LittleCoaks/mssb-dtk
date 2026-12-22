#define SQRT2_LINKAGE static
#include "menus/character_select/text_7BFF8.h"
#include "game/UnknownHomes_Game.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "menus/system/yd_step.h"
#include "game/challenge/challenge_state.h"
#include "main/ui/File_0x800363d8.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/text_744C8.h"
#include "menus/system/menu_screen.h"

extern GameSetUpStep gameSetUpStep;
extern CssWork cssWork;
void updateCharacterSelectProcessCode(int port, u8 process);
extern MenuCursors menuCursors;
extern u8 captainIDMappings[12];
extern u8 captainStarIconFrames[];
extern menuControlStruct *menuControlVariables;

#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)
#define ROSTER_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * PLAYERS_PER_TEAM].object)

static inline BOOL isStepActive(u8 step) {
    return step == SET_UP_STEP_PLAYING ? TRUE : FALSE;
}

static inline BOOL isStepClear(u8 step) {
    return step == SET_UP_STEP_START ? TRUE : FALSE;
}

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

// .text:0x0007E194 size:0x1EC mapped:0x806BD228
void css_endUnreadyAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[2][channel])) {
        s32 ready;
        s32 expected = 2;
        E(s8, FIELDING_POSITION) captainSlot;
        s32 i;

        ready = isAnimationDone(scene, channel + 0x1C, 10);
        ready += isAnimationDone(scene, channel + 0x6A, 10);
        expected++;
        ready += isAnimationDone(scene, channel + 0x89, 5);
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel == 0) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (cursorPositions.roster.rosterCharID[1][i] == Static_Stats_Tables.captainSelectedID[1]) {
                    captainSlot = *(s8 *)&cursorPositions.roster.positionSwapMapping[1][i];
                }
            }
            expected++;
            ready += isAnimationDone(scene, captainSlot + 0x3D, 20);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007DAB8 size:0x6DC mapped:0x806BCB4C
void css_startCursorMoveAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        s32 current;
        s32 i;
        s32 currentSlot;
        s32 previousSlot;
        s32 previous;

        previous = cssWork.lineupCursorPrev[channel];
        current = cssWork.lineupCursor[channel];
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == current) {
                currentSlot = i;
            }
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                previousSlot = i;
            }
        }
        if (previous != CSS_LINEUP_CURSOR_DONE && previous != CSS_LINEUP_CURSOR_RANDOM && previous < PLAYERS_PER_TEAM) {
            if (previous != cssWork.swapSourceSlot[channel]) {
                ROSTER_RECORD(scene, 0x46, previous, channel)->frame = 15 << 16;
                ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_BACKWARD;
                if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS) {
                    ROSTER_RECORD(scene, 0x34, previous, channel)->frame = 10 << 16;
                    ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_FORWARD;
                }
            }
            ROSTER_RECORD(scene, 0x22, previous, channel)->flags &= ~UI_FLAG_VISIBLE;
        }
        if (current != CSS_LINEUP_CURSOR_DONE && current != CSS_LINEUP_CURSOR_RANDOM && current < PLAYERS_PER_TEAM && current != cssWork.swapSourceSlot[channel]) {
            ROSTER_RECORD(scene, 0x46, current, channel)->frame = 0;
            ROSTER_RECORD(scene, 0x46, current, channel)->playMode = UI_PLAY_FORWARD;
            if (cursorPositions.roster.rosterCharID[channel][currentSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][currentSlot] != NUM_CHOOSABLE_CHARACTERS) {
                ROSTER_RECORD(scene, 0x34, current, channel)->frame = 20 << 16;
                ROSTER_RECORD(scene, 0x34, current, channel)->playMode = UI_PLAY_BACKWARD;
            }
            if (cssWork.onCharacterGrid[channel] == 0) {
                ROSTER_RECORD(scene, 0x22, current, channel)->flags |= UI_FLAG_VISIBLE;
                ROSTER_RECORD(scene, 0x22, current, channel)->playMode = UI_PLAY_FORWARD;
            }
        }
        css_showCharacterStats(scene, channel);
        if (current == CSS_LINEUP_CURSOR_DONE) {
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
        } else if (current == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_FORWARD;
        } else {
            if ((CHANNEL_RECORD(scene, channel, 0x95)->frame >> 16) > 10) {
                CHANNEL_RECORD(scene, channel, 0x95)->frame = 10 << 16;
                CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_BACKWARD;
            }
            if ((CHANNEL_RECORD(scene, channel, 0x91)->frame >> 16) > 10 || previous == CSS_LINEUP_CURSOR_RANDOM) {
                CHANNEL_RECORD(scene, channel, 0x91)->frame = 10 << 16;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
            }
        }
        if (cssWork.swapSourceSelected[channel]) {
            if (previous == cssWork.swapSourceSlot[channel] || current == cssWork.swapSourceSlot[channel]) {
                s32 found;

                for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                    if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == cssWork.swapSourceSlot[channel]) {
                        found = i;
                    }
                }
                cssWork.swapSourceSlot[channel] = cssWork.swapSourceSlot[channel];
                if (cursorPositions.roster.rosterCharID[channel][found] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][found] != NUM_CHOOSABLE_CHARACTERS) {
                    ROSTER_RECORD(scene, 0x34, cssWork.swapSourceSlot[channel], channel)->frame = 10 << 16;
                    ROSTER_RECORD(scene, 0x34, cssWork.swapSourceSlot[channel], channel)->playMode = UI_PLAY_STOP;
                }
                ROSTER_RECORD(scene, 0x46, cssWork.swapSourceSlot[channel], channel)->frame = 15 << 16;
                ROSTER_RECORD(scene, 0x46, cssWork.swapSourceSlot[channel], channel)->playMode = UI_PLAY_STOP;
                if (current == cssWork.swapSourceSlot[channel]) {
                    ROSTER_RECORD(scene, 0x22, cssWork.swapSourceSlot[channel], channel)->flags |= UI_FLAG_VISIBLE;
                }
            } else {
                ROSTER_RECORD(scene, 0x22, cssWork.swapSourceSlot[channel], channel)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007D85C size:0x25C mapped:0x806BC8F0
void css_endCursorMoveAnim(MenuScene *scene, s32 channel) {
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        s32 ready;
        s32 expected;
        s32 i;
        s32 currentSlot;
        s32 previous;
        s32 current;
        s32 previousSlot;

        ready = 0;
        expected = 0;
        current = cssWork.lineupCursor[channel];
        previous = cssWork.lineupCursorPrev[channel];

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == current) {
                currentSlot = i;
            }
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                previousSlot = i;
            }
        }
        if (previous != CSS_LINEUP_CURSOR_DONE && previous != CSS_LINEUP_CURSOR_RANDOM && previous < PLAYERS_PER_TEAM && cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE &&
            cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS && previous != cssWork.swapSourceSlot[channel] && previous != current)
        {
            expected++;
            ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20);
        }
        if (current != CSS_LINEUP_CURSOR_DONE && current != CSS_LINEUP_CURSOR_RANDOM && current < PLAYERS_PER_TEAM && cursorPositions.roster.rosterCharID[channel][currentSlot] != CHAR_ID_NONE &&
            cursorPositions.roster.rosterCharID[channel][currentSlot] != NUM_CHOOSABLE_CHARACTERS && current != cssWork.swapSourceSlot[channel])
        {
            expected++;
            ready += isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 10);
        }
        if (ready == expected) {
            cssWork.lineupCursorPrev[channel] = cssWork.lineupCursor[channel];
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
            if (cssWork.enterLineupEditAfterMove[channel]) {
                cssWork.enterLineupEditAfterMove[channel] = 0;
                updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER);
            }
        }
    }
}

// .text:0x0007BFF8 size:0x1864 mapped:0x806BB08C
void css_updateLoadAnim(MenuScene *scene, s32 channel) {
    E(s32, CHAR_ID) captain;
    E(s32, CHAR_ID) previousCaptain;
    u8 currentStar;
    u8 previousStar;
    s32 i;
    s32 cpuPort;
    E(u8, FIELDING_POSITION) captainPosition;
    E(u8, FIELDING_POSITION) position;
    s32 doneFrame;
    s32 doneCursorFrame;
    s32 doneCursorPlay;
    s32 randomFrame;
    s32 randomPlay;
    s32 randomCursorFrame;
    s32 donePlay;
    s32 randomCursorPlay;

    if (isStepClear(gameSetUpStep.stepFlags[2][channel])) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            captain = mapCaptainCursorPositionToCharID[menuCursors.captain[channel]];
            previousCaptain = mapCaptainCursorPositionToCharID[cursorPositions.cursor[channel]];
        } else if (channel != 0) {
            captain = previousCaptain = *(s8 *)&g_Challenge.opponentCaptainCharID;
        } else {
            captain = previousCaptain = g_Challenge.captainCharID;
        }
        currentStar = Static_Stats_Tables.characterStats[captain / PLAYERS_PER_TEAM][captain % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
        previousStar = Static_Stats_Tables.characterStats[previousCaptain / PLAYERS_PER_TEAM][previousCaptain % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
        CHANNEL_RECORD(scene, channel, 0x82)->frame = captainStarIconFrames[currentStar] << 16;
        CHANNEL_RECORD(scene, channel, 0x7E)->frame = captainStarIconFrames[currentStar] << 16;
        load_Icon(scene, channel + 0x89, 1, 3, captainStarIconFrames[currentStar]);
        load_Icon(scene, channel + 0x8B, 1, 3, captainStarIconFrames[previousStar]);
        SCENE_RECORD(scene, 6)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 8)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x1A)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x1A)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x85)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x82)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x7A)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x82)->frame = captainIDMappings[Static_Stats_Tables.captainSelectedID[1]] << 16;
        CHANNEL_RECORD(scene, channel, 0x7E)->frame = menuCursors.captain[channel] << 16;
        CHANNEL_RECORD(scene, channel, 0x7A)->frame = Static_Stats_Tables.playerNumberByPort[1] << 16;
        SCENE_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x77;
        CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags &= ~UI_FLAG_VISIBLE;
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            ROSTER_RECORD(scene, 0x22, i, channel)->flags &= ~UI_FLAG_VISIBLE;
        }
        SCENE_RECORD(scene, channel)->elementIndex = 0x48;
        CHANNEL_RECORD(scene, channel, 2)->elementIndex = 0x48;
        CHANNEL_RECORD(scene, channel, 4)->elementIndex = 0x51;
        SCENE_RECORD(scene, channel)->frame = 40 << 16;
        CHANNEL_RECORD(scene, channel, 2)->frame = 40 << 16;
        CHANNEL_RECORD(scene, channel, 4)->frame = 0;
        SCENE_RECORD(scene, channel)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x10)->frame = Static_Stats_Tables.teamName[channel] << 16;
        CHANNEL_RECORD(scene, channel, 0x14)->frame = Static_Stats_Tables.teamName[channel] << 16;
        SCENE_RECORD(scene, 0x1C)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x1D)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x1E)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x1F)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x78)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x79)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x7C)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x7D)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x80)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD(scene, 0x81)->flags &= ~UI_FLAG_VISIBLE;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            CHANNEL_RECORD(scene, channel, 4)->frame = 0;
            CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel == 0) {
                CHANNEL_RECORD(scene, channel, 0x1C)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xC)->frame = 20 << 16;
                CHANNEL_RECORD(scene, channel, 0xC)->playMode = UI_PLAY_BACKWARD;
                CHANNEL_RECORD(scene, channel, 0xE)->frame = 24 << 16;
                CHANNEL_RECORD(scene, channel, 0xE)->playMode = UI_PLAY_BACKWARD;
                CHANNEL_RECORD(scene, channel, 0x12)->frame = 20 << 16;
                CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_BACKWARD;
            } else {
                CHANNEL_RECORD(scene, channel, 0x1C)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0xC)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0x12)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, channel, 0xC)->frame = 20 << 16;
                CHANNEL_RECORD(scene, channel, 0xC)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0xE)->frame = 24 << 16;
                CHANNEL_RECORD(scene, channel, 0xE)->playMode = UI_PLAY_BACKWARD;
                CHANNEL_RECORD(scene, channel, 0x12)->frame = 20 << 16;
                CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_FORWARD;
            }
            CHANNEL_RECORD(scene, channel, 0x6A)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (cursorPositions.roster.rosterCharID[channel][i] == Static_Stats_Tables.captainSelectedID[channel]) {
                    captainPosition = (s8)cursorPositions.roster.positionSwapMapping[channel][i];
                }
            }
            Static_Stats_Tables.captainSelectedID[channel] = Static_Stats_Tables.captainSelectedID[channel];
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && cssWork.rosterComplete[channel] == 0 && channel == 1) {
                    if (i == captainPosition) {
                        cpuPort = Static_Stats_Tables.playerNumberByPort[0] == 0;
                        ROSTER_RECORD(scene, 0x46, i, channel)->elementIndex = cpuPort + 17;
                        ROSTER_RECORD(scene, 0x46, i, channel)->flags |= UI_FLAG_VISIBLE;
                    } else {
                        ROSTER_RECORD(scene, 0x46, i, channel)->flags &= ~UI_FLAG_VISIBLE;
                    }
                } else {
                    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                        if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                            cpuPort = 1;
                        } else {
                            cpuPort = 0;
                        }
                    }
                    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel != 0) {
                        ROSTER_RECORD(scene, 0x46, i, channel)->elementIndex = cpuPort + 17;
                    } else {
                        ROSTER_RECORD(scene, 0x46, i, channel)->elementIndex = Static_Stats_Tables.playerNumberByPort[channel] + 17;
                    }
                    ROSTER_RECORD(scene, 0x46, i, channel)->frame = 0;
                    ROSTER_RECORD(scene, 0x46, i, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x46, i, channel)->playMode = UI_PLAY_STOP;
                }
                if (cursorPositions.roster.rosterCharID[channel][i] != CHAR_ID_NONE) {
                    ROSTER_RECORD(scene, 0x34, i, channel)->flags |= UI_FLAG_VISIBLE;
                    if (i == cssWork.lineupCursor[channel]) {
                        ROSTER_RECORD(scene, 0x34, i, channel)->frame = 10 << 16;
                        ROSTER_RECORD(scene, 0x34, i, channel)->playMode = UI_PLAY_STOP;
                    } else {
                        ROSTER_RECORD(scene, 0x34, i, channel)->frame = 20 << 16;
                        ROSTER_RECORD(scene, 0x34, i, channel)->playMode = UI_PLAY_STOP;
                    }
                    position = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                    ROSTER_RECORD(scene, 0x58, position, channel)->frame = cursorPositions.roster.rosterCharID[channel][i] << 16;
                    ROSTER_RECORD(scene, 0x58, position, channel)->playMode = UI_PLAY_STOP;
                } else {
                    ROSTER_RECORD(scene, 0x34, i, channel)->flags &= ~UI_FLAG_VISIBLE;
                }
            }
            teamSelectionSetChemStars(scene, channel);
            if (g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME || channel == 0) {
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x91)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_STOP;
            }
            SCENE_RECORD(scene, 0xAE)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 0xAF)->flags |= UI_FLAG_VISIBLE;
        } else {
            CHANNEL_RECORD(scene, channel, 0x1C)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    cpuPort = 1;
                } else {
                    cpuPort = 0;
                }
            }
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                if (channel != 0) {
                    ROSTER_RECORD(scene, 0x46, i, channel)->elementIndex = cpuPort + 17;
                } else {
                    ROSTER_RECORD(scene, 0x46, i, channel)->elementIndex = Static_Stats_Tables.playerNumberByPort[channel] + 17;
                }
                ROSTER_RECORD(scene, 0x46, i, channel)->frame = 0;
                if (i == cssWork.lineupCursor[channel]) {
                    ROSTER_RECORD(scene, 0x46, i, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x46, i, channel)->playMode = UI_PLAY_FORWARD;
                } else {
                    ROSTER_RECORD(scene, 0x46, i, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x46, i, channel)->playMode = UI_PLAY_STOP;
                }
                if (cursorPositions.roster.rosterCharID[channel][i] != CHAR_ID_NONE) {
                    ROSTER_RECORD(scene, 0x34, i, channel)->flags |= UI_FLAG_VISIBLE;
                    if (i == cssWork.lineupCursor[channel]) {
                        ROSTER_RECORD(scene, 0x34, i, channel)->frame = 10 << 16;
                        ROSTER_RECORD(scene, 0x34, i, channel)->playMode = UI_PLAY_STOP;
                    } else {
                        ROSTER_RECORD(scene, 0x34, i, channel)->frame = 20 << 16;
                        ROSTER_RECORD(scene, 0x34, i, channel)->playMode = UI_PLAY_STOP;
                    }
                    position = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                    ROSTER_RECORD(scene, 0x58, position, channel)->frame = cursorPositions.roster.rosterCharID[channel][i] << 16;
                    ROSTER_RECORD(scene, 0x58, position, channel)->playMode = UI_PLAY_STOP;
                } else {
                    ROSTER_RECORD(scene, 0x34, i, channel)->flags &= ~UI_FLAG_VISIBLE;
                }
            }
            teamSelectionSetChemStars(scene, channel);
            CHANNEL_RECORD(scene, channel, 0x6A)->frame = 10 << 16;
            CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
        }
        if (menuControlVariables->previousScreen == MENU_SCREEN_TEAM_MANAGEMENT) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                if (channel == 0 && g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                    doneFrame = 0;
                    doneCursorFrame = 0;
                    donePlay = 0;
                    doneCursorPlay = 0;
                    randomFrame = 0;
                    randomCursorFrame = 0;
                    randomPlay = 0;
                    randomCursorPlay = 0;
                } else {
                    doneFrame = 0;
                    doneCursorFrame = 0;
                    donePlay = 1;
                    doneCursorPlay = 1;
                    randomFrame = 0;
                    randomCursorFrame = 0;
                    randomPlay = 1;
                    randomCursorPlay = 0;
                }
                CHANNEL_RECORD(scene, channel, 0x93)->frame = doneFrame << 16;
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = donePlay;
                CHANNEL_RECORD(scene, channel, 0x95)->frame = doneCursorFrame << 16;
                CHANNEL_RECORD(scene, channel, 0x95)->playMode = doneCursorPlay;
                CHANNEL_RECORD(scene, channel, 0x8F)->frame = randomFrame << 16;
                CHANNEL_RECORD(scene, channel, 0x8F)->playMode = randomPlay;
                CHANNEL_RECORD(scene, channel, 0x91)->frame = randomCursorFrame << 16;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = randomCursorPlay;
            } else {
                if (channel == 1) {
                    CHANNEL_RECORD(scene, channel, 0x93)->flags &= ~UI_FLAG_VISIBLE;
                } else {
                    CHANNEL_RECORD(scene, channel, 0x93)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
                    CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
                    CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
                    CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
                }
                CHANNEL_RECORD(scene, channel, 0x8F)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
        if (cssWork.challengeRosterLocked && cssWork.rosterComplete[0] && channel == 0 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || channel == 0) {
                CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x91)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_STOP;
            }
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        s32 ready;
        s32 expected = 0;

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            ready = isAnimationDone(scene, channel, 20);
            expected += 2;
            ready += isAnimationDone(scene, channel + 2, 20);
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel == 0) {
                ready += isAnimationDone(scene, channel + 0x6A, 30);
                ready += isAnimationDone(scene, channel + 0xC, 10);
                ready += isAnimationDone(scene, channel + 0xE, 14);
                expected += 4;
                ready += isAnimationDone(scene, channel + 0x12, 10);
            } else {
                ready += isAnimationDone(scene, channel + 0x1C, 10);
                ready += isAnimationDone(scene, channel + 0x6A, 10);
                ready += isAnimationDone(scene, channel + 0xC, 30);
                ready += isAnimationDone(scene, channel + 0xE, 14);
                ready += isAnimationDone(scene, channel + 0x12, 30);
                expected += 6;
                ready += isAnimationDone(scene, channel + 0x89, 5);
            }
        } else {
            ready = isAnimationDone(scene, channel, 20);
            expected += 2;
            ready += isAnimationDone(scene, channel + 2, 20);
            ready += isAnimationDone(scene, channel + 0x1C, 10);
            ready += isAnimationDone(scene, channel + 0x6A, 10);
            expected += 3;
            ready += isAnimationDone(scene, channel + 0x89, 5);
        }
        expected++;
        ready += isAnimationDone(scene, channel + 0x85, 10);
        if (resetChemistryStars(scene, channel) && ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}
