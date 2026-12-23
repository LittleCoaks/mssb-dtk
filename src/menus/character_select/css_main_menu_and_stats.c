/* The main menu's button scene, captain icons, stat bars, chemistry stars, fielding icons, and the original file's tables.
 * One original file with the other css_*.c files, lineup_and_z_menu.c and team_panels.c. They stay apart because
 * css_updateTeamPanels inlines some of these functions and calls others, which one file matches only with pragmas. */

#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_css_main_menu_and_stats
#include "static/UnknownHomes_Static.h"
#include "main/challenge/unlocks.h"
#include "game/UnknownHomes_Game.h"
#include "menus/character_select/css_main_menu_and_stats.h"
#include "main/system/scene_task_list.h"
#include "main/ui/ui_records.h"
#include "main/ui/spani_default.h"
#include "main/frontend/process_code_update.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "main/ui/scene_transition.h"
#include "main/text/text.h"
#include "menus/system/yd_step.h"
#include "game/character_stats.h"
#include "game/match_setup/match_loading.h"
#include "main/frontend/mb_subfunc.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/scene_anim.h"
#include "menus/character_select/challenge_captain_icons.h"
#include "menus/character_select/character_select_overlay.h"
#include "main/frontend/game_set_up_step.h"
#include "menus/system/menu_screen.h"
#include "main/file/assets.h"
#include "menus/character_select/character_select.h"
#include "static/menu_control.h"
#include "menus/character_select/menu_cursors.h"
#include "header_rep_data.h"


/* The Japanese release has the dictionary on the main menu, as option 5. */
#define MAIN_MENU_OPTIONS US_JP(7, 8)
/* gameSetUpStep.stepFlags row of the main menu cursor animations. */
#define MAIN_MENU_STEP_ROW 1


s32 mainMenuHeldCursor[0x37C / sizeof(s32)];
#if VERSION <= VERSION_JP
s32 lbl_2_bss_A844_GYQJ01;
#endif
s32 mainMenuCursorShown;


