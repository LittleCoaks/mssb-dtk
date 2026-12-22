#include "main/frontend/end_demo.h"
#include "main/ui/File_0x80034cec.h"
#include "main/system/scene_task_list.h"
#include "main/text/text.h"
#include "main/system/system_state.h"

extern DrawingSceneStruct* lbl_803CBD30;

void endDemo(void) {
    removeGraphicsElementFromScene(lbl_803CBD30);
    lbl_803CBD30 = NULL;
    lbl_80366158.demoState = 2;
}

#define SCENE_RECORD(scene, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (n)].object)

void fn_80069AD4(void) {
    if (lbl_80366158.demoState == 2) {
        removeCurrentDrawingItem();
    }
}

void fn_80069B08(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (lbl_80366158.demoState != 0) {
        SCENE_RECORD(item, 0)->frame = 0;
        SCENE_RECORD(item, 0)->flags |= UI_FLAG_VISIBLE;
        currentDrawingItem->func = fn_80069AD4;
    }
}
