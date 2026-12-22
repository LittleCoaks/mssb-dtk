#ifndef __MENUS_CHARACTER_SELECT_CSS_WORK_H_
#define __MENUS_CHARACTER_SELECT_CSS_WORK_H_

#include "mssbTypes.h"

// The character grid has 9 columns. CHAR_ID / CSS_GRID_COLUMNS is the row, CHAR_ID % CSS_GRID_COLUMNS the column.
#define CSS_GRID_COLUMNS 9

/// gameSetUpStep.stepFlags row of the team panel animations, one column per team (channel).
// Captain select (captain_select.c) uses this row too.
#define TEAM_PANEL_STEP_ROW 2

// gameSetUpStep.stepFlags row of the CPU difficulty menu animation (character_select_overlay.c).
#define CSS_CPU_DIFFICULTY_STEP_ROW 5
/// The CPU difficulty cursor wraps at this count. The menu builds 4 parts (CSS_CPU_DIFFICULTY_PART_COUNT),
// but aiDifficultyOptions (mb_subfunc.c) has only 3 entries, so cursor 3 reads one past its end.
#define CSS_CPU_DIFFICULTY_COUNT 4
// UI parts (channel records) of the CPU difficulty menu.
#define CSS_CPU_DIFFICULTY_PART_COUNT 4

typedef struct MenuCursors {
#if VERSION >= VERSION_US
    /* 0x00 */ s32 mainMenu;       // also the two-choice prompt's cursor (0 or 1)
    /* 0x04 */ s32 mainMenuPrev;   // also the prompt's frames until it closes by itself
    /* 0x08 */ s32 options[2];     // options screen; only cleared
#else
    s32 mainMenu;
    s32 promptTimer; // the USA release keeps it in mainMenuPrev
    s32 mainMenuPrev;
    s32 options[2];
#endif
    /* 0x10 */ s32 captain[4];     // per captain slot: index into mapCaptainCursorPositionToCharID
    /* 0x20 */ s32 grid[2];        // per team: character grid cursor (CHAR_ID)
    /* 0x28 */ s32 _28[2];
    /* 0x30 */ s32 rosterCursor[2]; // per team: team * 11 + 2 + roster slot. Only read, by the model loader in its character select mode; no writer found
    /* 0x38 */ s32 _38[3];
    /* 0x44 */ s32 stadium;        // stadium select; the difficulty on the challenge difficulty screen
    /* 0x48 */ s32 _48;
    /* 0x4C */ s32 cpuDifficulty;  // character select, 0-3
    /* 0x50 */ s32 challengeSaveFile; // challenge save select: file 0-2
    /* 0x54 */ s32 challengeFileAction; // challenge save select: row 0-5 of the selected file's menu
} MenuCursors; // size: 0x58

/* The two team-select work areas in the menus REL bss:
 * - cssWork (CssWork, 0x68 bytes): character-select
 *   work area, shared with captain select (Z menu) and stadium select
 *   (0x57/0x58). Per-team fields are indexed by team.
 * - capSelectState (CapSelectState, 0x54 bytes, memset as one block):
 *   captain-select state, reused by character select for its 4 preview
 *   models. Per-slot fields are indexed by model slot (port on captain
 *   select).
 * stadium_select/stadium_select.c defines cssWork and
 * captain_select/teamselect.c capSelectState; other files declare an extern.
 * Fields not named here are unknown or low confidence. */

