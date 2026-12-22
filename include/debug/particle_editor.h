#ifndef __DEBUG_PARTICLE_EDITOR_H_
#define __DEBUG_PARTICLE_EDITOR_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "debug/debug_camera.h"
#include "debug/debug_menu.h"

/* Particle emitter settings; fields from num on are edited through the
   debug menu, whose item labels give the names. */
typedef struct ParticlePreset {
    /* 0x00 */ void *texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 num;
    /* 0x0C */ s32 size;
    /* 0x10 */ s32 speed;
    /* 0x14 */ s32 slowdown;
    /* 0x18 */ s32 life;
    /* 0x1C */ s32 lifeTurn;
    /* 0x20 */ s32 scaleUp;
    /* 0x24 */ s32 scaleDown;
    /* 0x28 */ s32 additive;
    /* 0x2C */ s32 maxAlpha;
    /* 0x30 */ s32 spAngle;
    /* 0x34 */ s32 hAngMax;
    /* 0x38 */ s32 vAngMin;
    /* 0x3C */ s32 vAngMax;
    /* 0x40 */ u32 color;
    /* 0x44 */ s32 _44;
    /* 0x48 */ s32 bias;
    /* 0x4C */ s32 offsetMode;
} ParticlePreset;

typedef struct FireballPreset {
    /* 0x00 */ void *texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 num;
    /* 0x0C */ s32 tailNum;
    /* 0x10 */ s32 size;
    /* 0x14 */ s32 tailSize;
    /* 0x18 */ s32 length;
    /* 0x1C */ s32 center;
    /* 0x20 */ s32 gray; // red, green and blue of every ball
    /* 0x24 */ s32 trailTexIndex[8]; // one per ball
} FireballPreset; // size: 0x44

enum {
    PARTICLE_EDIT_MENU = 1,
    PARTICLE_EDIT_EMIT = 2,
    PARTICLE_EDIT_LOOP = 4,  // emit every frame
    PARTICLE_EDIT_PRESET = 8 // the preset menu is open
};

/* View of the drawing-script node used by this debug scene. */
typedef struct ParticleEditScene {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct ParticleEditScene *prev;
    /* 0x08 */ struct ParticleEditScene *next;
    /* 0x0C */ struct ParticleEditScene *parent;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ DbgCam *cam;
    /* 0x18 */ void *tex;
    /* 0x1C */ DebugMenu *menu;
    /* 0x20 */ Vec pos;
    /* 0x2C */ f32 radius;
    /* 0x30 */ f32 scale;
    /* 0x34 */ u16 flags; // PARTICLE_EDIT_*
    /* 0x36 */ s8 mode;
    /* 0x37 */ s8 cursor;
} ParticleEditScene;

void particleEdit_setTexture(void *tex);
void particleEdit_emitPreview(void);
void particleEdit_editPresets(void);
void particleEdit_drawTopMenu(void);
void particleEdit_topMenu(void);
void particleEdit_draw(void);
void particleEdit_handleInput(void);
void particleEdit_exit(void);
void particleEdit_update(void);
void particleEdit_loadTexture(void);
void particleEdit_init(void);

#endif // !__DEBUG_PARTICLE_EDITOR_H_
