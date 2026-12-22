#include "menus/main_menu/main_menu.h"
#include "main/challenge/unlocks.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "game/challenge/star_mission_data.h"
#include "static/UnknownHomes_Static.h"
#include "menus/system/menu_screen.h"
#include "menus/system/yd_step.h"
#include "main/system/scene_task_list.h"
#include "main/sound/File_0x80021410.h"
#include "main/sound/File_0x80062a94.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "musyx/musyx.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "main/ui/File_0x800204cc.h"
#include "main/ui/File_0x80035838.h"
#include "main/frontend/process_code_update.h"
#include "main/frontend/mb_subfunc.h"
#include "main/system/memory_stack.h"
#include "main/file/assets.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_main_menu
#include "header_rep_data.h"

// mainMenuStep[0]: loads what the menus need, then stays at RUN.
enum {
    MAIN_MENU_STEP_INIT,
    MAIN_MENU_STEP_START_FILE_QUEUE,
    MAIN_MENU_STEP_WAIT_FILE_QUEUE,
    MAIN_MENU_STEP_SAVE_MEMORY_MARKS,
    MAIN_MENU_STEP_LOAD_TEXT,
    MAIN_MENU_STEP_LOAD_BACKGROUND,
    MAIN_MENU_STEP_LOAD_HELP_TEXT,
    MAIN_MENU_STEP_LOAD_OPTIONS_TEXT,
    MAIN_MENU_STEP_LOAD_TEAM_LOGOS,
    MAIN_MENU_STEP_CHECK_CARD,
    MAIN_MENU_STEP_WAIT_CARD,
    MAIN_MENU_STEP_START_MUSIC,
    MAIN_MENU_STEP_RUN,
};

// menuControlVariables->currentState while mainMenuStep[0] is RUN. Nothing sets
// BACK_TO_TITLE_UNUSED or OPEN_DICTIONARY.
enum {
    MAIN_MENU_RESET = 0,
    MAIN_MENU_START = 1,
    MAIN_MENU_INPUT = 2,
    MAIN_MENU_CHANGE_SCREEN = 3,
    MAIN_MENU_LEAVE_FOR_GAME = 4,
    MAIN_MENU_OPTION_SELECTED = 5,
    MAIN_MENU_BACK_TO_TITLE = 6,
    MAIN_MENU_BACK_TO_TITLE_UNUSED = 7,
    MAIN_MENU_OPEN_OPTIONS = 8,
    MAIN_MENU_OPEN_DICTIONARY = 9,
    MAIN_MENU_OPEN_RECORDS = 10,
};

// The rows of the main menu, in menuCursors[0].
enum {
    MAIN_MENU_OPTION_EXHIBITION,
    MAIN_MENU_OPTION_CHALLENGE,
    MAIN_MENU_OPTION_TOY_FIELD,
    MAIN_MENU_OPTION_MINIGAMES,
    MAIN_MENU_OPTION_PRACTICE,
    MAIN_MENU_OPTION_RECORDS,
    MAIN_MENU_OPTION_OPTIONS,
    MAIN_MENU_OPTION_COUNT
};

static u8 mainMenuStep[0x380];
u8 lbl_2_bss_D988[0x360]; // common, unreferenced

extern u32 lbl_803CB750[4];
extern GameSetUpStep gameSetUpStep;
extern u8 menuNumber[0x28];
extern u8 lbl_800EFBA4[0x10];
extern int menuCursors[0x16];
extern menuControlStruct *menuControlVariables;
extern u8 lbl_80366158[0x30];
extern u8 lineUpInfoStruct[0x48];
extern E(s16, CHAR_ID) lbl_2_data_E64[2][9];
extern E(s16, CHAR_ID) lbl_2_data_E88[18];
extern u8 lbl_803CBCE0[0x8];
extern u8 cardCheck[0x5C];

void clearModelState(void);
void initializeUnknown(void);
void requestMenuSoundGroupLoad(void *arg0);
int updateFileLoadQueue(void);
void fn_2_12988(void);
int loadTestTextFile(void);
void startMemoryCardCheck(void);
void startMenuMusic(void);

