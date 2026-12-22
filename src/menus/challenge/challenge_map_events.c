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
#include "menus/challenge/challenge_work.h"

extern ChallengeState *challengeState;
extern LargeMenuTable *largeMenuTable;
extern MenuWorkBuffer *menuWork;

void menuCamera_setFollowSlot(s16 slot);
void menuCamera_setEyeFollowsSlot(u8 follow);


u32 playMenuSound(u32 id);

#define MAP_NODES (challengeState->mapNodes)

static inline void openNodeOfAreas(s32 index, u8 first, u8 second) {
    if ((MAP_NODES[index].area == first && MAP_NODES[index].state == 1) ||
        (MAP_NODES[index].area == second && MAP_NODES[index].state == 1)) {
        MAP_NODES[index].state = 0;
    }
}

// Tells the parent task that this one is done, then removes it.
static inline void finishTask(ChallengeTask *task) {
    currentDrawingItem->currentDrawingItem->state = 1;
    removeCurrentDrawingItem();
    task->phase = 0;
}

static inline void breakBarrier(void) {
    challengeState->barrierStands = FALSE; // the barrier is no longer there
    mapObject_setState(MAP_OBJECT_BARRIER, MAP_OBJECT_STATE_HIDE);
    mapObject_placeOnMap(MAP_OBJECT_BROKEN_BARRIER);
    mapObject_setState(MAP_OBJECT_BROKEN_BARRIER, MAP_OBJECT_STATE_BARRIER_BREAK);
    challenge_spawnParticleBurst(0, &challengeMapObjectPlacements[MAP_OBJECT_BROKEN_BARRIER].pos);
    challengeState->barrierBreakPending = 0;
    MAP_NODES[41].isBlocked = 0; // opens the way behind the barrier
    playMenuSound(5);
}

