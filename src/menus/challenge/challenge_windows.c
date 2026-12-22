#define SQRT2_LINKAGE static
#include "menus/challenge/challenge_windows.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800204cc.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "menus/challenge/challenge_character_progress.h"
#include "game/challenge/challenge_state.h"
#include "menus/system/menu_work.h"
#include "main/text/text.h"
#include "main/file/disk_read.h"
#include "main/file/assets.h"

// Per-scene flow node: the DrawingSceneStruct fields that these functions use
// are read at different offsets, so this local view names them directly.
typedef struct FlowNode {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct FlowNode *prev;
    /* 0x08 */ struct FlowNode *next;
    /* 0x0C */ struct FlowNode *child;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u16 priority;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 sub;
    /* 0x18 */ s16 sub18;
    /* 0x1A */ s16 sub1A;
    /* 0x1C */ u8 _1C[0x28 - 0x1C];
    /* 0x28 */ s8 state;
} FlowNode;

typedef struct ChallengeClearRecords {
    u8 _00[0xDE];
    /*0xDE*/ u8 clearsByCaptain[6];
    /*0xE4*/ E(u8, BOOL) clearedDifficulty[4];
    /*0xE8*/ E(u8, BOOL) clearedCaptain[6];
} ChallengeClearRecords;

extern u8 *largeMenuTable;
extern ChallengeClearRecords *superstarFlagsPtr;
extern ChallengeState *challengeState;
extern SceneChangeState lbl_8037169C;
BOOL fn_8006862C(u32 frames, u32 target);
extern u8 *menuWork;
s32 playMenuSound(int sfx);
extern u8 lbl_800EFBA4[];
u32 sndFXStartEx(u16, u8, u8, u8);

AssetLoadInstructions challengeDialogueTextFileDescriptor = { ASSET_TEXT_CHALLENGE_DIALOGUE };

#define CUR_NODE() ((FlowNode *)currentDrawingItem)
#define BSS_1A8234_U8(off) (largeMenuTable[0x160000 + (off)])
#define BSS_1A824C_U8(off) (menuWork[0x190000 + (off)])
#define BSS_1A824C_S16(off) (*(s16 *)&menuWork[0x190000 + (off)])

static inline u16 pressedButtons(void) {
    return g_PadInput[(s8)BSS_1A824C_U8(MENU_WORK_ACTIVE_PORT)].trg;
}

static inline u16 repeatButtons(void) {
    return g_PadInput[(s8)BSS_1A824C_U8(MENU_WORK_ACTIVE_PORT)].rep;
}

// .text:0x000397AC size:0x214 mapped:0x80678840
void fn_2_397AC(void) {
    FlowNode *cur = CUR_NODE();
    u16 input;

    switch (cur->state) {
    case 0:
        cur->timer = 30;
        BSS_1A824C_S16(0x76DC) = 0;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && BSS_1A824C_S16(0x76DC) == 1) {
            BSS_1A824C_S16(0x76DC) = 0;
        } else if ((input & INPUT_BUTTON_RIGHT) && BSS_1A824C_S16(0x76DC) == 0) {
            BSS_1A824C_S16(0x76DC) = 1;
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            cur->state = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (BSS_1A824C_S16(0x76DC) == 0) {
                BSS_1A824C_S16(0x76DC) = 1;
            } else {
                cur->state = 3;
            }
        }
        initializeTextParameters(TEXT_BANK_CHALLENGE, 0x2DF, 100, 200, 9, -1, 0);
        break;
    case 3:
        cur->timer = 16;
        cur->state = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (BSS_1A824C_S16(0x76DC) == 0) {
                CUR_NODE()->child->_10 = 1;
            } else {
                CUR_NODE()->child->_10 = 2;
            }
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
}

