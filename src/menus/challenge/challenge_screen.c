#define SQRT2_LINKAGE static
#include "menus/challenge/challenge_screen.h"
#include "menus/system/menu_work_buffer.h"
#include "main/challenge/unlocks.h"
#include "static/menu_control.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "main/text/text.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "Dolphin/pad.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "main/sound/File_0x80021410.h"
#include "main/system/scene_task_list.h"
#include "menus/challenge/challenge_message.h"
#include "menus/challenge/challenge_script.h"
#include "menus/challenge/challenge_star_missions.h"
#include "menus/system/menu_tables.h"
#include "menus/challenge/challenge_map_actors.h"
#include "menus/challenge/rep_08E8.h"
#include "menus/challenge/challenge_map_models.h"
#include "HugeAnimStruct.h"
#include "game/match_setup/match_loading.h"
#include "main/ui/scene_transition.h"
#include "main/file/assets.h"


extern u8 *largeMenuTable;
extern u8 *lbl_2_bss_1A823C;
extern ChallengeState *challengeState;
extern u8 *menuWork;

extern u8 lbl_803C6CF8[];

MatchFileDescriptor teamStarModelFileDescriptorMenus[1] = {
    { ASSET_PROP_TEAM_STAR },
};
TeamStarTexture *challengeTeamStarModel = &lbl_2_bss_1034C;
GXColor lbl_2_data_4BA4 = { 0x11, 0x77, 0x55, 0x00 };
u8 challengeModeCopyClearColor[0xC] = {
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x02, 0x01, 0x00, 0x00,
};
extern u8 *smallMenuTable;
extern u8 *lbl_2_bss_1A8238;
extern u8 *superstarFlagsPtr;
extern u8 *lbl_2_bss_340140;
extern u8 challengeCaptainCharIDs[];

void *memset(void *dst, s32 c, u32 n);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
void convertTextureHeader(void *tex);
void setEffectTexture(void *p);
void playMenuStream(u8 index);
void freeMemoryBlock(void *block);
void resetGameStadiumStateOnExit(void);
BOOL maybeLoadsGameSoundFiles(void);
int countStarMissionsCompleted(int charID);
void fn_8006C488(void);
void fn_2_20328(void);
void challenge_restoreCarryOver(void);
void challenge_linkScoutFlagTables(void);
void challenge_initShownMissions(void);
void challenge_resetRecruits(void);
void challenge_updateSuperstars(void);
void fn_2_207FC(void);
void fn_2_2460C(void);
s32 fn_2_20CB0(s32 x);
void challenge_playMovie3Task(void);
void challenge_endingTextTask(void);
void challenge_unloadEndingTask(void);
void challenge_openingTask(void);
void fn_800627F8(void);
void challenge_boardMain(void);
void startAudioFileLoaderTask(s32 id, void (*func)(void));
void playStream(s32 id);
void changeScene(s32 a, s32 b);
void fn_2_8AEE0(void);
void fn_2_8ACB0(s32 idx, s32 val);

#define DRAW_STATE(node) (*(s8 *)&(node)->unk_28)
#define SCENE_STATE (((MenuControl *)lbl_2_bss_1A823C)->sceneState)

typedef struct ChallengeSelectionTask {
    u8 _00[0x0C];
    /* 0x0C */ DrawingSceneStruct *parent;
    u8 _10[4];
    /* 0x14 */ u16 _14;
    u8 _16[0x28 - 0x16];
    /* 0x28 */ s8 state;
} ChallengeSelectionTask;

typedef struct ChallengeSelectionWork {
    u8 _0[0x197716];
    /* 0x197716 */ E(s16, CHAR_ID) character;
    /* 0x197718 */ s16 mission;
    /* 0x19771A */ s16 characterRow;
    /* 0x19771C */ s16 characterScroll;
    /* 0x19771E */ s16 characterCount;
    /* 0x197720 */ s16 missionRow;
    /* 0x197722 */ s16 missionScroll;
    /* 0x197724 */ s16 missionCount;
    u8 _197726[0x197863 - 0x197726];
    /* 0x197863 */ s8 activePort;
} ChallengeSelectionWork;

