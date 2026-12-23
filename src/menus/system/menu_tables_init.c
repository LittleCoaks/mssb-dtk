#include "menus/system/menu_tables_init.h"
#include "menus/system/menu_work_buffer.h"
#include "Dolphin/stl.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0730
#include "header_rep_data.h"


// .text:0x0001A4C8 size:0xCF4 mapped:0x8065955C
void menuWork_reset(void) {
    MenuEntry *rec;
    s32 outer;
    s32 j;

    for (outer = 0; outer < LARGE_MENU_GROUPS; outer++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            rec = &largeMenuTable->entries[outer][j];
            rec->state = 0;
            rec->timer = 0;
            rec->index = 0;
            rec->slot = 0;
            rec->row = 0;
            rec->group = 0;
            rec->handle = 0;
            rec->alpha = 0;
            rec->textChannel = 0;
            rec->update = NULL;
        }
    }
    for (outer = 0; outer < SMALL_MENU_GROUPS; outer++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            rec = &smallMenuTable->entries[outer][j];
            rec->state = 0;
            rec->timer = 0;
            rec->index = 0;
            rec->slot = 0;
            rec->row = 0;
            rec->group = 0;
            rec->handle = 0;
            rec->alpha = 0;
            rec->textChannel = 0;
            rec->update = NULL;
        }
    }

    menuWork->memoryLow = 0;
    menuWork->memoryHigh = 0;
    memset(menuWork->numberFonts, 0, 0x1E90); // up to slotTaskExit
    memset(&menuWork->slotTaskExit, 0, sizeof(menuWork->slotTaskExit));
    memset(&menuWork->debugMapObject, 0, 4); // also clears mapTaskExit
    menuWork->cameraEye.x = 0.0f;
    menuWork->cameraTarget.x = 0.0f;
    menuWork->cameraEyePrev.x = 0.0f;
    menuWork->cameraEyeSpring.x = 0.0f;
    menuWork->cameraTargetPrev.x = 0.0f;
    menuWork->cameraTargetSpring.x = 0.0f;
    menuWork->cameraEye.y = 0.0f;
    menuWork->cameraTarget.y = 0.0f;
    menuWork->cameraEyePrev.y = 0.0f;
    menuWork->cameraEyeSpring.y = 0.0f;
    menuWork->cameraTargetPrev.y = 0.0f;
    menuWork->cameraTargetSpring.y = 0.0f;
    menuWork->cameraEye.z = 0.0f;
    menuWork->cameraTarget.z = 0.0f;
    menuWork->cameraEyePrev.z = 0.0f;
    menuWork->cameraEyeSpring.z = 0.0f;
    menuWork->cameraTargetPrev.z = 0.0f;
    menuWork->cameraTargetSpring.z = 0.0f;
    menuWork->cameraEyeSpringK = 0.0f;
    menuWork->cameraEyeSpringDamp = 0.0f;
    menuWork->cameraEyeSpringRest = 0.0f;
    menuWork->cameraTargetSpringK = 0.0f;
    menuWork->cameraTargetSpringDamp = 0.0f;
    menuWork->cameraTargetSpringRest = 0.0f;
    menuWork->_197680 = 0.0f;
    menuWork->eventPc = 0;
    menuWork->eventSavedOpcode = 0;
    menuWork->eventDelay = 0;
    menuWork->_197690 = 0;
    menuWork->eventFinished = 0;
    menuWork->_197698 = 0;
    menuWork->previewSlot = 0;
    menuWork->debugMenuCursor = 0;
    menuWork->debugSubMenuCursor = 0;
    menuWork->playingSound = 0;
    menuWork->movieFrame = 0;
#if VERSION >= VERSION_JP // the demos do not count ticks
    menuWork->movieTicks = 0;
