#include "game/match_setup/match_loading.h"
#include "main/ui/ui_records.h"
#include "main/system/rel_loader.h"
#include "menus/system/menu_screen.h"

#include "Dolphin/OS/OSCache.h"
#include "Dolphin/OS/OSModule.h"
#include "Dolphin/os.h"
#include "Dolphin/pad.h"
#include "Dolphin/vi.h"
#include "musyx/musyx.h"
#include "main/system/controller.h"
#include "main/team_management/character_tables.h"
#include "main/text/text.h"
#include "main/text/text_init.h"
#include "main/file/dvd_cancel.h"
#include "main/system/memory_stack.h"
#include "main/system/scene_task_list.h"
#include "main/sound/sound_setup.h"
#include "main/ui/spani_default.h"
#include "main/graphics/shadow_map.h"
#include "main/file/dvdsys.h"
#include "main/file/assets.h"
#include "main/system/system_state.h"
#include "main/sound/jukebox.h"
#include "main/file/hand_item_queue.h"
#include "main/file/character_files.h"
#include "main/system/progressive_mode.h"
#include "main/system/main.h"
#include "main/system/video_rate.h"
#include "main/frontend/mb_subfunc.h"
#include "main/model/model.h"
#include "main/system/loader_files.h"
#include "main/ui/scene_transition.h"


#define REL_FILE_MENU 0
#define REL_FILE_GAME 1
#define FILE_SIZE_MASK 0x0FFFFFFF // the top bits hold the compression type

/* The RELs, in aaaa.dat. The third, debug.rel, is never loaded here. */
static MatchFileDescriptor relFileTable[3] = {
#if VERSION >= VERSION_EU
    { 0x0000040B, 0x40102984, 0x00000800, 0x0005A998 },
    { 0x0000040B, 0x40229DC0, 0x0005B800, 0x000F81A4 },
    { 0x0000040B, 0x4005957C, 0x00154000, 0x00027504 },
#elif VERSION < VERSION_JP
    { 0x0000040B, 0x401007B4, 0x00000800, LANG_US_JP(0x00059570, 0x000595A8) },
    { 0x0000040B, LANG_US_JP(0x4021E770, 0x4021E8B0), 0x0005A000, LANG_US_JP(0x000F20B0, 0x000F2180) },
    { 0x0000040B, 0x4004F164, 0x0014C800, LANG_US_JP(0x00023D30, 0x00023D44) },
#else
    { 0x0000040B, US_JP(0x401027E4, 0x40102074), 0x00000800, US_JP(0x0005A818, 0x0005A544) },
    { 0x0000040B, US_JP(0x402220F8, 0x40222A88), US_JP(0x0005B800, 0x0005B000), US_JP(0x000F4450, 0x000F4724) },
    { 0x0000040B, US_JP(0x4005912C, 0x40058794), US_JP(0x00150000, 0x0014F800), US_JP(0x000271C0, 0x00026D54) },
#endif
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

FileEntry aaaaDatFileDescriptor = {(char*)aaaaDatPath};
FileEntry zzzzDatFileDescriptor = {(char*)zzzzDatPath};

// Links the REL that was just loaded and runs its first function.
#define LINK_REL(node) {                                            \
    OSModuleHeader* module = node->module;                          \
    g_DiskLoader.entryNum = s32DataId;                              \
    OSLink(&module->info, _OSAllocFromHeap(0x20, module->bssSize)); \
    ICInvalidateRange(node->module, node->moduleSize);              \
    g_System.heapLoAfterRel = (u32)g_MemoryStack.lo;                \
    ((void (*)(void))module->prolog)();                             \
}

// Runs the REL's last function and unlinks it, before the other one is loaded.
#define UNLINK_REL(node) {              \
    OSModuleHeader* module;             \
                                        \
    popAllButCommonSoundGroup();        \
    resetAllDrawingStructs();           \
    registerBaseSceneTasks();           \
    module = node->module;              \
    ((void (*)(void))module->epilog)(); \
    OSUnlink(&module->info);            \
}

// These are functions in the European release and written out in place in the others.
#if VERSION >= VERSION_EU
static inline void linkRel(RelLoaderNode* node) LINK_REL(node)
static inline void unlinkRel(RelLoaderNode* node) UNLINK_REL(node)
#else
#define linkRel(node) LINK_REL(node)
#define unlinkRel(node) UNLINK_REL(node)
#endif

