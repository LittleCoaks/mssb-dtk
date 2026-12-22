#ifndef __GAME_CAMERA_CAMERA_SCRIPT_H_
#define __GAME_CAMERA_CAMERA_SCRIPT_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "game/UnknownHomes_Game.h"


void camScript_initMotions(void);
void camScript_startMotion(void);
int camSpline_findDistanceFrom(int idx, f32 t);
int camSpline_findDistance(f32 t);
void camSpline_sampleCurve(void);
void camSpline_getSample(u32 idx, VecXYZ* outPos, f32* outExtra);
void camSpline_rebuild(void);
void camSpline_reset(int idx);
void camSpline_resetBoth(void);
void camScript_update(void);
BOOL camScript_isFinished(void);
void loadFielderModelsTask(void);
BOOL camScript_runCommands(void);
BOOL fn_3_100018(void);
void camScript_advanceTime(void);
BOOL camScript_updateSimulationHold(void);
void camScript_updateView(void);
void camScript_snapView(void);
void camFilterLookAt(VecXYZ* v);
void camFilterAngles(f32* angles);
void camFilterPosition(void);
void camScript_loadMotionView(void);
void camera_aimFromRadianAngles(void);
void camScript_initFilters(void);
void camEvalViewAtTime(u8* script, u32 time, s16 a, u8 b, CamView* out);
void camMtx_getNegZAxis(Vec* out, Mtx44 m);
void camMtx_getZAxis(Vec* out, Mtx44 m);
void camMtx_getYAxis(Vec* out, Mtx44 m);
void camView_getNegZAxis(Vec* out, CamView* view);
void camMotion_evalTrack(u8* script, u32 time, s16 a, u8 b, CamEval* out);
void fn_3_1054CC(void);
void camSpline_addMotionKey(CamMotionHdr* script, u32 time, s16 trackIdx);
void camVecLerp(Vec* out, Vec* a, Vec* b, f32 t);
void camQuatToMtx(f32* quat, Mtx out);
void camEval_reset(CamEval* e);
u32 camMotion_findTimeKey(u8* script, u32 time);
void camMotion_relocate(u8* hdr);
void camDebugPoints_draw(void);
void camDebug_drawRect(s16 x, s16 y, s16 w, s16 h);
void camDebugPoints_add(f32 x, f32 y, f32 z);
void camDebugPoints_clear(void);
BOOL camGetActorBonePosition(int idx, int bone, Vec* out);
void camScript_getTargetPosition(VecXYZ* v);
int camMotionTable_count(u32* table);
u8* camMotionTable_getEntry(u32* table, int idx);
void camScript_resetMotion(void);
void camScript_releaseFov(void);
void camScript_stop(void);
void camera_switchScene(int scene);
void camera_replay(void);
Vec camFilterStep(Vec prevOut, Vec cur, Vec prevIn, f32 scale, f32 stiffness, f32 damping, f32 length);


void camScript_initScripts(void);
BOOL camScript_loadMotionFile(void);
void camScript_allocMotionBuffers(void);

#endif // !__GAME_CAMERA_CAMERA_SCRIPT_H_
