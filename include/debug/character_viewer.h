#ifndef __DEBUG_CHARACTER_VIEWER_H_
#define __DEBUG_CHARACTER_VIEWER_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXTypes.h"
#include "C3/control.h"
#include "C3/actor.h"
#include "main/model/File_0x800bdd74.h"
#include "main/model/body_physics.h"
#include "debug/rep_7920.h"

typedef struct DbgActorExt DbgActorExt;
typedef struct DbgLight DbgLight;

/* gCharViewPage, index of gCharViewPages. */
enum CHAR_VIEW_PAGE {
    CHAR_VIEW_PAGE_TOP,
    CHAR_VIEW_PAGE_MAIN,
    CHAR_VIEW_PAGE_LIGHTS,
    CHAR_VIEW_PAGE_CAMERA,
    CHAR_VIEW_PAGE_MOTION,
    CHAR_VIEW_PAGE_BONES,
    CHAR_VIEW_PAGE_6,
    CHAR_VIEW_PAGE_SEQUENCE,
    CHAR_VIEW_PAGE_TRACKED_BODY,
    CHAR_VIEW_PAGE_LOOK_AT,
    CHAR_VIEW_PAGE_EFFECT_MENU, // its rows open the pages below, in order
    CHAR_VIEW_PAGE_ARC_EFFECT,
    CHAR_VIEW_PAGE_FIREWORK,
    CHAR_VIEW_PAGE_BURST_EFFECT,
    CHAR_VIEW_PAGE_MOVING_EFFECT,
    CHAR_VIEW_PAGE_FLARE_EFFECT,
    CHAR_VIEW_PAGE_FIRE_EFFECT,
    CHAR_VIEW_PAGE_17,
    CHAR_VIEW_PAGE_COUNT,
};

/* DbgActor.motionBanks and gMotionCategoryNames. */
enum MOTION_CATEGORY {
    MOTION_CATEGORY_BATTER,
    MOTION_CATEGORY_RUNNER,
    MOTION_CATEGORY_FIELDER,
    MOTION_CATEGORY_PITCHER,
    MOTION_CATEGORY_CATCHER,
    MOTION_CATEGORY_DIR,
    MOTION_CATEGORY_OTHER,
    MOTION_CATEGORY_COUNT,
    MOTION_BANK_HAND_POSE = MOTION_CATEGORY_COUNT, // holds the hand pose state, not a motion bank
    MOTION_BANK_COUNT,
};

/* The files of one character in CharacterMotionFiles_debug: two models, then motion banks. The first
 * seven banks are in the order of MOTION_CATEGORY. */
#define CHARACTER_FILE_COUNT 19
#define CHARACTER_FILE_MOTIONS 2

/* Some of the part ids that DbgActor.partIdx is indexed by. */
enum PART {
    PART_LEFT_HAND = 0x13, // a right-handed fielder's glove goes here
    PART_RIGHT_HAND = 0x19,
    PART_LEFT_FOOT = 0x1E,
    PART_RIGHT_FOOT = 0x22,
};

/* Text colours of a menu row, 4 bits each of red, green, blue and alpha. */
enum ROW_COLOR {
    ROW_COLOR_EDIT = 0xF00F,
    ROW_COLOR_SELECTED = 0xFF0F,
    ROW_COLOR_NORMAL = 0xFFFF,
};

/* MotionSetStep.endFrame: use the motion's own length. */
#define MOTION_SET_FULL_LENGTH -2

/* gMotionEffectMode, index of gMotionEffectModeNames. */
enum MOTION_EFFECT_MODE {
    MOTION_EFFECT_OFF,
    MOTION_EFFECT_ON,
    MOTION_EFFECT_NEXT_LOOP,
    MOTION_EFFECT_MODE_COUNT,
};

/* gMotionChangeState */
enum MOTION_CHANGE {
    MOTION_CHANGE_NONE,
    MOTION_CHANGE_REQUESTED,
    MOTION_CHANGE_STARTED, // charView_applyMotionTask is queued
};

#define MOTION_SEQUENCE_STEPS 8
#define HAND_TRACK_COUNT 5

/* A character's model file, after its offsets are made pointers. */
typedef struct CharacterModelFile {
    /*0x00*/ void *texture;
    /*0x04*/ void *layout;
    /*0x08*/ void *geometry;
    /*0x0C*/ void *skin;
    /*0x10*/ void *handAnims;
} CharacterModelFile;