// .text:0x00039408 size:0x3A4 mapped:0x8067849C
void menuMessage_yesNoTask(void) {
    FlowNode *cur = CUR_NODE();
    u16 input;

    switch (cur->state) {
    case 0:
        switch (BSS_1A824C_U8(0x72B6)) {
        case 0:
            BSS_1A8234_U8(0x266E) = TRUE;
            break;
        case 1:
            BSS_1A8234_U8(0x266F) = TRUE;
            break;
        case 2:
            BSS_1A8234_U8(0x2670) = TRUE;
            break;
        }
        cur->timer = 10;
        cur->sub = 0;
        BSS_1A824C_S16(0x76DE) = BSS_1A824C_U8(0x72B7);
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && BSS_1A824C_S16(0x76DE) == 1) {
            BSS_1A824C_S16(0x76DE) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if ((input & INPUT_BUTTON_RIGHT) && BSS_1A824C_S16(0x76DE) == 0) {
            BSS_1A824C_S16(0x76DE) = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            cur->state = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (BSS_1A824C_S16(0x76DE) == 0) {
                BSS_1A824C_S16(0x76DE) = 1;
            } else {
                cur->sub = 1;
                cur->state = 3;
            }
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 3:
        switch (BSS_1A824C_U8(0x72B6)) {
        case 0:
            BSS_1A8234_U8(0x2858) = TRUE;
            break;
        case 1:
            BSS_1A8234_U8(0x2859) = TRUE;
            break;
        case 2:
            BSS_1A8234_U8(0x285A) = TRUE;
            break;
        }
        cur->timer = 10;
        cur->state = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (BSS_1A824C_S16(0x76DE) == 0) {
                CUR_NODE()->child->_10 = 1;
            } else if (cur->sub == 0) {
                CUR_NODE()->child->_10 = 2;
            } else {
                CUR_NODE()->child->_10 = 3;
            }
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
}

// .text:0x000391B4 size:0x254 mapped:0x80678248
void fn_2_391B4(void) {
    FlowNode *cur = CUR_NODE();
    u16 input;

    switch (cur->state) {
    case 0:
        cur->timer = 30;
        BSS_1A824C_S16(0x76E0) = 0;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && BSS_1A824C_S16(0x76E0) == 1) {
            BSS_1A824C_S16(0x76E0) = 0;
        } else if ((input & INPUT_BUTTON_RIGHT) && BSS_1A824C_S16(0x76E0) == 0) {
            BSS_1A824C_S16(0x76E0) = 1;
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            cur->state = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (BSS_1A824C_S16(0x76E0) == 0) {
                BSS_1A824C_S16(0x76E0) = 1;
            } else {
                cur->state = 3;
            }
        }
        if (cur->sub == 0) {
            initializeTextParameters(TEXT_BANK_CHALLENGE, 0x2E0, 100, 200, 9, -1, 0);
        } else {
            initializeTextParameters(TEXT_BANK_CHALLENGE, challengeState->_4420[0] + 0x2ED, 100, 200, 9, -1, 0);
        }
        break;
    case 3:
        cur->timer = 16;
        cur->state = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (BSS_1A824C_S16(0x76E0) == 0) {
                CUR_NODE()->child->_10 = 1;
            } else {
                CUR_NODE()->child->_10 = 2;
            }
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
}

// .text:0x00038F48 size:0x26C mapped:0x80677FDC
void challenge_showDifficultyUnlockedTask(void) {
    FlowNode *cur = CUR_NODE();
    BOOL activate;

    switch (cur->state) {
    case 0:
        activate = FALSE;
        if (!superstarFlagsPtr->clearedDifficulty[challengeState->difficulty] &&
            challengeState->difficulty < 3) {
            activate = TRUE;
        }
        challenge_recordDifficultyCleared();
        if (activate) {
            cur->timer = 18;
            BSS_1A8234_U8(0x264F) = TRUE;
            playMenuSound(0x38);
            cur->state = 1;
        } else {
            cur->state = 4;
        }
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        if (pressedButtons() & INPUT_BUTTON_A) {
            cur->timer = 18;
            BSS_1A8234_U8(0x2839) = TRUE;
            cur->state = 3;
        }
        break;
    case 3:
        if (cur->timer-- == 0) {
            cur->state = 4;
        }
        break;
    case 4:
        cur->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038EA8 size:0xA0 mapped:0x80677F3C
void challenge_recordDifficultyCleared(void) {
    challengeState->_4416[0] = challengeState->difficulty;
    superstarFlagsPtr->clearedDifficulty[challengeState->difficulty] = TRUE;
    if (challengeState->difficulty < 3) {
        if (!superstarFlagsPtr->clearedCaptain[challengeState->captain]) {
            superstarFlagsPtr->clearedCaptain[challengeState->captain] = TRUE;
        }
        challengeState->difficulty++;
        superstarFlagsPtr->clearsByCaptain[challengeState->captain]++;
    }
}

// .text:0x00038D44 size:0x164 mapped:0x80677DD8
void challenge_showNewStarsNoticeTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        if (challenge_findNewlyEarnedStars() == TRUE) {
            cur->timer = 1;
            cur->state = 1;
        } else {
            cur->state = 4;
        }
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        BSS_1A8234_U8(0x2680) = TRUE;
        cur->timer = 0x5A;
        cur->state = 3;
        break;
    case 3:
        if (cur->timer-- == 0) {
            BSS_1A8234_U8(0x286A) = TRUE;
            cur->state = 4;
        }
        break;
    case 4:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038C14 size:0x130 mapped:0x80677CA8
void fn_2_38C14(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0x14;
        cur->state = 2;
        break;
    case 1:
        if (cur->timer-- == 0) {
            BSS_1A824C_U8(0x782C) = 1;
            cur->timer = 0x14;
            cur->state = 2;
        }
        break;
    case 2:
        if (cur->timer-- == 0) {
            cur->timer = 0x14;
            cur->state = 3;
        }
        break;
    case 3:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038A40 size:0x1D4 mapped:0x80677AD4
void menuMessage_openWindowsTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        challengeState->_44F2 = 3;
        cur->timer = 0xF;
        if (BSS_1A824C_S16(0x729C) != 0) {
            BSS_1A8234_U8(0x264C) = TRUE;
            BSS_1A8234_U8(0x264D) = TRUE;
            BSS_1A8234_U8(0x264E) = TRUE;
        }
        if (BSS_1A824C_S16(0x729E) != 0) {
            BSS_1A8234_U8(0x2652) = TRUE;
            BSS_1A8234_U8(0x2653) = TRUE;
        }
        if ((s8)BSS_1A824C_U8(0x78FA) == 0) {
            *(s32 *)&menuWork[0x190000 + 0x76A8] = playMenuSound(0x11);
        }
        BSS_1A824C_U8(0x78FA) = FALSE;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038824 size:0x21C mapped:0x806778B8
void menuMessage_showAccentsTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0xA;
        if (cur->sub18 == 1) {
            cur->sub18 = 0;
            switch (BSS_1A824C_S16(0x72AC)) {
            case 0:
                BSS_1A8234_U8(0x264F) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x2650) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x2651) = TRUE;
                break;
            }
        }
        if (cur->sub1A == 1) {
            cur->sub1A = 0;
            switch (BSS_1A824C_S16(0x72AE)) {
            case 0:
                BSS_1A8234_U8(0x2654) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x2655) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x2656) = TRUE;
                break;
            }
        }
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038538 size:0x2EC mapped:0x806775CC
void menuMessage_closeWindowsTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 30;
        if (BSS_1A824C_S16(0x729C) != 0) {
            BSS_1A8234_U8(0x2836) = TRUE;
            BSS_1A8234_U8(0x2837) = TRUE;
            BSS_1A8234_U8(0x2838) = TRUE;
        }
        if (BSS_1A824C_S16(0x72A4) != 0) {
            switch (BSS_1A824C_S16(0x72AC)) {
            case 0:
                BSS_1A8234_U8(0x2839) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x283A) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x283B) = TRUE;
                break;
            }
        }
        if (BSS_1A824C_S16(0x729E) != 0) {
            BSS_1A8234_U8(0x283C) = TRUE;
            BSS_1A8234_U8(0x283D) = TRUE;
        }
        if (BSS_1A824C_S16(0x72A6) != 0) {
            switch (BSS_1A824C_S16(0x72AE)) {
            case 0:
                BSS_1A8234_U8(0x283E) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x283F) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x2840) = TRUE;
                break;
            }
        }
        *(s32 *)&menuWork[0x190000 + 0x76A8] = playMenuSound(0x11);
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        challengeState->_44F2 = 0;
        BSS_1A824C_S16(0x72A6) = 0;
        BSS_1A824C_S16(0x72A4) = 0;
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000382A0 size:0x298 mapped:0x80677334
void menuMessage_hideAccentsTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 5;
        if (cur->sub == 0 || cur->sub == 2) {
            if (BSS_1A824C_S16(0x72A4) != 0) {
                switch (BSS_1A824C_S16(0x72AC)) {
                case 0:
                    BSS_1A8234_U8(0x2839) = TRUE;
                    break;
                case 1:
                    BSS_1A8234_U8(0x283A) = TRUE;
                    break;
                case 2:
                case 3:
                    BSS_1A8234_U8(0x283B) = TRUE;
                    break;
                }
            }
        }
        if (cur->sub == 1 || cur->sub == 2) {
            if (BSS_1A824C_S16(0x72A6) != 0) {
                switch (BSS_1A824C_S16(0x72AE)) {
                case 0:
                    BSS_1A8234_U8(0x283E) = TRUE;
                    break;
                case 1:
                    BSS_1A8234_U8(0x283F) = TRUE;
                    break;
                case 2:
                case 3:
                    BSS_1A8234_U8(0x2840) = TRUE;
                    break;
                }
            }
        }
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        if (cur->sub == 0 || cur->sub == 2) {
            BSS_1A824C_S16(0x72A4) = 0;
        }
        if (cur->sub == 1 || cur->sub == 2) {
            BSS_1A824C_S16(0x72A6) = 0;
        }
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000381A8 size:0xF8 mapped:0x8067723C
void menuMessage_hidePortraitTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0x15;
        BSS_1A8234_U8(0x2838) = TRUE;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000380B0 size:0xF8 mapped:0x80677144
