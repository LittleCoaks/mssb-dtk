#ifndef __GAME_MINIGAME_BARREL_BATTER_H_
#define __GAME_MINIGAME_BARREL_BATTER_H_

#include "mssbTypes.h"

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
void unused_BarrelBatterRelated(void);
void bB_chooseBombBarrel_dropNewBarrels(void);
void bB_collapseBlownUpBarrels(void);
E(u8, BOOL) bB_noBarrelsBeingReplaced(void);
void bB_propagateBlowUpInRow(int barrelIndex);
void bB_likelyReplaceBlownUpBarrels(int barrelIndex);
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
void bB_playStartSound(void);
void bB_LoadGame(void);
void bB_dropFallingBarrels(void);
void barrelBatterSwitcher(void);

#endif // !__GAME_MINIGAME_BARREL_BATTER_H_
