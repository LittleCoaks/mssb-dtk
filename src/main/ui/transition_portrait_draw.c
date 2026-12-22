#include "main/ui/File_0x800204cc.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/text/text.h"
#include "Dolphin/mtx.h"
#include "main/graphics/sprt.h"

// 0x8001FE00-0x80020048: one translation unit by its own literal pool
// (docs/splits.md, 2026-12-04 round 3).

extern SceneChangeState sceneTransition;
extern f32 uiDesignDistance;
extern f32 uiPlaneDistance;

extern void setTextRenderingMode(s32 mode);

#define ITEM_TEXT(item) (*(u16*)((u8*)(item) + 0x1C))
#define REC(item, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(item))->firstHandle + (n)].object)

void drawLoadingTipTexture(DrawingSceneStruct* item) {
    Quaternion c[4];
    Mtx trans;
    Mtx m;
    SpriteVertex vtx[4];
    f32 k;

    if (sceneTransition.textureStage < 2) {
        return;
    }

    if (sceneTransition.state == SCENE_TRANSITION_LOADING_IN) {
        sceneTransition.textureAlpha = sceneTransition.fade;
    } else {
        s32 a = sceneTransition.textureAlpha + 16;
        if (a > 0xFF) {
            a = 0xFF;
        }
        sceneTransition.textureAlpha = a;
    }

    REC(item, 4)->rgba = (REC(item, 4)->rgba & ~0xFF) | sceneTransition.textureAlpha;
    text_setPtrToWhereCharsAreStored(ITEM_TEXT(item), TEXT_BANK_MENUS, sceneTransition.textureFile + TEXT_MENUS_LOADING_CAPTION_BASE);
    setTextRenderingMode(1);

    PSMTXTrans(trans, -320.0f, -224.0f, 0.0f);

    c[0].x = 0.0f;
    c[0].y = 0.0f;
    c[1].x = c[0].x + 640.0f;
    c[1].y = c[0].y;
    c[2].x = c[0].x;
    c[2].y = c[0].y + 256.0f;
    c[3].x = c[1].x;
    c[3].y = c[2].y;
    c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;

    k = uiPlaneDistance / uiDesignDistance;
    PSMTXScale(m, k, k, 1.0f);
    PSMTXConcat(m, trans, m);

    PSMTXMultVec(m, (Vec*)&c[0], (Vec*)&c[0]);
    PSMTXMultVec(m, (Vec*)&c[1], (Vec*)&c[1]);
    PSMTXMultVec(m, (Vec*)&c[2], (Vec*)&c[2]);
    PSMTXMultVec(m, (Vec*)&c[3], (Vec*)&c[3]);

    vtx[0].pos.x = c[0].x;
    vtx[0].pos.y = c[0].y;
    vtx[1].pos.x = c[2].x;
    vtx[1].pos.y = c[2].y;
    vtx[2].pos.x = c[3].x;
    vtx[2].pos.y = c[3].y;
    vtx[3].pos.x = c[1].x;
    vtx[3].pos.y = c[1].y;
    vtx[0].pos.z = vtx[1].pos.z = vtx[2].pos.z = vtx[3].pos.z = -uiPlaneDistance;
    vtx[0].color = vtx[1].color = vtx[2].color = vtx[3].color = 0xFFFFFF00 + sceneTransition.textureAlpha;

    vtx[0].s = vtx[1].s = 0;
    vtx[2].s = vtx[3].s = 0x400;
    vtx[0].t = vtx[3].t = 0;
    vtx[1].t = vtx[2].t = 0x400;
    DrawSprite_TexObj(vtx, sceneTransition.textureEnd);
}
