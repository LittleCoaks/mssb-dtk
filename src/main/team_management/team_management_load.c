#include "main/team_management/team_management_load.h"
#include "main/ui/spani_default.h"
#include "main/ui/ui_records.h"
#include "main/system/scene_task_list.h"
#include "main/team_management/team_management_screens.h"
#include "game/math/vec_math.h"
#include "main/frontend/game_settings_types.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "main/team_management/team_state.h"
#include "game/challenge/challenge_state.h"
#include "main/text/text.h"
#include "main/team_management/team_management.h"


// The scene's records are graphicsRelatedArray[firstHandle + k].
// Record `n` of a block of records starting at `base`.
#define RECORD_AT(base, n) ((UIRecord*)graphicsRelatedArray[(base) + ((MenuScene*)scene)->firstHandle + (n)].object)

static inline s32 playerNumberFrame(s8 port) {
    BOOL vsCpu = g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0;

    if (vsCpu) {
        s8 number = Static_Stats_Tables.playerNumberByPort[port];
        return (number == -1) ? (port != 0) + 4 : number + 4;
    }
    return Static_Stats_Tables.playerNumberByPort[port];
}

static inline u8 isStarred(s32 team, s32 i) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        return g_Challenge.charIsSuperstar[inMemRoster[team][i].stats.CharID];
    }
    return Static_Stats_Tables.charIsStarred[team][i];
}

static inline u8 isSecondTeamPanel(s8 team) {
    if (g_d_GameSettings.home_AwaySetting != 0) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE &&
            (int)g_Challenge.opponentCaptainCharID == CHAR_ID_BOWSERJR) {
            if (team != 0) {
                return TRUE;
            }
            return FALSE;
        }
        // Dead repeat of the test above: the game evaluates this compare twice.
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE &&
            (int)g_Challenge.opponentCaptainCharID == CHAR_ID_BOWSERJR) {
            if (team != 0) {
                return TRUE;
            }
            return TRUE;
        }
        if (team == 0) {
            return TRUE;
        }
        return FALSE;
    }
    if (team != 0) {
        return TRUE;
    }
    return FALSE;
}

// Challenge mode counterpart of teamManagementGraphics_fieldingAlignmentInfo:
// only the player's own team (0) is shown.
static inline void challengeFieldingAlignmentInfo(DrawingSceneStruct* scene) {
    s32 i;

    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        s8 lineupSlot = lineUpInfoStruct[0][i].fieldingPosition;

        overrideUIPartTexture(scene, 0x10A + lineupSlot, 1, DEMO_VALUE(0x82, 0x83), inMemRoster[0][i].stats.CharID);
        RECORD_AT(0xE6, i)->flags &= ~UI_FLAG_VISIBLE;

        if (isStarred(0, i)) {
            RECORD_AT(0x140, lineupSlot)->playMode = UI_PLAY_FORWARD;
            RECORD_AT(0x152, lineupSlot)->flags |= UI_FLAG_VISIBLE;
            RECORD_AT(0x152, lineupSlot)->frame = 0;
            RECORD_AT(0x152, lineupSlot)->playMode = UI_PLAY_FORWARD;
        } else {
            RECORD_AT(0x152, lineupSlot)->flags &= ~UI_FLAG_VISIBLE;
        }

        RECORD_AT(0x12E, i)->flags &= ~UI_FLAG_VISIBLE;
        RECORD_AT(0xF8, i)->elementIndex = Static_Stats_Tables.playerNumberByPort[0] + 0x1E;
    }
}

