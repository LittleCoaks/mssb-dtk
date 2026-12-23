#include "menus/captain_select/teamselect.h"
#include "main/frontend/game_set_up_step.h"
#include "main/challenge/unlocks.h"
#include "menus/system/yd_step.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/mb_subfunc.h"
#include "Dolphin/os.h"
#include "menus/captain_select/captain_model_load.h"
#include "main/frontend/process_code_update.h"
#include "main/ui/scene_transition.h"
#include "main/sound/sound_setup.h"
#include "main/ui/spani_default.h"
#include "main/sound/menu_music.h"
#include "main/frontend/process_code.h"
#include "main/frontend/character_select.h"
#include "menus/system/menu_screen.h"
#include "menus/character_select/menu_cursors.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_teamselect
#include "header_rep_data.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "game/math/vec_math.h"
#include "main/frontend/game_settings_types.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "main/team_management/team_state.h"
#include "main/system/memory_stack.h"
#include "main/sound/menu_sound.h"
#include "menus/captain_select/captain_select.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "menus/character_select/css_work.h"
#include "menus/captain_select/captain_state.h"
#include "main/file/character_files.h"
#include "main/system/main.h"
#include "main/team_management/team_management.h"
#include "menus/captain_select/captain_select_overlay.h"
#include "menus/stadium_select/stadium_select.h"
#include "menus/main_menu/main_menu.h"
#include "menus/character_select/team_select_ui.h"
#include "menus/system/model_state_reset.h"
#include "static/menu_control.h"

#define HUGE_ANIM_OBJECT_T CharacterModel
#define HUGE_ANIM_RECORD_T HandItemSet
#include "HugeAnimStruct.h"
#include "main/file/assets.h"
#include "menus/system/menu_work_buffer.h"

CapSelectState capSelectState;
CaptainLoadFlags captainLoadFlags;
/* After the two commons above, so that its copies come first in the symbol
 * table (reverse definition order) and captainLoadFlags keeps its own size. */
#include "menus/character_select/css_globals.h"
#include "main/mcard/mcard_message_box.h"
#include "menus/challenge/challenge_work.h"
#include "menus/system/menu_utils.h"
#include "menus/captain_select/debug_unlocks.h"
#include "Dolphin/pad.h"
#if VERSION >= VERSION_EU
static u8 lbl_2_bss_E68[0x3B8];
static s32 debugFlagRow; // the selected row of the debug menu's stadium page
#endif
static u8 lbl_2_bss_AE4[EU_VALUE(0x380, 0x73C)];
static u16 captainSelectFrameCounter;