// .text:0x000405B4 size:0x1D8 mapped:0x8067F648
void mapEvent_raiseCaptainMarker(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        if (challenge_isMapCaptainUnrecruited(challengeState->currentNode) == FALSE) {
            task->timer = 180;
            MAP_NODES[challengeState->currentNode].state = 2;
            menuWork->beatenCaptain = MAP_NODES[challengeState->currentNode].captain;
            mapObject_placeOnMap(menuWork->beatenCaptain + MAP_OBJECT_MARKER_FIRST);
            mapObject_placeOnMap(menuWork->beatenCaptain + 16);
            mapObject_setState(menuWork->beatenCaptain + MAP_OBJECT_MARKER_FIRST, MAP_OBJECT_STATE_MARKER_APPEAR);
            largeMenuTable->flags[MENU_REQUEST_REFRESH][25] = TRUE;
            task->phase = 1;
        } else {
            task->phase = 2;
        }
        break;
    case 1:
        if (task->timer == 150) {
            playMenuSound(65);
        }
        if (task->timer-- == 0) {
            task->phase = 2;
        }
        break;
    case 2:
        finishTask(task);
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0004041C size:0x198 mapped:0x8067F4B0
void mapEvent_markCaptainNode(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        if (challenge_isMapCaptainUnrecruited(challengeState->currentNode) == FALSE) {
            task->timer = 180;
            MAP_NODES[challengeState->currentNode].state = 2;
            menuWork->beatenCaptain = MAP_NODES[challengeState->currentNode].captain;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][25] = TRUE;
            playMenuSound(3);
            task->phase = 1;
        } else {
            task->phase = 2;
        }
        break;
    case 1:
        if (task->timer-- == 0) {
            task->phase = 2;
        }
        break;
    case 2:
        MAP_NODES[challengeState->currentNode].state = 3;
        finishTask(task);
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003FDE0 size:0x63C mapped:0x8067EE74
void mapEvent_openNextArea(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;
    E(s16, CHALLENGE_CAPTAIN) id;
    s32 i;

    switch (task->phase) {
    case 0:
        task->timer = 70;
        id = challengeAreaOrder[challengeState->captain][challengeState->stage + 1];
        menuWork->nextArea = -1;
        if (challengeAreaOrder[challengeState->captain][challengeState->stage] != CHALLENGE_CAPTAIN_BOWSER) {
            for (i = 0; i < CHALLENGE_MAP_NODE_COUNT; i++) {
                if (id == MAP_NODES[i].area && MAP_NODES[i].state == 1) {
                    MAP_NODES[i].state = 0;
                    menuWork->nextArea = id;
                }
            }
        }
        if (menuWork->nextArea != -1) {
            challengeState->areaOpen[menuWork->nextArea] = TRUE;
            switch (challengeState->captain) {
            case CHALLENGE_CAPTAIN_MARIO:
                if (menuWork->nextArea == CHALLENGE_CAPTAIN_DK) {
                    for (i = 0; i < CHALLENGE_MAP_NODE_COUNT; i++) {
                        openNodeOfAreas(i, 6, 8);
                    }
                }
                break;
            case CHALLENGE_CAPTAIN_PEACH:
                if (menuWork->nextArea == CHALLENGE_CAPTAIN_DK) {
                    for (i = 0; i < CHALLENGE_MAP_NODE_COUNT; i++) {
                        openNodeOfAreas(i, 6, 8);
                    }
                }
                break;
            case CHALLENGE_CAPTAIN_WARIO:
                if (menuWork->nextArea == CHALLENGE_CAPTAIN_PEACH) {
                    for (i = 0; i < CHALLENGE_MAP_NODE_COUNT; i++) {
                        openNodeOfAreas(i, 6, 7);
                    }
                }
                break;
            case 3:
                break;
            }
            largeMenuTable->flags[MENU_REQUEST_RELOAD][15] = TRUE;
            playMenuSound(4);
            task->phase = 1;
        } else {
            task->phase = 4;
        }
        break;
    case 1:
        if (task->timer-- == 0) {
            mapObject_setState(menuWork->nextArea + MAP_OBJECT_AREA_FIRST, MAP_OBJECT_STATE_AREA_OPEN);
            if (menuWork->nextArea == CHALLENGE_CAPTAIN_WARIO) {
                mapObject_setState(MAP_OBJECT_AREA_LAST, MAP_OBJECT_STATE_AREA_OPEN);
            }
            task->timer = 60;
            task->phase = 2;
        }
        break;
    case 2:
        if (task->timer-- == 0) {
            if (menuWork->nextArea == CHALLENGE_CAPTAIN_BOWSER) {
                largeMenuTable->flags[MENU_REQUEST_RELOAD][17] = TRUE;
                task->timer = 16;
                task->phase = 3;
            } else {
                task->phase = 4;
            }
        }
        break;
    case 3:
        if (task->timer-- == 0) {
            challengeState->barrierBreakPending = 1;
            task->phase = 4;
        }
        break;
    case 4:
        finishTask(task);
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003FA14 size:0x3CC mapped:0x8067EAA8
void mapEvent_countCoinsUp(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        menuWork->coinCounterDone = 0;
        menuWork->coinCounterTarget = challengeState->coins;
        menuWork->coinCounterShown = menuWork->coinCounterStart = challengeState->previousCoins;
        menuWork->coinCounterStep = 0;
        menuWork->coinCounterMidpoint = menuWork->coinCounterTarget / 2;
        task->phase = 1;
        break;
    case 1:
        menuWork->coinCounterStep *= 2;
        if (menuWork->coinCounterStep == 0) {
            menuWork->coinCounterStep++;
        }
        menuWork->coinCounterShown += menuWork->coinCounterStep;
        menuWork->coinCounterStep++;
        largeMenuTable->flags[MENU_REQUEST_REFRESH][MAP_GROUP_HUD_COINS] = TRUE;
        menuWork->playingSound = playMenuSound(55);
        if (menuWork->coinCounterShown >= menuWork->coinCounterMidpoint || menuWork->coinCounterShown >= menuWork->coinCounterTarget) {
            if (menuWork->coinCounterShown >= menuWork->coinCounterTarget) {
                menuWork->coinCounterShown -= menuWork->coinCounterStep;
                if (menuWork->coinCounterShown < 1) {
                    menuWork->coinCounterShown = 1;
                }
            }
            task->phase = 2;
        }
        if (g_PadInput[menuWork->activePort].trg & INPUT_BUTTON_A) {
            menuWork->coinCounterShown = menuWork->coinCounterTarget;
            task->phase = 4;
        }
        break;
    case 2:
        if (menuWork->coinCounterShown >= menuWork->coinCounterTarget) {
            menuWork->coinCounterShown = menuWork->coinCounterTarget;
            task->phase = 4;
        } else {
            menuWork->coinCounterShown += (menuWork->coinCounterTarget - menuWork->coinCounterShown) / 20;
            menuWork->coinCounterShown++;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][MAP_GROUP_HUD_COINS] = TRUE;
            menuWork->playingSound = playMenuSound(55);
            if (g_PadInput[menuWork->activePort].trg & INPUT_BUTTON_A) {
                menuWork->coinCounterShown = menuWork->coinCounterTarget;
                task->phase = 4;
            }
        }
        break;
    case 3:
        break;
    case 4:
        task->timer = 10;
        task->phase = 5;
        break;
    case 5:
        if (task->timer-- == 0) {
            menuWork->coinCounterDone = 1;
            menuWork->coinCounterRunning = 0;
            finishTask(task);
        }
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003F66C size:0x3A8 mapped:0x8067E700
void mapEvent_countCoinsDown(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        menuWork->coinCounterDone = 0;
        menuWork->coinCounterTarget = challengeState->coins;
        menuWork->coinCounterShown = menuWork->coinCounterStart = challengeState->previousCoins;
        menuWork->coinCounterStep = 0;
        menuWork->coinCounterMidpoint = menuWork->coinCounterTarget + (menuWork->coinCounterShown - menuWork->coinCounterTarget) / 2;
        task->phase = 1;
        break;
    case 1:
        menuWork->coinCounterStep *= 2;
        if (menuWork->coinCounterStep == 0) {
            menuWork->coinCounterStep++;
        }
        menuWork->coinCounterShown -= menuWork->coinCounterStep;
        menuWork->coinCounterStep++;
        largeMenuTable->flags[MENU_REQUEST_DECREASE][MAP_GROUP_HUD_COINS] = TRUE;
        menuWork->playingSound = playMenuSound(55);
        if (menuWork->coinCounterShown <= menuWork->coinCounterTarget) {
            menuWork->coinCounterShown = menuWork->coinCounterTarget;
            task->phase = 4;
        } else if (menuWork->coinCounterShown <= menuWork->coinCounterMidpoint) {
            menuWork->coinCounterShown = menuWork->coinCounterMidpoint;
            task->phase = 2;
        }
        if (g_PadInput[menuWork->activePort].trg & INPUT_BUTTON_A) {
            menuWork->coinCounterShown = menuWork->coinCounterTarget;
            task->phase = 4;
        }
        break;
    case 2:
        menuWork->coinCounterShown += (menuWork->coinCounterTarget - menuWork->coinCounterShown) / 20;
        menuWork->coinCounterShown--;
        menuWork->playingSound = playMenuSound(55);
        largeMenuTable->flags[MENU_REQUEST_DECREASE][MAP_GROUP_HUD_COINS] = TRUE;
        if (menuWork->coinCounterShown <= menuWork->coinCounterTarget) {
            menuWork->coinCounterShown = menuWork->coinCounterTarget;
            task->phase = 4;
        } else if (g_PadInput[menuWork->activePort].trg & INPUT_BUTTON_A) {
            menuWork->coinCounterShown = menuWork->coinCounterTarget;
            task->phase = 4;
        }
        break;
    case 3:
        break;
    case 4:
        task->timer = 10;
        task->phase = 5;
        break;
    case 5:
        if (task->timer-- == 0) {
            menuWork->coinCounterDone = 1;
            menuWork->coinCounterRunning = 0;
            finishTask(task);
        }
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003F55C size:0x110 mapped:0x8067E5F0
// 0x4418 is the Bowser Jr. counter, 0 to 5. No script uses this event or the next one.
void mapEvent_playBowserJrCounterUpSound(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 40;
        if (challengeState->bowserJrCounter < 5) {
            playMenuSound(7);
            task->phase = 1;
        } else {
            task->phase = 2;
        }
        break;
    case 1:
        if (task->timer-- == 0) {
            task->phase = 2;
        }
        break;
    case 2:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003F44C size:0x110 mapped:0x8067E4E0
void mapEvent_playBowserJrCounterDownSound(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 40;
        if (challengeState->bowserJrCounter != 0) {
            playMenuSound(8);
            task->phase = 1;
        } else {
            task->phase = 2;
        }
        break;
    case 1:
        if (task->timer-- == 0) {
            task->phase = 2;
        }
        break;
    case 2:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003F29C size:0x1B0 mapped:0x8067E330
void mapEvent_breakBarrier(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        largeMenuTable->flags[MENU_REQUEST_REFRESH][17] = TRUE;
        task->timer = 10;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            breakBarrier();
            task->timer = 80;
            task->phase = 2;
        }
        break;
    case 2:
        if (task->timer == 70) {
            challenge_spawnParticleBurst(0, &challengeMapObjectPlacements[MAP_OBJECT_BROKEN_BARRIER].pos);
        }
        if (task->timer-- == 0) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003F188 size:0x114 mapped:0x8067E21C
void mapEvent_playerWinAnim(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_WIN);
            task->phase = 2;
        }
        break;
    case 2:
        if (mapModels_isActorAnimAtStart(MAP_ACTOR_PLAYER)) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003F004 size:0x184 mapped:0x8067E098
void mapEvent_playerLoseAnim(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = US_JP(80, 60);
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_LOSE);
            task->phase = 2;
        }
        break;
    case 2:
#if VERSION >= VERSION_US
        if ((challengeState->captain == CHALLENGE_CAPTAIN_DK && challengeState->opponentCaptain == CHALLENGE_CAPTAIN_PEACH &&
             challengeState->currentNode == 11) ||
            (challengeState->captain == CHALLENGE_CAPTAIN_DK && challengeState->opponentCaptain == CHALLENGE_CAPTAIN_BOWSER &&
             challengeState->currentNode == 42)) {
            if (task->timer-- == 0) {
                task->phase = 3;
            }
        } else
#endif
        if (mapModels_isActorAnimAtStart(MAP_ACTOR_PLAYER) != 0) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003EEF0 size:0x114 mapped:0x8067DF84
void mapEvent_playerTieAnim(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_TIE);
            task->phase = 2;
        }
        break;
    case 2:
        if (mapModels_isActorAnimAtStart(MAP_ACTOR_PLAYER)) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003EDD8 size:0x118 mapped:0x8067DE6C
void mapEvent_playerWinAnimTimed(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_WIN);
            task->phase = 2;
        }
        break;
    case 2:
        if (task->timer-- == 0) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003ECC0 size:0x118 mapped:0x8067DD54
void mapEvent_playerLoseAnimTimed(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_LOSE);
            task->phase = 2;
        }
        break;
    case 2:
        if (task->timer-- == 0) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003EBA8 size:0x118 mapped:0x8067DC3C
void mapEvent_playerLoseAnimTimed2(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_LOSE);
            task->phase = 2;
        }
        break;
    case 2:
        if (task->timer-- == 0) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003EA44 size:0x164 mapped:0x8067DAD8
