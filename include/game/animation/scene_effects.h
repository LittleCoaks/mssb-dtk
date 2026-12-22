#ifndef __GAME_ANIMATION_SCENE_EFFECTS_H_
#define __GAME_ANIMATION_SCENE_EFFECTS_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/mtx.h"

struct _SceneQuad;

typedef struct _SceneQuad SceneQuad;
typedef struct _SceneParticle SceneParticle;
typedef struct _SceneActor SceneActor;
typedef struct _HudNode HudNode;
typedef struct _HudObj HudObj;
typedef struct _HudKey HudKey;
typedef f32 (*HudEvalFn)(HudNode* node, int frame, Mtx out, f32 t);
typedef struct _ContactWordBuf ContactWordBuf;
typedef struct _SceneEffect SceneEffect;
void screenParticles_drawQuad(SceneQuad* quad);
void screenParticles_setupColorGX(void);
void screenParticles_setupTexturedGX(void);
SceneParticle* sceneParticle_sortByDepth(SceneParticle* head, int count);
void fn_3_BA150(void);
int screenParticles_draw(SceneEffect* effect);
void screenParticles_setVelocity(SceneParticle* p, f32 angle);
void screenParticles_respawn(SceneParticle* p);
void screenParticles_init(SceneEffect* effect);
void screenParticles_start(void);
void screenParticles_startFromScript(void);
void spriteAnimations(void);
void contactWord_removeSceneElement(void);
void fn_3_BC25C(void);
BOOL fn_3_BC274(SceneActor* actor, VecXYZ* a, VecXYZ* b);
void animateDustCloudsBehindFielder_Runner(void);
void maybeFireworks(int a, int b, int index, int c);
void fn_3_BC850(int arg, int index);
void fn_3_BC888(void);
void drawSun(void);
void fn_3_BD1D4(void);
void sunRelated(Mtx view);
void setSunLocation(int a, int b);
void captainStarEffect_stop(void);
void captainStarEffect_update(f32 x, f32 y, f32 z, BOOL isBatter);
void captainStarEffect_start(BOOL isBatter, f32 x, f32 y, f32 z);
void fn_3_BD758(void);
BOOL fn_3_BD7D0(void);
void fn_3_BD7D8(void);
void fn_3_BD7DC(int arg);
void fn_3_BD80C(int arg);
void stadiumStar_installDrawHooks(void);
void contactBurst_draw(ContactWordBuf* buf);
void contactBurst_update(void);
void contactBurst_startAtBatter(void);
void contactBurst_startAtBall(void);
void contactBurst_queueAtBall(void);
void setContactWordSprite(int kind, f32 x, f32 y, f32 z);
void contactWord_update(void);
void contactWord_init(void);
void fn_3_BF070(void);
void pauseStateOnStadiums(void);
void pauseAnimations(void);
void sceneFx_clearAnimEventHooks(void);
void contactWord_loadModels(void);
void maybeHudRelated(void);
BOOL maybeLoadHUDObjectFromMemory(void);
void spriteAnim_draw(HudObj* obj, Mtx view, Vec* origin, HudEvalFn eval);
f32 spriteAnim_evalNode(HudNode* node, int frame, Mtx out, f32 t);
f32 spriteAnim_interpKeys(HudKey* keys, int count, int endFrame, u8 index, u8* outIndex, f32 t);
int batterSwingTrail_draw(void);
void batterSwingTrail_stop(void);
void batterSwingTrail_fadeOut(void);
void batterSwingTrail_start(void);

#endif // !__GAME_ANIMATION_SCENE_EFFECTS_H_
