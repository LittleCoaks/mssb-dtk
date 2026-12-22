#ifndef __GAME_BATTING_STAR_EFFECT_STAGE_H_
#define __GAME_BATTING_STAR_EFFECT_STAGE_H_

/* Stage of a captain star swing or star pitch effect. Stage 0 is before the ball is hit,
 * 1 is after the hit, and 2 is a star swing that started during the live-ball scene. */
typedef enum _STAR_EFFECT_STAGE {
    STAR_EFFECT_STAGE_BEFORE_HIT = 0,
    STAR_EFFECT_STAGE_AFTER_HIT = 1,
    STAR_EFFECT_STAGE_LIVE_BALL = 2,
} STAR_EFFECT_STAGE;

// Star effect values are fixed point, scaled by 100000.
#define STAR_FIXED_POINT_SCALE 100000.0f

#endif // !__GAME_BATTING_STAR_EFFECT_STAGE_H_