static char debugBatOrder_cssMainMenu[2][0x20] = { "BAT FIRST", "BAT LAST" };
static char debugFlPc_cssMainMenu[2][0x20] = { "FL", "PC" };
static char debugHands_cssMainMenu[4][4] = { "RR", "RL", "LR", "LL" };
static char debugOffOn_cssMainMenu[2][0x20] = { "OFF", "ON" };
static char debugMenuItems_cssMainMenu[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
static char debugPortLabels_cssMainMenu[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
static u32 debugColors_cssMainMenu[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
static s16 captainCharIDs_cssMainMenu[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
static u8 captainIconIndexes_cssMainMenu[12] = { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 };
u8 captainStarIconFrames[16] = { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 };
static u8 lbl_2_data_2B3B4[40] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

static MatchFileDescriptor MenuCommonTexFiles_cssMainMenu[16] = {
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

UIRecordDescriptor menuBackgroundLayout[6] = {
    UI_DESC(EU_US_JP(302, 301, 297), UI_DESC_PLAYING, 22, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_US_JP(302, 301, 297), UI_DESC_PLAYING, 22, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_US_JP(292, 291, 287), UI_DESC_PLAYING, 22, 0, 1, 0),
    UI_DESC(EU_US_JP(292, 291, 287), UI_DESC_STOPPED, 22, 1, 1, 0),
    UI_DESC(EU_US_JP(303, 302, 298), UI_DESC_PLAYING, 21, UI_NO_PARENT, 1, 0),
    { UI_DESC_END },
};

UIRecordDescriptor cssTeamPanelLayout[237] = {
    UI_DESC(71, UI_DESC_STOPPED, 20, UI_NO_PARENT, 1, 0),
    UI_DESC(71, UI_DESC_STOPPED, 20, UI_NO_PARENT, 1, 0),
    UI_DESC(71, UI_DESC_STOPPED, 7, UI_NO_PARENT, 1, 0),
    UI_DESC(71, UI_DESC_STOPPED, 7, UI_NO_PARENT, 1, 0),
    UI_DESC(80, UI_DESC_STOPPED, 19, 0, 1, 1),
    UI_DESC(80, UI_DESC_STOPPED, 19, 1, 1, 0),
    UI_DESC(74, UI_DESC_STOPPED, 19, 0, 1, 1),
    UI_DESC(74, UI_DESC_STOPPED, 19, 1, 1, 0),
    UI_DESC(75, UI_DESC_STOPPED, 19, 0, 1, 1),
    UI_DESC(75, UI_DESC_STOPPED, 19, 1, 1, 0),
    UI_DESC(76, UI_DESC_HIDDEN, 19, 0, 1, 1),
    UI_DESC(76, UI_DESC_HIDDEN, 19, 1, 1, 0),
    UI_DESC(EU_US_JP(307, 306, 302), UI_DESC_STOPPED, 19, 0, 1, 1),
    UI_DESC(EU_US_JP(307, 306, 302), UI_DESC_STOPPED, 19, 1, 1, 0),
    UI_DESC(EU_US_JP(308, 307, 303), UI_DESC_STOPPED, 7, 12, 1, 0),
    UI_DESC(EU_US_JP(308, 307, 303), UI_DESC_STOPPED, 7, 13, 1, 0),
    UI_DESC(2, UI_DESC_STOPPED, 7, 14, 15, 0),
    UI_DESC(2, UI_DESC_STOPPED, 7, 15, 15, 0),
    UI_DESC(EU_US_JP(310, 309, 305), UI_DESC_STOPPED, 6, 0, 1, 1),
    UI_DESC(EU_US_JP(310, 309, 305), UI_DESC_STOPPED, 6, 1, 1, 0),
    UI_DESC(0, UI_DESC_STOPPED, 6, 18, 15, 0),
    UI_DESC(0, UI_DESC_STOPPED, 6, 19, 15, 0),
    UI_DESC(69, UI_DESC_STOPPED, 18, 2, 1, 1),
    UI_DESC(69, UI_DESC_STOPPED, 18, 3, 1, 0),
    UI_DESC(70, UI_DESC_STOPPED, 6, 22, 1, 0),
    UI_DESC(70, UI_DESC_STOPPED, 6, 23, 1, 0),
    UI_DESC(1, UI_DESC_STOPPED, 17, 0, 6, 1),
    UI_DESC(1, UI_DESC_STOPPED, 17, 1, 6, 0),
    UI_DESC(22, UI_DESC_STOPPED, 19, 0, 6, 1),
    UI_DESC(22, UI_DESC_STOPPED, 19, 1, 6, 0),
    UI_DESC(21, UI_DESC_STOPPED, 19, 28, 6, 0),
    UI_DESC(21, UI_DESC_STOPPED, 19, 29, 6, 0),
    UI_DESC(14, UI_DESC_STOPPED, 8, 28, 6, 0),
    UI_DESC(14, UI_DESC_STOPPED, 8, 29, 6, 0),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 0),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 8),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 7),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 6),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 5),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 4),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 3),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 2),
    UI_DESC(16, UI_DESC_STOPPED, 8, 30, 6, 1),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 0),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 8),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 7),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 6),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 5),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 4),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 3),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 2),
    UI_DESC(16, UI_DESC_STOPPED, 8, 31, 6, 1),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 0),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 8),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 7),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 6),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 5),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 4),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 3),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 2),
    UI_DESC(15, UI_DESC_STOPPED, 19, 30, 6, 1),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 0),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 8),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 7),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 6),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 5),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 4),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 3),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 2),
    UI_DESC(15, UI_DESC_STOPPED, 19, 31, 6, 1),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 0),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 8),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 7),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 6),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 5),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 4),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 3),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 2),
    UI_DESC(17, UI_DESC_STOPPED, 8, 30, 6, 1),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 0),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 8),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 7),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 6),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 5),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 4),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 3),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 2),
    UI_DESC(17, UI_DESC_STOPPED, 8, 31, 6, 1),
    UI_DESC(131, UI_DESC_STOPPED, 8, 52, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 53, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 54, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 55, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 56, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 57, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 58, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 59, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 60, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 61, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 62, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 63, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 64, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 65, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 66, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 67, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 68, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 8, 69, 1, 0),
    UI_DESC(13, UI_DESC_STOPPED, 8, 0, 6, 1),
    UI_DESC(13, UI_DESC_STOPPED, 8, 1, 6, 0),
    UI_DESC(11, UI_DESC_STOPPED, 7, 106, 6, 0),
    UI_DESC(11, UI_DESC_STOPPED, 7, 107, 6, 0),
    UI_DESC(12, UI_DESC_STOPPED, 7, 106, 6, 5),
    UI_DESC(12, UI_DESC_STOPPED, 7, 106, 6, 4),
    UI_DESC(12, UI_DESC_STOPPED, 7, 106, 6, 3),
    UI_DESC(12, UI_DESC_STOPPED, 7, 106, 6, 2),
    UI_DESC(12, UI_DESC_STOPPED, 7, 106, 6, 1),
    UI_DESC(12, UI_DESC_STOPPED, 7, 107, 6, 5),
    UI_DESC(12, UI_DESC_STOPPED, 7, 107, 6, 4),
    UI_DESC(12, UI_DESC_STOPPED, 7, 107, 6, 3),
    UI_DESC(12, UI_DESC_STOPPED, 7, 107, 6, 2),
    UI_DESC(12, UI_DESC_STOPPED, 7, 107, 6, 1),
    UI_DESC(6, UI_DESC_STOPPED, 18, 0, 6, 1),
    UI_DESC(6, UI_DESC_STOPPED, 18, 1, 6, 0),
    UI_DESC(5, UI_DESC_STOPPED, 18, 120, 6, 0),
    UI_DESC(5, UI_DESC_STOPPED, 18, 121, 6, 0),
    UI_DESC(7, UI_DESC_STOPPED, 18, 0, 6, 1),
    UI_DESC(7, UI_DESC_STOPPED, 18, 1, 6, 0),
    UI_DESC(8, UI_DESC_STOPPED, 18, 124, 6, 0),
    UI_DESC(8, UI_DESC_STOPPED, 18, 125, 6, 0),
    UI_DESC(9, UI_DESC_STOPPED, 18, 0, 6, 1),
    UI_DESC(9, UI_DESC_STOPPED, 18, 1, 6, 0),
    UI_DESC(10, UI_DESC_STOPPED, 17, 128, 6, 0),
    UI_DESC(10, UI_DESC_STOPPED, 17, 129, 6, 0),
    UI_DESC(4, UI_DESC_STOPPED, 18, UI_NO_PARENT, 6, 0),
    UI_DESC(2, UI_DESC_STOPPED, 19, 0, 6, 1),
    UI_DESC(2, UI_DESC_STOPPED, 19, 1, 6, 0),
    UI_DESC(2, UI_DESC_STOPPED, 19, 0, 6, 1),
    UI_DESC(2, UI_DESC_STOPPED, 19, 1, 6, 0),
    UI_DESC(0, UI_DESC_STOPPED, 18, 133, 6, 0),
    UI_DESC(0, UI_DESC_STOPPED, 18, 134, 6, 0),
    UI_DESC(0, UI_DESC_STOPPED, 18, 135, 6, 0),
    UI_DESC(0, UI_DESC_STOPPED, 18, 136, 6, 0),
    UI_DESC(77, UI_DESC_STOPPED, 7, 0, 1, 1),
    UI_DESC(77, UI_DESC_STOPPED, 7, 1, 1, 0),
    UI_DESC(7, UI_DESC_STOPPED, 19, UI_NO_PARENT, 1, 0),
    UI_DESC(7, UI_DESC_STOPPED, 19, UI_NO_PARENT, 1, 0),
    UI_DESC(19, UI_DESC_STOPPED, 8, 143, 1, 1),
    UI_DESC(19, UI_DESC_STOPPED, 8, 144, 1, 0),
    UI_DESC(9, UI_DESC_STOPPED, 19, UI_NO_PARENT, 1, 0),
    UI_DESC(9, UI_DESC_STOPPED, 19, UI_NO_PARENT, 1, 0),
    UI_DESC(18, UI_DESC_STOPPED, 8, 147, 1, 1),
    UI_DESC(18, UI_DESC_STOPPED, 8, 148, 1, 0),
    UI_DESC(120, UI_DESC_PLAYING, 8, 0, 1, 1),
    UI_DESC(120, UI_DESC_PLAYING, 8, 1, 1, 0),
    UI_DESC(118, UI_DESC_PLAYING, 8, 151, 1, 0),
    UI_DESC(118, UI_DESC_PLAYING, 8, 152, 1, 0),
    UI_DESC(116, UI_DESC_STOPPED, 8, 151, 1, 4),
    UI_DESC(116, UI_DESC_STOPPED, 8, 151, 1, 3),
    UI_DESC(116, UI_DESC_STOPPED, 8, 151, 1, 2),
    UI_DESC(116, UI_DESC_STOPPED, 8, 151, 1, 1),
    UI_DESC(116, UI_DESC_STOPPED, 8, 152, 1, 4),
    UI_DESC(116, UI_DESC_STOPPED, 8, 152, 1, 3),
    UI_DESC(116, UI_DESC_STOPPED, 8, 152, 1, 2),
    UI_DESC(116, UI_DESC_STOPPED, 8, 152, 1, 1),
    UI_DESC(115, UI_DESC_STOPPED, 8, 151, 1, 4),
    UI_DESC(115, UI_DESC_STOPPED, 8, 151, 1, 3),
    UI_DESC(115, UI_DESC_STOPPED, 8, 151, 1, 2),
    UI_DESC(115, UI_DESC_STOPPED, 8, 151, 1, 1),
    UI_DESC(115, UI_DESC_STOPPED, 8, 152, 1, 4),
    UI_DESC(115, UI_DESC_STOPPED, 8, 152, 1, 3),
    UI_DESC(115, UI_DESC_STOPPED, 8, 152, 1, 2),
    UI_DESC(115, UI_DESC_STOPPED, 8, 152, 1, 1),
    { 0, 117, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 9, UI_NO_PARENT, 1, 0.0f, FALSE, 1, 0 },
    UI_DESC(124, UI_DESC_PLAYING, 8, 0, 1, 1),
    UI_DESC(124, UI_DESC_PLAYING, 8, 1, 1, 0),
    UI_DESC(123, UI_DESC_STOPPED, 8, 151, 1, 0),
    UI_DESC(123, UI_DESC_STOPPED, 8, 152, 1, 0),
    UI_DESC(130, UI_DESC_STOPPED, 8, 172, 1, 1),
    UI_DESC(130, UI_DESC_STOPPED, 8, 173, 1, 1),
    UI_DESC(122, UI_DESC_STOPPED, 8, 151, 1, 0),
    UI_DESC(122, UI_DESC_STOPPED, 8, 152, 1, 0),
    UI_DESC(172, UI_DESC_STOPPED, 5, 2, 1, 1),
    UI_DESC(172, UI_DESC_STOPPED, 5, 3, 1, 0),
    UI_DESC(165, UI_DESC_STOPPED, 5, 2, 1, 1),
    UI_DESC(165, UI_DESC_STOPPED, 5, 3, 1, 0),
    UI_DESC(170, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(170, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(167, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(169, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(169, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(166, UI_DESC_PLAYING, 5, 182, 1, 0),
    UI_DESC(166, UI_DESC_PLAYING, 5, 183, 1, 0),
    UI_DESC(130, UI_DESC_STOPPED, 5, 184, 1, 3),
    UI_DESC(130, UI_DESC_STOPPED, 5, 185, 1, 3),
    UI_DESC(175, UI_DESC_STOPPED, 5, 184, 1, 2),
    UI_DESC(175, UI_DESC_STOPPED, 5, 185, 1, 2),
    UI_DESC(176, UI_DESC_STOPPED, 5, 184, 1, 1),
    UI_DESC(176, UI_DESC_STOPPED, 5, 185, 1, 1),
    UI_DESC(176, UI_DESC_STOPPED, 5, 184, 1, 0),
    UI_DESC(176, UI_DESC_STOPPED, 5, 185, 1, 0),
    UI_DESC(168, UI_DESC_STOPPED, 5, 186, 1, 5),
    UI_DESC(168, UI_DESC_STOPPED, 5, 187, 1, 5),
    UI_DESC(168, UI_DESC_STOPPED, 5, 188, 1, 4),
    UI_DESC(168, UI_DESC_STOPPED, 5, 189, 1, 4),
    UI_DESC(168, UI_DESC_STOPPED, 5, 190, 1, 3),
    UI_DESC(168, UI_DESC_STOPPED, 5, 191, 1, 3),
    UI_DESC(168, UI_DESC_STOPPED, 5, 192, 1, 2),
    UI_DESC(168, UI_DESC_STOPPED, 5, 193, 1, 2),
    UI_DESC(168, UI_DESC_STOPPED, 5, 194, 1, 1),
    UI_DESC(168, UI_DESC_STOPPED, 5, 195, 1, 1),
    UI_DESC(168, UI_DESC_STOPPED, 5, 196, 1, 0),
    UI_DESC(168, UI_DESC_STOPPED, 5, 197, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 5, 198, 1, 0),
    UI_DESC(131, UI_DESC_STOPPED, 5, 199, 1, 0),
    UI_DESC(174, UI_DESC_HIDDEN, 5, 182, 1, 0),
    UI_DESC(174, UI_DESC_HIDDEN, 5, 183, 1, 0),
    UI_DESC(165, UI_DESC_STOPPED, 5, 2, 1, 1),
    UI_DESC(165, UI_DESC_STOPPED, 5, 3, 1, 0),
    UI_DESC(156, UI_DESC_STOPPED, 5, 226, 1, 0),
    UI_DESC(156, UI_DESC_STOPPED, 5, 227, 1, 0),
    UI_DESC(133, UI_DESC_STOPPED, 5, 226, 1, 0),
    UI_DESC(133, UI_DESC_STOPPED, 5, 227, 1, 0),
    UI_DESC(132, UI_DESC_STOPPED, 5, 226, 1, 0),
    UI_DESC(132, UI_DESC_STOPPED, 5, 227, 1, 0),
    UI_DESC(173, UI_DESC_PLAYING, 5, 226, 1, 0),
    UI_DESC(173, UI_DESC_PLAYING, 5, 227, 1, 0),
    { UI_DESC_END },
};

UIRecordDescriptor mainMenuButtonLayout[US_JP(35, 39)] = {
    UI_DESC(52, UI_DESC_PLAYING, 20, UI_NO_PARENT, 6, 0),
    UI_DESC(58, UI_DESC_PLAYING, 8, UI_NO_PARENT, 6, 0),
    UI_DESC(56, UI_DESC_PLAYING, 8, UI_NO_PARENT, 6, 0),
#if VERSION <= VERSION_JP
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 7),
#endif
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 6),
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 5),
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 4),
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 3),
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 2),
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 1),
    UI_DESC(57, UI_DESC_STOPPED, 8, 2, 6, 0),