#define SELECTION ((ChallengeSelectionWork *)menuWork)
#define SELECTION_PAD (g_PadInput[SELECTION->activePort])
#define CHALLENGE challengeState
#define CHALLENGE_BYTES ((u8 *)CHALLENGE)
#define SCOUT_COUNT(character) (*(s8 *)&(character)->scoutFlagsAchieved)
#define SCOUT_REQUIRED(character) ((character)->scoutFlagPointer->flagsRequired[CHALLENGE->difficulty][CHALLENGE->captain])

typedef struct ChallengeMapRecord {
    u8 kind;
    u8 state;
    u8 unknown2;
    s8 variant;
    u8 unknown4[6];
} ChallengeMapRecord;

static inline ChallengeMapRecord *challengeMapRecord(s32 index) {
    return &((ChallengeMapRecord *)(CHALLENGE_BYTES + 0x40F0))[index];
}

// .text:0x0001CF94 size:0x4AC mapped:0x8065C028
void challengeDebug_editScoutFlagsTask(void) {
    ChallengeSelectionTask *node = (ChallengeSelectionTask *)currentDrawingItem;
    ChallengeTrackingStruct *character;
    s32 j;
    s32 i;

    switch (node->state) {
    case 0:
        SELECTION->characterRow = 0;
        SELECTION->characterScroll = 0;
        SELECTION->characterCount = NUM_CHOOSABLE_CHARACTERS;
        node->state = 1;
        break;
    case 1:
        if (SELECTION_PAD.rep == INPUT_BUTTON_UP || SELECTION_PAD.rep == INPUT_BUTTON_DOWN) {
            menuList_moveCursor(&SELECTION->characterRow, &SELECTION->characterScroll, SELECTION->characterCount, 10, 9);
        }
        SELECTION->character = SELECTION->characterRow + SELECTION->characterScroll;
        character = &CHALLENGE->characters[SELECTION->character];
        if (SELECTION_PAD.rep & INPUT_BUTTON_LEFT) {
            if (SCOUT_COUNT(character) > 0 && SCOUT_COUNT(character) != SCOUT_REQUIRED(character)) {
                SCOUT_COUNT(character)--;
            }
        } else if (SELECTION_PAD.rep & INPUT_BUTTON_RIGHT) {
            if (SCOUT_COUNT(character) < SCOUT_REQUIRED(character)) {
                SCOUT_COUNT(character)++;
            }
        }
        if (SELECTION_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            node->_14 = 16;
            node->state = 2;
        }
        if (SELECTION_PAD.trg & INPUT_TRIGGER_L) {
            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                character = &CHALLENGE->characters[i];
                for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
                    if (SCOUT_REQUIRED(character) != 0) {
                        SCOUT_COUNT(character) = 0;
                    }
                }
                CHALLENGE->recruitedChar[i] = FALSE;
                character->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED;
            }
        } else if (SELECTION_PAD.trg & INPUT_TRIGGER_R) {
            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                character = &CHALLENGE->characters[i];
                for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
                    if (SCOUT_REQUIRED(character) != 0) {
                        SCOUT_COUNT(character) = SCOUT_REQUIRED(character);
                    }
                }
            }
        }
        break;
    case 2:
        node->parent->state = 1;
        removeCurrentDrawingItem();
        node->state = 0;
        break;
    }
}

