#ifndef __GAME_REPLAY_REPLAY_INPUTS_H_
#define __GAME_REPLAY_REPLAY_INPUTS_H_

#include "mssbTypes.h"
#include "game/ball/ball_types.h"
#include "game/batting/batter_types.h"
#include "game/match_setup/ai_types.h"
#include "game/match_setup/game_logic_types.h"
#include "game/match_setup/match_flow.h"
#include "game/math/vectors.h"
#include "game/pitching/pitcher_types.h"
#include "game/stats/at_bat_types.h"
#include "game/stats/score_types.h"

typedef struct {
    /* 0x0000 */ VecXZ landingSpotLocation;
    /* 0x0008 */ VecXZ ballPickedUpCaught;
    /* 0x0010 */ VecXYZ deadballLastLoc;
    /* 0x001C */ s16 hitVerticalAngle;
    /* 0x001E */ sAng hitHorizontalAngle;
    /* 0x0020 */ s16 hitHorizontalPower;
    u8 _pad_0022[2];
    /* 0x0024 */ s32 playFrameCounter;
    /* 0x0028 */ s16 recordedFrames;
    /* 0x002A */ s16 battingTeamScore;
    /* 0x002C */ s16 battingTeamScoreAtStartOfPlay;
    /* 0x002E */ s16 runsScoredThisPlay;
    /* 0x0030 */ s16 fieldingTeamScore;
    /* 0x0032 */ s16 prevAtBatResult; // AT_BAT_RESULT
#if VERSION >= VERSION_JP // the demos do not keep the batter animation time for replays
    /* 0x0034 */ s16 batterAnimFramesLeft;
#endif
    /* 0x0036 */ u8 replayInd;
    /* 0x0037 */ u8 atBatPitchThrown;
    /* 0x0038 */ u8 snapshotState; // 0 none, 1 requested, 2 taken
    /* 0x0039 */ E(u8, REPLAY_PENDING_STATE) replayPending;
    /* 0x003A */ u8 always0_loopReplayInd; // nonzero would restart the replay when it ends
    /* 0x003B */ u8 unused_playEndHandledInd; // read by the Japanese demo only
    /* 0x003C */ u8 replayReason;
    /* 0x003D */ u8 replayArg;
    /* 0x003E */ u8 replayScenesEnabled; // set to 1 when a play starts and never cleared
    /* 0x003F */ u8 replayPort[2];
    /* 0x0041 */ u8 _0041[0x4634 - 0x41];   // not yet labelled
} g_Stats_s; // size: 0x4634

// 0x8088a7e4

// g_Stats.replayReason: what the replay shows, chosen by determineIfReplayShouldPlay. Picks the camera scene.
typedef enum _REPLAY_REASON {
    /* 0x0 */ REPLAY_REASON_NONE,
    /* 0x1 */ REPLAY_REASON_OTHER, // the match camera, no scene. replayArg may hold the original reason.
    /* 0x2 */ REPLAY_REASON_HOME_RUN,
    /* 0x3 */ REPLAY_REASON_RBI_HIT,
    /* 0x4 */ REPLAY_REASON_RBI_HIT_BATTER_SAFE, // and the inning goes on
    /* 0x5 */ REPLAY_REASON_SAC_FLY,
    /* 0x6 */ REPLAY_REASON_STRIKEOUT,
    /* 0x7 */ REPLAY_REASON_BIG_CATCH,
    /* 0x8 */ REPLAY_REASON_BIG_FORCE_OUT,     // stored as OTHER
    /* 0x9 */ REPLAY_REASON_WALK_OFF_HOME_RUN, // stored as HOME_RUN
    /* 0xA */ REPLAY_REASON_10,                // never chosen; handled like RBI_HIT
    /* 0xB */ REPLAY_REASON_WALK_OFF_SAC_FLY,
    /* 0xC */ REPLAY_REASON_12, // never chosen; handled like OTHER
    /* 0xD */ REPLAY_REASON_LONG_HOME_RUN, // homeRunClassification 1
} REPLAY_REASON;

void useReplayInputs(void);
void replaceGameStructs_postReplay(int resetCameraInd);
void replay_saveLiveState(void);
void replay_start(int alreadyReplayingInd);
void determineIfReplayShouldPlay(void);
void fn_3_7C190(void);
BOOL checkReplaySkipButton(void);

// Game state defined in replay_inputs.c.
extern InMemPitcherType g_Pitcher;
extern InMemBallType g_Ball;
extern InMemBatterType g_Batter;
extern GameControlsStruct g_GameLogic;
extern AIStruct g_AiLogic;
extern inMemBallsStrikesOuts g_BallsStrikesOuts;
extern g_Stats_s g_Stats;
extern GameScoresControlsStruct g_Scores;

extern SimulationControl g_SimulationControl;

#endif // !__GAME_REPLAY_REPLAY_INPUTS_H_
