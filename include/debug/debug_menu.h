#ifndef __DEBUG_DEBUG_MENU_H_
#define __DEBUG_DEBUG_MENU_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXEnum.h"

struct ANIMBank;
struct RepPackedFile;

void debugLoadAnimBank(struct ANIMBank *bank);
void relocatePackedModel(struct RepPackedFile *file);
void fn_1_E8(struct RepPackedFile *file);
void relocatePointerTable(u32 *table, s32 count);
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
struct RepQuad;
void debugQueueTextureQuad(void);
void debugWaitPropTexture(void);
void debugLoadPropTexture(void);
void debugMenu_update(void);
void debugMenu_waitForTool(void);
void debugDrawTextureQuad(struct RepQuad *quad);

#endif // !__DEBUG_DEBUG_MENU_H_
