#ifndef __MENUS_CHALLENGE_CHALLENGE_TABLES_H_
#define __MENUS_CHALLENGE_CHALLENGE_TABLES_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "game/challenge/challenge_items.h"
#include "game/challenge/challenge_state.h"

/* Challenge mode tables shared by the map, shop, minigame, records and movie
 * code. A [CHALLENGE_CAPTAIN_COUNT] index is a CHALLENGE_CAPTAIN, a
 * [CHALLENGE_DIFFICULTY_COUNT] index the difficulty and a
 * [CHALLENGE_MINIGAME_OPPONENT_COUNT] index one of the minigame opponents,
 * unless noted. */

#define CHALLENGE_CAPTAIN_COUNT 6 // CHALLENGE_CAPTAIN_MARIO to CHALLENGE_CAPTAIN_BOWSER
#define CHALLENGE_MAP_CAPTAIN_COUNT 7 // the six captains, then Bowser Jr. at index 6
#define CHALLENGE_MAP_CAPTAIN_BOWSER_JR 6 // Bowser Jr.'s entry in the map captain tables
#define CHALLENGE_MINIGAME_OPPONENT_COUNT 5 // the five minigame opponents, one per host on the map
#define CHALLENGE_DIFFICULTY_COUNT 4 // the four difficulties, 0 to 3

#define CHALLENGE_MAP_NODE_COUNT 51
#define CHALLENGE_MAP_NODE_PEACH_CAPTAIN 11 // the map node of the Peach captain
#define CHALLENGE_MAP_NODE_BOWSER_CAPTAIN 42 // the map node of the Bowser captain
#define CHALLENGE_MAP_NODE_BEHIND_BARRIER 41 // the node past Bowser's barrier; blocked until the barrier breaks

/* A node of the Challenge map. ChallengeState.mapNodes holds the live copy. */
typedef struct _ChallengeMapNode ChallengeMapNode;

typedef struct ChallengeMapObjectPlacement {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10; // never read
} ChallengeMapObjectPlacement; // size: 0x14

typedef struct ChallengeMapAnim {
    /* 0x0 */ s16 anim;
    /* 0x2 */ s16 arg4;
    /* 0x4 */ u8 arg2;
} ChallengeMapAnim; // size: 0x6

typedef struct MovieCue {
    s32 startFrame;
    s32 endFrame;
    s32 value;
} MovieCue; // size: 0xC

