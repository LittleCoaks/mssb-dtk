#ifndef __GAME_HUD_HUD_GAUGES_H_
#define __GAME_HUD_HUD_GAUGES_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

void chargeGaugeHud_update(void);
void chargeGaugeHud_init(void);
void pitchChargeGaugeHud_update(void);
void pitchChargeGaugeHud_init(void);
void onBaseChemLinkHud_update(void);
void draw_OnBaseChemLinks(void);
void draw_ongoingStarGuageHud(void);
void draw_initStarGuageHud(void);
void scoreInningHud_setScoreDigits(DrawingSceneStruct* node);
void scoreInningHud_update(void);
void draw_ScoreInningHud(void);
void updateBallStrikeOutHud(DrawingSceneStruct* node);
void update_BallStrikeOutHud(void);
void init_BallStrikeOutHud(void);
void matchHudDrawingControl(void);

#endif // !__GAME_HUD_HUD_GAUGES_H_
