#include "menus/challenge/challenge_map_objects.h"
#include "menus/system/menu_work_buffer.h"
#define REP_HEADER_DATA_FN getRepHeaderData_rep_1028
#include "header_rep_data.h"
#include "Dolphin/GX/GXTypes.h"
#include "C3/light/light.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "main/system/scene_task_list.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "stl/math.h"
#include "main/system/controller.h"
#include "HugeAnimStruct.h"
#include "main/model/actor_object.h"
#include "main/model/stadium_lights.h"
#include "menus/system/menu_actor.h"
#include "menus/challenge/challenge_save_select_ui.h"
#include "menus/challenge/challenge_common.h"
#include "menus/challenge/challenge_map_object_states.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/challenge/challenge_work.h"
#include "main/sound/menu_sound.h"
#include "menus/challenge/challenge_map_events.h"
#include "menus/challenge/challenge_map_models.h"

// drawStep in the draw functions below. Each function has its own steps.
typedef enum MapObjectFadeInFixedStep {
    FADE_IN_FIXED_START,
    FADE_IN_FIXED_FADING,
    FADE_IN_FIXED_DONE,
} MapObjectFadeInFixedStep;

typedef enum MapObjectFadeOutDrawStep {
    FADE_OUT_DRAW_START,
    FADE_OUT_DRAW_BEGIN_FADE, // START falls through into this step
    FADE_OUT_DRAW_FADING,
    FADE_OUT_DRAW_DONE,
} MapObjectFadeOutDrawStep;

typedef enum MapObjectFadeInDrawStep {
    FADE_IN_DRAW_START,
    FADE_IN_DRAW_FADING,
    FADE_IN_DRAW_DONE,
} MapObjectFadeInDrawStep;

typedef enum MapObjectFadeOutWaitDrawStep {
    FADE_OUT_WAIT_START,
    FADE_OUT_WAIT_FADING,
    FADE_OUT_WAIT_FADE_FINISHED,
    FADE_OUT_WAIT_HIDDEN,
    FADE_OUT_WAIT_DONE,
} MapObjectFadeOutWaitDrawStep;

extern MapObjectFn mapObjectPlayAnimAndFadeOutSteps[];
extern MapObjectFn mapObjectFadeOutSteps[];
extern MapObjectFn mapObjectFadeInSteps[];
extern MapObjectFn mapObjectMarkerAppearSteps[];
extern MapObjectFn mapObjectBarrierBreakSteps[];
extern MapObjectFn mapObjectGiveCoinsSteps[];
extern MapObjectFn mapObjectWarpUseSteps[];
extern MapObjectFn mapObjectWarpAppearSteps[];
extern MapObjectFn mapObjectAreaOpenSteps[];
extern MapObjectFn mapObjectFadeInFixedSteps[];
extern MapObjectFn mapObjectPlayGroundAnimSteps[];
extern MapObjectFn mapObjectDoNothingSteps[];
extern MapObjectFn mapObjectShowBSteps[];
extern Vec mapObjectDebugPrevPos;
extern MapObjectDrawFn mapObjectDrawFns[];


// Three accessors only match through this cast.
#define MAP ((ChallengeState *)(u8 *)challengeState)
#define ACTOR_ENTRIES (*(MenuActorEntry **)&hugeAnimStructPtr->actorEntries)

f32 mapObjectDebugHeading;


static inline void setState(int idx, u8 state) {
    MapObject *obj = &challengeState->mapObjects[idx];
    obj->state = state;
    obj->step = 0;
}

// Starts an animation from its first frame, looping it.
static inline void startAnim(ActorObjectEntry *e, ANIMBank *anim, s16 sequence) {
    e->anim = anim;
    e->seqNum = sequence;
    e->frame = 0.0f;
    e->animPending = 1;
    e->framePending = (anim != NULL);
    e->speedPending = (anim != NULL);
    e->blendTime = 0.0f;
    e->speed = 1.0f;
    e->speedPending = 1;
    e->frame = 0.0f;
    e->framePending = 1;
    e->loopAnim = 3;
}

// Freezes the animation on its first frame.
static inline void stopAnim(int idx) {
    ActorObjectEntry *e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    e->speed = 0.0f;
    e->speedPending = 1;
    e->frame = 0.0f;
    e->framePending = 1;
    e->loopAnim = 2;
    e->animPending = 0;
}

