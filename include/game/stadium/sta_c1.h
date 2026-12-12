#ifndef __GAME_STADIUM_STA_C1_H_
#define __GAME_STADIUM_STA_C1_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/ball/collision_primitives.h"
#include "game/stadium/stadium_framework.h"
#include "static/UnknownHomes_Static.h"

void fn_3_C1964(void);
void fn_3_C1974(int offset);
void fn_3_C19C8(void);
void fn_3_C1C18(struct _CastleCameraSlot* slot);
void fn_3_C2244(void);
void fn_3_C2310(StadiumModel* model, Mtx m);
void fn_3_C23E0(void);
void fn_3_C24A0(void);
void fn_3_C2644(void);
void fn_3_C2974(void);
void fn_3_C298C(void);
E(u8, BOOL) fn_3_C2AA0(Vec* p, f32 w, f32 h);
void fn_3_C2C80(struct _CastleSparkParticle* p, StadiumLink* link);
void fn_3_C2EDC(struct _CastleFlameParticle* p);
BOOL fn_3_C30F0(struct _CastleFlameEmitter* emitter);
void fn_3_C366C(void* handle, u8 idx);
void bowserCastleSomething(void);
void thwomp_screenShake(camera_803c639c_s* cam);
void fn_3_C3C2C(void);
void fn_3_C3E94(Vec* p, int idx);
void fn_3_C3F70(StadiumObject* obj);
void fn_3_C4068(StadiumObject* obj);
void fn_3_C40EC(StadiumObject* obj);
void bowserCastleStarPadsContaactFn(int offset);
void stadiumObjCollision_Castle(s32* idx, s32* count);
void fn_3_C444C(struct _CastleFireballEmitter* handle, StadiumObject* obj);
BOOL fn_3_C4724(struct _CastleSparkEmitter* emitter);
void fn_3_C48D0(struct _CastleFireballEmitter* handle, Vec pos);
void fn_3_C4B80(void);
void fn_3_C4CF4(struct _CastleFlameEmitter* emitter, u8 group);
BOOL fn_3_C4F00(struct _CastleFireballEmitter* handle);
void fn_3_C5304(struct _CastleFireballEmitter* handle, StadiumObject* obj);
void fn_3_C54D0(StadiumObject* obj);
void preDrawCastleFireballParticles(StadiumObject* obj);
void fn_3_C597C(s32 objIndex);
E(u8, BOOL) castleFireballMaybe(struct _CastleFireObj* fire);
void bowserCastleRelated(void);
E(u8, BOOL) fn_3_C625C(StadiumObject* obj);
void flameControl(struct _CastleFireObj* fire);
void stadiumObjRelated_Castle(s32* idx, s32* count);
void fn_3_C7444(StadiumObject* obj);
void thwomp_bounceOffSoundAndVisualFx(void);
BOOL thwomp_smokeRelated(struct _CastleSmokeEmitter* smoke);
void fn_3_C77AC(struct _CastleFireballEmitter* handle, StadiumObject* obj);
void thwomp_slamControl(struct _CastleThwompObj* thwomp);
void processThwompBoundingBoxes(s32* idx, s32* count);
TriangleGroup* fn_3_C823C(int offset, Mtx m);
void initBowserCastleCollisionBoxes(void);
void loadBowserCastle(void** files);

#endif // !__GAME_STADIUM_STA_C1_H_