void mainMenu_startButtonScene(void);
void fn_80021AC8(void);
void css_startScreenTasks(void);
void stopMenuMusic(void);
void fn_80035B50(int arg0);

void fn_800670A0(u8 arg0);

extern u8 unlockableCharacter_noDupeNoGapCharID[0x8];

void fn_800684A4(void);
void setDemoMatchSettings(void);
void copyInfoToInMemRoster(void);
void teamLogoDetermination(int team);
void unsure_FillRosterPositions(u8 team);
void characterSelectScreen(u8 team);
void setCaptainLocInRoster(void);
void selectRandomStadium(void);

DebugMenuText mainMenuDebugMenuText = {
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

MatchFileDescriptor MenuCommonTexFiles_mainMenu[1] = {
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
};
static MatchFileDescriptor helpTextFileDescriptorMainMenu[1] = {
    { ASSET_TEX_HELP_TEXT_PAGES },
};
static MatchFileDescriptor optionsTextFileDescriptorMainMenu[1] = {
    { ASSET_TEX_OPTIONS_SCREEN_TEXT },
};
static MatchFileDescriptor TeamLogoFiles_mainMenu[13] = {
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


char mainMenuModeNames[7][0x20] = {
    "EXHIBITION", "CHALLENGE", "TOY FIELD", "MINI GAME", "TRAINING", "RECORD", "GAME OPTION",
};

// .text:0x00003204 size:0x38 mapped:0x80642298
void reloadDemoMatch(void) {
    loadDemoMatch(g_TeamManagement.loadMatchRelInd, TRUE, TRUE);
}

static inline void markLockedCharactersTaken(void) {
    s32 i;
    s32 j;
    s32 locked;

    for (i = 0; i < 6; i++) {
        locked = !g_d_GameSettings.characterUnlocked[i];
        for (j = 0; j < NUM_CHOOSABLE_CHARACTERS; j++) {
            if (unlockableCharacter_noDupeNoGapCharID[i] == characterStaticIndexes[j].requirementRow) {
                Static_Stats_Tables.charOnCharacterGridSelected[j] = locked;
            }
        }
    }
}

// .text:0x00002FC0 size:0x244 mapped:0x80642054
void loadDemoMatch(u8 mode, BOOL finish, BOOL rebuild) {
    int team;
    u8 *taken;

    switch (mode) {
    case 9:
        fn_800684A4();
        if (!rebuild) {
            break;
        }
        /* fallthrough */
    case 0xA:
        taken = Static_Stats_Tables.charOnCharacterGridSelected;
        memset(taken, 0, sizeof(Static_Stats_Tables.charOnCharacterGridSelected));
        for (team = 0; team < 2; team++) {
            E(int, CHAR_ID) captain = Static_Stats_Tables.captainSelectedID[team];
            taken[captain] = TRUE;
        }
        markLockedCharactersTaken();

        DraftRandomTeamDemo(0);
        DraftRandomTeamDemo(1);
        copyInfoToInMemRoster();
        teamLogoDetermination(0);
        teamLogoDetermination(1);
        unsure_FillRosterPositions(0);
        unsure_FillRosterPositions(1);
        characterSelectScreen(0);
        characterSelectScreen(1);
        setCaptainLocInRoster();

        if (!rebuild) {
            break;
        }
        /* fallthrough */
    case 0xC:
        selectRandomStadium();
        if (finish) {
            setDemoMatchSettings();
        }
        break;
    case 0xB:
    default:
        break;
    }
}

// .text:0x00002D1C size:0x2A4 mapped:0x80641DB0
void setDemoRosterWarioVsDK(void) {
    s32 t;
    s32 i;

    Static_Stats_Tables.captainSelectedID[0] = CHAR_ID_WARIO;
    Static_Stats_Tables.captainSelectedID[1] = CHAR_ID_DK;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            cursorPositions.roster.rosterCharID[t][i] = lbl_2_data_E64[t][i];
            cursorPositions.roster.chemWCaptain[t][i] =
                ((u8 *)&Static_Stats_Tables)[Static_Stats_Tables.captainSelectedID[t] +
                                             (lbl_2_data_E64[t][i] / 9) * sizeof(Static_Stats_Tables.characterStats[0]) +
                                             (lbl_2_data_E64[t][i] % 9) * sizeof(CharacterStats) + sizeof(StatTable)];
        }
    }

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            lineUpInfoStruct[t * 0x24 + i * 4 + 2] = i;
            lineUpInfoStruct[t * 0x24 + i * 4 + 1] = i;
            lineUpInfoStruct[t * 0x24 + i * 4 + 0] = i;
        }
    }
}