/* cssWork byte offsets. */
#define CSS_WORK_LINEUP_CURSOR                0x00 /* s32[2]: E(s32, FIELDING_POSITION) 0-8, CSS_LINEUP_CURSOR_DONE, CSS_LINEUP_CURSOR_RANDOM */
#define CSS_WORK_LINEUP_CURSOR_PREV           0x08 /* s32[2]: lineup cursor before the last move; the move animations copy the cursor here */
#define CSS_WORK_PRESET_LINEUP                0x10 /* s32[2]: challenge: which challengeRosters lineup (1-3) loads by default */
#define CSS_WORK_GRID_CURSOR_PREV             0x20 /* s32[2]: menuCursors[8 + team] (the grid cursor) before it last moved */
#define CSS_WORK_CHALLENGE_FILE_LOAD_DONE     0x28 /* u8[4]: css_loadScreen, challenge: each file-load step done */
#define CSS_WORK_CHALLENGE_MUSIC_RESTARTED    0x2C /* u8: css_loadScreen, challenge: menu music restart finished */
#define CSS_WORK_CHALLENGE_MUSIC_STEP         0x2D /* u8: css_loadScreen, challenge: 0 start the restart, 1 wait for it */
#define CSS_WORK_RETURN_TO_CAPTAIN_SELECT     0x2E /* u8: cssChangeScreens: nonzero goes back to captain select (screen 9) */
#define CSS_WORK_CPU_DIFFICULTY_STEP          0x33 /* u8: cssSelectCPUDifficulty: 0 open the menu, 1 input (css_moveDifficultyCursor), 2 finish */
#define CSS_WORK_CPU_DIFFICULTY_MENU_OPENED   0x34 /* u8: gates the one-time CPU_DIFFICULTY_OPEN process */
#define CSS_WORK_CPU_DIFFICULTY_CANCELLED     0x35 /* u8: css_moveDifficultyCursor: B sets it, A clears it */
#define CSS_WORK_EXIT_DELAY_TIMER             0x36 /* s8: frames to wait before leaving (teamSelectScreenMain states 3/7, cssChangeScreens) */
#define CSS_WORK_ROSTER_COMPLETE              0x37 /* u8[2]: all 9 slots filled; allows moving onto DONE */
#define CSS_WORK_RESERVED_OTHER_GRID_CHAR     0x3B /* u8[2]: cssRandomFillRoster: the other team's grid character was marked taken */
#define CSS_WORK_CHALLENGE_ROSTER_LOCKED      0x3F /* u8: challenge: no grid character free; B and the lineup are locked */
#define CSS_WORK_ON_CHARACTER_GRID            0x41 /* u8[2]: the team's cursor is on the character grid, not the lineup */
#define CSS_WORK_RANDOM_FILL_AFTER_CLEAR      0x43 /* u8[2]: css_randomFillOrClearRoster: run cssRandomFillRoster once the clear animation ends */
#define CSS_WORK_Z_MENU_OPEN                  0x45 /* u8[2]: Z menu shown (both screens) */
#define CSS_WORK_Z_MENU_PAGE                  0x47 /* u8[2]: E(u8, Z_MENU_PAGE) */
#define CSS_WORK_Z_MENU_PAGE_DRAWN            0x49 /* u8[2]: the page draw functions ran their setup */
#define CSS_WORK_Z_MENU_ACTIVE                0x4B /* u8[2]: set on open; cleared after the close animation */
#define CSS_WORK_Z_MENU_CHAR_ID               0x4D /* s8[2]: E(s8, CHAR_ID) the character the page was drawn for */
#define CSS_WORK_VARIANT_CHANGED              0x50 /* u8[2]: L cycled the slot character's colour variant; redraw its icon */
#define CSS_WORK_ROSTER_CLEAR_PENDING         0x52 /* u8[2]: Y (clear roster) pressed; input ignored until the clear animation ends */
#define CSS_WORK_ROSTER_CLEAR_ANIMATING       0x54 /* u8[2]: clear animation running */
#define CSS_WORK_LEAVING_SCREEN               0x56 /* u8: set on every back-out path */
#define CSS_WORK_CHALLENGE_MAX_DIFFICULTY 0x57 /* u8: challenge difficulty screen: highest selectable difficulty */
#define CSS_WORK_STADIUM_CHOSEN               0x58 /* u8: stadium select: a valid pick was made */
#define CSS_WORK_LINEUP_EDIT_MODE             0x59 /* u8[2]: R: fielding-position editor (css_updateLineupEditor) has the input */
#define CSS_WORK_SWAP_SOURCE_SELECTED         0x5F /* u8[2]: lineup editor: first A pick made */
#define CSS_WORK_SWAP_SOURCE_POSITION         0x61 /* s8[2]: E(s8, FIELDING_POSITION) first A pick; FIELDING_POSITION_NONE when unset */
#define CSS_WORK_ENTER_LINEUP_EDIT_AFTER_MOVE 0x63 /* u8[2]: R on the random button: enter the editor once the cursor move ends */
#define CSS_WORK_READY_AFTER_LINEUP_EDIT      0x65 /* u8[2]: A on DONE in the editor: send the ready process afterwards */

