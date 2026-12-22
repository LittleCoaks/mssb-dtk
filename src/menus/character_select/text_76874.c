#define SQRT2_LINKAGE static
#include "menus/character_select/text_76874.h"
#include "main/challenge/unlocks.h"
#include "menus/character_select/text_744C8.h"
#include "main/ui/File_0x80034e20.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "main/frontend/process_code_update.h"
#include "game/UnknownHomes_Game.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/mb_subfunc.h"
#include "menus/system/menu_boot.h"
#include "musyx/musyx.h"
#include "menus/character_select/css_work.h"
#include "menus/system/menu_screen.h"

extern GameSetUpStep gameSetUpStep;
extern CssWork cssWork;
extern Text00110Ctl *menuControlVariables;
/* Kept as a plain word array: the MenuCursors struct (css_work.h) changes the code of css_updateZMenuMainPage. */
#define MENU_CURSOR_CAPTAIN 4 /* [4], per captain slot */
#define MENU_CURSOR_GRID    8 /* [2], per team */
extern int menuCursors[0x16];
extern u8 challengeCaptainCharIDArray[];
extern u8 lbl_800EFBA4[];

#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)
#define ROSTER_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * PLAYERS_PER_TEAM].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

static inline BOOL stepIsClear(u8 step) {
    return step == SET_UP_STEP_START ? TRUE : FALSE;
}

// .text:0x00078AC0 size:0x4B8 mapped:0x806B7B54
void css_updateLineupEditExitAnim(MenuScene *scene, s32 channel) {
    E(s8, FIELDING_POSITION) previous;
    s8 previousSlot;
    E(s8, FIELDING_POSITION) current;
    s32 i;

    current = cssWork.lineupCursor[channel];
    previous = cssWork.swapSourceSlot[channel];
    if (previous != FIELDING_POSITION_NONE) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                previousSlot = i;
            }
        }
    }
    if (stepIsClear(gameSetUpStep.stepFlags[2][channel])) {
        CHANNEL_RECORD(scene, channel, 0xA)->frame = 15 << 16;
        CHANNEL_RECORD(scene, channel, 0xA)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x1E)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x93)->elementIndex = 9;
        CHANNEL_RECORD(scene, channel, 0x89)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0x89)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0x8D)->frame = 20 << 16;
        CHANNEL_RECORD(scene, channel, 0x8D)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0x6A)->playMode = UI_PLAY_FORWARD;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            CHANNEL_RECORD(scene, channel, 0x8F)->elementIndex = 7;
        }
        if (previous != FIELDING_POSITION_NONE && previous != current) {
            ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_BACKWARD;
            if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS) {
                ROSTER_RECORD(scene, 0x34, previous, channel)->frame = 10 << 16;
                ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_FORWARD;
            }
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        s32 ready;
        s32 expected = 1;

        ready = isAnimationDone(scene, channel + 0x89, 5);
        expected++;
        ready += isAnimationDone(scene, channel + 0x6A, 10);
        if (previous != FIELDING_POSITION_NONE && cssWork.leavingScreen == 0 && previous != current && cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE &&
            cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS)
        {
            expected++;
            ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20);
        }
        if (ready == expected) {
            cssWork.swapSourceSlot[channel] = FIELDING_POSITION_NONE;
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
            if (cssWork.readyAfterLineupEdit[channel]) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LEAVE);
                    updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LEAVE);
                } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                    updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_READY);
                } else {
                    updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_READY);
                }
                cssWork.readyAfterLineupEdit[channel] = 0;
            } else if (cssWork.leavingScreen) {
                updateCharacterSelectProcessCode(channel, CHAR_SELECT_PROCESS_CSS_EXIT);
            }
        }
    }
}