typedef struct DbgActor {
    /*0x000*/ Actor *boneActor; // set by charView_linkHands
    /*0x004*/ Actor *actor;
    /*0x008*/ CharacterModelFile *file;
    /*0x00C*/ u8 _0C[4];
    /*0x010*/ ANIMBank *motionBanks[MOTION_BANK_COUNT]; // by MOTION_CATEGORY
    /*0x030*/ DbgActorExt *ext;
    /*0x034*/ Vec pos;
    /*0x040*/ f32 rotX;
    /*0x044*/ f32 rotY;
    /*0x048*/ f32 rotZ;
    /*0x04C*/ f32 animSpeed;
    /*0x050*/ u8 _50[0x62 - 0x50];
    /*0x062*/ u16 motionId;
    /*0x064*/ u8 _64[0x72 - 0x64];
    /*0x072*/ u16 mirrorPartIdx[0x78]; // for a left-handed character: the bone on the other side
    /*0x162*/ u16 partIdx[0x78]; // model part index by part id, 0xFFFF = none
    /*0x252*/ E(s8, CHAR_ID) charId;
    /*0x253*/ u8 _253;
    /*0x254*/ u8 objectIndex;
    /*0x255*/ u8 actorIndex; // entry in hugeAnimStruct.actorTables[0]
    /*0x256*/ u8 _256[0x25A - 0x256];
    /*0x25A*/ u8 fieldingArm;
    /*0x25B*/ u8 battingStance;
    /*0x25C*/ u8 _25C;
    /*0x25D*/ u8 visible;
    /*0x25E*/ u8 _25E[0x276 - 0x25E];
    /*0x276*/ u8 footFlags;
    /*0x277*/ u8 alpha;
    /*0x278*/ u8 isBatter;
    /*0x279*/ u8 _279[0x27C - 0x279];
} DbgActor; // size 0x27C

/* Same layout as ActRelatedEffect (main/model/actor_util.h). */
typedef struct HandAct {
    /*0x00*/ u32 header;
    /*0x04*/ u8 _04[8];
    /*0x0C*/ HandTrack track;
    /*0x2C*/ u8 _2C[0x5C - 0x2C];
} HandAct; // size 0x5C

/* The hand data charView_linkHands gives a character. */
struct DbgActorExt {
    /*0x00*/ u8 _00[4];
    /*0x04*/ struct {
        /*0x00*/ HandAct act;
        /*0x5C*/ u8 owner;
        /*0x5D*/ u8 _5D[7];
    } hands[2];
    /*0xCC*/ u8 _CC;
    /*0xCD*/ u8 fieldingArm;
    /*0xCE*/ u8 battingStance;
    /*0xCF*/ u8 _CF;
    /*0xD0*/ u8 _D0;
    /*0xD1*/ u8 _D1[3];
}; // size 0xD4

typedef struct HandPoseState {
    /*0x00*/ void *file;
    /*0x04*/ u8 _04[0xC];
    /*0x10*/ HandTrack track;
    /*0x30*/ u8 _30[0x64 - 0x30];
} HandPoseState; // size 0x64

#define HUGE_ANIM_RECORD_T DbgActorExt
#define HUGE_ANIM_OBJECT_T DbgActor
#include "HugeAnimStruct.h"


typedef struct DbgScene {
    /*0x00*/ void (*func)(void);
    /*0x04*/ struct DbgScene *prev;
    /*0x08*/ struct DbgScene *next;
    /*0x0C*/ struct DbgScene *parent;
    /*0x10*/ s16 state;
    /*0x12*/ u16 priority;
    /*0x14*/ void *data;
    /*0x18*/ u16 count;
    /*0x1A*/ u8 pad1A[2];
    /*0x1C*/ u32 tick;
} DbgScene;

typedef struct CharViewTask {
    /*0x00*/ void (*func)(void);
    /*0x04*/ u8 pad4[0xC];
    /*0x10*/ s16 state;
    /*0x12*/ u16 priority;
    /*0x14*/ u8 phase;
    /*0x15*/ s8 step;
    /*0x16*/ u8 pad16[0xA];
    /*0x20*/ u8 cursor;
} CharViewTask;

typedef struct FireEffectTask {
    /*0x00*/ void (*func)(void);
    /*0x04*/ u8 pad4[0xC];
    /*0x10*/ s16 state;
    /*0x12*/ u16 priority;
    /*0x14*/ u8 pad14[0xC];
    /*0x20*/ s32 framesLeft;
    /*0x24*/ s32 partId;
} FireEffectTask;

/* One step of a stored motion set, copied into gMotionSequence. */
typedef struct MotionSetStep {
    /*0x0*/ u8 used;
    /*0x1*/ u8 keepFrame;
    /*0x2*/ s16 category;
    /*0x4*/ s16 motion;
    /*0x6*/ s16 endFrame; // MOTION_SET_FULL_LENGTH, or a frame
} MotionSetStep;

