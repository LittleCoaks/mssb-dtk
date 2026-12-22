#include "menus/challenge/challenge_map_actors.h"
#include "menus/character_select/character_select_overlay.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0B08
#include "header_rep_data.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "stl/math.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "C3/light/light.h"
#include "HugeAnimStruct.h"
#include "menus/challenge/challenge_tables.h"

// One of the character slots stored back to back at challengeState + 0x1610
// (stride 0xD8); the same layout as CssSlot, with every accessed field spelled out.
typedef struct Rep0B08Slot {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ u8 _58[0x6C - 0x58];
    /* 0x6C */ f32 unk6C;
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ s32 index;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ f32 unk88;
    /* 0x8C */ f32 unk8C;
    /* 0x90 */ f32 unk90;
    /* 0x94 */ s16 mode;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ s16 unkA2;
    /* 0xA4 */ s16 unkA4;
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ s16 unkAA;
    /* 0xAC */ s16 unkAC;
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ s16 unkB2;
    /* 0xB4 */ s16 unkB4;
    /* 0xB6 */ u8 unkB6;
    /* 0xB7 */ u8 unkB7;
    /* 0xB8 */ u8 unkB8;
    /* 0xB9 */ u8 unkB9;
    /* 0xBA */ u8 unkBA;
    /* 0xBB */ u8 unkBB;
    /* 0xBC */ u8 unkBC;
    /* 0xBD */ u8 unkBD;
    /* 0xBE */ u8 unkBE;
    /* 0xBF */ u8 unkBF;
    /* 0xC0 */ u8 unkC0;
    /* 0xC1 */ u8 unkC1;
    /* 0xC2 */ u8 unkC2;
    /* 0xC3 */ u8 state;
    /* 0xC4 */ u8 unkC4;
    /* 0xC5 */ u8 unkC5;
    /* 0xC6 */ s8 unkC6;
    /* 0xC7 */ u8 unkC7;
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ u8 unkC9;
    /* 0xCA */ u8 unkCA;
    /* 0xCB */ s8 unkCB;
    /* 0xCC */ s8 unkCC;
    /* 0xCD */ s8 unkCD;
    /* 0xCE */ u8 unkCE;
    /* 0xCF */ s8 unkCF;
    /* 0xD0 */ u8 unkD0;
    /* 0xD1 */ u8 _D1[3];
    /* 0xD4 */ void (*handler)(struct Rep0B08Slot *slot);
} Rep0B08Slot; // size 0xD8

typedef void (*Rep0B08StateFn)(Rep0B08Slot *obj);

typedef struct {
    /* 0x0000 */ u8 _0000[0x1610];
    /* 0x1610 */ Rep0B08Slot slots[8];
    u8 _1CD0[0x40EE - 0x1CD0];
    /* 0x40EE */ struct {
        u8 _0[4];
        u8 kind;
        u8 _5;
        u8 _6;
        u8 _7[3];
    } candidates[50];
} Rep0B08Menu;

#define MENU ((Rep0B08Menu *)challengeState)

typedef struct {
    /* 0x000000 */ u8 _000000[0x197746];
    /* 0x197746 */ s16 unk197746;
    /* 0x197748 */ u8 _197748[0x197756 - 0x197748];
    /* 0x197756 */ s16 curAnim[8];
    /* 0x197766 */ u8 _197766[0x19783D - 0x197766];
    /* 0x19783D */ u8 unk19783D;
    /* 0x19783E */ u8 _19783E[0x197843 - 0x19783E];
    /* 0x197843 */ s8 unk197843;
    /* 0x197844 */ u8 _197844[0x197863 - 0x197844];
    /* 0x197863 */ u8 unk197863;
    /* 0x197864 */ u8 _197864[0x1978F1 - 0x197864];
    /* 0x1978F1 */ u8 unk1978F1;
} Rep0B08Anim;

#define ANIM menuWork
#define REP_SLOT(idx) (&MENU->slots[idx])
#define SLOTS ((Rep0B08Slot *)(challengeState + 0x1610))


extern u8 *challengeState;
extern Rep0B08Anim *menuWork;
extern u8 inputParams[0x268];

Rep0B08StateFn mapActorWalkSlowSteps[3] = {
    mapActor_walkSlow_start, mapActor_walkSlow_walk, mapActor_walkSlow_stop,
};

Rep0B08StateFn mapActorWalkToNodeSteps[3] = {
    mapActor_walkToNode_start, mapActor_walkToNode_walk, mapActor_walkToNode_stop,
};

Rep0B08StateFn mapActorStandSteps[2] = {
    mapActor_stand_start, mapActor_stand_idle,
};

Rep0B08StateFn mapActorStandCheckContactSteps[2] = {
    mapActor_standCheckContact_start, mapActor_standCheckContact_update,
};

Rep0B08StateFn mapActorWaitForPlayerSteps[4] = {
    mapActor_waitForPlayer_start, mapActor_waitForPlayer_wait, mapActor_waitForPlayer_turnToPlayer, mapActor_waitForPlayer_untilPlayerLeaves,
};

Rep0B08StateFn mapActorWanderSteps[5] = {
    mapActor_wander_pickNode, mapActor_wander_walk, mapActor_wander_pause, mapActor_wander_facePlayer,
    mapActor_wander_done,
};

Rep0B08StateFn mapActorPatrolSteps[5] = {
    mapActor_patrol_pickNode, mapActor_patrol_walk, mapActor_patrol_pause, mapActor_patrol_turnToPlayer,
    mapActor_patrol_waitTalkEnd,
};

Rep0B08StateFn mapActorStandFacingFrontSteps[2] = {
    mapActor_standFacingFront_start, mapActor_standFacingFront_idle,
};

Rep0B08StateFn mapActorWinSteps[3] = {
    mapActor_win_start, mapActor_win_waitAnim, mapActor_win_loop,
};

Rep0B08StateFn mapActorLoseSteps[3] = {
    mapActor_lose_start, mapActor_lose_waitAnim, mapActor_lose_loop,
};

Rep0B08StateFn mapActorTieSteps[3] = {
    mapActor_tie_start, mapActor_tie_waitAnim, mapActor_tie_loop,
};

Rep0B08StateFn mapActorWalkBackSteps[3] = {
    mapActor_walkBack_start, mapActor_walkBack_walk, mapActor_walkBack_stop,
};

Rep0B08StateFn mapActorAppearByPlayerSteps[3] = {
    mapActor_appearByPlayer_start, mapActor_appearByPlayer_idle, mapActor_appearByPlayer_idle2,
};

Rep0B08StateFn mapActorRunAwaySteps[4] = {
    mapActor_runAway_start, mapActor_runAway_firstLeg, mapActor_runAway_lastLeg, (Rep0B08StateFn)mapActor_runAway_end,
};

Rep0B08StateFn mapActorGreetPlayerSteps[4] = {
    mapActor_greetPlayer_start, mapActor_greetPlayer_waitForPlayer, mapActor_greetPlayer_turnToPlayer, mapActor_greetPlayer_untilPlayerLeaves,
};

Rep0B08StateFn mapActorFadeInSteps[3] = {
    mapActor_fadeIn_start, mapActor_fadeIn_update, mapActor_fadeIn_done,
};

Rep0B08StateFn mapActorFadeInOnMenuSteps[3] = {
    mapActor_fadeInOnMenu_start, mapActor_fadeInOnMenu_update, mapActor_fadeInOnMenu_done,
};

Rep0B08StateFn mapActorFadeOutSteps[4] = {
    mapActor_fadeOut_start, mapActor_fadeOut_update, mapActor_fadeOut_hidden, mapActor_fadeOut_resetLighting,
};

Rep0B08StateFn mapActorJumpIntoWarpSteps[3] = {
    mapActor_jumpIntoWarp_start, mapActor_jumpIntoWarp_move, mapActor_jumpIntoWarp_land,
};

Rep0B08StateFn mapActorJumpOutOfWarpSteps[3] = {
    mapActor_jumpOutOfWarp_start, mapActor_jumpOutOfWarp_move, mapActor_jumpOutOfWarp_land,
};

Rep0B08StateFn mapActorStateFns[21] = {
    (Rep0B08StateFn)fn_2_71EFC, (Rep0B08StateFn)fn_2_71EC4, mapActor_walkToNode, mapActor_stand,
    mapActor_standCheckContact, mapActor_waitForPlayer, mapActor_wander, mapActor_patrol,
    mapActor_standFacingFront, mapActor_win, mapActor_lose, mapActor_tie,
    mapActor_walkBack, mapActor_appearByPlayer, mapActor_runAway, mapActor_greetPlayer,
    mapActor_fadeIn, mapActor_fadeInOnMenu, mapActor_fadeOut, mapActor_jumpIntoWarp,
    mapActor_jumpOutOfWarp,
};

f32 wrapAngleRad(f32 angle);
void mapModels_startActorAnim(s32 idx, s16 a, u8 b, s32 c, s16 d, s32 e, s32 f);
s32 radToSAng(f32 angle);
s16 wrapAngleS16(s16 angle);
f32 atan2Safe(f32 x, f32 y);
s16 atan2ToSAng(f32 x, f32 y);
s16 sAngDistance(s16 a, s16 b);

Vec mapActorDebugPrevPos = { 0.0f, 0.0f, 0.0f };
extern u8 g_PadInput[];
static u8 lbl_2_bss_A174[0x6CC];
static f32 mapActorDebugHeading;
s32 mapModels_isActorAnimAtStart(s32 p);
void fn_2_46C88(s32 a, s32 b);
void playMenuSound(s32 flag);

void mapObject_placeAt(s32 idx, void *src, f32 f);
int rand(void);
void mapObject_setState(s32 slot, u8 value);
void fn_2_8F73C(s32 idx, u8 val);

static inline void rep0B08TransitionSlot(s32 idx, u8 state) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    slot->state = state;
    slot->mode = 0;
}

static inline void rep0B08EnableSlot(s32 idx) {
    ((Rep0B08Slot *)(challengeState + idx * sizeof(Rep0B08Slot) + 0x1610))->unkC0 = 1;
}

static inline void rep0B08EnableObj(Rep0B08Slot *obj) {
    rep0B08EnableSlot(obj->index);
}

static inline void rep0B08CheckAnimCue(Rep0B08Slot *obj) {
    u8 kind = challengeState[0x441C];
    s32 base = lbl_2_data_2E80[kind][0] * 2;
    s32 a = base - lbl_2_data_2E80[kind][2] * 2;
    s32 b = base - lbl_2_data_2E80[kind][1] * 2;
    if (obj->index == 0) {
        u8 *hp = hugeAnimStruct.pool[0];
        if (hp != NULL && (*(s16 *)(hp + 0x68) == a || *(s16 *)(hp + 0x68) == b)) {
            if (kind == 5) {
                playMenuSound(1);
            } else {
                playMenuSound(0);
            }
        }
    }
}

