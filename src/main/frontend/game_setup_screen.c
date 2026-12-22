#include "main/frontend/File_0x80056120.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x800363d8.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/game_set_up_step.h"
#include "main/frontend/cursor_lock.h"
#include "main/team_management/orderchange.h"
#include "main/frontend/menu_header.h"

extern GameSetUpStep gameSetUpStep;
u8 lbl_802E4BB0[0x10];
UIRecordDescriptor lbl_800FF540[90] = {
    { 0, US_JP(0x10E, 0x10A), { 0 }, 0xFFFFFFFF, 1, 19, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x10D, 0x109), { 0 }, 0xFFFFFFFF, 1, 7, 0, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x10F, 0x10B), { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 4 },
    { 0, US_JP(0x10F, 0x10B), { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x10F, 0x10B), { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x10F, 0x10B), { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 1 },
    { 0, 0x6, { 0 }, 0xFFFFFFFF, 0, 18, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x10A, 0x106), { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 4 },
    { 0, US_JP(0x10A, 0x106), { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x10B, 0x107), { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x10A, 0x106), { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 1 },
    { 0, 0x15, { 0 }, 0xFFFFFFFF, 0, 7, 6, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x106, 0x102), { 0 }, 0xFFFFFFFF, 0, 7, 7, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x106, 0x102), { 0 }, 0xFFFFFFFF, 0, 7, 7, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x106, 0x102), { 0 }, 0xFFFFFFFF, 0, 7, 8, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x106, 0x102), { 0 }, 0xFFFFFFFF, 0, 7, 8, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x108, 0x104), { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 4 },
    { 0, US_JP(0x108, 0x104), { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x108, 0x104), { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x108, 0x104), { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x108, 0x104), { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x106, 0x102), { 0 }, 0xFFFFFFFF, 0, 7, 10, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x106, 0x102), { 0 }, 0xFFFFFFFF, 0, 7, 10, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x134, 0x130), { 0 }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 7, 23, 15, { 0 }, 1, 1 },
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 7, 23, 15, { 0 }, 1, 0 },
    { 0, US_JP(0x10C, 0x108), { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x111, 0x10D), { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(0xF7, 0xF3), { 0 }, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(0xFA, 0xF6), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 2 },
    { 0, US_JP(0xFA, 0xF6), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 1 },
    { 0, US_JP(0xFA, 0xF6), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 0 },
    { 0, US_JP(0xF8, 0xF4), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 5 },
    { 0, US_JP(0xF8, 0xF4), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 4 },
    { 0, US_JP(0xF8, 0xF4), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 3 },
    { 0, US_JP(0xF8, 0xF4), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 5 },
    { 0, US_JP(0xF8, 0xF4), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 4 },
    { 0, US_JP(0xF8, 0xF4), { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x11D, 0x119), { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x11C, 0x118), { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x11C, 0x118), { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x114, 0x110), { 0 }, 0xFFFFFFFF, 0, 7, 38, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x114, 0x110), { 0 }, 0xFFFFFFFF, 0, 7, 38, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x113, 0x10F), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x115, 0x111), { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x112, 0x10E), { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x112, 0x10E), { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 0 },
    { 0, 0x83, { 0 }, 0xFFFFFFFF, 0, 7, 59, 1, { 0 }, 1, 0 },
    { 0, 0x83, { 0 }, 0xFFFFFFFF, 0, 7, 60, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 3 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 2 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x119, 0x115), { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 63, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 64, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 63, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 64, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 65, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 66, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 65, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 66, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 67, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 68, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 67, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 68, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 69, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x117, 0x113), { 0 }, 0xFFFFFFFF, 1, 7, 70, 1, { 0 }, 1, 1 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 69, 1, { 0 }, 1, 0 },
    { 0, US_JP(0x118, 0x114), { 0 }, 0xFFFFFFFF, 1, 7, 70, 1, { 0 }, 1, 0 },
    { 0, 0x1F, { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 6, { 0 }, 1, 0 },
    { 0, 0xB9, { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { UI_DESC_END },
};

#define STEP_IS(flag, step) (((flag) != (step)) ? FALSE : TRUE)

/* The setup menu uses signed indices in the tail of GameSettingsScreenState. */
typedef struct SetUpSelection {
    /* 0x00 */ u8 _00[0x2C];
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 _2E[2];
    /* 0x30 */ u16 step;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 _33[3];
    /* 0x36 */ u8 mode;           // 0 = single list, 1 = per-port lists
    /* 0x37 */ u8 portFlag[4];
    /* 0x3B */ s8 valueA[5];      // indexed by list (1..4)
    /* 0x40 */ s8 valueB[5];
    /* 0x45 */ s8 slotsA[4][4];   // [port][list]
    /* 0x55 */ s8 slotsB[4][4];
    /* 0x65 */ s8 selected[4];    // per port
    /* 0x69 */ s8 target[4];      // per port
    /* 0x6D */ u8 _6D[3];
} SetUpSelection;

extern SetUpSelection gameSettings;

#define MENU_REC_AT(scene, base, ...) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + __VA_ARGS__].object)

static inline UIRecord* setupRecord(MenuScene* scene, s32 index) {
    return (UIRecord*)graphicsRelatedArray[scene->firstHandle + index].object;
}

static inline UIRecord* rowRecord(MenuScene* scene, s32 offset, s32 base) {
    return (UIRecord*)graphicsRelatedArray[scene->firstHandle + base + offset].object;
}

void fn_800542C4(u8 row, u8 activeRow, MenuScene* scene) {
    s32 i;
    s8 selection = gameSettings.valueA[row];
    s8 previousSelection = gameSettings.valueB[row];

    switch (row) {
    case 1:
        for (i = 0; i < 2; i++) {
            rowRecord(scene, i, 0xC)->elementIndex = US_JP(0x106, 0x102);
            if (i == selection) {
                rowRecord(scene, i, 0xC)->playMode = UI_PLAY_FORWARD;
            } else if (row == activeRow) {
                rowRecord(scene, i, 0xC)->frame = 10 << 16;
                rowRecord(scene, i, 0xC)->playMode = UI_PLAY_BACKWARD;
            }
            if (row == activeRow) {
                if (selection != 0) {
                    setupRecord(scene, 0x1A)->frame = 25 << 16;
                    setupRecord(scene, 0x1A)->playMode = UI_PLAY_BACKWARD;
                } else {
                    setupRecord(scene, 0x1A)->frame = 5 << 16;
                    setupRecord(scene, 0x1A)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            rowRecord(scene, i, 0xE)->elementIndex = US_JP(0x106, 0x102);
            if ((i == selection) ^ 1) {
                rowRecord(scene, i, 0xE)->playMode = UI_PLAY_FORWARD;
            } else if (row == activeRow) {
                rowRecord(scene, i, 0xE)->frame = 10 << 16;
                rowRecord(scene, i, 0xE)->playMode = UI_PLAY_BACKWARD;
            }
        }
        setupRecord(scene, 0x20)->frame = 0;
        setupRecord(scene, 0x23)->frame = 10 << 16;
        load_Icon(scene, 0x20, 1, US_JP(0xF9, 0xF5), gameSettings.valueA[2] ^ 1);
        load_Icon(scene, 0x23, 1, US_JP(0xF9, 0xF5), gameSettings.valueB[2] ^ 1);
        setupRecord(scene, 0x20)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x23)->playMode = UI_PLAY_BACKWARD;
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (i == selection) {
                rowRecord(scene, i, 0x10)->elementIndex = US_JP(0x108, 0x104);
                rowRecord(scene, i, 0x10)->playMode = UI_PLAY_FORWARD;
            } else if (i == previousSelection && row == activeRow) {
                rowRecord(scene, i, 0x10)->elementIndex = US_JP(0x108, 0x104);
                rowRecord(scene, i, 0x10)->frame = 10 << 16;
                rowRecord(scene, i, 0x10)->playMode = UI_PLAY_BACKWARD;
            }
        }
        setupRecord(scene, 0x21)->frame = 0;
        setupRecord(scene, 0x24)->frame = 10 << 16;
        load_Icon(scene, 0x21, 1, US_JP(0xF9, 0xF5), gameSettings.valueA[3] + 2);
        load_Icon(scene, 0x24, 1, US_JP(0xF9, 0xF5), gameSettings.valueB[3] + 2);
        setupRecord(scene, 0x21)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x24)->playMode = UI_PLAY_BACKWARD;
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            rowRecord(scene, i, 0x15)->elementIndex = US_JP(0x106, 0x102);
            if ((i == selection) ^ 1) {
                rowRecord(scene, i, 0x15)->playMode = UI_PLAY_FORWARD;
            } else if (row == activeRow) {
                rowRecord(scene, i, 0x15)->frame = 10 << 16;
                rowRecord(scene, i, 0x15)->playMode = UI_PLAY_BACKWARD;
            }
        }
        setupRecord(scene, 0x22)->frame = 0;
        setupRecord(scene, 0x25)->frame = 10 << 16;
        load_Icon(scene, 0x22, 1, US_JP(0xF9, 0xF5), gameSettings.valueA[4] ^ 1);
        load_Icon(scene, 0x25, 1, US_JP(0xF9, 0xF5), gameSettings.valueB[4] ^ 1);
        setupRecord(scene, 0x22)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x25)->playMode = UI_PLAY_BACKWARD;
        break;
    }
}

