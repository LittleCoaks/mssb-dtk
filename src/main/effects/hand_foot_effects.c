#include "main/effects/hand_foot_effects.h"
#include "main/effects/File_0x8004ac00.h"
#include "main/effects/File_0x8004ad54.h"
#include "game/ball/collision_primitives.h"
#include "Dolphin/mtx.h"
#include "HugeAnimStruct.h"
#include "main/model/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"

// 0x8004ABD8-0x8004B284: one translation unit by its .sdata/.sbss/.sdata2/.data
// (docs/splits.md, 2026-11-21): the former effects/hand_foot_effects.c, File_0x8004ac00.c
// and File_0x8004ad54.c plus fn_8004ACC4 ... resetEffectState.

/* Effect-spawn parameters the foot / hand effects patch before spawning. */
typedef struct HandEffectParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ u32 _04[15];
    /* 0x40 */ u32 color;
    /* 0x44 */ u32 _44[3];
} HandEffectParams; // size 0x50

typedef void (*HandEffectFn)();

void fn_8004B284();
void fn_8004BEB0();
void fn_8004C510();
void fn_8004C5F8();
void fn_80062C60();
void fn_80062E6C();
void fn_8004C19C(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame);
void fn_8006C444();
void fn_8006C3F8();
void fn_8004ACF4(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame);

s16 lbl_800FB798[54] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

s16 lbl_800FB804[54] = {
    28, 20, 36, 27, 14, 24, 28, 24, 24, 29, 16, 19,
    29, 29, 25, 30, 26, 28, 29, 20, 30, 28, 28, 28,
    30, 30, 30, 20, 34, 29, 29, 29, 29, 30, 30, 30,
    30, 30, 20, 26, 30, 26, 29, 30, 26, 26, 26, 26,
    26, 26, 26, 26, 20, 20,
};

s16 lbl_800FB870[54] = {
    20, 20, 20, 25, 5, 6, 14, 14, 14, 21, 8, 14,
    20, 22, 99, 22, 22, 17, 13, 20, 16, 6, 6, 6,
    9, 9, 9, 4, 31, 22, 22, 22, 22, 14, 14, 14,
    14, 99, 8, 23, 20, 32, 20, 16, 22, 22, 22, 22,
    20, 20, 20, 20, 4, 4,
};

s16 lbl_800FB8DC[54] = {
    32, 32, 27, 30, 13, 13, 32, 19, 19, 35, 29, 20,
    40, 33, 99, 40, 39, 27, 28, 33, 23, 22, 22, 22,
    26, 26, 26, 20, 47, 33, 33, 33, 33, 25, 25, 25,
    25, 99, 14, 30, 35, 34, 40, 23, 39, 39, 39, 39,
    32, 32, 32, 32, 20, 20,
};

s16 lbl_800FB948[54] = {
    18, 12, 30, 20, 7, 7, 20, 3, 3, 21, 4, 12,
    21, 21, 10, 23, 20, 20, 18, 1, 21, 9, 9, 9,
    9, 9, 9, 5, 29, 21, 21, 21, 21, 21, 21, 21,
    21, 9, 8, 20, 24, 22, 21, 21, 20, 20, 20, 20,
    20, 20, 20, 20, 5, 5,
};

s16 lbl_800FB9B4[54] = {
    28, 20, 36, 27, 14, 24, 28, 24, 24, 29, 16, 19,
    29, 29, 25, 30, 26, 28, 29, 20, 30, 28, 28, 28,
    30, 30, 30, 20, 34, 29, 29, 29, 29, 30, 30, 30,
    30, 30, 20, 26, 30, 26, 29, 30, 26, 26, 26, 26,
    26, 26, 26, 26, 20, 20,
};

s16 lbl_800FBA20[54] = {
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99,
};

s16 lbl_800FBA8C[54] = {
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99,
};

s16 lbl_800FBAF8[54] = {
    10, 10, 14, 13, 13, 13, 99, 10, 10, 3, 10, 10,
    11, 9, 99, 9, 10, 10, 10, 10, 11, 10, 10, 10,
    10, 10, 10, 10, 9, 9, 9, 9, 9, 99, 99, 99,
    99, 99, 10, 10, 10, 99, 11, 11, 14, 14, 14, 14,
    10, 10, 10, 10, 10, 10,
};

s16 lbl_800FBB64[54] = {
    30, 30, 28, 30, 30, 28, 25, 27, 27, 30, 28, 28,
    20, 25, 99, 25, 28, 23, 28, 28, 25, 30, 30, 30,
    30, 30, 30, 22, 25, 25, 25, 25, 25, 99, 99, 99,
    99, 99, 19, 29, 34, 99, 20, 25, 17, 17, 17, 17,
    30, 30, 30, 30, 22, 22,
};