#if VERSION <= VERSION_JP
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 7),
#endif
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 6),
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 5),
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 4),
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 3),
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 2),
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 1),
    UI_DESC(59, UI_DESC_PLAYING, 8, 2, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 3, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 4, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 5, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 6, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 7, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 8, 6, 0),
    UI_DESC(55, UI_DESC_STOPPED, 7, 9, 6, 0),
#if VERSION <= VERSION_JP
    UI_DESC(55, UI_DESC_STOPPED, 7, 10, 6, 0),
#endif
#if VERSION <= VERSION_JP
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 7),
#endif
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 6),
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 5),
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 4),
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 3),
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 2),
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 1),
    UI_DESC(53, UI_DESC_STOPPED, 7, 2, 6, 0),
    UI_DESC(49, UI_DESC_PLAYING, 8, UI_NO_PARENT, 6, 0),
    UI_DESC(48, UI_DESC_PLAYING, 7, US_JP(31, 35), 6, 0),
    UI_DESC(48, UI_DESC_STOPPED, 7, US_JP(31, 35), 6, 0),
    { UI_DESC_END },
};

#define STAT_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * 4].object)

#define STAR_RECORD(scene, base, position, channel) \
    ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (position) + (channel) * MAX_TEAM_STARS].object)

/* Set while a held direction keeps moving the main menu cursor; those moves are not animated. */
#define MAIN_MENU_MOVE_HELD (Static_Stats_Tables._4744[0xD])
/* Set when the hold ends; the next move's animation then starts 8 frames in. */
#define MAIN_MENU_HOLD_ENDED (Static_Stats_Tables._4744[0xE])