DebugMenuText debugMenuText_teamSelect = {
    { "BAT FIRST", "BAT LAST" },
    "FL",
    "PC",
    { "RR", "RL", "LR", "LL" },
    { "OFF", "ON" },
    { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" },
    { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" },
    { 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F, 0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F },
    { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 },
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 },
};

/* Unreferenced; the same 0x28 bytes follow the debug table in stadium_select.c. */
u8 lbl_2_data_188C[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

/* Unreferenced copy of the 16 common menu texture files (MenuCommonTexFiles_* in docs/file_descriptor_tables.md). */
MatchFileDescriptor MenuCommonTexFiles_teamSelect[16] = {
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
    { ASSET_TEX_HELP_TEXT_PAGES },
    { ASSET_TEX_OPTIONS_SCREEN_TEXT },
    { ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS },
    { ASSET_TEX_TEAM_NAME_LOGOS_MARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_LUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_PEACH },
    { ASSET_TEX_TEAM_NAME_LOGOS_DAISY },
    { ASSET_TEX_TEAM_NAME_LOGOS_YOSHI },
    { ASSET_TEX_TEAM_NAME_LOGOS_BIRDO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR },
};


typedef enum DebugUnlockPage {
    DEBUG_UNLOCK_ROOT,
    DEBUG_UNLOCK_CHARACTERS,
    DEBUG_UNLOCK_STARS,
    DEBUG_UNLOCK_STADIUMS,
    DEBUG_UNLOCK_DIFFICULTIES,
    DEBUG_UNLOCK_PAGE_COUNT,
} DebugUnlockPage;

enum {
    DEBUG_CHARACTER_COUNT = sizeof(g_d_GameSettings.characterUnlocked),
    DEBUG_STADIUM_COUNT = 6,
    DEBUG_DIFFICULTY_COUNT = 4,
};

#if VERSION >= VERSION_EU
// The stadium page has two rows: Bowser's Castle, then Bowser for Challenge mode.
enum {
    DEBUG_FLAG_BOWSERS_CASTLE,
    DEBUG_FLAG_CHALLENGE_BOWSER,
    DEBUG_FLAG_COUNT,
};
#endif

// .text:0x00014220 size:0x354 mapped:0x806532B4
void debugUnlocks_update(controllerInputStruct *input) {
    switch (capSelectState.debugUnlockPage) {
    case DEBUG_UNLOCK_ROOT:
        debugUnlocks_updateRootPage(input);
        break;
    case DEBUG_UNLOCK_CHARACTERS:
        debugUnlocks_updateCharacterPage(input);
        break;
    case DEBUG_UNLOCK_STARS:
        debugUnlocks_updateStarPage(input);
        break;
    case DEBUG_UNLOCK_STADIUMS:
        debugUnlocks_updateStadiumPage(input);
        break;
    case DEBUG_UNLOCK_DIFFICULTIES:
        debugUnlocks_updateDifficultyPage(input);
        break;
    }
}

// .text:0x00014164 size:0xBC mapped:0x806531F8
void debugUnlocks_updateRootPage(controllerInputStruct *input) {
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugUnlockCursor--;
        if (capSelectState.debugUnlockCursor == DEBUG_UNLOCK_ROOT) {
            capSelectState.debugUnlockCursor = DEBUG_UNLOCK_DIFFICULTIES;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugUnlockCursor++;
        if (capSelectState.debugUnlockCursor == DEBUG_UNLOCK_PAGE_COUNT) {
            capSelectState.debugUnlockCursor = DEBUG_UNLOCK_CHARACTERS;
        }
    } else if (input->newInput & PAD_BUTTON_A) {
        capSelectState.debugUnlockPage = capSelectState.debugUnlockCursor;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockCharacter = 0;
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
        capSelectState.debugUnlockCursor = DEBUG_UNLOCK_CHARACTERS;
        capSelectState.debugUnlockMenu = 0;
    }
}

// .text:0x0001406C size:0xF8 mapped:0x80653100
void debugUnlocks_updateCharacterPage(controllerInputStruct *input) {
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugUnlockCharacter--;
        if (capSelectState.debugUnlockCharacter < 0) {
            capSelectState.debugUnlockCharacter = DEBUG_CHARACTER_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugUnlockCharacter++;
        if (capSelectState.debugUnlockCharacter == DEBUG_CHARACTER_COUNT) {
            capSelectState.debugUnlockCharacter = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        g_d_GameSettings.characterUnlocked[capSelectState.debugUnlockCharacter] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        g_d_GameSettings.characterUnlocked[capSelectState.debugUnlockCharacter] ^= 1;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
}

// .text:0x00013D70 size:0x2FC mapped:0x80652E04
void debugUnlocks_updateStarPage(controllerInputStruct *input) {
    s32 i;

    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugStarCharacter--;
        if (capSelectState.debugStarCharacter < 0) {
            capSelectState.debugStarCharacter = CHAR_ID_MAX;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugStarCharacter++;
        if (capSelectState.debugStarCharacter == NUM_CHOOSABLE_CHARACTERS) {
            capSelectState.debugStarCharacter = CHAR_ID_MIN;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        superstarUnlocked[capSelectState.debugStarCharacter] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        superstarUnlocked[capSelectState.debugStarCharacter] ^= 1;
    } else if (input->newInput & PAD_BUTTON_Y) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            superstarUnlocked[i] = TRUE;
        }
    } else if (input->newInput & PAD_BUTTON_X) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            superstarUnlocked[i] = FALSE;
        }
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
}

// .text:0x00013CA0 size:0xD0 mapped:0x80652D34
void debugUnlocks_updateStadiumPage(controllerInputStruct *input) {
#if VERSION >= VERSION_EU
    if (input->processedInput & PAD_BUTTON_UP) {
        debugFlagRow--;
        if (debugFlagRow < 0) {
            debugFlagRow = DEBUG_FLAG_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        debugFlagRow++;
        if (debugFlagRow > DEBUG_FLAG_COUNT - 1) {
            debugFlagRow = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT || input->processedInput & PAD_BUTTON_RIGHT) {
        if (debugFlagRow != DEBUG_FLAG_BOWSERS_CASTLE) {
            superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] ^= 1;
        } else {
            superstarUnlocked[UNLOCK_BOWSERS_CASTLE] ^= 1;
        }
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
#else
    /* All six stadium rows toggle the one Bowser's Castle flag. */
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugStadium--;
        if (capSelectState.debugStadium < 0) {
            capSelectState.debugStadium = DEBUG_STADIUM_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugStadium++;
        if (capSelectState.debugStadium == DEBUG_STADIUM_COUNT) {
            capSelectState.debugStadium = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        superstarUnlocked[UNLOCK_BOWSERS_CASTLE] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        superstarUnlocked[UNLOCK_BOWSERS_CASTLE] ^= 1;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
#endif
}

// .text:0x00013BA4 size:0xFC mapped:0x80652C38
void debugUnlocks_updateDifficultyPage(controllerInputStruct *input) {
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugDifficulty--;
        if (capSelectState.debugDifficulty < 0) {
            capSelectState.debugDifficulty = DEBUG_DIFFICULTY_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugDifficulty++;
        if (capSelectState.debugDifficulty == DEBUG_DIFFICULTY_COUNT) {
            capSelectState.debugDifficulty = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        superstarUnlocked[UNLOCK_CHALLENGE_DIFFICULTY_CLEARED + capSelectState.debugDifficulty] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        superstarUnlocked[UNLOCK_CHALLENGE_DIFFICULTY_CLEARED + capSelectState.debugDifficulty] ^= 1;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugDifficulty = 0;
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
}

void captainSelectScreen_manager(void) {
    s32 team;
    s32 player;
    s32 transition;

    switch (menuControlVariables->currentState) {
    case CAPTAIN_SELECT_STATE_INIT:
        if (menuControlVariables->previousScreen == MENU_SCREEN_STADIUM_SELECT &&
            g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }
        captainSelect_initState();
        menuControlVariables->currentState++;
    case CAPTAIN_SELECT_STATE_START_SCREEN:
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_INPUT;
        captainSelect_initScreen();
        captainSelect_startScreenTasks();
        if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU ||
            (menuControlVariables->previousScreen == MENU_SCREEN_STADIUM_SELECT && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE)) {
            onlySetPort1ToActiveOnInitialCapSSLoad();
        }
#if VERSION >= VERSION_JP // the demos don't fade in
        changeScene(SCENE_TRANSITION_FADE_IN, MENU_SCENE_DURATION);
#endif
        break;
    case CAPTAIN_SELECT_STATE_INPUT:
        captainSelect_updateCursors();
        checkForNewPlayer();
#if VERSION >= VERSION_JP // the demos check this in captainSelect_updateCursors
        captainSelect_checkCaptainsLocked();
#endif
        break;
    case CAPTAIN_SELECT_STATE_CAPTAINS_LOCKED:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (capSelectState.modelAnimSettled[0] == 0 || capSelectState.modelAnimSettled[1] == 0 ||
                gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
                break;
            }
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_DONE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_DONE);
        } else {
            if (capSelectState.modelAnimSettled[0] == 0) {
                break;
            }
            captainLoadFlags.leaving = TRUE;
            stadiumSelectFlags[STADIUM_SELECT_REMOVE_CAPTAIN_OVERLAY] = 1;
            Static_Stats_Tables.removeTeamPanels = 1;
#if VERSION >= VERSION_JP // the demos don't fade out
            changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
#endif
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_LEAVE_WAIT;
        break;
    case CAPTAIN_SELECT_STATE_LEAVE_WAIT:
        if (captainLoadFlags.loading != 0) {
            break;
        }
        if (g_TeamManagement.loadMatchRelInd != 0) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                transition = challengeCaptainGrid_close(0);
            } else {
                transition = captainGrid_close(0);
            }
            if (transition == 0) {
                break;
            }
        } else {
#if VERSION >= VERSION_JP // the demos close the exhibition grid in Challenge mode too, with exit 1
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                transition = challengeCaptainGrid_close(1);
            } else {
                transition = captainGrid_close(2);
            }
#else
            transition = captainGrid_close(1);
#endif
            if (transition == 0) {
                break;
            }
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_LEAVE;
    case CAPTAIN_SELECT_STATE_LEAVE:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && noActiveProcessInd() == 0) {
            break;
        }
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            break;
        }
        if (g_TeamManagement.loadMatchRelInd != 0) {
            clearModelState();
            Static_Stats_Tables._48AD = 1;
            gameSetUpStep.screen = SET_UP_SCREEN_NONE;
            memset(gameSetUpStep.stepFlags[0], 0, sizeof(gameSetUpStep.stepFlags[0]));
            Static_Stats_Tables.captainModelSource = 3;
            stopMenuMusic();
            popAllButCommonSoundGroup();
            unregisterUIContainer(MENU_UI_TAG_TEAM_LOGOS);
            unregisterUIContainer(MENU_UI_TAG_OPTIONS_TEXT);
            unregisterUIContainer(MENU_UI_TAG_HELP_TEXT);
            unregisterUIContainer(MENU_UI_TAG_COMMON_TEXTURES);
            Static_Stats_Tables.removeMenuBackground = 1;
            Static_Stats_Tables.removeTeamPanels = 1;
            menuNumber.removeNow = 1;
            g_TeamManagement.loadMatchRelInd = 0;
            changeScreenVariables(MENU_SCREEN_EXIT);
        } else {
            Static_Stats_Tables._48AD = 1;
            gameSetUpStep.screen = SET_UP_SCREEN_NONE;
            memset(gameSetUpStep.stepFlags[0], 0, sizeof(gameSetUpStep.stepFlags[0]));
            Static_Stats_Tables.captainModelSource = 3;
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                Static_Stats_Tables.sceneAlive = 0;
                setMemoryStackLo(Static_Stats_Tables.captainSelectStackLo);
                clearModelState();
                for (team = 0; team < TEAMS_PER_GAME; team++) {
                    for (player = 0; player < PLAYERS_PER_TEAM; player++) {
                        if (player == 0) {
                            cursorPositions.roster.rosterCharID[team][player] = Static_Stats_Tables.captainSelectedID[team];
                        } else {
                            cursorPositions.roster.rosterCharID[team][player] = CHAR_ID_NONE;
                        }
                    }
                }
                fn_80021AC0(0, 0);
                fn_80021AC0(1, 0);
                setPortOfEachPlayer();
#if VERSION >= VERSION_JP // the demos fill the teams at random and skip the character select screen
                changeScreenVariables(MENU_SCREEN_CHARACTER_SELECT);
#else
                randomizeMatchSetup(MENU_SCREEN_CHARACTER_SELECT, FALSE, FALSE);
                Static_Stats_Tables.removeTeamPanels = 1;
                changeScreenVariables(MENU_SCREEN_STADIUM_SELECT);
#endif
            } else {
                Static_Stats_Tables.removeMenuBackground = 1;
                setPortOfEachPlayer();
                if (hugeAnimStruct.poolObjects[0].charId != Static_Stats_Tables.captainSelectedID[0]) {
                    capSelectState.modelLoadRequested[0] = 1;
                }
                copyTeam0RosterToInMemRoster();
                changeScene(SCENE_TRANSITION_RANDOM_OUT, MENU_SCENE_DURATION);
                menuNumber.removeNow = 1;
                Static_Stats_Tables.removeTeamPanelsAtOnce = 1;
                Static_Stats_Tables.removeMenuBackground = 1;
                setMemoryStackLo(Static_Stats_Tables.captainSelectStackLo);
                clearModelState();
                stopMenuMusic();
                freeUIContainer(MENU_UI_TAG_TEAM_LOGOS);
                freeUIContainer(MENU_UI_TAG_OPTIONS_TEXT);
                freeUIContainer(MENU_UI_TAG_HELP_TEXT);
                freeUIContainer(MENU_UI_TAG_COMMON_TEXTURES);
                setMemoryStackRange((s32)Static_Stats_Tables.menuStackLo, (s32)Static_Stats_Tables.menuStackHi);
                popAllButCommonSoundGroup();
                freeMemoryBlock(audioFileDescriptors.files[0x25]);
                g_MenuControl.sceneMode = CHALLENGE_SCENE_NEW;
                g_MenuControl.sceneState = 0;
                changeScreenVariables(MENU_SCREEN_CHALLENGE);
            }
        }
        break;
    case CAPTAIN_SELECT_STATE_CANCEL_WAIT:
        if (captainLoadFlags.loading != 0) {
            break;
        }
        capSelectState.modelAnimSettled[0] = 1;
        capSelectState.modelAnimSettled[1] = 1;
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            break;
        }
#if VERSION < VERSION_JP // the demos print to the debug console before and after the grid closes
        OSReport("mMb_CharListEndPreWait .... start!! %d \n", g_d_GameSettings.GameModeSelected);
#endif
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            transition = challengeCaptainGrid_close(0);
        } else {
            transition = captainGrid_close(0);
        }
        if (transition == 0) {
            break;
        }
#if VERSION < VERSION_JP // the demos print to the debug console
        OSReport("mMb_CharListEndPreWait .... end!!  %d \n", g_d_GameSettings.GameModeSelected);
#endif
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_CANCEL;
    case CAPTAIN_SELECT_STATE_CANCEL:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (cardCheck.cardDeclined != 0) {
                menuNumber.removeNow = 1;
            }
            stadiumSelectFlags[STADIUM_SELECT_REMOVE_CAPTAIN_OVERLAY] = 1;
            Static_Stats_Tables.removeTeamPanels = 1;
            setMemoryStackLo(Static_Stats_Tables.captainSelectStackLo);
            changeScreenVariables(MENU_SCREEN_STADIUM_SELECT);
        } else {
            menuNumber.removeNow = 1;
            fn_80021AC4();
            captainSelect_resetForMainMenu();
            changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        }
        break;
    case CAPTAIN_SELECT_STATE_MESSAGE_OPEN:
        insertSceneTask(messageBox_init, 0x3000);
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_MESSAGE;
        break;
    case CAPTAIN_SELECT_STATE_MESSAGE:
        switch (messageBox_handleInput(Static_Stats_Tables.controllerInputs[Static_Stats_Tables.playerNumberByPort[mbSubfuncWork.startMatchConfirmPort]].newInput)) {
        case MESSAGE_BOX_INPUT_NONE:
            break;
        case MESSAGE_BOX_INPUT_PICK_FIRST:
            messageBox_close();
            break;
        case MESSAGE_BOX_INPUT_CLOSED_FIRST:
            setPortOfEachPlayer();
            capSelectState.modelAnimSettled[0] = 1;
            capSelectState.modelAnimSettled[1] = 1;
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_DONE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_DONE);
            captainLoadFlags.leaving = TRUE;
            mbSubfuncWork.startMatchConfirmPort = 0;
            capSelectState.modelAnimSettled[1] = 1;
            capSelectState.modelAnimSettled[0] = 1;
            changeScene(SCENE_TRANSITION_TO_MATCH, MENU_SCENE_DURATION);
            menuControlVariables->currentState = CAPTAIN_SELECT_STATE_LEAVE_WAIT;
            break;
        case MESSAGE_BOX_INPUT_PICK_SECOND:
            messageBox_close();
            break;
        case MESSAGE_BOX_INPUT_CLOSED_SECOND:
            mbSubfuncWork.startMatchConfirmPort = 0;
            menuControlVariables->currentState = CAPTAIN_SELECT_STATE_INPUT;
            g_TeamManagement.loadMatchRelInd = 0;
            break;
        }
        break;
    }
}

