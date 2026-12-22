#define SQRT2_LINKAGE static
#include "menus/challenge/challenge_windows.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800204cc.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "menus/challenge/challenge_character_progress.h"
#include "game/challenge/challenge_state.h"
#include "menus/challenge/challenge_work.h"
#include "main/text/text.h"
#include "main/file/disk_read.h"
#include "main/file/assets.h"

typedef struct ChallengeClearRecords {
    u8 _00[0xDE];
    /*0xDE*/ u8 clearsByCaptain[6];
    /*0xE4*/ E(u8, BOOL) clearedDifficulty[4];
    /*0xE8*/ E(u8, BOOL) clearedCaptain[6];
} ChallengeClearRecords;

extern LargeMenuTable *largeMenuTable;
extern ChallengeClearRecords *superstarFlagsPtr;
extern ChallengeState *challengeState;
extern SceneChangeState sceneTransition;
BOOL fadeOutStream(u32 frames, u32 target);
extern MenuWorkBuffer *menuWork;
s32 playMenuSound(int sfx);
extern u8 menuFxVolumes[];
u32 sndFXStartEx(u16, u8, u8, u8);

AssetLoadInstructions challengeDialogueTextFileDescriptor = { ASSET_TEXT_CHALLENGE_DIALOGUE };

#define CUR_NODE() ((ChallengeTask *)currentDrawingItem)
static inline u16 pressedButtons(void) {
    return g_PadInput[menuWork->activePort].trg;
}

static inline u16 repeatButtons(void) {
    return g_PadInput[menuWork->activePort].rep;
}

// .text:0x000397AC size:0x214 mapped:0x80678840
void fn_2_397AC(void) {
    ChallengeTask *cur = CUR_NODE();
    u16 input;

    switch (cur->phase) {
    case 0:
        cur->timer = 30;
        menuWork->textPromptAnswer = 0;
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && menuWork->textPromptAnswer == 1) {
            menuWork->textPromptAnswer = 0;
        } else if ((input & INPUT_BUTTON_RIGHT) && menuWork->textPromptAnswer == 0) {
            menuWork->textPromptAnswer = 1;
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            cur->phase = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (menuWork->textPromptAnswer == 0) {
                menuWork->textPromptAnswer = 1;
            } else {
                cur->phase = 3;
            }
        }
        initializeTextParameters(TEXT_BANK_CHALLENGE, 0x2DF, 100, 200, 9, -1, 0);
        break;
    case 3:
        cur->timer = 16;
        cur->phase = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (menuWork->textPromptAnswer == 0) {
                CUR_NODE()->parent->childResult = 1;
            } else {
                CUR_NODE()->parent->childResult = 2;
            }
            removeCurrentDrawingItem();
            cur->phase = 0;
        }
        break;
    }
}

// .text:0x00039408 size:0x3A4 mapped:0x8067849C
void menuMessage_yesNoTask(void) {
    ChallengeTask *cur = CUR_NODE();
    u16 input;

    switch (cur->phase) {
    case 0:
        switch (menuWork->yesNoKind) {
        case 0:
#if VERSION >= VERSION_US
            SHOW_GROUP(MAP_GROUP_YES_NO_0) = TRUE;
            break;
#endif
        case 1:
            SHOW_GROUP(MAP_GROUP_YES_NO_1) = TRUE;
            break;
        case 2:
            SHOW_GROUP(MAP_GROUP_YES_NO_2) = TRUE;
            break;
        }
        cur->timer = 10;
        cur->arg = 0;
        menuWork->yesNoAnswer = menuWork->yesNoFirstAnswer;
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && menuWork->yesNoAnswer == 1) {
            menuWork->yesNoAnswer = 0;
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        } else if ((input & INPUT_BUTTON_RIGHT) && menuWork->yesNoAnswer == 0) {
            menuWork->yesNoAnswer = 1;
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            cur->phase = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (menuWork->yesNoAnswer == 0) {
                menuWork->yesNoAnswer = 1;
            } else {
                cur->arg = 1;
                cur->phase = 3;
            }
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
        }
        break;
    case 3:
        switch (menuWork->yesNoKind) {
        case 0:
#if VERSION >= VERSION_US
            HIDE_GROUP(MAP_GROUP_YES_NO_0) = TRUE;
            break;
#endif
        case 1:
            HIDE_GROUP(MAP_GROUP_YES_NO_1) = TRUE;
            break;
        case 2:
            HIDE_GROUP(MAP_GROUP_YES_NO_2) = TRUE;
            break;
        }
        cur->timer = 10;
        cur->phase = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (menuWork->yesNoAnswer == 0) {
                CUR_NODE()->parent->childResult = 1;
            } else if (cur->arg == 0) {
                CUR_NODE()->parent->childResult = 2;
            } else {
                CUR_NODE()->parent->childResult = 3;
            }
            removeCurrentDrawingItem();
            cur->phase = 0;
        }
        break;
    }
}