// .text:0x0001C860 size:0x734 mapped:0x8065B8F4
void challengeDebug_editStarMissionsTask(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    ChallengeTrackingStruct *character;
    CharStaticIndex *entry;
    E(s16, STAR_MISSION_TYPE) mission;
    s32 j;
    s32 i;
    int completed;
    int available;
    u8 row;
    E(u8, BOOL) hasMissions;

    switch (DRAW_STATE(node)) {
    case 0:
        SELECTION->characterRow = 0;
        SELECTION->characterScroll = 0;
        SELECTION->missionRow = 0;
        SELECTION->missionScroll = 0;
        SELECTION->characterCount = NUM_CHOOSABLE_CHARACTERS;
        SELECTION->missionCount = STAR_MISSIONS_PER_CHARACTER;
        DRAW_STATE(node) = 1;
        break;
    case 1:
        if (SELECTION_PAD.rep == INPUT_BUTTON_UP || SELECTION_PAD.rep == INPUT_BUTTON_DOWN) {
            menuList_moveCursor(&SELECTION->characterRow, &SELECTION->characterScroll, SELECTION->characterCount, 10, 9);
        }
        SELECTION->character = SELECTION->characterRow + SELECTION->characterScroll;
        if (SELECTION_PAD.trg & INPUT_BUTTON_A) {
            DRAW_STATE(node) = 2;
        } else if (SELECTION_PAD.trg & INPUT_BUTTON_B) {
            DRAW_STATE(node) = 3;
        }
        if (SELECTION_PAD.trg & INPUT_TRIGGER_L) {
            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                character = &CHALLENGE->characters[i];
                if (characterStaticIndexes[i].hasOwnStarMissions == TRUE) {
                    for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
                        if (starMissionRequirementsTable[characterStaticIndexes[i].requirementRow][j].type !=
                            STAR_MISSION_TYPE_NONE) {
                            character->inGameMissionTracker[j].starMissionStatus = STAR_MISSION_TRACKING_NOT_COMPLETED;
                        }
                    }
                }
            }
        } else if (SELECTION_PAD.trg & INPUT_TRIGGER_R) {
            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                character = &CHALLENGE->characters[i];
                if (characterStaticIndexes[i].hasOwnStarMissions == TRUE) {
                    for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
                        if (starMissionRequirementsTable[characterStaticIndexes[i].requirementRow][j].type !=
                            STAR_MISSION_TYPE_NONE) {
                            character->inGameMissionTracker[j].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        if (SELECTION_PAD.rep == INPUT_BUTTON_UP || SELECTION_PAD.rep == INPUT_BUTTON_DOWN) {
            menuList_moveCursor(&SELECTION->missionRow, &SELECTION->missionScroll, SELECTION->missionCount, 10, 9);
        }
        SELECTION->mission = SELECTION->missionRow + SELECTION->missionScroll;
        completed = countStarMissionsCompleted(SELECTION->character);
        available = countCharacterStarMissions(SELECTION->character);
        character = &CHALLENGE->characters[SELECTION->character];
        if ((SELECTION_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) &&
            completed != available && characterStaticIndexes[SELECTION->character].hasOwnStarMissions == TRUE) {
            hasMissions = characterStaticIndexes[SELECTION->character].hasOwnStarMissions;
            entry = &characterStaticIndexes[SELECTION->character];
            mission = starMissionRequirementsTable[entry->requirementRow][SELECTION->mission].type;
            if ((s32)hasMissions == TRUE && mission != STAR_MISSION_TYPE_NONE) {
                if (character->inGameMissionTracker[SELECTION->mission].starMissionStatus < 0) {
                    character->inGameMissionTracker[SELECTION->mission].starMissionStatus =
                        STAR_MISSION_TRACKING_NOT_COMPLETED;
                } else {
                    character->inGameMissionTracker[SELECTION->mission].starMissionStatus =
                        STAR_MISSION_TRACKING_COMPLETED_SAVED;
                }
                countStarMissionsCompleted(SELECTION->character);
            }
        } else if (SELECTION_PAD.trg & INPUT_BUTTON_B) {
            DRAW_STATE(node) = 1;
        }
        if (SELECTION_PAD.trg & INPUT_TRIGGER_L) {
            for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
                row = characterStaticIndexes[SELECTION->character].requirementRow;
                if (characterStaticIndexes[SELECTION->character].hasOwnStarMissions == TRUE &&
                    starMissionRequirementsTable[row][j].type != STAR_MISSION_TYPE_NONE) {
                    character->inGameMissionTracker[j].starMissionStatus = STAR_MISSION_TRACKING_NOT_COMPLETED;
                }
            }
        } else if (SELECTION_PAD.trg & INPUT_TRIGGER_R) {
            for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
                row = characterStaticIndexes[SELECTION->character].requirementRow;
                if (characterStaticIndexes[SELECTION->character].hasOwnStarMissions == TRUE &&
                    starMissionRequirementsTable[row][j].type != STAR_MISSION_TYPE_NONE) {
                    character->inGameMissionTracker[j].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                }
            }
        }
        break;
    case 3:
        node->currentDrawingItem->state = 1;
        DRAW_STATE((removeCurrentDrawingItem(), node)) = 0;
        break;
    }
}