void captainSelect_initScreen(void) {
    if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU) {
        menuCursors.captain[0] = 0;
#if VERSION >= VERSION_JP // the demos start the second cursor on Wario
        menuCursors.captain[1] = 1;
#else
        {
            s32 i;
            for (i = 0; i < NUM_CAPTAINS; i++) {
                if (mapCaptainCursorPositionToCharID[i] == CHAR_ID_WARIO) {
                    menuCursors.captain[1] = i;
                }
            }
        }
#endif
    }
    Static_Stats_Tables._48AD = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
        capSelectState.modelSlotCount = 1;
    } else {
        capSelectState.modelSlotCount = 2;
    }
    gameSetUpStep.screen = SET_UP_SCREEN_CAPTAIN_SELECT;
    Static_Stats_Tables.captainModelSource = 0;
    captainSelect_saveMemoryStackRange();
    captainSelectLoadScreen();
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        captainSelect_loadChallengeCaptainRoster();
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        challengeCaptainGrid_initValues(Static_Stats_Tables.playerNumberByPort[0], 0, superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]);
        challengeCaptainGrid_setCursor(0, menuCursors.captain[0]);
    }
    Static_Stats_Tables.screenVisited[1] = 1;
}

void captainSelect_countFrames(void) {
    s32 count;
    s32 cursor;
    s32 i;

    if (capSelectState.debugCameraMenu != 0) {
        return;
    }
    if (capSelectState._20 == 1 || g_MatchInfo.player2Ind2 == 0) {
        if (captainSelectFrameCounter == 60000) {
            captainSelectFrameCounter = 0;
        }
        captainSelectFrameCounter++;
    }
    count = NUM_CAPTAINS;
    cursor = 4;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        count = CHALLENGE_CAPTAIN_COUNT;
    }
    for (i = 0; i < (u8)count; i++) {
        cursor++;
        if (cursor == 21) {
            cursor = 5;
        }
    }
}

