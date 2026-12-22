#ifndef __DEBUG_STADIUM_VIEWER_STADIUM_VIEWER_H_
#define __DEBUG_STADIUM_VIEWER_STADIUM_VIEWER_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

void stadiumView_relocateCollision(void *arg0);
void stadiumView_drawNormals(void *arg0, void *arg1);
void stadiumView_transformLights(void *arg0);
void fn_1_5540(void);
void stadiumView_setupEnvMapTev(int stage, int indStage, int indMtx, int coord, int map);
void stadiumView_drawEnvMapPreview(void);
s32 debugGetTiledTexelOffset(s32 w, s32 x, s32 y, s32 bpp, s32 flag);
void stadiumView_fillEnvMapWindow(void *arg0, s32 arg1, s32 arg2, f32 arg3);
void stadiumView_fillEnvMap(void *arg0, s32 arg1, s32 arg2, f32 arg3);
void stadiumView_initEnvMapTexture(GXTexObj *arg0, void *arg1, s32 arg2, s32 arg3);
void stadiumView_init(void);
void stadiumView_selectStadium(void);
void stadiumView_update(void);
void stadiumView_relocateStadium(u8 *arg0);
void stadiumView_queueDraw(void);
void stadiumView_drawActors(void *arg0, u8 count, ...);
void stadiumView_drawStadium(void *arg0);
void stadiumView_readPerfMetrics(void);
void stadiumView_applyFog(void);
void stadiumView_resetFog(void);
void stadiumView_updateCamera(void);
void stadiumView_setProjection(f32 arg0);
void stadiumView_editPerfCounters(void);
void stadiumView_editFog(void);
void stadiumView_editCollisionRay(void);
void stadiumView_selectActor(void);

#endif // !__DEBUG_STADIUM_VIEWER_STADIUM_VIEWER_H_