// .text:0x0001C714 size:0x14C mapped:0x8065B7A8
void challenge_markCaptainAreaBeaten(s32 idx) {
    u8 *q;
    ChallengeMapRecord *record;
    s32 i;
    u32 mask;

    for (i = 0; i < 51; i++) {
        record = challengeMapRecord(i);
        if (idx == record->kind && (record->state == 1 || record->state == 0)) {
            if (record->unknown2 == 0 && CHALLENGE->captain != idx) {
                if (CHALLENGE->captain == CHALLENGE_CAPTAIN_BOWSER) {
                    record->state = 3;
                } else {
                    record->state = 0;
                }
            } else {
                record->state = 0;
            }
            record = challengeMapRecord(i);
            if (record->unknown2 == 2) {
                record->state = 0;
            }
        }
        record = challengeMapRecord(i);
        if (record->kind == 6 || record->kind == 7 || record->kind == 8) {
            record->state = 0;
            CHALLENGE_BYTES[0x4412] = TRUE;
            CHALLENGE_BYTES[0x4413] = TRUE;
            CHALLENGE_BYTES[0x4414] = TRUE;
        }
    }
    CHALLENGE->_440C[idx] = TRUE;
    q = CHALLENGE_BYTES;
    if (CHALLENGE->captain == idx) {
        return;
    }
    mask = 1U << idx;
    if (q[0x4426] & mask) {
        return;
    }
    ((ChallengeState *)q)->stage++;
    q = CHALLENGE_BYTES;
    q[0x4426] |= mask;
}

// .text:0x0001C5C8 size:0x14C mapped:0x8065B65C
void fn_2_1C5C8(s32 idx) {
    u8 *q;
    ChallengeMapRecord *record;
    s32 i;
    u32 mask;

    for (i = 0; i < 51; i++) {
        record = challengeMapRecord(i);
        if (idx == record->kind && (record->state == 1 || record->state == 0)) {
            if (record->unknown2 == 0 && CHALLENGE->captain != idx) {
                if (CHALLENGE->captain == CHALLENGE_CAPTAIN_BOWSER) {
                    record->state = 3;
                } else {
                    record->state = 2;
                }
            } else {
                record->state = 0;
            }
            record = challengeMapRecord(i);
            if (record->unknown2 == 2) {
                record->state = 0;
            }
        }
        record = challengeMapRecord(i);
        if (record->kind == 6 || record->kind == 7 || record->kind == 8) {
            record->state = 0;
            CHALLENGE_BYTES[0x4412] = TRUE;
            CHALLENGE_BYTES[0x4413] = TRUE;
            CHALLENGE_BYTES[0x4414] = TRUE;
        }
    }
    CHALLENGE->_440C[idx] = TRUE;
    q = CHALLENGE_BYTES;
    if (CHALLENGE->captain == idx) {
        return;
    }
    mask = 1U << idx;
    if (q[0x4426] & mask) {
        return;
    }
    ((ChallengeState *)q)->stage++;
    q = CHALLENGE_BYTES;
    q[0x4426] |= mask;
}

// .text:0x0001C504 size:0xC4 mapped:0x8065B598
void challenge_markMinigameAreaBeaten(s32 idx) {
    s32 i;

    for (i = 0; i < 51; i++) {
        if (idx == challengeMapRecord(i)->kind &&
            (challengeMapRecord(i)->state == 1 || challengeMapRecord(i)->state == 0)) {
            if (CHALLENGE->captain == CHALLENGE_CAPTAIN_BOWSER) {
                if (challengeMapRecord(i)->unknown2 == 1) {
                    challengeMapRecord(i)->state = 3;
                } else {
                    challengeMapRecord(i)->state = 0;
                }
            } else {
                challengeMapRecord(i)->state = 0;
            }
        }
    }
    CHALLENGE->_440C[idx] = TRUE;
    if (!(CHALLENGE_BYTES[0x4428] & (1U << idx))) {
        CHALLENGE_BYTES[0x4423]++;
        CHALLENGE_BYTES[0x4428] |= 1U << idx;
    }
}

// .text:0x0001C490 size:0x74 mapped:0x8065B524
void challenge_hideMapHud(void) {
    largeMenuTable[0x162841] = 1;
    largeMenuTable[0x162860] = 1;
    largeMenuTable[0x162861] = 1;
    largeMenuTable[0x162862] = 1;
    largeMenuTable[0x162657] = 0;
    largeMenuTable[0x162676] = 0;
    largeMenuTable[0x162677] = 0;
    largeMenuTable[0x162678] = 0;
}