void captainSelect_updateCursors(void) {
    s32 previous[2];
    s32 slot;

    previous[0] = menuCursors.captain[0];
    previous[1] = menuCursors.captain[1];
    captainSelect_handleInputs(0);
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
        captainSelect_handleInputs(1);
    }
#if VERSION < VERSION_JP // the later releases have captainSelect_checkCaptainsLocked for this
    if (capSelectState.captainLocked[0] != 0 && capSelectState.captainLocked[1] != 0) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            captainLoadFlags.leaving = TRUE;
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_CAPTAINS_LOCKED;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            capSelectState.captainLocked[1] = 0;
        }
    }
#endif
    for (slot = 0; slot < TEAMS_PER_GAME; slot++) {
        while (captainSelect_requestModelLoadWhenCursorRests(menuCursors.captain[slot], previous[slot], slot, 1) == 0 &&
               capSelectState.captainLocked[slot] != 0) {
            previous[slot] = menuCursors.captain[slot];
        }
    }
}

#if VERSION >= VERSION_JP // the demos play the captain's voice as soon as he is chosen
void captainSelect_checkCaptainsLocked(void) {
    if (capSelectState.playCaptainVoice[0] != 0) {
        capSelectState.playCaptainVoice[0] = 0;
        playPlayerSelectedSound(Static_Stats_Tables.captainSelectedID[0]);
    }
    if (capSelectState.playCaptainVoice[1] != 0) {
        capSelectState.playCaptainVoice[1] = 0;
        playPlayerSelectedSound(Static_Stats_Tables.captainSelectedID[1]);
    }
    if (capSelectState.captainLocked[0] != 0 && capSelectState.captainLocked[1] != 0) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            captainLoadFlags.leaving = TRUE;
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_CAPTAINS_LOCKED;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            capSelectState.captainLocked[1] = 0;
            capSelectState.playCaptainVoice[1] = 0;
        }
    }
}
#endif

