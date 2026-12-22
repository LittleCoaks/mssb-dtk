#define SQRT2_LINKAGE static
#include "game/practice/practice_scene.h"
#include "game/challenge/star_mission_data.h"
#define REP_HEADER_DATA_FN getRepHeaderData_practiceScene
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/hud/hud_gauges.h"
#include "game/hud/hud_scoreboard.h"
#include "game/minigame/minigame_hud.h"
#include "game/hud/toyfield_score_update.h"
#include "game/match_setup/match_flow.h"
#include "game/match_setup/match_scene.h"
#include "game/minigame/minigame_effects.h"
#include "game/pitching/pitcher.h"
#include "game/baserunning/runner.h"
#include "game/ball/ball_physics.h"
#include "game/fielding/fielder.h"
#include "game/sound/m_sound.h"
#include "main/text/text.h"
#include "main/model/File_0x80014d4c.h"
#include "main/sound/File_0x80021410.h"
#include "main/effects/particle_effects.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80034e20.h"
#include "main/frontend/File_0x8004cc18.h"
#include "main/ui/File_0x800363d8.h"
#include "main/system/scene_task_list.h"
#include "main/frontend/File_0x8004e5b4.h"
#include "game/match_setup/pause_menu.h"
#include "HugeAnimStruct.h"
#include "main/frontend/menu_header.h"
#include "game/practice/guided_practice.h"
#include "game/math/saturating_increment.h"
#include "game/hud/match_hud_state.h"

extern MenuNumber menuNumber;
extern MenuScreenInfo menuHeaderScreens[];
extern UIRecordDescriptor practiceGoalHud_uiRecords[];
extern UIRecordDescriptor practiceCompleteBanner_uiRecords[];
extern UIRecordDescriptor practiceGuidedMessage_uiRecords[];
extern UIRecordDescriptor practiceMenu_charSelect_uiRecords[];
extern UIRecordDescriptor practiceMenu_subMenu_uiRecords[];
extern UIRecordDescriptor practiceInstruction_uiRecords[];
extern UIRecordDescriptor practiceMenu_typeIcons_uiRecords[];
extern s16 practiceMenu_subMenuTextIds[][4];
extern u16 practiceInstruction_diagramElements[];
extern u16 practiceMenu_typeIconFrames[];
extern u16 practiceMenu_typeTitleElements[];
extern u8 charSelect_handednessIconFrames[];
extern u8 characterVariantIconFrames[][5];

extern void releaseAnimObject(int index);
extern void messageBox_init(void);
extern void charGrid_close(int arg0);
extern void charGrid_init(void);
extern void initMenuHeaderScene(void);

/* PracticeScene._18 in practiceMenu_subMenu_update. */
typedef enum _PRACTICE_SUB_MENU_STATE {
    PRACTICE_SUB_MENU_STATE_START = 0,      // moves on at once
    PRACTICE_SUB_MENU_STATE_TITLE_WAIT = 1, // waits for the title record to reach frame 15
    PRACTICE_SUB_MENU_STATE_OPEN = 2,       // rows fade in and the cursor row lights up
    PRACTICE_SUB_MENU_STATE_CLOSING = 3,    // rows fade out and the title plays back
} PRACTICE_SUB_MENU_STATE;

/* PracticeScene._1C in practiceGuidedMessage_update. */
typedef enum _PRACTICE_GUIDED_MESSAGE_STATE {
    PRACTICE_GUIDED_MESSAGE_STATE_REVEAL = 0,  // starts the letter reveal of the message
    PRACTICE_GUIDED_MESSAGE_STATE_SHOWN = 1,   // waits until the guided message is no longer active
    PRACTICE_GUIDED_MESSAGE_STATE_HIDING = 2,  // waits for the panel to finish playing back
} PRACTICE_GUIDED_MESSAGE_STATE;

/* Rows in the sub menu and the goal HUD. Each row has one text channel and one record set. */
#define PRACTICE_SCENE_TEXT_ROWS 4

/* A drawing-script node created by one of the practice HUD scenes; its
 * records are graphicsRelatedArray[firstHandle + n]. Each scene's func keeps
 * its own state in the words from +0x18 on. */
typedef struct PracticeScene {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ u16 handleCount;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    union {
        struct {
            /* 0x1C */ u16 _1C;
            /* 0x1E */ u16 _1E;
            /* 0x20 */ u16 _20;
            /* 0x22 */ u16 _22;
        };
        u16 channels[PRACTICE_SCENE_TEXT_ROWS];
    };
} PracticeScene;

#define PRACTICE_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
#define PRACTICE_RECORD_PLUS(scene, i, k) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i) + (k)].object)
#define PRACTICE_RECORD_RAW(scene, i) (*(UIRecord**)((u8*)graphicsRelatedArray + (((scene)->firstHandle + (i)) << 3)))
#define PRACTICE_RECORD_AT(scene, base, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + (i)].object)

static inline BOOL hudRecordFinished(UIRecord* rec) {
    return rec->animResult == 2 ? TRUE : FALSE;
}