#endif
    menuWork->movieCueIndex = 0;
    menuWork->movieCueActive = FALSE;
    menuWork->_1976C4 = 0;
    menuWork->_1976C6 = 0;
    menuWork->_1976C8 = 0;
    menuWork->_1976CA = 0;
    menuWork->_1976CC = 0;
    menuWork->_1976CE = 0;
    menuWork->_1976D0 = 0;
    menuWork->_1976D2 = 0;
    menuWork->_1976D4 = 0;
    menuWork->_1976D6 = 0;
    menuWork->boardMenuCursor = 0;
    menuWork->saveAnswer = 0;
    menuWork->textPromptAnswer = 0;
    menuWork->textPromptAnswer2 = 0;
    menuWork->_1976E2 = 0;
    menuWork->eventTimer = 0;
    menuWork->_1976E6 = 0;
    menuWork->_1976E8 = 0;
    menuWork->_1976EC = 0;
    menuWork->_1976EA = 0;
    menuWork->_1976F0 = 0;
    menuWork->_1976EE = 0;
    menuWork->waitTimer = 0;
    menuWork->dictionaryCategory = 0;
    menuWork->prevDictionaryCategory = 0;
    menuWork->_1976F8 = 0;
    menuWork->listCursorRow = 0;
    menuWork->prevListCursorRow = 0;
    menuWork->listFirstEntry = 0;
    menuWork->prevListFirstEntry = 0;
    menuWork->_197702 = 0;
    menuWork->_197704 = 0;
    menuWork->gridCharacter = 0;
    menuWork->gridColumn = 0;
    menuWork->gridRow = 0;
    menuWork->listEntryCount = 0;
    menuWork->page = 0;
    menuWork->_197732 = 0;
    menuWork->coinCounterTarget = 0;
    menuWork->coinCounterShown = 0;
    menuWork->coinCounterStart = 0;
    menuWork->coinCounterRunning = 0;
    menuWork->actorCount = 0;
    menuWork->_197748 = 0;
    menuWork->cameraFollowSlot = 0;
    menuWork->captionText = 0;
    menuWork->groupAnimFrame = 0;
    menuWork->_197750 = 0;
    menuWork->_197752 = 0;
    menuWork->_197754 = 0;
    menuWork->actorAnims[0] = 0;
    menuWork->actorAnims[1] = 0;
    menuWork->actorAnims[2] = 0;
    menuWork->actorAnims[3] = 0;
    menuWork->actorAnims[4] = 0;
    menuWork->actorAnims[5] = 0;
    menuWork->actorAnims[6] = 0;
    menuWork->actorAnims[7] = 0;
    menuWork->resultCoinLines[0] = 0;
    menuWork->resultCoinLines[1] = 0;
    menuWork->resultCoinLines[2] = 0;
    menuWork->resultCoinTotal = 0;
    menuWork->coinDeltaMatchWin1 = 0;
    menuWork->coinDeltaMatchLoss1 = 0;
    menuWork->coinDeltaMatchWin2 = 0;
    menuWork->coinDeltaMatchLoss2 = 0;
    menuWork->coinDeltaMatchWin3 = 0;
    menuWork->coinDeltaBowserJrWin = 0;
    menuWork->coinDeltaBowserJrLoss = 0;
    menuWork->coinDeltaMinigameWin = 0;
    menuWork->coinDeltaMinigameScore = 0;
    menuWork->coinDeltaMinigameWinSum = 0;
    menuWork->coinDeltaMinigameLoss = 0;
    menuWork->_197784[0] = 0;
    menuWork->_197784[1] = 0;
    menuWork->_197784[2] = 0;
    menuWork->_197784[3] = 0;
    menuWork->_197784[4] = 0;
    menuWork->_197784[5] = 0;
    menuWork->coinDeltaToyFieldWin = 0;
    menuWork->coinDeltaToyFieldLoss = 0;
    menuWork->_197784[6] = 0;
    menuWork->coinDeltaDraw = 0;
    menuWork->coinDeltaTotal = 0;
    menuWork->dictionaryPage = 0;
    menuWork->_197823 = 0;
    menuWork->_197824 = 0;
    menuWork->_197825 = 0;
    menuWork->_197826 = 0;
    menuWork->_197827 = 0;
    menuWork->_197828 = 0;
    menuWork->playerOnMap = 0;
    menuWork->bowserJrOnMap = 0;
    menuWork->_19782C = 0;
    menuWork->opponentOnMap[0] = 0;
    menuWork->opponentOnMap[1] = 0;
    menuWork->opponentOnMap[2] = 0;
    menuWork->opponentOnMap[3] = 0;
    menuWork->opponentOnMap[4] = 0;
    menuWork->_197832 = 0;
    menuWork->_197833 = 0;
    menuWork->_197834 = 0;
    menuWork->_197835 = 0;
    menuWork->_197836 = 0;
    menuWork->_197837 = 0;
    menuWork->_197838 = 0;
    menuWork->_197839 = 0;
    menuWork->_19783A = 0;
    menuWork->_19783B = 0;
    menuWork->_19783C = 0;
    menuWork->isWalkingBack = 0;
    menuWork->aPressed = 0;
    menuWork->skipEvent = 0;
    menuWork->messageCancelled = 0;
    menuWork->_197841 = 0;
    menuWork->messageCanCancel = 0;
    menuWork->eventResult = 0;
    menuWork->_197844 = 0;
    menuWork->cameraMode = 0;
    menuWork->debugCameraKind = DEBUG_CAMERA_KIND_CAMERA;
    menuWork->debugCameraToggle = 0;
    menuWork->cameraUnbounded = 0;
    menuWork->cameraPreset = 0;
    menuWork->debugCameraActive = 0;
    menuWork->_19784B[0] = 0;
    menuWork->_19784B[1] = 0;
    menuWork->_19784B[2] = 0;
    menuWork->_19784B[3] = 0;
    menuWork->_19784B[4] = 0;
    menuWork->_19784B[5] = 0;
    menuWork->nextArea = 0;
    menuWork->_197852[0] = 0;
    menuWork->_197852[1] = 0;
    menuWork->beatenCaptain = 0;
    menuWork->cameraSpringEnabled = 0;
    menuWork->cameraEyeFollowsSlot = 0;
    menuWork->groupAnim = 0;
    menuWork->_197858 = 0;
    menuWork->groupAnimDone = 0;
    menuWork->_19785A = 0;
    menuWork->resultKind = 0;
    menuWork->_19785C[0] = 0;
}