void captainSelect_resetModelLoadState(void) {
    memset(&capSelectState.modelLoadRequested[0], 0, capSelectState.modelSlotCount);
    memset(&capSelectState.modelLoadDelay[0], 0, capSelectState.modelSlotCount);
    memset(&capSelectState._23[0], -1, 2);
    capSelectState.modelLoadDone = 0;
    capSelectState.initialModelsLoaded = 0;
    capSelectState.modelLoadBusy = 0;
    capSelectState.modelLoaderIdle = 0;
    capSelectState._20 = 0;
    capSelectState._21[0] = -1;
    capSelectState._21[1] = -1;
    capSelectState._0C = -1;
    capSelectState.modelSlotCount = 0;
}

void captainSelect_saveMemoryStackRange(void) {
    Static_Stats_Tables.captainSelectStackLo = g_MemoryStack.lo;
    Static_Stats_Tables._46EC = g_MemoryStack.hi;
}

void saveMenuMemoryStackRange(void) {
    Static_Stats_Tables.menuStackLo = g_MemoryStack.lo;
    Static_Stats_Tables.menuStackHi = g_MemoryStack.hi;
}

void captainSelect_initState(void) {
    memset(Static_Stats_Tables.charOnCharacterGridSelected, 0, NUM_CHOOSABLE_CHARACTERS);
    Static_Stats_Tables.startingChemStars[1] = 0;
    Static_Stats_Tables.startingChemStars[0] = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        g_MatchInfo.menuBackgroundChangeRequested = 1;
        g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
        g_MatchInfo.menuBackground = 5;
    }
    if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU ||
        (menuControlVariables->previousScreen == MENU_SCREEN_STADIUM_SELECT && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE)) {
        captainSelect_resetModelLoadState();
        Static_Stats_Tables.sceneAlive = 0xFF;
        Static_Stats_Tables.captainSelectedID[1] = CHAR_ID_NONE;
        Static_Stats_Tables.captainSelectedID[0] = CHAR_ID_NONE;
        onlySetPort1ToActiveOnInitialCapSSLoad();
        switch (capSelectState._20) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            Static_Stats_Tables.player2Ind = 0;
            g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
            g_MatchInfo.player2Ind2 = 0;
            break;
        }
        memset(&capSelectState, 0, sizeof(CapSelectState));
        cursorPositions.cursor[1] = 0;
        cursorPositions.cursor[0] = 0;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_LOAD);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_LOAD);
        } else {
            startTeamPanelTasks();
            insertSceneTask(captainSelect_initOverlay, 0x3000);
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_LOAD);
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = CHALLENGE_CAPTAIN_SHOW;
        }
        gameSetUpStep.portCaptainSlot[0] = 0;
        gameSetUpStep.portCaptainSlot[1] = 1;
        menuCursors.captain[0] = 0;
        menuCursors.captain[1] = 1;
        captainSelect_setShowModelOnLoad(0, 1);
        captainSelect_setShowModelOnLoad(1, 0);
        captainSelect_initGridCursors();
    } else {
        s32 slot;
        s32 cursor;
#if VERSION < VERSION_JP // the demos start the team panels again on the way back
        startTeamPanelTasks();
#endif
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE &&
            g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME) {
#if VERSION >= VERSION_JP // the demos have no flags for the voice
            capSelectState.captainLocked[0] = 0;
            capSelectState.playCaptainVoice[0] = 0;
            capSelectState.captainLocked[1] = 0;
            capSelectState.playCaptainVoice[1] = 0;
#else
            capSelectState.captainLocked[0] = capSelectState.captainLocked[1] = 0;
#endif
        }
        for (slot = 0; slot < TEAMS_PER_GAME; slot++) {
            for (cursor = 0; cursor < NUM_CAPTAINS; cursor++) {
                if (Static_Stats_Tables.captainSelectedID[slot] == mapCaptainCursorPositionToCharID[cursor]) {
                    menuCursors.captain[slot] = cursor;
                    break;
                }
            }
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                s32 previous = CHAR_ID_NONE;
                while (captainSelect_requestModelLoadWhenCursorRests(menuCursors.captain[slot], previous, slot, 1) == 0) {
                    previous = menuCursors.captain[slot];
                }
            }
        }
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            captainSelect_initGridCursors();
        }
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME &&
            g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            capSelectState.captainLocked[0] = 1;