void handleLoadingProcess(void) {
    BOOL result;
    RelLoaderNode* node;
    MatchFileDescriptor* entry;

    g_System.unk26 = 0;
    node = (RelLoaderNode*)currentDrawingItem;
    g_System.unk25 = 0;

    switch (node->loaderState) {
    case REL_LOADER_START:
        g_d_GameSettings.activeRel = ACTIVE_REL_NONE;
        setMemoryStackRange((int)g_System.heapLo, (int)g_System.heapHi);
        initSoundHooksAndEffects();
        g_DiskLoader.entryNum = s32DataId;
        screenTextArray.fontTextureFile = ARAMTransfer(&textFileTable[0], 0, DISK_LOAD_DECOMPRESS, 0);
        node->loaderState = REL_LOADER_BUTTON_ICONS;
        break;
    case REL_LOADER_BUTTON_ICONS:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            screenTextArray.iconTextureFile = ARAMTransfer(&textFileTable[2], 0, DISK_LOAD_RAW, 0);
            node->loaderState = REL_LOADER_TEXT_BANK;
        }
        break;
    case REL_LOADER_TEXT_BANK:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            initFontTextureBanks();
            screenTextArray.textBanks[TEXT_BANK_MENUS] = ARAMTransfer(&textFileTable[1], 0, DISK_LOAD_RAW, 0);
            node->loaderState = REL_LOADER_INIT_TEXT;
        }
        break;
    case REL_LOADER_INIT_TEXT:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_MENUS]);
            initTextRendering();
            node->loaderState = REL_LOADER_WAIT_TEXT;
        }
        break;
    case REL_LOADER_WAIT_TEXT:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            node->loaderState = REL_LOADER_PORTRAITS;
        }
        break;
    case REL_LOADER_PORTRAITS:
        result = loadUIContainer(&loaderFileTable[37], 0);
        if (result) {
            setDrawingListHeadFunctions(initSceneTransition);
            node->loaderState = REL_LOADER_GLYPHS;
        }
        break;
    case REL_LOADER_GLYPHS:
        result = loadUIContainer(&loaderFileTable[15], UI_TAG_GLYPH_SHEETS);
        if (result) {
            startAudioFileLoaderTask(0, pushCommonSoundGroup);
            node->childResult = 0;
            node->loaderState = REL_LOADER_RESIDENT_DONE;
        }
        break;
    case REL_LOADER_RESIDENT_DONE:
        if (node->childResult == 0) {
            break;
        }
        g_System.heapLo = (u32)g_MemoryStack.lo;
