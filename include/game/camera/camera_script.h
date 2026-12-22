#ifndef __GAME_CAMERA_CAMERA_SCRIPT_H_
#define __GAME_CAMERA_CAMERA_SCRIPT_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "game/UnknownHomes_Game.h"


void fn_3_FC448(void);
void fn_3_FC938(void);
int fn_3_FCE38(int idx, f32 t);
int fn_3_FCEB0(f32 t);
void fn_3_FCF24(void);
void fn_3_FD408(u32 idx, VecXYZ* outPos, f32* outExtra);
void fn_3_FD4DC(void);
void camSpline_reset(int idx);
void camSpline_resetBoth(void);
void camScript_update(void);
BOOL camScript_isFinished(void);
void manageDrawingItemState(void);
BOOL fn_3_FDB30(void);
BOOL fn_3_100018(void);
void camScript_advanceTime(void);
BOOL unkPauseSimulationCheck(void);
void fn_3_1000D8(void);
void fn_3_101CC4(void);
void camFilterLookAt(VecXYZ* v);
void camFilterAngles(f32* angles);
void camFilterPosition(void);
void fn_3_104338(void);
void fn_3_1045A8(void);
void fn_3_104740(void);
void camEvalViewAtTime(u8* script, u32 time, s16 a, u8 b, CamView* out);
void fn_3_104A3C(Vec* out, Mtx44 m);
void fn_3_104A88(Vec* out, Mtx44 m);
void fn_3_104AD4(Vec* out, Mtx44 m);
void fn_3_104B20(Vec* out, CamView* view);
void fn_3_104B3C(u8* script, u32 time, s16 a, u8 b, CamEval* out);
void fn_3_1054CC(void);
void fn_3_1054D0(CamMotionHdr* script, u32 time, s16 trackIdx);
void camVecLerp(Vec* out, Vec* a, Vec* b, f32 t);
void camQuatToMtx(f32* quat, Mtx out);
void camEval_reset(CamEval* e);
u32 camScript_findTimeKey(u8* script, u32 time);
void camScriptRelocate(u8* hdr);
void camDebugPoints_draw(void);
void camDebug_drawRect(s16 x, s16 y, s16 w, s16 h);
void camDebugPoints_add(f32 x, f32 y, f32 z);
void camDebugPoints_clear(void);
BOOL camGetActorBonePosition(int idx, int bone, Vec* out);
void camScript_getTargetPosition(VecXYZ* v);
int camCountTableEntries(u32* table);
u8* camScript_getTableEntry(u32* table, int idx);
void camScriptResetState(void);
void fn_3_FBD58(void);
void camScript_stop(void);
void camera_switchScene(int scene);
void camera_replay(void);
Vec camFilterStep(Vec prevOut, Vec cur, Vec prevIn, f32 scale, f32 stiffness, f32 damping, f32 length);


void camScript_initScripts(void);
BOOL loadSomeDataFile(void);
void someAllocFunction(void);

#endif // !__GAME_CAMERA_CAMERA_SCRIPT_H_