void mapEvent_playerBeatsHostAnim(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 360;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_WIN);
            mapActor_setState(challengeState->opponentCaptain, MAP_ACTOR_STATE_LOSE);
            task->phase = 2;
        }
        break;
    case 2:
        if (mapModels_isActorAnimAtStart(MAP_ACTOR_PLAYER)) {
            task->phase = 3;
        }
        break;
    case 3:
        if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
            MAP_NODES[challengeState->currentNode].state = 3;
        }
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003E918 size:0x12C mapped:0x8067D9AC
void mapEvent_playerTiesHostAnim(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_TIE);
            mapActor_setState(challengeState->opponentCaptain, MAP_ACTOR_STATE_TIE);
            task->phase = 2;
        }
        break;
    case 2:
        if (mapModels_isActorAnimAtStart(MAP_ACTOR_PLAYER)) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

// .text:0x0003E7EC size:0x12C mapped:0x8067D880
void mapEvent_hostBeatsPlayerAnim(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        task->timer = 1;
        task->phase = 1;
        break;
    case 1:
        if (task->timer-- == 0) {
            task->timer = 60;
            mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_LOSE);
            mapActor_setState(challengeState->opponentCaptain, MAP_ACTOR_STATE_WIN);
            task->phase = 2;
        }
        break;
    case 2:
        if (mapModels_isActorAnimAtStart(MAP_ACTOR_PLAYER)) {
            task->phase = 3;
        }
        break;
    case 3:
        finishTask(task);
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

