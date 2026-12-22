#include "menus/challenge/challenge_map_objects.h"
#define REP_HEADER_DATA_FN getRepHeaderData_rep_1028
#include "header_rep_data.h"
#include "Dolphin/GX/GXTypes.h"
#include "C3/light/light.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "main/system/scene_task_list.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "stl/math.h"
#include "static/UnknownHomes_Static.h"
#include "menus/system/menu_work.h"
#include "menus/challenge/rep_08E8.h"
#include "menus/challenge/text_92394.h"
#include "menus/challenge/challenge_tables.h"

typedef void (*UnkObjBCFn)(UnkObjBC *obj);

extern UnkObjBCFn mapObjectPlayAnimAndFadeOutSteps[];
extern UnkObjBCFn mapObjectFadeOutSteps[];
extern UnkObjBCFn mapObjectFadeInSteps[];
extern UnkObjBCFn mapObjectMarkerAppearSteps[];
extern UnkObjBCFn mapObjectBarrierBreakSteps[];
extern UnkObjBCFn mapObjectGiveCoinsSteps[];
extern UnkObjBCFn mapObjectWarpUseSteps[];
extern UnkObjBCFn mapObjectWarpAppearSteps[];
extern UnkObjBCFn mapObjectAreaOpenSteps[];
extern UnkObjBCFn mapObjectFadeInFixedSteps[];
extern UnkObjBCFn mapObjectPlayGroundAnimSteps[];
extern UnkObjBCFn mapObjectDoNothingSteps[];
extern UnkObjBCFn mapObjectShowBSteps[];
extern Vec mapObjectDebugPrevPos;
extern u32 mapObjectDrawFns[];

extern u8 inputParams[0x268];

extern Unk1A8248 *challengeState;
extern Unk340140 *hugeAnimStructPtr;
extern Unk3401BC *mapObjectAnimsPtr;

extern DrawingSceneStruct *currentDrawingItem;
extern u8 *menuWork;

f32 mapObjectDebugHeading;

extern void playMenuSound(s32 arg0);
void mapEvent_countCoinsUp(void);



void fn_2_8AC84(int idx, int val);

// .text:0x00091D74 size:0x620 mapped:0x806D0E08
void mapObject_loopAnim_start(UnkObjBC *obj) {
    fn_2_8AC84(obj->index, 1);
    if (obj->index >= 1 && obj->index <= 7) {
        mapObject_setAreaAnim(obj->index, 0);
    } else if (obj->index == 8) {
        mapObject_setBarrierAnim(obj->index, 0);
    } else if (obj->index >= 10 && obj->index <= 15) {
        mapObject_setMarkerAnim(obj->index, 0);
    } else if (obj->index == 22) {
        mapObject_setObject22Anim(obj->index, 0);
    } else if (obj->index == 24) {
        mapObject_setObject24Anim(obj->index, 0);
    } else if (obj->index == 27) {
        mapObject_setObject27Anim(obj->index, 0);
    } else if (obj->index == 25) {
        mapObject_setWarpAAnim(obj->index, 0);
    } else if (obj->index == 26) {
        mapObject_setWarpBAnim(obj->index, 0);
    } else if (obj->index == 28) {
        mapObject_setCoinsAnim(obj->index, 0);
    }
    mapObject_setDrawFn(obj->index, 0);
    obj->state = 1;
}

// .text:0x00091C4C size:0x128 mapped:0x806D0CE0
void mapObject_loopAnim_checkStop(UnkObjBC *obj) {
    int idx = obj->index;
    UnkElem90 *e;

    if (obj->unkA8 == 1) {
        if (mapObjectAnimsPtr != NULL) {
            e = &hugeAnimStructPtr->unk68->elems[idx];
            e->unk54 = 0.0f;
            e->unk5A = 1;
            e->unk5C = 0.0f;
            e->unk59 = 1;
            e->unk5B = 2;
            e->unk58 = 0;
            obj->state = 2;
        }
    } else if (obj->unkA8 == 2) {
        e = &hugeAnimStructPtr->unk68->elems[idx];
        if (scanBoneAttachmentData(e->unk0) == 0.0f) {
            if (mapObjectAnimsPtr != NULL) {
                e = &hugeAnimStructPtr->unk68->elems[idx];
                e->unk54 = 0.0f;
                e->unk5A = 1;
                e->unk5C = 0.0f;
                e->unk59 = 1;
                e->unk5B = 2;
                e->unk58 = 0;
                obj->state = 2;
            }
        }
    }
}

