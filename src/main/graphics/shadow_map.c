#include "main/graphics/shadow_map.h"
#include "main/model/File_0x800bdd74.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "main/system/memory_stack.h"

ShadowState drawShadows;

void setShadowDrawFlags(int arg0) {
    drawShadows._4C = (arg0 & 7) << 5;
}

void copyShadowTexture(void) {
    void** dst;

    if (drawShadows.enabled) {
        if (drawShadows.callback20) {
            ((void (*)(Mtx, int))drawShadows.callback20)(drawShadows.camera->viewMtx, 0);
        }
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 480, 0x20, 0);
        dst = *(void***)((u8*)&drawShadows + 4);
        GXCopyTex(*dst, TRUE);
        GXPixModeSync();
        drawShadows.pointCount = 0;
        drawShadows.bounds[0][0] = drawShadows.bounds[1][0] = drawShadows.bounds[2][0] = 100000000.0f;
        drawShadows.bounds[0][1] = drawShadows.bounds[1][1] = drawShadows.bounds[2][1] = -100000000.0f;
        drawShadows.pointSum.x = drawShadows.pointSum.y = drawShadows.pointSum.z = 0.0f;
    }
}

void drawModelShadow(StadiumModel* model) {
    u8 flags;

    if (drawShadows.enabled && drawShadows.modelCallback && ((u8*)model)[0x6C]) {
        flags = model->root->drawFlags;
        if ((flags & 0x24) && (flags & 0x12)) {
            drawShadows.modelCallback(model, drawShadows.camera->viewMtx);
        }
    }
}

void drawActorTableShadows(ActorObjectTable* table) {
    ActorObjectTable* actorTable = (ActorObjectTable*)(void*)table;
    s32 i;

    if (drawShadows.enabled && drawShadows.modelCallback) {
        for (i = 0; i < actorTable->count; i++) {
            if (actorTable->entries[i].applyControl) {
                u8 flags = actorTable->entries[i].actor->unk98;

                if ((flags & 0x24) && (flags & 0x12)) {
                    drawShadows.modelCallback((StadiumModel*)&actorTable->entries[i], drawShadows.camera->viewMtx);
                }
            }
        }
    }
}

void setShadowViewport(ActorObjectTable* table, ShadowCamera* cam) {
    if (drawShadows.enabled) {
        GXSetScissor(2, 2, 636, 476);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        if (drawShadows.callback18) {
            drawShadows.callback18(&table, &drawShadows);
        }
        computeShadowBoundsFromFrustum(cam->viewMtx, 640.0f, 448.0f, 1.0f, 512.0f, 1280.0f);
        setupShadowProjection(drawShadows.camera, cam);
    }
}

f32 shadowOrthoExtentLimit = 20.0f;

void setupShadowProjection(ShadowCamera* shadow, ShadowCamera* camera) {
    Vec v;
    f32 extent;
    f32 t;
    f32 dist;
    f32 back;
    f32 sx;
    f32 sz;
    f32 size;

    t = camera->eye.y / (camera->eye.y - camera->target.y);
    PSVECSubtract(&camera->target, &camera->eye, &v);
    PSVECScale(&v, t, &v);
    dist = PSVECMag(&v);
    PSVECAdd(&camera->eye, &v, &v);
    back = 100.0f;
    if (drawShadows.pointCount != 0) {
        sx = __abs((s32)(drawShadows.bounds[0][1] - drawShadows.bounds[0][0]));
        sz = __abs((s32)(drawShadows.bounds[2][1] - drawShadows.bounds[2][0]));
        extent = (sx >= sz ? sx : sz) / 1.4f;
        if (extent < 15.0f) {
            extent = 15.0f;
        }
        shadow->target.x = (drawShadows.bounds[0][0] + drawShadows.bounds[0][1]) / 2.0f;
        shadow->target.y = 0.0f;
        shadow->target.z = (drawShadows.bounds[2][0] + drawShadows.bounds[2][1]) / 2.0f;
    } else {
        extent = 10.0f;
        shadow->target.x = 0.0f;
        shadow->target.y = 0.0f;
        shadow->target.z = 0.0f;
    }
    if (extent < shadowOrthoExtentLimit || dist > 23.0f) {
        C_MTXOrtho(shadow->projection, -extent, extent, extent, -extent, shadow->nearPlane, shadow->farPlane);
        GXSetProjection(shadow->projection, GX_ORTHOGRAPHIC);
        C_MTXLightOrtho(shadow->mtxB0, extent, -extent, extent, -extent, 0.5f, 0.5f, 0.5f, 0.5f);
    } else {
        back = 2.5f * (camera->eye.y - 2.0f);
        if (back > -20.0f) {
            back = -20.0f;
        }
        shadow->target.x = v.x;
        shadow->target.y = 0.0f;
        shadow->target.z = v.z;
        back *= -1.0f;
        size = 12.0f;
        C_MTXOrtho(shadow->projection, -size, size, size, -size, shadow->nearPlane, shadow->farPlane);
        GXSetProjection(shadow->projection, GX_ORTHOGRAPHIC);
        C_MTXLightOrtho(shadow->mtxB0, size, -size, size, -size, 0.5f, 0.5f, 0.5f, 0.5f);
    }
    PSVECScale(&shadow->lightDir, back, &v);
    PSVECAdd(&shadow->target, &v, &shadow->eye);
    shadow->up.y = drawShadows.unk4D;
    C_MTXLookAt(shadow->viewMtx, &shadow->eye, &shadow->up, &shadow->target);
    PSMTXConcat(shadow->mtxB0, shadow->viewMtx, shadow->mtxB0);
}

