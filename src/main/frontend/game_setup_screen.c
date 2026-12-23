#include "main/frontend/game_setup_screen.h"
#include "main/system/scene_task_list.h"
#include "main/ui/ui_records.h"
#include "main/ui/spani_default.h"
#include "main/text/text.h"
#include "main/frontend/game_settings_types.h"
#include "main/frontend/start_game.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/game_set_up_step.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "main/frontend/menu_header.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/menu_numbers.h"
#include "main/frontend/process_code_update.h"

/* The stepFlags row of the game settings screen (rows 0 to 13). Stadium select also writes it, through
 * updateCharacterSelectProcessCode, which clears every row. */
#define SET_UP_ROW_GAME_SETTINGS 8

u8 unused_gameSettingsCopy[0x10];
UIRecordDescriptor gameSetupUIRecords[90] = {
    UI_DESC(EU_VALUE(0x10F, US_JP_DEMO(0x10E, 0x10A, 0x109)), UI_DESC_PLAYING, 19, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(0x10E, US_JP_DEMO(0x10D, 0x109, 0x108)), UI_DESC_PLAYING, 7, 0, 1, 0),
    UI_DESC(EU_VALUE(0x110, US_JP_DEMO(0x10F, 0x10B, 0x10A)), UI_DESC_STOPPED, 7, 0, 1, 4),
    UI_DESC(EU_VALUE(0x110, US_JP_DEMO(0x10F, 0x10B, 0x10A)), UI_DESC_STOPPED, 7, 0, 1, 3),
    UI_DESC(EU_VALUE(0x110, US_JP_DEMO(0x10F, 0x10B, 0x10A)), UI_DESC_STOPPED, 7, 0, 1, 2),
    UI_DESC(EU_VALUE(0x110, US_JP_DEMO(0x10F, 0x10B, 0x10A)), UI_DESC_STOPPED, 7, 0, 1, 1),
    UI_DESC(0x6, UI_DESC_STOPPED, 18, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(0x10B, US_JP_DEMO(0x10A, 0x106, 0x105)), UI_DESC_STOPPED, 18, 0, 1, 4),
    UI_DESC(EU_VALUE(0x10B, US_JP_DEMO(0x10A, 0x106, 0x105)), UI_DESC_STOPPED, 18, 0, 1, 3),
    UI_DESC(EU_VALUE(0x10C, US_JP_DEMO(0x10B, 0x107, 0x106)), UI_DESC_STOPPED, 18, 0, 1, 2),
    UI_DESC(EU_VALUE(0x10B, US_JP_DEMO(0x10A, 0x106, 0x105)), UI_DESC_STOPPED, 18, 0, 1, 1),
    UI_DESC(DEMO_VALUE(0x14, 0x15), UI_DESC_STOPPED, 7, 6, 1, 0),
    UI_DESC(EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101)), UI_DESC_STOPPED, 7, 7, 1, 1),
    UI_DESC(EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101)), UI_DESC_STOPPED, 7, 7, 1, 0),
    UI_DESC(EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101)), UI_DESC_STOPPED, 7, 8, 1, 1),
    UI_DESC(EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101)), UI_DESC_STOPPED, 7, 8, 1, 0),
    UI_DESC(EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103)), UI_DESC_STOPPED, 7, 9, 1, 4),
    UI_DESC(EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103)), UI_DESC_STOPPED, 7, 9, 1, 3),
    UI_DESC(EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103)), UI_DESC_STOPPED, 7, 9, 1, 2),
    UI_DESC(EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103)), UI_DESC_STOPPED, 7, 9, 1, 1),
    UI_DESC(EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103)), UI_DESC_STOPPED, 7, 9, 1, 0),
    UI_DESC(EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101)), UI_DESC_STOPPED, 7, 10, 1, 1),
    UI_DESC(EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101)), UI_DESC_STOPPED, 7, 10, 1, 0),
    UI_DESC(EU_VALUE(0x135, US_JP_DEMO(0x134, 0x130, 0x12F)), UI_DESC_PLAYING, 7, UI_NO_PARENT, 1, 0),
    UI_DESC(0x1, UI_DESC_STOPPED, 7, 23, 15, 1),
    UI_DESC(0x1, UI_DESC_STOPPED, 7, 23, 15, 0),
    UI_DESC(EU_VALUE(0x10D, US_JP_DEMO(0x10C, 0x108, 0x107)), UI_DESC_STOPPED, 7, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(0x112, US_JP_DEMO(0x111, 0x10D, 0x10C)), UI_DESC_STOPPED, 7, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(0xF8, US_JP_DEMO(0xF7, 0xF3, 0xF2)), UI_DESC_STOPPED, 8, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(0xFB, US_JP_DEMO(0xFA, 0xF6, 0xF5)), UI_DESC_STOPPED, 7, 28, 1, 2),
    UI_DESC(EU_VALUE(0xFB, US_JP_DEMO(0xFA, 0xF6, 0xF5)), UI_DESC_STOPPED, 7, 28, 1, 1),
    UI_DESC(EU_VALUE(0xFB, US_JP_DEMO(0xFA, 0xF6, 0xF5)), UI_DESC_STOPPED, 7, 28, 1, 0),
    UI_DESC(EU_VALUE(0xF9, US_JP_DEMO(0xF8, 0xF4, 0xF3)), UI_DESC_STOPPED, 7, 28, 1, 5),
    UI_DESC(EU_VALUE(0xF9, US_JP_DEMO(0xF8, 0xF4, 0xF3)), UI_DESC_STOPPED, 7, 28, 1, 4),
    UI_DESC(EU_VALUE(0xF9, US_JP_DEMO(0xF8, 0xF4, 0xF3)), UI_DESC_STOPPED, 7, 28, 1, 3),
    UI_DESC(EU_VALUE(0xF9, US_JP_DEMO(0xF8, 0xF4, 0xF3)), UI_DESC_STOPPED, 7, 28, 1, 5),
    UI_DESC(EU_VALUE(0xF9, US_JP_DEMO(0xF8, 0xF4, 0xF3)), UI_DESC_STOPPED, 7, 28, 1, 4),
    UI_DESC(EU_VALUE(0xF9, US_JP_DEMO(0xF8, 0xF4, 0xF3)), UI_DESC_STOPPED, 7, 28, 1, 3),
    UI_DESC(EU_VALUE(0x11E, US_JP_DEMO(0x11D, 0x119, 0x118)), UI_DESC_STOPPED, 20, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(0x11D, US_JP_DEMO(0x11C, 0x118, 0x117)), UI_DESC_PLAYING, 7, 38, 1, 1),
    UI_DESC(EU_VALUE(0x11D, US_JP_DEMO(0x11C, 0x118, 0x117)), UI_DESC_PLAYING, 7, 38, 1, 0),
    UI_DESC(EU_VALUE(0x115, US_JP_DEMO(0x114, 0x110, 0x10F)), UI_DESC_STOPPED, 7, 38, 1, 1),
    UI_DESC(EU_VALUE(0x115, US_JP_DEMO(0x114, 0x110, 0x10F)), UI_DESC_STOPPED, 7, 38, 1, 0),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 41, 1, 3),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 41, 1, 2),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 41, 1, 1),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 41, 1, 0),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 42, 1, 3),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 42, 1, 2),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 42, 1, 1),
    UI_DESC(EU_VALUE(0x114, US_JP_DEMO(0x113, 0x10F, 0x10E)), UI_DESC_STOPPED, 7, 42, 1, 0),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 41, 1, 3),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 41, 1, 2),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 41, 1, 1),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 41, 1, 0),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 42, 1, 3),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 42, 1, 2),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 42, 1, 1),
    UI_DESC(EU_VALUE(0x116, US_JP_DEMO(0x115, 0x111, 0x110)), UI_DESC_STOPPED, 7, 42, 1, 0),
    UI_DESC(EU_VALUE(0x113, US_JP_DEMO(0x112, 0x10E, 0x10D)), UI_DESC_PLAYING, 7, 38, 1, 1),
    UI_DESC(EU_VALUE(0x113, US_JP_DEMO(0x112, 0x10E, 0x10D)), UI_DESC_PLAYING, 7, 38, 1, 0),
    UI_DESC(DEMO_VALUE(0x82, 0x83), UI_DESC_STOPPED, 7, 59, 1, 0),
    UI_DESC(DEMO_VALUE(0x82, 0x83), UI_DESC_STOPPED, 7, 60, 1, 0),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 41, 1, 3),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 42, 1, 3),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 41, 1, 2),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 42, 1, 2),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 41, 1, 1),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 42, 1, 1),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 41, 1, 0),
    UI_DESC(EU_VALUE(0x11A, US_JP_DEMO(0x119, 0x115, 0x114)), UI_DESC_STOPPED, 19, 42, 1, 0),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 63, 1, 1),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 64, 1, 1),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 63, 1, 0),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 64, 1, 0),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 65, 1, 1),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 66, 1, 1),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 65, 1, 0),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 66, 1, 0),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 67, 1, 1),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 68, 1, 1),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 67, 1, 0),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 68, 1, 0),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 69, 1, 1),
    UI_DESC(EU_VALUE(0x118, US_JP_DEMO(0x117, 0x113, 0x112)), UI_DESC_PLAYING, 7, 70, 1, 1),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 69, 1, 0),
    UI_DESC(EU_VALUE(0x119, US_JP_DEMO(0x118, 0x114, 0x113)), UI_DESC_PLAYING, 7, 70, 1, 0),
    UI_DESC(0x1F, UI_DESC_STOPPED, 20, UI_NO_PARENT, 6, 0),
    UI_DESC(DEMO_VALUE(0xB8, 0xB9), UI_DESC_STOPPED, 20, UI_NO_PARENT, 1, 0),
    { UI_DESC_END },
};