#if VERSION >= VERSION_EU
        if (!HAS_RESET_CODE(RESET_CODE_VIDEO_RATE_CHOSEN)) {
            g_System.menuEntry = MENU_ENTRY_PROGRESSIVE_SCAN;
        } else {
            g_System.menuEntry = MENU_ENTRY_BOOT;
        }
        if (isHealthWarningShown()) {
#elif VERSION >= VERSION_JP
#if VERSION >= VERSION_US
        if ((g_System.resetCode & 1) != 0 && (g_System.resetCode & OS_RESET_CODE_FROM_GAME) != 0) {
            setProgressiveMode((g_System.resetCode >> 1) & 1);
            result = FALSE;
        } else
#endif
        if (VIGetDTVStatus() == 0) {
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
            g_System.menuEntry = MENU_ENTRY_PROGRESSIVE_SCAN;
        } else {
            g_System.menuEntry = MENU_ENTRY_BOOT;
        }
#if VERSION >= VERSION_US
        if ((g_System.resetCode & 1) != 0 && (g_System.resetCode & OS_RESET_CODE_FROM_GAME) != 0) {
#else
        if (g_System.restartedByGame) {
#endif
#else // the demos turn progressive mode off, so they never ask for it
        setProgressiveModeFlag(0);
        if (getProgressiveMode()) {
            g_System.menuEntry = MENU_ENTRY_PROGRESSIVE_SCAN;
        } else {
            g_System.menuEntry = MENU_ENTRY_BOOT;
        }
        if (g_System.restartedByGame) {
#endif
            g_System.bootEntry = BOOT_ENTRY_RESET;
        } else {
            g_System.bootEntry = BOOT_ENTRY_COLD;
        }
        setMemoryStackHi((void*)g_System.heapHi);
        resetFileLoadQueue();
        initAramCharacterFileCache();
        registerBaseSceneTasks();
        /* fall through */
    case REL_LOADER_LOAD_MENU:
        g_d_GameSettings.activeRel = ACTIVE_REL_MENU;
        setMemoryStackLo((void*)g_System.heapLo);
        g_DiskLoader.entryNum = s32ProgId;
        node->module = (OSModuleHeader*)ARAMTransfer(&relFileTable[REL_FILE_MENU], 0, DISK_LOAD_DECOMPRESS, 0);
        node->moduleSize = relFileTable[REL_FILE_MENU].flagsAndSize & FILE_SIZE_MASK;
        OSReport("Load dll. (%d) at %x\n", 0, node->module);
        node->loaderState = REL_LOADER_LINK_MENU;
        break;
    case REL_LOADER_LINK_MENU:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            linkRel(node);
            node->childResult = 0;
            OSReport("Call first function of the current dll.\n");
            node->loaderState = REL_LOADER_RUN_MENU;
        }
        break;
    case REL_LOADER_RUN_MENU:
        if (node->childResult != 0) {
            unlinkRel(node);
            switch (node->childResult) {
            case 1:
                node->loaderState = REL_LOADER_LOAD_GAME;
                break;
            }
        }
        break;
    case REL_LOADER_LOAD_GAME:
        g_d_GameSettings.activeRel = ACTIVE_REL_GAME;
        setMemoryStackLo((void*)g_System.heapLo);
        g_DiskLoader.entryNum = s32ProgId;
        entry = &relFileTable[REL_FILE_GAME];
        node->module = (OSModuleHeader*)ARAMTransfer(entry, 0, DISK_LOAD_DECOMPRESS, 0);
        node->moduleSize = entry->flagsAndSize & FILE_SIZE_MASK;
        OSReport("Load dll. (%d) at %x\n", 1, node->module);
        node->loaderState = REL_LOADER_LINK_GAME;
        g_System.matchExitCode = 0;
        break;
    case REL_LOADER_LINK_GAME:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            linkRel(node);
            node->childResult = 0;
            OSReport("Call first function of the current dll.\n");
            node->loaderState = REL_LOADER_GAME_ENDING;
        }
        break;
    case REL_LOADER_GAME_ENDING:
#if VERSION >= VERSION_JP // the demos don't wait for the music to stop, so they have one step less
        if (g_System.matchExitCode != 0) {
            DrawShadows(0);
            sndSilence();
        }
        node->loaderState = REL_LOADER_RUN_GAME;
        /* fall through */
    case REL_LOADER_RUN_GAME:
        if (g_System.matchExitCode != 0 && jukeboxTryCmd(JUKEBOX_CMD_STOP)) {
#else
        if (g_System.matchExitCode != 0) {
            DrawShadows(0);
            sndSilence();
            jukeboxCmd(JUKEBOX_CMD_STOP);
#endif
            jukeboxRemoveTrack(jukeboxGetCurrent());
            unlinkRel(node);
            node->loaderState = REL_LOADER_LOAD_MENU;
            g_d_GameSettings.miniGameStadiumIndicator = 0;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO) {
                g_System.menuEntry = MENU_ENTRY_AFTER_DEMO;
                g_System.bootEntry = BOOT_ENTRY_TITLE;
#if VERSION >= VERSION_JP
            } else if (g_d_GameSettings.exhibitionMatchInd == 0) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_d_GameSettings.bJMatchInd == 0) {
                    g_System.menuEntry = MENU_ENTRY_AFTER_MATCH;
                } else {
                    g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
                }
#else // the demos go back to the title screen after a match, and to the menus only if the player quit it
            } else if (returnToMenuAfterMatch == FALSE) {
                g_System.menuEntry = MENU_ENTRY_AFTER_DEMO;
                g_System.bootEntry = BOOT_ENTRY_TITLE;
#endif
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ||
                       g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES ||
                       g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                g_System.menuEntry = MENU_ENTRY_AFTER_MATCH;
            } else if (g_System.matchExitCode == 1) {
                g_System.menuEntry = MENU_ENTRY_AFTER_MATCH;
            } else {
                g_System.menuEntry = MENU_ENTRY_AFTER_MATCH;
            }
        }
        break;
    }
}