// .text:0x0007836C size:0x754 mapped:0x806B7400
void css_updateLineupEditPickAnim(MenuScene *scene, s32 channel) {
    s32 ready;
    s32 expected;
    E(s8, FIELDING_POSITION) previous;
    s8 previousSlot;
    E(s8, FIELDING_POSITION) current;
    s8 currentSlot;
    s32 i;

    if (cssWork.swapSourceSelected[channel] == 0) {
        previous = cssWork.swapSourceSlot[channel];
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                previousSlot = i;
            }
        }
        if (stepIsClear(gameSetUpStep.stepFlags[2][channel])) {
            if (previous != FIELDING_POSITION_NONE) {
                ROSTER_RECORD(scene, 0x46, previous, channel)->frame = 0;
                ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_FORWARD;
                if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS) {
                    ROSTER_RECORD(scene, 0x34, previous, channel)->frame = 20 << 16;
                    ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_BACKWARD;
                }
            }
            if (cssWork.rosterComplete[channel]) {
                CHANNEL_RECORD(scene, channel, 0x93)->elementIndex = 10;
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_FORWARD;
            }
            makeCursorUnmovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
            ready = 0;
            expected = 0;
            if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS &&
                previous != FIELDING_POSITION_NONE)
            {
                expected++;
                ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 10);
            }
            if (ready == expected) {
                cssWork.swapSourceSelected[channel] = 1;
                makeCursorMovable(channel);
                gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
            }
        }
    } else {
        current = cssWork.lineupCursor[channel];
        previous = cssWork.swapSourceSlot[channel];
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
                previousSlot = i;
            }
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == current) {
                currentSlot = i;
            }
        }
        if (stepIsClear(gameSetUpStep.stepFlags[2][channel])) {
            if (previous != FIELDING_POSITION_NONE) {
                if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS) {
                    ROSTER_RECORD(scene, 0x58, previous, channel)->frame = cursorPositions.roster.rosterCharID[channel][previousSlot]
                                                                                 << 16;
                    ROSTER_RECORD(scene, 0x34, previous, channel)->flags |= UI_FLAG_VISIBLE;
                    ROSTER_RECORD(scene, 0x34, previous, channel)->frame = 10 << 16;
                    ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_FORWARD;
                } else {
                    ROSTER_RECORD(scene, 0x34, previous, channel)->flags &= ~UI_FLAG_VISIBLE;
                }
            }
            if (cursorPositions.roster.rosterCharID[channel][currentSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][currentSlot] != NUM_CHOOSABLE_CHARACTERS) {
                ROSTER_RECORD(scene, 0x58, current, channel)->frame = cursorPositions.roster.rosterCharID[channel][currentSlot] << 16;
                ROSTER_RECORD(scene, 0x34, current, channel)->frame = 10 << 16;
                ROSTER_RECORD(scene, 0x34, current, channel)->playMode = UI_PLAY_STOP;
                ROSTER_RECORD(scene, 0x34, current, channel)->flags |= UI_FLAG_VISIBLE;
            } else {
                ROSTER_RECORD(scene, 0x34, current, channel)->flags &= ~UI_FLAG_VISIBLE;
            }
            if (previous != current && previous != FIELDING_POSITION_NONE) {
                ROSTER_RECORD(scene, 0x46, previous, channel)->frame = 15 << 16;
                ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_BACKWARD;
            }
            if (cssWork.rosterComplete[channel]) {
                CHANNEL_RECORD(scene, channel, 0x93)->elementIndex = 9;
                CHANNEL_RECORD(scene, channel, 0x93)->frame = 10 << 16;
                CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_STOP;
            }
            css_showCharacterStats(scene, channel);
            makeCursorUnmovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
            ready = 0;
            expected = 0;
            if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS &&
                previous != FIELDING_POSITION_NONE && previous != current)
            {
                expected++;
                ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20);
            }
            if (ready == expected) {
                cssWork.swapSourceSelected[channel] = 0;
                cssWork.swapSourceSlot[channel] = FIELDING_POSITION_NONE;
                makeCursorMovable(channel);
                gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
            }
        }
    }
}

static inline E(s8, FIELDING_POSITION) getSwapSourcePosition(s32 channel) {
    return cssWork.swapSourceSlot[channel];
}

