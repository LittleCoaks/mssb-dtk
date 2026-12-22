#define SQRT2_LINKAGE static
#include "game/match_setup/match_transitions.h"
#include "game/challenge/star_mission_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "HugeAnimStruct.h"

extern u8 animRelated[0x124];
extern u8 constantList[0x1C];
extern BOOL practice_loadAllGraphics(int team);
extern void releaseFielderObjects(void);
extern void releaseRunnerObjects(void);
extern void releaseAnimObject(int arg0);
extern void setShadowDrawFlags(int arg0);
extern void* getAnimObjectActor(void* obj);
extern int loadSingleCharacter(int a, int b, int c, int d);
extern int loadRunnerActor(int team, int idx, int slot);

// .text:0x0006BD6C size:0x138
BOOL championshipScreenGraphics(void) {
    int slot;
    int team;

    if (animRelated[0x9B] == 0) {
        releaseFielderObjects();
        hugeAnimStruct.loadState = 0;
        HUGE_ANIM_FLAG(0x2D7B) = 0;
        HUGE_ANIM_FLAG(0x2D7C) = 0;

        animRelated[0x9B] = 1;
        if (g_GameLogic.gameStatus == GAME_STATUS_END_OF_GAME) {
            HUGE_ANIM_FLAG(0x2D7C) = 1;
            for (team = 0; team < TEAMS_PER_GAME; team++) {
                for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
                    StatTable* stats = &inMemRoster[team][slot].stats;
                    // The four Magikoopa colors share requirement row 25.
                    if (characterStaticIndexes[stats->CharID].requirementRow == 25) {
                        stats->FieldingArm = 0;
                        stats->BattingStance = 1;
                    }
                }
            }
        }
    }
    return practice_loadAllGraphics(g_GameLogic.teamFielding) ? TRUE : FALSE;
}

// .text:0x0006BA64 size:0x308
BOOL loadRunnerActors(void) {
    E(u8, GAME_TYPE) mode;
    int next;
    int cur;

    if (animRelated[0x9A] == 0) {
        HUGE_ANIM_FLAG(0x2D7A) = 0;
        HUGE_ANIM_FLAG(0x2D77) = 0;
        animRelated[0x9A] = 1;
    }

    do {
        int runner = 3 - HUGE_ANIM_FLAG(0x2D7A);
        if (g_Runners[runner].rosterID >= 0) {
            if (loadRunnerActor(g_GameLogic.teamBatting, g_Runners[runner].rosterID, runner + 9) == 0) {
                return FALSE;
            }
        }
        HUGE_ANIM_FLAG(0x2D7A)++;
    } while ((u8)HUGE_ANIM_FLAG(0x2D7A) < 4);

    mode = g_d_GameSettings.GameModeSelected;

    if (mode == GAME_TYPE_EXHIBITION_GAME || mode == GAME_TYPE_DEMO || mode == GAME_TYPE_CHALLENGE || (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING)) {
        *(s16*)&animRelated[0x9E] = g_Runners[0].charID;
    } else if (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        *(s16*)&animRelated[0x9E] = constantList[g_Practice.rosterID];
    }

    if (mode == GAME_TYPE_EXHIBITION_GAME || mode == GAME_TYPE_DEMO || mode == GAME_TYPE_CHALLENGE || (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING)) {
        cur = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        next = cur + 1;
        if (next > 9) {
            next = 1;
        }
        *(s16*)&animRelated[0xA0] = inMemRoster[g_GameLogic.teamBatting][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][next][0]].stats.CharID;
    } else if (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        cur = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        *(s16*)&animRelated[0xA0] = inMemRoster[g_GameLogic.teamBatting][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][cur][0]].stats.CharID;
    }

    if (mode == GAME_TYPE_EXHIBITION_GAME || mode == GAME_TYPE_CHALLENGE || mode == GAME_TYPE_DEMO) {
        cur = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        next = cur + 1;
        if (next > 9) {
            next = 1;
        }
        *(s16*)&animRelated[0xA2] = inMemRoster[g_GameLogic.teamBatting][g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][next][0]].stats.CharID;
    }
    return TRUE;
}

