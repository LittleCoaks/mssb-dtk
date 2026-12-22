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

s16 lbl_2_bss_9E08;
extern u8 lbl_2_bss_33FBCC[];
extern u8 lbl_2_bss_33FB4C[];
extern u8 menuCursors[];
extern MenuControl *menuControlVariables;
extern u8 menuNumber[];
extern struct {
    u8 _0;
    u8 _1;
    u8 fieldingPosition;
    u8 _3;
} lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern u8 menuFxVolumes[];
extern u8 lbl_80354768[];
extern struct {
    u8 _0[8];
    u16 label;
    u8 _A[6];
} menuHeaderScreens[];
extern SceneChangeState sceneTransition;

extern void fn_2_51890(void);
extern void fn_2_51C58(void);
extern void fn_2_51A1C(void);
extern void fn_2_5163C(void);
extern void fn_2_89F70(void);
extern void fn_2_82DE8(void);
extern void fn_2_8ABFC(void);
extern void initMenuHeaderScene(void);
extern void fn_2_460EC(s32 team);
extern void startMemoryCardTask(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void applyLoadedSaveData(s32, s32);
extern void freeUIContainer(int arg0);
extern void messageBox_close(void);
extern s32 messageBox_handleInput(u16 input);
extern void teamLogoDetermination(s32 team);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memset(void *dst, s32 val, u32 n);

#define SELECTED_FILE (Static_Stats_Tables._4744[0x10])
#define FILE_MODE (Static_Stats_Tables._4744[0x12])
#define B33(off) (lbl_2_bss_33FBCC[off])
#define B33_S8(off) (((s8 *)lbl_2_bss_33FBCC)[off])
#define B33_U16(off) (*(u16 *)(lbl_2_bss_33FBCC + (off)))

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

static inline void fn_2_52690_startSave(s32 slot, s32 mode) {
    startMemoryCardTask(0, 0, 0, 0, 1, 1, 2, slot, mode);
    currentDrawingItem->state = 0;
    lbl_2_bss_9E08 = 9;
}

static inline void fn_2_52690_setScene(s32 mode) {
    g_MenuControl.sceneMode = mode;
    g_MenuControl.sceneState = 0;
}

static inline void fn_2_52690_finish(void) {
    B33_U16(0) = 0;
    *(s32 *)(menuCursors + 0x50) = 0;
    lbl_2_bss_9E08 = 0;
    cardCheck.menuContext = 0;
    removeCurrentDrawingItem();
}

void fn_2_52690(void) {
    s32 v;
    s32 c;

    switch (*(u16 *)&lbl_2_bss_9E08) {
    case 0:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        B33_S8(0xF) = -1;
        B33(0x1A) = 0;
        *(s32 *)(menuCursors + 0x54) = 0;
        *(s32 *)(menuCursors + 0x50) = 0;
        lbl_2_bss_9E08 = 1;
        break;
    case 1:
        fn_2_52198();
        g_MatchInfo.menuBackgroundChanged = 1;
        g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
        g_MatchInfo.menuBackground = 0;
        B33(0x17) = 0x49;
        if (FILE_MODE == 1) {
            if (cardCheck.cardDeclined != 0) {
                lbl_2_bss_9E08 = 0xF;
                break;
            }
            lbl_2_bss_9E08 = 2;
        } else {
            lbl_2_bss_9E08 = 5;
        }
        *(s32 *)(menuCursors + 0x54) = superstarUnlocked[0xF6];
        break;
    case 2:
        v = g_MenuControl.sceneMode;
        if (v == 8 || v == 9) {
            if (v == 9) {
                cardCheck.menuContext = 3;
            } else {
                cardCheck.menuContext = 1;
            }
            fn_2_52690_startSave(superstarUnlocked[0xF6], 0);
        } else {
            mcardShowMessage(&cardCheck, 0, 0x34, 0, 0);
            cardCheck.menuContext = 2;
            lbl_2_bss_9E08 = 3;
        }
        break;
    case 3:
        switch (cardCheck.result) {
        case 2:
            v = g_MenuControl.sceneMode;
            if (v == 9) {
                g_MatchInfo._39[0] = 1;
            } else if (v == 10) {
                g_Challenge._43BC = 0;
            }
            fn_2_52690_startSave(superstarUnlocked[0xF6], 0);
            break;
        case 3:
        case 4:
            if (g_MenuControl.sceneMode == 10) {
                mcardShowMessage(&cardCheck, 0, 0x35, 0, 0);
                lbl_2_bss_9E08 = 4;
            } else {
                B33(0x17) = 0x4A;
                B33_S8(0xF) = -1;
                lbl_2_bss_9E08 = 0xE;
            }
            break;
        }
        break;
    case 4:
        switch (cardCheck.result) {
        case 2:
            B33(0x17) = 0x4A;
            B33_S8(0xF) = -1;
            lbl_2_bss_9E08 = 0xA;
            break;
        case 3:
        case 4:
            lbl_2_bss_9E08 = 2;
            break;
        }
        break;
    case 5:
        if (B33(0x17) != 0x49 && B33(0x21) == 0 && B33(0x19) == 0) {
            fn_2_52260();
        }
        break;
    case 6:
        fn_2_520A4();
        break;
    case 7:
        lbl_2_bss_9E08 = 8;
        break;
    case 8:
        switch (messageBox_handleInput(Static_Stats_Tables.controllerInputs[0].newInput)) {
        case 0:
            break;
        case 1:
            messageBox_close();
            break;
        case 3:
            if (B33_S8(0xF) != -1) {
                startMemoryCardTask(0, 0, 0, 0, 1, 1, 2, SELECTED_FILE, 2);
            } else {
                startMemoryCardTask(0, 0, 0, 0, 1, 1, 2, SELECTED_FILE, 0);
            }
            currentDrawingItem->state = 0;
            lbl_2_bss_9E08 = 9;
            break;
        case 2:
            messageBox_close();
            break;
        case 4:
            B33(0x17) = 0x4E;
            B33_S8(0x10) = B33_S8(0xF);
            B33_S8(0xF) = -1;
            lbl_2_bss_9E08 = 5;
            break;
        }
        break;
    case 9: {
        s16 choice = currentDrawingItem->state;
        if (choice == 0) {
            break;
        }
        if (FILE_MODE == 1) {
            switch (choice) {
            case 1:
                if (B33_S8(0xF) != -1) {
                    B33(0x17) = 0x4E;
                    B33(0x22) = 0x52;
                    B33_S8(0x10) = B33_S8(0xF);
                    B33_S8(0xF) = -1;
                    lbl_2_bss_9E08 = 5;
                } else {
                    B33(0x17) = 0x4B;
                    B33(0x22) = 0x52;
                    B33(0x16) = 100;
                    lbl_2_bss_9E08 = 0xF;
                }
                break;
            case 0xB:
                if (B33_S8(0xF) != -1) {
                    B33(0x22) = 0x52;
                    lbl_2_bss_9E08 = 5;
                } else {
                    v = g_MenuControl.sceneMode;
                    if (v == 9) {
                        mcardShowMessage(&cardCheck, 0, 0x24, 0, 0);
                    } else if (v == 10) {
                        B33(0x17) = 0x4A;
                        lbl_2_bss_9E08 = 0xF;
                        break;
                    } else {
                        mcardShowMessage(&cardCheck, 0, 0x1C, 0, 0);
                    }
                    lbl_2_bss_9E08 = 0x11;
                }
                break;
            default:
                if (cardCheck.menuContext == 2) {
                    lbl_2_bss_9E08 = 2;
                } else if (cardCheck.menuContext == 4) {
                    B33(0xE) = 1;
                    lbl_2_bss_9E08 = 5;
                } else if (cardCheck.menuContext == 1 || cardCheck.menuContext == 3) {
                    B33(0x17) = 0x4B;
                    B33(0x16) = 100;
                    lbl_2_bss_9E08 = 0xF;
                } else {
                    lbl_2_bss_9E08 = 5;
                }
                B33(0x22) = 0x52;
                break;
            }
        } else {
            switch (choice) {
            case 1:
                if (B33_S8(0xF) != -1) {
                    if (B33(0x15) == 4) {
                        B33(0x22) = 0x52;
                        B33(0xE) = 1;
                    } else {
                        B33(0x17) = 0x4F;
                        B33(0x22) = 0x52;
                    }
                    B33_S8(0x10) = B33_S8(0xF);
                    B33_S8(0xF) = -1;
                    lbl_2_bss_9E08 = 5;
                } else if (B33(6) == 1) {
                    B33(0x17) = 0x4A;
                    B33(0x22) = 0x52;
                    menuNumber[0x26] = 1;
                    B33(0xE) = 1;
                    lbl_2_bss_9E08 = 0xA;
                } else {
                    B33(0x17) = 0x4A;
                    B33(0x22) = 0x52;
                    B33(0xE) = 1;
                    lbl_2_bss_9E08 = 0xA;
                    B33_U16(2) = 0;
                }
                break;
            default:
                B33(0x22) = 0x52;
                if (B33_S8(0xF) != -1) {
                    B33(0x17) = 0x4E;
                    B33_S8(0x10) = B33_S8(0xF);
                    B33_S8(0xF) = -1;
                }
                B33(0xE) = 1;
                lbl_2_bss_9E08 = 5;
                break;
            }
        }
        break;
    }
    case 10:
        if (B33(0x19) != 1 && sceneTransition.covered != 0) {
            lbl_2_bss_9E08 = 0xB;
        }
        break;
    case 11:
        if (FILE_MODE == 0) {
            freeUIContainer(8);
            switch ((s32)B33(6)) {
            case 0:
                changeMenuScreen(MENU_SCREEN_STADIUM_SELECT);
                break;
            case 1:
                stopMenuMusic();
                freeUIContainer(0xF);
                freeUIContainer(0x12);
                freeUIContainer(9);
                freeUIContainer(6);
                setMemoryStackRange((u32)Static_Stats_Tables._46E8[2], (u32)Static_Stats_Tables._46E8[3]);
                popAllButCommonSoundGroup();
                freeMemoryBlock(audioFileDescriptors.files[0x25]);
                changeMenuScreen(MENU_SCREEN_CHALLENGE);
                break;
            case 2:
                break;
            }
            B33(6) = 0;
            fn_2_52690_setScene(1);
        } else {
            freeUIContainer(6);
            freeUIContainer(8);
            if (g_MenuControl.sceneMode == 8) {
                changeMenuScreen(MENU_SCREEN_CHALLENGE);
            } else {
                changeMenuScreen(MENU_SCREEN_MAIN_MENU);
            }
            menuNumber[0x26] = 1;
        }
        fn_2_52690_finish();
        break;
    case 14:
        if (B33(0x19) != 1 && sceneTransition.covered != 0) {
            lbl_2_bss_9E08 = 0xD;
        }
        break;
    case 13:
        menuNumber[0x26] = 1;
        Static_Stats_Tables._48AF[0] = 1;
        if (FILE_MODE == 0) {
            freeUIContainer(8);
            changeMenuScreen(MENU_SCREEN_MAIN_MENU);
            fn_2_52690_setScene(1);
        } else {
            freeUIContainer(6);
            freeUIContainer(8);
            if (g_MenuControl.sceneMode != 10) {
                fn_2_52690_setScene(8);
                changeMenuScreen(MENU_SCREEN_CHALLENGE);
            } else {
                fn_2_52690_setScene(9);
                changeMenuScreen(MENU_SCREEN_MAIN_MENU);
            }
        }
        fn_2_52690_finish();
        break;
    case 12:
        if (cardCheck.result != 0) {
            switch (cardCheck.result) {
            case 2:
            case 3:
                lbl_2_bss_9E08 = 5;
                break;
            }
        }
        break;
    case 15:
        if (B33(0x19) != 1) {
            if (B33_S8(0x16) > 0) {
                B33(0x16) = B33(0x16) - 1;
            } else {
                B33(0x16) = 0;
                B33(0x17) = 0x4A;
                lbl_2_bss_9E08 = 0xA;
            }
        }
        break;
    case 16:
        switch (cardCheck.result) {
        case 1:
        case 2:
            applyLoadedSaveData(2, SELECTED_FILE);
            B33(0x17) = 0x4A;
            B33(0x22) = 0x52;
            B33(0xE) = 1;
            lbl_2_bss_9E08 = 0xA;
            break;
        }
        break;
    case 17:
        switch (cardCheck.result) {
        case 2:
            B33(0x17) = 0x4A;
            lbl_2_bss_9E08 = 0xF;
            break;
        case 3:
        case 4:
            fn_2_52690_startSave(superstarUnlocked[0xF6], 0);
            break;
        }
        break;
    }
}

void fn_2_5268C(void) {
    return;
}

void fn_2_52648(u32 priority) {
    insertSceneTask(fn_2_52690, priority);
    Static_Stats_Tables._472B = g_d_GameSettings._06;
}

void fn_2_52260(void) {
    u16 buf[3];
    s32 idx = *(s32 *)(menuCursors + 0x50);

    memset(buf, 0, 6);
    buf[0] = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    buf[1] = Static_Stats_Tables.controllerInputs[0].newInput;
    buf[2] = Static_Stats_Tables.controllerInputs[0].processedInput;

    if (buf[1] & PAD_BUTTON_UP) {
        if (--idx < 0) {
            idx = 2;
        }
        if (B33_S8(0xF) != -1 && idx == SELECTED_FILE) {
            if (--idx < 0) {
                idx = 2;
            }
        }
        B33(0x17) = 0x4C;
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (buf[1] & PAD_BUTTON_DOWN) {
        if (++idx == 3) {
            idx = 0;
        }
        if (B33_S8(0xF) != -1 && idx == SELECTED_FILE) {
            if (++idx == 3) {
                idx = 0;
            }
        }
        B33(0x17) = 0x4C;
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (buf[1] & PAD_BUTTON_A) {
        u8 mode = FILE_MODE;

        SELECTED_FILE = idx;
        superstarUnlocked[0xF6] = idx;
        if (mode == 0 && B33_S8(0xF) == -1) {
            B33_U16(2) = 0;
            *(s32 *)(menuCursors + 0x54) = 0;
            lbl_2_bss_9E08 = 6;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
        } else if (mode == 1 || B33_S8(0xF) != -1) {
            if (B33_S8(0xF) != -1) {
                if (lbl_80354768[idx + 0xCF5E] != 0) {
                    mcardShowMessage((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x29, 0, 0);
                    sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
                    lbl_2_bss_9E08 = 7;
                } else {
                    startMemoryCardTask(0, 0, 0, 0, 1, 1, 2, (u8)idx, 2);
                    sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
                    currentDrawingItem->state = 0;
                    lbl_2_bss_9E08 = 9;
                }
            } else {
                mcardShowMessage((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x1B, 0, 0);
                sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
                lbl_2_bss_9E08 = 7;
            }
        }
    } else if (buf[1] & PAD_BUTTON_B) {
        if (B33_S8(0xF) != -1) {
            B33_S8(0x10) = B33_S8(0xF);
            B33_S8(0xF) = -1;
            lbl_2_bss_9E08 = 6;
            B33(0x17) = 0x4E;
            cardCheck.menuContext = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
        } else {
            B33(0x17) = 0x4A;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            B33_S8(0xF) = -1;
            lbl_2_bss_9E08 = 0xE;
        }
    }
    *(s32 *)(menuCursors + 0x50) = idx;
}

void fn_2_52198(void) {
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
    insertSceneTask(fn_2_8ABFC, 0x3000);
}

void fn_2_520A4(void) {
    switch (B33_U16(2)) {
    case 0:
        fn_2_51890();
        insertSceneTask(fn_2_89F70, 0x3000);
        B33(0x22) = 0x51;
        B33_U16(2) = 1;
        break;
    case 1:
        if (B33(0x22) != 0x51) {
            fn_2_51C58();
        }
        break;
    case 2:
        B33(0x22) = 0x52;
        B33(0xE) = 1;
        B33_U16(2) = 0;
        lbl_2_bss_9E08 = 0xA;
        break;
    case 3:
        B33(0x22) = 0x52;
        lbl_2_bss_9E08 = 5;
        B33(0xE) = 1;
        B33_U16(2) = 0;
        break;
    case 4:
        fn_2_51A1C();
        break;
    }
}

void fn_2_51C58(void) {
    u16 buf[3];
    s32 state = *(s32 *)(menuCursors + 0x54);
    s32 idx = *(s32 *)(menuCursors + 0x50);

    memset(buf, 0, 6);
    buf[0] = Static_Stats_Tables.controllerInputs[0].currentHeldInput;
    buf[1] = Static_Stats_Tables.controllerInputs[0].newInput;
    buf[2] = Static_Stats_Tables.controllerInputs[0].processedInput;
    if (B33(0x21) != 0) {
        buf[2] = 0;
        buf[1] = 0;
        buf[0] = 0;
    }

    if (buf[1] & PAD_BUTTON_A) {
        switch (state) {
        case 0:
            B33(0x17) = 0x4A;
            memset(lbl_80354768 + SELECTED_FILE * 0x4508 + 0xAF8, 0, 0xB10);
            memcpy(&g_Challenge, lbl_80354768 + SELECTED_FILE * 0x4508, 0x4508);
            superstarUnlocked[0xF6] = idx;
            B33(6) = 0;
            B33_U16(2) = 2;
            break;
        case 1:
            applyLoadedSaveData(2, SELECTED_FILE);
            B33(0x17) = 0x4A;
            B33(0x22) = 0x52;
            menuNumber[0x26] = 1;
            fn_2_5163C();
            superstarUnlocked[0xF6] = idx;
            B33(6) = 1;
            B33(0xE) = 1;
            lbl_2_bss_9E08 = 0xA;
            break;
        case 2:
            if (lbl_80354768[SELECTED_FILE * 0x4508 + 0x441B] != 0) {
                mcardShowMessage(&cardCheck, 0, 0x38, 0, 0);
            } else {
                mcardShowMessage(&cardCheck, 0, 0x37, 0, 0);
            }
            superstarUnlocked[0xF6] = idx;
            B33(6) = 0;
            lbl_2_bss_9E08 = 0x10;
            break;
        case 3: {
            B33(0xF) = SELECTED_FILE;
            B33(0x15) = 3;
            memcpy(&g_Challenge, lbl_80354768 + B33_S8(0xF) * 0x4508, 0x4508);
            cardCheck.menuContext = 5;
            if (++*(s32 *)(menuCursors + 0x50) == 3) {
                *(s32 *)(menuCursors + 0x50) = 0;
            }
            B33(0xD) = *(s32 *)(menuCursors + 0x50);
            B33(0x17) = 0x4D;
            B33_U16(2) = 3;
            break;
        }
        case 4:
            B33(0xF) = SELECTED_FILE;
            B33(0x15) = 4;
            B33_U16(2) = 4;
            break;
        case 5:
            B33_U16(2) = 3;
            break;
        }
        sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
    } else if (buf[1] & PAD_BUTTON_B) {
        sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
        B33_U16(2) = 3;
    } else if (buf[2] & PAD_BUTTON_UP) {
        *(s32 *)(lbl_2_bss_33FBCC + 0x1C) = state;
        do {
            if (--state < 0) {
                state = 5;
            }
        } while (B33(state + 7) == 0);
        B33(0x22) = 0x53;
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (buf[2] & PAD_BUTTON_DOWN) {
        *(s32 *)(lbl_2_bss_33FBCC + 0x1C) = state;
        do {
            if (++state == 6) {
                state = 0;
            }
        } while (B33(state + 7) == 0);
        B33(0x22) = 0x53;
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    }
    *(s32 *)(menuCursors + 0x54) = state;
}

void fn_2_51A1C(void) {
    switch (B33_U16(0x12)) {
    case 0:
        if (B33(0x14) == 0) {
            mcardShowMessage((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x2E, 0, 0);
        } else {
            mcardShowMessage((MessageBoxOwner*)lbl_2_bss_33FB4C, 0, 0x2F, 0, 0);
        }
        B33_U16(0x12) = 1;
        break;
    case 1:
        B33_U16(0x12) = 2;
        break;
    case 2:
        switch (messageBox_handleInput(Static_Stats_Tables.controllerInputs[0].newInput)) {
        case 0:
            break;
        case 1:
            messageBox_close();
            break;
        case 3:
            if (++B33(0x14) == 2) {
                fn_2_460EC(SELECTED_FILE);
                startMemoryCardTask(0, 0, 0, 0, 1, 5, 3, SELECTED_FILE, 3);
                cardCheck.menuContext = 4;
                currentDrawingItem->state = 0;
                B33(0x14) = 0;
                B33_U16(0x12) = 3;
            } else {
                B33_U16(0x12) = 0;
            }
            break;
        case 2:
            messageBox_close();
            break;
        case 4:
            B33(0x22) = 0x52;
            B33(0xE) = 1;
            B33_S8(0xF) = -1;
            B33_U16(0x12) = 0;
            B33(0x14) = 0;
            lbl_2_bss_9E08 = 5;
            break;
        }
        break;
    case 3:
        if (currentDrawingItem->state != 0) {
            B33(0x17) = 0x50;
            B33(0x22) = 0x52;
            B33(0xE) = 1;
            B33_S8(0xF) = -1;
            B33_U16(0x12) = 0;
            B33(0x14) = 0;
            lbl_2_bss_9E08 = 5;
        }
        break;
    }
}

void fn_2_519F0(void) {
    insertSceneTask(fn_2_89F70, 0x3000);
}

void fn_2_51890(void) {
    if ((s8)lbl_80354768[superstarUnlocked[0xF6] * 0x4508 + 0x1606] != 0) {
        if (lbl_80354768[SELECTED_FILE * 0x4508 + 0x441B] != 0) {
            *(s32 *)(menuCursors + 0x54) = 1;
            B33(5) = 3;
            B33(7) = 0;
            B33(8) = 1;
            B33(9) = 1;
            B33(0xA) = 1;
            B33(0xB) = 1;
            B33(0xC) = 1;
        } else {
            *(s32 *)(menuCursors + 0x54) = 2;
            B33(5) = 2;
            B33(7) = 0;
            B33(8) = 0;
            B33(9) = 1;
            B33(0xA) = 1;
            B33(0xB) = 1;
            B33(0xC) = 1;
        }
    } else {
        if (lbl_80354768[SELECTED_FILE * 0x4508 + 0x441B] != 0) {
            *(s32 *)(menuCursors + 0x54) = 1;
            B33(5) = 1;
            B33(7) = 0;
            B33(8) = 1;
            B33(9) = 0;
            B33(0xA) = 1;
            B33(0xB) = 1;
            B33(0xC) = 1;
        } else {
            *(s32 *)(menuCursors + 0x54) = 0;
            B33(5) = 0;
            B33(7) = 1;
            B33(8) = 0;
            B33(9) = 0;
            B33(0xA) = 0;
            B33(0xB) = 0;
            B33(0xC) = 1;
        }
    }
}

void fn_2_5163C(void) {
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
