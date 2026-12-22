#include "main/frontend/end_demo.h"
#include "main/ui/File_0x80034cec.h"
#include "main/system/scene_task_list.h"
#include "main/text/text.h"
#include "main/system/system_state.h"

extern DrawingSceneStruct* demoOverlayScene;

void endDemo(void) {
    removeGraphicsElementFromScene(demoOverlayScene);
    demoOverlayScene = NULL;
    g_System.demoState = DEMO_STATE_ENDED;
}

#define SCENE_RECORD(scene, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (n)].object)

void demoOverlay_removeWhenEnded(void) {
    if (g_System.demoState == DEMO_STATE_ENDED) {
        removeCurrentDrawingItem();
    }
}

void demoOverlay_showWhenRunning(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (g_System.demoState != DEMO_STATE_NONE) {
        SCENE_RECORD(item, 0)->frame = 0;
        SCENE_RECORD(item, 0)->flags |= UI_FLAG_VISIBLE;
        currentDrawingItem->func = demoOverlay_removeWhenEnded;
    }
}