static inline void rep0B08LookAtPartner(Rep0B08Slot *obj, s32 idx) {
    Rep0B08Slot *other = REP_SLOT((s8)obj->unkCE);
    Rep0B08Slot *self = REP_SLOT(idx);
    f32 heading = atan2(-(self->pos.x - other->pos.x), -(self->pos.z - other->pos.z));
    f32 diff = wrapAngleRad(other->unk4C) - heading;
    if (other->state == 7 && (obj->mode == 0 || obj->mode == 1)) {
        if ((f32)fabs(diff) < 1.5707964f) {
            ANIM->unk1978F1 = 0;
        } else {
            ANIM->unk1978F1 = 2;
        }
    } else {
        ANIM->unk1978F1 = 1;
    }
}

static inline f32 rep0B08TurnToSlot(s32 idx, s32 other) {
    Rep0B08Slot *self = REP_SLOT(idx);
    Rep0B08Slot *o = REP_SLOT(other);
    f32 h = atan2(-(o->pos.x - self->pos.x), -(o->pos.z - self->pos.z));
    return wrapAngleRad(self->unk4C) - h;
}

static inline u8 rep0B08FacingTarget(s32 idx, s32 other) {
    s16 point = MENU->slots[0].unkB0;
    Rep0B08Slot *self = REP_SLOT(idx);
    Rep0B08Slot *o = REP_SLOT(other);
    Vec target;
    f32 h;
    h = atan2(-(o->pos.x - self->pos.x), -(o->pos.z - self->pos.z));
    memcpy(&target, &challengeMapNodePositions[point], 12);
    h -= (f32)atan2(-(target.x - self->pos.x), -(target.z - self->pos.z));
    if (h < 1.2217305898666382f && h > -1.2217305898666382f) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x00071C6C size:0x258 mapped:0x806B0D00
void mapActor_walkSlow_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    Rep0B08Slot *slot = REP_SLOT(idx);
    f32 dx;
    f32 dz;
    rep0B08EnableSlot(idx);
    memcpy(&obj->unk74, &challengeMapNodePositions[MENU->slots[0].unkB0], 12);
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    obj->unkBA = 0xD;
    mapActor_setAnim(idx, 0);
    obj->mode = 1;
}

// .text:0x00071B80 size:0xEC mapped:0x806B0C14
void mapActor_walkSlow_walk(Rep0B08Slot *obj) {
    mapActor_updateMovement(obj->index);
    rep0B08CheckAnimCue(obj);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->unkC4 = 1;
        obj->mode = 2;
    }
}

// .text:0x00071A70 size:0x110 mapped:0x806B0B04
void mapActor_walkSlow_stop(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    mapActor_updateMovement(idx);
    rep0B08CheckAnimCue(obj);
    if (obj->unk38 <= 0.0f) {
        obj->unk34 = obj->unk4C;
        rep0B08TransitionSlot(idx, 3);
    }
}

// .text:0x00071A38 size:0x38 mapped:0x806B0ACC
void mapActor_walkToNode(Rep0B08Slot *obj) {
    mapActorWalkToNodeSteps[obj->mode](obj);
}

// .text:0x00071098 size:0x9A0 mapped:0x806B012C
void mapActor_walkToNode_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    BOOL flag = FALSE;
    s32 i;
    rep0B08EnableObj(obj);
    memcpy(&obj->unk74, &challengeMapNodePositions[MENU->slots[0].unkB0], 12);
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    obj->unkBA = 0xC;
    for (i = 1; i < 7; i++) {
        if (mapActor_isTouching(idx, i)) {
            obj->unkCB = i;
            break;
        }
        obj->unkCB = -1;
    }
    if (obj->unkCB >= 2 && obj->unkCB <= 6) {
        rep0B08TurnToSlot(idx, obj->unkCB);
        flag = rep0B08FacingTarget(idx, obj->unkCB);
    }
    if (flag == 0) {
        mapActor_updateMovement(idx);
    } else {
        mapActor_turnToTarget(idx);
    }
    mapActor_setAnim(idx, 0);
    for (i = 1; i < 7; i++) {
        s32 nearby = mapActor_isTouching(idx, i);
        if (nearby && i == 1 && challengeState[0x44F3] == 0) {
                obj->unkC4 = 2;
                obj->unkCB = (u8)i;
                rep0B08TransitionSlot(idx, 3);
                return;
            }
        if (nearby && i >= 2 && i <= 6) {
                obj->unkBA = 4;
                obj->unkC4 = 1;
                obj->unkB2 = mapActor_getNearestNode(0);
                rep0B08TransitionSlot(idx, 4);
                return;
            }
        obj->unkCB = -1;
        obj->mode = 1;
    }
    if (obj->unkCD == 1) {
        rep0B08LookAtPartner(obj, idx);
        obj->unkBA = 4;
        obj->unkC4 = 1;
        obj->unkB2 = mapActor_getNearestNode(0);
        rep0B08TransitionSlot(idx, 4);
    }
    if (!(obj->unk50 <= 0.0f)) {
        return;
    }
    obj->unkBA = 9;
    obj->unkC4 = 1;
    if (ANIM->unk19783D == 0) {
        MENU->slots[0].unkB2 = MENU->slots[0].unkB0;
    } else {
        MENU->slots[0].unkB2 = MENU->slots[0].unkAE;
    }
    mapActor_setAnim(idx, 1);
    obj->unkC4 = 1;
    obj->unkB2 = mapActor_getNearestNode(0);
    rep0B08TransitionSlot(idx, 4);
}

// .text:0x000709A0 size:0x6F8 mapped:0x806AFA34
void mapActor_walkToNode_walk(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    BOOL flag = FALSE;
    s32 i;
    for (i = 1; i < 7; i++) {
        if (mapActor_isTouching(idx, i)) {
            obj->unkCB = i;
            break;
        }
        obj->unkCB = -1;
    }
    if (obj->unkCB >= 2 && obj->unkCB <= 6) {
        rep0B08TurnToSlot(idx, obj->unkCB);
        flag = rep0B08FacingTarget(idx, obj->unkCB);
    }
    for (i = 1; i < 7; i++) {
        BOOL hit = mapActor_isTouching(idx, i);
        if (hit && i == 1 && challengeState[0x44F3] == 0) {
            obj->unkC4 = 2;
            obj->unkCB = i;
            rep0B08TransitionSlot(idx, 3);
            return;
        }
        if (hit && i >= 2 && i <= 6) {
            obj->unkBA = 4;
            obj->unkC4 = 1;
            obj->unkB2 = mapActor_getNearestNode(0);
            rep0B08TransitionSlot(idx, 4);
            return;
        }
        obj->unkCB = -1;
    }
    if (flag == FALSE) {
        mapActor_updateMovement(idx);
    } else {
        mapActor_turnToTarget(idx);
    }
    rep0B08CheckAnimCue(obj);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->unkC4 = 1;
        if (ANIM->unk19783D == 0) {
            MENU->slots[0].unkB2 = MENU->slots[0].unkB0;
        } else {
            MENU->slots[0].unkB2 = MENU->slots[0].unkAE;
        }
        obj->mode = 2;
        return;
    }
    if (obj->unkCD == 1) {
        rep0B08LookAtPartner(obj, idx);
        obj->unkBA = 4;
        obj->unkC4 = 1;
        obj->unkB2 = mapActor_getNearestNode(0);
        rep0B08TransitionSlot(idx, 4);
    }
}

// .text:0x000705C0 size:0x3E0 mapped:0x806AF654
void mapActor_walkToNode_stop(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 i;
    mapActor_updateMovement(idx);
    rep0B08CheckAnimCue(obj);
    if (obj->unk38 <= 0.0f) {
        obj->unk34 = obj->unk4C;
        rep0B08TransitionSlot(idx, 4);
    }
    for (i = 1; i < 7; i++) {
        if (mapActor_isTouching(idx, i) && i == 1 && challengeState[0x44F3] == 0) {
            obj->unkC4 = 2;
            obj->unkCB = i;
            rep0B08TransitionSlot(idx, 3);
            return;
        }
        obj->unkCB = -1;
    }
    if (obj->unkCD == 1) {
        rep0B08LookAtPartner(obj, idx);
        obj->unkBA = 4;
        obj->unkC4 = 1;
        obj->unkB2 = mapActor_getNearestNode(0);
        rep0B08TransitionSlot(idx, 4);
    }
}

// .text:0x00070588 size:0x38 mapped:0x806AF61C
void mapActor_stand(Rep0B08Slot *obj) {
    mapActorStandSteps[obj->mode](obj);
}

// .text:0x000704AC size:0xDC mapped:0x806AF540
void mapActor_stand_start(Rep0B08Slot *obj) {
    MENU->slots[obj->index].unkC0 = 1;
    mapActor_setAnim(obj->index, 1);
    obj->mode = 1;
}

// .text:0x000704A0 size:0xC mapped:0x806AF534
void mapActor_stand_idle(Rep0B08Slot *obj) {
    obj->mode = 2;
}

// .text:0x00070494 size:0xC mapped:0x806AF528
void mapActor_stand_idleUnused(Rep0B08Slot *obj) {
    obj->mode = 2;
}

// .text:0x0007045C size:0x38 mapped:0x806AF4F0
void mapActor_standCheckContact(Rep0B08Slot *obj) {
    mapActorStandCheckContactSteps[obj->mode](obj);
}

// .text:0x00070110 size:0x34C mapped:0x806AF1A4
void mapActor_standCheckContact_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 i;
    rep0B08EnableObj(obj);
    mapActor_setAnim(obj->index, 1);
    if (obj->unkCD == 1) {
        rep0B08LookAtPartner(obj, idx);
    }
    for (i = 1; i < 7; i++) {
        BOOL hit = mapActor_isTouching(idx, i);
        if (hit && i == 1 && challengeState[0x44F3] == 0) {
            obj->unkC4 = 2;
            obj->unkCB = i;
            rep0B08TransitionSlot(idx, 3);
            return;
        }
        if (hit && i >= 2 && i <= 6) {
            obj->unkCB = i;
            rep0B08TransitionSlot(idx, 4);
            return;
        }
        obj->unkCB = -1;
    }
    obj->mode = 1;
}

// .text:0x0006FE6C size:0x2A4 mapped:0x806AEF00
void mapActor_standCheckContact_update(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 i;
    if (obj->unkCD == 1) {
        rep0B08LookAtPartner(obj, idx);
    }
    for (i = 1; i < 7; i++) {
        BOOL hit = mapActor_isTouching(idx, i);
        if (hit && i == 1 && challengeState[0x44F3] == 0) {
            obj->unkC4 = 2;
            obj->unkCB = i;
            rep0B08TransitionSlot(idx, 3);
            return;
        }
        if (hit && i >= 2 && i <= 6) {
            obj->unkCB = i;
            rep0B08TransitionSlot(idx, 4);
            return;
        }
        obj->unkCB = -1;
    }
}

// .text:0x0006FE34 size:0x38 mapped:0x806AEEC8
void mapActor_waitForPlayer(Rep0B08Slot *obj) {
    mapActorWaitForPlayerSteps[obj->mode](obj);
}

