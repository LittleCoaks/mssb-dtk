#include "game/match_setup/match_loading.h"
#include "main/system/rel_loader.h"
#include "menus/system/menu_screen.h"

#include "Dolphin/OS/OSCache.h"
#include "Dolphin/OS/OSModule.h"
#include "Dolphin/os.h"
#include "Dolphin/pad.h"
#include "Dolphin/vi.h"
#include "musyx/musyx.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/text/text_init.h"
#include "main/file/dvd_cancel.h"
#include "main/system/memory_stack.h"
#include "main/system/scene_task_list.h"
#include "main/sound/File_0x80021308.h"
#include "main/sound/File_0x80021410.h"
#include "main/ui/File_0x80035838.h"
#include "main/graphics/shadow_map.h"
#include "main/file/dvdsys.h"
#include "main/file/assets.h"

typedef struct {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 flags;
    /* 0x10 */ u8 _10[0x1C - 0x10];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ E(u8, MENU_ENTRY) unk1D;
    /* 0x1E */ u8 _1E[0x25 - 0x1E];
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 _27[0x29 - 0x27];
    /* 0x29 */ u8 unk29;
} LoaderScratch;

extern LoaderScratch lbl_80366158;
extern s32 s32DataId;
extern s32 s32ProgId;

// The loader node's view of the DrawingSceneStruct it runs on.
typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 loaderFinished;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ OSModuleHeader* module;
    /* 0x18 */ u16 loaderState;
    /* 0x1A */ u8 _1A[0x1C - 0x1A];
    /* 0x1C */ u32 moduleSize;
} LoaderNode;

void registerBaseSceneTasks(void);
void initFontTextureBanks(void);
void relocateTextBank(void* arg0);
void initSceneTransition(void);
void pushCommonSoundGroup(void);
void startAudioFileLoaderTask(s32 arg0, void (*arg1)(void));
void resetFileLoadQueue(void);
void initAramCharacterFileCache(void);
void setProgressiveMode(u32 arg0);
void setProgressiveModeFlag(s32 arg0);
s32 fn_800A8518(s32 arg0);
void jukeboxGetCurrent(void);
void fn_800A8B78(void);

static MatchFileDescriptor relFileTable[3] = {
    { 0x0000040B, 0x401027E4, 0x00000800, 0x0005A818 },
    { 0x0000040B, 0x402220F8, 0x0005B800, 0x000F4450 },
    { 0x0000040B, 0x4005912C, 0x00150000, 0x000271C0 },
};

static MatchFileDescriptor textFileTable[3] = {
    { ASSET_TEX_MENU_FONT_PAGES },
    { ASSET_TEXT_MENUS },
    { ASSET_TEX_CONTROLLER_BUTTON_ICONS },
};

