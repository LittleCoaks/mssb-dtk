#include "game/match_setup/game_rel_entry.h"
#include "Dolphin/stl.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA_FN getRepHeaderData_gameRelEntry
#include "header_rep_data.h"
#include "main/file/dvdsys.h"
#include "main/file/dvd_cancel.h"
#include "main/system/scene_task_list.h"
#include "main/graphics/shadow_map.h"
#include "game/animation/scene_effects.h"
#include "game/match_setup/match_main.h"
#include "game/match_setup/match_loading.h"
#include "static/UnknownHomes_Static.h"
#include "main/file/assets.h"

extern s8 lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM][4];

MatchFileDescriptor rosterFileDescriptorGame = {ASSET_DATA_CHARACTER_STATS_AND_LINEUPS};

char lbl_3_data_10[12][22] = {
    "Yokohama Stadium    ",
    "Tokyo Dome          ",
    "Nagoya Dome         ",
    "Kousien Stadium     ",
    "Hirosima Stadium    ",
    "Jingu Stadium       ",
    "Green Stadium Kobe  ",
    "Osaka Dome          ",
    "Seibu Dome          ",
    "Fukuoka Dome        ",
    "Chiba Marine Stadium",
    "Sapporo Dome        ",
};

u32 lbl_3_data_118[0x2E] = {
    0x00001040, 0x00000000, 0x00000000, 0x00001880,
    0x00001C40, 0x000065A0, 0x00006B20, 0x00002E40,
    0x00000000, 0x00000FA0, 0x00000000, 0x00000000,
    0x00000000, 0x00000940, 0x00001000, 0x00000560,
    0x00000BE0, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};

static struct {
    u8 state;
    u8 step;
    E(u8, P2_CPU_CODE) cursor;
    u8 mode;
    u8 _04[4];
} g_debugStadiumPicker;
static void* lbl_3_bss_4[3];
static u32 lbl_3_bss_0;

void _prolog(void) {
    insertSceneTask(transferSomeValuesOnMatchLoad, 1);
    sceneFx_queueClearPaused();
    rebalanceUIPassSizes(lbl_3_data_118, &lbl_3_data_118[ARRAY_COUNT(lbl_3_data_118) / 2]);
    fn_800B0D28(&lbl_3_data_118[ARRAY_COUNT(lbl_3_data_118) / 2]);
    resetEffectState();
}

void _epilog(void) {
    g_d_GameSettings._55 = 0;
    maybeUpdateFunctionPointer(NULL);
    sceneFx_clearAnimEventHooks();
}

void debugStadiumPicker(void) {
    if (g_debugStadiumPicker.mode == 0) {
        E(u16, INPUT_BUTTON) buttons = ((u16*)&g_PadInput)[2];

        if ((buttons & INPUT_BUTTON_UP) && g_debugStadiumPicker.step != 0) {
            g_debugStadiumPicker.step--;
        }
        if ((buttons & INPUT_BUTTON_DOWN) && g_debugStadiumPicker.step < 1) {
            g_debugStadiumPicker.step++;
        }
        if (buttons & INPUT_BUTTON_A) {
            g_debugStadiumPicker.mode = 1;
        }
        return;
    }
    if (g_debugStadiumPicker.mode == 1 && g_debugStadiumPicker.step == 0) {
        E(u16, INPUT_BUTTON) buttons = ((u16*)&g_PadInput)[2];

        if ((buttons & INPUT_BUTTON_UP) && g_debugStadiumPicker.cursor != P2_CPU_CODE_1_PLAYER_GAME) {
            g_debugStadiumPicker.cursor--;
        }
        if ((buttons & INPUT_BUTTON_DOWN) && g_debugStadiumPicker.cursor < P2_CPU_CODE_CPU_VS_1_PLAYER) {
            g_debugStadiumPicker.cursor++;
        }
        if (buttons & INPUT_BUTTON_A) {
            g_debugStadiumPicker.mode = 3;
        }
        if (buttons & INPUT_BUTTON_B) {
            g_debugStadiumPicker.mode = 0;
        }
        return;
    }
    if (g_debugStadiumPicker.mode == 1 && g_debugStadiumPicker.step == 1) {
        g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
        currentDrawingItem->func = maybeProcessTeamData;
        return;
    }
    if (g_debugStadiumPicker.mode == 2) {
        return;
    }
    if (g_debugStadiumPicker.mode == 3) {
        E(u16, INPUT_BUTTON) buttons = ((u16*)&g_PadInput)[2];

        if ((buttons & INPUT_BUTTON_LEFT) && g_d_GameSettings.StadiumID != STADIUM_ID_MARIO_STADIUM) {
            g_d_GameSettings.StadiumID--;
        }
        if ((buttons & INPUT_BUTTON_RIGHT) && g_d_GameSettings.StadiumID < 10) {
            g_d_GameSettings.StadiumID++;
        }
        if (buttons & INPUT_BUTTON_A) {
            g_debugStadiumPicker.mode = 4;
        }
        if (buttons & INPUT_BUTTON_B) {
            g_debugStadiumPicker.mode = 1;
        }
        return;
    }
    if (g_debugStadiumPicker.mode == 4) {
        g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
        g_d_GameSettings.p2_CPU_match_code = g_debugStadiumPicker.cursor;
        currentDrawingItem->func = maybeProcessTeamData;
    }
}

void maybeProcessTeamData(void) {
    u8* lineup;
    int i;
    int slot;
    int team;
    int teams[TEAMS_PER_GAME];

    teams[0] = g_d_GameSettings.maybeHomeAway[0];
    teams[1] = g_d_GameSettings.maybeHomeAway[1];

    switch (g_debugStadiumPicker.state) {
    case 0:
        lbl_3_bss_4[0] = ARAMTransfer(&rosterFileDescriptorGame, 0, 1, 0);
        g_debugStadiumPicker.state++;
        break;
    case 1:
        if (g_DiskLoader.loadStatus.bytes[1] == TRUE) {
            g_debugStadiumPicker.state++;
        }
        break;
    case 2:
        memcpy(&inMemRoster[0], (u8*)lbl_3_bss_4[0] + teams[0] * sizeof(inMemRoster[0]), sizeof(inMemRoster[0]));
        memcpy(&inMemRoster[1], (u8*)lbl_3_bss_4[0] + teams[1] * sizeof(inMemRoster[0]), sizeof(inMemRoster[0]));
        g_debugStadiumPicker.state++;
        break;
    case 3:
        for (team = 0; team < TEAMS_PER_GAME; team++) {
            lineup = (u8*)lbl_3_bss_4[0] + teams[team] * 0x48 + 0x4380;
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                lineUpInfoStruct[team][i][0] = i;
                lineUpInfoStruct[team][i][1] = 0xA;
                lineUpInfoStruct[team][i][2] = 0xA;
                lineUpInfoStruct[team][i][3] = FALSE;
                for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
                    if (lineup[slot] == i) {
                        break;
                    }
                }
                if (slot < PLAYERS_PER_TEAM) {
                    lineUpInfoStruct[team][i][1] = slot;
                    lineUpInfoStruct[team][i][2] = lineup[slot + PLAYERS_PER_TEAM];
                    lineUpInfoStruct[team][i][3] = TRUE;
                }
            }
        }
        g_debugStadiumPicker.state++;
        break;
    }
}
