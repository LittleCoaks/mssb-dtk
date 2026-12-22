#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0788
#include "menus/challenge/challenge_board.h"
#include "main/challenge/unlocks.h"
#include "menus/challenge/challenge_character_progress.h"
#include "header_rep_data.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800363d8.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "menus/records/rep_0DE0.h"
#include "Dolphin/GX/GXPixel.h"
#include "menus/challenge/text_33E70.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_window_ui.h"
#include "static/menu_control.h"
#include "menus/system/menu_screen.h"
#include "main/ui/File_0x800204cc.h"
#include "menus/challenge/challenge_tables.h"

#define ENTRY_RECORD(scene, entry) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (entry)->handle].object)

// Task that draws one menu table. The small table's tasks use the second state.
typedef struct MenuUITask {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ u8 _16[2];
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 state;
    /* 0x1E */ u16 smallState;
} MenuUITask;

// Offsets from ChallengeWork + 0x190000 that the struct leaves unnamed.
enum {
    WORK_DEBUG_MAP_OBJECT = 0x72BE, // map object the debug menu turns
    WORK_DEBUG_CURSOR = 0x76A0, // s32, debug menu row
    WORK_DEBUG_SUB_CURSOR = 0x76A4, // s32, row of its submenu
    WORK_PAUSE_CURSOR = 0x76D8,
    WORK_WAIT_TIMER = 0x76F2, // frames left before the event starts loading
    WORK_COINS_TARGET = 0x7734, // the coin counter counts up or down to this
    WORK_COINS_SHOWN = 0x7736,
    WORK_COINS_LAST_SHOWN = 0x773C,
    WORK_DEBUG_COUNTING = 0x773E, // the counter started by the debug menu runs
    WORK_RESULT_COINS_0 = 0x7766, // three lines and their total, 10000: line not shown
    WORK_RESULT_COINS_1 = 0x7768,
    WORK_RESULT_COINS_2 = 0x776A,
    WORK_RESULT_COINS_TOTAL = 0x776C,
    WORK_DEBUG_NODE_COUNT = 0x779A, // debug menu only, counts A presses
    WORK_DEBUG_COINS_TO_ADD = 0x779C,
    WORK_DEBUG_COINS_TO_TAKE = 0x779E,
    WORK_PLAYER_ON_MAP = 0x782A, // u8 flags set when the map scene starts
    WORK_BOWSERJR_ON_MAP = 0x782B,
    WORK_7832 = 0x7832,
    WORK_DEBUG_CAMERA_7845 = 0x7845,
    WORK_DEBUG_CAMERA_MODE = 0x7846, // 0 preset, 1 moves the player, 2 moves a map object
    WORK_DEBUG_CAMERA_FOLLOWS = 0x7847, // mode 1: the camera still updates
    WORK_DEBUG_CAMERA_PRESET = 0x7849,
    WORK_DEBUG_CAMERA_ON = 0x784A,
    WORK_785C = 0x785C,
};
#define WORK_S8(off) (*(s8 *)&((u8 *)menuWork)[0x190000 + (off)])
#define WORK_U8(off) (*(u8 *)&((u8 *)menuWork)[0x190000 + (off)])
#define WORK_S16(off) (*(s16 *)&((u8 *)menuWork)[0x190000 + (off)])
#define WORK_S32(off) (*(s32 *)&((u8 *)menuWork)[0x190000 + (off)])

/* characters[idx].inGameMissionTracker, reached by byte offset (+0x9). */
#define MISSION_TRACKER(idx) \
    ((starMissionTrackingPair *)((u8 *)&challengeState->characters[idx] + 9))

#define SET_DIGIT(digit, value, place)   \
    switch (place) {                     \
    case 0:                              \
        (digit) = (value) / 100;         \
        break;                           \
    case 1:                              \
        (digit) = (value) / 10 % 10;     \
        break;                           \
    case 2:                              \
        (digit) = (value) % 10;          \
        break;                           \
    }

static inline s16 abs16(int v) {
    return v < 0 ? -v : v;
}

void fn_80036270(void *scene, u32 element, u32 part, int frame, s16 *x, s16 *y);
void fn_2_68E68(void);
void fn_2_8FD14(void);
void fn_2_8AEE0(void);
void updateMenuSceneCamera(void);
void updateMenuSceneActors(void);
extern DrawingSceneStruct *currentDrawingItem;
extern ChallengeWork *menuWork;
extern ChallengeState *challengeState;
extern u8 *superstarFlagsPtr;
extern u8 recordsCharacterToCharID[0x20];
extern u8 challengeCaptainCharIDs[];
extern int determineIfMissionDescriptionIsShown(int charID);
extern int countStarMissionsCompleted(int charID);
extern int countCharacterStarMissions(int charIdx);
extern s32 playMenuSound(s32 arg0);
extern s32 challenge_isCharRecruited(u8 arg0);

void largeMenuTable_addEntries(void *arg0, int count);
void smallMenuTable_addEntries(void *arg0, int count);
s16 fn_2_53BC8(void *arg0);
s16 fn_2_53AA4(void *arg0);

UIRecordDescriptor challengeBoardUILayout[667] = {
    {0, 196, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFF00, 0, 9, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 82, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 63, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 69, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 71, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 73, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 76, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 64, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 70, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 72, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 74, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 77, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 11, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 12, {0}, 0xFFFFFFFF, 0, 7, 14, 0x08, {0}, 1, 0},
    {0, 11, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 12, {0}, 0xFFFFFFFF, 0, 6, 16, 0x08, {0}, 1, 2},
    {0, 80, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 79, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 61, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 62, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 51, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 57, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 10, {0}, 0xFFFFFFFF, 0, 8, 23, 0x08, {0}, 1, 2},
    {0, 10, {0}, 0xFFFFFFFF, 0, 8, 23, 0x08, {0}, 1, 1},
    {0, 10, {0}, 0xFFFFFFFF, 0, 8, 23, 0x08, {0}, 1, 0},
    {0, 213, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 190, {0}, 0xFFFFFFFF, 0, 6, 27, 0x01, {0}, 1, 0},
    {0, 206, {0}, 0xFFFFFFFF, 0, 6, 27, 0x01, {0}, 1, 7},
    {0, 206, {0}, 0xFFFFFFFF, 0, 6, 27, 0x01, {0}, 1, 6},
    {0, 206, {0}, 0xFFFFFFFF, 0, 6, 27, 0x01, {0}, 1, 5},
    {0, 206, {0}, 0xFFFFFFFF, 0, 6, 27, 0x01, {0}, 1, 4},
    {0, 220, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 199, {0}, 0xFFFFFFFF, 0, 6, 33, 0x01, {0}, 1, 2},
    {0, 226, {0}, 0xFFFFFFFF, 0, 6, 33, 0x01, {0}, 1, 3},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 33, 0x01, {0}, 1, 2},
    {0, 224, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 6, 37, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 37, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 6, 37, 0x01, {0}, 1, 0},
    {0, 202, {0}, 0xFFFFFFFF, 0, 6, 37, 0x01, {0}, 1, 0},
    {0, 220, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 199, {0}, 0xFFFFFFFF, 0, 6, 42, 0x01, {0}, 1, 2},
    {0, 226, {0}, 0xFFFFFFFF, 0, 6, 42, 0x01, {0}, 1, 3},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 42, 0x01, {0}, 1, 2},
    {0, 224, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 6, 46, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 46, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 6, 49, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 49, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 6, 52, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 52, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 6, 52, 0x01, {0}, 1, 0},
    {0, 203, {0}, 0xFFFFFFFF, 0, 6, 52, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 6, 57, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 57, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 6, 57, 0x01, {0}, 1, 0},
    {0, 203, {0}, 0xFFFFFFFF, 0, 6, 57, 0x01, {0}, 1, 0},
    {0, 93, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 92, {0}, 0xFFFFFFFF, 0, 7, 62, 0x08, {0}, 1, 0},
    {0, 89, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 0},
    {0, 90, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 1},
    {0, 90, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 2},
    {0, 90, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 3},
    {0, 90, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 4},
    {0, 90, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 5},
    {0, 90, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 6},
    {0, 91, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 1},
    {0, 91, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 2},
    {0, 91, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 3},
    {0, 91, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 4},
    {0, 91, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 5},
    {0, 91, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 6},
    {0, 95, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 1},
    {0, 95, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 2},
    {0, 95, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 3},
    {0, 95, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 4},
    {0, 95, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 5},
    {0, 95, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 6},
    {0, 96, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 1},
    {0, 96, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 2},
    {0, 96, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 3},
    {0, 96, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 4},
    {0, 96, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 5},
    {0, 96, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 6},
    {0, 97, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 1},
    {0, 97, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 2},
    {0, 97, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 3},
    {0, 97, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 4},
    {0, 97, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 5},
    {0, 97, {0}, 0xFFFFFFFF, 0, 8, 63, 0x08, {0}, 1, 6},
    {0, 98, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 1},
    {0, 98, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 2},
    {0, 98, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 3},
    {0, 98, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 4},
    {0, 98, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 5},
    {0, 98, {0}, 0xFFFFFFFF, 0, 6, 63, 0x08, {0}, 1, 6},
    {0, 94, {0}, 0xFFFFFFFF, 0, 7, 63, 0x08, {0}, 1, 0},
    {0, 100, {0}, 0xFFFFFFFF, 0, 7, 101, 0x08, {0}, 1, 0},
    {0, 99, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 14, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 15, {0}, 0xFFFFFFFF, 0, 8, 104, 0x08, {0}, 1, 3},
    {0, 18, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 0},
    {0, 17, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 0},
    {0, 22, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 1},
    {0, 9, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 2},
    {0, 9, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 3},
    {0, 9, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 4},
    {0, 23, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 5},
    {0, 25, {0}, 0xFFFFFFFF, 0, 8, 105, 0x08, {0}, 1, 6},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 0},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 1},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 2},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 3},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 4},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 5},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 6},
    {0, 131, {0}, 0xFFFFFFFF, 0, 8, 108, 0x01, {0}, 1, 7},
    {0, 31, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 30, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 55, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 31},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 126, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 126, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 126, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 126, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 30},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 29},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 136, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 136, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 136, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 136, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 28},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 141, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 141, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 141, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 141, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 27},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 146, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 146, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 146, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 146, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 26},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 151, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 151, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 151, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 151, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 25},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 156, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 156, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 156, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 156, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 24},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 23},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 166, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 166, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 166, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 166, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 22},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 171, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 171, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 171, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 171, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 21},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 176, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 176, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 176, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 176, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 20},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 181, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 181, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 181, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 181, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 19},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 186, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 186, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 186, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 186, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 18},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 17},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 196, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 196, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 196, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 196, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 16},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 201, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 201, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 201, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 201, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 15},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 206, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 206, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 206, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 206, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 14},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 211, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 211, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 211, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 211, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 13},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 216, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 216, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 216, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 216, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 12},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 11},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 226, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 226, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 226, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 226, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 10},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 231, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 231, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 231, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 231, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 9},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 236, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 236, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 236, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 236, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 8},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 241, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 241, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 241, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 241, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 7},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 246, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 246, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 246, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 246, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 6},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 5},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 256, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 256, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 256, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 256, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 4},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 261, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 261, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 261, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 261, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 3},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 266, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 266, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 266, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 266, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 2},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 271, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 271, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 271, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 271, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 1},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 276, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 276, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 276, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 276, 0x15, {0}, 1, 4},
    {0, 54, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 0},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 2},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 4},
    {0, 63, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 62, {0}, 0xFFFFFFFF, 0, 6, 286, 0x15, {0}, 1, 0},
    {0, 64, {0}, 0xFFFFFFFF, 0, 6, 286, 0x15, {0}, 1, 0},
    {0, 105, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 19},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 18},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 17},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 16},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 15},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 14},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 13},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 12},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 11},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 10},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 9},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 8},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 7},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 6},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 5},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 4},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 3},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 2},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 1},
    {0, 103, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 19},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 310, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 18},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 312, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 17},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 314, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 16},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 316, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 15},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 318, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 14},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 320, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 13},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 322, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 12},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 324, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 11},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 326, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 10},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 328, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 9},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 330, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 8},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 332, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 7},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 334, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 6},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 336, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 5},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 338, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 4},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 340, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 3},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 342, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 2},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 344, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 1},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 346, 0x08, {0}, 1, 0},
    {0, 106, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 0},
    {0, 100, {0}, 0xFFFFFFFF, 0, 6, 348, 0x08, {0}, 1, 0},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 19},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 18},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 17},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 16},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 15},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 14},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 13},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 12},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 11},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 10},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 9},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 8},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 7},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 6},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 5},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 4},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 3},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 2},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 1},
    {0, 107, {0}, 0xFFFFFFFF, 0, 6, 289, 0x08, {0}, 1, 0},
    {0, 80, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 72, {0}, 0xFFFFFFFF, 0, 5, 370, 0x15, {0}, 1, 0},
    {0, 88, {0}, 0xFFFFFFFF, 0, 5, 370, 0x15, {0}, 1, 2},
    {0, 86, {0}, 0xFFFFFFFF, 0, 5, 370, 0x15, {0}, 1, 1},
    {0, 89, {0}, 0xFFFFFFFF, 0, 5, 370, 0x15, {0}, 1, 3},
    {0, 84, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 9},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 8},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 7},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 6},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 5},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 4},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 3},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 2},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 1},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 0},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 9},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 8},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 7},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 6},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 5},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 4},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 3},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 2},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 1},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 0},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 9},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 8},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 7},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 6},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 5},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 4},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 3},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 2},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 1},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 0},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 9},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 8},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 7},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 6},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 5},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 4},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 3},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 2},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 1},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 375, 0x15, {0}, 1, 0},
    {0, 87, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 79, {0}, 0xFFFFFFFF, 0, 5, 416, 0x15, {0}, 1, 0},
    {0, 67, {0}, 0xFFFFFFFF, 0, 5, 417, 0x15, {0}, 1, 0},
    {0, 71, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 71, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 70, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 225, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 197, {0}, 0xFFFFFFFF, 0, 6, 422, 0x01, {0}, 1, 0},
    {0, 226, {0}, 0xFFFFFFFF, 0, 6, 422, 0x01, {0}, 1, 1},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 422, 0x01, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 2, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 6, 427, 0x01, {0}, 1, 0},
    {0, 55, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 31},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 430, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 430, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 430, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 430, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 430, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 30},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 436, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 436, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 436, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 436, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 436, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 29},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 442, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 442, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 442, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 442, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 442, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 28},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 448, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 448, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 448, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 448, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 448, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 27},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 454, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 454, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 454, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 454, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 454, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 26},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 460, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 460, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 460, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 460, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 460, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 25},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 466, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 466, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 466, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 466, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 466, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 24},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 472, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 472, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 472, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 472, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 472, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 23},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 478, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 478, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 478, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 478, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 478, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 22},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 484, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 484, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 484, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 484, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 484, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 21},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 490, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 490, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 490, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 490, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 490, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 20},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 496, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 496, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 496, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 496, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 496, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 19},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 502, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 502, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 502, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 502, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 502, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 18},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 508, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 508, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 508, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 508, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 508, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 17},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 514, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 514, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 514, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 514, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 514, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 16},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 520, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 520, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 520, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 520, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 520, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 15},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 526, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 526, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 526, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 526, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 526, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 14},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 532, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 532, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 532, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 532, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 532, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 13},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 538, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 538, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 538, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 538, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 538, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 12},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 544, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 544, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 544, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 544, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 544, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 11},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 550, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 550, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 550, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 550, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 550, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 10},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 556, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 556, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 556, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 556, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 556, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 9},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 562, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 562, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 562, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 562, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 562, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 8},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 568, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 568, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 568, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 568, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 568, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 7},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 574, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 574, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 574, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 574, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 574, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 6},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 580, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 580, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 580, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 580, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 580, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 5},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 586, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 586, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 586, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 586, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 586, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 4},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 592, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 592, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 592, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 592, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 592, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 3},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 598, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 598, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 598, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 598, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 598, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 2},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 604, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 604, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 604, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 604, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 604, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 1},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 610, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 610, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 610, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 610, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 610, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 429, 0x15, {0}, 1, 0},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 616, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 616, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 616, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 616, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 616, 0x15, {0}, 1, 2},
    {0, 63, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 61, {0}, 0xFFFFFFFF, 0, 6, 622, 0x15, {0}, 1, 0},
    {0, 64, {0}, 0xFFFFFFFF, 0, 6, 622, 0x15, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 6, 625, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 625, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 6, 625, 0x01, {0}, 1, 0},
    {0, 203, {0}, 0xFFFFFFFF, 0, 6, 625, 0x01, {0}, 1, 0},
    {0, 33, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 32, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 0},
    {0, 40, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 1},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 2},
    {0, 35, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 3},
    {0, 37, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 4},
    {0, 38, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 5},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 6},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 7},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 630, 0x08, {0}, 1, 8},
    {0, 41, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 1},
    {0, 39, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 2},
    {0, 39, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 3},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 4},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 5},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 6},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 7},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 8},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 9},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 10},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 11},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 12},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 13},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 14},
    {0, 42, {0}, 0xFFFFFFFF, 0, 5, 640, 0x08, {0}, 1, 15},
    {1, 67, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {1, 67, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 80, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 79, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 85, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x08, {0}, 1, 0},
    {0, 219, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 198, {0}, 0xFFFFFFFF, 0, 6, 662, 0x01, {0}, 1, 2},
    {0, 226, {0}, 0xFFFFFFFF, 0, 6, 662, 0x01, {0}, 1, 3},
    {1, 212, {0}, 0xFFFFFFFF, 0, 6, 662, 0x01, {0}, 1, 2},
    {UI_DESC_END},
};

