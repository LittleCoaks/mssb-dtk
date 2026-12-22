#include "main/frontend/game_settings_screen.h"
#include "main/frontend/game_settings_related.h"
#include "main/system/scene_task_list.h"
#include "menus/system/yd_step.h"

extern menuControlStruct* menuControlVariables;

void gameSettingsScreen(void) {
    switch (menuControlVariables->currentState) {
    case 0:
        insertSceneTask(updateGameSettingsScreen, 0x2000);
        gameSettings.unk2C = 0;
        menuControlVariables->currentState++;
        break;
    case 1:
        break;
    }
}
