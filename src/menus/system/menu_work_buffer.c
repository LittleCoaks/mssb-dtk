#include "menus/system/menu_work_buffer.h"
#include "menus/records/records_trophy_scene.h"
#include "game/challenge/challenge_state.h"
#include "static/menu_control.h"

MenuWorkBuffer menuWorkBuffer;
MenuWorkBuffer *menuWork;
ChallengeState *challengeState;
UnlockFlags *superstarFlagsPtr;
struct SavedRecords *savedRecords;
MenuControl *menuControlPtr;
MapActor *mapActorsPtr;
LargeMenuTable *largeMenuTable;
SmallMenuTable *smallMenuTable;
TrophyCamera menuCamera;
TeamStarTexture teamStarTexture;
