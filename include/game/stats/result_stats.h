#ifndef __GAME_STATS_RESULT_STATS_H_
#define __GAME_STATS_RESULT_STATS_H_

#include "mssbTypes.h"

// g_Scores.winnerCd is an index into g_Scores.scores: side 0 is the side that bats in the top half of an inning,
// side 1 the side that bats in the bottom half. Which team is home is not settled here.
typedef enum _WINNER_CD {
    WINNER_CD_NONE = -1,
    WINNER_CD_SIDE_0 = 0,
    WINNER_CD_SIDE_1 = 1,
    WINNER_CD_TIE = 2,
} WINNER_CD;

// storedInningInfo.noHitterTracker for the fielding team: a no-hitter in progress, and the kind it ends as
typedef enum _NO_HITTER_STATE {
    NO_HITTER_STATE_PERFECT = 1,        // no batter has reached base
    NO_HITTER_STATE_RUNNER_ALLOWED = 2, // a walk, hit batter, error or fielder's choice, but no hit
} NO_HITTER_STATE;

// g_Scores.starterLeadState: which pitcher was in when the winning team took the lead
typedef enum _STARTER_LEAD_STATE {
    STARTER_LEAD_STATE_NONE = 0,
    STARTER_LEAD_STATE_STARTER = 1,   // lead taken with the starter in
    STARTER_LEAD_STATE_RELIEVER = 2,  // lead taken with a reliever in
} STARTER_LEAD_STATE;

typedef struct {
    /* 0x0 */ u8 winningPitcher;
    /* 0x1 */ u8 goAheadRbiHit;
    /* 0x2 */ u8 homeRun;
    /* 0x3 */ u8 batterStat22;
    /* 0x4 */ u8 goAheadRbiOther;
    /* 0x5 */ u8 bigPlay;
    /* 0x6 */ u8 strikeout;
    /* 0x7 */ u8 rbi;
    /* 0x8 */ u8 hitOrWalk;
    /* 0x9 */ u8 stolenBase;
    /* 0xA */ u8 _0A[2];
} MVPPointWeights; // size: 0xC

typedef struct {
    /* 0x0 */ u8 outsWhileLeading;
    /* 0x1 */ u8 holdEligible;
    /* 0x2 */ s8 pitcherMark; // -1 until the player pitches in this inning
    /* 0x3 */ E(s8, FIELDING_POSITION) lastFieldingPosition;
    /* 0x4 */ s8 _04;
} PitchingInfo; // size: 0x5

extern PitchingInfo pitchingInfo_A_H[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern MVPPointWeights mvpPointWeights;

void MVPCalculation(void);
void winningPitcher(void);
void endOfGameStats_MVP(void);
void steal_pickoff_incrementSteal_runsStats(void);
void stats_recordHomeRunHitter(void);
void updateStatsBasedOnABResult(int rosterID, int result, int fielder, int rbis);

#endif // !__GAME_STATS_RESULT_STATS_H_