// .text:0x00002BB8 size:0x164 mapped:0x80641C4C
void setDemoRosterFromCaptain(void) {
    int t;
    int i;
    E(s16, CHAR_ID) id;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            if (Static_Stats_Tables.captainSelectedID[t] == CHAR_ID_MARIO) {
                id = lbl_2_data_E88[i];
                cursorPositions.roster.rosterCharID[t][i] = id;
                cursorPositions.roster.chemWCaptain[t][i] =
                    ((u8 *)&Static_Stats_Tables.characterStats[id / 9][id % 9].chemistry)
                        [Static_Stats_Tables.captainSelectedID[t]];
            } else {
                id = lbl_2_data_E88[i + 9];
                cursorPositions.roster.rosterCharID[t][i] = id;
                cursorPositions.roster.chemWCaptain[t][i] =
                    ((u8 *)&Static_Stats_Tables.characterStats[id / 9][id % 9].chemistry)
                        [Static_Stats_Tables.captainSelectedID[t]];
            }

            lineUpInfoStruct[t * 0x24 + i * 4 + 0] = lineUpInfoStruct[t * 0x24 + i * 4 + 1] =
                lineUpInfoStruct[t * 0x24 + i * 4 + 2] = i;
        }

        fn_800670A0(t);
    }
}

