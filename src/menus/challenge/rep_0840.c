#include "menus/challenge/rep_0840.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0840
#include "header_rep_data.h"
#include "game/challenge/challenge_state.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/mtx.h"
#include "menus/challenge/challenge_tables.h"

extern ChallengeState *challengeState;
extern u8 *menuWork;

extern void fn_2_72054(s32 arg0, s32 arg1);
extern void mapObject_setState(s32 arg0, s32 arg1);
extern void playMenuSound(s32 arg0);
extern s32 mapActor_hasLanded(s32 arg0);
extern void mapActor_setResult(s32 arg0, s32 arg1);
extern void mapActor_placeAt(s32 arg0, Vec *arg1);
extern void *memcpy(void *dest, const void *src, size_t n);

// Per-node step counter and frame timer this scene keeps in its drawing node.
#define SCENE_STEP(item) (*(s8 *)((u8 *)(item) + 0x28))
#define SCENE_TIMER(item) (*(s16 *)((u8 *)(item) + 0x14))

// .text:0x0003BD88 size:0x2B4 mapped:0x8067AE1C
void fn_2_3BD88(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (SCENE_STEP(item)) {
        case 0:
            SCENE_TIMER(item) = 1;
            SCENE_STEP(item) = 1;
            break;
        case 1:
            if (SCENE_TIMER(item)-- != 0) {
                break;
            }
            fn_2_72054(0, 0x13);
            SCENE_TIMER(item) = 0x32;
            SCENE_STEP(item) = 2;
            break;
        case 2:
            if (SCENE_TIMER(item) == 0xc) {
                if (challengeState->_16C2 == 0x12) {
                    mapObject_setState(0x19, 9);
                } else {
                    mapObject_setState(0x1a, 9);
                }
            }
            if (SCENE_TIMER(item)-- == 0) {
                playMenuSound(0xb);
            }
            if (mapActor_hasLanded(0) == 1) {
                mapActor_setResult(0, 0);
                SCENE_STEP(item) = 3;
            }
            break;
        case 3:
            SCENE_STEP(item) = 4;
            break;
        case 4: {
            Vec vec;

            if (challengeState->_16C0 == 0x30) {
                memcpy(&vec, &challengeMapObjectPlacements[26].pos, sizeof(Vec));
                PSVECScale(&vec, 0.5f, &vec);
                mapActor_placeAt(0, &vec);
                mapObject_setState(0x1a, 9);
            } else {
                memcpy(&vec, &challengeMapObjectPlacements[25].pos, sizeof(Vec));
                PSVECScale(&vec, 0.5f, &vec);
                mapActor_placeAt(0, &vec);
                mapObject_setState(0x19, 9);
            }
            SCENE_STEP(item) = 5;
            break;
        }
        case 5:
            fn_2_72054(0, 0x14);
            SCENE_STEP(item) = 6;
            break;
        case 6:
            if (mapActor_hasLanded(0) == 1) {
                mapActor_setResult(0, 0);
                fn_2_72054(0, 4);
                if (challengeState->_16C0 == 0x30) {
                    challengeState->_16C2 = 0x32;
                    challengeState->_16C0 = 0x32;
                } else {
                    challengeState->_16C2 = 0x12;
                    challengeState->_16C0 = 0x12;
                }
                SCENE_STEP(item) = 7;
            }
            break;
        case 7:
            item->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            SCENE_STEP(item) = 0;
            break;
    }

    if (menuWork[0x190000 + 0x783f] == 1) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        SCENE_STEP(item) = 0;
    }
}
