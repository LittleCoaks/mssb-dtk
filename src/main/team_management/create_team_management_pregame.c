#include "main/team_management/create_team_management_pregame.h"
#include "main/team_management/File_0x80047fe4.h"
#include "main/system/scene_task_list.h"
#include "menus/system/yd_step.h"
#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "static/UnknownHomes_Static.h"

// Only the team-management/pause state this unit touches; see
// TEAM_MANAGEMENT_LOCAL_VIEW for why the full-size type is not used.
extern struct {
    /* 0x0000 */ u8 _0000[0xCF38];
    /* 0xCF38 */ u16 teamManagementProcessID;
    /* 0xCF3A */ s8 teamThatPaused;
    /* 0xCF3B */ u8 playerWhoPaused;
    /* 0xCF3C */ u8 _CF3C[0xCF42 - 0xCF3C];
    /* 0xCF42 */ u8 onMainPauseMenu;
} g_TeamManagement;

extern GameSetUpStep gameSetUpStep;

extern menuControlStruct* menuControlVariables;

static inline void createTeamManagementScreen(u32 priority, s8 team, u8 player) {
    insertSceneTask(updateTeamManagementProcess, priority);
    g_TeamManagement.teamManagementProcessID = 0;
    g_TeamManagement.teamThatPaused = team;
    g_TeamManagement.onMainPauseMenu = 0;
    if (g_d_GameSettings._06 != 2) {
        g_TeamManagement.playerWhoPaused = 0;
    } else {
        g_TeamManagement.playerWhoPaused = player;
    }
}

void createTeamManagementScreen_preGame(void) {
    switch (menuControlVariables->currentState) {
    case 0:
        if (gameSetUpStep.preventCursorMovement[0] == 0 && gameSetUpStep.preventCursorMovement[1] == 0) {
            createTeamManagementScreen(0x1000, -1, 0);
            menuControlVariables->currentState++;
        }
        break;
    case 1:
        break;
    }
}

/* A debug-menu line. kind selects what value points at and how the line
 * reacts: 2 = s8, 3-5 = u8, 6-8 = action lines (no value) run on held,
 * pressed or repeated buttons, anything else = s32. */
typedef struct DebugMenuItem {
    /* 0x00 */ s32 kind;
    /* 0x04 */ const char* name;
    /* 0x08 */ s32 minValue;
    /* 0x0C */ s32 maxValue;
    /* 0x10 */ s32 step[3]; // indexed by the step speed
    /* 0x1C */ void* value;
    /* 0x20 */ s32 buttons; // buttons that run func
    /* 0x24 */ s32 leafFlag;
    /* 0x28 */ s32 (*func)(struct DebugMenu* menu, u16 buttons);
} DebugMenuItem; // size 0x2C

typedef struct DebugMenu {
    /* 0x00 */ const char* title;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 visibleRows;
    /* 0x0C */ s32 top;
    /* 0x10 */ s32 index;
    /* 0x14 */ s32 wrap;
    /* 0x18 */ DebugMenuItem* items;
} DebugMenu;

static inline s32 menuRows(DebugMenu* menu) {
    return menu->count < menu->visibleRows ? menu->count : menu->visibleRows;
}

// Debug-menu input: the d-pad moves the cursor (up/down) or steps the selected
// value (left/right, faster as speedInput rises), then the selected line's
// func runs if its buttons are down. Returns func's result, else 0.
s32 debugMenuHandleInput(DebugMenu* menu, u16 hold, u16 trg, u16 rep, u8 speedInput) {
    s32 speed;
    s32 rows;
    DebugMenuItem* selected;

    if (speedInput >= 0x91) {
        speed = 2;
    } else if (speedInput >= 0x50) {
        speed = 1;
    } else {
        speed = 0;
    }
    rows = menuRows(menu);

    if (rep & PAD_BUTTON_UP) {
        menu->index--;
        if (menu->wrap) {
            if (menu->index < 0) {
                menu->index += menu->count;
                menu->top = menu->count - rows;
            }
            if (menu->index < menu->top) {
                menu->top = menu->index;
            }
        } else {
            if (menu->index < 0) {
                menu->index = 0;
            }
            if (menu->index < menu->top) {
                menu->top = menu->index;
            }
        }
    } else if (rep & PAD_BUTTON_DOWN) {
        menu->index++;
        if (menu->wrap) {
            if (menu->index >= menu->count) {
                menu->index -= menu->count;
                menu->top = 0;
            }
            while (menu->index - menu->top >= rows) {
                menu->top++;
            }
        } else {
            if (menu->index >= menu->count) {
                menu->index = menu->count - 1;
            }
            while (menu->index - menu->top >= rows) {
                menu->top++;
            }
        }
    } else if (rep & PAD_BUTTON_LEFT) {
        s32 value;
        DebugMenuItem* item = &menu->items[menu->index];

        value = -item->step[speed];
        if (item->value != NULL) {
            switch (item->kind) {
            case 2:
                value += *(s8*)item->value;
                if (value < item->minValue) {
                    value = item->minValue;
                }
                *(s8*)item->value = value;
                break;
            case 3:
            case 4:
            case 5:
                value += *(u8*)item->value;
                if (value < item->minValue) {
                    value = item->minValue;
                }
                *(u8*)item->value = value;
                break;
            case 6:
            case 7:
            case 8:
                break;
            default:
                value += *(s32*)item->value;
                if (value < item->minValue) {
                    value = item->minValue;
                }
                *(s32*)item->value = value;
                break;
            }
        }
    } else if (rep & PAD_BUTTON_RIGHT) {
        s32 value;
        DebugMenuItem* item = &menu->items[menu->index];

        value = item->step[speed];
        if (item->value != NULL) {
            switch (item->kind) {
            case 2:
                value += *(s8*)item->value;
                if (value > item->maxValue) {
                    value = item->maxValue;
                }
                *(s8*)item->value = value;
                break;
            case 3:
            case 4:
            case 5:
                value += *(u8*)item->value;
                if (value > item->maxValue) {
                    value = item->maxValue;
                }
                *(u8*)item->value = value;
                break;
            case 6:
            case 7:
            case 8:
                break;
            default:
                value += *(s32*)item->value;
                if (value > item->maxValue) {
                    value = item->maxValue;
                }
                *(s32*)item->value = value;
                break;
            }
        }
    }

    selected = &menu->items[menu->index];
    if (selected->func != NULL) {
        if (selected->value != NULL) {
            if (rep & selected->buttons) {
                return selected->func(menu, rep);
            }
        } else {
            switch (selected->kind) {
            case 6:
                if (hold & selected->buttons) {
                    return selected->func(menu, hold);
                }
                break;
            case 7:
                if (trg & selected->buttons) {
                    return selected->func(menu, trg);
                }
                break;
            case 8:
                if (rep & selected->buttons) {
                    return selected->func(menu, rep);
                }
                break;
            }
        }
    }
    return 0;
}

// Debug-menu draw pass; the per-row body is empty in this build.
void debugMenuDraw(DebugMenu* menu, s32 x, s32 y) {
    s32 rows = menuRows(menu);

    while (rows-- > 0) {
    }
}