// .text:0x0006FB0C size:0x328 mapped:0x806AEBA0
void mapActor_waitForPlayer_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    rep0B08EnableObj(obj);
    mapActor_setAnim(obj->index, 1);
    obj->unk34 = obj->unk4C;
    if (idx >= 2 && idx <= 6) {
        s32 b = mapActor_getNearbyHost(0);
        if (mapActor_isTalking(0) == 1 && b == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 2;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 2;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            obj->unkCB = 0;
        }
    } else {
        obj->unkCB = -1;
    }
    obj->mode = 1;
}

// .text:0x0006F88C size:0x280 mapped:0x806AE920
void mapActor_waitForPlayer_wait(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    if (idx >= 2 && idx <= 6) {
        s32 a = mapActor_isTalking(0);
        s32 b = mapActor_getNearbyHost(0);
        if (a == 1 && b == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 2;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 2;
        } else if (idx >= 2 && idx <= 6) {
            obj->unkCB = 0;
        }
    } else {
        obj->unkCB = -1;
    }
}

// .text:0x0006F78C size:0x100 mapped:0x806AE820
void mapActor_waitForPlayer_turnToPlayer(Rep0B08Slot *obj) {
    Rep0B08Slot *b = REP_SLOT(0);
    f32 r;
    obj->unk4C = (f32)atan2(-(b->pos.x - obj->pos.x),
                                      -(b->pos.z - obj->pos.z));
    r = wrapAngleRad(obj->unk34 - obj->unk4C);
    if ((r < 0.02 && r > 0.0f) || (r > -0.02 && r < 0.0f)) {
        obj->mode = 3;
    } else if (r < 0.0f) {
        obj->unk34 += 0.05235987901687622f;
    } else {
        obj->unk34 = obj->unk34 - 0.05235987901687622f;
    }
    obj->unk4C = obj->unk34;
}

// .text:0x0006F72C size:0x60 mapped:0x806AE7C0
void mapActor_waitForPlayer_untilPlayerLeaves(Rep0B08Slot *obj) {
    f32 dist = (f32)fabs(PSVECDistance((Vec *)REP_SLOT(0), (Vec *)obj));
    if (dist > 1.6f) {
        obj->mode = 1;
    }
}

// .text:0x0006F6F4 size:0x38 mapped:0x806AE788
void mapActor_wander(Rep0B08Slot *obj) {
    mapActorWanderSteps[obj->mode](obj);
}

// .text:0x0006F104 size:0x5F0 mapped:0x806AE198
void mapActor_wander_pickNode(Rep0B08Slot *obj) {
    s16 candidates[4];
    s32 count = 0;
    s32 idx;
    s32 other = MENU->slots[0].index;
    s32 j;
    s16 id;
    s16 pick;

    candidates[0] = candidates[1] = candidates[2] = candidates[3] = 0;
    idx = obj->index;
    rep0B08EnableObj(obj);
    for (j = 0; j < 4; j++) {
        id = challengeMapNodeLinks[MENU->slots[idx].unkB2][j];
        if (id != -1 && MENU->candidates[id]._6 == 0 &&
            MENU->candidates[id].kind != 7 && MENU->candidates[id].kind != 8) {
            candidates[count] = id;
            count++;
        }
    }
    pick = rand() % count;
    SLOTS[idx].unkB0 = candidates[pick];
    memcpy(&obj->unk74, &challengeMapNodePositions[SLOTS[idx].unkB0], 12);
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    obj->unkBA = 0xD;
    mapActor_updateMovement(idx);
    mapActor_setAnim(idx, 0);
    if (idx >= 2 && idx <= 6) {
        s32 slot = mapActor_getNearbyHost(0);
        if (mapActor_isTalking(0) == 1 && slot == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1 && challengeState[0x44F3] == 0) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            obj->unkCB = 0;
            return;
        }
        obj->unkCB = -1;
        obj->mode = 1;
    } else {
        obj->unkCB = -1;
        obj->mode = 1;
    }
}

// .text:0x0006ED30 size:0x3D4 mapped:0x806ADDC4
void mapActor_wander_walk(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    mapActor_updateMovement(idx);
    if (idx >= 2 && idx <= 6) {
        s32 b = mapActor_getNearbyHost(0);
        if (mapActor_isTalking(0) == 1 && b == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1 && challengeState[0x44F3] == 0) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            obj->unkCB = 0;
        } else {
            obj->unkCB = -1;
        }
    } else {
        obj->unkCB = -1;
    }
    if (obj->unk50 <= 0.0f) {
        obj->unkAE = obj->unkB2;
        obj->unkB2 = obj->unkB0;
        if (rand() % 100 < 10) {
            mapActor_setAnim(idx, 1);
            obj->unkA2 = rand() % 180 + 60;
            obj->mode = 2;
        } else {
            obj->mode = 0;
        }
    }
}

// .text:0x0006EA74 size:0x2BC mapped:0x806ADB08
void mapActor_wander_pause(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    s16 cd;
    if (idx >= 2 && idx <= 6) {
        s32 a = mapActor_isTalking(0);
        s32 b = mapActor_getNearbyHost(0);
        if (a == 1 && b == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1 && challengeState[0x44F3] == 0) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            obj->unkCB = 0;
        } else {
            obj->unkCB = -1;
        }
    } else {
        obj->unkCB = -1;
    }
    cd = obj->unkA2;
    obj->unkA2 = cd - 1;
    if (cd == 0) {
        obj->mode = 0;
    }
}

// .text:0x0006E88C size:0x1E8 mapped:0x806AD920
void mapActor_wander_facePlayer(Rep0B08Slot *obj) {
    Rep0B08Slot *b = REP_SLOT(0);
    f32 r;
    f32 t;
    f32 step;
    obj->unk4C = (f32)atan2(-(b->pos.x - obj->pos.x),
                                      -(b->pos.z - obj->pos.z));
    r = wrapAngleRad(obj->unk34 - obj->unk4C);
    t = (f32)fabs(r);
    if (t > 2.268928050994873f) {
        step = 1.5707963705062866f;
    } else if (t > 1.5707963705062866f) {
        step = 0.6981317400932312f;
    } else if (t > 0.6981317400932312f) {
        step = 0.3490658700466156f;
    } else if (t > 0.3490658700466156f) {
        step = 0.1745329350233078f;
    } else if (t > 0.1745329350233078f) {
        step = 0.0872664675116539f;
    } else if (t > 0.0872664675116539f) {
        step = 0.03490658476948738f;
    } else if (t > 0.03490658476948738f) {
        step = 0.01745329238474369f;
    } else if (t > 0.01745329238474369f) {
        step = 0.008726646192371845f;
    } else if (t < 0.01745329238474369f) {
        step = 0.0034906587097793818f;
    }
    if (!((r < 0.02 && r > 0.0f) || (r > -0.02 && r < 0.0f))) {
        if (r < 0.0f) {
            obj->unk34 += step;
        } else {
            obj->unk34 -= step;
        }
    }
    obj->unk4C = obj->unk34;
}

// .text:0x0006E880 size:0xC mapped:0x806AD914
void mapActor_wander_done(Rep0B08Slot *obj) {
    obj->mode = 4;
}

// .text:0x0006E848 size:0x38 mapped:0x806AD8DC
void mapActor_patrol(Rep0B08Slot *obj) {
    mapActorPatrolSteps[obj->mode](obj);
}

// .text:0x0006E1D0 size:0x678 mapped:0x806AD264
void mapActor_patrol_pickNode(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    s16 count;
    s16 pick;
    s16 chosen;
    s16 *row;

    rep0B08EnableObj(obj);
    count = lbl_2_data_3C20[idx - 2];
    row = lbl_2_data_3C2C[idx - 2];
    pick = rand() % count;
    if (obj->unkCF == -1) {
        obj->unkCF = 0;
        pick = 0;
    } else {
        chosen = row[pick];
        if (chosen == obj->unkB2) {
            pick ^= 1;
        }
    }
    chosen = row[pick];
    SLOTS[idx].unkB0 = chosen;
    memcpy(&obj->unk74, &challengeMapNodePositions[SLOTS[idx].unkB0], 12);
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    obj->unkBA = 0xD;
    mapActor_updateMovement(idx);
    mapActor_setAnim(idx, 0);
    if (idx >= 2 && idx <= 6) {
        s32 slot = mapActor_getNearbyHost(0);
        if (mapActor_isTalking(0) == 1 && slot == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 4;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            Rep0B08Menu **menu = (Rep0B08Menu **)&challengeState;

            if (((*menu)->slots[idx].unkB2 == chosen && (*menu)->slots[idx].unkB0 == chosen) ||
                ((*menu)->slots[idx].unkB2 == challengeMapOpponentNodes[idx - 2] && (*menu)->slots[idx].unkB0 == challengeMapOpponentNodes[idx - 2])) {
                if (obj->unk50 <= 0.01f) {
                    obj->unkA2 = 120;
                    mapActor_setAnim(idx, 1);
                    obj->unkBA = 9;
                    obj->unk50 = 0.0f;
                    obj->unk38 = 0.0f;
                    obj->unkCF = 0;
                    obj->mode = 2;
                    return;
                }
            }
            obj->unkCB = 0;
            obj->unkCF = -1;
            obj->mode = 0;
        }
    } else {
        obj->unkCB = -1;
        obj->mode = 1;
    }
}

// .text:0x0006DE54 size:0x37C mapped:0x806ACEE8
void mapActor_patrol_walk(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    mapActor_updateMovement(idx);
    if (idx >= 2 && idx <= 6) {
        s32 b = mapActor_getNearbyHost(0);
        if (mapActor_isTalking(0) == 1 && b == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 4;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 3;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            obj->unkCB = 0;
            obj->unkCF = -1;
            obj->mode = 0;
        }
    } else {
        obj->unkCB = -1;
    }
    if (obj->unk50 <= 0.0f) {
        obj->unkAE = obj->unkB2;
        obj->unkB2 = obj->unkB0;
        obj->unkA2 = 0x78;
        mapActor_setAnim(idx, 1);
        obj->unkBA = 9;
        obj->unk50 = 0.0f;
        obj->unk38 = 0.0f;
        obj->mode = 2;
    }
}

// .text:0x0006DB30 size:0x324 mapped:0x806ACBC4
void mapActor_patrol_pause(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    s32 other = MENU->slots[0].index;
    s16 timer;
    mapActor_updateMovement(idx);
    if (idx >= 2 && idx <= 6) {
        s32 b;
        // A no-op, but present in the original code.
        if (idx == 2) {
            idx = 2;
        }
        b = mapActor_getNearbyHost(0);
        if (mapActor_isTalking(0) == 1 && b == idx) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 4;
            return;
        }
    }
    if (mapActor_isTouching(idx, other)) {
        if (idx == 1) {
            mapActor_setAnim(idx, 1);
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->mode = 4;
            return;
        }
        if (idx >= 2 && idx <= 6) {
            if (SLOTS[idx].unkB2 == *lbl_2_data_3C2C[idx - 2]) {
                obj->unkCB = 0;
                obj->unkA2 = 120;
                obj->unkCF = 0;
            } else {
                obj->unkCB = 0;
                obj->unkCF = -1;
                obj->mode = 0;
            }
        }
    } else {
        obj->unkCB = -1;
    }
    timer = obj->unkA2;
    obj->unkA2 = timer - 1;
    if (timer == 0) {
        obj->mode = 0;
    }
}