void computeShadowBoundsFromFrustum(Mtx m, f32 a, f32 b, f32 c, f32 d, f32 e) {
    Mtx inv;
    Vec dirs[4];
    Vec pts[4];
    Vec target;
    Vec origin;
    f32 s[4];
    f32 negDot;
    f32 farZ;
    f32 nearX;
    f32 farX;
    f32 nearY;
    f32 farY;
    s32 i;

    if (drawShadows._4C & 0x40) {
        return;
    }

    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    target.x = 0.0f;
    target.y = -1.0f;
    target.z = 0.0f;

    PSMTXMultVec(m, &origin, &origin);
    PSMTXMultVec(m, &target, &target);
    PSVECSubtract(&target, &origin, &target);
    if (PSVECMag(&target) == 0.0f) {
        return;
    }
    PSVECNormalize(&target, &target);
    negDot = -PSVECDotProduct(&target, &origin);

    pts[0].y = 0.0f;
    nearX = ((a * c) / e) / 2.0f;
    nearY = ((b * c) / e) / 2.0f;
    farX = ((a * d) / e) / 2.0f;
    farY = ((b * d) / e) / 2.0f;
    c = -c;
    farZ = -d;

    pts[0].x = nearX;
    pts[0].z = c;
    dirs[0].x = 0.0f;
    dirs[0].y = nearY;
    dirs[0].z = 0.0f;
    pts[1].x = farX;
    pts[1].y = 0.0f;
    pts[1].z = farZ;
    dirs[1].x = 0.0f;
    dirs[1].y = farY;
    dirs[1].z = 0.0f;
    pts[2].x = farX;
    pts[2].y = farY;
    pts[2].z = farZ;
    dirs[2].x = nearX - farX;
    dirs[2].y = nearY - farY;
    dirs[2].z = c - pts[1].z;
    pts[3].x = pts[2].x;
    pts[3].y = -pts[2].y;
    pts[3].z = pts[2].z;
    dirs[3].x = dirs[2].x;
    dirs[3].y = -dirs[2].y;
    dirs[3].z = dirs[2].z;

    for (i = 0; i < 4; i++) {
        s[i] = PSVECDotProduct(&target, &dirs[i]);
        if (s[i] == 0.0f) {
            dirs[i].z = 0.0f;
        } else {
            s[i] = -(negDot + PSVECDotProduct(&target, &pts[i])) / s[i];
            PSVECScale(&dirs[i], s[i], &dirs[i]);
            PSVECAdd(&pts[i], &dirs[i], &dirs[i]);
        }
        if (s[i] < 0.0f) {
            s[i] = -s[i];
        }
    }

    if (dirs[2].z <= c && dirs[2].z >= farZ && dirs[3].z <= c && dirs[3].z >= farZ) {
        memcpy(&dirs[0], &dirs[2], sizeof(Vec));
        memcpy(&dirs[1], &dirs[3], sizeof(Vec));
    } else if (!(s[0] <= 1.0f && s[1] <= 1.0f)) {
        if (s[0] <= 1.0f || s[1] <= 1.0f) {
            if (dirs[2].z <= c && dirs[2].z >= farZ) {
                memcpy(&dirs[3], &dirs[2], sizeof(Vec));
            }
            if (s[0] < 1.0f) {
                memcpy(&dirs[1], &dirs[3], sizeof(Vec));
            } else {
                memcpy(&dirs[0], &dirs[3], sizeof(Vec));
            }
        } else {
            return;
        }
    }

    PSMTXInverse(m, inv);
    PSMTXMultVec(inv, &dirs[1], &pts[3]);
    dirs[2].x = -dirs[1].x;
    dirs[2].y = dirs[1].y;
    dirs[2].z = dirs[1].z;
    PSMTXMultVec(inv, &dirs[2], &pts[0]);
    PSMTXMultVec(inv, &dirs[0], &pts[2]);
    dirs[2].x = -dirs[0].x;
    dirs[2].y = dirs[0].y;
    dirs[2].z = dirs[0].z;
    PSMTXMultVec(inv, &dirs[2], &pts[1]);

    dirs[0].x = 10000.0f;
    dirs[0].z = 10000.0f;
    dirs[1].x = -10000.0f;
    dirs[1].z = -10000.0f;
    for (i = 0; i < 4; i++) {
        if (pts[i].x < dirs[0].x) {
            dirs[0].x = pts[i].x;
        }
        if (pts[i].x > dirs[1].x) {
            dirs[1].x = pts[i].x;
        }
        if (pts[i].z < dirs[0].z) {
            dirs[0].z = pts[i].z;
        }
        if (pts[i].z > dirs[1].z) {
            dirs[1].z = pts[i].z;
        }
    }

    drawShadows.bounds[0][0] = dirs[0].x;
    drawShadows.bounds[0][1] = dirs[1].x;
    drawShadows.bounds[2][0] = dirs[0].z;
    drawShadows.bounds[2][1] = dirs[1].z;
    if (drawShadows.bounds[0][0] < -68.0f) {
        drawShadows.bounds[0][0] = -68.0f;
    }
    if (drawShadows.bounds[0][1] > 68.0f) {
        drawShadows.bounds[0][1] = 68.0f;
    }
    if (drawShadows.bounds[2][0] < -36.0f) {
        drawShadows.bounds[2][0] = -36.0f;
    }
    if (drawShadows.bounds[2][1] > 100.0f) {
        drawShadows.bounds[2][1] = 100.0f;
    }
}

