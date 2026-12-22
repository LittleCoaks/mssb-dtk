#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_starSwingWarioWaluigi
#include "game/batting/star_swing_wario_waluigi.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/mtx.h"
#include "Dolphin/stl.h"

typedef struct {
    u8 _00[0x440];
    VecXYZ position;
    VecXYZ previousPosition;
    u8 _458[0xC];
    s16 active;
    u8 _466[0x13];
    u8 enabled;
    u16 duration[2];
} Rep3D50Shared;

typedef struct {
    u8 _00[0x14];
    u8 side;
    u8 state;
    u8 delay;
    u8 remaining;
} Rep3D50Node;

extern Rep3D50Shared g_SceneEffects;
extern u8 lbl_80366158[];
u32 garlicStarSwingEmitters[8][0x10] = {
    {
        0x00000000, 0x00000004, 0x00000003, 0x0001ADB0, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xFFFF0000, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x00000003, 0x0001ADB0, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xFFFF0000, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x0000000C, 0x00030D40, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xFFFF0000, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x00000001, 0x00015F90, 0x0001B198, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xFFFF0000, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x00000003, 0x0001ADB0, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xB559FF00, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x00000003, 0x0001ADB0, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xB559FF00, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x0000000C, 0x00030D40, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xB559FF00, 0x00000000, 0x0000C350, 0x00004E20,
    },
    {
        0x00000000, 0x00000004, 0x00000001, 0x00011170, 0x000003E8, 0x00015F90, 0x00000028, 0x00000001,
        0x00018E70, 0x00018A88, 0x00000064, 0x00989680, 0xB559FF00, 0x00000000, 0x0000C350, 0x00004E20,
    },
};
u32 garlicStarSwingEmitDelays[8] = {
    0x0000000A, 0x0000000A, 0x0000000A, 0x0000000A, 0x0000000A, 0x0000000A, 0x0000000A, 0x00000001,
};
u32 garlicStarSwingLandingBurstFrames[2] = {
    0x00000028, 0x00000028,
};
extern void fn_8002C2D0(VecXYZ*, VecXYZ*, void*);

struct {
    Rep3D50Node* volatile node;
    u8 _04[0x24];
} garlicStarSwingState;
static const f32 lbl_3_rodata_3DA0 = 0.0f;

void garlicStarSwing_start(int side) {
    Rep3D50Node* node;
    Rep3D50Node* activeNode;
    u16 priority;
    int nodeSide;
    u8 tableSide;
    if (g_SceneEffects.active == 0) {
        priority = currentDrawingItem->priority + 1;
        node = (Rep3D50Node*)insertSceneTask(garlicStarSwing_update, priority);
        garlicStarSwingState.node = node;
        node->side = side == 4;
        activeNode = garlicStarSwingState.node;
        nodeSide = activeNode->side;
        activeNode->state = 0;
        garlicStarSwingState.node->delay = *(u32*)((u8*)garlicStarSwingEmitDelays + nodeSide * 0x10);
        garlicStarSwingState.node->remaining = 0;
        tableSide = garlicStarSwingState.node->side;
        g_SceneEffects.duration[tableSide != 0] = *(u32*)((u8*)garlicStarSwingLandingBurstFrames + (tableSide << 2));
    }
}

void garlicStarSwing_update(void) {
    Rep3D50Node* node = (Rep3D50Node*)currentDrawingItem;
    VecXYZ ballPosition;
    VecXYZ delta;
    int effectIndex;

    if (g_d_GameSettings._55 != 0 || g_SceneEffects.enabled != 0) {
        removeCurrentDrawingItem();
        return;
    }
    if (*(u8*)((u8*)&g_SceneEffects + 0x466) == 0) {
        garlicStarSwingState.node = 0;
        removeCurrentDrawingItem();
        return;
    }
    if (lbl_80366158[0x28] != 0) {
        return;
    }
    if (node->state == 0 && g_Ball.warioWaluGarlicIsActive != 0) {
        node->state = 1;
        node->remaining = 0;
    }
    if (node->remaining != 0) {
        node->remaining--;
        return;
    }
    if (node->state == 0) {
        effectIndex = g_GameLogic.bOD_framesInLiveBallScene >= 0;
    } else if (node->state == 1) {
        node->state = 2;
        effectIndex = 2;
    } else {
        effectIndex = 3;
    }
    if (node->side != 0) {
        effectIndex += 4;
    }
    PSVECSubtract((Vec*)&g_SceneEffects.previousPosition, (Vec*)&g_SceneEffects.position, (Vec*)&delta);
    if (PSVECMag((Vec*)&delta)) {
        *(u32*)((u8*)garlicStarSwingEmitters + effectIndex * 0x40) = *(u32*)((u8*)&g_SceneEffects + 4);
        fn_8002C2D0(&g_SceneEffects.position, &delta, (u8*)garlicStarSwingEmitters + effectIndex * 0x40);
    }
    ballPosition.x = *(f32*)((u8*)&g_Ball + 0x1A80);
    ballPosition.y = -*(f32*)((u8*)&g_Ball + 0x1A84);
    ballPosition.z = *(f32*)((u8*)&g_Ball + 0x1A88);
    if (effectIndex % 4 == 3) {
        PSVECSubtract((Vec*)&g_SceneEffects._458, (Vec*)&ballPosition, (Vec*)&delta);
        if (PSVECMag((Vec*)&delta)) {
            if (g_Ball.framesUntilBallHitsGround == g_SceneEffects.duration[node->side != 0]) {
                effectIndex--;
            }
            fn_8002C2D0(&ballPosition, &delta, (u8*)garlicStarSwingEmitters + effectIndex * 0x40);
        }
    }
    if (node->state == 2) {
        memcpy(g_SceneEffects._458, &ballPosition, sizeof(VecXYZ));
    }
    node->remaining = node->delay;
    if (node->delay != 0) {
        node->delay--;
    }
}
