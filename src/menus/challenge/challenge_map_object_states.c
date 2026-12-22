#include "menus/challenge/challenge_map_object_states.h"
#include "game/challenge/challenge_state.h"
#include "menus/challenge/challenge_work.h"

#include "C3/light/light.h"
#include "HugeAnimStruct.h"
#include "main/model/stadium_lights.h"
#include "menus/challenge/challenge_save_select_ui.h"
#include "menus/system/menu_actor.h"
#include "menus/system/menu_work_buffer.h"

typedef void (*MapObjectDrawFn)(s32 idx);

extern HugeAnimStruct *hugeAnimStructPtr;
extern MapObjectFn mapObjectLoopAnimSteps[];
extern MapObjectFn mapObjectHideSteps[];
extern MapObjectFn mapObjectShowSteps[];
extern MapObjectFn mapObjectStateFns[];
extern MapObjectDrawFn mapObjectDrawFns[];

void removeCurrentDrawingItem(void);

static inline MenuActorEntry *getActorEntries(void) {
    return hugeAnimStructPtr->actorEntries;
}

static inline void setOpaqueDrawFn(s32 idx) {
    MapObject *obj = &challengeState->mapObjects[idx];
    MenuActorEntry *entries = getActorEntries();
    if (entries != NULL) {
        obj->drawStep = 0;
        entries[idx].beforeDraw = mapObjectDrawFns[MAP_OBJECT_DRAW_OPAQUE];
    }
}

// .text:0x0009267C size:0x14C mapped:0x806D1710
void springToDistance(Vec *out, Vec *a, Vec *b, Vec *c, f32 t, f32 kA, f32 kB, f32 kC) {
    Vec ab;
    Vec scaled;
    Vec cb;
    f32 dist;
    f32 proj;

    PSVECSubtract(a, b, &ab);
    dist = PSVECDistance(a, b);
    PSVECSubtract(c, b, &cb);
    PSVECScale(&cb, t, &scaled);
    proj = PSVECDotProduct(&scaled, &ab);
    proj = kB * (proj / dist);
    dist = kA * (kC - dist) + proj;
    PSVECNormalize(&ab, &ab);
    PSVECScale(&ab, dist * t, &ab);
    PSVECAdd(a, &ab, a);
    *out = *a;
}

// .text:0x00092654 size:0x28 mapped:0x806D16E8
void mapObject_setState(s32 idx, u8 state) {
    MapObject *obj;

    obj = &challengeState->mapObjects[idx];
    obj->state = state;
    obj->step = 0;
}

// .text:0x0009257C size:0xD8 mapped:0x806D1610
void mapObjects_updateTask(void) {
    s32 i;
    MapObject *obj;

    if (challengeState->screenMode == CHALLENGE_SCREEN_MODE_FROZEN || challengeState->screenMode == CHALLENGE_SCREEN_MODE_GROWTH_MENU || challengeState->screenMode == CHALLENGE_SCREEN_MODE_MENU_OPEN) {
        return;
    }
    for (i = 0; i < CHALLENGE_MAP_OBJECT_COUNT; i++) {
        obj = &challengeState->mapObjects[i];
        obj->handler = mapObjectStateFns[obj->state];
        obj->handler(obj);
    }
    if (menuWork->mapTaskExit != 0) {
        menuWork->mapTaskExit = 0;
        removeCurrentDrawingItem();
    }
}

// .text:0x0009253C size:0x40 mapped:0x806D15D0
void mapObject_runState(MapObject *obj) {
    obj->handler = mapObjectStateFns[obj->state];
    obj->handler(obj);
}

// .text:0x00092504 size:0x38 mapped:0x806D1598
void mapObject_hide(MapObject *obj) {
    mapObjectHideSteps[obj->step](obj);
}

// .text:0x000924B0 size:0x54 mapped:0x806D1544
void mapObject_hide_start(MapObject *obj) {
    GXColor ambient;
    GXColor color;

    ambient = inputParams[0].ambient;
    mapObject_setVisible(obj->index, 0);
    ambient.a = 0xFF;
    color = ambient;
    adjustLightingParams(FALSE, color);
}

// .text:0x000924A4 size:0xC mapped:0x806D1538
void mapObject_hide_idle(MapObject *obj) {
    obj->step = 1;
}

// .text:0x0009246C size:0x38 mapped:0x806D1500
void mapObject_show(MapObject *obj) {
    mapObjectShowSteps[obj->step](obj);
}

// .text:0x000923E4 size:0x88 mapped:0x806D1478
void mapObject_show_start(MapObject *obj) {
    mapObject_setVisible(obj->index, 1);
    setOpaqueDrawFn(obj->index);
    obj->step = 1;
}

// .text:0x000923D8 size:0xC mapped:0x806D146C
void mapObject_show_idle(MapObject *obj) {
    obj->step = 2;
}

// .text:0x000923CC size:0xC mapped:0x806D1460
void mapObject_show_idle2(MapObject *obj) {
    obj->step = 2;
}

// .text:0x00092394 size:0x38 mapped:0x806D1428
void mapObject_loopAnim(MapObject *obj) {
    mapObjectLoopAnimSteps[obj->step](obj);
}
