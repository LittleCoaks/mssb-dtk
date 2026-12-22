#include "menus/main_menu/progressive_scan.h"
#include "main/mcard/mcard_message_box.h"
#include "menus/system/menu_screen.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0CF0
#include "header_rep_data.h"
#include "menus/system/menu_boot.h"
#include "menus/system/yd_step.h"

extern Text00110Ctl *menuControlVariables;
void messageBox_setAutoConfirm(s32 frames);
void messageBox_resetAutoConfirm(void);
void setProgressiveMode(s32 flag);

char lbl_2_data_2E328[2][0x20] = { "BAT FIRST", "BAT LAST" };
char lbl_2_data_2E368[2][0x20] = { "FL", "PC" };
char lbl_2_data_2E3A8[4][4] = { "RR", "RL", "LR", "LL" };
char lbl_2_data_2E3B8[2][0x20] = { "OFF", "ON" };
char lbl_2_data_2E3F8[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
char lbl_2_data_2E498[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
u32 lbl_2_data_2E598[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
s16 lbl_2_data_2E5B8[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
u8 lbl_2_data_2E5D0[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};

// .text:0x000854B0 size:0x18C mapped:0x806C4544
void progressiveScanScreen(void) {
    switch (menuControlVariables->currentState) {
    case 0:
        messageBox_setAutoConfirm(0x258);
        mcardShowMessage(&cardCheck, 0, 0x4A, 0, 0);
        menuControlVariables->currentState = 2;
        break;
    case 2:
        switch (cardCheck.result) {
        case 2:
        case 4: {
            s32 next;

            messageBox_resetAutoConfirm();
            setProgressiveMode(cardCheck.result == 2);
            next = 4;
            if (cardCheck.result == 2) {
                next = 3;
            }
            menuControlVariables->currentState = next;
            break;
        }
        }
        break;
    case 3:
        mcardShowMessage(&cardCheck, 0, 0x4B, 0, 0);
        menuControlVariables->currentState = 6;
        break;
    case 4:
        mcardShowMessage(&cardCheck, 0, 0x4C, 0, 0);
        menuControlVariables->currentState = 6;
        break;
    case 6:
        switch (cardCheck.result) {
        case 2:
            changeScreenVariables(MENU_SCREEN_TITLE);
            messageBox_setAutoConfirm(-1);
            break;
        }
        break;
    default:
        break;
    }
}
