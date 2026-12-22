#include "mssbTypes.h"

// 0x8006CEBC-0x8006D024: menu-graphics load/unload pair. Kept out of
// challenge_progress.c on evidence (docs/splits.md: scoutFlagHelp_open is installed by
// SetMenuNumber and reads scoutFlagHelpUIRecords from the menu .data block, so it is menu
// glue, not Challenge logic), and the next unit is the Dolphin SDK, so the pair
// gets its own unit until its real neighbours are known.

#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"

extern UIRecordDescriptor scoutFlagHelpUIRecords[];

void scoutFlagHelp_update(void) {
    DrawingSceneStruct* scene = currentDrawingItem;
    s32 i;

    if (g_TeamManagement.scoutFlagHelpCloseRequested) {
        g_TeamManagement.scoutFlagHelpCloseRequested = FALSE;
        for (i = 0; i < 4; i++) {
            text_freeBlock(g_TeamManagement.scoutFlagHelpTextBlocks[i]);
        }
        detachSceneText(scene);
        removeGraphicsElementFromScene(scene);
        removeCurrentDrawingItem();
    }
    if (!g_TeamManagement.unkCF69) {
        g_TeamManagement.unkCF69 = TRUE;
        g_TeamManagement.unkCF6A = TRUE;
    }
}

void scoutFlagHelp_open(void) {
    MenuScene* scene = (MenuScene*)currentDrawingItem;
    s32 i;

    g_TeamManagement.scoutFlagHelpCloseRequested = FALSE;
    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoutFlagHelpUIRecords);
    for (i = 0; i < 4; i++) {
        g_TeamManagement.scoutFlagHelpTextBlocks[i] = text_initializeNewChannel((UnkText988Arg*)scene, i + 2, 0, TEXT_BANK_MENUS, i + TEXT_MENUS_SCOUT_FLAG_HELP, 0);
        screenTextArray.blocks[g_TeamManagement.scoutFlagHelpTextBlocks[i]].justify = 1;
    }
    currentDrawingItem->func = scoutFlagHelp_update;
}
