#ifndef __GAME_MINIGAME_WALL_BALL_H_
#define __GAME_MINIGAME_WALL_BALL_H_

#include "mssbTypes.h"
#include "game/math/vectors.h"

typedef enum _WALL_BALL_WALL_STATE {
    WALL_BALL_WALL_STATE_NONE = 0,
    WALL_BALL_WALL_STATE_DROPPING_IN = 1,
    WALL_BALL_WALL_STATE_SLIDING_FORWARD = 2,
    WALL_BALL_WALL_STATE_STANDING = 3,
    WALL_BALL_WALL_STATE_BROKEN = 4,
    WALL_BALL_WALL_STATE_BREAK_ANIM = 5
} WALL_BALL_WALL_STATE;

typedef enum _WALL_BALL_WALL_KIND {
    WALL_BALL_WALL_KIND_NORMAL = 0,
    WALL_BALL_WALL_KIND_BOWSER = 1,
    WALL_BALL_WALL_KIND_NOTE_BLOCK = 2
} WALL_BALL_WALL_KIND;

typedef struct _WallBallWall {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ VecXYZ targetPos;
    /*0x18*/ f32 tiltAngle; // wobble after a hit that does not break the wall
    /*0x1C*/ f32 tiltVelocity;
    /*0x20*/ f32 tiltAcceleration;
    /*0x24*/ s16 strength; // pitch power still needed to break it
    /*0x26*/ s16 _26;
    /*0x28*/ E(u8, WALL_BALL_WALL_STATE) state;
    /*0x29*/ E(u8, WALL_BALL_WALL_KIND) kind;
    /*0x2A*/ u8 row; // 0 = nearest the pitcher
    /*0x2B*/ u8 _2B;
} WallBallWall; // size: 0x2C

/*calculateNewWalls	0
dropInNewWalls	1
pitchOrWaitingForPitch	2	*/

typedef enum _WALL_BALL_GAME_STATE {
    WALL_BALL_GAME_STATE_CALCULATE_NEW_WALLS = 0,
    WALL_BALL_GAME_STATE_DROP_IN_NEW_WALLS = 1,
    WALL_BALL_GAME_STATE_PITCH_OR_WAITING_FOR_PITCH = 2
} WALL_BALL_GAME_STATE;

typedef enum _WALL_BALL_AI_STATE {
    WALL_BALL_AI_STATE_CALCULATE_PITCH = 0,
    WALL_BALL_AI_STATE_WAIT_FOR_PITCH = 1,
    WALL_BALL_AI_STATE_PERFECT_PITCH = 2,
    WALL_BALL_AI_STATE_PERFECT_PITCH_FILL_BAR = 3,
    WALL_BALL_AI_STATE_OVERCHARGE = 4,
    WALL_BALL_AI_STATE_OVERCHARGE_HOLD_A = 5,
    WALL_BALL_AI_STATE_CHARGE_PITCH = 6,
    WALL_BALL_AI_STATE_CHARGE_PITCH_CHARGE_UP_BAR = 7,
    WALL_BALL_AI_STATE_CURVE_BALL = 8,
    WALL_BALL_AI_STATE_UNKNOWN_9 = 9
} WALL_BALL_AI_STATE;

typedef enum _WALL_BALL_AI_THROW_TYPE {
    WALL_BALL_AI_THROW_TYPE_PERFECT = 0,
    WALL_BALL_AI_THROW_TYPE_OVERCHARGE = 1,
    WALL_BALL_AI_THROW_TYPE_CHARGE = 2,
    WALL_BALL_AI_THROW_TYPE_CURVE_BALL = 3
} WALL_BALL_AI_THROW_TYPE;

void wallBallMultiplayer_AIControl(void);
void wallBallClearAIControlled(void);
void wallBallAIPitches(void);
void wallBallClearInputs(void);
void wallBallUpdateCoins(void);
void wallBallCalc_WallsBroken(void);
void wallBallUpdateWallWobble(void);
void wallBallBounceBallOffWall(void);
void wallBallHandleWallHit(void);
void wallBallDropInNewWalls(void);
void wallBallCalculateNewWalls(void);
int wallBallCompareWalls(const void* first, const void* second);
void wallBallUpdateWalls(void);
void wallBallRotatePitchers(int force);
void wallBallEndTurn(void);
void wallBallTurnOverCountdown(void);
void wallBallCalculatePointsAndEndTurn(void);
void wallBallAtBat(void);
void wallBallRoundIntro(void);
void wallBallPostgame(void);
void wallBallCheckRoundsLeft(void);
void wallBallResetPlayState(void);
void wallBallPrepareNextPitch(void);
void wallBallPrepareNextBatter(void);
void wallBallStartRound(void);
void wallBallTransitionToMinigameStart(void);
void wallBallInitializeValues(void);
void wallBallEmptyHook(void);
void wallBallSituationSwitcher(void);

#endif // !__GAME_MINIGAME_WALL_BALL_H_
