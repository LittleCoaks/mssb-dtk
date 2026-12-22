#include "mssbTypes.h"
#include "main/system/scene_task_list.h"
#include "C3/actor/actorAnim.h"
#include "main/model/character_model.h"

// .text 0x800521B0-0x80052634: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20): the actor fade-alpha updater (updateBooFade) and the drawing-item task that
// calls it (actorFadeTask).

/* Per-animation fade keyframes: four frame numbers each (-1 = unused). */
s16 actorFadeKeyframes[5][4] = {
    {-1, -1, 30, 64},
    {-1, -1, 0, 30},
    {0, 15, 55, 85},
    {-1, -1, 0, 60},
    {36, 52, 0x7FFF, 0x7FFF},
};

/* The part of an animation entry the fade reads. */
typedef struct FadeEntry {
    /* 0x00 */ void* handle;
    /* 0x04 */ u8 _04[0x55];
    /* 0x59 */ u8 hasFrame;
    /* 0x5A */ u8 _5A[2];
    /* 0x5C */ f32 frame;
} FadeEntry;

/* Sets the actor's alpha (byte +0x277) from the animation entry's current frame. */
static inline void updateActorFade(CharacterModel* obj, FadeEntry* entry) {
    f32 frame;
    s32 idx;
    s16* t;
    s32 i;
    s32 alpha;

    if (entry->hasFrame) {
        frame = entry->frame;
    } else {
        frame = ACTGetAnimTime(entry->handle);
    }

    switch (obj->animId) {
    case 0x67:
        if ((s32)(u8)obj->charId == CHAR_ID_BOO) {
            idx = 0;
        } else {
            idx = 1;
        }
        break;
    case 0x47:
        idx = 2;
        break;
    case 0x48:
        idx = 3;
        break;
    case 0x60:
        idx = 4;
        break;
    default:
        obj->shadowAlpha = 0xFF;
        return;
    }

    t = actorFadeKeyframes[idx];
    if (t != NULL) {
        for (i = 0; i < 4; i++) {
            if (frame < t[i]) {
                switch (i) {
                case 2:
                    alpha = 0;
                    goto done;
                case 3:
                    alpha = (s32)(255.0f * (frame - actorFadeKeyframes[idx][i - 1]) /
                                  (f32)(t[i] - actorFadeKeyframes[idx][i - 1]));
                    goto done;
                case 0:
                    alpha = 0xFF;
                    goto done;
                case 1:
                    alpha = (s32)(255.0f * (t[i] - frame) / (f32)(t[i] - actorFadeKeyframes[idx][i - 1]));
                    goto done;
                }
            }
        }
    }
    alpha = 0xFF;
done:
    obj->shadowAlpha = alpha;
}

void actorFadeTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    CharacterModel* obj = *(CharacterModel**)((u8*)item + 0x18);
    FadeEntry* entry = *(FadeEntry**)((u8*)item + 0x14);

    if (obj->active == 0 || obj->charId != (s8)((u8*)item)[0x1C]) {
        removeCurrentDrawingItem();
        return;
    }
    updateActorFade(obj, entry);
}

/* updateActorFade with a u16 row index: the game carries two copies of this
 * body, and updateBooFade's masks the index where the task's does not. */
static inline void updateActorFadeU16(CharacterModel* obj, FadeEntry* entry) {
    f32 frame;
    u16 idx;
    s16* t;
    s32 i;
    s32 alpha;

    if (entry->hasFrame) {
        frame = entry->frame;
    } else {
        frame = ACTGetAnimTime(entry->handle);
    }

    switch (obj->animId) {
    case 0x67:
        if ((s32)(u8)obj->charId == CHAR_ID_BOO) {
            idx = 0;
        } else {
            idx = 1;
        }
        break;
    case 0x47:
        idx = 2;
        break;
    case 0x48:
        idx = 3;
        break;
    case 0x60:
        idx = 4;
        break;
    default:
        obj->shadowAlpha = 0xFF;
        return;
    }

    t = actorFadeKeyframes[idx];
    if (t != NULL) {
        for (i = 0; i < 4; i++) {
            if (frame < t[i]) {
                switch (i) {
                case 2:
                    alpha = 0;
                    goto done;
                case 3:
                    alpha = (s32)(255.0f * (frame - actorFadeKeyframes[idx][i - 1]) /
                                  (f32)(t[i] - actorFadeKeyframes[idx][i - 1]));
                    goto done;
                case 0:
                    alpha = 0xFF;
                    goto done;
                case 1:
                    alpha = (s32)(255.0f * (t[i] - frame) / (f32)(t[i] - actorFadeKeyframes[idx][i - 1]));
                    goto done;
                }
            }
        }
    }
    alpha = 0xFF;
done:
    obj->shadowAlpha = alpha;
}

void updateBooFade(CharacterModel* obj, FadeEntry* entry) {
    updateActorFadeU16(obj, entry);
}
