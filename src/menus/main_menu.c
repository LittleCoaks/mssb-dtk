#include "menus/main_menu.h"
#include "menus/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "game/challenge/star_mission_data.h"
#include "static/UnknownHomes_Static.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "musyx/musyx.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "Unknown/File_0x800204cc.h"
#include "Unknown/File_0x80035838.h"
#include "Unknown/File_0x800625a4.h"
#include "Unknown/mb_subfunc.h"
#include "Unknown/File_0x800acf14.h"

extern u32 lbl_803CB750[4];
extern GameSetUpStep gameSetUpStep;
extern u8 menuNumber[0x28];
extern u8 lbl_800EFBA4[0x10];
extern int menuCursors[0x16];
extern u8 *menuControlVariables;
extern u8 lbl_80366158[0x30];
extern u8 lineUpInfoStruct[0x48];
extern E(s16, CHAR_ID) lbl_2_data_E64[2][9];
extern E(s16, CHAR_ID) lbl_2_data_E88[18];
extern u8 lbl_2_bss_20[0x380];
extern u8 lbl_803CBCE0[0x8];
extern u8 cardCheck[0x5C];
extern u8 audioFileDescriptors[0x39C];
extern u8 superstarUnlocked[0x130];
extern u8 menuMusic[0x10];
extern u8 *currentDrawingItem;

void settingValuesTo0(void);
void initializeUnknown(void);
void fn_80062764(void *arg0);
int fn_80022B68(void);
void fn_2_12988(void);
int fn_800697B0(void);
void startMemoryCardCheck(void);
void startMenuMusic(void);
void *insertSceneTask(void (*func)(void), u32 priority);

void fn_2_74D8C(void);
void fn_80021AC8(void);
void relatedToTeamSelection4(void);
void fn_80062A74(void);
void fn_80035B50(int arg0);
void maybeLoadsGameSoundFiles(void);
void changeScreenVariables(u16 screen);

void fn_800670A0(u8 arg0);

extern u8 unlockableCharacter_noDupeNoGapCharID[0x8];

void fn_800684A4(void);
void fn_800649BC(void);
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
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
};
static MatchFileDescriptor lbl_2_data_454[1] = {
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
};
static MatchFileDescriptor lbl_2_data_464[1] = {
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
};
static MatchFileDescriptor lbl_2_data_474[13] = {
    { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC },
    { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 },
    { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 },
    { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 },
    { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C },
    { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 },
    { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC },
    { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 },
    { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC },
    { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C },
    { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC },
    { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 },
    { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 },
};


char lbl_2_data_544[7][0x20] = {
    "EXHIBITION", "CHALLENGE", "TOY FIELD", "MINI GAME", "TRAINING", "RECORD", "GAME OPTION",
};

// .text:0x00003204 size:0x38 mapped:0x80642298
void fn_2_3204(void) {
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
            fn_800649BC();
        }
        break;
    case 0xB:
    default:
        break;
    }
}