MenuEntryDef challengeBoardMenuEntries[659] = {
    { (MenuEntryUpdate)fn_2_37430, 0, 0, 0, 0, 0, 0 },
    { (MenuEntryUpdate)fn_2_372AC, 1, 0, 1, 1, 0, 0 },
    { (MenuEntryUpdate)fn_2_3735C, 2, 0, 0, 2, 0, 0 },
    { (MenuEntryUpdate)fn_2_370F8, 3, 0, 2, 3, 0, 0 },
    { (MenuEntryUpdate)fn_2_36F44, 4, 0, 2, 4, 0, 0 },
    { (MenuEntryUpdate)fn_2_36D04, 5, 0, 5, 5, 0, 0 },
    { (MenuEntryUpdate)fn_2_36D04, 6, 0, 6, 6, 1, 0 },
    { (MenuEntryUpdate)fn_2_36D04, 7, 0, 7, 7, 2, 0 },
    { (MenuEntryUpdate)fn_2_36B30, 8, 0, 3, 8, 0, 0 },
    { (MenuEntryUpdate)fn_2_36F44, 9, 1, 8, 9, 0, 0 },
    { (MenuEntryUpdate)fn_2_36D04, 10, 1, 10, 10, 3, 0 },
    { (MenuEntryUpdate)fn_2_36D04, 11, 1, 11, 11, 4, 0 },
    { (MenuEntryUpdate)fn_2_36D04, 12, 1, 12, 12, 5, 0 },
    { (MenuEntryUpdate)fn_2_36B30, 13, 1, 9, 13, 0, 0 },
    { (MenuEntryUpdate)fn_2_3697C, 14, 0, 4, 14, 0, 0 },
    { (MenuEntryUpdate)fn_2_36750, 15, 0, 4, 15, 0, 0 },
    { (MenuEntryUpdate)fn_2_3697C, 16, 1, 13, 16, 0, 0 },
    { (MenuEntryUpdate)fn_2_36750, 17, 1, 13, 17, 0, 0 },
    { (MenuEntryUpdate)fn_2_36590, 18, 0, 14, 19, 0, 0 },
    { (MenuEntryUpdate)fn_2_36204, 19, 0, 7, 20, 0, 0 },
    { (MenuEntryUpdate)fn_2_36204, 20, 1, 12, 21, 0, 0 },
    { (MenuEntryUpdate)fn_2_36074, 21, 0, 54, 22, 0, 0 },
    { (MenuEntryUpdate)fn_2_35EC0, 26, 0, 22, 27, 0, 0 },
    { (MenuEntryUpdate)challengePauseMenu_updateElement190, 27, 0, 22, 28, 0, 0 },
    { (MenuEntryUpdate)challengePauseMenu_updateOption, 28, 0, 22, 29, 0, 0 },
    { (MenuEntryUpdate)challengePauseMenu_updateOption, 29, 1, 22, 30, 1, 0 },
    { (MenuEntryUpdate)challengePauseMenu_updateOption, 30, 2, 22, 31, 25, 0 },
    { (MenuEntryUpdate)challengePauseMenu_updateOption, 31, 3, 22, 32, 3, 0 },
    { (MenuEntryUpdate)challengeSavePrompt_updateRoot, 32, 0, 23, 33, 0, 0 },
    { (MenuEntryUpdate)challengeSavePrompt_updateBacking, 33, 0, 23, 34, 0, 0 },
    { (MenuEntryUpdate)challengeSavePrompt_updateCursor, 34, 0, 23, 35, 0, 0 },
    { (MenuEntryUpdate)challengeSavePrompt_updateText, 35, 0, 23, 36, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateRoot, 36, 0, 24, 37, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateElement196, 37, 0, 24, 38, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateText, 38, 0, 24, 39, 3, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateElement204, 39, 0, 24, 40, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateDifficultyIcon, 40, 0, 24, 41, 0, 0 },
    { yesNoPrompt_updateRoot, 41, 0, 36, 42, 0, 0 },
    { yesNoPrompt_updateBacking, 42, 0, 36, 43, 0, 0 },
    { yesNoPrompt_updateCursor, 43, 0, 36, 44, 0, 0 },
    { yesNoPrompt_updateText, 44, 0, 36, 45, 0, 0 },
    { bowserUnlockPopup_updateRoot, 45, 0, 39, 46, 0, 0 },
    { bowserUnlockPopup_updateElement196, 46, 0, 39, 47, 0, 0 },
    { bowserUnlockPopup_updateText, 47, 0, 39, 48, 0, 0 },
    { bowserCastleUnlockPopup_updateRoot, 48, 0, 40, 49, 0, 0 },
    { bowserCastleUnlockPopup_updateElement196, 49, 0, 40, 50, 0, 0 },
    { bowserCastleUnlockPopup_updateText, 50, 0, 40, 51, 0, 0 },
    { characterUnlockPopup_updateRoot, 51, 0, 41, 52, 0, 0 },
    { characterUnlockPopup_updateElement196, 52, 0, 41, 53, 0, 0 },
    { characterUnlockPopup_updateText, 53, 0, 41, 54, 3, 0 },
    { characterUnlockPopup_updateElement204, 54, 0, 41, 55, 0, 0 },
    { characterUnlockPopup_updateCharacterIcon, 55, 0, 41, 56, 0, 0 },
    { newSuperstarPopup_updateRoot, 56, 0, 42, 57, 0, 0 },
    { newSuperstarPopup_updateElement196, 57, 0, 42, 58, 0, 0 },
    { newSuperstarPopup_updateText, 58, 0, 42, 59, 3, 0 },
    { newSuperstarPopup_updateElement204, 59, 0, 42, 60, 0, 0 },
    { newSuperstarPopup_updateCharacterIcon, 60, 0, 42, 61, 0, 0 },
    { challengeShop_updateRoot, 61, 0, 43, 62, 0, 0 },
    { challengeShop_updateListRoot, 62, 0, 43, 63, 0, 0 },
    { challengeShop_updateElement89, 63, 0, 43, 64, 0, 0 },
    { challengeShop_updateRowPlate, 64, 0, 43, 70, 0, 0 },
    { challengeShop_updateRowPlate, 65, 1, 43, 69, 0, 0 },
    { challengeShop_updateRowPlate, 66, 2, 43, 68, 0, 0 },
    { challengeShop_updateRowPlate, 67, 3, 43, 67, 0, 0 },
    { challengeShop_updateRowPlate, 68, 4, 43, 66, 0, 0 },
    { challengeShop_updateRowPlate, 69, 5, 43, 65, 0, 0 },
    { challengeShop_updateRowMark, 70, 0, 43, 76, 0, 0 },
    { challengeShop_updateRowMark, 71, 1, 43, 75, 0, 0 },
    { challengeShop_updateRowMark, 72, 2, 43, 74, 0, 0 },
    { challengeShop_updateRowMark, 73, 3, 43, 73, 0, 0 },
    { challengeShop_updateRowMark, 74, 4, 43, 72, 0, 0 },
    { challengeShop_updateRowMark, 75, 5, 43, 71, 0, 0 },
    { challengeShop_updateRowName, 76, 0, 43, 82, 0, 0 },
    { challengeShop_updateRowName, 77, 1, 43, 81, 0, 0 },
    { challengeShop_updateRowName, 78, 2, 43, 80, 0, 0 },
    { challengeShop_updateRowName, 79, 3, 43, 79, 0, 0 },
    { challengeShop_updateRowName, 80, 4, 43, 78, 0, 0 },
    { challengeShop_updateRowName, 81, 5, 43, 77, 0, 0 },
    { challengeShop_updateRowPrice, 82, 0, 43, 88, 0, 0 },
    { challengeShop_updateRowPrice, 83, 1, 43, 87, 0, 0 },
    { challengeShop_updateRowPrice, 84, 2, 43, 86, 0, 0 },
    { challengeShop_updateRowPrice, 85, 3, 43, 85, 0, 0 },
    { challengeShop_updateRowPrice, 86, 4, 43, 84, 0, 0 },
    { challengeShop_updateRowPrice, 87, 5, 43, 83, 0, 0 },
    { challengeShop_updateRowHighlight, 88, 0, 43, 94, 0, 0 },
    { challengeShop_updateRowHighlight, 89, 1, 43, 93, 0, 0 },
    { challengeShop_updateRowHighlight, 90, 2, 43, 92, 0, 0 },
    { challengeShop_updateRowHighlight, 91, 3, 43, 91, 0, 0 },
    { challengeShop_updateRowHighlight, 92, 4, 43, 90, 0, 0 },
    { challengeShop_updateRowHighlight, 93, 5, 43, 89, 0, 0 },
    { challengeShop_updateRowCursor, 94, 0, 43, 100, 0, 0 },
    { challengeShop_updateRowCursor, 95, 1, 43, 99, 0, 0 },
    { challengeShop_updateRowCursor, 96, 2, 43, 98, 0, 0 },
    { challengeShop_updateRowCursor, 97, 3, 43, 97, 0, 0 },
    { challengeShop_updateRowCursor, 98, 4, 43, 96, 0, 0 },
    { challengeShop_updateRowCursor, 99, 5, 43, 95, 0, 0 },
    { challengeShop_updateElement99, 100, 0, 43, 103, 0, 0 },
    { challengeShop_updateSelectedItemFrame, 101, 0, 43, 101, 0, 0 },
    { challengeShop_updateSelectedItemPicture, 102, 0, 43, 102, 0, 0 },
    { challengeHud_updateRoot, 103, 0, 44, 104, 0, 0 },
    { challengeHud_updateElement15, 104, 0, 44, 105, 0, 0 },
    { challengeHud_updateDifficultyIcon, 105, 0, 44, 107, 0, 0 },
    { challengeHud_updateLineupPanel, 106, 0, 44, 108, 0, 0 },
    { challengeHud_updateTeammateIcon, 107, 0, 44, 114, 0, 0 },
    { challengeHud_updateTeammateIcon, 108, 1, 44, 115, 0, 0 },
    { challengeHud_updateTeammateIcon, 109, 2, 44, 116, 0, 0 },
    { challengeHud_updateTeammateIcon, 110, 3, 44, 117, 0, 0 },
    { challengeHud_updateTeammateIcon, 111, 4, 44, 118, 0, 0 },
    { challengeHud_updateTeammateIcon, 112, 5, 44, 119, 0, 0 },
    { challengeHud_updateTeammateIcon, 113, 6, 44, 120, 0, 0 },
    { challengeHud_updateTeammateIcon, 114, 7, 44, 121, 0, 0 },
    { challengeHud_updateCoinDigit, 115, 0, 45, 109, 0, 0 },
    { challengeHud_updateCoinDigit, 116, 1, 45, 110, 0, 0 },
    { challengeHud_updateCoinDigit, 117, 2, 45, 111, 0, 0 },
    { challengeHud_updateCurrentItem, 118, 0, 46, 112, 0, 0 },
    { challengeHud_updateNoItem, 119, 0, 46, 113, 0, 0 },
    { fn_2_2E5C8, 120, 0, 47, 122, 0, 0 },
    { fn_2_2E44C, 121, 0, 48, 123, 0, 0 },
    { challengeHud_updateElement18, 122, 0, 44, 106, 0, 0 },
    { fn_2_2E17C, 123, 0, 49, 124, 0, 0 },
    { growthRoster_updateRoot, 124, 0, 50, 125, 0, 0 },
    { growthRoster_updateSlot, 125, 0, 50, 126, 0, 0 },
    { growthRoster_updateCharacterIcon, 126, 0, 50, 130, 0, 0 },
    { growthRoster_updateSuperstarMark, 127, 0, 50, 129, 0, 0 },
    { growthRoster_updateCursor, 128, 0, 50, 127, 0, 0 },
    { growthRoster_updateNonSuperstarPlate, 129, 0, 50, 128, 0, 0 },
    { growthRoster_updateSlot, 130, 0, 50, 131, 1, 0 },
    { growthRoster_updateCharacterIcon, 131, 0, 50, 135, 1, 0 },
    { growthRoster_updateSuperstarMark, 132, 0, 50, 134, 1, 0 },
    { growthRoster_updateCursor, 133, 0, 50, 132, 1, 0 },
    { growthRoster_updateNonSuperstarPlate, 134, 0, 50, 133, 1, 0 },
    { growthRoster_updateSlot, 135, 0, 50, 136, 2, 0 },
    { growthRoster_updateCharacterIcon, 136, 0, 50, 140, 2, 0 },
    { growthRoster_updateSuperstarMark, 137, 0, 50, 139, 2, 0 },
    { growthRoster_updateCursor, 138, 0, 50, 137, 2, 0 },
    { growthRoster_updateNonSuperstarPlate, 139, 0, 50, 138, 2, 0 },
    { growthRoster_updateSlot, 140, 0, 50, 141, 3, 0 },
    { growthRoster_updateCharacterIcon, 141, 0, 50, 145, 3, 0 },
    { growthRoster_updateSuperstarMark, 142, 0, 50, 144, 3, 0 },
    { growthRoster_updateCursor, 143, 0, 50, 142, 3, 0 },
    { growthRoster_updateNonSuperstarPlate, 144, 0, 50, 143, 3, 0 },
    { growthRoster_updateSlot, 145, 0, 50, 146, 4, 0 },
    { growthRoster_updateCharacterIcon, 146, 0, 50, 150, 4, 0 },
    { growthRoster_updateSuperstarMark, 147, 0, 50, 149, 4, 0 },
    { growthRoster_updateCursor, 148, 0, 50, 147, 4, 0 },
    { growthRoster_updateNonSuperstarPlate, 149, 0, 50, 148, 4, 0 },
    { growthRoster_updateSlot, 150, 0, 50, 151, 5, 0 },
    { growthRoster_updateCharacterIcon, 151, 0, 50, 155, 5, 0 },
    { growthRoster_updateSuperstarMark, 152, 0, 50, 154, 5, 0 },
    { growthRoster_updateCursor, 153, 0, 50, 152, 5, 0 },
    { growthRoster_updateNonSuperstarPlate, 154, 0, 50, 153, 5, 0 },
    { growthRoster_updateSlot, 155, 0, 50, 156, 6, 0 },
    { growthRoster_updateCharacterIcon, 156, 0, 50, 160, 6, 0 },
    { growthRoster_updateSuperstarMark, 157, 0, 50, 159, 6, 0 },
    { growthRoster_updateCursor, 158, 0, 50, 157, 6, 0 },
    { growthRoster_updateNonSuperstarPlate, 159, 0, 50, 158, 6, 0 },
    { growthRoster_updateSlot, 160, 0, 50, 161, 7, 0 },
    { growthRoster_updateCharacterIcon, 161, 0, 50, 165, 7, 0 },
    { growthRoster_updateSuperstarMark, 162, 0, 50, 164, 7, 0 },
    { growthRoster_updateCursor, 163, 0, 50, 162, 7, 0 },
    { growthRoster_updateNonSuperstarPlate, 164, 0, 50, 163, 7, 0 },
    { growthRoster_updateSlot, 165, 0, 50, 166, 8, 0 },
    { growthRoster_updateCharacterIcon, 166, 0, 50, 170, 8, 0 },
    { growthRoster_updateSuperstarMark, 167, 0, 50, 169, 8, 0 },
    { growthRoster_updateCursor, 168, 0, 50, 167, 8, 0 },
    { growthRoster_updateNonSuperstarPlate, 169, 0, 50, 168, 8, 0 },
    { growthRoster_updateSlot, 170, 0, 50, 171, 9, 0 },
    { growthRoster_updateCharacterIcon, 171, 0, 50, 175, 9, 0 },
    { growthRoster_updateSuperstarMark, 172, 0, 50, 174, 9, 0 },
    { growthRoster_updateCursor, 173, 0, 50, 172, 9, 0 },
    { growthRoster_updateNonSuperstarPlate, 174, 0, 50, 173, 9, 0 },
    { growthRoster_updateSlot, 175, 0, 50, 176, 10, 0 },
    { growthRoster_updateCharacterIcon, 176, 0, 50, 180, 10, 0 },
    { growthRoster_updateSuperstarMark, 177, 0, 50, 179, 10, 0 },
    { growthRoster_updateCursor, 178, 0, 50, 177, 10, 0 },
    { growthRoster_updateNonSuperstarPlate, 179, 0, 50, 178, 10, 0 },
    { growthRoster_updateSlot, 180, 0, 50, 181, 11, 0 },
    { growthRoster_updateCharacterIcon, 181, 0, 50, 185, 11, 0 },
    { growthRoster_updateSuperstarMark, 182, 0, 50, 184, 11, 0 },
    { growthRoster_updateCursor, 183, 0, 50, 182, 11, 0 },
    { growthRoster_updateNonSuperstarPlate, 184, 0, 50, 183, 11, 0 },
    { growthRoster_updateSlot, 185, 0, 50, 186, 12, 0 },
    { growthRoster_updateCharacterIcon, 186, 0, 50, 190, 12, 0 },
    { growthRoster_updateSuperstarMark, 187, 0, 50, 189, 12, 0 },
    { growthRoster_updateCursor, 188, 0, 50, 187, 12, 0 },
    { growthRoster_updateNonSuperstarPlate, 189, 0, 50, 188, 12, 0 },
    { growthRoster_updateSlot, 190, 0, 50, 191, 13, 0 },
    { growthRoster_updateCharacterIcon, 191, 0, 50, 195, 13, 0 },
    { growthRoster_updateSuperstarMark, 192, 0, 50, 194, 13, 0 },
    { growthRoster_updateCursor, 193, 0, 50, 192, 13, 0 },
    { growthRoster_updateNonSuperstarPlate, 194, 0, 50, 193, 13, 0 },
    { growthRoster_updateSlot, 195, 0, 50, 196, 14, 0 },
    { growthRoster_updateCharacterIcon, 196, 0, 50, 200, 14, 0 },
    { growthRoster_updateSuperstarMark, 197, 0, 50, 199, 14, 0 },
    { growthRoster_updateCursor, 198, 0, 50, 197, 14, 0 },
    { growthRoster_updateNonSuperstarPlate, 199, 0, 50, 198, 14, 0 },
    { growthRoster_updateSlot, 200, 0, 50, 201, 15, 0 },
    { growthRoster_updateCharacterIcon, 201, 0, 50, 205, 15, 0 },
    { growthRoster_updateSuperstarMark, 202, 0, 50, 204, 15, 0 },
    { growthRoster_updateCursor, 203, 0, 50, 202, 15, 0 },
    { growthRoster_updateNonSuperstarPlate, 204, 0, 50, 203, 15, 0 },
    { growthRoster_updateSlot, 205, 0, 50, 206, 16, 0 },
    { growthRoster_updateCharacterIcon, 206, 0, 50, 210, 16, 0 },
    { growthRoster_updateSuperstarMark, 207, 0, 50, 209, 16, 0 },
    { growthRoster_updateCursor, 208, 0, 50, 207, 16, 0 },
    { growthRoster_updateNonSuperstarPlate, 209, 0, 50, 208, 16, 0 },
    { growthRoster_updateSlot, 210, 0, 50, 211, 17, 0 },
    { growthRoster_updateCharacterIcon, 211, 0, 50, 215, 17, 0 },
    { growthRoster_updateSuperstarMark, 212, 0, 50, 214, 17, 0 },
    { growthRoster_updateCursor, 213, 0, 50, 212, 17, 0 },
    { growthRoster_updateNonSuperstarPlate, 214, 0, 50, 213, 17, 0 },
    { growthRoster_updateSlot, 215, 0, 50, 216, 18, 0 },
    { growthRoster_updateCharacterIcon, 216, 0, 50, 220, 18, 0 },
    { growthRoster_updateSuperstarMark, 217, 0, 50, 219, 18, 0 },
    { growthRoster_updateCursor, 218, 0, 50, 217, 18, 0 },
    { growthRoster_updateNonSuperstarPlate, 219, 0, 50, 218, 18, 0 },
    { growthRoster_updateSlot, 220, 0, 50, 221, 19, 0 },
    { growthRoster_updateCharacterIcon, 221, 0, 50, 225, 19, 0 },
    { growthRoster_updateSuperstarMark, 222, 0, 50, 224, 19, 0 },
    { growthRoster_updateCursor, 223, 0, 50, 222, 19, 0 },
    { growthRoster_updateNonSuperstarPlate, 224, 0, 50, 223, 19, 0 },
    { growthRoster_updateSlot, 225, 0, 50, 226, 20, 0 },
    { growthRoster_updateCharacterIcon, 226, 0, 50, 230, 20, 0 },
    { growthRoster_updateSuperstarMark, 227, 0, 50, 229, 20, 0 },
    { growthRoster_updateCursor, 228, 0, 50, 227, 20, 0 },
    { growthRoster_updateNonSuperstarPlate, 229, 0, 50, 228, 20, 0 },
    { growthRoster_updateSlot, 230, 0, 50, 231, 21, 0 },
    { growthRoster_updateCharacterIcon, 231, 0, 50, 235, 21, 0 },
    { growthRoster_updateSuperstarMark, 232, 0, 50, 234, 21, 0 },
    { growthRoster_updateCursor, 233, 0, 50, 232, 21, 0 },
    { growthRoster_updateNonSuperstarPlate, 234, 0, 50, 233, 21, 0 },
    { growthRoster_updateSlot, 235, 0, 50, 236, 22, 0 },
    { growthRoster_updateCharacterIcon, 236, 0, 50, 240, 22, 0 },
    { growthRoster_updateSuperstarMark, 237, 0, 50, 239, 22, 0 },
    { growthRoster_updateCursor, 238, 0, 50, 237, 22, 0 },
    { growthRoster_updateNonSuperstarPlate, 239, 0, 50, 238, 22, 0 },
    { growthRoster_updateSlot, 240, 0, 50, 241, 23, 0 },
    { growthRoster_updateCharacterIcon, 241, 0, 50, 245, 23, 0 },
    { growthRoster_updateSuperstarMark, 242, 0, 50, 244, 23, 0 },
    { growthRoster_updateCursor, 243, 0, 50, 242, 23, 0 },
    { growthRoster_updateNonSuperstarPlate, 244, 0, 50, 243, 23, 0 },
    { growthRoster_updateSlot, 245, 0, 50, 246, 24, 0 },
    { growthRoster_updateCharacterIcon, 246, 0, 50, 250, 24, 0 },
    { growthRoster_updateSuperstarMark, 247, 0, 50, 249, 24, 0 },
    { growthRoster_updateCursor, 248, 0, 50, 247, 24, 0 },
    { growthRoster_updateNonSuperstarPlate, 249, 0, 50, 248, 24, 0 },
    { growthRoster_updateSlot, 250, 0, 50, 251, 25, 0 },
    { growthRoster_updateCharacterIcon, 251, 0, 50, 255, 25, 0 },
    { growthRoster_updateSuperstarMark, 252, 0, 50, 254, 25, 0 },
    { growthRoster_updateCursor, 253, 0, 50, 252, 25, 0 },
    { growthRoster_updateNonSuperstarPlate, 254, 0, 50, 253, 25, 0 },
    { growthRoster_updateSlot, 255, 0, 50, 256, 26, 0 },
    { growthRoster_updateCharacterIcon, 256, 0, 50, 260, 26, 0 },
    { growthRoster_updateSuperstarMark, 257, 0, 50, 259, 26, 0 },
    { growthRoster_updateCursor, 258, 0, 50, 257, 26, 0 },
    { growthRoster_updateNonSuperstarPlate, 259, 0, 50, 258, 26, 0 },
    { growthRoster_updateSlot, 260, 0, 50, 261, 27, 0 },
    { growthRoster_updateCharacterIcon, 261, 0, 50, 265, 27, 0 },
    { growthRoster_updateSuperstarMark, 262, 0, 50, 264, 27, 0 },
    { growthRoster_updateCursor, 263, 0, 50, 262, 27, 0 },
    { growthRoster_updateNonSuperstarPlate, 264, 0, 50, 263, 27, 0 },
    { growthRoster_updateSlot, 265, 0, 50, 266, 28, 0 },
    { growthRoster_updateCharacterIcon, 266, 0, 50, 270, 28, 0 },
    { growthRoster_updateSuperstarMark, 267, 0, 50, 269, 28, 0 },
    { growthRoster_updateCursor, 268, 0, 50, 267, 28, 0 },
    { growthRoster_updateNonSuperstarPlate, 269, 0, 50, 268, 28, 0 },
    { growthRoster_updateSlot, 270, 0, 50, 271, 29, 0 },
    { growthRoster_updateCharacterIcon, 271, 0, 50, 275, 29, 0 },
    { growthRoster_updateSuperstarMark, 272, 0, 50, 274, 29, 0 },
    { growthRoster_updateCursor, 273, 0, 50, 272, 29, 0 },
    { growthRoster_updateNonSuperstarPlate, 274, 0, 50, 273, 29, 0 },
    { growthRoster_updateSlot, 275, 0, 50, 276, 30, 0 },
    { growthRoster_updateCharacterIcon, 276, 0, 50, 280, 30, 0 },
    { growthRoster_updateSuperstarMark, 277, 0, 50, 279, 30, 0 },
    { growthRoster_updateCursor, 278, 0, 50, 277, 30, 0 },
    { growthRoster_updateNonSuperstarPlate, 279, 0, 50, 278, 30, 0 },
    { growthRoster_updateSlot, 280, 0, 50, 281, 31, 0 },
    { growthRoster_updateCharacterIcon, 281, 0, 50, 285, 31, 0 },
    { growthRoster_updateSuperstarMark, 282, 0, 50, 284, 31, 0 },
    { growthRoster_updateCursor, 283, 0, 50, 282, 31, 0 },
    { growthRoster_updateNonSuperstarPlate, 284, 0, 50, 283, 31, 0 },
    { growthHeader_updateRoot, 285, 0, 52, 286, 0, 0 },
    { growthHeader_updateTitleIcon, 286, 0, 52, 288, 0, 0 },
    { growthHeader_updateElement62, 287, 0, 52, 287, 0, 0 },
    { itemHistory_updateRoot, 288, 0, 51, 289, 0, 0 },
    { itemHistory_updateSlot, 289, 0, 51, 290, 0, 0 },
    { itemHistory_updateSlot, 290, 1, 51, 291, 0, 0 },
    { itemHistory_updateSlot, 291, 2, 51, 292, 0, 0 },
    { itemHistory_updateSlot, 292, 3, 51, 293, 0, 0 },
    { itemHistory_updateSlot, 293, 4, 51, 294, 0, 0 },
    { itemHistory_updateSlot, 294, 5, 51, 295, 0, 0 },
    { itemHistory_updateSlot, 295, 6, 51, 296, 0, 0 },
    { itemHistory_updateSlot, 296, 7, 51, 297, 0, 0 },
    { itemHistory_updateSlot, 297, 8, 51, 298, 0, 0 },
    { itemHistory_updateSlot, 298, 9, 51, 299, 0, 0 },
    { itemHistory_updateSlot, 299, 10, 51, 300, 0, 0 },
    { itemHistory_updateSlot, 300, 11, 51, 301, 0, 0 },
    { itemHistory_updateSlot, 301, 12, 51, 302, 0, 0 },
    { itemHistory_updateSlot, 302, 13, 51, 303, 0, 0 },
    { itemHistory_updateSlot, 303, 14, 51, 304, 0, 0 },
    { itemHistory_updateSlot, 304, 15, 51, 305, 0, 0 },
    { itemHistory_updateSlot, 305, 16, 51, 306, 0, 0 },
    { itemHistory_updateSlot, 306, 17, 51, 307, 0, 0 },
    { itemHistory_updateSlot, 307, 18, 51, 308, 0, 0 },
    { itemHistory_updateSlot, 308, 19, 51, 309, 0, 0 },
    { itemHistory_updateOwnedMark, 309, 0, 51, 310, 0, 0 },
    { itemHistory_updateItemPicture, 310, 0, 51, 311, 0, 0 },
    { itemHistory_updateOwnedMark, 311, 1, 51, 312, 0, 0 },
    { itemHistory_updateItemPicture, 312, 1, 51, 313, 0, 0 },
    { itemHistory_updateOwnedMark, 313, 2, 51, 314, 0, 0 },
    { itemHistory_updateItemPicture, 314, 2, 51, 315, 0, 0 },
    { itemHistory_updateOwnedMark, 315, 3, 51, 316, 0, 0 },
    { itemHistory_updateItemPicture, 316, 3, 51, 317, 0, 0 },
    { itemHistory_updateOwnedMark, 317, 4, 51, 318, 0, 0 },
    { itemHistory_updateItemPicture, 318, 4, 51, 319, 0, 0 },
    { itemHistory_updateOwnedMark, 319, 5, 51, 320, 0, 0 },
    { itemHistory_updateItemPicture, 320, 5, 51, 321, 0, 0 },
    { itemHistory_updateOwnedMark, 321, 6, 51, 322, 0, 0 },
    { itemHistory_updateItemPicture, 322, 6, 51, 323, 0, 0 },
    { itemHistory_updateOwnedMark, 323, 7, 51, 324, 0, 0 },
    { itemHistory_updateItemPicture, 324, 7, 51, 325, 0, 0 },
    { itemHistory_updateOwnedMark, 325, 8, 51, 326, 0, 0 },
    { itemHistory_updateItemPicture, 326, 8, 51, 327, 0, 0 },
    { itemHistory_updateOwnedMark, 327, 9, 51, 328, 0, 0 },
    { itemHistory_updateItemPicture, 328, 9, 51, 329, 0, 0 },
    { itemHistory_updateOwnedMark, 329, 10, 51, 330, 0, 0 },
    { itemHistory_updateItemPicture, 330, 10, 51, 331, 0, 0 },
    { itemHistory_updateOwnedMark, 331, 11, 51, 332, 0, 0 },
    { itemHistory_updateItemPicture, 332, 11, 51, 333, 0, 0 },
    { itemHistory_updateOwnedMark, 333, 12, 51, 334, 0, 0 },
    { itemHistory_updateItemPicture, 334, 12, 51, 335, 0, 0 },
    { itemHistory_updateOwnedMark, 335, 13, 51, 336, 0, 0 },
    { itemHistory_updateItemPicture, 336, 13, 51, 337, 0, 0 },
    { itemHistory_updateOwnedMark, 337, 14, 51, 338, 0, 0 },
    { itemHistory_updateItemPicture, 338, 14, 51, 339, 0, 0 },
    { itemHistory_updateOwnedMark, 339, 15, 51, 340, 0, 0 },
    { itemHistory_updateItemPicture, 340, 15, 51, 341, 0, 0 },
    { itemHistory_updateOwnedMark, 341, 16, 51, 342, 0, 0 },
    { itemHistory_updateItemPicture, 342, 16, 51, 343, 0, 0 },
    { itemHistory_updateOwnedMark, 343, 17, 51, 344, 0, 0 },
    { itemHistory_updateItemPicture, 344, 17, 51, 345, 0, 0 },
    { itemHistory_updateOwnedMark, 345, 18, 51, 346, 0, 0 },
    { itemHistory_updateItemPicture, 346, 18, 51, 347, 0, 0 },
    { itemHistory_updateOwnedMark, 347, 19, 51, 348, 0, 0 },
    { itemHistory_updateItemPicture, 348, 19, 51, 349, 0, 0 },
    { itemHistory_updateOwnedIcon, 349, 0, 51, 350, 0, 0 },
    { itemHistory_updateOwnedIcon, 350, 1, 51, 351, 0, 0 },
    { itemHistory_updateOwnedIcon, 351, 2, 51, 352, 0, 0 },
    { itemHistory_updateOwnedIcon, 352, 3, 51, 353, 0, 0 },
    { itemHistory_updateOwnedIcon, 353, 4, 51, 354, 0, 0 },
    { itemHistory_updateOwnedIcon, 354, 5, 51, 355, 0, 0 },
    { itemHistory_updateOwnedIcon, 355, 6, 51, 356, 0, 0 },
    { itemHistory_updateOwnedIcon, 356, 7, 51, 357, 0, 0 },
    { itemHistory_updateOwnedIcon, 357, 8, 51, 358, 0, 0 },
    { itemHistory_updateOwnedIcon, 358, 9, 51, 359, 0, 0 },
    { itemHistory_updateOwnedIcon, 359, 10, 51, 360, 0, 0 },
    { itemHistory_updateOwnedIcon, 360, 11, 51, 361, 0, 0 },
    { itemHistory_updateOwnedIcon, 361, 12, 51, 362, 0, 0 },
    { itemHistory_updateOwnedIcon, 362, 13, 51, 363, 0, 0 },
    { itemHistory_updateOwnedIcon, 363, 14, 51, 364, 0, 0 },
    { itemHistory_updateOwnedIcon, 364, 15, 51, 365, 0, 0 },
    { itemHistory_updateOwnedIcon, 365, 16, 51, 366, 0, 0 },
    { itemHistory_updateOwnedIcon, 366, 17, 51, 367, 0, 0 },
    { itemHistory_updateOwnedIcon, 367, 18, 51, 368, 0, 0 },
    { itemHistory_updateOwnedIcon, 368, 19, 51, 369, 0, 0 },
    { starMissionPage_updateRoot, 369, 0, 53, 370, 0, 0 },
    { starMissionPage_updateElement72, 370, 0, 53, 371, 0, 0 },
    { starMissionPage_updateClassIcon, 371, 0, 53, 372, 0, 0 },
    { starMissionPage_updateSelectedCompleteMark, 372, 0, 53, 373, 0, 0 },
    { starMissionPage_updateGrid, 373, 0, 53, 375, 0, 0 },
    { starMissionPage_updateStar, 374, 0, 53, 376, 0, 0 },
    { starMissionPage_updateStar, 375, 1, 53, 377, 0, 0 },
    { starMissionPage_updateStar, 376, 2, 53, 378, 0, 0 },
    { starMissionPage_updateStar, 377, 3, 53, 379, 0, 0 },
    { starMissionPage_updateStar, 378, 4, 53, 380, 0, 0 },
    { starMissionPage_updateStar, 379, 5, 53, 381, 0, 0 },
    { starMissionPage_updateStar, 380, 6, 53, 382, 0, 0 },
    { starMissionPage_updateStar, 381, 7, 53, 383, 0, 0 },
    { starMissionPage_updateStar, 382, 8, 53, 384, 0, 0 },
    { starMissionPage_updateStar, 383, 9, 53, 385, 0, 0 },
    { starMissionPage_updateCompletedCursor, 384, 0, 53, 386, 0, 0 },
    { starMissionPage_updateCompletedCursor, 385, 1, 53, 387, 0, 0 },
    { starMissionPage_updateCompletedCursor, 386, 2, 53, 388, 0, 0 },
    { starMissionPage_updateCompletedCursor, 387, 3, 53, 389, 0, 0 },
    { starMissionPage_updateCompletedCursor, 388, 4, 53, 390, 0, 0 },
    { starMissionPage_updateCompletedCursor, 389, 5, 53, 391, 0, 0 },
    { starMissionPage_updateCompletedCursor, 390, 6, 53, 392, 0, 0 },
    { starMissionPage_updateCompletedCursor, 391, 7, 53, 393, 0, 0 },
    { starMissionPage_updateCompletedCursor, 392, 8, 53, 394, 0, 0 },
    { starMissionPage_updateCompletedCursor, 393, 9, 53, 395, 0, 0 },
    { starMissionPage_updateCompletedMark, 394, 0, 53, 396, 0, 0 },
    { starMissionPage_updateCompletedMark, 395, 1, 53, 397, 0, 0 },
    { starMissionPage_updateCompletedMark, 396, 2, 53, 398, 0, 0 },
    { starMissionPage_updateCompletedMark, 397, 3, 53, 399, 0, 0 },
    { starMissionPage_updateCompletedMark, 398, 4, 53, 400, 0, 0 },
    { starMissionPage_updateCompletedMark, 399, 5, 53, 401, 0, 0 },
    { starMissionPage_updateCompletedMark, 400, 6, 53, 402, 0, 0 },
    { starMissionPage_updateCompletedMark, 401, 7, 53, 403, 0, 0 },
    { starMissionPage_updateCompletedMark, 402, 8, 53, 404, 0, 0 },
    { starMissionPage_updateCompletedMark, 403, 9, 53, 405, 0, 0 },
    { starMissionPage_updateCursor, 404, 0, 53, 406, 0, 0 },
    { starMissionPage_updateCursor, 405, 1, 53, 407, 0, 0 },
    { starMissionPage_updateCursor, 406, 2, 53, 408, 0, 0 },
    { starMissionPage_updateCursor, 407, 3, 53, 409, 0, 0 },
    { starMissionPage_updateCursor, 408, 4, 53, 410, 0, 0 },
    { starMissionPage_updateCursor, 409, 5, 53, 411, 0, 0 },
    { starMissionPage_updateCursor, 410, 6, 53, 412, 0, 0 },
    { starMissionPage_updateCursor, 411, 7, 53, 413, 0, 0 },
    { starMissionPage_updateCursor, 412, 8, 53, 414, 0, 0 },
    { starMissionPage_updateCursor, 413, 9, 53, 415, 0, 0 },
    { starMissionPage_updateElement87, 414, 0, 53, 416, 0, 0 },
    { starMissionPage_updateElement79, 415, 0, 53, 417, 0, 0 },
    { starMissionPage_updateCharacterPicture, 416, 0, 53, 418, 0, 0 },
    { starMissionPage_updateElement89, 417, 0, 53, 374, 0, 0 },
    { starMissionPage_updateNameText, 418, 0, 53, 419, 0, 0 },
    { starMissionPage_updateRankText, 419, 0, 53, 420, 1, 0 },
    { starMissionPage_updateDescriptionText, 420, 0, 53, 421, 0, 0 },
    { yesNoPrompt_updateRoot, 421, 0, 38, 422, 0, 0 },
    { yesNoPrompt_updateBacking, 422, 0, 38, 423, 0, 0 },
    { yesNoPrompt_updateCursor, 423, 0, 38, 424, 0, 0 },
    { yesNoPrompt_updateText, 424, 0, 38, 425, 2, 0 },
    { fn_2_2A21C, 425, 0, 55, 426, 0, 0 },
    { matchResultRoster_updateRoot, 426, 0, 58, 429, 0, 0 },
    { matchResultRoster_updateSlot, 427, 0, 58, 430, 0, 0 },
    { matchResultRoster_updateCharacterIcon, 428, 0, 58, 435, 0, 0 },
    { matchResultRoster_updateBadge, 429, 0, 58, 433, 0, 0 },
    { matchResultRoster_updateNewStarBadge, 430, 0, 58, 434, 0, 0 },
    { matchResultRoster_updateCursor, 431, 0, 58, 431, 0, 0 },
    { matchResultRoster_updatePlate, 432, 0, 58, 432, 0, 0 },
    { matchResultRoster_updateSlot, 433, 0, 58, 436, 1, 0 },
    { matchResultRoster_updateCharacterIcon, 434, 0, 58, 441, 1, 0 },
    { matchResultRoster_updateBadge, 435, 0, 58, 439, 1, 0 },
    { matchResultRoster_updateNewStarBadge, 436, 0, 58, 440, 1, 0 },
    { matchResultRoster_updateCursor, 437, 0, 58, 437, 1, 0 },
    { matchResultRoster_updatePlate, 438, 0, 58, 438, 1, 0 },
    { matchResultRoster_updateSlot, 439, 0, 58, 442, 2, 0 },
    { matchResultRoster_updateCharacterIcon, 440, 0, 58, 447, 2, 0 },
    { matchResultRoster_updateBadge, 441, 0, 58, 445, 2, 0 },
    { matchResultRoster_updateNewStarBadge, 442, 0, 58, 446, 2, 0 },
    { matchResultRoster_updateCursor, 443, 0, 58, 443, 2, 0 },
    { matchResultRoster_updatePlate, 444, 0, 58, 444, 2, 0 },
    { matchResultRoster_updateSlot, 445, 0, 58, 448, 3, 0 },
    { matchResultRoster_updateCharacterIcon, 446, 0, 58, 453, 3, 0 },
    { matchResultRoster_updateBadge, 447, 0, 58, 451, 3, 0 },
    { matchResultRoster_updateNewStarBadge, 448, 0, 58, 452, 3, 0 },
    { matchResultRoster_updateCursor, 449, 0, 58, 449, 3, 0 },
    { matchResultRoster_updatePlate, 450, 0, 58, 450, 3, 0 },
    { matchResultRoster_updateSlot, 451, 0, 58, 454, 4, 0 },
    { matchResultRoster_updateCharacterIcon, 452, 0, 58, 459, 4, 0 },
    { matchResultRoster_updateBadge, 453, 0, 58, 457, 4, 0 },
    { matchResultRoster_updateNewStarBadge, 454, 0, 58, 458, 4, 0 },
    { matchResultRoster_updateCursor, 455, 0, 58, 455, 4, 0 },
    { matchResultRoster_updatePlate, 456, 0, 58, 456, 4, 0 },
    { matchResultRoster_updateSlot, 457, 0, 58, 460, 5, 0 },
    { matchResultRoster_updateCharacterIcon, 458, 0, 58, 465, 5, 0 },
    { matchResultRoster_updateBadge, 459, 0, 58, 463, 5, 0 },
    { matchResultRoster_updateNewStarBadge, 460, 0, 58, 464, 5, 0 },
    { matchResultRoster_updateCursor, 461, 0, 58, 461, 5, 0 },
    { matchResultRoster_updatePlate, 462, 0, 58, 462, 5, 0 },
    { matchResultRoster_updateSlot, 463, 0, 58, 466, 6, 0 },
    { matchResultRoster_updateCharacterIcon, 464, 0, 58, 471, 6, 0 },
    { matchResultRoster_updateBadge, 465, 0, 58, 469, 6, 0 },
    { matchResultRoster_updateNewStarBadge, 466, 0, 58, 470, 6, 0 },
    { matchResultRoster_updateCursor, 467, 0, 58, 467, 6, 0 },
    { matchResultRoster_updatePlate, 468, 0, 58, 468, 6, 0 },
    { matchResultRoster_updateSlot, 469, 0, 58, 472, 7, 0 },
    { matchResultRoster_updateCharacterIcon, 470, 0, 58, 477, 7, 0 },
    { matchResultRoster_updateBadge, 471, 0, 58, 475, 7, 0 },
    { matchResultRoster_updateNewStarBadge, 472, 0, 58, 476, 7, 0 },
    { matchResultRoster_updateCursor, 473, 0, 58, 473, 7, 0 },
    { matchResultRoster_updatePlate, 474, 0, 58, 474, 7, 0 },
    { matchResultRoster_updateSlot, 475, 0, 58, 478, 8, 0 },
    { matchResultRoster_updateCharacterIcon, 476, 0, 58, 483, 8, 0 },
    { matchResultRoster_updateBadge, 477, 0, 58, 481, 8, 0 },
    { matchResultRoster_updateNewStarBadge, 478, 0, 58, 482, 8, 0 },
    { matchResultRoster_updateCursor, 479, 0, 58, 479, 8, 0 },
    { matchResultRoster_updatePlate, 480, 0, 58, 480, 8, 0 },
    { matchResultRoster_updateSlot, 481, 0, 58, 484, 9, 0 },
    { matchResultRoster_updateCharacterIcon, 482, 0, 58, 489, 9, 0 },
    { matchResultRoster_updateBadge, 483, 0, 58, 487, 9, 0 },
    { matchResultRoster_updateNewStarBadge, 484, 0, 58, 488, 9, 0 },
    { matchResultRoster_updateCursor, 485, 0, 58, 485, 9, 0 },
    { matchResultRoster_updatePlate, 486, 0, 58, 486, 9, 0 },
    { matchResultRoster_updateSlot, 487, 0, 58, 490, 10, 0 },
    { matchResultRoster_updateCharacterIcon, 488, 0, 58, 495, 10, 0 },
    { matchResultRoster_updateBadge, 489, 0, 58, 493, 10, 0 },
    { matchResultRoster_updateNewStarBadge, 490, 0, 58, 494, 10, 0 },
    { matchResultRoster_updateCursor, 491, 0, 58, 491, 10, 0 },
    { matchResultRoster_updatePlate, 492, 0, 58, 492, 10, 0 },
    { matchResultRoster_updateSlot, 493, 0, 58, 496, 11, 0 },
    { matchResultRoster_updateCharacterIcon, 494, 0, 58, 501, 11, 0 },
    { matchResultRoster_updateBadge, 495, 0, 58, 499, 11, 0 },
    { matchResultRoster_updateNewStarBadge, 496, 0, 58, 500, 11, 0 },
    { matchResultRoster_updateCursor, 497, 0, 58, 497, 11, 0 },
    { matchResultRoster_updatePlate, 498, 0, 58, 498, 11, 0 },
    { matchResultRoster_updateSlot, 499, 0, 58, 502, 12, 0 },
    { matchResultRoster_updateCharacterIcon, 500, 0, 58, 507, 12, 0 },
    { matchResultRoster_updateBadge, 501, 0, 58, 505, 12, 0 },
    { matchResultRoster_updateNewStarBadge, 502, 0, 58, 506, 12, 0 },
    { matchResultRoster_updateCursor, 503, 0, 58, 503, 12, 0 },
    { matchResultRoster_updatePlate, 504, 0, 58, 504, 12, 0 },
    { matchResultRoster_updateSlot, 505, 0, 58, 508, 13, 0 },
    { matchResultRoster_updateCharacterIcon, 506, 0, 58, 513, 13, 0 },
    { matchResultRoster_updateBadge, 507, 0, 58, 511, 13, 0 },
    { matchResultRoster_updateNewStarBadge, 508, 0, 58, 512, 13, 0 },
    { matchResultRoster_updateCursor, 509, 0, 58, 509, 13, 0 },
    { matchResultRoster_updatePlate, 510, 0, 58, 510, 13, 0 },
    { matchResultRoster_updateSlot, 511, 0, 58, 514, 14, 0 },
    { matchResultRoster_updateCharacterIcon, 512, 0, 58, 519, 14, 0 },
    { matchResultRoster_updateBadge, 513, 0, 58, 517, 14, 0 },
    { matchResultRoster_updateNewStarBadge, 514, 0, 58, 518, 14, 0 },
    { matchResultRoster_updateCursor, 515, 0, 58, 515, 14, 0 },
    { matchResultRoster_updatePlate, 516, 0, 58, 516, 14, 0 },
    { matchResultRoster_updateSlot, 517, 0, 58, 520, 15, 0 },
    { matchResultRoster_updateCharacterIcon, 518, 0, 58, 525, 15, 0 },
    { matchResultRoster_updateBadge, 519, 0, 58, 523, 15, 0 },
    { matchResultRoster_updateNewStarBadge, 520, 0, 58, 524, 15, 0 },
    { matchResultRoster_updateCursor, 521, 0, 58, 521, 15, 0 },
    { matchResultRoster_updatePlate, 522, 0, 58, 522, 15, 0 },
    { matchResultRoster_updateSlot, 523, 0, 58, 526, 16, 0 },
    { matchResultRoster_updateCharacterIcon, 524, 0, 58, 531, 16, 0 },
    { matchResultRoster_updateBadge, 525, 0, 58, 529, 16, 0 },
    { matchResultRoster_updateNewStarBadge, 526, 0, 58, 530, 16, 0 },
    { matchResultRoster_updateCursor, 527, 0, 58, 527, 16, 0 },
    { matchResultRoster_updatePlate, 528, 0, 58, 528, 16, 0 },
    { matchResultRoster_updateSlot, 529, 0, 58, 532, 17, 0 },
    { matchResultRoster_updateCharacterIcon, 530, 0, 58, 537, 17, 0 },
    { matchResultRoster_updateBadge, 531, 0, 58, 535, 17, 0 },
    { matchResultRoster_updateNewStarBadge, 532, 0, 58, 536, 17, 0 },
    { matchResultRoster_updateCursor, 533, 0, 58, 533, 17, 0 },
    { matchResultRoster_updatePlate, 534, 0, 58, 534, 17, 0 },
    { matchResultRoster_updateSlot, 535, 0, 58, 538, 18, 0 },
    { matchResultRoster_updateCharacterIcon, 536, 0, 58, 543, 18, 0 },
    { matchResultRoster_updateBadge, 537, 0, 58, 541, 18, 0 },
    { matchResultRoster_updateNewStarBadge, 538, 0, 58, 542, 18, 0 },
    { matchResultRoster_updateCursor, 539, 0, 58, 539, 18, 0 },
    { matchResultRoster_updatePlate, 540, 0, 58, 540, 18, 0 },
    { matchResultRoster_updateSlot, 541, 0, 58, 544, 19, 0 },
    { matchResultRoster_updateCharacterIcon, 542, 0, 58, 549, 19, 0 },
    { matchResultRoster_updateBadge, 543, 0, 58, 547, 19, 0 },
    { matchResultRoster_updateNewStarBadge, 544, 0, 58, 548, 19, 0 },
    { matchResultRoster_updateCursor, 545, 0, 58, 545, 19, 0 },
    { matchResultRoster_updatePlate, 546, 0, 58, 546, 19, 0 },
    { matchResultRoster_updateSlot, 547, 0, 58, 550, 20, 0 },
    { matchResultRoster_updateCharacterIcon, 548, 0, 58, 555, 20, 0 },
    { matchResultRoster_updateBadge, 549, 0, 58, 553, 20, 0 },
    { matchResultRoster_updateNewStarBadge, 550, 0, 58, 554, 20, 0 },
    { matchResultRoster_updateCursor, 551, 0, 58, 551, 20, 0 },
    { matchResultRoster_updatePlate, 552, 0, 58, 552, 20, 0 },
    { matchResultRoster_updateSlot, 553, 0, 58, 556, 21, 0 },
    { matchResultRoster_updateCharacterIcon, 554, 0, 58, 561, 21, 0 },
    { matchResultRoster_updateBadge, 555, 0, 58, 559, 21, 0 },
    { matchResultRoster_updateNewStarBadge, 556, 0, 58, 560, 21, 0 },
    { matchResultRoster_updateCursor, 557, 0, 58, 557, 21, 0 },
    { matchResultRoster_updatePlate, 558, 0, 58, 558, 21, 0 },
    { matchResultRoster_updateSlot, 559, 0, 58, 562, 22, 0 },
    { matchResultRoster_updateCharacterIcon, 560, 0, 58, 567, 22, 0 },
    { matchResultRoster_updateBadge, 561, 0, 58, 565, 22, 0 },
    { matchResultRoster_updateNewStarBadge, 562, 0, 58, 566, 22, 0 },
    { matchResultRoster_updateCursor, 563, 0, 58, 563, 22, 0 },
    { matchResultRoster_updatePlate, 564, 0, 58, 564, 22, 0 },
    { matchResultRoster_updateSlot, 565, 0, 58, 568, 23, 0 },
    { matchResultRoster_updateCharacterIcon, 566, 0, 58, 573, 23, 0 },
    { matchResultRoster_updateBadge, 567, 0, 58, 571, 23, 0 },
    { matchResultRoster_updateNewStarBadge, 568, 0, 58, 572, 23, 0 },
    { matchResultRoster_updateCursor, 569, 0, 58, 569, 23, 0 },
    { matchResultRoster_updatePlate, 570, 0, 58, 570, 23, 0 },
    { matchResultRoster_updateSlot, 571, 0, 58, 574, 24, 0 },
    { matchResultRoster_updateCharacterIcon, 572, 0, 58, 579, 24, 0 },
    { matchResultRoster_updateBadge, 573, 0, 58, 577, 24, 0 },
    { matchResultRoster_updateNewStarBadge, 574, 0, 58, 578, 24, 0 },
    { matchResultRoster_updateCursor, 575, 0, 58, 575, 24, 0 },
    { matchResultRoster_updatePlate, 576, 0, 58, 576, 24, 0 },
    { matchResultRoster_updateSlot, 577, 0, 58, 580, 25, 0 },
    { matchResultRoster_updateCharacterIcon, 578, 0, 58, 585, 25, 0 },
    { matchResultRoster_updateBadge, 579, 0, 58, 583, 25, 0 },
    { matchResultRoster_updateNewStarBadge, 580, 0, 58, 584, 25, 0 },
    { matchResultRoster_updateCursor, 581, 0, 58, 581, 25, 0 },
    { matchResultRoster_updatePlate, 582, 0, 58, 582, 25, 0 },
    { matchResultRoster_updateSlot, 583, 0, 58, 586, 26, 0 },
    { matchResultRoster_updateCharacterIcon, 584, 0, 58, 591, 26, 0 },
    { matchResultRoster_updateBadge, 585, 0, 58, 589, 26, 0 },
    { matchResultRoster_updateNewStarBadge, 586, 0, 58, 590, 26, 0 },
    { matchResultRoster_updateCursor, 587, 0, 58, 587, 26, 0 },
    { matchResultRoster_updatePlate, 588, 0, 58, 588, 26, 0 },
    { matchResultRoster_updateSlot, 589, 0, 58, 592, 27, 0 },
    { matchResultRoster_updateCharacterIcon, 590, 0, 58, 597, 27, 0 },
    { matchResultRoster_updateBadge, 591, 0, 58, 595, 27, 0 },
    { matchResultRoster_updateNewStarBadge, 592, 0, 58, 596, 27, 0 },
    { matchResultRoster_updateCursor, 593, 0, 58, 593, 27, 0 },
    { matchResultRoster_updatePlate, 594, 0, 58, 594, 27, 0 },
    { matchResultRoster_updateSlot, 595, 0, 58, 598, 28, 0 },
    { matchResultRoster_updateCharacterIcon, 596, 0, 58, 603, 28, 0 },
    { matchResultRoster_updateBadge, 597, 0, 58, 601, 28, 0 },
    { matchResultRoster_updateNewStarBadge, 598, 0, 58, 602, 28, 0 },
    { matchResultRoster_updateCursor, 599, 0, 58, 599, 28, 0 },
    { matchResultRoster_updatePlate, 600, 0, 58, 600, 28, 0 },
    { matchResultRoster_updateSlot, 601, 0, 58, 604, 29, 0 },
    { matchResultRoster_updateCharacterIcon, 602, 0, 58, 609, 29, 0 },
    { matchResultRoster_updateBadge, 603, 0, 58, 607, 29, 0 },
    { matchResultRoster_updateNewStarBadge, 604, 0, 58, 608, 29, 0 },
    { matchResultRoster_updateCursor, 605, 0, 58, 605, 29, 0 },
    { matchResultRoster_updatePlate, 606, 0, 58, 606, 29, 0 },
    { matchResultRoster_updateSlot, 607, 0, 58, 610, 30, 0 },
    { matchResultRoster_updateCharacterIcon, 608, 0, 58, 615, 30, 0 },
    { matchResultRoster_updateBadge, 609, 0, 58, 613, 30, 0 },
    { matchResultRoster_updateNewStarBadge, 610, 0, 58, 614, 30, 0 },
    { matchResultRoster_updateCursor, 611, 0, 58, 611, 30, 0 },
    { matchResultRoster_updatePlate, 612, 0, 58, 612, 30, 0 },
    { matchResultRoster_updateSlot, 613, 0, 58, 616, 31, 0 },
    { matchResultRoster_updateCharacterIcon, 614, 0, 58, 621, 31, 0 },
    { matchResultRoster_updateBadge, 615, 0, 58, 619, 31, 0 },
    { matchResultRoster_updateNewStarBadge, 616, 0, 58, 620, 31, 0 },
    { matchResultRoster_updateCursor, 617, 0, 58, 617, 31, 0 },
    { matchResultRoster_updatePlate, 618, 0, 58, 618, 31, 0 },
    { matchResultRoster_updateButtonRoot, 619, 0, 59, 427, 0, 0 },
    { matchResultRoster_updateOkButton, 620, 0, 59, 428, 32, 0 },
    { matchResultHeader_updateRoot, 621, 0, 56, 622, 0, 0 },
    { matchResultHeader_updateElement61, 622, 0, 56, 623, 0, 0 },
    { matchResultHeader_updateTitleIcon, 623, 0, 56, 624, 0, 0 },
    { itemUnlockPopup_updateRoot, 624, 0, 60, 625, 0, 0 },
    { itemUnlockPopup_updateElement196, 625, 0, 60, 626, 0, 0 },
    { itemUnlockPopup_updateText, 626, 0, 60, 627, 3, 0 },
    { itemUnlockPopup_updateElement204, 627, 0, 60, 628, 0, 0 },
    { itemUnlockPopup_updateCharacterIcon, 628, 0, 60, 629, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateRoot, 629, 0, 31, 630, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateElement32, 630, 0, 31, 631, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateElement40, 631, 0, 31, 632, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateElement36, 632, 0, 31, 633, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateElement36, 633, 1, 31, 634, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateElement37, 634, 0, 31, 635, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateElement38, 635, 0, 31, 636, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateLineIcon, 636, 0, 31, 639, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateLineIcon, 637, 1, 31, 638, 0, 0 },
    { (MenuEntryUpdate)coinResult_updateLineIcon, 638, 2, 31, 637, 0, 0 },
    { coinResult_updateDigit, 639, 3, 32, 656, 0, 0 },
    { coinResult_updateDigit, 640, 2, 32, 655, 1, 0 },
    { coinResult_updateDigit, 641, 1, 32, 654, 2, 0 },
    { coinResult_updateDigit, 642, 0, 32, 653, 3, 0 },
    { coinResult_updateDigit, 643, 3, 33, 652, 20, 0 },
    { coinResult_updateDigit, 644, 2, 33, 651, 21, 0 },
    { coinResult_updateDigit, 645, 1, 33, 650, 22, 0 },
    { coinResult_updateDigit, 646, 0, 33, 649, 23, 0 },
    { coinResult_updateDigit, 647, 3, 34, 648, 40, 0 },
    { coinResult_updateDigit, 648, 2, 34, 647, 41, 0 },
    { coinResult_updateDigit, 649, 1, 34, 646, 42, 0 },
    { coinResult_updateDigit, 650, 0, 34, 645, 43, 0 },
    { coinResult_updateDigit, 651, 3, 35, 644, 60, 0 },
    { coinResult_updateDigit, 652, 2, 35, 643, 61, 0 },
    { coinResult_updateDigit, 653, 1, 35, 642, 62, 0 },
    { coinResult_updateDigit, 654, 0, 35, 641, 63, 0 },
    { challengeMessage_updateText1, 655, 0, 61, 657, 0, 0 },
    { challengeMessage_updateText2, 656, 0, 62, 658, 5, 0 },
    { (MenuEntryUpdate)fn_2_363C8, 657, 0, 63, 660, 0, 0 },
    { challengeHud_updateIdlePrompt, 658, 0, 64, 661, 0, 0 },
    { yesNoPrompt_updateRoot, 659, 0, 37, 662, 0, 0 },
    { yesNoPrompt_updateBacking, 660, 0, 37, 663, 0, 0 },
    { yesNoPrompt_updateCursor, 661, 0, 37, 664, 0, 0 },
    { yesNoPrompt_updateText, 662, 0, 37, 665, 1, 0 },
};

