#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0AB0
#include "menus/records/records_screen.h"
#include "menus/system/menu_sounds.h"
#include "game/challenge/challenge_state.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/system/menu_tables.h"
#include "main/text/text.h"
#include "menus/records/records_work.h"
#include "menus/records/records_flags.h"
#include "musyx/musyx.h"
#include "HugeAnimStruct.h"
#include "main/ui/File_0x80034e20.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"
#include "main/file/dvd_cancel.h"
#include "main/challenge/unlocks.h"
#include "menus/challenge/challenge_map_actors.h"
#include "menus/character_select/character_select_overlay.h"
#include "menus/records/text_579B4.h"
#include "header_rep_data.h"
#include "menus/system/yd_step.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/gx.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include <string.h>
#include "menus/system/menu_screen.h"
#include "menus/system/menu_utils.h"
#include "main/ui/scene_transition.h"
#include "main/ui/File_0x800204cc.h"
#include "main/frontend/menu_header.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/challenge/challenge_work.h"

extern E(u8, CHAR_ID) recordsCharacterToCharID[NUM_BASE_CHARACTERS];
extern s16 recordsMinigameTabToRowFrame[];
extern s16 recordsMinigameTabToIconFrame[];
extern u8 recordsScreenTextFileDescriptor[];
extern u8 menuBarsFileDescriptorRecordsScreen[];
extern u8 recordsLayout[0x2E10];
extern u8 menuFxVolumes[0x10];
extern SceneChangeState sceneTransition;
extern u8 recordsUIRecords[];
u8 recordsTrophyDebugDrawEnabled;
u8 recordsMvpDebugDrawEnabled;
extern u8 g_MinigameRecords[];
extern HugeAnimStruct *hugeAnimStructPtr; // &hugeAnimStruct
extern MapObjectAnims *mapObjectAnimsPtr;
extern MapObjectAnims mapObjectAnims;
extern menuControlStruct *menuControlVariables;
extern s16 recordsGridToRecordsCharacter[];

SND_VOICEID playMenuSound(int index);
void overrideUIPartTexture(void *scene, s32 handle, u32 part, u32 element, s32 frame);
u8 getGrandPrixRank(s16 value);
void resetGameStadiumStateOnExit(void);
void freeUIContainer(s32 arg0);
void freeMemoryBlock(void *block);
void relocateTextBank(void *block);
s32 loadUIContainer(void *desc, s32 arg1);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
s32 sumGrandPrixPoints(s16 *stats);
void initMenuHeaderScene(void);
void addSceneElements(void *item, void *data);
void removeSceneElements(void *item);
void text_freeAllBlocks(void);
void mapModels_loadCupsTask(void);
void menuCamera_setPreset(int arg0);
void menuCamera_setFollowSlot(int arg0);
void menuCamera_setEyeFollowsSlot(int arg0);
void menuCamera_snapToPreset(void);
void mapObject_setState(int arg0, int arg1);
void restoreMenuHeapMarks(void);
void mapModels_drawObjects(void);
void updateMenuSceneCamera(void);
void updateMenuSceneActors(void);
void debugMenu_moveCursor(int arg0);
void fn_2_1FF10(int arg0);
void debugMenu_moveSubCursor(int arg0);
void fn_2_1FF0C(int arg0);
void addMenuDebugGridDrawCallback(void);
void setTextSkipPorts(int arg0, int arg1, int arg2, int arg3);
void mapObjects_updateTask(void);
void mapModels_loadRecordsCharacterTask(void);
void calcGrandPrixPoints(void *dst, void *src);

// Rows of recordsLayout, passed to largeMenuTable_addEntries.
#define RECORDS_LAYOUT_ROWS 0x2E0

// The character grid of the Grand Prix and MVP pages (updateRecordGridCursor): 6 columns by 6 rows.
// The grid's rows stride by the column count.
#define RECORDS_GRID_COLUMNS 6
#define RECORDS_GRID_ROWS 6

// Frames a Records show or hide takes; the largeMenuTable timer counts them. Also the waits for a
// popup to open or close, and the pause before the MVP profile opens.
#define RECORDS_WAIT_FRAMES 0x10

// Menu headers of the Records sub-screens, set with SET_MENU. MENU_HEADER_RECORDS is the Records menu itself.
enum {
    RECORDS_HEADER_MVPS = 0x54,
    RECORDS_HEADER_TROPHIES = 0x55,
    RECORDS_HEADER_SUPERSTARS = 0x56,
    RECORDS_HEADER_TOY_FIELD = 0x57,
    RECORDS_HEADER_GRAND_PRIX = 0x58,
    RECORDS_HEADER_MINIGAMES = 0x59,
};

// Groups of recordsLayout.
enum {
    RECORDS_GROUP_ALWAYS = 0,
    RECORDS_GROUP_MENU = 1,
    RECORDS_GROUP_TITLE = 2,
    RECORDS_GROUP_TROPHIES = 3,
    RECORDS_GROUP_PAGE_POPUP = 4,
    RECORDS_GROUP_GRAND_PRIX = 5,
    RECORDS_GROUP_TOY_FIELD = 6,
    RECORDS_GROUP_MINIGAMES = 7,
    RECORDS_GROUP_MINIGAME_TABS = 8,
    RECORDS_GROUP_MVPS = 9,
    RECORDS_GROUP_MVP_PROFILE = 10,
    RECORDS_GROUP_SUPERSTARS = 11,
    RECORDS_GROUP_GRAND_PRIX_WINDOW = 12,
};

// menuWork->page. L and R flip between the trophies and superstars and between the minigames and
// the Grand Prix.
enum {
    RECORDS_PAGE_TROPHIES = 0,
    RECORDS_PAGE_TOY_FIELD = 2,
    RECORDS_PAGE_MINIGAMES = 3,
    RECORDS_PAGE_GRAND_PRIX = 4,
    RECORDS_PAGE_MVPS = 5,
    RECORDS_PAGE_SUPERSTARS = 6,
};

// The options of the Records menu and of the page popup, in menuWork->listFirstEntry.
enum {
    RECORDS_OPTION_MVPS,
    RECORDS_OPTION_TROPHIES,
    RECORDS_OPTION_TOY_FIELD,
    RECORDS_OPTION_MINIGAMES,
    RECORDS_OPTION_COUNT
};

// menuControlVariables->currentState of recordsScreen.
enum {
    RECORDS_SCREEN_RESET,
    RECORDS_SCREEN_LOAD,
    RECORDS_SCREEN_WAIT_LOAD,
    RECORDS_SCREEN_START,
    RECORDS_SCREEN_STARTED,
    RECORDS_SCREEN_FADE_IN,
    RECORDS_SCREEN_WAIT_FADE_IN,
    RECORDS_SCREEN_RUN,
    RECORDS_SCREEN_EXIT,
};

// menuControlPtr->sceneState of the page tasks. Every page starts at step 0.
#define RECORDS_STEP_FIRST 0

// Frames an entry stays shown after its hide request (updatePlainRecord and the other entries that hide on a timer).
#define RECORDS_HIDE_DELAY_FRAMES 0x28
// Frames a ranking row, portrait, emerald, coin or grade part stays shown after its hide request.
#define RECORDS_RANKING_HIDE_DELAY_FRAMES 0x1A

// Frames the page tasks wait on the largeMenuTable timer, one name per step.
// Grand Prix flip to the minigames page, before that page opens.
#define RECORDS_PAGE_FLIP_FRAMES 0x24
// A page's groups hide, before the next page opens (Grand Prix and MVP pages).
#define RECORDS_PAGE_HIDE_FRAMES 0x24
// The fade out when leaving the Grand Prix or MVP page, before the page task ends.
#define RECORDS_PAGE_LEAVE_FRAMES 0x24
// The MVP profile's show, and its hide.
#define RECORDS_PROFILE_FADE_FRAMES 0x14
// The superstar page's waits: its popup opening, its popup hiding, and leaving the page.
#define RECORDS_SUPERSTARS_WAIT_FRAMES 0x32

// Nothing sets OPEN_DEBUG_MENU.
enum {
    RECORDS_MENU_SET_HEADER = 0,
    RECORDS_MENU_SHOW = 1,
    RECORDS_MENU_WAIT_SHOWN = 2,
    RECORDS_MENU_SELECT = 3,
    RECORDS_MENU_HIDE = 4,
    RECORDS_MENU_OPEN_PAGE = 5,
    RECORDS_MENU_LEAVE = 6,
    RECORDS_MENU_WAIT_HIDDEN = 7,
    RECORDS_MENU_WAIT_FADE_OUT = 8,
    RECORDS_MENU_END = 9,
    RECORDS_MENU_OPEN_DEBUG_MENU = 10,
    RECORDS_MENU_WAIT_DEBUG_MENU = 11,
};

// RELOAD is the way in from the superstar page. Nothing sets OPEN_DEBUG_MENU.
enum {
    RECORDS_TROPHIES_LOAD = 0,
    RECORDS_TROPHIES_WAIT_LOAD = 1,
    RECORDS_TROPHIES_LOADED = 2,
    RECORDS_TROPHIES_START = 3,
    RECORDS_TROPHIES_SHOW = 4,
    RECORDS_TROPHIES_RELOAD = 5,
    RECORDS_TROPHIES_WAIT_RELOAD = 6,
    RECORDS_TROPHIES_SHOW_RELOADED = 7,
    RECORDS_TROPHIES_WAIT_SHOWN = 8,
    RECORDS_TROPHIES_VIEW = 9,
    RECORDS_TROPHIES_FLIP_PAGE = 10,
    RECORDS_TROPHIES_OPEN_SUPERSTARS = 11,
    RECORDS_TROPHIES_OPEN_POPUP = 12,
    RECORDS_TROPHIES_WAIT_POPUP = 13,
    RECORDS_TROPHIES_SELECT_PAGE = 14,
    RECORDS_TROPHIES_HIDE = 15,
    RECORDS_TROPHIES_WAIT_HIDDEN = 16,
    RECORDS_TROPHIES_OPEN_PAGE = 17,
    RECORDS_TROPHIES_CLOSE_POPUP = 18,
    RECORDS_TROPHIES_WAIT_POPUP_CLOSED = 19,
    RECORDS_TROPHIES_LEAVE = 20,
    RECORDS_TROPHIES_END = 21,
    RECORDS_TROPHIES_OPEN_DEBUG_MENU = 22,
    RECORDS_TROPHIES_WAIT_DEBUG_MENU = 23,
};

// SHOW_FLIPPED is the way in from the trophy page. Nothing sets WAIT_SHOWN.
enum {
    RECORDS_SUPERSTARS_SHOW = 0,
    RECORDS_SUPERSTARS_SHOW_FLIPPED = 1,
    RECORDS_SUPERSTARS_START = 2,
    RECORDS_SUPERSTARS_VIEW = 3,
    RECORDS_SUPERSTARS_WAIT_SHOWN = 4,
    RECORDS_SUPERSTARS_FLIP_PAGE = 5,
    RECORDS_SUPERSTARS_OPEN_TROPHIES = 6,
    RECORDS_SUPERSTARS_OPEN_POPUP = 7,
    RECORDS_SUPERSTARS_WAIT_POPUP = 8,
    RECORDS_SUPERSTARS_SELECT_PAGE = 9,
    RECORDS_SUPERSTARS_HIDE = 10,
    RECORDS_SUPERSTARS_WAIT_HIDDEN = 11,
    RECORDS_SUPERSTARS_OPEN_PAGE = 12,
    RECORDS_SUPERSTARS_CLOSE_POPUP = 13,
    RECORDS_SUPERSTARS_WAIT_POPUP_CLOSED = 14,
    RECORDS_SUPERSTARS_LEAVE = 15,
    RECORDS_SUPERSTARS_END = 16,
};

enum {
    RECORDS_TOY_FIELD_SHOW = 0,
    RECORDS_TOY_FIELD_START = 1,
    RECORDS_TOY_FIELD_VIEW = 2,
    RECORDS_TOY_FIELD_OPEN_POPUP = 5,
    RECORDS_TOY_FIELD_WAIT_POPUP = 6,
    RECORDS_TOY_FIELD_SELECT_PAGE = 7,
    RECORDS_TOY_FIELD_HIDE = 8,
    RECORDS_TOY_FIELD_WAIT_HIDDEN = 9,
    RECORDS_TOY_FIELD_OPEN_PAGE = 10,
    RECORDS_TOY_FIELD_CLOSE_POPUP = 11,
    RECORDS_TOY_FIELD_WAIT_POPUP_CLOSED = 12,
    RECORDS_TOY_FIELD_LEAVE = 13,
    RECORDS_TOY_FIELD_END = 14,
};