// .text:0x00002D1C size:0x2A4 mapped:0x80641DB0
void fn_2_2D1C(void) {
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
void fn_2_2BB8(void) {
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
        settingValuesTo0();

        switch (*(u16 *)(menuControlVariables + 6)) {
        case 8:
            lbl_2_bss_20[0] = 3;
            return;
        case 6:
        case 9:
        case 12:
            lbl_2_bss_20[0] = 0xC;
            return;
        case 15:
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

        if (*(u16 *)(menuControlVariables + 6) != 1) {
            fn_80062764(currentDrawingItem);
        }

        lbl_2_bss_20[0]++;
        break;

    case 1:
        lbl_2_bss_20[0] = state + 1;
        /* fallthrough */
    case 2:
        if (fn_80022B68() != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 3:
        fn_2_12988();
        lbl_2_bss_20[0]++;
        break;

    case 4:
        if (fn_800697B0() == 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 5:
        if (diskReadRelated(MenuCommonTexFiles_mainMenu, 6) != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 6:
        if (diskReadRelated(lbl_2_data_454, 9) != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 7:
        if (diskReadRelated(lbl_2_data_464, 0x12) != 0) {
            lbl_2_bss_20[0]++;
        }
        break;

    case 8:
        if (diskReadRelated(lbl_2_data_474, 0xF) != 0) {
            if (*(u16 *)(menuControlVariables + 6) == 1) {
                lbl_2_bss_20[0] = 0xB;
            } else {
                lbl_2_bss_20[0]++;
            }
        }
        break;

    case 9:
        if (((u8 *)&Static_Stats_Tables)[0x48B4] != 0) {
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
        if (*(u16 *)(menuControlVariables + 6) != 6 && menuMusic[4] == 0) {
            insertSceneTask(startMenuMusic, 0x1000);
        }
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
    u8 *p2;
    controllerInputStruct input;

    switch (*(u16 *)(menuControlVariables + 4)) {
    case 0:
        if (*(u16 *)(menuControlVariables + 6) < 5) {
            fn_2_1A88();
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
        fn_2_74D8C();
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
                changeScene(4, 6);
                break;
            case 2:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = 2;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
                changeScene(4, 6);
                break;
            case 4:
                Static_Stats_Tables.mainMenuOptionSelectedIndex = 4;
                g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
                g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
                g_d_GameSettings.miniGameStadiumIndicator = 2;
                changeScene(4, 6);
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
            lbl_80366158[0x27] = 0;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            break;
        }

        if (input.newInput & INPUT_BUTTON_B) {
            lbl_80366158[0x29] = 2;
            Static_Stats_Tables.sceneAlive = 0;
            *(u16 *)(menuControlVariables + 4) = 6;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            break;
        }

        if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
            menuCursors[1] = menuCursors[0];

            if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
                if (--menuCursors[0] < 0) {
                    menuCursors[0] = 6;
                }
            } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
                if (++menuCursors[0] == 7) {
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
        Static_Stats_Tables._4711[1] = menuCursors[0];
        Static_Stats_Tables._4711[2] = menuCursors[1];

        switch (Static_Stats_Tables.mainMenuOptionSelectedIndex) {
        case 0:
            fn_80021AC8();
            relatedToTeamSelection4();
            changeScene(3, 6);
            *(u16 *)(menuControlVariables + 4) = 3;
            break;
        case 2:
        case 3:
        case 4:
            *(u16 *)(menuControlVariables + 4) = 4;
            break;
        case 6:
            ((u8 *)&Static_Stats_Tables)[0x48AF] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B1] = 1;
            changeScene(3, 6);
            *(u16 *)(menuControlVariables + 4) = 8;
            break;
        case 5:
            ((u8 *)&Static_Stats_Tables)[0x48AF] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B1] = 1;
            changeScene(3, 6);
            *(u16 *)(menuControlVariables + 4) = 0xA;
            break;
        case 1:
            Static_Stats_Tables._4744[0x12] = 0;
            ((u8 *)&Static_Stats_Tables)[0x48AF] = 1;
            ((u8 *)&Static_Stats_Tables)[0x48B1] = 1;
            changeScene(3, 6);
            *(u16 *)(menuControlVariables + 4) = 3;
            break;
        }

        Static_Stats_Tables.sceneAlive = 0;
        break;

    case 6:
        ((u8 *)&Static_Stats_Tables)[0x48B4] = 0;
        lbl_803CBCE0[0] = 0;
        fn_80062A74();
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        fn_800AD054(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
        changeScreenVariables(1);
        lbl_2_bss_20[0] = 0;
        break;

    case 7:
        Static_Stats_Tables.sceneAlive = 0;
        changeScreenVariables(1);
        ((u8 *)&Static_Stats_Tables)[0x48B4] = 0;
        lbl_803CBCE0[0] = 0;
        break;

    case 3:
        Static_Stats_Tables.mode = g_d_GameSettings.GameModeSelected;
        Static_Stats_Tables.player2Ind = g_d_GameSettings.p2_CPU_match_code;
        g_d_GameSettings.exhibitionMatchInd = TRUE;

        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_EXHIBITION_GAME) {
            changeScreenVariables(9);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (cardCheck[0x47] != 0) {
                g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
                changeScreenVariables(0xC);
            } else {
                changeScreenVariables(0xF);
            }
        } else {
            fn_80062A74();
            fn_80035B50(0xF);
            fn_80035B50(0x12);
            fn_80035B50(9);
            fn_80035B50(6);
            fn_800AD054(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
            maybeLoadsGameSoundFiles();
            fn_800ACFB0(*(void **)&audioFileDescriptors[0x98]);
            changeScreenVariables(4);
        }

        lbl_2_bss_20[0] = 0;
        break;

    case 4:
        ((u8 *)&Static_Stats_Tables)[0x48AF] = 1;
        ((u8 *)&Static_Stats_Tables)[0x48B1] = 1;
        *(u16 *)(menuControlVariables + 4) = 3;
        break;

    case 8:
        changeScreenVariables(6);
        lbl_2_bss_20[0] = 0;
        break;

    case 9:
        fn_80062A74();
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        fn_800AD054(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
        maybeLoadsGameSoundFiles();
        fn_800ACFB0(*(void **)&audioFileDescriptors[0x98]);
        changeScreenVariables(7);
        lbl_2_bss_20[0] = 0;
        break;

    case 10:
        fn_80035B50(0xF);
        fn_80035B50(0x12);
        fn_80035B50(9);
        fn_80035B50(6);
        fn_800AD054(*(int *)&((u8 *)&Static_Stats_Tables)[0x46F0], *(int *)&((u8 *)&Static_Stats_Tables)[0x46F4]);
        changeScreenVariables(8);
        lbl_2_bss_20[0] = 0;
        break;
    }
}

// .text:0x00001DC8 size:0x168 mapped:0x80640E5C
void fn_2_1DC8(void) {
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
        changeScene(4, 6);
        break;
    case 2:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 2;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
        changeScene(4, 6);
        break;
    case 4:
        Static_Stats_Tables.mainMenuOptionSelectedIndex = 4;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        g_d_GameSettings.miniGameStadiumIndicator = 2;
        changeScene(4, 6);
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

// .text:0x00001DC4 size:0x4 mapped:0x80640E58
void fn_2_1DC4(void) {
    return;
}

// .text:0x00001D54 size:0x70 mapped:0x80640DE8
void fn_2_1D54(int *cursor, u8 port, int count) {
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
void fn_2_1BAC(void) {
    memset(&gameSetUpStep.stepFlags[0][0], 0, 0x54);
    gameSetUpStep.preventCursorMovement[1] = 0;
    gameSetUpStep.preventCursorMovement[0] = 0;
    memset(&g_MatchInfo, 0, 0x3A);
    memset(Static_Stats_Tables.charIsStarred, 0, sizeof(Static_Stats_Tables.charIsStarred));
    memset(menuNumber, 0, 0x28);
}

// .text:0x00001A88 size:0x124 mapped:0x80640B1C
void fn_2_1A88(void) {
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
            changeScene(4, 6);
            break;
        case 2:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = 2;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
            changeScene(4, 6);
            break;
        case 4:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = 4;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
            g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
            g_d_GameSettings.miniGameStadiumIndicator = 2;
            changeScene(4, 6);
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
        lbl_80366158[0x27] = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        return;
    }

    if (input.newInput & INPUT_BUTTON_B) {
        lbl_80366158[0x29] = 2;
        Static_Stats_Tables.sceneAlive = 0;
        *(u16 *)(menuControlVariables + 4) = 6;
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        return;
    }

    if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
        menuCursors[1] = menuCursors[0];

        if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
            if (--menuCursors[0] < 0) {
                menuCursors[0] = 6;
            }
        } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
            if (++menuCursors[0] == 7) {
                menuCursors[0] = 0;
            }
        }

        updateCharacterSelectProcessCode(0, 0x56);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
}

// .text:0x00001578 size:0x288 mapped:0x8064060C
void fn_2_1578(void) {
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
            changeScene(4, 6);
            break;
        case 2:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = 2;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
            changeScene(4, 6);
            break;
        case 4:
            Static_Stats_Tables.mainMenuOptionSelectedIndex = 4;
            g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
            g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
            g_d_GameSettings.miniGameStadiumIndicator = 2;
            changeScene(4, 6);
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
        lbl_80366158[0x27] = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        return;
    }

    if (input.newInput & INPUT_BUTTON_B) {
        lbl_80366158[0x29] = 2;
        Static_Stats_Tables.sceneAlive = 0;
        *(u16 *)(menuControlVariables + 4) = 6;
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        return;
    }

    if ((input.processedInput & INPUT_BUTTON_UP) || (input.processedInput & INPUT_BUTTON_DOWN)) {
        menuCursors[1] = menuCursors[0];

        if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_UP) {
            if (--menuCursors[0] < 0) {
                menuCursors[0] = 6;
            }
        } else if (Static_Stats_Tables.controllerInputs[0].processedInput & INPUT_BUTTON_DOWN) {
            if (++menuCursors[0] == 7) {
                menuCursors[0] = 0;
            }
        }

        updateCharacterSelectProcessCode(0, 0x56);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
}