// .text:0x0006D968 size:0x1C8 mapped:0x806AC9FC
void mapActor_patrol_turnToPlayer(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    Rep0B08Slot *b = REP_SLOT(0);
    f32 r;
    obj->unk4C = (f32)atan2(-(b->pos.x - obj->pos.x),
                                      -(b->pos.z - obj->pos.z));
    r = wrapAngleRad(obj->unk34 - obj->unk4C);
    if ((r < 0.02 && r > 0.0f) || (r > -0.02 && r < 0.0f)) {
        obj->mode = 4;
    } else if (r < 0.0f) {
        obj->unk34 += 0.05235987901687622f;
    } else {
        obj->unk34 = obj->unk34 - 0.05235987901687622f;
    }
    obj->unk4C = obj->unk34;
    if ((s8)MENU->slots[0].unkCD == 0) {
        obj->unkA2 = 0x78;
        mapActor_setAnim(idx, 1);
        obj->unkBA = 9;
        obj->unk50 = 0.0f;
        obj->unk38 = 0.0f;
        obj->mode = 2;
    }
}

// .text:0x0006D878 size:0xF0 mapped:0x806AC90C
void mapActor_patrol_waitTalkEnd(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    if (MENU->slots[0].unkCD == 0) {
        obj->unkA2 = 0x78;
        mapActor_setAnim(idx, 1);
        obj->unkBA = 9;
        obj->unk50 = 0.0f;
        obj->unk38 = 0.0f;
        obj->mode = 2;
    }
}

// .text:0x0006D840 size:0x38 mapped:0x806AC8D4
void mapActor_standFacingFront(Rep0B08Slot *obj) {
    mapActorStandFacingFrontSteps[obj->mode](obj);
}

// .text:0x0006D754 size:0xEC mapped:0x806AC7E8
void mapActor_standFacingFront_start(Rep0B08Slot *obj) {
    MENU->slots[obj->index].unkC0 = 1;
    mapActor_setAnim(obj->index, 1);
    obj->unk4C = 0.0f;
    obj->unk34 = 0.0f;
    obj->mode = 1;
}

// .text:0x0006D748 size:0xC mapped:0x806AC7DC
void mapActor_standFacingFront_idle(Rep0B08Slot *obj) {
    obj->mode = 1;
}

// .text:0x0006D710 size:0x38 mapped:0x806AC7A4
void mapActor_win(Rep0B08Slot *obj) {
    mapActorWinSteps[obj->mode](obj);
}

// .text:0x0006D5D4 size:0x13C mapped:0x806AC668
void mapActor_win_start(Rep0B08Slot *obj) {
    s32 n = obj->index;
    MENU->slots[n].unkC0 = 1;
    if (obj->unk84 == 0) {
        playMenuSound(lbl_2_data_3C40[challengeState[0x441C]]);
    } else if (obj->unk84 == 1) {
        playMenuSound(lbl_2_data_3C40[6]);
    }
    obj->unk34 = 0.0f;
    obj->unk4C = 0.0f;
    mapActor_setAnim(obj->index, 2);
    obj->mode = 1;
}

// .text:0x0006D4F8 size:0xDC mapped:0x806AC58C
void mapActor_win_waitAnim(Rep0B08Slot *obj) {
    if (mapModels_isActorAnimAtStart(obj->unk84)) {
        mapActor_setAnim(obj->index, 5);
        obj->unkA2 = 0x1E;
        obj->mode = 2;
    }
}

// .text:0x0006D4E8 size:0x10 mapped:0x806AC57C
void mapActor_win_loop(Rep0B08Slot *obj) {
    obj->unkA2 -= 1;
}

// .text:0x0006D4B0 size:0x38 mapped:0x806AC544
void mapActor_lose(Rep0B08Slot *obj) {
    mapActorLoseSteps[obj->mode](obj);
}

// .text:0x0006D374 size:0x13C mapped:0x806AC408
void mapActor_lose_start(Rep0B08Slot *obj) {
    s32 n = obj->index;
    MENU->slots[n].unkC0 = 1;
    if (obj->unk84 == 0) {
        playMenuSound(lbl_2_data_3C5C[challengeState[0x441C]]);
    } else if (obj->unk84 == 1) {
        playMenuSound(lbl_2_data_3C5C[6]);
    }
    obj->unk34 = 0.0f;
    obj->unk4C = 0.0f;
    mapActor_setAnim(obj->index, 3);
    obj->mode = 1;
}

// .text:0x0006D298 size:0xDC mapped:0x806AC32C
void mapActor_lose_waitAnim(Rep0B08Slot *obj) {
    if (mapModels_isActorAnimAtStart(obj->unk84)) {
        mapActor_setAnim(obj->index, 6);
        obj->unkA2 = 0x1E;
        obj->mode = 2;
    }
}

// .text:0x0006D288 size:0x10 mapped:0x806AC31C
void mapActor_lose_loop(Rep0B08Slot *obj) {
    obj->unkA2 -= 1;
}

// .text:0x0006D250 size:0x38 mapped:0x806AC2E4
void mapActor_tie(Rep0B08Slot *obj) {
    mapActorTieSteps[obj->mode](obj);
}

// .text:0x0006D164 size:0xEC mapped:0x806AC1F8
void mapActor_tie_start(Rep0B08Slot *obj) {
    MENU->slots[obj->index].unkC0 = 1;
    obj->unk34 = 0.0f;
    obj->unk4C = 0.0f;
    mapActor_setAnim(obj->index, 4);
    obj->mode = 1;
}

// .text:0x0006D088 size:0xDC mapped:0x806AC11C
void mapActor_tie_waitAnim(Rep0B08Slot *obj) {
    if (mapModels_isActorAnimAtStart(obj->unk84)) {
        mapActor_setAnim(obj->index, 7);
        obj->unkA2 = 0x1E;
        obj->mode = 2;
    }
}

// .text:0x0006D078 size:0x10 mapped:0x806AC10C
void mapActor_tie_loop(Rep0B08Slot *obj) {
    obj->unkA2 -= 1;
}

// .text:0x0006D040 size:0x38 mapped:0x806AC0D4
void mapActor_walkBack(Rep0B08Slot *obj) {
    mapActorWalkBackSteps[obj->mode](obj);
}

// .text:0x0006CDD4 size:0x26C mapped:0x806ABE68
void mapActor_walkBack_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    rep0B08EnableObj(obj);
    memcpy(&obj->unk74, &challengeMapNodePositions[MENU->slots[0].unkB0], 12);
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    obj->unkBA = 0xC;
    mapActor_updateMovement(idx);
    mapActor_setAnim(idx, 0);
    obj->mode = 1;
}

// .text:0x0006CCB8 size:0x11C mapped:0x806ABD4C
void mapActor_walkBack_walk(Rep0B08Slot *obj) {
    s32 i;
    mapActor_updateMovement(obj->index);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->unkC4 = 1;
        for (i = 0; i < 4; i++) {
            if (MENU->slots[0].unkB0 == challengeMapNodeLinks[MENU->slots[0].unkB2][i]) {
                challengeState[0x4448] = i;
            }
        }
        MENU->slots[0].unkB2 = MENU->slots[0].unkB0;
        obj->mode = 2;
    }
}

// .text:0x0006CBB0 size:0x108 mapped:0x806ABC44
void mapActor_walkBack_stop(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    mapActor_updateMovement(idx);
    rep0B08CheckAnimCue(obj);
    if (obj->unk38 <= 0.0f) {
        rep0B08TransitionSlot(idx, 3);
    }
}

// .text:0x0006CB78 size:0x38 mapped:0x806ABC0C
void mapActor_appearByPlayer(Rep0B08Slot *obj) {
    mapActorAppearByPlayerSteps[obj->mode](obj);
}

// .text:0x0006C988 size:0x1F0 mapped:0x806ABA1C
void mapActor_appearByPlayer_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    f32 tmp[3];
    f32 v[3];
    Mtx mtx;
    f32 r;
    Rep0B08Menu *menu;
    rep0B08EnableSlot(idx);
    menu = MENU;
    PSVECSubtract(&challengeMapNodePositions[menu->slots[0].unkB0],
                  &challengeMapNodePositions[menu->slots[0].unkAE],
                  (Vec *)tmp);
    PSVECScale((Vec *)tmp, 0.5f, (Vec *)tmp);
    PSMTXRotRad(mtx, 'Y', menu->slots[0].unk4C);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = -1.2000000476837158f;
    PSMTXMultVec(mtx, (Vec *)v, (Vec *)v);
    PSVECAdd((Vec *)tmp, (Vec *)v, (Vec *)tmp);
    memcpy(obj, &challengeMapNodePositions[MENU->slots[0].unkAE], 12);
    PSVECAdd((Vec *)obj, (Vec *)tmp, (Vec *)obj);
    mapActor_setAnim(obj->index, 1);
    r = (f32)atan2(-(menu->slots[0].pos.x - obj->pos.x),
                   -(menu->slots[0].pos.z - obj->pos.z));
    obj->unk4C = r;
    fn_2_46C88(obj->index, 0);
    obj->mode = 1;
}

// .text:0x0006C97C size:0xC mapped:0x806ABA10
void mapActor_appearByPlayer_idle(Rep0B08Slot *obj) {
    obj->mode = 2;
}

// .text:0x0006C970 size:0xC mapped:0x806ABA04
void mapActor_appearByPlayer_idle2(Rep0B08Slot *obj) {
    obj->mode = 2;
}

// .text:0x0006C938 size:0x38 mapped:0x806AB9CC
void mapActor_runAway(Rep0B08Slot *obj) {
    mapActorRunAwaySteps[obj->mode](obj);
}

// .text:0x0006C5E0 size:0x358 mapped:0x806AB674
void mapActor_runAway_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    Rep0B08Slot *slot = REP_SLOT(idx);
    Vec tmp;
    s32 flag;
    rep0B08EnableSlot(idx);
    obj->unkBA = 0xB;
    if (challengeState[0x4439] == 1) {
        memcpy(&obj->unk74, &challengeMapNodePositions[40], 12);
        flag = 1;
    } else if (obj->pos.x > challengeMapNodePositions[40].x &&
               obj->pos.z > challengeMapNodePositions[40].z) {
        memcpy(&obj->unk74, &challengeMapNodePositions[42], 12);
        flag = 0;
    } else {
        memcpy(&obj->unk74, &challengeMapNodePositions[40], 12);
        flag = 1;
    }
    slot = REP_SLOT(idx);
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    mapActor_setAnim(idx, 0);
    if (ANIM->unk197843 == 0) {
        tmp.x = 2.0f * obj->pos.x;
        tmp.y = 2.0f * (0.3f + obj->pos.y);
        tmp.z = 2.0f * obj->pos.z;
        mapObject_placeAt(0x1C, &tmp, 0.0f);
        mapObject_setState(0x1C, 0xA);
        fn_2_8F73C(0x1C, 1);
    }
    if (flag == 1) {
        obj->mode = 1;
    } else {
        obj->mode = 2;
    }
}

