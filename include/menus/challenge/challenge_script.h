#ifndef __MENUS_CHALLENGE_CHALLENGE_SCRIPT_H_
#define __MENUS_CHALLENGE_CHALLENGE_SCRIPT_H_

#include "mssbTypes.h"

// Challenge scripts: the bytecode that challengeScript_step runs for a Challenge mode event (a
// story scene, a match result, a map event). challengeScriptTable holds them and
// challengeScript_load takes an index into it. Each opcode is followed by its operands. Most
// opcodes start a menu task and the next one waits for it; those keep the task function's
// address in their name until the function is named. CS_OP_MESSAGE runs a menu message script
// (menu_message_script.h), and the CS_OP_MESSAGE_N opcodes pick the script from the current
// captain and opponent. See docs/text.md.
typedef enum ChallengeScriptOp {
    CS_OP_BEGIN = 1,               // clear the finished flag
    CS_OP_END = 2,                 // stop; challengeScript_step returns TRUE
    CS_OP_WAIT = 3,                // frames: pause
    CS_OP_MESSAGE = 5,             // script: start menu message script (menuMessageScriptTable index)
    CS_OP_WAIT_MESSAGE = 6,        // wait for the child task (the message) to finish
    CS_OP_START_PLAYER_WALK_BACK = 7,                  // mapActor_setState(0, 12) or mapActor_setResult(0, 1)
    CS_OP_WAIT_PLAYER_WALK_BACK = 8,                  // wait for mapActor_takeResult(0)
    CS_OP_START_RAISE_CAPTAIN_MARKER = 9,         // start task mapEvent_raiseCaptainMarker
    CS_OP_WAIT_RAISE_CAPTAIN_MARKER = 10,         // wait for the child task
    CS_OP_NOP = 11,                // do nothing
    CS_OP_YIELD = 12,              // end the frame
    CS_OP_NOP_13 = 13,             // do nothing
    CS_OP_YIELD_14 = 14,           // end the frame
    CS_OP_START_MARK_CAPTAIN_NODE = 15,        // start task mapEvent_markCaptainNode
    CS_OP_WAIT_MARK_CAPTAIN_NODE = 16,         // wait for the child task
    CS_OP_START_OPEN_NEXT_AREA = 17,        // start task mapEvent_openNextArea
    CS_OP_WAIT_OPEN_NEXT_AREA = 18,         // wait for the child task
    CS_OP_START_BOWSERJR_RUN_AWAY = 19,                 // mapActor_setState(1, 14)
    CS_OP_WAIT_BOWSERJR_RUN_AWAY = 20,                 // wait for mapActor_takeResult(1)
    CS_OP_START_PLAYER_WALK = 21,                 // mapActor_setState(0, 2)
    CS_OP_WAIT_PLAYER_WALK = 22,                 // wait for mapActor_takeResult(0)
    CS_OP_OPEN_WINDOWS = 23,       // open the message windows (task menuMessage_openWindowsTask)
    CS_OP_WAIT_OPEN_WINDOWS = 24,  // internal
    CS_OP_CLOSE_WINDOWS = 25,      // close the message windows (task menuMessage_closeWindowsTask)
    CS_OP_WAIT_CLOSE_WINDOWS = 26, // internal
    CS_OP_MESSAGE_27 = 27,         // start a message chosen by captain and opponent: 3, 75 or 147 + captain * 6 + opponent, or 556/557
    CS_OP_MESSAGE_28 = 28,         // 292 or 328 + captain * 6 + opponent
    CS_OP_MESSAGE_29 = 29,         // 364 + captain * 6 + opponent, or 561
    CS_OP_MESSAGE_30 = 30,         // 436 or 460 + captain + 6 * bowserJrWins/bowserJrLosses
    CS_OP_MESSAGE_31 = 31,         // 484 + captain + 6 * bowserJrWins
    CS_OP_MESSAGE_32 = 32,         // 508 + captain + 6 * bowserJrLosses
    CS_OP_START_COUNT_COINS_UP = 33,        // start task mapEvent_countCoinsUp if challengeState->previousCoins < 999
    CS_OP_WAIT_COUNT_COINS_UP = 34,         // wait for the child task
    CS_OP_START_COUNT_COINS_DOWN = 35,        // start task mapEvent_countCoinsDown if challengeState->previousCoins > 0
    CS_OP_WAIT_COUNT_COINS_DOWN = 36,         // wait for the child task
    CS_OP_START_BOWSERJR_COUNTER_UP = 37,        // start task mapEvent_playBowserJrCounterUpSound
    CS_OP_WAIT_BOWSERJR_COUNTER_UP = 38,         // wait for the child task
    CS_OP_START_BOWSERJR_COUNTER_DOWN = 39,        // start task mapEvent_playBowserJrCounterDownSound
    CS_OP_WAIT_BOWSERJR_COUNTER_DOWN = 40,         // wait for the child task
    CS_OP_START_BREAK_BARRIER = 41,        // start task mapEvent_breakBarrier
    CS_OP_WAIT_BREAK_BARRIER = 42,         // wait for the child task
    CS_OP_START_PLAYER_BEATS_HOST = 43,        // start task mapEvent_playerBeatsHostAnim
    CS_OP_WAIT_PLAYER_BEATS_HOST = 44,         // wait for the child task
    CS_OP_START_HOST_BEATS_PLAYER = 45,        // start task mapEvent_hostBeatsPlayerAnim
    CS_OP_WAIT_HOST_BEATS_PLAYER = 46,         // wait for the child task
    CS_OP_START_PLAYER_TIES_HOST = 47,        // start task mapEvent_playerTiesHostAnim
    CS_OP_WAIT_PLAYER_TIES_HOST = 48,         // wait for the child task
    CS_OP_START_PLAYER_WIN = 49,        // start task mapEvent_playerWinAnim
    CS_OP_WAIT_PLAYER_WIN = 50,         // wait for the child task
    CS_OP_START_PLAYER_LOSE = 51,        // start task mapEvent_playerLoseAnim
    CS_OP_WAIT_PLAYER_LOSE = 52,         // wait for the child task
    CS_OP_START_PLAYER_TIE = 53,        // start task mapEvent_playerTieAnim
    CS_OP_WAIT_PLAYER_TIE = 54,         // wait for the child task
    CS_OP_START_PLAYER_WIN_TIMED = 55,        // start task mapEvent_playerWinAnimTimed
    CS_OP_WAIT_PLAYER_WIN_TIMED = 56,         // wait for the child task
    CS_OP_START_PLAYER_LOSE_TIMED = 57,        // start task mapEvent_playerLoseAnimTimed
    CS_OP_WAIT_PLAYER_LOSE_TIMED = 58,         // wait for the child task
    CS_OP_START_PLAYER_LOSE_TIMED_2 = 59,        // start task mapEvent_playerLoseAnimTimed2
    CS_OP_WAIT_PLAYER_LOSE_TIMED_2 = 60,         // wait for the child task
    CS_OP_START_BOWSERJR_APPEAR = 61,        // start task mapEvent_bowserJrAppear
    CS_OP_WAIT_BOWSERJR_APPEAR = 62,         // wait for the child task
    CS_OP_SHOW_TEXT_4 = 63,        // text: show string text (TEXT_BANK_CHALLENGE) in menu group 4
    CS_OP_HIDE_TEXT_4 = 64,        // hide menu group 4
    CS_OP_SHOW_TEXT_5 = 65,        // text: show string text (TEXT_BANK_CHALLENGE) in menu group 5
    CS_OP_PLAY_ANIM = 66,          // anim: play the menu group 1 animation anim
    CS_OP_WAIT_ANIM = 67,          // wait for the animation to end
    CS_OP_WAIT_ANIM_FRAME = 68,    // frame: wait for the animation to reach frame
    CS_OP_SHOW_GROUP_3 = 69,       // show menu group 3
    CS_OP_START_COIN_RESULTS = 70,        // start task challenge_showCoinResultsTask
    CS_OP_WAIT_COIN_RESULTS = 71,         // wait for the child task
    CS_OP_MESSAGE_72 = 72,         // 400 + captain * 6 + opponent, or 562
    CS_OP_MESSAGE_73 = 73,         // 532 + captain + 6 * bowserJrDraws
    CS_OP_74 = 74,                 // mapActor_setState(0, 3)
    CS_OP_75 = 75,                 // mapActor_setState(0, 3)
    CS_OP_76 = 76,                 // mapActor_setState(0, 3) and mapActor_setState(opponent, 7)
    CS_OP_77 = 77,                 // mapActor_setState(0, 3)
    CS_OP_START_MEET_OPPONENT = 78,        // start task challenge_meetMinigameOpponentTask
    CS_OP_WAIT_MEET_OPPONENT = 79,         // wait for the child task
    CS_OP_START_PAN_TO_NEXT_AREA = 80,        // start task challenge_panToNextAreaTask
    CS_OP_WAIT_PAN_TO_NEXT_AREA = 81,         // wait for the child task
    CS_OP_START_PAN_TO_PLAYER = 82,        // start task challenge_panToPlayerTask
    CS_OP_WAIT_PAN_TO_PLAYER = 83,         // wait for the child task
    CS_OP_MESSAGE_84 = 84,         // 570 + captain
    CS_OP_HIDE_TEXT_5 = 85,        // hide menu group 5
    CS_OP_START_FINAL_AREA_CUTSCENE = 86,        // start task mapEvent_openFinalAreaCutscene
    CS_OP_WAIT_FINAL_AREA_CUTSCENE = 87,         // wait for the child task
    CS_OP_START_NEW_SUPERSTARS = 88,        // start task challenge_showNewSuperstarsTask
    CS_OP_WAIT_NEW_SUPERSTARS = 89,         // wait for the child task
    CS_OP_START_BUTTON_PAUSE = 90,        // start task challenge_waitForAOrBTask
    CS_OP_WAIT_BUTTON_PAUSE = 91,         // wait for the child task
    CS_OP_START_SHOP = 94,        // start task challengeShop_task
    CS_OP_WAIT_SHOP = 95,         // wait for the child task
    CS_OP_START_FINAL_AREA_CUTSCENE_BOWSER = 96,        // start task mapEvent_finalAreaCutsceneAsBowser
    CS_OP_WAIT_FINAL_AREA_CUTSCENE_BOWSER = 97,         // wait for the child task
    CS_OP_START_WARP = 98,        // start task challengeMap_warpTask
    CS_OP_WAIT_WARP = 99,         // wait for the child task
    CS_OP_START_WARP_2 = 100,     // start task challengeMap_warpTask
    CS_OP_WAIT_WARP_2 = 101,      // wait for the child task
    CS_OP_START_SECRET_MAP = 102,       // start task challenge_openSecretMapTask
    CS_OP_WAIT_SECRET_MAP = 103,        // wait for the child task
    CS_OP_START_POST_GAME_GROWTH = 104,       // start task challenge_showPostGameGrowthTask
    CS_OP_WAIT_POST_GAME_GROWTH = 105,        // wait for the child task
    CS_OP_CHECK_COIN_MISSIONS = 106,               // call challenge_checkCoinMissions, challenge_showMinigameAndCoinMissions and challenge_showMissionsByStarCount
    CS_OP_WAIT_COUNTER = 107,      // wait for counterDone (set by the mapEvent_countCoinsUp/mapEvent_countCoinsDown steps)
    CS_OP_START_USE_UP_ITEM = 108,       // start task challenge_useUpShopItemTask
    CS_OP_WAIT_USE_UP_ITEM = 109,        // wait for the child task
} ChallengeScriptOp;