enum {
    RECORDS_GRAND_PRIX_SHOW = 0,
    RECORDS_GRAND_PRIX_START = 1,
    RECORDS_GRAND_PRIX_VIEW = 2,
    RECORDS_GRAND_PRIX_FLIP_PAGE = 3,
    RECORDS_GRAND_PRIX_OPEN_MINIGAMES = 4,
    RECORDS_GRAND_PRIX_OPEN_POPUP = 5,
    RECORDS_GRAND_PRIX_WAIT_POPUP = 6,
    RECORDS_GRAND_PRIX_SELECT_PAGE = 7,
    RECORDS_GRAND_PRIX_HIDE = 8,
    RECORDS_GRAND_PRIX_WAIT_HIDDEN = 9,
    RECORDS_GRAND_PRIX_OPEN_PAGE = 10,
    RECORDS_GRAND_PRIX_CLOSE_POPUP = 11,
    RECORDS_GRAND_PRIX_WAIT_POPUP_CLOSED = 12,
    RECORDS_GRAND_PRIX_WAIT_WINDOW = 13,
    RECORDS_GRAND_PRIX_VIEW_WINDOW = 14,
    RECORDS_GRAND_PRIX_WAIT_WINDOW_CLOSED = 15,
    RECORDS_GRAND_PRIX_UNUSED = 16,
    RECORDS_GRAND_PRIX_LEAVE = 17,
    RECORDS_GRAND_PRIX_END = 18,
};

enum {
    RECORDS_MINIGAMES_SHOW = 0,
    RECORDS_MINIGAMES_WAIT_SHOWN = 1,
    RECORDS_MINIGAMES_VIEW = 2,
    RECORDS_MINIGAMES_TAB_CHANGED = 3,
    RECORDS_MINIGAMES_WAIT_TAB = 4,
    RECORDS_MINIGAMES_FLIP_PAGE = 5,
    RECORDS_MINIGAMES_OPEN_GRAND_PRIX = 6,
    RECORDS_MINIGAMES_OPEN_POPUP = 7,
    RECORDS_MINIGAMES_WAIT_POPUP = 8,
    RECORDS_MINIGAMES_SELECT_PAGE = 9,
    RECORDS_MINIGAMES_HIDE = 10,
    RECORDS_MINIGAMES_WAIT_HIDDEN = 11,
    RECORDS_MINIGAMES_OPEN_PAGE = 12,
    RECORDS_MINIGAMES_CLOSE_POPUP = 13,
    RECORDS_MINIGAMES_WAIT_POPUP_CLOSED = 14,
    RECORDS_MINIGAMES_LEAVE = 15,
    RECORDS_MINIGAMES_END = 16,
};

// Nothing sets OPEN_DEBUG_MENU.
enum {
    RECORDS_MVPS_SHOW = 0,
    RECORDS_MVPS_START = 1,
    RECORDS_MVPS_VIEW = 2,
    RECORDS_MVPS_OPEN_POPUP = 5,
    RECORDS_MVPS_WAIT_POPUP = 6,
    RECORDS_MVPS_SELECT_PAGE = 7,
    RECORDS_MVPS_HIDE = 8,
    RECORDS_MVPS_WAIT_HIDDEN = 9,
    RECORDS_MVPS_OPEN_PAGE = 10,
    RECORDS_MVPS_CLOSE_POPUP = 11,
    RECORDS_MVPS_WAIT_POPUP_CLOSED = 12,
    RECORDS_MVPS_OPEN_PROFILE = 13,
    RECORDS_MVPS_LOAD_MODEL = 14,
    RECORDS_MVPS_WAIT_MODEL = 15,
    RECORDS_MVPS_SHOW_PROFILE = 16,
    RECORDS_MVPS_WAIT_PROFILE = 17,
    RECORDS_MVPS_VIEW_PROFILE = 18,
    RECORDS_MVPS_WAIT_PROFILE_HIDDEN = 19,
    RECORDS_MVPS_PROFILE_HIDDEN = 20,
    RECORDS_MVPS_FREE_MODEL = 21,
    RECORDS_MVPS_LEAVE = 22,
    RECORDS_MVPS_END = 23,
    RECORDS_MVPS_OPEN_DEBUG_MENU = 24,
    RECORDS_MVPS_WAIT_DEBUG_MENU = 25,
};

static inline void hideRecord(TextScene *scene, MenuEntry *entry) {
    ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
}

static inline void showRecord(TextScene *scene, MenuEntry *entry) {
    ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
}

static inline void updatePlayedRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void setRecordFrame(TextScene *scene, MenuEntry *entry, u32 value) {
    ENTRY_RECORD(scene, entry)->frame = value;
}

static inline void setRecordPlayMode(TextScene *scene, MenuEntry *entry, u8 value) {
    ENTRY_RECORD(scene, entry)->playMode = value;
}

static inline void showIfSinglePage(TextScene *scene, MenuEntry *entry, BOOL invert) {
    s16 page = menuWork->page;

    if (page == RECORDS_PAGE_TOY_FIELD || page == RECORDS_PAGE_MVPS) {
        if (invert) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
    } else {
        if (invert) {
            showRecord(scene, entry);
        } else {
            hideRecord(scene, entry);
        }
    }
}

static inline void updatePageFrame(TextScene *scene, MenuEntry *entry, BOOL invert) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showIfSinglePage(scene, entry, invert);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_RELOAD:
    case ENTRY_STATE_PAGE_LEFT:
    case ENTRY_STATE_PAGE_RIGHT:
        entry->timer = 1;
        entry->state++;
        break;
    case ENTRY_STATE_RELOADING:
    case ENTRY_STATE_PAGE_LEFT_OUT:
    case ENTRY_STATE_PAGE_RIGHT_OUT:
        if (entry->timer-- <= 0) {
            showIfSinglePage(scene, entry, invert);
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void loadPageIcon(TextScene *scene, MenuEntry *entry) {
    s16 page = menuWork->page;

    overrideUIPartTexture(scene, entry->handle, 1, 0x41, page);
}

// The whole frame number of a 16.16 frame.
static inline u32 recordFrameNumber(TextScene *scene, MenuEntry *entry) {
    return ENTRY_RECORD(scene, entry)->frame >> 16;
}

// An entry that is only shown and hidden; it stays up for 0x28 frames after the hide request.
static inline void updatePlainRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00068308 size:0x24 mapped:0x806A739C
void challengeMap_resetBowserJr(void) {
    MapActor *slot = &challengeState->mapActors[MAP_ACTOR_BOWSER_JR];

    slot->state = 0;
    slot->step = 0;
    challengeState->bowserJrOnMap = 0;
}

// The animation object field the step sounds are timed by; it has no name in the shared struct yet.
#define OBJECT_68(object) (*(s16 *)((object) + 0x68))

// .text:0x00068260 size:0xA8 mapped:0x806A72F4
void challengeMap_playCaptainStepSound(MapActor *slot) {
    E(u8, CHALLENGE_CAPTAIN) captain = challengeState->captain;
    s32 base = challengeCaptainStepCues[captain][0] * 2;
    s32 step1 = base - challengeCaptainStepCues[captain][2] * 2;
    s32 step2 = base - challengeCaptainStepCues[captain][1] * 2;
    u8 *player;

    if (slot->index == 0 && (player = hugeAnimStruct.pool[0]) != NULL) {
        if (OBJECT_68(player) == step1 || OBJECT_68(player) == step2) {
            if (captain == CHALLENGE_CAPTAIN_BOWSER) {
                playMenuSound(1);
            } else {
                playMenuSound(0);
            }
        }
    }
}

// .text:0x00068234 size:0x2C mapped:0x806A72C8
void records_hideLayoutRecord(TextScene *scene, MenuEntry *entry) {
    hideRecord(scene, entry);
}

// .text:0x000681A0 size:0x94 mapped:0x806A7234
void records_updateStaticRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_HIDE:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00067FEC size:0x1B4 mapped:0x806A7080
void records_updateMenuPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00067D48 size:0x2A4 mapped:0x806A6DDC
void records_updateMenuOption(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 0);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->listFirstEntry == entry->row) {
            if (recordFrameNumber(scene, entry) >= 5) {
                setRecordFrame(scene, entry, 5 << 16);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
            }
        } else {
            if (recordFrameNumber(scene, entry) == 0) {
                setRecordFrame(scene, entry, 0);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
            }
        }
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (recordFrameNumber(scene, entry) == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    }
    overrideUIPartTexture(scene, entry->handle, 2, 0x3A, entry->row);
}

// .text:0x00067B94 size:0x1B4 mapped:0x806A6C28
void records_updateTitleRoot(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00067780 size:0x414 mapped:0x806A6814
void records_updatePageTitle(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 5 << 16);
        loadPageIcon(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_PAGE_LEFT:
        setRecordFrame(scene, entry, 5 << 16);
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_PAGE_LEFT_OUT;
        break;
    case ENTRY_STATE_PAGE_LEFT_OUT:
        if (recordFrameNumber(scene, entry) == 0) {
            loadPageIcon(scene, entry);
            setRecordFrame(scene, entry, 10 << 16);
            setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
            entry->state = ENTRY_STATE_PAGE_LEFT_IN;
        }
        break;
    case ENTRY_STATE_PAGE_LEFT_IN:
        if (recordFrameNumber(scene, entry) <= 5) {
            setRecordFrame(scene, entry, 5 << 16);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_IDLE;
        }
        break;
    case ENTRY_STATE_PAGE_RIGHT:
        setRecordFrame(scene, entry, 5 << 16);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_PAGE_RIGHT_OUT;
        break;
    case ENTRY_STATE_PAGE_RIGHT_OUT:
        if (recordFrameNumber(scene, entry) >= 0xA) {
            loadPageIcon(scene, entry);
            setRecordFrame(scene, entry, 0);
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
            entry->state = ENTRY_STATE_PAGE_RIGHT_IN;
        }
        break;
    case ENTRY_STATE_PAGE_RIGHT_IN:
        if (recordFrameNumber(scene, entry) >= 5) {
            setRecordFrame(scene, entry, 5 << 16);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_IDLE;
        }
        break;
    case ENTRY_STATE_RELOAD:
        loadPageIcon(scene, entry);
        setRecordFrame(scene, entry, 5 << 16);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_HIDE:
        setRecordFrame(scene, entry, 5 << 16);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00067588 size:0x1F8 mapped:0x806A661C
void records_updatePairedPageFrame(TextScene *scene, MenuEntry *entry) {
    updatePageFrame(scene, entry, TRUE);
}

// .text:0x00067390 size:0x1F8 mapped:0x806A6424
void records_updateSinglePageFrame(TextScene *scene, MenuEntry *entry) {
    updatePageFrame(scene, entry, FALSE);
}

// .text:0x000671DC size:0x1B4 mapped:0x806A6270
void records_updatePageSelectPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00066FC8 size:0x214 mapped:0x806A605C
void records_updatePageSelectOption(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        overrideUIPartTexture(scene, entry->handle, 2, 0x3A, entry->row);
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 0);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->listFirstEntry == entry->row) {
            if (recordFrameNumber(scene, entry) >= 5) {
                setRecordFrame(scene, entry, 5 << 16);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
            }
        } else {
            if (recordFrameNumber(scene, entry) == 0) {
                setRecordFrame(scene, entry, 0);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
            }
        }
        overrideUIPartTexture(scene, entry->handle, 2, 0x3A, entry->row);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_HIDE:
        break;
    }
}

// .text:0x00066E14 size:0x1B4 mapped:0x806A5EA8
void records_updateMedalGridRoot(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00066CC4 size:0x150 mapped:0x806A5D58
void records_updateMedalGridCell(TextScene *scene, MenuEntry *entry) {
    updatePlainRecord(scene, entry);
}

// .text:0x00066AEC size:0x1D8 mapped:0x806A5B80
void records_updateMedalGridPortrait(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        overrideUIPartTexture(scene, entry->handle, 1, 0x43, entry->index);
        if ((s32)savedRecords->grandPrixBest[entry->index].points > 0) {
            setRecordFrame(scene, entry, 0);
        } else {
            setRecordFrame(scene, entry, 1 << 16);
        }
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00066884 size:0x268 mapped:0x806A5918
void records_updateMedalGridMedal(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        // The frames 0, 1 << 16 and 2 << 16 are texture frames of the medal: gold, silver, then bronze.
        switch (savedRecords->grandPrixBestPlace[entry->index]) {
        case RECORD_MEDAL_GOLD:
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 0);
            break;
        case RECORD_MEDAL_SILVER:
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 1 << 16);
            break;
        case RECORD_MEDAL_BRONZE:
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 2 << 16);
            break;
        case RECORD_MEDAL_NONE:
            hideRecord(scene, entry);
            break;
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x0006675C size:0x128 mapped:0x806A57F0
void records_updateMedalGridStar(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000665C0 size:0x19C mapped:0x806A5654
void records_updateMedalGridNotFirstPlate(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if (savedRecords->grandPrixBestPlace[entry->index] == RECORD_MEDAL_GOLD) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x0006633C size:0x284 mapped:0x806A53D0
void records_updateMedalGridCursor(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if (menuWork->gridCharacter == entry->index) {
            showRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        } else {
            hideRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->gridCharacter == entry->index) {
            showRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        } else {
            hideRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
        }
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    }
}

// .text:0x00066188 size:0x1B4 mapped:0x806A521C
void records_updateMvpGridRoot(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00066038 size:0x150 mapped:0x806A50CC
void records_updateMvpGridCell(TextScene *scene, MenuEntry *entry) {
    updatePlainRecord(scene, entry);
}

// .text:0x00065E50 size:0x1E8 mapped:0x806A4EE4
void records_updateMvpGridPortrait(TextScene *scene, MenuEntry *entry) {
    RecordCharacterFlags *status = &lbl_80354768;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        overrideUIPartTexture(scene, entry->handle, 1, 0x43, entry->index);
        if ((s32)status->wasMvp[recordsCharacterToCharID[entry->index]] == 1) {
            setRecordFrame(scene, entry, 0);
        } else {
            setRecordFrame(scene, entry, 1 << 16);
        }
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void hideAfterTimer(TextScene *scene, MenuEntry *entry) {
    if (entry->timer-- <= 0) {
        hideRecord(scene, entry);
    }
}

static inline void setRankingPortrait(TextScene *scene, MenuEntry *entry) {
    s32 index;

    if (entry->group == RECORDS_GROUP_TOY_FIELD) {
        index = menuWork->rankings.toyField[entry->row].charID;
    } else {
        index = menuWork->rankings.minigames[menuWork->listCursorRow][entry->row].charID;
    }
    setRecordFrame(scene, entry, (u32)index << 16);
}

static inline void showRankingRowRoot(TextScene *scene, MenuEntry *entry, GameInitVariables *settings) {
    if (entry->group == RECORDS_GROUP_TOY_FIELD) {
        setRecordFrame(scene, entry, 6 << 16);
    } else {
        if (menuWork->listCursorRow == 5 && settings->_12 == 0) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
            return;
        }
        if (menuWork->listCursorRow == RECORDS_RANKING_GRAND_PRIX && settings->_12 <= 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
            return;
        }
        setRecordFrame(scene, entry, (u32)recordsMinigameTabToRowFrame[menuWork->listCursorRow] << 16);
    }
    showRecord(scene, entry);
    entry->state = ENTRY_STATE_SHOWN;
}

// Plays the record from its first frame when shown and backwards when hidden.
static inline void updateRestartedRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 0);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// Same, but starts from the frame the record is on.
static inline void updatePlayedPieceRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// Plays when shown and disappears at once when hidden.
static inline void updateUnreversedRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_STOP);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_HIDDEN;
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void showIfUnderGridCursor(TextScene *scene, MenuEntry *entry) {
    if (menuWork->gridCharacter == entry->index) {
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
    } else {
        hideRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_STOP);
    }
}