// .text:0x00091C40 size:0xC mapped:0x806D0CD4
void mapObject_loopAnim_stopped(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00091C08 size:0x38 mapped:0x806D0C9C
void mapObject_showB(UnkObjBC *obj) {
    mapObjectShowBSteps[obj->state](obj);
}

// .text:0x00091B80 size:0x88 mapped:0x806D0C14
void mapObject_showB_start(UnkObjBC *obj) {
    int idx;
    UnkRec28 *arr;
    UnkObjBC *o;
    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->state = 1;
}

// .text:0x00091B7C size:0x4 mapped:0x806D0C10
void mapObject_showB_idle(void) {
    return;
}

// .text:0x00091B70 size:0xC mapped:0x806D0C04
void mapObject_showB_idle2(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00091B38 size:0x38 mapped:0x806D0BCC
void mapObject_doNothing(UnkObjBC *obj) {
    mapObjectDoNothingSteps[obj->state](obj);
}

// .text:0x00091B2C size:0xC mapped:0x806D0BC0
void mapObject_doNothing_start(UnkObjBC *obj) {
    obj->state = 1;
}

// .text:0x00091B28 size:0x4 mapped:0x806D0BBC
void mapObject_doNothing_idle(void) {
    return;
}

// .text:0x00091B1C size:0xC mapped:0x806D0BB0
void mapObject_doNothing_idle2(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00091AE4 size:0x38 mapped:0x806D0B78
void mapObject_playGroundAnim(UnkObjBC *obj) {
    mapObjectPlayGroundAnimSteps[obj->state](obj);
}

// .text:0x000919CC size:0x118 mapped:0x806D0A60
void mapObject_playGroundAnim_start(UnkObjBC *obj) {
    int idx;
    int v;
    UnkElem90 *e;
    UnkObjBC *o;
    UnkRec28 *arr;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (mapObjectAnimsPtr != NULL) {
        v = mapObjectAnimsPtr->unkC[0];
        e = &hugeAnimStructPtr->unk68->elems[idx];
        e->unk4 = v;
        e->unkE = 0;
        e->unk5C = 0.0f;
        e->unk58 = 1;
        e->unk59 = (v != 0);
        e->unk5A = (v != 0);
        e->unk60 = 0.0f;
        e->unk54 = 1.0f;
        e->unk5A = 1;
        e->unk5C = 0.0f;
        e->unk59 = 1;
        e->unk5B = 3;
    }
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->state = 1;
}

// .text:0x000919C0 size:0xC mapped:0x806D0A54
void mapObject_playGroundAnim_idle(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x000919B4 size:0xC mapped:0x806D0A48
void mapObject_playGroundAnim_idle2(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x0009197C size:0x38 mapped:0x806D0A10
void mapObject_fadeInFixed(UnkObjBC *obj) {
    mapObjectFadeInFixedSteps[obj->state](obj);
}

// .text:0x000918F4 size:0x88 mapped:0x806D0988
void mapObject_fadeInFixed_start(UnkObjBC *obj) {
    int idx;
    UnkRec28 *arr;
    UnkObjBC *o;
    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[2];
    }
    obj->state = 1;
}

// .text:0x000918E8 size:0xC mapped:0x806D097C
void mapObject_fadeInFixed_idle(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x000918DC size:0xC mapped:0x806D0970
void mapObject_fadeInFixed_idle2(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x000918A4 size:0x38 mapped:0x806D0938
void mapObject_areaOpen(UnkObjBC *obj) {
    mapObjectAreaOpenSteps[obj->state](obj);
}

// .text:0x00091788 size:0x11C mapped:0x806D081C
void mapObject_areaOpen_start(UnkObjBC *obj) {
    UnkElem90 *e;
    int v;
    int idx;
    UnkObjBC *o;
    UnkRec28 *arr;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (mapObjectAnimsPtr != NULL) {
        e = &hugeAnimStructPtr->unk68->elems[idx];
        v = mapObjectAnimsPtr->unkC[obj->index];
        e->unk4 = v;
        e->unkE = 1;
        e->unk5C = 0.0f;
        e->unk58 = 1;
        e->unk59 = (v != 0);
        e->unk5A = (v != 0);
        e->unk60 = 0.0f;
        e->unk54 = 1.0f;
        e->unk5A = 1;
        e->unk5C = 0.0f;
        e->unk59 = 1;
        e->unk5B = 3;
    }
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->state = 1;
}

// .text:0x0009177C size:0xC mapped:0x806D0810
void mapObject_areaOpen_wait(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x000916F8 size:0x84 mapped:0x806D078C
void mapObject_areaOpen_waitAnim(UnkObjBC *obj) {
    UnkElem90 *e = &hugeAnimStructPtr->unk68->elems[obj->index];
    if (scanBoneAttachmentData(e->unk0) == 0.0f) {
        UnkObjBC *o = &challengeState->objs[obj->index];
        o->unkAB = 2;
        o->state = 0;
    }
}

// .text:0x000916C0 size:0x38 mapped:0x806D0754
void mapObject_warpAppear(UnkObjBC *obj) {
    mapObjectWarpAppearSteps[obj->state](obj);
}

// .text:0x00091518 size:0x1A8 mapped:0x806D05AC
void mapObject_warpAppear_start(UnkObjBC *obj) {
    int idx;
    int v;
    UnkElem90 *e;
    UnkObjBC *o;
    UnkRec28 *arr;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (idx == 0x19) {
        if (mapObjectAnimsPtr != NULL) {
            v = mapObjectAnimsPtr->unk44;
            e = &hugeAnimStructPtr->unk68->elems[idx];
            e->unk4 = v;
            e->unkE = 1;
            e->unk5C = 0.0f;
            e->unk58 = 1;
            e->unk59 = (v != 0);
            e->unk5A = (v != 0);
            e->unk60 = 0.0f;
            e->unk54 = 1.0f;
            e->unk5A = 1;
            e->unk5C = 0.0f;
            e->unk59 = 1;
            e->unk5B = 3;
        }
    } else {
        if (mapObjectAnimsPtr != NULL) {
            v = mapObjectAnimsPtr->unk48;
            e = &hugeAnimStructPtr->unk68->elems[idx];
            e->unk4 = v;
            e->unkE = 1;
            e->unk5C = 0.0f;
            e->unk58 = 1;
            e->unk59 = (v != 0);
            e->unk5A = (v != 0);
            e->unk60 = 0.0f;
            e->unk54 = 1.0f;
            e->unk5A = 1;
            e->unk5C = 0.0f;
            e->unk59 = 1;
            e->unk5B = 3;
        }
    }
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->state = 1;
}

// .text:0x0009150C size:0xC mapped:0x806D05A0
void mapObject_warpAppear_wait(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00091488 size:0x84 mapped:0x806D051C
void mapObject_warpAppear_waitAnim(UnkObjBC *obj) {
    UnkElem90 *e = &hugeAnimStructPtr->unk68->elems[obj->index];
    if (scanBoneAttachmentData(e->unk0) == 0.0f) {
        UnkObjBC *o = &challengeState->objs[obj->index];
        o->unkAB = 2;
        o->state = 0;
    }
}

// .text:0x00091450 size:0x38 mapped:0x806D04E4
void mapObject_warpUse(UnkObjBC *obj) {
    mapObjectWarpUseSteps[obj->state](obj);
}

// .text:0x000912A8 size:0x1A8 mapped:0x806D033C
void mapObject_warpUse_start(UnkObjBC *obj) {
    int idx;
    int v;
    UnkElem90 *e;
    UnkObjBC *o;
    UnkRec28 *arr;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (idx == 0x19) {
        if (mapObjectAnimsPtr != NULL) {
            v = mapObjectAnimsPtr->unk44;
            e = &hugeAnimStructPtr->unk68->elems[idx];
            e->unk4 = v;
            e->unkE = 3;
            e->unk5C = 0.0f;
            e->unk58 = 1;
            e->unk59 = (v != 0);
            e->unk5A = (v != 0);
            e->unk60 = 0.0f;
            e->unk54 = 1.0f;
            e->unk5A = 1;
            e->unk5C = 0.0f;
            e->unk59 = 1;
            e->unk5B = 3;
        }
    } else {
        if (mapObjectAnimsPtr != NULL) {
            v = mapObjectAnimsPtr->unk48;
            e = &hugeAnimStructPtr->unk68->elems[idx];
            e->unk4 = v;
            e->unkE = 3;
            e->unk5C = 0.0f;
            e->unk58 = 1;
            e->unk59 = (v != 0);
            e->unk5A = (v != 0);
            e->unk60 = 0.0f;
            e->unk54 = 1.0f;
            e->unk5A = 1;
            e->unk5C = 0.0f;
            e->unk59 = 1;
            e->unk5B = 3;
        }
    }
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->state = 1;
}

// .text:0x0009129C size:0xC mapped:0x806D0330
void mapObject_warpUse_wait(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00091218 size:0x84 mapped:0x806D02AC
void mapObject_warpUse_waitAnim(UnkObjBC *obj) {
    UnkElem90 *e = &hugeAnimStructPtr->unk68->elems[obj->index];
    if (scanBoneAttachmentData(e->unk0) == 0.0f) {
        UnkObjBC *o = &challengeState->objs[obj->index];
        o->unkAB = 2;
        o->state = 0;
    }
}

// .text:0x000911E0 size:0x38 mapped:0x806D0274
void mapObject_giveCoins(UnkObjBC *obj) {
    mapObjectGiveCoinsSteps[obj->state](obj);
}

// .text:0x00091058 size:0x188 mapped:0x806D00EC
void mapObject_giveCoins_start(UnkObjBC *obj) {
    int idx;
    int v;
    UnkElem90 *e;
    UnkObjBC *o;
    UnkRec28 *arr;
    f32 a;
    f32 b;
    Unk1A8248 *base = challengeState;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (mapObjectAnimsPtr != NULL) {
        v = mapObjectAnimsPtr->unk4C;
        e = &hugeAnimStructPtr->unk68->elems[idx];
        e->unk4 = v;
        e->unkE = 1;
        e->unk5C = 0.0f;
        e->unk58 = 1;
        e->unk59 = (v != 0);
        e->unk5A = (v != 0);
        e->unk60 = 0.0f;
        e->unk54 = 1.0f;
        e->unk5A = 1;
        e->unk5C = 0.0f;
        e->unk59 = 1;
        e->unk5B = 3;
    }
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->unkB5 = 1;
    obj->unk88 = 0.07f;
    obj->unk4 = 0.0f;
    obj->unk28 = 0.0f;
    obj->unk28 = 0.0f;
    playMenuSound(0x40);
    a = base->unk1610.x - base->unk16E8.x;
    b = base->unk1610.z - base->unk16E8.z;
    obj->unk2C = atan2(-a, -b);
    obj->state = 1;
}

// .text:0x00090EC4 size:0x194 mapped:0x806CFF58
void mapObject_giveCoins_hop(UnkObjBC *obj) {
    DrawingSceneStruct *item = currentDrawingItem;
    Mtx m;
    Vec v;

    mapObject_updateHop(obj, 0.0f);
    PSMTXRotRad(m, 'Y', obj->unk2C);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.02f;
    PSMTXMultVec(m, &v, &v);
    obj->unk0 -= v.x;
    obj->unk8 -= v.z;
    if (obj->unk4 >= 0.0f) {
        challenge_addStatCounter(lbl_2_data_38BC);
        if (challengeState->unk43BE < 999) {
            DrawingSceneStruct *d = insertSceneTask(mapEvent_countCoinsUp, 2);
            *((u8 *) d + 0x28) = 0;
            item->state = 0;
        } else {
            *(s16 *) (menuWork + 0x197740) = 1;
        }
        obj->state = 2;
    }
}

// .text:0x00090E98 size:0x2C mapped:0x806CFF2C
void mapObject_giveCoins_end(UnkObjBC *obj) {
    UnkObjBC *o = &challengeState->objs[obj->index];
    o->unkAB = 0;
    o->state = 0;
}

// .text:0x00090DE4 size:0xB4 mapped:0x806CFE78
void mapObject_updateHop(UnkObjBC *obj, f32 limit) {
    f32 v;
    if (obj->unkB5 != 0) {
        f32 s = sin(obj->unk88);
        v = 1.5f * -s;
        obj->unk88 += 0.07f;
        if (v >= limit) {
            obj->unk88 = 0.0f;
            v = 0.0f;
            obj->unkB5 = 0;
        }
        obj->unk4 = v;
    } else {
        obj->unk4 = 0.0f;
    }
}

// .text:0x00090DAC size:0x38 mapped:0x806CFE40
void mapObject_barrierBreak(UnkObjBC *obj) {
    mapObjectBarrierBreakSteps[obj->state](obj);
}

// .text:0x00090CD0 size:0xDC mapped:0x806CFD64
void mapObject_barrierBreak_start(UnkObjBC *obj) {
    UnkElem90 *e;
    int v;
    int idx;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (mapObjectAnimsPtr != NULL) {
        e = &hugeAnimStructPtr->unk68->elems[idx];
        v = mapObjectAnimsPtr->unkC[obj->index];
        e->unk4 = v;
        e->unkE = 0;
        e->unk5C = 0.0f;
        e->unk58 = 1;
        e->unk59 = (v != 0);
        e->unk5A = (v != 0);
        e->unk60 = 0.0f;
        e->unk54 = 1.0f;
        e->unk5A = 1;
        e->unk5C = 0.0f;
        e->unk59 = 1;
        e->unk5B = 3;
    }
    obj->unk9C = 0x1C;
    obj->state = 1;
}

// .text:0x00090C4C size:0x84 mapped:0x806CFCE0
void mapObject_barrierBreak_fade(UnkObjBC *obj) {
    int idx;
    UnkObjBC *o;
    UnkRec28 *arr;

    if (obj->unk9C-- != 0) {
        return;
    }
    obj->unk8C = 0.06f;
    obj->unkA0 = 0;
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[3];
    }
    obj->state = 2;
}

// .text:0x00090C14 size:0x38 mapped:0x806CFCA8
void mapObject_barrierBreak_end(UnkObjBC *obj) {
    if (obj->unkA0 == 1) {
        UnkObjBC *o = &challengeState->objs[obj->index];
        o->unkAB = 0;
        o->state = 0;
    }
}

// .text:0x00090C08 size:0xC mapped:0x806CFC9C
void mapObject_barrierBreak_done(UnkObjBC *obj) {
    obj->state = 3;
}

// .text:0x00090BD0 size:0x38 mapped:0x806CFC64
void mapObject_markerAppear(UnkObjBC *obj) {
    mapObjectMarkerAppearSteps[obj->state](obj);
}

// .text:0x00090ABC size:0x114 mapped:0x806CFB50
void mapObject_markerAppear_start(UnkObjBC *obj) {
    int idx;
    int v;
    UnkElem90 *e;
    UnkObjBC *o;
    UnkRec28 *arr;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (mapObjectAnimsPtr != NULL) {
        v = mapObjectAnimsPtr->unk34;
        e = &hugeAnimStructPtr->unk68->elems[idx];
        e->unk4 = v;
        e->unkE = 1;
        e->unk5C = 0.0f;
        e->unk58 = 1;
        e->unk59 = (v != 0);
        e->unk5A = (v != 0);
        e->unk60 = 0.0f;
        e->unk54 = 1.0f;
        e->unk5A = 1;
        e->unk5C = 0.0f;
        e->unk59 = 1;
        e->unk5B = 3;
    }
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[0];
    }
    obj->state = 1;
}

// .text:0x00090AB0 size:0xC mapped:0x806CFB44
void mapObject_markerAppear_wait(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00090A2C size:0x84 mapped:0x806CFAC0
void mapObject_markerAppear_waitAnim(UnkObjBC *obj) {
    UnkElem90 *e = &hugeAnimStructPtr->unk68->elems[obj->index];
    if (scanBoneAttachmentData(e->unk0) == 0.0f) {
        UnkObjBC *o = &challengeState->objs[obj->index];
        o->unkAB = 2;
        o->state = 0;
    }
}

// .text:0x000909F4 size:0x38 mapped:0x806CFA88
void mapObject_fadeIn(UnkObjBC *obj) {
    mapObjectFadeInSteps[obj->state](obj);
}

// .text:0x0009094C size:0xA8 mapped:0x806CF9E0
void mapObject_fadeIn_start(UnkObjBC *obj) {
    int idx;
    UnkObjBC *o;
    UnkRec28 *arr;

    fn_2_8AC84(obj->index, 0);
    obj->unk8C = 0.08f;
    obj->unkA0 = 0;
    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[4];
    }
    obj->state = 1;
}

// .text:0x00090940 size:0xC mapped:0x806CF9D4
void mapObject_fadeIn_idle(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x00090934 size:0xC mapped:0x806CF9C8
void mapObject_fadeIn_idle2(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x000908FC size:0x38 mapped:0x806CF990
void mapObject_fadeOut(UnkObjBC *obj) {
    mapObjectFadeOutSteps[obj->state](obj);
}

// .text:0x00090888 size:0x74 mapped:0x806CF91C
void mapObject_fadeOut_start(UnkObjBC *obj) {
    int idx;
    UnkObjBC *o;
    UnkRec28 *arr;

    obj->unk8C = 0.8f;
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[5];
    }
    obj->unkA0 = 0;
    obj->state = 1;
}

// .text:0x00090838 size:0x50 mapped:0x806CF8CC
void mapObject_fadeOut_hide(UnkObjBC *obj) {
    if (obj->unkA0 == 1) {
        fn_2_8AC84(obj->index, 0);
        obj->unkA0 = 2;
    }
    obj->state = 2;
}

// .text:0x0009082C size:0xC mapped:0x806CF8C0
void mapObject_fadeOut_done(UnkObjBC *obj) {
    obj->state = 2;
}

// .text:0x000907F4 size:0x38 mapped:0x806CF888
void mapObject_playAnimAndFadeOut(UnkObjBC *obj) {
    mapObjectPlayAnimAndFadeOutSteps[obj->state](obj);
}

// .text:0x00090718 size:0xDC mapped:0x806CF7AC
void mapObject_playAnimAndFadeOut_start(UnkObjBC *obj) {
    int idx;
    int v;
    UnkElem90 *e;

    fn_2_8AC84(obj->index, 1);
    idx = obj->index;
    if (mapObjectAnimsPtr != NULL) {
        v = mapObjectAnimsPtr->unk3C;
        e = &hugeAnimStructPtr->unk68->elems[idx];
        e->unk4 = v;
        e->unkE = 2;
        e->unk5C = 0.0f;
        e->unk58 = 1;
        e->unk59 = (v != 0);
        e->unk5A = (v != 0);
        e->unk60 = 0.0f;
        e->unk54 = 1.0f;
        e->unk5A = 1;
        e->unk5C = 0.0f;
        e->unk59 = 1;
        e->unk5B = 3;
    }
    obj->unk9C = 0x50;
    obj->unkA0 = 0;
    obj->state = 1;
}

// .text:0x00090698 size:0x80 mapped:0x806CF72C
void mapObject_playAnimAndFadeOut_fade(UnkObjBC *obj) {
    int idx;
    UnkObjBC *o;
    UnkRec28 *arr;

    if (obj->unk9C-- != 0) {
        return;
    }
    obj->unk8C = 0.02f;
    idx = obj->index;
    o = &challengeState->objs[idx];
    arr = hugeAnimStructPtr->unk2D94;
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[5];
    }
    obj->state = 2;
}

// .text:0x00090628 size:0x70 mapped:0x806CF6BC
void mapObject_playAnimAndFadeOut_end(UnkObjBC *obj) {
    if (obj->unkA0 == 1) {
        UnkObjBC *o;
        fn_2_8AC84(obj->index, 0);
        obj->unkA0 = 2;
        o = &challengeState->objs[obj->index];
        o->unkAB = 0;
        o->state = 0;
    }
}

// .text:0x0009061C size:0xC mapped:0x806CF6B0
void mapObject_playAnimAndFadeOut_done(UnkObjBC *obj) {
    obj->state = 3;
}

// .text:0x00090538 size:0xE4 mapped:0x806CF5CC
void mapObjects_init(void) {
    UnkObjBC *o;
    int i = 0;
    do {
        o = &challengeState->objs[i];
        memset(o, 0, sizeof(UnkObjBC));
        o->index = i;
        o->unk7C = i;
        o->unk84 = 0.0f;
        o->unk38 = 0.0f;
        o->unk3C = 0.0f;
        o->unkAA = 0;
        o->unk92 = i;
        i++;
        o->unk94 = -1;
        o->unkA8 = 0;
        o->unkAB = 0;
        o->state = 0;
        o->unkAE = -1;
        o->unkAC = 0;
        o->unkAD = 0;
        o->unk80 = 0.0f;
        o->unkA6 = 0;
        o->unkB2 = 0xFF;
        o->unkB4 = 0;
    } while (i < 29);
}

// .text:0x000904A8 size:0x90 mapped:0x806CF53C
void mapObjects_reset(void) {
    UnkObjBC *o;
    int i;
    for (i = 0; i < 29; i++) {
        o = &challengeState->objs[i];
        o->index = i;
        o->unk7C = i;
        o->unk84 = 0.0f;
        o->unk38 = 0.0f;
        o->unk3C = 0.0f;
        o->unkAA = 0;
        o->unk92 = i;
        o->unk94 = -1;
        o->unkA8 = 0;
        o->unkAB = 0;
        o->state = 0;
        o->unkAE = -1;
        o->unkAC = 0;
        o->unkAD = 0;
        o->unk80 = 0.0f;
        o->unkA6 = 0;
        o->unkB2 = 0xFF;
        o->unkB4 = 0;
    }
}

// .text:0x00090428 size:0x80 mapped:0x806CF4BC
void mapObject_placeOnMap(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    memcpy(o, &challengeMapObjectPlacements[idx], 0xC);
    o->unk30 = 0.0f;
    o->unk28 = challengeMapObjectPlacements[idx].unkC;
}

// .text:0x000903A8 size:0x80 mapped:0x806CF43C
void mapObject_placeCup(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    memcpy(o, &lbl_2_data_369C[idx], 0xC);
    o->unk30 = 0.0f;
    o->unk28 = lbl_2_data_369C[idx].unkC;
}

// .text:0x0009033C size:0x6C mapped:0x806CF3D0
void mapObject_placeAt(int idx, void *src, f32 f) {
    UnkObjBC *o = &challengeState->objs[idx];
    memcpy(o, src, 0xC);
    o->unk28 = f;
    o->unk30 = 0.0f;
    o->unk28 = f;
}

// .text:0x0009007C size:0x2C0 mapped:0x806CF110
void mapObject_debugUpdate(void) {
    int idx = *(s16 *) &menuWork[0x190000 + 0x72BE];
    mapObject_debugMoveWithStick(idx);
    mapObject_applySpeed(idx);
}

// .text:0x0008FE9C size:0x1E0 mapped:0x806CEF30
void mapObject_debugMoveWithStick(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    Vec pos;
    Vec diff;

    memcpy(&pos, o, sizeof(Vec));
    PSVECSubtract(&pos, &mapObjectDebugPrevPos, &diff);
    diff.x *= -1.0f;
    diff.z *= -1.0f;
    pos.x += g_PadInput[(s8)menuWork[0x190000 + MENU_WORK_ACTIVE_PORT]].stickX / 768.0f;
    pos.z += g_PadInput[(s8)menuWork[0x190000 + MENU_WORK_ACTIVE_PORT]].stickY / 768.0f;
    if (diff.x != 0.0f || diff.z != 0.0f) {
        mapObjectDebugHeading = atan2Safe(diff.z, diff.x);
    }
    if (g_PadInput[(s8)menuWork[0x190000 + MENU_WORK_ACTIVE_PORT]].rep & PAD_TRIGGER_L) {
        pos.y -= 0.05f;
    } else if (g_PadInput[(s8)menuWork[0x190000 + MENU_WORK_ACTIVE_PORT]].rep & PAD_TRIGGER_R) {
        pos.y += 0.05f;
    }
    memcpy(&mapObjectDebugPrevPos, o, 0xC);
    o->unk0 = pos.x;
    o->unk4 = pos.y;
    o->unk8 = pos.z;
    o->unk44 = mapObjectDebugHeading;
}

// .text:0x0008FDB0 size:0xEC mapped:0x806CEE44
void mapObject_applySpeed(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    if (!(o->unk30 <= 0.0f)) {
        Mtx m;
        Vec v;
        PSMTXRotRad(m, 'Y', o->unk44);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -o->unk30;
        PSMTXMultVec(m, &v, &v);
        o->unk18 = v.x;
        o->unk1C = v.z;
        o->unk0 += o->unk18;
        o->unk8 += o->unk1C;
    }
    o->unkC = o->unk0;
    o->unk14 = o->unk8;
    if (0.0f == o->unk30) {
        o->unk20 = 0.0f;
        o->unk24 = 0.0f;
    }
}

// .text:0x0008FD14 size:0x9C mapped:0x806CEDA8
void mapObjects_updateModels(void) {
    UnkRec28 *entry;
    UnkObjBC *obj;
    s32 i;

    for (i = 0; i < hugeAnimStructPtr->unk3078; i++) {
        if (hugeAnimStructPtr->unk2D94 != NULL) {
            entry = &hugeAnimStructPtr->unk2D94[i];
            obj = &challengeState->objs[i];
            memcpy(entry->unk4, obj, sizeof(Vec));
            entry->unk14 = obj->unk28;
            entry->unk26 = obj->unkAA;
        }
    }
}

// .text:0x0008FC88 size:0x8C mapped:0x806CED1C
void mapObject_setGroundAnim(int idx) {
    int v;
    UnkElem90 *e;

    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unkC[0];
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = 0;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008FBF8 size:0x90 mapped:0x806CEC8C
void mapObject_setBarrierAnim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    e = &hugeAnimStructPtr->unk68->elems[idx];
    v = mapObjectAnimsPtr->unkC[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008FB68 size:0x90 mapped:0x806CEBFC
void mapObject_setAreaAnim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    e = &hugeAnimStructPtr->unk68->elems[idx];
    v = mapObjectAnimsPtr->unkC[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008FAE0 size:0x88 mapped:0x806CEB74
void mapObject_setMarkerAnim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk34;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008FA58 size:0x88 mapped:0x806CEAEC
void mapObject_setObject22Anim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk38;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008F9D0 size:0x88 mapped:0x806CEA64
void mapObject_setObject24Anim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk3C;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008F948 size:0x88 mapped:0x806CE9DC
void mapObject_setObject27Anim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk40;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008F8C0 size:0x88 mapped:0x806CE954
void mapObject_setWarpAAnim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk44;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008F838 size:0x88 mapped:0x806CE8CC
void mapObject_setWarpBAnim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk48;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008F7B0 size:0x88 mapped:0x806CE844
void mapObject_setCoinsAnim(int idx, s16 arg1) {
    int v;
    UnkElem90 *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    v = mapObjectAnimsPtr->unk4C;
    e = &hugeAnimStructPtr->unk68->elems[idx];
    e->unk4 = v;
    e->unkE = arg1;
    e->unk5C = 0.0f;
    e->unk58 = 1;
    e->unk59 = (v != 0);
    e->unk5A = (v != 0);
    e->unk60 = 0.0f;
    e->unk54 = 1.0f;
    e->unk5A = 1;
    e->unk5C = 0.0f;
    e->unk59 = 1;
    e->unk5B = 3;
}

// .text:0x0008F774 size:0x3C mapped:0x806CE808
void mapObject_getAnimTime(int idx) {
    UnkElem90 *e = &hugeAnimStructPtr->unk68->elems[idx];
    scanBoneAttachmentData(e->unk0);
}

// .text:0x0008F758 size:0x1C mapped:0x806CE7EC
void mapObject_setAnimStop(int idx, u8 val) {
    ((u8 *)challengeState)[idx * 0xBC + 0x2288] = val;
}

// .text:0x0008F73C size:0x1C mapped:0x806CE7D0
void fn_2_8F73C(int idx, u8 val) {
    ((u8 *)challengeState)[idx * 0xBC + 0x2294] = val;
}

// .text:0x0008F720 size:0x1C mapped:0x806CE7B4
int fn_2_8F720(int idx) {
    return ((u8 *) challengeState)[idx * 0xBC + 0x2294];
}

static inline UnkRec28 *getShadows(void) {
    return hugeAnimStructPtr->unk2D94;
}

// .text:0x0008F6D0 size:0x50 mapped:0x806CE764
void mapObject_setDrawFn(s32 idx, s32 entryIdx) {
    UnkObjBC *o = &challengeState->objs[idx];
    UnkRec28 *arr = getShadows();
    if (arr != NULL) {
        o->unkA6 = 0;
        arr[idx].unk0 = (void *) mapObjectDrawFns[entryIdx];
    }
}

// .text:0x0008F688 size:0x48 mapped:0x806CE71C
void mapObject_drawOpaque(void) {
    GXColor c = *(GXColor *) &inputParams[0x28];
    c.a = 0xFF;
    adjustLightingParams(0, c);
}

// .text:0x0008F640 size:0x48 mapped:0x806CE6D4
void mapObject_drawBlended(void) {
    GXColor c = *(GXColor *) &inputParams[0x28];
    c.a = 0xFF;
    adjustLightingParams(1, c);
}

// .text:0x0008F528 size:0x118 mapped:0x806CE5BC
void mapObject_drawFadeInFixed(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    GXColor color = *(GXColor *) &inputParams[0x28];
    int v;
    switch (o->unkA6) {
    case 0:
        o->unk84 = 0.0f;
        o->unkA6 = 1;
    case 1:
        o->unk84 += 0.02;
        v = (int) (256.0f * o->unk84);
        if (v < 0xFF) {
            color.a = 1;
            color.a = v;
            adjustLightingParams(1, color);
        } else {
            color.a = 0xFF;
            adjustLightingParams(0, color);
            o->unkA6 = 2;
        }
        break;
    case 2:
        o->unk84 = 0.0f;
        break;
    }
}

// .text:0x0008F3D4 size:0x154 mapped:0x806CE468
void mapObject_drawFadeOut(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    GXColor color = *(GXColor *) &inputParams[0x28];
    int v;
    switch (o->unkA6) {
    case 0:
        o->unk84 = 1.0f;
        o->unkA6 = 1;
        color.a = 0xFF;
        adjustLightingParams(1, color);
    case 1:
        o->unkA6 = 2;
    case 2:
        o->unk84 = o->unk84 - o->unk8C;
        v = (int) (255.0f * o->unk84);
        if (v > 1) {
            color.a = v;
            adjustLightingParams(1, color);
        } else {
            color.a = 0;
            adjustLightingParams(1, color);
            o->unkA6 = 3;
        }
        break;
    case 3:
        color.a = 0;
        adjustLightingParams(1, color);
        o->unkA0 = 1;
        o->unk84 = 0.0f;
        break;
    }
}

// .text:0x0008F27C size:0x158 mapped:0x806CE310
void mapObject_drawFadeIn(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    GXColor color = *(GXColor *) &inputParams[0x28];
    int v;
    switch (o->unkA6) {
    case 0:
        fn_2_8AC84(o->index, 1);
        o->unk84 = 0.0f;
        v = (int) (256.0f * o->unk84);
        color.a = v;
        adjustLightingParams(1, color);
        o->unkA6 = 1;
        break;
    case 1:
        o->unk84 = o->unk84 + o->unk8C;
        v = (int) (256.0f * o->unk84);
        if (v < 0xFF) {
            color.a = 1;
            color.a = v;
            adjustLightingParams(1, color);
        } else {
            color.a = 0xFF;
            adjustLightingParams(0, color);
            o->unkA6 = 2;
        }
        break;
    case 2:
        o->unk84 = 0.0f;
        break;
    }
}

// .text:0x0008F0F4 size:0x188 mapped:0x806CE188
void mapObject_drawFadeOutAndWait(int idx) {
    UnkObjBC *o = &challengeState->objs[idx];
    GXColor color = *(GXColor *) &inputParams[0x28];
    int v;
    switch (o->unkA6) {
    case 0:
        o->unk84 = 1.0f;
        o->unkA6 = 1;
        color.a = 0xFF;
        adjustLightingParams(1, color);
    case 1:
        o->unk84 = o->unk84 - o->unk8C;
        v = (int) (255.0f * o->unk84);
        if (v > 1) {
            color.a = v;
            adjustLightingParams(1, color);
        } else {
            color.a = 0;
            adjustLightingParams(1, color);
            o->unkA6 = 2;
        }
        break;
    case 2:
        color.a = 0;
        adjustLightingParams(1, color);
        o->unkA0 = 1;
        o->unk84 = 0.0f;
        o->unkA6 = 3;
        break;
    case 3:
        if (o->unkA0 == 2) {
            color.a = 0xFF;
            adjustLightingParams(0, color);
            o->unkA6 = 4;
        }
        break;
    }
}

Text92394Fn mapObjectHideSteps[2] = {
    mapObject_hide_start, mapObject_hide_idle,
};

Text92394Fn mapObjectShowSteps[3] = {
    mapObject_show_start, mapObject_show_idle, mapObject_show_idle2,
};

Text92394Fn mapObjectLoopAnimSteps[3] = {
    (Text92394Fn)mapObject_loopAnim_start, (Text92394Fn)mapObject_loopAnim_checkStop, (Text92394Fn)mapObject_loopAnim_stopped,
};

UnkObjBCFn mapObjectShowBSteps[3] = {
    mapObject_showB_start, (UnkObjBCFn)mapObject_showB_idle, mapObject_showB_idle2,
};

UnkObjBCFn mapObjectDoNothingSteps[3] = {
    mapObject_doNothing_start, (UnkObjBCFn)mapObject_doNothing_idle, mapObject_doNothing_idle2,
};

UnkObjBCFn mapObjectPlayGroundAnimSteps[3] = {
    mapObject_playGroundAnim_start, mapObject_playGroundAnim_idle, mapObject_playGroundAnim_idle2,
};

UnkObjBCFn mapObjectFadeInFixedSteps[3] = {
    mapObject_fadeInFixed_start, mapObject_fadeInFixed_idle, mapObject_fadeInFixed_idle2,
};

UnkObjBCFn mapObjectAreaOpenSteps[3] = {
    mapObject_areaOpen_start, mapObject_areaOpen_wait, mapObject_areaOpen_waitAnim,
};

UnkObjBCFn mapObjectWarpAppearSteps[3] = {
    mapObject_warpAppear_start, mapObject_warpAppear_wait, mapObject_warpAppear_waitAnim,
};

UnkObjBCFn mapObjectWarpUseSteps[3] = {
    mapObject_warpUse_start, mapObject_warpUse_wait, mapObject_warpUse_waitAnim,
};

UnkObjBCFn mapObjectGiveCoinsSteps[3] = {
    mapObject_giveCoins_start, mapObject_giveCoins_hop, mapObject_giveCoins_end,
};

UnkObjBCFn mapObjectBarrierBreakSteps[4] = {
    mapObject_barrierBreak_start, mapObject_barrierBreak_fade, mapObject_barrierBreak_end, mapObject_barrierBreak_done,
};

UnkObjBCFn mapObjectMarkerAppearSteps[3] = {
    mapObject_markerAppear_start, mapObject_markerAppear_wait, mapObject_markerAppear_waitAnim,
};

UnkObjBCFn mapObjectFadeInSteps[3] = {
    mapObject_fadeIn_start, mapObject_fadeIn_idle, mapObject_fadeIn_idle2,
};

UnkObjBCFn mapObjectFadeOutSteps[3] = {
    mapObject_fadeOut_start, mapObject_fadeOut_hide, mapObject_fadeOut_done,
};

UnkObjBCFn mapObjectPlayAnimAndFadeOutSteps[4] = {
    mapObject_playAnimAndFadeOut_start, mapObject_playAnimAndFadeOut_fade, mapObject_playAnimAndFadeOut_end, mapObject_playAnimAndFadeOut_done,
};

Text92394Fn mapObjectStateFns[16] = {
    mapObject_hide, mapObject_show, mapObject_loopAnim, (Text92394Fn)mapObject_showB, (Text92394Fn)mapObject_doNothing, (Text92394Fn)mapObject_playGroundAnim, (Text92394Fn)mapObject_fadeInFixed, (Text92394Fn)mapObject_areaOpen, (Text92394Fn)mapObject_warpAppear, (Text92394Fn)mapObject_warpUse, (Text92394Fn)mapObject_giveCoins, (Text92394Fn)mapObject_barrierBreak, (Text92394Fn)mapObject_markerAppear, (Text92394Fn)mapObject_fadeIn, (Text92394Fn)mapObject_fadeOut, (Text92394Fn)mapObject_playAnimAndFadeOut,
};

Vec mapObjectDebugPrevPos = { 0.0f, 0.0f, 0.0f };

u32 mapObjectDrawFns[6] = {
    (u32)mapObject_drawOpaque, (u32)mapObject_drawBlended, (u32)mapObject_drawFadeInFixed, (u32)mapObject_drawFadeOut, (u32)mapObject_drawFadeIn, (u32)mapObject_drawFadeOutAndWait,
};