void animatePracticeScene(void) {
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_RETURN_TO_MENU || g_GameLogic.framesOfExitingToMenu != 0) {
        return;
    }
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
        practiceMenu_insertScenes();
        return;
    }
    if ((g_Practice.selectedPracticeType == PRACTICE_TYPE_PITCHING || g_Practice.selectedPracticeType == PRACTICE_TYPE_BATTING || g_Practice.selectedPracticeType == PRACTICE_TYPE_FIELDING ||
         g_Practice.selectedPracticeType == PRACTICE_TYPE_BASERUNNING) &&
        g_Practice.tutorialState == TUTORIAL_STATE_LOADING && g_Practice.practiceState == PRACTICE_STATE_7) {
        insertSceneTask(practiceInstruction_init, 2);
    }
    if (g_Practice.completionMenuActive != 0) {
        if (g_Practice.frames_onPauseScreen == 1) {
            insertSceneTask(pauseOptionList_init, 2);
        }
    } else if (g_Practice.pauseMenuActive != 0) {
        if (pauseControl.state == PRACTICE_PAUSE_STATE_APPEAR && g_Practice.frames_onPauseScreen2 == 1) {
            if (g_MatchHudState[MATCH_HUD_PAUSE_SUB_PANEL_OPEN] == 0) {
                insertSceneTask(pauseSubPanel_init, 2);
            }
            insertSceneTask(pauseOptionList_init, 2);
        }
        if (pauseControl.state == PRACTICE_PAUSE_STATE_HELP && pauseControl.practiceHelpState == PRACTICE_HELP_STATE_START_APPEAR) {
            insertSceneTask(pausePageIndicator_init, 2);
        }
    }
    if (g_Practice.guidedMessageActive != 0 && g_Practice.guidedMessageSceneStarted == 0) {
        insertSceneTask(practiceGuidedMessage_init, 2);
        g_Practice.guidedMessageSceneStarted = 1;
    }
    manageEventStates();
    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY || g_Practice.selectedPracticeType == PRACTICE_TYPE_BASERUNNING) {
        if (g_Practice.practiceLevel != PRACTICE_LEVEL_FREE_BATTING && g_Practice.practiceLevel != PRACTICE_LEVEL_FREE_PITCHING) {
            toyfield_hud_turns_diamondMap();
        }
    }
    practice_drawHud();
    if (g_Practice.practiceLevel == PRACTICE_LEVEL_FREE_FIELDING || g_Practice.practiceLevel == PRACTICE_LEVEL_FREE_BAT_AND_RUNNING) {
        hud_ScoreUpdate_ToyFieldOffScreenPlayers();
    }
    practice_insertGoalHudScenes();
}

void practice_drawHud(void) {
    if (g_GameLogic.hudElementLoadingInd != 0 && g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] == 0 && g_Practice.instructionNumber < 0) {
        u8 level = g_Practice.practiceLevel;

        g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 1;
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] = 0;
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0xFF;
        if (level == PRACTICE_LEVEL_FREE_BATTING) {
            insertSceneTask(chargeGaugeHud_init, 2);
        } else if (level == PRACTICE_LEVEL_FREE_PITCHING) {
            insertSceneTask(pitchChargeGaugeHud_init, 2);
        } else if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
            insertSceneTask(init_BallStrikeOutHud, 2);
            insertSceneTask(draw_initStarGaugeHud, 2);
        } else if (g_Practice.selectedPracticeType == PRACTICE_TYPE_PITCHING) {
            if (level == PITCHING_PRACTICE_LEVEL_CHARGE) {
                insertSceneTask(pitchChargeGaugeHud_init, 2);
            }
        } else if (g_Practice.selectedPracticeType == PRACTICE_TYPE_BATTING) {
            if (level == 1) {
                insertSceneTask(chargeGaugeHud_init, 2);
            }
        }
    }
    if (g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] != 0 && g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] < 0xFF) {
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] < 0xF0) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] += 0x10;
        } else {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] = 0xFF;
        }
    }
    if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] != 0 && g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] < 0xFF) {
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] <= 0x10) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
            g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 0;
        } else {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] -= 0x10;
        }
    } else if (g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] != 0) {
        if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_DEFAULT &&
            g_GameLogic.gameStatus != GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0xF0;
        }
        if (pauseControl.isPaused != 0) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0xF0;
        }
        if (g_Practice.pauseMenuActive != 0) {
            if (pauseControl.state == PRACTICE_PAUSE_STATE_PRACTICE_MENU || pauseControl.state == PRACTICE_PAUSE_STATE_CHARACTER_SELECT ||
                pauseControl.state == PRACTICE_PAUSE_STATE_NEXT_LEVEL) {
                g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
                g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 0;
            }
        }
        if (g_Practice.completionMenuActive != 0) {
            if (pauseControl.state == PRACTICE_COMPLETION_STATE_RETRY || pauseControl.state == PRACTICE_COMPLETION_STATE_NEXT_LEVEL ||
                pauseControl.state == PRACTICE_COMPLETION_STATE_PRACTICE_MENU) {
                g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
                g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 0;
            }
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
        g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 0;
    }
}

