#ifndef __GAME_CAMERA_CAMERA_SCRIPT_H_
#define __GAME_CAMERA_CAMERA_SCRIPT_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "game/UnknownHomes_Game.h"

// One sampled step of the camera spline (0x40 bytes). v[0..2] position, v[3..4] extra channels, v[15] cumulative distance.
typedef struct CamSample {
    f32 v[16];
} CamSample;

// One control point of the camera spline (0x34 bytes).
typedef struct CamPoint {
    f32 v[13];
} CamPoint;

// Result block filled in by fn_3_104B3C (0x88 bytes).
typedef struct CamEval {
    f32 m[4][4];
    f32 _40;
    f32 _44;
    f32 _48;
    f32 _4C;
    f32 _50;
    f32 _54;
    VecXYZ _58;
    VecXYZ _64;
    VecXYZ _70;
    f32 _7C;
    f32 _80;
    u8 _84;
} CamEval; // size 0x88

// View description derived from an evaluated camera key (0x58 bytes).
typedef struct CamView {
    VecXYZ pos;
    VecXYZ tgt;
    VecXYZ axes[3];
    f32 fov;
    VecXYZ up;
    f32 _4C;
    f32 _50;
    u8 _54;
} CamView;

// Camera script interpreter state, one per camera view at g_Camera + 0x120 (0x9BC bytes each).
// BEGIN CamScript
// Header of a loaded camera script file; the offsets are relocated to pointers on load.
typedef struct CamScriptHdr {
    /* 0x00 */ u8 _00[4];
    /* 0x04 */ u16 length;
    /* 0x06 */ s16 numTracks;
    /* 0x08 */ u8* streams[2]; // Stream 0 holds time keys. Channel N starts at stream N + 1.
} CamScriptHdr;

typedef struct CamScriptKey {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 pos[3];
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ u32 frame;
} CamScriptKey;

// Camera path: control points copied from the script keys, and the samples computed from them (0x48 bytes).
typedef struct CamSpline {
    /* 0x00 */ CamPoint* pts;
    /* 0x04 */ s32 numPts;
    /* 0x08 */ s32 _08;
    /* 0x0C */ VecXYZ up;
    /* 0x18 */ CamSample* samples;
    /* 0x1C */ s32 segmentSteps; // samples taken in the segment being evaluated
    /* 0x20 */ s32 numSamples;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 curveType; // 0 is a uniform cubic B-spline, anything else a Catmull-Rom spline
    /* 0x2C */ f32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34;
    /* 0x38 */ s32 _38;
    /* 0x3C */ s32 _3C;
    /* 0x40 */ s32 _40;
    /* 0x44 */ f32 _44;
} CamSpline;

typedef struct CamScript {
    /* 0x0000 */ s32* _0000;
    /* 0x0004 */ s32* _0004;
    /* 0x0008 */ s32 _0008;
    /* 0x000C */ s32 _000C;
    /* 0x0010 */ s32 _0010;
    /* 0x0014 */ s32 _0014;
    /* 0x0018 */ s32 _0018;
    /* 0x001C */ CamSpline spline;
    /* 0x0064 */ VecXYZ _0064;
    u8 _pad0070[0x18];
    /* 0x0088 */ VecXYZ _0088;
    u8 _pad0094[0x4];
    /* 0x0098 */ VecXYZ* _0098;
    /* 0x009C */ CamScriptKey* _009C;
    /* 0x00A0 */ f32 _00A0;
    /* 0x00A4 */ f32 _00A4;
    /* 0x00A8 */ f32 _00A8;
    /* 0x00AC */ VecXYZ _00AC;
    /* 0x00B8 */ VecXYZ _00B8;
    /* 0x00C4 */ VecXYZ _00C4;
    /* 0x00D0 */ VecXYZ _00D0;
    /* 0x00DC */ VecXYZ _00DC;
    /* 0x00E8 */ VecXYZ _00E8;
    u8 _pad00F4[0xC];
    /* 0x0100 */ f32 _0100;
    /* 0x0104 */ f32 _0104;
    /* 0x0108 */ f32 _0108;
    /* 0x010C */ f32 _010C;
    /* 0x0110 */ f32 _0110;
    /* 0x0114 */ f32 _0114;
    /* 0x0118 */ u32 _0118;
    /* 0x011C */ u32 _011C;
    /* 0x0120 */ s32 _0120;
    /* 0x0124 */ s32 _0124;
    /* 0x0128 */ s32 _0128[0x200];
    /* 0x0928 */ s32 _0928;
    /* 0x092C */ s32 _092C;
    u8 _pad0930[0x4];
    /* 0x0934 */ s32 _0934;
    /* 0x0938 */ s32 _0938;
    /* 0x093C */ s32 _093C;
    /* 0x0940 */ s16 _0940;
    /* 0x0942 */ s16 _0942;
    /* 0x0944 */ s16 _0944;
    /* 0x0946 */ s16 _0946;
    /* 0x0948 */ s16 _0948;
    /* 0x094A */ s16 _094A;
    /* 0x094C */ s16 _094C;
    /* 0x094E */ s16 _094E;
    /* 0x0950 */ s16 _0950;
    u8 _pad0952[0x2];
    /* 0x0954 */ s16 _0954;
    /* 0x0956 */ s16 _0956;
    /* 0x0958 */ s16 _0958;
    /* 0x095A */ s16 _095A;
    u8 _pad095C[0x2];
    /* 0x095E */ s16 _095E;
    /* 0x0960 */ s16 _0960;
    /* 0x0962 */ s16 _0962;
    u8 _pad0964[0x8];
    /* 0x096C */ s16 _096C[4];
    /* 0x0974 */ s16 _0974;
    /* 0x0976 */ s16 _0976;
    u8 _pad0978[0x4];
    /* 0x097C */ s16 _097C;
    u8 _pad097E[0x6];
    /* 0x0984 */ s16 _0984;
    /* 0x0986 */ s16 _0986;
    /* 0x0988 */ s16 _0988;
    u8 _pad098A[0x6];
    /* 0x0990 */ u8* _0990;
    u8 _pad0994[0x7];
    /* 0x099B */ u8 _099B[4];
    /* 0x099F */ u8 _099F;
    u8 _pad09A0[0x7];
    /* 0x09A7 */ u8 _09A7;
    /* 0x09A8 */ u8 _09A8;
    /* 0x09A9 */ u8 _09A9;
    /* 0x09AA */ u8 _09AA;
    /* 0x09AB */ u8 _09AB;
    /* 0x09AC */ u8 _09AC;
    /* 0x09AD */ u8 _09AD;
    /* 0x09AE */ u8 _09AE;
    /* 0x09AF */ u8 _09AF;
    /* 0x09B0 */ u8 _09B0;
    /* 0x09B1 */ u8 _09B1;
    /* 0x09B2 */ u8 _09B2;
    /* 0x09B3 */ u8 _09B3;
    /* 0x09B4 */ u8 _09B4;
    /* 0x09B5 */ u8 _09B5;
    /* 0x09B6 */ u8 _09B6;
    /* 0x09B7 */ u8 _09B7;
    u8 _pad09B8[0x1];
    /* 0x09B9 */ u8 _09B9;
    u8 _pad09BA[0x2];
} CamScript; // size 0x9BC
// END CamScript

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
void fn_3_1054D0(CamScriptHdr* script, u32 time, s16 trackIdx);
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
