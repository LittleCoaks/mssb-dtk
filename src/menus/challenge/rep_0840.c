#include "menus/challenge/rep_0840.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0840
#include "header_rep_data.h"
#include "game/challenge/challenge_state.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/mtx.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_work.h"

extern ChallengeState *challengeState;
extern MenuWorkBuffer *menuWork;

extern void challengeMapActor_setState(s32 arg0, s32 arg1);
extern void mapObject_setState(s32 arg0, s32 arg1);
extern void playMenuSound(s32 arg0);
extern s32 mapActor_hasLanded(s32 arg0);
extern void mapActor_setResult(s32 arg0, s32 arg1);
extern void mapActor_placeAt(s32 arg0, Vec *arg1);
extern void *memcpy(void *dest, const void *src, size_t n);

// Nodes at the two ends of the secret map's warps
enum { NODE_WARP_A_END = 18, NODE_WARP_A = 48, NODE_TOY_FIELD = 50 };

// .text:0x0003BD88 size:0x2B4 mapped:0x8067AE1C
void challengeMap_warpTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;

    switch (item->phase) {
        case 0:
            item->timer = 1;
            item->phase = 1;
            break;
        case 1:
            if (item->timer-- != 0) {
                break;
            }
            challengeMapActor_setState(0, 0x13);
            item->timer = 50;
            item->phase = 2;
            break;
        case 2:
            if (item->timer == 0xc) {
                if (challengeState->currentNode == NODE_WARP_A_END) {
                    mapObject_setState(0x19, 9);
                } else {
                    mapObject_setState(0x1a, 9);
                }
            }
            if (item->timer-- == 0) {
                playMenuSound(0xb);
            }
            if (mapActor_hasLanded(0) == 1) {
                mapActor_setResult(0, 0);
                item->phase = 3;
            }
            break;
        case 3:
            item->phase = 4;
            break;
        case 4: {
            Vec vec;

            if (challengeState->targetNode == NODE_WARP_A) {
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
            item->phase = 5;
            break;
        }
        case 5:
            challengeMapActor_setState(0, 0x14);
            item->phase = 6;
            break;
        case 6:
            if (mapActor_hasLanded(0) == 1) {
                mapActor_setResult(0, 0);
                challengeMapActor_setState(0, 4);
                if (challengeState->targetNode == NODE_WARP_A) {
                    challengeState->currentNode = NODE_TOY_FIELD;
                    challengeState->targetNode = NODE_TOY_FIELD;
                } else {
                    challengeState->currentNode = NODE_WARP_A_END;
                    challengeState->targetNode = NODE_WARP_A_END;
                }
                item->phase = 7;
            }
            break;
        case 7:
            item->parent->childResult = 1;
            removeCurrentDrawingItem();
            item->phase = 0;
            break;
    }

    if (menuWork->skipEvent == 1) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
    }
}
