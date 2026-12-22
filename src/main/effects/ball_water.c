#include "main/team_management/default_records.h"
#include "main/effects/File_0x80064344.h"
#include "main/effects/dust.h"
#include "Dolphin/mtx.h"
#include "string.h"
#include "main/effects/File_0x80064430.h"
#include "main/model/File_0x8001b728.h"
#include "main/graphics/File_0x800527c4.h"
#include "game/minigame/minigame_framework.h"

/* Fields of the animation object used here. */
typedef struct {
    /*0x000*/ u8 _000[0x34];
    /*0x034*/ Vec pos;
    /*0x040*/ u8 _040[0x252 - 0x40];
    /*0x252*/ E(s8, CHAR_ID) charId;
    /*0x253*/ u8 _253[0x276 - 0x253];
    /*0x276*/ u8 footFlags; // FOOT_x_DOWN
    /*0x277*/ u8 _277[0x27C - 0x277];
} FielderAnimObject; // size: 0x27C

#define HUGE_ANIM_OBJECT_T FielderAnimObject
#include "HugeAnimStruct.h"

// 0x800638CC-0x80064754: one translation unit. fn_800638CC and
// maybeUpdateFielderTerrainStatus reset the static lbl_802E4BC0 that
// fn_800639BC uses (docs/splits.md, "Fifth pass"). fn_80064534 was placed here
// by default (docs/splits.md, 2026-12-10).

/* Small characters: smaller splashes. */
E(s8, CHAR_ID) lbl_80108D30[10] = {
    CHAR_ID_NONE,       CHAR_ID_BABYMARIO, CHAR_ID_BABYLUIGI,   CHAR_ID_TOAD_RED,   CHAR_ID_TOADETTE,
    CHAR_ID_TOADSWORTH, CHAR_ID_TOAD_BLUE, CHAR_ID_TOAD_YELLOW, CHAR_ID_TOAD_GREEN, CHAR_ID_TOAD_PURPLE,
};
/* The same characters: lower foot height for a splash. */
E(s8, CHAR_ID) lbl_80108D3C[10] = {
    CHAR_ID_NONE,       CHAR_ID_BABYMARIO, CHAR_ID_BABYLUIGI,   CHAR_ID_TOAD_RED,   CHAR_ID_TOADETTE,
    CHAR_ID_TOADSWORTH, CHAR_ID_TOAD_BLUE, CHAR_ID_TOAD_YELLOW, CHAR_ID_TOAD_GREEN, CHAR_ID_TOAD_PURPLE,
};

/* Effect template, scaled for each splash. */
EffectSpawnParams lbl_80108D48 = {
    NULL,
    {9, 4, 30, 15},
    {0.6f, 1.4f, 0.6f, 1.2f, 1.2f, 2.0f},
    {0, 255, 0},
    0.02f,
    {0x00, 0x00, 0x00, 0x00, 0x43, 0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x5A, 0x00, 0x00, 0x00, 0x32},
    {0.0f, 2.0f, 2.8f},
    {0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xC8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0E},
};

/* Splash size, then height: default, large and small characters. */
f32 lbl_803CB898 = 1.0f;
f32 lbl_803CB89C = 1.5f;
f32 lbl_803CB8A0 = 0.7f;
f32 lbl_803CB8A4 = 0.7f;
f32 lbl_803CB8A8 = 1.0f;
f32 lbl_803CB8AC = 0.5f;
/* Foot height that counts as touching the water (Toads only, whose feet are
 * compared by height): default, lbl_803CB8C4 and lbl_80108D3C. */
f32 lbl_803CB8B0 = 0.25f;
f32 lbl_803CB8B4 = 0.35f;
f32 lbl_803CB8B8 = 0.1f;
/* Large characters: bigger splashes. */
E(s8, CHAR_ID) lbl_803CB8BC[5] = { CHAR_ID_NONE, CHAR_ID_DK, CHAR_ID_BOWSER, CHAR_ID_WARIO, CHAR_ID_WALUIGI };
E(s8, CHAR_ID) lbl_803CB8C4[1] = { CHAR_ID_NONE };
/* Floating characters: no splashes. Only the first three entries are used. */
#define NO_SPLASH_CHARACTER_COUNT 3
E(s8, CHAR_ID) lbl_803CB8C8[8] = { CHAR_ID_NONE, CHAR_ID_BOO, CHAR_ID_KINGBOO };

/* Animation-object nodes sampled for the feet, and the footFlags bits set
 * while that foot is near the ground (left / right not established). */