void practiceMenu_insertScenes(void) {
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
        if (g_MatchHudState[MATCH_HUD_MENU_BANNER_SHOWN] == 0 && g_GameLogic.framesOfExitingToMenu == 0) {
            insertSceneTask(minigameHudBannerInit, 2);
            insertSceneTask(initMenuHeaderScene, 2);
            menuNumber.screen = MENU_HEADER_PRACTICE_MENU;
            menuNumber.prevLabel = menuNumber.label;
            menuNumber.label = menuHeaderScreens[MENU_HEADER_PRACTICE_MENU].label;
        }
        if (g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_TYPE_SELECT) {
            if (g_Practice.practiceState == PRACTICE_STATE_2) {
                if (g_MatchHudState[MATCH_HUD_PRACTICE_TYPE_ICONS_SHOWN] == 0) {
                    insertSceneTask(practiceMenu_typeIcons_init, 2);
                }
                if (g_MatchHudState[MATCH_HUD_MENU_INFO_SHOWN] == 0) {
                    insertSceneTask(minigameHudSelectInfoInit, 2);
                }
                menuNumber.screen = MENU_HEADER_PRACTICE_MENU;
                menuNumber.prevLabel = menuNumber.label;
                menuNumber.label = menuHeaderScreens[MENU_HEADER_PRACTICE_MENU].label;
            }
            if (g_Practice.practiceState == PRACTICE_STATE_7 && g_Practice.framesSincePracticeMenuDefaultTransition == 1) {
                messageBox_open(0, 1, 1, TEXT_BANK_MENUS, TEXT_MENUS_QUIT_PROMPT);
                insertSceneTask(messageBox_init, 2);
            }
        }
        if ((g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_PITCHING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BATTING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FIELDING ||
             g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BASERUNNING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FREEPLAY) &&
            g_Practice.practiceState == PRACTICE_STATE_0) {
            if (g_MatchHudState[MATCH_HUD_PRACTICE_TYPE_ICONS_SHOWN] == 0) {
                insertSceneTask(practiceMenu_typeIcons_init, 2);
            }
            if (g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_SHOWN] == 0) {
                insertSceneTask(practiceMenu_subMenu_init, 2);
            }
            if (g_MatchHudState[MATCH_HUD_MENU_INFO_SHOWN] == 0) {
                insertSceneTask(minigameHudSelectInfoInit, 2);
            }
            menuNumber.screen = MENU_HEADER_PRACTICE_SUB_MENU;
            menuNumber.prevLabel = menuNumber.label;
            menuNumber.label = menuHeaderScreens[MENU_HEADER_PRACTICE_SUB_MENU].label;
        }
    }
    if (g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_CHARACTER_SELECT) {
        if (g_Practice.practiceState == PRACTICE_STATE_1 && g_GameLogic.framesInGameStatus_copy == 1) {
            if (g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_SHOWN] == 0) {
                g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_PRE_OPENED] = 1;
                insertSceneTask(practiceMenu_subMenu_init, 2);
            }
            insertSceneTask(charGrid_init, 2);
            insertSceneTask(practiceMenu_charSelect_init, 2);
            menuNumber.screen = MENU_HEADER_PRACTICE_CHARACTER_SELECT;
            menuNumber.prevLabel = menuNumber.label;
            menuNumber.label = menuHeaderScreens[MENU_HEADER_PRACTICE_CHARACTER_SELECT].label;
        }
        if (g_Practice.practiceState == PRACTICE_STATE_5) {
            charGrid_close(0);
        }
        if (g_Practice.practiceState == PRACTICE_STATE_4) {
            charGrid_close(1);
        }
    }
}

void practiceMenu_typeIcons_init(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, practiceMenu_typeIcons_uiRecords);
    for (i = 0; i < PRACTICE_MENU_TYPE_COUNT; i++) {
        PRACTICE_RECORD_PLUS(scene, i, 6)->frame = practiceMenu_typeIconFrames[practiceMenu_types[i]] << 16;
    }
    scene->_1C = 1;
    if (g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_PITCHING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BATTING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FIELDING ||
        g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BASERUNNING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FREEPLAY) {
        PRACTICE_RECORD(scene, 0)->elementIndex = practiceMenu_typeTitleElements[g_Practice.practiceTypeCursor];
        PRACTICE_RECORD(scene, 0)->frame = 0x32 << 16;
        PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        PRACTICE_RECORD_AT(scene, 1, g_Practice.practiceTypeCursor)->frame = 0x69 << 16;
        PRACTICE_RECORD_AT(scene, 0xB, g_Practice.practiceTypeCursor)->frame = 0x69 << 16;
        scene->_1C = 5;
    }
    g_MatchHudState[MATCH_HUD_PRACTICE_TYPE_ICONS_SHOWN] = 1;
    currentDrawingItem->func = practiceMenu_typeIcons_update;
}