// Shared by records_updateRankingCoinRoot, records_updateRankingUnit, records_updateRankingEmeraldRoot, records_updateRankingTimesSign and records_updateRankingRoot.
static inline void updateRankingPiece(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00065C84 size:0x1CC mapped:0x806A4D18
void records_updateMvpGridAward(TextScene *scene, MenuEntry *entry) {
    RecordCharacterFlags *status = &lbl_80354768;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)status->wasMvp[recordsCharacterToCharID[entry->index]] == 1) {
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 3 << 16);
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00065A00 size:0x284 mapped:0x806A4A94
void records_updateMvpGridCursor(TextScene *scene, MenuEntry *entry) {
    s16 *timer;
    s16 prev;

    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showIfUnderGridCursor(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        showIfUnderGridCursor(scene, entry);
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        timer = &entry->timer;
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
}

// .text:0x00065850 size:0x1B0 mapped:0x806A48E4
void records_updateMvpGridNotMvpPlate(TextScene *scene, MenuEntry *entry) {
    RecordCharacterFlags *status = &lbl_80354768;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)status->wasMvp[recordsCharacterToCharID[entry->index]] != 0) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00065648 size:0x208 mapped:0x806A46DC
void records_updateMvpProfilePanel(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0x78) {
            ENTRY_RECORD(scene, entry)->frame = 0xD0000;
        }
        break;
    case ENTRY_STATE_HIDE:
        setRecordFrame(scene, entry, 0xC0000);
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x000653D4 size:0x274 mapped:0x806A4468
void records_updateMvpProfileText(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->alpha = 0;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, entry->index, TEXT_BANK_RECORDS, TEXT_RECORDS_CHARACTER_PROFILE_BASE, 0);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_RECORDS, menuWork->gridCharacter + TEXT_RECORDS_CHARACTER_PROFILE_BASE);
        entry->timer = 8;
        entry->state = ENTRY_STATE_SHOWING;
        break;
    case ENTRY_STATE_SHOWING:
        if (entry->timer-- <= 0) {
            showRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWING_END;
        }
        break;
    case ENTRY_STATE_SHOWING_END:
        entry->alpha += (0xFF - entry->alpha) / 4;
        entry->alpha++;
        if (entry->alpha > 0xFF) {
            entry->alpha = 0xFF;
        }
        if (entry->alpha >= 0xFF) {
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_SHOWN:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        entry->alpha += -entry->alpha / 4;
        entry->alpha--;
        if (entry->alpha < 0) {
            entry->alpha = 0;
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    }
    ENTRY_RECORD(scene, entry)->rgba = entry->alpha | (ENTRY_RECORD(scene, entry)->rgba & 0xFFFFFF00);
}

// .text:0x00065258 size:0x17C mapped:0x806A42EC
void records_updateMinigameTabArrows(TextScene *scene, MenuEntry *entry) {
    updateUnreversedRecord(scene, entry);
}

// .text:0x000650A4 size:0x1B4 mapped:0x806A4138
void records_updateMinigameTabRoot(TextScene *scene, MenuEntry *entry) {
    updatePlayedPieceRecord(scene, entry);
}