// .text:0x0007805C size:0x310 mapped:0x806B70F0
void css_updateLineupEditCancelAnim(MenuScene *scene, s32 channel) {
    s32 ready;
    E(s8, FIELDING_POSITION) previous;
    s32 expected;
    s8 previousSlot;
    s32 i;

    previous = getSwapSourcePosition(channel);
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][i] == previous) {
            previousSlot = i;
        }
    }
    if (stepIsClear(gameSetUpStep.stepFlags[2][channel])) {
        if (previous != cssWork.lineupCursor[channel]) {
            ROSTER_RECORD(scene, 0x46, previous, channel)->playMode = UI_PLAY_BACKWARD;
            if (cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS) {
                ROSTER_RECORD(scene, 0x34, previous, channel)->playMode = UI_PLAY_FORWARD;
            }
        }
        if (cssWork.rosterComplete[channel]) {
            CHANNEL_RECORD(scene, channel, 0x93)->elementIndex = 9;
            CHANNEL_RECORD(scene, channel, 0x93)->frame = 10 << 16;
            CHANNEL_RECORD(scene, channel, 0x93)->playMode = UI_PLAY_STOP;
        }
        makeCursorUnmovable(channel);
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[2][channel] == SET_UP_STEP_PLAYING) {
        ready = 0;
        expected = 0;
        if (cssWork.swapSourceSlot[channel] != cssWork.lineupCursor[channel] && cursorPositions.roster.rosterCharID[channel][previousSlot] != CHAR_ID_NONE &&
            cursorPositions.roster.rosterCharID[channel][previousSlot] != NUM_CHOOSABLE_CHARACTERS)
        {
            expected++;
            ready += isAnimationDone(scene, 0x34 + previous + channel * PLAYERS_PER_TEAM, 20);
        }
        if (ready == expected) {
            cssWork.swapSourceSelected[channel] = 0;
            cssWork.swapSourceSlot[channel] = FIELDING_POSITION_NONE;
            makeCursorMovable(channel);
            gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00078034 size:0x28 mapped:0x806B70C8
void css_startStepWithoutAnim(int unused, int channel) {
    if (stepIsClear(gameSetUpStep.stepFlags[2][channel])) {
        gameSetUpStep.stepFlags[2][channel] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x000776A0 size:0x994 mapped:0x806B6734
void css_updateRosterClearAndZMenu(MenuScene *scene, s32 controller) {
    s32 port = gameSetUpStep.portCaptainSlot[controller];
    u16 buttons = Static_Stats_Tables.controllerInputs[controller].newInput;
    E(u8, FIELDING_POSITION) captainPosition;
    s32 ready;
    s32 i;

    if (gameSetUpStep.screen == 2 && cssWork.zMenuOpen[port] == 0) {
        if (cssWork.onCharacterGrid[port] == 0) {
            if (cssWork.lineupCursorPrev[port] != cssWork.lineupCursor[port]) {
                css_showCharacterStats(scene, port);
            }
        } else if (cssWork.gridCursorPrev[port] != menuCursors[port + MENU_CURSOR_GRID]) {
            css_showCharacterStats(scene, port);
        }
    }
    if ((buttons & INPUT_BUTTON_Y) && menuControlVariables->currentScreen == MENU_SCREEN_CHARACTER_SELECT && cssWork.rosterClearPending[port] != 0 &&
        g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && cssWork.rosterClearAnimating[port] == 0)
    {
        if (gameSetUpStep.preventCursorMovement[port]) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[2][port] = SET_UP_STEP_DONE;
        } else {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
                gameSetUpStep.currentCharacterSelectProcess[port] = 0;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        }
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (Static_Stats_Tables.captainSelectedID[port] == cursorPositions.roster.rosterCharID[port][i]) {
                captainPosition = cursorPositions.roster.positionSwapMapping[port][i];
                break;
            }
        }
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (i != (s8)captainPosition) {
                ROSTER_RECORD(scene, 0x34, i, port)->playMode = UI_PLAY_BACKWARD;
            }
        }
        ROSTER_RECORD(scene, 0x34, (s8)captainPosition, port)->playMode = UI_PLAY_FORWARD;
        teamSelectionSetChemStars(scene, port);
        CHANNEL_RECORD(scene, port, 0x91)->playMode = UI_PLAY_FORWARD;
        if (cssWork.lineupCursorPrev[port] == CSS_LINEUP_CURSOR_DONE) {
            CHANNEL_RECORD(scene, port, 0x93)->playMode = UI_PLAY_BACKWARD;
            CHANNEL_RECORD(scene, controller, 0x95)->frame = 10 << 16;
            CHANNEL_RECORD(scene, port, 0x95)->playMode = UI_PLAY_BACKWARD;
        } else if (cssWork.lineupCursorPrev[port] == CSS_LINEUP_CURSOR_RANDOM) {
            CHANNEL_RECORD(scene, port, 0x93)->playMode = UI_PLAY_BACKWARD;
        } else {
            s32 previous = cssWork.lineupCursorPrev[port];

            ROSTER_RECORD(scene, 0x46, previous, port)->frame = 15 << 16;
            ROSTER_RECORD(scene, 0x46, previous, port)->playMode = UI_PLAY_BACKWARD;
            CHANNEL_RECORD(scene, port, 0x93)->playMode = UI_PLAY_BACKWARD;
        }
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            CHANNEL_RECORD(scene, port, 0x97)->flags &= ~UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, port, 0xAC)->flags &= ~UI_FLAG_VISIBLE;
            ROSTER_RECORD(scene, 0x22, i, port)->flags &= ~UI_FLAG_VISIBLE;
        }
        cssWork.rosterClearAnimating[port] = 1;
    }
    if (gameSetUpStep.screen == 2 && cssWork.zMenuOpen[port] == 0 && cssWork.variantChanged[port] != 0) {
        s32 position = cssWork.lineupCursor[port];

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (*(s8 *)&cursorPositions.roster.positionSwapMapping[port][i] == position) {
                break;
            }
        }
        ROSTER_RECORD(scene, 0x58, position, port)->frame = cursorPositions.roster.rosterCharID[port][i] << 16;
        css_showCharacterStats(scene, port);
        cssWork.variantChanged[port] = 0;
    }
    if (cssWork.rosterClearAnimating[port]) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (Static_Stats_Tables.captainSelectedID[port] == cursorPositions.roster.rosterCharID[port][i]) {
                captainPosition = cursorPositions.roster.positionSwapMapping[port][i];
                break;
            }
        }
        if (isAnimationDone(scene, 0x34 + (s8)captainPosition + port * PLAYERS_PER_TEAM, 20) == TRUE) {
            cssWork.rosterClearAnimating[port] = 0;
            cssWork.rosterClearPending[port] = 0;
        }
    }
    if (cssWork.zMenuActive[port]) {
        if (cssWork.zMenuOpen[port]) {
            switch (cssWork.zMenuPage[port]) {
            case Z_MENU_PAGE_MAIN:
                css_updateZMenuMainPage(scene, port);
                break;
            case Z_MENU_PAGE_STAR_MOVES:
                css_updateZMenuStarMovesPage(scene, port);
                break;
            }
        } else {
            if (cssWork.zMenuPage[port] == 0) {
                if ((CHANNEL_RECORD(scene, port, 0xB4)->frame >> 16) > 5) {
                    CHANNEL_RECORD(scene, port, 0xB4)->frame = 5 << 16;
                }
                CHANNEL_RECORD(scene, port, 0xB4)->playMode = UI_PLAY_BACKWARD;
                CHANNEL_RECORD(scene, port, 0xB6)->playMode = UI_PLAY_BACKWARD;
                CHANNEL_RECORD(scene, port, 0xC6)->playMode = UI_PLAY_BACKWARD;
                ready = isAnimationDone(scene, port + 0xB4, 0);
                ready += isAnimationDone(scene, port + 0xB6, 0);
                ready += isAnimationDone(scene, port + 0xC6, 0);
                if (ready == 3) {
                    cssWork.zMenuActive[port] = 0;
                }
            } else {
                if ((CHANNEL_RECORD(scene, port, 0xB4)->frame >> 16) > 5) {
                    CHANNEL_RECORD(scene, port, 0xB4)->frame = 5 << 16;
                }
                CHANNEL_RECORD(scene, port, 0xB4)->playMode = UI_PLAY_BACKWARD;
                CHANNEL_RECORD(scene, port, 0xE2)->playMode = UI_PLAY_BACKWARD;
                if (isAnimationDone(scene, port + 0xE2, 0) == TRUE) {
                    cssWork.zMenuActive[port] = 0;
                }
            }
            cssWork.zMenuPageDrawn[port] = 0;
        }
    }
}

