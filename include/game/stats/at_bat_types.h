#ifndef __GAME_STATS_AT_BAT_TYPES_H_
#define __GAME_STATS_AT_BAT_TYPES_H_

// The count, and how at-bats and plays ended: inMemBallsStrikesOuts, StoredInningInfo and their enums.

#include "mssbTypes.h"

typedef struct {
    /* 0x00 */ int strikes;
    /* 0x04 */ int balls;
    /* 0x08 */ int outs;
    /* 0x0C */ int storedOuts;
    /* 0x10 */ int forcedOutToEndInningInd;
    /* 0x14 */ int howRunnerReachedBase;
    /* 0x18 */ s16 runnerIndexForEachOutThisPitch[3];
    /* 0x1E */ s16 pitcherChargedWithWalk; // -1 = the current pitcher (never set to another)
    /* 0x20 */ u8 GameControls_StrikeBallBitVector;
    /* 0x21 */ u8 unused_21;
} inMemBallsStrikesOuts; // size: 0x24

// g_BallsStrikesOuts.howRunnerReachedBase
typedef enum _REACHED_BASE {
    /* 0x0 */ REACHED_BASE_TBD,
    /* 0x1 */ REACHED_BASE_ON_HIT,
    /* 0x2 */ REACHED_BASE_ON_ERROR,
    /* 0x3 */ REACHED_BASE_FIELDERS_CHOICE_ERROR,
} REACHED_BASE;

typedef enum _AT_BAT_RESULT {
    /* 0x00 */ AT_BAT_RESULT_NONE,
    /* 0x01 */ AT_BAT_RESULT_STRIKEOUT,
    /* 0x02 */ AT_BAT_RESULT_WALK,
    /* 0x03 */ AT_BAT_RESULT_HIT_BY_PITCH,
    /* 0x04 */ AT_BAT_RESULT_OUT,
    /* 0x05 */ AT_BAT_RESULT_CAUGHT_LINE_DRIVE,
    /* 0x06 */ AT_BAT_RESULT_CAUGHT,
    /* 0x07 */ AT_BAT_RESULT_SINGLE,
    /* 0x08 */ AT_BAT_RESULT_DOUBLE,
    /* 0x09 */ AT_BAT_RESULT_TRIPLE,
    /* 0x0A */ AT_BAT_RESULT_HOME_RUN,
    /* 0x0B */ AT_BAT_RESULT_ERROR,
    /* 0x0C */ AT_BAT_RESULT_FIELDERS_CHOICE,
    /* 0x0D */ AT_BAT_RESULT_BUNT,
    /* 0x0E */ AT_BAT_RESULT_SAC_FLY,
    /* 0x0F */ AT_BAT_RESULT_DOUBLE_PLAY,
    /* 0x10 */ AT_BAT_RESULT_CAUGHT_FOUL,
} AT_BAT_RESULT;

