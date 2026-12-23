#ifndef __GAME_MINIGAME_BARREL_BATTER_H_
#define __GAME_MINIGAME_BARREL_BATTER_H_

#include "mssbTypes.h"
#include "game/math/vectors.h"

typedef enum _BB_BARREL_STATE {
    BB_BARREL_STATE_EMPTY = 0,
    BB_BARREL_STATE_DROPPING = 1,
    BB_BARREL_STATE_NEUTRAL = 2,
    BB_BARREL_STATE_READY_TO_BLOW_UP = 3,
    BB_BARREL_STATE_BLOWN_UP = 4
} BB_BARREL_STATE;

typedef enum _BB_BARREL_COLOUR {
    BB_BARREL_COLOUR_RED = 0,
    BB_BARREL_COLOUR_BLUE = 1,
    BB_BARREL_COLOUR_YELLOW = 2,
    BB_BARREL_COLOUR_BROWN = 3
} BB_BARREL_COLOUR;

typedef struct _BB_barrelStruct {
    /*0x000*/ VecXYZ currentPos;
    /*0x00C*/ VecXYZ desiredPos;
    /*0x018*/ VecXYZ posAtStartOfTurn;
    /*0x024*/ f32 bounceVelocityY;
    /*0x028*/ f32 bounceFloorY; // where the bounce ends
    /*0x02C*/ s16 animationCounter;
    /*0x02E*/ s16 delayUntilBlownUp;
    /*0x030*/ E(u8, BB_BARREL_STATE) barrelState;
    /*0x031*/ E(u8, BB_BARREL_COLOUR) barrelColour;
    /*0x032*/ E(u8, BOOL) bouncingInd;
    /*0x033*/ u8 pad;
} BB_barrelStruct; // size: 0x34

// The barrel batter pitch values. The Bob-omb Derby roulette uses these values too.
typedef enum _BARREL_BATTER_PITCH_NUM {
    BARREL_BATTER_PITCH_NUM_MUSHROOM,
    BARREL_BATTER_PITCH_NUM_FLOWER,
    BARREL_BATTER_PITCH_NUM_STAR,
    BARREL_BATTER_PITCH_NUM_KING,
    BARREL_BATTER_PITCH_NUM_FIRE,
} BARREL_BATTER_PITCH_NUM;

typedef struct {
    E(u8, BB_BARREL_STATE) state;
    E(u8, BB_BARREL_COLOUR) colour;
} BB_SimBarrel;

void bB_clearAIControlled(void);
void bB_AI(void);
BOOL bB_areAllBarrelsNeutral(void);
void bB_AI_setSwingVariables(void);
int bB_AI_compareCandidates(const void *a, const void *b);
void bB_scoreEachBarrelChoice(s8 *barrelsCleared, s16 *scores, u8 chainBonusInd);
u8 bB_countConnectedBarrels(BB_SimBarrel *barrels, s8 barrelIndex, u8 colour);
void bB_clearAIInputs(void);
void bB_awardBarrelPoints(void);
void bB_chooseBombBarrel_dropNewBarrels(void);
void bB_collapseBlownUpBarrels(void);
E(u8, BOOL) bB_noBarrelsBouncing(void);
void bB_bounceBarrelAbove(int barrelIndex);
void bB_updateBarrelBounce(int barrelIndex);
void bB_blowUpBarrelWhenReady(int barrelIndex);
void bB_connectingBarrels(int barrelNum, int blowUpDelay, BOOL bombBarrelHitInd);
void bB_checkIfBarrelHitAndCalculateScore(void);
void bB_dropBarrel(int barrelIndex);
void bB_updateBarrels(void);
void bB_startDropAll(void);
void bB_resetBarrels(void);
void bB_refillBarrelsAfterTurn(void);
void barrelBatterLiveBallSubFun(void);
void bB_liveBallUpdate(void);
void bB_endTurnTransition(void);
void barrelBatterUpdateTurnOver(void);
void bB_AtBat(void);
void bB_resetPlayStructs(void);
void bB_inningTransition(void);
void bB_nextRoundOrPostgame(void);
void bB_endGame(void);
void barrelBatterTransitionToMainFunction(void);
void bB_prepareNextPitch(void);
void bB_startTurn(void);
void bB_nextRound(void);
void bB_TransitionToMinigameStart(void);
void bB_LoadGame(void);
void bB_dropFallingBarrels(void);
void barrelBatterSwitcher(void);

#endif // !__GAME_MINIGAME_BARREL_BATTER_H_