static MatchFileDescriptor loaderFileTable[62] = {
    { ASSET_TEX_IN_GAME_HUD_TEXT_COUNTS_TEAM_NAMES_RESULTS },
    { ASSET_TEX_HUD_FRAMES },
    { ASSET_TEX_CONTROLS_SCREEN },
    { ASSET_TEX_RESULTS_AND_RANKING_SCREENS },
    { ASSET_TEX_PLAY_CALL_TEXT_DOUBLE_LIGHTNING },
    { ASSET_TEX_MENU_BARS_AND_CURSORS },
    { ASSET_TEX_HELP_SCREENS_BATTING_MARIO },
    { ASSET_TEX_HELP_SCREENS_PITCHING_BOWSER },
    { ASSET_TEX_HELP_SCREENS_3 },
    { ASSET_TEX_HELP_SCREENS_4 },
    { ASSET_TEX_HELP_SCREENS_5 },
    { ASSET_TEX_HELP_SCREENS_6 },
    { ASSET_TEX_HELP_SCREENS_7 },
    { ASSET_TEX_HELP_SCREENS_8 },
    { ASSET_TEX_PRACTICE_ICONS_BALL_BAT_GOOD_JOB },
    { ASSET_TEX_TEXT_GLYPH_SHEETS },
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
    { ASSET_TEX_HELP_TEXT_PAGES },
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
    { ASSET_TEX_RECORDS_BOOK },
    { ASSET_STADIUM_PREVIEWS },
    { ASSET_TEX_OPTIONS_SCREEN_TEXT },
    { ASSET_TEX_TITLE_SCREEN_LOGO_AND_ARTWORK },
    { ASSET_TEX_TITLE_SCREEN_MARIO_AND_DK_ARTWORK },
    { ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP },
    { ASSET_TEX_CHARACTER_PORTRAITS_DOTTED },
    { ASSET_TEX_BLANK_TEXTURE_1 },
    { ASSET_TEX_BLANK_TEXTURE_2 },
    { ASSET_TEX_BLANK_TEXTURE_3 },
    { ASSET_TEX_BLANK_TEXTURE_4 },
    { ASSET_TEX_BLANK_TEXTURE_5 },
    { ASSET_TEX_BLANK_TEXTURE_6 },
    { ASSET_TEX_BLANK_TEXTURE_7 },
    { ASSET_TEX_LOADING_TIP_WELCOME_TO_MARIO_SUPERSTAR_BASEBALL },
    { ASSET_TEX_LOADING_TIP_WHAT_S_A_STAR_CHANCE },
    { ASSET_TEX_LOADING_TIP_STAR_CHANCE },
    { ASSET_TEX_LOADING_TIP_WHAT_S_CHEMISTRY },
    { ASSET_TEX_LOADING_TIP_WATCH_YOUR_STAMINA },
    { ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_BLOCKS },
    { ASSET_TEX_LOADING_TIP_WATCH_OUT_FOR_BARRELS },
    { ASSET_TEX_LOADING_TIP_CAREFUL_WHEN_YOU_CROSS_THE_RIVER },
    { ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_A_KLAPTRAP },
    { ASSET_TEX_LOADING_TIP_STAY_AWAY_FROM_CHAIN_CHOMPS },
    { ASSET_TEX_LOADING_TIP_FORECAST_SANDSTORMS },
    { ASSET_TEX_LOADING_TIP_TEAM_STARS_ARE_HIDDEN_IN_THE_SAND },
    { ASSET_TEX_LOADING_TIP_PIRANHA_PLANT_INFESTATION },
    { ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_STAR_PIRANHA_PLANT },
    { ASSET_TEX_LOADING_TIP_THWOMPS_CAN_BE_A_PAIN },
    { ASSET_TEX_LOADING_TIP_DON_T_GET_BURNT },
    { ASSET_TEX_LOADING_TIP_AIM_FOR_THE_STAR_PANEL },
};

FileEntry aaaaDatFileDescriptor = {(char*)lbl_800E6550};
FileEntry zzzzDatFileDescriptor = {(char*)lbl_800E655C};

