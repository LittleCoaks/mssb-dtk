#include "main/frontend/menu_numbers.h"
#include "main/frontend/File_0x80056120.h"
#include "main/system/scene_task_list.h"
#include "static/UnknownHomes_Static.h"
#include "main/frontend/menu_header.h"

typedef struct MenuLabel {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u16 label;
    /* 0xA */ u8 _A[6];
} MenuLabel;

extern u8 menuNumber[0x28];
extern MenuLabel menuHeaderScreens[];

void initMenuHeaderScene(void);

#define SET_MENU(id)                   \
    menuNumber[0] = (id);              \
    menuNumber[9] = menuNumber[8];     \
    menuNumber[8] = menuHeaderScreens[(id)].label

void updateMenuNumbers(void) {
    if (g_d_GameSettings._06 == 2) {
        insertSceneTask(initMenuHeaderScene, 0);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            SET_MENU(MENU_HEADER_CHALLENGE_CONTROL_SETTINGS);
        } else {
            SET_MENU(MENU_HEADER_CONTROL_SETTINGS);
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        SET_MENU(MENU_HEADER_CHALLENGE_GAME_SETTINGS);
    } else {
        SET_MENU(MENU_HEADER_GAME_SETTINGS);
    }
    insertSceneTask(gameSetup_init, 0x3000);
}