// .text:0x0006C348 size:0x298 mapped:0x806AB3DC
void mapActor_runAway_firstLeg(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    mapActor_updateMovement(idx);
    if (obj->unk50 <= 0.0f) {
        if (challengeState[0x4439] == 1) {
            obj->unkBA = 4;
            obj->unkC4 = 1;
            obj->mode = 3;
        } else {
            memcpy(&obj->unk74, &challengeMapNodePositions[42], 12);
            mapActor_setTarget(idx, 0.2f + obj->unk74, 0.5f + obj->unk7C);
            mapActor_setAnim(idx, 0);
            obj->mode = 2;
        }
    }
}

// .text:0x0006C2E8 size:0x60 mapped:0x806AB37C
void mapActor_runAway_lastLeg(Rep0B08Slot *obj) {
    mapActor_updateMovement(obj->index);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->unkC4 = 1;
        obj->mode = 3;
    }
}

// .text:0x0006C2C4 size:0x24 mapped:0x806AB358
void mapActor_runAway_end(void) {
    challengeState[0x442F] = 0;
    rep0B08TransitionSlot(1, 0);
}

// .text:0x0006C28C size:0x38 mapped:0x806AB320
void mapActor_greetPlayer(Rep0B08Slot *obj) {
    mapActorGreetPlayerSteps[obj->mode](obj);
}

// .text:0x0006C190 size:0xFC mapped:0x806AB224
void mapActor_greetPlayer_start(Rep0B08Slot *obj) {
    MENU->slots[obj->index].unkC0 = 1;
    mapActor_setAnim(obj->index, 1);
    obj->unk34 = obj->unk4C;
    fn_2_46C88(challengeState[0x441E], 0);
    obj->mode = 1;
}

// .text:0x0006C120 size:0x70 mapped:0x806AB1B4
void mapActor_greetPlayer_waitForPlayer(Rep0B08Slot *obj) {
    f32 dist = (f32)fabs(PSVECDistance((Vec *)REP_SLOT(0), (Vec *)obj));
    if (dist < 1.6f && dist != 0.0f) {
        obj->mode = 2;
    }
}

// .text:0x0006C020 size:0x100 mapped:0x806AB0B4
void mapActor_greetPlayer_turnToPlayer(Rep0B08Slot *obj) {
    Rep0B08Slot *b = REP_SLOT(0);
    f32 r;
    obj->unk4C = (f32)atan2(-(b->pos.x - obj->pos.x),
                                      -(b->pos.z - obj->pos.z));
    r = wrapAngleRad(obj->unk34 - obj->unk4C);
    if ((r < 0.02 && r > 0.0f) || (r > -0.02 && r < 0.0f)) {
        obj->mode = 3;
    } else if (r < 0.0f) {
        obj->unk34 += 0.05235987901687622f;
    } else {
        obj->unk34 = obj->unk34 - 0.05235987901687622f;
    }
    obj->unk4C = obj->unk34;
}

// .text:0x0006BFC0 size:0x60 mapped:0x806AB054
void mapActor_greetPlayer_untilPlayerLeaves(Rep0B08Slot *obj) {
    f32 dist = (f32)fabs(PSVECDistance((Vec *)REP_SLOT(0), (Vec *)obj));
    if (dist > 1.6f) {
        obj->mode = 1;
    }
}

// .text:0x0006BF88 size:0x38 mapped:0x806AB01C
void mapActor_fadeIn(Rep0B08Slot *obj) {
    mapActorFadeInSteps[obj->mode](obj);
}

// .text:0x0006BE80 size:0x108 mapped:0x806AAF14
void mapActor_fadeIn_start(Rep0B08Slot *obj) {
    MENU->slots[obj->index].unkC0 = 0;
    mapActor_setAnim(obj->index, 1);
    MENU->slots[obj->index].unkCA = 0xFF;
    obj->unk8C = 0.0f;
    obj->mode = 1;
}

// .text:0x0006BDE0 size:0xA0 mapped:0x806AAE74
void mapActor_fadeIn_update(Rep0B08Slot *obj) {
    s32 v;
    MENU->slots[obj->index].unkC0 = 1;
    obj->unk8C += 0.1;
    v = (s32)(256.0f * obj->unk8C);
    if (v < 0xFF) {
        MENU->slots[obj->index].unkCA = v;
    } else {
        MENU->slots[obj->index].unkCA = 0xFF;
        obj->mode = 2;
    }
}

// .text:0x0006BDD4 size:0xC mapped:0x806AAE68
void mapActor_fadeIn_done(Rep0B08Slot *obj) {
    obj->mode = 2;
}

// .text:0x0006BD9C size:0x38 mapped:0x806AAE30
void mapActor_fadeInOnMenu(Rep0B08Slot *obj) {
    mapActorFadeInOnMenuSteps[obj->mode](obj);
}

// .text:0x0006BCAC size:0xF0 mapped:0x806AAD40
void mapActor_fadeInOnMenu_start(Rep0B08Slot *obj) {
    mapActor_setVisible(obj->index, 0);
    mapActor_restartAnim(obj->index, 9);
    obj->unk4C = 0.0f;
    obj->unk34 = 0.0f;
    mapActor_setAlpha(obj->index, 0xFF);
    obj->unk8C = 0.0f;
    obj->mode = 1;
}

// .text:0x0006BC0C size:0xA0 mapped:0x806AACA0
void mapActor_fadeInOnMenu_update(Rep0B08Slot *obj) {
    s32 v;
    MENU->slots[obj->index].unkC0 = 1;
    obj->unk8C += 0.1;
    v = (s32)(256.0f * obj->unk8C);
    if (v < 0xFF) {
        MENU->slots[obj->index].unkCA = v;
    } else {
        MENU->slots[obj->index].unkCA = 0xFF;
        obj->mode = 2;
    }
}

// .text:0x0006BC00 size:0xC mapped:0x806AAC94
void mapActor_fadeInOnMenu_done(Rep0B08Slot *obj) {
    obj->mode = 2;
}

// .text:0x0006BBC8 size:0x38 mapped:0x806AAC5C
void mapActor_fadeOut(Rep0B08Slot *obj) {
    mapActorFadeOutSteps[obj->mode](obj);
}

// .text:0x0006BB7C size:0x4C mapped:0x806AAC10
void mapActor_fadeOut_start(Rep0B08Slot *obj) {
    MENU->slots[obj->index].unkC0 = 1;
    MENU->slots[obj->index].unkCA = 0xFF;
    obj->unk8C = 1.0f;
    obj->mode = 1;
}

// .text:0x0006BAD8 size:0xA4 mapped:0x806AAB6C
void mapActor_fadeOut_update(Rep0B08Slot *obj) {
    s32 v;
    obj->unk8C = (f32)(obj->unk8C - 0.1);
    v = (s32)(255.0f * obj->unk8C);
    if (v > 1) {
        MENU->slots[obj->index].unkCA = v;
    } else {
        MENU->slots[obj->index].unkCA = 0;
        MENU->slots[obj->index].unkC0 = 0;
        obj->mode = 2;
    }
}

// .text:0x0006BAAC size:0x2C mapped:0x806AAB40
void mapActor_fadeOut_hidden(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    MENU->slots[idx].unkCA = 0xFF;
    obj->mode = 3;
}

// .text:0x0006BA50 size:0x5C mapped:0x806AAAE4
void mapActor_fadeOut_resetLighting(Rep0B08Slot *obj) {
    GXColor color = *(GXColor *)&inputParams[0x28];
    color.a = 0xFF;
    adjustLightingParams(0, color);
    obj->mode = 2;
}

// .text:0x0006BA18 size:0x38 mapped:0x806AAAAC
void mapActor_jumpIntoWarp(Rep0B08Slot *obj) {
    mapActorJumpIntoWarpSteps[obj->mode](obj);
}

// .text:0x0006B744 size:0x2D4 mapped:0x806AA7D8
void mapActor_jumpIntoWarp_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    Vec tmp;
    rep0B08EnableSlot(idx);
    obj->unkBA = 0xC;
    obj->unkD0 = 1;
    obj->unk90 = 0.0f;
    obj->pos.y = 0.0f;
    if (SLOTS[idx].unkB0 == 0x30) {
        memcpy(&tmp, &challengeMapObjectPlacements[25].pos, 12);
        PSVECScale(&tmp, 0.5f, &tmp);
        memcpy(&obj->unk74, &tmp, 12);
    } else {
        memcpy(&tmp, &challengeMapObjectPlacements[26].pos, 12);
        PSVECScale(&tmp, 0.5f, &tmp);
        memcpy(&obj->unk74, &tmp, 12);
    }
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    mapActor_setAnim(idx, 8);
    obj->mode = 1;
}

// .text:0x0006B620 size:0x124 mapped:0x806AA6B4
void mapActor_jumpIntoWarp_move(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    mapActor_updateMovement(idx);
    mapActor_updateJump(idx, 1.5f);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->unkC4 = 1;
        obj->mode = 2;
    }
}

// .text:0x0006B4FC size:0x124 mapped:0x806AA590
void mapActor_jumpIntoWarp_land(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    mapActor_updateJump(idx, 1.5f);
    if (obj->unkD0 == 0) {
        rep0B08TransitionSlot(idx, 0);
    }
}

// .text:0x0006B4C4 size:0x38 mapped:0x806AA558
void mapActor_jumpOutOfWarp(Rep0B08Slot *obj) {
    mapActorJumpOutOfWarpSteps[obj->mode](obj);
}

// .text:0x0006B238 size:0x28C mapped:0x806AA2CC
void mapActor_jumpOutOfWarp_start(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    rep0B08EnableSlot(idx);
    obj->unkBA = 0xE;
    obj->unkD0 = 1;
    obj->unk90 = 0.0f;
    obj->pos.y = 0.0f;
    if (SLOTS[idx].unkB0 == 0x30) {
        memcpy(&obj->unk74, &challengeMapNodePositions[50], 12);
    } else {
        memcpy(&obj->unk74, &challengeMapNodePositions[18], 12);
    }
    mapActor_setTarget(idx, obj->unk74, obj->unk7C);
    mapActor_setAnim(idx, 8);
    obj->mode = 1;
}

// .text:0x0006B120 size:0x118 mapped:0x806AA1B4
void mapActor_jumpOutOfWarp_move(Rep0B08Slot *obj) {
    s32 idx = obj->index;
    mapActor_updateMovement(idx);
    mapActor_updateJump(idx, 0.0f);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->mode = 2;
    }
}

// .text:0x0006B024 size:0xFC mapped:0x806AA0B8
void mapActor_jumpOutOfWarp_land(Rep0B08Slot *obj) {
    mapActor_updateJump(obj->index, 0.0f);
    if (obj->unkD0 == 0) {
        obj->unkC4 = 1;
    }
}

// .text:0x0006AFD4 size:0x50 mapped:0x806AA068
s32 mapActor_takeResult(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    if (slot->unkC4 == 1) {
        slot->unkC4 = 0;
        return 1;
    }
    if (slot->unkC4 == 2) {
        slot->unkC4 = 0;
        return 2;
    }
    return 0;
}