extern u8 challengeBowserJrCounterStart[CHALLENGE_DIFFICULTY_COUNT];         // starting value of ChallengeState 0x4418 and 0x4419
extern s16 challengeRandomEncounterChances[CHALLENGE_DIFFICULTY_COUNT][4];     // percent chances, [difficulty][ChallengeState 0x442B]
extern E(u8, MINI_GAME_ID) challengeMinigameIds[CHALLENGE_MINIGAME_OPPONENT_COUNT];
extern s16 barrierBreakEventTimers[CHALLENGE_DIFFICULTY_COUNT];
extern s16 challengeCaptainStepCues[CHALLENGE_CAPTAIN_COUNT][3];     // animation length and the two sound cues, counted back from its end
extern Vec challengeMapNodePositions[CHALLENGE_MAP_NODE_COUNT];
extern Vec challengeMapExtraActorPositions[6];        // start positions of map actors 7-12
extern ChallengeMapObjectPlacement challengeMapObjectPlacements[42];
extern MovieCue challengeMovieCues[2][8]; // [captain is Bowser]
extern s32 recordsCharacterCameraPresets[32]; // menuCameraPresets index - 2
extern ChallengeMapObjectPlacement recordsMapObjectPlacements[4];
extern s16 challengeShopItemIsStarItem[CHALLENGE_SHOP_ITEM_COUNT]; // 1 for the captains' star items
extern E(s16, CHAR_ID) challengeShopItemCharacters[CHALLENGE_SHOP_ITEM_COUNT];
extern s16 challengeShopItemIsEquippable[CHALLENGE_SHOP_ITEM_COUNT]; // 1 for the items used one at a time
extern s16 challengeShopItemPrices[CHALLENGE_SHOP_ITEM_COUNT][CHALLENGE_DIFFICULTY_COUNT]; // [item][difficulty]
extern f32 challengeMinigameScoreCoins[CHALLENGE_MINIGAME_OPPONENT_COUNT][3]; // coins per point after a win, [opponent][_3A]
extern s32 challengeMinigameWinCoins[CHALLENGE_MINIGAME_OPPONENT_COUNT][3];   // coins added to that
extern s32 challengeMinigameLossCoins[CHALLENGE_MINIGAME_OPPONENT_COUNT][3];  // coins after a loss
extern s32 challengeToyFieldLossCoins;
extern s32 challengeMapObjectCoins;
extern E(s16, CHAR_ID) challengeUnlockedCharacters[CHALLENGE_CAPTAIN_COUNT];
extern s16 yesNoPromptKinds[10];       // which yes/no window each prompt style uses (MenuWorkBuffer.yesNoKind)
extern s16 challengeOpponentPatrolLengths[CHALLENGE_MINIGAME_OPPONENT_COUNT];        // length of each challengeOpponentPatrolNodes row
extern s16 *challengeOpponentPatrolNodes[CHALLENGE_MINIGAME_OPPONENT_COUNT];       // map nodes an opponent walks between
extern s32 challengeCaptainWinVoices[CHALLENGE_MAP_CAPTAIN_COUNT];        // menu sound IDs, by captain; Bowser Jr. is CHALLENGE_MAP_CAPTAIN_BOWSER_JR
extern s32 challengeCaptainLossVoices[CHALLENGE_MAP_CAPTAIN_COUNT];        // menu sound IDs, by captain; Bowser Jr. is CHALLENGE_MAP_CAPTAIN_BOWSER_JR
extern ChallengeMapAnim challengeMapAnims[10];
extern E(u8, STADIUM_ID) challengeCaptainStadiums[CHALLENGE_MAP_CAPTAIN_COUNT];
extern u8 challengeCaptainUnlockIndex[CHALLENGE_CAPTAIN_COUNT];         // index into GameInitVariables.characterUnlocked
extern E(u8, CHAR_ID) challengeMapActorCharacters[13]; // character of each map actor
extern u8 challengeCaptainPortraits[CHALLENGE_CAPTAIN_COUNT];         // portrait on the transition screen
extern E(s16, CHALLENGE_CAPTAIN) challengeAreaOrder[CHALLENGE_CAPTAIN_COUNT][6]; // [captain][stage]
extern s16 challengeMapNodeLinks[CHALLENGE_MAP_NODE_COUNT][4]; // [node][up, down, left, right]
extern s16 challengeMapStartNodes[CHALLENGE_CAPTAIN_COUNT];
extern s16 challengeMapOpponentNodes[CHALLENGE_MINIGAME_OPPONENT_COUNT];
extern s16 challengeOpponentSideNodes[CHALLENGE_MINIGAME_OPPONENT_COUNT];
extern s16 bowserJrStartNodesEast[2];        // Bowser Jr.'s start node, picked at random
extern s16 bowserJrStartNodesWest[2];        // Bowser Jr.'s start node, picked at random
extern f32 challengeCaptainRadii[CHALLENGE_CAPTAIN_COUNT];        // player captain's collision radius
extern f32 challengeMapActorRadii[8];        // collision radius by map actor
extern f32 challengeCaptainExtraRadii[CHALLENGE_CAPTAIN_COUNT];        // added to challengeCaptainRadii in a wider check
extern f32 challengeCaptainWalkSpeeds[CHALLENGE_CAPTAIN_COUNT];
extern f32 challengeMapObjectRadius;           // map object collision radius
extern u8 challengeStartingOpenAreas[CHALLENGE_CAPTAIN_COUNT][9];      // starting value of ChallengeState 0x440C
extern ChallengeMapNode challengeMapNodes[CHALLENGE_CAPTAIN_COUNT][CHALLENGE_MAP_NODE_COUNT];

#endif // !__MENUS_CHALLENGE_CHALLENGE_TABLES_H_
