#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "main/team_management/team_management_load.h"
#include "main/ui/File_0x800363d8.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/scene_task_list.h"
#include "main/team_management/team_management_screens.h"
#include "game/UnknownHomes_Game.h"
#include "game/challenge/challenge_state.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"

// Only the team-management state this unit touches; see
// TEAM_MANAGEMENT_LOCAL_VIEW for why the full-size type is not used.
extern struct {
    /* 0x0000 */ u8 _0000[0xCF3B];
    /* 0xCF3B */ u8 playerWhoPaused;
    /* 0xCF3C */ u8 _CF3C[0xCF45 - 0xCF3C];
    /* 0xCF45 */ E(u8, BOOL) removeSceneRequested;
    /* 0xCF46 */ u8 _CF46[0xCFA2 - 0xCF46];
    /* 0xCFA2 */ E(u8, TEAM_MENU_TYPE) teamMenuType[4];
} g_TeamManagement;

extern s8 lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM][4];
extern UIRecordDescriptor teamManagementUIRecords[];
extern UIRecordDescriptor teamManagementInGameUIRecords[];

// The scene's records are graphicsRelatedArray[firstHandle + k].
#define RECORD(k) ((UIRecord*)graphicsRelatedArray[((MenuScene*)scene)->firstHandle + (k)].object)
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
        s8 lineupSlot = lineUpInfoStruct[0][i][2];

        load_Icon(scene, 0x10A + lineupSlot, 1, 0x83, inMemRoster[0][i].stats.CharID);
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

    if (g_d_GameSettings._06 != 2) {
        addGraphicsElementToScene(scene, teamManagementUIRecords);
        frame = Static_Stats_Tables.playerNumberByPort[0];
        RECORD(16)->frame = frame << 16;

        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            frame = (s8)(Static_Stats_Tables.playerNumberByPort[0] == 0) + 4;
            RECORD(17)->frame = frame << 16;
        } else {
            frame = playerNumberFrame(1);
            RECORD(17)->frame = frame << 16;
        }

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                RECORD_AT(0x164, i)->flags &= ~UI_FLAG_VISIBLE;
            }
            RECORD(0x1D2)->flags &= ~UI_FLAG_VISIBLE;
            teamManagementGraphics_battingOrderInfo((MenuScene*)scene);
            teamManagementGraphics_fieldingAlignmentInfo((MenuScene*)scene);
        } else {
            RECORD(0x1D2)->flags &= ~UI_FLAG_VISIBLE;
            challengeTeamManagementRelated((MenuScene*)scene);

            challengeFieldingAlignmentInfo(scene);
        }

        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            RECORD(23)->flags &= ~UI_FLAG_VISIBLE;
        }
    } else {
        addGraphicsElementToScene(scene, teamManagementInGameUIRecords);

        if (isSecondTeamPanel(playerWho)) {
            RECORD(6)->flags &= ~UI_FLAG_VISIBLE;
            RECORD(9)->flags &= ~UI_FLAG_VISIBLE;
            RECORD(7)->frame = (Static_Stats_Tables.teamName[playerWho] % 4) << 16;
            RECORD(10)->frame = (Static_Stats_Tables.teamName[playerWho] % 4) << 16;
        } else {
            RECORD(7)->flags &= ~UI_FLAG_VISIBLE;
            RECORD(10)->flags &= ~UI_FLAG_VISIBLE;
            RECORD(6)->frame = (Static_Stats_Tables.teamName[playerWho] % 4) << 16;
            RECORD(9)->frame = (Static_Stats_Tables.teamName[playerWho] % 4) << 16;
        }

        RECORD(12)->frame = playerNumberFrame(playerWho) << 16;
        RECORD(2)->frame = 20 << 16;
        RECORD(2)->playMode = UI_PLAY_STOP;
        RECORD(4)->frame = 20 << 16;
        RECORD(5)->frame = 24 << 16;
        RECORD(4)->playMode = UI_PLAY_STOP;
        RECORD(5)->playMode = UI_PLAY_STOP;
        RECORD(8)->frame = 10 << 16;
        RECORD(8)->playMode = UI_PLAY_STOP;

        if (g_TeamManagement.teamMenuType[playerWho] == TEAM_MENU_TYPE_BATTER_SWAP) {
            RECORD(80)->elementIndex = 0x28;
            RECORD(1)->elementIndex = 0x47;
            RECORD(1)->frame = 20 << 16;
            RECORD(1)->playMode = UI_PLAY_STOP;
        }

        teamManagementGraphics_battingOrderScreen((MenuScene*)scene);
        teamManagementGraphics_fieldingAlignmentScreen((MenuScene*)scene);
    }

    currentDrawingItem->func = teamManagementGraphics_steadyState;
}