// .text:0x0006AF9C size:0x38 mapped:0x806AA030
BOOL mapActor_hasLanded(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    if (slot->unkD0 == 0) {
        slot->unkD0 = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x0006AF80 size:0x1C mapped:0x806AA014
void mapActor_setResult(s32 idx, u8 val) {
    MENU->slots[idx].unkC4 = val;
}

// .text:0x0006AE08 size:0x178 mapped:0x806A9E9C
void mapActors_init(void) {
    Rep0B08Slot *slot;
    s32 i;
    for (i = 0; i < 8; i++) {
        slot = REP_SLOT(i);
        memset(slot, 0, 0xD8);
        slot->index = i;
        slot->unk84 = i;
        slot->unk8C = 0.0f;
        slot->unkB6 = 10;
        slot->unk40 = 0.0003f * (f32)slot->unkB6 + 0.1f;
        slot->unkB8 = 10;
        slot->unkB7 = 15;
        slot->unk44 = slot->unk40 / (f32)slot->unkB7;
        slot->unkBB = 0;
        slot->unkC0 = 0;
        slot->unk96 = i;
        slot->unk98 = -1;
        slot->unkBC = 1;
        slot->state = 0;
        slot->mode = 0;
        slot->unkC6 = -1;
        slot->unkC4 = 0;
        slot->unkC5 = 0;
        slot->unk88 = 0.0f;
        slot->unkC1 = 0;
        slot->unkBA = 12;
        slot->unkAC = 0;
        slot->unkCA = 0xFF;
        slot->unkCB = -1;
        slot->unkCC = -1;
    }
}

// .text:0x0006ACF4 size:0x114 mapped:0x806A9D88
void mapActors_reset(void) {
    Rep0B08Slot *slot;
    s32 i;
    for (i = 0; i < 8; i++) {
        slot = REP_SLOT(i);
        slot->index = i;
        slot->unk84 = i;
        slot->unk8C = 0.0f;
        slot->unkB6 = 10;
        slot->unk40 = 0.0003f * (f32)slot->unkB6 + 0.1f;
        slot->unkB8 = 10;
        slot->unkB7 = 15;
        slot->unk44 = slot->unk40 / (f32)slot->unkB7;
        slot->unkBB = 0;
        slot->unkC0 = 0;
        slot->unk96 = i;
        slot->unk98 = -1;
        slot->unkBC = 1;
        slot->state = 0;
        slot->mode = 0;
        slot->unkC6 = -1;
        slot->unkC4 = 0;
        slot->unkC5 = 0;
        slot->unk88 = 0.0f;
        slot->unkC1 = 0;
        slot->unkAC = 0;
        slot->unkCA = 0xFF;
        slot->unkCB = -1;
        slot->unkCC = -1;
    }
}

// .text:0x0006ACF0 size:0x4 mapped:0x806A9D84
void mapActors_emptyStub(void) {
    return;
}

// .text:0x0006ABFC size:0xF4 mapped:0x806A9C90
void mapActor_placeAtNode(s32 idx, s32 which) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    if (idx < 2) {
        memcpy(slot, &challengeMapNodePositions[which], 12);
    } else if (idx >= 2 && idx <= 6) {
        memcpy(slot, &challengeMapNodePositions[which], 12);
    } else {
        memcpy(slot, &lbl_2_data_3150[idx - 7], 12);
    }
    slot->unk0C = 0.0f;
    slot->unk10 = 0.0f;
    slot->unk14 = 0.0f;
    slot->unk18 = 0.0f;
    slot->unk1C = 0.0f;
    slot->unk20 = 0.0f;
    slot->unk6C = slot->pos.x;
    slot->unk70 = slot->pos.z;
    slot->unk38 = 0.0f;
    slot->unkBB = 0;
    {
        f32 v = slot->unk4C;
        slot->unk34 = v;
        slot->unk30 = v;
    }
}

// .text:0x0006AB3C size:0xC0 mapped:0x806A9BD0
void mapActor_placeFacingCenter(s32 idx, const void *src, f32 angle) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    memcpy(slot, src, 12);
    slot->unk0C = 0.0f;
    slot->unk10 = 0.0f;
    slot->unk14 = 0.0f;
    slot->unk18 = 0.0f;
    slot->unk1C = 0.0f;
    slot->unk20 = 0.0f;
    slot->unk30 = angle;
    slot->unk6C = slot->pos.x;
    slot->unk70 = slot->pos.z;
    slot->unk38 = 0.0f;
    slot->unkBB = 0;
    {
        f32 nx = -slot->pos.x;
        f32 nz = -slot->pos.z;
        f32 heading = atan2(-nx, -nz);
        slot->unk34 = heading;
        slot->unk30 = heading;
    }
}

// .text:0x0006AABC size:0x80 mapped:0x806A9B50
void mapActor_placeAt(s32 idx, const void *src) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    memcpy(slot, src, 12);
    slot->unk0C = 0.0f;
    slot->unk10 = 0.0f;
    slot->unk14 = 0.0f;
    slot->unk18 = 0.0f;
    slot->unk1C = 0.0f;
    slot->unk20 = 0.0f;
    slot->unk6C = slot->pos.x;
    slot->unk70 = slot->pos.z;
    slot->unk38 = 0.0f;
    slot->unkBB = 0;
}

// .text:0x0006AAB8 size:0x4 mapped:0x806A9B4C
void mapActors_emptyStub2(void) {
    return;
}

// .text:0x0006A87C size:0x23C mapped:0x806A9910
void mapActor_debugUpdatePlayer(void) {
    MENU->slots[0].unkBB = 0;
    mapActor_debugMovePlayerWithStick();
    mapActor_applyPlayerSpeed();
}

// .text:0x0006A708 size:0x174 mapped:0x806A979C
void mapActor_debugMovePlayerWithStick(void) {
    Rep0B08Slot *slot = REP_SLOT(0);
    Vec tmp;
    Vec v;
    memcpy(&tmp, slot, sizeof(Vec));
    PSVECSubtract(&tmp, &mapActorDebugPrevPos, &v);
    v.x *= -1.0f;
    v.z *= -1.0f;
    tmp.x += (s8)g_PadInput[(s8)ANIM->unk197863 * 0x20 + 0x10] / 768.0f;
    tmp.z += (s8)g_PadInput[(s8)ANIM->unk197863 * 0x20 + 0x11] / 768.0f;
    if (v.x != 0.0f || v.z != 0.0f) {
        mapActorDebugHeading = atan2Safe(v.z, v.x);
    }
    memcpy(&mapActorDebugPrevPos, slot, sizeof(Vec));
    slot->pos.x = tmp.x;
    slot->pos.y = tmp.y;
    slot->pos.z = tmp.z;
    slot->unk4C = mapActorDebugHeading;
}

// .text:0x0006A628 size:0xE0 mapped:0x806A96BC
void mapActor_applyPlayerSpeed(void) {
    Rep0B08Menu *menu = MENU;
    Mtx mtx;
    f32 vec[3];
    if (!(menu->slots[0].unk38 <= 0.0f)) {
        PSMTXRotRad(mtx, 'Y', menu->slots[0].unk4C);
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = -menu->slots[0].unk38;
        PSMTXMultVec(mtx, (Vec *)vec, (Vec *)vec);
        menu->slots[0].unk18 = vec[0];
        menu->slots[0].unk20 = vec[2];
        menu->slots[0].pos.x += menu->slots[0].unk18;
        menu->slots[0].pos.z += menu->slots[0].unk20;
    }
    menu->slots[0].unk0C = menu->slots[0].pos.x;
    menu->slots[0].unk14 = menu->slots[0].pos.z;
    if (menu->slots[0].unk38 == 0.0f) {
        menu->slots[0].unk24 = 0.0f;
        menu->slots[0].unk2C = 0.0f;
    }
}

// .text:0x0006A5A8 size:0x80 mapped:0x806A963C
void mapActor_stopHere(s32 idx) {
    SLOTS[idx].unk0C = SLOTS[idx].pos.x;
    SLOTS[idx].unk10 = SLOTS[idx].pos.y;
    SLOTS[idx].unk14 = SLOTS[idx].pos.z;
    SLOTS[idx].unk18 = 0.0f;
    SLOTS[idx].unk1C = 0.0f;
    SLOTS[idx].unk20 = 0.0f;
    SLOTS[idx].unk38 = 0.0f;
    SLOTS[idx].unk50 = 0.0f;
}

// .text:0x0006A450 size:0x158 mapped:0x806A94E4
void mapActor_setTarget(s32 idx, f32 x, f32 z) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    f32 dx;
    f32 dz;
    slot->unk0C = x;
    slot->unk14 = z;
    dx = x - slot->pos.x;
    dz = z - slot->pos.z;
    if (dx == 0.0f && dz == 0.0f) {
        slot->unk38 = 0.0f;
        slot->unk50 = 0.0f;
    } else {
        slot->unk50 = dolsqrtf2(dx * dx + dz * dz);
    }
    slot->unkBB = 1;
}

