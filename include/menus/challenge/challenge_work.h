#ifndef __MENUS_CHALLENGE_CHALLENGE_WORK_H_
#define __MENUS_CHALLENGE_CHALLENGE_WORK_H_

#include "mssbTypes.h"
#include "game/challenge/challenge_items.h"
#include "main/system/scene_task_list.h"
#include "menus/challenge/challenge_star_missions.h"
#include "menus/system/menu_work_buffer.h"

// Shared by the Challenge mode menu files: their view of the menus work buffer, the task node
// and the menu group flags. Other menus files declare menuWork and the menu table pointers with
// other types, so each file declares them itself.

// Result of a match or minigame (ChallengeWork.eventResult).
typedef enum ChallengeResult {
    CHALLENGE_RESULT_NONE = -1,
    CHALLENGE_RESULT_WIN = 0,
    CHALLENGE_RESULT_LOSS = 1,
    CHALLENGE_RESULT_DRAW = 2
} ChallengeResult;

// Which event ended and how (ChallengeWork.resultKind).
typedef enum ChallengeResultKind {
    CHALLENGE_RESULT_KIND_MATCH_WIN = 0,
    CHALLENGE_RESULT_KIND_MATCH_LOSS = 1,
    CHALLENGE_RESULT_KIND_MATCH_DRAW = 2,
    CHALLENGE_RESULT_KIND_MINIGAME_WIN = 3,
    CHALLENGE_RESULT_KIND_MINIGAME_LOSS = 4,
    CHALLENGE_RESULT_KIND_MINIGAME_DRAW = 5,
    CHALLENGE_RESULT_KIND_BOWSERJR_WIN = 6,
    CHALLENGE_RESULT_KIND_BOWSERJR_LOSS = 7,
    CHALLENGE_RESULT_KIND_BOWSERJR_DRAW = 8,
    CHALLENGE_RESULT_KIND_TOY_FIELD_WIN = 9,
    CHALLENGE_RESULT_KIND_TOY_FIELD_LOSS = 10,
    CHALLENGE_RESULT_KIND_TOY_FIELD_DRAW = 11
} ChallengeResultKind;

// MenuControl.sceneMode in Challenge mode: the event the game went to or returns from.
typedef enum ChallengeSceneMode {
    CHALLENGE_SCENE_NEW = 0,
    CHALLENGE_SCENE_MATCH = 3,
    CHALLENGE_SCENE_BOWSERJR = 4,
    CHALLENGE_SCENE_MINIGAME = 5,
    CHALLENGE_SCENE_TOY_FIELD = 6
} ChallengeSceneMode;

// Which pages challenge_showPostGameGrowthTask shows (ChallengeWork.growthKind).
typedef enum ChallengeGrowthKind {
    CHALLENGE_GROWTH_JOINED_AND_STARS = 0,
    CHALLENGE_GROWTH_STARS = 1,
    CHALLENGE_GROWTH_NONE = 2 // the player quit the event
} ChallengeGrowthKind;

// Rows of a menu table's flags. A flag puts the entries of its group in the given state for a frame.
typedef enum MenuFlagRow {
    MENU_FLAG_RESET = 0, // state 0
    MENU_FLAG_SHOW = 1,  // state 2
    MENU_FLAG_STATE_23 = 2,
    MENU_FLAG_STATE_8 = 3,
    MENU_FLAG_STATE_11 = 4,
    MENU_FLAG_STATE_14 = 5,
    MENU_FLAG_STATE_17 = 6,
    MENU_FLAG_STATE_20 = 7,
    MENU_FLAG_HIDE = 8, // state 5
    MENU_FLAG_STATE_24 = 9,
    MENU_FLAG_STATE_27 = 10,
    MENU_FLAG_STATE_30 = 11,
    MENU_FLAG_STATE_33 = 12
} MenuFlagRow;

#define SHOW_GROUP(group) (largeMenuTable->flags[MENU_FLAG_SHOW][group])
#define HIDE_GROUP(group) (largeMenuTable->flags[MENU_FLAG_HIDE][group])

