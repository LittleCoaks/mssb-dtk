#include "menus/challenge/rep_0840.h"
#include "menus/system/menu_work_buffer.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0840
#include "header_rep_data.h"
#include "game/challenge/challenge_state.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/mtx.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_work.h"


extern void mapActor_setState(s32 arg0, s32 arg1);
extern void mapObject_setState(s32 arg0, s32 arg1);
extern void playMenuSound(s32 arg0);
extern void *memcpy(void *dest, const void *src, size_t n);

// Phases of challengeMap_warpTask.
typedef enum ChallengeWarpPhase {
    WARP_PHASE_START = 0,
    WARP_PHASE_WAIT = 1,
    WARP_PHASE_JUMP_IN = 2,
    WARP_PHASE_PAUSE = 3,
    WARP_PHASE_PLACE_AT_EXIT = 4,
    WARP_PHASE_JUMP_OUT = 5,
    WARP_PHASE_WAIT_LANDED = 6,
    WARP_PHASE_FINISH = 7,
} ChallengeWarpPhase;

// Nodes at the two ends of the secret map's warps
enum { NODE_WARP_A_END = 18, NODE_WARP_A = 48, NODE_TOY_FIELD = 50 };

// .text:0x0003BD88 size:0x2B4 mapped:0x8067AE1C
void challengeMap_warpTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;

    switch (item->phase) {
        case WARP_PHASE_START:
            item->timer = 1;
            item->phase = WARP_PHASE_WAIT;
            break;
        case WARP_PHASE_WAIT:
            if (item->timer-- != 0) {
                break;
            }
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_JUMP_INTO_WARP);
            item->timer = 50;
            item->phase = WARP_PHASE_JUMP_IN;
            break;
        case WARP_PHASE_JUMP_IN:
            if (item->timer == 0xc) {
                if (challengeState->currentNode == NODE_WARP_A_END) {
                    mapObject_setState(MAP_OBJECT_WARP_A, MAP_OBJECT_STATE_WARP_USE);
                } else {
                    mapObject_setState(MAP_OBJECT_WARP_B, MAP_OBJECT_STATE_WARP_USE);
                }
            }
            if (item->timer-- == 0) {
                playMenuSound(0xb);
            }
            if (mapActor_hasLanded(MAP_ACTOR_PLAYER) == 1) {
                mapActor_setResult(MAP_ACTOR_PLAYER, 0);
                item->phase = WARP_PHASE_PAUSE;
            }
            break;
        case WARP_PHASE_PAUSE:
            item->phase = WARP_PHASE_PLACE_AT_EXIT;
            break;
        case WARP_PHASE_PLACE_AT_EXIT: {
            Vec vec;

            if (challengeState->targetNode == NODE_WARP_A) {
                memcpy(&vec, &challengeMapObjectPlacements[MAP_OBJECT_WARP_B].pos, sizeof(Vec));
                PSVECScale(&vec, 0.5f, &vec);
                mapActor_placeAt(MAP_ACTOR_PLAYER, &vec);
                mapObject_setState(MAP_OBJECT_WARP_B, MAP_OBJECT_STATE_WARP_USE);
            } else {
                memcpy(&vec, &challengeMapObjectPlacements[MAP_OBJECT_WARP_A].pos, sizeof(Vec));
                PSVECScale(&vec, 0.5f, &vec);
                mapActor_placeAt(MAP_ACTOR_PLAYER, &vec);
                mapObject_setState(MAP_OBJECT_WARP_A, MAP_OBJECT_STATE_WARP_USE);
            }
            item->phase = WARP_PHASE_JUMP_OUT;
            break;
        }
        case WARP_PHASE_JUMP_OUT:
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_JUMP_OUT_OF_WARP);
            item->phase = WARP_PHASE_WAIT_LANDED;
            break;
        case WARP_PHASE_WAIT_LANDED:
            if (mapActor_hasLanded(MAP_ACTOR_PLAYER) == 1) {
                mapActor_setResult(MAP_ACTOR_PLAYER, 0);
                mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_STAND_CHECK_CONTACT);
                if (challengeState->targetNode == NODE_WARP_A) {
                    challengeState->currentNode = NODE_TOY_FIELD;
                    challengeState->targetNode = NODE_TOY_FIELD;
                } else {
                    challengeState->currentNode = NODE_WARP_A_END;
                    challengeState->targetNode = NODE_WARP_A_END;
                }
                item->phase = WARP_PHASE_FINISH;
            }
            break;
        case WARP_PHASE_FINISH:
            item->parent->childResult = 1;
            removeCurrentDrawingItem();
            item->phase = WARP_PHASE_START;
            break;
    }

    if (menuWork->skipEvent == 1) {
        currentDrawingItem->currentDrawingItem->state = SCENE_STATE_DONE;
        removeCurrentDrawingItem();
        item->phase = WARP_PHASE_START;
    }
}