void teamManagementGraphics_initialLoad(void) {
    DrawingSceneStruct* scene = currentDrawingItem;
    s8 playerWho;
    s32 i;
    s32 frame;

    g_TeamManagement.removeSceneRequested = FALSE;
    playerWho = g_TeamManagement.playerWhoPaused;

    if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME) {
        addGraphicsElementToScene(scene, teamManagementUIRecords);
        frame = Static_Stats_Tables.playerNumberByPort[0];
        UI_RECORD((MenuScene*)scene, 16)->frame = UI_FRAME(frame);

        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            frame = (s8)(Static_Stats_Tables.playerNumberByPort[0] == 0) + 4;
            UI_RECORD((MenuScene*)scene, 17)->frame = UI_FRAME(frame);
        } else {
            frame = playerNumberFrame(1);
            UI_RECORD((MenuScene*)scene, 17)->frame = UI_FRAME(frame);
        }

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                RECORD_AT(0x164, i)->flags &= ~UI_FLAG_VISIBLE;
            }
            UI_RECORD((MenuScene*)scene, TEAM_RECORD(0x1D2))->flags &= ~UI_FLAG_VISIBLE;
            teamManagementGraphics_battingOrderInfo((MenuScene*)scene);
            teamManagementGraphics_fieldingAlignmentInfo((MenuScene*)scene);
        } else {
            UI_RECORD((MenuScene*)scene, TEAM_RECORD(0x1D2))->flags &= ~UI_FLAG_VISIBLE;
            teamManagementGraphics_challengeInfo((MenuScene*)scene);

            challengeFieldingAlignmentInfo(scene);
        }

        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            UI_RECORD((MenuScene*)scene, 23)->flags &= ~UI_FLAG_VISIBLE;
        }
    } else {
        addGraphicsElementToScene(scene, teamManagementInGameUIRecords);

        if (isSecondTeamPanel(playerWho)) {
            UI_RECORD((MenuScene*)scene, 6)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD((MenuScene*)scene, 9)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD((MenuScene*)scene, 7)->frame = UI_FRAME(Static_Stats_Tables.teamName[playerWho] % 4);
            UI_RECORD((MenuScene*)scene, 10)->frame = UI_FRAME(Static_Stats_Tables.teamName[playerWho] % 4);
        } else {
            UI_RECORD((MenuScene*)scene, 7)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD((MenuScene*)scene, 10)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD((MenuScene*)scene, 6)->frame = UI_FRAME(Static_Stats_Tables.teamName[playerWho] % 4);
            UI_RECORD((MenuScene*)scene, 9)->frame = UI_FRAME(Static_Stats_Tables.teamName[playerWho] % 4);
        }

        UI_RECORD((MenuScene*)scene, 12)->frame = UI_FRAME(playerNumberFrame(playerWho));
        UI_RECORD((MenuScene*)scene, 2)->frame = UI_FRAME(20);
        UI_RECORD((MenuScene*)scene, 2)->playMode = UI_PLAY_STOP;
        UI_RECORD((MenuScene*)scene, 4)->frame = UI_FRAME(20);
        UI_RECORD((MenuScene*)scene, 5)->frame = UI_FRAME(24);
        UI_RECORD((MenuScene*)scene, 4)->playMode = UI_PLAY_STOP;
        UI_RECORD((MenuScene*)scene, 5)->playMode = UI_PLAY_STOP;
        UI_RECORD((MenuScene*)scene, 8)->frame = UI_FRAME(10);
        UI_RECORD((MenuScene*)scene, 8)->playMode = UI_PLAY_STOP;

        if (g_TeamManagement.teamMenuType[playerWho] == TEAM_MENU_TYPE_BATTER_SWAP) {
            UI_RECORD((MenuScene*)scene, 80)->elementIndex = DEMO_VALUE(0x27, 0x28);
            UI_RECORD((MenuScene*)scene, 1)->elementIndex = DEMO_VALUE(0x46, 0x47);
            UI_RECORD((MenuScene*)scene, 1)->frame = UI_FRAME(20);
            UI_RECORD((MenuScene*)scene, 1)->playMode = UI_PLAY_STOP;
        }

        teamManagementGraphics_battingOrderScreen((MenuScene*)scene);
        teamManagementGraphics_fieldingAlignmentScreen((MenuScene*)scene);
    }

    currentDrawingItem->func = teamManagementGraphics_steadyState;
}