// .text:0x00064E20 size:0x284 mapped:0x806A3EB4
void records_updateMinigameTab(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 frame;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        frame = recordsMinigameTabToIconFrame[entry->row];
        if (entry->row == 5 && settings->_12 == 0) {
            frame = 7;
        } else if (entry->row == RECORDS_RANKING_GRAND_PRIX && settings->_12 <= 1) {
            frame = 7;
        }
        overrideUIPartTexture(scene, entry->handle, 1, 0x1D, frame);
        showRecord(scene, entry);
        if (menuWork->listCursorRow == entry->row) {
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == entry->row) {
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        } else {
            setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        }
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00064C50 size:0x1D0 mapped:0x806A3CE4
void records_updateRankingRoot(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x000648CC size:0x384 mapped:0x806A3960
void records_updateRankingRowRoot(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRankingRowRoot(scene, entry, settings);
        break;
    case ENTRY_STATE_REFRESH:
        showRankingRowRoot(scene, entry, settings);
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_RANKING_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000646FC size:0x1D0 mapped:0x806A3790
void records_updateRankingPortraitPlate(TextScene *scene, MenuEntry *entry) {
    updateRestartedRecord(scene, entry);
}

// .text:0x0006452C size:0x1D0 mapped:0x806A35C0
void records_updateRankingPortraitRoot(TextScene *scene, MenuEntry *entry) {
    updateRestartedRecord(scene, entry);
}

// .text:0x000642F8 size:0x234 mapped:0x806A338C
void records_updateRankingPortrait(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRankingPortrait(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        setRankingPortrait(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_RANKING_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00064128 size:0x1D0 mapped:0x806A31BC
void records_updateRankingTimesSign(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063F58 size:0x1D0 mapped:0x806A2FEC
void records_updateRankingEmeraldRoot(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063DBC size:0x19C mapped:0x806A2E50
void records_updateRankingEmerald(TextScene *scene, MenuEntry *entry) {
    s16 *timer;
    s16 prev;

    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_RANKING_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        timer = &entry->timer;
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00063BEC size:0x1D0 mapped:0x806A2C80
void records_updateRankingUnit(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063A64 size:0x188 mapped:0x806A2AF8
void records_updateRankingStar(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x19;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00063874 size:0x1F0 mapped:0x806A2908
void records_updateRankingPlace(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        overrideUIPartTexture(scene, entry->handle, 1, 0x12, entry->row);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000636A4 size:0x1D0 mapped:0x806A2738
void records_updateRankingCoinRoot(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063570 size:0x134 mapped:0x806A2604
void records_updateRankingCoin(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_RANKING_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline s32 selectedScore(MenuEntry *entry) {
    return menuWork->rankings.minigames[menuWork->listCursorRow][entry->row].score;
}

static inline void drawRankingDigit(TextScene *scene, MenuEntry *entry) {
    // The ten rows each have four digit descriptors with index 0 (thousands) to 3.
    s32 digit;

    if (entry->group == RECORDS_GROUP_TOY_FIELD) {
        switch (entry->index) {
        case 0:
            digit = (menuWork->rankings.toyField[entry->row].score / 1000) % 10;
            break;
        case 1:
            digit = (menuWork->rankings.toyField[entry->row].score / 100) % 10;
            break;
        case 2:
            digit = (menuWork->rankings.toyField[entry->row].score / 10) % 10;
            break;
        case 3:
            digit = menuWork->rankings.toyField[entry->row].score % 10;
            break;
        }
    } else {
        switch (entry->index) {
        case 0:
            digit = (selectedScore(entry) / 1000) % 10;
            break;
        case 1:
            digit = (selectedScore(entry) / 100) % 10;
            break;
        case 2:
            digit = (selectedScore(entry) / 10) % 10;
            break;
        case 3:
            digit = selectedScore(entry) % 10;
            break;
        }
    }
    overrideUIPartTexture(scene, entry->handle, 1, 0x16, digit);
}

// .text:0x00062D18 size:0x858 mapped:0x806A1DAC
void records_updateRankingScoreDigit(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        showRecord(scene, entry);
        drawRankingDigit(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        showRecord(scene, entry);
        drawRankingDigit(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline s32 selectedRankingCount(MenuEntry *entry) {
    return menuWork->rankings.minigames[menuWork->listCursorRow][entry->row].count;
}

// .text:0x00062A38 size:0x2E0 mapped:0x806A1ACC
void records_updateRankingMaxPoints(TextScene *scene, MenuEntry *entry) {
    s32 value;
    s32 hundreds;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == 0) {
            ENTRY_RECORD(scene, entry)->frame = 0;
            showRecord(scene, entry);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            hundreds = (selectedRankingCount(entry) / 100) % 10;
            value = selectedRankingCount(entry);
            overrideUIPartTexture(scene, entry->handle, 3, 6, value % 10);
            overrideUIPartTexture(scene, entry->handle, 4, 6, (value / 10) % 10);
            overrideUIPartTexture(scene, entry->handle, 5, 6, hundreds);
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// A record only the Grand Prix tab has. The tab stays empty while it is locked.
static inline void updateGrandPrixTabRecord(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == RECORDS_RANKING_GRAND_PRIX && settings->_12 <= 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            if (menuWork->listCursorRow == RECORDS_RANKING_GRAND_PRIX) {
                ENTRY_RECORD(scene, entry)->frame = 0;
                showRecord(scene, entry);
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                hideRecord(scene, entry);
            }
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000627F4 size:0x244 mapped:0x806A1888
void records_updateRankingGradeLabel(TextScene *scene, MenuEntry *entry) {
    updateGrandPrixTabRecord(scene, entry);
}

// .text:0x000625B0 size:0x244 mapped:0x806A1644
void records_updateRankingGradeRoot(TextScene *scene, MenuEntry *entry) {
    updateGrandPrixTabRecord(scene, entry);
}

// .text:0x000623AC size:0x204 mapped:0x806A1440
void records_updateRankingGrade(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == RECORDS_RANKING_GRAND_PRIX && settings->_12 <= 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            if (menuWork->listCursorRow == RECORDS_RANKING_GRAND_PRIX) {
                ENTRY_RECORD(scene, entry)->frame = getGrandPrixRank(selectedScore(entry)) << 16;
                showRecord(scene, entry);
            } else {
                hideRecord(scene, entry);
            }
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_RANKING_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00062110 size:0x29C mapped:0x806A11A4
void records_updateMinigameLockedNotice(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == 5 && settings->_12 == 0) {
            ENTRY_RECORD(scene, entry)->frame = 0;
            showRecord(scene, entry);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else if (menuWork->listCursorRow == RECORDS_RANKING_GRAND_PRIX && settings->_12 <= 1) {
            ENTRY_RECORD(scene, entry)->frame = 0;
            showRecord(scene, entry);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->frame = 10 << 16;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00061F5C size:0x1B4 mapped:0x806A0FF0
void records_updateTrophyRoot(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061D90 size:0x1CC mapped:0x806A0E24
void records_updateTrophyLabel(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        overrideUIPartTexture(scene, entry->handle, 1, 0x5F, entry->row);
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061B6C size:0x224 mapped:0x806A0C00
void records_updateTrophyWon(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if (recordsTrophyWon[entry->row] == 1) {
            showRecord(scene, entry);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        if (recordsTrophyWon[entry->row] == 1) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
            entry->state = ENTRY_STATE_HIDING;
        } else {
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061948 size:0x224 mapped:0x806A09DC
void records_updateTrophyNotWon(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if (recordsTrophyWon[entry->row] == 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            showRecord(scene, entry);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        if (recordsTrophyWon[entry->row] == 1) {
            entry->state = ENTRY_STATE_HIDDEN;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
            entry->state = ENTRY_STATE_HIDING;
        }
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061794 size:0x1B4 mapped:0x806A0828
void records_updateSuperstarGridRoot(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (ENTRY_RECORD(scene, entry)->frame >> 16 == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061644 size:0x150 mapped:0x806A06D8
void records_updateSuperstarGridCell(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x00061468 size:0x1DC mapped:0x806A04FC
void records_updateSuperstarGridPortrait(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        overrideUIPartTexture(scene, entry->handle, 1, 0x43, entry->index);
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[entry->index]] == 1) {
            ENTRY_RECORD(scene, entry)->frame = 0;
        } else {
            ENTRY_RECORD(scene, entry)->frame = 0x10000;
        }
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x000612A8 size:0x1C0 mapped:0x806A033C
void records_updateSuperstarGridStar(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[entry->index]] == 1) {
            showRecord(scene, entry);
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x00061104 size:0x1A4 mapped:0x806A0198
void records_updateSuperstarGridNotSuperstarPlate(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[entry->index]] == 1) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = RECORDS_HIDE_DELAY_FRAMES;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x00060F7C size:0x188 mapped:0x806A0010
void records_updateGrandPrixPanel(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0xA;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

#define NUMBER_BLANK_FRAME 10

// Makes the record visible from its first frame and leaves it in the shown state.
static inline void showFromFirstFrame(TextScene *scene, MenuEntry *entry) {
    ENTRY_RECORD(scene, entry)->frame = 0;
    showRecord(scene, entry);
    ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
    entry->state = ENTRY_STATE_SHOWN;
}

static inline void hideAndIdle(TextScene *scene, MenuEntry *entry) {
    hideRecord(scene, entry);
    entry->state = ENTRY_STATE_IDLE;
}

static inline void startCountdown(MenuEntry *entry) {
    entry->timer = 10;
    entry->state = ENTRY_STATE_HIDING;
}

static inline void tickCountdown(TextScene *scene, MenuEntry *entry) {
    s16 remaining = entry->timer;
    entry->timer = remaining - 1;
    if (remaining <= 0) {
        hideRecord(scene, entry);
    }
}

// Digit icons: part 1 is the ones digit. The "blanked" forms show NUMBER_BLANK_FRAME for the
// leading digits above the magnitude of `value`; the plain forms always draw every digit.
static inline void drawBlanked3(TextScene *scene, MenuEntry *entry, s32 value, u32 element) {
    s32 tens;
    s32 hundreds;
    s32 ones;

    hundreds = (value / 100) % 10;
    tens = (value / 10) % 10;
    ones = value % 10;

    if (value < 100) {
        hundreds = NUMBER_BLANK_FRAME;
    }
    if (value < 10) {
        tens = NUMBER_BLANK_FRAME;
    }
    overrideUIPartTexture(scene, entry->handle, 1, element, ones);
    overrideUIPartTexture(scene, entry->handle, 2, element, tens);
    overrideUIPartTexture(scene, entry->handle, 3, element, hundreds);
}

static inline void drawBlanked4(TextScene *scene, MenuEntry *entry, s32 value, u32 element) {
    s32 tens;
    s32 hundreds;
    s32 thousands;
    s32 ones;

    thousands = (value / 1000) % 10;
    hundreds = (value / 100) % 10;
    tens = (value / 10) % 10;
    ones = value % 10;

    if (value < 1000) {
        thousands = NUMBER_BLANK_FRAME;
    }
    if (value < 100) {
        hundreds = NUMBER_BLANK_FRAME;
    }
    if (value < 10) {
        tens = NUMBER_BLANK_FRAME;
    }
    overrideUIPartTexture(scene, entry->handle, 1, element, ones);
    overrideUIPartTexture(scene, entry->handle, 2, element, tens);
    overrideUIPartTexture(scene, entry->handle, 3, element, hundreds);
    overrideUIPartTexture(scene, entry->handle, 4, element, thousands);
}

// .text:0x00060DF4 size:0x188 mapped:0x8069FE88
void records_updateGrandPrixPortraitRoot(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060C78 size:0x17C mapped:0x8069FD0C
void records_updateGrandPrixPortrait(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->frame = (u32)menuWork->grandPrixRecord.charID << 16;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060AF0 size:0x188 mapped:0x8069FB84
void records_updateGrandPrixGradeLabel(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060968 size:0x188 mapped:0x8069F9FC
void fn_2_60968(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x000607DC size:0x18C mapped:0x8069F870
void records_updateGrandPrixGrade(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s16 value = sumGrandPrixPoints(menuWork->grandPrixScores);
        ENTRY_RECORD(scene, entry)->frame = getGrandPrixRank(value) << 16;
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    }
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0006051C size:0x2C0 mapped:0x8069F5B0
void records_updateGrandPrixTotalScore(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        drawBlanked4(scene, entry, (s16)sumGrandPrixPoints(menuWork->grandPrixScores), 0x74);
        showFromFirstFrame(scene, entry);
        break;
    }
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060394 size:0x188 mapped:0x8069F428
void records_updateGrandPrixTotalLabel(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0006020C size:0x188 mapped:0x8069F2A0
void records_updateGrandPrixContentRoot(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060084 size:0x188 mapped:0x8069F118
void records_updateGrandPrixRow(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005FDC4 size:0x2C0 mapped:0x8069EE58
void records_updateGrandPrixRowScore(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s16 unitIndex = entry->row;
        s32 value;

        /* The original leaves value unset for any other unitIndex. */
        if (unitIndex >= 0 && unitIndex <= 5) {
            value = menuWork->grandPrixScores[unitIndex];
        } else if (unitIndex == 6) {
            value = menuWork->grandPrixScores[6];
        } else if (unitIndex == 7) {
            value = menuWork->grandPrixScores[7];
        }
        drawBlanked3(scene, entry, value, 0x74);
        showFromFirstFrame(scene, entry);
        break;
    }
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005F458 size:0x96C mapped:0x8069E4EC
void records_updateGrandPrixMinigameResult(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s16 unitIndex = entry->row;
        if (unitIndex >= 0 && unitIndex <= 5) {
            s32 value = menuWork->grandPrixRecord.minigameScores[unitIndex];
            switch (unitIndex) {
            case 0:
                ENTRY_RECORD(scene, entry)->elementIndex = 0x75;
                drawBlanked4(scene, entry, value, 6);
                break;
            case 1:
                if (value < 10) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x79;
                } else if (value < 100) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x78;
                } else if (value < 1000) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x77;
                } else if (value < 10000) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x76;
                }
                overrideUIPartTexture(scene, entry->handle, 1, 6, value % 10);
                overrideUIPartTexture(scene, entry->handle, 2, 6, (value / 10) % 10);
                overrideUIPartTexture(scene, entry->handle, 3, 6, (value / 100) % 10);
                overrideUIPartTexture(scene, entry->handle, 4, 6, (value / 1000) % 10);
                break;
            case 2:
                if (value < 10) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x7D;
                } else if (value < 100) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x7C;
                }
                overrideUIPartTexture(scene, entry->handle, 1, 6, value % 10);
                overrideUIPartTexture(scene, entry->handle, 2, 6, (value / 10) % 10);
                break;
            case 3:
                ENTRY_RECORD(scene, entry)->elementIndex = 0x7B;
                drawBlanked3(scene, entry, value, 6);
                break;
            case 4:
                ENTRY_RECORD(scene, entry)->elementIndex = 0x7A;
                drawBlanked4(scene, entry, value, 6);
                break;
            case 5:
                if (value < 10) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x80;
                } else if (value < 100) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x7F;
                } else if (value < 1000) {
                    ENTRY_RECORD(scene, entry)->elementIndex = 0x7E;
                }
                overrideUIPartTexture(scene, entry->handle, 1, 6, value % 10);
                overrideUIPartTexture(scene, entry->handle, 2, 6, (value / 10) % 10);
                overrideUIPartTexture(scene, entry->handle, 3, 6, (value / 100) % 10);
                break;
            }
        }
        showFromFirstFrame(scene, entry);
        break;
    }
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005F2A8 size:0x1B0 mapped:0x8069E33C
void records_updateGrandPrixPlace(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        overrideUIPartTexture(scene, entry->handle, 1, 0x71, menuWork->grandPrixRecord.place);
        showFromFirstFrame(scene, entry);
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005F08C size:0x21C mapped:0x8069E120
void records_updateGrandPrixPoints(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s32 value = menuWork->grandPrixRecord.points;
        overrideUIPartTexture(scene, entry->handle, 1, 6, value % 10);
        overrideUIPartTexture(scene, entry->handle, 2, 6, (value / 10) % 10);
        showFromFirstFrame(scene, entry);
        break;
    }
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWING:
    case ENTRY_STATE_SHOWING_END:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005EEBC size:0x1D0 mapped:0x8069DF50
void records_updateGrandPrixRoot(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        showRecord(scene, entry);
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 10) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x0005EE34 size:0x88 mapped:0x8069DEC8
void records_close(void) {
    menuWork->slotTaskExit = TRUE;
    menuWork->mapTaskExit = TRUE;
    resetGameStadiumStateOnExit();
    freeUIContainer(10);
    if (screenTextArray.textBanks[TEXT_BANK_RECORDS] != NULL) {
        freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
        screenTextArray.textBanks[TEXT_BANK_RECORDS] = NULL;
    }
    menuControlPtr->_34 = 0;
}

enum {
    RECORDS_LOAD_START = 0,
    RECORDS_LOAD_WAIT_TEXT = 1,
    RECORDS_LOAD_LOAD_TEXTURES = 2,
    RECORDS_LOAD_END = 3,
};

// .text:0x0005ED3C size:0xF8 mapped:0x8069DDD0
void records_loadTextTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 phase = ((MenuTableTask *)item)->phase;

    switch (phase) {
    case RECORDS_LOAD_START:
        screenTextArray.textBanks[TEXT_BANK_RECORDS] = ARAMTransfer(recordsScreenTextFileDescriptor, 0, 1, 0);
        ((MenuTableTask *)item)->phase = RECORDS_LOAD_WAIT_TEXT;
        break;
    case RECORDS_LOAD_WAIT_TEXT:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
            ((MenuTableTask *)item)->phase = RECORDS_LOAD_LOAD_TEXTURES;
        }
        break;
    case RECORDS_LOAD_LOAD_TEXTURES:
        if (loadUIContainer(menuBarsFileDescriptorRecordsScreen, 10) != 0) {
            ((MenuTableTask *)item)->phase = RECORDS_LOAD_END;
        }
        break;
    case RECORDS_LOAD_END:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ((MenuTableTask *)item)->phase = RECORDS_LOAD_START;
        break;
    }
}

// .text:0x0005EB78 size:0x1C4 mapped:0x8069DC0C
void records_refreshTrophies(void) {
    u8 flags[RECORDS_TROPHY_COUNT];
    s32 i;
    s32 j;

    trophyModelLayout = 0;
    for (i = 0; i < RECORDS_TROPHY_COUNT; i++) {
        flags[i] = FALSE;
    }
    // Bowser (CHALLENGE_CAPTAIN_BOWSER) is not counted for the trophies.
    for (i = 0; i < RECORDS_TROPHY_COUNT; i++) {
        for (j = 0; j < CHALLENGE_CAPTAIN_BOWSER; j++) {
            if (superstarFlagsPtr->challengeCleared[j][i] != 0) {
                flags[i] = TRUE;
            }
        }
    }
    for (i = 0; i < RECORDS_TROPHY_COUNT; i++) {
        recordsTrophyWon[i] = flags[i];
    }

    if (menuWork->showSampleRecords == TRUE) {
        savedRecords->rankings.toyField[0].score = 9999;
        savedRecords->rankings.toyField[1].score = 123;
        savedRecords->rankings.toyField[2].score = 45;
        savedRecords->rankings.toyField[3].score = 6;
        savedRecords->rankings.toyField[4].score = 0;
        savedRecords->rankings.toyField[0].charID = CHAR_ID_MARIO;
        savedRecords->rankings.toyField[1].charID = CHAR_ID_LUIGI;
        savedRecords->rankings.toyField[2].charID = CHAR_ID_DK;
        savedRecords->rankings.toyField[3].charID = CHAR_ID_DIDDY;
        savedRecords->rankings.toyField[4].charID = CHAR_ID_PEACH;
        savedRecords->rankings.minigames[0][0].score = 9876;
        savedRecords->rankings.minigames[0][1].score = 543;
        savedRecords->rankings.minigames[0][2].score = 21;
        savedRecords->rankings.minigames[0][3].score = 1;
        savedRecords->rankings.minigames[0][4].score = 0;
        savedRecords->rankings.minigames[0][0].charID = CHAR_ID_MARIO;
        savedRecords->rankings.minigames[0][1].charID = CHAR_ID_LUIGI;
        savedRecords->rankings.minigames[0][2].charID = CHAR_ID_DK;
        savedRecords->rankings.minigames[0][3].charID = CHAR_ID_DIDDY;
        savedRecords->rankings.minigames[0][4].charID = CHAR_ID_PEACH;
    }
}

// .text:0x0005E84C size:0x32C mapped:0x8069D8E0
void records_copyRankings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < RECORDS_RANKING_TABS; i++) {
        if (i == RECORDS_RANKING_GRAND_PRIX) {
            for (j = 0; j < RECORDS_RANKING_ROWS; j++) {
                copyGrandPrixRanking(i, j);
            }
        } else {
            for (j = 0; j < RECORDS_RANKING_ROWS; j++) {
                copyMinigameRanking(i, j);
            }
        }
    }
    copyToyFieldRanking();
}

#define RECORD_PAD (g_PadInput[menuWork->activePort])

#define SET_MENU(id)                                  \
    menuNumber.screen = (id);                             \
    menuNumber.prevLabel = menuNumber.label;                    \
    menuNumber.label = menuHeaderScreens[(id)].label

static inline void updateRecordGridCursor(void) {
    E(u16, INPUT_BUTTON) buttons = RECORD_PAD.rep;

    if (buttons & INPUT_BUTTON_LEFT) {
        menuWork->gridColumn--;
        if (menuWork->gridColumn == 0 &&
            (menuWork->gridRow == 0 || menuWork->gridRow == RECORDS_GRID_ROWS - 1)) {
            menuWork->gridColumn = 4;
        } else if (menuWork->gridColumn < 0) {
            menuWork->gridColumn = RECORDS_GRID_COLUMNS - 1;
        }
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
    } else if (buttons & INPUT_BUTTON_RIGHT) {
        menuWork->gridColumn++;
        if (menuWork->gridColumn == RECORDS_GRID_COLUMNS - 1 &&
            (menuWork->gridRow == 0 || menuWork->gridRow == RECORDS_GRID_ROWS - 1)) {
            menuWork->gridColumn = 1;
        } else if (menuWork->gridColumn > RECORDS_GRID_COLUMNS - 1) {
            menuWork->gridColumn = 0;
        }
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
    }
    buttons = RECORD_PAD.rep;
    if (buttons & INPUT_BUTTON_UP) {
        menuWork->gridRow--;
        if (menuWork->gridRow == 0 &&
            (menuWork->gridColumn == 0 || menuWork->gridColumn == RECORDS_GRID_COLUMNS - 1)) {
            menuWork->gridRow = 4;
        } else if (menuWork->gridRow < 0) {
            menuWork->gridRow = RECORDS_GRID_ROWS - 1;
        }
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
    } else if (buttons & INPUT_BUTTON_DOWN) {
        menuWork->gridRow++;
        if (menuWork->gridRow == RECORDS_GRID_ROWS - 1 &&
            (menuWork->gridColumn == 0 || menuWork->gridColumn == RECORDS_GRID_COLUMNS - 1)) {
            menuWork->gridRow = 1;
        } else if (menuWork->gridRow > RECORDS_GRID_ROWS - 1) {
            menuWork->gridRow = 0;
        }
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
    }
    menuWork->gridCharacter =
        recordsGridToRecordsCharacter[menuWork->gridColumn + menuWork->gridRow * RECORDS_GRID_COLUMNS];
}

static inline void copySelectedRecord(void) {
    s32 index = menuWork->gridCharacter;
    s32 i;

    for (i = 0; i < RECORDS_GRAND_PRIX_MINIGAMES; i++) {
        menuWork->grandPrixRecord.minigameScores[i] = savedRecords->grandPrixBest[index].minigameScores[i];
        menuWork->grandPrixRecord.minigameOrder[i] = savedRecords->grandPrixBest[index].minigameOrder[i];
    }
    menuWork->grandPrixRecord.points = savedRecords->grandPrixBest[index].points;
    menuWork->grandPrixRecord.charID = savedRecords->grandPrixBest[index].charID;
    menuWork->grandPrixRecord.place = savedRecords->grandPrixBest[index].place;

    calcGrandPrixPoints(menuWork->grandPrixScores, &menuWork->grandPrixRecord);
    memcpy(&menuWork->originalGrandPrixRecord, &menuWork->grandPrixRecord, sizeof(GrandPrixRecord));
    memcpy(menuWork->originalGrandPrixScores, menuWork->grandPrixScores, sizeof(menuWork->grandPrixScores));

    menuWork->grandPrixRecord.minigameScores[0] = menuWork->originalGrandPrixRecord.minigameScores[0];
    menuWork->grandPrixRecord.minigameScores[1] = menuWork->originalGrandPrixRecord.minigameScores[1];
    menuWork->grandPrixRecord.minigameScores[2] = menuWork->originalGrandPrixRecord.minigameScores[3];
    menuWork->grandPrixRecord.minigameScores[3] = menuWork->originalGrandPrixRecord.minigameScores[4];
    menuWork->grandPrixRecord.minigameScores[4] = menuWork->originalGrandPrixRecord.minigameScores[2];
    menuWork->grandPrixRecord.minigameScores[5] = menuWork->originalGrandPrixRecord.minigameScores[5];
    menuWork->grandPrixScores[0] = menuWork->originalGrandPrixScores[0];
    menuWork->grandPrixScores[1] = menuWork->originalGrandPrixScores[1];
    menuWork->grandPrixScores[2] = menuWork->originalGrandPrixScores[3];
    menuWork->grandPrixScores[3] = menuWork->originalGrandPrixScores[4];
    menuWork->grandPrixScores[4] = menuWork->originalGrandPrixScores[2];
    menuWork->grandPrixScores[5] = menuWork->originalGrandPrixScores[5];
}

static inline void loadRankings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < RECORDS_RANKING_TABS; i++) {
        if (i == RECORDS_RANKING_GRAND_PRIX) {
            for (j = 0; j < RECORDS_RANKING_ROWS; j++) {
                copyGrandPrixRanking(i, j);
            }
        } else {
            for (j = 0; j < RECORDS_RANKING_ROWS; j++) {
                copyMinigameRanking(i, j);
            }
        }
    }
    copyToyFieldRanking();
}

// .text:0x0005E104 size:0x748 mapped:0x8069D198
void recordsScreen(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    MenuTableTask *task;
    s32 i;
    Static_MSSB_Data *stats = &Static_Stats_Tables;

    menuWork = &menuWorkBuffer;
    challengeState = &g_Challenge;
    superstarFlagsPtr = (UnlockFlags *)superstarUnlocked;
    savedRecords = (SavedRecords *)g_MinigameRecords;
    menuControlPtr = &g_MenuControl;
    largeMenuTable = &menuWorkBuffer.large;
    smallMenuTable = &menuWorkBuffer.small;
    hugeAnimStructPtr = &hugeAnimStruct;
    mapObjectAnimsPtr = &mapObjectAnims;

    switch (menuControlVariables->currentState) {
    case RECORDS_SCREEN_RESET:
        resetGameStadiumStateOnExit();
        memset(&menuWorkBuffer, 0, sizeof(menuWorkBuffer));
        menuTables_reset();
        menuControlVariables->currentState = RECORDS_SCREEN_LOAD;
        records_refreshTrophies();
        loadRankings();
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        menuWork->activePort = stats->playerNumberByPort[0];
        setTextSkipPorts(0, -1, -1, -1);
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_SCREEN_LOAD:
        task = (MenuTableTask *)insertSceneTask(records_loadTextTask, 2);
        task->phase = 0;
        item->state = 0;
        menuControlVariables->currentState = RECORDS_SCREEN_WAIT_LOAD;
        break;

    case RECORDS_SCREEN_WAIT_LOAD:
        if (item->state == 1) {
            menuControlVariables->currentState = RECORDS_SCREEN_START;
        }
        break;

    case RECORDS_SCREEN_START:
        largeMenuTable->closeRequested = FALSE;
        menuNumber.screen = MENU_HEADER_RECORDS;
        insertSceneTask(initMenuHeaderScene, 0);
        task = (MenuTableTask *)insertSceneTask(records_updateUITask, 0);
        task->state = 0;
        task->_1E = 0;
        largeMenuTable_addEntries(recordsLayout, RECORDS_LAYOUT_ROWS);
        largeMenuTable->flags[MENU_REQUEST_INIT][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_INIT][RECORDS_GROUP_MENU] = TRUE;
        mapActors_reset();
        insertSceneTask(mapActors_updateTask, 2);
        {
            f32 zero = 0.0f;
            Vec origin;
            origin.z = zero;
            origin.y = zero;
            origin.x = zero;
            mapActor_placeFacingCenter(0, &origin, 0.0f);
        }
        mapActor_setState(0, 0);
        mapObjects_reset();
        insertSceneTask(mapObjects_updateTask, 2);
        for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
            mapObject_placeCup(i);
            mapObject_setState(i, 0);
        }
        insertSceneTask(records_menuTask, 2);
        item->state = 0;
        menuWork->page = RECORDS_PAGE_TROPHIES;
        menuWork->_197732 = 0;
        menuControlVariables->currentState = RECORDS_SCREEN_STARTED;
        break;

    case RECORDS_SCREEN_STARTED:
        menuControlVariables->currentState = RECORDS_SCREEN_FADE_IN;
        break;

    case RECORDS_SCREEN_FADE_IN:
        changeScene(SCENE_TRANSITION_FADE_IN, MENU_SCENE_DURATION);
        menuControlVariables->currentState = RECORDS_SCREEN_WAIT_FADE_IN;
        break;

    case RECORDS_SCREEN_WAIT_FADE_IN:
        if (sceneTransition.done != 0) {
            menuControlVariables->currentState = RECORDS_SCREEN_RUN;
        }
        break;

    case RECORDS_SCREEN_RUN:
        if (item->state == 1) {
            menuNumber.closeRequest = 1;
            largeMenuTable->closeRequested = TRUE;
            smallMenuTable->closeRequested = TRUE;
            menuControlVariables->currentState = RECORDS_SCREEN_EXIT;
        }
        break;

    case RECORDS_SCREEN_EXIT:
        menuWork->slotTaskExit = TRUE;
        menuWork->mapTaskExit = TRUE;
        resetGameStadiumStateOnExit();
        freeUIContainer(10);
        if (screenTextArray.textBanks[TEXT_BANK_RECORDS] != NULL) {
            freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
            screenTextArray.textBanks[TEXT_BANK_RECORDS] = NULL;
        }
        menuControlPtr->_34 = 0;
        menuControlVariables->currentState = RECORDS_SCREEN_RESET;
        changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;
    }
}

// .text:0x0005DC5C size:0x4A8 mapped:0x8069CCF0
void records_menuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (menuControlPtr->sceneState) {
    case RECORDS_MENU_SET_HEADER:
        SET_MENU(MENU_HEADER_RECORDS);
        menuControlPtr->sceneState = RECORDS_MENU_SHOW;
        break;

    case RECORDS_MENU_SHOW:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MENU_WAIT_SHOWN;
        break;

    case RECORDS_MENU_WAIT_SHOWN:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_MENU_SELECT;
        }
        break;

    case RECORDS_MENU_SELECT: {
        s16 cursor;

        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            cursor = menuWork->listFirstEntry;
            menuWork->listFirstEntry = (cursor + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            cursor = menuWork->listFirstEntry;
            menuWork->listFirstEntry = (cursor + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            menuControlPtr->sceneState = RECORDS_MENU_HIDE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_MENU_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    }

    case RECORDS_MENU_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MENU_OPEN_PAGE;
        break;

    case RECORDS_MENU_OPEN_PAGE:
        if (largeMenuTable->timer-- == 0) {
            largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_TITLE] = TRUE;
            switch (menuWork->listFirstEntry) {
            case RECORDS_OPTION_MVPS:
                menuWork->page = RECORDS_PAGE_MVPS;
                currentDrawingItem->func = records_mvpPageTask;
                break;
            case RECORDS_OPTION_TROPHIES:
                menuWork->page = RECORDS_PAGE_TROPHIES;
                currentDrawingItem->func = records_trophyPageTask;
                break;
            case RECORDS_OPTION_TOY_FIELD:
                menuWork->page = RECORDS_PAGE_TOY_FIELD;
                currentDrawingItem->func = records_toyFieldPageTask;
                break;
            case RECORDS_OPTION_MINIGAMES:
                menuWork->page = RECORDS_PAGE_MINIGAMES;
                currentDrawingItem->func = records_minigamePageTask;
                break;
            }
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;

    case RECORDS_MENU_LEAVE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MENU_WAIT_HIDDEN;
        break;

    case RECORDS_MENU_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
            menuControlPtr->sceneState = RECORDS_MENU_WAIT_FADE_OUT;
        }
        break;

    case RECORDS_MENU_WAIT_FADE_OUT:
        if (sceneTransition.covered != 0) {
            menuControlPtr->sceneState = RECORDS_MENU_END;
        }
        break;

    case RECORDS_MENU_END:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_MENU_OPEN_DEBUG_MENU: {
        MenuTableTask *task = (MenuTableTask *)insertSceneTask(records_debugMenuTask, 2);
        task->phase = 0;
        item->state = 0;
        menuControlPtr->sceneState = RECORDS_MENU_WAIT_DEBUG_MENU;
        break;
    }

    case RECORDS_MENU_WAIT_DEBUG_MENU:
        if (item->state == 1) {
            menuControlPtr->sceneState = RECORDS_MENU_SELECT;
        }
        break;
    }
}

// .text:0x0005D26C size:0x9F0 mapped:0x8069C300
void records_trophyPageTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    MenuTableTask *task;
    u16 count;
    s8 port;
    E(u16, INPUT_BUTTON) buttons;
    s32 i;

    switch (menuControlPtr->sceneState) {
    case RECORDS_TROPHIES_LOAD:
        resetGameStadiumStateOnExit();
        menuWork->cameraUnbounded = 2;
        menuWork->_197702 = 0;
        task = (MenuTableTask *)insertSceneTask(mapModels_loadCupsTask, 2);
        task->phase = 0;
        task->_16 = 0;
        item->state = 0;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_LOAD;
        break;

    case RECORDS_TROPHIES_WAIT_LOAD:
        if (item->state == 1) {
            menuCamera_setPreset(1);
            menuCamera_setFollowSlot(MENU_CAM_FOLLOW_NONE);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            menuControlPtr->sceneState = RECORDS_TROPHIES_LOADED;
        }
        break;

    case RECORDS_TROPHIES_LOADED:
        menuControlPtr->sceneState = RECORDS_TROPHIES_START;
        break;

    case RECORDS_TROPHIES_START:
        menuControlPtr->sceneState = RECORDS_TROPHIES_SHOW;
        break;

    case RECORDS_TROPHIES_SHOW:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_TROPHIES] = TRUE;
        SET_MENU(RECORDS_HEADER_TROPHIES);
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_SHOWN;
        break;

    case RECORDS_TROPHIES_RELOAD:
        menuWork->_197702 = 0;
        task = (MenuTableTask *)insertSceneTask(mapModels_loadCupsTask, 2);
        task->phase = 0;
        task->_16 = 0;
        item->state = 0;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_RELOAD;
        break;

    case RECORDS_TROPHIES_WAIT_RELOAD:
        if (item->state == 1) {
            menuCamera_setPreset(1);
            menuCamera_setFollowSlot(MENU_CAM_FOLLOW_NONE);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            menuControlPtr->sceneState = RECORDS_TROPHIES_SHOW_RELOADED;
        }
        break;

    case RECORDS_TROPHIES_SHOW_RELOADED:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_TROPHIES] = TRUE;
        SET_MENU(RECORDS_HEADER_TROPHIES);
        largeMenuTable->timer = 0x12;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_SHOWN;
        break;

    case RECORDS_TROPHIES_WAIT_SHOWN:
        if (largeMenuTable->timer == 0xE) {
            for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
                if (recordsTrophyWon[i] == 1) {
                    mapObject_placeCup(i);
                    mapObject_setState(i, 0xD);
                }
            }
        }
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_TROPHIES_VIEW;
        }
        break;

    case RECORDS_TROPHIES_VIEW:
        port = menuWork->activePort;
        buttons = g_PadInput[port].trg;
        if (buttons & INPUT_TRIGGER_L) {
            menuWork->page = RECORDS_PAGE_SUPERSTARS;
            menuControlPtr->sceneState = RECORDS_TROPHIES_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][RECORDS_GROUP_TITLE] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TROPHIES] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_TRIGGER_R) {
            menuWork->page = RECORDS_PAGE_SUPERSTARS;
            menuControlPtr->sceneState = RECORDS_TROPHIES_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][RECORDS_GROUP_TITLE] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TROPHIES] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = RECORDS_TROPHIES_OPEN_POPUP;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_TROPHIES_FLIP_PAGE:
        for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
            mapObject_setState(i, 0);
        }
        menuControlPtr->sceneState = RECORDS_TROPHIES_OPEN_SUPERSTARS;
        break;

    case RECORDS_TROPHIES_OPEN_SUPERSTARS:
        restoreMenuHeapMarks();
        currentDrawingItem->func = records_superstarPageTask;
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_SHOW_FLIPPED;
        break;

    case RECORDS_TROPHIES_OPEN_POPUP:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_POPUP;
        break;

    case RECORDS_TROPHIES_WAIT_POPUP:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_TROPHIES_SELECT_PAGE;
        }
        break;

    case RECORDS_TROPHIES_SELECT_PAGE:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == RECORDS_OPTION_TROPHIES) {
                menuControlPtr->sceneState = RECORDS_TROPHIES_CLOSE_POPUP;
            } else {
                menuControlPtr->sceneState = RECORDS_TROPHIES_HIDE;
            }
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_TROPHIES_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_TROPHIES_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TROPHIES] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
            mapObject_setState(i, 0);
        }
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_HIDDEN;
        break;

    case RECORDS_TROPHIES_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) {
            restoreMenuHeapMarks();
            menuControlPtr->sceneState = RECORDS_TROPHIES_OPEN_PAGE;
        }
        break;

    case RECORDS_TROPHIES_OPEN_PAGE:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][RECORDS_GROUP_TITLE] = TRUE;
        switch (menuWork->listFirstEntry) {
        case RECORDS_OPTION_MVPS:
            menuWork->page = RECORDS_PAGE_MVPS;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case RECORDS_OPTION_TOY_FIELD:
            menuWork->page = RECORDS_PAGE_TOY_FIELD;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case RECORDS_OPTION_MINIGAMES:
            menuWork->page = RECORDS_PAGE_MINIGAMES;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_TROPHIES_CLOSE_POPUP:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_POPUP_CLOSED;
        break;

    case RECORDS_TROPHIES_WAIT_POPUP_CLOSED:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_TROPHIES_VIEW;
        }
        break;

    case RECORDS_TROPHIES_LEAVE:
        changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
            mapObject_setState(i, 0);
        }
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TITLE] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TROPHIES] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TROPHIES_END;
        break;

    case RECORDS_TROPHIES_END:
        if (largeMenuTable->timer-- == 0) {
            restoreMenuHeapMarks();
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;

    case RECORDS_TROPHIES_OPEN_DEBUG_MENU:
        task = (MenuTableTask *)insertSceneTask(records_trophyDebugMenuTask, 2);
        task->phase = 0;
        item->state = 0;
        menuControlPtr->sceneState = RECORDS_TROPHIES_WAIT_DEBUG_MENU;
        break;

    case RECORDS_TROPHIES_WAIT_DEBUG_MENU:
        if (item->state == 1) {
            menuControlPtr->sceneState = RECORDS_TROPHIES_VIEW;
        }
        break;
    }

    if (hugeAnimStructPtr->drawMode == HUGE_ANIM_DRAW_OBJECTS) {
        mapObjects_updateModels();
        mapModels_drawObjects();
        updateMenuSceneCamera();
        updateMenuSceneActors();
    }
}

// .text:0x0005CB5C size:0x710 mapped:0x8069BBF0
void records_superstarPageTask(void) {
    s8 port;
    E(u16, INPUT_BUTTON) buttons;

    switch (menuControlPtr->sceneState) {
    case RECORDS_SUPERSTARS_SHOW:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_SUPERSTARS] = TRUE;
        SET_MENU(RECORDS_HEADER_SUPERSTARS);
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_START;
        break;

    case RECORDS_SUPERSTARS_SHOW_FLIPPED:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_SUPERSTARS] = TRUE;
        SET_MENU(RECORDS_HEADER_SUPERSTARS);
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_START;
        break;

    case RECORDS_SUPERSTARS_START:
        menuWork->_197702 = 0;
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_VIEW;
        break;

    case RECORDS_SUPERSTARS_VIEW:
        port = menuWork->activePort;
        buttons = g_PadInput[port].trg;
        if (buttons & INPUT_TRIGGER_L) {
            menuWork->page = RECORDS_PAGE_TROPHIES;
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_SUPERSTARS] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][RECORDS_GROUP_TITLE] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_TRIGGER_R) {
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_SUPERSTARS] = TRUE;
            menuWork->page = RECORDS_PAGE_TROPHIES;
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][RECORDS_GROUP_TITLE] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_OPEN_POPUP;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_SUPERSTARS_WAIT_SHOWN:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_VIEW;
        }
        break;

    case RECORDS_SUPERSTARS_FLIP_PAGE:
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_OPEN_TROPHIES;
        break;

    case RECORDS_SUPERSTARS_OPEN_TROPHIES:
        currentDrawingItem->func = records_trophyPageTask;
        menuControlPtr->sceneState = RECORDS_TROPHIES_RELOAD;
        break;

    case RECORDS_SUPERSTARS_OPEN_POPUP:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_SUPERSTARS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_WAIT_POPUP;
        break;

    case RECORDS_SUPERSTARS_WAIT_POPUP:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_SELECT_PAGE;
        }
        break;

    case RECORDS_SUPERSTARS_SELECT_PAGE:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == RECORDS_OPTION_TROPHIES) {
                menuControlPtr->sceneState = RECORDS_SUPERSTARS_CLOSE_POPUP;
            } else {
                menuControlPtr->sceneState = RECORDS_SUPERSTARS_HIDE;
            }
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_SUPERSTARS_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_SUPERSTARS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_SUPERSTARS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_WAIT_HIDDEN;
        break;

    case RECORDS_SUPERSTARS_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_OPEN_PAGE;
        }
        break;

    case RECORDS_SUPERSTARS_OPEN_PAGE:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][RECORDS_GROUP_TITLE] = TRUE;
        switch (menuWork->listFirstEntry) {
        case RECORDS_OPTION_MVPS:
            menuWork->page = RECORDS_PAGE_MVPS;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case RECORDS_OPTION_TOY_FIELD:
            menuWork->page = RECORDS_PAGE_TOY_FIELD;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case RECORDS_OPTION_MINIGAMES:
            menuWork->page = RECORDS_PAGE_MINIGAMES;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_SUPERSTARS_CLOSE_POPUP:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_WAIT_POPUP_CLOSED;
        break;

    case RECORDS_SUPERSTARS_WAIT_POPUP_CLOSED:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_SUPERSTARS_VIEW;
        }
        break;

    case RECORDS_SUPERSTARS_LEAVE:
        changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_SUPERSTARS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TITLE] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_SUPERSTARS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_SUPERSTARS_END;
        break;

    case RECORDS_SUPERSTARS_END:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;
    }
}