void practiceMenu_typeIcons_update(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int i;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && g_Practice.practiceMenuScreen != PRACTICE_MENU_SCREEN_CHARACTER_SELECT &&
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
        if (scene->_1C == 1) {
            UIRecord* record = PRACTICE_RECORD(scene, 0);

            if ((record->frame >> 16) >= 0x19) {
                record->playMode = UI_PLAY_STOP;
                scene->_1C = 2;
            }
        } else if (scene->_1C == 2) {
            for (i = 0; i < PRACTICE_MENU_TYPE_COUNT; i++) {
                if (g_Practice.practiceTypeCursor == i) {
                    UIRecord* record = PRACTICE_RECORD_PLUS(scene, i, 1);

                    if ((record->frame >> 16) < 0x5A) {
                        record->playMode = UI_PLAY_FORWARD;
                        PRACTICE_RECORD_PLUS(scene, i, 0xB)->playMode = UI_PLAY_FORWARD;
                    } else {
                        record->frame = 0xA << 16;
                        PRACTICE_RECORD_PLUS(scene, i, 0xB)->frame = 0xA << 16;
                    }
                } else {
                    UIRecord* record = PRACTICE_RECORD_PLUS(scene, i, 1);
                    u32 frame = record->frame >> 16;

                    if (frame > 0xA) {
                        record->frame = 0xA << 16;
                        PRACTICE_RECORD_PLUS(scene, i, 1)->playMode = UI_PLAY_BACKWARD;
                        PRACTICE_RECORD_PLUS(scene, i, 0xB)->frame = 0xA << 16;
                        PRACTICE_RECORD_PLUS(scene, i, 0xB)->playMode = UI_PLAY_BACKWARD;
                    } else if (frame != 0) {
                        record->playMode = UI_PLAY_BACKWARD;
                        PRACTICE_RECORD_PLUS(scene, i, 0xB)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        record->playMode = UI_PLAY_STOP;
                        PRACTICE_RECORD_PLUS(scene, i, 0xB)->playMode = UI_PLAY_STOP;
                    }
                }
            }
            if (g_Practice.practiceState == PRACTICE_STATE_5) {
                PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                PRACTICE_RECORD(scene, 0)->elementIndex = practiceMenu_typeTitleElements[g_Practice.practiceTypeCursor];
                PRACTICE_RECORD_AT(scene, 1, g_Practice.practiceTypeCursor)->playMode = UI_PLAY_FORWARD;
                PRACTICE_RECORD_AT(scene, 1, g_Practice.practiceTypeCursor)->frame = 0x5A << 16;
                PRACTICE_RECORD_AT(scene, 0xB, g_Practice.practiceTypeCursor)->playMode = UI_PLAY_FORWARD;
                PRACTICE_RECORD_AT(scene, 0xB, g_Practice.practiceTypeCursor)->frame = 0x5A << 16;
                scene->_1C = 3;
            }
        } else if (scene->_1C == 3) {
            UIRecord* record = PRACTICE_RECORD(scene, 0);

            if ((record->frame >> 16) >= 0x28) {
                record->playMode = UI_PLAY_STOP;
            }
            if (g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_PITCHING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BATTING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FIELDING ||
                g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BASERUNNING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FREEPLAY) {
                if (g_Practice.practiceState == PRACTICE_STATE_3) {
                    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
                        PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                        scene->_1C = 9;
                    }
                } else if (g_Practice.practiceState == PRACTICE_STATE_6) {
                    PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
                    PRACTICE_RECORD_AT(scene, 1, g_Practice.practiceTypeCursor)->playMode = UI_PLAY_BACKWARD;
                    PRACTICE_RECORD_AT(scene, 0xB, g_Practice.practiceTypeCursor)->playMode = UI_PLAY_BACKWARD;
                    scene->_1C = 4;
                }
            }
        } else if (scene->_1C == 4) {
            UIRecord* record = PRACTICE_RECORD(scene, 0);
            int count = 0;

            if ((record->frame >> 16) <= 0x19) {
                record->playMode = UI_PLAY_STOP;
                count = 1;
            }
            record = PRACTICE_RECORD_AT(scene, 1, g_Practice.practiceTypeCursor);
            if ((record->frame >> 16) <= 0x5A) {
                record->playMode = UI_PLAY_STOP;
                count++;
                PRACTICE_RECORD_AT(scene, 0xB, g_Practice.practiceTypeCursor)->playMode = UI_PLAY_STOP;
            }
            if (count >= 2) {
                scene->_1C = 2;
            }
        } else if (scene->_1C == 5) {
            UIRecord* record = PRACTICE_RECORD(scene, 0);

            if ((record->frame >> 16) <= 0x28) {
                record->playMode = UI_PLAY_STOP;
                scene->_1C = 3;
            }
        }
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        g_MatchHudState[MATCH_HUD_PRACTICE_TYPE_ICONS_SHOWN] = 0;
    }
}

void practiceMenu_subMenu_init(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, practiceMenu_subMenu_uiRecords);
    scene->_1C = 0xFFFF;
    scene->_1E = 0xFFFF;
    scene->_20 = 0xFFFF;
    scene->_22 = 0xFFFF;
    i = 0;
    do {
        overrideUIPartTexture(scene, i + 2, 1, 0x77, i);
        overrideUIPartTexture(scene, i + 2, 2, 0x77, i + 4);
        if (g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FREEPLAY || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_CHARACTER_SELECT) {
            PRACTICE_RECORD_AT(scene, 0xA, i)->flags &= ~UI_FLAG_VISIBLE;
        } else if (g_Practice.levelCompleted[g_Practice.selectedPracticeType][i] == 0) {
            PRACTICE_RECORD_AT(scene, 0xA, i)->flags &= ~UI_FLAG_VISIBLE;
        }
        scene->channels[i] = text_initializeNewChannel((UnkText988Arg*)scene, 0xE + i, (u16)i, TEXT_BANK_PRACTICE, practiceMenu_subMenuTextIds[g_Practice.selectedPracticeType][i], 0);
        i++;
    } while (i < PRACTICE_SCENE_TEXT_ROWS);
    for (; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
        PRACTICE_RECORD_AT(scene, 2, i)->flags &= ~UI_FLAG_VISIBLE;
        PRACTICE_RECORD_AT(scene, 6, i)->flags &= ~UI_FLAG_VISIBLE;
        PRACTICE_RECORD_AT(scene, 0xE, i)->flags &= ~UI_FLAG_VISIBLE;
        PRACTICE_RECORD_AT(scene, 0xA, i)->flags &= ~UI_FLAG_VISIBLE;
    }
    scene->_18 = PRACTICE_SUB_MENU_STATE_START;
    if (g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_PRE_OPENED] != 0) {
        scene->_18 = PRACTICE_SUB_MENU_STATE_OPEN;
        PRACTICE_RECORD(scene, 0)->frame = 0xF << 16;
    }
    g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_SHOWN] = 1;
    scene->_1A = 0;
    currentDrawingItem->func = practiceMenu_subMenu_update;
}