s16 lbl_800FBBD0[54] = {
    12, 14, 8, 9, 9, 14, 12, 15, 15, 13, 12, 10,
    17, 99, 21, 22, 21, 14, 13, 13, 15, 9, 9, 9,
    9, 9, 9, 6, 27, 21, 21, 21, 21, 13, 13, 13,
    13, 7, 15, 9, 13, 15, 17, 15, 21, 21, 21, 21,
    12, 12, 12, 12, 6, 6,
};

s16 lbl_800FBC3C[54] = {
    15, 22, 13, 12, 13, 22, 15, 22, 22, 16, 19, 13,
    45, 99, 28, 22, 25, 27, 22, 21, 20, 10, 10, 10,
    14, 14, 14, 11, 30, 28, 28, 28, 28, 25, 25, 25,
    25, 11, 16, 13, 18, 18, 45, 20, 25, 25, 25, 25,
    15, 15, 15, 15, 11, 11,
};

s16 lbl_800FBCA8[54] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

s16 lbl_800FBD14[54] = {
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99,
};

s16 lbl_800FBD80[54] = {
    22, 56, 99, 55, 28, 17, 50, 16, 29, 99, 35, 65,
    30, 41, 47, 19, 15, 35, 38, 16, 40, 12, 12, 12,
    13, 13, 13, 16, 18, 41, 41, 41, 41, 36, 36, 36,
    36, 46, 94, 20, 22, 52, 30, 40, 15, 15, 15, 15,
    6, 6, 6, 6, 16, 16,
};

u8 lbl_800FBDEC[0x75] = {
    11, 11, 11, 11, 11, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    1, 11, 11, 11, 11, 11, 11, 11, 11, 11, 0, 0, 4, 11, 11, 11,
    11, 11, 3, 11, 4, 8, 11, 11, 5, 5, 5, 5, 5, 3, 3, 3,
    0, 11, 0, 0, 0, 11, 3, 3, 11, 11, 11, 3, 11, 11, 11, 11,
    11, 6, 11, 6, 11, 11, 7, 11, 10, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 9, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11,
};

HandEffectFn lbl_800FBE64[11] = {
    fn_8004B284,
    fn_8004BEB0,
    fn_8004C510,
    fn_8004C5F8,
    fn_80062C60,
    fn_80062E6C,
    (HandEffectFn)fn_8004C19C,
    fn_8006C444,
    fn_8006C3F8,
    (HandEffectFn)fn_8004ACF4,
    (HandEffectFn)newPitcherEnteringGame,
};

u32 lbl_800FBE90[5] = {0, 5, 40000, 128, 64};

HandEffectParams lbl_800FBEA4 = {
    0,
    {4, 2, 80000, 30000, 78000, 50, 5, 109000, 101000, 0, 40, 0xC35000, 0x7A1200, 0, 0},
    0xFFFFFF00,
    {0, 75000, 0},
};

BOOL changesToZeroOnBlackTransitionScreen = TRUE;
HandEffectParams* lbl_803CB84C = &lbl_800FBEA4;
__declspec(section ".sdata") s32 lbl_803CB850[4] = {45, 0, 0, -1};

void* lbl_803CBD0C;
s32 lbl_803CBD08;
s32 lbl_803CBD04;
BOOL setHandOnFireAsPitcher;
s32 lbl_803CBCFC;
s32 lbl_803CBCF8;

void Set_803cb848(BOOL value) {
    changesToZeroOnBlackTransitionScreen = value;
}

s32 fn_8004ABE0(void) {
    return lbl_803CBCFC;
}

BOOL marioHandOnFire_endFireAnimation(BOOL clear) {
    BOOL wasOnFire = setHandOnFireAsPitcher;
    if (clear) {
        setHandOnFireAsPitcher = FALSE;
    }
    return wasOnFire;
}

extern struct {
    u8 _00[0x28];
    u8 _28;
} g_System;


void newPitcherEnteringGame(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame) {
    if (g_System._28 == 1) {
        return;
    }
    if (obj->_252 == 0) {
        if (frame >= (f32)lbl_803CBCF8 && frame <= (f32)lbl_803CB850[0]) {
            setHandOnFireAsPitcher = TRUE;
            if (frame == 0.5) {
                lbl_803CBCFC = TRUE;
            } else {
                lbl_803CBCFC = FALSE;
            }
        }
    } else if (obj->_252 == 18) {
        fn_8004C19C(obj, arg1, arg2, frame);
    }
}

extern u8 lbl_800FC0FC[][3];
extern void fn_8002F1AC(Vec* pos, s32 id);
extern void fn_8002F258(Vec* pos, s32 id, void* params);
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

s32 fn_8004ACC4(BOOL clear) {
    s32 old = lbl_803CBD04;

    if (clear) {
        lbl_803CBD04 = 0;
    }
    return old;
}

s32 fn_8004ACDC(BOOL clear) {
    s32 old = lbl_803CBD08;

    if (clear) {
        lbl_803CBD08 = 0;
    }
    return old;
}