// .text:0x0005C5B8 size:0x5A4 mapped:0x8069B64C
void records_toyFieldPageTask(void) {

    switch (menuControlPtr->sceneState) {
    case RECORDS_TOY_FIELD_SHOW:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_TOY_FIELD] = TRUE;
        SET_MENU(RECORDS_HEADER_TOY_FIELD);
        menuControlPtr->sceneState = RECORDS_TOY_FIELD_START;
        break;

    case RECORDS_TOY_FIELD_START:
        menuWork->listCursorRow = 0;
        menuControlPtr->sceneState = RECORDS_TOY_FIELD_VIEW;
        break;

    case RECORDS_TOY_FIELD_VIEW:
        if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = RECORDS_TOY_FIELD_OPEN_POPUP;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_TOY_FIELD_OPEN_POPUP:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TOY_FIELD_WAIT_POPUP;
        break;

    case RECORDS_TOY_FIELD_WAIT_POPUP:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_TOY_FIELD_SELECT_PAGE;
        }
        break;

    case RECORDS_TOY_FIELD_SELECT_PAGE:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == RECORDS_OPTION_TOY_FIELD) {
                menuControlPtr->sceneState = RECORDS_TOY_FIELD_CLOSE_POPUP;
            } else {
                menuControlPtr->sceneState = RECORDS_TOY_FIELD_HIDE;
            }
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_TOY_FIELD_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_TOY_FIELD_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TOY_FIELD] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TOY_FIELD_WAIT_HIDDEN;
        break;

    case RECORDS_TOY_FIELD_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_TOY_FIELD_OPEN_PAGE;
        }
        break;

    case RECORDS_TOY_FIELD_OPEN_PAGE:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][RECORDS_GROUP_TITLE] = TRUE;
        switch (menuWork->listFirstEntry) {
        case RECORDS_OPTION_MVPS:
            menuWork->page = RECORDS_PAGE_MVPS;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case RECORDS_OPTION_TROPHIES:
            menuWork->page = RECORDS_PAGE_TROPHIES;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case RECORDS_OPTION_TOY_FIELD:
            menuWork->page = RECORDS_PAGE_TOY_FIELD;
            menuControlPtr->sceneState = RECORDS_TOY_FIELD_CLOSE_POPUP;
            break;
        case RECORDS_OPTION_MINIGAMES:
            menuWork->page = RECORDS_PAGE_MINIGAMES;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_TOY_FIELD_CLOSE_POPUP:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TOY_FIELD_WAIT_POPUP_CLOSED;
        break;

    case RECORDS_TOY_FIELD_WAIT_POPUP_CLOSED:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_TOY_FIELD_VIEW;
        }
        break;

    case RECORDS_TOY_FIELD_LEAVE:
        changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TOY_FIELD] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TITLE] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_TOY_FIELD_END;
        break;

    case RECORDS_TOY_FIELD_END:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;
    }
}

