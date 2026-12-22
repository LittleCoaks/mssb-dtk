#ifndef __MENUS_CHALLENGE_CHALLENGE_BOARD_H_
#define __MENUS_CHALLENGE_CHALLENGE_BOARD_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"

// Offsets from ChallengeWork + 0x190000 that the struct leaves unnamed.
enum {
    WORK_DEBUG_MAP_OBJECT = 0x72BE, // map object the debug menu turns
    WORK_PREVIEW_SLOT = 0x769C, // s32, hugeAnimStruct.poolObjects index of the previewed character
    WORK_DEBUG_CURSOR = 0x76A0, // s32, debug menu row
    WORK_DEBUG_SUB_CURSOR = 0x76A4, // s32, row of its submenu
    WORK_PAUSE_CURSOR = 0x76D8,
    WORK_SAVE_ANSWER = 0x76DA,
    WORK_WAIT_TIMER = 0x76F2, // frames left before the event starts loading
    WORK_COINS_TARGET = 0x7734, // the coin counter counts up or down to this
    WORK_COINS_SHOWN = 0x7736,
    WORK_COINS_LAST_SHOWN = 0x773C,
    WORK_DEBUG_COUNTING = 0x773E, // the counter started by the debug menu runs
    WORK_RESULT_COINS_0 = 0x7766, // three lines and their total; COIN_LINE_HIDDEN: line not shown
    WORK_RESULT_COINS_1 = 0x7768,
    WORK_RESULT_COINS_2 = 0x776A,
    WORK_RESULT_COINS_TOTAL = 0x776C,
    WORK_COINS_MATCH_WIN_A = 0x776E, // coins won or lost, by event and reason; a match gives none
    WORK_COINS_MATCH_LOSS_A = 0x7770,
    WORK_COINS_MATCH_WIN_B = 0x7772,
    WORK_COINS_MATCH_LOSS_B = 0x7774,
    WORK_COINS_MATCH_WIN_C = 0x7776,
    WORK_COINS_MINIGAME_WIN = 0x777C,
    WORK_COINS_MINIGAME_SCORE = 0x777E,
    WORK_COINS_MINIGAME_TOTAL = 0x7780,
    WORK_COINS_MINIGAME_LOSS = 0x7782,
    WORK_COINS_TOY_FIELD_WIN = 0x7792,
    WORK_COINS_TOY_FIELD_LOSS = 0x7794,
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
    WORK_785C = 0x785C
};
#define WORK_S8(off) (*(s8 *)&((u8 *)menuWork)[0x190000 + (off)])
#define WORK_U8(off) (*(u8 *)&((u8 *)menuWork)[0x190000 + (off)])
#define WORK_S16(off) (*(s16 *)&((u8 *)menuWork)[0x190000 + (off)])
#define WORK_S32(off) (*(s32 *)&((u8 *)menuWork)[0x190000 + (off)])
#define COIN_LINE_HIDDEN 10000

// The UI record that a menu entry's update function drives.
#define ENTRY_RECORD(scene, entry) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (entry)->handle].object)

