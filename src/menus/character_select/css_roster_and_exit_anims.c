/* Animation steps for lineup edit, filling and clearing the roster, Done, Random, roster complete, leave and exit.
 * One original file with the other css_*.c files, lineup_and_z_menu.c and team_panels.c. They stay apart because
 * css_updateTeamPanels inlines some of these functions and calls others, which one file matches only with pragmas. */

#define SQRT2_LINKAGE static
#include "menus/character_select/css_roster_and_exit_anims.h"
#include "menus/character_select/css_main_menu_and_stats.h"
#include "menus/character_select/character_select.h"
#include "menus/system/yd_step.h"
#include "game/UnknownHomes_Game.h"
#include "main/frontend/process_code_update.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/ui/ui_records.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/team_panel_anim.h"
#include "menus/system/menu_screen.h"
#include "static/menu_control.h"


// .text:0x0007AE3C size:0x11BC mapped:0x806B9ED0
void css_startLoadFromCaptainSelectAnim(MenuScene *scene, s32 channel) {
    s32 i;
    E(s8, FIELDING_POSITION) captainPosition;
    E(s8, FIELDING_POSITION) position;
    s32 cpuPort;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        UI_RECORD(scene, 6)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 8)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 0x1C)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x1D)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x1E)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x1F)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x78)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x79)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x7C)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x7D)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x80)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x81)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x77;
        CHANNEL_RECORD(scene, channel, 0x99)->elementIndex = 0x76;
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            ROSTER_RECORD(scene, 0x22, i, channel)->flags &= ~UI_FLAG_VISIBLE;
        }
        UI_RECORD(scene, channel)->elementIndex = 0x48;
        CHANNEL_RECORD(scene, channel, 2)->elementIndex = 0x48;
        CHANNEL_RECORD(scene, channel, 4)->elementIndex = 0x51;
        UI_RECORD(scene, channel)->frame = 0;
        CHANNEL_RECORD(scene, channel, 2)->frame = 0;
        CHANNEL_RECORD(scene, channel, 4)->frame = 0;
        UI_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x12)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x12)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            CHANNEL_RECORD(scene, channel, 0x1C)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
            {
                E(s32, CHAR_ID) captain = Static_Stats_Tables.captainSelectedID[channel];

                for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                    if (cursorPositions.roster.rosterCharID[channel][i] == captain) {
                        captainPosition = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                    }
                }
                Static_Stats_Tables.captainSelectedID[channel] = captain;
            }
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                position = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && cssWork.rosterComplete[channel] == 0 && channel == 1) {
                    if (i == captainPosition) {
                        cpuPort = Static_Stats_Tables.playerNumberByPort[0] == 0;
                        ROSTER_RECORD(scene, 0x46, i, channel)->elementIndex = (s8)cpuPort + 17;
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
                        ROSTER_RECORD(scene, 0x46, position, channel)->elementIndex = (s8)cpuPort + 17;
                    } else {
                        ROSTER_RECORD(scene, 0x46, position, channel)->elementIndex = Static_Stats_Tables.playerNumberByPort[channel] + 17;
                    }
                    ROSTER_RECORD(scene, 0x46, position, channel)->frame = 0;
                    ROSTER_RECORD(scene, 0x46, position, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x46, position, channel)->playMode = UI_PLAY_STOP;
                }
                if (cursorPositions.roster.rosterCharID[channel][i] != CHAR_ID_NONE) {
                    ROSTER_RECORD(scene, 0x34, position, channel)->flags |= UI_FLAG_VISIBLE;
                    if (i == cssWork.lineupCursor[channel]) {
                        ROSTER_RECORD(scene, 0x34, position, channel)->frame = UI_FRAME(10);
                        ROSTER_RECORD(scene, 0x34, position, channel)->playMode = UI_PLAY_STOP;
                        ROSTER_RECORD(scene, 0x22, position, channel)->flags |= UI_FLAG_VISIBLE;
                        ROSTER_RECORD(scene, 0x22, position, channel)->playMode = UI_PLAY_FORWARD;
                    } else {
                        ROSTER_RECORD(scene, 0x34, position, channel)->frame = UI_FRAME(20);
                        ROSTER_RECORD(scene, 0x34, position, channel)->playMode = UI_PLAY_STOP;
                        ROSTER_RECORD(scene, 0x22, position, channel)->flags &= ~UI_FLAG_VISIBLE;
                    }
                    ROSTER_RECORD(scene, 0x58, position, channel)->frame =
                        UI_FRAME(cursorPositions.roster.rosterCharID[channel][i]);
                    ROSTER_RECORD(scene, 0x58, position, channel)->playMode = UI_PLAY_STOP;
                } else {
                    ROSTER_RECORD(scene, 0x34, position, channel)->flags &= ~UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x22, position, channel)->flags &= ~UI_FLAG_VISIBLE;
                }
            }
            CHANNEL_RECORD(scene, channel, 0x6A)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel * 5, 0x6E)->frame = 0;
            CHANNEL_RECORD(scene, channel * 5, 0x6E)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel * 5, 0x6F)->frame = 0;
            CHANNEL_RECORD(scene, channel * 5, 0x6F)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel * 5, 0x70)->frame = 0;
            CHANNEL_RECORD(scene, channel * 5, 0x70)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel * 5, 0x71)->frame = 0;
            CHANNEL_RECORD(scene, channel * 5, 0x71)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel * 5, 0x72)->frame = 0;
            CHANNEL_RECORD(scene, channel * 5, 0x72)->playMode = UI_PLAY_STOP;
            if (g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME || channel == 0) {
                CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x91)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_FORWARD;
            }
        } else {
            CHANNEL_RECORD(scene, channel, 0x80)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x80)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0x82)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x82)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0x78)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x78)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0x7A)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x7A)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0x97)->elementIndex = 0x77;
            UI_RECORD(scene, 0x98)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x97)->frame = 0;
            UI_RECORD(scene, 0x97)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0xB0)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x85)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x1C)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    cpuPort = 1;
                } else {
                    cpuPort = 0;
                }
            }
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                position = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                if (channel != 0) {
                    ROSTER_RECORD(scene, 0x46, position, channel)->elementIndex = (s8)cpuPort + 17;
                } else {
                    ROSTER_RECORD(scene, 0x46, position, channel)->elementIndex = Static_Stats_Tables.playerNumberByPort[channel] + 17;
                }
                if (i == cssWork.lineupCursor[channel]) {
                    ROSTER_RECORD(scene, 0x46, position, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x46, position, channel)->playMode = UI_PLAY_FORWARD;
                } else {
                    ROSTER_RECORD(scene, 0x46, position, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x46, position, channel)->playMode = UI_PLAY_STOP;
                }
                if (cursorPositions.roster.rosterCharID[channel][i] != CHAR_ID_NONE) {
                    ROSTER_RECORD(scene, 0x34, position, channel)->flags |= UI_FLAG_VISIBLE;
                    if (i == cssWork.lineupCursor[channel]) {
                        ROSTER_RECORD(scene, 0x34, position, channel)->frame = UI_FRAME(10);
                        ROSTER_RECORD(scene, 0x34, position, channel)->playMode = UI_PLAY_STOP;
                    } else {
                        ROSTER_RECORD(scene, 0x34, position, channel)->frame = UI_FRAME(20);
                        ROSTER_RECORD(scene, 0x34, position, channel)->playMode = UI_PLAY_STOP;
                    }
                    position = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                    ROSTER_RECORD(scene, 0x58, position, channel)->frame =
                        UI_FRAME(cursorPositions.roster.rosterCharID[channel][i]);
                    ROSTER_RECORD(scene, 0x58, position, channel)->playMode = UI_PLAY_STOP;
                } else {
                    ROSTER_RECORD(scene, 0x34, i, channel)->flags &= ~UI_FLAG_VISIBLE;
                }
            }
            if (menuControlVariables->previousScreen == MENU_SCREEN_TEAM_MANAGEMENT && channel == 0 && g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                CHANNEL_RECORD(scene, channel, 0x6A)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_STOP;
            } else {
                CHANNEL_RECORD(scene, channel, 0x6A)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
            }
            teamSelectionSetChemStars(scene, channel);
        }
        if (menuControlVariables->previousScreen == MENU_SCREEN_TEAM_MANAGEMENT || g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || channel == 0) {
                CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
            }
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                CHANNEL_RECORD(scene, channel, 0x8F)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x91)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_STOP;
            }
        }
        if (cssWork.challengeRosterLocked && cssWork.rosterComplete[0] && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (channel == 0) {
                CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
                CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
            } else {
                CHANNEL_RECORD(scene, channel, 0x93)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007AC64 size:0x1D8 mapped:0x806B9CF8
void css_endLoadFromCaptainSelectAnim(MenuScene *scene, int channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready;
        s32 expected = 2;

        ready = isAnimationDone(scene, channel, 20);
        ready += isAnimationDone(scene, channel + 2, 20);
        ready += isAnimationDone(scene, channel + 0x1C, 10);
        expected += 2;
        ready += isAnimationDone(scene, channel + 0x6A, 10);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            ready += isAnimationDone(scene, channel + 0x89, 5);
            expected += 2;
            ready += isAnimationDone(scene, channel + 0x85, 10);
        }
        if (chemistryStarsDone(scene, channel) && ready == expected) {
            makeCursorMovable(channel);
            if (menuControlVariables->previousScreen == MENU_SCREEN_TEAM_MANAGEMENT && channel == 0 && g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_READY);
            } else {
                gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
            }
        }
    }
}

