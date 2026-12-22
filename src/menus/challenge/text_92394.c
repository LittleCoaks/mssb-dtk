#include "menus/challenge/text_92394.h"

#include "C3/light/light.h"

extern u8 *hugeAnimStructPtr;
extern u8 *challengeState;
extern u8 *menuWork;
extern Text92394Fn mapObjectLoopAnimSteps[];
extern Text92394Fn mapObjectHideSteps[];
extern Text92394Fn mapObjectShowSteps[];
extern Text92394Fn mapObjectStateFns[];
extern u32 mapObjectDrawFns[];
extern u8 inputParams[];

void fn_2_8AC84(s32 slot, s32 flag);
void removeCurrentDrawingItem(void);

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
void mapObject_setState(s32 slot, u8 value) {
    Text92394Entry *entry;

    entry = (Text92394Entry *)(challengeState + 0x21E0 + slot * 0xBC);
    entry->unkAB = value;
    entry->state = 0;
}

// .text:0x0009257C size:0xD8 mapped:0x806D1610
void mapObjects_updateTask(void) {
    s32 i;
    Text92394Entry *entry;
    u8 *flagBase;

    if (challengeState[0x44F2] == 1 || challengeState[0x44F2] == 2 || challengeState[0x44F2] == 3) {
        return;
    }
    for (i = 0; i < 0x1D; i++) {
        entry = (Text92394Entry *)(challengeState + 0x21E0 + i * 0xBC);
        entry->unkB8 = mapObjectStateFns[entry->unkAB];
        entry->unkB8(entry);
    }
    flagBase = menuWork + 0x190000;
    if (flagBase[0x72C0] != 0) {
        flagBase[0x72C0] = 0;
        removeCurrentDrawingItem();
    }
}

// .text:0x0009253C size:0x40 mapped:0x806D15D0
void mapObject_runState(Text92394Entry *entry) {
    entry->unkB8 = mapObjectStateFns[entry->unkAB];
    entry->unkB8(entry);
}

// .text:0x00092504 size:0x38 mapped:0x806D1598
void mapObject_hide(Text92394Entry *entry) {
    mapObjectHideSteps[entry->state](entry);
}

// .text:0x000924B0 size:0x54 mapped:0x806D1544
void mapObject_hide_start(Text92394Entry *entry) {
    u32 packed;
    GXColor color;

    packed = *(u32 *)(inputParams + 0x28);
    fn_2_8AC84(entry->slot, 0);
    ((GXColor *)&packed)->a = 0xFF;
    color = *(GXColor *)&packed;
    adjustLightingParams(FALSE, color);
}

// .text:0x000924A4 size:0xC mapped:0x806D1538
void mapObject_hide_idle(Text92394Entry *entry) {
    entry->state = 1;
}

// .text:0x0009246C size:0x38 mapped:0x806D1500
void mapObject_show(Text92394Entry *entry) {
    mapObjectShowSteps[entry->state](entry);
}

// .text:0x000923E4 size:0x88 mapped:0x806D1478
void mapObject_show_start(Text92394Entry *entry) {
    s32 slot;
    u8 *rec;
    Text92394Entry *slotEntry;

    fn_2_8AC84(entry->slot, 1);
    slot = entry->slot;
    slotEntry = (Text92394Entry *)(challengeState + 0x21E0 + slot * 0xBC);
    rec = *(u8 **)(hugeAnimStructPtr + 0x2D94);
    if (rec != NULL) {
        slotEntry->unkA6 = 0;
        *(u32 *)(rec + slot * 0x28) = mapObjectDrawFns[0];
    }
    entry->state = 1;
}

// .text:0x000923D8 size:0xC mapped:0x806D146C
void mapObject_show_idle(Text92394Entry *entry) {
    entry->state = 2;
}

// .text:0x000923CC size:0xC mapped:0x806D1460
void mapObject_show_idle2(Text92394Entry *entry) {
    entry->state = 2;
}

// .text:0x00092394 size:0x38 mapped:0x806D1428
void mapObject_loopAnim(Text92394Entry *entry) {
    mapObjectLoopAnimSteps[entry->state](entry);
}