// .text:0x0005B7DC size:0xDDC mapped:0x8069A870
void records_grandPrixMedalPageTask(void) {
    E(u16, INPUT_BUTTON) buttons;

    switch (menuControlPtr->sceneState) {
    case RECORDS_GRAND_PRIX_SHOW:
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_GRAND_PRIX] = TRUE;
        SET_MENU(RECORDS_HEADER_GRAND_PRIX);
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_START;
        break;
    case RECORDS_GRAND_PRIX_START:
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_VIEW;
        break;
    case RECORDS_GRAND_PRIX_VIEW:
        updateRecordGridCursor();
        buttons = RECORD_PAD.trg;
        if (buttons & INPUT_TRIGGER_L) {
            menuWork->page = RECORDS_PAGE_MINIGAMES;
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][RECORDS_GROUP_TITLE] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_GRAND_PRIX] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_TRIGGER_R) {
            menuWork->page = RECORDS_PAGE_MINIGAMES;
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][RECORDS_GROUP_TITLE] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_GRAND_PRIX] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_A) {
            if ((s32)savedRecords->grandPrixBest[menuWork->gridCharacter].points > 0) {
                largeMenuTable->timer = 10;
                largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_GRAND_PRIX_WINDOW] = TRUE;
                copySelectedRecord();
                menuControlPtr->sceneState = RECORDS_GRAND_PRIX_WAIT_WINDOW;
                sndFXStartEx(MENU_SFX_OPEN, menuFxVolumes[8], SOUND_PAN_CENTER, 0);
            } else {
                sndFXStartEx(MENU_SFX_DENIED, menuFxVolumes[3], SOUND_PAN_CENTER, 0);
            }
        } else if (buttons & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_OPEN_POPUP;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    case RECORDS_GRAND_PRIX_FLIP_PAGE:
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_OPEN_MINIGAMES;
        largeMenuTable->timer = RECORDS_PAGE_FLIP_FRAMES;
        break;
    case RECORDS_GRAND_PRIX_OPEN_MINIGAMES:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->func = records_minigamePageTask;
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;
    case RECORDS_GRAND_PRIX_OPEN_POPUP:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_WAIT_POPUP;
        break;
    case RECORDS_GRAND_PRIX_WAIT_POPUP:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_GRAND_PRIX_SELECT_PAGE;
        break;
    case RECORDS_GRAND_PRIX_SELECT_PAGE:
        buttons = RECORD_PAD.rep;
        if (buttons & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }
        buttons = RECORD_PAD.trg;
        if (buttons & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == RECORDS_OPTION_MINIGAMES) {
                menuControlPtr->sceneState = RECORDS_GRAND_PRIX_CLOSE_POPUP;
            } else {
                menuControlPtr->sceneState = RECORDS_GRAND_PRIX_HIDE;
            }
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    case RECORDS_GRAND_PRIX_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_GRAND_PRIX] = TRUE;
        largeMenuTable->timer = RECORDS_PAGE_HIDE_FRAMES;
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_WAIT_HIDDEN;
        break;
    case RECORDS_GRAND_PRIX_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_GRAND_PRIX_OPEN_PAGE;
        break;
    case RECORDS_GRAND_PRIX_OPEN_PAGE:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][RECORDS_GROUP_TITLE] = TRUE;
        switch (menuWork->listFirstEntry) {
        case RECORDS_OPTION_MVPS:
            menuWork->page = RECORDS_PAGE_MVPS;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case RECORDS_OPTION_TROPHIES:
            menuWork->page = RECORDS_PAGE_TROPHIES;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case RECORDS_OPTION_TOY_FIELD:
            menuWork->page = RECORDS_PAGE_TOY_FIELD;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case RECORDS_OPTION_MINIGAMES:
            menuWork->page = RECORDS_PAGE_GRAND_PRIX;
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_CLOSE_POPUP;
            break;
        }
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;
    case RECORDS_GRAND_PRIX_CLOSE_POPUP:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_WAIT_POPUP_CLOSED;
        break;
    case RECORDS_GRAND_PRIX_WAIT_POPUP_CLOSED:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_GRAND_PRIX_VIEW;
        break;
    case RECORDS_GRAND_PRIX_WAIT_WINDOW:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_GRAND_PRIX_VIEW_WINDOW;
        break;
    case RECORDS_GRAND_PRIX_VIEW_WINDOW:
        buttons = RECORD_PAD.trg;
        if (buttons & INPUT_BUTTON_A) {
            largeMenuTable->timer = 4;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_GRAND_PRIX_WINDOW] = TRUE;
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_WAIT_WINDOW_CLOSED;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_B) {
            largeMenuTable->timer = 4;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_GRAND_PRIX_WINDOW] = TRUE;
            menuControlPtr->sceneState = RECORDS_GRAND_PRIX_WAIT_WINDOW_CLOSED;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    case RECORDS_GRAND_PRIX_WAIT_WINDOW_CLOSED:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_GRAND_PRIX_VIEW;
        break;
    case RECORDS_GRAND_PRIX_UNUSED:
        break;
    case RECORDS_GRAND_PRIX_LEAVE:
        changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_GRAND_PRIX] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TITLE] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_PAGE_LEAVE_FRAMES;
        menuControlPtr->sceneState = RECORDS_GRAND_PRIX_END;
        break;
    case RECORDS_GRAND_PRIX_END:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;
    }
}