// Menu groups of the Challenge map screen.
typedef enum ChallengeMapGroup {
    MAP_GROUP_WINDOW_0 = 2,
    MAP_GROUP_WINDOW_0_ARROW = 3,
    MAP_GROUP_WINDOW_0_PORTRAIT = 4,
    MAP_GROUP_WINDOW_0_ACCENT_0 = 5,
    MAP_GROUP_WINDOW_0_ACCENT_1 = 6,
    MAP_GROUP_WINDOW_0_ACCENT_2 = 7,
    MAP_GROUP_WINDOW_1 = 8,
    MAP_GROUP_WINDOW_1_ARROW = 9,
    MAP_GROUP_WINDOW_1_ACCENT_0 = 10,
    MAP_GROUP_WINDOW_1_ACCENT_1 = 11,
    MAP_GROUP_WINDOW_1_ACCENT_2 = 12,
    MAP_GROUP_HUD_PORTRAIT = 13,
    MAP_GROUP_CHOICES = 14,
    MAP_GROUP_PAUSE_MENU = 22,
    MAP_GROUP_YES_NO_0 = 36,
    MAP_GROUP_YES_NO_1 = 37,
    MAP_GROUP_YES_NO_2 = 38,
    MAP_GROUP_NEW_SUPERSTAR = 42,
    MAP_GROUP_SHOP = 43,
    MAP_GROUP_HUD_44 = 44,
    MAP_GROUP_HUD_COINS = 45,
    MAP_GROUP_HUD_HELD_ITEM = 46,
    MAP_GROUP_PLAYER_GROWTH = 50,
    MAP_GROUP_ITEM_HISTORY = 51,
    MAP_GROUP_GROWTH_PAGE_ARROWS = 52,
    MAP_GROUP_STAR_LIST = 53,
    MAP_GROUP_NEW_STARS_NOTICE = 54,
    MAP_GROUP_NEW_STAR_ITEM = 60,
    MAP_GROUP_WINDOW_0_TEXT = 61,
    MAP_GROUP_WINDOW_1_TEXT = 62,
    MAP_GROUP_CHOICE_TEXT = 63
} ChallengeMapGroup;

// Menu groups of the ending screen (ChallengeState 0x44F4 is set). The message window groups are
// the same as on the map, except where these replace them.
typedef enum ChallengeEndingGroup {
    ENDING_GROUP_HARDEST_CLEAR_NOTICE = 1,
    ENDING_GROUP_FIRST_CLEAR_NOTICE = 2,
    ENDING_GROUP_CAPTAIN_UNLOCKED = 3,
    ENDING_GROUP_NEW_SUPERSTAR = 4,
    ENDING_GROUP_DIFFICULTY_UNLOCKED = 5,
    ENDING_GROUP_TEAM = 6,
    ENDING_GROUP_STAR_LIST = 7
} ChallengeEndingGroup;

// Menu groups of the opening screen (challenge_openingTask).
typedef enum ChallengeOpeningGroup {
    OPENING_GROUP_ANIM = 1,
    OPENING_GROUP_TEXT_0 = 4,
    OPENING_GROUP_TEXT_1 = 5
} ChallengeOpeningGroup;

// A scene task as the Challenge tasks use it: DrawingSceneStruct with its spare words named.
typedef struct ChallengeTask {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct ChallengeTask *prev;
    /* 0x08 */ struct ChallengeTask *next;
    /* 0x0C */ struct ChallengeTask *parent;
    /* 0x10 */ s16 childResult; // 0 while a child task runs, then the value the child left
    /* 0x12 */ u16 priority;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 arg;
    /* 0x18 */ s16 accentStart[2]; // menuMessage_showAccentsTask: windows whose accent starts
    /* 0x1C */ u8 _1C[0x28 - 0x1C];
    /* 0x28 */ s8 phase;
} ChallengeTask;