#define FOOT_A_NODE 0x23
#define FOOT_B_NODE 0x1F
#define FOOT_A_DOWN 4
#define FOOT_B_DOWN 2

/* Return values of fn_800639BC. */
#define SPLASH_NONE 0
#define SPLASH_STANDING 1
#define SPLASH_STEP 3

/* Calls between the ripples of a fielder standing still. */
#define STANDING_SPLASH_INTERVAL 15

/* Per-fielder water-splash state: last sampled foot positions, a spawn
 * counter and the previous foot flags. */
typedef struct {
    /* 0x00 */ Vec footA;
    /* 0x0C */ Vec footB;
    /* 0x18 */ u32 counter;
    /* 0x1C */ u8 footFlags;
    /* 0x1D */ u8 _1D[3];
} FielderSplash; // size 0x20

/* The 8 bytes after the nine fielders have no reader. They are not an object
 * of their own, because MWCC puts objects of 8 bytes or less in .sbss. */
static struct {
    /* 0x000 */ FielderSplash fielders[9];
    /* 0x120 */ u8 _120[8];
} lbl_802E4BC0;

static inline void resetFielderSplash(s8 fielderIndex) {
    FielderSplash* splash = &lbl_802E4BC0.fielders[fielderIndex];

    memset(&splash->footA, 0, sizeof(splash->footA));
    memset(&splash->footB, 0, sizeof(splash->footB));
    splash->counter = 0;
    splash->footFlags = 0;
}

void fn_800638CC(void) {
    u32 i;

    for (i = 0; i < ARRAY_COUNT(lbl_802E4BC0.fielders); i++) {
        resetFielderSplash(i);
    }
}

void maybeUpdateFielderTerrainStatus(s8 fielderIndex) {
    resetFielderSplash(fielderIndex);
}

static inline void spawnPuff(Vec* pos, int count, f32 size, f32 height) {
    EffectSpawnParams params;

    memcpy(&params, &lbl_80108D48, sizeof(params));
    params.texture = lbl_803CBD0C;
    params.unk14[0] *= height;
    params.unk14[1] *= height;
    params.unk14[2] *= height;
    params.unk14[3] *= height;
    params.unk14[4] *= height;
    params.unk14[5] *= height;
    params.unk38 *= height;
    params.unk54[0] *= size;
    params.unk54[1] *= size;
    params.unk54[2] *= size;
    fn_8002B7F8(pos, &params, count);
}