void fn_80054910(MenuScene* scene, int port) {
    s8 row;
    s8 previousRow;
    s8 selection;
    s8 previousSelection;
    s32 done;
    s32 waited;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_PLAYING)) {
        row = gameSettings.selected[port];
        previousRow = gameSettings.target[port];
        if (row != 0) {
            if (gameSettings.mode == 0) {
                selection = gameSettings.valueA[row];
                previousSelection = gameSettings.valueB[previousRow];
            } else {
                selection = gameSettings.slotsA[port][row];
                previousSelection = gameSettings.slotsB[port][previousRow];
            }
        }
        done = 0;
        waited = 0;
        if (previousRow == row && selection != previousSelection) {
            if (gameSettings.mode == 0 && row != 0) {
                switch (row) {
                case 1:
                    if (selection != 0) {
                        waited++;
                        done += maybeCheckAndResetGrapicsElement(scene, 0x1A, 5) != FALSE;
                    } else {
                        waited++;
                        done += maybeCheckAndResetGrapicsElement(scene, 0x1A, 0x19) != FALSE;
                    }
                    break;
                }
            } else if (gameSettings.mode == 1) {
                if (gameSettings.portFlag[port] == 0) {
                    waited++;
                    done += maybeCheckAndResetGrapicsElement(scene, 0x33 + row + port * 4, 0) != FALSE;
                } else {
                    waited++;
                    done += maybeCheckAndResetGrapicsElement(scene, 0x33 + row + port * 4, 10) != FALSE;
                }
            }
        }
        if (done == waited) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
        }
    }
}