#define STEP_IS(flag, step) (((flag) != (step)) ? FALSE : TRUE)

#define MENU_REC_AT(scene, base, ...) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + __VA_ARGS__].object)

static inline UIRecord* setupRecord(MenuScene* scene, s32 index) {
    return UI_RECORD(scene, index);
}

static inline UIRecord* rowRecord(MenuScene* scene, s32 offset, s32 base) {
    return UI_RECORD_AT(scene, base, offset);
}

void gameSetup_animateRowValue(u8 row, u8 activeRow, MenuScene* scene) {
    s32 i;
    s8 selection = gameSettings.value[row];
    s8 previousSelection = gameSettings.prevValue[row];

    switch (row) {
    case GAME_SETTING_BATTING_ORDER:
        for (i = 0; i < TOGGLE_CHOICES; i++) {
            rowRecord(scene, i, 0xC)->elementIndex = EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101));
            if (i == selection) {
                rowRecord(scene, i, 0xC)->playMode = UI_PLAY_FORWARD;
            } else if (row == activeRow) {
                rowRecord(scene, i, 0xC)->frame = UI_FRAME(10);
                rowRecord(scene, i, 0xC)->playMode = UI_PLAY_BACKWARD;
            }
            if (row == activeRow) {
                if (selection != 0) {
                    setupRecord(scene, 0x1A)->frame = UI_FRAME(25);
                    setupRecord(scene, 0x1A)->playMode = UI_PLAY_BACKWARD;
                } else {
                    setupRecord(scene, 0x1A)->frame = UI_FRAME(5);
                    setupRecord(scene, 0x1A)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        break;
    case GAME_SETTING_STAR_SKILLS:
        for (i = 0; i < TOGGLE_CHOICES; i++) {
            rowRecord(scene, i, 0xE)->elementIndex = EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101));
            if ((i == selection) ^ 1) {
                rowRecord(scene, i, 0xE)->playMode = UI_PLAY_FORWARD;
            } else if (row == activeRow) {
                rowRecord(scene, i, 0xE)->frame = UI_FRAME(10);
                rowRecord(scene, i, 0xE)->playMode = UI_PLAY_BACKWARD;
            }
        }
        setupRecord(scene, 0x20)->frame = 0;
        setupRecord(scene, 0x23)->frame = UI_FRAME(10);
        overrideUIPartTexture(scene, 0x20, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.value[GAME_SETTING_STAR_SKILLS] ^ 1);
        overrideUIPartTexture(scene, 0x23, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.prevValue[GAME_SETTING_STAR_SKILLS] ^ 1);
        setupRecord(scene, 0x20)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x23)->playMode = UI_PLAY_BACKWARD;
        break;
    case GAME_SETTING_INNINGS:
        for (i = 0; i < INNINGS_CHOICES; i++) {
            if (i == selection) {
                rowRecord(scene, i, 0x10)->elementIndex = EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103));
                rowRecord(scene, i, 0x10)->playMode = UI_PLAY_FORWARD;
            } else if (i == previousSelection && row == activeRow) {
                rowRecord(scene, i, 0x10)->elementIndex = EU_VALUE(0x109, US_JP_DEMO(0x108, 0x104, 0x103));
                rowRecord(scene, i, 0x10)->frame = UI_FRAME(10);
                rowRecord(scene, i, 0x10)->playMode = UI_PLAY_BACKWARD;
            }
        }
        setupRecord(scene, 0x21)->frame = 0;
        setupRecord(scene, 0x24)->frame = UI_FRAME(10);
        overrideUIPartTexture(scene, 0x21, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.value[GAME_SETTING_INNINGS] + 2);
        overrideUIPartTexture(scene, 0x24, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.prevValue[GAME_SETTING_INNINGS] + 2);
        setupRecord(scene, 0x21)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x24)->playMode = UI_PLAY_BACKWARD;
        break;
    case GAME_SETTING_MERCY:
        for (i = 0; i < TOGGLE_CHOICES; i++) {
            rowRecord(scene, i, 0x15)->elementIndex = EU_VALUE(0x107, US_JP_DEMO(0x106, 0x102, 0x101));
            if ((i == selection) ^ 1) {
                rowRecord(scene, i, 0x15)->playMode = UI_PLAY_FORWARD;
            } else if (row == activeRow) {
                rowRecord(scene, i, 0x15)->frame = UI_FRAME(10);
                rowRecord(scene, i, 0x15)->playMode = UI_PLAY_BACKWARD;
            }
        }
        setupRecord(scene, 0x22)->frame = 0;
        setupRecord(scene, 0x25)->frame = UI_FRAME(10);
        overrideUIPartTexture(scene, 0x22, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.value[GAME_SETTING_MERCY] ^ 1);
        overrideUIPartTexture(scene, 0x25, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.prevValue[GAME_SETTING_MERCY] ^ 1);
        setupRecord(scene, 0x22)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x25)->playMode = UI_PLAY_BACKWARD;
        break;
    }
}