void fn_8004ACF4(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame) {
    s8 state = obj->_252;

    switch (state) {
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
        if (frame < 0.5f) {
            lbl_803CBD04 = 1;
        }
        break;
    }
    lbl_800FBE64[2](obj, arg1, arg2, frame);
}

int stadiumCollisionRelated(STADIUM_ID stadiumID, int collisionType) {
    int baseType = collisionType & 0x7F;
    int ret;

    switch (stadiumID) {
    case STADIUM_ID_MARIO_STADIUM:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 1;
        } else {
            ret = 0;
        }
        break;
    case STADIUM_ID_BOWSERS_CASTLE:
        ret = 5;
        break;
    case STADIUM_ID_WARIO_PALACE:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 11;
        } else {
            ret = 10;
        }
        break;
    case STADIUM_ID_YOHSI_PARK:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 7;
        } else {
            ret = 6;
        }
        break;
    case STADIUM_ID_PEACH_GARDEN:
        if (baseType == BALL_COLLISION_TYPE_WATER) {
            ret = 4;
        } else if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 3;
        } else {
            ret = 2;
        }
        break;
    case STADIUM_ID_DK_JUNGLE:
        if (baseType == BALL_COLLISION_TYPE_WATER) {
            ret = 9;
        } else {
            ret = 8;
        }
        break;
    case STADIUM_ID_TOY_FIELD:
        ret = 12;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

static inline void footEffect(s32 index) {
    u8* obj = (u8*)hugeAnimStruct.objects[index];
    Vec v;
    Mtx rot;

    lbl_800FBEA4.color =
        ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][0] << 24) |
        ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][1] << 16) |
        ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][2] << 8);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSMTXRotRad(rot, 'Y', *(f32*)(obj + 0x44));
    PSMTXMultVec(rot, &v, &v);
    fn_80030D88((Vec*)(obj + 0x34), &v, lbl_803CB84C, 5);
    if ((s8)obj[0x252] != 0xE && (s8)obj[0x252] != 0x25) {
        if (obj[0x276] & 2) {
            getAnimRelatedCoordinates(index, 0x1E, (struct _VecXYZ*)&v);
            fn_8002F1AC(&v, index * 2);
        }
        if (obj[0x276] & 4) {
            getAnimRelatedCoordinates(index, 0x22, (struct _VecXYZ*)&v);
            fn_8002F1AC(&v, index * 2 + 1);
        }
    }
}

void fn_8004AE18(s32 index) {
    u8* obj = (u8*)hugeAnimStruct.objects[index];
    Vec v;
    Mtx rot;

    lbl_800FBEA4.color =
        ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][0] << 24) |
        ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][1] << 16) |
        ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][2] << 8);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSMTXRotRad(rot, 'Y', *(f32*)(obj + 0x44));
    PSMTXMultVec(rot, &v, &v);
    fn_80030D88((Vec*)(obj + 0x34), &v, lbl_803CB84C, 5);
    if ((s8)obj[0x252] == 0xE || (s8)obj[0x252] == 0x25) {
        return;
    }
    if (obj[0x276] & 2) {
        getAnimRelatedCoordinates(index, 0x1E, (struct _VecXYZ*)&v);
        fn_8002F1AC(&v, index * 2);
    }
    if (obj[0x276] & 4) {
        getAnimRelatedCoordinates(index, 0x22, (struct _VecXYZ*)&v);
        fn_8002F1AC(&v, index * 2 + 1);
    }
}

void fn_8004AFA8(s32 index) {
    u8* obj = (u8*)hugeAnimStruct.objects[index];
    Vec v;

    lbl_803CB84C->texture = (u32)lbl_803CBD0C;
    lbl_800FBE90[0] = (u32)lbl_803CBD0C;
    if ((s8)obj[0x252] == 0xE || (s8)obj[0x252] == 0x25) {
        return;
    }
    footEffect(index);
    if (obj[0x276] & 2) {
        getAnimRelatedCoordinates(index, 0x1E, (struct _VecXYZ*)&v);
        fn_8002F258(&v, index * 2, lbl_800FBE90);
    }
    if (obj[0x276] & 4) {
        getAnimRelatedCoordinates(index, 0x22, (struct _VecXYZ*)&v);
        fn_8002F258(&v, index * 2 + 1, lbl_800FBE90);
    }
}

void setEffectTexture(void* texture) {
    lbl_803CBD0C = texture;
}

void fn_8004B1C0(s32 type, s32 a, s32 b, s32 c) {
    if (type != 0xB) {
        lbl_800FBE64[type](a, b, c);
    }
}

void fn_8004B208(s32 a, s32 index, s32 c) {
    s32 type;

    if (changesToZeroOnBlackTransitionScreen != 0 && index >= 0 && index < 0x75) {
        type = (s8)lbl_800FBDEC[index];
        if (type != 0xB) {
            lbl_800FBE64[type](a, index, c);
        }
    }
}

void resetEffectState(void) {
    lbl_803CBD0C = NULL;
    lbl_803CBD08 = 0;
    lbl_803CBD04 = 0;
}
