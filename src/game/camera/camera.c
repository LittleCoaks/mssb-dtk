#define SQRT2_LINKAGE static
#include "game/camera/camera.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA_FN getRepHeaderData_camera
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "game/camera/camera_script.h"
#include "game/math/game_math.h"
#include "Dolphin/gx.h"
#include "Dolphin/rand.h"
#include "game/ball/collision_primitives.h"
#include "game/math/spline.h"
#include "main/graphics/File_0x80052734.h"

typedef struct {
    /* 0x00 */ VecXYZ eye;
    /* 0x0C */ f32 zoom;
    /* 0x10 */ sAng angles[2]; // yaw, pitch
} CamFixedView; // size 0x14

typedef struct {
    /* 0x0 */ s16 views[3]; // rows of cameraData_homePlateViews
    /* 0x6 */ s16 segmentFrames[2]; // 0 in [1] makes the path two views long
    /* 0xA */ u8 splineInd;
    // pad to 0xc
} CamViewPath;

typedef struct {
    /* 0x00 */ f32 velocityMult;
    /* 0x04 */ f32 maxVelocity;
    /* 0x08 */ f32 specializedMaxVelocity;
    /* 0x0C */ f32 yOffset;
    /* 0x10 */ f32 maxYOffset;
    /* 0x14 */ f32 heightMult;
    /* 0x18 */ f32 defaultVel;
} LiveCamDistParams;

typedef struct {
    /* 0x0 */ f32 minDist;
    /* 0x4 */ f32 maxDist;
    /* 0x8 */ f32 zoom;
    /* 0xC */ s16 frames;
} CamActionZoomParams;

typedef struct {
    /* 0x00 */ VecXYZ eye;
    /* 0x0C */ VecXYZ target;
    // The zoom goes from ...Near to ...Far as the ball gets from nearDist to farDist away.
    /* 0x18 */ f32 zoomNear;
    /* 0x1C */ f32 zoomFar;
    /* 0x20 */ f32 heldZoomNear; // while a fielder has the ball
    /* 0x24 */ f32 heldZoomFar;
    /* 0x28 */ f32 nearDist;
    /* 0x2C */ f32 farDist;
} CamReplayShot;

static struct {
    u32 counter;
    u8 unk_4[0x50];
} cameraShake;
static u32 lbl_3_bss_40;
extern u8 g_UnkSimulation_31AC0[];
extern u8* lbl_3_common_bss_1323C;

// Common .bss owned by this TU (0xDE94-0x1323C), defined last-to-first since
// MWCC emits common symbols in reverse order. mwld inflates the first one
// (g_CamScriptContext, real size 0x240) to the whole group's size (0x2AF4).
inMemCamera g_Camera;
inMemCamera* g_pCamera;
CamScriptContext g_CamScriptContext;

s16 atBatViewIds[2] = { 1, 2 };
u8 framesToSwitchCam[2] = { 25, 45 };

CamFixedView cameraData_homePlateViews[89] = {
    { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },      { { 0.00f, 6.00f, -10.58f }, 0.63f, { 0x400, -0xc2 } },
    { { 0.00f, 5.75f, -13.50f }, 0.63f, { 0x400, 0xf39 } },   { { 0.00f, 4.50f, -11.00f }, 1.00f, { 0x400, -0xa0 } },
    { { 0.00f, 3.10f, -10.20f }, 1.28f, { 0x400, -0x6c } },   { { 0.00f, 3.02f, -8.66f }, 0.80f, { 0x400, -0x71 } },
    { { 0.00f, 8.00f, -14.50f }, 0.80f, { 0x400, -0xc8 } },   { { 0.00f, 5.40f, -7.80f }, 0.58f, { 0x400, -0xe6 } },
    { { 0.00f, 5.40f, -7.80f }, 0.58f, { 0x400, -0xe6 } },    { { 0.00f, 5.40f, -7.80f }, 0.58f, { 0x400, -0xe6 } },
    { { -21.26f, 3.91f, -9.85f }, 0.75f, { 0xa1, -0x17 } },   { { -7.74f, 3.97f, -18.00f }, 0.72f, { 0x2f3, -0x7 } },
    { { 2.51f, 1.50f, -11.78f }, 0.70f, { 0x473, 0xf } },     { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },
    { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },      { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },
    { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },      { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },
    { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },      { { 0.00f, 1.00f, -5.00f }, 1.00f, { 0x400, 0xa } },
    { { -22.82f, 9.51f, 27.07f }, 0.65f, { 0xdc8, -0x59 } },  { { -20.14f, 3.83f, 5.92f }, 0.65f, { 0xae, 0x38 } },
    { { -10.79f, 5.18f, 2.75f }, 0.75f, { 0x38d, 0x1d } },    { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },
    { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },   { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } },
    { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },   { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },
    { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } }, { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },
    { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },   { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } },
    { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },   { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },
    { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } }, { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },
    { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },   { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } },
    { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },   { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },
    { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } }, { { -30.79f, 7.76f, 40.71f }, 0.73f, { 0x2e4, 0x1e } },
    { { -30.81f, 7.61f, 40.49f }, 0.74f, { 0x14f, 0x32 } },   { { -10.65f, 2.58f, -12.77f }, 0.80f, { 0x258, -0x12 } },
    { { 55.65f, 18.80f, 70.30f }, 1.00f, { 0x9ff, -0xac } },  { { 50.85f, 18.80f, 75.15f }, 1.00f, { 0x9ff, -0xac } },
    { { 50.85f, 18.80f, 75.15f }, 1.00f, { 0x9ff, -0xac } },  { { -55.65f, 18.80f, 70.30f }, 1.00f, { 0xe07, -0xac } },
    { { -50.85f, 18.80f, 75.15f }, 1.00f, { 0xe07, -0xac } }, { { -50.85f, 18.80f, 75.15f }, 1.00f, { 0xe07, -0xac } },
    { { 13.25f, 1.55f, -11.90f }, 1.00f, { 0x716, 0xb } },    { { 13.25f, 1.55f, -11.90f }, 1.00f, { 0x406, 0xb } },
    { { 13.25f, 1.55f, -11.90f }, 1.00f, { 0x406, 0xb } },    { { -13.25f, 1.55f, -11.90f }, 1.00f, { 0xea, 0xb } },
    { { -13.25f, 1.55f, -11.90f }, 1.00f, { 0x3fa, 0xb } },   { { -13.25f, 1.55f, -11.90f }, 1.00f, { 0x3fa, 0xb } },
    { { 0.00f, 59.60f, 21.25f }, 1.00f, { 0xc00, -0x3c5 } },  { { 0.00f, 59.60f, 36.85f }, 1.00f, { 0xc00, -0x3c5 } },
    { { 0.00f, 59.60f, 36.85f }, 1.00f, { 0xc00, -0x3c5 } },  { { 10.10f, 1.40f, -7.65f }, 1.00f, { 0x64d, 0x8 } },
    { { 1.44f, 1.95f, 21.70f }, 1.00f, { 0xbbb, -0x22 } },    { { 10.10f, 1.40f, -7.65f }, 1.00f, { 0x64d, 0x8 } },
    { { -22.30f, 3.00f, -4.00f }, 1.00f, { 0x134, -0x22 } },  { { -22.30f, 3.00f, -4.40f }, 1.00f, { 0xd6, -0x22 } },
    { { 0.00f, 3.24f, -11.90f }, 1.30f, { 0x400, -0x60 } },   { { 3.61f, 0.32f, -0.34f }, 1.30f, { 0x7f5, 0x7 } },
    { { 3.61f, 1.33f, -2.01f }, 1.30f, { 0x6e7, -0x2e } },    { { 3.61f, 0.32f, -0.34f }, 1.30f, { 0x7f5, 0x7 } },
    { { 3.61f, 1.33f, -2.01f }, 1.30f, { 0x6e7, -0x2e } },    { { -3.61f, 0.32f, -0.34f }, 1.30f, { 0xb, 0x7 } },
    { { -3.61f, 1.33f, -2.01f }, 1.30f, { 0x119, -0x2e } },   { { -3.61f, 0.32f, -0.34f }, 1.30f, { 0xb, 0x7 } },
    { { -3.61f, 1.33f, -2.01f }, 1.30f, { 0x119, -0x2e } },   { { 0.00f, 0.81f, 12.04f }, 1.30f, { 0x400, 0x16 } },
    { { 0.00f, 2.45f, 12.04f }, 1.30f, { 0x400, -0x6a } },    { { 0.00f, 0.81f, 12.04f }, 1.30f, { 0x400, 0x16 } },
    { { 0.00f, 2.45f, 12.04f }, 1.30f, { 0x400, -0x6a } },    { { -4.00f, 1.00f, 32.50f }, 1.40f, { 0xc62, 0x12 } },
    { { -11.25f, 3.40f, -12.50f }, 0.80f, { 0x291, -0x5b } }, { { 4.00f, 1.00f, 32.50f }, 1.40f, { 0xb9e, 0x12 } },
    { { 11.25f, 3.40f, -12.50f }, 0.80f, { 0x56f, -0x5b } },  { { 0.00f, 57.01f, -46.52f }, 1.00f, { 0x400, 0xe24 } },
    { { 0.00f, 57.01f, -46.52f }, 1.00f, { 0x400, 0xe24 } },  { { 0.00f, 13.64f, -43.81f }, 0.89f, { 0x400, 0xfa7 } },
    { { 0.00f, 76.45f, -58.87f }, 1.57f, { 0x400, 0xe09 } },  { { 0.00f, 5.25f, -13.50f }, 0.54f, { 0x400, 0xfc5 } },
    { { -9.56f, 7.48f, -10.95f }, 0.64f, { 0x2e3, 0xf3e } },  { { 0.00f, 57.01f, -46.52f }, 1.00f, { 0x400, 0xe24 } },
    { { 0.00f, 0.80f, -20.00f }, 1.00f, { 0x400, 0x0 } },
};
CamViewPath cameraViewPaths[34] = {
    { { 0xa, 0xb, 0xc}, { 0xc8, 0x12c }, 0x1 },
    { { 0xa, 0xb, 0xc}, { 0xc8, 0x12c }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x0, 0x1, 0x2}, { 0x64, 0x64 }, 0x1 },
    { { 0x14, 0x15, 0x16}, { 0xdc, 0xb4 }, 0x1 },
    { { 0x17, 0x18, 0x19}, { 0x104, 0xb4 }, 0x1 },
    { { 0x1a, 0x1b, 0x1c}, { 0x104, 0xb4 }, 0x1 },
    { { 0x1d, 0x1e, 0x1f}, { 0x104, 0xb4 }, 0x1 },
    { { 0x20, 0x21, 0x22}, { 0x104, 0xb4 }, 0x1 },
    { { 0x23, 0x24, 0x25}, { 0x104, 0xb4 }, 0x1 },
    { { 0x26, 0x27, 0x28}, { 0x104, 0xb4 }, 0x1 },
    { { 0x29, 0x2a, 0x2b}, { 0x104, 0xb4 }, 0x1 },
    { { 0x41, 0x42, 0x43}, { 0x12c, 0x0 }, 0x0 },
    { { 0x44, 0x45, 0x46}, { 0x12c, 0x0 }, 0x0 },
    { { 0x47, 0x48, 0x49}, { 0x12c, 0x0 }, 0x0 },
    { { 0x4a, 0x4b, 0x4c}, { 0x12c, 0x0 }, 0x0 },
    { { 0x4d, 0x4e, 0x4f}, { 0x12c, 0x0 }, 0x0 },
    { { 0x3b, 0x3b, 0x3b}, { 0x64, 0x0 }, 0x0 },
    { { 0x3c, 0x3c, 0x3c}, { 0x64, 0x0 }, 0x0 },
    { { 0x3d, 0x3d, 0x3d}, { 0x64, 0x0 }, 0x0 },
    { { 0x3e, 0x3f, 0x3f}, { 0xc8, 0x0 }, 0x0 },
    { { 0x3b, 0x3b, 0x3b}, { 0x64, 0x0 }, 0x0 },
    { { 0x41, 0x42, 0x40}, { 0x3c, 0x3c }, 0x0 },
    { { 0x43, 0x44, 0x40}, { 0x3c, 0x3c }, 0x0 },
    { { 0x45, 0x46, 0x40}, { 0x3c, 0x3c }, 0x0 },
    { { 0x47, 0x48, 0x40}, { 0x3c, 0x3c }, 0x0 },
    { { 0x49, 0x4a, 0x40}, { 0x3c, 0x3c }, 0x0 },
    { { 0x4b, 0x4c, 0x40}, { 0x3c, 0x3c }, 0x0 }
};