void gameSetup_finishChange(MenuScene* scene, int port) {
    s8 row;
    s8 previousRow;
    s8 selection;
    s8 previousSelection;
    s32 done;
    s32 waited;

    if (STEP_IS(gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port], SET_UP_STEP_PLAYING)) {
        row = gameSettings.cursor[port];
        previousRow = gameSettings.prevCursor[port];
        if (row != 0) {
            if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
                selection = gameSettings.value[row];
                previousSelection = gameSettings.prevValue[previousRow];
            } else {
                selection = gameSettings.control[port][row];
                previousSelection = gameSettings.prevControl[port][previousRow];
            }
        }
        done = 0;
        waited = 0;
        if (previousRow == row && selection != previousSelection) {
            if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS && row != 0) {
                switch (row) {
                case GAME_SETTING_BATTING_ORDER:
                    if (selection != 0) {
                        waited++;
                        done += stopUIRecordAtFrame(scene, 0x1A, 5) != FALSE;
                    } else {
                        waited++;
                        done += stopUIRecordAtFrame(scene, 0x1A, 0x19) != FALSE;
                    }
                    break;
                }
            } else if (gameSettings.page == GAME_SETTINGS_PAGE_CONTROLS) {
                if (gameSettings.direction[port] == 0) {
                    waited++;
                    done += stopUIRecordAtFrame(scene, 0x33 + row + port * 4, 0) != FALSE;
                } else {
                    waited++;
                    done += stopUIRecordAtFrame(scene, 0x33 + row + port * 4, 10) != FALSE;
                }
            }
        }
        if (done == waited) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_DONE;
        }
    }
}


