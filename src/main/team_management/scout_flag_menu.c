#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "main/team_management/scout_flag_menu.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "game/challenge/challenge_state.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x800363d8.h"
#include "main/ui/File_0x80034cec.h"
#include "main/team_management/orderchange.h"
#include "musyx/musyx.h"

extern struct {
    /* 0x0000 */ u8 _0000[0xCF7D];
    /* 0xCF7D */ E(u8, SCOUT_FLAG_MENU_STATE) scoutFlagMenuState;
    /* 0xCF7E */ E(u8, BOOL) scoutFlagMenuStepStarted;
    /* 0xCF7F */ E(u8, BOOL) scoutFlagMenuRemoveRequested;
    /* 0xCF80 */ s8 scoutFlagsRequired[PLAYERS_PER_TEAM];
    /* 0xCF89 */ s8 scoutFlagsAchieved[PLAYERS_PER_TEAM];
} g_TeamManagement;

static inline UIRecord* scoutRecord(MenuScene* scene, s32 slot) {
    return (UIRecord*)graphicsRelatedArray[scene->firstHandle + slot].object;
}

static inline UIRecord* scoutGridRecord(MenuScene* scene, s32 col, s32 row, s32 slot) {
    return (UIRecord*)graphicsRelatedArray[scene->firstHandle + slot + col + row].object;
}

static inline UIRecord* scoutPlayerRecord(MenuScene* scene, s32 offset, s32 slot) {
    return (UIRecord*)graphicsRelatedArray[scene->firstHandle + slot + offset].object;
}

static inline void showScoutCaptain(MenuScene* scene, s32 slot) {
    scoutRecord(scene, slot)->flags |= UI_FLAG_VISIBLE;
    scoutRecord(scene, slot)->frame = (Static_Stats_Tables.teamName[1] % 4) << 16;
}

static inline void scoutFlagMenuOpen(MenuScene* scene) {
    s32 player;
    s32 done;

    if (!g_TeamManagement.scoutFlagMenuStepStarted) {
        scoutRecord(scene, 0)->playMode = UI_PLAY_FORWARD;
        scoutRecord(scene, 1)->playMode = UI_PLAY_FORWARD;
        for (player = 0; player < PLAYERS_PER_TEAM; player++) {
            scoutPlayerRecord(scene, player, 0x17)->playMode = UI_PLAY_FORWARD;
        }
        g_TeamManagement.scoutFlagMenuStepStarted = TRUE;
    }
    if (g_TeamManagement.scoutFlagMenuStepStarted) {
        done = 0;
        done += checkUIRecordReachedFrame(scene, 0, 10) != FALSE;
        if (done == 1) {
            g_TeamManagement.scoutFlagMenuStepStarted = FALSE;
            g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_SHOW_FLAGS;
        }
    }
}

static inline void scoutFlagMenuShowFlags(MenuScene* scene) {
    s32 player;
    s32 column;
    BOOL playedFlag;

    playedFlag = FALSE;
    if (!g_TeamManagement.scoutFlagMenuStepStarted) {
        for (player = 0; player < PLAYERS_PER_TEAM; player++) {
            for (column = 0; column < g_TeamManagement.scoutFlagsAchieved[player]; column++) {
                playedFlag = TRUE;
                scoutGridRecord(scene, column, player * 5, 32)->playMode = UI_PLAY_FORWARD;
            }
        }
        if ((u8)playedFlag != 0) {
            sndFXStartEx(0x1B1, 0x7F, 0x3F, SND_STUDIO_DEFAULT);
        }
        g_TeamManagement.scoutFlagMenuStepStarted = TRUE;
    }
    if (g_TeamManagement.scoutFlagMenuStepStarted) {
        g_TeamManagement.scoutFlagMenuStepStarted = FALSE;
        g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_IDLE;
    }
}

static inline void scoutFlagMenuClose(MenuScene* scene) {
    s32 done;

    if (!g_TeamManagement.scoutFlagMenuStepStarted) {
        scoutRecord(scene, 0)->playMode = UI_PLAY_BACKWARD;
        g_TeamManagement.scoutFlagMenuStepStarted = TRUE;
    }
    if (g_TeamManagement.scoutFlagMenuStepStarted) {
        done = 0;
        done += stopUIRecordAtFrame(scene, 0, 0) != FALSE;
        if (done == 1) {
            g_TeamManagement.scoutFlagMenuRemoveRequested = TRUE;
            g_TeamManagement.scoutFlagMenuStepStarted = FALSE;
            g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_IDLE;
        }
    }
}

void scoutFlagMenu_update(void) {
    MenuScene* scene = (MenuScene*)currentDrawingItem;

    switch (g_TeamManagement.scoutFlagMenuState) {
    case SCOUT_FLAG_MENU_STATE_OPEN:
        scoutFlagMenuOpen(scene);
        break;
    case SCOUT_FLAG_MENU_STATE_SHOW_FLAGS:
        scoutFlagMenuShowFlags(scene);
        break;
    case SCOUT_FLAG_MENU_STATE_CLOSE:
        scoutFlagMenuClose(scene);
        break;
    }

    if (g_TeamManagement.scoutFlagMenuRemoveRequested) {
        g_TeamManagement.scoutFlagMenuRemoveRequested = FALSE;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

void scoutFlagMenu(void) {
    MenuScene* scene;
    s32 i;
    s32 j;

    addGraphicsElementToScene((DrawingSceneStruct*)(scene = (MenuScene*)currentDrawingItem), scoutFlagMenuUIRecords);
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        g_TeamManagement.scoutFlagsRequired[i] =
            g_Challenge.characters[inMemRoster[1][i].stats.CharID].scoutFlagPointer->flagsRequired[g_Challenge.difficulty][g_Challenge.captain];
        g_TeamManagement.scoutFlagsAchieved[i] =
            g_Challenge.characters[inMemRoster[1][i].stats.CharID].scoutFlagsAchieved;

        for (j = 0; j < 5; j++) {
            if (j < g_TeamManagement.scoutFlagsRequired[i] &&
                g_TeamManagement.scoutFlagsRequired[i] - g_TeamManagement.scoutFlagsAchieved[i] > j) {
                scoutGridRecord(scene, j, i * 5, 32)->frame = 0;
            } else if (j >= g_TeamManagement.scoutFlagsRequired[i]) {
                scoutGridRecord(scene, j, i * 5, 32)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
        scoutPlayerRecord(scene, i, 5)->frame = i << 16;
        load_Icon(scene, i + 0xE, 1, 0x83, inMemRoster[1][i].stats.CharID);
    }

    scoutRecord(scene, 4)->frame = 5 << 16;
    if ((s32)g_Challenge.opponentCaptainCharID == CHAR_ID_BOWSERJR) {
        if (g_d_GameSettings.home_AwaySetting ^ 1) {
            showScoutCaptain(scene, 2);
        } else {
            showScoutCaptain(scene, 3);
        }
    } else if (g_d_GameSettings.home_AwaySetting) {
        showScoutCaptain(scene, 2);
    } else {
        showScoutCaptain(scene, 3);
    }
    currentDrawingItem->func = scoutFlagMenu_update;
}
