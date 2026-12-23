#ifndef __GAME_MINIGAME_MINIGAME_HUD_H_
#define __GAME_MINIGAME_MINIGAME_HUD_H_

#include "mssbTypes.h"

// Shared scene states (scene->state) for HUD scenes with a setup step and then an update step.
typedef enum _MINIGAME_HUD_STATE {
    MINIGAME_HUD_STATE_SETUP,
    MINIGAME_HUD_STATE_UPDATE,
} MINIGAME_HUD_STATE;

/* The part that every HUD scene has in common. Each screen has its own struct, which starts with these fields and adds its own state. */
typedef struct MinigameHudScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
} MinigameHudScene;

// The scene of minigameHudResultsScene. The state is MINIGAME_RESULTS_STATE.
typedef struct MinigameResultsHudScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 holdReached;     // 1 from the hold state on; the results framework waits for it
    /*0x1A*/ u16 closeRequested;  // set by the results framework when the player continues
    /*0x1C*/ u16 state;
    /*0x1E*/ u8 _1E[0x24 - 0x1E];
    /*0x24*/ s16 shownValues[8];  // the eight numbers as they count up
} MinigameResultsHudScene;

// minigame_pointsTally. state is TOY_FIELD_POINTS_TALLY_STATE. isGrandPrix is 1 for the grand prix
// tally and 0 for the inning tally. tallyPhase is 0 at the start of a grand prix tally, 1 once the last
// grand prix round is reached, and 2 for the inning tally. totalsApplied is 1 once the grand prix
// totals include this round. stepFrames counts frames within one highlight or tally step.
typedef struct {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 isGrandPrix;
    /*0x1A*/ u8 _1A[0x2];
    /*0x1C*/ u16 state;
    /*0x1E*/ u16 tallyPhase;
    /*0x20*/ u16 totalsApplied;
    /*0x22*/ u16 stepFrames;
} ToyFieldPointsTallyScene;

void mm_DrawResultCode(void);
void mm_EncodeResultCode(u8* out, u8* raw, u8 seed, u8 key);
u16 mm_Crc16(u8* data, u32 len);
void minigameHudStartGrandPrixRoulette(void);
void minigameHudGrandPrixRoulette(void);
void minigameHud_startPointsTally(void);
void minigameHudPiranhaPanicScoreboard(void);
void minigameHudStarDashScoreboard(void);
void minigameHudCcsTargetMarkers(void);
void minigameHudCcsScoreboard(void);
void minigameHudCcsSyncDisplayedPoints(void);
void minigameHudCcsAddGemPoints(int player, int bonus);
void minigameHudBarrelBatterBombBarrel(void);
void minigameHudBarrelBatterBarrelsHit(void);
void minigameHudBarrelBatterPoints(void);
void minigameHudBarrelBatterChargeMeter(void);
void minigameHudWallBallBowserPenalty(void);
void minigameHudWallBallPointsPopup(void);
int minigameHudWallBallHitPoints(void);
void minigameHudWallBallTurnsRemaining(void);
void minigameHudWallBallScoreboard(void);
void minigameHudBodPitchRoulette(void);
void minigameHudBodDistance(void);
void minigameHudBodHomeRunPoints(void);
void minigameHudBodStreakBonus(void);
void minigameHudBodKingBombBonus(void);
void minigameHudBodStreak(void);
void minigameHudPlayerMarkers(void);
void minigameHudTimer(void);
void minigameHudRoundCounter(void);
void minigameHudPitchesRemaining(void);
void minigameHudTargetPoints(void);
u32 minigameHudShouldRemove(void);
u32 minigameHudSeekRecordFrame(void* scene, int handle, u32 targetFrame);
u32 minigameHudAnyRecordPlaying(void* scene);
void minigameHudStartMovie(void);
void minigameHudEventBannerUpdate(void);
void minigameHudEventBannerInit(void);
void minigameHudHelpUpdate(void);
void minigameHudHelpInit(void);
void minigameHudHighScoreTable(void);
void minigameHudResultsScene(void);
void minigameHudPauseHelpBannerUpdate(void);
void minigameHudPauseHelpBannerInit(void);
void minigameHudResultBannerUpdate(void);
void minigameHudResultBannerInit(void);
void minigameHudGraphics0x27(void);
void minigameHudEndGameGraphics(void);
void minigameHudSelectMenuUpdate(void);
void minigameHudSelectMenuInit(void);
void minigameHudChallengeDifficultyUpdate(void);
void minigameHudChallengeDifficultyInit(void);
void minigameHudDifficultyUpdate(void);
void minigameHudDifficultyInit(void);
void minigameHudExtraOpponentUpdate(void);
void minigameHudExtraOpponentInit(void);
void minigameHudCharSelectUpdate(void);
void minigameHudCharSelectInit(void);
void minigameHudSelectInfoUpdate(void);
void minigameHudSelectInfoInit(void);
void minigameHudBannerUpdate(void);
void minigameHudBannerInit(void);
void minigameHudSpawnPiranhaPanic(void);
void minigameHudSpawnStarDash(void);
void minigameHudSpawnChainChompSprint(void);
void minigameHudSpawnBarrelBatter(void);
void minigameHudSpawnWallBall(void);
void minigameHudSpawnBobombDerby(void);
void minigameHudMenuGraphics(void);
void minigameHudSpawnScenes(void);

#endif // !__GAME_MINIGAME_MINIGAME_HUD_H_