// storedInningInfo.abResultFinal and abResultTemporary: the at-bat's result in more detail than
// AT_BAT_RESULT, which is a separate set of codes.
typedef enum _DETAILED_RESULT {
    /* 0x00 */ DETAILED_RESULT_NONE,
    /* 0x01 */ DETAILED_RESULT_GRAND_SLAM,
    /* 0x02 */ DETAILED_RESULT_THREE_RUN_HOME_RUN,
    /* 0x03 */ DETAILED_RESULT_TWO_RUN_HOME_RUN,
    /* 0x04 */ DETAILED_RESULT_SOLO_HOME_RUN,
    /* 0x05 */ DETAILED_RESULT_INSIDE_THE_PARK_HOME_RUN, // the ball stayed in the park and the batter scored
    /* 0x06 */ DETAILED_RESULT_RBI_TRIPLE,
    /* 0x07 */ DETAILED_RESULT_RBI_DOUBLE,
    /* 0x08 */ DETAILED_RESULT_RBI_SINGLE,
    /* 0x09 */ DETAILED_RESULT_RBI_INFIELD_SINGLE,
    /* 0x0A */ DETAILED_RESULT_RBI_HIT_BASE_PENDING, // a hit; the base the batter earns is not settled yet
    /* 0x0B */ DETAILED_RESULT_TRIPLE,
    /* 0x0C */ DETAILED_RESULT_DOUBLE,
    /* 0x0D */ DETAILED_RESULT_SINGLE,
    /* 0x0E */ DETAILED_RESULT_INFIELD_SINGLE,
    /* 0x0F */ DETAILED_RESULT_HIT_BASE_PENDING, // the same with no run in
    /* 0x10 */ DETAILED_RESULT_FIELDERS_CHOICE_ERROR, // howRunnerReachedBase is REACHED_BASE_FIELDERS_CHOICE_ERROR
    /* 0x11 */ DETAILED_RESULT_SAC_FLY,
    /* 0x12 */ DETAILED_RESULT_FLY_OUT, // caught, launch angle above 0xA0 (14 degrees)
    /* 0x13 */ DETAILED_RESULT_LINE_OUT, // caught, launch angle up to 0xA0
    /* 0x14 */ DETAILED_RESULT_FORCE_OUT_AT_OTHER_BASE, // a runner was forced out, then the relay to first was too late
    /* 0x15 */ DETAILED_RESULT_GROUND_OUT,
    /* 0x16 */ DETAILED_RESULT_GROUND_BALL_TRIPLE_PLAY, // finished by the third or fourth fielder to hold the ball
    /* 0x17 */ DETAILED_RESULT_TRIPLE_PLAY,
    /* 0x18 */ DETAILED_RESULT_GROUND_BALL_DOUBLE_PLAY, // one out, then the relay to first for the second
    /* 0x19 */ DETAILED_RESULT_DOUBLE_PLAY,
    /* 0x1A */ DETAILED_RESULT_FLY_OUT_DOUBLE_PLAY, // caught, and a runner was put out before getting back to his base
    /* 0x1B */ DETAILED_RESULT_UNUSED_1B, // never set
    /* 0x1C */ DETAILED_RESULT_BUNT_SINGLE, // bases empty or two outs
    /* 0x1D */ DETAILED_RESULT_BUNT_OUT, // bases empty or two outs
    /* 0x1E */ DETAILED_RESULT_SQUEEZE_BUNT_SCORED,
    /* 0x1F */ DETAILED_RESULT_SQUEEZE_BUNT_OUT_AT_HOME,
    /* 0x20 */ DETAILED_RESULT_SQUEEZE_BUNT_CAUGHT,
    /* 0x21 */ DETAILED_RESULT_BUNT_RUNNER_ADVANCED,
    /* 0x22 */ DETAILED_RESULT_BUNT_RUNNER_NOT_ADVANCED, // the bunt was caught, or a runner was out
    /* 0x24 */ DETAILED_RESULT_STRIKEOUT_SWINGING = 0x24,
    /* 0x25 */ DETAILED_RESULT_STRIKEOUT_LOOKING,
    /* 0x26 */ DETAILED_RESULT_STRIKEOUT_MISSED_BUNT,
    /* 0x27 */ DETAILED_RESULT_STRIKEOUT_FOUL_BUNT,
    /* 0x28 */ DETAILED_RESULT_UNUSED_28, // set for PICKOFF_STEAL_CODE_UNUSED_4, which never happens
    /* 0x2A */ DETAILED_RESULT_WALK = 0x2A,
    /* 0x2B */ DETAILED_RESULT_HIT_BY_PITCH,
    /* 0x2C */ DETAILED_RESULT_FOUL, // also a foul bunt with fewer than two strikes
} DETAILED_RESULT;

// storedInningInfo.playResultCode: how the runners' part of the play resolved.
typedef enum _PLAY_RESULT_CODE {
    /* 0x0 */ PLAY_RESULT_CODE_NONE,
    /* 0x1 */ PLAY_RESULT_CODE_SAC_FLY_SCORED,
    /* 0x2 */ PLAY_RESULT_CODE_OUTFIELD_CATCH_FOR_OUT,
    /* 0xB */ PLAY_RESULT_CODE_ALL_RUNNERS_SAFE = 0xB,
    /* 0xC */ PLAY_RESULT_CODE_PLAY_ONGOING,
    /* 0xD */ PLAY_RESULT_CODE_FIELDERS_CHOICE,
    /* 0xE */ PLAY_RESULT_CODE_FOUL_BUNT_TWO_STRIKES,
    /* 0xF */ PLAY_RESULT_CODE_0F,
} PLAY_RESULT_CODE;

// storedInningInfo.baserunnerTrackingState
typedef enum _BASERUNNER_TRACKING {
    /* 0x0 */ BASERUNNER_TRACKING_NOT_STARTED,
    /* 0x1 */ BASERUNNER_TRACKING_WAITING,
    /* 0x2 */ BASERUNNER_TRACKING_COMPLETE,
} BASERUNNER_TRACKING;

// storedInningInfo.runnerForcedCd
typedef enum _RUNNER_FORCE_CODE {
    /* 0x0 */ RUNNER_FORCE_CODE_NONE,
    /* 0x1 */ RUNNER_FORCE_CODE_FORCED_TO_ADVANCE,
    /* 0x2 */ RUNNER_FORCE_CODE_REACHED_NEXT_BASE,
} RUNNER_FORCE_CODE;

// storedInningInfo.runnersTargetedWhileBatterForceable: otherwise the runner
// indices the throw could still retire, written as decimal digits (1, 23, 123).
#define RUNNERS_TARGETED_UNINITIALIZED (-1)

