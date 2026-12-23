#ifndef __MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_H_
#define __MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"
#include "game/match_setup/match_loading.h"

// saveSelectState: steps of saveSelect_update.
typedef enum SaveSelectStep {
    SAVE_SELECT_INIT = 0,
    SAVE_SELECT_OPEN = 1,
    SAVE_SELECT_ASK_SAVE = 2,
    SAVE_SELECT_WAIT_ASK_SAVE = 3,
    SAVE_SELECT_WAIT_ASK_QUIT = 4,
    SAVE_SELECT_CHOOSE_FILE = 5,
    SAVE_SELECT_FILE_MENU = 6,
    SAVE_SELECT_CONFIRM_START = 7,
    SAVE_SELECT_CONFIRM = 8,
    SAVE_SELECT_SAVING = 9,
    SAVE_SELECT_CLOSE = 10,
#if VERSION < VERSION_JP // the demos close and leave in one step, without waiting for the fade
    SAVE_SELECT_LEAVE = SAVE_SELECT_CLOSE,
    SAVE_SELECT_WAIT_MESSAGE, // never set
    SAVE_SELECT_GO_BACK,
    SAVE_SELECT_CLOSE_TO_GO_BACK = SAVE_SELECT_GO_BACK,
#else
    SAVE_SELECT_LEAVE,
    SAVE_SELECT_WAIT_MESSAGE, // never set
    SAVE_SELECT_GO_BACK,
    SAVE_SELECT_CLOSE_TO_GO_BACK,
#endif
    SAVE_SELECT_CLOSE_DELAY,
    SAVE_SELECT_WAIT_STRONG_FIRST,
    SAVE_SELECT_WAIT_SAVE_FAILED
} SaveSelectStep;

// SaveSelectWork.anim: animation of the file list.
typedef enum SaveSelectAnim {
    SAVE_SELECT_ANIM_NONE = 0,
    SAVE_SELECT_ANIM_OPEN = 0x49,
    SAVE_SELECT_ANIM_CLOSE = 0x4A,
    SAVE_SELECT_ANIM_SAVED = 0x4B,
    SAVE_SELECT_ANIM_CURSOR = 0x4C,
    SAVE_SELECT_ANIM_COPY_START = 0x4D,
    SAVE_SELECT_ANIM_COPY_CANCEL = 0x4E,
    SAVE_SELECT_ANIM_COPIED = 0x4F,
    SAVE_SELECT_ANIM_DELETED = 0x50
} SaveSelectAnim;

// SaveSelectWork.menuAnim: animation of the menu for one file.
typedef enum FileMenuAnim {
    FILE_MENU_ANIM_NONE = 0,
    FILE_MENU_ANIM_OPEN = 0x51,
    FILE_MENU_ANIM_CLOSE = 0x52,
    FILE_MENU_ANIM_CURSOR = 0x53
} FileMenuAnim;

// SaveSelectWork.fileMenuState
typedef enum FileMenuState {
    FILE_MENU_INIT = 0,
    FILE_MENU_CHOOSE = 1,
    FILE_MENU_LEAVE = 2,
    FILE_MENU_BACK = 3,
    FILE_MENU_DELETE = 4
} FileMenuState;

// SaveSelectWork.menuKind: which options the file menu lists.
typedef enum FileMenuKind {
    FILE_MENU_EMPTY_FILE = 0,          // first, cancel
    FILE_MENU_IN_PROGRESS = 1,         // continue, copy, delete, cancel
    FILE_MENU_CLEARED = 2,             // strong first, copy, delete, cancel
    FILE_MENU_CLEARED_IN_PROGRESS = 3  // continue, strong first, copy, delete, cancel
} FileMenuKind;

typedef enum FileMenuOption {
    FILE_OPTION_FIRST = 0,
    FILE_OPTION_CONTINUE = 1,
    FILE_OPTION_STRONG_FIRST = 2,
    FILE_OPTION_COPY = 3,
    FILE_OPTION_DELETE = 4,
    FILE_OPTION_CANCEL = 5,
    NUM_FILE_OPTIONS = 6
} FileMenuOption;

// SaveSelectWork.deleteState: steps of saveSelect_updateDelete.
typedef enum SaveSelectDeleteState {
    SAVE_DELETE_SHOW_MESSAGE = 0,
    SAVE_DELETE_WAIT_MESSAGE = 1,
    SAVE_DELETE_HANDLE_INPUT = 2,
    SAVE_DELETE_WAIT_CARD = 3, // memory card delete task running
} SaveSelectDeleteState;

