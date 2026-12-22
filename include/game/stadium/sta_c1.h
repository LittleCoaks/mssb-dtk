#ifndef __GAME_STADIUM_STA_C1_H_
#define __GAME_STADIUM_STA_C1_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/ball/collision_primitives.h"
#include "game/stadium/stadium_framework.h"
#include "game/stadium/stadium_hazards.h"
#include "static/UnknownHomes_Static.h"

void castleLightning_stop(void);
void castleLightning_start(int textures);
void castleLightning_strike(void);
void castleLightning_draw(struct _CastleLightningDraw* slot);
void castleLightning_queueDraw(void);
void bowserCastle_drawModelShadow(StadiumModel* model, Mtx m);
void bowserCastle_drawShadows(void);
void castleLightning_updateFlash(void);
void castleLightning_updateTimer(void);
void bowserCastle_requestCleanup(void);
void castleFlame_keepSpawned(void);
E(u8, BOOL) castleFlame_isOnScreen(Vec p, f32 w, f32 h);
void castleFlame_respawnParticle(HazardParticle* p, HazardParticleGroup* flame);
void castleFlame_updateParticle(HazardParticle* p);
BOOL castleFlame_update(HazardParticleGroup* emitter);
void castleFlame_init(HazardParticleGroup* handle, u8 idx);
void castleFlame_spawnAll(void);
void thwomp_screenShake(camera_803c639c_s* cam);
void castleHitMarker_update(void);
void castleHitMarker_setScreenPos(Vec* p, int idx);
void bowserCastle_animateMorphingLava(StadiumObject* obj);
void bowserCastle_animateLava(StadiumObject* obj);
void castleStarPad_setTexture(StadiumObject* obj);
void castleStarPad_ballHit(int offset);
void processCastleStarPadBoundingBoxes(s32* idx, s32* count);
void castleFireball_initExplosion(HazardParticleGroup* handle, StadiumObject* obj);
BOOL castleFireball_updateExplosion(HazardParticleGroup* emitter);
void castleFireball_initUpwardExplosion(HazardParticleGroup* handle, Vec pos);
void castleFireball_setupTrailGX(void);
void castleFireball_drawTrailLayer(HazardParticleGroup* emitter, u8 group);
BOOL castleFireball_updateTrail(HazardParticleGroup* handle);
void castleFireball_initTrail(HazardParticleGroup* handle, StadiumObject* obj);
void postDrawCastleFireballParticles(StadiumObject* obj);
void preDrawCastleFireballParticles(StadiumObject* obj);
void castleFireball_explode(s32 objIndex);
E(u8, BOOL) castleFireball_checkFielderHit(struct _CastleObj* fire);
void castleFireball_updateFielderHits(void);
E(u8, BOOL) castleFireball_checkBallHit(StadiumObject* obj);
void castleFireball_update(struct _CastleObj* fire);
void processCastleFireballBoundingBoxes(s32* idx, s32* count);
void thwomp_setFaceTexture(StadiumObject* obj);
void thwomp_bounceOffSoundAndVisualFx(void);
BOOL thwomp_updateSmoke(HazardParticleGroup* smoke);
void thwomp_initSmoke(HazardParticleGroup* handle, StadiumObject* obj);
void thwomp_slamControl(struct _CastleObj* thwomp);
void processThwompBoundingBoxes(s32* idx, s32* count);
TriangleGroup* bowserCastle_getHazardTriangles(int offset, Mtx m);
void initBowserCastleCollisionBoxes(void);
void loadBowserCastle(void** files);

#endif // !__GAME_STADIUM_STA_C1_H_