// .text:0x000391B4 size:0x254 mapped:0x80678248
void fn_2_391B4(void) {
    ChallengeTask *cur = CUR_NODE();
    u16 input;

    switch (cur->phase) {
    case 0:
        cur->timer = 30;
        menuWork->textPromptAnswer2 = 0;
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && menuWork->textPromptAnswer2 == 1) {
            menuWork->textPromptAnswer2 = 0;
        } else if ((input & INPUT_BUTTON_RIGHT) && menuWork->textPromptAnswer2 == 0) {
            menuWork->textPromptAnswer2 = 1;
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            cur->phase = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (menuWork->textPromptAnswer2 == 0) {
                menuWork->textPromptAnswer2 = 1;
            } else {
                cur->phase = 3;
            }
        }
        if (cur->arg == 0) {
            initializeTextParameters(TEXT_BANK_CHALLENGE, 0x2E0, 100, 200, 9, -1, 0);
        } else {
            initializeTextParameters(TEXT_BANK_CHALLENGE, challengeState->minigameOpponent + 0x2ED, 100, 200, 9, -1, 0);
        }
        break;
    case 3:
        cur->timer = 16;
        cur->phase = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (menuWork->textPromptAnswer2 == 0) {
                CUR_NODE()->parent->childResult = 1;
            } else {
                CUR_NODE()->parent->childResult = 2;
            }
            removeCurrentDrawingItem();
            cur->phase = 0;
        }
        break;
    }
}

