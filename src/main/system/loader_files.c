#include "main/system/loader_files.h"
#include "main/system/rel_loader.h"
#include "menus/system/menu_screen.h"
#include "main/file/convert_path.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/OS/OSError.h"
#include "main/system/system_state.h"
#include "main/graphics/graphic_state.h"
#include "main/system/controller.h"


s32 s32ProgId;
s32 s32DataId;

const char aaaaDatPath[] = "aaaa.dat";
const char zzzzDatPath[] = "ZZZZ.dat";

void PrepFilesToBeLoaded(void) {
    RelLoaderNode* node;

    node = (RelLoaderNode*)currentDrawingItem;
    g_System.heapLo = (u32)g_Graphic.stackStart;
    g_System.heapHi = (u32)g_Graphic.stackEnd;
    s32ProgId = ConvertPathToEntryNum(&aaaaDatFileDescriptor.path);
    s32DataId = ConvertPathToEntryNum(&zzzzDatFileDescriptor.path);
    node->loaderState = REL_LOADER_START;
    currentDrawingItem->func = handleLoadingProcess;
    OSReport("s32ProgId=%d\n", s32ProgId);
    OSReport("s32DataId=%d\n", s32DataId);
    g_PadSettings.repeatRate = 4;
    g_System.menuEntry = MENU_ENTRY_AFTER_MATCH;
}