void menuMessage_showPortraitTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0x15;
        BSS_1A8234_U8(0x264E) = TRUE;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00037F04 size:0x1AC mapped:0x80676F98
void challenge_useUpShopItemTask(void) {
    FlowNode *cur = CUR_NODE();
    GameInitVariables *settings = &g_d_GameSettings;

    switch (cur->state) {
    case 0:
        if (challengeState->currentShopItem != -1) {
            cur->timer = 20;
            cur->state = 1;
        } else {
            cur->state = 4;
        }
        break;
    case 1:
        if (cur->timer == 4) {
            playMenuSound(0x43);
        }
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2: {
        s8 idx = challengeState->currentShopItem;

        settings->challengeShopItemActive[idx] = FALSE;
        challengeState->previousShopItem = -1;
        challengeState->currentShopItem = -1;
        BSS_1A8234_U8(0x281C) = TRUE;
        cur->timer = 0x3C;
        cur->state = 3;
        break;
    }
    case 3:
        if (cur->timer-- == 0) {
            cur->state = 4;
        }
        break;
    case 4:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00037D98 size:0x16C mapped:0x80676E2C
void challenge_endingTextTask(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        cur->timer = 0x26AE;
        cur->sub = 0;
        BSS_1A8234_U8(0x264B) = TRUE;
        cur->state = 1;
        break;
    case 1: {
        s16 old = cur->timer;

        cur->timer = old - 1;
        if (old == 0) {
            cur->state = 2;
        }
        cur->sub += 1;
        break;
    }
    case 2:
        if ((u8)fn_8006862C(0x1A4, 0) == 0) {
            cur->state = 3;
        }
        break;
    case 3:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        cur->state = 4;
        break;
    case 4:
        if (lbl_8037169C.covered) {
            cur->child->_10 = 1;
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}