// .text:0x00038F48 size:0x26C mapped:0x80677FDC
void challenge_showDifficultyUnlockedTask(void) {
    ChallengeTask *cur = CUR_NODE();
    BOOL activate;

    switch (cur->phase) {
    case 0:
        activate = FALSE;
        if (!superstarFlagsPtr->clearedDifficulty[challengeState->difficulty] &&
            challengeState->difficulty < 3) {
            activate = TRUE;
        }
        challenge_recordDifficultyCleared();
        if (activate) {
            cur->timer = 18;
            SHOW_GROUP(ENDING_GROUP_DIFFICULTY_UNLOCKED) = TRUE;
            playMenuSound(0x38);
            cur->phase = 1;
        } else {
            cur->phase = 4;
        }
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        if (pressedButtons() & INPUT_BUTTON_A) {
            cur->timer = 18;
            HIDE_GROUP(ENDING_GROUP_DIFFICULTY_UNLOCKED) = TRUE;
            cur->phase = 3;
        }
        break;
    case 3:
        if (cur->timer-- == 0) {
            cur->phase = 4;
        }
        break;
    case 4:
        cur->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00038EA8 size:0xA0 mapped:0x80677F3C
void challenge_recordDifficultyCleared(void) {
    challengeState->clearedDifficulty = challengeState->difficulty;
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
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        if (challenge_findNewlyEarnedStars() == TRUE) {
            cur->timer = 1;
            cur->phase = 1;
        } else {
            cur->phase = 4;
        }
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        SHOW_GROUP(MAP_GROUP_NEW_STARS_NOTICE) = TRUE;
        cur->timer = 0x5A;
        cur->phase = 3;
        break;
    case 3:
        if (cur->timer-- == 0) {
            HIDE_GROUP(MAP_GROUP_NEW_STARS_NOTICE) = TRUE;
            cur->phase = 4;
        }
        break;
    case 4:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00038C14 size:0x130 mapped:0x80677CA8
void fn_2_38C14(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        cur->timer = 0x14;
        cur->phase = 2;
        break;
    case 1:
        if (cur->timer-- == 0) {
            menuWork->_19782C = 1;
            cur->timer = 0x14;
            cur->phase = 2;
        }
        break;
    case 2:
        if (cur->timer-- == 0) {
            cur->timer = 0x14;
            cur->phase = 3;
        }
        break;
    case 3:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00038A40 size:0x1D4 mapped:0x80677AD4
void menuMessage_openWindowsTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        challengeState->screenMode = 3;
        cur->timer = 0xF;
        if (menuWork->enableWindow[0] != 0) {
            SHOW_GROUP(MAP_GROUP_WINDOW_0) = TRUE;
            SHOW_GROUP(MAP_GROUP_WINDOW_0_ARROW) = TRUE;
            SHOW_GROUP(MAP_GROUP_WINDOW_0_PORTRAIT) = TRUE;
        }
        if (menuWork->enableWindow[1] != 0) {
            SHOW_GROUP(MAP_GROUP_WINDOW_1) = TRUE;
            SHOW_GROUP(MAP_GROUP_WINDOW_1_ARROW) = TRUE;
        }
        if (menuWork->windowSoundOff == 0) {
            menuWork->playingSound = playMenuSound(0x11);
        }
        menuWork->windowSoundOff = FALSE;
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00038824 size:0x21C mapped:0x806778B8
void menuMessage_showAccentsTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        cur->timer = 0xA;
        if (cur->accentStart[0] == 1) {
            cur->accentStart[0] = 0;
            switch (menuWork->accentKind[0]) {
            case 0:
                SHOW_GROUP(MAP_GROUP_WINDOW_0_ACCENT_0) = TRUE;
                break;
            case 1:
                SHOW_GROUP(MAP_GROUP_WINDOW_0_ACCENT_1) = TRUE;
                break;
            case 2:
            case 3:
                SHOW_GROUP(MAP_GROUP_WINDOW_0_ACCENT_2) = TRUE;
                break;
            }
        }
        if (cur->accentStart[1] == 1) {
            cur->accentStart[1] = 0;
            switch (menuWork->accentKind[1]) {
            case 0:
                SHOW_GROUP(MAP_GROUP_WINDOW_1_ACCENT_0) = TRUE;
                break;
            case 1:
                SHOW_GROUP(MAP_GROUP_WINDOW_1_ACCENT_1) = TRUE;
                break;
            case 2:
            case 3:
                SHOW_GROUP(MAP_GROUP_WINDOW_1_ACCENT_2) = TRUE;
                break;
            }
        }
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00038538 size:0x2EC mapped:0x806775CC
void menuMessage_closeWindowsTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        cur->timer = 30;
        if (menuWork->enableWindow[0] != 0) {
            HIDE_GROUP(MAP_GROUP_WINDOW_0) = TRUE;
            HIDE_GROUP(MAP_GROUP_WINDOW_0_ARROW) = TRUE;
            HIDE_GROUP(MAP_GROUP_WINDOW_0_PORTRAIT) = TRUE;
        }
        if (menuWork->accentShown[0] != 0) {
            switch (menuWork->accentKind[0]) {
            case 0:
                HIDE_GROUP(MAP_GROUP_WINDOW_0_ACCENT_0) = TRUE;
                break;
            case 1:
                HIDE_GROUP(MAP_GROUP_WINDOW_0_ACCENT_1) = TRUE;
                break;
            case 2:
            case 3:
                HIDE_GROUP(MAP_GROUP_WINDOW_0_ACCENT_2) = TRUE;
                break;
            }
        }
        if (menuWork->enableWindow[1] != 0) {
            HIDE_GROUP(MAP_GROUP_WINDOW_1) = TRUE;
            HIDE_GROUP(MAP_GROUP_WINDOW_1_ARROW) = TRUE;
        }
        if (menuWork->accentShown[1] != 0) {
            switch (menuWork->accentKind[1]) {
            case 0:
                HIDE_GROUP(MAP_GROUP_WINDOW_1_ACCENT_0) = TRUE;
                break;
            case 1:
                HIDE_GROUP(MAP_GROUP_WINDOW_1_ACCENT_1) = TRUE;
                break;
            case 2:
            case 3:
                HIDE_GROUP(MAP_GROUP_WINDOW_1_ACCENT_2) = TRUE;
                break;
            }
        }
        menuWork->playingSound = playMenuSound(0x11);
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        challengeState->screenMode = 0;
        menuWork->accentShown[1] = 0;
        menuWork->accentShown[0] = 0;
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x000382A0 size:0x298 mapped:0x80677334
void menuMessage_hideAccentsTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        cur->timer = 5;
        if (cur->arg == 0 || cur->arg == 2) {
            if (menuWork->accentShown[0] != 0) {
                switch (menuWork->accentKind[0]) {
                case 0:
                    HIDE_GROUP(MAP_GROUP_WINDOW_0_ACCENT_0) = TRUE;
                    break;
                case 1:
                    HIDE_GROUP(MAP_GROUP_WINDOW_0_ACCENT_1) = TRUE;
                    break;
                case 2:
                case 3:
                    HIDE_GROUP(MAP_GROUP_WINDOW_0_ACCENT_2) = TRUE;
                    break;
                }
            }
        }
        if (cur->arg == 1 || cur->arg == 2) {
            if (menuWork->accentShown[1] != 0) {
                switch (menuWork->accentKind[1]) {
                case 0:
                    HIDE_GROUP(MAP_GROUP_WINDOW_1_ACCENT_0) = TRUE;
                    break;
                case 1:
                    HIDE_GROUP(MAP_GROUP_WINDOW_1_ACCENT_1) = TRUE;
                    break;
                case 2:
                case 3:
                    HIDE_GROUP(MAP_GROUP_WINDOW_1_ACCENT_2) = TRUE;
                    break;
                }
            }
        }
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        if (cur->arg == 0 || cur->arg == 2) {
            menuWork->accentShown[0] = 0;
        }
        if (cur->arg == 1 || cur->arg == 2) {
            menuWork->accentShown[1] = 0;
        }
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x000381A8 size:0xF8 mapped:0x8067723C
void menuMessage_hidePortraitTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        cur->timer = 0x15;
        HIDE_GROUP(MAP_GROUP_WINDOW_0_PORTRAIT) = TRUE;
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x000380B0 size:0xF8 mapped:0x80677144
void menuMessage_showPortraitTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        cur->timer = 0x15;
        SHOW_GROUP(MAP_GROUP_WINDOW_0_PORTRAIT) = TRUE;
        cur->phase = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00037F04 size:0x1AC mapped:0x80676F98
void challenge_useUpShopItemTask(void) {
    ChallengeTask *cur = CUR_NODE();
    GameInitVariables *settings = &g_d_GameSettings;

    switch (cur->phase) {
    case 0:
        if (challengeState->currentShopItem != -1) {
            cur->timer = 20;
            cur->phase = 1;
        } else {
            cur->phase = 4;
        }
        break;
    case 1:
        if (cur->timer == 4) {
            playMenuSound(0x43);
        }
        if (cur->timer-- == 0) {
            cur->phase = 2;
        }
        break;
    case 2: {
        s8 idx = challengeState->currentShopItem;

        settings->challengeShopItemActive[idx] = FALSE;
        challengeState->previousShopItem = -1;
        challengeState->currentShopItem = -1;
        largeMenuTable->flags[MENU_REQUEST_DECREASE][MAP_GROUP_HUD_HELD_ITEM] = TRUE;
        cur->timer = 0x3C;
        cur->phase = 3;
        break;
    }
    case 3:
        if (cur->timer-- == 0) {
            cur->phase = 4;
        }
        break;
    case 4:
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    }

    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}

// .text:0x00037D98 size:0x16C mapped:0x80676E2C
void challenge_endingTextTask(void) {
    ChallengeTask *cur = CUR_NODE();

    switch (cur->phase) {
    case 0:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        cur->timer = US_JP(0x26AE, 0x22BD);
        cur->arg = 0;
        SHOW_GROUP(1) = TRUE;
        cur->phase = 1;
        break;
    case 1: {
        s16 old = cur->timer;

        cur->timer = old - 1;
        if (old == 0) {
            cur->phase = 2;
        }
        cur->arg += 1;
        break;
    }
    case 2:
        if ((u8)fadeOutStream(0x1A4, 0) == 0) {
            cur->phase = 3;
        }
        break;
    case 3:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        cur->phase = 4;
        break;
    case 4:
        if (sceneTransition.covered) {
            cur->parent->childResult = 1;
            removeCurrentDrawingItem();
            cur->phase = 0;
        }
        break;
    }
    if (menuWork->skipEvent == TRUE) {
        CUR_NODE()->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
    }
}
