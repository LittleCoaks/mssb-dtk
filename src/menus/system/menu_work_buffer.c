#include "menus/system/menu_work_buffer.h"
#include "menus/records/rep_0DE0.h"
#include "game/challenge/challenge_state.h"
#include "static/menu_control.h"

MenuWorkBuffer menuWorkBuffer;
MenuWorkBuffer *menuWork;
ChallengeState *challengeState;
u8 *superstarFlagsPtr;
struct SavedRecords *savedRecords;
MenuControl *menuControlPtr;
u8 *challengeActorSlotsPtr;
LargeMenuTable *largeMenuTable;
SmallMenuTable *smallMenuTable;
Rep0DEMtxBlock menuCamera;
TeamStarTexture teamStarTexture;