// .text:0x0001C41C size:0x74 mapped:0x8065B4B0
void challenge_showMapHud(void) {
    largeMenuTable[0x162657] = 1;
    largeMenuTable[0x162676] = 1;
    largeMenuTable[0x162677] = 1;
    largeMenuTable[0x162678] = 1;
    largeMenuTable[0x162841] = 0;
    largeMenuTable[0x162860] = 0;
    largeMenuTable[0x162861] = 0;
    largeMenuTable[0x162862] = 0;
}

// .text:0x0001C3A8 size:0x74 mapped:0x8065B43C
void fn_2_1C3A8(void) {
    if ((s32)((MenuWorkBuffer *)menuWork)->_1978FB == 1) {
        largeMenuTable[0x16268A] = 1;
        largeMenuTable[0x162874] = 0;
    } else {
        largeMenuTable[0x162874] = 1;
        largeMenuTable[0x16268A] = 0;
    }
}

// .text:0x0001C33C size:0x6C mapped:0x8065B3D0
void challenge_assertStateValid(void) {
    ChallengeState *p = CHALLENGE;
    s16 v;

    if (p->captain >= CHALLENGE_CAPTAIN_BOWSER + 1) {
        while (TRUE) {}
    }
    if (p->difficulty >= 4) {
        while (TRUE) {}
    }
    v = p->_43BC;
    if (v < 0 || v > 999) {
        while (TRUE) {}
    }
    if (((MenuControl *)lbl_2_bss_1A823C)->sceneMode != 5) {
        return;
    }
    if (p->_4420[0] >= 5) {
        while (TRUE) {}
    }
}

// .text:0x0001C244 size:0xF8 mapped:0x8065B2D8
typedef struct TextScanEntry {
    void *ptr;
    u8 _04[0x0A];
    s16 index;
    u8 _10[0x08];
} TextScanEntry;

void fn_2_1C244(void) {
    TextScanEntry (*banks)[864] = (TextScanEntry (*)[864])largeMenuTable;
    s32 bank;
    s32 slot;

    for (bank = 0; bank < 70; bank++) {
        for (slot = 0; slot < 864; slot++) {
            if (bank >= 35 && slot >= 100 && banks[bank][slot].ptr != NULL) {
                return;
            }
        }
    }
}

// .text:0x0001C21C size:0x28 mapped:0x8065B2B0
void fn_2_1C21C(void) {
    u8 buf[0x18];

    fn_2_68DAC(0, buf);
}

// .text:0x0001C0D4 size:0x148 mapped:0x8065B168
void challenge_initWork(void) {
    Static_MSSB_Data *stats = &Static_Stats_Tables;
    s32 i;

    lbl_2_bss_1A823C[0x34] = 1;
    memset(&menuWorkBuffer, 0, sizeof(menuWorkBuffer));
    for (i = 0; i < 8; i++) {
        ((s16 *)(menuWork + 0x197756))[i] = -1;
    }
    menuTables_reset();
    CHALLENGE->_44F2 = 0;
    *(s16 *)&menuWork[0x1976D6] = 0;
    menuWork[0x197833] = 0;
    largeMenuTable[0x162992] = 0;
    menuWork[0x197838] = 0;
    menuWork[0x197835] = 0;
    g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
    SELECTION->activePort = stats->playerNumberByPort[0];
    menuWork[0x197848] = 0;
}

// .text:0x0001BFD0 size:0x104 mapped:0x8065B064
void challenge_unloadScreenFiles(void) {
    playMenuStream(0xA);
    menuWork[0x1972BC] = 1;
    menuWork[0x1972C0] = 1;
    *(s16 *)&menuWork[0x1976D6] = 0;
    CHALLENGE->_44F2 = 0;
    if (menuWork[0x197864] == 0) {
        restoreMenuHeapMarks();
    }
    resetGameStadiumStateOnExit();
    maybeLoadsGameSoundFiles();
    freeMemoryBlock(audioFileDescriptors.files[0x26]);
    if ((s8)CHALLENGE_BYTES[0x44F4] != 0) {
        freeChallengeCaptainFiles();
        freeStadiumPreviews();
        freeMenuBars();
    } else {
        freeMenuBars();
    }
    freeChallengeMapTextures();
    if (screenTextArray.textBanks[TEXT_BANK_CHALLENGE] != NULL) {
        freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_CHALLENGE]);
        screenTextArray.textBanks[TEXT_BANK_CHALLENGE] = NULL;
    }
    lbl_2_bss_1A823C[0x34] = 0;
}

