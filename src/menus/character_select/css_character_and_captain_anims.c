/* Animation steps for select, remove, ready, unready and the cursors, and the captain select's own (captainSelect_*).
 * One original file with the other css_*.c files, lineup_and_z_menu.c and team_panels.c. They stay apart because
 * css_updateTeamPanels inlines some of these functions and calls others, which one file matches only with pragmas. */

#define SQRT2_LINKAGE static
#include "menus/character_select/css_character_and_captain_anims.h"
#include "menus/character_select/css_main_menu_and_stats.h"
#include "game/UnknownHomes_Game.h"
#include "main/ui/ui_records.h"
#include "main/frontend/cursor_lock.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/ui/spani_default.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/team_panel_anim.h"
#include "menus/captain_select/captain_model_load.h"


// .text:0x000805DC size:0x250 mapped:0x806BF670
void captainSelect_updateCancelAnim(MenuScene *scene, s32 channel) {
    u8 ready;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        u8 cpuPort;

        UI_RECORD(scene, 0x81)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x84)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x84)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x86)->frame = UI_FRAME(10);
        UI_RECORD(scene, 0x86)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 0x8A)->frame = UI_FRAME(5);
        UI_RECORD(scene, 0x8A)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 0x79)->frame = UI_FRAME(20);
        UI_RECORD(scene, 0x79)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 0x7D)->frame = UI_FRAME(20);
        UI_RECORD(scene, 0x7D)->playMode = UI_PLAY_BACKWARD;
        cpuPort = Static_Stats_Tables.playerNumberByPort[0] == 0;
        UI_RECORD(scene, 0x7B)->frame = UI_FRAME(cpuPort);
        UI_RECORD(scene, 0x19)->frame = UI_FRAME(cpuPort + 4);
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        ready = isAnimationDone(scene, 0x86, 0);
        if (ready + isAnimationDone(scene, 0x8A, 0) == 2) {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME && capSelectState.captainLocked[0] == 0) {
                captainSelect_setModelVisible(1, 0);
            }
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
            g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
        }
    }
}

// .text:0x00080500 size:0xDC mapped:0x806BF594
void captainSelect_updateCancelP1LockedAnim(MenuScene *scene, s32 channel) {
    updateCancelP1LockedAnim(scene, channel);
}

// .text:0x000802EC size:0x214 mapped:0x806BF380
void captainSelect_updateChooseCpuAnim(MenuScene *scene) {
    s32 ready;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][1])) {
        UI_RECORD(scene, 0x81)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x81)->frame = 0;
        UI_RECORD(scene, 0x81)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 0x84)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x84)->playMode = UI_PLAY_STOP;
        UI_RECORD(scene, 0x7D)->frame = 0;
        UI_RECORD(scene, 0x7D)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 0x98)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x86)->frame = 0;
        UI_RECORD(scene, 0x86)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 0x8A)->frame = 0;
        UI_RECORD(scene, 0x8A)->playMode = UI_PLAY_FORWARD;
        captainSelect_animateCaptainIcons(scene, 1);
        css_showCharacterStats(scene, 1);
        makeCursorUnmovable(1);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][1] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][1] == SET_UP_STEP_PLAYING) {
        ready = isAnimationDone(scene, 0x81, 20);
        ready += isAnimationDone(scene, 0x7D, 20);
        ready += isAnimationDone(scene, 0x86, 10);
        ready += isAnimationDone(scene, 0x8A, 5);
        if (ready == 4) {
            makeCursorMovable(1);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][1] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x000800B0 size:0x23C mapped:0x806BF144
void captainSelect_updateLeaveAnim(MenuScene *scene, s32 channel) {
    s32 ready;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        UI_RECORD(scene, channel)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 2)->frame = UI_FRAME(20);
        UI_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x80)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x80)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x78)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x78)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x7C)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x7C)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x77;
        CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        ready = isAnimationDone(scene, channel, 30);
        if (ready + isAnimationDone(scene, channel + 2, 30) == 2) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007FAFC size:0x5B4 mapped:0x806BEB90