static inline BOOL cursorLockStateIs(u8 state) {
    return (gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] == state) ? TRUE : FALSE;
}

// .text:0x00076650 size:0x224 mapped:0x806B56E4
void css_setFieldingAbilityIcons(MenuScene *scene, u8 channel, u32 abilities) {
    s32 icons[2];
    s32 iconCount;
    s32 i;

    // BUG: fills two bytes of the pair of s32 icon indices, so the second is
    // stack garbage when the character has only one ability.
    memset(icons, -1, 2);
    for (i = 0, iconCount = 0; i < 14; i++) {
        if (abilities & (1 << i)) {
            switch (i) {
            case 0:
                i++;
                break;
            case 1:
                icons[iconCount++] = 1;
                break;
            case 2:
                icons[iconCount++] = 2;
                break;
            case 3:
                icons[iconCount++] = 3;
                break;
            case 4:
                icons[iconCount++] = 4;
                break;
            case 5:
                icons[iconCount++] = 5;
                break;
            case 6:
                icons[iconCount++] = 6;
                break;
            case 7:
                icons[iconCount++] = 7;
                break;
            case 8:
                icons[iconCount++] = 8;
                break;
            case 9:
                icons[iconCount++] = 9;
                break;
            case 10:
                icons[iconCount++] = 10;
                break;
            case 11:
                icons[iconCount++] = 11;
                break;
            case 12:
                icons[iconCount++] = 12;
                break;
            default:
                icons[iconCount++] = 13;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        icons[i]--;
    }
    for (i = 0; i < 2; i++) {
        if (icons[i] < 0) {
            icons[i] = 12;
        }
    }
    CHANNEL_RECORD(scene, channel, 0xCE)->frame = UI_FRAME(icons[0]);
    CHANNEL_RECORD(scene, channel, 0xD0)->frame = UI_FRAME(icons[1]);
}

// .text:0x0007664C size:0x4 mapped:0x806B56E0
void fn_2_7664C(void) {
    return;
}

// .text:0x0007630C size:0x340 mapped:0x806B53A0
void captainSelect_animateCaptainIcons(MenuScene *scene, u8 channel) {
    u8 slot;
    E(s32, CHAR_ID) current;
    E(s32, CHAR_ID) previous;
    u8 currentStar;
    u8 previousStar;

    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        slot = gameSetUpStep.portCaptainSlot[0];
    } else {
        slot = gameSetUpStep.portCaptainSlot[channel];
    }
    current = mapCaptainCursorPositionToCharID[menuCursors.captain[slot]];
    previous = mapCaptainCursorPositionToCharID[cursorPositions.cursor[slot]];
    currentStar = Static_Stats_Tables.characterStats[current / CHAR_STATS_PER_ROW][current % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    previousStar = Static_Stats_Tables.characterStats[previous / CHAR_STATS_PER_ROW][previous % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    CHANNEL_RECORD(scene, slot, 0x82)->frame = UI_FRAME(captainStarIconFrames[currentStar]);
    CHANNEL_RECORD(scene, slot, 0x85)->frame = UI_FRAME(10);
    CHANNEL_RECORD(scene, slot, 0x87)->frame = UI_FRAME(10);
    CHANNEL_RECORD(scene, slot, 0x85)->playMode = UI_PLAY_STOP;
    CHANNEL_RECORD(scene, slot, 0x87)->playMode = UI_PLAY_STOP;
    overrideUIPartTexture(scene, slot + 0x89, 1, 3, captainStarIconFrames[currentStar]);
    overrideUIPartTexture(scene, slot + 0x8B, 1, 3, captainStarIconFrames[previousStar]);
    CHANNEL_RECORD(scene, slot, 0x7E)->frame = UI_FRAME(captainStarIconFrames[currentStar]);
    CHANNEL_RECORD(scene, slot, 0x1A)->flags |= UI_FLAG_VISIBLE;
    CHANNEL_RECORD(scene, slot, 0x1A)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x80)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x89)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x8B)->frame = UI_FRAME(10);
    CHANNEL_RECORD(scene, slot, 0x78)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x7C)->frame = 0;
    CHANNEL_RECORD(scene, slot, 0x80)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x89)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x8B)->playMode = UI_PLAY_BACKWARD;
    CHANNEL_RECORD(scene, slot, 0x78)->playMode = UI_PLAY_FORWARD;
    CHANNEL_RECORD(scene, slot, 0x7C)->playMode = UI_PLAY_FORWARD;
}

