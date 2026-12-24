#ifndef __GAME_PITCHING_AI_PITCH_TYPE_H_
#define __GAME_PITCHING_AI_PITCH_TYPE_H_

// Value of g_AiLogic.aIPitchType. pitcherAISelectPitch (pitcher_ai.c) sets it and pitcher.c reads it.
typedef enum _AI_PITCH_TYPE {
    AI_PITCH_TYPE_NONE = 0,      // an ordinary pitch; pitcher.c stops the AI's charge
    AI_PITCH_TYPE_CHARGE = 1,    // charge pitch: pitcher.c holds the charge and sets SLIDER or PERFECT
    AI_PITCH_TYPE_STAR = 2,      // star pitch: sets g_Pitcher.starPitchInd (pitcher.c does not test this value)
    AI_PITCH_TYPE_CHANGE_UP = 3, // change-up: no charge, and TypeOfPitch is set to PITCH_TYPE_CHANGE_UP
} AI_PITCH_TYPE;

#endif // !__GAME_PITCHING_AI_PITCH_TYPE_H_