// .text:0x0001BF50 size:0x80 mapped:0x8065AFE4
void challenge_unloadEndingFiles(void) {
    playMenuStream(0xD);
    menuWork[0x1972BC] = 1;
    menuWork[0x1972C0] = 1;
    *(s16 *)&menuWork[0x1976D6] = 0;
    CHALLENGE->_44F2 = 0;
    freeMenuFont();
    lbl_2_bss_1A823C[0x34] = 0;
}

static inline BOOL shouldChangeChallengeScene(void) {
    BOOL change = FALSE;

    if (((MenuControl *)lbl_2_bss_1A823C)->sceneMode == 3) {
        fn_2_4AB1C();
        if ((s8)menuWork[0x197843] == 0) {
            if (CHALLENGE->captain == CHALLENGE_CAPTAIN_BOWSER) {
                if (fn_2_46D00() != 0) {
                    change = TRUE;
                }
            } else if (CHALLENGE_BYTES[0x4426] & 0x20) {
                change = TRUE;
            }
        }
    }
    return change != FALSE;
}

// .text:0x0001B7B4 size:0x79C mapped:0x8065A848
void challengeModeScreen(void) {
    Static_MSSB_Data *stats;
    GameInitVariables *settings;
    DrawingSceneStruct *node;
    DrawingSceneStruct *fresh;

    node = currentDrawingItem;
    settings = &g_d_GameSettings;
    stats = &Static_Stats_Tables;
    menuWork = (u8 *)&menuWorkBuffer;
    challengeState = &g_Challenge;
    lbl_2_bss_1A8238 = (u8 *)&g_Challenge + 0x1610;
    superstarFlagsPtr = superstarUnlocked;
    lbl_2_bss_1A823C = (u8 *)&g_MenuControl;
    largeMenuTable = (u8 *)&menuWorkBuffer;
    smallMenuTable = (u8 *)&menuWorkBuffer.small;
    lbl_2_bss_340140 = HUGE_ANIM_BYTES;
    switch (SCENE_STATE) {
    case 0:
        fn_8006C488();
        resetGameStadiumStateOnExit();
        challenge_initWork();
        setTextSkipPorts(0, -1, -1, -1);
        SCENE_STATE = 2;
        break;
    case 1:
        if (node->state == 1) {
            SCENE_STATE = 2;
        }
        break;
    case 2:
        SCENE_STATE = 3;
        break;
    case 3:
        SCENE_STATE = 4;
        break;
    case 4:
        CHALLENGE_BYTES[0x44F4] = shouldChangeChallengeScene();
        if ((s8)CHALLENGE_BYTES[0x44F4] == 0) {
            SCENE_STATE = 12;
        } else {
            GXSetCopyClear(*(GXColor *)challengeModeCopyClearColor, 0xFFFFFF);
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            if (CHALLENGE->difficulty >= 3) {
                if (loadMenuFont() == TRUE) {
                    SCENE_STATE = 5;
                }
            } else {
                SCENE_STATE = 12;
            }
        }
        break;
    case 5:
        fresh = insertSceneTask(challenge_playMovie3Task, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        SCENE_STATE = 6;
        break;
    case 6:
        if (node->state == 1) {
            SCENE_STATE = 7;
        }
        break;
    case 7:
        largeMenuTable[0x162992] = 0;
        smallMenuTable[0x32A86] = 0;
        menuTables_reset();
        fn_2_2460C();
        SCENE_STATE = 8;
        break;
    case 8:
        playStream(13);
        fresh = insertSceneTask(challenge_endingTextTask, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        SCENE_STATE = 9;
        break;
    case 9:
        if (node->state == 1) {
            SCENE_STATE = 10;
        }
        break;
    case 10:
        fresh = insertSceneTask(challenge_unloadEndingTask, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        SCENE_STATE = 11;
        break;
    case 11:
        if (node->state == 1) {
            SCENE_STATE = 12;
        }
        break;
    case 12:
        if ((s8)CHALLENGE_BYTES[0x44F4] == 0) {
            fresh = insertSceneTask(challenge_loadMapFilesTask, 2);
            DRAW_STATE(fresh) = 0;
            node->state = 0;
            SCENE_STATE = 13;
        } else {
            fresh = insertSceneTask(challenge_loadScreenFilesTask, 2);
            DRAW_STATE(fresh) = 0;
            node->state = 0;
            SCENE_STATE = 13;
        }
        break;
    case 13:
        if (node->state == 1) {
            SCENE_STATE = 14;
        }
        break;
    case 14:
        startAudioFileLoaderTask(0x26, fn_800627F8);
        node->state = 0;
        SCENE_STATE = 15;
        break;
    case 15:
        if (node->state == 1) {
            SCENE_STATE = 18;
        }
        break;
    case 18:
        switch (((MenuControl *)lbl_2_bss_1A823C)->sceneMode) {
        case 0:
            CHALLENGE->captain = fn_2_20CB0(stats->captainSelectedID[0]);
            CHALLENGE->captainCharID = challengeCaptainCharIDs[CHALLENGE->captain];
            if (CHALLENGE->_1606 == 0) {
                CHALLENGE_BYTES[0x1605] = 0;
                fn_2_207FC();
                challenge_initShownMissions();
            } else {
                fn_2_20328();
                challenge_restoreCarryOver();
                challenge_linkScoutFlagTables();
                challenge_initShownMissions();
                challenge_resetRecruits();
                challenge_updateSuperstars();
            }
            fresh = insertSceneTask(challenge_openingTask, 2);
            DRAW_STATE(fresh) = 0;
            node->state = 0;
            SCENE_STATE = 19;
            break;
        case 1:
            challenge_linkScoutFlagTables();
            SCENE_STATE = 23;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            CHALLENGE->_44F2 = 0;
            SCENE_STATE = 23;
            break;
        case 8:
            CHALLENGE->_44F2 = 0;
            SCENE_STATE = 23;
            break;
        }
        break;
    case 19:
        if (node->state == 1) {
            SCENE_STATE = 23;
        }
        break;
    case 20:
        *(s16 *)&menuWork[0x197746] = 7;
        fresh = insertSceneTask(challenge_loadMapModelsTask, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        SCENE_STATE = 21;
        break;
    case 21:
        if (node->state == 1) {
            SCENE_STATE = 22;
        }
        break;
    case 22:
        fresh = insertSceneTask(challenge_loadTeamStarModelTask, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        SCENE_STATE = 23;
        break;
    case 23:
        if (node->state == 1) {
            node->state = 0;
            currentDrawingItem->func = challenge_boardMain;
            SCENE_STATE = 0;
        }
        break;
    }
    settings->FrameCountWhileNotAtMainMenu++;
    ((MenuWorkBuffer *)menuWork)->challengeFrames++;
}

// .text:0x0001B6CC size:0xE8 mapped:0x8065A760
void challenge_loadMapFilesTask(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    DrawingSceneStruct *fresh;

    switch (DRAW_STATE(node)) {
    case 0:
        fresh = insertSceneTask(challenge_loadDialogueTextTask, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        DRAW_STATE(node) = 1;
        break;
    case 1:
        if (node->state == 1) {
            DRAW_STATE(node) = 2;
        }
        break;
    case 2:
        if (loadChallengeMapTextures() == TRUE) {
            DRAW_STATE(node) = 3;
        }
        break;
    case 3:
        if (loadMenuBars() == TRUE) {
            DRAW_STATE(node) = 4;
        }
        break;
    case 4:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        DRAW_STATE(node) = 0;
        break;
    }
}

// .text:0x0001B5C0 size:0x10C mapped:0x8065A654
void challenge_loadScreenFilesTask(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    DrawingSceneStruct *fresh;

    switch (DRAW_STATE(node)) {
    case 0:
        fresh = insertSceneTask(challenge_loadDialogueTextTask, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        DRAW_STATE(node) = 1;
        break;
    case 1:
        if (node->state == 1) {
            DRAW_STATE(node) = 2;
        }
        break;
    case 2:
        if (loadChallengeMapTextures() == 1) {
            DRAW_STATE(node) = 3;
        }
        break;
    case 3:
        if (loadMenuBars() == 1) {
            DRAW_STATE(node) = 4;
        }
        break;
    case 4:
        if (loadStadiumPreviews() == 1) {
            DRAW_STATE(node) = 5;
        }
        break;
    case 5:
        if (loadChallengeCaptainFiles() == 1) {
            DRAW_STATE(node) = 6;
        }
        break;
    case 6:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        DRAW_STATE(node) = 0;
        break;
    }
}

// .text:0x0001B52C size:0x94 mapped:0x8065A5C0
void challenge_loadFontTask(void) {
    DrawingSceneStruct *node = currentDrawingItem;

    switch (DRAW_STATE(node)) {
    case 0:
        if (loadMenuFont() == TRUE) {
            DRAW_STATE(node) = 1;
        }
        break;
    case 1:
        DRAW_STATE(node) = 6;
        break;
    case 6:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        DRAW_STATE(node) = 0;
        break;
    }
}

// .text:0x0001B314 size:0x218 mapped:0x8065A3A8
void challenge_loadMapModelsTask(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    DrawingSceneStruct *fresh;
    s32 i;

    switch (DRAW_STATE(node)) {
    case 0:
        *(s16 *)&menuWork[0x197746] = 7;
        fresh = insertSceneTask(fn_2_8EA80, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        DRAW_STATE(node) = 1;
        break;
    case 1:
        if (node->state == 1) {
            DRAW_STATE(node) = 2;
        }
        break;
    case 2:
        fresh = insertSceneTask(fn_2_8E478, 2);
        DRAW_STATE(fresh) = 0;
        node->state = 0;
        DRAW_STATE(node) = 3;
        break;
    case 3:
        if (node->state == 1) {
            DRAW_STATE(node) = 12;
        }
        break;
    case 4:
        for (i = 0; i < *(s16 *)&menuWork[0x197746]; i++) {
            fn_2_8CCAC(i, 1);
            fn_2_68FBC(i, 1);
        }
        DRAW_STATE(node) = 5;
        break;
    case 5:
        fn_2_47CFC();
        DRAW_STATE(node) = 6;
        break;
    case 6:
        for (i = 0; i < *(s16 *)&menuWork[0x197746]; i++) {
            fn_2_8CCAC(i, 0);
        }
        fn_2_47CFC();
        DRAW_STATE(node) = 7;
        break;
    case 7:
        fn_2_47CFC();
        DRAW_STATE(node) = 8;
        break;
    case 8:
        DRAW_STATE(node) = 9;
        break;
    case 9:
        fn_2_8AEE0();
        DRAW_STATE(node) = 10;
        break;
    case 10:
        for (i = 0; i < 0x1D; i++) {
            fn_2_8ACB0(i, 0);
        }
        fn_2_8AEE0();
        DRAW_STATE(node) = 11;
        break;
    case 11:
        fn_2_8AEE0();
        DRAW_STATE(node) = 12;
        break;
    case 12:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        DRAW_STATE(node) = 0;
        break;
    }
}

// .text:0x0001B1BC size:0x158 mapped:0x8065A250
void challenge_loadTeamStarModelTask(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    u32 *file;
    void *texture;
    s32 i;

    switch (DRAW_STATE(node)) {
    case 0:
        challengeTeamStarModel = &lbl_2_bss_1034C;
        challengeTeamStarModel->file = ARAMTransfer(teamStarModelFileDescriptorMenus, 0, 0, 0);
        DRAW_STATE(node) = 1;
        break;
    case 1:
        if ((s32)lbl_803C6CF8[0x715] == 1) {
            DRAW_STATE(node) = 2;
        }
        break;
    case 2:
        file = challengeTeamStarModel->file;
        i = 0;
        texture = (u8 *)file + file[i++];
        while (i-- != 0) {
            file[i] += (u32)file;
        }
        convertTextureHeader(texture);
        challengeTeamStarModel->texture = (void *)challengeTeamStarModel->file[0];
        setEffectTexture(challengeTeamStarModel->texture);
        DRAW_STATE(node) = 3;
        break;
    case 3:
        node->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        DRAW_STATE(node) = 0;
        break;
    }
}
