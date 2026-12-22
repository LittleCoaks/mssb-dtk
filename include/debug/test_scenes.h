#ifndef __DEBUG_TEST_SCENES_H_
#define __DEBUG_TEST_SCENES_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/GX/GXTexture.h"

void tileAnim_copyTiles(void *src, u8 *tex, u8 *map, s32 w, s32 h);
void tileAnim_draw(void *arg0);
void spriteView_init(void);
void tileAnim_update(void);
void tileAnim_setup(void);
void tileAnim_load(void);
f32 stepClampedValue(u16 flags, BOOL neg, f32 value, f32 opt1, f32 def, f32 opt2, f32 lo, f32 hi);
void bodySim_applyForce(void);
void bodySim_setForceZ(f32 arg0);
void bodySim_setForceY(f32 arg0);
void bodySim_setForceX(f32 arg0);
void bodySim_setForcePoint(f32 arg0);
f32 bodySim_getForceZ(void);
f32 bodySim_getForceY(void);
f32 bodySim_getForceX(void);
f32 bodySim_getForcePoint(void);
void bodySim_drawForceParams(void);
s32 bodySim_editForce(s32 arg0, u16 arg1, u32 arg2, u16 flags);
void bodySim_drawSpinParams(void);
s32 bodySim_editSpin(s32 arg0, u16 arg1, u32 arg2, u16 flags);
void bodySim_drawRod(u8 *base);
void bodySim_drawModeParams(s32 arg0);
s16 bodySim_handleMenu(s16 arg0, u16 arg1, u16 arg2, u16 arg3);
void bodySim_draw(void);
void testMenu_updateBodySim(void);
void bodySim_reset(u8 *arg0);
void testMenu_initBodySim(void);
void texTest_editFullScreen(void *arg0);
void texTest_drawFullScreen(void *arg0);
void texTest_drawTiles(void *arg0);
void texTest_editTiles(void *arg0);
void texTest_load(void);
void texTest_update(void);
void texTest_init(void);
s32 texTest_initTexObj(void *arg0, GXTexObj *arg1, GXTlutObj *arg2, u32 arg3);
void texTest_setupTevStages(void *arg0, u32 *entries);
void texTest_setupVtxFormat(void);
void texTest_setupProjection(void);
void chainTest_drawLinks(void *arg0, s32 arg1, Mtx arg2);
void chainTest_loadTask(void);
void chainTest_startLoad(void);
void chainTest_setupModel(void *arg0);
void chainTest_loadModel(void);
void chainTest_drawGrid(void);
void chainTest_resetRope(DrawingSceneStruct *arg0);
void chainTest_drawLines(DrawingSceneStruct *arg0);
void chainTest_update(void);
void chainTest_editUpdate(void);
void chainTest_waitLoad(void);
void chainTest_init(void);
BOOL chainTest_editParams(DrawingSceneStruct *arg0);
void chainTest_setDefaults(DrawingSceneStruct *arg0);
void waveTest_stepHeights(s32 n, s32 m, f32 *dst, f32 *src, f32 *other);
s32 waveTest_buildVisibleGrid(Mtx44 proj, Mtx view, s32 cols, s32 rows, f32 nearZ, f32 farZ);
void waveTest_draw(f32 argF0, f32 argF1, s32 arg0, s32 arg1, s32 cols, s32 rows);
void testScenes_initCamera(Mtx44 m, f32 *arg1, f32 *arg2);
void waveTest_update(void);
void waveTest_init(void);
void testMenu_select(void);
void testMenu_init(void);
void ropeTest_step(void);
void ropeTest_draw(s32 count);
void ropeTest_applyParams(void);
void ropeTest_calcForces(u8 *arg0, s32 count, Vec *force, f32 stiffness, f32 damping, f32 restLength, f32 drag);
void ropeTest_update(void);
void ropeTest_init(void);
void spriteView_update(void);
void spriteView_spriteTask(void);
void spriteView_loadFile(void);
void spriteView_selectFile(void);
void ropeTest_setupDraw(void);

#endif // !__DEBUG_TEST_SCENES_H_