// .text:0x0005AFB0 size:0x82C mapped:0x8069A044
void records_minigamePageTask(void) {

    switch (menuControlPtr->sceneState) {
    case RECORDS_MINIGAMES_SHOW:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_MINIGAMES] = TRUE;
        SET_MENU(RECORDS_HEADER_MINIGAMES);
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuWork->listCursorRow = 0;
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_MINIGAME_TABS] = TRUE;
        menuWork->listEntryCount = RECORDS_RANKING_TABS;
        menuControlPtr->sceneState = RECORDS_MINIGAMES_WAIT_SHOWN;
        break;

    case RECORDS_MINIGAMES_WAIT_SHOWN:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_MINIGAMES_VIEW;
        }
        break;

    case RECORDS_MINIGAMES_VIEW:
        if (RECORD_PAD.rep & INPUT_BUTTON_LEFT) {
            menuWork->listCursorRow =
                (-1 + menuWork->listEntryCount + menuWork->listCursorRow) % menuWork->listEntryCount;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][RECORDS_GROUP_MINIGAMES] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][RECORDS_GROUP_MINIGAME_TABS] = TRUE;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
            menuControlPtr->sceneState = RECORDS_MINIGAMES_TAB_CHANGED;
        } else if (RECORD_PAD.rep & INPUT_BUTTON_RIGHT) {
            menuWork->listCursorRow = (menuWork->listCursorRow + 1) % menuWork->listEntryCount;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][RECORDS_GROUP_MINIGAMES] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][RECORDS_GROUP_MINIGAME_TABS] = TRUE;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
            menuControlPtr->sceneState = RECORDS_MINIGAMES_TAB_CHANGED;
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_L) {
            menuWork->page = RECORDS_PAGE_GRAND_PRIX;
            menuControlPtr->sceneState = RECORDS_MINIGAMES_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][RECORDS_GROUP_TITLE] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_R) {
            menuWork->page = RECORDS_PAGE_GRAND_PRIX;
            menuControlPtr->sceneState = RECORDS_MINIGAMES_FLIP_PAGE;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][RECORDS_GROUP_TITLE] = TRUE;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = RECORDS_MINIGAMES_OPEN_POPUP;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_MINIGAMES_TAB_CHANGED:
        menuControlPtr->sceneState = RECORDS_MINIGAMES_WAIT_TAB;
        break;

    case RECORDS_MINIGAMES_WAIT_TAB:
        menuControlPtr->sceneState = RECORDS_MINIGAMES_VIEW;
        break;

    case RECORDS_MINIGAMES_FLIP_PAGE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MINIGAMES] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MINIGAME_TABS] = TRUE;
        menuControlPtr->sceneState = RECORDS_MINIGAMES_OPEN_GRAND_PRIX;
        break;

    case RECORDS_MINIGAMES_OPEN_GRAND_PRIX:
        currentDrawingItem->func = records_grandPrixMedalPageTask;
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_MINIGAMES_OPEN_POPUP:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MINIGAMES_WAIT_POPUP;
        break;

    case RECORDS_MINIGAMES_WAIT_POPUP:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_MINIGAMES_SELECT_PAGE;
        }
        break;

    case RECORDS_MINIGAMES_SELECT_PAGE:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == RECORDS_OPTION_MINIGAMES) {
                menuControlPtr->sceneState = RECORDS_MINIGAMES_CLOSE_POPUP;
            } else {
                menuControlPtr->sceneState = RECORDS_MINIGAMES_HIDE;
            }
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_MINIGAMES_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;

    case RECORDS_MINIGAMES_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MINIGAMES] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MINIGAME_TABS] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MINIGAMES_WAIT_HIDDEN;
        break;

    case RECORDS_MINIGAMES_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_MINIGAMES_OPEN_PAGE;
        }
        break;

    case RECORDS_MINIGAMES_OPEN_PAGE:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][RECORDS_GROUP_TITLE] = TRUE;
        switch (menuWork->listFirstEntry) {
        case RECORDS_OPTION_MVPS:
            menuWork->page = RECORDS_PAGE_MVPS;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case RECORDS_OPTION_TROPHIES:
            menuWork->page = RECORDS_PAGE_TROPHIES;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case RECORDS_OPTION_TOY_FIELD:
            menuWork->page = RECORDS_PAGE_TOY_FIELD;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case RECORDS_OPTION_MINIGAMES:
            menuWork->page = RECORDS_PAGE_GRAND_PRIX;
            menuControlPtr->sceneState = RECORDS_MINIGAMES_CLOSE_POPUP;
            break;
        }
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;

    case RECORDS_MINIGAMES_CLOSE_POPUP:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MINIGAMES_WAIT_POPUP_CLOSED;
        break;

    case RECORDS_MINIGAMES_WAIT_POPUP_CLOSED:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = RECORDS_MINIGAMES_VIEW;
        }
        break;

    case RECORDS_MINIGAMES_LEAVE:
        changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MINIGAMES] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MINIGAME_TABS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TITLE] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MINIGAMES_END;
        break;

    case RECORDS_MINIGAMES_END:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;
    }
}

// .text:0x0005AF24 size:0x8C mapped:0x80699FB8
void records_openUI(void) {
    MenuTableTask *task;

    menuNumber.screen = MENU_HEADER_RECORDS;
    insertSceneTask(initMenuHeaderScene, 0);
    task = (MenuTableTask *)insertSceneTask(records_updateUITask, 0);
    task->state = 0;
    task->_1E = 0;
    largeMenuTable_addEntries(recordsLayout, RECORDS_LAYOUT_ROWS);
    largeMenuTable->flags[MENU_REQUEST_INIT][RECORDS_GROUP_ALWAYS] = TRUE;
    largeMenuTable->flags[MENU_REQUEST_INIT][RECORDS_GROUP_MENU] = TRUE;
}

// .text:0x0005AE54 size:0xD0 mapped:0x80699EE8
void records_updateUITask(void) {
    MenuTableTask *item;

    switch ((item = (MenuTableTask *)currentDrawingItem)->state) {
    case 0:
        addSceneElements(item, recordsUIRecords);
        item->state = 1;
        item->_18 = 0;
        break;
    case 1:
        break;
    }
    largeMenuTable_updateEntries(item);
    largeMenuTable_clearFlags();
    if (largeMenuTable->closeRequested != FALSE) {
        largeMenuTable_hideEntries(item);
        detachSceneText(item);
        text_freeAllBlocks();
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->state = 0;
        item->_1E = 0;
        largeMenuTable->closeRequested = FALSE;
    }
}