// .text:0x0007A9D8 size:0x28C mapped:0x806B9A6C
void css_startExitAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
#if VERSION <= VERSION_JP
        UI_RECORD(scene, 0x1C)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x1D)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x1E)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x1F)->flags &= ~UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x78)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x79)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x7C)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x7D)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x80)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0x81)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, 0xF)->playMode = UI_PLAY_STOP;
#endif
        UI_RECORD(scene, channel)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 2)->frame = UI_FRAME(20);
        UI_RECORD(scene, channel)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 4)->frame = UI_FRAME(30);
        CHANNEL_RECORD(scene, channel, 4)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x85)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = UI_FRAME(5);
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x34)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xAE)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xAC)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xC)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0x12)->flags &= ~UI_FLAG_VISIBLE;
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007A748 size:0x290 mapped:0x806B97DC
void css_endExitAnim(MenuScene *scene, int channel) {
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
#if VERSION >= VERSION_US
            UI_RECORD(scene, 0x1C)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x1D)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x1E)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x1F)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x78)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x79)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x7C)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x7D)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x80)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0x81)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 0xF)->playMode = UI_PLAY_STOP;
#endif
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007A5B8 size:0x190 mapped:0x806B964C
void css_startLeaveAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        UI_RECORD(scene, channel)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 2)->frame = UI_FRAME(20);
        UI_RECORD(scene, channel)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 2)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x85)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x85)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x1C)->frame = UI_FRAME(20);
        CHANNEL_RECORD(scene, channel, 0x1C)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->frame = UI_FRAME(30);
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || channel == 0) {
            CHANNEL_RECORD(scene, channel, 0x93)->flags &= ~UI_FLAG_VISIBLE;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0007A460 size:0x158 mapped:0x806B94F4
void css_endLeaveAnim(MenuScene *scene, int channel) {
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

// .text:0x0007A194 size:0x2CC mapped:0x806B9228
void css_startRosterCompleteAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 previous = cssWork.lineupCursorPrev[channel];
        s8 rosterSlot;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                rosterSlot = i;
                break;
            }
        }
        CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
        if (previous == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0x91)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
        } else if (previous != CSS_LINEUP_CURSOR_DONE) {
            ROSTER_RECORD(scene, 0x46, previous, channel)->frame = UI_FRAME(15);
            ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_BACKWARD;
            if (cursorPositions.roster.rosterCharID[channel][rosterSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][rosterSlot] != NUM_CHOOSABLE_CHARACTERS) {
                ROSTER_RECORD(scene, 0x34, previous, channel)->frame = UI_FRAME(10);
                ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_FORWARD;
            }
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00079FAC size:0x1E8 mapped:0x806B9040
void css_endRosterCompleteAnim(MenuScene *scene, s32 channel) {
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
            ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00079CF8 size:0x2B4 mapped:0x806B8D8C
void css_startCursorBackFromDoneAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s8 current = cssWork.lineupCursor[channel];
        s8 previous = cssWork.lineupCursorPrev[channel];
        s8 rosterSlot;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (current == *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i]) {
                rosterSlot = i;
                break;
            }
        }
        if (previous == CSS_LINEUP_CURSOR_DONE) {
            CHANNEL_RECORD(scene, channel, 0x95)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_BACKWARD;
        } else if (previous == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0x91)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
        }
        ROSTER_RECORD(scene, 0x46, current, channel)->frame = 0;
        ROSTER_RECORD(scene, 0x46, current, channel)->playMode = UI_PLAY_FORWARD;
        if (cursorPositions.roster.rosterCharID[channel][rosterSlot] != CHAR_ID_NONE) {
            ROSTER_RECORD(scene, 0x34, current, channel)->frame = UI_FRAME(20);
            ROSTER_RECORD(scene, 0x34, current, channel)->playMode = UI_PLAY_BACKWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00079B24 size:0x1D4 mapped:0x806B8BB8
void css_endCursorBackFromDoneAnim(MenuScene *scene, s32 channel) {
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
            ready += isAnimationDone(scene, 0x34 + current + channel * PLAYERS_PER_TEAM, 10);
        }
        if (ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00079930 size:0x1F4 mapped:0x806B89C4
void css_startRandomFillAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            E(s32, FIELDING_POSITION) slot = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
            E(s32, CHAR_ID) character = cursorPositions.roster.rosterCharID[channel][i];

            ROSTER_RECORD(scene, 0x34, slot, channel)->flags |= UI_FLAG_VISIBLE;
            ROSTER_RECORD(scene, 0x34, slot, channel)->frame = 0;
            ROSTER_RECORD(scene, 0x34, slot, channel)->playMode = UI_PLAY_FORWARD;
            ROSTER_RECORD(scene, 0x58, slot, channel)->frame = UI_FRAME(character);
        }
        teamSelectionSetChemStars(scene, channel);
        if (cssWork.lineupCursor[channel] == CSS_LINEUP_CURSOR_DONE) {
            CHANNEL_RECORD(scene, channel, 0x93)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x91)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00079764 size:0x1CC mapped:0x806B87F8
void css_endRandomFillAnim(MenuScene *scene, s32 channel) {
    if (isStepActive(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        s32 ready = 0;
        s32 expected = 0;
        s32 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            expected++;
            ready += isAnimationDone(scene, 0x34 + i + channel * PLAYERS_PER_TEAM, 20);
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

// .text:0x00079688 size:0xDC mapped:0x806B871C
void css_startCursorToDoneAnim(MenuScene *scene, s32 channel) {
    s32 i;

    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_START) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            ROSTER_RECORD(scene, 0x46, i, channel)->playMode = UI_PLAY_BACKWARD;
        }
        CHANNEL_RECORD(scene, channel, 0x95)->frame = UI_FRAME(10);
        CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
    }
}

// .text:0x00079634 size:0x54 mapped:0x806B86C8
void css_endCursorToDoneAnim(MenuScene *scene, s32 channel) {
    endCursorToDoneAnim(scene, channel);
}

// .text:0x00079394 size:0x2A0 mapped:0x806B8428
void css_updateDoneRandomSwitchAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        if (cssWork.lineupCursor[channel] == CSS_LINEUP_CURSOR_DONE) {
            CHANNEL_RECORD(scene, channel, 0x95)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0x91)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_BACKWARD;
        } else if (cssWork.lineupCursor[channel] == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, channel, 0x95)->frame = UI_FRAME(10);
            CHANNEL_RECORD(scene, channel, 0x95)->playMode = UI_PLAY_BACKWARD;
            CHANNEL_RECORD(scene, channel, 0x91)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x91)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        s32 ready = 0;
        s32 expected = 0;

        if (cssWork.lineupCursor[channel] == CSS_LINEUP_CURSOR_DONE) {
            expected = 2;
            ready = (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, channel, 0x95)->frame) >= 10) +
                (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, channel, 0x91)->frame) == 0);
        } else if (cssWork.lineupCursor[channel] == CSS_LINEUP_CURSOR_RANDOM) {
            expected = 2;
            ready = (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, channel, 0x95)->frame) == 0) +
                (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, channel, 0x91)->frame) >= 10);
        }
        if (ready == expected) {
            cssWork.lineupCursorPrev[channel] = cssWork.lineupCursor[channel];
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x0007912C size:0x268 mapped:0x806B81C0
void css_updateClearRosterAnim(MenuScene *scene, s32 channel) {
    s32 i;

    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        if (gameSetUpStep.screen == SET_UP_SCREEN_CHARACTER_SELECT) {
            for (i = 1; i < PLAYERS_PER_TEAM; i++) {
                E(s8, FIELDING_POSITION) slot = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
                E(s8, CHAR_ID) character = cursorPositions.roster.rosterCharID[channel][slot];

                if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS) {
                    ROSTER_RECORD(scene, 0x34, i, channel)->playMode = UI_PLAY_BACKWARD;
                }
            }
            teamSelectionSetChemStars(scene, channel);
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        s32 ready = 0;
        s32 expected = 0;

        for (i = 1; i < PLAYERS_PER_TEAM; i++) {
            E(s8, FIELDING_POSITION) slot = *(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i];
            E(s8, CHAR_ID) character = cursorPositions.roster.rosterCharID[channel][slot];

            if (character != CHAR_ID_NONE && character != NUM_CHOOSABLE_CHARACTERS) {
                expected++;
                ready += isAnimationDone(scene, 0x34 + i + channel * PLAYERS_PER_TEAM, 0);
            }
        }
        if ((gameSetUpStep.screen != SET_UP_SCREEN_CHARACTER_SELECT || chemistryStarsDone(scene, channel)) && ready == expected) {
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
            if (cssWork.randomFillAfterClear[channel]) {
                cssRandomFillRoster((u8)channel);
                cssWork.randomFillAfterClear[channel] = 0;
            }
        }
    }
}

// .text:0x00078F78 size:0x1B4 mapped:0x806B800C
void css_updateLineupEditEnterAnim(MenuScene *scene, s32 channel) {
    if (isStepClear(gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel])) {
        CHANNEL_RECORD(scene, channel, 0xA)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xA)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x1E)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x8D)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x8D)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            CHANNEL_RECORD(scene, channel, 0x8F)->elementIndex = 8;
            CHANNEL_RECORD(scene, channel, 0x8F)->frame = 0;
            CHANNEL_RECORD(scene, channel, 0x8F)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] == SET_UP_STEP_PLAYING) {
        makeCursorMovable(channel);
        gameSetUpStep.stepFlags[TEAM_PANEL_STEP_ROW][channel] = SET_UP_STEP_DONE;
    }
}
