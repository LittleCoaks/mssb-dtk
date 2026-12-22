#define SQRT2_LINKAGE static
#include "menus/challenge/challenge_save_select.h"
#include "main/mcard/mcard_message_box.h"
#include "main/challenge/unlocks.h"
#include "static/menu_control.h"
#include "Dolphin/pad.h"
#include "main/text/text.h"
#include "game/character_stats.h"
#include "game/challenge/challenge_state.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800204cc.h"
#include "main/sound/File_0x80021410.h"
#include "main/sound/File_0x80062a50.h"
#include "main/system/memory_stack.h"
#include "main/team_management/orderchange.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "menus/system/menu_screen.h"
#include "main/file/assets.h"
#include "menus/character_select/css_work.h"
#include "main/mcard/save.h"

DebugMenuText lbl_2_data_1F4D8 = {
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

u8 lbl_2_data_1F79C[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

char lbl_2_data_1F7C4[6][0x20] = {
    "FIRST", "CONTINUE", "STRONG FIRST", "COPY", "DELETE", "CANCEL",
};

MatchFileDescriptor challengeMapTexturesFileDescriptor[1] = {
    { ASSET_TEX_CHALLENGE_MODE_MAP_AND_SPEECH_BUBBLES },
};
MatchFileDescriptor skyPanoramaFileDescriptorChallengeMap[1] = {
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
};

s16 saveSelectState;
extern SaveSelectWork lbl_2_bss_33FBCC;
extern u8 lbl_2_bss_33FB4C[];
extern MenuCursors menuCursors;
extern MenuControl *menuControlVariables;
extern u8 menuNumber[];
extern struct {
    u8 _0;
    u8 _1;
    u8 fieldingPosition;
    u8 _3;
} lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern u8 lbl_800EFBA4[];
extern struct {
    u8 _0[8];
    u16 label;
    u8 _A[6];
} menuHeaderScreens[];
extern SceneChangeState lbl_8037169C;

extern void saveSelect_initFileMenu(void);
extern void saveSelect_chooseFileOption(void);
extern void saveSelect_updateDelete(void);
extern void saveSelect_loadSavedTeam(void);
extern void saveSelect_initFileMenuScene(void);
extern void fn_2_82DE8(void);
extern void saveSelect_initFileScene(void);
extern void initMenuHeaderScene(void);
extern void fn_2_460EC(s32 team);
extern void fn_8003BF54(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_80035B50(int arg0);
extern void set803c5f77(void);
extern s32 exitMenu(u16 input);
extern void teamLogoDetermination(s32 team);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memset(void *dst, s32 val, u32 n);

#define SELECTED_FILE (Static_Stats_Tables._4744[0x10])
#define FILE_MODE (Static_Stats_Tables._4744[0x12])

static inline void copyCharacterStats(CharacterStats* dst, CharacterStats* src) {
    memcpy(dst, src, 0x1E);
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
}

static inline void saveSelect_startSave(s32 slot, s32 mode) {
    fn_8003BF54(0, 0, 0, 0, 1, 1, 2, slot, mode);
    currentDrawingItem->state = 0;
    saveSelectState = SAVE_SELECT_SAVING;
}

static inline void saveSelect_setScene(s32 mode) {
    g_MenuControl.sceneMode = mode;
    g_MenuControl.sceneState = 0;
}

static inline void saveSelect_finish(void) {
    lbl_2_bss_33FBCC.loadState = 0;
    menuCursors._50[0] = 0;
    saveSelectState = SAVE_SELECT_INIT;
    cardCheck.unk52 = 0;
    removeCurrentDrawingItem();
}

void saveSelect_update(void) {
    s32 v;
    s32 c;

    switch (*(u16 *)&saveSelectState) {
    case SAVE_SELECT_INIT:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        lbl_2_bss_33FBCC.copySource = -1;
        lbl_2_bss_33FBCC.closeScene = FALSE;
        menuCursors._50[1] = FILE_OPTION_FIRST;
        menuCursors._50[0] = 0;
        saveSelectState = SAVE_SELECT_OPEN;
        break;
    case SAVE_SELECT_OPEN:
        saveSelect_insertSceneTasks();
        g_MatchInfo.unk36 = 1;
        g_MatchInfo.unk37 = g_MatchInfo.unk38;
        g_MatchInfo.unk38 = 0;
        lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_OPEN;
        if (FILE_MODE == 1) {
            if (cardCheck.unk47 != 0) {
                saveSelectState = SAVE_SELECT_CLOSE_DELAY;
                break;
            }
            saveSelectState = SAVE_SELECT_ASK_SAVE;
        } else {
            saveSelectState = SAVE_SELECT_CHOOSE_FILE;
        }
        menuCursors._50[1] = superstarUnlocked[0xF6];
        break;
    case SAVE_SELECT_ASK_SAVE:
        v = g_MenuControl.sceneMode;
        if (v == 8 || v == 9) {
            if (v == 9) {
                cardCheck.unk52 = 3;
            } else {
                cardCheck.unk52 = 1;
            }
            saveSelect_startSave(superstarUnlocked[0xF6], 0);
        } else {
            fn_8004A34C(&cardCheck, 0, 0x34, 0, 0);
            cardCheck.unk52 = 2;
            saveSelectState = SAVE_SELECT_WAIT_ASK_SAVE;
        }
        break;
    case SAVE_SELECT_WAIT_ASK_SAVE:
        switch (cardCheck.result) {
        case 2:
            v = g_MenuControl.sceneMode;
            if (v == 9) {
                g_MatchInfo._39[0] = 1;
            } else if (v == 10) {
                g_Challenge.coins = 0;
            }
            saveSelect_startSave(superstarUnlocked[0xF6], 0);
            break;
        case 3:
        case 4:
            if (g_MenuControl.sceneMode == 10) {
                fn_8004A34C(&cardCheck, 0, 0x35, 0, 0);
                saveSelectState = SAVE_SELECT_WAIT_ASK_QUIT;
            } else {
                lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
                lbl_2_bss_33FBCC.copySource = -1;
                saveSelectState = SAVE_SELECT_CLOSE_TO_GO_BACK;
            }
            break;
        }
        break;
    case SAVE_SELECT_WAIT_ASK_QUIT:
        switch (cardCheck.result) {
        case 2:
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
            lbl_2_bss_33FBCC.copySource = -1;
            saveSelectState = SAVE_SELECT_CLOSE;
            break;
        case 3:
        case 4:
            saveSelectState = SAVE_SELECT_ASK_SAVE;
            break;
        }
        break;
    case SAVE_SELECT_CHOOSE_FILE:
        if (lbl_2_bss_33FBCC.anim != SAVE_SELECT_ANIM_OPEN && lbl_2_bss_33FBCC.menuAnimRunning == 0 && lbl_2_bss_33FBCC.animRunning == 0) {
            saveSelect_chooseFile();
        }
        break;
    case SAVE_SELECT_FILE_MENU:
        saveSelect_updateFileMenu();
        break;
    case SAVE_SELECT_CONFIRM_START:
        saveSelectState = SAVE_SELECT_CONFIRM;
        break;
    case SAVE_SELECT_CONFIRM:
        switch (exitMenu(Static_Stats_Tables.controllerInputs[0].newInput)) {
        case 0:
            break;
        case 1:
            set803c5f77();
            break;
        case 3:
            if (lbl_2_bss_33FBCC.copySource != -1) {
                fn_8003BF54(0, 0, 0, 0, 1, 1, 2, SELECTED_FILE, 2);
            } else {
                fn_8003BF54(0, 0, 0, 0, 1, 1, 2, SELECTED_FILE, 0);
            }
            currentDrawingItem->state = 0;
            saveSelectState = SAVE_SELECT_SAVING;
            break;
        case 2:
            set803c5f77();
            break;
        case 4:
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_COPY_CANCEL;
            lbl_2_bss_33FBCC.endedCopySource = lbl_2_bss_33FBCC.copySource;
            lbl_2_bss_33FBCC.copySource = -1;
            saveSelectState = SAVE_SELECT_CHOOSE_FILE;
            break;
        }
        break;
    case SAVE_SELECT_SAVING: {
        s16 choice = currentDrawingItem->state;
        if (choice == 0) {
            break;
        }
        if (FILE_MODE == 1) {
            switch (choice) {
            case 1:
                if (lbl_2_bss_33FBCC.copySource != -1) {
                    lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_COPY_CANCEL;
                    lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                    lbl_2_bss_33FBCC.endedCopySource = lbl_2_bss_33FBCC.copySource;
                    lbl_2_bss_33FBCC.copySource = -1;
                    saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                } else {
                    lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_SAVED;
                    lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                    lbl_2_bss_33FBCC.closeDelay = 100;
                    saveSelectState = SAVE_SELECT_CLOSE_DELAY;
                }
                break;
            case 0xB:
                if (lbl_2_bss_33FBCC.copySource != -1) {
                    lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                    saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                } else {
                    v = g_MenuControl.sceneMode;
                    if (v == 9) {
                        fn_8004A34C(&cardCheck, 0, 0x24, 0, 0);
                    } else if (v == 10) {
                        lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
                        saveSelectState = SAVE_SELECT_CLOSE_DELAY;
                        break;
                    } else {
                        fn_8004A34C(&cardCheck, 0, 0x1C, 0, 0);
                    }
                    saveSelectState = SAVE_SELECT_WAIT_SAVE_FAILED;
                }
                break;
            default:
                if (cardCheck.unk52 == 2) {
                    saveSelectState = SAVE_SELECT_ASK_SAVE;
                } else if (cardCheck.unk52 == 4) {
                    lbl_2_bss_33FBCC.closeFileMenu = TRUE;
                    saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                } else if (cardCheck.unk52 == 1 || cardCheck.unk52 == 3) {
                    lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_SAVED;
                    lbl_2_bss_33FBCC.closeDelay = 100;
                    saveSelectState = SAVE_SELECT_CLOSE_DELAY;
                } else {
                    saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                }
                lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                break;
            }
        } else {
            switch (choice) {
            case 1:
                if (lbl_2_bss_33FBCC.copySource != -1) {
                    if (lbl_2_bss_33FBCC.selectedOption == FILE_OPTION_DELETE) {
                        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                        lbl_2_bss_33FBCC.closeFileMenu = TRUE;
                    } else {
                        lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_COPIED;
                        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                    }
                    lbl_2_bss_33FBCC.endedCopySource = lbl_2_bss_33FBCC.copySource;
                    lbl_2_bss_33FBCC.copySource = -1;
                    saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                } else if (lbl_2_bss_33FBCC.exitKind == SAVE_SELECT_EXIT_CONTINUE) {
                    lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
                    lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                    menuNumber[0x26] = 1;
                    lbl_2_bss_33FBCC.closeFileMenu = TRUE;
                    saveSelectState = SAVE_SELECT_CLOSE;
                } else {
                    lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
                    lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                    lbl_2_bss_33FBCC.closeFileMenu = TRUE;
                    saveSelectState = SAVE_SELECT_CLOSE;
                    lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_INIT;
                }
                break;
            default:
                lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
                if (lbl_2_bss_33FBCC.copySource != -1) {
                    lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_COPY_CANCEL;
                    lbl_2_bss_33FBCC.endedCopySource = lbl_2_bss_33FBCC.copySource;
                    lbl_2_bss_33FBCC.copySource = -1;
                }
                lbl_2_bss_33FBCC.closeFileMenu = TRUE;
                saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                break;
            }
        }
        break;
    }
    case SAVE_SELECT_CLOSE:
        if (lbl_2_bss_33FBCC.animRunning != 1 && lbl_8037169C.covered != 0) {
            saveSelectState = SAVE_SELECT_LEAVE;
        }
        break;
    case SAVE_SELECT_LEAVE:
        if (FILE_MODE == 0) {
            fn_80035B50(8);
            switch ((s32)lbl_2_bss_33FBCC.exitKind) {
            case SAVE_SELECT_EXIT_NEW_GAME:
                changeMenuScreen(MENU_SCREEN_STADIUM_SELECT);
                break;
            case SAVE_SELECT_EXIT_CONTINUE:
                stopMenuMusic();
                fn_80035B50(0xF);
                fn_80035B50(0x12);
                fn_80035B50(9);
                fn_80035B50(6);
                setMemoryStackRange((u32)Static_Stats_Tables._46E8[2], (u32)Static_Stats_Tables._46E8[3]);
                maybeLoadsGameSoundFiles();
                freeMemoryBlock(audioFileDescriptors.files[0x25]);
                changeMenuScreen(MENU_SCREEN_CHALLENGE);
                break;
            case 2:
                break;
            }
            lbl_2_bss_33FBCC.exitKind = SAVE_SELECT_EXIT_NEW_GAME;
            saveSelect_setScene(1);
        } else {
            fn_80035B50(6);
            fn_80035B50(8);
            if (g_MenuControl.sceneMode == 8) {
                changeMenuScreen(MENU_SCREEN_CHALLENGE);
            } else {
                changeMenuScreen(MENU_SCREEN_MAIN_MENU);
            }
            menuNumber[0x26] = 1;
        }
        saveSelect_finish();
        break;
    case SAVE_SELECT_CLOSE_TO_GO_BACK:
        if (lbl_2_bss_33FBCC.animRunning != 1 && lbl_8037169C.covered != 0) {
            saveSelectState = SAVE_SELECT_GO_BACK;
        }
        break;
    case SAVE_SELECT_GO_BACK:
        menuNumber[0x26] = 1;
        Static_Stats_Tables._48AF[0] = 1;
        if (FILE_MODE == 0) {
            fn_80035B50(8);
            changeMenuScreen(MENU_SCREEN_MAIN_MENU);
            saveSelect_setScene(1);
        } else {
            fn_80035B50(6);
            fn_80035B50(8);
            if (g_MenuControl.sceneMode != 10) {
                saveSelect_setScene(8);
                changeMenuScreen(MENU_SCREEN_CHALLENGE);
            } else {
                saveSelect_setScene(9);
                changeMenuScreen(MENU_SCREEN_MAIN_MENU);
            }
        }
        saveSelect_finish();
        break;
    case SAVE_SELECT_WAIT_MESSAGE:
        if (cardCheck.result != 0) {
            switch (cardCheck.result) {
            case 2:
            case 3:
                saveSelectState = SAVE_SELECT_CHOOSE_FILE;
                break;
            }
        }
        break;
    case SAVE_SELECT_CLOSE_DELAY:
        if (lbl_2_bss_33FBCC.animRunning != 1) {
            if (lbl_2_bss_33FBCC.closeDelay > 0) {
                lbl_2_bss_33FBCC.closeDelay = lbl_2_bss_33FBCC.closeDelay - 1;
            } else {
                lbl_2_bss_33FBCC.closeDelay = 0;
                lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
                saveSelectState = SAVE_SELECT_CLOSE;
            }
        }
        break;
    case SAVE_SELECT_WAIT_STRONG_FIRST:
        switch (cardCheck.result) {
        case 1:
        case 2:
            applyLoadedSaveData(2, SELECTED_FILE);
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
            lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
            lbl_2_bss_33FBCC.closeFileMenu = TRUE;
            saveSelectState = SAVE_SELECT_CLOSE;
            break;
        }
        break;
    case SAVE_SELECT_WAIT_SAVE_FAILED:
        switch (cardCheck.result) {
        case 2:
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
            saveSelectState = SAVE_SELECT_CLOSE_DELAY;
            break;
        case 3:
        case 4:
            saveSelect_startSave(superstarUnlocked[0xF6], 0);
            break;
        }
        break;
    }
}

void fn_2_5268C(void) {
    return;
}

void saveSelect_start(u32 priority) {
    insertSceneTask(saveSelect_update, priority);
    Static_Stats_Tables._472B = g_d_GameSettings._06;
}

void saveSelect_chooseFile(void) {
    u16 buf[3];
    s32 idx = menuCursors._50[0];

    memset(buf, 0, 6);
    buf[0] = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    buf[1] = Static_Stats_Tables.controllerInputs[0].newInput;
    buf[2] = Static_Stats_Tables.controllerInputs[0].processedInput;

    if (buf[1] & PAD_BUTTON_UP) {
        if (--idx < 0) {
            idx = SAVE_CHALLENGE_SLOTS - 1;
        }
        if (lbl_2_bss_33FBCC.copySource != -1 && idx == SELECTED_FILE) {
            if (--idx < 0) {
                idx = SAVE_CHALLENGE_SLOTS - 1;
            }
        }
        lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CURSOR;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (buf[1] & PAD_BUTTON_DOWN) {
        if (++idx == SAVE_CHALLENGE_SLOTS) {
            idx = 0;
        }
        if (lbl_2_bss_33FBCC.copySource != -1 && idx == SELECTED_FILE) {
            if (++idx == SAVE_CHALLENGE_SLOTS) {
                idx = 0;
            }
        }
        lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CURSOR;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (buf[1] & PAD_BUTTON_A) {
        u8 mode = FILE_MODE;

        SELECTED_FILE = idx;
        superstarUnlocked[0xF6] = idx;
        if (mode == 0 && lbl_2_bss_33FBCC.copySource == -1) {
            lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_INIT;
            menuCursors._50[1] = FILE_OPTION_FIRST;
            saveSelectState = SAVE_SELECT_FILE_MENU;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (mode == 1 || lbl_2_bss_33FBCC.copySource != -1) {
            if (lbl_2_bss_33FBCC.copySource != -1) {
                if (lbl_80354768.challengeSlotUsed[idx] != 0) {
                    fn_8004A34C((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x29, 0, 0);
                    sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                    saveSelectState = SAVE_SELECT_CONFIRM_START;
                } else {
                    fn_8003BF54(0, 0, 0, 0, 1, 1, 2, (u8)idx, 2);
                    sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                    currentDrawingItem->state = 0;
                    saveSelectState = SAVE_SELECT_SAVING;
                }
            } else {
                fn_8004A34C((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x1B, 0, 0);
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                saveSelectState = SAVE_SELECT_CONFIRM_START;
            }
        }
    } else if (buf[1] & PAD_BUTTON_B) {
        if (lbl_2_bss_33FBCC.copySource != -1) {
            lbl_2_bss_33FBCC.endedCopySource = lbl_2_bss_33FBCC.copySource;
            lbl_2_bss_33FBCC.copySource = -1;
            saveSelectState = SAVE_SELECT_FILE_MENU;
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_COPY_CANCEL;
            cardCheck.unk52 = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        } else {
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            lbl_2_bss_33FBCC.copySource = -1;
            saveSelectState = SAVE_SELECT_CLOSE_TO_GO_BACK;
        }
    }
    menuCursors._50[0] = idx;
}

void saveSelect_insertSceneTasks(void) {
    s32 screen;

    if (menuControlVariables->previousScene == MENU_SCREEN_MAIN_MENU || menuControlVariables->previousScene == MENU_SCREEN_CHALLENGE) {
        insertSceneTask(initMenuHeaderScene, 0);
        insertSceneTask(fn_2_82DE8, 0x3000);
    }
    if (FILE_MODE == 0) {
        screen = 0xB;
    } else {
        menuNumber[3] = Static_Stats_Tables._4711[0];
        screen = 0x10;
    }
    menuNumber[0] = screen;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = menuHeaderScreens[screen].label;
    insertSceneTask(saveSelect_initFileScene, 0x3000);
}

void saveSelect_updateFileMenu(void) {
    switch (lbl_2_bss_33FBCC.fileMenuState) {
    case FILE_MENU_INIT:
        saveSelect_initFileMenu();
        insertSceneTask(saveSelect_initFileMenuScene, 0x3000);
        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_OPEN;
        lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_CHOOSE;
        break;
    case FILE_MENU_CHOOSE:
        if (lbl_2_bss_33FBCC.menuAnim != FILE_MENU_ANIM_OPEN) {
            saveSelect_chooseFileOption();
        }
        break;
    case FILE_MENU_LEAVE:
        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
        lbl_2_bss_33FBCC.closeFileMenu = TRUE;
        lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_INIT;
        saveSelectState = SAVE_SELECT_CLOSE;
        break;
    case FILE_MENU_BACK:
        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
        saveSelectState = SAVE_SELECT_CHOOSE_FILE;
        lbl_2_bss_33FBCC.closeFileMenu = TRUE;
        lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_INIT;
        break;
    case FILE_MENU_DELETE:
        saveSelect_updateDelete();
        break;
    }
}

void saveSelect_chooseFileOption(void) {
    u16 buf[3];
    s32 state = menuCursors._50[1];
    s32 idx = menuCursors._50[0];

    memset(buf, 0, 6);
    buf[0] = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    buf[1] = Static_Stats_Tables.controllerInputs[0].newInput;
    buf[2] = Static_Stats_Tables.controllerInputs[0].processedInput;
    if (lbl_2_bss_33FBCC.menuAnimRunning != 0) {
        buf[2] = 0;
        buf[1] = 0;
        buf[0] = 0;
    }

    if (buf[1] & PAD_BUTTON_A) {
        switch (state) {
        case FILE_OPTION_FIRST:
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
            memset((u8 *)&lbl_80354768.challenge[SELECTED_FILE] + 0xAF8, 0, 0xB10);
            memcpy(&g_Challenge, &lbl_80354768.challenge[SELECTED_FILE], sizeof(ChallengeState));
            superstarUnlocked[0xF6] = idx;
            lbl_2_bss_33FBCC.exitKind = SAVE_SELECT_EXIT_NEW_GAME;
            lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_LEAVE;
            break;
        case FILE_OPTION_CONTINUE:
            applyLoadedSaveData(2, SELECTED_FILE);
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_CLOSE;
            lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
            menuNumber[0x26] = 1;
            saveSelect_loadSavedTeam();
            superstarUnlocked[0xF6] = idx;
            lbl_2_bss_33FBCC.exitKind = SAVE_SELECT_EXIT_CONTINUE;
            lbl_2_bss_33FBCC.closeFileMenu = TRUE;
            saveSelectState = SAVE_SELECT_CLOSE;
            break;
        case FILE_OPTION_STRONG_FIRST:
            if (lbl_80354768.challenge[SELECTED_FILE].inProgress != 0) {
                fn_8004A34C(&cardCheck, 0, 0x38, 0, 0);
            } else {
                fn_8004A34C(&cardCheck, 0, 0x37, 0, 0);
            }
            superstarUnlocked[0xF6] = idx;
            lbl_2_bss_33FBCC.exitKind = SAVE_SELECT_EXIT_NEW_GAME;
            saveSelectState = SAVE_SELECT_WAIT_STRONG_FIRST;
            break;
        case FILE_OPTION_COPY: {
            lbl_2_bss_33FBCC.copySource = SELECTED_FILE;
            lbl_2_bss_33FBCC.selectedOption = FILE_OPTION_COPY;
            memcpy(&g_Challenge, &lbl_80354768.challenge[lbl_2_bss_33FBCC.copySource], sizeof(ChallengeState));
            cardCheck.unk52 = 5;
            if (++menuCursors._50[0] == SAVE_CHALLENGE_SLOTS) {
                menuCursors._50[0] = 0;
            }
            lbl_2_bss_33FBCC.shownFile = menuCursors._50[0];
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_COPY_START;
            lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_BACK;
            break;
        }
        case FILE_OPTION_DELETE:
            lbl_2_bss_33FBCC.copySource = SELECTED_FILE;
            lbl_2_bss_33FBCC.selectedOption = FILE_OPTION_DELETE;
            lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_DELETE;
            break;
        case FILE_OPTION_CANCEL:
            lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_BACK;
            break;
        }
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
    } else if (buf[1] & PAD_BUTTON_B) {
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        lbl_2_bss_33FBCC.fileMenuState = FILE_MENU_BACK;
    } else if (buf[2] & PAD_BUTTON_UP) {
        lbl_2_bss_33FBCC.previousOption = state;
        do {
            if (--state < 0) {
                state = NUM_FILE_OPTIONS - 1;
            }
        } while (lbl_2_bss_33FBCC.optionEnabled[state] == 0);
        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CURSOR;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (buf[2] & PAD_BUTTON_DOWN) {
        lbl_2_bss_33FBCC.previousOption = state;
        do {
            if (++state == NUM_FILE_OPTIONS) {
                state = 0;
            }
        } while (lbl_2_bss_33FBCC.optionEnabled[state] == 0);
        lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CURSOR;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    menuCursors._50[1] = state;
}

void saveSelect_updateDelete(void) {
    switch (lbl_2_bss_33FBCC.deleteState) {
    case 0:
        if (lbl_2_bss_33FBCC.deleteConfirmCount == 0) {
            fn_8004A34C((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x2E, 0, 0);
        } else {
            fn_8004A34C((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x2F, 0, 0);
        }
        lbl_2_bss_33FBCC.deleteState = 1;
        break;
    case 1:
        lbl_2_bss_33FBCC.deleteState = 2;
        break;
    case 2:
        switch (exitMenu(Static_Stats_Tables.controllerInputs[0].newInput)) {
        case 0:
            break;
        case 1:
            set803c5f77();
            break;
        case 3:
            if (++lbl_2_bss_33FBCC.deleteConfirmCount == 2) {
                fn_2_460EC(SELECTED_FILE);
                fn_8003BF54(0, 0, 0, 0, 1, 5, 3, SELECTED_FILE, 3);
                cardCheck.unk52 = 4;
                currentDrawingItem->state = 0;
                lbl_2_bss_33FBCC.deleteConfirmCount = 0;
                lbl_2_bss_33FBCC.deleteState = 3;
            } else {
                lbl_2_bss_33FBCC.deleteState = 0;
            }
            break;
        case 2:
            set803c5f77();
            break;
        case 4:
            lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
            lbl_2_bss_33FBCC.closeFileMenu = TRUE;
            lbl_2_bss_33FBCC.copySource = -1;
            lbl_2_bss_33FBCC.deleteState = 0;
            lbl_2_bss_33FBCC.deleteConfirmCount = 0;
            saveSelectState = SAVE_SELECT_CHOOSE_FILE;
            break;
        }
        break;
    case 3:
        if (currentDrawingItem->state != 0) {
            lbl_2_bss_33FBCC.anim = SAVE_SELECT_ANIM_DELETED;
            lbl_2_bss_33FBCC.menuAnim = FILE_MENU_ANIM_CLOSE;
            lbl_2_bss_33FBCC.closeFileMenu = TRUE;
            lbl_2_bss_33FBCC.copySource = -1;
            lbl_2_bss_33FBCC.deleteState = 0;
            lbl_2_bss_33FBCC.deleteConfirmCount = 0;
            saveSelectState = SAVE_SELECT_CHOOSE_FILE;
        }
        break;
    }
}

void saveSelect_insertFileMenuTask(void) {
    insertSceneTask(saveSelect_initFileMenuScene, 0x3000);
}

void saveSelect_initFileMenu(void) {
    if (lbl_80354768.challenge[superstarUnlocked[0xF6]].fileCleared != 0) {
        if (lbl_80354768.challenge[SELECTED_FILE].inProgress != 0) {
            menuCursors._50[1] = FILE_OPTION_CONTINUE;
            lbl_2_bss_33FBCC.menuKind = FILE_MENU_CLEARED_IN_PROGRESS;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_FIRST] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CONTINUE] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_STRONG_FIRST] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_COPY] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_DELETE] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CANCEL] = 1;
        } else {
            menuCursors._50[1] = FILE_OPTION_STRONG_FIRST;
            lbl_2_bss_33FBCC.menuKind = FILE_MENU_CLEARED;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_FIRST] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CONTINUE] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_STRONG_FIRST] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_COPY] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_DELETE] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CANCEL] = 1;
        }
    } else {
        if (lbl_80354768.challenge[SELECTED_FILE].inProgress != 0) {
            menuCursors._50[1] = FILE_OPTION_CONTINUE;
            lbl_2_bss_33FBCC.menuKind = FILE_MENU_IN_PROGRESS;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_FIRST] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CONTINUE] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_STRONG_FIRST] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_COPY] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_DELETE] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CANCEL] = 1;
        } else {
            menuCursors._50[1] = FILE_OPTION_FIRST;
            lbl_2_bss_33FBCC.menuKind = FILE_MENU_EMPTY_FILE;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_FIRST] = 1;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CONTINUE] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_STRONG_FIRST] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_COPY] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_DELETE] = 0;
            lbl_2_bss_33FBCC.optionEnabled[FILE_OPTION_CANCEL] = 1;
        }
    }
}

void saveSelect_loadSavedTeam(void) {
    CharacterStats *src;
    s32 i;
    CharacterStats *dst;
    E(s8, CHAR_ID) charID;

    Static_Stats_Tables.captainSelectedID[0] = g_Challenge.captainCharID;
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        cursorPositions.roster.rosterCharID[0][i] = g_Challenge.savedLineup[i].charID;
        charID = cursorPositions.roster.rosterCharID[0][i];
        src = &Static_Stats_Tables.characterStats[charID / PLAYERS_PER_TEAM][charID % PLAYERS_PER_TEAM];
        dst = &inMemRoster[0][i];
        copyCharacterStats(dst, src);
        lineUpInfoStruct[0][i]._1 = i;
        lineUpInfoStruct[0][i]._0 = i;
        cursorPositions.roster.positionSwapMapping[0][i] = g_Challenge.savedLineup[i].fieldingPosition;
        lineUpInfoStruct[0][i].fieldingPosition = g_Challenge.savedLineup[i].fieldingPosition;
    }
    teamLogoDetermination(0);
}
