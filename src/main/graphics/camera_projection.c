#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052694.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "main/graphics/File_0x80052734.h"
#include "Dolphin/mtx.h"
#include "Dolphin/mtxext.h"
#include "stl/math.h"
#include "main/graphics/File_0x80052968.h"
#include "main/graphics/File_0x80052f98.h"

lbl_803c60bc_s lbl_803C60BC;
camera_803c639c_s cameras[4];

// The linker lays out a file's commons in first-use order, and lbl_803C60BC
// comes first. This unreferenced leaf uses it before any function uses
// cameras; mwld dead-strips it.
static lbl_803c60bc_s* cameraProjection_firstCommon(void) { return &lbl_803C60BC; }
#include "main/graphics/look_at.h"
#include "main/graphics/graphic.h"
#include "main/model/character_model.h"
#include "C3/control/frustum.h"
#include "Dolphin/stl.h"
#include "main/system/scene_task_list.h"
#include "main/system/video_rate.h"
#include "main/graphics/screen_size.h"

void actorFadeTask(void);

/* Starts the drawing-item task that fades the actor's alpha from its animation
 * entry; the task ends once obj has another character. */
DrawingSceneStruct* startActorFadeTask(CharacterModel* obj, struct ActorObjectEntry* entry) {
    ActorFadeTask* task = (ActorFadeTask*)insertSceneTask(actorFadeTask, 4);

    task->obj = obj;
    task->entry = entry;
    task->charId = obj->charId;
    return (DrawingSceneStruct*)task;
}

int scissorMode = SCISSOR_MODE_FULL;

/* .sbss is laid out in reverse declaration order. */
int currentDrawView;
void* cameraShakeCallback;

u32 getCurrentDrawView(void) {
    return currentDrawView;
}

void setScissorAndProjection(int mode) {
    if (mode < 0) {
        mode = 0;
    } else if (mode >= 2) {
        mode = 1;
    }
    currentDrawView = mode;
    GXSetProjection((&cameras[2])[mode].proj, GX_PERSPECTIVE);
    if (scissorMode == SCISSOR_MODE_FULL) {
        GXSetScissor(0, 0, GAME_SCREEN_WIDTH, GAME_SCREEN_HEIGHT);
    } else if (scissorMode == SCISSOR_MODE_SPLIT) {
        GXSetScissor(mode * (GAME_SCREEN_WIDTH / 2), 0, GAME_SCREEN_WIDTH / 2, GAME_SCREEN_HEIGHT);
    }
}

camera_803c639c_s* getDrawCamera(int mode) {
    if (mode < 0) {
        mode = 0;
    } else if (mode >= 2) {
        mode = 1;
    }
    return &cameras[mode] + 2;
}

camera_803c639c_s* getCameraByMode(int mode) {
    if (mode < 0) {
        mode = 0;
    } else if (mode >= 2) {
        mode = 1;
    }
    return &cameras[mode];
}

void setScissorMode(int mode) {
    if (mode < SCISSOR_MODE_FULL) {
        mode = SCISSOR_MODE_FULL;
    } else if (mode > SCISSOR_MODE_SPLIT) {
        mode = SCISSOR_MODE_SPLIT;
    }
    scissorMode = mode;
}

int getScissorMode(void) {
    return scissorMode;
}

/* Never called. The original unit keeps 0.0f and 0.25f at the head of its float
 * constants, ahead of those of the first function below that uses floats, so
 * a function that used them was compiled at this point and left out of the
 * final image. Its real body is not known; this one only uses the two values
 * in that order. */
static void unusedProjectionHelper(f32* out) {
    out[0] = 0.0f;
    out[1] = 0.25f;
}

/* Defined with an int-width result, while every caller (via
 * graphics/File_0x800527c4.h) sees a u8 return and truncates it; the header is
 * deliberately not included here so both views can coexist. */
BOOL isWorldPosOnScreen(Vec* pos) {
    Vec v;

    v.x = pos->x;
    v.y = -fabs(pos->y);
    v.z = pos->z;
    PSMTXMultVec(cameras[0].view, &v, &v);
    PSMTX44MultVec(cameras[0].proj, &v, &v);
    return !(v.x > 1.0f | v.x < -1.0f | v.y > 1.0f | v.y < -1.0f | v.z > 0.0f | v.z < -1.0f);
}

void setCameraShakeCallback(fn_800528AC_parameter callback) {
    cameraShakeCallback = callback;
}

void clearCameraShakeCallback(void) {
    cameraShakeCallback = NULL;
}