typedef struct{
    /* 0x00 */ f32 zoneZ[5]; // z where each liveCamZones row applies, blended in between
    /* 0x14 */ f32 pullZ;    // the target's z is pulled toward this by the zone's pullWeight
    /* 0x18 */ f32 xScale;
} LiveCamTargetParams;

LiveCamTargetParams liveCamTargetParams = {
    { -20, -10, -3, 40, 100 },
    50,
    0.9,
};

typedef struct {
    /* 0x0 */ f32 pitch;
    /* 0x4 */ f32 dist;
    /* 0x8 */ f32 pullWeight;
} LiveCamZone;

LiveCamZone liveCamZones[] = {
    { -1.2, 60, 0.1 }, { -0.7, 60, 0.2 }, { -0.48, 40, 0.2 }, { -0.5, 50, 0.2 }, { -0.6, 60, 0.2 },
};

typedef struct {
    /* 0x0 */ f32 maxYawX; // the target's x where the yaw reaches maxYaw
    /* 0x4 */ f32 maxYaw;
} LiveCamYawParams;

LiveCamYawParams liveCamYawParams = {
    70,
    0.65,
};

LiveCamDistParams liveCamDistParams = {
    0.1f, 1.25f, 1.1f, 5.f, 17.f, 0.02f, 1.f,
};