extern u8 menuNumber[0x28];
extern struct {
    u8 _0[8];
    u16 label;
    u8 _A[6];
} menuHeaderScreens[];

static inline void animateRowSelection(MenuScene* scene, u8 row, s8 selection) {
    switch (row) {
    case 1:
        MENU_REC_AT(scene, 0xC, selection)->elementIndex = US_JP(0x107, 0x103);
        MENU_REC_AT(scene, 0xC, selection)->frame = 10 << 16;
        MENU_REC_AT(scene, 0xC, selection)->playMode = UI_PLAY_BACKWARD;
        break;
    case 2:
        MENU_REC_AT(scene, 0xE, (selection ^ 1))->elementIndex = US_JP(0x107, 0x103);
        MENU_REC_AT(scene, 0xE, (selection ^ 1))->frame = 10 << 16;
        MENU_REC_AT(scene, 0xE, (selection ^ 1))->playMode = UI_PLAY_BACKWARD;
        break;
    case 3:
        MENU_REC_AT(scene, 0x10, selection)->elementIndex = US_JP(0x109, 0x105);
        MENU_REC_AT(scene, 0x10, selection)->frame = 10 << 16;
        MENU_REC_AT(scene, 0x10, selection)->playMode = UI_PLAY_BACKWARD;
        break;
    case 4:
        MENU_REC_AT(scene, 0x15, (selection ^ 1))->elementIndex = US_JP(0x107, 0x103);
        MENU_REC_AT(scene, 0x15, (selection ^ 1))->frame = 10 << 16;
        MENU_REC_AT(scene, 0x15, (selection ^ 1))->playMode = UI_PLAY_BACKWARD;
        break;
    }
}