void practiceMenu_subMenu_update(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    UIRecord* record;
    int i;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU &&
        (g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_PITCHING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BATTING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FIELDING ||
         g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_BASERUNNING || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_FREEPLAY || g_Practice.practiceMenuScreen == PRACTICE_MENU_SCREEN_CHARACTER_SELECT)) {
        if (scene->_18 == PRACTICE_SUB_MENU_STATE_START) {
            scene->_18 = PRACTICE_SUB_MENU_STATE_TITLE_WAIT;
        } else if (scene->_18 == PRACTICE_SUB_MENU_STATE_TITLE_WAIT) {
            int frame = PRACTICE_RECORD(scene, 0)->frame >> 16;

            if (frame >= 0xF) {
                scene->_18 = PRACTICE_SUB_MENU_STATE_OPEN;
            }
        } else if (scene->_18 == PRACTICE_SUB_MENU_STATE_OPEN) {
            scene->_1A += 0x20;
            if (scene->_1A > 0xFF) {
                scene->_1A = 0xFF;
            }
            for (i = 0; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
                if (g_Practice.subMenuCursor == i) {
                    if (g_Practice.practiceState == PRACTICE_STATE_3 || g_Practice.practiceState == PRACTICE_STATE_4) {
                        PRACTICE_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_FORWARD;
                        PRACTICE_RECORD_AT(scene, 6, i)->playMode = UI_PLAY_FORWARD;
                    } else {
                        int frame = PRACTICE_RECORD_AT(scene, 2, i)->frame >> 16;

                        if (frame < 9) {
                            PRACTICE_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_FORWARD;
                        } else {
                            PRACTICE_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_STOP;
                        }
                        PRACTICE_RECORD_AT(scene, 6, i)->frame = 0x10000;
                        PRACTICE_RECORD_AT(scene, 6, i)->playMode = UI_PLAY_STOP;
                    }
                } else {
                    PRACTICE_RECORD_AT(scene, 2, i)->frame = 0;
                    PRACTICE_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_STOP;
                    PRACTICE_RECORD_AT(scene, 6, i)->frame = 0;
                    PRACTICE_RECORD_AT(scene, 6, i)->playMode = UI_PLAY_STOP;
                }
            }
            if (g_Practice.practiceMenuScreen != PRACTICE_MENU_SCREEN_CHARACTER_SELECT && g_Practice.practiceState == PRACTICE_STATE_6) {
                scene->_18 = PRACTICE_SUB_MENU_STATE_CLOSING;
            }
        } else if (scene->_18 == PRACTICE_SUB_MENU_STATE_CLOSING) {
            if (scene->_1A >= 0x20) {
                scene->_1A -= 0x20;
            } else {
                scene->_1A = 0;
            }
            PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
            PRACTICE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        }
        for (i = 0; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
            record = PRACTICE_RECORD_AT(scene, 0xE, i);
            record->rgba = scene->_1A | (record->rgba & ~0xFF);
        }
    } else {
        g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_SHOWN] = 0;
        g_MatchHudState[MATCH_HUD_PRACTICE_SUB_MENU_PRE_OPENED] = 0;
        for (i = 0; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
            if (scene->channels[i] != 0xFFFF) {
                text_freeBlock(scene->channels[i]);
            }
        }
        detachSceneText(scene);
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

void practiceMenu_charSelect_init(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, practiceMenu_charSelect_uiRecords);
    scene->_18 = 0;
    scene->_1A = 0;
    scene->_1C = 0;
    currentDrawingItem->func = practiceMenu_charSelect_update;
}