/* CSS_WORK_LINEUP_CURSOR values besides the fielding positions 0-8. */
#define CSS_LINEUP_CURSOR_DONE   9  /* the DONE button: A readies the team */
#define CSS_LINEUP_CURSOR_RANDOM 10 /* the random-fill / clear button (css_randomFillOrClearRoster) */

/* For files that declare cssWork as u8[]: the lineup cursor and its previous
 * value. The original code uses both the byte-offset form and the s32-array
 * form, and they compile differently, so both are kept. */
#define CSS_CURSOR(slot)          (*(s32 *)&cssWork[(slot) * 4])
#define CSS_PREV_CURSOR(slot)     (*(s32 *)&cssWork[(slot) * 4 + 8])
#define CSS_CURSOR_S32(slot)      (((s32 *)cssWork)[(slot)])
#define CSS_PREV_CURSOR_S32(slot) (((s32 *)cssWork)[(slot) + 2])

/* capSelectState byte offsets. */
#define CAP_STATE_LOAD_QUEUE_HEAD       0x00 /* s8: model-load ring buffer write index (mod 10) */
#define CAP_STATE_LOAD_QUEUE_TAIL       0x01 /* s8: model-load ring buffer read index (mod 10) */
#define CAP_STATE_LOAD_QUEUE            0x02 /* s8[10]: slots waiting for a model load; -1 = empty */
#define CAP_STATE_CAPTAIN_LOCKED        0x10 /* u8[2]: captain chosen (captainSelect_APress), cleared by B */
#define CAP_STATE_PLAY_CAPTAIN_VOICE    0x12 /* u8[2]: play the chosen captain's voice once */
#define CAP_STATE_MODEL_LOAD_REQUESTED  0x14 /* u8[4]: queue a model load for this slot */
#define CAP_STATE_MODEL_LOAD_DONE       0x18 /* u8: a model load finished (captainSelectLoad_transferModel) */
#define CAP_STATE_INITIAL_MODELS_LOADED 0x19 /* u8: all slot models loaded once; input is ignored until then */
#define CAP_STATE_MODEL_LOAD_BUSY       0x1A /* u8: a queued load is running; input is ignored */
#define CAP_STATE_MODEL_LOADER_IDLE     0x1B /* u8: inverse of MODEL_LOAD_BUSY */
#define CAP_STATE_MODEL_LOAD_DELAY      0x1C /* u8[4]: frames the cursor has been still; the load is requested at 15 */
#define CAP_STATE_LOADING_SLOT          0x27 /* s8[4]: set to the slot index when its load starts; -1 at init */
#define CAP_STATE_MODEL_SLOT_COUNT      0x2D /* u8: 1 challenge, 2 captain select, 4 character select */
#define CAP_STATE_TEAM_CONFIRMED        0x2E /* u8[2]: character select: team ready */
#define CAP_STATE_MODEL_ANIM_SETTLED    0x40 /* u8[2]: selected/deselected animation finished (indexed up to MODEL_SLOT_COUNT) */
#define CAP_STATE_MODEL_LOAD_QUEUED     0x42 /* u8[4]: a load for this slot is in the queue */
#define CAP_STATE_SHOW_MODEL_ON_LOAD    0x46 /* u8[4]: captainSelect_setShowModelOnLoad; copied into CharacterModel.drawMode */
#define CAP_STATE_DEBUG_CAMERA_MENU     0x4A /* u8: debug camera tweak; force-cleared every frame */

/* The typed layouts. Byte fields are u8 because the code reads them unsigned
 * unless it casts. */