void fn_80054B00(MenuScene* scene, int port) {
    s8 row;
    s8 previousRow;
    /* Process 0x30 cannot start on an unchanged row zero in the single list. */
    s8 selection;
    s8 previousSelection;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_START)) {
        row = gameSettings.selected[port];
        previousRow = gameSettings.target[port];
        if (row != 0) {
            if (gameSettings.mode == 0) {
                selection = gameSettings.valueA[row];
                previousSelection = gameSettings.valueB[previousRow];
            } else {
                selection = gameSettings.slotsA[port][row];
                previousSelection = gameSettings.slotsB[port][previousRow];
            }
        } else if (gameSettings.mode == 1) {
            selection = gameSettings.slotsA[port][row];
            previousSelection = gameSettings.slotsB[port][previousRow];
        }
        if (row != previousRow) {
            if (gameSettings.mode == 0) {
                if (row == 0) {
                    rowRecord(scene, previousRow, 1)->frame = 0;
                    rowRecord(scene, previousRow, 1)->playMode = UI_PLAY_STOP;
                    setupRecord(scene, 0xB)->frame = 0;
                    setupRecord(scene, 0xB)->playMode = UI_PLAY_FORWARD;
                    animateRowSelection(scene, previousRow, gameSettings.valueA[(u8)previousRow]);
                } else if (previousRow == 0) {
                    rowRecord(scene, row, 1)->playMode = UI_PLAY_FORWARD;
                    setupRecord(scene, 0xB)->frame = 10 << 16;
                    setupRecord(scene, 0xB)->playMode = UI_PLAY_BACKWARD;
                } else if (previousRow != 0) {
                    rowRecord(scene, row, 1)->playMode = UI_PLAY_FORWARD;
                    rowRecord(scene, previousRow, 1)->frame = 0;
                    rowRecord(scene, previousRow, 1)->playMode = UI_PLAY_STOP;
                    animateRowSelection(scene, previousRow, gameSettings.valueA[(u8)previousRow]);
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
            if (gameSettings.mode == 0) {
                fn_800542C4(row, previousRow, scene);
            }
        } else if (previousRow == row && selection != previousSelection) {
            if (gameSettings.mode == 0 && row != 0) {
                fn_800542C4(row, previousRow, scene);
            } else if (gameSettings.mode == 1) {
                if (gameSettings.portFlag[port] == 0) {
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
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void setMenuScreen(s16 id) {
    menuNumber[0] = id;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = menuHeaderScreens[id].label;
}

void fn_80055374(MenuScene* scene, int port) {
    s8 screen;
    s8 previousRow;
    s32 i;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_START)) {
        screen = MENU_HEADER_CHALLENGE_CONTROL_SETTINGS;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            screen = MENU_HEADER_CONTROL_SETTINGS;
        }
        setMenuScreen(screen);
        setupRecord(scene, 0x26)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x29)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 0x2A)->playMode = UI_PLAY_FORWARD;
        previousRow = gameSettings.target[port];
        gameSettings.target[port] = 0;
        rowRecord(scene, previousRow, 1)->frame = 0;
        rowRecord(scene, previousRow, 1)->playMode = UI_PLAY_STOP;
        animateRowSelection(scene, previousRow, gameSettings.valueA[(u8)previousRow]);
        setupRecord(scene, 0)->frame = 10 << 16;
        setupRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
        for (i = 0; i < 2; i++) {
            if (g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME || i == 0) {
                MENU_REC_AT(scene, 0x2B, gameSettings.selected[i] + i * 4)->playMode = UI_PLAY_FORWARD;
                MENU_REC_AT(scene, 0x3F, gameSettings.selected[i] * 2 + i)->playMode = UI_PLAY_FORWARD;
            }
        }
        setupRecord(scene, 0xB)->flags &= ~UI_FLAG_VISIBLE;
        setupRecord(scene, 0x58)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

void fn_80055798(MenuScene *scene, int port) {
    s32 i;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_START)) {
        if (gameSettings.mode == 0) {
            if (gameSettings.valueA[1] == 1) {
                setupRecord(scene, 26)->playMode = UI_PLAY_FORWARD;
            } else {
                setupRecord(scene, 26)->frame = 30 << 16;
                setupRecord(scene, 26)->playMode = UI_PLAY_BACKWARD;
            }
            setupRecord(scene, 6)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 11)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 27)->playMode = UI_PLAY_FORWARD;
            setupRecord(scene, 28)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 3; i++) {
                setupRecord(scene, i + 0x20)->playMode = UI_PLAY_FORWARD;
            }
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                setupRecord(scene, 87)->frame = 30 << 16;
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
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishSettingsOpen(MenuScene *scene, s32 port) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
        done = 0;
        want = 0;
        if (gameSettings.mode == 0) {
            if (gameSettings.valueA[1] == 1) {
                want++;
                done = maybeCheckAndResetGrapicsElement(scene, 0x1A, 5) != FALSE;
            } else {
                want++;
                done = maybeCheckAndResetGrapicsElement(scene, 0x1A, 0x19) != FALSE;
            }
            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                want++;
                done += maybeCheckAndResetGrapicsElement(scene, 0x57, 0x14) != FALSE;
            }
        }
        done += maybeCheckAndResetGrapicsElement(scene, 0x1B, 0x21) != FALSE;
        done += maybeCheckAndResetGrapicsElement(scene, 0x58, 0xA) != FALSE;
        if (done == want + 2) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startSettingsExit(MenuScene *scene, s32 port) {
    if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_START) {
        if (gameSettings.mode == 0) {
            setupRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
            if (gameSettings.valueA[1] == 1) {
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
        if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            setupRecord(scene, 0x57)->frame = 20 << 16;
            setupRecord(scene, 0x57)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishSettingsExit(MenuScene *scene, s32 port) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
        done = 0;
        want = 0;
        if (gameSettings.mode == 0) {
            if (gameSettings.valueA[1] == 1) {
                want++;
                done = maybeCheckAndResetGrapicsElement(scene, 0x1A, 0) != FALSE;
            } else {
                want++;
                done = maybeCheckAndResetGrapicsElement(scene, 0x1A, 0x1E) != FALSE;
            }
        }
        want++;
        done += maybeCheckAndResetGrapicsElement(scene, 0x1B, 0) != FALSE;
        if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            want++;
            done += maybeCheckAndResetGrapicsElement(scene, 0x57, 0x1E) != FALSE;
        }
        if (done == want) {
            lbl_803C5EE0.removeRequested = TRUE;
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
        }
    }
}