CamReplayShot liveBallReplayShots[12] = {
    { { 0, 5.5, -10 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { 0, 8, -10 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { 30, 10.5, 1.5 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { 13.5, 8.5, -13.5 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { 48, 17, 22 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { -30, 10.5, 1.5 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { -13.5, 8.5, -13.5 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { -48, 17, 22 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { 17, 17, 80 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { 55.45, 8, 75.85 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { -17, 17, 80 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
    { { -55.45, 8, 75.85 }, { 0, 2, 5 }, 1, 3, 1.5, 4, 30, 100 },
};
u8 liveBallReplayShotAreas[12] = {
    0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4,
};
CamFixedView minigameResultsViews[] = {
    { { 0.00f, 1.24f, -19.15f }, 0.86f, { 0x400, 0x25 } },  { { 0.00f, 2.58f, -12.36f }, 0.51f, { 0x400, 0xff5 } },
    { { 0.00f, 2.58f, -12.36f }, 0.51f, { 0x400, 0xff5 } }, { { 0.00f, 2.58f, -12.36f }, 0.51f, { 0x400, 0xff5 } },
    { { 0.00f, 2.58f, -12.36f }, 0.51f, { 0x400, 0xff5 } }, { { 0.00f, 2.58f, -12.36f }, 0.51f, { 0x400, 0xff5 } },
    { { 0.00f, 2.58f, -12.36f }, 0.51f, { 0x400, 0xff5 } }, { { 0.00f, 2.98f, -19.26f }, 0.71f, { 0x400, 0x1f } },
    { { 0.00f, 2.98f, -19.26f }, 0.71f, { 0x400, 0x1f } },  { { 0.00f, 2.98f, -19.26f }, 0.71f, { 0x400, 0x1f } },
    { { 0.00f, 2.98f, -14.26f }, 0.71f, { 0x400, 0x1f } },  { { 0.00f, 2.98f, -19.26f }, 0.71f, { 0x400, 0x1f } },
    { { 0.00f, 2.98f, -19.26f }, 0.71f, { 0x400, 0x1f } },  { { 0.00f, 2.98f, -19.26f }, 0.71f, { 0x400, 0x1f } },
};
CamFixedView practiceViews[1] = {
    { { 0, 5.75, -2.4 }, 0.63f, 0x0400, -0xc2 },
};
s16 practiceViewBlendFrames = 12;
CamActionZoomParams actionZoomParams[] = {
    { 25.00f, 30.00f, 1.00f, 0x2d }, { 30.00f, 35.00f, 1.00f, 0x2d }, { 25.00f, 30.00f, 1.00f, 0x3c },
    { 25.00f, 30.00f, 1.00f, 0x1e }, { 25.00f, 30.00f, 1.00f, 0x2d },
};

// FABRICATED
inline void camLoadView(CamFixedView* p) {
    VEC_COPY(&g_pCamera->viewEye, &p->eye);
    g_pCamera->viewYaw = p->angles[0];
    g_pCamera->viewPitch = p->angles[1];
    g_pCamera->zoom = p->zoom;
}

void inline camera_setEyeAndTarget(Vec* v, f32 c, f32 s);

#define CAM_AIM_CALCULATE(pitch, radius, sinPitch, yaw, sinYaw, cosYaw, offset) \
    do { \
        pitch = shortAngleToRad_Capped(g_pCamera->viewPitch); \
        radius = COSF(pitch) * 20.0f; \
        sinPitch = SINF(pitch); \
        yaw = shortAngleToRad_Capped(g_pCamera->viewYaw); \
        cosYaw = COSF(yaw); \
        sinYaw = SINF(yaw); \
        offset.x = cosYaw * radius; \
        offset.z = sinYaw * radius; \
        offset.y = sinPitch * 20.0f; \
        camera_setEyeAndTarget(&offset, cosYaw, sinYaw); \
    } while (0)

#define CAM_AIM_FROM_VIEW_ANGLES() \
    do { \
        f32 cosYaw; \
        f32 radius; \
        f32 pitch; \
        f32 sinPitch; \
        f32 yaw; \
        f32 sinYaw; \
        Vec offset; \
        CAM_AIM_CALCULATE(pitch, radius, sinPitch, yaw, sinYaw, cosYaw, offset); \
    } while (0)

// The two sites share the pitch and radius temporaries in reverse order.
#define CAM_AIM_PRIMARY(pitch, radius) \
    do { \
        Vec offset; \
        f32 sinPitch; \
        f32 yaw; \
        f32 sinYaw; \
        f32 cosYaw; \
        CAM_AIM_CALCULATE(pitch, radius, sinPitch, yaw, sinYaw, cosYaw, offset); \
    } while (0)

#define CAM_AIM_SECONDARY(pitch, radius) \
    do { \
        Vec offset; \
        f32 sinYaw; \
        f32 yaw; \
        f32 sinPitch; \
        f32 cosYaw; \
        CAM_AIM_CALCULATE(pitch, radius, sinPitch, yaw, sinYaw, cosYaw, offset); \
    } while (0)

// .text:0x0001CE90 size:0x9DC mapped:0x8065BF24
void cameraControl(void) {
    f32 temp1;
    f32 temp2;
    u8 status;

    g_pCamera = &g_Camera;
    status = g_GameLogic.gameStatus;
    if (status == GAME_STATUS_DEFAULT || status == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
        camera_resetForAtBat();
    }

rescan:
    g_pCamera->viewport = returnScissorMode();
    if (g_pCamera->viewport > 2) {
        g_pCamera->viewport = 2;
    }

    while (g_pCamera->viewport != 0) {
        g_pCamera->viewport -= (g_pCamera->viewport != 0);
        g_CamScriptContext.script = (CamScript*)((u8*)g_pCamera + 0x120 + g_pCamera->viewport * sizeof(CamScript));

        if (g_CamScriptContext.script->activeInd != 0) {
            camScript_update();
            if (g_pCamera->splitScreenStarted == 1) {
                g_pCamera->splitScreenStarted = 0;
                goto rescan;
            }
        } else if (g_GameLogic.gameStatus >= GAME_STATUS_0x1B &&
                   g_GameLogic.gameStatus <= GAME_STATUS_MINIGAME_READY) {
            camLoadView(&cameraData_homePlateViews[88]);
            CAM_AIM_PRIMARY(temp2, temp1);
        } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_NONE ||
                   g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_TOY_FIELD ||
                   g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING ||
                   g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING) {
            camera_updateForGameStatus();
        } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
            camLoadView(&cameraData_homePlateViews[88]);
            CAM_AIM_SECONDARY(temp1, temp2);
        } else if ((u8)(g_GameLogic.secondaryGameMode - SECONDARY_GAME_MODE_BOBOMB_DERBY) <= 3 ||
                   (u8)(g_GameLogic.secondaryGameMode - SECONDARY_GAME_MODE_STAR_DASH) <= 1 ||
                   g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PIRANHA_PANIC) {
            camera_updateForGameStatus();
        } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
            camLoadView(&cameraData_homePlateViews[87]);
            CAM_AIM_SECONDARY(temp1, temp2);
        } else if ((u8)(g_GameLogic.secondaryGameMode - SECONDARY_GAME_MODE_PRACTICE_PITCHING) <= 1 ||
                   g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_FIELDING) {
            camera_updateForGameStatus();
            if (g_Practice.instructionNumber >= 0) {
                camera_updatePracticeView();
            } else {
                g_Camera.practiceViewActive = 0;
            }
        } else {
            camera_setDefaultView();
        }

        camera_applyToViewport();
        if (g_GameLogic.sceneID == SCENE_ID_LIVE_BALL) {
            ((u8*)&g_UNK_StadiumDetails)[0x774] = 1;
        } else {
            ((u8*)&g_UNK_StadiumDetails)[0x774] = 0;
        }
    }

    if (g_Stats.replayInd != 0 && g_Stats.replayReason != REPLAY_REASON_12) {
        camera_checkReplayEvents();
    }
    if (g_Stats.atBatPitchThrown != 0) {
        camera_recordPlayMarks();
    }
}

// .text:0x0001CCC8 size:0x1C8 mapped:0x8065BD5C
void camera_init(void) {
    g_pCamera = &g_Camera;
    g_pCamera->_28A6 = 0;
    g_pCamera->viewIdx = 0;
    g_pCamera->moveForward = 0.f;
    g_pCamera->moveSideways = 0.f;
    g_pCamera->actionZoomActive = 0;
    camera_resetForAtBat();
    camera_resetLiveBall();
    g_Camera.practiceViewActive = 0;
    g_Camera.practiceViewRequest = 0;
    camScript_initScripts();
    camScript_initMotions();
}

// .text:0x0001CBCC size:0xFC mapped:0x8065BC60
void camera_resetForAtBat(void) {
    g_GameLogic.sceneID = SCENE_ID_AT_BAT;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.instructionNumber >= 0) {
        g_pCamera->defaultAtBatView = atBatViewIds[1];
    } else {
        g_pCamera->defaultAtBatView = atBatViewIds[0];
    }
    g_pCamera->replayCamFrames = 0;
    g_pCamera->replayShot = 0;
    camera_resetLiveBall();
}

// .text:0x0001CAC0 size:0x10C mapped:0x8065BB54
void camera_applyToViewport(void) {
    camera_803c639c_s* p = getCameraByMode(g_pCamera->viewport);
    p->eye.x = g_pCamera->eye.x;
    p->eye.y = -g_pCamera->eye.y;
    p->eye.z = g_pCamera->eye.z;

    p->target.x = g_pCamera->target.x;
    p->target.y = -g_pCamera->target.y;
    p->target.z = g_pCamera->target.z;

    if (g_CamScriptContext.script->useScriptFov == 0) {
        p->zoom = g_pCamera->zoom;
    } else {
        p->zoom =
            36.0 / tan(g_CamScriptContext.script->fov * (1.f / (PI / 180.f)) / (2.f * (180.f / PI))) / 2.0 / 74.0;
    }
}

void inline camera_setEyeAndTarget(Vec* v, f32 c, f32 s) {
    VEC_COPY(&g_pCamera->prevEye, &g_pCamera->eye);

    g_pCamera->viewEye.x += c * g_pCamera->moveForward;
    g_pCamera->viewEye.z += s * g_pCamera->moveForward;

    g_pCamera->viewEye.x += s * g_pCamera->moveSideways;
    g_pCamera->viewEye.z -= c * g_pCamera->moveSideways;

    VEC_ADD(&g_pCamera->target, v, &g_pCamera->viewEye);
    VEC_COPY(&g_pCamera->eye, &g_pCamera->viewEye);

    g_pCamera->moveForward = 0.0f;
    g_pCamera->moveSideways = 0.0f;
}

static inline void camSelectAtBatView(void) {
    if (g_GameLogic.sceneID == SCENE_ID_REPLAY_AT_BAT) {
        if (g_pCamera->atBatCamFrames == 0) {
            g_pCamera->viewIdx = RandomInt_Sim(4) + 77;
        }
    } else {
        g_pCamera->viewIdx = g_pCamera->defaultAtBatView;
    }
    camLoadView(&cameraData_homePlateViews[g_pCamera->viewIdx]);
}

// .text:0x0001C8AC size:0x214 mapped:0x8065B940
void camera_aimFromAngles(BOOL b) {
    f32 f5;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    Vec v;
    if (b) {
        f29 = radianAngleReduction(g_pCamera->viewPitchRad);
    } else {
        f29 = shortAngleToRad_Capped(g_pCamera->viewPitch);
    }
    f28 = COSF(f29) * 20.f;
    f31 = SINF(f29) * 20.f;
    v.y = f31;
    if (b) {
        f29 = radianAngleReduction(g_pCamera->viewYawRad);
    }else {
        f29 = shortAngleToRad_Capped(g_pCamera->viewYaw);
    }
    f31 = COSF(f29);
    f5 = SINF(f29);
    v.x = f31 * f28;
    v.z = f5 * f28;
    
    camera_setEyeAndTarget(&v, f31, f5);
}

// .text:0x0001C8A8 size:0x4 mapped:0x8065B93C
void fn_3_1C8A8(void) {
    return;
}

// .text:0x0001C898 size:0x10 mapped:0x8065B92C
u8 camera_getSceneID(void) {
    return g_GameLogic.sceneID;
}

// .text:0x0001C684 size:0x214 mapped:0x8065B718
void camera_loadCurrentView(void) {
    f32 _f31;
    f32 f30;
    f32 _f30;
    f32 _f29;
    f32 _f28;
    f32 _f6;
    Vec v;
    CamFixedView* p = &cameraData_homePlateViews[g_pCamera->viewIdx];
    
    
    VEC_COPY(&g_pCamera->viewEye, &p->eye);
    g_pCamera->viewYaw = p->angles[0];
    g_pCamera->viewPitch = p->angles[1];
    g_pCamera->zoom = p->zoom;

    _f30 = shortAngleToRad_Capped(g_pCamera->viewPitch);
    f30 = COSF(_f30) * 20.f;
    _f29 = SINF(_f30);

    _f28 = shortAngleToRad_Capped(g_pCamera->viewYaw);
    _f31 = COSF(_f28);
    _f6 = SINF(_f28);
    
    v.x = _f31 * f30;
    v.z = _f6 * f30;
    v.y = _f29 * 20.f;
    camera_setEyeAndTarget(&v, _f31, _f6);
}

static inline f32 cameraInterpolate(f32 a, f32 b, f32 t) {
    return (b - a) * t + a;
}

// .text:0x0001C1B0 size:0x4D4 mapped:0x8065B244
void camera_matchLiveBall(void) {
    int i;
    f32 f0;
    f32 f1;
    f32 t1;
    f32 t5;
    f32 f31;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 f5;
    f32 tmp;
    Vec v;
    inMemCamera* cam = g_pCamera;
    matchCamera_setPastAndCurrentTarget();
    camera_match_setMovement();
    for (i = 3; i > 0; i--) {
        if (g_pCamera->liveTarget.z > liveCamTargetParams.zoneZ[i]) {
            break;
        }
    }
    {
        f32 weight;
        t1 = (liveCamTargetParams.zoneZ[i + 1] - liveCamTargetParams.zoneZ[i]);
        f0 = (g_pCamera->liveTarget.z - liveCamTargetParams.zoneZ[i]) / t1;
        weight = cameraInterpolate(liveCamZones[i].pullWeight, liveCamZones[i + 1].pullWeight, ((g_pCamera->liveTarget.z - liveCamTargetParams.zoneZ[i]) / t1));
        g_pCamera->liveTarget.z = -((weight * (g_pCamera->liveTarget.z - liveCamTargetParams.pullZ)) - g_pCamera->liveTarget.z);
    }
    g_pCamera->liveTarget.x *= liveCamTargetParams.xScale;
    if (g_Ball.currentStarSwing == 0 && g_pCamera->targetBlendFrames != 0) {
        f32 scale = (g_pCamera->targetBlendFrames - 1) / (f32)g_pCamera->targetBlendFrames;
        VEC_SUB(&v, &g_pCamera->livePrevTarget, &g_pCamera->liveTarget);
        VEC_SCALE(&v, &v, scale);
        VEC_ADD(&g_pCamera->liveTarget, &g_pCamera->liveTarget, &v);
        g_pCamera->targetBlendFrames--;
    }
    g_pCamera->livePitch = liveCamZones[i].pitch + f0 * (liveCamZones[i + 1].pitch - liveCamZones[i].pitch);
    g_pCamera->liveDist = liveCamZones[i].dist + f0 * (liveCamZones[i + 1].dist - liveCamZones[i].dist);
    camera_match_updateDistScale();
    f0 = g_pCamera->liveDist * g_pCamera->liveDistScale;
    g_pCamera->liveYaw = (g_pCamera->liveTarget.x / liveCamYawParams.maxYawX) * liveCamYawParams.maxYaw;

    if (g_pCamera->liveYaw < 0.001f && g_pCamera->liveYaw > -0.001f) {
        g_pCamera->liveYaw = 0.0f;
    }
    if (g_pCamera->livePitch < 0.001f && g_pCamera->livePitch > -0.001f) {
        g_pCamera->livePitch = 0.0f;
    }
    getComponentsFromRad(g_pCamera->livePitch, &sp10, &sp14);
    getComponentsFromRad(g_pCamera->liveYaw, &spC, &sp18);

    tmp = (sp10 / spC);
    sp18 *= tmp;
    tmp = SQ(sp18) + SQ(sp14) + SQ(sp10);
    f5 = dolsqrtf2(tmp);

    sp18 /= f5;
    sp14 /= f5;
    sp10 /= f5;

    v.x = -(f0 * sp18);
    v.y = -(f0 * sp14);
    v.z = -(f0 * sp10);

    VEC_COPY(&g_pCamera->prevEye, &g_pCamera->eye);
    VEC_COPY(&g_pCamera->target, &g_pCamera->liveTarget);
    VEC_ADD(&g_pCamera->eye, &g_pCamera->liveTarget, &v);
    g_pCamera->zoom = 1.0f;

    if (g_pCamera->actionZoomActive != 0) {
        camera_updateActionZoom();
    }   
}

// .text:0x0001C130 size:0x80 mapped:0x8065B1C4
void camera_resetLiveBall(void) {
    g_pCamera->liveLead.x = 0.f;
    g_pCamera->liveLead.y = 0.f;
    g_pCamera->liveLead.z = 0.f;
    g_pCamera->_0C0 = 0.f;
    g_pCamera->liveDistScale = 1.f;
    g_pCamera->ballPosFrozenInd = 0;
    g_pCamera->deepHitLeadFrames = -1;
    g_pCamera->deepHitLeadX = 0.f;
    g_pCamera->deepHitLeadZ = 0.f;
    g_pCamera->deepHitLeadDist = 0.f;
    g_pCamera->targetBlendFrames = 0;
}

// .text:0x0001C0B0 size:0x80 mapped:0x8065B144
void camera_resetLiveBallWrapper(void) {
    camera_resetLiveBall();
}

// .text:0x0001BA18 size:0x698 mapped:0x8065AAAC
void matchCamera_setPastAndCurrentTarget(void) {
    int i;
    if (g_Ball.deadBallReason != 0 && g_pCamera->ballPosFrozenInd == 0) {
        g_pCamera->ballPosFrozenInd = 1;
        VEC_COPY(&g_pCamera->frozenBallPos, &g_Ball.AtBat_Contact_BallPos);
    }
    
    if (g_BallsStrikesOuts.outs >= 3) {
        if (g_GameLogic.bOD_framesInLiveBallScene <= 10) {
            VEC_COPY(&g_pCamera->frozenBallPos, &g_Ball.AtBat_Contact_BallPos);
        } else {
            VEC_COPY(&g_pCamera->frozenBallPos, &g_pCamera->ballPosHistory[0]);
        }
    }

    if ((g_pCamera->ballPosFrozenInd != 0 || g_BallsStrikesOuts.outs >= 3) && g_GameLogic.bOD_framesInLiveBallScene >= 10) {
        for (i = 9; i > 0; i--) {
            VEC_COPY(&g_pCamera->ballPosHistory[i], &g_pCamera->ballPosHistory[i - 1]);
        }
        VEC_COPY(&g_pCamera->ballPosHistory[0], &g_pCamera->frozenBallPos);
    } else if (g_Ball.hitNoteBlockInd != 0) {
        for (i = 9; i > 0; i--) {
            VEC_COPY(&g_pCamera->ballPosHistory[i], &g_pCamera->ballPosHistory[i - 1]);
        }
    } else if (g_Ball.catchAnimationTotalFrames != 0 || g_Ball.fielderActionOccuring) {
        for (i = 9; i > 0; i--) {
            VEC_COPY(&g_pCamera->ballPosHistory[i], &g_pCamera->ballPosHistory[i - 1]);
        }
        VEC_COPY(&g_pCamera->ballPosHistory[0], &g_Ball.fielderActionCatchCoords);
    } else if (g_Ball.warioWaluGarlicIsActive != 0) {
        for (i = 9; i > 0; i--) {
            VEC_COPY(&g_pCamera->ballPosHistory[i], &g_Ball.warioStarHitCoords[i + 2]);
        }
        VEC_COPY(&g_pCamera->ballPosHistory[0], &g_Ball.warioStarHitCoords[0]);
        g_pCamera->targetBlendFrames = 30;
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_Ball.fielderWBallIndex >= 0) {
        for (i = 9; i > 0; i--) {
            VEC_COPY(&g_pCamera->ballPosHistory[i], &g_pCamera->ballPosHistory[i - 1]);
        }
    } else {
        for (i = 9; i > 0; i--) {
            VEC_COPY(&g_pCamera->ballPosHistory[i], &g_Ball.pastCoordinates[i - 1]);
        }
        VEC_COPY(&g_pCamera->ballPosHistory[0], &g_Ball.AtBat_Contact_BallPos);
    }
}

// .text:0x0001B370 size:0x6A8 mapped:0x8065A404
void camera_match_setMovement(void) {
    Vec v;
    Vec v2;
    s32 i;
    f32 d;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    VEC_COPY(&g_pCamera->livePrevTarget, &g_pCamera->liveTarget);
    for (i = 0; i < 10; i++) {
        VEC_ADD(&v, &v, &g_pCamera->ballPosHistory[i]);
    }
    VEC_SCALE(&v, &v, (1.f / 10));
    VEC_SUB(&v2, &g_pCamera->ballPosHistory[0], &g_pCamera->ballPosHistory[1]);
    d = VEC_LENGTH_XZ(&v2);
    if ((g_Ball.ballState == BALL_STATE_HIT && d > 0.f) || (g_GameLogic.bOD_framesInLiveBallScene <= 0 && d > 0.f)) {
        v2.x /= d;
        v2.z /= d;
        d *= 10.f;
        if (d > 5.f) {
            d = 5.f;
        }

        {
            f32 a = v2.x * d;
            f32 b = v2.z * d;
            g_pCamera->liveLead.x = (a * 0.2f) + (g_pCamera->liveLead.x * 0.8f);
            g_pCamera->liveLead.z = (b * 0.2f) + (g_pCamera->liveLead.z * 0.8f);
        }
        if (g_pCamera->deepHitLeadFrames < 0) {
            g_pCamera->deepHitLeadFrames = 0;
            if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > 50.f) {
                int ang = 0x100;
                f32 f;
                g_pCamera->deepHitLeadFrames = g_Ball.framesUntilBallHitsGround - 10;
                g_pCamera->deepHitLeadDist = (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome - 50.f) * 0.2f;
                if (g_Ball.landingSpotAngle < 0x1c0) {
                    ang = g_Ball.landingSpotAngle - 0xc0;
                    if (ang < 0) {
                        ang = 0;
                    }
                } else if (g_Ball.landingSpotAngle > 0x640) {
                    ang = 0x740 - g_Ball.landingSpotAngle;
                    if (ang < 0) {
                        ang = 0;
                    }
                }
                if (ang < 0x100) {
                    g_pCamera->deepHitLeadDist *= ang / 256.f;
                }
                f = g_Ball.maxYOfHit - 3.f;
                if (f < 0.f) {
                    f = 0.f;
                }
                if (f > 10.f) {
                    f = 10.f;
                }
                f /= 10.f;
                g_pCamera->deepHitLeadDist *= f;
            }
        }
        if (g_pCamera->deepHitLeadFrames > 0) {
            g_pCamera->deepHitLeadDist *= (g_pCamera->deepHitLeadFrames - 1) / (f32)(g_pCamera->deepHitLeadFrames);
            g_pCamera->deepHitLeadX = v2.x * g_pCamera->deepHitLeadDist;
            g_pCamera->deepHitLeadZ = v2.z * g_pCamera->deepHitLeadDist;
            g_pCamera->deepHitLeadFrames--;
        }
    } else {
        g_pCamera->liveLead.x *= 1.f - (1.f / 20);
        g_pCamera->liveLead.z *= 1.f - (1.f / 20);
        g_pCamera->deepHitLeadX *= 1.f - (1.f / 20);
        g_pCamera->deepHitLeadZ *= 1.f - (1.f / 20);
    }

    if (v.y > 3.f) {
        f32 f = v.y - 3.f;
        if (f > 20.f) {
            f = 20.f;
        }
        f *= 0.3f;
        g_pCamera->liveLead.y = (f * 0.1f) + (g_pCamera->liveLead.y * 0.9f);
    } else {
        g_pCamera->liveLead.y *= 1.f - (1 / 20.f);
    }
    g_pCamera->liveTarget.x = g_pCamera->liveLead.x + g_pCamera->deepHitLeadX + v.x;
    g_pCamera->liveTarget.y = g_pCamera->liveLead.y;
    g_pCamera->liveTarget.z = g_pCamera->liveLead.z + g_pCamera->deepHitLeadZ + v.z;
    if (g_pCamera->liveTarget.x < 0.001f && g_pCamera->liveTarget.x > -0.001f) {
        g_pCamera->liveTarget.x = 0.f;
    }
    if (g_pCamera->liveTarget.z < 0.001f && g_pCamera->liveTarget.z > -0.001f) {
        g_pCamera->liveTarget.z = 0.f;
    }
    if (g_pCamera->liveTarget.y < 0.001f) {
        g_pCamera->liveTarget.y = 0.f;
    }
}

// .text:0x0001B17C size:0x1F4 mapped:0x8065A210
void camera_match_updateDistScale(void) {
    f32 vel;
    f32 deltaVelocity;
    int r0 = FALSE;
    if (g_pCamera->ballPosFrozenInd != 0) {
        return;
    }

    if (g_Ball.ballState == BALL_STATE_HELD) {
        vel = liveCamDistParams.defaultVel;
    } else {
        f32 yOffset;
        vel = 1.f + g_Ball.ballVelocity * liveCamDistParams.velocityMult;
        if (vel > liveCamDistParams.maxVelocity) {
            vel = liveCamDistParams.maxVelocity;
        }
        if ((g_Ball.ballState == BALL_STATE_THROWN || g_Ball.ballState == BALL_STATE_LOOSE) &&
            vel > liveCamDistParams.specializedMaxVelocity) {
            vel = liveCamDistParams.specializedMaxVelocity;
        }
        yOffset = g_Ball.AtBat_Contact_BallPos.y - liveCamDistParams.yOffset;
        if (yOffset < 0.0f) {
            yOffset = 0.0f;
        }
        if (yOffset > liveCamDistParams.maxYOffset){
            yOffset = liveCamDistParams.maxYOffset;
        }

        if (1.f + yOffset * liveCamDistParams.heightMult >= vel) {
            vel = 1.f + yOffset * liveCamDistParams.heightMult;
            r0 = TRUE;
        }
    }

    deltaVelocity = vel - g_pCamera->liveDistScale;
    if (vel == 1.0f && g_pCamera->liveDistScale > 1.0f && g_pCamera->liveDistScale < 1.2f && deltaVelocity < -0.002f) {
        deltaVelocity = (1.0f - g_pCamera->liveDistScale) * 0.01f;
    }
    if (vel == 0.9f && g_pCamera->liveDistScale > 0.9f && g_pCamera->liveDistScale < 1.f && deltaVelocity < -0.002f){
        deltaVelocity = (0.9f - g_pCamera->liveDistScale) * 0.01f;
    }
    if (deltaVelocity > 0.02f){
        deltaVelocity = 0.02f;
    }

    if (r0) {
        if (deltaVelocity < -0.001f) {
            deltaVelocity = -0.001f;
        }
    } else {
        if (deltaVelocity < -0.003f) {
            deltaVelocity = -0.003f;
        }
    }
    g_pCamera->liveDistScale += deltaVelocity;
}

// .text:0x0001AEB8 size:0x2C4 mapped:0x80659F4C
void camera_updateActionZoom(void) {
    CamActionZoomParams* p = &actionZoomParams[g_pCamera->actionZoomType];
    if (g_pCamera->actionZoomDelay > 0) {
        g_pCamera->actionZoomDelay--;
        return;
    } 
    
    if (g_pCamera->actionZoomFrame == 0) {
        Vec v;
        f32 f28;
        VEC_SUB(&v, &g_pCamera->target, &g_pCamera->eye);
        f28 = RandomF32_Sim_Range(p->minDist, p->maxDist) / dolsqrtf2(SQ(v.x) + SQ(v.y) + SQ(v.z));
        VEC_SCALE(&v, &v, f28);
        VEC_SUB(&g_pCamera->actionZoomEye, &g_pCamera->actionZoomTarget, &v);
        g_pCamera->actionZoomZoom = p->zoom;
        g_pCamera->actionZoomLength = p->frames;
    }
    
    if (g_pCamera->actionZoomFrame < S16_MAX - 1) {
        g_pCamera->actionZoomFrame++;
    } else{
        g_pCamera->actionZoomFrame = S16_MAX;
    }
    
    VEC_COPY(&g_pCamera->target, &g_pCamera->actionZoomTarget);
    VEC_COPY(&g_pCamera->eye, &g_pCamera->actionZoomEye);
 
    g_pCamera->zoom = g_pCamera->actionZoomZoom;
    if (g_pCamera->actionZoomFrame > g_pCamera->actionZoomLength) {
        g_pCamera->actionZoomActive = 0;
    }
}

// .text:0x0001AE44 size:0x74 mapped:0x80659ED8
void camera_zoomInDuringFielderAction_slide_clamber_wallJump(u8 arg4, u16 arg5, f32 arg1, f32 arg2, f32 arg3) {
    if (g_Stats.replayInd == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        g_pCamera->actionZoomTarget.x = arg1;
        g_pCamera->actionZoomTarget.y = arg2;
        g_pCamera->actionZoomTarget.z = arg3;
        g_pCamera->actionZoomFrame = 0;
        g_pCamera->actionZoomDelay = arg5;
        g_pCamera->actionZoomActive = 1;
        g_pCamera->actionZoomType = arg4;
    }
}

#define CAM_AIM_FROM_RADIAN_ANGLES() \
    do { \
        { \
            f32 pitch = radianAngleReduction(g_pCamera->viewPitchRad); \
            f32 horizontal = COSF(pitch) * 20.f; \
            f32 vertical = SINF(pitch); \
            f32 yaw = radianAngleReduction(g_pCamera->viewYawRad); \
            f32 c = COSF(yaw); \
            f32 s = SINF(yaw); \
            Vec v; \
            v.x = c * horizontal; \
            v.z = s * horizontal; \
            v.y = vertical * 20.f; \
            camera_setEyeAndTarget(&v, c, s); \
        } \
        g_pCamera->viewYaw = radToShortAngle(g_pCamera->viewYawRad); \
        g_pCamera->viewPitch = normalizeAngleToRange(g_pCamera->viewPitchRad); \
    } while (0)

// .text:0x00019FA4 size:0xEA0 mapped:0x80659038
void camera_updateViewPath(void) {
    int r31;
    s32 i;
    f32 offset;
    if (g_pCamera->pathSegmentFrame < S16_MAX - 1) {
        g_pCamera->pathSegmentFrame++;
    } else {
        g_pCamera->pathSegmentFrame = S16_MAX;
    }
    if (g_pCamera->pathSplineInd != 0 && g_pCamera->pathSplineInd != 1) {
        g_pCamera->pathSplineInd = 0;
    }

    if (g_pCamera->pathDoneInd == 0) {
        r31 = g_pCamera->pathSegmentFrames[g_pCamera->pathSegment];
        if (g_pCamera->pathSegmentFrame > r31) {
            g_pCamera->pathSegmentFrame = 1;
            g_pCamera->pathSegment++;
            r31 = g_pCamera->pathSegmentFrames[(u8)g_pCamera->pathSegment];
            if (g_pCamera->pathSegment >= g_pCamera->pathViewCount - 1) {
                g_pCamera->pathDoneInd = 1;
            }
        }
    }
    if (g_pCamera->pathDoneInd != 0)
    {
        CamFixedView* p = &cameraData_homePlateViews[g_pCamera->pathViews[g_pCamera->pathSegment]];
        VEC_COPY(&g_pCamera->viewEye, &p->eye);
        g_pCamera->viewYaw = p->angles[0];
        g_pCamera->viewPitch = p->angles[1];
        g_pCamera->zoom = p->zoom;
        {
            Vec v;
            f32 _f30 = shortAngleToRad_Capped(g_pCamera->viewPitch);
            f32 f30 = COSF(_f30) * 20.f;
            f32 _f29 = SINF(_f30);

            f32 _f28 = shortAngleToRad_Capped(g_pCamera->viewYaw);
            f32 _f31 = COSF(_f28);
            f32 _f6 = SINF(_f28);

            v.x = _f31 * f30;
            v.z = _f6 * f30;
            v.y = _f29 * 20.f;
            camera_setEyeAndTarget(&v, _f31, _f6);
        }
    } else if (g_pCamera->pathSplineInd != 0) {
        int totalFrames;
        union {
            Vec points[5];
            f32 anglePoints[4];
        } buf;
        VecXZ splinePoints[5];
        VecXZ result;
        f32 t;
        for (i = 0; i < g_pCamera->pathViewCount; i++) {
            int view = g_pCamera->pathViews[i];
            VEC_COPY(&buf.points[i], &cameraData_homePlateViews[view].eye);
        }
        totalFrames = 0;
        for (i = 0; i < g_pCamera->pathViewCount - 1; i++) {
            totalFrames += g_pCamera->pathSegmentFrames[i];
        }
        t = (f32)g_pCamera->pathFrame / (f32)totalFrames;
        spline3D_evaluate((Vec*)&g_pCamera->viewEye, buf.points, g_pCamera->pathViewCount, t);

        splinePoints[0].z = 0.0f;
        totalFrames = 0;
        for (i = 1; i < g_pCamera->pathViewCount; i++) {
            totalFrames += g_pCamera->pathSegmentFrames[i - 1];
            splinePoints[i].z = (f32)totalFrames;
        }
        camera_getViewPathAngles(0, buf.anglePoints);
        for (i = 0; i < g_pCamera->pathViewCount; i++) splinePoints[i].x = buf.anglePoints[i];
        spline2D_evaluatePoints(t, &result, splinePoints, g_pCamera->pathViewCount);
        g_pCamera->viewYawRad = shortAngleF32ToRad(result.x);

        camera_getViewPathAngles(1, buf.anglePoints);
        for (i = 0; i < g_pCamera->pathViewCount; i++) splinePoints[i].x = buf.anglePoints[i];
        spline2D_evaluatePoints(t, &result, splinePoints, g_pCamera->pathViewCount);
        g_pCamera->viewPitchRad = shortAngleF32ToRad(result.x);
        {
            int view = g_pCamera->pathViews[g_pCamera->pathSegment];
            CamFixedView* second = &cameraData_homePlateViews[g_pCamera->pathViews[g_pCamera->pathSegment + 1]];
            offset = (f32)g_pCamera->pathSegmentFrame * (second->zoom - cameraData_homePlateViews[view].zoom) / (f32)r31;
            g_pCamera->zoom = offset + cameraData_homePlateViews[view].zoom;
        }
        CAM_AIM_FROM_RADIAN_ANGLES();
        if (g_pCamera->pathFrame < S16_MAX - 1) {
            g_pCamera->pathFrame++;
        } else {
            g_pCamera->pathFrame = S16_MAX;
        }
    } else {
        CamFixedView* first = &cameraData_homePlateViews[g_pCamera->pathViews[g_pCamera->pathSegment]];
        int j;
        CamFixedView* second = &cameraData_homePlateViews[g_pCamera->pathViews[g_pCamera->pathSegment + 1]];
        offset = (f32)g_pCamera->pathSegmentFrame * (second->eye.x - first->eye.x) / (f32)r31;
        g_pCamera->viewEye.x = offset + first->eye.x;
        offset = (f32)g_pCamera->pathSegmentFrame * (second->eye.y - first->eye.y) / (f32)r31;
        g_pCamera->viewEye.y = offset + first->eye.y;
        offset = (f32)g_pCamera->pathSegmentFrame * (second->eye.z - first->eye.z) / (f32)r31;
        g_pCamera->viewEye.z = offset + first->eye.z;
        for (j = 0; j < 2; j++) {
            f32 a = shortAngleToRad_Capped(first->angles[j]);
            f32 b = shortAngleToRad_Capped(second->angles[j]);
            f32 delta = b - a;
            if (delta > PI) {
                delta = -(2.f * PI - delta);
            }
            if (delta < -PI) {
                delta = 2.f * PI + delta;
            }
            delta = delta * (f32)g_pCamera->pathSegmentFrame / (f32)r31;
            if (j == 0) {
                g_pCamera->viewYawRad = delta + a;
                g_pCamera->viewYawRad = radianAngleReduction(g_pCamera->viewYawRad);
            } else {
                g_pCamera->viewPitchRad = delta + a;
                g_pCamera->viewPitchRad = radianAngleReduction(g_pCamera->viewPitchRad);
            }
        }
        offset = (f32)g_pCamera->pathSegmentFrame * (second->zoom - first->zoom) / (f32)r31;
        g_pCamera->zoom = offset + first->zoom;
        CAM_AIM_FROM_RADIAN_ANGLES();
    }
}

// .text:0x00019CB0 size:0x2F4 mapped:0x80658D44
void camera_startViewPath(s16 arg) {
    int i;
    CamViewPath* p = &cameraViewPaths[arg];
    
    g_pCamera->viewPathIdx = arg;
    for (i = 0; i < 3; i++) {
        g_pCamera->pathViews[i] = p->views[i];
    }
    for (i = 0; i < 2; i++) {
        g_pCamera->pathSegmentFrames[i] = p->segmentFrames[i];
    }

    if (p->segmentFrames[1] == 0){
        g_pCamera->pathViewCount = 2;
        g_pCamera->pathSplineInd = 0;
    } else {
        g_pCamera->pathViewCount = 3;
        g_pCamera->pathSplineInd = p->splineInd;
    }

    {
        f32 _f31;
        f32 f30;
        f32 _f30;
        f32 _f29;
        f32 _f28;
        f32 _f6;
        f32 _f4;
        f32 _f3;
        f32 _f2;
        Vec v;
        CamFixedView *p = &cameraData_homePlateViews[g_pCamera->pathViews[0]];
        camLoadView(p);
        g_pCamera->moveForward = 0.0f;
        g_pCamera->moveSideways = 0.0f;
        g_pCamera->pathSegmentFrame = 0;
        g_pCamera->pathFrame = 0;
        g_pCamera->pathSegment = 0;
        g_pCamera->pathDoneInd = 0;
        
        _f30 = shortAngleToRad_Capped(g_pCamera->viewPitch);
        f30 = COSF(_f30) * 20.f;
        _f29 = SINF(_f30);

        _f28 = shortAngleToRad_Capped(g_pCamera->viewYaw);
        _f31 = COSF(_f28);
        _f6 = SINF(_f28);

        v.x = _f31 * f30;
        v.z = _f6 * f30;
        v.y = _f29 * 20.f;

        camera_setEyeAndTarget(&v, _f31, _f6);
    }
}

// .text:0x00019B3C size:0x174 mapped:0x80658BD0
void camera_getViewPathAngles(int arg, f32* arg2) {
    int sp8[3];
    s32 i;
    
    for (i = 0; i < g_pCamera->pathViewCount; i++) {
        sp8[i] = cameraData_homePlateViews[g_pCamera->pathViews[i]].angles[arg];
    }

    if (arg != 0) {
        for (i = 0; i < g_pCamera->pathViewCount; i++) {
            arg2[i] = sp8[i];
        }
    } else {
        int total = sp8[0];

        arg2[0] = total;
        for (i = 1; i < g_pCamera->pathViewCount; i++) {
            if (sp8[i] - sp8[i - 1] > 0x800) {
                total -= 0x1000 - (sp8[i] - sp8[i - 1]);
            } else if (sp8[i] - sp8[i - 1] < -0x800) {
                total += 0x1000 + (sp8[i] - sp8[i - 1]);
            } else {
                total += (sp8[i] - sp8[i - 1]);
            }
            arg2[i] = total;
        }
    }
}

// .text:0x000197E8 size:0x354 mapped:0x8065887C
void camera_updateLiveBallReplay(void) {
    inMemCamera* cam = g_pCamera;
    if (g_pCamera->replayCamFrames < S16_MAX - 1) {
        g_pCamera->replayCamFrames++;
    } else {
        g_pCamera->replayCamFrames = S16_MAX;
    }
    if (g_pCamera->replayShotFrames < S16_MAX - 1) {
        g_pCamera->replayShotFrames++;
    } else {
        g_pCamera->replayShotFrames = S16_MAX;
    }
    camera_replay_pickShot();
    if (g_pCamera->replayShotFrames == 1) {
        camera_replay_startShot();
    }

    if (g_pCamera->replayCamFrames > 5) {
        camera_replay_trackBall();
        camera_replay_updateZoom();
    }
    VEC_COPY(&g_pCamera->prevEye, &g_pCamera->eye);
    VEC_COPY(&g_pCamera->eye, &cam->replayEye);
    VEC_COPY(&g_pCamera->target, &cam->replayTarget);
    g_pCamera->zoom = cam->replayZoom;
}

// .text:0x00019770 size:0x78 mapped:0x80658804
void camera_replay_startShot(void) {
    int i;
    inMemCamera* cam = g_pCamera;
    CamReplayShot* p = &liveBallReplayShots[cam->replayShot];
    for (i = 0; i < 3; i++) {
        (&cam->replayEye.x)[i] = (&p->eye.x)[i];
        (&cam->replayTarget.x)[i] = (&p->target.x)[i];
        (&cam->_108.x)[i] = 0.0f;
    }
    cam->replayZoom = p->zoomNear;
    cam->replayShotFrames = 1;
}

static inline inMemCamera* getCamera(void) {
    return g_pCamera;
}

// .text:0x000195BC size:0x1B4 mapped:0x80658650
void camera_replay_trackBall(void) {
    int j;
    int i;
    const int count = 10;
    inMemCamera* cam = getCamera();
    Vec sp8;
    f32* p;
    sp8.x = sp8.y = sp8.z = 0.f;

    for (i = 0, p = &sp8.x; i < 3; i++, p++) {
        for (j = 0; j < count; j++) {
            if (i == 1 && (&g_Ball.pastCoordinates[j].x)[i] < 1.f) {
                *p += 1.f;
            } else {
                *p += (&g_Ball.pastCoordinates[j].x)[i];
            }
        }
        *p *= (1.f / count);
    }

    cam->replayTargetGoal.x = sp8.x;
    cam->replayTargetGoal.y = sp8.y * 0.85f;
    cam->replayTargetGoal.z = sp8.z;

    if (g_pCamera->replayShotFrames == 1) {
        VEC_COPY(&cam->replayTarget, &cam->replayTargetGoal);
    } else {
        sp8.x = (cam->replayTargetGoal.x - cam->replayTarget.x) * 0.2f;
        sp8.y = (cam->replayTargetGoal.y - cam->replayTarget.y) * 0.2f;
        sp8.z = (cam->replayTargetGoal.z - cam->replayTarget.z) * 0.2f;
        
        VEC_ADD(&cam->replayTarget, &cam->replayTarget, &sp8);
    }
}

// .text:0x000193E8 size:0x1D4 mapped:0x8065847C
void camera_replay_updateZoom(void) {
    inMemCamera* cam = g_pCamera;
    CamReplayShot* f = &liveBallReplayShots[g_pCamera->replayShot];
    f32 d = VEC_DISTANCE_XZ(&g_pCamera->replayTarget, &g_pCamera->replayEye);
    f32 min;
    f32 max;
    f32 d2;
    f32 d3;

    if (d < f->nearDist) {
        d = f->nearDist;
    }
    if (d > f->farDist) {
        d = f->farDist;
    }
    
    d -= f->nearDist;
    d3 = d / (f->farDist - f->nearDist);
    if (g_Ball.fielderWBallIndex >= 0) {
        min = f->heldZoomNear;
        max = f->heldZoomFar;
    } else {
        min = f->zoomNear;
        max = f->zoomFar;
    }
    
    d3 = min + d3 * (max - min);
    if (g_pCamera->replayShotFrames == 1) {
        cam->replayZoom = d3;
    } else {
        d = (d3 - cam->replayZoom);
        d *= (1 / 10.f);
        cam->replayZoom += d;
    }
}

// .text:0x00018FF8 size:0x3F0 mapped:0x8065808C
void camera_replay_pickShot(void) {
    inMemCamera* cam = g_pCamera;
    int r30 = -1;
    int r29 = g_pCamera->replayShot;
    f32 f31, f30, f29;
    if (g_pCamera->replayCamFrames == 1) {
        f31 = g_Ball.physicsSubstruct.futureCoordsAndDist[300].pos.x;
        f30 = g_Ball.physicsSubstruct.futureCoordsAndDist[300].pos.z;
        f29 = g_Ball.physicsSubstruct.futureCoordsAndDist[300].dist;
    _60:
        if (f30 < -5.0f) {
            if (f31 < 0.0f) {
                r30 = 1;
            } else {
                r30 = 2;
            }
        } else {
            s16 ang = calculateAngleFromCoordinates(f31, f30);
            if (ang < 0x240 || ang > 0xc00) {
                if (RandomInt_Sim(3) != 0) {
                    r30 = 2;
                } else {
                    r30 = 0;
                }
            } else if (ang > 0x5c0) {
                if (RandomInt_Sim(3) != 0) {
                    r30 = 1;
                } else {
                    r30 = 0;
                }
            } else if (f29 > 100.0f) {
                r30 = RandomInt_Sim(4);
                if (f31 > 0.0f) {
                    // definitely some sort of inline here, or something weird
                    if (r30 = 3) {
                        r30 = 4;
                    }
                }
            } else {
                switch (RandomInt_Sim(5)) {
                    case 0:
                    case 1:
                        r30 = 1;
                        break;
                    case 2:
                    case 3:
                        r30 = 2;
                        break;
                    default:
                        r30 = 0;
                        break;
                }
            }
        }
    } else {
        if (cam->replayShotFrames >= 0x1e && (g_PadInput[0].trg & 0x100 || g_PadInput[1].trg & 0x100)) {
            f31 = g_Ball.AtBat_Contact_BallPos.x;
            f30 = g_Ball.AtBat_Contact_BallPos.z;
            f29 = g_Ball.ballDistanceFromHome;
            goto _60;
        } else if (cam->replayShotFrames >= 0x12C) {
            f30 = g_Ball.AtBat_Contact_BallPos.z;
            f31 = g_Ball.AtBat_Contact_BallPos.x;
            f29 = g_Ball.ballDistanceFromHome;
            if (f30 < -5.0f) {
                if (f31 < 0.f) {
                    if (liveBallReplayShotAreas[r29] == 1) {
                        return;
                    }
                } else if (liveBallReplayShotAreas[r29] == 2) {
                    return;
                }
                goto _60;
            } else {
                s16 ang = calculateAngleFromCoordinates(f31, f30);
                if (ang < 0x240 || ang > 0xc00) {
                    if (liveBallReplayShotAreas[r29] == 2 || liveBallReplayShotAreas[r29] == 0 || liveBallReplayShotAreas[r29] == 3) {
                        return;
                    }
                    goto _60;
                } else if (ang > 0x5c0) {
                    if (liveBallReplayShotAreas[r29] == 1 || liveBallReplayShotAreas[r29] == 0 || liveBallReplayShotAreas[r29] == 4) {
                        return;
                    }
                    goto _60;
                } else if (f29 > 100.f) {
                    if (f31 > 0.f) {
                        if (liveBallReplayShotAreas[r29] == 3) {
                            goto _60;
                        }
                    } else {
                        if (liveBallReplayShotAreas[r29] == 4) {
                            goto _60;
                        }
                    }
                } else if (f29 < 50.f) {
                    if (liveBallReplayShotAreas[r29] == 3 || liveBallReplayShotAreas[r29] == 4) {
                        goto _60;
                    }
                }
            }
        }
    }

    if (r30 >= 0) {
        switch (r30) {
            case 0:
                cam->replayShot = RandomInt_Sim(2);
                break;
            case 1:
                cam->replayShot = RandomInt_Sim(3) + 2;
                break;
            case 2:
                cam->replayShot = RandomInt_Sim(3) + 5;
                break;
            case 3:
                cam->replayShot = RandomInt_Sim(2) + 8;
                break;
            case 4:
                cam->replayShot = RandomInt_Sim(2) + 10;
                break;
        }

        g_pCamera->replayShotFrames = 1;
    }
}

#define CAM_RESULTS_VIEW(aim) \
    do { \
        if (g_d_GameSettings.minigamesEnabled == FALSE) { \
            if (g_GameLogic._125 == 3) { \
                camera_switchScene(0x68); \
            } \
            camScript_update(); \
        } else { \
            CamFixedView* p = &minigameResultsViews[g_Minigame.GameMode_MiniGame]; \
            if (g_GameLogic.gameStatus == GAME_STATUS_0x27 && g_Minigame.soloPlayerSlot >= 0) { \
                if (g_GameLogic._125 == 1 && g_GameLogic.framesInGameStatus_copy == 0) { \
                    camera_switchScene(0x69); \
                } \
                camScript_update(); \
            } else { \
                camLoadView(p); \
                aim; \
            } \
        } \
    } while (0)

static inline void camSelectMinigameHomePlateView(void) {
    CamFixedView* p;
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_0x9) {
        p = &cameraData_homePlateViews[81];
    } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
        p = &cameraData_homePlateViews[82];
    } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PIRANHA_PANIC) {
        p = &cameraData_homePlateViews[83];
    } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_STAR_DASH) {
        p = &cameraData_homePlateViews[84];
    } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_BARREL_BATTER) {
        p = &cameraData_homePlateViews[85];
    } else {
        p = &cameraData_homePlateViews[86];
    }

    camLoadView(p);
}

// .text:0x0001850C size:0xAEC mapped:0x806575A0
static inline void resetCameraScene(void) {
    g_GameLogic.sceneID = SCENE_ID_0;
    g_GameLogic.someCounter = -1;
    g_GameLogic.bOD_framesInLiveBallScene = -1;
    g_pCamera->atBatCamFrames = 0;
}

void camera_updateForGameStatus(void) {
    f32 temp1;
    f32 temp2;
    u8 status = g_GameLogic.gameStatus;
    u8 secondaryMode;

    if (status == GAME_STATUS_MVP_END_GAME || status == GAME_STATUS_MINIGAME_POST_MENU ||
        status == GAME_STATUS_0x26 || status == GAME_STATUS_0x24 || status == GAME_STATUS_0x27) {
        CAM_RESULTS_VIEW(CAM_AIM_PRIMARY(temp2, temp1));
    } else if (status == GAME_STATUS_LOAD_GAME) {
        resetCameraScene();
    } else if (status == GAME_STATUS_GAME_START_MOVIE) {
        camera_updateGameStart();
        resetCameraScene();
    } else if (status == GAME_STATUS_INNING_TRANSITION) {
        camera_updateInningChange();
        resetCameraScene();
    } else if (status == GAME_STATUS_END_OF_GAME) {
        camera_updateGameEnd();
        resetCameraScene();
    } else if (status == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY || status == GAME_STATUS_PAUSED ||
               status == GAME_STATUS_0xC) {
        resetCameraScene();
    } else if (lbl_3_common_bss_1323C[0x25C] != 0) {
        camScript_update();
        resetCameraScene();
    } else if (g_Stats.replayInd != 0 && g_Stats.replayReason != REPLAY_REASON_12 && g_Stats.replayReason != REPLAY_REASON_OTHER) {
        camera_updateReplay();
        resetCameraScene();
    } else {
        secondaryMode = g_GameLogic.secondaryGameMode;
        if (secondaryMode == SECONDARY_GAME_MODE_WALLBALL ||
            (u8)(secondaryMode - SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) <= 3 ||
            secondaryMode == SECONDARY_GAME_MODE_BARREL_BATTER) {
            camSelectMinigameHomePlateView();
            CAM_AIM_SECONDARY(temp1, temp2);
        } else {
            gameplay_Camera();
        }
    }
}

// .text:0x00017DA0 size:0x76C mapped:0x80656E34
void gameplay_Camera(void) {
    BOOL star;
    s16 frames;
    u8 threshold;

    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT ||
        g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
        g_GameLogic.sceneID = SCENE_ID_AT_BAT;
        if (g_Stats.replayInd != 0 && (g_Stats.replayReason == REPLAY_REASON_12 || g_Stats.replayReason == REPLAY_REASON_OTHER) &&
            g_Stats._003E != 0) {
            g_GameLogic.sceneID = SCENE_ID_REPLAY_AT_BAT;
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
        star = FALSE;
        if (g_Ball.currentStarSwing != 0) {
            star = TRUE;
        }
        if (g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_NONE) {
            g_GameLogic.sceneID = SCENE_ID_LIVE_BALL;
        } else {
            frames = g_Ball.framesSinceHit;
            threshold = framesToSwitchCam[star];
            if (frames < threshold) {
                g_GameLogic.sceneID = SCENE_ID_AT_BAT;
                if (g_Stats.replayInd != 0 && (g_Stats.replayReason == REPLAY_REASON_12 || g_Stats.replayReason == REPLAY_REASON_OTHER) &&
                    g_Stats._003E != 0) {
                    g_GameLogic.sceneID = SCENE_ID_REPLAY_AT_BAT;
                }
                if (frames == threshold - 4) {
                    g_UnkSimulation_31AC0[5] = 1;
                }
            } else {
                g_GameLogic.sceneID = SCENE_ID_LIVE_BALL;
                if (g_Stats.replayInd != 0 && (g_Stats.replayReason == REPLAY_REASON_12 || g_Stats.replayReason == REPLAY_REASON_OTHER) &&
                    g_Stats._003E != 0) {
                    g_GameLogic.sceneID = SCENE_ID_REPLAY_LIVE_BALL;
                }
            }
        }
    }

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD &&
        g_Minigame.toyField_turnEndState != 0) {
        if (g_Minigame.toyField_turnEndFrames == 1) {
            camera_switchScene(0x67);
        }
    } else if (g_GameLogic.sceneID == SCENE_ID_AT_BAT || g_GameLogic.sceneID == SCENE_ID_REPLAY_AT_BAT) {
        camSelectAtBatView();
        CAM_AIM_FROM_VIEW_ANGLES();
        if (g_GameLogic.someCounter < S16_MAX - 1) {
            g_GameLogic.someCounter++;
        } else {
            g_GameLogic.someCounter = S16_MAX;
        }
        g_GameLogic.bOD_framesInLiveBallScene = -1;
        g_pCamera->actionZoomActive = 0;
        if (g_pCamera->atBatCamFrames < S16_MAX - 1) {
            g_pCamera->atBatCamFrames++;
        } else {
            g_pCamera->atBatCamFrames = S16_MAX;
        }
    } else if (g_GameLogic.sceneID == SCENE_ID_LIVE_BALL ||
               g_GameLogic.sceneID == SCENE_ID_REPLAY_LIVE_BALL) {
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
            camera_bobombDerbyLiveBall();
        } else {
            camera_matchLiveBall_regular_replay();
        }
        if (g_GameLogic.bOD_framesInLiveBallScene < S16_MAX - 1) {
            g_GameLogic.bOD_framesInLiveBallScene++;
        } else {
            g_GameLogic.bOD_framesInLiveBallScene = S16_MAX;
        }
        g_GameLogic.someCounter = -1;
        g_pCamera->atBatCamFrames = 0;
    } else {
        g_pCamera->atBatCamFrames = 0;
    }
}