static inline void animateRowSelection(MenuScene* scene, u8 row, s8 selection) {
    switch (row) {
    case GAME_SETTING_BATTING_ORDER:
        MENU_REC_AT(scene, 0xC, selection)->elementIndex = EU_VALUE(0x108, US_JP_DEMO(0x107, 0x103, 0x102));
        MENU_REC_AT(scene, 0xC, selection)->frame = UI_FRAME(10);
        MENU_REC_AT(scene, 0xC, selection)->playMode = UI_PLAY_BACKWARD;
        break;
    case GAME_SETTING_STAR_SKILLS:
        MENU_REC_AT(scene, 0xE, (selection ^ 1))->elementIndex = EU_VALUE(0x108, US_JP_DEMO(0x107, 0x103, 0x102));
        MENU_REC_AT(scene, 0xE, (selection ^ 1))->frame = UI_FRAME(10);
        MENU_REC_AT(scene, 0xE, (selection ^ 1))->playMode = UI_PLAY_BACKWARD;
        break;
    case GAME_SETTING_INNINGS:
        MENU_REC_AT(scene, 0x10, selection)->elementIndex = EU_VALUE(0x10A, US_JP_DEMO(0x109, 0x105, 0x104));
        MENU_REC_AT(scene, 0x10, selection)->frame = UI_FRAME(10);
        MENU_REC_AT(scene, 0x10, selection)->playMode = UI_PLAY_BACKWARD;
        break;
    case GAME_SETTING_MERCY:
        MENU_REC_AT(scene, 0x15, (selection ^ 1))->elementIndex = EU_VALUE(0x108, US_JP_DEMO(0x107, 0x103, 0x102));
        MENU_REC_AT(scene, 0x15, (selection ^ 1))->frame = UI_FRAME(10);
        MENU_REC_AT(scene, 0x15, (selection ^ 1))->playMode = UI_PLAY_BACKWARD;
        break;
    }
}

