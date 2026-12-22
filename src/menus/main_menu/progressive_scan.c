#include "menus/main_menu/progressive_scan.h"
#include "main/mcard/mcard_message_box.h"
#include "main/system/video_rate.h"
#include "menus/system/menu_screen.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0CF0
#include "header_rep_data.h"
#include "menus/system/menu_boot.h"
#include "menus/system/yd_step.h"

extern Text00110Ctl *menuControlVariables;
void messageBox_setAutoConfirm(s32 frames);
void messageBox_resetAutoConfirm(void);
#if VERSION >= VERSION_EU
u32 OSGetEuRgb60Mode(void);
#elif VERSION >= VERSION_US
void setProgressiveMode(s32 flag);
#else
void OSSetProgressiveMode(BOOL enable);
void setNtsc480iMode(void);
void setProgressiveModeFlag(s32 value);
#endif

char debugBatOrder_progressiveScan[2][0x20] = { "BAT FIRST", "BAT LAST" };
char debugFlPc_progressiveScan[2][0x20] = { "FL", "PC" };
char debugHands_progressiveScan[4][4] = { "RR", "RL", "LR", "LL" };
char debugOffOn_progressiveScan[2][0x20] = { "OFF", "ON" };
char debugMenuItems_progressiveScan[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
char debugPortLabels_progressiveScan[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
u32 debugColors_progressiveScan[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
s16 captainCharIDs_progressiveScan[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
u8 captainIconMaps_progressiveScan[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};

enum {
    PROGRESSIVE_STATE_ASK = 0,
    PROGRESSIVE_STATE_WAIT_ANSWER = 2,
    PROGRESSIVE_STATE_SAY_ON = 3,
    PROGRESSIVE_STATE_SAY_OFF = 4,
    PROGRESSIVE_STATE_WAIT_CLOSE = 6
};

// .text:0x000854B0 size:0x18C mapped:0x806C4544
void progressiveScanScreen(void) {
    switch (menuControlVariables->currentState) {
    case PROGRESSIVE_STATE_ASK:
#if VERSION >= VERSION_US
        messageBox_setAutoConfirm(0x258);
#endif
        mcardShowMessage(&cardCheck, 0, US_JP(0x4A, 0x42), EU_VALUE(OSGetEuRgb60Mode() == 0, 0), 0);
        menuControlVariables->currentState = PROGRESSIVE_STATE_WAIT_ANSWER;
        break;
    case PROGRESSIVE_STATE_WAIT_ANSWER:
        switch (cardCheck.result) {
        case MCARD_ANSWER_YES:
        case MCARD_ANSWER_NO: {
            s32 next;
#if VERSION <= VERSION_JP
            BOOL progressive;
#endif

#if VERSION >= VERSION_EU
            // "Yes" is 60 Hz.
            messageBox_resetAutoConfirm();
            changeVideoRate(cardCheck.result != MCARD_ANSWER_YES);
            setVideoRateChosen(TRUE);
#elif VERSION >= VERSION_US
            messageBox_resetAutoConfirm();
            setProgressiveMode(cardCheck.result == MCARD_ANSWER_YES);
#else
            progressive = cardCheck.result == MCARD_ANSWER_YES;
            if (progressive) {
                OSSetProgressiveMode(TRUE);
                setNtsc480iMode();
            } else {
                OSSetProgressiveMode(FALSE);
            }
            setProgressiveModeFlag(progressive);
#endif
            next = PROGRESSIVE_STATE_SAY_OFF;
            if (cardCheck.result == MCARD_ANSWER_YES) {
                next = PROGRESSIVE_STATE_SAY_ON;
            }
            menuControlVariables->currentState = next;
            break;
        }
        }
        break;
    case PROGRESSIVE_STATE_SAY_ON:
        mcardShowMessage(&cardCheck, 0, US_JP(0x4B, 0x43), 0, 0);
        menuControlVariables->currentState = PROGRESSIVE_STATE_WAIT_CLOSE;
        break;
    case PROGRESSIVE_STATE_SAY_OFF:
        mcardShowMessage(&cardCheck, 0, US_JP(0x4C, 0x44), 0, 0);
        menuControlVariables->currentState = PROGRESSIVE_STATE_WAIT_CLOSE;
        break;
    case PROGRESSIVE_STATE_WAIT_CLOSE:
        switch (cardCheck.result) {
        case MCARD_ANSWER_YES:
            changeScreenVariables(MENU_SCREEN_TITLE);
#if VERSION >= VERSION_US
            messageBox_setAutoConfirm(-1);
#endif
            break;
        }
        break;
    default:
        break;
    }
}
