#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_animationInit
#include "header_rep_data.h"
#include "game/animation/animation_init.h"
#include "game/animation/animation_dispatch.h"
#include "game/math/game_math.h"
#include "Dolphin/stl.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "HugeAnimStruct.h"

extern AnimScreenState* g_pCutsceneState;

/* Trailing fields of one vsSituations row (0x40 bytes each). */
typedef struct AnimVsRow {
    /*0x00*/ u8 _00[0x34];
    /*0x34*/ s32 _34;
    /*0x38*/ s32 _38;
    /*0x3C*/ s32 _3C;
} AnimVsRow;

#define VS_ROW_COUNT 33

#define ANIM_OBJ(i) ((AnimObject*)hugeAnimStruct.objects[i])
extern AnimVsRow vsSituations[VS_ROW_COUNT];
extern AnimSetupEntry animSetupEntries[];
extern AnimSetupEntry animSetupFielderEntries[];
extern AnimSetupEntry animSetupScriptEntries[];
extern u8 *animSetupScripts[];

// Narrower than File_0x8001b918.h: every call here truncates the frame offset to
// a halfword and the handedness flag to a byte, as these declarations do.
extern void AnimateCharacter(int charId, int animId, int a2, int a3, int a4, s16 a5, u8 a6, int a7);
extern void QueueCharacterAnimation(int charId, int animId, int a2, int a3, int a4, u8 a5, int a6);

// .text:0x000250FC size:0xE8
void initializeAnimations(void) {
    s32 i;

    for (g_pCutsceneState->active = (i = 0); i < VS_ROW_COUNT; i++) {
        vsSituations[i]._34 = 0;
        vsSituations[i]._38 = 0;
        vsSituations[i]._3C = 0;
    }
    g_pCutsceneState->lastSituationPriority = 0;
}

// .text:0x00024F24 size:0x1D8
void animSetup_startScript(int scriptIndex) {
    u8 *cursor = animSetupScripts[scriptIndex];
    s32 extraRoll = 0;
    s32 i;

    for (i = 0; i < ANIM_SLOT_COUNT; i++) {
        g_pCutsceneState->setupIndex[i] = -1;
    }
    g_pCutsceneState->active = 1;
    g_pCutsceneState->frame = 0;
    g_pCutsceneState->skipped = 0;
    g_pCutsceneState->mode = scriptIndex;
    g_pCutsceneState->_25F = 1;
    g_pCutsceneState->_27D = 0;
    g_pCutsceneState->footstepShakeActive = 0;
    g_pCutsceneState->commandFrames = 0;
    g_pCutsceneState->canSkip = 1;

    g_pCutsceneState->endFrame = *cursor * 10;
    if (*++cursor == 0xFD) {
        extraRoll = 2;
        cursor++;
    }
    g_pCutsceneState->cameraScene = *cursor++;
    if (extraRoll != 0) {
        g_pCutsceneState->cameraScene += RandomInt_Sim(extraRoll);
    }
    for (;;) {
        u8 index = *cursor;
        if (index == 0xFE) {
            break;
        }
        cursor++;
        g_pCutsceneState->setupIndex[animSetupScriptEntries[index].slot] = index;
    }
}

// .text:0x00024F20 size:0x4
void fn_3_24F20(void) {
}

// .text:0x00024EA0 size:0x80
void animSetup_clearSlots(void) {
    int i;

    for (i = 0; i < ANIM_SLOT_COUNT; i++) {
        g_pCutsceneState->setupIndex[i] = -1;
        memset(&g_pCutsceneState->actors[i], 0, sizeof(CutsceneActor));
        g_pCutsceneState->displayState[i] = 0;
    }
}

// .text:0x00024DBC size:0xE4
void animSetup_resetState(int value) {
    int i;

    for (i = 0; i < ANIM_SLOT_COUNT; i++) {
        g_pCutsceneState->setupIndex[i] = -1;
        memset(&g_pCutsceneState->actors[i], 0, sizeof(CutsceneActor));
        g_pCutsceneState->displayState[i] = 0;
    }
    resetAndRunAnimations(0);
    g_pCutsceneState->active = 1;
    g_pCutsceneState->frame = 0;
    g_pCutsceneState->skipped = 0;
    g_pCutsceneState->mode = value;
    g_pCutsceneState->_25F = 1;
    g_pCutsceneState->_27D = 0;
    g_pCutsceneState->footstepShakeActive = 0;
    g_pCutsceneState->commandFrames = 0;
    g_pCutsceneState->canSkip = 1;
}