void practiceMenu_charSelect_update(void) {
    // Kept gotos: a return at each place copies the removal calls.
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int i;

    SATURATING_INCREMENT_U16(scene->_1A);
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_Practice.practiceMenuScreen != PRACTICE_MENU_SCREEN_CHARACTER_SELECT) {
        goto remove;
    }
    if (scene->_1E == 0) {
        scene->_1E = 1;
        scene->_1A = 0;
    } else if (scene->_1E == 1) {
        UIRecord* record = PRACTICE_RECORD(scene, 0);
        int done = 0;

        if ((int)(record->frame >> 16) >= 0xE) {
            record->playMode = UI_PLAY_STOP;
            done |= 0x10;
            PRACTICE_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
        }
        if (done == 0x10) {
            scene->_1E = 2;
        }
    } else if (scene->_1E == 2) {
        int charID = g_Minigame.selectSlots[g_Practice.playerPort].charID;

        PRACTICE_RECORD(scene, 5)->frame = charSelect_handednessIconFrames[g_Minigame.battingHandedness[g_Practice.playerPort]] << 16;
        if (characterStaticIndexes[charID].variantGroup != 0 &&
            g_Minigame.selectSlots[g_Practice.playerPort].confirmedInd == 0 && g_Minigame.selectSlots[g_Practice.playerPort].onBottomControlInd == 0) {
            PRACTICE_RECORD(scene, 7)->flags |= UI_FLAG_VISIBLE;
        } else {
            PRACTICE_RECORD(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
        }
        if (g_Practice.practiceState == PRACTICE_STATE_4) {
            goto remove;
        }
        if (g_Practice.practiceState == PRACTICE_STATE_5) {
            scene->_1E = 3;
            scene->_1A = 0;
        }
    } else if (scene->_1E == 3) {
        if (scene->_1A == 1) {
            PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            PRACTICE_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        }
    }

    if (g_Minigame.selectSlotState[0] >= 0) {
        if (g_Minigame.selectSlots[0].charID != (PRACTICE_RECORD_RAW(scene, 0xD)->frame >> 16)) {
            for (i = 0; i < 2; i++) {
                PRACTICE_RECORD_AT(scene, 8, i)->frame = 0;
            }
        }
        for (i = 0; i < 2; i++) {
            PRACTICE_RECORD_AT(scene, 8, i)->flags |= UI_FLAG_VISIBLE;
            PRACTICE_RECORD_AT(scene, 8, i)->playMode = UI_PLAY_FORWARD;
        }
        PRACTICE_RECORD_RAW(scene, 0xD)->frame = g_Minigame.selectSlots[0].charID << 16;
        PRACTICE_RECORD_RAW(scene, 0xB)->flags |= UI_FLAG_VISIBLE;
        PRACTICE_RECORD_RAW(scene, 0xB)->playMode = UI_PLAY_FORWARD;
        {
            CharStaticIndex* ci = &characterStaticIndexes[g_Minigame.selectSlots[0].charID];

            PRACTICE_RECORD_RAW(scene, 0xC)->frame = characterVariantIconFrames[ci->variantGroup][ci->variantIndex] << 16;
        }
    } else {
        for (i = 0; i < 2; i++) {
            PRACTICE_RECORD_AT(scene, 8, i)->frame = 0;
            PRACTICE_RECORD_AT(scene, 8, i)->flags &= ~UI_FLAG_VISIBLE;
        }
        PRACTICE_RECORD_RAW(scene, 0xD)->frame = NUM_CHOOSABLE_CHARACTERS << 16;
        PRACTICE_RECORD_RAW(scene, 0xB)->frame = 0;
        PRACTICE_RECORD_RAW(scene, 0xB)->flags &= ~UI_FLAG_VISIBLE;
    }
    return;

remove:
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

void practice_insertInstructionScene(void) {
    if (g_Practice.tutorialState == TUTORIAL_STATE_LOADING && g_Practice.practiceState == PRACTICE_STATE_7) {
        insertSceneTask(practiceInstruction_init, 2);
    }
}

void practiceInstruction_init(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, practiceInstruction_uiRecords);
    PRACTICE_RECORD(scene, 8)->flags &= ~UI_FLAG_VISIBLE;
    overrideUIPartTexture(scene, 0xD, 1, 0xE, g_Practice.practiceLevel);
    overrideUIPartTexture(scene, 0xD, 2, 0xE, g_Practice.practiceLevel);
    g_Practice.laukituTextChannelIndex = -1;
    g_Practice.diagramTextChannelIndex = -1;
    scene->_18 = 0;
    scene->_1A = 0;
    scene->_1C = 0;
    scene->_1E = 0;
    scene->_20 = 0;
    currentDrawingItem->func = practiceInstruction_update;
}

