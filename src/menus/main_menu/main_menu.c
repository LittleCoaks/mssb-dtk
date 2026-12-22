#include "menus/main_menu/main_menu.h"
#include "main/challenge/unlocks.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "game/challenge/star_mission_data.h"
#include "static/UnknownHomes_Static.h"
#include "menus/system/menu_screen.h"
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
#include "main/system/system_state.h"

static u8 lbl_2_bss_20[0x380];
u8 lbl_2_bss_D988[0x360]; // common, unreferenced

extern u32 lbl_803CB750[4];
extern GameSetUpStep gameSetUpStep;
extern u8 menuNumber[0x28];
extern u8 lbl_800EFBA4[0x10];
extern int menuCursors[0x16];

/* The Japanese release has the dictionary on the main menu, as option 5. */
#define MAIN_MENU_OPTIONS US_JP(7, 8)
extern u8 *menuControlVariables;
extern u8 lineUpInfoStruct[0x48];
extern E(s16, CHAR_ID) lbl_2_data_E64[2][9];
extern E(s16, CHAR_ID) lbl_2_data_E88[18];
extern u8 lbl_803CBCE0[0x8];
extern u8 cardCheck[0x5C];
extern u8 audioFileDescriptors[0x39C];
extern u8 menuMusic[0x10];
extern u8 *currentDrawingItem;

void clearModelState(void);
void initializeUnknown(void);
void requestMenuSoundGroupLoad(void *arg0);
int updateFileLoadQueue(void);
void fn_2_12988(void);
int loadTestTextFile(void);
void startMemoryCardCheck(void);
void startMenuMusic(void);
void *insertSceneTask(void (*func)(void), u32 priority);

void mainMenu_startButtonScene(void);
void fn_80021AC8(void);
void css_startScreenTasks(void);
void stopMenuMusic(void);
void fn_80035B50(int arg0);
void maybeLoadsGameSoundFiles(void);
void changeScreenVariables(u16 screen);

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

