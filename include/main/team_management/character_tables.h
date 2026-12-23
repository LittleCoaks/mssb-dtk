#ifndef __MAIN_TEAM_MANAGEMENT_CHARACTER_TABLES_H_
#define __MAIN_TEAM_MANAGEMENT_CHARACTER_TABLES_H_

#include "mssbTypes.h"
#include "game/character_stats.h"
#include "main/frontend/game_settings_types.h"

extern f32 charSizeMultipliers[][2]; // [NUM_CHOOSABLE_CHARACTERS]
extern GameInitVariables g_d_GameSettings;
extern InningSettings inningSetting;

extern f32 ballScaleFactors[13][3];
extern u8 captainCharIDs[]; // [NUM_CAPTAINS]
extern E(u8, CHAR_ID) recordsCharacterToCharID[]; // [NUM_BASE_CHARACTERS]
extern s8 loadingScreenWeights[17][3];
extern SuperstarStatBonus superstarStatBonus;
extern const char gotoIplMessage[];
extern const char restartMessage[];
extern const char motorsOffMessage[]; // Europe only
extern u8 streamVolumes[];
extern f32 toyFieldBallScales[2];
extern u8 unlockableCharacter_noDupeNoGapCharID[6];
extern u32 menuRandomSeed;
extern u32 motorsOff[4];

#endif // !__MAIN_TEAM_MANAGEMENT_CHARACTER_TABLES_H_
