#include "menus/system/menu_work_buffer.h"
#include "menus/records/records_trophy_scene.h"
#include "game/challenge/challenge_state.h"
#include "static/menu_control.h"
#include "menus/system/menu_camera.h"

MenuWorkBuffer menuWorkBuffer;
MenuWorkBuffer *menuWork;
ChallengeState *challengeState;
UnlockFlags *superstarFlagsPtr;
struct SavedRecords *savedRecords;
MenuControl *menuControlPtr;
MapActor *mapActorsPtr;
LargeMenuTable *largeMenuTable;
SmallMenuTable *smallMenuTable;
MenuCamera menuCamera;
TeamStarTexture teamStarTexture;