void captainSelect_updateReturnAnim(MenuScene *scene, s32 channel) {
    s32 ready;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        UI_RECORD(scene, channel)->frame = UI_FRAME(30);
        CHANNEL_RECORD(scene, channel, 2)->frame = UI_FRAME(30);
        UI_RECORD(scene, channel)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 4)->elementIndex = 0x50;
        CHANNEL_RECORD(scene, channel, 4)->frame = 0;
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x85)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x82)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x7A)->flags |= UI_FLAG_VISIBLE;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && channel != 0) {
            if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                CHANNEL_RECORD(scene, channel, 0x7A)->frame = UI_FRAME(1);
            } else {
                CHANNEL_RECORD(scene, channel, 0x7A)->frame = 0;
            }
        } else {
            CHANNEL_RECORD(scene, channel, 0x7A)->frame = UI_FRAME(Static_Stats_Tables.playerNumberByPort[channel]);
        }
        setCaptainIcons(scene, channel);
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
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        ready = isAnimationDone(scene, channel, 20);
        ready += isAnimationDone(scene, channel + 2, 20);
        ready += isAnimationDone(scene, channel + 0x85, 10);
        ready += isAnimationDone(scene, channel + 0x89, 5);
        if (ready == 4) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007F8BC size:0x240 mapped:0x806BE950
void css_startSelectCharacterAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s8 current = cssWork.lineupCursor[channel];
        s8 slot;
        E(s32, CHAR_ID) character;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == current) {
                slot = i;
                break;
            }
        }
        character = cursorPositions.roster.rosterCharID[channel][slot];
        ROSTER_RECORD(scene, 0x34, current, channel)->flags |= UI_FLAG_VISIBLE;
        ROSTER_RECORD(scene, 0x34, current, channel)->frame = 0;
        ROSTER_RECORD(scene, 0x34, current, channel)->playMode = UI_PLAY_FORWARD;
        ROSTER_RECORD(scene, 0x58, current, channel)->frame = UI_FRAME(character);
        teamSelectionSetChemStars(scene, channel);
        css_showCharacterStats(scene, channel);
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007F714 size:0x1A8 mapped:0x806BE7A8
void css_endSelectCharacterAnim(MenuScene *scene, s32 channel) {
    endSelectCharacterAnim(scene, channel);
}

// .text:0x0007F2BC size:0x458 mapped:0x806BE350
void css_startRemoveCharacterAnim(MenuScene *scene, s32 channel) {
    s32 previousSlot;
    s32 current;
    s32 previous;
    s32 i;
    s32 currentSlot;
    E(s8, CHAR_ID) character;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        current = cssWork.lineupCursor[channel];
        previous = cssWork.lineupCursorPrev[channel];
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == current) currentSlot = i;
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == previous) previousSlot = i;
        }
        if (current != CSS_LINEUP_CURSOR_DONE && current != CSS_LINEUP_CURSOR_RANDOM) {
            character = cursorPositions.roster.rosterCharID[channel][currentSlot];
            if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS) {
                ROSTER_RECORD(scene, 0x34, current, channel)->frame = 0;
                ROSTER_RECORD(scene, 0x34, current, channel)->playMode = UI_PLAY_FORWARD;
            }
            ROSTER_RECORD(scene, 0x46, current, channel)->frame = 0;
            ROSTER_RECORD(scene, 0x46, current, channel)->playMode = UI_PLAY_FORWARD;
            ROSTER_RECORD(scene, 0x22, current, channel)->flags |= UI_FLAG_VISIBLE;
        }
        if (previous != CSS_LINEUP_CURSOR_DONE && previous != CSS_LINEUP_CURSOR_RANDOM) {
            if (cssWork.lineupCursorPrev[channel] != cssWork.lineupCursor[channel]) {
                ROSTER_RECORD(scene, 0x46, previous, channel)->frame = UI_FRAME(15);
                ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_BACKWARD;
                if (Static_Stats_Tables.captainSelectedID[channel] == cursorPositions.roster.rosterCharID[channel][previousSlot]) {
                    ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_FORWARD;
                } else {
                    ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_BACKWARD;
                }
            }
            ROSTER_RECORD(scene, 0x22, previous, channel)->flags &= ~UI_FLAG_VISIBLE;
        }
        teamSelectionSetChemStars(scene, channel);
        css_showCharacterStats(scene, channel);
        if (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, channel, 0x93)->frame) == 10 &&
            Static_Stats_Tables.captainSelectedID[channel] != cursorPositions.roster.rosterCharID[channel][previousSlot]) {
            CHANNEL_RECORD(scene, channel, 0x93)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_BACKWARD;
            CHANNEL_RECORD(scene, channel, 0x95)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_BACKWARD;
        } else if (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, channel, 0x8F)->frame) == 10 && current
            == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0x91)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
        }
        if (current == previous) {
            ROSTER_RECORD(scene, 0x34, current, channel)->playMode = UI_PLAY_BACKWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007F030 size:0x28C mapped:0x806BE0C4
void css_endRemoveCharacterAnim(MenuScene *scene, s32 channel) {
    s32 ready;
    s32 expected;
    s32 i;
    s32 current;
    s32 previous;
    s32 previousSlot;
    s32 currentSlot;
    E(s8, CHAR_ID) character;

    current = cssWork.lineupCursor[channel];
    previous = cssWork.lineupCursorPrev[channel];

    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        ready = 0;
        expected = 0;
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == current) currentSlot = i;
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == previous) previousSlot = i;
        }
        if (current == previous) {
            expected++;
            ready += isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 0);
        } else {
            character = cursorPositions.roster.rosterCharID[channel][currentSlot];
            if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS) {
                expected++;
                ready += isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 10);
            }
        }
        if (Static_Stats_Tables.captainSelectedID[channel] == cursorPositions.roster.rosterCharID[channel][previousSlot]) {
            expected++;
            ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20);
        }
        if (chemistryStarsDone(scene, channel) && ready == expected) {
            if (current == previous) {
                ROSTER_RECORD(scene, 0x34, current, channel)->flags &= ~UI_FLAG_VISIBLE;
            }
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007EF68 size:0xC8 mapped:0x806BDFFC
void css_showLineupCursor(MenuScene *scene, s32 channel) {
    s32 i;

    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (i == cssWork.lineupCursor[channel]) {
            ROSTER_RECORD(scene, 0x22, i, channel)->flags |= UI_FLAG_VISIBLE;
        }
    }
}