// .text:0x00069E1C size:0x634 mapped:0x806A8EB0
void mapActor_updateMovement(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    Mtx mtx;
    Vec v;
    f32 r;
    f32 a;
    f32 step;
    f32 dx;
    f32 dz;
    f32 len;
    s16 ang1;
    s16 ang2;
    u8 kind;
    if (slot->unk50 > 0.0f) {
        ang1 = radToSAng(slot->unk4C);
        ang2 = radToSAng(slot->unk54);
        sAngDistance(ang1, ang2);
        slot->unkBC = 0;
        slot->unkBD = 0;
        if (slot->unk9E < 0x7FFE) {
            slot->unk9E = slot->unk9E + 1;
        } else {
            slot->unk9E = 0x7FFF;
        }
    } else {
        slot->unkBC = 1;
        if (slot->unk9E > 0x2D) {
            slot->unk9E = 0x2D;
        }
        if (slot->unk9E != 0) {
            slot->unk9E--;
        }
    }
    switch (slot->unkBA) {
    case 0:
        mapActor_accelerate(idx);
        break;
    case 1:
    case 5:
        slot->unk38 = slot->unk38 - 0.0005f;
        break;
    case 2:
    case 6:
        slot->unk38 = slot->unk38 - 0.001f;
        break;
    case 3:
    case 7:
        slot->unk38 = slot->unk38 - 0.002f;
        break;
    case 4:
    case 8:
        slot->unkBA += 0x14;
        break;
    case 24:
    case 28:
        slot->unk38 = slot->unk38 - 0.005f;
        break;
    case 9:
        slot->unk38 = 0.0f;
        break;
    case 10:
        slot->unk38 = 0.08f;
        break;
    case 11:
        slot->unk38 = 0.12f;
        break;
    case 12:
        if (idx == 0) {
            kind = challengeState[0x441C];
            slot->unk38 = lbl_2_data_3F44[kind];
        } else {
            slot->unk38 = 0.04f;
        }
        break;
    case 13:
        slot->unk38 = 0.012f;
        break;
    case 14:
        slot->unk38 = 0.025f;
        break;
    default:
        break;
    }
    if (slot->unk38 <= 0.0f) {
        slot->unk38 = 0.0f;
    }
    slot->unk50 = slot->unk50 - slot->unk38;
    dx = slot->pos.x - slot->unk0C;
    dz = slot->pos.z - slot->unk14;
    {
        f32 squaredX = dx * dx;
        f32 squaredZ = dz * dz;
        len = dolsqrtf2(squaredX + squaredZ);
    }
    if (len < slot->unk38) {
        slot->unk50 = -1.0f;
    }
    if (!(slot->unk38 <= 0.0f)) {
        if (slot->unkBA != 4 && slot->unkBA != 0x18 && slot->unk50 > 0.0f) {
            slot->unk4C = atan2(-(slot->unk0C - slot->pos.x),
                                         -(slot->unk14 - slot->pos.z));
        }
        PSMTXRotRad(mtx, 'Y', slot->unk34);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -slot->unk38;
        PSMTXMultVec(mtx, &v, &v);
        slot->unk18 = v.x;
        slot->unk20 = v.z;
        slot->pos.x = slot->pos.x + slot->unk18;
        slot->pos.z = slot->pos.z + slot->unk20;
        if (slot->unkBA != 4 && slot->unkBA != 0x18 && slot->unk50 > 0.0f) {
            slot->unk4C = atan2(-(slot->unk0C - slot->pos.x),
                                         -(slot->unk14 - slot->pos.z));
            r = wrapAngleRad(slot->unk34 - slot->unk4C);
            a = fabs(r);
            if (a > 2.268928050994873f) {
                step = 1.5707964f;
            } else if (a > 1.5707964f) {
                step = 0.6981317400932312f;
            } else if (a > 0.6981317400932312f) {
                step = 0.3490658700466156f;
            } else if (a > 0.3490658700466156f) {
                step = 0.1745329350233078f;
            } else if (a > 0.1745329350233078f) {
                step = 0.0872664675116539f;
            } else if (a > 0.0872664675116539f) {
                step = 0.03490658476948738f;
            } else if (a > 0.03490658476948738f) {
                step = 0.01745329238474369f;
            } else if (a > 0.01745329238474369f) {
                step = 0.008726646192371845f;
            } else if (a < 0.01745329238474369f) {
                step = 0.0034906587097793818f;
            }
            if (!((r < 0.02 && r > 0.0f) || (r > -0.02 && r < 0.0f))) {
                if (r < 0.0f) {
                    slot->unk34 = slot->unk34 + step;
                } else {
                    slot->unk34 = slot->unk34 - step;
                }
            }
            slot->unk4C = slot->unk34;
        }
    }
    if (slot->unk38 == 0.0f && slot->unkBD == 0) {
        slot->unkBC = 1;
    }
}

// .text:0x000699D4 size:0x448 mapped:0x806A8A68
void mapActor_turnToTarget(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    Mtx mtx;
    Vec v;
    f32 r;
    f32 a;
    f32 step;
    f32 dx;
    f32 dz;
    f32 len;
    if (slot->unk38 <= 0.0f) {
        slot->unk38 = 0.0f;
    }
    slot->unk50 = slot->unk50 - slot->unk38;
    dx = slot->pos.x - slot->unk0C;
    dz = slot->pos.z - slot->unk14;
    {
        f32 squaredX = dx * dx;
        f32 squaredZ = dz * dz;
        len = dolsqrtf2(squaredX + squaredZ);
    }
    if (len < slot->unk38) {
        slot->unk50 = -1.0f;
    }
    if (slot->unkBA != 4 && slot->unkBA != 0x18 && slot->unk50 > 0.0f) {
        slot->unk4C = atan2(-(slot->unk0C - slot->pos.x),
                                     -(slot->unk14 - slot->pos.z));
    }
    PSMTXRotRad(mtx, 'Y', slot->unk34);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    PSMTXMultVec(mtx, &v, &v);
    slot->unk18 = v.x;
    slot->unk20 = v.z;
    slot->pos.x = slot->pos.x + slot->unk18;
    slot->pos.z = slot->pos.z + slot->unk20;
    if (slot->unkBA != 4 && slot->unkBA != 0x18 && slot->unk50 > 0.0f) {
        slot->unk4C = atan2(-(slot->unk0C - slot->pos.x),
                                     -(slot->unk14 - slot->pos.z));
        r = wrapAngleRad(slot->unk34 - slot->unk4C);
        a = fabs(r);
        if (a > 2.268928050994873f) {
            step = 1.5707964f;
        } else if (a > 1.5707964f) {
            step = 0.6981317400932312f;
        } else if (a > 0.6981317400932312f) {
            step = 0.3490658700466156f;
        } else if (a > 0.3490658700466156f) {
            step = 0.1745329350233078f;
        } else if (a > 0.1745329350233078f) {
            step = 0.0872664675116539f;
        } else if (a > 0.0872664675116539f) {
            step = 0.03490658476948738f;
        } else if (a > 0.03490658476948738f) {
            step = 0.01745329238474369f;
        } else if (a > 0.01745329238474369f) {
            step = 0.008726646192371845f;
        } else if (a < 0.01745329238474369f) {
            step = 0.0034906587097793818f;
        }
        if (!((r < 0.02 && r > 0.0f) || (r > -0.02 && r < 0.0f))) {
            if (r < 0.0f) {
                slot->unk34 = slot->unk34 + step;
            } else {
                slot->unk34 = slot->unk34 - step;
            }
        }
        slot->unk4C = slot->unk34;
    }
    if (slot->unk38 == 0.0f && slot->unkBD == 0) {
        slot->unkBC = 1;
    }
}

// .text:0x000698EC size:0xE8 mapped:0x806A8980
void mapActor_updateJump(s32 idx, f32 angle) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    if (slot->unkD0 != 0) {
        f32 s = (f32)sin(slot->unk90);
        f32 out = 1.6f * -s;
        slot->unk90 += 0.07f;
        if (slot->pos.y > angle) {
            slot->unk90 = 0.0f;
            out = 0.0f;
            slot->unkD0 = 0;
            if (slot->state == 0x13) {
                mapActor_setVisible(slot->index, 0);
            }
        }
        slot->pos.y = out;
    } else {
        slot->pos.y = 0.0f;
    }
}

// .text:0x00069710 size:0x1DC mapped:0x806A87A4
void mapActor_accelerate(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    if (slot->unk9C == 0) {
        s16 a1 = radToSAng(slot->unk4C);
        s16 a2 = radToSAng(slot->unk30);
        s16 d = wrapAngleS16((s16)(a1 - a2));
        if (d < 0x200) {
            slot->unkBE = 0;
        } else if (d < 0x600) {
            slot->unkBE = 3;
        } else if (d < 0xA00) {
            slot->unkBE = 1;
        } else if (d < 0xE00) {
            slot->unkBE = 2;
        } else {
            slot->unkBE = 0;
        }
        if (slot->unkBC != 1) {
            if (slot->unkBE == 1) {
                slot->unkBE = 5;
            } else {
                slot->unkBE = 4;
            }
        }
    }
    if (slot->unkBE == 4 || slot->unkBE == 5) {
        slot->unk38 = 0.5f * slot->unk44 + slot->unk38;
    } else {
        slot->unk38 = slot->unk38 + slot->unk44;
    }
    if (slot->unkC1 == 0 && slot->unkC2 != 0 && slot->unkA0 == 0) {
        slot->unkA0 = 30;
    }
    if (slot->unkC1 != 0) {
        if (slot->unk38 > slot->unk40) {
            slot->unk38 = slot->unk40;
        }
        slot->unkA0 = 0;
    } else if (slot->unkA0 != 0) {
        if (slot->unk38 >= slot->unk40) {
            slot->unk38 = slot->unk40;
        } else {
            slot->unkA0 = 0;
        }
    } else {
        if (slot->unk38 > 0.12f) {
            slot->unk38 = 0.12f;
        }
    }
}

// .text:0x000696D4 size:0x3C mapped:0x806A8768
void mapActor_resetSpeed(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    if (slot->unkA0 != 0) {
        slot->unk38 = slot->unk3C;
    } else {
        slot->unk38 = 0.0f;
    }
}

// .text:0x00069554 size:0x180 mapped:0x806A85E8
s32 mapActor_framesToReach(s32 idx, f32 x, f32 z) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    f32 div;
    f32 t;
    s32 half;
    if (x == slot->pos.x && z == slot->pos.z) {
        return 1;
    }
    x -= slot->pos.x;
    z -= slot->pos.z;
    {
        f32 squaredX = x * x;
        f32 squaredZ = z * z;
        t = dolsqrtf2(squaredX + squaredZ);
    }
    half = slot->unkB7 / 2U;
    if (slot->unk40 == 0.0f) {
        div = 1.0f;
    } else {
        div = slot->unk40;
    }
    return half + (s32)(t / div);
}

// .text:0x000692D0 size:0x284 mapped:0x806A8364
void mapActor_predictPosition(s32 idx, s32 n, f32 x, f32 z, f32 *outX, f32 *outZ, f32 *outT) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    f32 t = 0.0f;
    f32 acc = slot->unk38;
    f32 len;
    f32 nx;
    f32 nz;
    s16 ang;
    s32 cnt;
    s32 i;
    if (x == 0.0f && z == 0.0f) {
        *outX = slot->pos.x;
        *outZ = slot->pos.z;
        *outT = 0.0f;
        return;
    }
    len = dolsqrtf2(x * x + z * z);
    nx = x / len;
    nz = z / len;
    ang = atan2ToSAng(nx, nz);
    if (!(slot->unk38 < 0.05f) && slot->unk9A >= 0 &&
        sAngDistance(ang, slot->unk9A) > 0x2A8) {
        acc = 0.0f;
    }
    cnt = slot->unkB7;
    for (i = 0; i <= cnt; i++) {
        acc += slot->unk44;
        if (acc > slot->unk40) {
            t += slot->unk40;
            break;
        }
        t += acc;
    }
    n -= i + 1;
    t += slot->unk40 * (f32)n;
    *outT = t;
    *outX = nx * t + slot->pos.x;
    *outZ = nz * t + slot->pos.z;
}

// .text:0x00069070 size:0x260 mapped:0x806A8104
f32 mapActor_distanceFromPath(s32 idx, f32 x, f32 z) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    f32 dx;
    f32 dz;
    f32 proj;
    f32 disc;
    if (slot->unk38 < 0.01f) {
        x = slot->pos.x - x;
        z = slot->pos.z - z;
        {
            f32 squaredX = x * x;
            f32 squaredZ = z * z;
            return dolsqrtf2(squaredX + squaredZ);
        }
    }
    dz = z - slot->pos.z;
    dx = x - slot->pos.x;
    proj = slot->unk24 * dx + slot->unk2C * dz;
    disc = dx * dx + dz * dz - proj * proj;
    if (disc < 0.0f) {
        return 0.0f;
    }
    return dolsqrtf2(disc);
}