static inline void finishControlsOpen(MenuScene *scene, s32 port) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
        want = 0;
        done = 0;
        want++;
        done += maybeCheckAndResetGrapicsElement(scene, 0x58, 0x14) != FALSE;
        if (done == want) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startControlsBack(MenuScene *scene) {
    if (gameSetUpStep.stepFlags[8][0] == SET_UP_STEP_START) {
        u8 sel = gameSettings.selected[0];
        u8 sel2 = gameSettings.selected[1];
        gameSettings.target[1] = 0;
        gameSettings.selected[1] = 0;
        gameSettings.target[0] = 0;
        gameSettings.selected[0] = 0;
        setupRecord(scene, 0x26)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x29)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x2A)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 11)->flags |= UI_FLAG_VISIBLE;
        setupRecord(scene, 11)->playMode = UI_PLAY_FORWARD;
        rowRecord(scene, (s8)sel, 0x2B)->frame = 10 << 16;
        rowRecord(scene, (s8)sel, 0x2B)->playMode = UI_PLAY_BACKWARD;
        rowRecord(scene, (s8)sel * 2, 0x3F)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
            rowRecord(scene, (s8)sel2, 0x2F)->frame = 10 << 16;
            rowRecord(scene, (s8)sel2, 0x2F)->playMode = UI_PLAY_BACKWARD;
            rowRecord(scene, (s8)sel2 * 2, 0x40)->playMode = UI_PLAY_BACKWARD;
        }
        setupRecord(scene, 0)->playMode = UI_PLAY_FORWARD;
        setupRecord(scene, 88)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[8][0] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishControlsBack(MenuScene *scene) {
    s32 done;
    s32 want;

    if (gameSetUpStep.stepFlags[8][0] == SET_UP_STEP_PLAYING) {
        want = 0;
        done = 0;
        want++;
        done += maybeCheckAndResetGrapicsElement(scene, 0x58, 0xA) != FALSE;
        if (done == want) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[8][0] = SET_UP_STEP_DONE;
        }
    }
}