static inline void setMapSceneCamera(s32 slot) {
    menuCamera_setPreset(11);
    menuCamera_setFollowSlot(slot);
    menuCamera_setEyeFollowsSlot(TRUE);
    menuCamera_setSpringPreset(1);
}

void mapEvent_openFinalAreaCutscene(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        challenge_hideMapHud();
        task->timer = 30;
        if (challengeState->stage >= 4 && challengeState->castleOpenShown == 0 && challengeState->captain != CHALLENGE_CAPTAIN_BOWSER) {
            challengeState->castleOpenShown = 1;
            task->phase = 1;
        } else {
            task->phase = 14;
        }
        break;
    case 1:
        if ((u8)fadeOutStream(120, 0) == FALSE) {
            challengeState->screenMode = 4;
            setMapSceneCamera(MAP_ACTOR_CAMERA_TARGET_LAST);
            task->timer = 60;
            task->phase = 2;
            mapObject_setAnimStop(MAP_OBJECT_24, MAP_OBJECT_ANIM_STOP_AT_START);
        }
        break;
    case 2:
        if (task->timer-- == 0) {
            task->phase = 3;
        }
        break;
    case 3:
        largeMenuTable->flags[MENU_REQUEST_SHOW][US_JP(47, 46)] = TRUE;
        task->timer = 200;
        task->phase = 4;
        break;
    case 4:
        if (task->timer-- == 0) {
            task->phase = 5;
        }
        break;
    case 5:
        task->timer = 8;
        task->phase = 6;
        break;
    case 6:
        if (task->timer-- == 0) {
            task->phase = 7;
        }
        break;
    case 7:
        breakBarrier();
        task->timer = 80;
        task->phase = 8;
        break;
    case 8:
        if (task->timer == 70) {
            challenge_spawnParticleBurst(0, &challengeMapObjectPlacements[MAP_OBJECT_BROKEN_BARRIER].pos);
        }
        if (task->timer-- == 0) {
            task->phase = 9;
        }
        break;
    case 9:
        mapObject_setState(MAP_OBJECT_24, MAP_OBJECT_STATE_ANIM_AND_FADE_OUT);
        task->timer = 200;
        task->phase = 10;
        break;
    case 10:
        if (task->timer-- == 0) {
            task->phase = 11;
        }
        break;
    case 11:
        if ((u8)fadeInStream(120, 127) == FALSE) {
            task->phase = 12;
        }
        break;
    case 12:
        setMapSceneCamera(MAP_ACTOR_PLAYER);
        task->timer = 60;
        task->phase = 13;
        break;
    case 13:
        if (task->timer-- == 0) {
            challengeState->screenMode = 0;
            task->phase = 14;
        }
        break;
    case 14:
        challenge_showMapHud();
        finishTask(task);
        break;
    }
    task->arg++;
    if (task->arg == 166) {
        menuWork->playingSound = playMenuSound(58);
    } else if (task->arg == 246) {
        menuWork->playingSound = playMenuSound(59);
    } else if (task->arg == 326) {
        menuWork->playingSound = playMenuSound(62);
    } else if (task->arg == 336) {
    } else if (task->arg == 516) {
    } else if (task->arg == 316) {
        menuWork->playingSound = playMenuSound(60);
    }
    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}

