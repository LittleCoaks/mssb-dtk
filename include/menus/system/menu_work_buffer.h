#ifndef __MENUS_SYSTEM_MENU_WORK_BUFFER_H_
#define __MENUS_SYSTEM_MENU_WORK_BUFFER_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

/*
 * Menu entries. Every UI record of a menu has one entry, and entries are kept in groups. The
 * screen asks a whole group to do something by setting table->flags[request][group] for one
 * frame. Each entry's update function reads the request with *_getRequestedState, goes to the
 * matching state and then steps itself.
 */

// Rows of the tables' request flags. The rows left out have no named use.
enum {
    MENU_REQUEST_INIT = 0,
    MENU_REQUEST_SHOW = 1,
    MENU_REQUEST_RELOAD = 3,  // the shown page or list entry changed
    MENU_REQUEST_REFRESH = 6, // a value inside the page changed
    MENU_REQUEST_HIDE = 8,
    MENU_REQUEST_PAGE_LEFT = 11,  // L trigger
    MENU_REQUEST_PAGE_RIGHT = 12, // R trigger
    MENU_REQUEST_COUNT = 13
};

// Entry states. A request puts an entry in the state of the same name.
enum {
    MENU_ENTRY_NO_REQUEST = -1,
    MENU_ENTRY_INIT = 0,
    MENU_ENTRY_SHOW = 2,
    MENU_ENTRY_SHOWING = 3,
    MENU_ENTRY_HIDE = 5,
    MENU_ENTRY_HIDING = 6,
    MENU_ENTRY_HIDDEN = 7,
    MENU_ENTRY_RELOAD = 0x08,
    MENU_ENTRY_REFRESH = 0x11,
    MENU_ENTRY_PAGE_LEFT = 0x1E,
    MENU_ENTRY_PAGE_RIGHT = 0x21,
    MENU_ENTRY_SHOWN = 0x25,
    MENU_ENTRY_IDLE = 0x26
};

struct TextScene;
struct MenuEntry;

typedef void (*MenuEntryUpdate)(struct TextScene *scene, struct MenuEntry *entry);

typedef struct MenuEntry {
    /* 0x00 */ MenuEntryUpdate update;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 slot;        // index inside the group
    /* 0x0A */ s16 row;         // which one of several entries sharing an update function
    /* 0x0C */ s16 group;
    /* 0x0E */ s16 handle;      // UI record, counted from the scene's first
    /* 0x10 */ s16 index;       // second number for the update function: grid cell, digit, text line
    /* 0x12 */ s16 alpha;       // fade level of a text entry
    /* 0x14 */ s16 textChannel; // from text_initializeNewChannel
    /* 0x16 */ u8 _pad16[2];
} MenuEntry;

// One row of the tables that *_addEntries copies into the entries.
typedef struct MenuEntryDef {
    /* 0x00 */ MenuEntryUpdate update;
    /* 0x04 */ s16 slot;
    /* 0x06 */ s16 row;
    /* 0x08 */ s16 group;
    /* 0x0A */ s16 handle;
    /* 0x0C */ s16 index;
    /* 0x0E */ s16 _0E;
} MenuEntryDef;

enum {
    SMALL_MENU_GROUPS = 10,
    LARGE_MENU_GROUPS = 70,
    MENU_GROUP_CAPACITY = 0x360
};

typedef struct SmallMenuTable {
    /* 0x00000 */ MenuEntry entries[SMALL_MENU_GROUPS][MENU_GROUP_CAPACITY];
    /* 0x32A00 */ s16 timer;
    /* 0x32A02 */ u8 _32A02[2];
    /* 0x32A04 */ u8 flags[MENU_REQUEST_COUNT][SMALL_MENU_GROUPS];
    /* 0x32A86 */ E(u8, BOOL) closeRequested;
} SmallMenuTable;

typedef struct LargeMenuTable {
    /* 0x000000 */ MenuEntry entries[LARGE_MENU_GROUPS][MENU_GROUP_CAPACITY];
    /* 0x162600 */ s16 timer; // frames until the screen's next step
    /* 0x162602 */ u8 _162602[2];
    /* 0x162604 */ u8 flags[MENU_REQUEST_COUNT][LARGE_MENU_GROUPS];
    /* 0x162992 */ E(u8, BOOL) closeRequested;
} LargeMenuTable;