void addShadowBoundsPoint(Vec v) {
    drawShadows.bounds[0][0] = drawShadows.bounds[0][0] <= v.x ? drawShadows.bounds[0][0] : v.x;
    drawShadows.bounds[0][1] = drawShadows.bounds[0][1] >= v.x ? drawShadows.bounds[0][1] : v.x;
    drawShadows.bounds[1][0] = drawShadows.bounds[1][0] <= v.y ? drawShadows.bounds[1][0] : v.y;
    drawShadows.bounds[1][1] = drawShadows.bounds[1][1] >= v.y ? drawShadows.bounds[1][1] : v.y;
    drawShadows.bounds[2][0] = drawShadows.bounds[2][0] <= v.z ? drawShadows.bounds[2][0] : v.z;
    drawShadows.bounds[2][1] = drawShadows.bounds[2][1] >= v.z ? drawShadows.bounds[2][1] : v.z;
    PSVECAdd(&drawShadows.pointSum, &v, &drawShadows.pointSum);
    drawShadows.pointCount++;
}

void resetShadowBounds(void) {
    drawShadows.pointCount = 0;
    drawShadows.bounds[0][0] = drawShadows.bounds[1][0] = drawShadows.bounds[2][0] = 100000000.0f;
    drawShadows.bounds[0][1] = drawShadows.bounds[1][1] = drawShadows.bounds[2][1] = -100000000.0f;
    drawShadows.pointSum.x = drawShadows.pointSum.y = drawShadows.pointSum.z = 0.0f;
}

MtxPtr getShadowTexMtx(u8 index) {
    return drawShadows.camera[index].mtxB0;
}

u8 isShadowMapEnabled(void) {
    return drawShadows.enabled;
}

u8 GetDrawShadows(void) {
    return drawShadows.enabled;
}

void DrawShadows(u8 enable) {
    drawShadows.enabled = enable;
}

void setShadowLightDir(u8 index, Vec v) {
    drawShadows.camera[index].lightDir = v;
}

void setShadowUpFlipped(BOOL flag) {
    if (flag) {
        drawShadows.unk4D = -1;
    } else {
        drawShadows.unk4D = 1;
    }
}

extern u8 g_Graphic[0x398];