#if VERSION >= VERSION_JP // the demos have no queued voice
            capSelectState.playCaptainVoice[0] = 1;
#endif
            gameSetUpStep.portCaptainSlot[0] = 1;
            captainGrid_setSlotTeam(Static_Stats_Tables.playerNumberByPort[0], Static_Stats_Tables.captainSelectedID[0], 1);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            capSelectState.captainLocked[0] = 0;
#if VERSION >= VERSION_JP // the demos have no queued voice
            capSelectState.playCaptainVoice[0] = 0;
#endif
            gameSetUpStep.portCaptainSlot[0] = 0;
        }
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_RETURN);
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_RETURN);
    }
    captainLoadFlags.leaving = FALSE;
    Static_Stats_Tables.sceneAlive = 0xFF;
}

void captainSelect_loadChallengeCaptainRoster(void) {
    s32 captain;
    s32 i;
    u8* choices = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]];
    s32 selected = choices[menuCursors.captain[0]];

    for (i = 0; i < CHALLENGE_CAPTAIN_COUNT; i++) {
        if (captainIDOrderedOnCapSS[i] == selected) {
            captain = i;
            break;
        }
    }
    if (i == CHALLENGE_CAPTAIN_COUNT) {
        OSPanic("teamselect.c", DEMO_VALUE(0x462, 0x459), " Captain Not Found ");
    }
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        cursorPositions.roster.rosterCharID[0][i] = Static_Stats_Tables.challengeRosters[captain].charID[i];
#if VERSION >= VERSION_JP // the demos leave the saved lineup alone
        g_Challenge.savedLineup[i].fieldingPosition = i;