// .text:0x00017B2C size:0x274 mapped:0x80656BC0
void camera_loadAtBatView(void) {
    camSelectAtBatView();
    CAM_AIM_FROM_VIEW_ANGLES();
}

// .text:0x00017AF0 size:0x3C mapped:0x80656B84
void camera_matchLiveBall_regular_replay(void) {
    if (g_GameLogic.sceneID == SCENE_ID_REPLAY_LIVE_BALL) {
        camera_updateLiveBallReplay();
    } else {
        camera_matchLiveBall();
    }
}

// .text:0x0001785C size:0x294 mapped:0x806568F0
void camera_loadMinigameHomePlateView(void) {
    camSelectMinigameHomePlateView();
    CAM_AIM_FROM_VIEW_ANGLES();
}

// .text:0x00017804 size:0x58 mapped:0x80656898
void camera_setDefaultView(void) {
    g_pCamera->eye.x = 0.0f;
    g_pCamera->eye.y = 0.0f;
    g_pCamera->eye.z = 0.0f;
    g_pCamera->target.x = 0.0f;
    g_pCamera->target.y = 0.0f;
    g_pCamera->target.z = 1.0f;
    g_pCamera->zoom = 1.0f;
}

// .text:0x00017760 size:0xA4 mapped:0x806567F4
void camera_updatePracticeView(void) {
    if (g_Camera.practiceViewRequest == 1) {
        g_Camera.practiceViewRequest = 0;
        g_Camera.practiceBlendLength = practiceViewBlendFrames;
        g_Camera.practiceViewActive = 1;
        g_Camera.practiceViewState = 0;
        g_Camera.practiceViewFrames = 0;
        g_Camera.practiceBlendFrame = 0;
    } else if (g_Camera.practiceViewRequest == 2) {
        g_Camera.practiceViewRequest = 0;
        g_Camera.practiceBlendLength = practiceViewBlendFrames;
        g_Camera.practiceViewState = 2;
        g_Camera.practiceBlendFrame = 0;
    }
    if (g_Camera.practiceViewActive != 0) {
        camera_blendPracticeView();
    }
}