typedef struct MotionSet {
    /*0x00*/ char name[0x10];
    /*0x10*/ MotionSetStep steps[MOTION_SEQUENCE_STEPS];
} MotionSet; // size 0x50

/* One step of the motion sequence being edited or played. */
typedef struct MotionSequenceStep {
    /*0x0*/ s16 category; // index of DbgActor.motionBanks, -1 = unused step
    /*0x2*/ s16 motion;
    /*0x4*/ s16 endFrame; // negative: wait for A
    /*0x6*/ s16 keepFrame; // start the hand tracks at the frame of the step before
} MotionSequenceStep;

typedef struct MotionSetList {
    /*0x0*/ s16 count;
    /*0x2*/ s16 sel;
    /*0x4*/ MotionSet *sets;
} MotionSetList;

typedef struct DbgDrawRow {
    /*0x00*/ s32 id;
    /*0x04*/ void (*fn)();
    /*0x08*/ Mtx mtx;
} DbgDrawRow; // size 0x38

typedef struct DbgCallRow {
    /*0x0*/ s32 id;
    /*0x4*/ void (*fn)(void);
} DbgCallRow; // size 0x8

typedef struct MotionSelection {
    /*0x00*/ u8 _00[0x44];
    /*0x44*/ u8 category;
    /*0x45*/ u8 motion;
    /*0x46*/ u8 reducedModel; // 1: load model1.dat, not model0.dat
    /*0x47*/ u8 _47;
} MotionSelection; // size 0x48

typedef struct CharViewScene {
    /*0x00*/ u8 pad0[0x10];
    /*0x10*/ Mtx view;
    /*0x40*/ E(u8, CHAR_ID) characters[4]; // character per player slot
} CharViewScene; // size 0x44

/* Same layout as C3/light.h's Light, which this unit cannot include (see LITInitColor there). */
struct DbgLight {
    /*0x00*/ u8 _00[0x40];
    /*0x40*/ Vec position;
    /*0x4C*/ Vec worldPosition;
    /*0x58*/ Vec direction;
    /*0x64*/ Vec worldDirection;
    /*0x70*/ GXColor color;
    /*0x74*/ u8 _74[0xC0 - 0x74];
}; // size 0xC0

typedef struct CharViewCamera {
    /*0x00*/ Mtx view;
    /*0x30*/ DbgLight light; // points along the view
    /*0xF0*/ u16 pitch;
    /*0xF2*/ u16 yaw;
    /*0xF4*/ f32 strafe;
    /*0xF8*/ f32 forward; // the distance to the target while orbiting
    /*0xFC*/ Vec target;
    /*0x108*/ Vec eye;
    /*0x114*/ u32 orbit;
    /*0x118*/ u8 useCameraLight;
    /*0x119*/ u8 _119[3];
} CharViewCamera; // size 0x11C

typedef struct MovingEffectTask {
    /*0x00*/ void (*func)(void);
    /*0x04*/ u8 pad4[0xC];
    /*0x10*/ s16 state;
    /*0x12*/ u16 priority;
    /*0x14*/ Vec pos;
    /*0x20*/ Vec vel;
    /*0x2C*/ Vec acc;
    /*0x38*/ s32 effectId;
    /*0x3C*/ u16 framesLeft;
    /*0x3E*/ E(u8, BOOL) first;
    /*0x3F*/ E(u8, BOOL) atFeet;
} MovingEffectTask;

typedef struct DbgFog {
    /*0x00*/ f32 f0;
    /*0x04*/ f32 f4;
    /*0x08*/ f32 f8;
    /*0x0C*/ f32 fC;
    /*0x10*/ u8 pad10[4];
    /*0x14*/ u16 h14;
    /*0x16*/ u8 pad16;
    /*0x17*/ u8 f17;
    /*0x18*/ u8 pad18[5];
    /*0x1D*/ u8 f1D;
} DbgFog;

typedef struct DbgTreeNode {
    /*0x00*/ u8 pad0[8];
    /*0x08*/ struct DbgTreeNode *sibling;
    /*0x0C*/ u8 padC[4];
    /*0x10*/ struct DbgTreeNode *child;
} DbgTreeNode;

/* As in main/effects/particle_effects.c. The first record of a shape is its header: color holds
 * 0x8000 (the points have a z) | the point count, x, y and z hold the range of the coordinates. */
typedef struct FireworkPoint {
    /*0x0*/ u16 color; // index into the colours
    /*0x2*/ u16 x;
    /*0x4*/ u16 y;
    /*0x6*/ u16 z;
} FireworkPoint;

