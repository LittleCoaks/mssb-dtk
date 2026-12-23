#ifndef __GAME_MINIGAME_MINIGAME_FIELDER_ANIM_H_
#define __GAME_MINIGAME_MINIGAME_FIELDER_ANIM_H_

#include "mssbTypes.h"

void toyFieldUpdateCoinModels(void);
void toyFieldSetCoinScaleAndSpin(void);
void minigameUpdateResultsScene(void);
void charSelectPlaceFielders(void);
void hideMinigameFielders(void);
// The mode that sets each fielder's fielding arm and batting stance from its loaded handedness. Other modes do nothing.
#define MINIGAME_APPLY_HANDEDNESS_MODE 3
void minigame_applySelectedHandedness(int mode);
void updateMinigameFielderAnimations(void);
void toyFieldInitCoinModels(void);
void graphicsFunction_minigames(void);

extern f32 charSelectFielderPositions[4][3];

#endif // !__GAME_MINIGAME_MINIGAME_FIELDER_ANIM_H_