u8 fn_800639BC(s8 index, Vec* currentPos, Vec* prevFramePos) {
    int fielderIndex = index;
    FielderSplash* splash = &lbl_802E4BC0.fielders[fielderIndex];
    u8 ret = SPLASH_NONE;
    FielderAnimObject* obj = hugeAnimStruct.objectPtrs[fielderIndex];
    f32 sizeScale;
    f32 heightScale;
    f32 threshold;
    Vec diff;
    Vec offset;
    s32 i;

    for (i = 0; i < NO_SPLASH_CHARACTER_COUNT; i++) {
        if (obj->charId == lbl_803CB8C8[i]) {
            return SPLASH_NONE;
        }
    }
    if (!isWorldPosOnScreen(&obj->pos)) {
        return SPLASH_NONE;
    }

    sizeScale = lbl_803CB898;
    heightScale = lbl_803CB8A4;
    for (i = 0; i < ARRAY_COUNT(lbl_803CB8BC); i++) {
        if (obj->charId == lbl_803CB8BC[i]) {
            sizeScale = lbl_803CB89C;
            heightScale = lbl_803CB8A8;
        }
    }
    for (i = 0; i < ARRAY_COUNT(lbl_80108D30); i++) {
        if (obj->charId == lbl_80108D30[i]) {
            sizeScale = lbl_803CB8A0;
            heightScale = lbl_803CB8AC;
        }
    }

    PSVECSubtract(currentPos, prevFramePos, &diff);
    if (!PSVECMag(&diff)) {
        if (splash->counter == 0) {
            offset.x = offset.y = offset.z = 0.0f;
            if (getAnimationCollisionOffset(fielderIndex, FOOT_A_NODE, &offset)) {
                offset.y = 0.0f;
                spawnPuff(&offset, 0, sizeScale, 0.0f);
            }
            offset.x = offset.y = offset.z = 0.0f;
            if (getAnimationCollisionOffset(fielderIndex, FOOT_B_NODE, &offset)) {
                offset.y = 0.0f;
                spawnPuff(&offset, 0, sizeScale, 0.0f);
            }
            ret = SPLASH_STANDING;
            splash->counter++;
        } else if (splash->counter >= STANDING_SPLASH_INTERVAL) {
            splash->counter = 0;
        } else {
            splash->counter++;
        }
    } else if (obj->charId == CHAR_ID_TOAD_RED ||
               (obj->charId >= CHAR_ID_TOAD_BLUE && obj->charId <= CHAR_ID_TOAD_PURPLE)) {
        threshold = lbl_803CB8B0;
        for (i = 0; i < ARRAY_COUNT(lbl_803CB8C4); i++) {
            if (obj->charId == lbl_803CB8C4[i]) {
                threshold = lbl_803CB8B4;
            }
        }
        for (i = 0; i < ARRAY_COUNT(lbl_80108D3C); i++) {
            if (obj->charId == lbl_80108D3C[i]) {
                threshold = lbl_803CB8B8;
            }
        }
        splash->counter = 0;
        offset.x = offset.y = offset.z = 0.0f;
        if (getAnimationCollisionOffset(fielderIndex, FOOT_A_NODE, &offset)) {
            if (offset.y >= -threshold && splash->footA.y < -threshold) {
                offset.y = 0.0f;
                spawnPuff(&offset, 1, sizeScale, heightScale);
                ret = SPLASH_STEP;
            }
            splash->footA = offset;
        }
        offset.x = offset.y = offset.z = 0.0f;
        if (getAnimationCollisionOffset(fielderIndex, FOOT_B_NODE, &offset)) {
            if (offset.y >= -threshold && splash->footB.y < -threshold) {
                offset.y = 0.0f;
                spawnPuff(&offset, 1, sizeScale, heightScale);
                ret = SPLASH_STEP;
            }
            splash->footB = offset;
        }
    } else {
        offset.x = offset.y = offset.z = 0.0f;
        if ((splash->footFlags & FOOT_A_DOWN) && !(obj->footFlags & FOOT_A_DOWN)) {
            getAnimationCollisionOffset(fielderIndex, FOOT_A_NODE, &offset);
            offset.y = 0.0f;
            spawnPuff(&offset, 1, sizeScale, heightScale);
            ret = SPLASH_STEP;
        }
        offset.x = offset.y = offset.z = 0.0f;
        if ((splash->footFlags & FOOT_B_DOWN) && !(obj->footFlags & FOOT_B_DOWN)) {
            getAnimationCollisionOffset(fielderIndex, FOOT_B_NODE, &offset);
            offset.y = 0.0f;
            spawnPuff(&offset, 1, sizeScale, heightScale);
            ret = SPLASH_STEP;
        }
        splash->footFlags = obj->footFlags;
    }
    return ret;
}

void handleBallRollInWater(Vec* pos, Vec* vel) {
    f32 scale = 3.0f * PSVECMag(vel);

    spawnPuff(pos, 1, scale, scale);
}

void spawnDustPuff(Vec* pos, int count, f32 size, f32 height) {
    spawnPuff(pos, count, size, height);
}

/* Saved mini-game records (the layout minigame_framework.c declares). */
typedef struct {
    MinigameResultEntry scores[8][5];
    MiniGrandPrixScoreInput grandPrixBest[32];
    s8 grandPrixBestPlace[32];
    u8 _420[0x34];
} MinigameRecords;

extern MinigameRecords g_MinigameRecords;
extern E(u8, CHAR_ID) recordsCharacterToCharID[32];
extern void clearStatRecord(MiniGrandPrixScoreInput* input);

void fn_80064534(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            g_MinigameRecords.scores[i + 1][j].score = defaultMinigameScores[i][j].score;
            g_MinigameRecords.scores[i + 1][j].count = defaultMinigameScores[i][j].count;
            g_MinigameRecords.scores[i + 1][j].charID = defaultMinigameScores[i][j].charID;
        }
    }
    for (j = 0; j < 5; j++) {
        g_MinigameRecords.scores[0][j].score = defaultToyFieldScores[j].score;
        g_MinigameRecords.scores[0][j].count = defaultToyFieldScores[j].count;
        g_MinigameRecords.scores[0][j].charID = defaultToyFieldScores[j].charID;
    }
    for (j = 0; j < 5; j++) {
        g_MinigameRecords.scores[7][j].score = defaultGrandPrixScores[j].score;
        g_MinigameRecords.scores[7][j].count = defaultGrandPrixScores[j].count;
        g_MinigameRecords.scores[7][j].charID = defaultGrandPrixScores[j].charID;
    }
    for (i = 0; i < 32; i++) {
        clearStatRecord(&g_MinigameRecords.grandPrixBest[i]);
        g_MinigameRecords.grandPrixBest[i].charID = recordsCharacterToCharID[i];
    }
}