typedef struct CssWork {
    /* 0x00 */ s32 lineupCursor[2];     // E(s32, FIELDING_POSITION) 0-8, CSS_LINEUP_CURSOR_DONE, CSS_LINEUP_CURSOR_RANDOM
    /* 0x08 */ s32 lineupCursorPrev[2];
    /* 0x10 */ s32 presetLineup[2];     // challenge: challengeRosters lineup 1-3
    /* 0x18 */ u8 _18[0x20 - 0x18];
    /* 0x20 */ s32 gridCursorPrev[2];   // menuCursors[8 + team] before it last moved
    /* 0x28 */ u8 challengeFileLoadDone[4];
    /* 0x2C */ u8 challengeMusicRestarted;
    /* 0x2D */ u8 challengeMusicStep;
    /* 0x2E */ u8 returnToCaptainSelect;
    /* 0x2F */ u8 portTeam[2];          // per port: index into presetLineup and inMemRoster. Never set, so 0
    /* 0x31 */ u8 _31[2];
    /* 0x33 */ u8 cpuDifficultyStep;    // 0 open, 1 input, 2 finish
    /* 0x34 */ u8 cpuDifficultyMenuOpened;
    /* 0x35 */ u8 cpuDifficultyCancelled;
    /* 0x36 */ u8 exitDelayTimer;       // read as s8
    /* 0x37 */ u8 rosterComplete[2];
    /* 0x39 */ u8 _39[2];
    /* 0x3B */ u8 reservedOtherGridChar[2];
    /* 0x3D */ u8 _3D[2];               // only cleared, and tested with rosterComplete
    /* 0x3F */ u8 challengeRosterLocked;
    /* 0x40 */ u8 _40;
    /* 0x41 */ u8 onCharacterGrid[2];
    /* 0x43 */ u8 randomFillAfterClear[2];
    /* 0x45 */ u8 zMenuOpen[2];
    /* 0x47 */ E(u8, Z_MENU_PAGE) zMenuPage[2];
    /* 0x49 */ u8 zMenuPageDrawn[2];
    /* 0x4B */ u8 zMenuActive[2];
    /* 0x4D */ u8 zMenuCharID[2];       // CHAR_ID, compared unsigned
    /* 0x4F */ u8 bothTeamsConfirmed; // set when both 2P teams confirm; never read
    /* 0x50 */ u8 variantChanged[2];
    /* 0x52 */ u8 rosterClearPending[2];
    /* 0x54 */ u8 rosterClearAnimating[2];
    /* 0x56 */ u8 leavingScreen;
    /* 0x57 */ u8 challengeMaxDifficulty; // highest selectable challenge difficulty (0-3)
    /* 0x58 */ u8 stadiumChosen;
    /* 0x59 */ u8 lineupEditMode[2];
    /* 0x5B */ u8 _5B[0x5F - 0x5B];
    /* 0x5F */ u8 swapSourceSelected[2];
    /* 0x61 */ union {
        u8 swapSourcePosition[2];
        E(s8, FIELDING_POSITION) swapSourceSlot[2];
    };
    /* 0x63 */ u8 enterLineupEditAfterMove[2];
    /* 0x65 */ u8 readyAfterLineupEdit[2];
} CssWork; // size: 0x68

// The captain model load queue is a ring of this many slots.
#define CAPTAIN_LOAD_QUEUE_SIZE 10

typedef struct CapSelectState {
    /* 0x00 */ s8 loadQueueHead;
    /* 0x01 */ s8 loadQueueTail;
    /* 0x02 */ s8 loadQueue[CAPTAIN_LOAD_QUEUE_SIZE];        // slots waiting for a model load; -1 = empty
    /* 0x0C */ s32 _0C;                 // only set to -1
    /* 0x10 */ u8 captainLocked[2];
    /* 0x12 */ u8 playCaptainVoice[2];
    /* 0x14 */ u8 modelLoadRequested[4];
    /* 0x18 */ u8 modelLoadDone;
    /* 0x19 */ u8 initialModelsLoaded;
    /* 0x1A */ u8 modelLoadBusy;
    /* 0x1B */ u8 modelLoaderIdle;
    /* 0x1C */ u8 modelLoadDelay[4];
    /* 0x20 */ u8 _20;
    /* 0x21 */ s8 _21[2];               // only set to -1
    /* 0x23 */ u8 _23[4];               // [0..1] memset to -1
    /* 0x27 */ s8 loadingSlot[4];
    /* 0x2B */ u8 _2B[2];
    /* 0x2D */ u8 modelSlotCount;       // 1 challenge, 2 captain select, 4 character select
    /* 0x2E */ u8 teamConfirmed[2];
    /* 0x30 */ u8 fillRosterWithCaptain[2]; // css_backupRosterStats: every roster slot becomes the captain. Only ever cleared
    /* 0x32 */ u8 _32;                  // set and cleared with modelLoadDone; never read
    /* 0x33 */ u8 _33[0x40 - 0x33];
    /* 0x40 */ u8 modelAnimSettled[2];  // indexed up to modelSlotCount (4 on the CSS runs into modelLoadQueued)
    /* 0x42 */ u8 modelLoadQueued[4];
    /* 0x46 */ u8 showModelOnLoad[4];
    /* 0x4A */ u8 debugCameraMenu;
    /* 0x4B */ u8 debugUnlockMenu;
    /* 0x4C */ s8 debugUnlockCharacter;
    /* 0x4D */ E(s8, CHAR_ID) debugStarCharacter;
    /* 0x4E */ s8 debugStadium;
    /* 0x4F */ s8 debugDifficulty;
    /* 0x50 */ s8 debugUnlockPage;
    /* 0x51 */ s8 debugUnlockCursor;
    /* 0x52 */ u8 _52[2];
} CapSelectState; // size: 0x54

