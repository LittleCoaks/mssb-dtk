#ifndef __GAME_MINIGAME_TOY_FIELD_H_
#define __GAME_MINIGAME_TOY_FIELD_H_

#include "mssbTypes.h"
#include "main/system/video_rate.h"

typedef enum _TOY_FIELD_SLOT_EVENT {
    TOY_FIELD_SLOT_EVENT_STEAL_FROM_ALL = 0,
    TOY_FIELD_SLOT_EVENT_1 = 1,
    TOY_FIELD_SLOT_EVENT_BASES_LOADED = 2,
    TOY_FIELD_SLOT_EVENT_STEAL_FROM_ONE = 3,
    TOY_FIELD_SLOT_EVENT_STEAL_FROM_LEADER = 4,
    TOY_FIELD_SLOT_EVENT_SWAP_POINTS = 5,
    TOY_FIELD_SLOT_EVENT_ALL_HITS = 6,
    TOY_FIELD_SLOT_EVENT_LOSE_POINTS = 7,
    TOY_FIELD_SLOT_EVENT_OUT = 8
} TOY_FIELD_SLOT_EVENT;

/*foul	1
caught	2
groundRuleDouble	4
homerun	6	*/
typedef enum _TOY_FIELD_RESULT {
    TOY_FIELD_RESULT_NONE = 0, // no result yet (turnResult and ballResult start at 0)
    TOY_FIELD_RESULT_FOUL = 1,

    TOY_FIELD_RESULT_CAUGHT = 2,
    TOY_FIELD_RESULT_SINGLE = 3, // 3..6 advance runners (result - 2) bases
    TOY_FIELD_RESULT_GROUND_RULE_DOUBLE = 4,
    TOY_FIELD_RESULT_TRIPLE = 5,
    TOY_FIELD_RESULT_HOMERUN = 6,
    TOY_FIELD_RESULT_WALK = 7,
    TOY_FIELD_RESULT_HIT_BY_PITCH = 8,
    TOY_FIELD_RESULT_COIN_PANEL_1 = 9,
    TOY_FIELD_RESULT_COIN_PANEL_2 = 10,
    TOY_FIELD_RESULT_SLOT_MACHINE = 11,
    TOY_FIELD_RESULT_ALL_PANELS_HIT = 12
} TOY_FIELD_RESULT;

// toyField_allPanelsBonusState: the all-panels bonus, awarded when every panel is lit.
typedef enum _TOY_FIELD_ALL_PANELS_BONUS {
    TOY_FIELD_ALL_PANELS_NONE = 0,
    TOY_FIELD_ALL_PANELS_START = 1,
    TOY_FIELD_ALL_PANELS_COUNTING = 2,
    TOY_FIELD_ALL_PANELS_DONE = 3,
} TOY_FIELD_ALL_PANELS_BONUS;

// toyField_runsAwardState: the runs points for a hit, shown as a banner.
typedef enum _TOY_FIELD_RUNS_AWARD {
    TOY_FIELD_RUNS_AWARD_NONE = 0,
    TOY_FIELD_RUNS_AWARD_START = 1,
    TOY_FIELD_RUNS_AWARD_AWARDED = 2,
    TOY_FIELD_RUNS_AWARD_BANNER_DONE = 3,
} TOY_FIELD_RUNS_AWARD;

// toyField_slotStage. Value 1 is used by the slot code but its meaning is not known, so it has no name here.
typedef enum _TOY_FIELD_SLOT_STAGE {
    TOY_FIELD_SLOT_SPINNING = 0,
    TOY_FIELD_SLOT_APPLY_EVENT = 2,
    TOY_FIELD_SLOT_EVENT_APPLIED = 3,
} TOY_FIELD_SLOT_STAGE;

// Reel stages in g_Minigame.toyField_reelHudStage, toyFieldHud_slotMachine.
typedef enum _TOY_FIELD_REEL_HUD_STAGE {
    TOY_FIELD_REEL_HUD_STAGE_SPINNING,
    TOY_FIELD_REEL_HUD_STAGE_SLOWING,
    TOY_FIELD_REEL_HUD_STAGE_STOPPING,
    TOY_FIELD_REEL_HUD_STAGE_STOPPED,
} TOY_FIELD_REEL_HUD_STAGE;

// Symbols on each slot machine reel. A reel's position wraps after the last one.
#define TOY_FIELD_REEL_SYMBOL_COUNT 7

// toyField_reelState[i] for each slot machine reel. STOPPED is set in toy_field_hud.c when the reel lands.
typedef enum _TOY_FIELD_REEL_STATE {
    TOY_FIELD_REEL_SPINNING = 0,
    TOY_FIELD_REEL_SLOWING = 1,
    TOY_FIELD_REEL_STOPPING = 2,
    TOY_FIELD_REEL_STOPPED = 3,
} TOY_FIELD_REEL_STATE;

void toyField_updateAllPanelsBonus(void);
void toyField_applySlotEvent(void);
void toyFieldPickEventTargets(void);
void toyField_startSlotMachine(void);
void toyFieldUpdateCoins(void);
void toyFieldSpawnCoins(int count, int type);
void toyField_processBallResult(void);
void toyFieldApplyBallResult(void);
void processToyFieldBallState(void);
void toyFieldPostMenuInput(void);
void toyFieldPostMenu(void);
void toyFieldPauseMenuInput(void);
void toyFieldPause(void);
void toyFieldWaitForPause(void);
void toyFieldCheckForPause(void);
void toyField_endOfGame(void);
void toyFieldInningTransition(void);
void toyFieldFinishTurn(void);
void toyFieldLiveBallOutcome(void);
void toyFieldLiveBall(void);
void toyFieldAtBatOutcome(void);
void toyField_resetPlayStructs(void);
void toyFieldAtBat(void);
void toyFieldAwardPoints(int type);
void minigameCalculateRankings(void);
void toyFieldEndTurn(void);
void toyField_prepareNextPitch(void);
void initializeMinigameData(void);
void toyFieldAssignTurnRoles(void);
void toyFieldTransitionPrepareNextPlay(void);
void toyFieldTransitionToMinigameStart(void);
void toyFieldGameStartMovie(void);
void toyFieldSetupOpponents(void);
void toyFieldApplyGameSettings(void);
void toyFieldWaitForCharacterLoad(void);
void toyFieldInit(void);
void toyfieldSimulation(void);

extern u8 minigamePauseMenuActions[20];
extern u8 postMinigameMenuActions[16];
extern u8 mapping_minigame_Stadium[8];
extern u8 minigameHandednessModes[8];
extern u8 minigameParticipantCounts[36];
extern u8 minigameChallengeOpponentCounts[8];
extern u8 minigameChallengeOpponentPools[EU_VALUE(49, 44)];
extern u8 minigameChallengeAIStrength[8];
extern s16 toyField_reelSymbols[3][TOY_FIELD_REEL_SYMBOL_COUNT];
extern s16 toyField_coinLifetimeFrames[VIDEO_RATES][4];
extern s16 minigameTuningConstants[VIDEO_RATES][9];

extern u8 aILevel[4];
extern f32 toyFieldFielderStartCoords[3][2];

#endif // !__GAME_MINIGAME_TOY_FIELD_H_