void practiceInstruction_update(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    BOOL panelOpen = FALSE;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && !(g_Practice.tutorialState == TUTORIAL_STATE_HANDING_OVER && g_Practice.practiceState == PRACTICE_STATE_3)) {
        if (scene->_1C == 0) {
            scene->_1C++;
            g_Practice.laukituTextChannelIndex = text_initializeNewChannel((UnkText988Arg*)scene, 9, 0, TEXT_BANK_PRACTICE, 0, 0);
            screenTextArray.blocks[g_Practice.laukituTextChannelIndex].justify = 0;
            screenTextArray.blocks[g_Practice.laukituTextChannelIndex].verticalAlign = 1;
            text_startLetterReveal(g_Practice.laukituTextChannelIndex, 2, 0);
            g_Practice.diagramTextChannelIndex = text_initializeNewChannel((UnkText988Arg*)scene, 10, 0, TEXT_BANK_PRACTICE, 0, 0);
            screenTextArray.blocks[g_Practice.diagramTextChannelIndex].justify = 1;
            screenTextArray.blocks[g_Practice.diagramTextChannelIndex].verticalAlign = 1;
        }
        if (g_Practice.instructionComplete_readyToAdvance != 0 || g_Practice.allInstructionsComplete != 0) {
            PRACTICE_RECORD(scene, 7)->flags |= UI_FLAG_VISIBLE;
        } else {
            PRACTICE_RECORD(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
        }
        {
            UIRecord* record = PRACTICE_RECORD(scene, 0);
            int frame = record->frame >> 16;

            if (g_Practice.diagramPanelShown != 0) {
                if (frame <= 0xF) {
                    record->playMode = UI_PLAY_FORWARD;
                } else if (record->animResult == 2) {
                    panelOpen = TRUE;
                }
            } else if (frame > 0xF) {
                record->playMode = UI_PLAY_BACKWARD;
            } else if (frame < 0xF) {
                record->playMode = UI_PLAY_FORWARD;
            } else {
                record->playMode = UI_PLAY_STOP;
            }
        }
        if (g_Practice.diagramElement != 0 && panelOpen) {
            PRACTICE_RECORD(scene, 8)->elementIndex = practiceInstruction_diagramElements[g_Practice.diagramElement];
            PRACTICE_RECORD(scene, 8)->flags |= UI_FLAG_VISIBLE;
            PRACTICE_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
            PRACTICE_RECORD(scene, 5)->playMode = UI_PLAY_FORWARD;
            if (hudRecordFinished(PRACTICE_RECORD(scene, 4))) {
                PRACTICE_RECORD(scene, 10)->rgba = (PRACTICE_RECORD(scene, 10)->rgba & ~0xFF) | 0xFF;
            } else {
                PRACTICE_RECORD(scene, 10)->rgba &= ~0xFF;
            }
        } else {
            PRACTICE_RECORD(scene, 8)->flags &= ~UI_FLAG_VISIBLE;
            PRACTICE_RECORD(scene, 4)->playMode = UI_PLAY_BACKWARD;
            PRACTICE_RECORD(scene, 5)->playMode = UI_PLAY_BACKWARD;
            PRACTICE_RECORD(scene, 10)->rgba &= ~0xFF;
        }
        PRACTICE_RECORD(scene, 6)->frame = g_Practice.diagramFrame << 16;
        if (g_Practice.lakituTextIndex >= 0) {
            g_Practice.lakituTextIndex_stored = g_Practice.lakituTextIndex;
            g_Practice.lakituTextIndex = -1;
            text_setPtrToWhereCharsAreStored(g_Practice.laukituTextChannelIndex, TEXT_BANK_PRACTICE, g_Practice.lakituTextIndex_stored);
        }
        if (g_Practice.diagramTitleTextIndex >= 0) {
            g_Practice.diagramTitleTextIndex_stored = g_Practice.diagramTitleTextIndex;
            g_Practice.diagramTitleTextIndex = -1;
            text_setPtrToWhereCharsAreStored(g_Practice.diagramTextChannelIndex, TEXT_BANK_PRACTICE, g_Practice.diagramTitleTextIndex_stored);
        }
        g_Practice.currentMessageDoneTyping = screenTextArray.blocks[g_Practice.laukituTextChannelIndex].doneTyping;
    } else {
        g_Practice.currentMessageDoneTyping = 1;
        if (g_Practice.laukituTextChannelIndex >= 0) {
            text_freeBlock(g_Practice.laukituTextChannelIndex);
        }
        if (g_Practice.diagramTextChannelIndex >= 0) {
            text_freeBlock(g_Practice.diagramTextChannelIndex);
        }
        if (g_Practice.laukituTextChannelIndex >= 0 || g_Practice.diagramTextChannelIndex >= 0) {
            detachSceneText(scene);
        }
        menuNumber.removeNow = 1;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

void practice_insertGoalHudScenes(void) {
    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_PITCHING || g_Practice.selectedPracticeType == PRACTICE_TYPE_BATTING || g_Practice.selectedPracticeType == PRACTICE_TYPE_FIELDING) {
        if (g_Practice.tutorialState == TUTORIAL_STATE_PLAYER_CONTROL && g_Practice.completionMenuActive == 0) {
            if (g_MatchHudState[MATCH_HUD_PRACTICE_GOAL_SHOWN] == 0) {
                insertSceneTask(practiceGoalHud_init, 2);
                g_MatchHudState[MATCH_HUD_PRACTICE_GOAL_SHOWN] = 1;
            }
            if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FIELDING && g_Ball.totalFramesAtPlay == 1) {
                insertSceneTask(drawDiamondMiniMap_init, 2);
            }
            if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FIELDING) {
                if (g_Practice.frames_sincePracticeCompleted == 0x3C) {
                    insertSceneTask(practiceCompleteBanner_init, 2);
                }
            } else if (g_Practice.frames_sincePracticeCompleted == 1) {
                insertSceneTask(practiceCompleteBanner_init, 2);
            }
        }
    } else if (g_Practice.selectedPracticeType == PRACTICE_TYPE_BASERUNNING) {
        if (g_Practice.tutorialState == TUTORIAL_STATE_PLAYER_CONTROL && g_Practice.completionMenuActive == 0) {
            if (g_MatchHudState[MATCH_HUD_MINI_MAP_SHOWN] == 0) {
                insertSceneTask(practiceGoalHud_init, 2);
                insertSceneTask(drawDiamondMiniMap_init, 2);
            }
            if (g_Practice.frames_sincePracticeCompleted == 1) {
                insertSceneTask(practiceCompleteBanner_init, 2);
            }
        }
    }
}

void practiceGoalHud_init(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, practiceGoalHud_uiRecords);
    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FIELDING || g_Practice.selectedPracticeType == PRACTICE_TYPE_BASERUNNING) {
        PRACTICE_RECORD(scene, 0)->elementIndex = 0x3B;
    }
    scene->_1A = g_Practice.goalProgress;
    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_BASERUNNING) {
        PRACTICE_RECORD(scene, 1)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        practiceGoalHud_updateCounter(scene);
    }
    for (i = 0; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
        s16 value = practiceGoalHud_entries[g_Practice.selectedPracticeType][g_Practice.practiceLevel][i][0];

        if (value == 0) {
            PRACTICE_RECORD_AT(scene, 2, i)->flags &= ~UI_FLAG_VISIBLE;
        } else {
            PRACTICE_RECORD_AT(scene, 0xE, i)->frame = value << 16;
        }
    }
    scene->_18 = 0;
    currentDrawingItem->func = practiceGoalHud_update;
}