// .text:0x0001731C size:0x444 mapped:0x806563B0
void camera_blendPracticeView(void) {
    CamFixedView* r30 = &practiceViews[g_Camera.practiceView];
    if (g_Camera.practiceViewFrames < S16_MAX - 1) {
        g_Camera.practiceViewFrames++;
    } else {
        g_Camera.practiceViewFrames = S16_MAX;
    }

    if (g_Camera.practiceBlendFrame < S16_MAX - 1) {
        g_Camera.practiceBlendFrame++;
    } else {
        g_Camera.practiceBlendFrame = S16_MAX;
    }

    {
        Vec _V;
        f32 dist = VEC_DISTANCE(&g_pCamera->target, &g_pCamera->eye);
        f32 c_x;
        f32 angxRad;
        f32 angyRad = shortAngleToRad_Capped(r30->angles[1]);
        f32 f28 = COSF(angyRad) * dist;
        f32 s_x;
        _V.y = SINF(angyRad) * dist;
        angxRad = shortAngleToRad_Capped(r30->angles[0]);
        c_x = COSF(angxRad);
        s_x = SINF(angxRad);
        _V.x = c_x * f28;
        _V.z = s_x * f28;
        if (g_Camera.practiceViewState == 1) {
            VEC_COPY(&g_pCamera->eye, &r30->eye);
            VEC_ADD(&g_pCamera->target, &r30->eye, &_V);
            g_pCamera->zoom = r30->zoom;
        } else {
            Vec v;
            f32 tmp;
            f32 ratio = (f32)g_Camera.practiceBlendFrame / (f32)g_Camera.practiceBlendLength;
            if (g_Camera.practiceViewState == 2) {
                ratio = 1.f - ratio;
            }
            VEC_SUB(&v, &r30->eye, &g_pCamera->eye);
            VEC_SCALE(&v, &v, ratio);
            VEC_ADD(&g_pCamera->eye, &g_pCamera->eye, &v);

            VEC_ADD(&v, &_V, &r30->eye);
            VEC_SUB(&v, &v, &g_pCamera->target);
            VEC_SCALE(&v, &v, ratio);
            VEC_ADD(&g_pCamera->target, &g_pCamera->target, &v);

            tmp = r30->zoom - g_pCamera->zoom;
            g_pCamera->zoom += tmp * ratio;

            if (g_Camera.practiceBlendFrame >= g_Camera.practiceBlendLength) {
                if (g_Camera.practiceViewState == 0) {
                    g_Camera.practiceViewState = 1;
                    g_Camera.practiceBlendFrame = 0;
                } else {
                    g_Camera.practiceViewActive = 0;
                }
            }
        }
    }
}