// .text:0x00024ADC size:0x2E0
void animSetup_applyEntry(int setupIndex, int queueAnim) {
    AnimSetupEntry *entry;
    s32 slot;
    AnimObject *obj;
    InMemRunnerType *runner;
    f32 direction;
    s32 animFlag;

    entry = &animSetupEntries[setupIndex];
    slot = entry->slot;
    g_pCutsceneState->setupIndex[slot] = setupIndex;
    if (slot <= 8) {
        obj = ANIM_OBJ(slot);
        if (entry->keepPosition == 0) {
            memcpy(&g_Fielders[slot], entry, 0xC);
            if (obj != NULL) {
                memcpy(&obj->pos, entry, 0xC);
            }
        }
        direction = entry->direction;
        g_pCutsceneState->actors[slot].angle = direction;
        g_Fielders[slot].desiredMovementDirection = direction;
        if (obj != NULL) {
            obj->rotation.y = entry->direction;
            obj->displayState = 1;
        }
        if (entry->animId >= 0x69 && entry->animId < 0x75) {
            animFlag = 0;
        } else {
            animFlag = g_Fielders[slot].throwingHandedness;
        }
        g_pCutsceneState->displayState[slot] = 1;
        g_pCutsceneState->isPosed[slot] = 1;
    } else if (slot <= 12) {
        obj = ANIM_OBJ(slot);
        if (slot == 10) {
            if (obj == NULL) {
                return;
            }
        } else if (slot == 11) {
            if (obj == NULL) {
                return;
            }
        } else if (slot == 12) {
            if (obj == NULL) {
                return;
            }
        }
        runner = &g_Runners[slot - 9];
        if (entry->keepPosition == 0) {
            memcpy(runner, entry, 0xC);
            if (obj != NULL) {
                memcpy(&obj->pos, entry, 0xC);
            }
        }
        direction = entry->direction;
        g_pCutsceneState->actors[slot].angle = direction;
        runner->runningAngle = direction;
        if (obj != NULL) {
            obj->rotation.y = entry->direction;
            obj->displayState = 1;
        }
        g_pCutsceneState->displayState[slot] = 1;
        g_pCutsceneState->isPosed[slot] = 1;
        if (slot == 9) {
            if (g_pCutsceneState->mode == 0 || g_pCutsceneState->mode == 1) {
                if (g_Batter.batterHand == BATTING_HAND_LEFT) {
                    animFlag = 0;
                } else {
                    animFlag = 1;
                }
            } else {
                animFlag = 0;
            }
        } else {
            animFlag = 0;
        }
    }

    if (queueAnim == 0) {
        AnimateCharacter(slot, entry->animId, entry->loop, entry->startMode, entry->_18, entry->startFrame, animFlag, 0);
    } else {
        QueueCharacterAnimation(slot, entry->animId, entry->loop, entry->_18, entry->startFrame, animFlag, 0);
    }
}

// .text:0x000249E8 size:0xF4
void animSetup_applyFielderEntry(int setupIndex) {
    AnimSetupEntry *entry;
    f32 direction;
    int i;
    u8 slot;

    entry = &animSetupFielderEntries[setupIndex];
    slot = entry->slot;

    for (i = 0; i < 9; i++) {
        if (slot == g_Fielders[i].rosterLocSkippingCap) {
            g_pCutsceneState->setupIndex[i] = setupIndex;
            if (entry->keepPosition == 0) {
                memcpy(&g_Fielders[i], entry, 0xC);
            }
            direction = entry->direction;
            g_pCutsceneState->actors[i].angle = direction;
            g_Fielders[i].desiredMovementDirection = direction;
            g_pCutsceneState->displayState[i] = 1;
            AnimateCharacter(i, entry->animId, entry->loop, entry->startMode, entry->_18, entry->startFrame, 0, 0);
        }
    }
}