// .text:0x00076DF0 size:0x8B0 mapped:0x806B5E84
void css_updateZMenuMainPage(MenuScene *scene, u8 channel) {
    E(s32, CHAR_ID) character;
    s32 j;
    u32 characterFrame;
    u8 pushPull;
    u8 highLow;
    u32 abilities;
    u8 stance;

    if (cssWork.zMenuPageDrawn[channel] == 0) {
        if (menuControlVariables->currentScreen == MENU_SCREEN_CAPTAIN_SELECT) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                character = mapCaptainCursorPositionToCharID[menuCursors[(s32)channel + MENU_CURSOR_CAPTAIN]];
            } else {
                character = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] * 6 + menuCursors[(s32)channel + MENU_CURSOR_CAPTAIN]];
            }
        } else {
            if (cssWork.onCharacterGrid[channel] == 0) {
                s32 current = cssWork.lineupCursor[channel];

                for (j = 0; j < PLAYERS_PER_TEAM; j++) {
                    if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][j] == current) {
                        break;
                    }
                }
                character = cursorPositions.roster.rosterCharID[channel][j];
            } else {
                character = menuCursors[(s32)channel + MENU_CURSOR_GRID];
                if (character == CHAR_ID_NONE) {
                    cssWork.zMenuPageDrawn[channel] = 0;
                    return;
                }
            }
            cssWork.zMenuCharID[channel] = character;
        }
        characterFrame = character << 16;
        abilities = Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.FieldingStats;
        pushPull = Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.HitTrajectoryPushPull;
        highLow = Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.HitTrajectoryHighLow;
        stance = Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.BattingStance;
        CHANNEL_RECORD(scene, channel, 0xB4)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xCA)->frame = characterFrame;
        CHANNEL_RECORD(scene, channel, 0xCC)->frame = fn_80064918(character) << 16;
        CHANNEL_RECORD(scene, channel, 0xC6)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xDE)->frame = characterFrame;
        css_setFieldingAbilityIcons(scene, channel, abilities);
        CHANNEL_RECORD(scene, channel, 0xD2)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xD4)->frame = 1 << 16;
        CHANNEL_RECORD(scene, channel, 0xD6)->frame = 2 << 16;
        CHANNEL_RECORD(scene, channel, 0xD8)->frame = 3 << 16;
        CHANNEL_RECORD(scene, channel, 0xDA)->frame = 4 << 16;
        CHANNEL_RECORD(scene, channel, 0xDC)->frame = 5 << 16;
        CHANNEL_RECORD(scene, channel, 0xBA)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xBC)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xBE)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xC0)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xC2)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xC4)->frame = 0;
        switch (pushPull) {
        case 0:
            CHANNEL_RECORD(scene, channel, 0xBA)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0xBC)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0xBE)->playMode = UI_PLAY_STOP;
            break;
        case 1:
            if (stance == 0) {
                CHANNEL_RECORD(scene, channel, 0xBA)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xBC)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0xBE)->playMode = UI_PLAY_STOP;
            } else {
                CHANNEL_RECORD(scene, channel, 0xBA)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xBC)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xBE)->playMode = UI_PLAY_FORWARD;
            }
            break;
        case 2:
            if (stance == 0) {
                CHANNEL_RECORD(scene, channel, 0xBA)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xBC)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xBE)->playMode = UI_PLAY_FORWARD;
            } else {
                CHANNEL_RECORD(scene, channel, 0xBA)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, channel, 0xBC)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, channel, 0xBE)->playMode = UI_PLAY_STOP;
            }
            break;
        }
        switch (highLow) {
        case 0:
            CHANNEL_RECORD(scene, channel, 0xC0)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0xC2)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0xC4)->playMode = UI_PLAY_STOP;
            break;
        case 1:
            CHANNEL_RECORD(scene, channel, 0xC0)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0xC2)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, channel, 0xC4)->playMode = UI_PLAY_STOP;
            break;
        case 2:
            CHANNEL_RECORD(scene, channel, 0xC0)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0xC2)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, channel, 0xC4)->playMode = UI_PLAY_FORWARD;
            break;
        }
        CHANNEL_RECORD(scene, channel, 0xE0)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xE0)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xB6)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xC6)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xC6)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xEA)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xEA)->playMode = UI_PLAY_STOP;
        CHANNEL_RECORD(scene, channel, 0xE2)->playMode = UI_PLAY_BACKWARD;
        cssWork.zMenuPageDrawn[channel] = 1;
    }
    if (menuControlVariables->currentScreen == MENU_SCREEN_CHARACTER_SELECT && cssWork.onCharacterGrid[channel] != 0 &&
        cssWork.zMenuCharID[channel] != menuCursors[(s32)channel + MENU_CURSOR_GRID])
    {
        css_showCharacterStats(scene, channel);
        cssWork.zMenuPageDrawn[channel] = 0;
    }
}