// One macro per instruction, expanding to the opcode and its operands.
#define CS_BEGIN CS_OP_BEGIN
#define CS_END CS_OP_END
#define CS_WAIT(frames) CS_OP_WAIT, (frames)
#define CS_MESSAGE(script) CS_OP_MESSAGE, (script)
#define CS_WAIT_MESSAGE CS_OP_WAIT_MESSAGE
#define CS_START_PLAYER_WALK_BACK CS_OP_START_PLAYER_WALK_BACK
#define CS_WAIT_PLAYER_WALK_BACK CS_OP_WAIT_PLAYER_WALK_BACK
#define CS_START_RAISE_CAPTAIN_MARKER CS_OP_START_RAISE_CAPTAIN_MARKER
#define CS_WAIT_RAISE_CAPTAIN_MARKER CS_OP_WAIT_RAISE_CAPTAIN_MARKER
#define CS_NOP CS_OP_NOP
#define CS_YIELD CS_OP_YIELD
#define CS_NOP_13 CS_OP_NOP_13
#define CS_YIELD_14 CS_OP_YIELD_14
#define CS_START_MARK_CAPTAIN_NODE CS_OP_START_MARK_CAPTAIN_NODE
#define CS_WAIT_MARK_CAPTAIN_NODE CS_OP_WAIT_MARK_CAPTAIN_NODE
#define CS_START_OPEN_NEXT_AREA CS_OP_START_OPEN_NEXT_AREA
#define CS_WAIT_OPEN_NEXT_AREA CS_OP_WAIT_OPEN_NEXT_AREA
#define CS_START_BOWSERJR_RUN_AWAY CS_OP_START_BOWSERJR_RUN_AWAY
#define CS_WAIT_BOWSERJR_RUN_AWAY CS_OP_WAIT_BOWSERJR_RUN_AWAY
#define CS_START_PLAYER_WALK CS_OP_START_PLAYER_WALK
#define CS_WAIT_PLAYER_WALK CS_OP_WAIT_PLAYER_WALK
#define CS_OPEN_WINDOWS CS_OP_OPEN_WINDOWS
#define CS_WAIT_OPEN_WINDOWS CS_OP_WAIT_OPEN_WINDOWS
#define CS_CLOSE_WINDOWS CS_OP_CLOSE_WINDOWS
#define CS_WAIT_CLOSE_WINDOWS CS_OP_WAIT_CLOSE_WINDOWS
#define CS_MESSAGE_27 CS_OP_MESSAGE_27
#define CS_MESSAGE_28 CS_OP_MESSAGE_28
#define CS_MESSAGE_29 CS_OP_MESSAGE_29
#define CS_MESSAGE_30 CS_OP_MESSAGE_30
#define CS_MESSAGE_31 CS_OP_MESSAGE_31
#define CS_MESSAGE_32 CS_OP_MESSAGE_32
#define CS_START_COUNT_COINS_UP CS_OP_START_COUNT_COINS_UP
#define CS_WAIT_COUNT_COINS_UP CS_OP_WAIT_COUNT_COINS_UP
#define CS_START_COUNT_COINS_DOWN CS_OP_START_COUNT_COINS_DOWN
#define CS_WAIT_COUNT_COINS_DOWN CS_OP_WAIT_COUNT_COINS_DOWN
#define CS_START_BOWSERJR_COUNTER_UP CS_OP_START_BOWSERJR_COUNTER_UP
#define CS_WAIT_BOWSERJR_COUNTER_UP CS_OP_WAIT_BOWSERJR_COUNTER_UP
#define CS_START_BOWSERJR_COUNTER_DOWN CS_OP_START_BOWSERJR_COUNTER_DOWN
#define CS_WAIT_BOWSERJR_COUNTER_DOWN CS_OP_WAIT_BOWSERJR_COUNTER_DOWN
#define CS_START_BREAK_BARRIER CS_OP_START_BREAK_BARRIER
#define CS_WAIT_BREAK_BARRIER CS_OP_WAIT_BREAK_BARRIER
#define CS_START_PLAYER_BEATS_HOST CS_OP_START_PLAYER_BEATS_HOST
#define CS_WAIT_PLAYER_BEATS_HOST CS_OP_WAIT_PLAYER_BEATS_HOST
#define CS_START_HOST_BEATS_PLAYER CS_OP_START_HOST_BEATS_PLAYER
#define CS_WAIT_HOST_BEATS_PLAYER CS_OP_WAIT_HOST_BEATS_PLAYER
#define CS_START_PLAYER_TIES_HOST CS_OP_START_PLAYER_TIES_HOST
#define CS_WAIT_PLAYER_TIES_HOST CS_OP_WAIT_PLAYER_TIES_HOST
#define CS_START_PLAYER_WIN CS_OP_START_PLAYER_WIN
#define CS_WAIT_PLAYER_WIN CS_OP_WAIT_PLAYER_WIN
#define CS_START_PLAYER_LOSE CS_OP_START_PLAYER_LOSE
#define CS_WAIT_PLAYER_LOSE CS_OP_WAIT_PLAYER_LOSE
#define CS_START_PLAYER_TIE CS_OP_START_PLAYER_TIE
#define CS_WAIT_PLAYER_TIE CS_OP_WAIT_PLAYER_TIE
#define CS_START_PLAYER_WIN_TIMED CS_OP_START_PLAYER_WIN_TIMED
#define CS_WAIT_PLAYER_WIN_TIMED CS_OP_WAIT_PLAYER_WIN_TIMED
#define CS_START_PLAYER_LOSE_TIMED CS_OP_START_PLAYER_LOSE_TIMED
#define CS_WAIT_PLAYER_LOSE_TIMED CS_OP_WAIT_PLAYER_LOSE_TIMED
#define CS_START_PLAYER_LOSE_TIMED_2 CS_OP_START_PLAYER_LOSE_TIMED_2
#define CS_WAIT_PLAYER_LOSE_TIMED_2 CS_OP_WAIT_PLAYER_LOSE_TIMED_2
#define CS_START_BOWSERJR_APPEAR CS_OP_START_BOWSERJR_APPEAR
#define CS_WAIT_BOWSERJR_APPEAR CS_OP_WAIT_BOWSERJR_APPEAR
#define CS_SHOW_TEXT_4(text) CS_OP_SHOW_TEXT_4, (text)
#define CS_HIDE_TEXT_4 CS_OP_HIDE_TEXT_4
#define CS_SHOW_TEXT_5(text) CS_OP_SHOW_TEXT_5, (text)
#define CS_PLAY_ANIM(anim) CS_OP_PLAY_ANIM, (anim)
#define CS_WAIT_ANIM CS_OP_WAIT_ANIM
#define CS_WAIT_ANIM_FRAME(frame) CS_OP_WAIT_ANIM_FRAME, (frame)
#define CS_SHOW_GROUP_3 CS_OP_SHOW_GROUP_3
#define CS_START_COIN_RESULTS CS_OP_START_COIN_RESULTS
#define CS_WAIT_COIN_RESULTS CS_OP_WAIT_COIN_RESULTS
#define CS_MESSAGE_72 CS_OP_MESSAGE_72
#define CS_MESSAGE_73 CS_OP_MESSAGE_73
#define CS_74 CS_OP_74
#define CS_75 CS_OP_75
#define CS_76 CS_OP_76
#define CS_77 CS_OP_77
#define CS_START_MEET_OPPONENT CS_OP_START_MEET_OPPONENT
#define CS_WAIT_MEET_OPPONENT CS_OP_WAIT_MEET_OPPONENT
#define CS_START_PAN_TO_NEXT_AREA CS_OP_START_PAN_TO_NEXT_AREA
#define CS_WAIT_PAN_TO_NEXT_AREA CS_OP_WAIT_PAN_TO_NEXT_AREA
#define CS_START_PAN_TO_PLAYER CS_OP_START_PAN_TO_PLAYER
#define CS_WAIT_PAN_TO_PLAYER CS_OP_WAIT_PAN_TO_PLAYER
#define CS_MESSAGE_84 CS_OP_MESSAGE_84
#define CS_HIDE_TEXT_5 CS_OP_HIDE_TEXT_5
#define CS_START_FINAL_AREA_CUTSCENE CS_OP_START_FINAL_AREA_CUTSCENE
#define CS_WAIT_FINAL_AREA_CUTSCENE CS_OP_WAIT_FINAL_AREA_CUTSCENE
#define CS_START_NEW_SUPERSTARS CS_OP_START_NEW_SUPERSTARS
#define CS_WAIT_NEW_SUPERSTARS CS_OP_WAIT_NEW_SUPERSTARS
#define CS_START_BUTTON_PAUSE CS_OP_START_BUTTON_PAUSE
#define CS_WAIT_BUTTON_PAUSE CS_OP_WAIT_BUTTON_PAUSE
#define CS_START_SHOP CS_OP_START_SHOP
#define CS_WAIT_SHOP CS_OP_WAIT_SHOP
#define CS_START_FINAL_AREA_CUTSCENE_BOWSER CS_OP_START_FINAL_AREA_CUTSCENE_BOWSER
#define CS_WAIT_FINAL_AREA_CUTSCENE_BOWSER CS_OP_WAIT_FINAL_AREA_CUTSCENE_BOWSER
#define CS_START_WARP CS_OP_START_WARP
#define CS_WAIT_WARP CS_OP_WAIT_WARP
#define CS_START_WARP_2 CS_OP_START_WARP_2
#define CS_WAIT_WARP_2 CS_OP_WAIT_WARP_2
#define CS_START_SECRET_MAP CS_OP_START_SECRET_MAP
#define CS_WAIT_SECRET_MAP CS_OP_WAIT_SECRET_MAP
#define CS_START_POST_GAME_GROWTH CS_OP_START_POST_GAME_GROWTH
#define CS_WAIT_POST_GAME_GROWTH CS_OP_WAIT_POST_GAME_GROWTH
#define CS_CHECK_COIN_MISSIONS CS_OP_CHECK_COIN_MISSIONS
#define CS_WAIT_COUNTER CS_OP_WAIT_COUNTER
#define CS_START_USE_UP_ITEM CS_OP_START_USE_UP_ITEM
#define CS_WAIT_USE_UP_ITEM CS_OP_WAIT_USE_UP_ITEM

void challenge_waitForATask(void);
void mapEvent_bowserJrAppear(void);
void challenge_loadDialogueTextTask(void);
void challenge_unloadEndingTask(void);
void challenge_unloadScreenTask(void);
s32 challengeScript_step(void);
void challengeScript_loadAlt(s32 index);
void challengeScript_load(s32 index);
void challengeScript_runTask(void);
void challengeScript_resetEventTimer(void);
void challenge_listNewStarItems(void);
void challenge_backupOwnedItems(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_SCRIPT_H_
