#ifndef __GAME_STATS_RESULT_STATS_H_
#define __GAME_STATS_RESULT_STATS_H_

#include "mssbTypes.h"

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

extern PitchingInfo pitchingInfo_A_H[2][9];
extern MVPPointWeights mvpPointWeights;

void MVPCalculation(void);
void winningPitcher(void);
void endOfGameStats_MVP(void);
void steal_pickoff_incrementSteal_runsStats(void);
void stats_recordHomeRunHitter(void);
void updateStatsBasedOnABResult(int rosterID, int result, int fielder, int rbis);

#endif // !__GAME_STATS_RESULT_STATS_H_
