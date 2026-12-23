#ifndef __GAME_REPLAY_REPLAY_INPUTS_H_
#define __GAME_REPLAY_REPLAY_INPUTS_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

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
