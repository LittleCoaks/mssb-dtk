#include "C3/light/light.h"
#include "C3/charPipeline.h"
#include "main/system/memory_stack.h"

static GXColor ambientOverrideColor __attribute__((aligned(4)));
static u8 ambientOverrideEnabled;

u8 LITGetAmbientOverride(GXColor* color) {
    if (ambientOverrideEnabled) {
        *color = ambientOverrideColor;
    }
    return ambientOverrideEnabled;
}

void LITSetAmbientOverride(u8 enable, GXColor color) {
    ambientOverrideEnabled = enable;
    ambientOverrideColor = color;
}

void LITClearAmbientOverride(void) {
    ambientOverrideEnabled = 0;
    ambientOverrideColor.r = 0;
    ambientOverrideColor.b = 0;
    ambientOverrideColor.g = 0;
    ambientOverrideColor.a = 0xFF;
}

void LITXForm(void* arg0, void* arg1) {
    Light* light = arg0;
    MtxPtr camera = arg1;
    Mtx m;

    CTRLBuildMatrix(&light->control, m);
    if (light->parent) {
        PSMTXConcat(light->parent, m, m);
    }
    PSMTXConcat(camera, m, m);
    PSMTXMultVec(m, &light->position, &light->worldPosition);
    PSMTXInverse(m, m);
    PSMTXTranspose(m, m);
    PSMTXMultVec(m, &light->direction, &light->worldDirection);
}

void LITInitColor(void* light, GXColor color) {
    ((Light*)light)->color = color;
}

void LITInitDir(void* light, f32 x, f32 y, f32 z) {
    ((Light*)light)->direction.x = x;
    ((Light*)light)->direction.y = y;
    ((Light*)light)->direction.z = z;
}

void LITInitPos(void* light, f32 x, f32 y, f32 z) {
    ((Light*)light)->position.x = x;
    ((Light*)light)->position.y = y;
    ((Light*)light)->position.z = z;
}

void LITInitAttn(void* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    GXInitLightAttn(&((Light*)light)->lt_obj, a0, a1, a2, k0, k1, k2);
}

void LITAlloc(void** light) {
    *light = _OSAllocFromHeap(0x20, sizeof(Light));
    ((Light*)*light)->position.x = ((Light*)*light)->position.y = ((Light*)*light)->position.z = 0.0f;
    ((Light*)*light)->direction.x = ((Light*)*light)->direction.y = 0.0f;
    ((Light*)*light)->direction.z = 1.0f;
    ((Light*)*light)->parent = NULL;
    ((Light*)*light)->animPipe = NULL;
    ((Light*)*light)->control.type = 0;
}