// .text:0x00068FBC size:0xB4 mapped:0x806A8050
void mapActor_setAnim(s32 idx, s32 val) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    ChallengeMapAnim *ent = &lbl_2_data_3C84[val];
    if (ANIM->curAnim[slot->index] != val) {
        mapModels_startActorAnim(slot->index, ent->anim, ent->arg2, 1, ent->arg4, 0, 0);
        ANIM->curAnim[slot->index] = val;
    }
}

// .text:0x00068F24 size:0x98 mapped:0x806A7FB8
void mapActor_restartAnim(s32 idx, s32 val) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    ChallengeMapAnim *ent = &lbl_2_data_3C84[val];
    mapModels_startActorAnim(slot->index, ent->anim, ent->arg2, 1, ent->arg4, 0, 0);
    ANIM->curAnim[slot->index] = val;
}

// .text:0x00068F08 size:0x1C mapped:0x806A7F9C
void mapActor_setVisible(s32 idx, u8 val) {
    MENU->slots[idx].unkC0 = val;
}

// .text:0x00068E68 size:0xA0 mapped:0x806A7EFC
void mapActors_updateModels(void) {
    Rep0B08Slot *slot;
    u8 *dst;
    s32 i;
    for (i = 0; i < ANIM->unk197746; i++) {
        dst = hugeAnimStruct.pool[i];
        slot = REP_SLOT(i);
        memcpy(dst + 0x34, slot, 12);
        *(f32 *)(dst + 0x44) = slot->unk4C;
        dst[0x25D] = slot->unkC0;
        dst[0x277] = slot->unkCA;
    }
}

// .text:0x00068DE8 size:0x80 mapped:0x806A7E7C
void mapActor_getWorldPos(s32 idx, void *dst) {
    if (idx != -1) {
        memcpy(dst, REP_SLOT(idx), 12);
        PSVECScale(dst, 2.0f, dst);
    } else {
        *(f32 *)((u8 *)dst + 0x8) = 0.0f;
        *(f32 *)((u8 *)dst + 0x4) = 0.0f;
        *(f32 *)((u8 *)dst + 0x0) = 0.0f;
    }
}

// .text:0x00068DAC size:0x3C mapped:0x806A7E40
void mapActor_getPos(s32 idx, void *dst) {
    memcpy(dst, REP_SLOT(idx), 12);
}

// .text:0x00068D90 size:0x1C mapped:0x806A7E24
void mapActor_setAlpha(s32 idx, u8 val) {
    MENU->slots[idx].unkCA = val;
}

// .text:0x00068C80 size:0x110 mapped:0x806A7D14
u8 mapActor_isTouching(s32 idx, s32 otherIdx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    Rep0B08Slot *other = REP_SLOT(otherIdx);
    f32 distance = PSVECDistance((Vec *)slot, (Vec *)other);
    f32 lhs;
    f32 rhs;
    if (idx == 0) {
        lhs = lbl_2_data_3EF4[challengeState[0x441C]];
        rhs = lbl_2_data_3F0C[otherIdx];
    } else {
        lhs = lbl_2_data_3F0C[idx];
        rhs = lbl_2_data_3EF4[challengeState[0x441C]];
    }
    if (distance < lhs + rhs && slot->unkC0 != 0 && other->unkC0 != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x00068B54 size:0x12C mapped:0x806A7BE8
u8 mapActor_isNear(s32 idx, s32 otherIdx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    Rep0B08Slot *other = REP_SLOT(otherIdx);
    f32 distance = PSVECDistance((Vec *)slot, (Vec *)other);
    f32 lhs;
    f32 rhs;
    if (idx == 0) {
        lhs = lbl_2_data_3EF4[challengeState[0x441C]] + lbl_2_data_3F2C[challengeState[0x441C]];
        rhs = lbl_2_data_3F0C[otherIdx];
    } else {
        lhs = lbl_2_data_3F0C[idx];
        rhs = lbl_2_data_3EF4[challengeState[0x441C]] + lbl_2_data_3F2C[challengeState[0x441C]];
    }
    if (distance < lhs + rhs && slot->unkC0 != 0 && other->unkC0 != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x00068A88 size:0xCC mapped:0x806A7B1C
BOOL mapActor_isTouchingObject(s32 idx, s32 which) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    Vec *rec = (Vec *)(challengeState + 0x21E0 + which * 0xBC);
    Vec tmp;
    f32 dist;
    f32 lhs;
    f32 rhs;
    tmp.x = rec->x / 2.0f;
    tmp.y = rec->y / 2.0f;
    tmp.z = rec->z / 2.0f;
    dist = PSVECDistance(&slot->pos, &tmp);
    lhs = lbl_2_data_3EF4[challengeState[0x441C]];
    rhs = lbl_2_data_3F5C;
    if (dist < lhs + rhs && slot->unkC0 != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000689CC size:0xBC mapped:0x806A7A60
s16 mapActor_getNearestNode(s32 idx) {
    Vec a;
    Vec b;
    f32 best = 10000.0f;
    s32 i;
    s32 bestIdx = 0;
    memcpy(&a, REP_SLOT(idx), 12);
    for (i = 0; i < 0x33; i++) {
        f32 dist;
        memcpy(&b, &challengeMapNodePositions[i], 12);
        dist = PSVECDistance(&a, &b);
        if (dist < best) {
            best = dist;
            bestIdx = i;
        }
    }
    return (s16)bestIdx;
}

// .text:0x00068940 size:0x8C mapped:0x806A79D4
f32 mapActor_angleToActor(s32 idxA, s32 idxB) {
    Rep0B08Slot *a = REP_SLOT(idxA);
    Rep0B08Slot *b = REP_SLOT(idxB);
    return wrapAngleRad(a->unk4C) -
           (f32)atan2(-(b->pos.x - a->pos.x),
                      -(b->pos.z - a->pos.z));
}

// .text:0x000688A4 size:0x9C mapped:0x806A7938
f32 mapActor_angleToNode(s32 idx, s32 which) {
    f32 tmp[3];
    Rep0B08Slot *a = REP_SLOT(idx);
    memcpy(tmp, &challengeMapNodePositions[which], 12);
    return wrapAngleRad(a->unk4C) -
           (f32)atan2(-(tmp[0] - a->pos.x),
                      -(tmp[2] - a->pos.z));
}

// .text:0x000687A4 size:0x100 mapped:0x806A7838
BOOL mapActor_isActorTowardNode(s32 idxA, s32 idxB, s32 which) {
    Rep0B08Slot *a = REP_SLOT(idxA);
    Rep0B08Slot *b = REP_SLOT(idxB);
    f32 tmp[3];
    f32 angleB;
    f32 angleTmp;
    angleB = (f32)atan2(-(b->pos.x - a->pos.x),
                        -(b->pos.z - a->pos.z));
    memcpy(tmp, &challengeMapNodePositions[which], 12);
    angleTmp = (f32)atan2(-(tmp[0] - a->pos.x),
                          -(tmp[2] - a->pos.z));
    angleB -= angleTmp;
    if (angleB < 1.2217305898666382f && angleB > -1.2217305898666382f) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000686EC size:0xB8 mapped:0x806A7780
BOOL mapActor_isFacingActor(s32 idxA, s32 idxB) {
    Rep0B08Slot *a = REP_SLOT(idxA);
    Rep0B08Slot *b = REP_SLOT(idxB);
    f32 diff;
    diff = wrapAngleRad(a->unk4C) -
           (f32)atan2(-(b->pos.x - a->pos.x),
                      -(b->pos.z - a->pos.z));
    if (diff < 1.2217305898666382f && diff > -1.2217305898666382f) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000686D0 size:0x1C mapped:0x806A7764
void mapActor_setPatrolStep(s32 idx, u8 val) {
    MENU->slots[idx].unkCF = val;
}

// .text:0x000686B0 size:0x20 mapped:0x806A7744
s32 mapActor_getTouchedActor(s32 idx) {
    return MENU->slots[idx].unkCB;
}

// .text:0x00068690 size:0x20 mapped:0x806A7724
s32 mapActor_getNearbyHost(s32 idx) {
    return MENU->slots[idx].unkCC;
}

// .text:0x00068670 size:0x20 mapped:0x806A7704
s32 mapActor_isTalking(s32 idx) {
    return MENU->slots[idx].unkCD;
}

// .text:0x00068654 size:0x1C mapped:0x806A76E8
void mapActor_setTalking(s32 idx, u8 val) {
    MENU->slots[idx].unkCD = val;
}

// .text:0x00068638 size:0x1C mapped:0x806A76CC
void mapActor_setTalkPartner(s32 idx, u8 val) {
    MENU->slots[idx].unkCE = val;
}

// .text:0x000684D0 size:0x168 mapped:0x806A7564
s32 mapActor_findNearbyHost(s32 idx) {
    Rep0B08Slot *slot = REP_SLOT(idx);
    s32 i;
    slot->unkCC = -1;
    for (i = 1; i < 7; i++) {
        if (mapActor_isNear(idx, i) && i >= 2 && i <= 6) {
            slot->unkCC = i;
            break;
        }
        slot->unkCC = -1;
    }
    return slot->unkCC;
}

// .text:0x000683EC size:0xE4 mapped:0x806A7480
void mapActor_debugPlaceBowserJrAtPlayer(void) {
    Rep0B08Slot *s1;
    Rep0B08Menu *menu = MENU;
    menu->slots[1].pos.x = menu->slots[0].pos.x;
    menu->slots[1].pos.y = menu->slots[0].pos.y;
    menu->slots[1].pos.z = menu->slots[0].pos.z;
    s1 = REP_SLOT(1);
    memcpy(s1, &challengeMapNodePositions[MENU->slots[0].unkB2], 12);
    s1->unk0C = 0.0f;
    s1->unk10 = 0.0f;
    s1->unk14 = 0.0f;
    s1->unk18 = 0.0f;
    s1->unk1C = 0.0f;
    s1->unk20 = 0.0f;
    s1->unk6C = s1->pos.x;
    s1->unk70 = s1->pos.z;
    s1->unk38 = 0.0f;
    s1->unkBB = 0;
    {
        f32 v = s1->unk4C;
        s1->unk34 = v;
        s1->unk30 = v;
    }
    MENU->slots[1].unkB2 = MENU->slots[0].unkB2;
    rep0B08TransitionSlot(1, 6);
    challengeState[0x442F] = 1;
}

// .text:0x0006832C size:0xC0 mapped:0x806A73C0
void mapActor_debugPlaceBowserJrAtNode5(void) {
    Rep0B08Slot *slot = REP_SLOT(1);
    memcpy(slot, &challengeMapNodePositions[5], 12);
    slot->unk0C = 0.0f;
    slot->unk10 = 0.0f;
    slot->unk14 = 0.0f;
    slot->unk18 = 0.0f;
    slot->unk1C = 0.0f;
    slot->unk20 = 0.0f;
    slot->unk6C = slot->pos.x;
    slot->unk70 = slot->pos.z;
    slot->unk38 = 0.0f;
    slot->unkBB = 0;
    {
        f32 v = slot->unk4C;
        slot->unk34 = v;
        slot->unk30 = v;
    }
    MENU->slots[1].unkB2 = 5;
    rep0B08TransitionSlot(1, 6);
    challengeState[0x442F] = 1;
}