void practiceGoalHud_update(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int i;
    BOOL freed;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && (g_Practice.completionMenuActive == 0 || pauseControl.state != PRACTICE_COMPLETION_STATE_OPEN) &&
        (g_Practice.pauseMenuActive == 0 || (pauseControl.state != PRACTICE_PAUSE_STATE_PRACTICE_MENU && pauseControl.state != PRACTICE_PAUSE_STATE_NEXT_LEVEL))) {
        if (scene->_18 == 0) {
            for (i = 0; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
                s16* entry = practiceGoalHud_entries[g_Practice.selectedPracticeType][g_Practice.practiceLevel][i];

                if (entry[0] != 0) {
                    scene->channels[i] = text_initializeNewChannel((UnkText988Arg*)scene, 0x12 + i, 0, TEXT_BANK_PRACTICE, entry[1], 0);
                    screenTextArray.blocks[scene->channels[i]].justify = 1;
                    screenTextArray.blocks[scene->channels[i]].verticalAlign = 1;
                }
            }
            scene->_18++;
        }
        practiceGoalHud_updateCounter(scene);
    } else {
        freed = FALSE;
        for (i = 0; i < PRACTICE_SCENE_TEXT_ROWS; i++) {
            if (practiceGoalHud_entries[g_Practice.selectedPracticeType][g_Practice.practiceLevel][i][0] > 0) {
                text_freeBlock(scene->channels[i]);
                freed = TRUE;
            }
        }
        if (freed) {
            detachSceneText(scene);
        }
        g_MatchHudState[MATCH_HUD_PRACTICE_GOAL_SHOWN] = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

void practiceGoalHud_updateCounter(PracticeScene* scene) {
    int count = guidedPracticeThresholds[g_Practice.selectedPracticeType][g_Practice.practiceLevel];

    overrideUIPartTexture(scene, 1, 3, 0x32, count);
    overrideUIPartTexture(scene, 1, 4, 0x32, count);
    count = g_Practice.goalProgress;
    overrideUIPartTexture(scene, 1, 1, 0x32, count);
    overrideUIPartTexture(scene, 1, 2, 0x32, count);
    if (count != scene->_1A) {
        UIRecord* record = PRACTICE_RECORD(scene, 1);

        if ((record->frame >> 16) <= 9) {
            record->frame = 0xA << 16;
            PRACTICE_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
        }
        record = PRACTICE_RECORD(scene, 1);
        if ((record->frame >> 16) >= 0x13) {
            record->frame = 9 << 16;
            PRACTICE_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
            scene->_1A = count;
        }
    }
}

void practiceCompleteBanner_init(void) {
    addGraphicsElementToScene(currentDrawingItem, practiceCompleteBanner_uiRecords);
    if (audioFileDescriptors.enableMusic == TRUE) {
        playSoundEffect(0x1AD);
    }
    currentDrawingItem->func = practiceCompleteBanner_update;
}

void practiceCompleteBanner_update(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;
    int limit;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0) {
        limit = 0x96;
        if (g_Practice.selectedPracticeType == PRACTICE_TYPE_PITCHING) {
            limit = 0x5A;
        }
        if (g_Practice.frames_sincePracticeCompleted < limit - 0x14) {
            UIRecord* record = PRACTICE_RECORD(scene, 0);

            if ((record->frame >> 16) >= 0x21) {
                record->playMode = UI_PLAY_STOP;
            }
        } else {
            PRACTICE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        }
        if (g_Practice.completionMenuActive == 0 || pauseControl.state != PRACTICE_COMPLETION_STATE_OPEN) {
            return;
        }
    }
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

void practiceGuidedMessage_init(void) {
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, practiceGuidedMessage_uiRecords);
    scene->_1C = PRACTICE_GUIDED_MESSAGE_STATE_REVEAL;
    scene->_1E = 0;
    currentDrawingItem->func = practiceGuidedMessage_update;
}

void practiceGuidedMessage_update(void) {
    // Kept gotos: a return at each place copies the removal calls.
    PracticeScene* scene = (PracticeScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (scene->_1C == PRACTICE_GUIDED_MESSAGE_STATE_REVEAL) {
        scene->_1E = text_initializeNewChannel((UnkText988Arg*)scene, 4, 0, TEXT_BANK_PRACTICE, 0, 0);
        screenTextArray.blocks[scene->_1E].justify = 0;
        screenTextArray.blocks[scene->_1E].verticalAlign = 1;
        text_startLetterReveal(scene->_1E, 2, 0);
        scene->_1C++;
    } else if (scene->_1C == PRACTICE_GUIDED_MESSAGE_STATE_SHOWN) {
        UIRecord* record = PRACTICE_RECORD(scene, 0);

        if ((record->frame >> 16) >= 0xF) {
            record->playMode = UI_PLAY_STOP;
        }
        if (g_Practice.guidedMessageActive == 0) {
            if (g_Practice.completionMenuActive != 0) {
                goto remove;
            }
            PRACTICE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            PRACTICE_RECORD(scene, 2)->playMode = UI_PLAY_BACKWARD;
            PRACTICE_RECORD(scene, 2)->frame = 9 << 16;
            scene->_1C++;
        }
    } else if (scene->_1C == PRACTICE_GUIDED_MESSAGE_STATE_HIDING) {
        if ((PRACTICE_RECORD(scene, 1)->frame >> 16) == 0) {
            goto remove;
        }
    }

    if (g_Practice.completionMenuActive != 0) {
        PRACTICE_RECORD(scene, 3)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        PRACTICE_RECORD(scene, 3)->flags |= UI_FLAG_VISIBLE;
    }
    if (g_Practice.frames_onGuidedMessage == 1) {
        text_setPtrToWhereCharsAreStored(scene->_1E, TEXT_BANK_PRACTICE, practiceGuidedMessage_textIds[g_Practice.guidedMessageSet][g_Practice.guidedMessageVariant][g_Practice.guidedMessageIndex]);
    }
    g_Practice.currentMessageDoneTyping = screenTextArray.blocks[scene->_1E].doneTyping;
    return;

remove:
    text_freeBlock(scene->_1E);
    detachSceneText(scene);
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