void gameSetup_startChange(MenuScene* scene, int port) {
    s8 row;
    s8 previousRow;
    /* Process 0x30 cannot start on an unchanged row zero in the single list. */
    s8 selection;
    s8 previousSelection;

    if (STEP_IS(gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port], SET_UP_STEP_START)) {
        row = gameSettings.cursor[port];
        previousRow = gameSettings.prevCursor[port];
        if (row != 0) {
            if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
                selection = gameSettings.value[row];
                previousSelection = gameSettings.prevValue[previousRow];
            } else {
                selection = gameSettings.control[port][row];
                previousSelection = gameSettings.prevControl[port][previousRow];
            }
        } else if (gameSettings.page == GAME_SETTINGS_PAGE_CONTROLS) {
            selection = gameSettings.control[port][row];
            previousSelection = gameSettings.prevControl[port][previousRow];
        }
        if (row != previousRow) {
            if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
                if (row == 0) {
                    rowRecord(scene, previousRow, 1)->frame = 0;
                    rowRecord(scene, previousRow, 1)->playMode = UI_PLAY_STOP;
                    setupRecord(scene, 0xB)->frame = 0;
                    setupRecord(scene, 0xB)->playMode = UI_PLAY_FORWARD;
                    animateRowSelection(scene, previousRow, gameSettings.value[(u8)previousRow]);
                } else if (previousRow == 0) {
                    rowRecord(scene, row, 1)->playMode = UI_PLAY_FORWARD;
                    setupRecord(scene, 0xB)->frame = UI_FRAME(10);
                    setupRecord(scene, 0xB)->playMode = UI_PLAY_BACKWARD;
                } else if (previousRow != 0) {
                    rowRecord(scene, row, 1)->playMode = UI_PLAY_FORWARD;
                    rowRecord(scene, previousRow, 1)->frame = 0;
                    rowRecord(scene, previousRow, 1)->playMode = UI_PLAY_STOP;
                    animateRowSelection(scene, previousRow, gameSettings.value[(u8)previousRow]);
                }
            } else {
                if (port == 0) {
                    setupRecord(scene, 0xB)->frame = 0;
                    setupRecord(scene, 0xB)->playMode = UI_PLAY_STOP;
                }
                MENU_REC_AT(scene, 0x2B, row + port * 4)->playMode = UI_PLAY_FORWARD;
                MENU_REC_AT(scene, 0x3F, row * 2 + port)->playMode = UI_PLAY_FORWARD;
                MENU_REC_AT(scene, 0x2B, previousRow + port * 4)->frame = 0;
                MENU_REC_AT(scene, 0x2B, previousRow + port * 4)->playMode = UI_PLAY_STOP;
                MENU_REC_AT(scene, 0x3F, previousRow * 2 + port)->playMode = UI_PLAY_BACKWARD;
            }
            if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
                gameSetup_animateRowValue(row, previousRow, scene);
            }
        } else if (previousRow == row && selection != previousSelection) {
            if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS && row != 0) {
                gameSetup_animateRowValue(row, previousRow, scene);
            } else if (gameSettings.page == GAME_SETTINGS_PAGE_CONTROLS) {
                if (gameSettings.direction[port] == 0) {
                    MENU_REC_AT(scene, 0x33, row + port * 4)->playMode = UI_PLAY_BACKWARD;
                    MENU_REC_AT(scene, 0x47, row * 4 + port)->flags &= ~UI_FLAG_VISIBLE;
                    MENU_REC_AT(scene, 0x49, row * 4 + port)->flags |= UI_FLAG_VISIBLE;
                    MENU_REC_AT(scene, 0x47, row * 4 + port)->playMode = UI_PLAY_STOP;
                    MENU_REC_AT(scene, 0x49, row * 4 + port)->playMode = UI_PLAY_FORWARD;
                } else {
                    MENU_REC_AT(scene, 0x33, row + port * 4)->playMode = UI_PLAY_FORWARD;
                    MENU_REC_AT(scene, 0x47, row * 4 + port)->flags |= UI_FLAG_VISIBLE;
                    MENU_REC_AT(scene, 0x49, row * 4 + port)->flags &= ~UI_FLAG_VISIBLE;
                    MENU_REC_AT(scene, 0x47, row * 4 + port)->playMode = UI_PLAY_FORWARD;
                    MENU_REC_AT(scene, 0x49, row * 4 + port)->playMode = UI_PLAY_STOP;
                }
            }
        }
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void setMenuScreen(s16 id) {
    menuNumber.screen = id;
    menuNumber.prevLabel = menuNumber.label;
    menuNumber.label = menuHeaderScreens[id].label;
}

void gameSetup_startControlsOpen(MenuScene* scene, int port) {
#if VERSION >= VERSION_JP // the demos show the same header in Challenge mode
    s8 screen;
#endif
    s8 previousRow;
    s32 i;

    if (STEP_IS(gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port], SET_UP_STEP_START)) {
#if VERSION >= VERSION_JP // the demos show the same header in Challenge mode
        screen = MENU_HEADER_CHALLENGE_CONTROL_SETTINGS;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            screen = MENU_HEADER_CONTROL_SETTINGS;
        }
        setMenuScreen(screen);
#else
        setMenuScreen(MENU_HEADER_CONTROL_SETTINGS);
#endif
        setupRecord(scene, 0x26)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x29)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x2A)->playMode = UI_PLAY_FORWARD;
        previousRow = gameSettings.prevCursor[port];
        gameSettings.prevCursor[port] = 0;
        rowRecord(scene, previousRow, 1)->frame = 0;
        rowRecord(scene, previousRow, 1)->playMode = UI_PLAY_STOP;
        animateRowSelection(scene, previousRow, gameSettings.value[(u8)previousRow]);
        setupRecord(scene, 0)->frame = UI_FRAME(10);
        setupRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
        for (i = 0; i < 2; i++) {
            if (g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME || i == 0) {
                MENU_REC_AT(scene, 0x2B, gameSettings.cursor[i] + i * 4)->playMode = UI_PLAY_FORWARD;
                MENU_REC_AT(scene, 0x3F, gameSettings.cursor[i] * 2 + i)->playMode = UI_PLAY_FORWARD;
            }
        }
        setupRecord(scene, 0xB)->flags &= ~UI_FLAG_VISIBLE;
        setupRecord(scene, 0x58)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_PLAYING;
    }
}

