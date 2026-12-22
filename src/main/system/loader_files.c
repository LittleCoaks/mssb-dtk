#include "main/system/loader_files.h"
#include "main/system/rel_loader.h"
#include "menus/system/menu_screen.h"
#include "main/file/convert_path.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/OS/OSError.h"

typedef struct {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ u32 unk4;
} Unk8ByteBlock;

// Only the fields PrepFilesToBeLoaded touches.
extern struct {
    /* 0x00 */ u8 _00[0x50];
    /* 0x50 */ Unk8ByteBlock unk50;
} g_Graphic;

extern struct {
    /* 0x00 */ Unk8ByteBlock unk00;
    /* 0x08 */ u8 _08[0x1D - 0x08];
    /* 0x1D */ E(u8, MENU_ENTRY) unk1D;
} lbl_80366158;

extern u8 g_PadSettings[0x10];

s32 s32ProgId;
s32 s32DataId;

// The loader node's view of its scratch area (see DrawingSceneStruct).
typedef struct {
    /* 0x00 */ u8 _00[0x18];
    /* 0x18 */ u16 loaderState;
} LoaderNode;

const char lbl_800E6550[] = "aaaa.dat";
const char lbl_800E655C[] = "ZZZZ.dat";

void PrepFilesToBeLoaded(void) {
    LoaderNode* item;

    item = (LoaderNode*)currentDrawingItem;
    lbl_80366158.unk00.unk0 = g_Graphic.unk50.unk0;
    lbl_80366158.unk00.unk4 = g_Graphic.unk50.unk4;
    s32ProgId = ConvertPathToEntryNum(&aaaaDatFileDescriptor.path);
    s32DataId = ConvertPathToEntryNum(&zzzzDatFileDescriptor.path);
    item->loaderState = 0;
    currentDrawingItem->func = handleLoadingProcess;
    OSReport("s32ProgId=%d\n", s32ProgId);
    OSReport("s32DataId=%d\n", s32DataId);
    g_PadSettings[5] = 4;
    lbl_80366158.unk1D = MENU_ENTRY_AFTER_MATCH;
}