// .text:0x0006B870 size:0x1F4
void matchTransitionFunction2(void) {
    int i;

    if (g_BallsStrikesOuts.outs >= 3) {
        for (i = 0; i < 4; i++) {
            if (!(g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
                  g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING && i == 0)) {
                releaseAnimObject(i + 9);
            }
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_0xA) {
        for (i = 1; i < 4; i++) {
            if (g_RunningLogic.runnerTransferIndex[i] == -1) {
                releaseAnimObject(i + 9);
            }
        }
    } else {
        for (i = 1; i < 4; i++) {
            if (g_RunningLogic.runnerTransferIndex[i] == -1) {
                releaseAnimObject(i + 9);
            }
        }
        if (!(g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
              g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING)) {
            releaseAnimObject(9);
        }
    }

    for (i = 9; i < 13; i++) {
        if (!(g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
              g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING && i == 9)) {
            hugeAnimStruct.objects[i] = NULL;
        }
    }
}

// .text:0x0006B674 size:0x1FC
void animateShadows_nonBall(void) {
    u8* obj;
    int i;
    BOOL shadowOn;
    u8* state;
    u8* actor;

    if (g_d_GameSettings.minigamesEnabled == 0 || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_NONE) {
        if (g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
            setShadowDrawFlags(2);
        } else {
            setShadowDrawFlags(1);
        }
    } else {
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
        case MINI_GAME_ID_BARREL_BATTER:
            setShadowDrawFlags(2);
            break;
        case MINI_GAME_ID_WALLBALL:
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
        case MINI_GAME_ID_PIRANHA_PANIC:
        case MINI_GAME_ID_STAR_DASH:
            setShadowDrawFlags(1);
            break;
        }
    }

    for (i = 0; i < 13; i++) {
        obj = (u8*)hugeAnimStruct.objects[i];
        if (obj == NULL) {
            continue;
        }
        state = getAnimObjectActor(obj);
        if (*(void**)state == NULL) {
            continue;
        }

        shadowOn = TRUE;
        if (g_d_GameSettings.minigamesEnabled != 0) {
            if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_SELECT || g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_LOAD ||
                g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT || g_GameLogic.gameStatus == GAME_STATUS_0x1F) {
                if (g_GameLogic.gameStatus == GAME_STATUS_0x1F) {
                    shadowOn = FALSE;
                }
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.sceneID == SCENE_ID_AT_BAT &&
                ((s8)((u8*)&g_Minigame)[0x18F8 + i]) >= 1) {
                shadowOn = FALSE;
            }
        } else {
            if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING && g_Stats.replayInd == 0 && i != 0 && i != 9 &&
                g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
                shadowOn = FALSE;
            }
        }
        if (obj[0x25D] == 2) {
            shadowOn = FALSE;
        }

        actor = *(u8**)getAnimObjectActor(obj);
        if (shadowOn) {
            actor[0x98] |= 4;
        } else {
            actor[0x98] &= 0xFB;
        }
    }
}

// .text:0x0006B5D8 size:0x9C
BOOL loadMVPMaybe(void) {
    switch (animRelated[0x9A]) {
    case 0:
        HUGE_ANIM_FLAG(0x2D77) = 0;
        sound_crowd_EffectsStruct._2C = 0;
        animRelated[0x9A]++;
        break;
    case 1:
        if (loadSingleCharacter(StatsScreenScores.mvpCharID, 9, 0, 0) != 0) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// .text:0x0006B4C8 size:0x110
BOOL fn_3_6B4C8(void) {
    int i;

    if (animRelated[0x9A] == 0) {
        releaseRunnerObjects();
        HUGE_ANIM_FLAG(0x2D77) = 0;
        animRelated[0x9A] = 1;
    }

    if (loadSingleCharacter(Static_Stats_Tables.captainSelectedID[g_d_GameSettings.humanTeamNumber], 12, 1,
                    Static_Stats_Tables.capLocationInOrder[g_d_GameSettings.humanTeamNumber]) != 0) {
        for (i = 0; i < 9; i++) {
            u8* obj = (u8*)hugeAnimStruct.objects[i];
            if ((s8)obj[0x252] == Static_Stats_Tables.captainSelectedID[g_d_GameSettings.humanTeamNumber]) {
                hugeAnimStruct.objects[i] = hugeAnimStruct.pool[12];
                hugeAnimStruct.objects[12] = NULL;
                break;
            }
        }
        return TRUE;
    }
    return FALSE;
}