void gameSetup_startOpen(MenuScene *scene, int port) {
    s32 i;

    if (STEP_IS(gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port], SET_UP_STEP_START)) {
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            if (gameSettings.value[GAME_SETTING_BATTING_ORDER] == 1) {
                setupRecord(scene, 26)->playMode = UI_PLAY_FORWARD;
            } else {
                setupRecord(scene, 26)->frame = UI_FRAME(30);
                setupRecord(scene, 26)->playMode = UI_PLAY_BACKWARD;
            }
            setupRecord(scene, 6)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 11)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 27)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 28)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 3; i++) {
                setupRecord(scene, i + 0x20)->playMode = UI_PLAY_FORWARD;
            }
            if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                setupRecord(scene, 87)->frame = UI_FRAME(30);
                setupRecord(scene, 87)->playMode = UI_PLAY_BACKWARD;
            }
        } else {
            setupRecord(scene, 38)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 41)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 42)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 6)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 11)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 27)->playMode = UI_PLAY_FORWARD;
        }
        setupRecord(scene, 88)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishSettingsOpen(MenuScene *scene, s32 port) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] == SET_UP_STEP_PLAYING) {
        done = 0;
        want = 0;
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            if (gameSettings.value[GAME_SETTING_BATTING_ORDER] == 1) {
                want++;
                done = stopUIRecordAtFrame(scene, 0x1A, 5) != FALSE;
            } else {
                want++;
                done = stopUIRecordAtFrame(scene, 0x1A, 0x19) != FALSE;
            }
            if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                want++;
                done += stopUIRecordAtFrame(scene, 0x57, 0x14) != FALSE;
            }
        }
        done += stopUIRecordAtFrame(scene, 0x1B, 0x21) != FALSE;
        done += stopUIRecordAtFrame(scene, 0x58, 0xA) != FALSE;
        if (done == want + 2) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startSettingsExit(MenuScene *scene, s32 port) {
    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] == SET_UP_STEP_START) {
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            setupRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
            if (gameSettings.value[GAME_SETTING_BATTING_ORDER] == 1) {
                setupRecord(scene, 0x1A)->playMode = UI_PLAY_BACKWARD;
            } else {
                setupRecord(scene, 0x1A)->playMode = UI_PLAY_FORWARD;
            }
        } else {
            setupRecord(scene, 0x26)->playMode = UI_PLAY_BACKWARD;
        }
        setupRecord(scene, 6)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x1B)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x17)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x1C)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            setupRecord(scene, 0x57)->frame = UI_FRAME(20);
            setupRecord(scene, 0x57)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishSettingsExit(MenuScene *scene, s32 port) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] == SET_UP_STEP_PLAYING) {
        done = 0;
        want = 0;
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            if (gameSettings.value[GAME_SETTING_BATTING_ORDER] == 1) {
                want++;
                done = stopUIRecordAtFrame(scene, 0x1A, 0) != FALSE;
            } else {
                want++;
                done = stopUIRecordAtFrame(scene, 0x1A, 0x1E) != FALSE;
            }
        }
        want++;
        done += stopUIRecordAtFrame(scene, 0x1B, 0) != FALSE;
        if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            want++;
            done += stopUIRecordAtFrame(scene, 0x57, 0x1E) != FALSE;
        }
        if (done == want) {
            gameSetupScreenState.removeRequested = TRUE;
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_DONE;
        }
    }
}

static inline void finishControlsOpen(MenuScene *scene, s32 port) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] == SET_UP_STEP_PLAYING) {
        want = 0;
        done = 0;
        want++;
        done += stopUIRecordAtFrame(scene, 0x58, 0x14) != FALSE;
        if (done == want) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startControlsBack(MenuScene *scene) {
    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][0] == SET_UP_STEP_START) {
        u8 sel = gameSettings.cursor[0];
        u8 sel2 = gameSettings.cursor[1];
        gameSettings.prevCursor[1] = 0;
        gameSettings.cursor[1] = 0;
        gameSettings.prevCursor[0] = 0;
        gameSettings.cursor[0] = 0;
        setupRecord(scene, 0x26)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x29)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x2A)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 11)->flags |= UI_FLAG_VISIBLE;
        setupRecord(scene, 11)->playMode = UI_PLAY_FORWARD;
        rowRecord(scene, (s8)sel, 0x2B)->frame = UI_FRAME(10);
        rowRecord(scene, (s8)sel, 0x2B)->playMode = UI_PLAY_BACKWARD;
        rowRecord(scene, (s8)sel * 2, 0x3F)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
            rowRecord(scene, (s8)sel2, 0x2F)->frame = UI_FRAME(10);
            rowRecord(scene, (s8)sel2, 0x2F)->playMode = UI_PLAY_BACKWARD;
            rowRecord(scene, (s8)sel2 * 2, 0x40)->playMode = UI_PLAY_BACKWARD;
        }
        setupRecord(scene, 0)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 88)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][0] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishControlsBack(MenuScene *scene) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][0] == SET_UP_STEP_PLAYING) {
        want = 0;
        done = 0;
        want++;
        done += stopUIRecordAtFrame(scene, 0x58, 0xA) != FALSE;
        if (done == want) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][0] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startMatchStart(MenuScene *scene, s32 port) {
    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] == SET_UP_STEP_START) {
        setupRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 6)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 11)->frame = UI_FRAME(10);
        setupRecord(scene, 11)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x1B)->playMode = UI_PLAY_FORWARD;
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            setupRecord(scene, 88)->playMode = UI_PLAY_BACKWARD;
        } else {
            setupRecord(scene, 88)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishMatchStart(MenuScene *scene, s32 port) {
    if (gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] == SET_UP_STEP_PLAYING) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_EXHIBITION_GAME) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[SET_UP_ROW_GAME_SETTINGS][port] = SET_UP_STEP_DONE;
        }
    }
}