#endif
        cursorPositions.roster.positionSwapMapping[0][i] = i;
    }
    teamLogoDetermination(0);
}

// .text:0x0001216C size:0xCC mapped:0x80651200
void captainSelect_initGridCursors(void) {
    s8 controllers[4];

    memset(controllers, 2, sizeof(controllers));

    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        controllers[Static_Stats_Tables.playerNumberByPort[0]] = 1;
        if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
            controllers[1] = 2;
        } else {
            controllers[0] = 2;
        }
    } else {
        controllers[Static_Stats_Tables.playerNumberByPort[1]] = 1;
        controllers[Static_Stats_Tables.playerNumberByPort[0]] = 1;
    }

    captainGrid_initValues(controllers[0], controllers[1], controllers[2], controllers[3], DEMO_VALUE(0, 1));
}

// .text:0x000120D0 size:0x9C mapped:0x80651164
void captainSelect_resetForMainMenu(void) {
    Static_Stats_Tables._48AD = 1;
    Static_Stats_Tables.captainModelSource = 3;
    gameSetUpStep.screen = SET_UP_SCREEN_NONE;
    gameSetUpStep.portCaptainSlot[1] = 0;
    gameSetUpStep.portCaptainSlot[0] = 0;
    Static_Stats_Tables.sceneAlive = 0xFF;
    Static_Stats_Tables.removeMenuBackground = 1;
    Static_Stats_Tables.removeTeamPanels = 1;
    memset(gameSetUpStep.stepFlags[0], 0, sizeof(gameSetUpStep.stepFlags[0]));
#if VERSION >= VERSION_JP // the demos play the header's close animation
    menuNumber.removeNow = 1;
#else
    menuNumber.closeRequest = 1;
#endif
    setMemoryStackLo(Static_Stats_Tables.captainSelectStackLo);
    g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
}