// .text:0x00017110 size:0x20C mapped:0x806561A4
void camera_loadBaserunningPracticeView(void) {
    camLoadView(&cameraData_homePlateViews[87]);
    CAM_AIM_FROM_VIEW_ANGLES();
}

// .text:0x00016F04 size:0x20C mapped:0x80655F98
void camera_bobombDerbyLiveBall(void) {
    if (g_GameLogic.bOD_framesInLiveBallScene < 0) {
        g_GameLogic.bOD_framesInLiveBallScene = 0;
    }
    if (g_GameLogic.bOD_framesInLiveBallScene < S16_MAX - 1) {
        g_GameLogic.bOD_framesInLiveBallScene++;
    } else {
        g_GameLogic.bOD_framesInLiveBallScene = S16_MAX;
    }
    bOD_Cam_liveBall();
    bOD_Cam_moveBehindHit();
}

#pragma dont_inline on
// .text:0x00016D6C size:0x198 mapped:0x80655E00
void bOD_Cam_liveBall(void) {
    if (g_Minigame.bOD_hitFinishedInd != 0) {
        VEC_SCALE(&g_pCamera->targetVelocity, &g_pCamera->targetVelocity, 0.95f);
        VEC_ADD(&g_pCamera->target, &g_pCamera->target, &g_pCamera->targetVelocity);
    } else {
        Vec v;
        Vec b;
        VEC_COPY(&g_pCamera->targetVelocity, &g_pCamera->target);
        VEC_COPY(&b, &g_Ball.AtBat_Contact_BallPos);

        b.y *= 0.75f;
        
        if (b.y < 0) {
            b.y = 0.f;
        }

        VEC_COPY(&v, &g_pCamera->target);
        VEC_SCALE(&v, &v, 9.f);

        g_pCamera->target.x = (b.x + v.x) * 0.1f;
        g_pCamera->target.y = (b.y + v.y) * 0.1f;
        g_pCamera->target.z = (b.z + v.z) * 0.1f;

        VEC_SUB(&g_pCamera->targetVelocity, &g_pCamera->target, &g_pCamera->targetVelocity);
    }
}
#pragma dont_inline reset

