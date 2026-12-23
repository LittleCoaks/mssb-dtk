#include "main/model/actor_draw_table.h"
#include "main/model/actor_object.h"
#include "main/graphics/shadow_map.h"
#include "C3/geoPalette/DisplayObject.h"
#include "C3/skinning.h"
#include "Dolphin/GX/GXEnum.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXPixel.h"
#include "stl/stdarg.h"

// 0x800BD548-0x800BD8C4: one translation unit by its two packed jump tables (docs/splits.md,
// 2026-11-21): storing and replaying the variadic draw arguments of an ActorObjectEntry.
// attachShadowDisplayObjects sits in the gap before it and was placed here by default (docs/splits.md, 2026-12-10).

// For every shadow-flagged bone of the layout, points the matching bone's display object of the
// entry's actor at the shadow state's buffer (compare ProcessActorBonesForShadows in act.c).
void attachShadowDisplayObjects(ActorObjectEntry* entry, ActorLayoutFile* layout) {
    int j;
    int i;

    for (i = 0; i < layout->header.totalBones; i++) {
        if (!(layout->bones[i].drawFlags & ACT_BONE_SHADOW_MASK)) {
            continue;
        }
        for (j = 0; j < entry->actor->totalBones; j++) {
            if (layout->bones[i].boneID == entry->actor->boneArray[j]->boneID) {
                struct DODisplayObj* dispObj;

                if (layout->bones[i].geoFileID == 0xFFFF) {
                    break;
                }
                dispObj = entry->actor->boneArray[j]->dispObj;
                if (dispObj != NULL) {
                    DOSetShadowTexObj(dispObj, getShadowState()->texObjs);
                }
                break;
            }
        }
    }
}

// Stores the `count` variadic arguments that drawActorObjectEntry later forwards to ACTRender.
void storeActorDrawArgs(void* actor, int mode, ...) {
    ActorObjectEntry* entry = (ActorObjectEntry*)actor;
    u8 count = (u8)mode;
    int i;
    va_list args;

    entry->drawArgCount = (u8)mode;
    va_start(args, mode);
    for (i = 1; i <= count; i++) {
        u32 arg = va_arg(args, u32);

        switch (i) {
        case 1:
            entry->drawArgs[0] = arg;
            break;
        case 2:
            entry->drawArgs[1] = arg;
            break;
        case 3:
            entry->drawArgs[2] = arg;
            break;
        case 4:
            entry->drawArgs[3] = arg;
            break;
        case 5:
            entry->drawArgs[4] = arg;
            break;
        case 6:
            entry->drawArgs[5] = arg;
            break;
        case 7:
            entry->drawArgs[6] = arg;
            break;
        case 8:
            entry->drawArgs[7] = arg;
            break;
        }
    }
}

// Runs the entry's callback, then draws its actor with the stored draw arguments. The per-entry
// counterpart drawActorObjectEntry (model/actor_object.c) has the same body.
static inline void drawActorObject(ActorObjectEntry* entry, Mtx cam) {
    Actor* actor = entry->actor;

    if (entry->callback != NULL) {
        entry->callback(entry);
    }
    switch (entry->drawArgCount) {
    case 0:
        ACTRender(actor, cam, 0);
        break;
    case 1:
        ACTRender(actor, cam, 1, entry->drawArgs[0]);
        break;
    case 2:
        ACTRender(actor, cam, 2, entry->drawArgs[0], entry->drawArgs[1]);
        break;
    case 3:
        ACTRender(actor, cam, 3, entry->drawArgs[0], entry->drawArgs[1], entry->drawArgs[2]);
        break;
    case 4:
        ACTRender(actor, cam, 4, entry->drawArgs[0], entry->drawArgs[1], entry->drawArgs[2],
                  entry->drawArgs[3]);
        break;
    case 5:
        ACTRender(actor, cam, 5, entry->drawArgs[0], entry->drawArgs[1], entry->drawArgs[2],
                  entry->drawArgs[3], entry->drawArgs[4]);
        break;
    case 6:
        ACTRender(actor, cam, 6, entry->drawArgs[0], entry->drawArgs[1], entry->drawArgs[2],
                  entry->drawArgs[3], entry->drawArgs[4], entry->drawArgs[5]);
        break;
    case 7:
        ACTRender(actor, cam, 7, entry->drawArgs[0], entry->drawArgs[1], entry->drawArgs[2],
                  entry->drawArgs[3], entry->drawArgs[4], entry->drawArgs[5],
                  entry->drawArgs[6]);
        break;
    case 8:
        ACTRender(actor, cam, 8, entry->drawArgs[0], entry->drawArgs[1], entry->drawArgs[2],
                  entry->drawArgs[3], entry->drawArgs[4], entry->drawArgs[5],
                  entry->drawArgs[6], entry->drawArgs[7]);
        break;
    }
}

// Draws every entry of the table that has an actor and applyControl set.
void drawActorObjectTable(ActorObjectTable* table, Mtx cam) {
    u16 i;
    ActorObjectEntry* entry;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);

    for (i = 0; i < table->count; i++) {
        entry = &table->entries[i];
        if (entry->actor != NULL && table->entries[i].applyControl) {
            drawActorObject(entry, cam);
        }
    }
}