void mapEvent_finalAreaCutsceneAsBowser(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case 0:
        challenge_hideMapHud();
        task->timer = 30;
        if (challengeState->stage >= 5 && challengeState->finalMatchOpenShown == 0 &&
            challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
            challengeState->finalMatchOpenShown = 1;
            task->phase = 1;
        } else {
            task->phase = 14;
        }
        break;
    case 1:
        if ((u8)fadeOutStream(120, 0) == FALSE) {
            challengeState->screenMode = 4;
            setMapSceneCamera(MAP_ACTOR_CAMERA_TARGET_LAST);
            task->timer = 60;
            task->phase = 2;
        }
        break;
    case 2:
        if (task->timer-- == 0) {
            task->phase = 3;
        }
        break;
    case 3:
        largeMenuTable->flags[MENU_REQUEST_SHOW][US_JP(47, 46)] = TRUE;
        task->timer = 200;
        task->phase = 4;
        break;
    case 4:
        if (task->timer-- == 0) {
            task->phase = 5;
        }
        break;
    case 5:
        task->timer = 188;
        task->phase = 6;
        break;
    case 6:
        if (task->timer-- == 0) {
            task->phase = 7;
        }
        break;
    case 7:
        if ((u8)fadeInStream(120, 127) == FALSE) {
            task->phase = 12;
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    case 12:
        setMapSceneCamera(MAP_ACTOR_PLAYER);
        task->timer = 60;
        task->phase = 13;
        break;
    case 13:
        if (task->timer-- == 0) {
            challengeState->screenMode = 0;
            task->phase = 14;
        }
        break;
    case 14:
        challenge_showMapHud();
        finishTask(task);
        break;
    }

    task->arg++;
    if (task->arg == 166) {
        menuWork->playingSound = playMenuSound(58);
    } else if (task->arg == 246) {
        menuWork->playingSound = playMenuSound(59);
    } else if (task->arg == 326) {
        /* Empty in the original game; these frames were left without a cue. */
    } else if (task->arg == 266) {
    } else if (task->arg == 366) {
    } else if (task->arg == 316) {
        menuWork->playingSound = playMenuSound(60);
    }

    if (menuWork->skipEvent == TRUE) {
        finishTask(task);
    }
}