void challengeDebugMenu_task(void);
void fn_2_1FF0C(void);
void fn_2_1FF10(void);
void debugMenu_moveSubCursor(s32 arg0);
void debugMenu_moveCursor(s32 arg0);
int challengeMap_getHeldDirection(void);
BOOL challengeMap_rollRandomEncounter(void);
int challengeMap_getLinkedNode(s16 row, s16 col);
void challengeMap_clearActorShownFlags(void);
void fn_2_20258(void);
void challengeBoard_draw(void);
void challenge_initNewGameKeepItems(void);
void challenge_initNewGame(void);
int challenge_captainFromCharID(u32 x);
void challenge_boardMain(void);
void challengeMovie_uiTask(void);
void challengeCredits_uiTask(void);
void challengeEndingOverlay_uiTask(void);
void challengeEnding_uiTask(void);
void challengeBoard_uiTask(void);
void challengeMovie_startUI(void);
void challengeCredits_startUI(void);
void challengeEndingOverlay_startUI(void);
void challengeEnding_startUI(void);
void challengeBoard_startUI(void);
void fn_2_24724(void);
BOOL fn_2_24728(s32 entry);
void challengeBoard_setup(void);
s16 getCurrentTaskState(void);
void setCurrentTaskState(s16 state);
void fn_2_24EC4(TextScene *scene, MenuEntry *entry);
void challengeMovie_updateCaption5(TextScene *scene, MenuEntry *entry);
void challengeMovie_updateCaption4(TextScene *scene, MenuEntry *entry);
void fn_2_253B0(TextScene *scene, MenuEntry *entry);
void challengeMovie_updateRow(TextScene *scene, MenuEntry *entry);
void fn_2_2577C(TextScene *scene, MenuEntry *entry);
void fn_2_25850(TextScene *scene, MenuEntry *entry);
void challengeCredits_updateElement(TextScene *scene, MenuEntry *entry);
void fn_2_25A1C(TextScene *scene, MenuEntry *entry);
void challengeEndingOverlay_updateElement(TextScene *scene, MenuEntry *entry);
void fn_2_25D6C(TextScene *scene, MenuEntry *entry);
void teamPicture_updateElement1(TextScene *scene, MenuEntry *entry);
void teamPicture_updateListBMember(TextScene *scene, MenuEntry *entry);
void teamPicture_updateListCMember(TextScene *scene, MenuEntry *entry);
void teamPicture_updateTeammate(TextScene *scene, MenuEntry *entry);
void teamPicture_updateClearMark(TextScene *scene, MenuEntry *entry);
void teamPicture_updateElement9(TextScene *scene, MenuEntry *entry);
void teamPicture_updateElement2(TextScene *scene, MenuEntry *entry);
void teamPicture_updateElement5(TextScene *scene, MenuEntry *entry);
void teamPicture_updateGroupRoot(TextScene *scene, MenuEntry *entry);
void teamPicture_updateElement6(TextScene *scene, MenuEntry *entry);
void teamPicture_updateElement4(TextScene *scene, MenuEntry *entry);
void teamPicture_updateRoot(TextScene *scene, MenuEntry *entry);
void fn_2_272BC(TextScene *scene, MenuEntry *entry);
void challengeHud_updateIdlePrompt(TextScene *scene, MenuEntry *entry);
void challengeMessage_updateText2(TextScene *scene, MenuEntry *entry);
void challengeMessage_updateText1(TextScene *scene, MenuEntry *entry);
void itemUnlockPopup_updateCharacterIcon(TextScene *scene, MenuEntry *entry);
void itemUnlockPopup_updateElement204(TextScene *scene, MenuEntry *entry);
void itemUnlockPopup_updateText(TextScene *scene, MenuEntry *entry);
void itemUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry);
void itemUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry);
void matchResultHeader_updateTitleIcon(TextScene *scene, MenuEntry *entry);
void matchResultHeader_updateElement61(TextScene *scene, MenuEntry *entry);
void matchResultHeader_updateRoot(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateOkButton(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateButtonRoot(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateCursor(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updatePlate(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateNewStarBadge(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateBadge(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateCharacterIcon(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateSlot(TextScene *scene, MenuEntry *entry);
void matchResultRoster_updateRoot(TextScene *scene, MenuEntry *entry);
void fn_2_2A21C(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateDescriptionText(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateRankText(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateNameText(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateElement89(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateCharacterPicture(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateElement79(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateElement87(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateCursor(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateCompletedMark(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateCompletedCursor(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateStar(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateGrid(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateSelectedCompleteMark(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateClassIcon(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateElement72(TextScene *scene, MenuEntry *entry);
void starMissionPage_updateRoot(TextScene *scene, MenuEntry *entry);
void itemHistory_updateOwnedIcon(TextScene *scene, MenuEntry *entry);
void itemHistory_updateItemPicture(TextScene *scene, MenuEntry *entry);
void itemHistory_updateOwnedMark(TextScene *scene, MenuEntry *entry);
void itemHistory_updateSlot(TextScene *scene, MenuEntry *entry);
void itemHistory_updateRoot(TextScene *scene, MenuEntry *entry);
void growthHeader_updateElement62(TextScene *scene, MenuEntry *entry);
void growthHeader_updateTitleIcon(TextScene *scene, MenuEntry *entry);
void growthHeader_updateRoot(TextScene *scene, MenuEntry *entry);
void growthRoster_updateCursor(TextScene *scene, MenuEntry *entry);
void growthRoster_updateNonSuperstarPlate(TextScene *scene, MenuEntry *entry);
void growthRoster_updateSuperstarMark(TextScene *scene, MenuEntry *entry);
void growthRoster_updateCharacterIcon(TextScene *scene, MenuEntry *entry);
void growthRoster_updateSlot(TextScene *scene, MenuEntry *entry);
void growthRoster_updateRoot(TextScene *scene, MenuEntry *entry);
void fn_2_2E17C(TextScene *scene, MenuEntry *entry);
void challengeHud_updateElement18(TextScene *scene, MenuEntry *entry);
void fn_2_2E44C(TextScene *scene, MenuEntry *entry);
void fn_2_2E5C8(TextScene *scene, MenuEntry *entry);
void challengeHud_updateNoItem(TextScene *scene, MenuEntry *entry);
void challengeHud_updateCurrentItem(TextScene *scene, MenuEntry *entry);
void challengeHud_updateCoinDigit(TextScene *scene, MenuEntry *entry);
void challengeHud_updateTeammateIcon(TextScene *scene, MenuEntry *entry);
void challengeHud_updateLineupPanel(TextScene *scene, MenuEntry *entry);
void challengeHud_updateDifficultyIcon(TextScene *scene, MenuEntry *entry);
void challengeHud_updateElement15(TextScene *scene, MenuEntry *entry);
void challengeHud_updateRoot(TextScene *scene, MenuEntry *entry);
void challengeShop_updateElement99(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRowCursor(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRowHighlight(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRowPrice(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRowName(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRowMark(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRowPlate(TextScene *scene, MenuEntry *entry);
void challengeShop_updateSelectedItemPicture(TextScene *scene, MenuEntry *entry);
void challengeShop_updateSelectedItemFrame(TextScene *scene, MenuEntry *entry);
void challengeShop_updateElement89(TextScene *scene, MenuEntry *entry);
void challengeShop_updateListRoot(TextScene *scene, MenuEntry *entry);
void challengeShop_updateRoot(TextScene *scene, MenuEntry *entry);
void newSuperstarPopup_updateCharacterIcon(TextScene *scene, MenuEntry *entry);
void newSuperstarPopup_updateElement204(TextScene *scene, MenuEntry *entry);
void newSuperstarPopup_updateText(TextScene *scene, MenuEntry *entry);
void newSuperstarPopup_updateElement196(TextScene *scene, MenuEntry *entry);
void newSuperstarPopup_updateRoot(TextScene *scene, MenuEntry *entry);
void characterUnlockPopup_updateCharacterIcon(TextScene *scene, MenuEntry *entry);
void characterUnlockPopup_updateElement204(TextScene *scene, MenuEntry *entry);
void characterUnlockPopup_updateText(TextScene *scene, MenuEntry *entry);
void characterUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry);
void characterUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry);
void bowserCastleUnlockPopup_updateText(TextScene *scene, MenuEntry *entry);
void bowserCastleUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry);
void bowserCastleUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry);
void bowserUnlockPopup_updateText(TextScene *scene, MenuEntry *entry);
void bowserUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry);
void bowserUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry);
void yesNoPrompt_updateText(TextScene *scene, MenuEntry *entry);
void yesNoPrompt_updateCursor(TextScene *scene, MenuEntry *entry);
void yesNoPrompt_updateBacking(TextScene *scene, MenuEntry *entry);
void yesNoPrompt_updateRoot(TextScene *scene, MenuEntry *entry);
void coinResult_updateDigit(TextScene *scene, MenuEntry *entry);

#endif // !__MENUS_CHALLENGE_CHALLENGE_BOARD_H_
