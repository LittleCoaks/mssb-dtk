#ifndef __MENUS_CHALLENGE_CHALLENGE_TABLES_H_
#define __MENUS_CHALLENGE_CHALLENGE_TABLES_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "game/challenge/challenge_items.h"
#include "game/challenge/challenge_state.h"

/* Challenge mode tables shared by the map, shop, minigame, records and movie
 * code. A [6] index is a CHALLENGE_CAPTAIN, a [4] index the difficulty and a
 * [5] index one of the five opponent captains, unless noted. */

#define CHALLENGE_MAP_NODE_COUNT 51

/* A node of the Challenge map. ChallengeState holds the live copy at 0x40EE. */
typedef struct ChallengeMapNode {
    /* 0x0 */ s16 index;
    /* 0x2 */ E(u8, CHALLENGE_CAPTAIN) area;    // captain whose area the node is in
    /* 0x3 */ u8 state;
    /* 0x4 */ u8 eventKind;                     // 0: a captain, 2: nothing
    /* 0x5 */ E(u8, CHALLENGE_CAPTAIN) captain; // 0xFF if none
    /* 0x6 */ u8 _6;
    /* 0x7 */ u8 _7;                            // 0xFF in every initial node
    /* 0x8 */ u8 _8[2];
} ChallengeMapNode; // size: 0xA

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

extern u8 challengeBowserJrCounterStart[4];         // starting value of ChallengeState 0x4418 and 0x4419
extern s16 challengeRandomEncounterChances[4][4];     // percent chances, [difficulty][ChallengeState 0x442B]
extern E(u8, MINI_GAME_ID) challengeMinigameIds[5];
extern s16 lbl_2_data_2E6C[4];
extern s16 challengeCaptainStepCues[6][3];     // animation length and the two sound cues, counted back from its end
extern Vec challengeMapNodePositions[CHALLENGE_MAP_NODE_COUNT];
extern Vec challengeMapExtraActorPositions[6];        // start positions of map actors 7-12
extern ChallengeMapObjectPlacement challengeMapObjectPlacements[42];
extern MovieCue challengeMovieCues[2][8]; // [captain is Bowser]
extern s32 recordsCharacterCameraPresets[32]; // menuCameraPresets index - 2
extern ChallengeMapObjectPlacement recordsMapObjectPlacements[4];
extern s16 challengeShopItemIsStarItem[CHALLENGE_SHOP_ITEM_COUNT]; // 1 for the captains' star items
extern E(s16, CHAR_ID) challengeShopItemCharacters[CHALLENGE_SHOP_ITEM_COUNT];
extern s16 challengeShopItemIsEquippable[CHALLENGE_SHOP_ITEM_COUNT]; // 1 for the items used one at a time
extern s16 challengeShopItemPrices[CHALLENGE_SHOP_ITEM_COUNT][4]; // [item][difficulty]
extern f32 challengeMinigameScoreCoins[5][3]; // coins per point after a win, [opponent][_3A]
extern s32 challengeMinigameWinCoins[5][3];   // coins added to that
extern s32 challengeMinigameLossCoins[5][3];  // coins after a loss
extern s32 challengeToyFieldLossCoins;
extern s32 challengeMapObjectCoins;
extern E(s16, CHAR_ID) challengeUnlockedCharacters[6];
extern s16 yesNoPromptStyles[10];       // window style of each prompt kind (work byte 0x72B6)
extern s16 challengeOpponentPatrolLengths[5];        // length of each challengeOpponentPatrolNodes row
extern s16 *challengeOpponentPatrolNodes[5];       // map nodes an opponent walks between
extern s32 challengeCaptainWinVoices[7];        // menu sound IDs, by captain; [6] is Bowser Jr.
extern s32 challengeCaptainLossVoices[7];        // menu sound IDs, by captain; [6] is Bowser Jr.
extern ChallengeMapAnim challengeMapAnims[10];
extern E(u8, STADIUM_ID) challengeCaptainStadiums[7];
extern u8 challengeCaptainUnlockIndex[6];         // index into GameInitVariables.characterUnlocked
extern E(u8, CHAR_ID) challengeMapActorCharacters[13]; // character of each map actor
extern u8 challengeCaptainPortraits[6];         // portrait on the transition screen
extern E(s16, CHALLENGE_CAPTAIN) challengeAreaOrder[6][6]; // [captain][stage]
extern s16 challengeMapNodeLinks[CHALLENGE_MAP_NODE_COUNT][4]; // [node][up, down, left, right]
extern s16 challengeMapStartNodes[6];
extern s16 challengeMapOpponentNodes[5];
extern s16 challengeOpponentSideNodes[5];
extern s16 bowserJrStartNodesEast[2];        // Bowser Jr.'s start node, picked at random
extern s16 bowserJrStartNodesWest[2];        // Bowser Jr.'s start node, picked at random
extern f32 challengeCaptainRadii[6];        // player captain's collision radius
extern f32 challengeMapActorRadii[8];        // collision radius by map actor
extern f32 challengeCaptainExtraRadii[6];        // added to challengeCaptainRadii in a wider check
extern f32 challengeCaptainWalkSpeeds[6];
extern f32 challengeMapObjectRadius;           // map object collision radius
extern u8 challengeStartingOpenAreas[6][9];      // starting value of ChallengeState 0x440C
extern ChallengeMapNode challengeMapNodes[6][CHALLENGE_MAP_NODE_COUNT];

#endif // !__MENUS_CHALLENGE_CHALLENGE_TABLES_H_
