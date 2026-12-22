#ifndef __GAME_MATCH_SETUP_INNING_PHASE_H_
#define __GAME_MATCH_SETUP_INNING_PHASE_H_

// Value of g_Scores.inningPhase, set by evaluateInningCondition (match_flow.c). Its checks run in this order,
// with `limit` = g_Scores.inningLimit and `inning` = the inning passed in:
//   inning > limit                                   -> EXTRA
//   limit <= 3 (short game): inning == limit and bottom half -> FINAL, otherwise NONE
//   inning == limit (limit > 3)                      -> FINAL
//   limit 9 and inning >= 7, or limit 7 and inning >= 6 -> LATE
//   inning >= 4                                      -> MIDDLE
//   otherwise                                        -> EARLY
typedef enum _INNING_PHASE {
    INNING_PHASE_NONE = 0,    // short game (limit <= 3), not the bottom half of the last inning
    INNING_PHASE_EARLY = 1,   // inning 1 to 3 of a longer game, and not yet in the late stage
    INNING_PHASE_MIDDLE = 2,  // inning 4 or later, before the late stage
    INNING_PHASE_LATE = 3,    // 7th or later inning of a 9-inning game, 6th or later of a 7-inning game
    INNING_PHASE_FINAL = 4,   // the last inning (inning == limit). In a short game, only its bottom half
    INNING_PHASE_EXTRA = 5,   // past the inning limit (extra innings)
} INNING_PHASE;

#endif // !__GAME_MATCH_SETUP_INNING_PHASE_H_