// .text:0x000027E0 size:0x3D8 mapped:0x80641874
void mainMenuScreen(void) {
    u16 state;
    s16 k;

    state = mainMenuStep[0];

    switch (state) {
    case MAIN_MENU_STEP_INIT:
        clearModelState();

        switch (menuControlVariables->previousScreen) {
        case MENU_SCREEN_RECORDS:
            mainMenuStep[0] = MAIN_MENU_STEP_SAVE_MEMORY_MARKS;
            return;
        case MENU_SCREEN_OPTIONS:
        case MENU_SCREEN_CAPTAIN_SELECT:
        case MENU_SCREEN_STADIUM_SELECT:
            mainMenuStep[0] = MAIN_MENU_STEP_RUN;
            return;
        case MENU_SCREEN_CHALLENGE_SAVE_SELECT:
            if (Static_Stats_Tables._4744[0x12] == 0) {
                mainMenuStep[0] = MAIN_MENU_STEP_RUN;
                return;
            }
            break;
        }

        initializeUnknown();
        mainMenu_resetSceneFlags();
        Static_Stats_Tables._4700[0] = 0;
        Static_Stats_Tables._4700[1] = 0;
        Static_Stats_Tables._4700[2] = 0;
        Static_Stats_Tables._4700[3] = 0;
        Static_Stats_Tables.unk4704 = 0;
        Static_Stats_Tables._4705[0] = 0;
        Static_Stats_Tables._4705[1] = 0;
        Static_Stats_Tables._4705[2] = 0;
        Static_Stats_Tables._4700[0] = 1;

        if (menuControlVariables->previousScreen != MENU_SCREEN_TITLE) {
            requestMenuSoundGroupLoad(currentDrawingItem);
        }

        mainMenuStep[0]++;
        break;

    case MAIN_MENU_STEP_START_FILE_QUEUE:
        mainMenuStep[0] = state + 1;
        /* fallthrough */
    case MAIN_MENU_STEP_WAIT_FILE_QUEUE:
        if (updateFileLoadQueue() != 0) {
            mainMenuStep[0]++;
        }
        break;

    case MAIN_MENU_STEP_SAVE_MEMORY_MARKS:
        fn_2_12988();
        mainMenuStep[0]++;
        break;

    case MAIN_MENU_STEP_LOAD_TEXT:
        if (loadTestTextFile() == 0) {
            mainMenuStep[0]++;
        }
        break;

    case MAIN_MENU_STEP_LOAD_BACKGROUND:
        if (diskReadRelated(MenuCommonTexFiles_mainMenu, 6) != 0) {
            mainMenuStep[0]++;
        }
        break;

    case MAIN_MENU_STEP_LOAD_HELP_TEXT:
        if (diskReadRelated(helpTextFileDescriptorMainMenu, 9) != 0) {
            mainMenuStep[0]++;
        }
        break;

    case MAIN_MENU_STEP_LOAD_OPTIONS_TEXT:
        if (diskReadRelated(optionsTextFileDescriptorMainMenu, 0x12) != 0) {
            mainMenuStep[0]++;
        }
        break;

    case MAIN_MENU_STEP_LOAD_TEAM_LOGOS:
        if (diskReadRelated(TeamLogoFiles_mainMenu, 0xF) != 0) {
            if (menuControlVariables->previousScreen == MENU_SCREEN_TITLE) {
                mainMenuStep[0] = MAIN_MENU_STEP_START_MUSIC;
            } else {
                mainMenuStep[0]++;
            }
        }
        break;

    case MAIN_MENU_STEP_CHECK_CARD:
        if (Static_Stats_Tables._48B4[0] != 0) {
            if (lbl_803CBCE0[0] == 0) {
                startMemoryCardCheck();
            }
            mainMenuStep[0]++;
        } else {
            mainMenuStep[0] = MAIN_MENU_STEP_START_MUSIC;
        }
        break;

    case MAIN_MENU_STEP_WAIT_CARD:
        if (lbl_803CBCE0[0] == 0) {
            k = currentDrawingItem->state;
            if (k == 1 || k == 0xB) {
                lbl_803CBCE0[0] = 1;
                superstarUnlocked[0xDE] = 1;
                superstarUnlocked[0xDF] = 1;
                superstarUnlocked[0xE0] = 1;
                superstarUnlocked[0xE1] = 1;
                superstarUnlocked[0xE2] = 1;
                superstarUnlocked[0xE3] = 1;
                mainMenuStep[0]++;
            }
        } else {
            mainMenuStep[0] = state + 1;
        }
        break;

    case MAIN_MENU_STEP_START_MUSIC:
        if (menuControlVariables->previousScreen != MENU_SCREEN_OPTIONS && menuMusic.playing == 0) {
            insertSceneTask(startMenuMusic, 0x1000);
        }
        menuControlVariables->currentState = MAIN_MENU_RESET;
        mainMenuStep[0]++;
        break;

    case MAIN_MENU_STEP_RUN:
        mainMenuRelated();
        break;
    }
}

