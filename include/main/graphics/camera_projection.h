#ifndef __GRAPHICS_CAMERA_PROJECTION_H_
#define __GRAPHICS_CAMERA_PROJECTION_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/vec.h"
#include "main/model/actor_object.h"
#include "main/system/scene_task_list.h"
#include "main/model/character_model.h"

extern int scissorMode;
extern int currentDrawView;

void setScissorAndProjection(int mode);

/* scissorMode: one view on the full screen, or two views side by side. setScissorMode clamps to these. */
typedef enum SCISSOR_MODE {
    SCISSOR_MODE_FULL = 1,  // one view fills the screen
    SCISSOR_MODE_SPLIT = 2, // two views, one in each half of the screen
} SCISSOR_MODE;

camera_803c639c_s* getDrawCamera(int mode);
camera_803c639c_s* getCameraByMode(int mode);
void setScissorMode(int mode);
int getScissorMode(void);

BOOL isWorldPosOnScreen(Vec* pos);

void applyYScale14Over15(void* arg0, void* arg1);

void updateCameraMatrices(void);

typedef struct lbl_803c60bc_s {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    artificial_padding(0x14, 0x24, f32);
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    artificial_padding(0x2C, 0x3C, f32);
    /* 0x3C */ u8 _3C;
    /* 0x3D */ u8 _3D;
} lbl_803c60bc_s;

extern lbl_803c60bc_s lbl_803C60BC;
extern void* cameraShakeCallback;

void initCameraTask(void);

u32 getCurrentDrawView(void);

DrawingSceneStruct* startActorFadeTask(CharacterModel* obj, struct ActorObjectEntry* entry);
void initCameras(void);

#endif // !__GRAPHICS_CAMERA_PROJECTION_H_