// Saved minigame records. minigame_framework.c writes them as MinigameResultEntry and
// MiniGrandPrixScoreInput.
typedef struct RecordScore {
    /* 0x0 */ s32 score;
    /* 0x4 */ s16 count;                 // Bob-omb Derby's hit power, 0 for the others
    /* 0x6 */ E(s16, CHAR_ID) charID;
} RecordScore;

typedef struct RecordRankings {
    /* 0x00 */ RecordScore toyField[5];
    /* 0x28 */ RecordScore minigames[7][5]; // the Grand Prix is last
} RecordRankings; // size: 0x140

typedef struct GrandPrixRecord {
    /* 0x00 */ s16 minigameScores[6];
    /* 0x0C */ u8 minigameOrder[6];
    /* 0x12 */ u8 place;
    /* 0x13 */ u8 points;
    /* 0x14 */ E(u8, CHAR_ID) charID;
    /* 0x15 */ u8 _pad15;
} GrandPrixRecord; // size: 0x16

typedef struct MenuWorkBuffer {
    /* 0x000000 */ LargeMenuTable large;
    /* 0x162994 */ u8 _162994[4];
    /* 0x162998 */ SmallMenuTable small;
    /* 0x195420 */ u8 _195420[4];
    /* 0x195424 */ u32 memoryLow;
    /* 0x195428 */ u32 memoryHigh;
    /* 0x19542C */ u8 messageScriptState[0x1972BC - 0x19542C]; // MenuScriptState's own fields (challenge_message.c)
    /* 0x1972BC */ E(u8, BOOL) slotTaskExit; // set on leaving a menu; the character slot task ends itself
    /* 0x1972BD */ u8 _pad1972BD[0x1972BE - 0x1972BD];
    /* 0x1972BE */ s16 debugMapObject; // map object picked in the debug menus, 0-28
    /* 0x1972C0 */ E(u8, BOOL) mapTaskExit; // set with slotTaskExit on leaving Challenge and Records
    /* 0x1972C1 */ u8 _pad1972C1[0x1972C4 - 0x1972C1];
    /* 0x1972C4 */ RecordRankings rankings;
    /* 0x197404 */ GrandPrixRecord grandPrixRecord; // shown order
    /* 0x19741A */ GrandPrixRecord originalGrandPrixRecord; // saved order
    /* 0x197430 */ s16 grandPrixScores[8]; // shown order: six minigames, place, points
    /* 0x197440 */ s16 originalGrandPrixScores[8];
    /* 0x197450 */ u8 _197450[0x197608 - 0x197450];
    /* 0x197608 */ Vec cameraEye;
    /* 0x197614 */ Vec cameraTarget;
    /* 0x197620 */ Vec cameraEyePrev;
    /* 0x19762C */ Vec cameraEyeSpring;
    /* 0x197638 */ Vec cameraTargetPrev;
    /* 0x197644 */ Vec cameraTargetSpring;
    /* 0x197650 */ Vec cameraClampedEye;
    /* 0x19765C */ Vec cameraInBoundsTarget;
    /* 0x197668 */ f32 cameraEyeSpringK;
    /* 0x19766C */ f32 cameraEyeSpringDamp;
    /* 0x197670 */ f32 cameraEyeSpringRest;
    /* 0x197674 */ f32 cameraTargetSpringK;
    /* 0x197678 */ f32 cameraTargetSpringDamp;
    /* 0x19767C */ f32 cameraTargetSpringRest;
    /* 0x197680 */ f32 _197680;
    /* 0x197684 */ s32 *script; // Challenge scene script
    /* 0x197688 */ s32 scriptSavedOpcode;
    /* 0x19768C */ s32 scriptDelay;
    /* 0x197690 */ s32 _197690;
    /* 0x197694 */ BOOL scriptFinished;
    /* 0x197698 */ s32 _197698;
    /* 0x19769C */ s32 _19769C;
    /* 0x1976A0 */ s32 debugMenuCursor;
    /* 0x1976A4 */ s32 debugSubMenuCursor;
    /* 0x1976A8 */ s32 menuVoice; // voice id returned by playMenuSound
    /* 0x1976AC */ u8 _1976AC[0x1976B0 - 0x1976AC];
    /* 0x1976B0 */ s32 movieFrame;
    /* 0x1976B4 */ u32 movieTicks;
    /* 0x1976B8 */ u32 movieCueIndex;
    /* 0x1976BC */ BOOL movieCueActive;
    /* 0x1976C0 */ s32 challengeFrames;
    /* 0x1976C4 */ s16 _1976C4;
    /* 0x1976C6 */ s16 _1976C6;
    /* 0x1976C8 */ s16 _1976C8;
    /* 0x1976CA */ s16 _1976CA;
    /* 0x1976CC */ s16 _1976CC;
    /* 0x1976CE */ s16 _1976CE;
    /* 0x1976D0 */ s16 _1976D0;
    /* 0x1976D2 */ s16 _1976D2;
    /* 0x1976D4 */ s16 _1976D4;
    /* 0x1976D6 */ s16 _1976D6;
    /* 0x1976D8 */ s16 boardMenuCursor; // 0-3
    /* 0x1976DA */ s16 _1976DA;
    /* 0x1976DC */ s16 _1976DC;
    /* 0x1976DE */ s16 _1976DE;
    /* 0x1976E0 */ s16 _1976E0;
    /* 0x1976E2 */ s16 _1976E2;
    /* 0x1976E4 */ s16 _1976E4;
    /* 0x1976E6 */ s16 _1976E6;
    /* 0x1976E8 */ s16 _1976E8;
    /* 0x1976EA */ s16 _1976EA;
    /* 0x1976EC */ s16 _1976EC;
    /* 0x1976EE */ s16 _1976EE;
    /* 0x1976F0 */ s16 _1976F0;
    /* 0x1976F2 */ s16 waitTimer;
    /* 0x1976F4 */ s16 dictionaryCategory;
    /* 0x1976F6 */ s16 prevDictionaryCategory;
    /* 0x1976F8 */ s16 _1976F8;
    /* 0x1976FA */ s16 listCursorRow; // Records: selected minigame tab
    /* 0x1976FC */ s16 prevListCursorRow;
    /* 0x1976FE */ s16 listFirstEntry; // Records: selected menu option
    /* 0x197700 */ s16 prevListFirstEntry;
    /* 0x197702 */ s16 _197702;
    /* 0x197704 */ s16 _197704;
    /* 0x197706 */ s16 gridCharacter; // records character number under the grid cursor
    /* 0x197708 */ s16 gridColumn;
    /* 0x19770A */ s16 gridRow;
    /* 0x19770C */ s16 missionGridColumn;
    /* 0x19770E */ s16 missionGridRow;
    /* 0x197710 */ s16 missionGridSelected;
    /* 0x197712 */ s16 prevMissionGridSelected;
    /* 0x197714 */ s16 missionGridLayout;
    /* 0x197716 */ s16 missionListCharacter;
    /* 0x197718 */ s16 missionListMission;
    /* 0x19771A */ s16 missionListCharacterRow;
    /* 0x19771C */ s16 missionListCharacterScroll;
    /* 0x19771E */ s16 missionListCharacterCount;
    /* 0x197720 */ s16 missionListMissionRow;
    /* 0x197722 */ s16 missionListMissionScroll;
    /* 0x197724 */ s16 missionListMissionCount;
    /* 0x197726 */ s16 shopSelected;
    /* 0x197728 */ s16 shopCursorRow;
    /* 0x19772A */ s16 shopScrollOffset;
    /* 0x19772C */ s16 shopItemCount;
    /* 0x19772E */ s16 listEntryCount;
    /* 0x197730 */ s16 page; // page shown by Records and Player Growth
    /* 0x197732 */ s16 _197732;
    /* 0x197734 */ s16 coinCounterTarget;
    /* 0x197736 */ s16 coinCounterShown;
    /* 0x197738 */ s16 coinCounterMidpoint;
    /* 0x19773A */ s16 coinCounterStep;
    /* 0x19773C */ s16 coinCounterPrevShown;
    /* 0x19773E */ s16 _19773E;
    /* 0x197740 */ s16 coinCounterDone;
    /* 0x197742 */ s16 _197742;
    /* 0x197744 */ u8 _pad197744[0x197746 - 0x197744];
    /* 0x197746 */ s16 modelCount;
    /* 0x197748 */ s16 _197748;
    /* 0x19774A */ s16 cameraFollowSlot; // -1 for none
    /* 0x19774C */ s16 _19774C;
    /* 0x19774E */ s16 _19774E;
    /* 0x197750 */ s16 _197750;
    /* 0x197752 */ s16 _197752;
    /* 0x197754 */ s16 _197754;
    /* 0x197756 */ s16 slotAnims[8];
    /* 0x197766 */ s16 resultCoinLines[3]; // 10000 hides a line
    /* 0x19776C */ s16 resultCoinTotal;
    /* 0x19776E */ s16 resultCoinAwards[21];
    /* 0x197798 */ s16 resultCoinsEarned;
    /* 0x19779A */ s16 _19779A;
    /* 0x19779C */ s16 debugCoinsToAdd;
    /* 0x19779E */ s16 debugCoinsToSubtract;
    /* 0x1977A0 */ s16 cancelScriptID;
    /* 0x1977A2 */ u8 _1977A2[0x197822 - 0x1977A2];
    /* 0x197822 */ s8 dictionaryPage;
    /* 0x197823 */ u8 _197823[26];
    /* 0x19783D */ u8 _19783D;
    /* 0x19783E */ E(u8, BOOL) confirmed;
    /* 0x19783F */ E(u8, BOOL) skip;
    /* 0x197840 */ E(u8, BOOL) cancelled;
    /* 0x197841 */ u8 _197841;
    /* 0x197842 */ E(u8, BOOL) canCancel;
    /* 0x197843 */ s8 challengeResult; // 0 won, 1 lost, 2 drawn, -1 none
    /* 0x197844 */ u8 _197844;
    /* 0x197845 */ u8 cameraMode; // MENU_CAM_MODE_*
    /* 0x197846 */ u8 debugCameraKind;
    /* 0x197847 */ u8 debugCameraToggle;
    /* 0x197848 */ u8 cameraUnbounded;
    /* 0x197849 */ u8 cameraPreset; // index into menuCameraPresets
    /* 0x19784A */ E(u8, BOOL) debugCameraActive;
    /* 0x19784B */ u8 _19784B[6];
    /* 0x197851 */ u8 newlyOpenedArea;
    /* 0x197852 */ u8 _197852[2];
    /* 0x197854 */ u8 mapCaptain;
    /* 0x197855 */ E(u8, BOOL) cameraSpringEnabled;
    /* 0x197856 */ E(u8, BOOL) cameraEyeFollowsSlot;
    /* 0x197857 */ s8 _197857;
    /* 0x197858 */ u8 _197858[3];
    /* 0x19785B */ u8 resultMessage;
    /* 0x19785C */ u8 _19785C[2];
    /* 0x19785E */ s8 _19785E;
    /* 0x19785F */ u8 _pad19785F[0x197862 - 0x19785F];
    /* 0x197862 */ E(s8, BOOL) showSampleRecords;
    /* 0x197863 */ s8 activePort; // controller port driving the menus
    /* 0x197864 */ u8 _pad197864[0x197866 - 0x197864];
    /* 0x197866 */ s8 newStarCount;
    /* 0x197867 */ s8 newStarSelected;
    /* 0x197868 */ s8 newStarCharacters[54];
    /* 0x19789E */ u8 _pad19789E[0x19789F - 0x19789E];
    /* 0x19789F */ s8 shopSlots[20];
    /* 0x1978B3 */ u8 _1978B3[0x1978C7 - 0x1978B3];
    /* 0x1978C7 */ s8 prevEntryFlags[20];
    /* 0x1978DB */ s8 newEntries[20];
    /* 0x1978EF */ s8 newEntryCount;
    /* 0x1978F0 */ s8 newEntryShown;
    /* 0x1978F1 */ u8 _1978F1[0x1978FB - 0x1978F1];
    /* 0x1978FB */ u8 _1978FB;
} MenuWorkBuffer; // size: 0x1978FC

typedef struct TeamStarTexture {
    u8 _0[4];
    void *texture;
    u32 *file;
    u8 _0C[0x510 - 0xC]; // Common group remainder. Only the first 0xC bytes have known users.
} TeamStarTexture;

extern TeamStarTexture teamStarTexture;
extern MenuWorkBuffer menuWorkBuffer;

#endif // !__MENUS_SYSTEM_MENU_WORK_BUFFER_H_