DebugMenuText lbl_2_data_180 = {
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


#if VERSION >= VERSION_US
char lbl_2_data_544[7][0x20] = {
    "EXHIBITION", "CHALLENGE", "TOY FIELD", "MINI GAME", "TRAINING", "RECORD", "GAME OPTION",
};
#else
u32 lbl_2_data_544_GYQJ01 = 0;
char lbl_2_data_544[8][0x20] = {
    "EXHIBITION", "CHALLENGE", "TOY FIELD", "MINI GAME", "TRAINING", "BASEBALL DICTIONARY", "RECORD", "GAME OPTION",
};
char lbl_2_data_648[2][0x20] = { "NEW_GAME", "CONTINUE" };
static MatchFileDescriptor lbl_2_data_688[1] = {
    { ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP },
};
#endif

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

    state = lbl_2_bss_20[0];

    switch (state) {
    case 0:
        clearModelState();

        switch (*(u16 *)(menuControlVariables + 6)) {
        case MENU_SCREEN_RECORDS:
            lbl_2_bss_20[0] = 3;
            return;
        case MENU_SCREEN_OPTIONS:
        case MENU_SCREEN_CAPTAIN_SELECT:
        case MENU_SCREEN_STADIUM_SELECT:
            lbl_2_bss_20[0] = 0xC;
            return;
        case MENU_SCREEN_CHALLENGE_SAVE_SELECT:
            if (Static_Stats_Tables._4744[0x12] == 0) {
                lbl_2_bss_20[0] = 0xC;
                return;
            }
            break;
        }

        initializeUnknown();
        fn_2_1D28();
        Static_Stats_Tables._4700[0] = 0;
        Static_Stats_Tables._4700[1] = 0;
        Static_Stats_Tables._4700[2] = 0;
        Static_Stats_Tables._4700[3] = 0;
        Static_Stats_Tables.unk4704 = 0;
        Static_Stats_Tables._4705[0] = 0;
        Static_Stats_Tables._4705[1] = 0;
        Static_Stats_Tables._4705[2] = 0;
        Static_Stats_Tables._4700[0] = 1;

        if (*(u16 *)(menuControlVariables + 6) != MENU_SCREEN_TITLE) {
            requestMenuSoundGroupLoad(currentDrawingItem);
        }

        lbl_2_bss_20[0]++;
        break;

    case 1:
        lbl_2_bss_20[0] = state + 1;
        /* fallthrough */
    case 2:
        if (updateFileLoadQueue() != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 3:
        fn_2_12988();
        lbl_2_bss_20[0]++;
        break;

    case 4:
        if (loadTestTextFile() == 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 5:
        if (diskReadRelated(MenuCommonTexFiles_mainMenu, 6) != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 6:
        if (diskReadRelated(helpTextFileDescriptorMainMenu, 9) != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 7:
        if (diskReadRelated(optionsTextFileDescriptorMainMenu, 0x12) != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 8:
        if (diskReadRelated(TeamLogoFiles_mainMenu, 0xF) != 0) {
            if (*(u16 *)(menuControlVariables + 6) == MENU_SCREEN_TITLE) {
                lbl_2_bss_20[0] = 0xB;
            } else {
                lbl_2_bss_20[0]++;
            }
        }
        break;

    case 9:
        if (((u8 *)&Static_Stats_Tables)[US_JP(0x48B4, 0x48B3)] != 0) {
            if (lbl_803CBCE0[0] == 0) {
                startMemoryCardCheck();
            }
            lbl_2_bss_20[0]++;
        } else {
            lbl_2_bss_20[0] = 0xB;
        }
        break;

    case 10:
        if (lbl_803CBCE0[0] == 0) {
            k = *(s16 *)(currentDrawingItem + 0x10);
            if (k == 1 || k == 0xB) {
                lbl_803CBCE0[0] = 1;
                superstarUnlocked[0xDE] = 1;
                superstarUnlocked[0xDF] = 1;
                superstarUnlocked[0xE0] = 1;
                superstarUnlocked[0xE1] = 1;
                superstarUnlocked[0xE2] = 1;
                superstarUnlocked[0xE3] = 1;
                lbl_2_bss_20[0]++;
            }
        } else {
            lbl_2_bss_20[0] = state + 1;
        }
        break;

    case 11:
        if (*(u16 *)(menuControlVariables + 6) != MENU_SCREEN_OPTIONS && menuMusic[4] == 0) {
            insertSceneTask(startMenuMusic, 0x1000);
        }
#if VERSION <= VERSION_JP
        menuCursors[0] = 0;
        menuCursors[2] = 0;
#endif
        *(u16 *)(menuControlVariables + 4) = 0;
        lbl_2_bss_20[0]++;
        break;

    case 12:
        mainMenuRelated();
        break;
    }
}

// .text:0x00001F30 size:0x8B0 mapped:0x80640FC4
void mainMenuRelated(void) {
    u8 *p1;
#if VERSION >= VERSION_US
    u8 *p2;
#endif
    controllerInputStruct input;

    switch (*(u16 *)(menuControlVariables + 4)) {
    case 0:
        if (*(u16 *)(menuControlVariables + 6) < MENU_SCREEN_MAIN_MENU) {
            assignPlayerPorts();
        }

        p1 = &gameSetUpStep.stepFlags[0][0];
        memset(p1, 0, 0x54);
        gameSetUpStep.preventCursorMovement[1] = 0;
        gameSetUpStep.preventCursorMovement[0] = 0;
        memset(&g_MatchInfo, 0, 0x3A);
        memset(Static_Stats_Tables.charIsStarred, 0, sizeof(Static_Stats_Tables.charIsStarred));
        memset(menuNumber, 0, 0x28);
#if VERSION >= VERSION_US
        p2 = &Static_Stats_Tables._4711[1];
        memset(p2, 0, 2);
        menuCursors[0] = p2[0];
        menuCursors[1] = Static_Stats_Tables._4711[2];
#else
        menuCursors[0] = 0;
        menuCursors[2] = 0;
#endif
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
        gameSetUpStep.screen = 0;
        memset(p1, 0, 6);
        Static_Stats_Tables.sceneAlive = 0xFF;
        mainMenu_startButtonScene();
        updateCharacterSelectProcessCode(0, 0x54);
        *(u16 *)(menuControlVariables + 4) = *(u16 *)(menuControlVariables + 4) + 1;
        break;

    case 1:
        *(u16 *)(menuControlVariables + 4) = *(u16 *)(menuControlVariables + 4) + 1;
        break;

    case 2:
        memset(&input, 0, sizeof(input));
        input.currentHeldInput = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
        input.newInput = Static_Stats_Tables.controllerInputs[0].newInput;
        input.processedInput = Static_Stats_Tables.controllerInputs[0].processedInput;

        if (gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }

        if (input.newInput & INPUT_BUTTON_A) {
            mainMenu_selectMode();
            lbl_80366158.titlePort = 0;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            break;
        }

        if (input.newInput & INPUT_BUTTON_B) {
            lbl_80366158.bootEntry = 2;
            Static_Stats_Tables.sceneAlive = 0;
            *(u16 *)(menuControlVariables + 4) = 6;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            break;
        }

        if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
            menuCursors[US_JP(1, 2)] = menuCursors[0];

            if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
                if (--menuCursors[0] < 0) {
                    menuCursors[0] = MAIN_MENU_OPTIONS - 1;
                }
            } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
                if (++menuCursors[0] == MAIN_MENU_OPTIONS) {
                    menuCursors[0] = 0;
                }
            }

            updateCharacterSelectProcessCode(0, 0x56);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        break;

    case 5:
        if (gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }
#if VERSION >= VERSION_US
        Static_Stats_Tables._4711[1] = menuCursors[0];
        Static_Stats_Tables._4711[2] = menuCursors[1];

        switch (Static_Stats_Tables.mainMenuOptionSelectedIndex) {
        case 0:
            fn_80021AC8();
            css_startScreenTasks();
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 3;
            break;
        case 2:
        case 3:
        case 4:
            *(u16 *)(menuControlVariables + 4) = 4;
            break;
        case 6:
            ((u8 *)&Static_Stats_Tables)[US_JP(0x48AF, 0x48AE)] = 1;
            ((u8 *)&Static_Stats_Tables)[US_JP(0x48B1, 0x48B0)] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 8;
            break;
        case 5:
            ((u8 *)&Static_Stats_Tables)[US_JP(0x48AF, 0x48AE)] = 1;
            ((u8 *)&Static_Stats_Tables)[US_JP(0x48B1, 0x48B0)] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 0xA;
            break;
        case 1:
            Static_Stats_Tables._4744[0x12] = 0;
            ((u8 *)&Static_Stats_Tables)[US_JP(0x48AF, 0x48AE)] = 1;
            ((u8 *)&Static_Stats_Tables)[US_JP(0x48B1, 0x48B0)] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 3;
            break;
        }

        Static_Stats_Tables.sceneAlive = 0;
#else
        switch (Static_Stats_Tables.mainMenuOptionSelectedIndex) {
        case 0:
            Static_Stats_Tables.sceneAlive = 0;
            fn_80021AC8();
            css_startScreenTasks();
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 3;
            break;
        case 2:
            Static_Stats_Tables.sceneAlive = 0;
            *(u16 *)(menuControlVariables + 4) = 4;
            break;
        case 3:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = 3;
            Static_Stats_Tables.sceneAlive = 0;
            *(u16 *)(menuControlVariables + 4) = 4;
            break;
        case 4:
            Static_Stats_Tables.sceneAlive = 0;
            *(u16 *)(menuControlVariables + 4) = 4;
            break;
        case 7:
            Static_Stats_Tables.sceneAlive = 0;
            ((u8 *)&Static_Stats_Tables)[0x48AE] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B0] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 8;
            break;
        case 5:
            Static_Stats_Tables.sceneAlive = 0;
            ((u8 *)&Static_Stats_Tables)[0x48AE] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B0] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 9;
            break;
        case 6:
            Static_Stats_Tables.sceneAlive = 0;
            ((u8 *)&Static_Stats_Tables)[0x48AE] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B0] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 0xA;
            break;
        case 1:
            Static_Stats_Tables.sceneAlive = 0;
            Static_Stats_Tables._4744[0x12] = 0;
            ((u8 *)&Static_Stats_Tables)[0x48AE] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B0] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            *(u16 *)(menuControlVariables + 4) = 3;
            break;
        }
#endif
        break;

    case 6:
        ((u8 *)&Static_Stats_Tables)[US_JP(0x48B4, 0x48B3)] = 0;
        lbl_803CBCE0[0] = 0;
        stopMenuMusic();
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        setMemoryStackRange(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
        changeScreenVariables(MENU_SCREEN_TITLE);
        lbl_2_bss_20[0] = 0;
        break;

    case 7:
        Static_Stats_Tables.sceneAlive = 0;
        changeScreenVariables(MENU_SCREEN_TITLE);
        ((u8 *)&Static_Stats_Tables)[US_JP(0x48B4, 0x48B3)] = 0;
        lbl_803CBCE0[0] = 0;
        break;

    case 3:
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
            setMemoryStackRange(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
            maybeLoadsGameSoundFiles();
            freeMemoryBlock(*(void **)&audioFileDescriptors[0x98]);
            changeScreenVariables(MENU_SCREEN_EXIT);
        }

        lbl_2_bss_20[0] = 0;
        break;

    case 4:
        ((u8 *)&Static_Stats_Tables)[US_JP(0x48AF, 0x48AE)] = 1;
        ((u8 *)&Static_Stats_Tables)[US_JP(0x48B1, 0x48B0)] = 1;
        *(u16 *)(menuControlVariables + 4) = 3;
        break;

    case 8:
        changeScreenVariables(MENU_SCREEN_OPTIONS);
        lbl_2_bss_20[0] = 0;
        break;

    case 9:
        stopMenuMusic();
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        setMemoryStackRange(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
        maybeLoadsGameSoundFiles();
        freeMemoryBlock(*(void **)&audioFileDescriptors[0x98]);
        changeScreenVariables(MENU_SCREEN_DICTIONARY);
        lbl_2_bss_20[0] = 0;
        break;

    case 10:
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        setMemoryStackRange(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
        changeScreenVariables(MENU_SCREEN_RECORDS);
        lbl_2_bss_20[0] = 0;
        break;
    }
}

// .text:0x00001DC8 size:0x168 mapped:0x80640E5C
#if VERSION >= VERSION_US
void mainMenu_selectMode(void) {
    switch (menuCursors[0]) {
    case 0:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 0;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
        break;
    case 1:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 1;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
        break;
    case 3:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 3;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        break;
    case 2:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 2;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        break;
    case 4:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 4;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        g_d_GameSettings.miniGameStadiumIndicator = 2;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        break;
    case 6:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 6;
        break;
    case 5:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 5;
        break;
    }

    *(u16 *)(menuControlVariables + 4) = 5;
    updateCharacterSelectProcessCode(0, 0x58);
}
#else
void mainMenu_selectMode(void) {
    switch (menuCursors[0]) {
    case 0:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 0;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 1:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 1;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 3:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 3;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 2:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 2;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 4:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 4;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        g_d_GameSettings.miniGameStadiumIndicator = 2;
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 7:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 7;
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 5:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 5;
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    case 6:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 6;
        *(u16 *)(menuControlVariables + 4) = 5;
        break;
    }

    updateCharacterSelectProcessCode(0, 0x58);
}
#endif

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
void fn_2_1D28(void) {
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
    s8 *ports = (s8 *)&g_PadInput;
    int i;
    int n;

    Static_Stats_Tables.playerNumberByPort[0] = 0;
    n = 1;

    for (i = 1; i < 4; i++) {
        if (ports[i * 0x20 + 8] != -1) {
            Static_Stats_Tables.playerNumberByPort[n++] = i;
        }
    }

    while (n < 4) {
        Static_Stats_Tables.playerNumberByPort[n++] = -1;
    }
}

// .text:0x00001800 size:0x288 mapped:0x80640894
void fn_2_1800(void) {
    controllerInputStruct input;

    memset(&input, 0, sizeof(input));
    input.currentHeldInput = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    input.newInput = Static_Stats_Tables.controllerInputs[0].newInput;
    input.processedInput = Static_Stats_Tables.controllerInputs[0].processedInput;

    if (gameSetUpStep.preventCursorMovement[0] != 0) {
        return;
    }

    if (input.newInput & INPUT_BUTTON_A) {
        mainMenu_selectMode();
        lbl_80366158.titlePort = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        return;
    }

    if (input.newInput & INPUT_BUTTON_B) {
        lbl_80366158.bootEntry = 2;
        Static_Stats_Tables.sceneAlive = 0;
        *(u16 *)(menuControlVariables + 4) = 6;
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        return;
    }

    if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
        menuCursors[US_JP(1, 2)] = menuCursors[0];

        if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
            if (--menuCursors[0] < 0) {
                menuCursors[0] = MAIN_MENU_OPTIONS - 1;
            }
        } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
            if (++menuCursors[0] == MAIN_MENU_OPTIONS) {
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
        mainMenu_selectMode();
        lbl_80366158.titlePort = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        return;
    }

    if (input.newInput & INPUT_BUTTON_B) {
        lbl_80366158.bootEntry = 2;
        Static_Stats_Tables.sceneAlive = 0;
        *(u16 *)(menuControlVariables + 4) = 6;
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        return;
    }

    if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
        menuCursors[US_JP(1, 2)] = menuCursors[0];

        if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
            if (--menuCursors[0] < 0) {
                menuCursors[0] = MAIN_MENU_OPTIONS - 1;
            }
        } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
            if (++menuCursors[0] == MAIN_MENU_OPTIONS) {
                menuCursors[0] = 0;
            }
        }

        updateCharacterSelectProcessCode(0, 0x56);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
}
