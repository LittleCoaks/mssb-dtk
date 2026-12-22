#ifndef __MENUS_SYSTEM_MENU_SCREEN_H_
#define __MENUS_SYSTEM_MENU_SCREEN_H_

// Menu screen IDs: the index into pCurrentScreenControlFunction (yd_step.c).
// changeScreenVariables and changeMenuScreen take one, and menuControlVariables
// keeps it in currentScreen and previousScreen. Each name is the screen
// function at that index.
typedef enum _MENU_SCREEN {
    /*  0 */ MENU_SCREEN_NONE,                  // emptyStep
    /*  1 */ MENU_SCREEN_TITLE,                 // titleScreen
    /*  2 */ MENU_SCREEN_REMOVED_2,             // removedStep: panics "Removed step was called."
    /*  3 */ MENU_SCREEN_REMOVED_3,             // removedStep
    /*  4 */ MENU_SCREEN_EXIT,                  // endStep: ends the menu task
    /*  5 */ MENU_SCREEN_MAIN_MENU,             // mainMenuScreen
    /*  6 */ MENU_SCREEN_OPTIONS,               // optionsScreen
    /*  7 */ MENU_SCREEN_DICTIONARY,            // dictionaryScreen
    /*  8 */ MENU_SCREEN_RECORDS,               // recordsScreen
    /*  9 */ MENU_SCREEN_CAPTAIN_SELECT,        // captainSelectScreen_manager
    /* 10 */ MENU_SCREEN_CHARACTER_SELECT,      // teamSelectScreenMain
    /* 11 */ MENU_SCREEN_TEAM_MANAGEMENT,       // createTeamManagementScreen_preGame
    /* 12 */ MENU_SCREEN_STADIUM_SELECT,        // selectStadiumScreen
    /* 13 */ MENU_SCREEN_GAME_SETTINGS,         // gameSettingsScreen
    /* 14 */ MENU_SCREEN_AFTER_MATCH,           // afterMatchScreen: goes on to the main menu or Challenge mode
    /* 15 */ MENU_SCREEN_CHALLENGE_SAVE_SELECT, // challengeSaveSelectScreen
    /* 16 */ MENU_SCREEN_CHALLENGE,             // challengeModeScreen
    /* 17 */ MENU_SCREEN_PROGRESSIVE_SCAN,      // progressiveScanScreen: asks whether to use progressive scan
} MENU_SCREEN;

// How the menu REL was entered, kept in byte 0x1D of g_System (the loader's
// scratch block). The loader sets it before it loads menus.rel, and
// menuRel_startScreenDispatch opens the matching first screen, then resets it
// to AFTER_MATCH.
typedef enum _MENU_ENTRY {
    /* 0 */ MENU_ENTRY_PROGRESSIVE_SCAN, // cold boot with a progressive-scan display or B held: MENU_SCREEN_PROGRESSIVE_SCAN
    /* 1 */ MENU_ENTRY_AFTER_MATCH,      // back from game.rel: MENU_SCREEN_AFTER_MATCH, which goes on to the main menu or challenge mode
    /* 2 */ MENU_ENTRY_UNUSED_2,         // never written; the dispatch sets no screen (3-6 are not cases)
    /* 7 */ MENU_ENTRY_AFTER_DEMO = 7,   // back from the attract-mode demo match: MENU_SCREEN_TITLE
    /* 8 */ MENU_ENTRY_UNUSED_8,         // never written; sets no screen
    /* 9 */ MENU_ENTRY_BOOT,             // cold boot: MENU_SCREEN_TITLE
} MENU_ENTRY;

// Frames for a usual changeScene fade (the frame count changeScene takes). The title screen also uses it for its move to the demo match.
#define MENU_SCENE_DURATION 6

// Tags for loadUIContainer, freeUIContainer and unregisterUIContainer, shared by the main menu,
// character select, captain select and stadium select screens.
// MENU_UI_TAG_COMMON_TEXTURES holds the MenuCommonTexFiles set that the main menu and character
// select load, not only a background. Matches and minigames use other tag numbers for their files.
enum {
    MENU_UI_TAG_COMMON_TEXTURES = 6,
    MENU_UI_TAG_HELP_TEXT = 9,
    MENU_UI_TAG_OPTIONS_TEXT = 0x12,
    MENU_UI_TAG_TEAM_LOGOS = 0xF,
};

#endif // !__MENUS_SYSTEM_MENU_SCREEN_H_