// .text:0x00091D74 size:0x620 mapped:0x806D0E08
void mapObject_loopAnim_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    if (obj->index >= MAP_OBJECT_AREA_FIRST && obj->index <= MAP_OBJECT_AREA_LAST) {
        mapObject_setAreaAnim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_BARRIER) {
        mapObject_setBarrierAnim(obj->index, 0);
    } else if (obj->index >= MAP_OBJECT_MARKER_FIRST && obj->index <= MAP_OBJECT_MARKER_LAST) {
        mapObject_setMarkerAnim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_22) {
        mapObject_setObject22Anim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_24) {
        mapObject_setObject24Anim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_27) {
        mapObject_setObject27Anim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_WARP_A) {
        mapObject_setWarpAAnim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_WARP_B) {
        mapObject_setWarpBAnim(obj->index, 0);
    } else if (obj->index == MAP_OBJECT_COINS) {
        mapObject_setCoinsAnim(obj->index, 0);
    }
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x00091C4C size:0x128 mapped:0x806D0CE0
void mapObject_loopAnim_checkStop(MapObject *obj) {
    int idx = obj->index;
    ActorObjectEntry *e;

    if (obj->stopAnim == MAP_OBJECT_ANIM_STOP_NOW) {
        if (mapObjectAnimsPtr != NULL) {
            stopAnim(idx);
            obj->step = 2;
        }
    } else if (obj->stopAnim == MAP_OBJECT_ANIM_STOP_AT_START) {
        e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
        if (ACTGetAnimTimeLeft(e->actor) == 0.0f) {
            if (mapObjectAnimsPtr != NULL) {
                stopAnim(idx);
                obj->step = 2;
            }
        }
    }
}