static inline void startProcess31(MenuScene *scene, s32 port) {
    if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_START) {
        setupRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 6)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 11)->frame = 10 << 16;
        setupRecord(scene, 11)->playMode = UI_PLAY_BACKWARD;
        setupRecord(scene, 0x1B)->playMode = UI_PLAY_FORWARD;
        if (gameSettings.mode == 0) {
            setupRecord(scene, 88)->playMode = UI_PLAY_BACKWARD;
        } else {
            setupRecord(scene, 88)->playMode = UI_PLAY_FORWARD;
        }
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

static inline void finishProcess31(MenuScene *scene, s32 port) {
    if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_EXHIBITION_GAME) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
        }
    }
}

void fn_800559EC(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 port;

    for (port = 0; port < 2; port++) {
        MenuScene *scene = (MenuScene *)item;

        switch (gameSetUpStep.currentCharacterSelectProcess[port]) {
        case 0x29:
            fn_80055798(scene, port);
            finishSettingsOpen(scene, port);
            break;
        case 0x2A:
            startSettingsExit(scene, port);
            finishSettingsExit(scene, port);
            break;
        case 0x2B:
            fn_80055374(scene, port);
            finishControlsOpen(scene, port);
            break;
        case 0x2C:
            startControlsBack(scene);
            finishControlsBack(scene);
            break;
        case 0x30:
            fn_80054B00(scene, port);
            fn_80054910(scene, port);
            break;
        case 0x31:
            startProcess31(scene, port);
            finishProcess31(scene, port);
            break;
        }
    }
    if (lbl_803C5EE0.removeRequested != 0) {
        lbl_803C5EE0.removeRequested = FALSE;
        removeGraphicsElementFromScene(item);
        removeCurrentDrawingItem();
    }
}

