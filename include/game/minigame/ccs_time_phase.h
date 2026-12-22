#ifndef __GAME_MINIGAME_CCS_TIME_PHASE_H_
#define __GAME_MINIGAME_CCS_TIME_PHASE_H_

// ccs_timePhase: how far into the game. The phase changes at 30 and 60 seconds (1800 and 3600 frames).
typedef enum _CCS_TIME_PHASE {
    CCS_TIME_PHASE_EARLY = 0,
    CCS_TIME_PHASE_MIDDLE = 1,
    CCS_TIME_PHASE_LATE = 2,
} CCS_TIME_PHASE;

#endif // !__GAME_MINIGAME_CCS_TIME_PHASE_H_