/* Typed views for files that declare the blocks as u8[] (character_select/character_select.c). */
#define CSS_WORK_VIEW         (*(CssWork *)cssWork)
#define CAP_SELECT_STATE_VIEW (*(CapSelectState *)capSelectState)

typedef struct CaptainLoadFlags {
    /* 0x0 */ u8 leaving; // set before every captain/character-select exit; the model-load tasks then remove themselves
    /* 0x1 */ u8 loading; // set while a captain model loads (captainSelectLoad_transferModel)
} CaptainLoadFlags;       // size: 0x2

// Challenge captains: 6 with Bowser unlocked, 5 without (the last entry is then unused).
#define CHALLENGE_CAPTAIN_COUNT 6
extern E(u8, CHAR_ID) challengeCaptainCharIDArray[][CHALLENGE_CAPTAIN_COUNT]; // [Bowser unlocked][menuCursors.captain[0]]
extern CssWork cssWork;
extern CapSelectState capSelectState;
extern CaptainLoadFlags captainLoadFlags;

/* lbl_803CBBC4[0]: what the challenge captain overlay (captain_select_overlay.c)
 * or the challenge difficulty screen (stadium_select_ui.c) is doing. */
typedef enum CHALLENGE_SELECT_STATE {
    CHALLENGE_CAPTAIN_SHOW = 1,
    CHALLENGE_CAPTAIN_HIDE = 2,
    CHALLENGE_CAPTAIN_CHANGE = 3,
    CHALLENGE_CAPTAIN_EXIT = 71, // same as HIDE; never set
    CHALLENGE_DIFFICULTY_ENTER = 0x5D,
    CHALLENGE_DIFFICULTY_CURSOR_MOVE = 0x5E,
    CHALLENGE_DIFFICULTY_IDLE = 0x5F,
    CHALLENGE_DIFFICULTY_CLOSE = 0x60,
    CHALLENGE_DIFFICULTY_SLIDE_OUT = 0x61,
} CHALLENGE_SELECT_STATE;

/* Byte indexes of lbl_803CBBC4, which runs those two screens' animations. */
enum {
    CHALLENGE_SELECT_STATE_INDEX = 0, // CHALLENGE_SELECT_STATE
    CHALLENGE_SELECT_PREV_CURSOR = 1,
    CHALLENGE_SELECT_ANIM_STARTED = 2,
    CHALLENGE_SELECT_ANIM_PLAYING = 3,
    CHALLENGE_SELECT_REMOVE = 4,   // request: remove the scene
    CHALLENGE_SELECT_REMOVED = 5,  // the scene has been removed
};

/* Byte indexes of lbl_803CBCD8. */
enum {
    STADIUM_SELECT_ROULETTE = 0,       // the random stadium pick is running
    STADIUM_SELECT_ROULETTE_MOVES = 1, // cursor moves left in it
    STADIUM_SELECT_REMOVE_SCENE = 4,   // request
    STADIUM_SELECT_REMOVE_CAPTAIN_OVERLAY = 5, // request, captain_select_overlay.c
};

#endif // !__MENUS_CHARACTER_SELECT_CSS_WORK_H_