void newMenuRelated(void) {
    MenuScene* scene;
    s32 i;
    s32 j;
    BOOL useOpponentCaptain;
    s32 captain;

    for (i = 0; i < 4; i++) {
        lbl_802E4BB0[i * 4] = gameSettings.slotsA[i][0];
        lbl_802E4BB0[i * 4 + 1] = gameSettings.slotsA[i][1];
        lbl_802E4BB0[i * 4 + 2] = gameSettings.slotsA[i][2];
        lbl_802E4BB0[i * 4 + 3] = gameSettings.slotsA[i][3];
    }
    scene = (MenuScene*)currentDrawingItem;
    lbl_802E4BB0[2] = gameSettings.valueA[2];
    lbl_802E4BB0[3] = gameSettings.valueA[3];
    lbl_802E4BB0[4] = gameSettings.valueA[4];
    for (i = 0; i < 4; i++) {
        lbl_803C5EE0.selected[i] = gameSettings.selected[i];
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, lbl_800FF540);
    for (i = 1; i < 5; i++) {
        load_Icon(scene, i + 1, 1, US_JP(0x110, 0x10C), i - 1);
        if (i > 1) {
            MENU_REC_AT(scene, 0x1D, i - 2)->frame = (i - 2) << 16;
            MENU_REC_AT(scene, 0x1D, i - 2)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    MENU_REC_AT(scene, 0xC, gameSettings.valueA[1])->elementIndex = US_JP(0x107, 0x103);
    MENU_REC_AT(scene, 0xE, (gameSettings.valueA[2] ^ 1))->elementIndex = US_JP(0x107, 0x103);
    load_Icon(scene, 0x20, 1, US_JP(0xF9, 0xF5), gameSettings.valueA[2] ^ 1);
    MENU_REC_AT(scene, 0x10, gameSettings.valueA[3])->elementIndex = US_JP(0x109, 0x105);
    load_Icon(scene, 0x21, 1, US_JP(0xF9, 0xF5), gameSettings.valueA[3] + 2);
    MENU_REC_AT(scene, 0x15, (gameSettings.valueA[4] ^ 1))->elementIndex = US_JP(0x107, 0x103);
    load_Icon(scene, 0x22, 1, US_JP(0xF9, 0xF5), gameSettings.valueA[4] ^ 1);
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            load_Icon(scene, i + 0xC, 1, US_JP(0x116, 0x112), 0xD);
        } else {
            load_Icon(scene, i + 0xC, 1, US_JP(0x116, 0x112), Static_Stats_Tables.playerNumberByPort[i] + 9);
        }
        load_Icon(scene, i + 0xE, 1, US_JP(0x116, 0x112), i + 2U);
        load_Icon(scene, i + 0x15, 1, US_JP(0x116, 0x112), i + 2);
    }
    for (i = 0; i < 5; i++) {
        load_Icon(scene, i + 0x10, 1, US_JP(0x116, 0x112), i + 4);
    }
    for (i = 0; i < 2; i++) {
        MENU_REC_AT(scene, 0x18, i)->frame = Static_Stats_Tables.teamName[i] << 16;
    }
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                load_Icon(scene, i + 0x27, 1, 0x46, 5);
            } else {
                load_Icon(scene, i + 0x27, 1, 0x46, 4);
            }
        } else {
            load_Icon(scene, i + 0x27, 1, 0x46, Static_Stats_Tables.playerNumberByPort[i]);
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
        MENU_REC_AT(scene, 0x3D, i)->frame = (u32)captain << 16;
        load_Icon(scene, i * 4 + 0x2B, 1, US_JP(0x11A, 0x116), 0);
        load_Icon(scene, i * 4 + 0x2C, 1, US_JP(0x11A, 0x116), 1);
        load_Icon(scene, i * 4 + 0x2D, 1, US_JP(0x11A, 0x116), 2);
        load_Icon(scene, i * 4 + 0x2E, 1, US_JP(0x11A, 0x116), 3);
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                load_Icon(scene, j + 0x33 + i * 4, 1, US_JP(0x116, 0x112), 1);
                load_Icon(scene, j + 0x33 + i * 4, 2, US_JP(0x116, 0x112), 0);
                MENU_REC_AT(scene, 0x33, j + i * 4)->frame = gameSettings.slotsA[i][j] * (10 << 16);
            } else if (j == 3) {
                load_Icon(scene, j + 0x33 + i * 4, 1, US_JP(0x116, 0x112), 2);
                load_Icon(scene, j + 0x33 + i * 4, 2, US_JP(0x116, 0x112), 3);
                MENU_REC_AT(scene, 0x33, j + i * 4)->frame = (gameSettings.slotsA[i][j] ^ 1) * (10 << 16);
            } else {
                load_Icon(scene, j + 0x33 + i * 4, 1, US_JP(0x116, 0x112), 1);
                load_Icon(scene, j + 0x33 + i * 4, 2, US_JP(0x116, 0x112), 0xE);
                MENU_REC_AT(scene, 0x33, j + i * 4)->frame = gameSettings.slotsA[i][j] * (10 << 16);
            }
            if (gameSettings.slotsA[i][j] != 0) {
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
        load_Icon(scene, 0x57, 1, 0x20, g_d_GameSettings.StadiumID);
    } else {
        setupRecord(scene, 0x57)->flags &= ~UI_FLAG_VISIBLE;
    }
    lbl_803C5EE0.removeRequested = FALSE;
    currentDrawingItem->func = fn_800559EC;
}
