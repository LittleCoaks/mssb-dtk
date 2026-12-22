#define SQRT2_LINKAGE static
#include "menus/challenge/challenge_map_events.h"
#include "main/system/scene_task_list.h"
#include "main/frontend/mb_subfunc.h"
#include "game/challenge/challenge_state.h"
#include "game/UnknownHomes_Game.h"
#include "menus/challenge/challenge_screen.h"
#include "menus/options/options_ui.h"
#include "menus/system/menu_camera.h"
#include "menus/challenge/challenge_map_objects.h"
#include "menus/challenge/text_92394.h"
#include "menus/challenge/challenge_character_progress.h"
#include "menus/character_select/character_select_overlay.h"
#include "menus/challenge/challenge_map_models.h"
#include "static/UnknownHomes_Static.h"
#include "menus/challenge/challenge_tables.h"

extern ChallengeState *challengeState;
extern u8 *largeMenuTable;
extern u8 *menuWork;

#define WORK_U8(off) (*(u8 *)(menuWork + 0x190000 + (off)))
#define WORK_S16(off) (*(s16 *)(menuWork + 0x190000 + (off)))
#define WORK_S8(off) (*(s8 *)(menuWork + 0x190000 + (off)))
#define WORK_U32(off) (*(u32 *)(menuWork + 0x190000 + (off)))

u32 playMenuSound(u32 id);

typedef struct TextSceneNode {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct DrawingSceneStruct *prev;
    /* 0x08 */ struct DrawingSceneStruct *next;
    /* 0x0C */ struct DrawingSceneStruct *currentDrawingItem;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 frame;
    /* 0x18 */ u8 scratch18[0x10];
    /* 0x28 */ s8 phase;
} TextSceneNode;

enum {
    MAP_NODE_ID = 2,
    MAP_NODE_STATE = 3,
    MAP_NODE_CAPTAIN = 5,
    MAP_NODE_BYTE_6 = 6,
    MAP_NODE_SIZE = 10,
    MAP_NODE_COUNT = 51
};

#define MAP_FIELD(i, field) (challengeState->_40EE[(i) * MAP_NODE_SIZE + (field)])
#define MENU_FLAG(row, col) (largeMenuTable[0x162604 + (row) * 0x46 + (col)])

static inline void clearMapNodeIfActive(s32 index, u8 first, u8 second) {
    if ((MAP_FIELD(index, MAP_NODE_ID) == first && MAP_FIELD(index, MAP_NODE_STATE) == 1) ||
        (MAP_FIELD(index, MAP_NODE_ID) == second && MAP_FIELD(index, MAP_NODE_STATE) == 1)) {
        MAP_FIELD(index, MAP_NODE_STATE) = 0;
    }
}