// The menus work buffer as Challenge mode uses it. menuWork points to it.
typedef struct ChallengeWork {
    /* 0x000000 */ u8 _000000[0x195424 - 0x0];
    /* 0x195424 */ u32 memoryLow;
    /* 0x195428 */ u32 memoryHigh;
    /* 0x19542C */ u8 _19542C[0x1954AC - 0x19542C];
    /* 0x1954AC */ u16 *_1954AC[2]; // glyph strings, one per message window
    /* 0x1954B4 */ u8 _1954B4[0x196F1C - 0x1954B4];
    /* 0x196F1C */ s32 *messagePc; // menu message script: next instruction
    /* 0x196F20 */ s32 messageSavedOpcode; // opcode that a WAIT opcode replaced
    /* 0x196F24 */ s32 messageDelay;
    /* 0x196F28 */ s32 messageWaitCounter;
    /* 0x196F2C */ u8 _196F2C[0x196F30 - 0x196F2C];
    /* 0x196F30 */ s32 _196F30;
    /* 0x196F34 */ s32 _196F34;
    /* 0x196F38 */ s32 messageVariables[0x20];
    /* 0x196FB8 */ s32 windowTextIDs[2]; // text shown in each message window
    /* 0x196FC0 */ s16 activeWindow;
    /* 0x196FC2 */ u8 _196FC2[0x196FCA - 0x196FC2];
    /* 0x196FCA */ s16 _196FCA[2];
    /* 0x196FCE */ u8 _196FCE[0x196FD2 - 0x196FCE];
    /* 0x196FD2 */ s16 _196FD2;
    /* 0x196FD4 */ s16 _196FD4;
    /* 0x196FD6 */ s16 messageScriptID; // menuMessageScriptTable index
    /* 0x196FD8 */ u8 _196FD8[0x196FE0 - 0x196FD8];
    /* 0x196FE0 */ s16 _196FE0;
    /* 0x196FE2 */ u8 _196FE2[0x196FE4 - 0x196FE2];
    /* 0x196FE4 */ s16 _196FE4;
    /* 0x196FE6 */ u8 _196FE6[0x196FE8 - 0x196FE6];
    /* 0x196FE8 */ s16 _196FE8[0xA8];
    /* 0x197138 */ u8 _197138[0x197294 - 0x197138];
    /* 0x197294 */ s16 glyphCounts[2];
    /* 0x197298 */ s16 nextPageArrowShown[2]; // per message window
    /* 0x19729C */ s16 enableWindow[2]; // windows that menuMessage_openWindowsTask opens
    /* 0x1972A0 */ s16 textHandles[2];
    /* 0x1972A4 */ s16 accentShown[2]; // per message window
    /* 0x1972A8 */ u8 _1972A8[0x1972AA - 0x1972A8];
    /* 0x1972AA */ s16 portrait; // icon beside window 0
    /* 0x1972AC */ s16 accentKind[2]; // per message window
    /* 0x1972B0 */ s16 choice; // line picked in a choice list
    /* 0x1972B2 */ s16 choosing;
    /* 0x1972B4 */ s16 yesNoStyle;
    /* 0x1972B6 */ u8 yesNoKind; // yesNoPromptStyles[yesNoStyle]
    /* 0x1972B7 */ u8 yesNoFirstAnswer;
    /* 0x1972B8 */ u8 textBank;
    /* 0x1972B9 */ u8 windowVisible[2];
    /* 0x1972BB */ u8 _1972BB;
    /* 0x1972BC */ u8 _1972BC;
    /* 0x1972BD */ u8 _1972BD[0x1972C0 - 0x1972BD];
    /* 0x1972C0 */ u8 _1972C0;
    /* 0x1972C1 */ u8 _1972C1[0x197450 - 0x1972C1];
    /* 0x197450 */ SortEntry sortEntries[NUM_CHOOSABLE_CHARACTERS + 1]; // entry 0 is the insertion sort scratch slot
    /* 0x197608 */ u8 _197608[0x197684 - 0x197608];
    /* 0x197684 */ s32 *eventPc; // Challenge script: next instruction
    /* 0x197688 */ s32 eventSavedOpcode; // opcode that a WAIT opcode replaced
    /* 0x19768C */ s32 eventDelay;
    /* 0x197690 */ s32 _197690;
    /* 0x197694 */ BOOL eventFinished;
    /* 0x197698 */ u8 _197698[0x1976A8 - 0x197698];
    /* 0x1976A8 */ s32 playingSound; // handle from playMenuSound
    /* 0x1976AC */ u8 _1976AC[0x1976B0 - 0x1976AC];
    /* 0x1976B0 */ s32 movieFrame;
    /* 0x1976B4 */ u32 movieTicks;
    /* 0x1976B8 */ u32 movieCueIndex;
    /* 0x1976BC */ BOOL movieCueActive;
    /* 0x1976C0 */ s32 challengeFrames;
    /* 0x1976C4 */ u8 _1976C4[0x1976D6 - 0x1976C4];
    /* 0x1976D6 */ s16 _1976D6;
    /* 0x1976D8 */ u8 _1976D8[0x1976DC - 0x1976D8];
    /* 0x1976DC */ s16 textPromptAnswer; // answer in fn_2_397AC
    /* 0x1976DE */ s16 yesNoAnswer; // 0 yes, 1 no
    /* 0x1976E0 */ s16 textPromptAnswer2; // answer in fn_2_391B4
    /* 0x1976E2 */ u8 _1976E2[0x1976E4 - 0x1976E2];
    /* 0x1976E4 */ s16 eventTimer;
    /* 0x1976E6 */ u8 _1976E6[0x197706 - 0x1976E6];
    /* 0x197706 */ E(s16, CHAR_ID) gridSelected; // records grid
    /* 0x197708 */ s16 gridColumn;
    /* 0x19770A */ s16 gridRow;
    /* 0x19770C */ s16 starColumn; // star mission list cursor
    /* 0x19770E */ s16 starRow;
    /* 0x197710 */ s16 starIndex;
    /* 0x197712 */ s16 previousStarIndex;
    /* 0x197714 */ s16 starMenuSize; // starMenuLastCells index
    /* 0x197716 */ E(s16, CHAR_ID) debugCharacter; // debug editors for scout flags and star missions
    /* 0x197718 */ s16 debugMission;
    /* 0x19771A */ s16 debugCharacterRow;
    /* 0x19771C */ s16 debugCharacterScroll;
    /* 0x19771E */ s16 debugCharacterCount;
    /* 0x197720 */ s16 debugMissionRow;
    /* 0x197722 */ s16 debugMissionScroll;
    /* 0x197724 */ s16 debugMissionCount;
    /* 0x197726 */ E(s16, CHALLENGE_SHOP_ITEM) shopSelected;
    /* 0x197728 */ s16 shopCursorRow;
    /* 0x19772A */ s16 shopScroll;
    /* 0x19772C */ s16 shopItemCount;
    /* 0x19772E */ u8 _19772E[0x197730 - 0x19772E];
    /* 0x197730 */ s16 _197730; // icon frame
    /* 0x197732 */ u8 _197732[0x197740 - 0x197732];
    /* 0x197740 */ E(s16, BOOL) counterDone;
    /* 0x197742 */ u8 _197742[0x197746 - 0x197742];
    /* 0x197746 */ s16 actorCount;
    /* 0x197748 */ u8 _197748[0x19774C - 0x197748];
    /* 0x19774C */ s16 captionText; // text shown by menu groups 4 and 5
    /* 0x19774E */ s16 groupAnimFrame;
    /* 0x197750 */ u8 _197750[0x197756 - 0x197750];
    /* 0x197756 */ s16 _197756[8];
    /* 0x197766 */ u8 _197766[0x197778 - 0x197766];
    /* 0x197778 */ s16 coinDeltaBowserJrWin;
    /* 0x19777A */ s16 coinDeltaBowserJrLoss;
    /* 0x19777C */ u8 _19777C[0x197796 - 0x19777C];
    /* 0x197796 */ s16 coinDeltaDraw;
    /* 0x197798 */ s16 coinDeltaTotal;
    /* 0x19779A */ u8 _19779A[0x1977A0 - 0x19779A];
    /* 0x1977A0 */ s16 cancelScriptID; // message script that Start jumps to
    /* 0x1977A2 */ E(s16, CHAR_ID) endingRecruits[NUM_CHOOSABLE_CHARACTERS]; // characters on the ending screen
    /* 0x19780E */ E(s16, CHAR_ID) endingListB[5];
    /* 0x197818 */ E(s16, CHAR_ID) endingListC[5];
    /* 0x197822 */ u8 _197822[0x19782C - 0x197822];
    /* 0x19782C */ u8 _19782C;
    /* 0x19782D */ u8 _19782D[0x197833 - 0x19782D];
    /* 0x197833 */ u8 _197833;
    /* 0x197834 */ u8 _197834;
    /* 0x197835 */ u8 _197835;
    /* 0x197836 */ u8 _197836[0x197838 - 0x197836];
    /* 0x197838 */ u8 _197838;
    /* 0x197839 */ u8 _197839[0x19783D - 0x197839];
    /* 0x19783D */ u8 _19783D;
    /* 0x19783E */ E(u8, BOOL) aPressed; // set by challenge_waitForATask
    /* 0x19783F */ E(u8, BOOL) skipEvent; // Start was pressed: every running task ends
    /* 0x197840 */ E(u8, BOOL) messageCancelled;
    /* 0x197841 */ u8 _197841;
    /* 0x197842 */ E(u8, BOOL) messageCanCancel;
    /* 0x197843 */ E(s8, ChallengeResult) eventResult;
    /* 0x197844 */ u8 _197844;
    /* 0x197845 */ u8 _197845[0x197848 - 0x197845];
    /* 0x197848 */ u8 _197848;
    /* 0x197849 */ u8 _197849[0x197851 - 0x197849];
    /* 0x197851 */ E(s8, CHALLENGE_CAPTAIN) nextArea; // -1 if none
    /* 0x197852 */ u8 _197852[0x197857 - 0x197852];
    /* 0x197857 */ s8 groupAnim; // animation menu group 1 plays
    /* 0x197858 */ u8 _197858;
    /* 0x197859 */ u8 groupAnimDone;
    /* 0x19785A */ u8 _19785A;
    /* 0x19785B */ E(u8, ChallengeResultKind) resultKind;
    /* 0x19785C */ u8 _19785C[0x197863 - 0x19785C];
    /* 0x197863 */ s8 activePort; // controller port driving the menus
    /* 0x197864 */ u8 _197864;
    /* 0x197865 */ u8 _197865;
    /* 0x197866 */ s8 newSuperstarCount;
    /* 0x197867 */ s8 newSuperstarSelected;
    /* 0x197868 */ E(s8, CHAR_ID) newSuperstars[NUM_CHOOSABLE_CHARACTERS];
    /* 0x19789E */ E(u8, BOOL) secretMapBought;
    /* 0x19789F */ s8 shopSlots[20]; // ShopSlotState
    /* 0x1978B3 */ s8 itemList[20];
    /* 0x1978C7 */ s8 previousItemOwned[20]; // challengeState->_43C2 before the shop visit
    /* 0x1978DB */ s8 newStarItems[20];
    /* 0x1978EF */ s8 newStarItemCount;
    /* 0x1978F0 */ s8 newStarItemIndex;
    /* 0x1978F1 */ u8 _1978F1;
    /* 0x1978F2 */ u8 _1978F2;
    /* 0x1978F3 */ u8 _1978F3;
    /* 0x1978F4 */ E(u8, BOOL) boughtShopItem;
    /* 0x1978F5 */ s8 lastBoughtItem;
    /* 0x1978F6 */ u8 growthPage;
    /* 0x1978F7 */ u8 growthKind; // 0 match, 1 minigame or other, 2 event quit
    /* 0x1978F8 */ E(u8, BOOL) someoneJoined;
    /* 0x1978F9 */ E(u8, BOOL) someoneEarnedStar;
    /* 0x1978FA */ E(s8, BOOL) windowSoundOff; // open the next windows without a sound
    /* 0x1978FB */ u8 _1978FB; // map HUD group 64 is shown
} ChallengeWork;

#endif // !__MENUS_CHALLENGE_CHALLENGE_WORK_H_