// .text:0x000760CC size:0x240 mapped:0x806B5160
void captainSelect_animateChallengeCaptainIcons(MenuScene *scene) {
    E(s32, CHAR_ID) current = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]][menuCursors.captain[0]];
    E(s32, CHAR_ID) previous = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]][cursorPositions.cursor[0]];
    E(u8, CAPTAIN_STAR_TYPE) currentStar = Static_Stats_Tables.characterStats[current / CHAR_STATS_PER_ROW][current % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    E(u8, CAPTAIN_STAR_TYPE) previousStar = Static_Stats_Tables.characterStats[previous / CHAR_STATS_PER_ROW][previous % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;

    animateChallengeCaptainStars(scene, currentStar, previousStar);
}

// .text:0x0007609C size:0x30 mapped:0x806B5130
void fn_2_7609C(s32 unused, u8 team, u8 state) {
    if (state == 0) {
        css_getTeamLineupIndex(team, 0);
    }
}

// .text:0x00076098 size:0x4 mapped:0x806B512C
void fn_2_76098(void) {
    return;
}

// .text:0x00075BE4 size:0x4B4 mapped:0x806B4C78
void teamSelectionSetChemStars(MenuScene *scene, s32 channel) {
    s32 level;
    s32 i;
    s32 sum = 0;
    s32 average = 0;
    s32 count = 0;

    level = 0;
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (cursorPositions.roster.chemWCaptain[channel][i] != 0 && cursorPositions.roster.rosterCharID[channel][i] != Static_Stats_Tables.captainSelectedID[channel]) {
            sum += cursorPositions.roster.chemWCaptain[channel][i];
            count++;
        }
    }
    if (count != 0) {
        average = sum / count;
    }
    if (average >= 70) {
        level = 5;
    } else if (average <= 69 && average >= 55) {
        level = 4;
    } else if (average <= 54 && average >= 35) {
        level = 3;
    } else if (average <= 34 && average >= 15) {
        level = 2;
    } else if (average <= 14 && average > 0) {
        level = 1;
    }
    Static_Stats_Tables.startingChemStars[channel] = level;
    for (i = 0; i < MAX_TEAM_STARS; i++) {
        if (UI_FRAME_NUMBER(STAR_RECORD(scene, 0x6E, i, channel)->frame) == 30) {
            STAR_RECORD(scene, 0x6E, i, channel)->playMode = UI_PLAY_FORWARD;
        }
    }
    for (i = 0; i < level; i++) {
        STAR_RECORD(scene, 0x6E, i, channel)->frame = 0;
        STAR_RECORD(scene, 0x6E, i, channel)->playMode = UI_PLAY_FORWARD;
    }
}

// .text:0x00075B58 size:0x8C mapped:0x806B4BEC
E(u8, BOOL) css_chemistryStarsDone(MenuScene *scene, s32 channel) {
    // Calling chemistryStarsDone (scene_anim.h) here does not match.
    s32 i;
    u8 count = Static_Stats_Tables.startingChemStars[channel];
    s32 ready = 0;
    s32 expected = 0;

    for (i = 0; i < count; i++) {
        expected++;
        ready += stopUIRecordAtFrame(scene, 0x6E + i + channel * MAX_TEAM_STARS, 30) != 0;
    }
    return ready == expected;
}

// .text:0x00074F40 size:0xC18 mapped:0x806B3FD4
void css_showCharacterStats(MenuScene *scene, s32 channel) {
    E(s32, CHAR_ID) character;
    s32 pitching;
    s32 batting;
    s32 running;
    s32 fielding;
    s8 variant;
    s32 i;

    if (menuControlVariables->currentScreen == MENU_SCREEN_CAPTAIN_SELECT || gameSetUpStep.currentCharacterSelectProcess[channel] == CHAR_SELECT_PROCESS_CSS_EXIT) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            character = mapCaptainCursorPositionToCharID[menuCursors.captain[channel]];
        } else {
            character = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]][menuCursors.captain[0]];
        }
        pitching = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.PitchingStatBar;
        batting = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.BattingStatBar;
        running = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.RunningStatBar;
        fielding = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.FieldingStatBar;
        css_setStatBar(scene, channel, pitching, 1);
        css_setStatBar(scene, channel, running, 3);
        css_setStatBar(scene, channel, batting, 0);
        css_setStatBar(scene, channel, fielding, 2);
        CHANNEL_RECORD(scene, channel, 0xAE)->flags &= ~UI_FLAG_VISIBLE;
        return;
    }
    if (cssWork.onCharacterGrid[channel]) {
        character = menuCursors.grid[channel];
        CHANNEL_RECORD(scene, channel, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
    } else if (cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_RANDOM) {
        s8 position = cssWork.lineupCursor[channel];

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[channel][i] == position) {
                character = cursorPositions.roster.rosterCharID[channel][i];
            }
        }
    } else {
        character = CHAR_ID_NONE;
    }
    if (character != CHAR_ID_NONE && setVariantsSelected(0, character, 2) && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        CHANNEL_RECORD(scene, channel, 0xB2)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB2)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xB2)->playMode = UI_PLAY_FORWARD;
        variant = css_getVariantColor(character);
        CHANNEL_RECORD(scene, channel, 0xAE)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xAE)->frame = UI_FRAME(variant);
    } else {
        CHANNEL_RECORD(scene, channel, 0xB2)->flags &= ~UI_FLAG_VISIBLE;
#if VERSION >= VERSION_US
        if (cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[channel] != CSS_LINEUP_CURSOR_RANDOM)
#endif
        {
            CHANNEL_RECORD(scene, channel, 0xAE)->flags |= UI_FLAG_VISIBLE;
            CHANNEL_RECORD(scene, channel, 0xAE)->frame = 0;
        }
    }
    CHANNEL_RECORD(scene, channel, 0xAC)->flags |= UI_FLAG_VISIBLE;
    if (character >= 0 && character < NUM_CHOOSABLE_CHARACTERS) {
        batting = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.BattingStatBar;
        running = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.RunningStatBar;
        pitching = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.PitchingStatBar;
        fielding = Static_Stats_Tables.characterStats[character / CHAR_STATS_PER_ROW][character % CHAR_STATS_PER_ROW].stats.FieldingStatBar;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags |= UI_FLAG_VISIBLE;
        CHANNEL_RECORD(scene, channel, 0xB0)->frame = UI_FRAME(character);
        CHANNEL_RECORD(scene, channel, 0xAC)->frame = 0;
        CHANNEL_RECORD(scene, channel, 0xAC)->playMode = UI_PLAY_FORWARD;
    } else {
        batting = running = pitching = fielding = 0;
        CHANNEL_RECORD(scene, channel, 0xB0)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (character >= 0 && character < NUM_CHOOSABLE_CHARACTERS) {
        css_setStatBar(scene, channel, pitching, 1);
        css_setStatBar(scene, channel, running, 3);
        css_setStatBar(scene, channel, batting, 0);
        css_setStatBar(scene, channel, fielding, 2);
    } else {
        CHANNEL_RECORD(scene, channel, 0x97)->flags &= ~UI_FLAG_VISIBLE;
    }
}