s16 messageAccentOpenFrames[6] = {
    25, 25, 54, 25, 25, 54,
};

u32 messageAccentCloseFrames[8] = {
    0x1D001D, 0x3A001D, 0x1D003A, 0x14, 0x14, 0x14, 0x14, 0x14,
};

u32 coinResultLineIcons[18] = {
    1, 0x50009, 0xB0005, 1, 0x5000A, 0xB0005,
    0x20004, 0xC000A, 0xC000C, 0xC000C, 0xC000C, 0xC000C,
    0xC000C, 0xC000C, 0xC000C, 0xC000C, 0xC000C, 0xC000C,
};

UIRecordDescriptor challengeEndingUILayout[316] = {
    {0, 291, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 3, {0}, 0xFFFFFFFF, 0, 9, UI_NO_PARENT, 0x0C, {0}, 1, 0},
    {0, 4, {0}, 0xFFFFFFFF, 0, 9, 2, 0x0C, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 5, 4, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 5, 4, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 5, 7, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 5, 7, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 5, 10, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 5, 10, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 5, 10, 0x01, {0}, 1, 0},
    {0, 203, {0}, 0xFFFFFFFF, 0, 5, 10, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 5, 15, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 5, 15, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 5, 15, 0x01, {0}, 1, 0},
    {0, 203, {0}, 0xFFFFFFFF, 0, 5, 15, 0x01, {0}, 1, 0},
    {0, 224, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 196, {0}, 0xFFFFFFFF, 0, 5, 20, 0x01, {0}, 1, 0},
    {1, 212, {0}, 0xFFFFFFFF, 0, 5, 20, 0x01, {0}, 1, 0},
    {0, 204, {0}, 0xFFFFFFFF, 0, 5, 20, 0x01, {0}, 1, 0},
    {0, 202, {0}, 0xFFFFFFFF, 0, 5, 20, 0x01, {0}, 1, 0},
    {0, 6, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0C, {0}, 1, 0},
    {0, 5, {0}, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 0x0C, {0}, 1, 0},
    {0, 10, {0}, 0xFFFFFFFF, 0, 7, 25, 0x0C, {0}, 1, 0},
    {0, 2, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 0, 0},
    {0, 9, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 0, 35},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 1},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 2},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 3},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 4},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 5},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 6},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 7},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 8},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 9},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 10},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 11},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 12},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 13},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 14},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 15},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 16},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 17},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 18},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 19},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 20},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 21},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 22},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 23},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 24},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 25},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 26},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 27},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 28},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 29},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 30},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 31},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 32},
    {0, 0, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 33},
    {0, 1, {0}, 0xFFFFFFFF, 0, 7, 27, 0x0C, {0}, 1, 34},
    {0, 80, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 72, {0}, 0xFFFFFFFF, 0, 5, 64, 0x15, {0}, 1, 0},
    {0, 88, {0}, 0xFFFFFFFF, 0, 5, 64, 0x15, {0}, 1, 2},
    {0, 86, {0}, 0xFFFFFFFF, 0, 5, 64, 0x15, {0}, 1, 1},
    {0, 84, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 9},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 8},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 7},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 6},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 5},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 4},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 3},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 2},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 1},
    {0, 83, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 0},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 9},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 8},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 7},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 6},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 5},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 4},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 3},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 2},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 1},
    {0, 82, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 0},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 9},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 8},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 7},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 6},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 5},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 4},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 3},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 2},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 1},
    {0, 81, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 0},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 9},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 8},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 7},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 6},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 5},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 4},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 3},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 2},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 1},
    {0, 85, {0}, 0xFFFFFFFF, 0, 5, 68, 0x15, {0}, 1, 0},
    {0, 87, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 79, {0}, 0xFFFFFFFF, 0, 5, 109, 0x15, {0}, 1, 0},
    {0, 67, {0}, 0xFFFFFFFF, 0, 5, 110, 0x15, {0}, 1, 0},
    {0, 71, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 71, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 70, {0}, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 2, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 0, 6, 116, 0x01, {0}, 1, 0},
    {0, 55, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 31},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 119, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 119, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 119, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 119, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 119, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 30},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 125, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 29},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 131, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 28},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 137, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 137, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 137, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 137, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 137, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 27},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 143, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 143, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 143, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 143, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 143, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 26},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 149, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 149, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 149, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 149, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 149, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 25},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 155, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 155, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 155, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 155, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 155, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 24},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 161, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 23},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 167, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 167, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 167, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 167, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 167, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 22},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 173, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 173, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 173, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 173, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 173, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 21},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 179, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 179, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 179, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 179, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 179, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 20},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 185, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 185, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 185, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 185, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 185, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 19},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 191, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 18},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 197, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 197, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 197, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 197, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 197, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 17},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 203, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 203, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 203, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 203, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 203, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 16},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 209, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 209, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 209, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 209, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 209, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 15},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 215, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 215, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 215, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 215, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 215, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 14},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 221, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 13},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 227, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 227, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 227, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 227, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 227, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 12},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 233, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 233, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 233, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 233, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 233, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 11},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 239, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 239, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 239, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 239, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 239, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 10},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 245, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 245, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 245, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 245, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 245, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 9},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 251, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 8},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 257, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 257, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 257, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 257, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 257, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 7},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 263, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 263, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 263, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 263, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 263, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 6},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 269, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 269, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 269, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 269, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 269, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 5},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 275, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 275, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 275, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 275, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 275, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 4},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 281, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 3},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 287, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 287, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 287, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 287, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 287, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 2},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 293, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 293, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 293, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 293, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 293, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 1},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 299, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 299, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 299, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 299, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 299, 0x15, {0}, 1, 2},
    {0, 52, {0}, 0xFFFFFFFF, 0, 6, 118, 0x15, {0}, 1, 0},
    {0, 36, {0}, 0xFFFFFFFF, 0, 6, 305, 0x15, {0}, 1, 0},
    {0, 39, {0}, 0xFFFFFFFF, 0, 6, 305, 0x15, {0}, 1, 1},
    {0, 47, {0}, 0xFFFFFFFF, 0, 6, 305, 0x15, {0}, 1, 3},
    {0, 48, {0}, 0xFFFFFFFF, 0, 6, 305, 0x15, {0}, 1, 4},
    {0, 45, {0}, 0xFFFFFFFF, 0, 6, 305, 0x15, {0}, 1, 2},
    {0, 63, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x15, {0}, 1, 0},
    {0, 61, {0}, 0xFFFFFFFF, 0, 6, 311, 0x15, {0}, 1, 0},
    {0, 64, {0}, 0xFFFFFFFF, 0, 6, 311, 0x15, {0}, 1, 0},
    {0, 7, {0}, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 0x0C, {0}, 1, 0},
    {UI_DESC_END},
};