// .text:0x0007EE7C size:0xEC mapped:0x806BDF10
void css_toggleGridCursor(MenuScene *scene, s32 channel) {
    toggleGridCursor(scene, channel);
}

// .text:0x0007E974 size:0x508 mapped:0x806BDA08
void css_startReadyAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s8 cpuPort;
        int i;

        CHANNEL_RECORD(scene, channel, 0xC)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x12)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xC)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xE)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xE)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x10)->frame = UI_FRAME(Static_Stats_Tables.teamName[channel]);
        CHANNEL_RECORD(scene, channel, 0x12)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x14)->frame = UI_FRAME(Static_Stats_Tables.teamName[channel]);
        CHANNEL_RECORD(scene, channel, 0xB6)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x1C)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x93)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x8F)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = UI_FRAME(5);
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
                UI_RECORD(scene, 0x98)->playMode = UI_PLAY_BACKWARD;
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
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007E860 size:0x114 mapped:0x806BD8F4
void css_endReadyAnim(MenuScene *scene, s32 channel) {
    endReadyAnim(scene, channel);
}

// .text:0x0007E380 size:0x4E0 mapped:0x806BD414
void css_startUnreadyAnim(MenuScene *scene, s32 channel) {
    s32 captainPosition;
    s32 i;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        CHANNEL_RECORD(scene, channel, 0xC)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x12)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xE)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x12)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xB6)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x1C)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->frame = UI_FRAME(30);
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x8F)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = UI_FRAME(10);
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
#if VERSION >= VERSION_US
                        CHANNEL_RECORD(scene, (s8)captainPosition, 0x4F)->playMode = UI_PLAY_BACKWARD;
#endif
                        CHANNEL_RECORD(scene, (s8)captainPosition, 0x4F)->flags |= UI_FLAG_VISIBLE;
                    }
                }
                ROSTER_RECORD(scene, 0x22, i, 1)->flags &= ~UI_FLAG_VISIBLE;
            }
            UI_RECORD(scene, 0x94)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, 0x96)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, 0x90)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, 0x92)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0xAD)->flags &= ~UI_FLAG_VISIBLE;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}
