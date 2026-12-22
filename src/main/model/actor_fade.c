#include "mssbTypes.h"
#include "main/system/scene_task_list.h"
#include "C3/actor/actorAnim.h"
#include "main/model/character_model.h"
#include "main/model/File_0x800bdd74.h"
#include "game/animation/character_anims.h"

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

/* Alpha at `frame` of keyframe row `idx`. */
static inline s32 getFadeAlpha(s32 idx, f32 frame) {
    s16* t = actorFadeKeyframes[idx];
    s32 i;

    if (t != NULL) {
        for (i = 0; i < 4; i++) {
            if (frame < t[i]) {
                switch (i) {
                case 2:
                    return 0;
                case 3:
                    return (s32)(255.0f * (frame - actorFadeKeyframes[idx][i - 1]) /
                                 (f32)(t[i] - actorFadeKeyframes[idx][i - 1]));
                case 0:
                    return 0xFF;
                case 1:
                    return (s32)(255.0f * (t[i] - frame) / (f32)(t[i] - actorFadeKeyframes[idx][i - 1]));
                }
            }
        }
    }
    return 0xFF;
}

/* Sets the actor's alpha from the animation entry's current frame. */
static inline void updateActorFade(CharacterModel* obj, ActorObjectEntry* entry) {
    f32 frame;
    s32 idx;

    if (entry->framePending) {
        frame = entry->frame;
    } else {
        frame = ACTGetAnimTime(entry->actor);
    }

    switch (obj->animId) {
    case CHARACTER_ANIM_WALK_UP:
        if ((s32)(u8)obj->charId == CHAR_ID_BOO) {
            idx = 0;
        } else {
            idx = 1;
        }
        break;
    case CHARACTER_ANIM_PITCHER_FIDGET:
        idx = 2;
        break;
    case CHARACTER_ANIM_PITCHER_TAKES_MOUND:
        idx = 3;
        break;
    case CHARACTER_ANIM_STRUCK_OUT_CHARGE:
        idx = 4;
        break;
    default:
        obj->alpha = 0xFF;
        return;
    }

    obj->alpha = getFadeAlpha(idx, frame);
}

void actorFadeTask(void) {
    ActorFadeTask* task = (ActorFadeTask*)currentDrawingItem;
    CharacterModel* obj = task->obj;
    ActorObjectEntry* entry = task->entry;

    if (obj->active == 0 || obj->charId != task->charId) {
        removeCurrentDrawingItem();
        return;
    }
    updateActorFade(obj, entry);
}

/* updateActorFade with a u16 row index: the game carries two copies of this
 * body, and updateBooFade's masks the index where the task's does not. */
static inline void updateActorFadeU16(CharacterModel* obj, ActorObjectEntry* entry) {
    f32 frame;
    u16 idx;

    if (entry->framePending) {
        frame = entry->frame;
    } else {
        frame = ACTGetAnimTime(entry->actor);
    }

    switch (obj->animId) {
    case CHARACTER_ANIM_WALK_UP:
        if ((s32)(u8)obj->charId == CHAR_ID_BOO) {
            idx = 0;
        } else {
            idx = 1;
        }
        break;
    case CHARACTER_ANIM_PITCHER_FIDGET:
        idx = 2;
        break;
    case CHARACTER_ANIM_PITCHER_TAKES_MOUND:
        idx = 3;
        break;
    case CHARACTER_ANIM_STRUCK_OUT_CHARGE:
        idx = 4;
        break;
    default:
        obj->alpha = 0xFF;
        return;
    }

    obj->alpha = getFadeAlpha(idx, frame);
}

void updateBooFade(CharacterModel* obj, ActorObjectEntry* entry) {
    updateActorFadeU16(obj, entry);
}