// .text:0x00074E14 size:0x12C mapped:0x806B3EA8
void css_setStatBar(MenuScene *scene, s32 channel, s32 rating, u8 bar) {
    s32 rgba;

    CHANNEL_RECORD(scene, channel, 0x97)->flags |= UI_FLAG_VISIBLE;
    CHANNEL_RECORD(scene, channel, 0x97)->frame = 0;
    CHANNEL_RECORD(scene, channel, 0x97)->playMode = UI_PLAY_FORWARD;
    STAT_RECORD(scene, 0x9B, bar, channel)->frame = UI_FRAME(rating - 1);
    rgba = getUIPartColor(scene, 0xAB, 0, (rating + 1) / 2 - 1);
    STAT_RECORD(scene, 0xA3, bar, channel)->frame = UI_FRAME(rating - 1);
    STAT_RECORD(scene, 0xA3, bar, channel)->rgba = rgba;
}

// Variant colour index that css_getVariantColor returns (0 is the base colour). The palette
// frame of the variant record is this number.
typedef enum _CSS_VARIANT_COLOR {
    CSS_VARIANT_COLOR_RED = 1,
    CSS_VARIANT_COLOR_BLUE = 2,
    CSS_VARIANT_COLOR_YELLOW = 3,
    CSS_VARIANT_COLOR_GREEN = 4,
    CSS_VARIANT_COLOR_PURPLE = 5,
} CSS_VARIANT_COLOR;

// .text:0x00074DB8 size:0x5C mapped:0x806B3E4C
s32 css_getVariantColor(E(s32, CHAR_ID) character) {
    switch (character) {
    case CHAR_ID_TOAD_RED:
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PIANTA_RED:
    case CHAR_ID_NOKI_RED:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_KOOPA_RED:
    case CHAR_ID_DRYBONES_RED:
    case CHAR_ID_BRO_FIRE:
        return CSS_VARIANT_COLOR_RED;
    case CHAR_ID_PIANTA_BLUE:
    case CHAR_ID_NOKI_BLUE:
    case CHAR_ID_TOAD_BLUE:
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_SHYGUY_BLUE:
#if VERSION >= VERSION_US
    case CHAR_ID_DRYBONES_BLUE:
#endif
    case CHAR_ID_BRO_BOOMERANG:
        return CSS_VARIANT_COLOR_BLUE;
    case CHAR_ID_PIANTA_YELLOW:
    case CHAR_ID_TOAD_YELLOW:
    case CHAR_ID_MAGIKOOPA_YELLOW:
    case CHAR_ID_SHYGUY_YELLOW:
        return CSS_VARIANT_COLOR_YELLOW;
    case CHAR_ID_KOOPA_GREEN:
    case CHAR_ID_NOKI_GREEN:
    case CHAR_ID_BRO_HAMMER:
    case CHAR_ID_TOAD_GREEN:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_PARATROOPA_GREEN:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_DRYBONES_GREEN:
        return CSS_VARIANT_COLOR_GREEN;
    case CHAR_ID_TOAD_PURPLE:
        return CSS_VARIANT_COLOR_PURPLE;
    case CHAR_ID_SHYGUY_BLACK:
#if VERSION <= VERSION_JP
    case CHAR_ID_DRYBONES_BLUE:
#endif
        return 6;
    default:
        return 0;
    }
}

// .text:0x00074D8C size:0x2C mapped:0x806B3E20
void mainMenu_startButtonScene(void) {
    insertSceneTask(mainMenu_initButtonScene, 0x1000);
}

// .text:0x00074CD8 size:0xB4 mapped:0x806B3D6C
void mainMenu_initButtonScene(void) {
    DrawingSceneStruct *node;
    int i;

    addGraphicsElementToScene(node = currentDrawingItem, mainMenuButtonLayout);
    for (i = 0; i < MAIN_MENU_OPTIONS; i++) {
        overrideUIPartTexture(node, i + US_JP(0x18, 0x1B), 1, 0x36, i);
    }
    overrideUIPartTexture(node, US_JP(0x20, 0x24), 1, 0x32, 0);
    mainMenuCursorShown = menuCursors.mainMenu;
#if VERSION <= VERSION_JP
    lbl_2_bss_A844_GYQJ01 = menuCursors.promptTimer;
#endif
    currentDrawingItem->func = mainMenu_updateButtonScene;
}