// .text:0x00076874 size:0x57C mapped:0x806B5908
void css_updateZMenuStarMovesPage(MenuScene *scene, u8 channel) {
    E(s32, CHAR_ID) character;
    s32 j;
    s32 star;
    E(u32, CAPTAIN_STAR_TYPE) starType;
    int swing;
    int pitch;
    s32 starIndex;
    s32 swingId;
    s32 pitchId;

    if (cssWork.zMenuPageDrawn[channel] == 0) {
        CHANNEL_RECORD(scene, channel, 0xE0)->flags &= ~UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xE0)->playMode = UI_PLAY_STOP;
        CHANNEL_RECORD(scene, channel, 0xB6)->playMode = UI_PLAY_BACKWARD;
        CHANNEL_RECORD(scene, channel, 0xC6)->playMode = UI_PLAY_BACKWARD;
        if (menuControlVariables->currentScreen == MENU_SCREEN_CAPTAIN_SELECT) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                character = mapCaptainCursorPositionToCharID[menuCursors[channel + MENU_CURSOR_CAPTAIN]];
            } else {
                character = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] * 6 + menuCursors[channel + MENU_CURSOR_CAPTAIN]];
            }
        } else if (cssWork.onCharacterGrid[channel] == 0) {
            s32 current = cssWork.lineupCursor[channel];

            for (j = 0; j < PLAYERS_PER_TEAM; j++) {
                if (*(s8 *)&cursorPositions.roster.positionSwapMapping[channel][j] == current) {
                    break;
                }
            }
            character = cursorPositions.roster.rosterCharID[channel][j];
        } else {
            character = menuCursors[channel + MENU_CURSOR_GRID];
            if (character == CHAR_ID_NONE) {
                cssWork.zMenuPageDrawn[channel] = 0;
                return;
            }
        }
        cssWork.zMenuCharID[channel] = character;
        starType = Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.CaptainStarHitPitch;
        if (starType == CAPTAIN_STAR_TYPE_NONE) {
            swing = regularStarIconIndex(Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.NonCaptainStarSwing);
            pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.NonCaptainStarPitch);
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            swing = (starType - 1) & 0xFF;
            pitch = swing;
        } else {
            star = starType - 1;
            starIndex = translateStarPitchHitIndex(star);
            if ((s8)starIndex != -1 && ((s8 *)&g_Challenge)[0x15F1 + (s8)starIndex] == 0 && menuControlVariables->currentScreen == MENU_SCREEN_CAPTAIN_SELECT) {
                swing = regularStarIconIndex(Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.NonCaptainStarSwing);
                pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.NonCaptainStarPitch);
            } else if ((s8)starIndex != -1 && g_Challenge._43C2[(s8)starIndex] == 0 && menuControlVariables->currentScreen == MENU_SCREEN_CHARACTER_SELECT) {
                swing = regularStarIconIndex(Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.NonCaptainStarSwing);
                pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[(s8)(character / PLAYERS_PER_TEAM)][(s8)(character % PLAYERS_PER_TEAM)].stats.NonCaptainStarPitch);
            } else {
                swing = star & 0xFF;
                pitch = (starType - 1) & 0xFF;
            }
        }
        swingId = translateStarSwing(swing);
        pitchId = translateStarPitch(pitch);
        CHANNEL_RECORD(scene, channel, 0xE6)->elementIndex = swingId;
        CHANNEL_RECORD(scene, channel, 0xE6)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xE6)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xE8)->elementIndex = pitchId;
        CHANNEL_RECORD(scene, channel, 0xE8)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xE8)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xEA)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xEA)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, channel, 0xE2)->playMode = UI_PLAY_FORWARD;
        cssWork.zMenuPageDrawn[channel] = 1;
    }
    if (menuControlVariables->currentScreen == MENU_SCREEN_CHARACTER_SELECT && cssWork.onCharacterGrid[channel] != 0 &&
        cssWork.zMenuCharID[channel] != menuCursors[(s32)channel + MENU_CURSOR_GRID])
    {
        css_showCharacterStats(scene, channel);
        cssWork.zMenuPageDrawn[channel] = 0;
    }
}