// .text:0x00001F30 size:0x8B0 mapped:0x80640FC4
void mainMenuRelated(void) {
    u8 *p1;
    u8 *p2;
    controllerInputStruct input;

    switch (menuControlVariables->currentState) {
    case MAIN_MENU_RESET:
        if (menuControlVariables->previousScreen < MENU_SCREEN_MAIN_MENU) {
            assignPlayerPorts();
        }

        p1 = &gameSetUpStep.stepFlags[0][0];
        memset(p1, 0, 0x54);
        gameSetUpStep.preventCursorMovement[1] = 0;
        gameSetUpStep.preventCursorMovement[0] = 0;
        memset(&g_MatchInfo, 0, 0x3A);
        memset(Static_Stats_Tables.charIsStarred, 0, sizeof(Static_Stats_Tables.charIsStarred));
        memset(menuNumber, 0, 0x28);
        p2 = &Static_Stats_Tables._4711[1];
        memset(p2, 0, 2);
        menuCursors[0] = p2[0];
        menuCursors[1] = Static_Stats_Tables._4711[2];
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
        gameSetUpStep.screen = 0;
        memset(p1, 0, 6);
        Static_Stats_Tables.sceneAlive = 0xFF;
        mainMenu_startButtonScene();
        updateCharacterSelectProcessCode(0, 0x54);
        menuControlVariables->currentState++;
        break;

    case MAIN_MENU_START:
        menuControlVariables->currentState++;
        break;

    case MAIN_MENU_INPUT:
        memset(&input, 0, sizeof(input));
        input.currentHeldInput = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
        input.newInput = Static_Stats_Tables.controllerInputs[0].newInput;
        input.processedInput = Static_Stats_Tables.controllerInputs[0].processedInput;

        if (gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }

        if (input.newInput & INPUT_BUTTON_A) {
            switch (menuCursors[0]) {
            case MAIN_MENU_OPTION_EXHIBITION:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_EXHIBITION;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
                break;
            case MAIN_MENU_OPTION_CHALLENGE:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_CHALLENGE;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
                break;
            case MAIN_MENU_OPTION_MINIGAMES:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_MINIGAMES;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
                changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
                break;
            case MAIN_MENU_OPTION_TOY_FIELD:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_TOY_FIELD;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
                changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
                break;
            case MAIN_MENU_OPTION_PRACTICE:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_PRACTICE;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
                g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
                g_d_GameSettings.miniGameStadiumIndicator = 2;
                changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
                break;
            case MAIN_MENU_OPTION_OPTIONS:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_OPTIONS;
                break;
            case MAIN_MENU_OPTION_RECORDS:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_RECORDS;
                break;
            }

            menuControlVariables->currentState = MAIN_MENU_OPTION_SELECTED;
            updateCharacterSelectProcessCode(0, 0x58);
            lbl_80366158[0x27] = 0;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            break;
        }

        if (input.newInput & INPUT_BUTTON_B) {
            lbl_80366158[0x29] = 2;
            Static_Stats_Tables.sceneAlive = 0;
            menuControlVariables->currentState = MAIN_MENU_BACK_TO_TITLE;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            break;
        }

        if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
            menuCursors[1] = menuCursors[0];

            if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
                if (--menuCursors[0] < 0) {
                    menuCursors[0] = MAIN_MENU_OPTION_COUNT - 1;
                }
            } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
                if (++menuCursors[0] == MAIN_MENU_OPTION_COUNT) {
                    menuCursors[0] = 0;
                }
            }

            updateCharacterSelectProcessCode(0, 0x56);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        break;

    case MAIN_MENU_OPTION_SELECTED:
        if (gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }
        Static_Stats_Tables._4711[1] = menuCursors[0];
        Static_Stats_Tables._4711[2] = menuCursors[1];

        switch (Static_Stats_Tables.mainMenuOptionSelectedIndex) {
        case MAIN_MENU_OPTION_EXHIBITION:
            fn_80021AC8();
            css_startScreenTasks();
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            menuControlVariables->currentState = MAIN_MENU_CHANGE_SCREEN;
            break;
        case MAIN_MENU_OPTION_TOY_FIELD:
        case MAIN_MENU_OPTION_MINIGAMES:
        case MAIN_MENU_OPTION_PRACTICE:
            menuControlVariables->currentState = MAIN_MENU_LEAVE_FOR_GAME;
            break;
        case MAIN_MENU_OPTION_OPTIONS:
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            menuControlVariables->currentState = MAIN_MENU_OPEN_OPTIONS;
            break;
        case MAIN_MENU_OPTION_RECORDS:
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            menuControlVariables->currentState = MAIN_MENU_OPEN_RECORDS;
            break;
        case MAIN_MENU_OPTION_CHALLENGE:
            Static_Stats_Tables._4744[0x12] = 0;
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            menuControlVariables->currentState = MAIN_MENU_CHANGE_SCREEN;
            break;
        }

        Static_Stats_Tables.sceneAlive = 0;
        break;

    case MAIN_MENU_BACK_TO_TITLE:
        Static_Stats_Tables._48B4[0] = 0;
        lbl_803CBCE0[0] = 0;
        stopMenuMusic();
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        setMemoryStackRange((int)Static_Stats_Tables._46E8[2], (int)Static_Stats_Tables._46E8[3]);
        changeScreenVariables(MENU_SCREEN_TITLE);
        mainMenuStep[0] = MAIN_MENU_STEP_INIT;
        break;

    case MAIN_MENU_BACK_TO_TITLE_UNUSED:
        Static_Stats_Tables.sceneAlive = 0;
        changeScreenVariables(MENU_SCREEN_TITLE);
        Static_Stats_Tables._48B4[0] = 0;
        lbl_803CBCE0[0] = 0;
        break;

    case MAIN_MENU_CHANGE_SCREEN:
        Static_Stats_Tables.mode = g_d_GameSettings.GameModeSelected;
        Static_Stats_Tables.player2Ind = g_d_GameSettings.p2_CPU_match_code;
        g_d_GameSettings.exhibitionMatchInd = TRUE;

        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_EXHIBITION_GAME) {
            changeScreenVariables(MENU_SCREEN_CAPTAIN_SELECT);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (cardCheck[0x47] != 0) {
                g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
                changeScreenVariables(MENU_SCREEN_STADIUM_SELECT);
            } else {
                changeScreenVariables(MENU_SCREEN_CHALLENGE_SAVE_SELECT);
            }
        } else {
            stopMenuMusic();
            fn_80035B50(0xF);
            fn_80035B50(0x12);
            fn_80035B50(9);
            fn_80035B50(6);
            setMemoryStackRange((int)Static_Stats_Tables._46E8[2], (int)Static_Stats_Tables._46E8[3]);
            maybeLoadsGameSoundFiles();
            freeMemoryBlock(audioFileDescriptors.files[0x25]);
            changeScreenVariables(MENU_SCREEN_EXIT);
        }

        mainMenuStep[0] = MAIN_MENU_STEP_INIT;
        break;

    case MAIN_MENU_LEAVE_FOR_GAME:
        Static_Stats_Tables._48AF[0] = 1;
        Static_Stats_Tables._48AF[2] = 1;
        menuControlVariables->currentState = MAIN_MENU_CHANGE_SCREEN;
        break;

    case MAIN_MENU_OPEN_OPTIONS:
        changeScreenVariables(MENU_SCREEN_OPTIONS);
        mainMenuStep[0] = MAIN_MENU_STEP_INIT;
        break;

    case MAIN_MENU_OPEN_DICTIONARY:
        stopMenuMusic();
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        setMemoryStackRange((int)Static_Stats_Tables._46E8[2], (int)Static_Stats_Tables._46E8[3]);
        maybeLoadsGameSoundFiles();
        freeMemoryBlock(audioFileDescriptors.files[0x25]);
        changeScreenVariables(MENU_SCREEN_DICTIONARY);
        mainMenuStep[0] = MAIN_MENU_STEP_INIT;
        break;

    case MAIN_MENU_OPEN_RECORDS:
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        setMemoryStackRange((int)Static_Stats_Tables._46E8[2], (int)Static_Stats_Tables._46E8[3]);
        changeScreenVariables(MENU_SCREEN_RECORDS);
        mainMenuStep[0] = MAIN_MENU_STEP_INIT;
        break;
    }
}