void initShadowMaps(u8 count) {
    Vec corners[4] = {
        { 1.3f, 1.0f, 1.3f },
        { 1.3f, 1.0f, -1.3f },
        { -1.3f, 1.0f, 1.3f },
        { -1.3f, 1.0f, -1.3f },
    };
    u32 texSize;
    u32 aligned;
    MemoryStack* stack = &memoryUsedOrStorage;
    u8* lo = stack->lo;
    u8* hi = stack->hi;
    u8* tlutTable;
    u8* camBase;
    u8* stackLo;
    s32 i;

    *(u8**)((u8*)&drawShadows + 4) = (u8*)(((u32)lo + 0x1F) & ~0x1F);
    aligned = ((u32)*(u8**)((u8*)&drawShadows + 4) + count * sizeof(void*) + 0x1F) & ~0x1F;
    texSize = GXGetTexBufferSize(640, 480, GX_TF_I4, FALSE, FALSE);
    **(u32**)((u8*)&drawShadows + 4) = ((aligned + 0x1F) & ~0x1F);
    drawShadows.unk08 = (void*)((((texSize + **(u32**)((u8*)&drawShadows + 4) + 0x1F) & ~0x1F) + 0x1F) & ~0x1F);

    aligned = ((u32)drawShadows.unk08 + count * sizeof(GXTexObj) + 0x1F) & ~0x1F;
    aligned = ((aligned + 0x1F) & ~0x1F);
    drawShadows.tlut = (GXTlutObj*)aligned;
    aligned = ((aligned + 0x2B) & ~0x1F);
    tlutTable = (u8*)((aligned + 0x1F) & ~0x1F);
    *(u8**)((u8*)&drawShadows + 0x10) = tlutTable;
    aligned = (((u32)tlutTable + 0x3F) & ~0x1F);

    i = 0x11110;
    do {
        i -= 0x1111;
        *(u16*)(*(u8**)((u8*)&drawShadows + 0x10) + ((i & 0xF) << 1)) = (u16)i;
    } while (i != 0);

    camBase = (u8*)((aligned + 0x1F) & ~0x1F);
    drawShadows.camera = (ShadowCamera*)camBase;
    stackLo = (u8*)(((u32)camBase + count * sizeof(ShadowCamera) + 0x1F) & ~0x1F);

    setMemoryStackRange((int)stackLo, (int)hi);
    *(u32*)(g_Graphic + 0x50) = (u32)stackLo;
    *(u32*)(g_Graphic + 0x54) = (u32)hi;
    *(u32*)(g_Graphic + 0x58) = (((u32)hi - (u32)stackLo) + 0x1F) & ~0x1F;
    OSSetArenaLo(hi);

    for (i = 0; i < count; i++) {
        GXInitTexObjCI(&((GXTexObj*)drawShadows.unk08)[i], (*(void***)((u8*)&drawShadows + 4))[i], 640, 480, GX_TF_C4, 0, 0, 0, GX_TLUT15);
        GXInitTlutObj(drawShadows.tlut, *(void**)((u8*)&drawShadows + 0x10), 0, 16);
        GXInitTexObjLOD(&((GXTexObj*)drawShadows.unk08)[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, FALSE, FALSE, 0);
        *(f32*)&drawShadows.camera[i]._24[4] = 0.175f;
        *(f32*)&drawShadows.camera[i]._24[0] = 0.25f;
        drawShadows.camera[i].nearPlane = 1.0f;
        drawShadows.camera[i].farPlane = 512.0f;
        drawShadows.camera[i].eye.x = 100.0f;
        drawShadows.camera[i].eye.y = 100.0f;
        drawShadows.camera[i].eye.z = 100.0f;
        drawShadows.camera[i].up.x = 0.0f;
        drawShadows.camera[i].up.y = 1.0f;
        drawShadows.camera[i].up.z = 0.0f;
        drawShadows.camera[i].target.x = 0.0f;
        drawShadows.camera[i].target.y = 0.0f;
        drawShadows.camera[i].target.z = 50.0f;
        drawShadows.camera[i].lightDir = corners[i];
    }

    *((u8*)&drawShadows + 1) = count;
    drawShadows.enabled = 0;
    drawShadows.callback18 = NULL;
    drawShadows.modelCallback = NULL;
    drawShadows.unk4D = 1;
}

void loadShadowTlut(void) {
    GXLoadTlut(drawShadows.tlut, GX_TLUT15);
}

void setShadowCopyCallback(void (*func)(void)) {
    drawShadows.callback20 = func;
}

void setShadowCallback(ShadowCallback func) {
    drawShadows.callback18 = func;
}

void setShadowModelCallback(void (*func)(StadiumModel* model, Mtx m)) {
    drawShadows.modelCallback = func;
}

ShadowState* getShadowState(void) {
    return &drawShadows;
}
