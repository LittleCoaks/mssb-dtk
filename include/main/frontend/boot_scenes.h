#ifndef __FRONTEND_BOOT_SCENES_H_
#define __FRONTEND_BOOT_SCENES_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

extern DrawingSceneStruct* demoOverlayScene;

DrawingSceneStruct* startBootScenes(void);
BOOL loadTitleScreenTextures(void);

#endif // !__FRONTEND_BOOT_SCENES_H_