// .text:0x00001DC8 size:0x168 mapped:0x80640E5C
void mainMenu_selectMode(void) {
    switch (menuCursors[0]) {
    case MAIN_MENU_OPTION_EXHIBITION:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_EXHIBITION;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
        break;
    case MAIN_MENU_OPTION_CHALLENGE:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_CHALLENGE;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
        break;
    case MAIN_MENU_OPTION_MINIGAMES:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_MINIGAMES;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        break;
    case MAIN_MENU_OPTION_TOY_FIELD:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_TOY_FIELD;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        break;
    case MAIN_MENU_OPTION_PRACTICE:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_PRACTICE;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        g_d_GameSettings.miniGameStadiumIndicator = 2;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        break;
    case MAIN_MENU_OPTION_OPTIONS:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_OPTIONS;
        break;
    case MAIN_MENU_OPTION_RECORDS:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_RECORDS;
        break;
    }

    menuControlVariables->currentState = MAIN_MENU_OPTION_SELECTED;
    updateCharacterSelectProcessCode(0, 0x58);
}

// .text:0x00001DC4 size:0x4 mapped:0x80640E58
void fn_2_1DC4(void) {
    return;
}

// .text:0x00001D54 size:0x70 mapped:0x80640DE8
void moveCursorVertical(int *cursor, u8 port, int count) {
    u16 input = Static_Stats_Tables.controllerInputs[port].processedInput;

    if (input & INPUT_BUTTON_UP) {
        *cursor = *cursor - 1;
        if (*cursor < 0) {
            *cursor = count - 1;
        }
    } else if (input & INPUT_BUTTON_DOWN) {
        *cursor = *cursor + 1;
        if (*cursor == count) {
            *cursor = 0;
        }
    }
}

