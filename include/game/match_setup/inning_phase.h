#ifndef __GAME_MATCH_SETUP_INNING_PHASE_H_
#define __GAME_MATCH_SETUP_INNING_PHASE_H_

// Value of g_Scores.inningPhase, set by evaluateInningCondition (match_flow.c).
// 0 is a short game before its last inning. The higher values come later in the game.
typedef enum _INNING_PHASE {
    INNING_PHASE_EARLY = 1,   // innings 1 to 3
    INNING_PHASE_MIDDLE = 2,  // inning 4 on
    INNING_PHASE_LATE = 3,    // 7th inning of a 9-inning game, 6th of a 7-inning game
    INNING_PHASE_FINAL = 4,   // the last inning of the game
    INNING_PHASE_EXTRA = 5,   // past the inning limit (extra innings)
} INNING_PHASE;

#endif // !__GAME_MATCH_SETUP_INNING_PHASE_H_