// .text:0x00016BA0 size:0x1CC mapped:0x80655C34
void bOD_Cam_moveBehindHit(void) {
    f32 x, z;
    f32 _x,  _z;
    f32 d;
    if (g_pCamera->eye.y > 2.f) {
        g_pCamera->eye.y *= (1.f - (1.f / 200));
    }
    getComponentsFromSAng(g_Ball.Hit_HorizontalAngle, &x, &z);
    d = dolsqrtf2(SQ(g_pCamera->eye.x) + SQ(g_pCamera->eye.z));
    x *= -d;
    z *= -d;
    _x = x;
    _z = z;
    
    _x -= g_pCamera->eye.x;
    _z -= g_pCamera->eye.z;
    _x *= (1.f / 200);
    _z *= (1.f / 200);
    g_pCamera->eye.x += _x;
    g_pCamera->eye.z += _z;
}

// .text:0x00016900 size:0x2A0 mapped:0x80655994
void camera_updateResultsView(void) {
    CAM_RESULTS_VIEW(CAM_AIM_FROM_VIEW_ANGLES());
}

// .text:0x000166F4 size:0x20C mapped:0x80655788
void camera_loadMenuView(void) {
    camLoadView(&cameraData_homePlateViews[88]);
    CAM_AIM_FROM_VIEW_ANGLES();
}

// .text:0x0001650C size:0x1E8 mapped:0x806555A0
BOOL projectWorldToScreen(int* outX, int* outY, BOOL behindCameraOK, f32 pX, f32 pY, f32 pZ) {
    Mtx44 frust;
    f32 proj[7];
    f32 viewport[6];
    Vec posInCam;
    f32 x, y, z;
    f32 f28 = 1.f / getCameraByMode(0)->zoom;
    posInCam.x = pX;
    posInCam.y = pY;
    posInCam.z = pZ;
    PSMTXMultVec(getCameraByMode(0)->view, &posInCam, &posInCam);
    if (posInCam.z >= 0.f && !behindCameraOK) {
        return FALSE;
    }

    C_MTXFrustum(frust, -0.175f * f28, 0.175f * f28, 0.25f * f28, -0.25f * f28, 1.f, 512.f);
    proj[0] = 0.f;
    proj[1] = frust[0][0];
    proj[2] = frust[2][0];
    proj[3] = frust[1][1];
    proj[4] = frust[2][1];
    proj[5] = frust[2][2];
    proj[6] = frust[3][2];
    GXGetViewportv(viewport);
    GXProject(pX, pY, pZ, getCameraByMode(0)->view, proj, viewport, &x, &y, &z);
    *outX = x;
    *outY = y;
    return TRUE;
}

// .text:0x000164A8 size:0x64 mapped:0x8065553C
int camera_getMinigameSceneOffset(void) {
    switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_NONE:
            return 6;
        case MINI_GAME_ID_BOBOMB_DERBY:
            return 0;
        case MINI_GAME_ID_WALLBALL:
            return 4;
        case MINI_GAME_ID_BARREL_BATTER:
            return 5;
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
            return 2;
        case MINI_GAME_ID_PIRANHA_PANIC:
            return 3;
        case MINI_GAME_ID_STAR_DASH:
            return 1;
    }
}

// .text:0x00016328 size:0x180 mapped:0x806553BC
void camera_updateGameStart(void) {
    GameInitVariables* settings = &g_d_GameSettings;

    if (g_GameLogic.framesInGameStatus <= 1) {
        if (settings->GameModeSelected == GAME_TYPE_CHALLENGE) {
            camera_switchScene(settings->StadiumID + 0x39);
        } else if (settings->GameModeSelected == GAME_TYPE_MINIGAMES) {
            camera_switchScene(RandomInt_Sim(0) + 0x24 + camera_getMinigameSceneOffset());
        } else if (settings->GameModeSelected == GAME_TYPE_TOY_FIELD) {
            camera_switchScene(RandomInt_Sim(0) + 0x24 + camera_getMinigameSceneOffset());
        } else {
            camera_switchScene(RandomInt_Sim(0) + 8 + settings->StadiumID);
        }
    }
    camScript_update();
}

// .text:0x000161C0 size:0x168 mapped:0x80655254
void camera_updateInningChange(void) {    
    if (g_GameLogic.framesInGameStatus == 0) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            camera_switchScene(RandomInt_Sim(0) + 0x2b + camera_getMinigameSceneOffset());
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            camera_switchScene(RandomInt_Sim(0) + 0x2b + camera_getMinigameSceneOffset());
        } else {
            camera_switchScene(RandomInt_Sim(0) + 0xf + g_d_GameSettings.StadiumID);
        }
    }
    camScript_update();
}

// .text:0x00016058 size:0x168 mapped:0x806550EC
void camera_updateGameEnd(void) {
    if (g_GameLogic.framesInGameStatus <= 1) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            camera_switchScene(RandomInt_Sim(0) + 0x32 + camera_getMinigameSceneOffset());
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            camera_switchScene(RandomInt_Sim(0) + 0x32 + camera_getMinigameSceneOffset());
        } else {
            camera_switchScene(RandomInt_Sim(0) + 0x16 + g_d_GameSettings.StadiumID);
        }
    }
    camScript_update();
}

// .text:0x00016034 size:0x24 mapped:0x806550C8
void camera_startGameResults(void) {
    camera_switchScene(0x68);
}

// .text:0x00016014 size:0x20 mapped:0x806550A8
void camera_updateGameResults(void) {
    camScript_update();
}

// .text:0x00015FF0 size:0x24 mapped:0x80655084
void camera_startSoloMinigameResults(void) {
    camera_switchScene(0x69);
}

// .text:0x00015FD0 size:0x20 mapped:0x80655064
void camera_updateSoloMinigameResults(void) {
    camScript_update();
}

// .text:0x00015F94 size:0x3C mapped:0x80655028
void pauseMenuCameraAngle(void) {
    camera_switchScene(0x1d + RandomInt_Sim(0) + g_d_GameSettings.StadiumID);
}

// .text:0x00015F74 size:0x20 mapped:0x80655008
void camera_updatePauseMenu(void) {
    camScript_update();
}

// .text:0x00015F38 size:0x3C mapped:0x80654FCC
void camera_updateReplay(void) {
    if (g_pCamera->scripts[0].replayRequested == 1) {
        camera_replay();
    }
    camScript_update();
}

// .text:0x00015F18 size:0x20 mapped:0x80654FAC
void fn_3_15F18(void) {
    camScript_update();
}

// .text:0x00015D90 size:0x188 mapped:0x80654E24
void camera_resetPlayMarks(void) {
    int i;
    g_pCamera->scripts[0].ballCamActive = 0;
    g_pCamera->scripts[0].pitchReleaseFrame = 0;
    g_pCamera->scripts[0].swingStartFrame = 0;
    g_pCamera->scripts[0].contactFrame = 0;
    g_pCamera->scripts[0].predictedHitFrame = 0;
    g_pCamera->scripts[0].predictedHitCount = 0;
    g_pCamera->scripts[0].deadBallFrame = 0;
    g_pCamera->scripts[0].ballHeldFrame = 0;
    g_pCamera->scripts[0].bodyCheckFrame = 0;
    for (i = 0; i < 4; i++) {
        g_pCamera->scripts[0].runnerAdvanceFrames[i] = 0;
    }
    g_pCamera->scripts[0].hitAngle = -1;
    g_pCamera->scripts[0].outsBeforePlay = -1;
    g_pCamera->scripts[0].swingStartedInd = 0;
    g_pCamera->scripts[0].contactInd = 0;
    g_pCamera->scripts[0].predictedHitInd = 0;
    g_pCamera->scripts[0].deadBallInd = 0;
    g_pCamera->scripts[0].deadBallReason = 0;
    g_pCamera->scripts[0].ballHeldInd = 0;
    g_pCamera->scripts[0].bodyCheckInd = 0;
    g_pCamera->scripts[0].bigPlayFielderAction = 0;
    g_pCamera->scripts[0].followHeadingInd = 0;

    for (i = 0; i < 4; i++) {
        g_pCamera->scripts[0].runnerAdvancedInd[i] = 0;
        g_pCamera->scripts[0].runnerOnThirdFrames[i] = 0;
        g_pCamera->scripts[0].runnerScoredInd[i] = 0;
    }

    g_pCamera->scripts[0]._097E = -1;
    g_pCamera->scripts[0]._0980 = -1;
    g_pCamera->scripts[0]._0982 = -1;

    g_pCamera->scripts[0].replayRequested = 0;
    g_pCamera->scripts[0].runnerScoredFrame = 0;
    g_pCamera->scripts[0].lastRunnerScored = 0;
    g_pCamera->scripts[0].sacFlyAttemptFrame = 0;
    g_pCamera->scripts[0].bigPlayFielderFrame = 0;
    g_pCamera->scripts[0].strikeoutFrame = 0;
    g_pCamera->scripts[0].bigPlayFrame = 0;
    g_pCamera->scripts[0].lastFielderWithBall = -1;
}