// .text:0x000405B4 size:0x1D8 mapped:0x8067F648
void mapEvent_raiseCaptainMarker(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        if (challenge_isMapCaptainUnrecruited(challengeState->_16C2) == FALSE) {
            node->timer = 180;
            MAP_FIELD(challengeState->_16C2, MAP_NODE_STATE) = 2;
            WORK_S8(0x7854) = MAP_FIELD(challengeState->_16C2, MAP_NODE_CAPTAIN);
            mapObject_placeOnMap(WORK_S8(0x7854) + 10);
            mapObject_placeOnMap(WORK_S8(0x7854) + 16);
            mapObject_setState(WORK_S8(0x7854) + 10, 12);
            MENU_FLAG(6, 25) = TRUE;
            node->phase = 1;
        } else {
            node->phase = 2;
        }
        break;
    case 1:
        if (node->timer == 150) {
            playMenuSound(65);
        }
        if (node->timer-- == 0) {
            node->phase = 2;
        }
        break;
    case 2:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
        break;
    }
    if (WORK_U8(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0004041C size:0x198 mapped:0x8067F4B0
void mapEvent_markCaptainNode(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        if (challenge_isMapCaptainUnrecruited(challengeState->_16C2) == FALSE) {
            node->timer = 180;
            MAP_FIELD(challengeState->_16C2, MAP_NODE_STATE) = 2;
            WORK_S8(0x7854) = MAP_FIELD(challengeState->_16C2, MAP_NODE_CAPTAIN);
            MENU_FLAG(6, 25) = TRUE;
            playMenuSound(3);
            node->phase = 1;
        } else {
            node->phase = 2;
        }
        break;
    case 1:
        if (node->timer-- == 0) {
            node->phase = 2;
        }
        break;
    case 2:
        MAP_FIELD(challengeState->_16C2, MAP_NODE_STATE) = 3;
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
        break;
    }
    if (WORK_U8(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003FDE0 size:0x63C mapped:0x8067EE74
void mapEvent_openNextArea(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    E(s16, CHALLENGE_CAPTAIN) id;
    s32 i;

    switch (node->phase) {
    case 0:
        node->timer = 70;
        id = challengeAreaOrder[challengeState->captain][challengeState->stage + 1];
        WORK_S8(0x7851) = -1;
        if (challengeAreaOrder[challengeState->captain][challengeState->stage] != CHALLENGE_CAPTAIN_BOWSER) {
            for (i = 0; i < MAP_NODE_COUNT; i++) {
                if (id == MAP_FIELD(i, MAP_NODE_ID) && MAP_FIELD(i, MAP_NODE_STATE) == 1) {
                    MAP_FIELD(i, MAP_NODE_STATE) = 0;
                    WORK_S8(0x7851) = id;
                }
            }
        }
        if (WORK_S8(0x7851) != -1) {
            challengeState->_440C[WORK_S8(0x7851)] = TRUE;
            switch (challengeState->captain) {
            case CHALLENGE_CAPTAIN_MARIO:
                if (WORK_S8(0x7851) == CHALLENGE_CAPTAIN_DK) {
                    for (i = 0; i < MAP_NODE_COUNT; i++) {
                        clearMapNodeIfActive(i, 6, 8);
                    }
                }
                break;
            case CHALLENGE_CAPTAIN_PEACH:
                if (WORK_S8(0x7851) == CHALLENGE_CAPTAIN_DK) {
                    for (i = 0; i < MAP_NODE_COUNT; i++) {
                        clearMapNodeIfActive(i, 6, 8);
                    }
                }
                break;
            case CHALLENGE_CAPTAIN_WARIO:
                if (WORK_S8(0x7851) == CHALLENGE_CAPTAIN_PEACH) {
                    for (i = 0; i < MAP_NODE_COUNT; i++) {
                        clearMapNodeIfActive(i, 6, 7);
                    }
                }
                break;
            case 3:
                break;
            }
            MENU_FLAG(3, 15) = TRUE;
            playMenuSound(4);
            node->phase = 1;
        } else {
            node->phase = 4;
        }
        break;
    case 1:
        if (node->timer-- == 0) {
            mapObject_setState(WORK_S8(0x7851) + 1, 7);
            if (WORK_S8(0x7851) == CHALLENGE_CAPTAIN_WARIO) {
                mapObject_setState(7, 7);
            }
            node->timer = 60;
            node->phase = 2;
        }
        break;
    case 2:
        if (node->timer-- == 0) {
            if (WORK_S8(0x7851) == CHALLENGE_CAPTAIN_BOWSER) {
                MENU_FLAG(3, 17) = TRUE;
                node->timer = 16;
                node->phase = 3;
            } else {
                node->phase = 4;
            }
        }
        break;
    case 3:
        if (node->timer-- == 0) {
            challengeState->_4416[0x441A - 0x4416] = 1;
            node->phase = 4;
        }
        break;
    case 4:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
        break;
    }
    if (WORK_U8(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003FA14 size:0x3CC mapped:0x8067EAA8
void mapEvent_countCoinsUp(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        WORK_S16(0x7740) = 0;
        WORK_S16(0x7734) = challengeState->_43BC;
        WORK_S16(0x7736) = WORK_S16(0x773C) = *(s16 *)challengeState->_43BE;
        WORK_S16(0x773A) = 0;
        WORK_S16(0x7738) = WORK_S16(0x7734) / 2;
        node->phase = 1;
        break;
    case 1:
        WORK_S16(0x773A) *= 2;
        if (WORK_S16(0x773A) == 0) {
            WORK_S16(0x773A)++;
        }
        WORK_S16(0x7736) += WORK_S16(0x773A);
        WORK_S16(0x773A)++;
        MENU_FLAG(6, 45) = TRUE;
        WORK_U32(0x76A8) = playMenuSound(55);
        if (WORK_S16(0x7736) >= WORK_S16(0x7738) || WORK_S16(0x7736) >= WORK_S16(0x7734)) {
            if (WORK_S16(0x7736) >= WORK_S16(0x7734)) {
                WORK_S16(0x7736) -= WORK_S16(0x773A);
                if (WORK_S16(0x7736) < 1) {
                    WORK_S16(0x7736) = 1;
                }
            }
            node->phase = 2;
        }
        if (g_PadInput[WORK_S8(MENU_WORK_ACTIVE_PORT)].trg & INPUT_BUTTON_A) {
            WORK_S16(0x7736) = WORK_S16(0x7734);
            node->phase = 4;
        }
        break;
    case 2:
        if (WORK_S16(0x7736) >= WORK_S16(0x7734)) {
            WORK_S16(0x7736) = WORK_S16(0x7734);
            node->phase = 4;
        } else {
            WORK_S16(0x7736) += (WORK_S16(0x7734) - WORK_S16(0x7736)) / 20;
            WORK_S16(0x7736)++;
            MENU_FLAG(6, 45) = TRUE;
            WORK_U32(0x76A8) = playMenuSound(55);
            if (g_PadInput[WORK_S8(MENU_WORK_ACTIVE_PORT)].trg & INPUT_BUTTON_A) {
                WORK_S16(0x7736) = WORK_S16(0x7734);
                node->phase = 4;
            }
        }
        break;
    case 3:
        break;
    case 4:
        node->timer = 10;
        node->phase = 5;
        break;
    case 5:
        if (node->timer-- == 0) {
            WORK_S16(0x7740) = 1;
            WORK_S16(0x773E) = 0;
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            node->phase = 0;
        }
        break;
    }
    if (WORK_U8(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003F66C size:0x3A8 mapped:0x8067E700
void mapEvent_countCoinsDown(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        WORK_S16(0x7740) = 0;
        WORK_S16(0x7734) = challengeState->_43BC;
        WORK_S16(0x7736) = WORK_S16(0x773C) = *(s16 *)challengeState->_43BE;
        WORK_S16(0x773A) = 0;
        WORK_S16(0x7738) = WORK_S16(0x7734) + (WORK_S16(0x7736) - WORK_S16(0x7734)) / 2;
        node->phase = 1;
        break;
    case 1:
        WORK_S16(0x773A) *= 2;
        if (WORK_S16(0x773A) == 0) {
            WORK_S16(0x773A)++;
        }
        WORK_S16(0x7736) -= WORK_S16(0x773A);
        WORK_S16(0x773A)++;
        MENU_FLAG(7, 45) = TRUE;
        WORK_U32(0x76A8) = playMenuSound(55);
        if (WORK_S16(0x7736) <= WORK_S16(0x7734)) {
            WORK_S16(0x7736) = WORK_S16(0x7734);
            node->phase = 4;
        } else if (WORK_S16(0x7736) <= WORK_S16(0x7738)) {
            WORK_S16(0x7736) = WORK_S16(0x7738);
            node->phase = 2;
        }
        if (g_PadInput[WORK_S8(MENU_WORK_ACTIVE_PORT)].trg & INPUT_BUTTON_A) {
            WORK_S16(0x7736) = WORK_S16(0x7734);
            node->phase = 4;
        }
        break;
    case 2:
        WORK_S16(0x7736) += (WORK_S16(0x7734) - WORK_S16(0x7736)) / 20;
        WORK_S16(0x7736)--;
        WORK_U32(0x76A8) = playMenuSound(55);
        MENU_FLAG(7, 45) = TRUE;
        if (WORK_S16(0x7736) <= WORK_S16(0x7734)) {
            WORK_S16(0x7736) = WORK_S16(0x7734);
            node->phase = 4;
        } else if (g_PadInput[WORK_S8(MENU_WORK_ACTIVE_PORT)].trg & INPUT_BUTTON_A) {
            WORK_S16(0x7736) = WORK_S16(0x7734);
            node->phase = 4;
        }
        break;
    case 3:
        break;
    case 4:
        node->timer = 10;
        node->phase = 5;
        break;
    case 5:
        if (node->timer-- == 0) {
            WORK_S16(0x7740) = 1;
            WORK_S16(0x773E) = 0;
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            node->phase = 0;
        }
        break;
    }
    if (WORK_U8(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003F55C size:0x110 mapped:0x8067E5F0
void fn_2_3F55C(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    ChallengeState *challenge;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 40;
        challenge = challengeState;
        if (challenge->_4416[0x4418 - 0x4416] < 5) {
            playMenuSound(7);
            node->phase = 1;
        } else {
            node->phase = 2;
        }
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->phase = 2;
        }
    } break;
    case 2: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003F44C size:0x110 mapped:0x8067E4E0
void fn_2_3F44C(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    ChallengeState *challenge;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 40;
        challenge = challengeState;
        if (challenge->_4416[0x4418 - 0x4416] != 0) {
            playMenuSound(8);
            node->phase = 1;
        } else {
            node->phase = 2;
        }
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->phase = 2;
        }
    } break;
    case 2: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003F29C size:0x1B0 mapped:0x8067E330
void mapEvent_breakBarrier(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    ChallengeState *challenge;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        largeMenuTable[0x1627B9] = TRUE;
        node->timer = 10;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            challenge = challengeState;
            challenge->_4423[0x4439 - 0x4423] = 0;
            mapObject_setState(8, 0);
            mapObject_placeOnMap(9);
            mapObject_setState(9, 0xb);
            fn_2_46C2C(0, &challengeMapObjectPlacements[9].pos);
            challengeState->_4416[0x441A - 0x4416] = 0;
            MAP_FIELD(41, MAP_NODE_BYTE_6) = 0;
            playMenuSound(5);
            node->timer = 80;
            node->phase = 2;
        }
    } break;
    case 2: {
        if (node->timer == 70) {
            fn_2_46C2C(0, &challengeMapObjectPlacements[9].pos);
        }
        if (node->timer-- == 0) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003F188 size:0x114 mapped:0x8067E21C
void mapEvent_playerWinAnim(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 9);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (mapModels_isActorAnimAtStart(0)) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003F004 size:0x184 mapped:0x8067E098
void mapEvent_playerLoseAnim(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        node->timer = 1;
        node->phase = 1;
        break;
    case 1:
        if (node->timer-- == 0) {
            node->timer = 80;
            fn_2_72054(0, 10);
            node->phase = 2;
        }
        break;
    case 2:
        if ((challengeState->captain == CHALLENGE_CAPTAIN_DK && challengeState->opponentCaptain == CHALLENGE_CAPTAIN_PEACH &&
             challengeState->_16C2 == 11) ||
            (challengeState->captain == CHALLENGE_CAPTAIN_DK && challengeState->opponentCaptain == CHALLENGE_CAPTAIN_BOWSER &&
             challengeState->_16C2 == 42)) {
            if (node->timer-- == 0) {
                node->phase = 3;
            }
        } else if (mapModels_isActorAnimAtStart(0) != 0) {
            node->phase = 3;
        }
        break;
    case 3:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
        break;
    }
    if (WORK_U8(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003EEF0 size:0x114 mapped:0x8067DF84
void mapEvent_playerTieAnim(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 11);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (mapModels_isActorAnimAtStart(0)) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003EDD8 size:0x118 mapped:0x8067DE6C
void mapEvent_playerWinAnimTimed(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 9);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (node->timer-- == 0) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003ECC0 size:0x118 mapped:0x8067DD54
void mapEvent_playerLoseAnimTimed(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 10);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (node->timer-- == 0) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003EBA8 size:0x118 mapped:0x8067DC3C
void mapEvent_playerLoseAnimTimed2(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 10);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (node->timer-- == 0) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003EA44 size:0x164 mapped:0x8067DAD8
void mapEvent_playerBeatsHostAnim(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    ChallengeState *challenge;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 360;
            fn_2_72054(0, 9);
            challenge = challengeState;
            fn_2_72054(challenge->opponentCaptain, 10);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (mapModels_isActorAnimAtStart(0)) {
            node->phase = 3;
        }
    } break;
    case 3: {
        challenge = challengeState;
        if (challenge->captain == CHALLENGE_CAPTAIN_BOWSER) {
            MAP_FIELD(challenge->_16C2, MAP_NODE_STATE) = 3;
        }
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003E918 size:0x12C mapped:0x8067D9AC
void mapEvent_playerTiesHostAnim(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    ChallengeState *challenge;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 11);
            challenge = challengeState;
            fn_2_72054(challenge->opponentCaptain, 11);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (mapModels_isActorAnimAtStart(0)) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

// .text:0x0003E7EC size:0x12C mapped:0x8067D880
void mapEvent_hostBeatsPlayerAnim(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;
    ChallengeState *challenge;
    s8 phase = node->phase;

    switch (phase) {
    case 0: {
        node->timer = 1;
        node->phase = 1;
    } break;
    case 1: {
        if (node->timer-- == 0) {
            node->timer = 60;
            fn_2_72054(0, 10);
            challenge = challengeState;
            fn_2_72054(challenge->opponentCaptain, 9);
            node->phase = 2;
        }
    } break;
    case 2: {
        if (mapModels_isActorAnimAtStart(0)) {
            node->phase = 3;
        }
    } break;
    case 3: {
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    } break;
    }

    if (menuWork[0x19783F] == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        node->phase = 0;
    }
}

static inline void setMapSceneCamera(s32 slot) {
    menuCamera_setPreset(11);
    menuCamera_setFollowSlot(slot);
    menuCamera_setEyeFollowsSlot(TRUE);
    menuCamera_setSpringPreset(1);
}

static inline void endMapSequence(TextSceneNode *node) {
    currentDrawingItem->currentDrawingItem->state = 1;
    removeCurrentDrawingItem();
    node->phase = 0;
}

void mapEvent_openFinalAreaCutscene(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        fn_2_1C490();
        node->timer = 30;
        if (challengeState->stage >= 4 && challengeState->_4446[0] == 0 && challengeState->captain != CHALLENGE_CAPTAIN_BOWSER) {
            challengeState->_4446[0] = 1;
            node->phase = 1;
        } else {
            node->phase = 14;
        }
        break;
    case 1:
        if ((u8)fn_8006862C(120, 0) == FALSE) {
            challengeState->_44F2 = 4;
            setMapSceneCamera(12);
            node->timer = 60;
            node->phase = 2;
            mapObject_setAnimStop(24, 2);
        }
        break;
    case 2:
        if (node->timer-- == 0) {
            node->phase = 3;
        }
        break;
    case 3:
        MENU_FLAG(1, 47) = TRUE;
        node->timer = 200;
        node->phase = 4;
        break;
    case 4:
        if (node->timer-- == 0) {
            node->phase = 5;
        }
        break;
    case 5:
        node->timer = 8;
        node->phase = 6;
        break;
    case 6:
        if (node->timer-- == 0) {
            node->phase = 7;
        }
        break;
    case 7:
        challengeState->_4423[0x4439 - 0x4423] = 0;
        mapObject_setState(8, 0);
        mapObject_placeOnMap(9);
        mapObject_setState(9, 11);
        fn_2_46C2C(0, &challengeMapObjectPlacements[9].pos);
        challengeState->_4416[0x441A - 0x4416] = 0;
        MAP_FIELD(41, MAP_NODE_BYTE_6) = 0;
        playMenuSound(5);
        node->timer = 80;
        node->phase = 8;
        break;
    case 8:
        if (node->timer == 70) {
            fn_2_46C2C(0, &challengeMapObjectPlacements[9].pos);
        }
        if (node->timer-- == 0) {
            node->phase = 9;
        }
        break;
    case 9:
        mapObject_setState(24, 15);
        node->timer = 200;
        node->phase = 10;
        break;
    case 10:
        if (node->timer-- == 0) {
            node->phase = 11;
        }
        break;
    case 11:
        if ((u8)fn_80068514(120, 127) == FALSE) {
            node->phase = 12;
        }
        break;
    case 12:
        setMapSceneCamera(0);
        node->timer = 60;
        node->phase = 13;
        break;
    case 13:
        if (node->timer-- == 0) {
            challengeState->_44F2 = 0;
            node->phase = 14;
        }
        break;
    case 14:
        fn_2_1C41C();
        endMapSequence(node);
        break;
    }
    node->frame++;
    if (node->frame == 166) {
        WORK_U32(0x76A8) = playMenuSound(58);
    } else if (node->frame == 246) {
        WORK_U32(0x76A8) = playMenuSound(59);
    } else if (node->frame == 326) {
        WORK_U32(0x76A8) = playMenuSound(62);
    } else if (node->frame == 336) {
    } else if (node->frame == 516) {
    } else if (node->frame == 316) {
        WORK_U32(0x76A8) = playMenuSound(60);
    }
    if (WORK_U8(0x783F) == TRUE) {
        endMapSequence(node);
    }
}

void mapEvent_finalAreaCutsceneAsBowser(void) {
    TextSceneNode *node = (TextSceneNode *)currentDrawingItem;

    switch (node->phase) {
    case 0:
        fn_2_1C490();
        node->timer = 30;
        if (challengeState->stage >= 5 && challengeState->_4446[1] == 0 &&
            challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
            challengeState->_4446[1] = 1;
            node->phase = 1;
        } else {
            node->phase = 14;
        }
        break;
    case 1:
        if ((u8)fn_8006862C(120, 0) == FALSE) {
            challengeState->_44F2 = 4;
            setMapSceneCamera(12);
            node->timer = 60;
            node->phase = 2;
        }
        break;
    case 2:
        if (node->timer-- == 0) {
            node->phase = 3;
        }
        break;
    case 3:
        largeMenuTable[0x162679] = TRUE;
        node->timer = 200;
        node->phase = 4;
        break;
    case 4:
        if (node->timer-- == 0) {
            node->phase = 5;
        }
        break;
    case 5:
        node->timer = 188;
        node->phase = 6;
        break;
    case 6:
        if (node->timer-- == 0) {
            node->phase = 7;
        }
        break;
    case 7:
        if ((u8)fn_80068514(120, 127) == FALSE) {
            node->phase = 12;
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    case 12:
        setMapSceneCamera(0);
        node->timer = 60;
        node->phase = 13;
        break;
    case 13:
        if (node->timer-- == 0) {
            challengeState->_44F2 = 0;
            node->phase = 14;
        }
        break;
    case 14:
        fn_2_1C41C();
        endMapSequence(node);
        break;
    }

    node->frame++;
    if (node->frame == 166) {
        WORK_U32(0x76A8) = playMenuSound(58);
    } else if (node->frame == 246) {
        WORK_U32(0x76A8) = playMenuSound(59);
    } else if (node->frame == 326) {
        /* Empty in the original game; these frames were left without a cue. */
    } else if (node->frame == 266) {
    } else if (node->frame == 366) {
    } else if (node->frame == 316) {
        WORK_U32(0x76A8) = playMenuSound(60);
    }

    if (WORK_U8(0x783F) == TRUE) {
        endMapSequence(node);
    }
}
