#include "main/frontend/end_demo.h"
#include "main/ui/File_0x80034cec.h"
#include "main/system/scene_task_list.h"
#include "main/text/text.h"

extern DrawingSceneStruct* demoOverlayScene;
extern u8 g_System[0x30];

void endDemo(void) {
    removeGraphicsElementFromScene(demoOverlayScene);
    demoOverlayScene = NULL;
    g_System[0x2A] = 2;
}

#define SCENE_RECORD(scene, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (n)].object)

void demoOverlay_removeWhenEnded(void) {
    if (g_System[0x2A] == 2) {
        removeCurrentDrawingItem();
    }
}

void demoOverlay_showWhenRunning(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (g_System[0x2A] != 0) {
        SCENE_RECORD(item, 0)->frame = 0;
        SCENE_RECORD(item, 0)->flags |= UI_FLAG_VISIBLE;
        currentDrawingItem->func = demoOverlay_removeWhenEnded;
    }
}