// .text:0x0005A224 size:0xC30 mapped:0x806992B8
void records_mvpPageTask(void) {
    RecordCharacterFlags *status = &lbl_80354768;
    DrawingSceneStruct *item = currentDrawingItem;
    MenuTableTask *task;
    E(u16, INPUT_BUTTON) buttons;

    switch (menuControlPtr->sceneState) {
    case RECORDS_MVPS_SHOW:
        menuWork->cameraUnbounded = 2;
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_MVPS] = TRUE;
        SET_MENU(RECORDS_HEADER_MVPS);
        menuControlPtr->sceneState = RECORDS_MVPS_START;
        break;
    case RECORDS_MVPS_START:
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        menuCamera_setPreset(recordsCharacterCameraPresets[menuWork->gridCharacter] + 2);
        menuCamera_setFollowSlot(MENU_CAM_FOLLOW_NONE);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_snapToPreset();
        menuControlPtr->sceneState = RECORDS_MVPS_VIEW;
        break;
    case RECORDS_MVPS_VIEW:
        updateRecordGridCursor();
        buttons = RECORD_PAD.trg;
        if (buttons & INPUT_BUTTON_A) {
            if (status->wasMvp[recordsCharacterToCharID[menuWork->gridCharacter]] != 0) {
                largeMenuTable->timer = RECORDS_WAIT_FRAMES;
                sndFXStartEx(MENU_SFX_OPEN, menuFxVolumes[8], SOUND_PAN_CENTER, 0);
                menuControlPtr->sceneState = RECORDS_MVPS_OPEN_PROFILE;
            } else {
                sndFXStartEx(MENU_SFX_DENIED, menuFxVolumes[3], SOUND_PAN_CENTER, 0);
            }
        } else if (buttons & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = RECORDS_MVPS_OPEN_POPUP;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    case RECORDS_MVPS_OPEN_POPUP:
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MVPS_WAIT_POPUP;
        break;
    case RECORDS_MVPS_WAIT_POPUP:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_MVPS_SELECT_PAGE;
        break;
    case RECORDS_MVPS_SELECT_PAGE:
        buttons = RECORD_PAD.rep;
        if (buttons & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + RECORDS_OPTION_COUNT - 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % RECORDS_OPTION_COUNT;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        }
        buttons = RECORD_PAD.trg;
        if (buttons & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == RECORDS_OPTION_MVPS) {
                menuControlPtr->sceneState = RECORDS_MVPS_CLOSE_POPUP;
            } else {
                menuControlPtr->sceneState = RECORDS_MVPS_HIDE;
            }
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = RECORDS_MVPS_LEAVE;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    case RECORDS_MVPS_HIDE:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MVPS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_PAGE_HIDE_FRAMES;
        menuControlPtr->sceneState = RECORDS_MVPS_WAIT_HIDDEN;
        break;
    case RECORDS_MVPS_WAIT_HIDDEN:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_MVPS_OPEN_PAGE;
        break;
    case RECORDS_MVPS_OPEN_PAGE:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][RECORDS_GROUP_TITLE] = TRUE;
        switch (menuWork->listFirstEntry) {
        case RECORDS_OPTION_MVPS:
            menuWork->page = RECORDS_PAGE_MVPS;
            menuControlPtr->sceneState = RECORDS_MVPS_CLOSE_POPUP;
            break;
        case RECORDS_OPTION_TROPHIES:
            menuWork->page = RECORDS_PAGE_TROPHIES;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case RECORDS_OPTION_TOY_FIELD:
            menuWork->page = RECORDS_PAGE_TOY_FIELD;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case RECORDS_OPTION_MINIGAMES:
            menuWork->page = RECORDS_PAGE_MINIGAMES;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        break;
    case RECORDS_MVPS_CLOSE_POPUP:
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->timer = RECORDS_WAIT_FRAMES;
        menuControlPtr->sceneState = RECORDS_MVPS_WAIT_POPUP_CLOSED;
        break;
    case RECORDS_MVPS_WAIT_POPUP_CLOSED:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_MVPS_VIEW;
        break;
    case RECORDS_MVPS_OPEN_PROFILE:
        menuControlPtr->sceneState = RECORDS_MVPS_LOAD_MODEL;
        break;
    case RECORDS_MVPS_LOAD_MODEL:
        menuWork->actorCount = 1;
        task = (MenuTableTask *)insertSceneTask(mapModels_loadRecordsCharacterTask, 2);
        task->phase = 0;
        task->_16 = menuWork->gridCharacter;
        item->state = 0;
        menuControlPtr->sceneState = RECORDS_MVPS_WAIT_MODEL;
        break;
    case RECORDS_MVPS_WAIT_MODEL:
        if (item->state == 1) menuControlPtr->sceneState = RECORDS_MVPS_SHOW_PROFILE;
        break;
    case RECORDS_MVPS_SHOW_PROFILE:
        largeMenuTable->timer = RECORDS_PROFILE_FADE_FRAMES;
        largeMenuTable->flags[MENU_REQUEST_SHOW][RECORDS_GROUP_MVP_PROFILE] = TRUE;
        menuCamera_setPreset(recordsCharacterCameraPresets[menuWork->gridCharacter] + 2);
        menuControlPtr->sceneState = RECORDS_MVPS_WAIT_PROFILE;
        break;
    case RECORDS_MVPS_WAIT_PROFILE:
        if (largeMenuTable->timer == 0x10) mapActor_setState(0, 0x11);
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = RECORDS_MVPS_VIEW_PROFILE;
        break;
    case RECORDS_MVPS_VIEW_PROFILE:
        buttons = RECORD_PAD.trg;
        if (buttons & INPUT_BUTTON_A) {
            largeMenuTable->timer = RECORDS_PROFILE_FADE_FRAMES;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MVP_PROFILE] = TRUE;
            mapActor_setState(0, 0x12);
            menuControlPtr->sceneState = RECORDS_MVPS_WAIT_PROFILE_HIDDEN;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        } else if (buttons & INPUT_BUTTON_B) {
            largeMenuTable->timer = RECORDS_PROFILE_FADE_FRAMES;
            largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MVP_PROFILE] = TRUE;
            mapActor_setState(0, 0x12);
            menuControlPtr->sceneState = RECORDS_MVPS_WAIT_PROFILE_HIDDEN;
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, 0);
        }
        break;
    case RECORDS_MVPS_WAIT_PROFILE_HIDDEN:
        if (largeMenuTable->timer-- == 0) {
            restoreMenuHeapMarks();
            menuControlPtr->sceneState = RECORDS_MVPS_PROFILE_HIDDEN;
        }
        break;
    case RECORDS_MVPS_PROFILE_HIDDEN:
        menuControlPtr->sceneState = RECORDS_MVPS_FREE_MODEL;
        break;
    case RECORDS_MVPS_FREE_MODEL:
        restoreMenuHeapMarks();
        menuControlPtr->sceneState = RECORDS_MVPS_VIEW;
        break;
    case RECORDS_MVPS_LEAVE:
        changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MVPS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_TITLE] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_PAGE_POPUP] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_ALWAYS] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][RECORDS_GROUP_MENU] = TRUE;
        largeMenuTable->timer = RECORDS_PAGE_LEAVE_FRAMES;
        menuControlPtr->sceneState = RECORDS_MVPS_END;
        break;
    case RECORDS_MVPS_END:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = RECORDS_STEP_FIRST;
        }
        break;
    case RECORDS_MVPS_OPEN_DEBUG_MENU:
        task = (MenuTableTask *)insertSceneTask(records_mvpDebugMenuTask, 2);
        task->phase = 0;
        item->state = 0;
        menuControlPtr->sceneState = RECORDS_MVPS_WAIT_DEBUG_MENU;
        break;
    case RECORDS_MVPS_WAIT_DEBUG_MENU:
        if (item->state == 1) menuControlPtr->sceneState = RECORDS_MVPS_VIEW_PROFILE;
        break;
    }
    if (hugeAnimStruct.drawMode == HUGE_ANIM_DRAW_CHARACTERS) {
        mapActors_updateModels();
        updateMenuSceneCamera();
        updateMenuSceneActors();
    }
    GXSetZCompLoc(GX_FALSE);
}

enum {
    MVP_DEBUG_START = 0,
    MVP_DEBUG_MENU = 1,
    MVP_DEBUG_CAMERA = 2,
    MVP_DEBUG_END = 3,
};

// .text:0x00059CF8 size:0x52C mapped:0x80698D8C
void records_mvpDebugMenuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 phase = ((MenuTableTask *)item)->phase;
    s32 row;
    E(u16, INPUT_BUTTON) buttons;
    RecordCharacterFlags *characterFlags = &lbl_80354768;
    s32 i;

    switch (phase) {
    case MVP_DEBUG_START:
        menuWork->debugSubMenuCursor = 0;
        menuWork->debugMenuCursor = 0;
        ((MenuTableTask *)item)->phase = MVP_DEBUG_MENU;
        break;

    case MVP_DEBUG_MENU:
        debugMenu_moveCursor(3);
        for (row = 0; row < 3; row++) {
            fn_2_1FF10(row);
            switch (row) {
            case 0:
                if (menuWork->debugMenuCursor == row) {
                    if ((RECORD_PAD.trg & INPUT_BUTTON_A) || g_PadInput[0].substickY > 50) {
                        ((MenuTableTask *)item)->phase = MVP_DEBUG_END;
                    }
                }
                break;

            case 1:
                if (menuWork->debugMenuCursor == row) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = DEBUG_CAMERA_KIND_CAMERA;
                        menuWork->cameraMode = MENU_CAM_MODE_DEBUG_FREE_LOOK;
                        recordsMvpDebugDrawEnabled = 1;
                        ((MenuTableTask *)item)->phase = MVP_DEBUG_CAMERA;
                    }
                }
                break;

            case 2:
                if (menuWork->debugMenuCursor == row) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                        if (characterFlags->wasMvp[0] == 0) {
                            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                                characterFlags->wasMvp[i] = 1;
                            }
                        } else if (characterFlags->wasMvp[0] == 1) {
                            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                                characterFlags->wasMvp[i] = 0;
                            }
                        }
                    }
                }
                break;
            }
        }

        if ((RECORD_PAD.trg & INPUT_BUTTON_B) || g_PadInput[0].substickY > 50) {
            ((MenuTableTask *)item)->phase = MVP_DEBUG_END;
        }
        break;

    case MVP_DEBUG_CAMERA:
        debugMenu_moveSubCursor(1);
        for (row = 0; row < 1; row++) {
            fn_2_1FF0C(row);
            switch (row) {
            case 0:
                if (menuWork->debugSubMenuCursor == row) {
                    buttons = RECORD_PAD.trg;
                    if (buttons & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = DEBUG_CAMERA_KIND_CAMERA;
                        menuWork->debugSubMenuCursor = 0;
                        menuWork->cameraMode = MENU_CAM_MODE_PRESET;
                        ((MenuTableTask *)item)->phase = MVP_DEBUG_MENU;
                    } else {
                        if (buttons & INPUT_BUTTON_A) {
                            recordsMvpDebugDrawEnabled ^= 1;
                        } else if (buttons & INPUT_BUTTON_START) {
                            menuCamera_snapToPreset();
                        }
                    }
                    if ((s8)recordsMvpDebugDrawEnabled != 0) {
                        addMenuDebugGridDrawCallback();
                    }
                }
                break;
            }
        }
        break;

    case MVP_DEBUG_END:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ((MenuTableTask *)item)->phase = MVP_DEBUG_START;
        break;
    }
}

enum {
    TROPHY_DEBUG_START = 0,
    TROPHY_DEBUG_MENU = 1,
    TROPHY_DEBUG_CAMERA = 2,
    TROPHY_DEBUG_MAP_OBJECT = 3,
    TROPHY_DEBUG_END = 4,
};

#define DEBUG_MAP_OBJECT_ROTATION (challengeState->mapObjects[menuWork->debugMapObject].rotationY)

// .text:0x0005979C size:0x55C mapped:0x80698830
void records_trophyDebugMenuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 phase = ((MenuTableTask *)item)->phase;
    s32 row;

    switch (phase) {
    case TROPHY_DEBUG_START:
        menuWork->debugSubMenuCursor = 0;
        menuWork->debugMenuCursor = 0;
        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_MENU;
        break;

    case TROPHY_DEBUG_MENU:
        debugMenu_moveCursor(4);
        for (row = 0; row < 4; row++) {
            fn_2_1FF10(row);
            switch (row) {
            case 0:
                if (menuWork->debugMenuCursor == row) {
                    if ((RECORD_PAD.trg & INPUT_BUTTON_A) || g_PadInput[0].substickY > 50) {
                        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_END;
                    }
                }
                break;

            case 1:
                if (menuWork->debugMenuCursor == row) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = DEBUG_CAMERA_KIND_CAMERA;
                        menuWork->cameraMode = MENU_CAM_MODE_DEBUG_FREE_LOOK;
                        recordsTrophyDebugDrawEnabled = 1;
                        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_CAMERA;
                    }
                }
                break;

            case 2:
                if (menuWork->debugMenuCursor == row) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = DEBUG_CAMERA_KIND_MAP_OBJECT;
                        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_MAP_OBJECT;
                    }
                }
                break;

            case 3:
                if (menuWork->debugMenuCursor == row) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        superstarFlagsPtr->bowserUnlocked ^= 1;
                        records_refreshTrophies();
                    }
                }
                break;
            case 4:
                break;
            }
        }

        if ((RECORD_PAD.trg & INPUT_BUTTON_B) || g_PadInput[0].substickY > 50) {
            ((MenuTableTask *)item)->phase = TROPHY_DEBUG_END;
        }
        break;

    case TROPHY_DEBUG_CAMERA:
        debugMenu_moveSubCursor(1);
        for (row = 0; row < 1; row++) {
            fn_2_1FF0C(row);
            switch (row) {
            case 0:
                if (menuWork->debugSubMenuCursor == row) {
                    if (RECORD_PAD.trg & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = DEBUG_CAMERA_KIND_CAMERA;
                        menuWork->debugSubMenuCursor = 0;
                        menuWork->cameraMode = MENU_CAM_MODE_PRESET;
                        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_MENU;
                    } else if (RECORD_PAD.trg & INPUT_BUTTON_A) {
                        recordsTrophyDebugDrawEnabled ^= 1;
                    } else if (RECORD_PAD.trg & INPUT_BUTTON_START) {
                        menuCamera_snapToPreset();
                    }
                    if ((s8)recordsTrophyDebugDrawEnabled != 0) {
                        addMenuDebugGridDrawCallback();
                    }
                }
                break;
            }
        }
        break;

    case TROPHY_DEBUG_MAP_OBJECT:
        debugMenu_moveSubCursor(1);
        for (row = 0; row < 1; row++) {
            fn_2_1FF0C(row);
            switch (row) {
            case 0:
                if (menuWork->debugSubMenuCursor == row) {
                    if (RECORD_PAD.trg & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = DEBUG_CAMERA_KIND_CAMERA;
                        menuWork->debugSubMenuCursor = 0;
                        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_MENU;
                    } else if ((RECORD_PAD.trg & INPUT_TRIGGER_L) && (RECORD_PAD.hold & INPUT_BUTTON_A)) {
                        menuWork->debugMapObject = (menuWork->debugMapObject + 28) % 29;
                    } else if ((RECORD_PAD.trg & INPUT_TRIGGER_R) && (RECORD_PAD.hold & INPUT_BUTTON_A)) {
                        menuWork->debugMapObject = (menuWork->debugMapObject + 1) % 29;
                    } else if (RECORD_PAD.rep & INPUT_BUTTON_Y) {
                        DEBUG_MAP_OBJECT_ROTATION -= 0.1f;
                    } else if (RECORD_PAD.rep & INPUT_BUTTON_X) {
                        DEBUG_MAP_OBJECT_ROTATION += 0.1f;
                    }
                }
                break;
            }
        }
        break;

    case TROPHY_DEBUG_END:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ((MenuTableTask *)item)->phase = TROPHY_DEBUG_START;
        break;
    }
}