// .text:0x00015D7C size:0x14 mapped:0x80654E10
void camera_setReplayQueued(u8 b) {
    g_pCamera->scripts[0].replayQueuedInd = b;
}

// .text:0x00015D64 size:0x18 mapped:0x80654DF8
void camera_requestReplay(void) {
    g_pCamera->scripts[0].replayRequested = 1;
}

// .text:0x00015D28 size:0x3C mapped:0x80654DBC
void camera_updateRequestedReplay(void) {
    if (g_pCamera->scripts[0].replayRequested == 1) {
        camera_replay();
    }
    camScript_update();
}

// .text:0x00015A98 size:0x290 mapped:0x80654B2C
void camera_checkReplayEvents(void) {
    camera_markPitchRelease(0);
    camera_markSwingStart(0);
    camera_markContact(0);
    camera_markPredictedHit(0);
    camera_markDeadBall(0);
    camera_markBallHeld(0);
    camera_markBodyCheck(0);
    camera_markRunnerAdvance(0);
}

// .text:0x00015524 size:0x574 mapped:0x806545B8
void camera_recordPlayMarks(void) {
    camera_markPitchRelease(1);
    camera_markSwingStart(1);
    camera_markContact(1);
    camera_markPredictedHit(1);    
    camera_markDeadBall(1);
    camera_markBallHeld(1);
    camera_markBodyCheck(1);
    camera_markRunnerAdvance(1);
    camera_markRunnersOnThird();
    camera_markRunnerScored();
    camera_markSacFlyAttempt();
    camera_markBigPlayFielder();
    camera_markStrikeout();
    camera_markHitAngle();
    camera_markStoredOuts();
}

// .text:0x000154C4 size:0x60 mapped:0x80654558
void camera_markPitchRelease(int arg) {
    if (g_Pitcher.windupCountdownUntilBallReleased == 1) {
        if (arg == 0) {
            g_pCamera->scripts[0].pitchReleasedInd = 1;
        } else if (g_Stats.replayInd == 0) {
            g_pCamera->scripts[0].pitchReleaseFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x00015458 size:0x6C mapped:0x806544EC
// Stamps the swing's start frame for the replay/camera recorders on the swing's
// first frame. batterAnimations only reaches the swing branch on frame 2 (a
// hit on frame 1 freezes framesSinceStartOfSwing at 2), so a mod that skips
// the first swing frame has to keep this == 1 test in step (ProjectRio-ASM,
// Gecko Codes/Match/Skip First Swing Frame.c; the inlined copies sit at
// camera_recordPlayMarks+0x58 and camera_checkReplayEvents+0x44).
void camera_markSwingStart(int arg) {
    if (g_Batter.swingInd != 0 && g_Batter.framesSinceStartOfSwing == 1) {
        if (arg == 0) {
            g_pCamera->scripts[0].swingStartedInd = 1;
        } else if (g_Stats.replayInd == 0) {
            g_pCamera->scripts[0].swingStartFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x000153F0 size:0x68 mapped:0x80654484
void camera_markContact(int arg) {
    if (g_Batter.swingInd != 0 && g_Batter.contactMadeInd == 1) {
        if (arg == 0) {
            g_pCamera->scripts[0].contactInd = 1;
        } else if (g_pCamera->scripts[0].contactFrame == 0) {
            g_pCamera->scripts[0].contactFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x0001537C size:0x74 mapped:0x80654410
void camera_markPredictedHit(int arg) {
    if (g_Batter.predictedHitOutcome != PREDICTED_HIT_OUTCOME_NONE) {
        g_pCamera->scripts[0].predictedHitCount++;
    }
    if (g_pCamera->scripts[0].predictedHitCount > 40){        
        if (arg == 0) {
            g_pCamera->scripts[0].predictedHitInd = 1;
        } else if (g_pCamera->scripts[0].predictedHitFrame == 0) {
            g_pCamera->scripts[0].predictedHitFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x000152E8 size:0x94 mapped:0x8065437C
void camera_markDeadBall(int arg) {
    if (g_Ball.deadBallReason != 0) {
        g_pCamera->scripts[0].deadBallInd = 1;
        g_pCamera->scripts[0].deadBallReason = g_Ball.deadBallReason;
    }
    if (g_Ball.deadBallReason == 1){        
        if (arg == 0) {
            g_pCamera->scripts[0].deadBallInd = 1;
            g_pCamera->scripts[0].deadBallReason = g_Ball.deadBallReason;
        } else if (g_pCamera->scripts[0].deadBallFrame == 0) {
            g_pCamera->scripts[0].deadBallFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x0001527C size:0x6C mapped:0x80654310
void camera_markBallHeld(int arg) {
    if (g_Ball.ballState == BALL_STATE_HELD) {        
        if (arg == 0) {
            g_pCamera->scripts[0].ballHeldInd = 1;
        } else if (g_pCamera->scripts[0].ballHeldFrame == 0) {
            g_pCamera->scripts[0].lastFielderWithBall = g_Ball.fielderWBallIndex;
            g_pCamera->scripts[0].ballHeldFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x00015220 size:0x5C mapped:0x806542B4
void camera_markBodyCheck(int arg) {
    if (g_FieldingLogic.bodyCheckResult2 != 0) {
        if (arg == 0) {
            g_pCamera->scripts[0].bodyCheckInd = 1;
        } else if (g_pCamera->scripts[0].bodyCheckFrame == 0) {
            g_pCamera->scripts[0].bodyCheckFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x00015144 size:0xDC mapped:0x806541D8
void camera_markRunnerAdvance(int arg) {
    int i;
    for (i = 0; i < ARRAY_SIZE(g_Runners); i++) {
        if (g_Runners[i].runnerStatus != RUNNER_STATUS_ON_FIELD &&
            g_Runners[i].runnerStatus != RUNNER_STATUS_OUT_DURING_PLAY &&
            g_Runners[i].runnerStatus != RUNNER_STATUS_SCORED_DEAD_BALL) {
            break;
        }

        if (g_Runners[i].groundVelocity[0] > 0.0f &&
            (int)g_Runners[i].fractionalBasesRan > (int)g_Runners[i].fractionalBasesRan_stored) {
            if (!arg) {
                g_pCamera->scripts[0].runnerAdvancedInd[i] = 1;
            } else if (g_pCamera->scripts[0].runnerAdvancedInd[i] == 0) {
                g_pCamera->scripts[0].runnerAdvanceFrames[i] = g_Stats.playFrameCounter;
            }
        }
    }
}

// .text:0x000150C0 size:0x84 mapped:0x80654154
void camera_markRunnersOnThird(void) {
    int i;
    for (i = 0; i < ARRAY_SIZE(g_Runners); i++) {
        if (g_Runners[i].baseStandingOn == 3) {
            g_pCamera->scripts[0].runnerOnThirdFrames[i] = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x00015004 size:0xBC mapped:0x80654098
void camera_markRunnerScored(void) {
    int i;
    for (i = 0; i < ARRAY_SIZE(g_Runners); i++) {
        if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY && g_pCamera->scripts[0].runnerScoredInd[i] == 0) {
            g_pCamera->scripts[0].lastRunnerScored = i;
            g_pCamera->scripts[0].runnerScoredInd[i] = 1;
            g_pCamera->scripts[0].runnerScoredFrame = g_Stats.playFrameCounter;
        }
    }
}

// .text:0x00014FC8 size:0x3C mapped:0x8065405C
void camera_markSacFlyAttempt(void) {
    if (storedInningInfo.situation == 0xe && g_pCamera->scripts[0].sacFlyAttemptFrame == 0) {
        g_pCamera->scripts[0].sacFlyAttemptFrame = g_Stats.playFrameCounter;
    }
}

// .text:0x00014F68 size:0x60 mapped:0x80653FFC
void camera_markBigPlayFielder(void) {
    if (g_FieldingLogic.bigPlayPotential != 2) {
        return;
    }
    if (g_pCamera->scripts[0].bigPlayFielderAction != 0) {
        return;
    }
    g_pCamera->scripts[0].bigPlayFielderAction = g_FieldingLogic.fielderActionBeingProcessed;
    g_pCamera->scripts[0].lastFielderWithBall = g_Ball.fielderWBallIndex;
    g_pCamera->scripts[0].bigPlayFielderFrame = g_Stats.playFrameCounter;
}

// .text:0x00014F24 size:0x44 mapped:0x80653FB8
void camera_markStrikeout(void) {
    if (storedInningInfo.abResultTemporary >= DETAILED_RESULT_STRIKEOUT_SWINGING && storedInningInfo.abResultTemporary <= DETAILED_RESULT_STRIKEOUT_MISSED_BUNT && g_pCamera->scripts[0].strikeoutFrame == 0) {
        g_pCamera->scripts[0].strikeoutFrame = g_Stats.playFrameCounter;
    }
}

// .text:0x00014EE8 size:0x3C mapped:0x80653F7C
void camera_markHitAngle(void) {
    if (g_Batter.contactMadeInd == 1 && g_pCamera->scripts[0].hitAngle == -1) {
        g_pCamera->scripts[0].hitAngle = g_Ball.Hit_HorizontalAngle;
    }
}

// .text:0x00014EC0 size:0x28 mapped:0x80653F54
void camera_markStoredOuts(void) {
    if (g_pCamera->scripts[0].outsBeforePlay == -1) {
        g_pCamera->scripts[0].outsBeforePlay = g_BallsStrikesOuts.storedOuts;
    }
}

// .text:0x00014E84 size:0x3C mapped:0x80653F18
void camera_markBigPlayFrame(void) {
    if (g_FieldingLogic.bigPlayPotential == 2 && g_pCamera->scripts[0].bigPlayFrame == 0) {
        g_pCamera->scripts[0].bigPlayFrame = g_Stats.playFrameCounter;
    }
}

// .text:0x00014E50 size:0x34 mapped:0x80653EE4
void camera_startShake(void) {
    cameraShake.counter = 5;
    
    setCameraShakeCallback(&camera_shakeCallback);
}

// .text:0x00014E1C size:0x34 mapped:0x80653EB0
void camera_stopShake(void) {
    cameraShake.counter = 0;

    setCameraShakeCallback(NULL);
}

// .text:0x00014BB4 size:0x268 mapped:0x80653C48
void camera_shakeCallback(camera_803c639c_s* arg) {
    if (cameraShake.counter == 0) {
        camera_stopShake();
    } else {
        Mtx sp14;
        Vec sp8;
        sp8.x = ((rand() / 32767.f) * 0.02 + 0.02) * (-(rand() % 2 * 2) + 1);
        sp8.y = ((rand() / 32767.f) * 0.05 + 0.05) * (-(rand() % 2 * 2) + 1);
        sp8.z = ((rand() / 32767.f) * 0.0f + 0.0f) * (-(rand() % 2 * 2) + 1);
        PSMTXInverse(arg->view, sp14);
        PSMTXMultVecSR(sp14, &sp8, &sp8);
        VEC_ADD(&arg->eye, &arg->eye, &sp8);
        VEC_ADD(&arg->target, &arg->target, &sp8);
        cameraShake.counter--;
    }
}