MenuEntryDef challengeEndingMenuEntries[314] = {
    { fn_2_272BC, 0, 0, 0, 0, 0, 0 },
    { teamPicture_updateRoot, 1, 0, 6, 2, 0, 0 },
    { teamPicture_updateElement4, 2, 0, 6, 3, 0, 0 },
    { bowserUnlockPopup_updateRoot, 3, 0, 1, 4, 0, 0 },
    { bowserUnlockPopup_updateElement196, 4, 0, 1, 5, 0, 0 },
    { bowserUnlockPopup_updateText, 5, 0, 1, 6, 3, 0 },
    { bowserCastleUnlockPopup_updateRoot, 6, 0, 2, 7, 0, 0 },
    { bowserCastleUnlockPopup_updateElement196, 7, 0, 2, 8, 0, 0 },
    { bowserCastleUnlockPopup_updateText, 8, 0, 2, 9, 0, 0 },
    { characterUnlockPopup_updateRoot, 9, 0, 3, 10, 0, 0 },
    { characterUnlockPopup_updateElement196, 10, 0, 3, 11, 0, 0 },
    { characterUnlockPopup_updateText, 11, 0, 3, 12, 3, 0 },
    { characterUnlockPopup_updateElement204, 12, 0, 3, 13, 0, 0 },
    { characterUnlockPopup_updateCharacterIcon, 13, 0, 3, 14, 0, 0 },
    { newSuperstarPopup_updateRoot, 14, 0, 4, 15, 0, 0 },
    { newSuperstarPopup_updateElement196, 15, 0, 4, 16, 0, 0 },
    { newSuperstarPopup_updateText, 16, 0, 4, 17, 3, 0 },
    { newSuperstarPopup_updateElement204, 17, 0, 4, 18, 0, 0 },
    { newSuperstarPopup_updateCharacterIcon, 18, 0, 4, 19, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateRoot, 19, 0, 5, 20, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateElement196, 20, 0, 5, 21, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateText, 21, 0, 5, 22, 3, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateElement204, 22, 0, 5, 23, 0, 0 },
    { (MenuEntryUpdate)difficultyUnlockPopup_updateDifficultyIcon, 23, 0, 5, 24, 0, 0 },
    { teamPicture_updateElement6, 24, 0, 6, 25, 0, 0 },
    { teamPicture_updateElement5, 25, 0, 6, 26, 0, 0 },
    { teamPicture_updateGroupRoot, 26, 0, 6, 27, 0, 0 },
    { teamPicture_updateElement2, 27, 0, 6, 28, 0, 0 },
    { teamPicture_updateTeammate, 28, 0, 6, 62, 0, 0 },
    { teamPicture_updateTeammate, 29, 1, 6, 61, 0, 0 },
    { teamPicture_updateTeammate, 30, 2, 6, 60, 0, 0 },
    { teamPicture_updateTeammate, 31, 3, 6, 59, 0, 0 },
    { teamPicture_updateTeammate, 32, 4, 6, 58, 0, 0 },
    { teamPicture_updateTeammate, 33, 5, 6, 57, 0, 0 },
    { teamPicture_updateTeammate, 34, 6, 6, 56, 0, 0 },
    { teamPicture_updateTeammate, 35, 7, 6, 55, 0, 0 },
    { teamPicture_updateTeammate, 36, 8, 6, 54, 0, 0 },
    { teamPicture_updateTeammate, 37, 9, 6, 53, 0, 0 },
    { teamPicture_updateTeammate, 38, 10, 6, 52, 0, 0 },
    { teamPicture_updateTeammate, 39, 11, 6, 51, 0, 0 },
    { teamPicture_updateTeammate, 40, 12, 6, 50, 0, 0 },
    { teamPicture_updateTeammate, 41, 13, 6, 49, 0, 0 },
    { teamPicture_updateTeammate, 42, 14, 6, 48, 0, 0 },
    { teamPicture_updateTeammate, 43, 15, 6, 47, 0, 0 },
    { teamPicture_updateTeammate, 44, 16, 6, 46, 0, 0 },
    { teamPicture_updateTeammate, 45, 17, 6, 45, 0, 0 },
    { teamPicture_updateTeammate, 46, 18, 6, 44, 0, 0 },
    { teamPicture_updateTeammate, 47, 19, 6, 43, 0, 0 },
    { teamPicture_updateTeammate, 48, 20, 6, 42, 0, 0 },
    { teamPicture_updateTeammate, 49, 21, 6, 41, 0, 0 },
    { teamPicture_updateTeammate, 50, 22, 6, 40, 0, 0 },
    { teamPicture_updateTeammate, 51, 23, 6, 39, 0, 0 },
    { teamPicture_updateTeammate, 52, 24, 6, 38, 0, 0 },
    { teamPicture_updateListCMember, 53, 0, 6, 37, 0, 0 },
    { teamPicture_updateListCMember, 54, 1, 6, 36, 0, 0 },
    { teamPicture_updateListCMember, 55, 2, 6, 35, 0, 0 },
    { teamPicture_updateListCMember, 56, 3, 6, 34, 0, 0 },
    { teamPicture_updateListCMember, 57, 4, 6, 33, 0, 0 },
    { teamPicture_updateListBMember, 58, 0, 6, 32, 0, 0 },
    { teamPicture_updateListBMember, 59, 1, 6, 31, 0, 0 },
    { teamPicture_updateListBMember, 60, 2, 6, 30, 0, 0 },
    { teamPicture_updateElement1, 61, 0, 6, 63, 0, 0 },
    { starMissionPage_updateRoot, 62, 0, 7, 64, 0, 0 },
    { starMissionPage_updateElement72, 63, 0, 7, 65, 0, 0 },
    { starMissionPage_updateClassIcon, 64, 0, 7, 66, 0, 0 },
    { starMissionPage_updateSelectedCompleteMark, 65, 0, 7, 67, 0, 0 },
    { starMissionPage_updateGrid, 66, 0, 7, 68, 0, 0 },
    { starMissionPage_updateStar, 67, 0, 7, 69, 0, 0 },
    { starMissionPage_updateStar, 68, 1, 7, 70, 0, 0 },
    { starMissionPage_updateStar, 69, 2, 7, 71, 0, 0 },
    { starMissionPage_updateStar, 70, 3, 7, 72, 0, 0 },
    { starMissionPage_updateStar, 71, 4, 7, 73, 0, 0 },
    { starMissionPage_updateStar, 72, 5, 7, 74, 0, 0 },
    { starMissionPage_updateStar, 73, 6, 7, 75, 0, 0 },
    { starMissionPage_updateStar, 74, 7, 7, 76, 0, 0 },
    { starMissionPage_updateStar, 75, 8, 7, 77, 0, 0 },
    { starMissionPage_updateStar, 76, 9, 7, 78, 0, 0 },
    { starMissionPage_updateCompletedCursor, 77, 0, 7, 79, 0, 0 },
    { starMissionPage_updateCompletedCursor, 78, 1, 7, 80, 0, 0 },
    { starMissionPage_updateCompletedCursor, 79, 2, 7, 81, 0, 0 },
    { starMissionPage_updateCompletedCursor, 80, 3, 7, 82, 0, 0 },
    { starMissionPage_updateCompletedCursor, 81, 4, 7, 83, 0, 0 },
    { starMissionPage_updateCompletedCursor, 82, 5, 7, 84, 0, 0 },
    { starMissionPage_updateCompletedCursor, 83, 6, 7, 85, 0, 0 },
    { starMissionPage_updateCompletedCursor, 84, 7, 7, 86, 0, 0 },
    { starMissionPage_updateCompletedCursor, 85, 8, 7, 87, 0, 0 },
    { starMissionPage_updateCompletedCursor, 86, 9, 7, 88, 0, 0 },
    { starMissionPage_updateCompletedMark, 87, 0, 7, 89, 0, 0 },
    { starMissionPage_updateCompletedMark, 88, 1, 7, 90, 0, 0 },
    { starMissionPage_updateCompletedMark, 89, 2, 7, 91, 0, 0 },
    { starMissionPage_updateCompletedMark, 90, 3, 7, 92, 0, 0 },
    { starMissionPage_updateCompletedMark, 91, 4, 7, 93, 0, 0 },
    { starMissionPage_updateCompletedMark, 92, 5, 7, 94, 0, 0 },
    { starMissionPage_updateCompletedMark, 93, 6, 7, 95, 0, 0 },
    { starMissionPage_updateCompletedMark, 94, 7, 7, 96, 0, 0 },
    { starMissionPage_updateCompletedMark, 95, 8, 7, 97, 0, 0 },
    { starMissionPage_updateCompletedMark, 96, 9, 7, 98, 0, 0 },
    { starMissionPage_updateCursor, 97, 0, 7, 99, 0, 0 },
    { starMissionPage_updateCursor, 98, 1, 7, 100, 0, 0 },
    { starMissionPage_updateCursor, 99, 2, 7, 101, 0, 0 },
    { starMissionPage_updateCursor, 100, 3, 7, 102, 0, 0 },
    { starMissionPage_updateCursor, 101, 4, 7, 103, 0, 0 },
    { starMissionPage_updateCursor, 102, 5, 7, 104, 0, 0 },
    { starMissionPage_updateCursor, 103, 6, 7, 105, 0, 0 },
    { starMissionPage_updateCursor, 104, 7, 7, 106, 0, 0 },
    { starMissionPage_updateCursor, 105, 8, 7, 107, 0, 0 },
    { starMissionPage_updateCursor, 106, 9, 7, 108, 0, 0 },
    { starMissionPage_updateElement87, 107, 0, 7, 109, 0, 0 },
    { starMissionPage_updateElement79, 108, 0, 7, 110, 0, 0 },
    { starMissionPage_updateCharacterPicture, 109, 0, 7, 111, 0, 0 },
    { starMissionPage_updateNameText, 110, 0, 7, 112, 0, 0 },
    { starMissionPage_updateRankText, 111, 0, 7, 113, 1, 0 },
    { starMissionPage_updateDescriptionText, 112, 0, 7, 114, 0, 0 },
    { fn_2_2A21C, 113, 0, 8, 115, 0, 0 },
    { matchResultRoster_updateRoot, 114, 0, 11, 118, 0, 0 },
    { matchResultRoster_updateSlot, 115, 0, 11, 119, 0, 0 },
    { matchResultRoster_updateCharacterIcon, 116, 0, 11, 124, 0, 0 },
    { matchResultRoster_updateBadge, 117, 0, 11, 122, 0, 0 },
    { matchResultRoster_updateNewStarBadge, 118, 0, 11, 123, 0, 0 },
    { matchResultRoster_updateCursor, 119, 0, 11, 120, 0, 0 },
    { matchResultRoster_updatePlate, 120, 0, 11, 121, 0, 0 },
    { matchResultRoster_updateSlot, 121, 0, 11, 125, 1, 0 },
    { matchResultRoster_updateCharacterIcon, 122, 0, 11, 130, 1, 0 },
    { matchResultRoster_updateBadge, 123, 0, 11, 128, 1, 0 },
    { matchResultRoster_updateNewStarBadge, 124, 0, 11, 129, 1, 0 },
    { matchResultRoster_updateCursor, 125, 0, 11, 126, 1, 0 },
    { matchResultRoster_updatePlate, 126, 0, 11, 127, 1, 0 },
    { matchResultRoster_updateSlot, 127, 0, 11, 131, 2, 0 },
    { matchResultRoster_updateCharacterIcon, 128, 0, 11, 136, 2, 0 },
    { matchResultRoster_updateBadge, 129, 0, 11, 134, 2, 0 },
    { matchResultRoster_updateNewStarBadge, 130, 0, 11, 135, 2, 0 },
    { matchResultRoster_updateCursor, 131, 0, 11, 132, 2, 0 },
    { matchResultRoster_updatePlate, 132, 0, 11, 133, 2, 0 },
    { matchResultRoster_updateSlot, 133, 0, 11, 137, 3, 0 },
    { matchResultRoster_updateCharacterIcon, 134, 0, 11, 142, 3, 0 },
    { matchResultRoster_updateBadge, 135, 0, 11, 140, 3, 0 },
    { matchResultRoster_updateNewStarBadge, 136, 0, 11, 141, 3, 0 },
    { matchResultRoster_updateCursor, 137, 0, 11, 138, 3, 0 },
    { matchResultRoster_updatePlate, 138, 0, 11, 139, 3, 0 },
    { matchResultRoster_updateSlot, 139, 0, 11, 143, 4, 0 },
    { matchResultRoster_updateCharacterIcon, 140, 0, 11, 148, 4, 0 },
    { matchResultRoster_updateBadge, 141, 0, 11, 146, 4, 0 },
    { matchResultRoster_updateNewStarBadge, 142, 0, 11, 147, 4, 0 },
    { matchResultRoster_updateCursor, 143, 0, 11, 144, 4, 0 },
    { matchResultRoster_updatePlate, 144, 0, 11, 145, 4, 0 },
    { matchResultRoster_updateSlot, 145, 0, 11, 149, 5, 0 },
    { matchResultRoster_updateCharacterIcon, 146, 0, 11, 154, 5, 0 },
    { matchResultRoster_updateBadge, 147, 0, 11, 152, 5, 0 },
    { matchResultRoster_updateNewStarBadge, 148, 0, 11, 153, 5, 0 },
    { matchResultRoster_updateCursor, 149, 0, 11, 150, 5, 0 },
    { matchResultRoster_updatePlate, 150, 0, 11, 151, 5, 0 },
    { matchResultRoster_updateSlot, 151, 0, 11, 155, 6, 0 },
    { matchResultRoster_updateCharacterIcon, 152, 0, 11, 160, 6, 0 },
    { matchResultRoster_updateBadge, 153, 0, 11, 158, 6, 0 },
    { matchResultRoster_updateNewStarBadge, 154, 0, 11, 159, 6, 0 },
    { matchResultRoster_updateCursor, 155, 0, 11, 156, 6, 0 },
    { matchResultRoster_updatePlate, 156, 0, 11, 157, 6, 0 },
    { matchResultRoster_updateSlot, 157, 0, 11, 161, 7, 0 },
    { matchResultRoster_updateCharacterIcon, 158, 0, 11, 166, 7, 0 },
    { matchResultRoster_updateBadge, 159, 0, 11, 164, 7, 0 },
    { matchResultRoster_updateNewStarBadge, 160, 0, 11, 165, 7, 0 },
    { matchResultRoster_updateCursor, 161, 0, 11, 162, 7, 0 },
    { matchResultRoster_updatePlate, 162, 0, 11, 163, 7, 0 },
    { matchResultRoster_updateSlot, 163, 0, 11, 167, 8, 0 },
    { matchResultRoster_updateCharacterIcon, 164, 0, 11, 172, 8, 0 },
    { matchResultRoster_updateBadge, 165, 0, 11, 170, 8, 0 },
    { matchResultRoster_updateNewStarBadge, 166, 0, 11, 171, 8, 0 },
    { matchResultRoster_updateCursor, 167, 0, 11, 168, 8, 0 },
    { matchResultRoster_updatePlate, 168, 0, 11, 169, 8, 0 },
    { matchResultRoster_updateSlot, 169, 0, 11, 173, 9, 0 },
    { matchResultRoster_updateCharacterIcon, 170, 0, 11, 178, 9, 0 },
    { matchResultRoster_updateBadge, 171, 0, 11, 176, 9, 0 },
    { matchResultRoster_updateNewStarBadge, 172, 0, 11, 177, 9, 0 },
    { matchResultRoster_updateCursor, 173, 0, 11, 174, 9, 0 },
    { matchResultRoster_updatePlate, 174, 0, 11, 175, 9, 0 },
    { matchResultRoster_updateSlot, 175, 0, 11, 179, 10, 0 },
    { matchResultRoster_updateCharacterIcon, 176, 0, 11, 184, 10, 0 },
    { matchResultRoster_updateBadge, 177, 0, 11, 182, 10, 0 },
    { matchResultRoster_updateNewStarBadge, 178, 0, 11, 183, 10, 0 },
    { matchResultRoster_updateCursor, 179, 0, 11, 180, 10, 0 },
    { matchResultRoster_updatePlate, 180, 0, 11, 181, 10, 0 },
    { matchResultRoster_updateSlot, 181, 0, 11, 185, 11, 0 },
    { matchResultRoster_updateCharacterIcon, 182, 0, 11, 190, 11, 0 },
    { matchResultRoster_updateBadge, 183, 0, 11, 188, 11, 0 },
    { matchResultRoster_updateNewStarBadge, 184, 0, 11, 189, 11, 0 },
    { matchResultRoster_updateCursor, 185, 0, 11, 186, 11, 0 },
    { matchResultRoster_updatePlate, 186, 0, 11, 187, 11, 0 },
    { matchResultRoster_updateSlot, 187, 0, 11, 191, 12, 0 },
    { matchResultRoster_updateCharacterIcon, 188, 0, 11, 196, 12, 0 },
    { matchResultRoster_updateBadge, 189, 0, 11, 194, 12, 0 },
    { matchResultRoster_updateNewStarBadge, 190, 0, 11, 195, 12, 0 },
    { matchResultRoster_updateCursor, 191, 0, 11, 192, 12, 0 },
    { matchResultRoster_updatePlate, 192, 0, 11, 193, 12, 0 },
    { matchResultRoster_updateSlot, 193, 0, 11, 197, 13, 0 },
    { matchResultRoster_updateCharacterIcon, 194, 0, 11, 202, 13, 0 },
    { matchResultRoster_updateBadge, 195, 0, 11, 200, 13, 0 },
    { matchResultRoster_updateNewStarBadge, 196, 0, 11, 201, 13, 0 },
    { matchResultRoster_updateCursor, 197, 0, 11, 198, 13, 0 },
    { matchResultRoster_updatePlate, 198, 0, 11, 199, 13, 0 },
    { matchResultRoster_updateSlot, 199, 0, 11, 203, 14, 0 },
    { matchResultRoster_updateCharacterIcon, 200, 0, 11, 208, 14, 0 },
    { matchResultRoster_updateBadge, 201, 0, 11, 206, 14, 0 },
    { matchResultRoster_updateNewStarBadge, 202, 0, 11, 207, 14, 0 },
    { matchResultRoster_updateCursor, 203, 0, 11, 204, 14, 0 },
    { matchResultRoster_updatePlate, 204, 0, 11, 205, 14, 0 },
    { matchResultRoster_updateSlot, 205, 0, 11, 209, 15, 0 },
    { matchResultRoster_updateCharacterIcon, 206, 0, 11, 214, 15, 0 },
    { matchResultRoster_updateBadge, 207, 0, 11, 212, 15, 0 },
    { matchResultRoster_updateNewStarBadge, 208, 0, 11, 213, 15, 0 },
    { matchResultRoster_updateCursor, 209, 0, 11, 210, 15, 0 },
    { matchResultRoster_updatePlate, 210, 0, 11, 211, 15, 0 },
    { matchResultRoster_updateSlot, 211, 0, 11, 215, 16, 0 },
    { matchResultRoster_updateCharacterIcon, 212, 0, 11, 220, 16, 0 },
    { matchResultRoster_updateBadge, 213, 0, 11, 218, 16, 0 },
    { matchResultRoster_updateNewStarBadge, 214, 0, 11, 219, 16, 0 },
    { matchResultRoster_updateCursor, 215, 0, 11, 216, 16, 0 },
    { matchResultRoster_updatePlate, 216, 0, 11, 217, 16, 0 },
    { matchResultRoster_updateSlot, 217, 0, 11, 221, 17, 0 },
    { matchResultRoster_updateCharacterIcon, 218, 0, 11, 226, 17, 0 },
    { matchResultRoster_updateBadge, 219, 0, 11, 224, 17, 0 },
    { matchResultRoster_updateNewStarBadge, 220, 0, 11, 225, 17, 0 },
    { matchResultRoster_updateCursor, 221, 0, 11, 222, 17, 0 },
    { matchResultRoster_updatePlate, 222, 0, 11, 223, 17, 0 },
    { matchResultRoster_updateSlot, 223, 0, 11, 227, 18, 0 },
    { matchResultRoster_updateCharacterIcon, 224, 0, 11, 232, 18, 0 },
    { matchResultRoster_updateBadge, 225, 0, 11, 230, 18, 0 },
    { matchResultRoster_updateNewStarBadge, 226, 0, 11, 231, 18, 0 },
    { matchResultRoster_updateCursor, 227, 0, 11, 228, 18, 0 },
    { matchResultRoster_updatePlate, 228, 0, 11, 229, 18, 0 },
    { matchResultRoster_updateSlot, 229, 0, 11, 233, 19, 0 },
    { matchResultRoster_updateCharacterIcon, 230, 0, 11, 238, 19, 0 },
    { matchResultRoster_updateBadge, 231, 0, 11, 236, 19, 0 },
    { matchResultRoster_updateNewStarBadge, 232, 0, 11, 237, 19, 0 },
    { matchResultRoster_updateCursor, 233, 0, 11, 234, 19, 0 },
    { matchResultRoster_updatePlate, 234, 0, 11, 235, 19, 0 },
    { matchResultRoster_updateSlot, 235, 0, 11, 239, 20, 0 },
    { matchResultRoster_updateCharacterIcon, 236, 0, 11, 244, 20, 0 },
    { matchResultRoster_updateBadge, 237, 0, 11, 242, 20, 0 },
    { matchResultRoster_updateNewStarBadge, 238, 0, 11, 243, 20, 0 },
    { matchResultRoster_updateCursor, 239, 0, 11, 240, 20, 0 },
    { matchResultRoster_updatePlate, 240, 0, 11, 241, 20, 0 },
    { matchResultRoster_updateSlot, 241, 0, 11, 245, 21, 0 },
    { matchResultRoster_updateCharacterIcon, 242, 0, 11, 250, 21, 0 },
    { matchResultRoster_updateBadge, 243, 0, 11, 248, 21, 0 },
    { matchResultRoster_updateNewStarBadge, 244, 0, 11, 249, 21, 0 },
    { matchResultRoster_updateCursor, 245, 0, 11, 246, 21, 0 },
    { matchResultRoster_updatePlate, 246, 0, 11, 247, 21, 0 },
    { matchResultRoster_updateSlot, 247, 0, 11, 251, 22, 0 },
    { matchResultRoster_updateCharacterIcon, 248, 0, 11, 256, 22, 0 },
    { matchResultRoster_updateBadge, 249, 0, 11, 254, 22, 0 },
    { matchResultRoster_updateNewStarBadge, 250, 0, 11, 255, 22, 0 },
    { matchResultRoster_updateCursor, 251, 0, 11, 252, 22, 0 },
    { matchResultRoster_updatePlate, 252, 0, 11, 253, 22, 0 },
    { matchResultRoster_updateSlot, 253, 0, 11, 257, 23, 0 },
    { matchResultRoster_updateCharacterIcon, 254, 0, 11, 262, 23, 0 },
    { matchResultRoster_updateBadge, 255, 0, 11, 260, 23, 0 },
    { matchResultRoster_updateNewStarBadge, 256, 0, 11, 261, 23, 0 },
    { matchResultRoster_updateCursor, 257, 0, 11, 258, 23, 0 },
    { matchResultRoster_updatePlate, 258, 0, 11, 259, 23, 0 },
    { matchResultRoster_updateSlot, 259, 0, 11, 263, 24, 0 },
    { matchResultRoster_updateCharacterIcon, 260, 0, 11, 268, 24, 0 },
    { matchResultRoster_updateBadge, 261, 0, 11, 266, 24, 0 },
    { matchResultRoster_updateNewStarBadge, 262, 0, 11, 267, 24, 0 },
    { matchResultRoster_updateCursor, 263, 0, 11, 264, 24, 0 },
    { matchResultRoster_updatePlate, 264, 0, 11, 265, 24, 0 },
    { matchResultRoster_updateSlot, 265, 0, 11, 269, 25, 0 },
    { matchResultRoster_updateCharacterIcon, 266, 0, 11, 274, 25, 0 },
    { matchResultRoster_updateBadge, 267, 0, 11, 272, 25, 0 },
    { matchResultRoster_updateNewStarBadge, 268, 0, 11, 273, 25, 0 },
    { matchResultRoster_updateCursor, 269, 0, 11, 270, 25, 0 },
    { matchResultRoster_updatePlate, 270, 0, 11, 271, 25, 0 },
    { matchResultRoster_updateSlot, 271, 0, 11, 275, 26, 0 },
    { matchResultRoster_updateCharacterIcon, 272, 0, 11, 280, 26, 0 },
    { matchResultRoster_updateBadge, 273, 0, 11, 278, 26, 0 },
    { matchResultRoster_updateNewStarBadge, 274, 0, 11, 279, 26, 0 },
    { matchResultRoster_updateCursor, 275, 0, 11, 276, 26, 0 },
    { matchResultRoster_updatePlate, 276, 0, 11, 277, 26, 0 },
    { matchResultRoster_updateSlot, 277, 0, 11, 281, 27, 0 },
    { matchResultRoster_updateCharacterIcon, 278, 0, 11, 286, 27, 0 },
    { matchResultRoster_updateBadge, 279, 0, 11, 284, 27, 0 },
    { matchResultRoster_updateNewStarBadge, 280, 0, 11, 285, 27, 0 },
    { matchResultRoster_updateCursor, 281, 0, 11, 282, 27, 0 },
    { matchResultRoster_updatePlate, 282, 0, 11, 283, 27, 0 },
    { matchResultRoster_updateSlot, 283, 0, 11, 287, 28, 0 },
    { matchResultRoster_updateCharacterIcon, 284, 0, 11, 292, 28, 0 },
    { matchResultRoster_updateBadge, 285, 0, 11, 290, 28, 0 },
    { matchResultRoster_updateNewStarBadge, 286, 0, 11, 291, 28, 0 },
    { matchResultRoster_updateCursor, 287, 0, 11, 288, 28, 0 },
    { matchResultRoster_updatePlate, 288, 0, 11, 289, 28, 0 },
    { matchResultRoster_updateSlot, 289, 0, 11, 293, 29, 0 },
    { matchResultRoster_updateCharacterIcon, 290, 0, 11, 298, 29, 0 },
    { matchResultRoster_updateBadge, 291, 0, 11, 296, 29, 0 },
    { matchResultRoster_updateNewStarBadge, 292, 0, 11, 297, 29, 0 },
    { matchResultRoster_updateCursor, 293, 0, 11, 294, 29, 0 },
    { matchResultRoster_updatePlate, 294, 0, 11, 295, 29, 0 },
    { matchResultRoster_updateSlot, 295, 0, 11, 299, 30, 0 },
    { matchResultRoster_updateCharacterIcon, 296, 0, 11, 304, 30, 0 },
    { matchResultRoster_updateBadge, 297, 0, 11, 302, 30, 0 },
    { matchResultRoster_updateNewStarBadge, 298, 0, 11, 303, 30, 0 },
    { matchResultRoster_updateCursor, 299, 0, 11, 300, 30, 0 },
    { matchResultRoster_updatePlate, 300, 0, 11, 301, 30, 0 },
    { matchResultRoster_updateSlot, 301, 0, 11, 305, 31, 0 },
    { matchResultRoster_updateCharacterIcon, 302, 0, 11, 310, 31, 0 },
    { matchResultRoster_updateBadge, 303, 0, 11, 308, 31, 0 },
    { matchResultRoster_updateNewStarBadge, 304, 0, 11, 309, 31, 0 },
    { matchResultRoster_updateCursor, 305, 0, 11, 306, 31, 0 },
    { matchResultRoster_updatePlate, 306, 0, 11, 307, 31, 0 },
    { matchResultRoster_updateButtonRoot, 307, 0, 12, 116, 0, 0 },
    { matchResultRoster_updateOkButton, 308, 0, 12, 117, 32, 0 },
    { matchResultHeader_updateRoot, 309, 0, 9, 311, 0, 0 },
    { matchResultHeader_updateElement61, 310, 0, 9, 312, 0, 0 },
    { matchResultHeader_updateTitleIcon, 311, 0, 9, 313, 0, 0 },
    { teamPicture_updateElement9, 312, 0, 6, 29, 0, 0 },
    { teamPicture_updateClearMark, 313, 0, 6, 314, 0, 0 },
};

UIRecordDescriptor challengeEndingOverlayUILayout[3] = {
    {0, 291, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 3, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x18, {0}, 0, 0},
    {UI_DESC_END},
};

MenuEntryDef challengeEndingOverlayMenuEntries[2] = {
    { fn_2_25D6C, 0, 0, 1, 0, 0, 0 },
    { challengeEndingOverlay_updateElement, 2, 0, 1, 1, 0, 0 },
};

s16 challengeEndingOverlayElements[4][6] = {
    { 3, 8, 4, 3, 2, 3 },
    { 2, 7, 3, 2, 1, 2 },
    { 5, 10, 6, 5, 4, 5 },
    { 4, 9, 5, 4, 3, 4 },
};

s16 challengeEndingOverlayHoldFrames[4][6] = {
    { 140, 140, 140, 140, 140, 140 },
    { 140, 140, 140, 140, 140, 140 },
    { 140, 140, 140, 140, 140, 140 },
    { 140, 140, 140, 140, 140, 140 },
};

s16 challengeEndingOverlayCloseFrames[4][6] = {
    { 141, 141, 141, 141, 141, 141 },
    { 141, 141, 141, 141, 141, 141 },
    { 141, 141, 141, 141, 141, 141 },
    { 141, 141, 141, 141, 141, 141 },
};

