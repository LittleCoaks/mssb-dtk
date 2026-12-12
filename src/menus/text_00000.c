#include "menus/text_00110.h"
#include "static/menu_control.h"
#include "Unknown/File_0x8001e460.h"
#include "Unknown/File_0x8001f228.h"
#include "Unknown/File_0x80062674.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/graphic.h"

extern MenuControl *menuControlVariables;

BOOL fn_80036C88(s32 *src, s32 *dst);
void fn_800B0D28(s32 *sizes);
void _prolog(void);
void _epilog(void);
void fn_2_3C(void);
void fn_2_0(void);

const f32 lbl_2_rodata_0[] = {1.75f, 0.0f, 2.125f, 0.0f};

struct {
    s32 requested[23];
    s32 allocated[23];
    u8 _padB8[8];
} lbl_2_data_0 = {
    {0xA40, 0, 0, 0, 0x900, 0x5E60, 0x4DE0, 0x2700, 0, 0, 0, 0, 0, 0x400, 0x8C0, 0x20, 0x6A0},
};

DrawCallbackNode lbl_2_data_C0 = {0, fn_2_0};

// .text:0x00000088 size:0x88
void _prolog(void) {
    menuControlVariables = &g_MenuControl;
    g_MenuControl.currentScene = 0;
    addDrawCallback(0, &lbl_2_data_C0);
    insertSceneTask(fn_2_708, 0x8000);
    resetCursorFramesTillMovable();
    setNullPtrForStadiumObjs();
    fn_80036C88(lbl_2_data_0.requested, lbl_2_data_0.allocated);
    fn_800B0D28(lbl_2_data_0.allocated);
}

// .text:0x00000068 size:0x20
void _epilog(void) {
    resetGameStadiumStateOnExit();
}

// .text:0x0000003C size:0x2C
void fn_2_3C(void) {
    addDrawCallback(0, &lbl_2_data_C0);
}

// .text:0x00000000 size:0x3C
void fn_2_0(void) {
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
}