#define RUNNERS_TARGETED_NONE 0
#define RUNNERS_TARGETED_NOT_THROWN_TO_BASE 5

// One catch recorded during the play.
typedef struct _PlayCatchRecord {
    /* 0x0 */ s8 fielderIndex;
    /* 0x1 */ s8 outsDuringPossession;
    /* 0x2 */ s8 baseStandingOn;
} PlayCatchRecord; // size: 0x3

typedef struct _StoredInningInfo {
    /* 0x00 */ E(s16, DETAILED_RESULT) abResultFinal;
    /* 0x02 */ E(s16, DETAILED_RESULT) abResultTemporary; // may still change while the play goes on
    /* 0x04 */ s16 situation; // sac fly / area of the field the ball went to
    /* 0x06 */ E(s16, DETAILED_RESULT) abResultFinalHistory[5]; // [0] = previous batter
    /* 0x10 */ PlayCatchRecord catches[5];
    /* 0x1F */ s8 fielderWithBallIndex;
    /* 0x20 */ s16 runnersTargetedWhileBatterForceable;
    /* 0x22 */ s8 batterResultBase;
    /* 0x23 */ s8 tentativeBatterBase; // negative until the batter reaches it
    /* 0x24 */ E(u8, PLAY_RESULT_CODE) playResultCode;
    /* 0x25 */ s8 nRunnersForcedOut;
    /* 0x26 */ u8 rbisWaitingToBeAddedToScore;
    /* 0x27 */ E(u8, BASERUNNER_TRACKING) baserunnerTrackingState;
    /* 0x28 */ E(u8, RUNNER_FORCE_CODE) runnerForcedCd[3];
    /* 0x2B */ u8 strikeBallDigits[7];
    /* 0x32 */ s16 batterIDStored;
    /* 0x34 */ s16 inningPitchesCompleted;
    /* 0x36 */ u8 atBatResultHistory[5]; // AT_BAT_RESULT, [0] = latest
    /* 0x3B */ u8 fielderWithBallIndexStored;
    /* 0x3C */ u8 rbisWaitingToBeAddedToScoreStored;
    /* 0x3D */ u8 storedOuts;
    /* 0x3E */ u8 consecutiveHits;
    /* 0x3F */ u8 consecutiveHits2;
    /* 0x40 */ u8 consecutiveWalks;
    /* 0x41 */ u8 consecutiveHBP;
    /* 0x42 */ u8 consecutiveWalksOrHBP;
    /* 0x43 */ u8 _43;
    /* 0x44 */ s16 timesThroughLineup[TEAMS_PER_GAME];
    /* 0x48 */ s16 _48[2];
    /* 0x4C */ s16 pitchersUsed[TEAMS_PER_GAME];
    /* 0x50 */ struct {
        s16 lastPitcher;
        s16 nABs;
    } pitching[TEAMS_PER_GAME];
    /* 0x58 */ struct {
        s16 leader;
        s16 points;
    } mvp[TEAMS_PER_GAME];
    /* 0x60 */ u8 nBattersThisInning;
    /* 0x61 */ u8 nBattersThisInning2;
    /* 0x62 */ u8 nBattersThisInning2Stored;
    /* 0x63 */ u8 noHitterTracker[TEAMS_PER_GAME];
    /* 0x65 */ u8 consecutiveStrikeouts[TEAMS_PER_GAME];
    /* 0x67 */ u8 consecutiveABsWithOuts[TEAMS_PER_GAME];
    /* 0x69 */ u8 lastAtBatHadRunnerInScoringPosition[TEAMS_PER_GAME][10];
    /* 0x7D */ u8 inningOfFirstRun;
    /* 0x7E */ u8 firstRunHalfInningBottomInd;
    /* 0x7F */ u8 inningOfLastTie;
    /* 0x80 */ u8 lastTieHalfInningBottomInd;
    /* 0x81 */ u8 timesTied;
    /* 0x82 */ u8 inningOfComeback;
    /* 0x83 */ u8 lastComebackHalfInningBottomInd;
    /* 0x84 */ u8 comebackCount; // times a team went from behind or level to ahead within its half inning
    /* 0x85 */ u8 inningOfTieBroken;
    /* 0x86 */ u8 halfInningOfTieBroken;
    /* 0x87 */ u8 tiesBroken; // times a team broke a tie that stood when its half inning began
    /* 0x88 */ u8 inningOfGoAheadRun;
    /* 0x89 */ u8 halfInningOfGoAheadRun;
    /* 0x8A */ u8 walkOffInning; // inning in which the home team won with its last at bat, 0 when it did not
    /* 0x8B */ u8 _8B;
} StoredInningInfo; // size: 0x8C

#endif // !__GAME_STATS_AT_BAT_TYPES_H_