// .text:0x000747FC size:0x4DC mapped:0x806B3890
void mainMenu_updateButtonScene(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 cursor = menuCursors.mainMenu;
    s32 handle;

    if (Static_Stats_Tables.sceneAlive == 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
        Static_Stats_Tables.sceneAlive = 0xFF;
        return;
    }
    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case CHAR_SELECT_PROCESS_MAIN_MENU_OPEN:
        mainMenu_startOpenAnim(scene);
        mainMenu_endOpenAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_MAIN_MENU_NO_ANIM:
        if (cursorLockStateIs(SET_UP_STEP_START)) {
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] == SET_UP_STEP_PLAYING) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_DONE;
        }
        break;
    case CHAR_SELECT_PROCESS_MAIN_MENU_CURSOR_MOVE:
        mainMenu_startCursorMoveAnim(scene);
        mainMenu_endCursorMoveAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_MAIN_MENU_IDLE:
        if (cursorLockStateIs(SET_UP_STEP_START)) {
            handle = cursor + US_JP(0x11, 0x13);
            UI_RECORD(scene, handle)->frame = UI_FRAME(14);
            UI_RECORD(scene, handle)->playMode = UI_PLAY_FORWARD;
            gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] == SET_UP_STEP_PLAYING) {
            if (Static_Stats_Tables.controllerInputs[0].currentHeldInput == 0 && MAIN_MENU_MOVE_HELD != 0) {
                MAIN_MENU_HOLD_ENDED = 1;
                if (menuCursors.mainMenu != menuCursors.mainMenuPrev) {
                    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_MAIN_MENU_CURSOR_MOVE);
                }
                mainMenuCursorShown = mainMenuHeldCursor[0];
                MAIN_MENU_MOVE_HELD = 0;
            } else {
                handle = cursor + US_JP(0x11, 0x13);
                if (isAnimationDone(scene, handle, 55) == TRUE) {
                    UI_RECORD(scene, handle)->frame = UI_FRAME(14);
                    UI_RECORD(scene, handle)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        break;
    case CHAR_SELECT_PROCESS_MAIN_MENU_CONFIRM:
        if (cursorLockStateIs(SET_UP_STEP_START)) {
            CHANNEL_RECORD(scene, cursor, US_JP(0x11, 0x13))->frame = UI_FRAME(55);
            CHANNEL_RECORD(scene, cursor, US_JP(0x11, 0x13))->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] == SET_UP_STEP_PLAYING) {
            if (isAnimationDone(scene, cursor + US_JP(0x11, 0x13), 65) == TRUE) {
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    }
}

// .text:0x0007463C size:0x1C0 mapped:0x806B36D0
void mainMenu_startOpenAnim(MenuScene *scene) {
    s32 i;
    s32 current;

    current = menuCursors.mainMenu;
    if (cursorLockStateIs(SET_UP_STEP_START)) {
        for (i = 0; i < MAIN_MENU_OPTIONS; i++) {
            if (current == i) {
                CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                CHANNEL_RECORD(scene, i, 3)->frame = 0;
                CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_FORWARD;
                CHANNEL_RECORD(scene, i, US_JP(0x18, 0x1B))->frame = 0;
                CHANNEL_RECORD(scene, i, US_JP(0x18, 0x1B))->playMode = UI_PLAY_FORWARD;
            } else {
                CHANNEL_RECORD(scene, i, US_JP(0x18, 0x1B))->frame = 0;
                CHANNEL_RECORD(scene, i, US_JP(0x18, 0x1B))->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, i, 3)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
        if (sceneTransition.state != SCENE_TRANSITION_NONE) {
            changeScene(SCENE_TRANSITION_FADE_IN, MENU_SCENE_DURATION);
        }
        UI_RECORD(scene, US_JP(0x20, 0x24))->frame = 0;
        UI_RECORD(scene, US_JP(0x20, 0x24))->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00074564 size:0xD8 mapped:0x806B35F8
void mainMenu_endOpenAnim(MenuScene *scene) {
    s32 i;
    s32 ready;
    s32 expected;
    s32 current;

    current = menuCursors.mainMenu;
    if (cursorLockStateIs(SET_UP_STEP_PLAYING)) {
        ready = 0;
        expected = 0;
        for (i = 0; i < MAIN_MENU_OPTIONS; i++) {
            if (current == i) {
                expected++;
                ready += isAnimationDone(scene, i + 3, 14);
            }
        }
        ready += isAnimationDone(scene, US_JP(0x20, 0x24), 10);
        if (ready == expected + 1) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_DONE;
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_MAIN_MENU_IDLE);
        }
    }
}

// .text:0x00074518 size:0x4C mapped:0x806B35AC
void mainMenu_startStepWithoutAnim(void) {
    if (cursorLockStateIs(SET_UP_STEP_START)) {
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x000744C8 size:0x50 mapped:0x806B355C
void mainMenu_endStepWithoutAnim(void) {
    if (cursorLockStateIs(SET_UP_STEP_PLAYING)) {
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00073EFC size:0x5CC
void mainMenu_startCursorMoveAnim(MenuScene *scene) {
    s32 i;
    int current;
    int previous;

    current = menuCursors.mainMenu;
    previous = menuCursors.mainMenuPrev;
    if (cursorLockStateIs(SET_UP_STEP_START)) {
        for (i = 0; i < MAIN_MENU_OPTIONS; i++) {
            if (Static_Stats_Tables.controllerInputs[0].newInput == 0 && Static_Stats_Tables.controllerInputs[0].processedInput != 0) {
                MAIN_MENU_MOVE_HELD = 1;
                if (current == i) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = UI_FRAME(14);
                    CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_STOP;
                } else {
                    CHANNEL_RECORD(scene, i, 3)->flags &= ~UI_FLAG_VISIBLE;
                }
                UI_RECORD(scene, US_JP(0x20, 0x24))->frame = UI_FRAME(10);
                UI_RECORD(scene, US_JP(0x21, 0x25))->frame = 0;
                overrideUIPartTexture(scene, US_JP(0x20, 0x24), 1, 0x32, current);
                overrideUIPartTexture(scene, US_JP(0x21, 0x25), 1, 0x32, previous);
                UI_RECORD(scene, US_JP(0x20, 0x24))->playMode = UI_PLAY_STOP;
                UI_RECORD(scene, US_JP(0x21, 0x25))->playMode = UI_PLAY_STOP;
            } else {
                s32 frame;
                s32 mode;

                MAIN_MENU_MOVE_HELD = 0;
                frame = mainMenu_getCursorStartFrame(current);
                mode = mainMenu_getCursorPlayMode(current);
                if (current == i) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = UI_FRAME(frame);
                    CHANNEL_RECORD(scene, i, 3)->playMode = mode;
                } else {
                    CHANNEL_RECORD(scene, i, 3)->flags &= ~UI_FLAG_VISIBLE;
                }
                if (mainMenuCursorShown == 0 && current == MAIN_MENU_OPTIONS - 1 && i == mainMenuCursorShown) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = UI_FRAME(8);
                    CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_BACKWARD;
                } else if (mainMenuCursorShown == MAIN_MENU_OPTIONS - 1 && current == 0 && i == mainMenuCursorShown) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = UI_FRAME(45);
                    CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_FORWARD;
                }
                UI_RECORD(scene, US_JP(0x20, 0x24))->frame = 0;
                UI_RECORD(scene, US_JP(0x21, 0x25))->frame = UI_FRAME(10);
                overrideUIPartTexture(scene, US_JP(0x20, 0x24), 1, 0x32, current);
                overrideUIPartTexture(scene, US_JP(0x21, 0x25), 1, 0x32, previous);
                UI_RECORD(scene, US_JP(0x20, 0x24))->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, US_JP(0x21, 0x25))->playMode = UI_PLAY_FORWARD;
            }
        }
        CHANNEL_RECORD(scene, current, US_JP(0x18, 0x1B))->frame = 0;
        CHANNEL_RECORD(scene, current, US_JP(0x18, 0x1B))->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, previous, US_JP(0x18, 0x1B))->frame = 0;
        CHANNEL_RECORD(scene, previous, US_JP(0x18, 0x1B))->playMode = UI_PLAY_STOP;
        if (MAIN_MENU_MOVE_HELD == 0) {
            CHANNEL_RECORD(scene, current, US_JP(0x11, 0x13))->frame = 0;
            CHANNEL_RECORD(scene, current, US_JP(0x11, 0x13))->playMode = UI_PLAY_FORWARD;
        } else {
            CHANNEL_RECORD(scene, current, US_JP(0x11, 0x13))->frame = 0;
            CHANNEL_RECORD(scene, current, US_JP(0x11, 0x13))->playMode = UI_PLAY_STOP;
        }
        if (MAIN_MENU_MOVE_HELD == 0) {
            makeCursorUnmovable(0);
        }
        gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00073CBC size:0x240
void mainMenu_endCursorMoveAnim(MenuScene *scene) {
    s32 i;
    s32 ready;
    s32 expected;
    s32 current;
#if VERSION <= VERSION_JP
    s32 other;
#endif

    current = menuCursors.mainMenu;
#if VERSION <= VERSION_JP
    other = menuCursors.promptTimer;
#endif
    if (cursorLockStateIs(SET_UP_STEP_PLAYING)) {
        ready = 0;
        expected = 0;
        if (MAIN_MENU_MOVE_HELD == 0) {
            for (i = 0; i < MAIN_MENU_OPTIONS; i++) {
                s32 endFrame = mainMenu_getCursorEndFrame(current);

                if (menuCursors.mainMenu == i) {
                    expected++;
                    ready += isAnimationDone(scene, i + 3, endFrame);
                }
                if (mainMenuCursorShown == 0 && current == MAIN_MENU_OPTIONS - 1 && i == mainMenuCursorShown) {
                    expected++;
                    ready += isAnimationDone(scene, i + 3, 0);
                } else if (mainMenuCursorShown == MAIN_MENU_OPTIONS - 1 && current == 0 && i == mainMenuCursorShown) {
                    expected++;
                    ready += isAnimationDone(scene, i + 3, 54);
                }
            }
            ready += isAnimationDone(scene, current + US_JP(0x11, 0x13), 14);
            expected += 2;
            ready += isAnimationDone(scene, US_JP(0x20, 0x24), 10);
        }
        if (ready == expected) {
            if (MAIN_MENU_MOVE_HELD) {
                mainMenuHeldCursor[0] = mainMenuCursorShown;
            }
            mainMenuCursorShown = current;
#if VERSION <= VERSION_JP
            lbl_2_bss_A844_GYQJ01 = other;
#endif
            MAIN_MENU_HOLD_ENDED = 0;
            if (MAIN_MENU_MOVE_HELD == 0) {
                makeCursorMovable(0);
            }
            gameSetUpStep.stepFlags[MAIN_MENU_STEP_ROW][0] = SET_UP_STEP_DONE;
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_MAIN_MENU_IDLE);
        }
    }
}

// .text:0x00073BF0 size:0xCC
s32 mainMenu_getCursorStartFrame(s32 cursor) {
    s32 frame;

    if (mainMenuCursorShown == 0 && cursor == US_JP(6, 7)) {
        if (MAIN_MENU_HOLD_ENDED) {
            frame = 54;
        } else {
            frame = 54;
        }
    } else if (mainMenuCursorShown == US_JP(6, 7) && cursor == 0) {
        if (MAIN_MENU_HOLD_ENDED) {
            frame = 8;
        } else {
            frame = 0;
        }
    } else if (mainMenuCursorShown <= cursor) {
        if (MAIN_MENU_HOLD_ENDED) {
            frame = 23;
        } else {
            frame = 15;
        }
    } else if (mainMenuCursorShown > cursor) {
        if (MAIN_MENU_HOLD_ENDED) {
            frame = 38;
        } else {
            frame = 30;
        }
    }
    return frame;
}

// .text:0x00073B94 size:0x5C
s32 mainMenu_getCursorEndFrame(s32 cursor) {
    if (mainMenuCursorShown == 0 && cursor == US_JP(6, 7)) {
        return 45;
    }
    if (mainMenuCursorShown == US_JP(6, 7) && cursor == 0) {
        return 14;
    }
    if (mainMenuCursorShown <= cursor) {
        return 29;
    }
    if (mainMenuCursorShown > cursor) {
        return 44;
    }
}

// .text:0x00073B54 size:0x40
s32 mainMenu_getCursorPlayMode(s32 cursor) {
    if (mainMenuCursorShown == 0 && cursor == US_JP(6, 7)) {
        return UI_PLAY_BACKWARD;
    }
    if (mainMenuCursorShown == US_JP(6, 7) && cursor == 0) {
        return UI_PLAY_FORWARD;
    }
    return UI_PLAY_FORWARD;
}

// .text:0x00073994 size:0x1C0
void captainSelect_setCaptainIcons(MenuScene *scene, s32 channel) {
    // The body of setCaptainIcons (team_panel_anim.h); calling it here does not match.
    E(s32, CHAR_ID) current;
    E(s32, CHAR_ID) previous;
    u8 currentStar;
    u8 previousStar;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        current = mapCaptainCursorPositionToCharID[menuCursors.captain[channel]];
        previous = mapCaptainCursorPositionToCharID[cursorPositions.cursor[channel]];
    } else if (channel != 0) {
        current = previous = *(s8 *)&g_Challenge.opponentCaptainCharID;
    } else {
        current = previous = g_Challenge.captainCharID;
    }
    currentStar = Static_Stats_Tables.characterStats[current / CHAR_STATS_PER_ROW][current % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    previousStar = Static_Stats_Tables.characterStats[previous / CHAR_STATS_PER_ROW][previous % CHAR_STATS_PER_ROW].stats.CaptainStarHitPitch;
    CHANNEL_RECORD(scene, channel, 0x82)->frame = UI_FRAME(captainStarIconFrames[currentStar]);
    CHANNEL_RECORD(scene, channel, 0x7E)->frame = UI_FRAME(captainStarIconFrames[currentStar]);
    overrideUIPartTexture(scene, channel + 0x89, 1, 3, captainStarIconFrames[currentStar]);
    overrideUIPartTexture(scene, channel + 0x8B, 1, 3, captainStarIconFrames[previousStar]);
}