typedef struct DbgFileEnt {
    /*0x0*/ const char *name;
    /*0x4*/ u32 w4;
    /*0x8*/ u32 w8;
    /*0xC*/ u32 wC;
} DbgFileEnt;

s32 charView_formatBoneTree(DbgTreeNode *n, char *buf, s32 pos, s32 w, s32 ret, s32 *rows, s32 *skip, s32 *left);
void fn_1_C5A8(void);
void charView_drawSpotlight(void);
void charView_drawRod(DbgDrawRow *blob);
void charView_rodDrawCallback(BOOL flag);
void charView_startRodTest(void);
void charView_waitRodRelease(void);
void charView_extraHandTask(void);
void charView_startExtraHandTask(void);
void charView_stopCharacterTask(void);
DbgActor *charView_linkHands(DbgActor *src);
void charView_updateFeetFlags(void);
void charView_playMotionEffect(s32 a, s32 b, f32 v);
u8 charView_takeMotionEffectRequest(void);
void charView_requestMotionEffect(void);
BOOL charView_isMotionAdvancing(void);
void charView_setMotionAdvancing(u8 value);
void charView_nextMotionEffectMode(void);
void charView_prevMotionEffectMode(void);
const char *charView_getMotionEffectModeName(void);
f32 charView_getMotionFrame(s32 idx);
void charView_applyMotionSet(s32 row);
void charView_drawSequence(void);
void charView_playSequence(void);
void charView_startSequence(void);
void charView_loadSequenceMotion(void);
void charView_sequencePage(void);
void charView_initMotionSets(void);
void fn_1_E9F8(Actor *m, s32 start, s32 count);
void charView_trackedBodyPage(void);
void charView_attachHands(s32 idx, s32 kind, s32 flag);
void fn_1_F040(void);
void charView_fireEffectPage(void);
void charView_fireEffectTask(void);
void charView_flareEffectPage(void);
void charView_movingEffectPage(void);
void charView_movingEffectTask(void);
void charView_burstEffectPage(void);
void charView_editEffectParam(s32 *vals, u8 *map, s32 n);
void charView_fireworkPage(void);
void charView_arcEffectPage(void);
void charView_effectMenuPage(void);
void charView_loadStarModel(void);
void charView_startStarLoad(void);
u32 charView_getStarTexture(void);
void charView_clearStarTexture(void);
void charView_lookAtPage(void);
void charView_aimAtCamera(DbgActor *a);
void charView_applyMotionTask(void);
void charView_setPlaySpeed(ActorObjectEntry *entry, f32 v);
void charView_drawDiagonalLine(Mtx m, Vec *p, s32 unused, GXColor *c, f32 size);
void charView_drawBones(DbgDrawRow *blob);
void charView_drawBoneAxes(Mtx m, Mtx cam, u32 c0, u32 c1, u32 c2);
void charView_drawGround(DbgDrawRow *blob);
void charView_setTexture(void *tex);
void charView_drawCaptureCube(DbgDrawRow *blob);
void charView_transformLights(void);
void charView_orbitCamera(CharViewCamera *p);
void charView_flyCamera(CharViewCamera *p);
void charView_freeCamera(CharViewCamera *p);
void charView_followCamera(void);
void charView_drawActors(ActorObjectTable *objs, Mtx cam);
void charView_updateModels(void);
void charView_drawModel(DbgDrawRow *s);
void charView_applyAnimation(ActorObjectTable *objs, Mtx cam);
void charView_initLights(void);
void charView_resetCamera(void);
void charView_setupModel(void);
void charView_buildMirrorPartTable(DbgActor *o);
void charView_setActorLight(ActorObjectEntry *entry);
void charView_returnToSelect(void);
void charView_exit(void);
void charView_selectCharacter(void);
void charView_mainPage(void);
void charView_topPage(void);
void fn_1_151F8(void);
void charView_bonePage(void);
void charView_motionPage(void);
void charView_cameraPage(void);
s32 charView_getRowColor(s8 row, s8 cursor);
void fn_1_160F8(s32 dir);
void fn_1_161D0(void);
void charView_resetView(void);
void fn_1_163FC(void);
void charView_stepSelectedBone(s8 delta);
void charView_toggleHandedness(void);
char *charView_getMotionName(s32 a, s32 b);
char *charView_getSelectedMotionName(void);
void charView_editLights(void);
void charView_finishLoad(void);
void charView_loadCharacter(void);
void charView_selectCharacterTask(void);
void charView_update(void);
void charView_setNearProjection(void);
void charView_updateCamera(void);
void charView_initSlots(void);
void charView_init(void);

#endif // !__DEBUG_CHARACTER_VIEWER_H_