// .text:0x00001D28 size:0x2C mapped:0x80640DBC
void mainMenu_resetSceneFlags(void) {
    Static_Stats_Tables.sceneAlive = 0xFF;
    Static_Stats_Tables._4744[0x12] = 0;
    Static_Stats_Tables._4744[0x10] = 0;
    Static_Stats_Tables._4744[0x11] = 3;
    Static_Stats_Tables.unk48B3 = 0;
}

// .text:0x00001C34 size:0xF4 mapped:0x80640CC8
void cursorSndFx(u16 button) {
    switch (button) {
    case INPUT_BUTTON_A:
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        break;
    case INPUT_BUTTON_B:
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        break;
    case INPUT_BUTTON_LEFT:
    case INPUT_BUTTON_RIGHT:
    case INPUT_BUTTON_DOWN:
    case INPUT_BUTTON_UP:
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        break;
    case INPUT_TRIGGER_R:
    case INPUT_TRIGGER_L:
        break;
    case INPUT_BUTTON_X:
    case INPUT_BUTTON_Y:
        break;
    }
}

// .text:0x00001BAC size:0x88 mapped:0x80640C40
void resetGameSetupState(void) {
    memset(&gameSetUpStep.stepFlags[0][0], 0, 0x54);
    gameSetUpStep.preventCursorMovement[1] = 0;
    gameSetUpStep.preventCursorMovement[0] = 0;
    memset(&g_MatchInfo, 0, 0x3A);
    memset(Static_Stats_Tables.charIsStarred, 0, sizeof(Static_Stats_Tables.charIsStarred));
    memset(menuNumber, 0, 0x28);
}

// .text:0x00001A88 size:0x124 mapped:0x80640B1C
void assignPlayerPorts(void) {
    int i;
    int n;

    Static_Stats_Tables.playerNumberByPort[0] = 0;
    n = 1;

    for (i = 1; i < 4; i++) {
        if (g_PadInput[i].err != -1) {
            Static_Stats_Tables.playerNumberByPort[n++] = i;
        }
    }

    while (n < 4) {
        Static_Stats_Tables.playerNumberByPort[n++] = -1;
    }
}