// The save select's mode, stored in Static_Stats_Tables.saveSelectMode.
typedef enum SaveSelectMode {
    SAVE_SELECT_MODE_START = 0, // new game or continue, from the start screen
    SAVE_SELECT_MODE_SAVE = 1   // save or quit from inside Challenge mode
} SaveSelectMode;

// SaveSelectWork.exitKind
typedef enum SaveSelectExit {
    SAVE_SELECT_EXIT_NEW_GAME = 0,
    SAVE_SELECT_EXIT_CONTINUE = 1
} SaveSelectExit;

// saveSelectWork, the save select's work area.
typedef struct SaveSelectWork {
    /*0x00*/ u16 loadState; // steps of challengeSaveSelectScreen
    /*0x02*/ E(u16, FileMenuState) fileMenuState;
    /*0x04*/ u8 _04;
    /*0x05*/ E(u8, FileMenuKind) menuKind;
    /*0x06*/ E(u8, SaveSelectExit) exitKind;
    /*0x07*/ u8 optionEnabled[NUM_FILE_OPTIONS];
    /*0x0D*/ s8 shownFile; // file the cursor animation last moved to
    /*0x0E*/ E(u8, BOOL) closeFileMenu;
    /*0x0F*/ s8 copySource;      // file being copied, or the one being deleted; -1 none
    /*0x10*/ s8 endedCopySource; // copySource of the copy that just ended, for its animation
    /*0x11*/ u8 _11;
    /*0x12*/ E(u16, SaveSelectDeleteState) deleteState;
    /*0x14*/ u8 deleteConfirmCount; // deleting takes two confirmations
    /*0x15*/ E(u8, FileMenuOption) selectedOption;
    /*0x16*/ s8 closeDelay; // frames left before the scene closes after a save
    /*0x17*/ E(u8, SaveSelectAnim) anim;
    /*0x18*/ E(u8, BOOL) animStarted;
    /*0x19*/ E(u8, BOOL) animRunning;
    /*0x1A*/ E(u8, BOOL) closeScene;
    /*0x1B*/ u8 _1B;
    /*0x1C*/ E(s32, FileMenuOption) previousOption;
    /*0x20*/ E(u8, BOOL) menuAnimStarted;
    /*0x21*/ E(u8, BOOL) menuAnimRunning;
    /*0x22*/ E(u8, FileMenuAnim) menuAnim;
    /*0x23*/ u8 _23;
} SaveSelectWork; // size: 0x24

void challengeSaveSelectScreen(void);
void menuMessage_setWindow0Text(u32 arg0);
void menuMessage_runTask(void);
void menuMessage_setScript(s16 arg0, s16 arg1);
void menuMessage_reload(s16 arg0);
void menuMessage_start(s16 arg0);
void menuMessage_appendNumberBuffer(s32 idx);
void menuMessage_appendToNumberBuffer(s32 idx, s32 arg1, u16 *src);
void menuMessage_clearNumberBuffer(s32 idx);
void menuMessage_appendString(s32 idx, s32 arg1, u16 *src);
void menuMessage_clearComposeBuffer(s32 idx);
void menuMessage_clearComposeBuffers(void);
void fn_2_5118C(void);
void menuMessage_resetWindow0WithText(u32 arg0, u32 arg1);
void fn_2_512B4(void);
u32 fn_2_512B8(void);
void menuMessage_countGlyphs(s32 idx);
void fn_2_5135C(u8 *arg0, s32 idx);
void fn_2_513DC(void);
void fn_2_513E0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void fn_2_513E4(void);
u16 glyphTextWidthForFont(u16 *p, u16 idx);
u16 menuMessage_getStringWidth(s32 idx, u16 mode);
u32 menuMessage_getString(s32 idx, u16 mode);
void menuMessage_init(u8 arg0);
#if VERSION >= VERSION_JP // not in the demos
void saveSelect_loadSavedTeam(void);
#endif
void saveSelect_initFileMenu(void);
void saveSelect_insertFileMenuTask(void);
void saveSelect_updateDelete(void);
void saveSelect_chooseFileOption(void);
void saveSelect_updateFileMenu(void);
void saveSelect_insertSceneTasks(void);
void saveSelect_chooseFile(void);
void saveSelect_start(u32 priority);
void fn_2_5268C(void);
void saveSelect_update(void);

extern MatchFileDescriptor challengeMapTexturesFileDescriptor[1];
extern MatchFileDescriptor skyPanoramaFileDescriptorChallengeMap[1];
extern SaveSelectWork saveSelectWork;

#endif // !__MENUS_CHALLENGE_CHALLENGE_SAVE_SELECT_H_
