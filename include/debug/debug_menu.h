#ifndef __DEBUG_DEBUG_MENU_H_
#define __DEBUG_DEBUG_MENU_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXEnum.h"

struct ANIMBank;
struct PackedModelFile;

void debugLoadAnimBank(struct ANIMBank *bank);
void relocatePackedModel(struct PackedModelFile *file);
void fn_1_E8(struct PackedModelFile *file);
void relocatePointerTable(u32 *table, s32 count);
struct DebugMenu;

/* The menu debugMenuDraw and debugMenuHandleInput (main) work on. */
typedef struct DebugMenuItem {
    /* 0x00 */ s32 kind;
    /* 0x04 */ const char *name;
    /* 0x08 */ s32 minValue;
    /* 0x0C */ s32 maxValue;
    /* 0x10 */ s32 step[3]; // indexed by the step speed
    /* 0x1C */ void *value;
    /* 0x20 */ s32 buttons; // buttons that run func
    /* 0x24 */ s32 leafFlag; // func's own data
    /* 0x28 */ s32 (*func)(struct DebugMenu *menu, u16 buttons);
} DebugMenuItem; // size 0x2C

typedef struct DebugMenu {
    /* 0x00 */ const char *title;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 visibleRows;
    /* 0x0C */ s32 top;
    /* 0x10 */ s32 index;
    /* 0x14 */ s32 wrap;
    /* 0x18 */ DebugMenuItem *items;
} DebugMenu;

s32 debugMenuHandleInput(DebugMenu *menu, u16 hold, u16 trg, u16 rep, u8 speedInput);
void debugMenuDraw(DebugMenu *menu, s32 x, s32 y);

void debugMenu_preloadCharacterFiles(void);
void debugMenu_waitCharacterPreload(void);
void debugMenu_startCharacterPreload(void);
void fn_1_5E8(void);
void debugDrawTestQuads(void);
void debugDrawGrid(s32 zCells, s32 xCells, f32 scale);
void debugSetupVtxFormat(GXTevMode mode, s32 texFrac, BOOL hasNormals);
void _epilog(void);
void _unresolved(void);
void _prolog(void);
void debugMenu_init(void);
void debugMenu_reinit(void);
struct TextureQuadDraw;
void debugQueueTextureQuad(void);
void debugWaitPropTexture(void);
void debugLoadPropTexture(void);
void debugMenu_update(void);
void debugMenu_waitForTool(void);
void debugDrawTextureQuad(struct TextureQuadDraw *quad);

#endif // !__DEBUG_DEBUG_MENU_H_