void gameSetup_update(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 port;

    for (port = 0; port < 2; port++) {
        MenuScene *scene = (MenuScene *)item;

        switch (gameSetUpStep.currentCharacterSelectProcess[port]) {
        case GAME_SETTINGS_PROCESS_OPEN:
            gameSetup_startOpen(scene, port);
            finishSettingsOpen(scene, port);
            break;
        case GAME_SETTINGS_PROCESS_EXIT:
            startSettingsExit(scene, port);
            finishSettingsExit(scene, port);
            break;
        case GAME_SETTINGS_PROCESS_TO_CONTROLS:
            gameSetup_startControlsOpen(scene, port);
            finishControlsOpen(scene, port);
            break;
        case GAME_SETTINGS_PROCESS_TO_SETTINGS:
            startControlsBack(scene);
            finishControlsBack(scene);
            break;
        case GAME_SETTINGS_PROCESS_CHANGE:
            gameSetup_startChange(scene, port);
            gameSetup_finishChange(scene, port);
            break;
        case GAME_SETTINGS_PROCESS_START_MATCH:
            startMatchStart(scene, port);
            finishMatchStart(scene, port);
            break;
        }
    }
    if (gameSetupScreenState.removeRequested != 0) {
        gameSetupScreenState.removeRequested = FALSE;
        removeGraphicsElementFromScene(item);
        removeCurrentDrawingItem();
    }
}