// .text:0x00091C40 size:0xC mapped:0x806D0CD4
void mapObject_loopAnim_stopped(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00091C08 size:0x38 mapped:0x806D0C9C
void mapObject_showB(MapObject *obj) {
    mapObjectShowBSteps[obj->step](obj);
}

// .text:0x00091B80 size:0x88 mapped:0x806D0C14
void mapObject_showB_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x00091B7C size:0x4 mapped:0x806D0C10
void mapObject_showB_idle(MapObject *obj) {
    return;
}

// .text:0x00091B70 size:0xC mapped:0x806D0C04
void mapObject_showB_idle2(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00091B38 size:0x38 mapped:0x806D0BCC
void mapObject_doNothing(MapObject *obj) {
    mapObjectDoNothingSteps[obj->step](obj);
}

// .text:0x00091B2C size:0xC mapped:0x806D0BC0
void mapObject_doNothing_start(MapObject *obj) {
    obj->step = 1;
}

// .text:0x00091B28 size:0x4 mapped:0x806D0BBC
void mapObject_doNothing_idle(MapObject *obj) {
    return;
}

// .text:0x00091B1C size:0xC mapped:0x806D0BB0
void mapObject_doNothing_idle2(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00091AE4 size:0x38 mapped:0x806D0B78
void mapObject_playGroundAnim(MapObject *obj) {
    mapObjectPlayGroundAnimSteps[obj->step](obj);
}

// .text:0x000919CC size:0x118 mapped:0x806D0A60
void mapObject_playGroundAnim_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setGroundAnim(obj->index);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x000919C0 size:0xC mapped:0x806D0A54
void mapObject_playGroundAnim_idle(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000919B4 size:0xC mapped:0x806D0A48
void mapObject_playGroundAnim_idle2(MapObject *obj) {
    obj->step = 2;
}

// .text:0x0009197C size:0x38 mapped:0x806D0A10
void mapObject_fadeInFixed(MapObject *obj) {
    mapObjectFadeInFixedSteps[obj->step](obj);
}

// .text:0x000918F4 size:0x88 mapped:0x806D0988
void mapObject_fadeInFixed_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_FADE_IN_FIXED);
    obj->step = 1;
}

// .text:0x000918E8 size:0xC mapped:0x806D097C
void mapObject_fadeInFixed_idle(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000918DC size:0xC mapped:0x806D0970
void mapObject_fadeInFixed_idle2(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000918A4 size:0x38 mapped:0x806D0938
void mapObject_areaOpen(MapObject *obj) {
    mapObjectAreaOpenSteps[obj->step](obj);
}

// .text:0x00091788 size:0x11C mapped:0x806D081C
void mapObject_areaOpen_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setAreaAnim(obj->index, 1);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x0009177C size:0xC mapped:0x806D0810
void mapObject_areaOpen_wait(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000916F8 size:0x84 mapped:0x806D078C
void mapObject_areaOpen_waitAnim(MapObject *obj) {
    ActorObjectEntry *e = &hugeAnimStructPtr->actorTables[2]->entries[obj->index];
    if (ACTGetAnimTimeLeft(e->actor) == 0.0f) {
        setState(obj->index, MAP_OBJECT_STATE_LOOP_ANIM);
    }
}

// .text:0x000916C0 size:0x38 mapped:0x806D0754
void mapObject_warpAppear(MapObject *obj) {
    mapObjectWarpAppearSteps[obj->step](obj);
}

// .text:0x00091518 size:0x1A8 mapped:0x806D05AC
void mapObject_warpAppear_start(MapObject *obj) {
    int idx;

    mapObject_setVisible(obj->index, 1);
    idx = obj->index;
    if (idx == MAP_OBJECT_WARP_A) {
        mapObject_setWarpAAnim(obj->index, 1);
    } else {
        mapObject_setWarpBAnim(obj->index, 1);
    }
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x0009150C size:0xC mapped:0x806D05A0
void mapObject_warpAppear_wait(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00091488 size:0x84 mapped:0x806D051C
void mapObject_warpAppear_waitAnim(MapObject *obj) {
    ActorObjectEntry *e = &hugeAnimStructPtr->actorTables[2]->entries[obj->index];
    if (ACTGetAnimTimeLeft(e->actor) == 0.0f) {
        setState(obj->index, MAP_OBJECT_STATE_LOOP_ANIM);
    }
}

// .text:0x00091450 size:0x38 mapped:0x806D04E4
void mapObject_warpUse(MapObject *obj) {
    mapObjectWarpUseSteps[obj->step](obj);
}

// .text:0x000912A8 size:0x1A8 mapped:0x806D033C
void mapObject_warpUse_start(MapObject *obj) {
    int idx;

    mapObject_setVisible(obj->index, 1);
    idx = obj->index;
    if (idx == MAP_OBJECT_WARP_A) {
        mapObject_setWarpAAnim(obj->index, 3);
    } else {
        mapObject_setWarpBAnim(obj->index, 3);
    }
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x0009129C size:0xC mapped:0x806D0330
void mapObject_warpUse_wait(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00091218 size:0x84 mapped:0x806D02AC
void mapObject_warpUse_waitAnim(MapObject *obj) {
    ActorObjectEntry *e = &hugeAnimStructPtr->actorTables[2]->entries[obj->index];
    if (ACTGetAnimTimeLeft(e->actor) == 0.0f) {
        setState(obj->index, MAP_OBJECT_STATE_LOOP_ANIM);
    }
}

// .text:0x000911E0 size:0x38 mapped:0x806D0274
void mapObject_giveCoins(MapObject *obj) {
    mapObjectGiveCoinsSteps[obj->step](obj);
}

// .text:0x00091058 size:0x188 mapped:0x806D00EC
void mapObject_giveCoins_start(MapObject *obj) {
    f32 a;
    f32 b;
    ChallengeState *base = challengeState;

    mapObject_setVisible(obj->index, 1);
    mapObject_setCoinsAnim(obj->index, 1);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->isHopping = TRUE;
    obj->hopPhase = 0.07f;
    obj->pos.y = 0.0f;
    obj->rotationY = 0.0f;
    obj->rotationY = 0.0f;
    playChallengeSound(CHALLENGE_SOUND_COINS_GIVEN);
    a = base->mapActors[MAP_ACTOR_PLAYER].pos.x - base->mapActors[MAP_ACTOR_BOWSER_JR].pos.x;
    b = base->mapActors[MAP_ACTOR_PLAYER].pos.z - base->mapActors[MAP_ACTOR_BOWSER_JR].pos.z;
    obj->moveHeading = atan2(-a, -b);
    obj->step = 1;
}

// .text:0x00090EC4 size:0x194 mapped:0x806CFF58
void mapObject_giveCoins_hop(MapObject *obj) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;
    Mtx m;
    Vec v;

    mapObject_updateHop(obj, 0.0f);
    PSMTXRotRad(m, 'Y', obj->moveHeading);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.02f;
    PSMTXMultVec(m, &v, &v);
    obj->pos.x -= v.x;
    obj->pos.z -= v.z;
    if (obj->pos.y >= 0.0f) {
        challenge_addCoins(challengeMapObjectCoins);
        if (challengeState->previousCoins < CHALLENGE_MAX_COINS) {
            ChallengeTask *child = (ChallengeTask *)insertSceneTask(mapEvent_countCoinsUp, 2);
            child->phase = 0;
            task->childResult = 0;
        } else {
            menuWork->coinCounterDone = TRUE;
        }
        obj->step = 2;
    }
}

// .text:0x00090E98 size:0x2C mapped:0x806CFF2C
void mapObject_giveCoins_end(MapObject *obj) {
    setState(obj->index, MAP_OBJECT_STATE_HIDE);
}

// .text:0x00090DE4 size:0xB4 mapped:0x806CFE78
void mapObject_updateHop(MapObject *obj, f32 limit) {
    f32 v;
    if (obj->isHopping != 0) {
        f32 s = sin(obj->hopPhase);
        v = 1.5f * -s;
        obj->hopPhase += 0.07f;
        if (v >= limit) {
            obj->hopPhase = 0.0f;
            v = 0.0f;
            obj->isHopping = FALSE;
        }
        obj->pos.y = v;
    } else {
        obj->pos.y = 0.0f;
    }
}

// .text:0x00090DAC size:0x38 mapped:0x806CFE40
void mapObject_barrierBreak(MapObject *obj) {
    mapObjectBarrierBreakSteps[obj->step](obj);
}

// .text:0x00090CD0 size:0xDC mapped:0x806CFD64
void mapObject_barrierBreak_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setBarrierAnim(obj->index, 0);
    obj->timerFrames = 28;
    obj->step = 1;
}

// .text:0x00090C4C size:0x84 mapped:0x806CFCE0
void mapObject_barrierBreak_fade(MapObject *obj) {
    if (obj->timerFrames-- != 0) {
        return;
    }
    obj->fadeStep = 0.06f;
    obj->fadeStatus = MAP_OBJECT_FADE_RUNNING;
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_FADE_OUT);
    obj->step = 2;
}

// .text:0x00090C14 size:0x38 mapped:0x806CFCA8
void mapObject_barrierBreak_end(MapObject *obj) {
    if (obj->fadeStatus == MAP_OBJECT_FADE_FINISHED) {
        setState(obj->index, MAP_OBJECT_STATE_HIDE);
    }
}

// .text:0x00090C08 size:0xC mapped:0x806CFC9C
void mapObject_barrierBreak_done(MapObject *obj) {
    obj->step = 3;
}

// .text:0x00090BD0 size:0x38 mapped:0x806CFC64
void mapObject_markerAppear(MapObject *obj) {
    mapObjectMarkerAppearSteps[obj->step](obj);
}

// .text:0x00090ABC size:0x114 mapped:0x806CFB50
void mapObject_markerAppear_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setMarkerAnim(obj->index, 1);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_OPAQUE);
    obj->step = 1;
}

// .text:0x00090AB0 size:0xC mapped:0x806CFB44
void mapObject_markerAppear_wait(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00090A2C size:0x84 mapped:0x806CFAC0
void mapObject_markerAppear_waitAnim(MapObject *obj) {
    ActorObjectEntry *e = &hugeAnimStructPtr->actorTables[2]->entries[obj->index];
    if (ACTGetAnimTimeLeft(e->actor) == 0.0f) {
        setState(obj->index, MAP_OBJECT_STATE_LOOP_ANIM);
    }
}

// .text:0x000909F4 size:0x38 mapped:0x806CFA88
void mapObject_fadeIn(MapObject *obj) {
    mapObjectFadeInSteps[obj->step](obj);
}

// .text:0x0009094C size:0xA8 mapped:0x806CF9E0
void mapObject_fadeIn_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 0);
    obj->fadeStep = 0.08f;
    obj->fadeStatus = MAP_OBJECT_FADE_RUNNING;
    mapObject_setVisible(obj->index, 1);
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_FADE_IN);
    obj->step = 1;
}

// .text:0x00090940 size:0xC mapped:0x806CF9D4
void mapObject_fadeIn_idle(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00090934 size:0xC mapped:0x806CF9C8
void mapObject_fadeIn_idle2(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000908FC size:0x38 mapped:0x806CF990
void mapObject_fadeOut(MapObject *obj) {
    mapObjectFadeOutSteps[obj->step](obj);
}

// .text:0x00090888 size:0x74 mapped:0x806CF91C
void mapObject_fadeOut_start(MapObject *obj) {
    obj->fadeStep = 0.8f;
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_FADE_OUT_AND_WAIT);
    obj->fadeStatus = MAP_OBJECT_FADE_RUNNING;
    obj->step = 1;
}

// .text:0x00090838 size:0x50 mapped:0x806CF8CC
void mapObject_fadeOut_hide(MapObject *obj) {
    if (obj->fadeStatus == MAP_OBJECT_FADE_FINISHED) {
        mapObject_setVisible(obj->index, 0);
        obj->fadeStatus = MAP_OBJECT_FADE_HIDDEN;
    }
    obj->step = 2;
}

// .text:0x0009082C size:0xC mapped:0x806CF8C0
void mapObject_fadeOut_done(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000907F4 size:0x38 mapped:0x806CF888
void mapObject_playAnimAndFadeOut(MapObject *obj) {
    mapObjectPlayAnimAndFadeOutSteps[obj->step](obj);
}

// .text:0x00090718 size:0xDC mapped:0x806CF7AC
void mapObject_playAnimAndFadeOut_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    mapObject_setObject24Anim(obj->index, 2);
    obj->timerFrames = 80;
    obj->fadeStatus = MAP_OBJECT_FADE_RUNNING;
    obj->step = 1;
}

// .text:0x00090698 size:0x80 mapped:0x806CF72C
void mapObject_playAnimAndFadeOut_fade(MapObject *obj) {
    if (obj->timerFrames-- != 0) {
        return;
    }
    obj->fadeStep = 0.02f;
    mapObject_setDrawFn(obj->index, MAP_OBJECT_DRAW_FADE_OUT_AND_WAIT);
    obj->step = 2;
}

// .text:0x00090628 size:0x70 mapped:0x806CF6BC
void mapObject_playAnimAndFadeOut_end(MapObject *obj) {
    if (obj->fadeStatus == MAP_OBJECT_FADE_FINISHED) {
        mapObject_setVisible(obj->index, 0);
        obj->fadeStatus = MAP_OBJECT_FADE_HIDDEN;
        setState(obj->index, MAP_OBJECT_STATE_HIDE);
    }
}

// .text:0x0009061C size:0xC mapped:0x806CF6B0
void mapObject_playAnimAndFadeOut_done(MapObject *obj) {
    obj->step = 3;
}

// .text:0x00090538 size:0xE4 mapped:0x806CF5CC
void mapObjects_init(void) {
    MapObject *obj;
    int i = 0;
    do {
        obj = &challengeState->mapObjects[i];
        memset(obj, 0, sizeof(MapObject));
        obj->index = i;
        obj->modelIndex = i;
        obj->opacity = 0.0f;
        obj->_38 = 0.0f;
        obj->_3C = 0.0f;
        obj->isVisible = FALSE;
        obj->_92 = i;
        i++;
        obj->_94 = -1;
        obj->stopAnim = MAP_OBJECT_ANIM_KEEP;
        obj->state = 0;
        obj->step = 0;
        obj->_AE = -1;
        obj->_AC = 0;
        obj->_AD = 0;
        obj->_80 = 0.0f;
        obj->drawStep = 0;
        obj->_B2 = 0xFF;
        obj->coinsDropped = 0;
    } while (i < CHALLENGE_MAP_OBJECT_COUNT);
}

// .text:0x000904A8 size:0x90 mapped:0x806CF53C
void mapObjects_reset(void) {
    MapObject *obj;
    int i;
    for (i = 0; i < CHALLENGE_MAP_OBJECT_COUNT; i++) {
        obj = &challengeState->mapObjects[i];
        obj->index = i;
        obj->modelIndex = i;
        obj->opacity = 0.0f;
        obj->_38 = 0.0f;
        obj->_3C = 0.0f;
        obj->isVisible = FALSE;
        obj->_92 = i;
        obj->_94 = -1;
        obj->stopAnim = MAP_OBJECT_ANIM_KEEP;
        obj->state = 0;
        obj->step = 0;
        obj->_AE = -1;
        obj->_AC = 0;
        obj->_AD = 0;
        obj->_80 = 0.0f;
        obj->drawStep = 0;
        obj->_B2 = 0xFF;
        obj->coinsDropped = 0;
    }
}

// .text:0x00090428 size:0x80 mapped:0x806CF4BC
void mapObject_placeOnMap(int idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    memcpy(&obj->pos, &challengeMapObjectPlacements[idx], sizeof(Vec));
    obj->speed = 0.0f;
    obj->rotationY = challengeMapObjectPlacements[idx].rotationY;
}

// .text:0x000903A8 size:0x80 mapped:0x806CF43C
void mapObject_placeCup(int idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    memcpy(&obj->pos, &recordsMapObjectPlacements[idx], sizeof(Vec));
    obj->speed = 0.0f;
    obj->rotationY = recordsMapObjectPlacements[idx].rotationY;
}

// .text:0x0009033C size:0x6C mapped:0x806CF3D0
void mapObject_placeAt(int idx, void *src, f32 f) {
    MapObject *obj = &challengeState->mapObjects[idx];
    memcpy(&obj->pos, src, sizeof(Vec));
    obj->rotationY = f;
    obj->speed = 0.0f;
    obj->rotationY = f;
}

// .text:0x0009007C size:0x2C0 mapped:0x806CF110
void mapObject_debugUpdate(void) {
    int idx = menuWork->debugMapObject;
    mapObject_debugMoveWithStick(idx);
    mapObject_applySpeed(idx);
}

// .text:0x0008FE9C size:0x1E0 mapped:0x806CEF30
void mapObject_debugMoveWithStick(int idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    Vec pos;
    Vec diff;

    memcpy(&pos, &obj->pos, sizeof(Vec));
    PSVECSubtract(&pos, &mapObjectDebugPrevPos, &diff);
    diff.x *= -1.0f;
    diff.z *= -1.0f;
    pos.x += g_PadInput[menuWork->activePort].stickX / 768.0f;
    pos.z += g_PadInput[menuWork->activePort].stickY / 768.0f;
    if (diff.x != 0.0f || diff.z != 0.0f) {
        mapObjectDebugHeading = atan2Safe(diff.z, diff.x);
    }
    if (g_PadInput[menuWork->activePort].rep & PAD_TRIGGER_L) {
        pos.y -= 0.05f;
    } else if (g_PadInput[menuWork->activePort].rep & PAD_TRIGGER_R) {
        pos.y += 0.05f;
    }
    memcpy(&mapObjectDebugPrevPos, &obj->pos, sizeof(Vec));
    obj->pos.x = pos.x;
    obj->pos.y = pos.y;
    obj->pos.z = pos.z;
    obj->debugHeading = mapObjectDebugHeading;
}

// .text:0x0008FDB0 size:0xEC mapped:0x806CEE44
void mapObject_applySpeed(int idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    if (!(obj->speed <= 0.0f)) {
        Mtx m;
        Vec v;
        PSMTXRotRad(m, 'Y', obj->debugHeading);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -obj->speed;
        PSMTXMultVec(m, &v, &v);
        obj->velocityX = v.x;
        obj->velocityZ = v.z;
        obj->pos.x += obj->velocityX;
        obj->pos.z += obj->velocityZ;
    }
    obj->target.x = obj->pos.x;
    obj->target.z = obj->pos.z;
    if (0.0f == obj->speed) {
        obj->directionX = 0.0f;
        obj->directionZ = 0.0f;
    }
}

// .text:0x0008FD14 size:0x9C mapped:0x806CEDA8
void mapObjects_updateModels(void) {
    MenuActorEntry *entry;
    MapObject *obj;
    s32 i;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        if (ACTOR_ENTRIES != NULL) {
            entry = &ACTOR_ENTRIES[i];
            obj = &challengeState->mapObjects[i];
            memcpy(&entry->pos, &obj->pos, sizeof(Vec));
            entry->rotation.y = obj->rotationY;
            entry->visible = obj->isVisible;
        }
    }
}

// .text:0x0008FC88 size:0x8C mapped:0x806CED1C
void mapObject_setGroundAnim(int idx) {
    ANIMBank *anim;
    ActorObjectEntry *e;

    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->byObject[MAP_OBJECT_GROUND];
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, 0);
}

// .text:0x0008FBF8 size:0x90 mapped:0x806CEC8C
void mapObject_setBarrierAnim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    anim = mapObjectAnimsPtr->byObject[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008FB68 size:0x90 mapped:0x806CEBFC
void mapObject_setAreaAnim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    anim = mapObjectAnimsPtr->byObject[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008FAE0 size:0x88 mapped:0x806CEB74
void mapObject_setMarkerAnim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->marker;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008FA58 size:0x88 mapped:0x806CEAEC
void mapObject_setObject22Anim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->object22;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008F9D0 size:0x88 mapped:0x806CEA64
void mapObject_setObject24Anim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->object24;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008F948 size:0x88 mapped:0x806CE9DC
void mapObject_setObject27Anim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->object27;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008F8C0 size:0x88 mapped:0x806CE954
void mapObject_setWarpAAnim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->warpA;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008F838 size:0x88 mapped:0x806CE8CC
void mapObject_setWarpBAnim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->warpB;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008F7B0 size:0x88 mapped:0x806CE844
void mapObject_setCoinsAnim(int idx, s16 sequence) {
    ANIMBank *anim;
    ActorObjectEntry *e;
    if (mapObjectAnimsPtr == NULL) {
        return;
    }
    anim = mapObjectAnimsPtr->coins;
    e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    startAnim(e, anim, sequence);
}

// .text:0x0008F774 size:0x3C mapped:0x806CE808
void mapObject_getAnimTime(int idx) {
    ActorObjectEntry *e = &hugeAnimStructPtr->actorTables[2]->entries[idx];
    ACTGetAnimTimeLeft(e->actor);
}

// .text:0x0008F758 size:0x1C mapped:0x806CE7EC
void mapObject_setAnimStop(int idx, u8 val) {
    MAP->mapObjects[idx].stopAnim = val;
}

// .text:0x0008F73C size:0x1C mapped:0x806CE7D0
void mapObject_setCoinsDropped(int idx, u8 val) {
    MAP->mapObjects[idx].coinsDropped = val;
}

// .text:0x0008F720 size:0x1C mapped:0x806CE7B4
int mapObject_getCoinsDropped(int idx) {
    return MAP->mapObjects[idx].coinsDropped;
}

static inline MenuActorEntry *getActorEntries(void) {
    return hugeAnimStructPtr->actorEntries;
}

// .text:0x0008F6D0 size:0x50 mapped:0x806CE764
void mapObject_setDrawFn(s32 idx, s32 entryIdx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    MenuActorEntry *arr = getActorEntries();
    if (arr != NULL) {
        obj->drawStep = 0;
        arr[idx].beforeDraw = mapObjectDrawFns[entryIdx];
    }
}

// .text:0x0008F688 size:0x48 mapped:0x806CE71C
void mapObject_drawOpaque(s32 idx) {
    GXColor c = inputParams[0].ambient;
    c.a = 0xFF;
    LITSetAmbientOverride(FALSE, c);
}

// .text:0x0008F640 size:0x48 mapped:0x806CE6D4
void mapObject_drawBlended(s32 idx) {
    GXColor c = inputParams[0].ambient;
    c.a = 0xFF;
    LITSetAmbientOverride(TRUE, c);
}

// .text:0x0008F528 size:0x118 mapped:0x806CE5BC
void mapObject_drawFadeInFixed(s32 idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    GXColor color = inputParams[0].ambient;
    int v;
    switch (obj->drawStep) {
    case FADE_IN_FIXED_START:
        obj->opacity = 0.0f;
        obj->drawStep = FADE_IN_FIXED_FADING;
    case FADE_IN_FIXED_FADING:
        obj->opacity += 0.02;
        v = (int)(256.0f * obj->opacity);
        if (v < 0xFF) {
            color.a = 1;
            color.a = v;
            LITSetAmbientOverride(TRUE, color);
        } else {
            color.a = 0xFF;
            LITSetAmbientOverride(FALSE, color);
            obj->drawStep = FADE_IN_FIXED_DONE;
        }
        break;
    case FADE_IN_FIXED_DONE:
        obj->opacity = 0.0f;
        break;
    }
}

// .text:0x0008F3D4 size:0x154 mapped:0x806CE468
void mapObject_drawFadeOut(s32 idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    GXColor color = inputParams[0].ambient;
    int v;
    switch (obj->drawStep) {
    case FADE_OUT_DRAW_START:
        obj->opacity = 1.0f;
        obj->drawStep = FADE_OUT_DRAW_BEGIN_FADE;
        color.a = 0xFF;
        LITSetAmbientOverride(TRUE, color);
    case FADE_OUT_DRAW_BEGIN_FADE:
        obj->drawStep = FADE_OUT_DRAW_FADING;
    case FADE_OUT_DRAW_FADING:
        obj->opacity = obj->opacity - obj->fadeStep;
        v = (int)(255.0f * obj->opacity);
        if (v > 1) {
            color.a = v;
            LITSetAmbientOverride(TRUE, color);
        } else {
            color.a = 0;
            LITSetAmbientOverride(TRUE, color);
            obj->drawStep = FADE_OUT_DRAW_DONE;
        }
        break;
    case FADE_OUT_DRAW_DONE:
        color.a = 0;
        LITSetAmbientOverride(TRUE, color);
        obj->fadeStatus = MAP_OBJECT_FADE_FINISHED;
        obj->opacity = 0.0f;
        break;
    }
}

// .text:0x0008F27C size:0x158 mapped:0x806CE310
void mapObject_drawFadeIn(s32 idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    GXColor color = inputParams[0].ambient;
    int v;
    switch (obj->drawStep) {
    case FADE_IN_DRAW_START:
        mapObject_setVisible(obj->index, 1);
        obj->opacity = 0.0f;
        v = (int)(256.0f * obj->opacity);
        color.a = v;
        LITSetAmbientOverride(TRUE, color);
        obj->drawStep = FADE_IN_DRAW_FADING;
        break;
    case FADE_IN_DRAW_FADING:
        obj->opacity = obj->opacity + obj->fadeStep;
        v = (int)(256.0f * obj->opacity);
        if (v < 0xFF) {
            color.a = 1;
            color.a = v;
            LITSetAmbientOverride(TRUE, color);
        } else {
            color.a = 0xFF;
            LITSetAmbientOverride(FALSE, color);
            obj->drawStep = FADE_IN_DRAW_DONE;
        }
        break;
    case FADE_IN_DRAW_DONE:
        obj->opacity = 0.0f;
        break;
    }
}

// .text:0x0008F0F4 size:0x188 mapped:0x806CE188
void mapObject_drawFadeOutAndWait(s32 idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    GXColor color = inputParams[0].ambient;
    int v;
    switch (obj->drawStep) {
    case FADE_OUT_WAIT_START:
        obj->opacity = 1.0f;
        obj->drawStep = FADE_OUT_WAIT_FADING;
        color.a = 0xFF;
        LITSetAmbientOverride(TRUE, color);
    case FADE_OUT_WAIT_FADING:
        obj->opacity = obj->opacity - obj->fadeStep;
        v = (int)(255.0f * obj->opacity);
        if (v > 1) {
            color.a = v;
            LITSetAmbientOverride(TRUE, color);
        } else {
            color.a = 0;
            LITSetAmbientOverride(TRUE, color);
            obj->drawStep = FADE_OUT_WAIT_FADE_FINISHED;
        }
        break;
    case FADE_OUT_WAIT_FADE_FINISHED:
        color.a = 0;
        LITSetAmbientOverride(TRUE, color);
        obj->fadeStatus = MAP_OBJECT_FADE_FINISHED;
        obj->opacity = 0.0f;
        obj->drawStep = FADE_OUT_WAIT_HIDDEN;
        break;
    case FADE_OUT_WAIT_HIDDEN:
        if (obj->fadeStatus == MAP_OBJECT_FADE_HIDDEN) {
            color.a = 0xFF;
            LITSetAmbientOverride(FALSE, color);
            obj->drawStep = FADE_OUT_WAIT_DONE;
        }
        break;
    }
}

MapObjectFn mapObjectHideSteps[2] = {
    mapObject_hide_start, mapObject_hide_idle,
};

MapObjectFn mapObjectShowSteps[3] = {
    mapObject_show_start, mapObject_show_idle, mapObject_show_idle2,
};

MapObjectFn mapObjectLoopAnimSteps[3] = {
    mapObject_loopAnim_start, mapObject_loopAnim_checkStop, mapObject_loopAnim_stopped,
};

MapObjectFn mapObjectShowBSteps[3] = {
    mapObject_showB_start, mapObject_showB_idle, mapObject_showB_idle2,
};

MapObjectFn mapObjectDoNothingSteps[3] = {
    mapObject_doNothing_start, mapObject_doNothing_idle, mapObject_doNothing_idle2,
};

MapObjectFn mapObjectPlayGroundAnimSteps[3] = {
    mapObject_playGroundAnim_start, mapObject_playGroundAnim_idle, mapObject_playGroundAnim_idle2,
};

MapObjectFn mapObjectFadeInFixedSteps[3] = {
    mapObject_fadeInFixed_start, mapObject_fadeInFixed_idle, mapObject_fadeInFixed_idle2,
};

MapObjectFn mapObjectAreaOpenSteps[3] = {
    mapObject_areaOpen_start, mapObject_areaOpen_wait, mapObject_areaOpen_waitAnim,
};

MapObjectFn mapObjectWarpAppearSteps[3] = {
    mapObject_warpAppear_start, mapObject_warpAppear_wait, mapObject_warpAppear_waitAnim,
};

MapObjectFn mapObjectWarpUseSteps[3] = {
    mapObject_warpUse_start, mapObject_warpUse_wait, mapObject_warpUse_waitAnim,
};

MapObjectFn mapObjectGiveCoinsSteps[3] = {
    mapObject_giveCoins_start, mapObject_giveCoins_hop, mapObject_giveCoins_end,
};

MapObjectFn mapObjectBarrierBreakSteps[4] = {
    mapObject_barrierBreak_start, mapObject_barrierBreak_fade, mapObject_barrierBreak_end, mapObject_barrierBreak_done,
};

MapObjectFn mapObjectMarkerAppearSteps[3] = {
    mapObject_markerAppear_start, mapObject_markerAppear_wait, mapObject_markerAppear_waitAnim,
};

MapObjectFn mapObjectFadeInSteps[3] = {
    mapObject_fadeIn_start, mapObject_fadeIn_idle, mapObject_fadeIn_idle2,
};

MapObjectFn mapObjectFadeOutSteps[3] = {
    mapObject_fadeOut_start, mapObject_fadeOut_hide, mapObject_fadeOut_done,
};

MapObjectFn mapObjectPlayAnimAndFadeOutSteps[4] = {
    mapObject_playAnimAndFadeOut_start, mapObject_playAnimAndFadeOut_fade, mapObject_playAnimAndFadeOut_end, mapObject_playAnimAndFadeOut_done,
};

MapObjectFn mapObjectStateFns[16] = {
    mapObject_hide, mapObject_show, mapObject_loopAnim, mapObject_showB, mapObject_doNothing, mapObject_playGroundAnim, mapObject_fadeInFixed, mapObject_areaOpen, mapObject_warpAppear, mapObject_warpUse, mapObject_giveCoins, mapObject_barrierBreak, mapObject_markerAppear, mapObject_fadeIn, mapObject_fadeOut, mapObject_playAnimAndFadeOut,
};

Vec mapObjectDebugPrevPos = { 0.0f, 0.0f, 0.0f };

MapObjectDrawFn mapObjectDrawFns[6] = {
    mapObject_drawOpaque, mapObject_drawBlended, mapObject_drawFadeInFixed, mapObject_drawFadeOut, mapObject_drawFadeIn, mapObject_drawFadeOutAndWait,
};
