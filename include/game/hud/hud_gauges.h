#ifndef __GAME_HUD_HUD_GAUGES_H_
#define __GAME_HUD_HUD_GAUGES_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

// Texture state of one ball, strike or out light, passed to setUIPartTextureFromElement.
typedef enum _BALL_STRIKE_OUT_LIGHT {
    BALL_STRIKE_OUT_LIGHT_STRIKE_ON,
    BALL_STRIKE_OUT_LIGHT_BALL_ON,
    BALL_STRIKE_OUT_LIGHT_OUT_ON,
    BALL_STRIKE_OUT_LIGHT_OFF
} BALL_STRIKE_OUT_LIGHT;

void chargeGaugeHud_update(void);
void chargeGaugeHud_init(void);
void pitchChargeGaugeHud_update(void);
void pitchChargeGaugeHud_init(void);
void onBaseChemLinkHud_update(void);
void draw_OnBaseChemLinks(void);
void draw_ongoingStarGaugeHud(void);
void draw_initStarGaugeHud(void);
void scoreInningHud_setScoreDigits(DrawingSceneStruct* node);
void scoreInningHud_update(void);
void draw_ScoreInningHud(void);
void updateBallStrikeOutHud(DrawingSceneStruct* node);
void update_BallStrikeOutHud(void);
void init_BallStrikeOutHud(void);
void matchHudDrawingControl(void);

#endif // !__GAME_HUD_HUD_GAUGES_H_