void gameSetup_init(void) {
    MenuScene* scene;
    s32 i;
    s32 j;
    BOOL useOpponentCaptain;
    s32 captain;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        unused_gameSettingsCopy[i * 4] = gameSettings.control[i][0];
        unused_gameSettingsCopy[i * 4 + 1] = gameSettings.control[i][1];
        unused_gameSettingsCopy[i * 4 + 2] = gameSettings.control[i][2];
        unused_gameSettingsCopy[i * 4 + 3] = gameSettings.control[i][3];
    }
    scene = (MenuScene*)currentDrawingItem;
    unused_gameSettingsCopy[2] = gameSettings.value[GAME_SETTING_STAR_SKILLS];
    unused_gameSettingsCopy[3] = gameSettings.value[GAME_SETTING_INNINGS];
    unused_gameSettingsCopy[4] = gameSettings.value[GAME_SETTING_MERCY];
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        gameSetupScreenState.selected[i] = gameSettings.cursor[i];
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, gameSetupUIRecords);
    for (i = 1; i < 5; i++) {
        overrideUIPartTexture(scene, i + 1, 1, EU_VALUE(0x111, US_JP_DEMO(0x110, 0x10C, 0x10B)), i - 1);
        if (i > 1) {
            MENU_REC_AT(scene, 0x1D, i - 2)->frame = UI_FRAME(i - 2);
            MENU_REC_AT(scene, 0x1D, i - 2)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    MENU_REC_AT(scene, 0xC, gameSettings.value[GAME_SETTING_BATTING_ORDER])->elementIndex = EU_VALUE(0x108, US_JP_DEMO(0x107, 0x103, 0x102));
    MENU_REC_AT(scene, 0xE, (gameSettings.value[GAME_SETTING_STAR_SKILLS] ^ 1))->elementIndex = EU_VALUE(0x108, US_JP_DEMO(0x107, 0x103, 0x102));
    overrideUIPartTexture(scene, 0x20, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.value[GAME_SETTING_STAR_SKILLS] ^ 1);
    MENU_REC_AT(scene, 0x10, gameSettings.value[GAME_SETTING_INNINGS])->elementIndex = EU_VALUE(0x10A, US_JP_DEMO(0x109, 0x105, 0x104));
    overrideUIPartTexture(scene, 0x21, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.value[GAME_SETTING_INNINGS] + 2);
    MENU_REC_AT(scene, 0x15, (gameSettings.value[GAME_SETTING_MERCY] ^ 1))->elementIndex = EU_VALUE(0x108, US_JP_DEMO(0x107, 0x103, 0x102));
    overrideUIPartTexture(scene, 0x22, 1, EU_VALUE(0xFA, US_JP_DEMO(0xF9, 0xF5, 0xF4)), gameSettings.value[GAME_SETTING_MERCY] ^ 1);
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            overrideUIPartTexture(scene, i + 0xC, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 0xD);
        } else {
            overrideUIPartTexture(scene, i + 0xC, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), Static_Stats_Tables.playerNumberByPort[i] + 9);
        }
        overrideUIPartTexture(scene, i + 0xE, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), i + 2U);
        overrideUIPartTexture(scene, i + 0x15, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), i + 2);
    }
    for (i = 0; i < 5; i++) {
        overrideUIPartTexture(scene, i + 0x10, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), i + 4);
    }
    for (i = 0; i < 2; i++) {
        MENU_REC_AT(scene, 0x18, i)->frame = UI_FRAME(Static_Stats_Tables.teamName[i]);
    }
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                overrideUIPartTexture(scene, i + 0x27, 1, DEMO_VALUE(0x45, 0x46), 5);
            } else {
                overrideUIPartTexture(scene, i + 0x27, 1, DEMO_VALUE(0x45, 0x46), 4);
            }
        } else {
            overrideUIPartTexture(scene, i + 0x27, 1, DEMO_VALUE(0x45, 0x46), Static_Stats_Tables.playerNumberByPort[i]);
        }
        useOpponentCaptain = FALSE;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && i != 0) {
            useOpponentCaptain = TRUE;
        }
        if (useOpponentCaptain) {
            captain = g_Challenge.signedOpponentCaptainCharID;
        } else {
            captain = Static_Stats_Tables.captainSelectedID[i];
        }
        MENU_REC_AT(scene, 0x3D, i)->frame = UI_FRAME((u32)captain);
        overrideUIPartTexture(scene, i * 4 + 0x2B, 1, EU_VALUE(0x11B, US_JP_DEMO(0x11A, 0x116, 0x115)), 0);
        overrideUIPartTexture(scene, i * 4 + 0x2C, 1, EU_VALUE(0x11B, US_JP_DEMO(0x11A, 0x116, 0x115)), 1);
        overrideUIPartTexture(scene, i * 4 + 0x2D, 1, EU_VALUE(0x11B, US_JP_DEMO(0x11A, 0x116, 0x115)), 2);
        overrideUIPartTexture(scene, i * 4 + 0x2E, 1, EU_VALUE(0x11B, US_JP_DEMO(0x11A, 0x116, 0x115)), 3);
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                overrideUIPartTexture(scene, j + 0x33 + i * 4, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 1);
                overrideUIPartTexture(scene, j + 0x33 + i * 4, 2, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 0);
                MENU_REC_AT(scene, 0x33, j + i * 4)->frame = gameSettings.control[i][j] * UI_FRAME(10);
            } else if (j == 3) {
                overrideUIPartTexture(scene, j + 0x33 + i * 4, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 2);
                overrideUIPartTexture(scene, j + 0x33 + i * 4, 2, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 3);
                MENU_REC_AT(scene, 0x33, j + i * 4)->frame = (gameSettings.control[i][j] ^ 1) * UI_FRAME(10);
            } else {
                overrideUIPartTexture(scene, j + 0x33 + i * 4, 1, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 1);
                overrideUIPartTexture(scene, j + 0x33 + i * 4, 2, EU_VALUE(0x117, US_JP_DEMO(0x116, 0x112, 0x111)), 0xE);
                MENU_REC_AT(scene, 0x33, j + i * 4)->frame = gameSettings.control[i][j] * UI_FRAME(10);
            }
            if (gameSettings.control[i][j] != 0) {
                if (j != 3) {
                    MENU_REC_AT(scene, 0x47, j * 4 + i)->flags |= UI_FLAG_VISIBLE;
                    MENU_REC_AT(scene, 0x49, j * 4 + i)->flags &= ~UI_FLAG_VISIBLE;
                } else {
                    MENU_REC_AT(scene, 0x47, j * 4 + i)->flags &= ~UI_FLAG_VISIBLE;
                    MENU_REC_AT(scene, 0x49, j * 4 + i)->flags |= UI_FLAG_VISIBLE;
                }
            } else if (j != 3) {
                MENU_REC_AT(scene, 0x47, j * 4 + i)->flags &= ~UI_FLAG_VISIBLE;
                MENU_REC_AT(scene, 0x49, j * 4 + i)->flags |= UI_FLAG_VISIBLE;
            } else {
                MENU_REC_AT(scene, 0x47, j * 4 + i)->flags |= UI_FLAG_VISIBLE;
                MENU_REC_AT(scene, 0x49, j * 4 + i)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        overrideUIPartTexture(scene, 0x57, 1, 0x20, g_d_GameSettings.StadiumID);
    } else {
        setupRecord(scene, 0x57)->flags &= ~UI_FLAG_VISIBLE;
    }
    gameSetupScreenState.removeRequested = FALSE;
    currentDrawingItem->func = gameSetup_update;
}