UIRecordDescriptor challengeCreditsUILayout[3] = {
    {0, 291, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 100, {0}, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {UI_DESC_END},
};

MenuEntryDef challengeCreditsMenuEntries[2] = {
    { fn_2_25A1C, 0, 0, 1, 0, 0, 0 },
    { challengeCredits_updateElement, 1, 0, 1, 1, 0, 0 },
};

UIRecordDescriptor challengeMovieUILayout[9] = {
    {0, 196, {0}, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 291, {0}, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 1, {0}, 0xFFFFFFFF, 0, 19, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {0, 2, {0}, 0xFFFFFFFF, 0, 19, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {0, 3, {0}, 0xFFFFFFFF, 0, 19, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {0, 4, {0}, 0xFFFFFFFF, 0, 18, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {1, 0, {0}, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {1, 0, {0}, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 0x17, {0}, 0, 0},
    {UI_DESC_END},
};

MenuEntryDef challengeMovieMenuEntries[8] = {
    { fn_2_25850, 0, 0, 0, 0, 0, 0 },
    { fn_2_2577C, 1, 0, 0, 1, 0, 0 },
    { challengeMovie_updateRow, 2, 0, 1, 2, 0, 0 },
    { challengeMovie_updateRow, 3, 1, 1, 3, 0, 0 },
    { challengeMovie_updateRow, 4, 2, 1, 4, 0, 0 },
    { fn_2_253B0, 5, 0, 3, 5, 0, 0 },
    { challengeMovie_updateCaption4, 6, 0, 4, 6, 0, 0 },
    { challengeMovie_updateCaption5, 7, 0, 5, 7, 1, 0 },
};

s16 challengeMovieRowEndFrames[4] = { 10, 410, 800, 0 };

GXColor lbl_2_data_107C4 = { 0x11, 0x77, 0x55, 0x00 };

GXColor challengeBlackClearColor = { 0x00, 0x00, 0x00, 0x00 };

extern LargeMenuTable *largeMenuTable;
extern SmallMenuTable *smallMenuTable;
extern int rand(void);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void fn_2_6AE08(void);
extern void fn_2_90538(void);
extern void fn_2_46ADC(void);
extern void fn_2_467FC(void);
extern void fn_2_42EB0(void);
extern void fn_2_432EC(void);

#define CHALLENGE_BYTE(offset) (((u8 *)challengeState)[offset])
#define CHALLENGE_S8(offset) (((s8 *)challengeState)[offset])
#define CHALLENGE_S16(offset) (*(s16 *)((u8 *)challengeState + (offset)))
void fn_2_53F04(void *arg0);
void fn_2_5400C(void);
void fn_2_53CEC(void *arg0);

void addSceneElements(void *arg0, void *arg1);
void fn_2_53F88(void *arg0);
void fn_2_54120(void);
void fn_2_53DF8(void *arg0);
void removeSceneElements(void *arg0);
extern u8 cardCheck[];
void fn_8003BF54(int a, int b, int c, int d, int e, int f, int g, int h, int i);
void fn_2_39408(void);
void fn_2_3AF08(void);
void fn_2_439D0(void);
void fn_2_430F4(void);
void fn_2_42FC8(void);
void fn_2_3D878(void);
void fn_2_399C0(void);
void fn_2_3DDC4(void);
void fn_2_3DC60(void);
void fn_2_4C36C(void);
void fn_2_38F48(void);
void fn_2_3DAB8(void);
void fn_2_3D5C4(void);
void fn_2_460F8(void);
void fn_2_4D378(void);
void fn_2_4C81C(void);
void fn_2_43404(void);
void fn_2_42708(void);
void fn_2_6AF80(int a, int b);
void fn_2_1C41C(void);
int fn_2_684D0(int a);
void fn_2_68654(int a, int b);
void fn_2_68638(int a, int b);
int fn_2_6AFD4(int a);
int fn_2_68690(int a);
void fn_2_40B90(void);
void challengeModeScreen(void);
void fn_2_4D194(void);
void fn_2_4D67C(void);
void fn_2_4C9C4(void);
void fn_2_4CEE0(void);
void fn_2_4DEE8(void);
void fn_2_4E1C0(void);
void fn_2_42EB0(void);
extern u8 isSoundPlaying(s32 arg0);
void unknownSettingTeamValues(void);
void changeScreenVariables(u16 screen);
void currentScreenFunctionChooser(void);
extern void GXSetCopyClear(GXColor clearColor, u32 clearZ);
extern SceneChangeState lbl_8037169C;
extern u8 lbl_800EFBA4[];
void menuMessage_init(u8 arg0);
void menuTables_reset(void);
void challengeEnding_startUI(void);
void challengeEndingOverlay_startUI(void);
void challengeBoard_startUI(void);
void fn_2_1B314(void);
void challenge_loadTeamStarModelTask(void);
void playStream(u8 streamId);
void challenge_setTransitionScreenCharacterPortrait(u8 request, s8 charID);
void fn_2_4358C(void);
void fn_2_42BE8(void);
void fn_2_432EC(void);
void fn_2_4B1AC(void);
void challenge_applyOpponentMinigameResult(void);
void challenge_applyToyFieldResult(void);
void challengeScript_load(int arg0);
void challengeScript_runTask(void);
void fn_2_38538(void);
void fn_2_1C490(void);
int fn_2_686B0(int arg0);
void sndFXStartEx(int fid, int vol, int pan, int studio);
void challenge_addCoins(s32 delta);
void fn_2_683EC(void);
void fn_2_68308(void);
void fn_2_6832C(void);
void fn_2_46C2C(s32 unused, Vec *pos);
void fn_2_1C714(s32 idx);
void fn_2_3FA14(void);
void fn_2_3F66C(void);
void fn_2_1CF94(void);
void fn_2_1C860(void);
#define SCENE_MODE (lbl_2_bss_1A823C->sceneMode)
#define PAD (g_PadInput[menuWork->activePort])

extern MenuControl *lbl_2_bss_1A823C;
void fn_2_6ACF4(void);
void fn_2_71F60(void);
void fn_2_72054(s32 index, s32 state);
int fn_2_4C3D8(s32 index);
void fn_2_6ABFC(s32 idx, s32 which);
void fn_2_6AABC(s32 idx, Vec *src);
void fn_2_68DAC(s32 idx, Vec *dst);
s16 fn_2_689CC(s32 idx);
void fn_2_686D0(s32 idx, s32 val);
void fn_2_904A8(void);
void fn_2_9257C(void);
void fn_2_90428(int idx);
void fn_2_92654(s32 slot, s32 value);
void menuCamera_setPreset(int value);
void menuCamera_setFollowSlot(int slot);
void menuCamera_setEyeFollowsSlot(int follows);
void menuCamera_setSpringPreset(s32 preset);
void menuCamera_snapToPreset(void);

// .text:0x000338D4 size:0x59C mapped:0x80672968
void coinResult_updateDigit(TextScene *scene, MenuEntry *entry) {
    int packed = entry->index;
    s16 part = packed & 0xF;
    s16 value;
    s16 magnitude;
    s16 which = packed >> 4;
    s16 result;
    s16 digit;
    result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        switch (which) {
        case 0:
            value = WORK_S16(WORK_RESULT_COINS_0);
            magnitude = abs16(WORK_S16(WORK_RESULT_COINS_0));
            break;
        case 1:
            value = WORK_S16(WORK_RESULT_COINS_1);
            magnitude = abs16(WORK_S16(WORK_RESULT_COINS_1));
            break;
        case 2:
            value = WORK_S16(WORK_RESULT_COINS_2);
            magnitude = abs16(WORK_S16(WORK_RESULT_COINS_2));
            break;
        case 3:
            value = WORK_S16(WORK_RESULT_COINS_TOTAL);
            magnitude = abs16(WORK_S16(WORK_RESULT_COINS_TOTAL));
            break;
        }
        if (magnitude == 0x2710) {
            load_Icon(scene, entry->handle, 1, 0x2C, 0x17);
        } else {
            switch (entry->row) {
            case 0:
                digit = magnitude % 10;
                load_Icon(scene, entry->handle, 1, 0x2C, (which == 3) ? digit : (s16)(digit + 0xC));
                break;
            case 1:
                digit = magnitude / 10 % 10;
                if (magnitude < 10) {
                    digit = 0x17;
                } else if (which == 3) {
                    digit = (s16)digit;
                } else {
                    digit = digit + 0xC;
                }
                load_Icon(scene, entry->handle, 1, 0x2C, digit);
                break;
            case 2:
                digit = magnitude / 100 % 10;
                if (magnitude < 100) {
                    digit = 0x17;
                } else if (which == 3) {
                    digit = (s16)digit;
                } else {
                    digit = digit + 0xC;
                }
                load_Icon(scene, entry->handle, 1, 0x2C, digit);
                break;
            case 3: {
                s16 icon;
                s16 x0;
                s16 y0;
                s16 x1;
                s16 y1;
                s16 width;
                if (value < 0) {
                    if (which == 3) {
                        icon = 0xB;
                    } else {
                        icon = 0x16;
                    }
                } else if (value > 0) {
                    if (which == 3) {
                        icon = 0xA;
                    } else {
                        icon = 0x17;
                    }
                } else {
                    icon = 0x17;
                }
                load_Icon(scene, entry->handle, 1, 0x2C, icon);
                fn_80036270(scene, 0x280, 0, 0, &x0, &y0);
                fn_80036270(scene, 0x280, 2, 0, &x0, &y0);
                fn_80036270(scene, 0x280, 1, 0, &x1, &y1);
                width = abs16(x1 - x0);
                fn_80036270(scene, 0x280, part, 0, &x0, &y0);
                if (magnitude == 0) {
                    x0 = 0;
                } else if (magnitude < 10) {
                    x0 = width * 2;
                } else if (magnitude < 100) {
                    x0 = width;
                } else {
                    x0 = 0;
                }
                ENTRY_RECORD(scene, entry)->pos.x = x0;
                break;
            }
            }
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00033720 size:0x1B4 mapped:0x806727B4
void yesNoPrompt_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00033614 size:0x10C mapped:0x806726A8
void yesNoPrompt_updateBacking(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x000331C8 size:0x44C mapped:0x8067225C
void yesNoPrompt_updateCursor(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53BC8(entry);

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        if (menuWork->yesNoAnswer == 0) {
            ENTRY_RECORD(scene, entry)->frame = 0;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->frame = 15 << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        }
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if (menuWork->yesNoAnswer == 0) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 5) {
                ENTRY_RECORD(scene, entry)->frame = 5 << 16;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_SHOWN;
                break;
            }
        } else {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) <= 0xA) {
                ENTRY_RECORD(scene, entry)->frame = 10 << 16;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_SHOWN;
                break;
            }
        }
        break;
    case MENU_ENTRY_SHOWN:
        if (menuWork->yesNoAnswer == 0) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) <= 5) {
                ENTRY_RECORD(scene, entry)->frame = 5 << 16;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                break;
            }
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
            break;
        }
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xA) {
            ENTRY_RECORD(scene, entry)->frame = 10 << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            break;
        }
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        break;
    case MENU_ENTRY_HIDE:
        if (menuWork->yesNoAnswer == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        }
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (menuWork->yesNoAnswer == 0) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_HIDDEN;
                break;
            }
        } else {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xF) {
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_HIDDEN;
                break;
            }
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00032F08 size:0x2C0 mapped:0x80671F9C
void yesNoPrompt_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xFF;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, (u16)entry->index, TEXT_BANK_CHALLENGE, 0x2E0, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        switch (menuWork->yesNoStyle) {
        case 0:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x2E0);
            break;
        case 1:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x2E1);
            break;
        case 2:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x2E2);
            break;
        case 3:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x357);
            break;
        case 4:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x2DE);
            break;
        case 5:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x312);
            break;
        case 6:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x313);
            break;
        case 7:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x314);
            break;
        case 8:
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x315);
            break;
        }
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x00032D54 size:0x1B4 mapped:0x80671DE8
void bowserUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00032C64 size:0xF0 mapped:0x80671CF8
void bowserUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x00032A78 size:0x1EC mapped:0x80671B0C
void bowserUnlockPopup_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x30a, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x30a);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x000328C4 size:0x1B4 mapped:0x80671958
void bowserCastleUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000327D4 size:0xF0 mapped:0x80671868
void bowserCastleUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x000325E8 size:0x1EC mapped:0x8067167C
void bowserCastleUnlockPopup_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x30b, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, 0x30b);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x00032434 size:0x1B4 mapped:0x806714C8
void characterUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000322E4 size:0x150 mapped:0x80671378
void characterUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000320D8 size:0x20C mapped:0x8067116C
void characterUnlockPopup_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xFF;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, (u16)entry->index, TEXT_BANK_CHALLENGE, challengeState->captain + 0x30C, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, challengeState->captain + 0x30C);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x00031F50 size:0x188 mapped:0x80670FE4
void characterUnlockPopup_updateElement204(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031D94 size:0x1BC mapped:0x80670E28
void characterUnlockPopup_updateCharacterIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        load_Icon(scene, entry->handle, 1, 0x83, challengeUnlockedCharacters[challengeState->captain]);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031BE0 size:0x1B4 mapped:0x80670C74
void newSuperstarPopup_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031A90 size:0x150 mapped:0x80670B24
void newSuperstarPopup_updateElement196(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031880 size:0x210 mapped:0x80670914
void newSuperstarPopup_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x316, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s8 row = menuWork->newSuperstarSelected;
        s8 charID = menuWork->newSuperstars[row];
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, charID + 0x316);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    }
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x000316F8 size:0x188 mapped:0x8067078C
void newSuperstarPopup_updateElement204(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031538 size:0x1C0 mapped:0x806705CC
void newSuperstarPopup_updateCharacterIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        load_Icon(scene, entry->handle, 1, 0x83, menuWork->newSuperstars[menuWork->newSuperstarSelected]);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031384 size:0x1B4 mapped:0x80670418
void challengeShop_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00031250 size:0x134 mapped:0x806702E4
void challengeShop_updateListRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case 0x11:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0xe;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0003109C size:0x1B4 mapped:0x80670130
void challengeShop_updateElement89(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00030EF8 size:0x1A4 mapped:0x8066FF8C
void challengeShop_updateSelectedItemFrame(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case 8:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
    case 0x11:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00030D80 size:0x178 mapped:0x8066FE14
void challengeShop_updateSelectedItemPicture(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
    case 0x11: {
        s16 idx = menuWork->shopSelected;
        s8 flag = menuWork->shopSlots[entry->row + idx];
        int frame = 0x14;
        if (flag != 2) {
            frame = idx;
        }
        ENTRY_RECORD(scene, entry)->frame = frame << 16;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0xE;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x00030C4C size:0x134 mapped:0x8066FCE0
void challengeShop_updateRowPlate(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case 0x11:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0xe;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00030894 size:0x3B8 mapped:0x8066F928
void challengeShop_updateRowMark(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW: {
        s16 idx = menuWork->shopScroll;
        s16 row = entry->row;
        if (challengeState->itemOwned[row + idx] == 1) {
            if (challengeShopItemIsEquippable[row + idx] == 0) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else if (challengeState->currentShopItem == row + idx) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case 8:
    case 0x11: {
        s16 idx = menuWork->shopScroll;
        s16 row = entry->row;
        if (challengeState->itemOwned[row + idx] == 1) {
            if (challengeShopItemIsEquippable[row + idx] == 0) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else if (challengeState->currentShopItem == row + idx) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0xE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x000306D8 size:0x1BC mapped:0x8066F76C
void challengeShop_updateRowName(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53BC8(entry);
    s32 index;

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        index = entry->row + menuWork->shopScroll;
        load_Icon(scene, entry->handle, 1, 0x65, menuWork->shopSlots[index] != 2 ? index : 20);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 8:
    case 0x11:
        index = entry->row + menuWork->shopScroll;
        load_Icon(scene, entry->handle, 1, 0x65, menuWork->shopSlots[index] != 2 ? index : 20);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 14;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0003039C size:0x33C mapped:0x8066F430
void challengeShop_updateRowPrice(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW: {
        s16 value = challengeShopItemPrices[entry->row + menuWork->shopScroll][challengeState->difficulty];
        load_Icon(scene, entry->handle, 1, 0x66, value / 100 % 10);
        load_Icon(scene, entry->handle, 2, 0x66, value / 10 % 10);
        load_Icon(scene, entry->handle, 3, 0x66, value % 10);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case 8:
    case 0x11: {
        s16 value = challengeShopItemPrices[entry->row + menuWork->shopScroll][challengeState->difficulty];
        load_Icon(scene, entry->handle, 1, 0x66, value / 100 % 10);
        load_Icon(scene, entry->handle, 2, 0x66, value / 10 % 10);
        load_Icon(scene, entry->handle, 3, 0x66, value % 10);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0xE;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x000300BC size:0x2E0 mapped:0x8066F150
void challengeShop_updateRowHighlight(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        if (menuWork->shopCursorRow == entry->row) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x11: {
        UIRecord *obj;
        if (menuWork->shopCursorRow == entry->row) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            obj = ENTRY_RECORD(scene, entry);
            if ((obj->frame >> 16) >= 0xA) {
                obj->frame = 0;
            }
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        }
        entry->state = 0x12;
        break;
    }
    case 0x12: {
        UIRecord *obj;
        if (menuWork->shopCursorRow != entry->row) {
            obj = ENTRY_RECORD(scene, entry);
            if ((obj->frame >> 16) == 0) {
                obj->frame = 0;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        }
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0xE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002FE50 size:0x26C mapped:0x8066EEE4
void challengeShop_updateRowCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        if (menuWork->shopCursorRow == entry->row) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x11:
        ENTRY_RECORD(scene, entry)->frame = 0;
        if (menuWork->shopCursorRow == entry->row) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0xE;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002FD00 size:0x150 mapped:0x8066ED94
void challengeShop_updateElement99(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case 0x11:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0xe;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002FBCC size:0x134 mapped:0x8066EC60
void challengeHud_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case 0x11:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x19;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002FA7C size:0x150 mapped:0x8066EB10
void challengeHud_updateElement15(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case 0x11:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x19;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002F8A4 size:0x1D8 mapped:0x8066E938
void challengeHud_updateDifficultyIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        load_Icon(scene, entry->handle, 1, 6, challengeState->difficulty);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002F710 size:0x194 mapped:0x8066E7A4
void challengeHud_updateLineupPanel(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x11:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002F544 size:0x1CC mapped:0x8066E5D8
void challengeHud_updateTeammateIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);

    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        E(s16, CHAR_ID) nonCaptains[PLAYERS_PER_TEAM];
        s32 count = 0;
        ChallengeState *challenge = challengeState;
        E(s16, CHAR_ID) charID;
        s16 i;

        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            charID = challenge->savedLineup[i].charID;
            if (charID != challengeCaptainCharIDs[challenge->captain]) {
                nonCaptains[count] = charID;
                count++;
            }
        }
        ENTRY_RECORD(scene, entry)->frame = (u32)nonCaptains[entry->row] << 16;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0x19;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002EFCC size:0x578 mapped:0x8066E060
void challengeHud_updateCoinDigit(TextScene *scene, MenuEntry *entry) {
    int digit;
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    SET_DIGIT(digit, WORK_S16(WORK_COINS_SHOWN), entry->row);
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
    case 8:
    case 19:
    case 22:
    case 31:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        WORK_S16(WORK_COINS_TARGET) = challengeState->coins;
        WORK_S16(WORK_COINS_SHOWN) = WORK_S16(WORK_COINS_LAST_SHOWN) = challengeState->coins;
        SET_DIGIT(digit, WORK_S16(WORK_COINS_SHOWN), entry->row);
        load_Icon(scene, entry->handle, 1, 0xD, digit);
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0x15) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case 0x11:
        if (WORK_S16(WORK_COINS_SHOWN) != WORK_S16(WORK_COINS_LAST_SHOWN)) {
            load_Icon(scene, entry->handle, 1, 0xD, digit);
            entry->state = 0x12;
        } else {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case 0x12:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x14:
        if (WORK_S16(WORK_COINS_SHOWN) != WORK_S16(WORK_COINS_LAST_SHOWN)) {
            load_Icon(scene, entry->handle, 1, 0xD, digit);
            entry->state = 0x15;
        } else {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case 0x15:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x1E:
    case 0x21:
        SET_DIGIT(digit, challengeState->coins, entry->row);
        load_Icon(scene, entry->handle, 1, 0xD, digit);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002EBE4 size:0x3E8 mapped:0x8066DC78
void challengeHud_updateCurrentItem(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
    case 10:
    case 23:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW: {
        s8 icon = challengeState->currentShopItem;
        if (icon == -1) {
            entry->state = MENU_ENTRY_SHOWN;
            break;
        }
        load_Icon(scene, entry->handle, 4, 0x64, icon);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    }
    case MENU_ENTRY_SHOWING: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0xA) {
            obj->frame = 0xA0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case 8:
        load_Icon(scene, entry->handle, 4, 0x64, challengeState->currentShopItem);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = 0xB0000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = 9;
        break;
    case 9: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x15) {
            obj->frame = 0xA0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case 0x14:
        ENTRY_RECORD(scene, entry)->frame = 0x160000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = 0x15;
        break;
    case 0x15: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x2D) {
            obj->frame = 0;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = 0x16;
        }
        break;
    }
    case 0x16:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002E7D0 size:0x414 mapped:0x8066D864
void challengeHud_updateNoItem(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
    case 10:
    case 23:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        if (challengeState->currentShopItem == -1) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = MENU_ENTRY_SHOWING;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWING: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0xE) {
            obj->frame = 0xE0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case 8:
        if (challengeState->previousShopItem == -1) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->frame = 0xF0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = 9;
        } else {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case 9: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x19) {
            obj->frame = 0x190000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case 0x14:
        entry->timer = 0x1E;
        entry->state = 0x15;
        break;
    case 0x15:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->frame = 0;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = 0x16;
        }
        break;
    case 0x16: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0xE) {
            obj->frame = 0xE0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002E5C8 size:0x208 mapped:0x8066D65C
void fn_2_2E5C8(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xC8) {
            if (challengeState->castleOpenShown != 0) {
                largeMenuTable->flags[MENU_FLAG_SHOW][48] = 1;
            }
            entry->state = 4;
        }
    case 4: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x104) {
            obj->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002E44C size:0x17C mapped:0x8066D4E0
void fn_2_2E44C(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->pos.x = 320.0f;
        ENTRY_RECORD(scene, entry)->pos.y = 0.0f;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002E298 size:0x1B4 mapped:0x8066D32C
void challengeHud_updateElement18(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002E17C size:0x11C mapped:0x8066D210
void fn_2_2E17C(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002DFC8 size:0x1B4 mapped:0x8066D05C
void growthRoster_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002DE78 size:0x150 mapped:0x8066CF0C
void growthRoster_updateSlot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002DCA8 size:0x1D0 mapped:0x8066CD3C
void growthRoster_updateCharacterIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        load_Icon(scene, entry->handle, 1, 0x43, entry->index);
        if (challenge_isCharRecruited(recordsCharacterToCharID[entry->index]) == 1) {
            ENTRY_RECORD(scene, entry)->frame = 0;
        } else {
            ENTRY_RECORD(scene, entry)->frame = 0x10000;
        }
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002DAA8 size:0x200 mapped:0x8066CB3C
void growthRoster_updateSuperstarMark(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        u8 charID = recordsCharacterToCharID[entry->index];
        int flag = challengeState->charIsSuperstar[charID];
        if (challenge_isCharRecruited(charID)) {
            if (flag == 1) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002D8C4 size:0x1E4 mapped:0x8066C958
void growthRoster_updateNonSuperstarPlate(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        u8 charID = recordsCharacterToCharID[entry->index];
        int flag = challengeState->charIsSuperstar[charID];
        if (challenge_isCharRecruited(charID)) {
            if (flag == 1) {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            } else {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002D640 size:0x284 mapped:0x8066C6D4
void growthRoster_updateCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        if (menuWork->gridSelected == entry->index) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        if (menuWork->gridSelected == entry->index) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002D508 size:0x138 mapped:0x8066C59C
void growthHeader_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002D0D4 size:0x434 mapped:0x8066C168
void growthHeader_updateTitleIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDING:
    case MENU_ENTRY_HIDDEN:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = 0x50000;
        load_Icon(scene, entry->handle, 1, 0x41, menuWork->_197730);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x1E:
        ENTRY_RECORD(scene, entry)->frame = 0x50000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = 0x1F;
        break;
    case 0x1F:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            load_Icon(scene, entry->handle, 1, 0x41, menuWork->_197730);
            ENTRY_RECORD(scene, entry)->frame = 0xA0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
            entry->state = 0x20;
        }
        break;
    case 0x20: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) <= 5) {
            obj->frame = 0x50000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_IDLE;
        }
        break;
    }
    case 0x21:
        ENTRY_RECORD(scene, entry)->frame = 0x50000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = 0x22;
        break;
    case 0x22:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xA) {
            load_Icon(scene, entry->handle, 1, 0x41, menuWork->_197730);
            ENTRY_RECORD(scene, entry)->frame = 0;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = 0x23;
        }
        break;
    case 0x23: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 5) {
            obj->frame = 0x50000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_IDLE;
        }
        break;
    }
    case 8:
        load_Icon(scene, entry->handle, 1, 0x41, menuWork->_197730);
        ENTRY_RECORD(scene, entry)->frame = 0x50000;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->frame = 0x50000;
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002CF58 size:0x17C mapped:0x8066BFEC
void growthHeader_updateElement62(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 8:
    case 0x1E:
    case 0x21:
        entry->timer = 1;
        entry->state = entry->state + 1;
        break;
    case 9:
    case 0x1F:
    case 0x22:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002CDA4 size:0x1B4 mapped:0x8066BE38
void itemHistory_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002CBCC size:0x1D8 mapped:0x8066BC60
void itemHistory_updateSlot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        if (challengeState->itemOwned[entry->row] == 1) {
            ENTRY_RECORD(scene, entry)->elementIndex = 0x68;
        } else {
            ENTRY_RECORD(scene, entry)->elementIndex = 0x67;
        }
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x1E;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002CA30 size:0x19C mapped:0x8066BAC4
void itemHistory_updateOwnedMark(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        if (challengeState->itemOwned[entry->row] == 1) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x1E;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002C860 size:0x1D0 mapped:0x8066B8F4
void itemHistory_updateItemPicture(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s16 v = entry->row;
        s8 flag = challengeState->itemOwned[v];
        if (flag == 1) {
            ENTRY_RECORD(scene, entry)->frame = (u32)v << 16;
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 0x1e;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002C698 size:0x1C8 mapped:0x8066B72C
void itemHistory_updateOwnedIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        if (challengeState->itemOwned[entry->row] == 1) {
            load_Icon(scene, entry->handle, 1, 0x6C, entry->row);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x1E;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002C4E4 size:0x1B4 mapped:0x8066B578
void starMissionPage_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002C378 size:0x16C mapped:0x8066B40C
void starMissionPage_updateElement72(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002C1A8 size:0x1D0 mapped:0x8066B23C
void starMissionPage_updateClassIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        u8 charID = recordsCharacterToCharID[menuWork->gridSelected];
        ENTRY_RECORD(scene, entry)->frame = Static_Stats_Tables.characterStats[charID / 9][charID % 9].stats.CharacterClass << 16;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002BF20 size:0x288 mapped:0x8066AFB4
void starMissionPage_updateSelectedCompleteMark(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
    case 8: {
        s16 row = entry->row;
        s16 charRow = menuWork->gridSelected;
        if (starMissionRequirementsTable[charRow][row].type != STAR_MISSION_TYPE_NONE) {
            s16 b;
            s8 statusA;
            s16 a;
            ChallengeTrackingStruct *tracker;
            tracker = &challengeState->characters[recordsCharacterToCharID[charRow]];
            a = menuWork->starIndex;
            statusA = tracker->inGameMissionTracker[a].starMissionStatus;
            if (!(statusA < 0 && tracker->inGameMissionTracker[b = menuWork->previousStarIndex].starMissionStatus < 0 && a != b)) {
                if (statusA < 0) {
                    ENTRY_RECORD(scene, entry)->frame = 0;
                    ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
                } else {
                    ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                }
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002BDA4 size:0x17C mapped:0x8066AE38
void starMissionPage_updateGrid(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = menuWork->starMenuSize << 16;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002BB34 size:0x270 mapped:0x8066ABC8
void starMissionPage_updateStar(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW: {
        s16 row = entry->row;
        s16 charRow = menuWork->gridSelected;
        if (starMissionRequirementsTable[charRow][row].type != STAR_MISSION_TYPE_NONE) {
            if (MISSION_TRACKER(recordsCharacterToCharID[charRow])[row].starMissionStatus < 0) {
                load_Icon(scene, entry->handle, 1, 0x5A, 1);
            } else {
                load_Icon(scene, entry->handle, 1, 0x5A, 0);
            }
        } else {
            load_Icon(scene, entry->handle, 1, 0x5A, 0);
        }
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002B884 size:0x2B0 mapped:0x8066A918
void starMissionPage_updateCompletedCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
    case 8: {
        s16 charRow = menuWork->gridSelected;
        s16 row = entry->row;
        if (starMissionRequirementsTable[charRow][row].type != STAR_MISSION_TYPE_NONE) {
            if (MISSION_TRACKER(recordsCharacterToCharID[charRow])[row].starMissionStatus < 0) {
                if (menuWork->starIndex == row) {
                    ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                    ENTRY_RECORD(scene, entry)->frame = 0;
                    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
                } else {
                    ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                }
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002B654 size:0x230 mapped:0x8066A6E8
void starMissionPage_updateCompletedMark(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s16 row = entry->row;
        s16 charRow = menuWork->gridSelected;
        if (starMissionRequirementsTable[charRow][row].type != STAR_MISSION_TYPE_NONE) {
            if (MISSION_TRACKER(recordsCharacterToCharID[charRow])[row].starMissionStatus < 0) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002B43C size:0x218 mapped:0x8066A4D0
void starMissionPage_updateCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
    case 8: {
        s16 row = entry->row;
        if (starMissionRequirementsTable[menuWork->gridSelected][row].type != STAR_MISSION_TYPE_NONE) {
            if (menuWork->starIndex == row) {
                ENTRY_RECORD(scene, entry)->frame = 0;
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x0002B250 size:0x1EC mapped:0x8066A2E4
void starMissionPage_updateElement87(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0 || entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002B064 size:0x1EC mapped:0x8066A0F8
void starMissionPage_updateElement79(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0 || entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002AEDC size:0x188 mapped:0x80669F70
void starMissionPage_updateCharacterPicture(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s16 val = menuWork->gridSelected;
        ENTRY_RECORD(scene, entry)->frame = (u32)val << 16;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002AD30 size:0x1AC mapped:0x80669DC4
void starMissionPage_updateElement89(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        determineIfMissionDescriptionIsShown(recordsCharacterToCharID[menuWork->gridSelected]);
        ENTRY_RECORD(scene, entry)->frame = (u32)menuWork->gridSelected << 16;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002AA8C size:0x2A4 mapped:0x80669B20
void starMissionPage_updateNameText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, (u16)entry->index, TEXT_BANK_MENUS, 8, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, recordsCharacterToCharID[menuWork->gridSelected] + 8);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->alpha = entry->alpha + (0xFF - entry->alpha) / 4;
        entry->alpha = entry->alpha + 1;
        if (entry->alpha > 0xFF) {
            entry->alpha = 0xFF;
        }
        if (entry->alpha >= 0xFF) {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        entry->alpha = entry->alpha + (-entry->alpha) / 4;
        entry->alpha = entry->alpha - 1;
        if (entry->alpha < 0) {
            entry->alpha = 0;
        }
        if (entry->alpha <= 0 || entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 0;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x0002A77C size:0x310 mapped:0x80669810
void starMissionPage_updateRankText(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53BC8(entry);
    E(u8, CHAR_ID) charID;
    s32 rankRow;
    int missionCount;
    s16 rankOffset;

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, entry->index, TEXT_BANK_MENUS, starRankTextIDs[0], 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        charID = recordsCharacterToCharID[menuWork->gridSelected];
        rankRow = challenge_getVariantClass(charID);
        missionCount = countStarMissionsCompleted(charID);
        rankOffset = starRankByMissionCount[rankRow][missionCount];
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, rankOffset + starRankTextIDs[menuWork->gridSelected]);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->alpha += (0xFF - entry->alpha) / 4;
        entry->alpha++;
        if (entry->alpha > 0xFF) {
            entry->alpha = 0xFF;
        }
        if (entry->alpha >= 0xFF) {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        entry->alpha += -entry->alpha / 4;
        entry->alpha--;
        if (entry->alpha < 0) {
            entry->alpha = 0;
        }
        if (entry->alpha <= 0 || entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case 1:
    case 4:
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 0;
    ENTRY_RECORD(scene, entry)->rgba = entry->alpha | (ENTRY_RECORD(scene, entry)->rgba & 0xFFFFFF00);
}

// .text:0x0002A338 size:0x444 mapped:0x806693CC
void starMissionPage_updateDescriptionText(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53BC8(entry);
    s16 textId;
    ChallengeTrackingStruct *character;
    E(s16, STAR_MISSION_FLAG) flags;
    s16 minLevel;
    s16 textAlt;

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, entry->index, TEXT_BANK_MENUS, starMissionDisplayRules[0][0].textID, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
    case 8:
        textId = starMissionDisplayRules[menuWork->gridSelected][menuWork->starIndex].textID;
        character = &challengeState->characters[recordsCharacterToCharID[menuWork->gridSelected]];
        flags = starMissionRequirementsTable[menuWork->gridSelected][menuWork->starIndex].flags;
        textAlt = starMissionDisplayRules[menuWork->gridSelected][menuWork->starIndex].mode;
        minLevel = starMissionRequirementsTable[menuWork->gridSelected][menuWork->starIndex]._6[0];
        if (textAlt != -1 && (s8)character->inGameMissionTracker[menuWork->starIndex].shownOnPauseMenu == FALSE) {
            if (challengeState->difficulty < minLevel) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else if ((flags & STAR_MISSION_FLAG_MIN_DIFFICULTY_1) && challengeState->difficulty < 1) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else if ((flags & STAR_MISSION_FLAG_MIN_DIFFICULTY_2) && challengeState->difficulty < 2) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else if ((flags & STAR_MISSION_FLAG_MIN_DIFFICULTY_3) && challengeState->difficulty < 3) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C5);
            }
        } else if (textAlt != -1 && (s32)character->inGameMissionTracker[menuWork->starIndex].shownOnPauseMenu == TRUE &&
                   character->inGameMissionTracker[menuWork->starIndex].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED) {
            if (challengeState->difficulty < minLevel) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else if ((flags & STAR_MISSION_FLAG_MIN_DIFFICULTY_1) && challengeState->difficulty < 1) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else if ((flags & STAR_MISSION_FLAG_MIN_DIFFICULTY_2) && challengeState->difficulty < 2) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else if ((flags & STAR_MISSION_FLAG_MIN_DIFFICULTY_3) && challengeState->difficulty < 3) {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, 0x1C6);
            } else {
                text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, textId);
            }
        } else {
            text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_MENUS, textId);
        }
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->alpha += (0xFF - entry->alpha) / 4;
        entry->alpha++;
        if (entry->alpha > 0xFF) {
            entry->alpha = 0xFF;
        }
        if (entry->alpha >= 0xFF) {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 9;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        entry->alpha += -entry->alpha / 4;
        entry->alpha--;
        if (entry->alpha < 0) {
            entry->alpha = 0;
        }
        if (entry->alpha <= 0 || entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    ENTRY_RECORD(scene, entry)->rgba = entry->alpha | (ENTRY_RECORD(scene, entry)->rgba & 0xFFFFFF00);
}

// .text:0x0002A21C size:0x11C mapped:0x806692B0
void fn_2_2A21C(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0002A068 size:0x1B4 mapped:0x806690FC
void matchResultRoster_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00029F18 size:0x150 mapped:0x80668FAC
void matchResultRoster_updateSlot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

#define RECRUIT_CHAR_ID recordsCharacterToCharID[entry->index]

#define RECRUIT_ICON(flagField)                                     \
    if (challenge_isCharRecruited(RECRUIT_CHAR_ID) == 1) {          \
        int flag = challengeState->flagField[RECRUIT_CHAR_ID];      \
        if (flag == 1) {                                            \
            ENTRY_RECORD(scene, entry)->elementIndex = 0x2E;        \
            load_Icon(scene, entry->handle, 1, 0x43, entry->index); \
            ENTRY_RECORD(scene, entry)->frame = 0;                  \
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD; \
        } else {                                                    \
            ENTRY_RECORD(scene, entry)->elementIndex = 0x2D;        \
            load_Icon(scene, entry->handle, 1, 0x43, entry->index); \
            ENTRY_RECORD(scene, entry)->frame = 0;                  \
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;    \
        }                                                           \
    } else {                                                        \
        ENTRY_RECORD(scene, entry)->elementIndex = 0x2D;            \
        load_Icon(scene, entry->handle, 1, 0x43, entry->index);     \
        ENTRY_RECORD(scene, entry)->frame = 0x10000;                \
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;        \
    }

// .text:0x00029884 size:0x694 mapped:0x80668918
void matchResultRoster_updateCharacterIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        if (menuWork->growthPage == 0) {
            RECRUIT_ICON(recruitedChar)
        } else {
            RECRUIT_ICON(starEarned)
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 8:
        RECRUIT_ICON(starEarned)
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case 9:
    case 10:
    case MENU_ENTRY_SHOWN:
        break;
    }
}

#define RECRUIT_BADGE_B(decls)                                      \
    if (challenge_isCharRecruited(RECRUIT_CHAR_ID) == 1) {          \
        decls                                                       \
        flag = challengeState->starEarned[charID];                  \
        a = countStarMissionsCompleted(charID);                     \
        b = countCharacterStarMissions(charID);                     \
        if (flag == 1 && a == b) {                                  \
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;                          \
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD; \
        } else if (flag == 0 && a == b) {                           \
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;                          \
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;    \
        } else {                                                    \
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;                         \
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;    \
        }                                                           \
    } else {                                                        \
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;                             \
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;        \
    }

// .text:0x0002926C size:0x618 mapped:0x80668300
void matchResultRoster_updateBadge(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        if (menuWork->growthPage == 0) {
            ENTRY_RECORD(scene, entry)->elementIndex = 0x2C;
            if (challenge_isCharRecruited(RECRUIT_CHAR_ID) == 1) {
                int flag = challengeState->recruitedChar[RECRUIT_CHAR_ID];
                if (flag == 1) {
                    ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
                } else {
                    ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                }
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        } else {
            ENTRY_RECORD(scene, entry)->elementIndex = 0x2F;
            RECRUIT_BADGE_B(int charID = RECRUIT_CHAR_ID; int flag; int a; int b;)
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 8:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->elementIndex = 0x2F;
        RECRUIT_BADGE_B(int flag; int charID = RECRUIT_CHAR_ID; int a; int b;)
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
    case 9:
    case 10:
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00028EA0 size:0x3CC mapped:0x80667F34
void matchResultRoster_updateNewStarBadge(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        if (menuWork->growthPage == 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        } else if (challenge_isCharRecruited(recordsCharacterToCharID[entry->index]) == 1) {
            int charID = recordsCharacterToCharID[entry->index];
            int flag;
            int a;
            int b;
            flag = challengeState->starEarned[charID];
            a = countStarMissionsCompleted(charID);
            b = countCharacterStarMissions(charID);
            if (flag == 1 && a != b) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 8:
        ENTRY_RECORD(scene, entry)->frame = 0;
        {
            int flag;
            int charID = recordsCharacterToCharID[entry->index];
            int a;
            int b;
            flag = challengeState->starEarned[charID];
            a = countStarMissionsCompleted(charID);
            b = countCharacterStarMissions(charID);
            if (flag == 1 && a != b) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00028D24 size:0x17C mapped:0x80667DB8
void matchResultRoster_updatePlate(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x00028948 size:0x3DC mapped:0x806679DC
void matchResultRoster_updateCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_HIDDEN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        if (menuWork->growthPage == 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        } else {
            if (menuWork->gridSelected == entry->index) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 8:
        if (menuWork->gridSelected == entry->index) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        if (menuWork->growthPage == 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        } else {
            if (menuWork->gridSelected == entry->index) {
                ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            }
        }
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x28;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
}

// .text:0x00028794 size:0x1B4 mapped:0x80667828
void matchResultRoster_updateButtonRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000284B0 size:0x2E4 mapped:0x80667544
void matchResultRoster_updateOkButton(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case 8:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 0x11: {
        UIRecord *obj;
        if (menuWork->gridSelected == entry->index) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = MENU_ENTRY_SHOWN;
        } else {
            obj = ENTRY_RECORD(scene, entry);
            if ((obj->frame >> 16) >= 0xA) {
                obj->frame = 0xA0000;
            }
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
            entry->state = 0x12;
        }
        break;
    }
    case 0x12: {
        UIRecord *obj;
        if (menuWork->gridSelected != entry->index) {
            obj = ENTRY_RECORD(scene, entry);
            if ((obj->frame >> 16) == 0) {
                obj->frame = 0;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_SHOWN;
            }
        }
        break;
    }
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->frame = 0xA0000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0002835C size:0x154 mapped:0x806673F0
void matchResultHeader_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00028224 size:0x138 mapped:0x806672B8
void matchResultHeader_updateElement61(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00028090 size:0x194 mapped:0x80667124
void matchResultHeader_updateTitleIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
    case 8:
        if (menuWork->growthPage == 0) {
            load_Icon(scene, entry->handle, 1, 0x41, 7);
        } else {
            load_Icon(scene, entry->handle, 1, 0x41, 8);
        }
        ENTRY_RECORD(scene, entry)->frame = 0x50000;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00027EDC size:0x1B4 mapped:0x80666F70
void itemUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00027D8C size:0x150 mapped:0x80666E20
void itemUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00027B7C size:0x210 mapped:0x80666C10
void itemUnlockPopup_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x35c, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s8 row = menuWork->newStarItemIndex;
        s8 item = menuWork->newStarItems[row];
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, item + 0x35c);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    }
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x000279F4 size:0x188 mapped:0x80666A88
void itemUnlockPopup_updateElement204(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00027824 size:0x1D0 mapped:0x806668B8
void itemUnlockPopup_updateCharacterIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s8 row = menuWork->newStarItemIndex;
        s8 item = menuWork->newStarItems[row];
        load_Icon(scene, entry->handle, 1, 0x83, challengeShopItemCharacters[item]);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00027660 size:0x1C4 mapped:0x806666F4
void challengeMessage_updateText1(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x1c7, 0);
        practiceTextRelated(entry->textChannel, 1, 0);
        menuWork->textHandles[0] = entry->textChannel;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, menuWork->windowTextIDs[0]);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x0002749C size:0x1C4 mapped:0x80666530
void challengeMessage_updateText2(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x1c7, 0);
        practiceTextRelated(entry->textChannel, 1, 0);
        menuWork->textHandles[1] = entry->textChannel;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, menuWork->windowTextIDs[1]);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
    {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        obj->rgba = entry->alpha | (obj->rgba & 0xFFFFFF00);
    }
}

// .text:0x000272E8 size:0x1B4 mapped:0x8066637C
void challengeHud_updateIdlePrompt(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) == 0) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000272BC size:0x2C mapped:0x80666350
void fn_2_272BC(TextScene *scene, MenuEntry *entry) {
    u16 idx = scene->firstHandle;
    s16 offset = entry->handle;
    graphicsRelatedArray[idx + offset].object->flags &= ~UI_FLAG_VISIBLE;
}

// .text:0x000270B8 size:0x204 mapped:0x8066614C
void teamPicture_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
    case 8:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0xDC) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->frame = 0x14A0000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x140) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    }
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00026F80 size:0x138 mapped:0x80666014
void teamPicture_updateElement4(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = (u32)challengeState->captain << 16;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    }
}

// .text:0x00026C70 size:0x310 mapped:0x80665D04
void teamPicture_updateElement6(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
    case 8:
    case MENU_ENTRY_SHOWN:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING: {
        UIRecord *obj;
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0xDC) {
            menuWork->playingSound = playMenuSound(0xD);
        }
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x12C) {
            obj->frame = 0x12C0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case 0x11:
        ENTRY_RECORD(scene, entry)->frame = 0x12C0000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = 0x12;
        break;
    case 0x12: {
        UIRecord *obj;
        obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x15E) {
            obj->frame = 0x15E0000;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    }
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->frame = 0x15E0000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0x140) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00026AF4 size:0x17C mapped:0x80665B88
void teamPicture_updateGroupRoot(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53BC8(entry);

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = 0;
        entry->timer = 0xDC;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
    case 1:
        break;
    }
}

// .text:0x00026864 size:0x290 mapped:0x806658F8
void teamPicture_updateElement5(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        ENTRY_RECORD(scene, entry)->frame = 0;
        entry->timer = 0xFA;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWN: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x78) {
            obj->frame = 0x320000;
        }
        break;
    }
    case 0x11:
        ENTRY_RECORD(scene, entry)->frame = 0x780000;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = 0x12;
        break;
    case 0x12: {
        UIRecord *obj = ENTRY_RECORD(scene, entry);
        if ((obj->frame >> 16) >= 0x82) {
            obj->playMode = UI_PLAY_STOP;
            entry->state = 0x13;
        }
        break;
    }
    case 0x13:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00026774 size:0xF0 mapped:0x80665808
void teamPicture_updateElement2(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x00026684 size:0xF0 mapped:0x80665718
void teamPicture_updateElement9(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x000262D0 size:0x3B4 mapped:0x80665364
void teamPicture_updateClearMark(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53BC8(entry);
    s32 flag;

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        ENTRY_RECORD(scene, entry)->frame = 0;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case 0x11:
        flag = 0;
        if (superstarFlagsPtr[0xE4 + challengeState->difficulty] == 0 && challengeState->difficulty < 3) {
            flag = 1;
        }
        if (flag != 0) {
            ENTRY_RECORD(scene, entry)->elementIndex = 7;
            entry->timer = 0x8C;
            entry->state = 0x12;
            break;
        }
        ENTRY_RECORD(scene, entry)->elementIndex = 8;
        entry->timer = 0x8C;
        entry->state = 0x12;
        break;
    case 0x12:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->frame = 0;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = 0x13;
        }
        break;
    case 0x13:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xA0) {
            ENTRY_RECORD(scene, entry)->frame = 65 << 16;
        }
        break;
    case MENU_ENTRY_HIDE:
        flag = 0;
        if (superstarFlagsPtr[0xE4 + challengeState->difficulty] == 0 && challengeState->difficulty < 3) {
            flag = 1;
        }
        if (flag != 0) {
            ENTRY_RECORD(scene, entry)->frame = 160 << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = MENU_ENTRY_HIDING;
            break;
        }
        ENTRY_RECORD(scene, entry)->frame = 160 << 16;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xB4) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00026170 size:0x160 mapped:0x80665204
void teamPicture_updateTeammate(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s16 val = menuWork->endingRecruits[entry->row];
        if (val != -1) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->frame = (u32)val << 16;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        return;
    }
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x00026010 size:0x160 mapped:0x806650A4
void teamPicture_updateListCMember(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s16 val = menuWork->endingListC[entry->row];
        if (val != -1) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->frame = (u32)val << 16;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        return;
    }
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x00025EB0 size:0x160 mapped:0x80664F44
void teamPicture_updateListBMember(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW: {
        s16 val = menuWork->endingListB[entry->row];
        if (val != -1) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->frame = (u32)val << 16;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        entry->state = MENU_ENTRY_SHOWN;
        return;
    }
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x00025D98 size:0x118 mapped:0x80664E2C
void teamPicture_updateElement1(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = (u32)challengeState->captain << 16;
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        return;
    }
}

// .text:0x00025D6C size:0x2C mapped:0x80664E00
void fn_2_25D6C(TextScene *scene, MenuEntry *entry) {
    u16 idx = scene->firstHandle;
    s16 offset = entry->handle;
    graphicsRelatedArray[idx + offset].object->flags &= ~UI_FLAG_VISIBLE;
}

// .text:0x00025A48 size:0x324 mapped:0x80664ADC
void challengeEndingOverlay_updateElement(TextScene *scene, MenuEntry *entry) {
    s16 state = fn_2_53AA4(entry);

    if (state != -1) {
        entry->state = state;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->elementIndex = challengeEndingOverlayElements[challengeState->difficulty][challengeState->captain];
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        ENTRY_RECORD(scene, entry)->frame = 0;
        entry->timer = 0x1E;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if (entry->timer-- <= 0) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = 4;
        }
        break;
    case 4:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= challengeEndingOverlayHoldFrames[challengeState->difficulty][challengeState->captain]) {
            ENTRY_RECORD(scene, entry)->frame = challengeEndingOverlayHoldFrames[challengeState->difficulty][challengeState->captain] << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->frame = challengeEndingOverlayCloseFrames[challengeState->difficulty][challengeState->captain] << 16;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xA1) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00025A1C size:0x2C mapped:0x80664AB0
void fn_2_25A1C(TextScene *scene, MenuEntry *entry) {
    u16 idx = scene->firstHandle;
    s16 offset = entry->handle;
    graphicsRelatedArray[idx + offset].object->flags &= ~UI_FLAG_VISIBLE;
}

// .text:0x0002587C size:0x1A0 mapped:0x80664910
void challengeCredits_updateElement(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        ENTRY_RECORD(scene, entry)->frame = 0;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_HIDDEN;
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00025850 size:0x2C mapped:0x806648E4
void fn_2_25850(TextScene *scene, MenuEntry *entry) {
    u16 idx = scene->firstHandle;
    s16 offset = entry->handle;
    graphicsRelatedArray[idx + offset].object->flags &= ~UI_FLAG_VISIBLE;
}

// .text:0x0002577C size:0xD4 mapped:0x80664810
void fn_2_2577C(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        return;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        entry->state = MENU_ENTRY_SHOWN;
        return;
    case MENU_ENTRY_HIDE:
        return;
    case 8:
    case 0x24:
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00025524 size:0x258 mapped:0x806645B8
void challengeMovie_updateRow(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        menuWork->groupAnimFrame = 0;
        if (menuWork->groupAnim == entry->row) {
            ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = MENU_ENTRY_SHOWING;
        } else {
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWING:
        (menuWork->groupAnimFrame)++;
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= (u32)challengeMovieRowEndFrames[entry->row]) {
            menuWork->groupAnimDone = TRUE;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000253B0 size:0x174 mapped:0x80664444
void fn_2_253B0(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00025200 size:0x1B0 mapped:0x80664294
void challengeMovie_updateCaption4(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x399, 0);
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, menuWork->captionText);
        screenTextArray.blocks[entry->textChannel].justify = 1;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
}

// .text:0x00025050 size:0x1B0 mapped:0x806640E4
void challengeMovie_updateCaption5(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        entry->alpha = 0xff;
        entry->textChannel = text_initializeNewChannel(
            (UnkText988Arg *)scene, entry->handle,
            (u16)(entry->index), TEXT_BANK_CHALLENGE, 0x399, 0);
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, menuWork->captionText);
        screenTextArray.blocks[entry->textChannel].justify = 1;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
}

// .text:0x00024EC4 size:0x18C mapped:0x80663F58
void fn_2_24EC4(TextScene *scene, MenuEntry *entry) {
    s16 result = fn_2_53BC8(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
    case MENU_ENTRY_SHOWING:
    case 4:
        break;
    case MENU_ENTRY_SHOW:
        menuWork->groupAnimFrame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00024EB0 size:0x14 mapped:0x80663F44
void setCurrentTaskState(s16 state) {
    currentDrawingItem->state = state;
}

// .text:0x00024E9C size:0x14 mapped:0x80663F30
s16 getCurrentTaskState(void) {
    return currentDrawingItem->state;
}

// .text:0x00024800 size:0x69C mapped:0x80663894
void challengeBoard_setup(void) {
    s32 i;
    s32 j;
    s16 mode;
    s16 sel;
    Vec pos;

    fn_2_6ACF4();
    insertSceneTask(fn_2_71F60, 2);
    if (SCENE_MODE == CHALLENGE_SCENE_MINIGAME) {
        fn_2_72054(0, 8);
    } else {
        fn_2_72054(0, 4);
    }
    mode = SCENE_MODE;
    if (mode == 0) {
        fn_2_6ABFC(0, fn_2_4C3D8(challengeState->captain));
    } else if (mode != 4) {
        if (challengeState->captain == CHALLENGE_CAPTAIN_DK && challengeState->opponentCaptain == CHALLENGE_CAPTAIN_PEACH &&
            (sel = challengeState->currentNode) == 0xB && mode == 3) {
            memcpy(&pos, &challengeMapNodePositions[sel], sizeof(Vec));
            pos.x += 0.3f;
            pos.z -= 0.3f;
            fn_2_6AABC(0, &pos);
        } else {
            fn_2_6ABFC(0, challengeState->currentNode);
        }
    }
    if (SCENE_MODE == CHALLENGE_SCENE_BOWSERJR) {
        fn_2_72054(1, 3);
    } else if (SCENE_MODE == 8 || SCENE_MODE == 1) {
        if (challengeState->bowserJrOnMap == 1) {
            int v = fn_2_689CC(1);
            challengeState->bowserJrCurrentNode = v;
            challengeState->bowserJrTargetNode = v;
            challengeState->bowserJrPreviousNode = v;
            fn_2_6ABFC(1, (s16)v);
            fn_2_72054(1, 6);
            challengeState->bowserJrOnMap = 1;
        }
    } else if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
        fn_2_72054(1, 0);
    } else {
        int pick;
        s16 *table;
        fn_2_68DAC(0, &pos);
        pick = rand() % 2;
        if (pos.x > 0.0f) {
            table = bowserJrStartNodesEast;
            fn_2_6ABFC(1, table[pick]);
            challengeState->bowserJrCurrentNode = table[pick];
        } else {
            table = bowserJrStartNodesWest;
            fn_2_6ABFC(1, table[pick]);
            challengeState->bowserJrCurrentNode = table[pick];
        }
        fn_2_72054(1, 6);
        challengeState->bowserJrOnMap = 1;
    }
    WORK_U8(WORK_PLAYER_ON_MAP) = 1;
    WORK_U8(WORK_BOWSERJR_ON_MAP) = 1;
    WORK_U8(WORK_7832) = 1;
    for (i = 0; i < 5; i++) {
        menuWork->_19782D[i] = 1;
        if (SCENE_MODE == CHALLENGE_SCENE_NEW) {
            fn_2_6ABFC(i + 2, challengeMapOpponentNodes[i]);
            *(s16 *)((u8 *)challengeState + i * 0xD8 + 0x1872) = challengeMapOpponentNodes[i];
        }
        if (menuWork->_19782D[i] == 1) {
            if (SCENE_MODE == CHALLENGE_SCENE_MINIGAME && challengeState->minigameOpponent == i) {
                fn_2_72054(i + 2, 8);
                if (challengeState->currentNode == challengeOpponentSideNodes[i]) {
                    fn_2_6ABFC(i + 2, challengeMapOpponentNodes[i]);
                }
            } else {
                fn_2_72054(i + 2, 7);
                fn_2_686D0(i + 2, 0);
            }
        } else {
            fn_2_72054(i + 2, 0);
        }
    }
    for (i = 0; i < 6; i++) {
        fn_2_6ABFC(i + 7, 0);
    }
    fn_2_904A8();
    insertSceneTask(fn_2_9257C, 2);
    fn_2_90428(0);
    fn_2_92654(0, 1);
    for (j = 0; j < 6; j++) {
        fn_2_90428(j + 1);
        if (challengeState->areaOpen[j] == 1) {
            fn_2_92654(j + 1, 2);
        }
    }
    fn_2_90428(7);
    if (challengeState->areaOpen[CHALLENGE_CAPTAIN_WARIO] == 1) {
        fn_2_92654(7, 2);
    }
    if (challengeState->barrierStands == 1) {
        fn_2_90428(8);
        fn_2_92654(8, 2);
    }
    for (j = 0; j < 6; j++) {
        fn_2_90428(j + 10);
        fn_2_90428(j + 0x10);
        if ((challengeState->mapNodes[fn_2_4C3D8(j)].state == 2 ||
             challengeState->mapNodes[fn_2_4C3D8(j)].state == 3) &&
            challengeState->captain != j) {
            fn_2_92654(j + 10, 2);
        }
    }
    fn_2_90428(0x16);
    fn_2_92654(0x16, 2);
    fn_2_90428(0x17);
    fn_2_92654(0x17, 1);
    if (challengeState->castleOpenShown == 0 && challengeState->captain != CHALLENGE_CAPTAIN_BOWSER) {
        fn_2_90428(0x18);
        fn_2_92654(0x18, 2);
    }
    if (challengeState->secretMapUsed == 1) {
        fn_2_90428(0x19);
        fn_2_92654(0x19, 1);
        fn_2_90428(0x1A);
        fn_2_92654(0x1A, 1);
        fn_2_90428(0x1B);
        fn_2_92654(0x1B, 2);
    }
    menuCamera_setPreset(0xB);
    menuCamera_setFollowSlot(0);
    menuCamera_setEyeFollowsSlot(1);
    menuCamera_setSpringPreset(1);
    menuCamera_snapToPreset();
    challengeState->eventActive = 1;
    switch (SCENE_MODE) {
    case CHALLENGE_SCENE_NEW:
        challengeState->inProgress = 1;
        break;
    case 1:
    case 2:
        break;
    }
}

// .text:0x00024728 size:0xD8 mapped:0x806637BC
BOOL fn_2_24728(s32 opponent) {
    ChallengeState *challenge = challengeState;
    s32 i;
    for (i = 0; i < CHALLENGE_MAP_NODE_COUNT; i++) {
        ChallengeMapNode *node = &challenge->mapNodes[i];
        if (node->state == 0 && node->eventKind == CHALLENGE_NODE_MINIGAME && node->_7 == opponent &&
            challenge->minigameOpponentMet[opponent] == 1) {
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x00024724 size:0x4 mapped:0x806637B8
void fn_2_24724(void) {
    return;
}

#pragma dont_inline on
// .text:0x000246E0 size:0x44 mapped:0x80663774
void challengeBoard_startUI(void) {
    MenuUITask *item = (MenuUITask *)insertSceneTask(challengeBoard_uiTask, 2);
    item->state = 0;
    largeMenuTable_addEntries(challengeBoardMenuEntries, 0x293);
}

// .text:0x0002469C size:0x44 mapped:0x80663730
void challengeEnding_startUI(void) {
    MenuUITask *item = (MenuUITask *)insertSceneTask(challengeEnding_uiTask, 2);
    item->state = 0;
    largeMenuTable_addEntries(challengeEndingMenuEntries, 0x13A);
}

// .text:0x00024650 size:0x4C mapped:0x806636E4
void challengeEndingOverlay_startUI(void) {
    MenuUITask *item = (MenuUITask *)insertSceneTask(challengeEndingOverlay_uiTask, 2);
    item->state = 0;
    item->smallState = 0;
    smallMenuTable_addEntries(challengeEndingOverlayMenuEntries, 2);
}

#pragma dont_inline reset

// .text:0x0002460C size:0x44 mapped:0x806636A0
void challengeCredits_startUI(void) {
    MenuUITask *item = (MenuUITask *)insertSceneTask(challengeCredits_uiTask, 2);
    item->state = 0;
    largeMenuTable_addEntries(challengeCreditsMenuEntries, 2);
}

// .text:0x000245C8 size:0x44 mapped:0x8066365C
void challengeMovie_startUI(void) {
    MenuUITask *item = (MenuUITask *)insertSceneTask(challengeMovie_uiTask, 2);
    item->state = 0;
    largeMenuTable_addEntries(challengeMovieMenuEntries, 8);
}

// .text:0x00024488 size:0x140 mapped:0x8066351C
void challengeBoard_uiTask(void) {
    MenuUITask *item = (MenuUITask *)currentDrawingItem;
    switch (item->state) {
    case 0:
        addSceneElements(item, challengeBoardUILayout);
        item->state = 1;
        item->_18 = 0;
        break;
    case 1:
        if ((s32)menuWork->_1978FB == 1) {
            largeMenuTable->flags[MENU_FLAG_SHOW][64] = 1;
            largeMenuTable->flags[MENU_FLAG_HIDE][64] = 0;
        } else {
            largeMenuTable->flags[MENU_FLAG_HIDE][64] = 1;
            largeMenuTable->flags[MENU_FLAG_SHOW][64] = 0;
        }
        break;
    }
    fn_2_53F88(item);
    fn_2_54120();
    if (largeMenuTable->closeRequested != 0) {
        text_freeAllBlocks();
        fn_2_53DF8(item);
        fn_8000F8F4(item);
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->state = 0;
        largeMenuTable->closeRequested = 0;
    }
}

// .text:0x000243BC size:0xCC mapped:0x80663450
void challengeEnding_uiTask(void) {
    MenuUITask *item = (MenuUITask *)currentDrawingItem;
    switch (item->state) {
    case 1:
        break;
    case 0:
        addSceneElements(item, challengeEndingUILayout);
        item->state = 1;
        item->_18 = 0;
        break;
    }
    fn_2_53F88(item);
    fn_2_54120();
    if (largeMenuTable->closeRequested != 0) {
        text_freeAllBlocks();
        fn_2_53DF8(item);
        fn_8000F8F4(item);
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->state = 0;
        largeMenuTable->closeRequested = 0;
    }
}

// .text:0x000242FC size:0xC0 mapped:0x80663390
void challengeEndingOverlay_uiTask(void) {
    MenuUITask *item = (MenuUITask *)currentDrawingItem;
    switch (item->smallState) {
    case 1:
        break;
    case 0:
        addSceneElements(item, challengeEndingOverlayUILayout);
        item->smallState = 1;
        item->_1A = 0;
        break;
    }
    fn_2_53F04(item);
    fn_2_5400C();
    if (smallMenuTable->closeRequested != 0) {
        fn_2_53CEC(item);
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->smallState = 0;
        smallMenuTable->closeRequested = 0;
    }
}

// .text:0x00024238 size:0xC4 mapped:0x806632CC
void challengeCredits_uiTask(void) {
    MenuUITask *item = (MenuUITask *)currentDrawingItem;
    switch (item->state) {
    case 1:
        break;
    case 0:
        addSceneElements(item, challengeCreditsUILayout);
        item->state = 1;
        item->_18 = 0;
        break;
    }
    fn_2_53F88(item);
    fn_2_54120();
    if (largeMenuTable->closeRequested != 0) {
        text_freeAllBlocks();
        fn_2_53DF8(item);
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->state = 0;
        largeMenuTable->closeRequested = 0;
    }
}

// .text:0x0002416C size:0xCC mapped:0x80663200
void challengeMovie_uiTask(void) {
    MenuUITask *item = (MenuUITask *)currentDrawingItem;
    switch (item->state) {
    case 1:
        break;
    case 0:
        addSceneElements(item, challengeMovieUILayout);
        item->state = 1;
        item->_18 = 0;
        break;
    }
    fn_2_53F88(item);
    fn_2_54120();
    if (largeMenuTable->closeRequested != 0) {
        text_freeAllBlocks();
        fn_2_53DF8(item);
        fn_8000F8F4(item);
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->state = 0;
        largeMenuTable->closeRequested = 0;
    }
}

// .text:0x00020D08 size:0x3464 mapped:0x8065FD9C
#define SCENE_STATE (lbl_2_bss_1A823C->sceneState)
// Starts a task and waits for it: childResult becomes 1 when the task ends.
#define START_CHILD(func)                                                        \
    {                                                                            \
        ChallengeTask *child = (ChallengeTask *)insertSceneTask(func, 2);        \
        child->phase = 0;                                                        \
        item->childResult = 0;                                                   \
    }
// The same, for a caller that clears childResult itself.
#define START_CHILD_ONLY(func)                                                   \
    {                                                                            \
        ChallengeTask *child = (ChallengeTask *)insertSceneTask(func, 2);        \
        child->phase = 0;                                                        \
    }
#define UI_TIMER (largeMenuTable->timer)
#define CURRENT_NODE (challengeState->mapNodes[challengeState->currentNode])
#define FADE_TO_EVENT(portraitCaptain, plainFade)                                                                \
    if ((s32)(plainFade) == 1) {                                                                                 \
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);                                                               \
    } else {                                                                                                     \
        challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_OUT,                            \
                                                       (s8)challengeCaptainPortraits[(portraitCaptain)]);        \
        WORK_S16(WORK_WAIT_TIMER) = 120;                                                                         \
    }

void challenge_boardMain(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    GameInitVariables *settings = &g_d_GameSettings;
    u8 *card = cardCheck;
    s32 level;

    menuWork->_1978FB = 0;
    switch (SCENE_STATE) {
    case 0:
        if (challengeState->isEndingScene == 0) {
            SCENE_STATE = 1;
            break;
        }
        menuMessage_init(TEXT_BANK_CHALLENGE);
        largeMenuTable->closeRequested = 0;
        smallMenuTable->closeRequested = 0;
        menuTables_reset();
        challengeEnding_startUI();
        challengeEndingOverlay_startUI();
        menuWork->_197864 = 1;
        SCENE_STATE = 0x65;
        break;
    case 1: {
        ChallengeTask *child;
        menuWork->actorCount = 7;
        child = (ChallengeTask *)insertSceneTask(fn_2_1B314, 2);
        child->phase = 0;
        GXSetCopyClear(challengeBlackClearColor, 0xFFFFFF);
        item->childResult = 0;
        SCENE_STATE = 2;
        break;
    }
    case 2:
        if (item->childResult == 1) {
            SCENE_STATE = 3;
        }
        break;
    case 3:
        START_CHILD(challenge_loadTeamStarModelTask)
        SCENE_STATE = 4;
        break;
    case 4:
        if (item->childResult == 1) {
            SCENE_STATE = 5;
        }
        break;
    case 5:
        menuMessage_init(TEXT_BANK_CHALLENGE);
        largeMenuTable->closeRequested = 0;
        smallMenuTable->closeRequested = 0;
        menuTables_reset();
        challengeBoard_startUI();
        challengeBoard_setup();
        SCENE_STATE = 7;
        break;
    case 7:
        playStream(0xA);
        SCENE_STATE = 0xB;
        break;
    case 11:
        GXSetCopyClear(challengeBlackClearColor, 0xFFFFFF);
        switch (SCENE_MODE) {
        case CHALLENGE_SCENE_NEW:
        case 1:
        case 2:
        case 7:
        case 8:
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            break;
        case CHALLENGE_SCENE_MATCH:
            if (challengeState->matchPlainFade == 1) {
                changeScene(SCENE_TRANSITION_FADE_IN, 6);
            } else {
                challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_IN, (s8)challengeCaptainPortraits[challengeState->opponentCaptain]);
            }
            break;
        case CHALLENGE_SCENE_BOWSERJR:
            if (challengeState->bowserJrPlainFade == 1) {
                changeScene(SCENE_TRANSITION_FADE_IN, 6);
            } else {
                challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_IN, (s8)challengeCaptainPortraits[challengeState->captain]);
            }
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            break;
        case CHALLENGE_SCENE_MINIGAME:
            if (challengeState->minigamePlainFade == 1) {
                changeScene(SCENE_TRANSITION_FADE_IN, 6);
            } else {
                challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_IN, (s8)challengeCaptainPortraits[challengeState->captain]);
            }
            break;
        case CHALLENGE_SCENE_TOY_FIELD:
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            break;
        default:
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            break;
        }
        largeMenuTable->flags[MENU_FLAG_SHOW][1] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][13] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][15] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][16] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][17] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][44] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][45] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][46] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][21] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][25] = 1;
        largeMenuTable->flags[MENU_FLAG_SHOW][64] = 1;
        SCENE_STATE = 0xC;
        break;
    case 12:
        if (lbl_8037169C.done != 0) {
            switch (SCENE_MODE) {
            case CHALLENGE_SCENE_NEW:
                if (challengeState->introShown == 0) {
                    challengeState->introShown = 1;
                    SCENE_STATE = 0xD;
                } else {
                    SCENE_STATE = 0x12;
                }
                break;
            case 1:
                SCENE_STATE = 0x12;
                break;
            case 2:
                SCENE_STATE = 0x12;
                break;
            case CHALLENGE_SCENE_MATCH:
                fn_2_4358C();
                fn_2_42BE8();
                fn_2_432EC();
                SCENE_STATE = 0x34;
                break;
            case CHALLENGE_SCENE_BOWSERJR:
                fn_2_4B1AC();
                fn_2_4358C();
                fn_2_42BE8();
                fn_2_432EC();
                SCENE_STATE = 0x36;
                break;
            case CHALLENGE_SCENE_MINIGAME:
                challenge_applyOpponentMinigameResult();
                fn_2_4358C();
                SCENE_STATE = 0x38;
                fn_2_42BE8();
                fn_2_432EC();
                break;
            case CHALLENGE_SCENE_TOY_FIELD:
                challenge_applyToyFieldResult();
                fn_2_4358C();
                SCENE_STATE = 0x3A;
                fn_2_42BE8();
                fn_2_432EC();
                break;
            case 7:
                SCENE_STATE = 0x12;
                break;
            case 8:
                SCENE_STATE = 0x12;
                break;
            }
        }
        break;
    case 13:
        challengeScript_load(0x33);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0xE;
        break;
    case 14:
        if (item->childResult == 1) {
            if (menuWork->skipEvent == 1) {
                menuWork->skipEvent = 0;
                SCENE_STATE = 0x10;
            } else {
                SCENE_STATE = 0xF;
            }
        } else {
            if (PAD.trg & INPUT_BUTTON_START) {
                if (menuWork->windowVisible[0] == 1) {
                    menuWork->skipEvent = 1;
                }
            }
        }
        break;
    case 15:
        SCENE_STATE = 0x12;
        break;
    case 16:
        largeMenuTable->flags[MENU_FLAG_HIDE][14] = 1;
        largeMenuTable->flags[MENU_FLAG_HIDE][61] = 1;
        largeMenuTable->flags[MENU_FLAG_HIDE][62] = 1;
        START_CHILD(fn_2_38538)
        SCENE_STATE = 0x11;
        break;
    case 17:
        if (item->childResult == 1) {
            SCENE_STATE = 0x12;
        }
        break;
    case 18:
    state18: {
        int input;
        int sel;
        challengeState->eventActive = 0;
        if ((s32)menuWork->secretMapBought == 1) {
            fn_2_1C490();
            menuWork->secretMapBought = 0;
            SCENE_STATE = 0x1E;
            break;
        }
        if (fn_2_686B0(0) == 1) {
            SCENE_STATE = 0x20;
            break;
        }
        input = challengeMap_getHeldDirection();
        sel = challengeMap_getLinkedNode(challengeState->currentNode, input);
        if (input == -1) {
            menuWork->_1978FB = 1;
        }
        if (sel != -1 &&
            (challengeState->mapNodes[sel].eventKind == CHALLENGE_NODE_WARP_7 || challengeState->mapNodes[sel].eventKind == CHALLENGE_NODE_WARP_8) &&
            challengeState->secretMapUsed == 1) {
            challengeState->targetNode = sel;
            fn_2_1C490();
            SCENE_STATE = 0x1C;
        } else if (sel != -1 && challengeState->mapNodes[sel].state != 1 && challengeState->mapNodes[sel].isBlocked == 0 &&
                   challengeState->mapNodes[sel].eventKind != CHALLENGE_NODE_WARP_7 && challengeState->mapNodes[sel].eventKind != CHALLENGE_NODE_WARP_8) {
            challengeState->targetNode = sel;
            challengeState->walkDirection = input;
            challengeState->previousNode = challengeState->currentNode;
            menuWork->_19783D = 0;
            fn_2_72054(0, 2);
            fn_2_1C490();
            SCENE_STATE = 0x14;
            break;
        } else {
            u16 held = PAD.hold;
            if ((held & INPUT_BUTTON_UP) || (held & INPUT_BUTTON_DOWN) || (held & INPUT_BUTTON_LEFT) ||
                (held & INPUT_BUTTON_RIGHT)) {
                menuWork->_1978FB = 1;
            }
            challengeState->walkDirection = -1;
        }
        if (PAD.trg & INPUT_BUTTON_A) {
            if (CURRENT_NODE.state == 0 && CURRENT_NODE.eventKind == CHALLENGE_NODE_CAPTAIN &&
                CURRENT_NODE.captain != challengeState->captain &&
                challenge_isMapCaptainUnrecruited(challengeState->currentNode) == TRUE) {
                challengeState->finalBowserMatch = 0;
                challengeState->eventActive = 1;
                SCENE_STATE = 0x17;
                break;
            }
            if (CURRENT_NODE.state == 0 && CURRENT_NODE.eventKind == CHALLENGE_NODE_CAPTAIN &&
                CURRENT_NODE.captain == challengeState->captain &&
                challengeState->captain == CHALLENGE_CAPTAIN_BOWSER && challengeState->stage >= 5) {
                challengeState->finalBowserMatch = 1;
                challengeState->eventActive = 1;
                SCENE_STATE = 0x17;
                break;
            }
            if (CURRENT_NODE.state == 0 && CURRENT_NODE.eventKind == CHALLENGE_NODE_CAPTAIN &&
                CURRENT_NODE.captain != challengeState->captain &&
                challenge_isMapCaptainUnrecruited(challengeState->currentNode) == FALSE) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                break;
            }
            if (CURRENT_NODE.state == 0 && CURRENT_NODE.eventKind == CHALLENGE_NODE_TOY_FIELD &&
                CURRENT_NODE.captain != challengeState->captain) {
                challengeState->finalBowserMatch = 0;
                challengeState->eventActive = 1;
                SCENE_STATE = 0x2D;
                break;
            }
            if (CURRENT_NODE.state == 0 && CURRENT_NODE.eventKind == CHALLENGE_NODE_SHOP) {
                SCENE_STATE = 0x60;
                challengeState->eventActive = 1;
                break;
            }
        }
        level = fn_2_684D0(0);
        if (level >= 2 && level <= 6 && (PAD.trg & INPUT_BUTTON_A)) {
            fn_2_68654(0, 1);
            fn_2_68638(0, level);
            challengeState->eventActive = 1;
            SCENE_STATE = 0x26;
            goto state38;
        }
        {
            u16 pad = PAD.trg;
            if (pad & INPUT_BUTTON_START) {
                challengeState->screenMode = 3;
                WORK_S16(WORK_PAUSE_CURSOR) = 0;
                item->childResult = 0;
                largeMenuTable->timer = 0x10;
                largeMenuTable->flags[MENU_FLAG_SHOW][22] = 1;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                challengeState->eventActive = 1;
                SCENE_STATE = 0x40;
            } else if (pad & INPUT_TRIGGER_R) {
                challengeState->eventActive = 1;
                SCENE_STATE = 0x5A;
            }
        }
        break;
    }
    case 19:
    state19:
        challengeState->previousNode = challengeState->currentNode;
        menuWork->_19783D = 0;
        fn_2_72054(0, 2);
        SCENE_STATE = 0x14;
        break;
    case 20:
        if (fn_2_686B0(0) == 1) {
            fn_2_6AF80(0, 0);
            fn_2_1C41C();
            WORK_S16(WORK_WAIT_TIMER) = 10;
            SCENE_STATE = 0x20;
            break;
        }
        level = fn_2_684D0(0);
        if (level >= 2 && level <= 6 && (PAD.trg & INPUT_BUTTON_A)) {
            fn_2_68654(0, 1);
            fn_2_68638(0, level);
            challengeState->eventActive = 1;
            fn_2_6AF80(0, 0);
            fn_2_1C41C();
            SCENE_STATE = 0x26;
            goto state38;
        }
        if (fn_2_6AFD4(0) == 1) {
            fn_2_6AF80(0, 0);
            if (CURRENT_NODE.walkThrough == 0) {
                fn_2_1C41C();
                SCENE_STATE = 0x12;
                goto state18;
            }
            challengeState->targetNode = challengeMap_getLinkedNode(challengeState->currentNode, challengeState->walkDirection);
            SCENE_STATE = 0x13;
            goto state19;
        }
        break;
    case 28:
        challengeScript_load(0x34);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x1D;
        break;
    case 29:
        if (item->childResult == 1) {
            fn_2_1C41C();
            SCENE_STATE = 0x12;
        }
        break;
    case 30:
        challengeScript_load(0x36);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x1F;
        break;
    case 31:
        if (item->childResult == 1) {
            fn_2_1C41C();
            fn_2_42EB0();
            fn_2_432EC();
            SCENE_STATE = 0x12;
        }
        break;
    case 21:
        challengeScript_load(0x13);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x16;
        break;
    case 22: {
        s16 v = item->childResult;
        if (v != 0 && menuWork->choice == 0) {
            SCENE_STATE = 0x17;
        } else if (v != 0 && menuWork->choice == 1) {
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 23:
        fn_2_4E1C0();
        challengeScript_load(2);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x18;
        break;
    case 24: {
        s16 v = item->childResult;
        if (v == 1 && menuWork->yesNoAnswer == 0) {
            FADE_TO_EVENT(challengeState->opponentCaptain, challengeState->matchPlainFade)
            menuWork->playingSound = playMenuSound(0xB);
            SCENE_STATE = 0x19;
        } else if (v == 1 && menuWork->yesNoAnswer == 1) {
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 25:
        if (!(u8)isSoundPlaying(menuWork->playingSound)) {
            SCENE_STATE = 0x1A;
        }
        break;
    case 26:
        if (challengeState->matchPlainFade == 1) {
            if (lbl_8037169C.covered != 0) {
                START_CHILD(fn_2_40B90)
                SCENE_STATE = 0x1B;
            }
        } else if (WORK_S16(WORK_WAIT_TIMER)-- == 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x1B;
        }
        break;
    case 27:
        if (item->childResult == 1) {
            if (challengeState->matchPlainFade == 1) {
                currentDrawingItem->func = challengeModeScreen;
                g_MenuControl.sceneMode = 3;
                g_MenuControl.sceneState = 0;
            } else {
                fn_2_4D194();
                currentDrawingItem->func = currentScreenFunctionChooser;
                changeScreenVariables(MENU_SCREEN_CHARACTER_SELECT);
                g_MenuControl.sceneMode = 3;
                g_MenuControl.sceneState = 0;
            }
        }
        break;
    case 32:
        if (WORK_S16(WORK_WAIT_TIMER)-- == 0) {
            SCENE_STATE = 0x21;
        }
        break;
    case 33:
        challengeState->_4430 = 0;
        fn_2_4DEE8();
        unknownSettingTeamValues();
        challengeScript_load(3);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x22;
        break;
    case 34:
        if (item->childResult == 1) {
            menuWork->playingSound = playMenuSound(0xB);
            SCENE_STATE = 0x23;
        }
        break;
    case 35:
        if (!(u8)isSoundPlaying(menuWork->playingSound)) {
            FADE_TO_EVENT(challengeState->captain, challengeState->bowserJrPlainFade)
            SCENE_STATE = 0x24;
        }
        break;
    case 36:
        if (challengeState->bowserJrPlainFade == 1) {
            if (lbl_8037169C.covered != 0) {
                START_CHILD(fn_2_40B90)
                SCENE_STATE = 0x25;
            }
        } else if (WORK_S16(WORK_WAIT_TIMER)-- == 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x25;
        }
        break;
    case 37:
        if (item->childResult == 1) {
            if (challengeState->bowserJrPlainFade == 1) {
                currentDrawingItem->func = challengeModeScreen;
                g_MenuControl.sceneMode = 4;
                g_MenuControl.sceneState = 0;
            } else {
                fn_2_4CEE0();
                currentDrawingItem->func = currentScreenFunctionChooser;
                changeScreenVariables(MENU_SCREEN_EXIT);
                g_MenuControl.sceneMode = 4;
                g_MenuControl.sceneState = 0;
            }
        }
        break;
    case 38:
    state38: {
        int k = fn_2_68690(0) - 2;
        switch (k) {
        case 0:
            challengeScript_load(challengeState->minigameLinesLeft[k] + 0x14);
            break;
        case 1:
            challengeScript_load(challengeState->minigameLinesLeft[k] + 0x18);
            break;
        case 2:
            challengeScript_load(challengeState->minigameLinesLeft[k] + 0x1C);
            break;
        case 3:
            challengeScript_load(challengeState->minigameLinesLeft[k] + 0x20);
            break;
        case 4:
            challengeScript_load(challengeState->minigameLinesLeft[k] + 0x24);
            break;
        }
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x27;
        break;
    }
    case 39: {
        s16 v = item->childResult;
        if (v == 1 && menuWork->yesNoAnswer == 0) {
            SCENE_STATE = 0x28;
        } else if (v == 1 && menuWork->yesNoAnswer == 1) {
            fn_2_68654(0, 0);
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 40:
        fn_2_4D67C();
        challengeScript_load(4);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x29;
        break;
    case 41:
        if (item->childResult == 1) {
            menuWork->playingSound = playMenuSound(6);
            SCENE_STATE = 0x2B;
        }
        break;
    case 43:
        if (!(u8)isSoundPlaying(menuWork->playingSound)) {
            FADE_TO_EVENT(challengeState->captain, challengeState->minigamePlainFade)
            SCENE_STATE = 0x2A;
        }
        break;
    case 42:
        if (challengeState->minigamePlainFade == 1) {
            if (lbl_8037169C.covered != 0) {
                START_CHILD(fn_2_40B90)
                SCENE_STATE = 0x2C;
            }
        } else if (WORK_S16(WORK_WAIT_TIMER)-- == 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x2C;
        }
        break;
    case 44:
        if (item->childResult == 1) {
            fn_2_68654(0, 0);
            if (challengeState->minigamePlainFade == 1) {
                currentDrawingItem->func = challengeModeScreen;
                g_MenuControl.sceneMode = 5;
                g_MenuControl.sceneState = 0;
            } else {
                fn_2_4C9C4();
                currentDrawingItem->func = currentScreenFunctionChooser;
                changeScreenVariables(MENU_SCREEN_EXIT);
                g_MenuControl.sceneMode = 5;
                g_MenuControl.sceneState = 0;
            }
        }
        break;
    case 45:
        challengeScript_load(challengeState->toyFieldLinesLeft + 0x28);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x2E;
        break;
    case 46: {
        s16 v = item->childResult;
        if (v == 1 && menuWork->yesNoAnswer == 0) {
            SCENE_STATE = 0x2F;
        } else if (v == 1 && menuWork->yesNoAnswer == 1) {
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 47:
        fn_2_4D378();
        SCENE_STATE = 0x30;
        break;
    case 48:
        menuWork->playingSound = playMenuSound(0xB);
        SCENE_STATE = 0x31;
        break;
    case 49:
        if (!(u8)isSoundPlaying(menuWork->playingSound)) {
            FADE_TO_EVENT(challengeState->captain, challengeState->toyFieldPlainFade)
            SCENE_STATE = 0x32;
        }
        break;
    case 50:
        if (challengeState->toyFieldPlainFade == 1) {
            if (lbl_8037169C.covered != 0) {
                START_CHILD(fn_2_40B90)
                SCENE_STATE = 0x33;
            }
        } else if (WORK_S16(WORK_WAIT_TIMER)-- == 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x33;
        }
        break;
    case 51:
        if (item->childResult == 1) {
            if (challengeState->toyFieldPlainFade == 1) {
                currentDrawingItem->func = challengeModeScreen;
                g_MenuControl.sceneMode = 6;
                g_MenuControl.sceneState = 0;
            } else {
                fn_2_4C81C();
                currentDrawingItem->func = currentScreenFunctionChooser;
                changeScreenVariables(MENU_SCREEN_EXIT);
                g_MenuControl.sceneMode = 6;
                g_MenuControl.sceneState = 0;
            }
        }
        break;
    case 52:
        if (menuWork->eventResult == 0) {
            if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
                challengeScript_load(6);
            } else {
                challengeScript_load(5);
            }
            START_CHILD_ONLY(challengeScript_runTask)
        } else if (menuWork->eventResult == 1) {
            challengeScript_load(7);
            START_CHILD_ONLY(challengeScript_runTask)
        } else if (menuWork->eventResult == 2) {
            challengeScript_load(8);
            START_CHILD_ONLY(challengeScript_runTask)
        }
        item->childResult = 0;
        SCENE_STATE = 0x35;
        break;
    case 53:
        if (item->childResult == 1) {
            if (menuWork->eventResult == 0) {
                challengeState->captainLastResult[challengeState->opponentCaptain] = 0;
            } else if (menuWork->eventResult == 1) {
                challengeState->captainLastResult[challengeState->opponentCaptain] = 1;
            } else {
                challengeState->captainLastResult[challengeState->opponentCaptain] = 2;
            }
            if (challengeState->finalBowserMatch != 0) {
                challengeState->finalBowserMatchPlayed = 1;
            }
            fn_2_45978();
            SCENE_STATE = 0x12;
        }
        break;
    case 54:
        if (menuWork->eventResult == 0) {
            challengeScript_load(9);
            START_CHILD_ONLY(challengeScript_runTask)
        } else if (menuWork->eventResult == 1) {
            challengeScript_load(0xA);
            START_CHILD_ONLY(challengeScript_runTask)
        } else {
            challengeScript_load(0xB);
            START_CHILD_ONLY(challengeScript_runTask)
        }
        item->childResult = 0;
        SCENE_STATE = 0x37;
        break;
    case 55:
        if (item->childResult == 1) {
            if (challengeState->bowserJrMeetings < 3) {
                challengeState->bowserJrMeetings++;
            }
            if (menuWork->eventResult == 0) {
                if (challengeState->bowserJrWins < 3) {
                    challengeState->bowserJrWins++;
                }
                challengeState->bowserJrLastResult = 0;
            } else if (menuWork->eventResult == 1) {
                if (challengeState->bowserJrLosses < 3) {
                    challengeState->bowserJrLosses++;
                }
                challengeState->bowserJrLastResult = 1;
            } else {
                if (challengeState->bowserJrDraws < 3) {
                    challengeState->bowserJrDraws++;
                }
                challengeState->bowserJrLastResult = 2;
            }
            fn_2_45978();
            if (CURRENT_NODE.walkThrough == 0) {
                fn_2_1C41C();
                SCENE_STATE = 0x12;
                goto state18;
            }
            challengeState->targetNode = challengeMap_getLinkedNode(challengeState->currentNode, challengeState->walkDirection);
            SCENE_STATE = 0x13;
            goto state19;
        }
        break;
    case 56:
        if (menuWork->eventResult == 0) {
            challengeScript_load(0xC);
            START_CHILD_ONLY(challengeScript_runTask)
        } else if (menuWork->eventResult == 1) {
            challengeScript_load(0xD);
            START_CHILD_ONLY(challengeScript_runTask)
        } else if (menuWork->eventResult == 2) {
            challengeScript_load(0xE);
            START_CHILD_ONLY(challengeScript_runTask)
        }
        item->childResult = 0;
        SCENE_STATE = 0x39;
        break;
    case 57:
        if (item->childResult == 1) {
            fn_2_45978();
            SCENE_STATE = 0x12;
        }
        break;
    case 58:
        if (menuWork->eventResult == 0) {
            challengeScript_load(0xF);
            START_CHILD_ONLY(challengeScript_runTask)
        } else if (menuWork->eventResult == 1) {
            challengeScript_load(0x10);
            START_CHILD_ONLY(challengeScript_runTask)
        } else {
            challengeScript_load(0x11);
            START_CHILD_ONLY(challengeScript_runTask)
        }
        item->childResult = 0;
        SCENE_STATE = 0x3B;
        break;
    case 59:
        if (item->childResult == 1) {
            fn_2_45978();
            fn_2_43404();
            fn_2_42708();
            fn_2_432EC();
            SCENE_STATE = 0x12;
        }
        break;
    case 60:
        changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
        SCENE_STATE = 0x3D;
        break;
    case 61:
        if (lbl_8037169C.covered != 0) {
            GXSetCopyClear(challengeBlackClearColor, 0xFFFFFF);
            SCENE_STATE = 0x3E;
        }
        break;
    case 62:
        START_CHILD(fn_2_40B90)
        SCENE_STATE = 0x3F;
        break;
    case 63:
        if (item->childResult == 1) {
            changeScreenVariables(MENU_SCREEN_CHALLENGE_SAVE_SELECT);
            g_MenuControl.sceneMode = 0xA;
            g_MenuControl.sceneState = 0;
            currentDrawingItem->func = currentScreenFunctionChooser;
            SCENE_STATE = 0;
        }
        break;
    case 90:
        challengeScript_load(0x12);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x5B;
        break;
    case 91:
        if (item->childResult == 1) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    case 92:
        if (challengeState->stage >= 4) {
            challengeScript_load(0x2D);
        } else {
            challengeScript_load(0x2E);
        }
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x5D;
        break;
    case 93: {
        s16 v = item->childResult;
        if (v == 1 && challengeState->stage >= 4) {
            menuWork->eventTimer = lbl_2_data_2E6C[challengeState->difficulty];
            SCENE_STATE = 0x5E;
        } else if (v == 1 && challengeState->stage < 4) {
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 94:
        challengeScript_load(0x2F);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x5F;
        break;
    case 95:
        if (item->childResult == 1) {
            SCENE_STATE = 0x12;
        }
        break;
    case 96:
        challengeScript_load(0x30);
        START_CHILD(challengeScript_runTask)
        menuWork->windowSoundOff = 1;
        menuWork->playingSound = playMenuSound(0x10);
        SCENE_STATE = 0x61;
        break;
    case 97: {
        s16 v = item->childResult;
        if (v == 1 && menuWork->choice == 0) {
            SCENE_STATE = 0x63;
        } else if (v == 1 && menuWork->choice == 1) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 98:
        if (item->childResult == 1) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    case 99:
        challengeScript_load(0x31);
        START_CHILD(challengeScript_runTask)
        SCENE_STATE = 0x64;
        break;
    case 100:
        if (item->childResult == 1) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    case 101:
        fn_2_439D0();
        fn_2_430F4();
        fn_2_42FC8();
        GXSetCopyClear(challengeBlackClearColor, 0xFFFFFF);
        settings->challengeShopItemActive[challengeState->currentShopItem] = FALSE;
        challengeState->previousShopItem = -1;
        challengeState->currentShopItem = -1;
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        item->childResult = 1;
        SCENE_STATE = 0x66;
        break;
    case 102:
        if (item->childResult == 1) {
            SCENE_STATE = 0x67;
        }
        break;
    case 103:
        START_CHILD(fn_2_3D878)
        SCENE_STATE = 0x68;
        break;
    case 104:
        if (item->childResult == 1) {
            largeMenuTable->flags[MENU_FLAG_HIDE][6] = 1;
            smallMenuTable->flags[MENU_FLAG_HIDE][1] = 1;
            item->timer = 0x32;
            SCENE_STATE = 0x69;
        }
        break;
    case 105:
        if (item->timer-- == 0) {
            SCENE_STATE = 0x6A;
        }
        break;
    case 106:
        menuWork->growthKind = 1;
        START_CHILD(fn_2_399C0)
        SCENE_STATE = 0x6B;
        break;
    case 107:
        if (item->childResult == 1) {
            SCENE_STATE = 0x6C;
        }
        break;
    case 108:
        if (superstarFlagsPtr[0xF5] == 0) {
            superstarFlagsPtr[0xF5] = 1;
            if (settings->_12 < 1) {
                settings->_12 = 1;
            }
            START_CHILD(fn_2_3DDC4)
            SCENE_STATE = 0x6D;
        } else {
            item->childResult = 1;
            SCENE_STATE = 0x6D;
        }
        break;
    case 109:
        if (item->childResult == 1) {
            SCENE_STATE = 0x6E;
        }
        break;
    case 110:
        if (superstarFlagsPtr[0xE7] == 0 && challengeState->difficulty == 3) {
            superstarFlagsPtr[0xF4] = 1;
            START_CHILD(fn_2_3DC60)
            SCENE_STATE = 0x6F;
        } else {
            item->childResult = 1;
            SCENE_STATE = 0x6F;
        }
        break;
    case 111:
        if (item->childResult == 1) {
            SCENE_STATE = 0x70;
        }
        break;
    case 112:
        fn_2_4C36C();
        START_CHILD(fn_2_38F48)
        SCENE_STATE = 0x71;
        break;
    case 113:
        if (item->childResult == 1) {
            SCENE_STATE = 0x72;
        }
        break;
    case 114:
        START_CHILD(fn_2_3DAB8)
        SCENE_STATE = 0x73;
        break;
    case 115:
        if (item->childResult == 1) {
            SCENE_STATE = 0x74;
        }
        break;
    case 116:
        START_CHILD(fn_2_3D5C4)
        SCENE_STATE = 0x75;
        break;
    case 117:
        if (item->childResult == 1) {
            SCENE_STATE = 0x76;
        }
        break;
    case 118:
        SCENE_STATE = 0x77;
        break;
    case 119:
        fn_2_42FC8();
        fn_2_432EC();
        fn_2_460F8();
        fn_2_44F64();
        setCurrentTaskState(0);
        fn_8003BF54(0, 0, 0, 0, 1, 4, 1, superstarUnlocked[0xF6], 0);
        SCENE_STATE = 0x78;
        break;
    case 120:
        if (getCurrentTaskState()) {
            item->timer = 0x32;
            SCENE_STATE = 0x79;
        }
        break;
    case 121:
        if (item->timer-- == 0) {
            SCENE_STATE = 0x3C;
        }
        break;
    case 64:
        if (UI_TIMER-- == 0) {
            SCENE_STATE = 0x41;
        }
        break;
    case 65: {
        E(u16, INPUT_BUTTON) held = PAD.rep;
        if (held & INPUT_BUTTON_UP) {
            WORK_S16(WORK_PAUSE_CURSOR) = (WORK_S16(WORK_PAUSE_CURSOR) + 3) % 4;
            if (card[0x47] == 1 && WORK_S16(WORK_PAUSE_CURSOR) == 2) {
                WORK_S16(WORK_PAUSE_CURSOR) = (WORK_S16(WORK_PAUSE_CURSOR) + 3) % 4;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (held & INPUT_BUTTON_DOWN) {
            WORK_S16(WORK_PAUSE_CURSOR) = (WORK_S16(WORK_PAUSE_CURSOR) + 1) % 4;
            if (card[0x47] == 1 && WORK_S16(WORK_PAUSE_CURSOR) == 2) {
                WORK_S16(WORK_PAUSE_CURSOR) = (WORK_S16(WORK_PAUSE_CURSOR) + 1) % 4;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        {
            u16 pressed = PAD.trg;
            if (pressed & INPUT_BUTTON_A) {
                SCENE_STATE = 0x42;
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            } else if (pressed & (INPUT_BUTTON_B | INPUT_BUTTON_START)) {
                SCENE_STATE = 0x44;
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            }
        }
        break;
    }
    case 66:
        SCENE_STATE = 0x43;
        break;
    case 67:
        switch (WORK_S16(WORK_PAUSE_CURSOR)) {
        case 0:
            SCENE_STATE = 0x44;
            break;
        case 1:
            SCENE_STATE = 0x56;
            break;
        case 2:
            SCENE_STATE = 0x46;
            break;
        case 3:
            if (card[0x47] == 1) {
                SCENE_STATE = 0x4A;
            } else {
                SCENE_STATE = 0x4E;
            }
            break;
        }
        break;
    case 68:
        UI_TIMER = 0x10;
        largeMenuTable->flags[MENU_FLAG_HIDE][22] = 1;
        SCENE_STATE = 0x45;
        break;
    case 69:
        if (UI_TIMER-- == 0) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    case 70:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        SCENE_STATE = 0x7A;
        break;
    case 71:
        if (UI_TIMER-- == 0) {
            UI_TIMER = 0x10;
            SCENE_STATE = 0x48;
        }
        break;
    case 72:
        menuWork->yesNoStyle = 5;
        menuWork->yesNoKind = 0;
        menuWork->yesNoFirstAnswer = 0;
        START_CHILD(fn_2_39408)
        SCENE_STATE = 0x49;
        break;
    case 73: {
        s16 v = item->childResult;
        if (v == 1) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            SCENE_STATE = 0x7A;
        } else if (v == 2 || v == 3) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 74:
        UI_TIMER = 0x10;
        largeMenuTable->flags[MENU_FLAG_HIDE][22] = 1;
        SCENE_STATE = 0x4B;
        break;
    case 75:
        if (UI_TIMER-- == 0) {
            UI_TIMER = 0x10;
            SCENE_STATE = 0x4C;
        }
        break;
    case 76:
        menuWork->yesNoStyle = 6;
        menuWork->yesNoKind = yesNoPromptStyles[6];
        menuWork->yesNoFirstAnswer = 0;
        START_CHILD(fn_2_39408)
        SCENE_STATE = 0x4D;
        break;
    case 77: {
        s16 v = item->childResult;
        if (v == 1) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            SCENE_STATE = 0x7E;
        } else if (v == 2 || v == 3) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 78:
        UI_TIMER = 0x10;
        largeMenuTable->flags[MENU_FLAG_HIDE][22] = 1;
        SCENE_STATE = 0x4F;
        break;
    case 79:
        if (UI_TIMER-- == 0) {
            UI_TIMER = 0x10;
            SCENE_STATE = 0x50;
        }
        break;
    case 80:
        menuWork->yesNoStyle = 7;
        menuWork->yesNoKind = yesNoPromptStyles[7];
        menuWork->yesNoFirstAnswer = 0;
        START_CHILD(fn_2_39408)
        SCENE_STATE = 0x51;
        break;
    case 81: {
        s16 v = item->childResult;
        if (v == 1) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            SCENE_STATE = 0x7C;
        } else if (v == 2) {
            SCENE_STATE = 0x52;
        } else if (v == 3) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 82:
        menuWork->yesNoStyle = 8;
        menuWork->yesNoKind = yesNoPromptStyles[8];
        menuWork->yesNoFirstAnswer = 1;
        START_CHILD(fn_2_39408)
        SCENE_STATE = 0x53;
        break;
    case 83: {
        s16 v = item->childResult;
        if (v == 1) {
            changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            SCENE_STATE = 0x7E;
        } else if (v == 2 || v == 3) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    }
    case 86:
        UI_TIMER = 0x10;
        largeMenuTable->flags[MENU_FLAG_HIDE][22] = 1;
        SCENE_STATE = 0x57;
        break;
    case 87:
        if (UI_TIMER-- == 0) {
            UI_TIMER = 0x10;
            SCENE_STATE = 0x58;
        }
        break;
    case 88:
        START_CHILD(fn_2_3AF08)
        SCENE_STATE = 0x59;
        break;
    case 89:
        if (item->childResult == 1) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    case 122:
        if (lbl_8037169C.covered != 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x7B;
        }
        break;
    case 123:
        if (item->childResult == 1) {
            changeScreenVariables(MENU_SCREEN_CHALLENGE_SAVE_SELECT);
            g_MenuControl.sceneMode = 8;
            g_MenuControl.sceneState = 0;
            currentDrawingItem->func = currentScreenFunctionChooser;
            SCENE_STATE = 0;
        }
        break;
    case 124:
        if (lbl_8037169C.covered != 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x7D;
        }
        break;
    case 125:
        if (item->childResult == 1) {
            changeScreenVariables(MENU_SCREEN_CHALLENGE_SAVE_SELECT);
            g_MenuControl.sceneMode = 9;
            g_MenuControl.sceneState = 0;
            currentDrawingItem->func = currentScreenFunctionChooser;
            SCENE_STATE = 0;
        }
        break;
    case 126:
        if (lbl_8037169C.covered != 0) {
            START_CHILD(fn_2_40B90)
            SCENE_STATE = 0x7F;
        }
        break;
    case 127:
        if (item->childResult == 1) {
            changeScreenVariables(MENU_SCREEN_MAIN_MENU);
            g_MenuControl.sceneMode = 9;
            g_MenuControl.sceneState = 0;
            currentDrawingItem->func = currentScreenFunctionChooser;
            SCENE_STATE = 0;
        }
        break;
    case 130:
        START_CHILD(challengeDebugMenu_task)
        SCENE_STATE = 0x83;
        break;
    case 131:
        if (item->childResult == 1) {
            challengeState->screenMode = 0;
            SCENE_STATE = 0x12;
        }
        break;
    default:
        break;
    }
    challengeBoard_draw();
    settings->FrameCountWhileNotAtMainMenu += 1;
    menuWork->challengeFrames++;
}

// .text:0x00020CB0 size:0x58 mapped:0x8065FD44
int challenge_captainFromCharID(u32 x) {
    int result = 0;
    switch (x) {
        case 0:
            result = 0;
            break;
        case 4:
            result = 1;
            break;
        case 10:
            result = 2;
            break;
        case 2:
            result = 3;
            break;
        case 6:
            result = 4;
            break;
        case 9:
            result = 5;
            break;
    }
    return result;
}

// .text:0x000207FC size:0x4B4 mapped:0x8065F890
void challenge_initNewGame(void) {
    int difficulty;
    s32 i;

    challengeState->captain = challenge_captainFromCharID(Static_Stats_Tables.captainSelectedID[0]);
    difficulty = Static_Stats_Tables._4711[0];
    challengeState->clearedDifficulty = difficulty;
    challengeState->difficulty = difficulty;
    challengeState->captainCharID = challengeCaptainCharIDs[challengeState->captain];
    memcpy(challengeState->mapNodes, challengeMapNodes[challengeState->captain], sizeof(challengeMapNodes[0]));
    memcpy(challengeState->areaOpen, challengeStartingOpenAreas[challengeState->captain], sizeof(challengeStartingOpenAreas[0]));
    fn_2_6AE08();
    challengeState->currentNode = challengeMapStartNodes[challengeState->captain];
    challengeState->targetNode = challengeMapStartNodes[challengeState->captain];
    challengeState->previousNode = challengeMapStartNodes[challengeState->captain];
    challengeState->bowserJrTargetNode = -1;
    challengeState->bowserJrPreviousNode = -1;
    fn_2_90538();
    challengeState->bowserJrCounter = challengeBowserJrCounterStart[0];
    challengeState->_4419 = challengeBowserJrCounterStart[0];
    challengeState->coins = 0;
    challengeState->previousCoins = 0;
    challengeState->stage = 0;
    challengeState->minigameOpponentsBeatenCount = 0;
    challengeState->_4424 = 0;
    challengeState->_4425 = 0;
    challengeState->captainsBeatenBits = 0;
    challengeState->captainsMetBits = 0;
    challengeState->minigameOpponentsBeatenBits = 0;
    challengeState->_4449 = 0;
    if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
        challengeState->barrierStands = 0;
    } else {
        challengeState->barrierStands = 1;
    }
    challengeState->barrierBreakPending = 0;
    challengeState->itemEquipped = 0;
    challengeState->castleOpenShown = 0;
    challengeState->finalMatchOpenShown = 0;
    challengeState->finalBowserMatch = 0;
    challengeState->finalBowserMatchPlayed = 0;
    challengeState->isEndingScene = 0;
    challengeState->secretMapUsed = 0;
    challengeState->previousShopItem = -1;
    challengeState->currentShopItem = -1;
    for (i = 0; i < 20; i++) {
        challengeState->itemOwned[i] = 0;
    }
    challengeState->bowserJrMeetings = 0;
    challengeState->bowserJrOnMap = 0;
    challengeState->bowserJrWins = 0;
    challengeState->bowserJrLosses = 0;
    challengeState->bowserJrDraws = 0;
    challengeState->_4438 = 0;
    challengeState->resumeSavedTeams = 1;
    challengeState->gamesPlayed = 0;
    challengeState->minigameOpponentMet[0] = 0;
    challengeState->minigameOpponentMet[1] = 0;
    challengeState->minigameOpponentMet[2] = 0;
    challengeState->minigameOpponentMet[3] = 0;
    challengeState->minigameOpponentMet[4] = 0;
    fn_2_46ADC();
    fn_2_467FC();
    fn_2_45978();
    fn_2_45810();
    for (i = 0; i < 9; i++) {
        challengeState->savedLineup[i].charID = *(s16 *)((u8 *)inMemRoster + 0x24 + i * 0xA0);
    }
    challengeState->lostOrDrew = 0;
    challengeState->playedWithoutKoopaGreen = 0;
    challengeState->minigameLinesLeft[0] = 3;
    challengeState->minigameLinesLeft[1] = 3;
    challengeState->minigameLinesLeft[2] = 3;
    challengeState->minigameLinesLeft[3] = 3;
    challengeState->minigameLinesLeft[4] = 3;
    challengeState->toyFieldLinesLeft = 3;
    challengeState->captainLastResult[0] = 0;
    challengeState->captainLastResult[1] = 0;
    challengeState->captainLastResult[2] = 0;
    challengeState->captainLastResult[3] = 0;
    challengeState->captainLastResult[4] = 0;
    challengeState->captainLastResult[5] = 0;
    challengeState->bowserJrLastResult = 0;
    challengeState->introShown = 0;
}

// .text:0x00020328 size:0x4D4 mapped:0x8065F3BC
void challenge_initNewGameKeepItems(void) {
    int difficulty;
    s32 i;

    challengeState->captain = challenge_captainFromCharID(Static_Stats_Tables.captainSelectedID[0]);
    difficulty = Static_Stats_Tables._4711[0];
    challengeState->clearedDifficulty = difficulty;
    challengeState->difficulty = difficulty;
    challengeState->captainCharID = challengeCaptainCharIDs[challengeState->captain];
    memcpy(challengeState->mapNodes, challengeMapNodes[challengeState->captain], sizeof(challengeMapNodes[0]));
    memcpy(challengeState->areaOpen, challengeStartingOpenAreas[challengeState->captain], sizeof(challengeStartingOpenAreas[0]));
    fn_2_6AE08();
    challengeState->currentNode = challengeMapStartNodes[challengeState->captain];
    challengeState->targetNode = challengeMapStartNodes[challengeState->captain];
    challengeState->previousNode = challengeMapStartNodes[challengeState->captain];
    challengeState->bowserJrTargetNode = -1;
    challengeState->bowserJrPreviousNode = -1;
    fn_2_90538();
    challengeState->bowserJrCounter = challengeBowserJrCounterStart[challengeState->difficulty];
    challengeState->_4419 = challengeBowserJrCounterStart[challengeState->difficulty];
    challengeState->coins = 0;
    challengeState->previousCoins = 0;
    challengeState->stage = 0;
    challengeState->minigameOpponentsBeatenCount = 0;
    challengeState->_4424 = 0;
    challengeState->captainsBeatenBits = 0;
    challengeState->captainsMetBits = 0;
    challengeState->minigameOpponentsBeatenBits = 0;
    challengeState->_4449 = 0;
    if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
        challengeState->barrierStands = 0;
    } else {
        challengeState->barrierStands = 1;
    }
    challengeState->barrierBreakPending = 0;
    challengeState->itemEquipped = 0;
    challengeState->castleOpenShown = 0;
    challengeState->finalMatchOpenShown = 0;
    challengeState->finalBowserMatch = 0;
    challengeState->finalBowserMatchPlayed = 0;
    challengeState->isEndingScene = 0;
    challengeState->secretMapUsed = 0;
    challengeState->previousShopItem = -1;
    challengeState->currentShopItem = -1;
    for (i = 0; i < 20; i++) {
        challengeState->itemOwned[i] = challengeState->carriedItems[i];
    }
    challengeState->bowserJrMeetings = 0;
    challengeState->bowserJrOnMap = 0;
    challengeState->bowserJrWins = 0;
    challengeState->bowserJrLosses = 0;
    challengeState->bowserJrDraws = 0;
    challengeState->_4438 = 0;
    challengeState->resumeSavedTeams = 1;
    challengeState->gamesPlayed = 0;
    challengeState->minigameOpponentMet[0] = 0;
    challengeState->minigameOpponentMet[1] = 0;
    challengeState->minigameOpponentMet[2] = 0;
    challengeState->minigameOpponentMet[3] = 0;
    challengeState->minigameOpponentMet[4] = 0;
    fn_2_46ADC();
    fn_2_45978();
    for (i = 0; i < 9; i++) {
        challengeState->savedLineup[i].charID = *(s16 *)((u8 *)inMemRoster + 0x24 + i * 0xA0);
    }
    challengeState->lostOrDrew = 0;
    challengeState->playedWithoutKoopaGreen = 0;
    fn_2_42EB0();
    fn_2_432EC();
    challengeState->minigameLinesLeft[0] = 3;
    challengeState->minigameLinesLeft[1] = 3;
    challengeState->minigameLinesLeft[2] = 3;
    challengeState->minigameLinesLeft[3] = 3;
    challengeState->minigameLinesLeft[4] = 3;
    challengeState->toyFieldLinesLeft = 3;
    challengeState->captainLastResult[0] = 0;
    challengeState->captainLastResult[1] = 0;
    challengeState->captainLastResult[2] = 0;
    challengeState->captainLastResult[3] = 0;
    challengeState->captainLastResult[4] = 0;
    challengeState->captainLastResult[5] = 0;
    challengeState->bowserJrLastResult = 0;
    challengeState->introShown = 0;
}

// .text:0x0002025C size:0xCC mapped:0x8065F2F0
void challengeBoard_draw(void) {
    ChallengeState *challenge = challengeState;
    if (challenge->screenMode == 2) {
        hugeAnimStruct._307A = 0;
    } else if (menuWork->_1978F3 != 0) {
        hugeAnimStruct._307A = 4;
    }
    if (hugeAnimStruct._307A == 4 && challenge->screenMode != 3) {
        if (challenge->screenMode != 4) {
            fn_2_68E68();
        }
        fn_2_8FD14();
        fn_2_8AEE0();
        updateMenuSceneCamera();
        if (challengeState->screenMode != 4) {
            updateMenuSceneActors();
        }
    }
    GXSetZCompLoc(FALSE);
}

// .text:0x00020258 size:0x4 mapped:0x8065F2EC
void fn_2_20258(void) {
    return;
}

// .text:0x00020218 size:0x40 mapped:0x8065F2AC
void challengeMap_clearActorShownFlags(void) {
    WORK_U8(WORK_BOWSERJR_ON_MAP) = 0;
    menuWork->_19782C = 0;
    WORK_U8(WORK_PLAYER_ON_MAP) = 0;
    WORK_U8(WORK_7832) = 0;
}

#pragma dont_inline on
// .text:0x000201E4 size:0x34 mapped:0x8065F278
int challengeMap_getLinkedNode(s16 row, s16 col) {
    if (col < 0) {
        return -1;
    }
    return challengeMapNodeLinks[row][col];
}

#pragma dont_inline reset

// .text:0x000200E4 size:0x100 mapped:0x8065F178
BOOL challengeMap_rollRandomEncounter(void) {
    u8 *entry;
    s16 *base;
    int level;
    base = (s16 *)challengeState;
    entry = (u8 *)base + base[0x16C0 / 2] * 10;

    if (entry[0x40F6] == 1) {
        return FALSE;
    }
    if (entry[0x40F0] == 5) {
        return FALSE;
    }
    level = ((u8 *)base)[0x442B];
    if (level > 3) {
        level = 3;
    }
    if (challengeRandomEncounterChances[challengeState->difficulty][level] >= rand() % 100 &&
        challengeState->captain != CHALLENGE_CAPTAIN_BOWSER) {
        if (challengeState->stage == 0) {
            return FALSE;
        }
        if (((u8 *)challengeState)[0x442B] < 3) {
            ((u8 *)challengeState)[0x442B]++;
        }
        return TRUE;
    }
    return FALSE;
}

#pragma dont_inline on
// .text:0x00020074 size:0x70 mapped:0x8065F108
int challengeMap_getHeldDirection(void) {
    u16 value = PAD.hold;
    int dir;
    if (value & INPUT_BUTTON_UP) {
        dir = 0;
    } else if (value & INPUT_BUTTON_DOWN) {
        dir = 1;
    } else if (value & INPUT_BUTTON_LEFT) {
        dir = 2;
    } else if (value & INPUT_BUTTON_RIGHT) {
        dir = 3;
    } else {
        dir = -1;
    }
    return dir;
}
#pragma dont_inline reset

// .text:0x0001FFC4 size:0xB0 mapped:0x8065F058
void debugMenu_moveCursor(s32 rowCount) {
    if (PAD.rep & INPUT_BUTTON_UP) {
        WORK_S32(WORK_DEBUG_CURSOR)--;
        if (WORK_S32(WORK_DEBUG_CURSOR) < 0) {
            WORK_S32(WORK_DEBUG_CURSOR) = rowCount - 1;
        }
    }
    if (!(PAD.rep & INPUT_BUTTON_DOWN)) {
        return;
    }
    WORK_S32(WORK_DEBUG_CURSOR)++;
    if (WORK_S32(WORK_DEBUG_CURSOR) < rowCount) {
        return;
    }
    WORK_S32(WORK_DEBUG_CURSOR) = 0;
}

// .text:0x0001FF14 size:0xB0 mapped:0x8065EFA8
void debugMenu_moveSubCursor(s32 rowCount) {
    if (PAD.rep & INPUT_BUTTON_UP) {
        WORK_S32(WORK_DEBUG_SUB_CURSOR)--;
        if (WORK_S32(WORK_DEBUG_SUB_CURSOR) < 0) {
            WORK_S32(WORK_DEBUG_SUB_CURSOR) = rowCount - 1;
        }
    }
    if (!(PAD.rep & INPUT_BUTTON_DOWN)) {
        return;
    }
    WORK_S32(WORK_DEBUG_SUB_CURSOR)++;
    if (WORK_S32(WORK_DEBUG_SUB_CURSOR) < rowCount) {
        return;
    }
    WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
}

// .text:0x0001FF10 size:0x4 mapped:0x8065EFA4
void fn_2_1FF10(void) {
    return;
}

// .text:0x0001FF0C size:0x4 mapped:0x8065EFA0
void fn_2_1FF0C(void) {
    return;
}

#define MENU_NAV(field, count)                    \
    {                                             \
        if (PAD.rep & INPUT_BUTTON_UP) {          \
            WORK_S32(field)--;                    \
            if (WORK_S32(field) < 0) {            \
                WORK_S32(field) = (count) - 1;    \
            }                                     \
        }                                         \
        if (PAD.rep & INPUT_BUTTON_DOWN) {        \
            WORK_S32(field)++;                    \
            if (WORK_S32(field) >= (count)) {     \
                WORK_S32(field) = 0;              \
            }                                     \
        }                                         \
    }

#define CYCLE_PAD(field, count)                                         \
    {                                                                   \
        u16 pad = PAD.trg;                                            \
        if (pad & INPUT_BUTTON_LEFT) {                                  \
            (field) = ((field) + (count) - 1) % (count);                \
        } else if (pad & INPUT_BUTTON_RIGHT) {                          \
            (field) = ((field) + 1) % (count);                          \
        }                                                               \
    }

// Opens a captain's area as if that captain's minigame opponent had been beaten.
#define OPEN_AREA(areaCaptain, opponentBit)                                                   \
    for (k = 0; k < CHALLENGE_MAP_NODE_COUNT; k++) {                                          \
        if ((s32)challengeState->mapNodes[k].area == (s32)(areaCaptain)) {                                          \
            if (challengeState->mapNodes[k].state == 1 || challengeState->mapNodes[k].state == 0) {                                       \
                if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {                    \
                    if (challengeState->mapNodes[k].eventKind == CHALLENGE_NODE_MINIGAME) {                         \
                        challengeState->mapNodes[k].state = 3;                                                      \
                    } else {                                                                  \
                        challengeState->mapNodes[k].state = 0;                                                      \
                    }                                                                         \
                } else {                                                                      \
                    challengeState->mapNodes[k].state = 0;                                                          \
                }                                                                             \
            }                                                                                 \
        }                                                                                     \
    }                                                                                         \
    challengeState->areaOpen[areaCaptain] = 1;                                                \
    if (!(challengeState->minigameOpponentsBeatenBits & (opponentBit))) {                     \
        challengeState->minigameOpponentsBeatenCount++;                                       \
        challengeState->minigameOpponentsBeatenBits |= (opponentBit);                         \
    }

// .text:0x0001D440 size:0x2ACC mapped:0x8065C4D4
void challengeDebugMenu_task(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    int i;
    s32 j;
    int k;
    switch (item->phase) {
    case 0:
        WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
        WORK_S32(WORK_DEBUG_CURSOR) = 0;
        item->phase = 1;
        break;
    case 1:
        MENU_NAV(WORK_DEBUG_CURSOR, 0x13)
        for (i = 0; i < 0x13; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if ((PAD.trg & INPUT_BUTTON_A) || PAD.substickY > 0x32) {
                        item->phase = 13;
                    }
                }
                break;
            case 1:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 held = PAD.rep;
                    if (held & INPUT_BUTTON_LEFT) {
                        if (challengeState->coins > 0) {
                            playMenuSound(0x37);
                            challenge_addCoins(-1);
                        } else {
                            playMenuSound(0x37);
                            challengeState->coins = 999;
                        }
                        largeMenuTable->flags[MENU_FLAG_STATE_30][45] = 1;
                    } else if (held & INPUT_BUTTON_RIGHT) {
                        if (challengeState->coins < 999) {
                            playMenuSound(0x37);
                            challenge_addCoins(1);
                        } else {
                            playMenuSound(0x37);
                            challengeState->coins = 0;
                        }
                        largeMenuTable->flags[MENU_FLAG_STATE_33][45] = 1;
                    } else if (held & INPUT_TRIGGER_L) {
                        playMenuSound(0x37);
                        challengeState->coins = 0;
                    } else if (held & INPUT_TRIGGER_R) {
                        playMenuSound(0x37);
                        challengeState->coins = 999;
                    }
                }
                break;
            case 2:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                        challengeState->screenMode ^= 1;
                    }
                }
                break;
            case 3:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 held = PAD.rep;
                    if (held & INPUT_BUTTON_LEFT) {
                        if (WORK_S16(WORK_DEBUG_COINS_TO_ADD) > 0) {
                            WORK_S16(WORK_DEBUG_COINS_TO_ADD)--;
                        } else {
                            WORK_S16(WORK_DEBUG_COINS_TO_ADD) = 999;
                        }
                    } else if (held & INPUT_BUTTON_RIGHT) {
                        if (WORK_S16(WORK_DEBUG_COINS_TO_ADD) < 999) {
                            WORK_S16(WORK_DEBUG_COINS_TO_ADD) = WORK_S16(WORK_DEBUG_COINS_TO_ADD) + 1;
                        } else {
                            WORK_S16(WORK_DEBUG_COINS_TO_ADD) = 0;
                        }
                    } else if (held & INPUT_TRIGGER_L) {
                        WORK_S16(WORK_DEBUG_COINS_TO_ADD) = 0;
                    } else if (held & INPUT_TRIGGER_R) {
                        WORK_S16(WORK_DEBUG_COINS_TO_ADD) = 999;
                    }
                    if (PAD.rep & INPUT_BUTTON_A) {
                        if (WORK_S16(WORK_DEBUG_COUNTING) == 0) {
                            ChallengeTask *child;
                            challenge_addCoins(WORK_S16(WORK_DEBUG_COINS_TO_ADD));
                            child = (ChallengeTask *)insertSceneTask(fn_2_3FA14, 2);
                            child->phase = 0;
                            item->childResult = 0;
                            WORK_S16(WORK_DEBUG_COUNTING) = 1;
                        }
                    }
                }
                break;
            case 4:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 held = PAD.rep;
                    if (held & INPUT_BUTTON_LEFT) {
                        if (WORK_S16(WORK_DEBUG_COINS_TO_ADD) > 0) {
                            WORK_S16(WORK_DEBUG_COINS_TO_ADD)--;
                        } else {
                            WORK_S16(WORK_DEBUG_COINS_TO_ADD) = 999;
                        }
                    } else if (held & INPUT_BUTTON_RIGHT) {
                        if (WORK_S16(WORK_DEBUG_COINS_TO_ADD) < 999) {
                            WORK_S16(WORK_DEBUG_COINS_TO_TAKE) = WORK_S16(WORK_DEBUG_COINS_TO_TAKE) + 1;
                        } else {
                            WORK_S16(WORK_DEBUG_COINS_TO_TAKE) = 0;
                        }
                    } else if (held & INPUT_TRIGGER_L) {
                        WORK_S16(WORK_DEBUG_COINS_TO_TAKE) = 0;
                    } else if (held & INPUT_TRIGGER_R) {
                        WORK_S16(WORK_DEBUG_COINS_TO_TAKE) = 999;
                    }
                    if (PAD.rep & INPUT_BUTTON_A) {
                        if (WORK_S16(WORK_DEBUG_COUNTING) == 0) {
                            challenge_addCoins(-WORK_S16(WORK_DEBUG_COINS_TO_TAKE));
                            if (challengeState->previousCoins > 0) {
                                ChallengeTask *child = (ChallengeTask *)insertSceneTask(fn_2_3F66C, 2);
                                child->phase = 0;
                                item->childResult = 0;
                            }
                            WORK_S16(WORK_DEBUG_COUNTING) = 1;
                        }
                    }
                }
                break;
            case 5:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        item->phase = 2;
                    }
                }
                break;
            case 6:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        item->phase = 3;
                    }
                }
                break;
            case 7:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        WORK_U8(WORK_DEBUG_CAMERA_ON) = 1;
                        WORK_U8(WORK_DEBUG_CAMERA_MODE) = 1;
                        WORK_U8(WORK_DEBUG_CAMERA_FOLLOWS) = 0;
                        item->phase = 4;
                    }
                }
                break;
            case 8:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        WORK_U8(WORK_DEBUG_CAMERA_ON) = 1;
                        WORK_U8(WORK_DEBUG_CAMERA_MODE) = 0;
                        WORK_U8(WORK_DEBUG_CAMERA_7845) = 1;
                        item->phase = 5;
                    }
                }
                break;
            case 9:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        WORK_U8(WORK_DEBUG_CAMERA_ON) = 1;
                        WORK_U8(WORK_DEBUG_CAMERA_MODE) = 2;
                        item->phase = 6;
                    }
                }
                break;
            case 10:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        item->phase = 7;
                    }
                }
                break;
            case 11:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                        challengeState->barrierBreakPending = 1;
                        challengeState->barrierStands = 0;
                        challengeState->currentNode = challengeMapStartNodes[5];
                        fn_2_6ABFC(0, challengeState->currentNode);
                        for (j = 0; j < 5; j++) {
                            fn_2_1C714(j);
                        }
                    }
                }
                break;
            case 12:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 pad = PAD.trg;
                    if (pad & INPUT_BUTTON_LEFT) {
                        challengeState->difficulty = (challengeState->difficulty + 3) % 4;
                    } else if (pad & INPUT_BUTTON_RIGHT) {
                        challengeState->difficulty = (challengeState->difficulty + 1) % 4;
                    }
                }
                break;
            case 13:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 pad = PAD.trg;
                    if (pad & (INPUT_BUTTON_A | INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                        fn_2_683EC();
                    } else if (pad & INPUT_BUTTON_X) {
                        fn_2_68308();
                    } else if (pad & INPUT_BUTTON_Y) {
                        fn_2_6832C();
                    }
                }
                break;
            case 14:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 held = PAD.rep;
                    if (held & INPUT_BUTTON_Y) {
                        WORK_U8(WORK_785C) = ((s8)WORK_U8(WORK_785C) + 1) % 2;
                    } else if (held & INPUT_BUTTON_X) {
                        WORK_U8(WORK_785C) = ((s8)WORK_U8(WORK_785C) + 1) % 2;
                    }
                    if (PAD.trg & INPUT_BUTTON_A) {
                        Vec zero;
                        zero.z = 0.0f;
                        zero.y = 0.0f;
                        zero.x = 0.0f;
                        fn_2_46C2C(0, &zero);
                    }
                }
                break;
            case 15:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        item->phase = 9;
                    }
                }
                break;
            case 16:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        item->phase = 11;
                    }
                }
                break;
            case 17:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        for (j = 0; j < 0x14; j++) {
                            challengeState->itemOwned[j] = 1;
                        }
                    }
                }
                break;
            case 18:
                if (WORK_S32(WORK_DEBUG_CURSOR) == i) {
                    u16 pad = PAD.trg;
                    if (pad & INPUT_BUTTON_LEFT) {
                        for (j = 0; j < 6; j++) {
                            challengeState->minigameLinesLeft[j] = 0;
                        }
                    } else if (pad & INPUT_BUTTON_RIGHT) {
                        for (j = 0; j < 6; j++) {
                            challengeState->minigameLinesLeft[j] = 3;
                        }
                    }
                }
                break;
            }
        }
        if ((PAD.trg & INPUT_BUTTON_B) || PAD.substickY > 0x32) {
            item->phase = 13;
        }
        break;
    case 2:
        MENU_NAV(WORK_DEBUG_SUB_CURSOR, 7)
        for (i = 0; i < 7; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
                        WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
                        item->phase = 1;
                    }
                }
                break;
            case 1:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        fn_2_1C714(0);
                    }
                }
                break;
            case 2:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        fn_2_1C714(1);
                    }
                }
                break;
            case 3:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        fn_2_1C714(2);
                    }
                }
                break;
            case 4:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        fn_2_1C714(3);
                    }
                }
                break;
            case 5:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        fn_2_1C714(4);
                    }
                }
                break;
            case 6:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        fn_2_1C714(5);
                    }
                }
                break;
            }
        }
        if (PAD.trg & (INPUT_BUTTON_B | INPUT_BUTTON_LEFT)) {
            WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
            item->phase = 1;
        } else if (PAD.substickY > 0x32) {
            item->phase = 13;
        }
        break;
    case 3:
        MENU_NAV(WORK_DEBUG_SUB_CURSOR, 6)
        for (i = 0; i < 6; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
                        WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
                        item->phase = 1;
                    }
                }
                break;
            case 1:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        OPEN_AREA(0, 0x1)
                    }
                }
                break;
            case 2:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        OPEN_AREA(1, 0x2)
                    }
                }
                break;
            case 3:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        OPEN_AREA(2, 0x4)
                    }
                }
                break;
            case 4:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        OPEN_AREA(3, 0x8)
                    }
                }
                break;
            case 5:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_BUTTON_A) {
                        OPEN_AREA(4, 0x10)
                    }
                }
                break;
            }
        }
        if (PAD.trg & (INPUT_TRIGGER_L | INPUT_TRIGGER_R)) {
            OPEN_AREA(0, 0x1)
            OPEN_AREA(1, 0x2)
            OPEN_AREA(2, 0x4)
            OPEN_AREA(3, 0x8)
            OPEN_AREA(4, 0x10)
        }
        if (PAD.trg & (INPUT_BUTTON_B | INPUT_BUTTON_LEFT)) {
            WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
            item->phase = 1;
        } else if (PAD.substickY > 0x32) {
            item->phase = 13;
        }
        break;
    case 4:
        MENU_NAV(WORK_DEBUG_SUB_CURSOR, 1)
        for (i = 0; i < 1; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & INPUT_TRIGGER_Z) {
                        WORK_U8(WORK_DEBUG_CAMERA_FOLLOWS) ^= 1;
                    }
                    if (PAD.trg & INPUT_BUTTON_B) {
                        WORK_U8(WORK_DEBUG_CAMERA_ON) = 0;
                        WORK_U8(WORK_DEBUG_CAMERA_MODE) = 0;
                        WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
                        WORK_U8(WORK_DEBUG_CAMERA_FOLLOWS) = 0;
                        fn_2_6ABFC(0, challengeState->currentNode);
                        item->phase = 1;
                    }
                    if (PAD.trg & INPUT_BUTTON_A) {
                        Vec unused;
                        fn_2_68DAC(0, &unused);
                        WORK_S16(WORK_DEBUG_NODE_COUNT) = WORK_S16(WORK_DEBUG_NODE_COUNT) + 1;
                    }
                    if (PAD.trg & INPUT_BUTTON_START) {
                        WORK_S16(WORK_DEBUG_NODE_COUNT) = 0;
                    }
                }
                break;
            }
        }
        break;
    case 5:
        MENU_NAV(WORK_DEBUG_SUB_CURSOR, 1)
        for (i = 0; i < 1; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    u16 pad = PAD.trg;
                    if ((pad & INPUT_BUTTON_LEFT) && (PAD.hold & INPUT_BUTTON_A)) {
                        WORK_U8(WORK_DEBUG_CAMERA_PRESET) = (WORK_U8(WORK_DEBUG_CAMERA_PRESET) + 0x13) % 0x14;
                    } else if ((pad & INPUT_BUTTON_RIGHT) && (PAD.hold & INPUT_BUTTON_A)) {
                        WORK_U8(WORK_DEBUG_CAMERA_PRESET) = (WORK_U8(WORK_DEBUG_CAMERA_PRESET) + 1) % 0x14;
                    }
                    pad = PAD.trg;
                    if (pad & INPUT_BUTTON_B) {
                        WORK_U8(WORK_DEBUG_CAMERA_ON) = 0;
                        WORK_U8(WORK_DEBUG_CAMERA_MODE) = 0;
                        WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
                        WORK_U8(WORK_DEBUG_CAMERA_7845) = 0;
                        item->phase = 1;
                    } else if (pad & INPUT_BUTTON_START) {
                        menuCamera_snapToPreset();
                    }
                }
                break;
            }
        }
        break;
    case 6:
        MENU_NAV(WORK_DEBUG_SUB_CURSOR, 1)
        for (i = 0; i < 1; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    PadInput *pad = &PAD;
                    u16 pressed = pad->trg;
                    if (pressed & INPUT_BUTTON_B) {
                        WORK_U8(WORK_DEBUG_CAMERA_ON) = 0;
                        WORK_U8(WORK_DEBUG_CAMERA_MODE) = 0;
                        WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
                        fn_2_6ABFC(0, challengeState->currentNode);
                        item->phase = 1;
                    } else if ((pressed & INPUT_TRIGGER_L) && (pad->hold & INPUT_BUTTON_A)) {
                        WORK_S16(WORK_DEBUG_MAP_OBJECT) = (WORK_S16(WORK_DEBUG_MAP_OBJECT) + 0x1C) % 0x1D;
                    } else if ((pressed & INPUT_TRIGGER_R) && (pad->hold & INPUT_BUTTON_A)) {
                        WORK_S16(WORK_DEBUG_MAP_OBJECT) = (WORK_S16(WORK_DEBUG_MAP_OBJECT) + 1) % 0x1D;
                    } else if (pad->rep & INPUT_BUTTON_Y) {
                        *(f32 *)((u8 *)challengeState + WORK_S16(WORK_DEBUG_MAP_OBJECT) * 0xBC + 0x2208) -= 0.1f;
                    } else if (pad->rep & INPUT_BUTTON_X) {
                        *(f32 *)((u8 *)challengeState + WORK_S16(WORK_DEBUG_MAP_OBJECT) * 0xBC + 0x2208) += 0.1f;
                    }
                }
                break;
            }
        }
        break;
    case 7:
        MENU_NAV(WORK_DEBUG_SUB_CURSOR, 12)
        for (i = 0; i < 12; i++) {
            switch (i) {
            case 0:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_B | INPUT_BUTTON_LEFT)) {
                        item->phase = 1;
                    }
                }
                break;
            case 1:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_443B, 4)
                }
                break;
            case 2:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->minigamePlainFade, 2)
                }
                break;
            case 3:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_443D, 4)
                }
                break;
            case 4:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->bowserJrPlainFade, 2)
                }
                break;
            case 5:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_443F, 3)
                }
                break;
            case 6:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_4437, 4)
                }
                break;
            case 7:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_4440, 4)
                }
                break;
            case 8:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->toyFieldPlainFade, 2)
                }
                break;
            case 9:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_4442, 4)
                }
                break;
            case 10:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->matchPlainFade, 2)
                }
                break;
            case 11:
                if (WORK_S32(WORK_DEBUG_SUB_CURSOR) == i) {
                    CYCLE_PAD(challengeState->_443A, 4)
                }
                break;
            }
        }
        if (PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            WORK_S32(WORK_DEBUG_SUB_CURSOR) = 0;
            item->phase = 1;
        } else if (PAD.substickY > 0x32) {
            item->phase = 13;
        }
        break;
    case 8:
        break;
    case 9: {
        ChallengeTask *child = (ChallengeTask *)insertSceneTask(fn_2_1CF94, 2);
        child->phase = 0;
        item->childResult = 0;
        item->phase = 10;
        break;
    }
    case 10:
        if (item->childResult == 1) {
            item->phase = 1;
        }
        break;
    case 11: {
        ChallengeTask *child = (ChallengeTask *)insertSceneTask(fn_2_1C860, 2);
        child->phase = 0;
        item->childResult = 0;
        item->phase = 12;
        break;
    }
    case 12:
        if (item->childResult == 1) {
            item->phase = 1;
        }
        break;
    case 13:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
}
