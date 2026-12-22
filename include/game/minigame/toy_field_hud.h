#ifndef __GAME_MINIGAME_TOY_FIELD_HUD_H_
#define __GAME_MINIGAME_TOY_FIELD_HUD_H_

#include "mssbTypes.h"

void toyFieldHud_offScreenCharactersUpdate(void);
// Reel stages in g_Minigame.toyField_reelHudStage, toyFieldHud_slotMachine.
typedef enum _TOY_FIELD_REEL_HUD_STAGE {
    TOY_FIELD_REEL_HUD_STAGE_SPINNING,
    TOY_FIELD_REEL_HUD_STAGE_SLOWING,
    TOY_FIELD_REEL_HUD_STAGE_STOPPING,
    TOY_FIELD_REEL_HUD_STAGE_STOPPED,
} TOY_FIELD_REEL_HUD_STAGE;

void toyFieldHud_offScreenCharactersInit(void);
void minigame_pointsTally(void);
void minigameHud_finalScores(void);
void toyFieldHud_pointsChange(void);
void toyField_updateScoreHud(void);
u32 toyFieldHud_shouldHideScore(void);
void minigameHud_atBatScores(void);
u32 minigameHud_shouldHideAtBatScores(void);
void toyFieldHud_slotMachine(void);
void toyFieldHud_stealFromOne(void);
void toyFieldHud_swapPoints(void);
void toyFieldHud_stealFromAll(void);
void toyFieldHud_runsScoredBannerUpdate(void);
void toyFieldHud_runsScoredBannerInit(void);
void toyFieldHud_allPanelsBonusUpdate(void);
void toyFieldHud_allPanelsBonusInit(void);
void toyFieldHud_coinsX2Update(void);
void toyFieldHud_coinsX2Init(void);
void toyFieldHud_turnCounterUpdate(void);
void toyFieldHud_turnCounterInit(void);
void toyFieldHud_ballResultBannerUpdate(void);
void toyFieldHud_ballResultBannerInit(void);
void toyField_hud_scores_BallsStrikesOuts(void);
void toyFieldHud_updateMenus(void);
void toyfield_drawHud(void);

#endif // !__GAME_MINIGAME_TOY_FIELD_HUD_H_
