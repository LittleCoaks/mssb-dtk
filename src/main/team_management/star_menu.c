#include "main/team_management/star_menu.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x800363d8.h"
#include "main/team_management/check_stars_menu.h"
#include "main/system/scene_task_list.h"
#include "main/text/text.h"
#include "game/UnknownHomes_Game.h"

extern UIRecordDescriptor starMissionMenuUIRecords[];

void starMenu(void) {
    MenuScene* scene = (MenuScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, starMissionMenuUIRecords);
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        ((UIRecord*)graphicsRelatedArray[scene->firstHandle + 12 + i].object)->frame = i << 16;
        overrideUIPartTexture(scene, i + 21, 1, 0x83, inMemRoster[0][i].stats.CharID);
    }
    currentDrawingItem->func = challengeCheckStarsMenuLoading;
}