// .text:0x00001800 size:0x288 mapped:0x80640894
void mainMenu_handleInputCopy(void) {
    controllerInputStruct input;

    memset(&input, 0, sizeof(input));
    input.currentHeldInput = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    input.newInput = Static_Stats_Tables.controllerInputs[0].newInput;
    input.processedInput = Static_Stats_Tables.controllerInputs[0].processedInput;

    if (gameSetUpStep.preventCursorMovement[0] != 0) {
        return;
    }

    if (input.newInput & INPUT_BUTTON_A) {
        switch (menuCursors[0]) {
        case MAIN_MENU_OPTION_EXHIBITION:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_EXHIBITION;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
            break;
        case MAIN_MENU_OPTION_CHALLENGE:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_CHALLENGE;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
            break;
        case MAIN_MENU_OPTION_MINIGAMES:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_MINIGAMES;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            break;
        case MAIN_MENU_OPTION_TOY_FIELD:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_TOY_FIELD;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            break;
        case MAIN_MENU_OPTION_PRACTICE:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_PRACTICE;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
            g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
            g_d_GameSettings.miniGameStadiumIndicator = 2;
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            break;
        case MAIN_MENU_OPTION_OPTIONS:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_OPTIONS;
            break;
        case MAIN_MENU_OPTION_RECORDS:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_RECORDS;
            break;
        }

        menuControlVariables->currentState = MAIN_MENU_OPTION_SELECTED;
        updateCharacterSelectProcessCode(0, 0x58);
        lbl_80366158[0x27] = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        return;
    }

    if (input.newInput & INPUT_BUTTON_B) {
        lbl_80366158[0x29] = 2;
        Static_Stats_Tables.sceneAlive = 0;
        menuControlVariables->currentState = MAIN_MENU_BACK_TO_TITLE;
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        return;
    }

    if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
        menuCursors[1] = menuCursors[0];

        if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
            if (--menuCursors[0] < 0) {
                menuCursors[0] = MAIN_MENU_OPTION_COUNT - 1;
            }
        } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
            if (++menuCursors[0] == MAIN_MENU_OPTION_COUNT) {
                menuCursors[0] = 0;
            }
        }

        updateCharacterSelectProcessCode(0, 0x56);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
}

// .text:0x00001578 size:0x288 mapped:0x8064060C
void mainMenu_handleInput(void) {
    controllerInputStruct input;

    memset(&input, 0, sizeof(input));
    input.currentHeldInput = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    input.newInput = Static_Stats_Tables.controllerInputs[0].newInput;
    input.processedInput = Static_Stats_Tables.controllerInputs[0].processedInput;

    if (gameSetUpStep.preventCursorMovement[0] != 0) {
        return;
    }

    if (input.newInput & INPUT_BUTTON_A) {
        switch (menuCursors[0]) {
        case MAIN_MENU_OPTION_EXHIBITION:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_EXHIBITION;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
            break;
        case MAIN_MENU_OPTION_CHALLENGE:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_CHALLENGE;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
            break;
        case MAIN_MENU_OPTION_MINIGAMES:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_MINIGAMES;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            break;
        case MAIN_MENU_OPTION_TOY_FIELD:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_TOY_FIELD;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            break;
        case MAIN_MENU_OPTION_PRACTICE:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_PRACTICE;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
            g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
            g_d_GameSettings.miniGameStadiumIndicator = 2;
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            break;
        case MAIN_MENU_OPTION_OPTIONS:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_OPTIONS;
            break;
        case MAIN_MENU_OPTION_RECORDS:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = MAIN_MENU_OPTION_RECORDS;
            break;
        }

        menuControlVariables->currentState = MAIN_MENU_OPTION_SELECTED;
        updateCharacterSelectProcessCode(0, 0x58);
        lbl_80366158[0x27] = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        return;
    }

    if (input.newInput & INPUT_BUTTON_B) {
        lbl_80366158[0x29] = 2;
        Static_Stats_Tables.sceneAlive = 0;
        menuControlVariables->currentState = MAIN_MENU_BACK_TO_TITLE;
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        return;
    }

    if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
        menuCursors[1] = menuCursors[0];

        if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
            if (--menuCursors[0] < 0) {
                menuCursors[0] = MAIN_MENU_OPTION_COUNT - 1;
            }
        } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
            if (++menuCursors[0] == MAIN_MENU_OPTION_COUNT) {
                menuCursors[0] = 0;
            }
        }

        updateCharacterSelectProcessCode(0, 0x56);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
}
