#ifndef __MENUS_RECORDS_REP_0DE0_H_
#define __MENUS_RECORDS_REP_0DE0_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/model/File_0x800bdd74.h"
#include "HugeAnimStruct.h"
#include "menus/system/menu_actor.h"
#include "menus/records/records_flags.h"

typedef MenuActorEntry Rep0DERec28;

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ u8 _pad0[0xC - 0x4];
} Rep0DEAnimSlot; // size 0xC

typedef struct {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ Vec unk3C;
    /* 0x48 */ Vec unk48;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
} Rep0DEMtxBlock; // size 0x5C

extern HugeAnimStruct *lbl_2_bss_340140;
extern Rep0DEMtxBlock menuCamera;
extern u8 drawBufferIndex;
extern Vec trophyFirstModelPrevPos;
extern f32 trophyFirstModelHeading;
extern f32 trophyFirstModelRotation[];
extern f32 trophyCameraPoses[][6];
extern Vec trophyModelPrevPos;
extern f32 trophyModelRotation[];
extern f32 trophyModelHeading;
extern u8 lbl_2_bss_B2A4;
extern u8 trophyCameraMode;

void fn_2_190DC(void *table, void *view);

void recordsTrophy_updateFixedCamera(Rep0DEMtxBlock *self);
void recordsTrophy_updateDebugOrbit(Rep0DEMtxBlock *self);
void recordsTrophy_updateDebugFreeLook(Rep0DEMtxBlock *self);
void recordsTrophy_updateCamera(Rep0DEMtxBlock *self);
void recordsTrophy_updateModels(void);
void recordsTrophy_updateFirstModelHeading(void);
void recordsTrophy_resetPositions(void);
void recordsTrophy_transformLights(void);
void recordsTrophy_initLights(void);
void recordsTrophy_resetCamera(void);
void recordsTrophy_drawModels(void);
void recordsTrophy_drawScene(void);
void recordsTrophy_setSceneActive(f32 arg);
void fn_2_87114(void);
void recordsTrophy_allocModels(void);
void recordsTrophy_initScene(void);
void recordsTrophy_createModels(void *unused, s32 start, s32 count, int animation, int skin);

#endif // !__MENUS_RECORDS_REP_0DE0_H_
