#include "main/frontend/end_demo.h"
#include "main/ui/spani_default.h"
#include "main/system/scene_task_list.h"
#include "main/text/text.h"
#include "main/system/system_state.h"
#include "main/frontend/boot_scenes.h"


void endDemo(void) {
    removeGraphicsElementFromScene(demoOverlayScene);
    demoOverlayScene = NULL;
    g_System.demoState = DEMO_STATE_ENDED;
}

void demoOverlay_removeWhenEnded(void) {
    if (g_System.demoState == DEMO_STATE_ENDED) {
        removeCurrentDrawingItem();
    }
}

void demoOverlay_showWhenRunning(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (g_System.demoState != DEMO_STATE_NONE) {
        UI_RECORD((MenuScene*)item, 0)->frame = 0;
        UI_RECORD((MenuScene*)item, 0)->flags |= UI_FLAG_VISIBLE;
        currentDrawingItem->func = demoOverlay_removeWhenEnded;
    }
}