// Projects a world position through the main camera to screen coordinates.
void worldToScreen(f32 x, f32 y, f32 z, s16* outX, s16* outY) {
    Vec v;

    v.x = x;
    v.y = y;
    v.z = z;
    PSMTXMultVec(cameras[0].view, &v, &v);
    PSMTX44MultVec(cameras[0].proj, &v, &v);
    {
        f32 halfWidth = 320.0f;
        f32 halfHeight = GAME_SCREEN_HEIGHT / 2;

        *outX = (s16)(v.x * halfWidth + halfWidth);
        *outY = (s16)(-v.y * halfHeight + halfHeight);
    }
}

static inline void projectRosterView(camera_803c639c_s* camera, s32 side, f32 left, f32 right, f32 viewL, f32 viewR) {
    f32 scale = 1.0f / camera->zoom;
    C_MTXFrustum(camera->proj, -FRUSTUM_HALF_HEIGHT * scale, FRUSTUM_HALF_HEIGHT * scale, left * scale, right * scale, 1.0f, 512.0f);
    fn_800B806C(side, UI_VIEW_BOTTOM * scale, UI_VIEW_TOP * scale, viewL * scale, viewR * scale, -512.0f, -1.0f, 1280.0f);
}

// The order of the constants shows that the European release has a copy of its own of this function.
#if VERSION >= VERSION_EU
static void beginRosterView(camera_803c639c_s* camera) {
#else
static inline void beginRosterView(camera_803c639c_s* camera) {
#endif
    if (cameraShakeCallback != NULL) {
        ((fn_800528AC_parameter)cameraShakeCallback)(camera);
    }
    makeLookAtMatrix(camera->view, &camera->eye, &camera->Up, &camera->target);
    projectRosterView(camera, 0, 0.25f, -0.25f, -320.0f, 320.0f);
    applyYScale14Over15(camera->view, camera->view);
}

void updateCameraMatrices(void) {
    if (scissorMode == SCISSOR_MODE_FULL) {
        beginRosterView(&cameras[0]);
        projectRosterView(&cameras[0], 0, 0.25f, -0.25f, -320.0f, 320.0f);
    } else if (scissorMode == SCISSOR_MODE_SPLIT) {
        beginRosterView(&cameras[1]);
        projectRosterView(&cameras[1], 1, 0.375f, -0.125f, -160.0f, 160.0f);
        beginRosterView(&cameras[0]);
        projectRosterView(&cameras[0], 0, 0.125f, -0.375f, -160.0f, 160.0f);
    }
    memcpy(&cameras[2], &cameras[0], 2 * sizeof(camera_803c639c_s));
    setUIFrustumScale(cameras[0].zoom);
}

static inline void resetCameras(void) {
    int i;
    camera_803c639c_s* cam;

    scissorMode = SCISSOR_MODE_FULL;
    cam = cameras;
    for (i = 0; i < 2; i++, cam++) {
        f32 inv;

        cam->eye.x = 0.0f;
        cam->eye.y = -1.0f;
        cam->eye.z = -5.0f;
        cam->target.x = 0.0f;
        cam->target.y = -1.0f;
        cam->target.z = -4.0f;
        cam->Up.x = 0.0f;
        cam->Up.y = 1.0f;
        cam->Up.z = 0.0f;
        cam->zoom = 1.0f;
        inv = 1.0f / cam->zoom;
        C_MTXFrustum(cam->proj, -FRUSTUM_HALF_HEIGHT * inv, FRUSTUM_HALF_HEIGHT * inv, 0.25f * inv, -0.25f * inv, 1.0f, 512.0f);
        fn_800B806C(0, UI_VIEW_BOTTOM * inv, UI_VIEW_TOP * inv, -320.0f * inv, 320.0f * inv, -512.0f, -1.0f, 1280.0f);
    }
    lbl_803C60BC._00 = 0.0f;
    lbl_803C60BC._04 = -1.0f;
    lbl_803C60BC._08 = 0.0f;
    lbl_803C60BC._0C = 0.0f;
    lbl_803C60BC._10 = -1.0f;
    lbl_803C60BC._14 = 1.0f;
    lbl_803C60BC._24 = -3.1415927f;
    lbl_803C60BC._28 = 0.0f;
    lbl_803C60BC._2C = 0.0f;
    lbl_803C60BC._3C = 1;
    lbl_803C60BC._3D = 0;
    cameraShakeCallback = NULL;
}

void initCameras(void) {
    resetCameras();
}

void initCameraTask(void) {
    resetCameras();
    currentDrawingItem->func = updateCameraMatrices;
}