// .text:0x00011EA8 size:0x228 mapped:0x80650F3C
void copyTeam0RosterToInMemRoster(void) {
    CharacterStats* dst;
    CharacterStats* src;
    int i;
    s8 id;

    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        id = cursorPositions.roster.rosterCharID[0][i];
        src = &Static_Stats_Tables.characterStats[id / CHAR_STATS_PER_ROW][id % CHAR_STATS_PER_ROW];
        dst = &inMemRoster[0][i];

        memcpy(&dst->stats, &src->stats, 0x1E);

        dst->stats.CharID = src->stats.CharID;
        dst->stats.FieldingArm = src->stats.FieldingArm;
        dst->stats.BattingStance = src->stats.BattingStance;

        memcpy(&dst->stats.SlapContactSize, &src->stats.SlapContactSize, 2);
        memcpy(&dst->stats.SlapHitPower, &src->stats.SlapHitPower, 2);

        dst->stats.BuntingContactSize = src->stats.BuntingContactSize;
        dst->stats.HitTrajectoryPushPull = src->stats.HitTrajectoryPushPull;
        dst->stats.HitTrajectoryHighLow = src->stats.HitTrajectoryHighLow;
        dst->stats.Speed = src->stats.Speed;
        dst->stats.ThrowingArm = src->stats.ThrowingArm;
        dst->stats.CharacterClass = src->stats.CharacterClass;
        dst->stats.Weight = src->stats.Weight;
        dst->stats.Captain = src->stats.Captain;
        dst->stats.CaptainStarHitPitch = src->stats.CaptainStarHitPitch;

        memcpy(&dst->stats.NonCaptainStarSwing, &src->stats.NonCaptainStarSwing, 2);

        dst->stats.FieldingStats = src->stats.FieldingStats;

        memcpy(&dst->stats.BattingStatBar, &src->stats.BattingStatBar, 4);
        memcpy(&dst->chemistry, &src->chemistry, sizeof(ChemistryTable));

        dst->BytesAfterChemistry[0] = src->BytesAfterChemistry[0];

        dst->UnusedShorts[0] = src->UnusedShorts[0];
        dst->UnusedShorts[1] = src->UnusedShorts[1];
        dst->UnusedShorts[2] = src->UnusedShorts[2];
        dst->UnusedShorts[3] = src->UnusedShorts[3];
        dst->UnusedShorts[4] = src->UnusedShorts[4];
        dst->UnusedShorts[5] = src->UnusedShorts[5];
        dst->UnusedShorts[6] = src->UnusedShorts[6];
        dst->UnusedShorts[7] = src->UnusedShorts[7];
        dst->UnusedShorts[8] = src->UnusedShorts[8];
        dst->UnusedShorts[9] = src->UnusedShorts[9];
        dst->UnusedShorts[10] = src->UnusedShorts[10];
        dst->UnusedShorts[11] = src->UnusedShorts[11];
        dst->UnusedShorts[12] = src->UnusedShorts[12];
        dst->UnusedShorts[13] = src->UnusedShorts[13];
        dst->UnusedShorts[14] = src->UnusedShorts[14];
        dst->UnusedShorts[15] = src->UnusedShorts[15];
        dst->UnusedShorts[16] = src->UnusedShorts[16];
        dst->UnusedShorts[17] = src->UnusedShorts[17];
        dst->UnusedShorts[18] = src->UnusedShorts[18];
        dst->UnusedShorts[19] = src->UnusedShorts[19];
        dst->UnusedShorts[20] = src->UnusedShorts[20];

        ((u8*)lineUpInfoStruct)[i * 4 + 0] = ((u8*)lineUpInfoStruct)[i * 4 + 1] = ((u8*)lineUpInfoStruct)[i * 4 + 2] = i;
    }
}