void handleLoadingProcess(void) {
    BOOL result;
    LoaderNode* node;
    OSModuleHeader* module;
    MatchFileDescriptor* entry;

    lbl_80366158.unk26 = 0;
    node = (LoaderNode*)currentDrawingItem;
    lbl_80366158.unk25 = 0;

    switch (node->loaderState) {
    case 0:
        g_d_GameSettings._06 = 0;
        setMemoryStackRange((int)lbl_80366158.unk00, (int)lbl_80366158.unk04);
        soundOrMusicRelated();
        lbl_803C6CF8.entryNum = s32DataId;
        screenTextArray.fontTextureFile = ARAMTransfer(&textFileTable[0], 0, 0, 0);
        node->loaderState = 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            screenTextArray.iconTextureFile = ARAMTransfer(&textFileTable[2], 0, 1, 0);
            node->loaderState = 2;
        }
        break;
    case 2:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            initFontTextureBanks();
            screenTextArray.textBanks[TEXT_BANK_MENUS] = ARAMTransfer(&textFileTable[1], 0, 1, 0);
            node->loaderState = 3;
        }
        break;
    case 3:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_MENUS]);
            initTextRendering();
            node->loaderState = 4;
        }
        break;
    case 4:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            node->loaderState = 5;
        }
        break;
    case 5:
        result = loadUIContainer(&loaderFileTable[37], 0);
        if (result) {
            setDrawingListHeadFunctions(initSceneTransition);
            node->loaderState = 6;
        }
        break;
    case 6:
        result = loadUIContainer(&loaderFileTable[15], 1);
        if (result) {
            startAudioFileLoaderTask(0, pushCommonSoundGroup);
            node->loaderFinished = 0;
            node->loaderState = 7;
        }
        break;
    case 7:
        if (node->loaderFinished == 0) {
            break;
        }
        lbl_80366158.unk00 = (u32)memoryUsedOrStorage.lo;
        if ((lbl_80366158.flags & 1) != 0 && (lbl_80366158.flags & 0x80000000) != 0) {
            setProgressiveMode((lbl_80366158.flags >> 1) & 1);
            result = FALSE;
        } else if (VIGetDTVStatus() == 0) {
            setProgressiveModeFlag(0);
            result = FALSE;
        } else {
            result = FALSE;
            if (OSGetProgressiveMode() == 1 ||
                ((g_PadInput[0].hold | g_PadInput[1].hold | g_PadInput[2].hold | g_PadInput[3].hold) & PAD_BUTTON_B)) {
                result = TRUE;
            }
        }
        if (result) {
            lbl_80366158.unk1D = MENU_ENTRY_PROGRESSIVE_SCAN;
        } else {
            lbl_80366158.unk1D = MENU_ENTRY_BOOT;
        }
        if ((lbl_80366158.flags & 1) != 0 && (lbl_80366158.flags & 0x80000000) != 0) {
            lbl_80366158.unk29 = 1;
        } else {
            lbl_80366158.unk29 = 0;
        }
        setMemoryStackHi((void*)lbl_80366158.unk04);
        resetFileLoadQueue();
        initAramCharacterFileCache();
        registerBaseSceneTasks();
        /* fall through */
    case 8:
        g_d_GameSettings._06 = 1;
        setMemoryStackLo((void*)lbl_80366158.unk00);
        lbl_803C6CF8.entryNum = s32ProgId;
        node->module = (OSModuleHeader*)ARAMTransfer(&relFileTable[0], 0, 0, 0);
        node->moduleSize = relFileTable[0]._4 & 0x0FFFFFFF;
        OSReport("Load dll. (%d) at %x\n", 0, node->module);
        node->loaderState = 9;
        break;
    case 9:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            module = node->module;
            lbl_803C6CF8.entryNum = s32DataId;
            OSLink(&module->info, _OSAllocFromHeap(0x20, module->bssSize));
            ICInvalidateRange(node->module, node->moduleSize);
            lbl_80366158.unk08 = (u32)memoryUsedOrStorage.lo;
            ((void (*)(void))module->prolog)();
            node->loaderFinished = 0;
            OSReport("Call first function of the current dll.\n");
            node->loaderState = 10;
        }
        break;
    case 10:
        if (node->loaderFinished != 0) {
            maybeLoadsGameSoundFiles();
            resetAllDrawingStructs();
            registerBaseSceneTasks();
            module = node->module;
            ((void (*)(void))module->epilog)();
            OSUnlink(&module->info);
            switch (node->loaderFinished) {
            case 1:
                node->loaderState = 11;
                break;
            }
        }
        break;
    case 11:
        g_d_GameSettings._06 = 2;
        setMemoryStackLo((void*)lbl_80366158.unk00);
        lbl_803C6CF8.entryNum = s32ProgId;
        entry = &relFileTable[1];
        node->module = (OSModuleHeader*)ARAMTransfer(entry, 0, 0, 0);
        node->moduleSize = entry->_4 & 0x0FFFFFFF;
        OSReport("Load dll. (%d) at %x\n", 1, node->module);
        node->loaderState = 12;
        lbl_80366158.unk1C = 0;
        break;
    case 12:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            module = node->module;
            lbl_803C6CF8.entryNum = s32DataId;
            OSLink(&module->info, _OSAllocFromHeap(0x20, module->bssSize));
            ICInvalidateRange(node->module, node->moduleSize);
            lbl_80366158.unk08 = (u32)memoryUsedOrStorage.lo;
            ((void (*)(void))module->prolog)();
            node->loaderFinished = 0;
            OSReport("Call first function of the current dll.\n");
            node->loaderState = 13;
        }
        break;
    case 13:
        if (lbl_80366158.unk1C != 0) {
            DrawShadows(0);
            sndSilence();
        }
        node->loaderState = 14;
        /* fall through */
    case 14:
        if (lbl_80366158.unk1C != 0 && fn_800A8518(3)) {
            jukeboxGetCurrent();
            fn_800A8B78();
            maybeLoadsGameSoundFiles();
            resetAllDrawingStructs();
            registerBaseSceneTasks();
            module = node->module;
            ((void (*)(void))module->epilog)();
            OSUnlink(&module->info);
            node->loaderState = 8;
            g_d_GameSettings.miniGameStadiumIndicator = 0;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO) {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_DEMO;
                lbl_80366158.unk29 = 2;
            } else if (g_d_GameSettings.exhibitionMatchInd == 0) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_d_GameSettings.bJMatchInd == 0) {
                    lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
                } else {
                    g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
                }
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ||
                       g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES ||
                       g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
            } else if (lbl_80366158.unk1C == 1) {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
            } else {
                lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
            }
        }
        break;
    }
}
