#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_piranhaPanic
#define g_Minigame g_Minigame_shared
#include "game/minigame/piranha_panic.h"
#include "game/challenge/star_missions.h"
#include "game/challenge/scout_state.h"
#include "game/minigame/minigame_models.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/math/game_math.h"
#include "game/sound/m_sound.h"
#include "game/match_setup/scene_skip.h"
#include "game/match_setup/match_main.h"
#include "game/match_setup/roster_init.h"
#include "game/match_setup/match_loading.h"
#include "game/fielding/fielder.h"
#include "main/effects/particle_effects.h"
#include "musyx/musyx.h"
#include "game/minigame/toy_field.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "Dolphin/os.h"
#include "Dolphin/stl.h"
#include "stl/stdlib.h"
#include "stl/math.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/sub.h"
#include "HugeAnimStruct.h"
#undef g_Minigame

extern u8 lbl_80366158[0x30];
#define PauseSimulation lbl_80366158[0x28]

f32 lbl_3_data_26698[3] = { 0.5f, 0.0f, -0.5f };
s8 lbl_3_data_266A4 = -1;
extern s16 lbl_3_data_21E68[26];
extern f32 pP_ballPhysicsConsts[17];
extern f32 pP_spawnerYRanges[4];
extern f32 lbl_3_data_21D2C[2];
extern VecXYZ pP_fielderStartPositions[4];
extern s16 pP_spawnDelayRange[2];
extern s16 lbl_3_data_21E04[2];
extern u8 pP_hitsRequiredByKind[8];
extern s16 pP_aiActionDelayRanges[4][2];
extern u8 pP_aiActionWeights[4][4];
extern s8 lbl_3_data_21EBC[4];
extern s8 lbl_3_data_21EC0[4];
extern u8 pP_throwFramesRange[2];
extern s16 lbl_3_data_21DC8[5][6];

extern s16 barrelCollisionHitboxes[];
extern VecXYZ pP_spawnerPositions[][4];
extern f32 fielderHitboxesForGarlicKnockout[];

extern u8 lbl_800EFBA4[0x10];
extern u16 lbl_3_data_81FC[0x30];
extern u8 minigameIntroFrames[2];
extern u8 minigameAIStrengthTable[8][5];
extern u8 pP_timeLimitSeconds[8];
extern BOOL checkForPauses(void);
extern void minigameQueueHudEvent(int a, int b);
extern void minigameTrail_finish(void);
extern void minigameTrail_alloc(int arg);
extern void bobOmbFuseSpark_stopFollow(void);
extern void DOClearTevSetupCallback(void);
extern void DOSetTevSetupCallback(void* callback);
extern void minigameTrail_setPoint(int index, f32 x, f32 y, f32 z);
extern void piranhaPanic_emitFielderHitFire(int arg);
extern void piranhaPanic_spawnBombExplosion(VecXYZ* pos);
extern void bobOmbFuseSpark_removeFollow(s16 index);
extern void fn_80062BE4(Vec* pos);
extern VecXYZ pP_goalBallPositions[4][3];
extern s8 pP_opponentRankWeights[3];
extern u8 lbl_3_data_21E18[4];

#define SATURATING_INCREMENT(counter) \
    if ((counter) < S16_MAX - 1) {    \
        (counter)++;                  \
    } else {                          \
        (counter) = S16_MAX;          \
    }


static u8 lbl_3_bss_B840[0x10];
static u8 pP_pulseTexels[4 * 4 * 4] ATTRIBUTE_ALIGN(32);
static u32 lbl_3_bss_B7E4;
static GXTexObj pP_pulseTexObj;
static u8 lbl_3_bss_B7C1;
static u8 lbl_3_bss_B7C0;


typedef union _PPMinigame {
    MiniGameStruct;
    PPState;
} PPMinigame;

extern PPMinigame g_Minigame;

#define PP g_Minigame

/* minigamePlayerSelectedOrder is -1 when no player is selected; it is written
 * through a signed-byte lvalue (the shared header still declares it u8). */
#define MINIGAME_SELECTED_ORDER (*(s8*)&g_Minigame.minigamePlayerSelectedOrder)
#define PP_BALL_POS(i) (PP.ballPos[i])
#define PP_BALL_VEL(i) (PP.ballVel[i])
#define PP_SPAWNER(i) (&PP.spawner[i])
#define PP_OBJECT(i) (&PP.object[i])

static inline void ppStopSpawnerWaits(void) {
    int i;

    if (PP.x_1CA2 == 2) {
        for (i = 0; i < PP_SPAWNER_COUNT; i++) {
            if (PP_SPAWNER(i)->mode == 2) {
                PP_SPAWNER(i)->mode = 3;
                PP_SPAWNER(i)->_1A = 0;
            }
        }
    }
}

// .text:0x001471C4 size:0x194 mapped:0x80786258
void piranhaPanicSwitcher(void) {
    switch (g_GameLogic.gameStatus) {
        case GAME_STATUS_LOAD_GAME:
            pP_LoadGame();
            break;
        case GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING:
            pP_RoundIntro();
            break;
        case GAME_STATUS_DEFAULT:
            pP_StartPlay();
            break;
        case GAME_STATUS_LIVE_BALL:
            piranhaPanicLiveBall();
            break;
    }
}

// .text:0x001471C0 size:0x4 mapped:0x80786254
void pP_EmptyHook(void) {
}

// .text:0x00146A90 size:0x730 mapped:0x80785B24
void pP_LoadGame(void) {
    InMemFielder* fielder;
    s32 i;
    s32 j;
    s32 p;
    s32 k;

    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
        initializeSomethingDuringTransition();
        g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_PIRANHA_PANIC;
        g_Minigame.minigameElapsedFrames = 0;
        g_Minigame.turnOverStatus = 0;
        g_Minigame.winLossResult = 0;
        for (i = 0; i < PP_PLAYER_COUNT; i++) {
            PP.pointsA[i] = 0;
            PP.pointsB[i] = 0;
            PP.pointsLatest[i][0] = 0;
            PP.pointsLatest[i][1] = 0;
            PP._18F4[i] = -1;
            PP.fielderIndex[i] = -1;
            PP.x_18FC[i] = -1;
            PP.x_1900[i] = -1;
            PP._18F0[i] = 0;
        }
        g_Scores.Inning = 0;
        g_Minigame.pointsReqToWin_challenge = 0;
        g_Minigame.turnNumberWithinRound = 0;
        MINIGAME_SELECTED_ORDER = -1;
        g_Minigame.rosterID = -1;
        g_Minigame.minigameElapsedFrames = 0;
        if (g_Minigame.multiPlayerInd == 0) {
            u8 value;
            g_Minigame.minigameFramesRemaining = pP_timeLimitSeconds[g_Minigame.soloMinigameDifficulty] * 60;
            value = minigameAIStrengthTable[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            PP.aiStrength[0] = value;
            PP.aiStrength[1] = value;
            PP.aiStrength[2] = value;
            PP.aiStrength[3] = value;
        } else {
            if (g_Minigame.grandPrixInd != 0) {
                u8 value = minigameAIStrengthTable[7][0];
                PP.aiStrength[0] = value;
                PP.aiStrength[1] = value;
                PP.aiStrength[2] = value;
                PP.aiStrength[3] = value;
            }
            g_Minigame.minigameFramesRemaining = pP_timeLimitSeconds[4] * 60;
        }
        pPRelated();
        setDefaultInMemFielder();
        for (i = 0, p = 0; i < PP_PLAYER_COUNT; i++) {
            if (PP.character[i] < 0) {
                continue;
            }
            PP._18F4[p] = i;
            PP.fielderIndex[PP._18F4[p]] = p + 2;
            setFielderValues(i, PP.fielderIndex[PP._18F4[p]]);
            fielder = &g_Fielders[PP.fielderIndex[PP._18F4[p]]];
            fielder->minigamePlayerSlot = i;
            fielder->pos.x = pP_fielderStartPositions[p].x;
            fielder->pos.y = pP_fielderStartPositions[p].y;
            fielder->pos.z = pP_fielderStartPositions[p].z;
            fielder->actionYOffset = lbl_3_data_21D2C[1];
            fielder->lockoutDuration = 0;
            fielder->currentVelocity = 0.0f;
            fielder->desiredMovementDirection = 1.5707964f;
            PP.heldBalls[i][0] = -1;
            PP.heldBalls[i][1] = -1;
            PP.heldBalls[i][2] = -1;
            PP.spawnCount[i] = 0;
            PP.swingFrames[i] = -1;
            PP.throwDirection[i] = -1;
            PP.hitState[i] = 0;
            PP.hitCount[i] = 0;
            PP.scoreEntryCount[i] = 0;
            PP.playerState[i] = 0;
            PP.goalIndex[i] = i;
            PP.x_1CB1[i] = 0;
            for (k = 0; k < PP_SCORE_ENTRY_COUNT; k++) {
                PP.scoreEntries[i][k] = 0;
            }
            PP.targeted[i] = 0;
            p++;
        }
        for (j = 0; j < PP_BALL_SLOT_COUNT; j++) {
            PP.ballState[j] = 0;
            PP.ownerAndTarget[j] = -1;
        }
        g_Minigame._1B4C = 60;
        pP_RefillHeldBalls();
        for (k = 0; k < PP_SPAWNER_COUNT; k++) {
            PPSpawner* sp = PP_SPAWNER(k);
            sp->mode = 0;
            sp->isBig = 0;
            sp->_2E = 0;
            sp->_1A = 0;
            sp->_1C = -1;
            sp->_1E = 0;
            sp->_20 = 0;
            sp->_22 = 0;
            sp->_33 = 0xFF;
            sp->pos.x = pP_spawnerPositions[k][0].x;
            sp->pos.y = pP_spawnerPositions[k][0].y;
            sp->pos.z = pP_spawnerPositions[k][0].z;
            sp->queue[0] = -1;
            sp->queue[1] = -1;
            sp->queue[2] = -1;
            sp->queue[3] = -1;
        }
        PP.holeUsed[0] = 0;
        PP.holeUsed[1] = 0;
        PP.holeUsed[2] = 0;
        PP.holeUsed[3] = 0;
        PP.x_1CA2 = 0;
        PP.x_1CA3 = 0;
        PP.x_1CA4 = 0;
        if (g_Minigame.multiPlayerInd == 0) {
            g_Minigame._1B4E = RandomInt_Game_Range(lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][0], lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][1]) * 60;
        } else {
            g_Minigame._1B4E = RandomInt_Game_Range(lbl_3_data_21DC8[4][0], lbl_3_data_21DC8[4][1]) * 60;
        }
        minigamesSetSomePointers();
        minigamesGXStuff();
        minigamesSetSomePointers2();
        for (j = 0; j < PP_OBJECT_COUNT; j++) {
            PP_OBJECT(j)->state = 0;
        }
        minigameTrail_alloc(PP_OBJECT_COUNT);
        g_GameLogic.gameStatusStep++;
    } else {
        SetGameStatus(GAME_STATUS_GAME_START_MOVIE);
    }
    pP_InitPulseTexture();
}

// .text:0x001469CC size:0xC4 mapped:0x80785A60
void pP_RoundIntro(void) {
    switch (g_GameLogic.gameStatusStep) {
        case TRANSITION_CALCULATION_TYPE_0:
            minigameQueueHudEvent(2, minigameIntroFrames[0]);
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            g_GameLogic.framesInGameStatus_copy = 0;
            g_GameLogic.gameStatusStep = TRANSITION_CALCULATION_TYPE_1;
            break;
        case TRANSITION_CALCULATION_TYPE_1:
            if (g_GameLogic.framesInGameStatus_copy > minigameIntroFrames[0] + minigameIntroFrames[1]) {
                g_GameLogic.gameStatusStep = TRANSITION_CALCULATION_TYPE_2;
            }
            break;
        case TRANSITION_CALCULATION_TYPE_2:
            SetGameStatus(GAME_STATUS_DEFAULT);
            break;
    }
}

// .text:0x00146928 size:0xA4 mapped:0x807859BC
void pP_StartPlay(void) {
    pP_InitAI();
    changeScene(SCENE_TRANSITION_FADE_IN, 6);
    SetGameStatus(GAME_STATUS_LIVE_BALL);
}

// .text:0x00146408 size:0x520 mapped:0x8078549C
void piranhaPanicLiveBall(void) {
    if (checkForPauses()) {
        return;
    }
    if (g_Minigame.turnOverStatus == 0) {
        PP.frameCount++;
    }
    if (PP.framesRemaining != 0) {
        PP.framesRemaining--;
        if (PP.framesRemaining < 600 && PP.framesRemaining != 0 && PP.framesRemaining % 60 == 0) {
            callSfx(lbl_3_data_81FC[0x28]);
        }
    }
    pP_UpdateBalls();
    pP_UpdatePiranhas();
    pP_UpdateProjectiles();
    pP_UpdateAI();
    pP_UpdatePlayers();
    pP_TallyScores();
    pP_UpdateTimeUp();
}

// .text:0x001461A4 size:0x264 mapped:0x80785238
void pP_UpdateTimeUp(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (PP.framesRemaining == 0) {
            g_Minigame.turnOverStatus = 1;
            minigameQueueHudEvent(3, 0);
            sndFXStartEx(0x1BE, lbl_800EFBA4[7], 0x3F, 0);
        }
    } else {
        if (g_Minigame.turnOverStatus == 1) {
            g_Minigame.turnOverStatus = 2;
            g_GameLogic.CountdownUntilFade = lbl_3_data_21E68[17];
        }
        g_GameLogic.CountdownUntilFade--;
        if (g_GameLogic.CountdownUntilFade == 7) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        }
        if (g_GameLogic.CountdownUntilFade <= 0) {
            pP_Postgame();
        }
    }
}

// .text:0x00145FF4 size:0x1B0 mapped:0x80785088
void pP_Postgame(void) {
    u32 i;

    minigameTrail_finish();
    minigameCalculateRankings();
    if (g_Minigame.soloMinigameDifficulty <= MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD && g_Minigame.multiPlayerInd == 0) {
        if (PP._18E8[(s8)g_Minigame.soloPlayerSlot] == 1 && g_Minigame.challenge_minigame_haven_tWonYetIndicator == 0) {
            g_Minigame.winLossResult = 1;
        } else {
            g_Minigame.winLossResult = 2;
        }
    }
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
    for (i = 0; i < PP_BALL_COUNT; i++) {
        PP.ballState[i] = 0;
        PP.ballOwner[i] = -1;
    }
    g_Minigame._1B4C = 60;
    for (i = 0; i < PP_SPAWNER_COUNT; i++) {
        pP_UpdateHiddenPiranha(i);
        PP_SPAWNER(i)->mode = 2;
        PP_SPAWNER(i)->_1C = 1;
        PP_SPAWNER(i)->isBig = 0;
    }
    bobOmbFuseSpark_stopFollow();
}

// .text:0x00145EB8 size:0x13C mapped:0x80784F4C
void pP_UpdateBalls(void) {
    int i;

    pP_RefillHeldBalls();
    for (i = 0; i < PP_BALL_COUNT; i++) {
        u8 state = PP.ballState[i];
        if (state == 5 || state == 6) {
            pP_UpdateThrownBall(i);
        } else if (state == 2) {
            pP_SetHeldBallPos(i);
        }
    }
}

// .text:0x00145B98 size:0x320 mapped:0x80784C2C
void pP_RefillHeldBalls(void) {
    int open[PP_PLAYER_COUNT];
    int i;
    int j;
    int openCount;
    int k;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    for (i = 0; i < PP_PLAYER_COUNT; i++) {
        if ((s8)PP.character[i] < 0) {
            continue;
        }
        if (PP.heldBalls[i][2] < 0) {
            for (k = 0; k < PP_HELD_BALL_COUNT; k++) {
                for (j = 0; j < PP_BALL_COUNT; j++) {
                    if (PP.ballState[j] == 0) {
                        PP.heldBalls[i][k] = j;
                        PP.ballOwner[j] = i;
                        PP.ballState[j] = 2;
                        PP.ballFrames[j] = 0;
                        PP.ballKind[j] = RandomInt_Game(4);
                        PP.x_1C1A[j] = 0;
                        PP.x_1C4C[j] = 0;
                        PP.spawnCount[i]++;
                        pP_SetHeldBallPos(j);
                        break;
                    }
                }
            }
        } else if (PP.heldBalls[i][0] < 0) {
            PP.heldBalls[i][0] = PP.heldBalls[i][1];
            PP.heldBalls[i][1] = PP.heldBalls[i][2];
            for (j = 0; j < PP_BALL_COUNT; j++) {
                if (PP.ballState[j] == 0) {
                    PP.heldBalls[i][2] = j;
                    PP.ballOwner[j] = i;
                    PP.ballState[j] = 2;
                    PP.ballFrames[j] = 0;
                    PP.x_1C1A[j] = 0;
                    PP.x_1C4C[j] = 0;
                    PP.spawnCount[i]++;
                    if (PP.spawnCount[i] <= lbl_3_data_21E68[1]) {
                        int unusedIdx[PP_PLAYER_COUNT] = {0, 1, 2, 3};
                        openCount = 0;
                        for (k = 0; k < PP_PLAYER_COUNT; k++) {
                            if (PP.holeUsed[k] == TRUE) {
                                open[openCount] = k;
                                openCount++;
                            }
                        }
                        if (openCount == 0) {
                            PP.ballKind[j] = RandomInt_Game(4);
                        } else {
                            PP.ballKind[j] = open[RandomInt_Game(openCount)];
                        }
                    } else {
                        PP.ballKind[j] = 5;
                        PP.spawnCount[i] = 0;
                    }
                    break;
                }
            }
        }
    }
}

// .text:0x00145AD0 size:0xC8 mapped:0x80784B64
void pP_SetHeldBallPos(int p) {
    int owner = PP.ballOwner[p];
    int k;

    for (k = 0; k < PP_HELD_BALL_COUNT; k++) {
        if (PP.heldBalls[owner][k] == p) {
            break;
        }
    }
    PP_BALL_POS(p).x = pP_goalBallPositions[PP.goalIndex[owner]][k].x;
    PP_BALL_POS(p).y = pP_goalBallPositions[PP.goalIndex[owner]][k].y;
    PP_BALL_POS(p).z = pP_goalBallPositions[PP.goalIndex[owner]][k].z;
}

static inline Vec ppForward(void) {
    Vec forward = {0.0f, 0.0f, -1.0f};
    return forward;
}

// .text:0x001453BC size:0x714 mapped:0x80784450
void pP_UpdateThrownBall(int p) {
    int player;
    PPSpawner* sp;
    s8 gain;
    int target;
    InMemFielder* fielder;
    Vec dir;
    Vec unusedDir = {0.0f, 0.0f, -1.0f};
    VecXYZ hitPos;
    f32 dist;
    int remaining;
    s8 victim;
    int k;

    player = PP.ballOwner[p];

    SATURATING_INCREMENT(PP.ballFrames[p]);
    if (PP.ballState[p] == 6) {
        PP_BALL_VEL(p).y += pP_ballPhysicsConsts[11];
        if (PP.ballKind[p] != 5) {
            PP_BALL_VEL(p).x *= pP_ballPhysicsConsts[12];
            PP_BALL_VEL(p).z *= pP_ballPhysicsConsts[12];
        } else if (PP.ballFrames[p] >= lbl_3_data_21E68[23]) {
            victim = -1 - PP.ballTarget[p];
            piranhaPanic_spawnBombExplosion(&PP_BALL_POS(p));
            callSfx(0x309);
            bobOmbFuseSpark_removeFollow(p);
            if (PP.playerState[victim] == 0 && PP.hitState[victim] == 0) {
                fielder = &g_Fielders[(s8)PP.fielderIndex[victim]];
                PP.hitState[victim] = 1;
                PP.stateFrames[victim] = lbl_3_data_21E68[14];
                PP.hitCount[victim] = 0;
                dir.x = dir.y = 0.0f;
                dir.z = -1.0f;
                PSVECNormalize(&dir, &dir);
                fielder->xMovementDir = dir.x;
                fielder->zMovementDir = dir.z;
                fielder->currentVelocity = pP_ballPhysicsConsts[15];
                g_Minigame.hudPulseInd[victim] = TRUE;
                rumblePlayer(g_Minigame.minigameControlStruct[0].characterIndex[victim], 2);
                if (g_Minigame._1CB1[victim] < 0xFFFE) {
                    g_Minigame._1CB1[victim]++;
                } else {
                    g_Minigame._1CB1[victim] = 0xFF;
                }
            }
            PP.ballState[p] = 0;
            PP.ballFrames[p] = 0;
            return;
        }
    }
    PP_BALL_POS(p).x += PP_BALL_VEL(p).x;
    PP_BALL_POS(p).y += PP_BALL_VEL(p).y;
    PP_BALL_POS(p).z += PP_BALL_VEL(p).z;
    if (PP_BALL_POS(p).y < 0.0f) {
        PP.ballState[p] = 0;
        PP.ballFrames[p] = 0;
        if (PP.ballKind[p] == 5) {
            bobOmbFuseSpark_removeFollow(p);
        }
        return;
    }

    target = PP.ballTarget[p];
    if (target >= 0) {
        f32 x = PP_BALL_POS(p).x;
        f32 z = PP_BALL_POS(p).z;
        f32 dxSquared = SQ(x - pP_spawnerPositions[target][1].x);
        f32 dzSquared = SQ(z - pP_spawnerPositions[target][1].z);
        dist = dolsqrtf2(dxSquared + dzSquared);
        sp = PP_SPAWNER(target);
        if (sp->mode == 2 && dist < pP_ballPhysicsConsts[1]) {
            if (PP.ballKind[p] == sp->kind || sp->kind == 4 || PP.ballKind[p] == 5) {
                gain = (PP.ballKind[p] == 5) ? lbl_3_data_21E68[24] : 1;
                memcpy(&hitPos, &PP_BALL_POS(p), sizeof(VecXYZ));
                hitPos.y *= -1.0f;
                if (PP.ballKind[p] == 5) {
                    piranhaPanic_spawnBombExplosion(&hitPos);
                    bobOmbFuseSpark_removeFollow(p);
                } else {
                    fn_80062BE4((Vec*)&hitPos);
                }
                if (PP.ballKind[p] == 5) {
                    callSfx(0x309);
                } else {
                    callSfx(0x2DC);
                }
                remaining = sp->hitsLeft - gain;
                if ((s16)remaining <= 0) {
                    sp->hitsLeft = 0;
                } else {
                    sp->hitsLeft = remaining;
                }
                PP.hitCount[player]++;
                PP.scoreEntries[player][PP.scoreEntryCount[player]] = gain * lbl_3_data_21E18[sp->isBig * 2 + 1];
                PP.scoreEntryCount[player]++;
                sp->queue[0] = -1;
                sp->queue[1] = -1;
                sp->queue[2] = -1;
                sp->queue[3] = -1;
                sp->_2E = 0;
                if (sp->hitsLeft == 0) {
                    PP.scoreEntries[player][PP.scoreEntryCount[player]] = lbl_3_data_21E18[sp->isBig * 2];
                    PP.scoreEntryCount[player]++;
                    if (sp->kind == 4) {
                        PP.x_1CA3 = 0;
                        sp->_2E = 0;
                    } else if (PP.x_1CA2 != 0) {
                        PP.x_1CA2 = 2;
                    }
                    sp->_1C = lbl_3_data_21E68[8] - lbl_3_data_21E68[9];
                    sp->_1A = 0;
                    sp->mode = 4;
                    PP.holeUsed[sp->kind] = 0;
                    if (!g_d_GameSettings.exhibitionMatchInd && player == scoutState.humanTeam) {
                        starMissionsMinigamesSpecialAction(STAR_MISSION_MINIGAME_EVENT_PIRANHA_PANIC, sp->kind, 0);
                    }
                }
                sp->_1E = 1;
            } else {
                u8 queued = sp->_33;
                if ((queued == 3 && sp->_2E == 0) || queued == 0) {
                    if (sp->_2E == 0) {
                        sp->_26 = 0;
                    }
                    for (k = 0; k < PP_PLAYER_COUNT; k++) {
                        if (sp->queue[k] < 0) {
                            sp->queue[k] = PP.ballOwner[p];
                            sp->_2E = 1;
                            sp->_20 = 0;
                            break;
                        }
                    }
                    PP.hitCount[player] = 0;
                }
            }
            PP.ballState[p] = 0;
            PP.ballFrames[p] = 0;
            return;
        }
    }
    if (PP.ballFrames[p] > lbl_3_data_21E68[0]) {
        PP.ballState[p] = 0;
        PP.ballFrames[p] = 0;
        if (PP.ballKind[p] == 5) {
            bobOmbFuseSpark_removeFollow(p);
        }
    }
}

// .text:0x00144CB8 size:0x704 mapped:0x80783D4C
void pP_UpdatePlayers(void) {
    InMemFielder* fielder;
    InputStruct* input;
    s8 order[PP_PLAYER_COUNT];
    int k;
    s8 swap;
    s8 choice;
    s8 direction;
    int a;
    int count;
    int target;
    int i;

    for (i = 0; i < PP_PLAYER_COUNT; i++) {
        s8 fielderIndex = PP.fielderIndex[i];
        u16 pressed;
        if (fielderIndex < 0) {
            continue;
        }
        fielder = &g_Fielders[PP.fielderIndex[i]];
        input = &g_Controls[(s8)PP.character[i]];
        if (PP.aiControlled[i] != 0) {
            input = &g_Minigame.aiInputs[(s8)PP.character[i]];
        }
        if (PP.playerState[i] != 0) {
            pP_UpdateCrouch(i);
        } else if (PP.hitState[i] == 1) {
            PP.stateFrames[i]--;
            if (PP.stateFrames[i] <= 0) {
                PP.hitState[i] = 2;
                PP.stateFrames[i] = lbl_3_data_21E68[15];
            } else {
                fielder->pos.x = fielder->xMovementDir * pP_ballPhysicsConsts[14] + fielder->pos.x;
                fielder->pos.y += fielder->currentVelocity;
                fielder->pos.z = fielder->zMovementDir * pP_ballPhysicsConsts[14] + fielder->pos.z;
                fielder->currentVelocity -= pP_ballPhysicsConsts[16];
            }
            piranhaPanic_emitFielderHitFire((int)hugeAnimStruct.objects[i]);
        } else if (PP.hitState[i] == 2) {
            if (g_Minigame.turnOverStatus != 0) {
                continue;
            }
            PP.stateFrames[i]--;
            if (PP.stateFrames[i] <= 0) {
                fielder->pos.x = pP_fielderStartPositions[PP.goalIndex[i]].x;
                fielder->pos.y = pP_fielderStartPositions[PP.goalIndex[i]].y;
                fielder->pos.z = pP_fielderStartPositions[PP.goalIndex[i]].z;
                PP.hitState[i] = 0;
                PP.playerState[i] = 2;
                fielder->actionYOffset = lbl_3_data_21D2C[0];
            }
        } else if (PP.swingFrames[i] >= 0) {
            int swing;
            PP.swingFrames[i]++;
            swing = LERPToNewRange_Float(PP.hitCount[i], 0, lbl_3_data_21E68[19], lbl_3_data_21E68[2], lbl_3_data_21E68[3]);
            if (PP.swingFrames[i] == lbl_3_data_21E68[4]) {
                pP_ReleaseThrow(i);
                PP.heldBalls[i][0] = -1;
            } else if (PP.swingFrames[i] >= swing) {
                PP.swingFrames[i] = -1;
                PP.throwDirection[i] = -1;
            }
        } else {
            pressed = input->newButtonInput;
            if (pressed & INPUT_BUTTON_B) {
                if (g_Minigame.turnOverStatus != 0) {
                    continue;
                }
                PP.throwDirection[i] = 3;
            } else if (pressed & INPUT_BUTTON_A) {
                if (g_Minigame.turnOverStatus != 0) {
                    continue;
                }
                if (input->controlStickAngle >= 0xE00 || (input->buttonInput & INPUT_BUTTON_RIGHT)) {
                    PP.throwDirection[i] = 0;
                } else if (input->controlStickAngle >= 0xA00) {
                    continue;
                } else if (input->controlStickAngle >= 0x600 || (input->buttonInput & INPUT_BUTTON_LEFT)) {
                    PP.throwDirection[i] = 2;
                } else if (input->controlStickAngle >= 0x200 || (input->buttonInput & INPUT_BUTTON_UP)) {
                    PP.throwDirection[i] = 1;
                } else if (input->controlStickAngle < 0 && (input->buttonInput & INPUT_BUTTON_RIGHT) == 0) {
                    continue;
                } else {
                    PP.throwDirection[i] = 0;
                }
            } else {
                goto check_down;
            }

            target = PP.heldBalls[i][0];
            if (PP.ballKind[target] != 5 || PP.throwDirection[i] != 3) {
                PP.ballTarget[target] = PP.throwDirection[i];
                fielder->throwTarget.x = pP_spawnerPositions[PP.ballTarget[target]][1].x;
                fielder->throwTarget.y = pP_spawnerPositions[PP.ballTarget[target]][1].y;
                fielder->throwTarget.z = pP_spawnerPositions[PP.ballTarget[target]][1].z;
            } else {
                for (k = 0, count = 0; k < PP_PLAYER_COUNT; k++) {
                    if (k != i) {
                        order[count] = k;
                        count++;
                    }
                }
                for (k = 0; k < PP_PLAYER_COUNT - 2; k++) {
                    for (a = k + 1; a < PP_PLAYER_COUNT - 1; a++) {
                        if (PP.pointsA[order[k]] < PP.pointsA[order[a]]) {
                            swap = order[k];
                            order[k] = order[a];
                            order[a] = swap;
                        }
                    }
                }
                choice = rand() % 100;
                for (a = 0; a < PP_PLAYER_COUNT - 1; a++) {
                    choice -= pP_opponentRankWeights[a];
                    if (choice < 0) {
                        choice = order[a];
                        break;
                    }
                }
                direction = __abs(choice - i) / (choice - i);
                PP.ballTarget[target] = -1 - choice;
                fielder->throwTarget.x = pP_fielderStartPositions[choice].x + 1.5 * direction;
                fielder->throwTarget.y = 0.0f;
                fielder->throwTarget.z = pP_fielderStartPositions[choice].z;
            }
            PP.throwBall[i] = PP.heldBalls[i][0];
            PP.ballState[target] = 3;
            PP.swingFrames[i] = 0;
            if (PP.throwDirection[i] == 3) {
                PP.ballState[target] = 4;
            }
            fielder->desiredMovementDirection = game_atan2(fielder->throwTarget.x - fielder->pos.x, fielder->throwTarget.z - fielder->pos.z);
            continue;
        check_down:
            if (input->buttonInput & INPUT_BUTTON_DOWN) {
                PP.playerState[i] = 1;
                PP.downFrames[i] = 0;
                callSfx(0x2DB);
            }
        }
    }
}

// .text:0x00144ADC size:0x1DC mapped:0x80783B70
void pP_UpdateCrouch(int p) {
    InMemFielder* fielder;
    InputStruct* input;
    f32 delta;

    input = &g_Controls[(s8)PP.character[p]];
    fielder = &g_Fielders[PP.fielderIndex[p]];

    if (PP.aiControlled[p] != 0) {
        input = &g_Minigame.aiInputs[(s8)PP.character[p]];
    }
    SATURATING_INCREMENT(PP.downFrames[p]);
    switch (PP.playerState[p]) {
        case 1:
            delta = lbl_3_data_21D2C[0] - lbl_3_data_21D2C[1];
            fielder->actionYOffset = delta * ((f32)PP.downFrames[p] / (f32)lbl_3_data_21E68[16]) + lbl_3_data_21D2C[1];
            if (PP.downFrames[p] >= lbl_3_data_21E68[16]) {
                PP.playerState[p] = 2;
                PP.downFrames[p] = 0;
            }
            break;
        case 2:
            if (!(input->buttonInput & INPUT_BUTTON_DOWN)) {
                PP.playerState[p] = 3;
                PP.downFrames[p] = 0;
            }
            break;
        case 3:
            delta = lbl_3_data_21D2C[1] - lbl_3_data_21D2C[0];
            fielder->actionYOffset = delta * ((f32)PP.downFrames[p] / (f32)lbl_3_data_21E68[16]) + lbl_3_data_21D2C[0];
            if (PP.downFrames[p] >= lbl_3_data_21E68[16]) {
                PP.playerState[p] = 0;
                PP.downFrames[p] = 0;
            }
            break;
    }
}

// .text:0x0014471C size:0x3C0 mapped:0x807837B0
void pP_ReleaseThrow(int p) {
    InMemFielder* fielder = &g_Fielders[(s8)PP.fielderIndex[p]];
    int character = PP.character[p];
    int target = PP.throwBall[p];
    VecXYZ pos;

    if (fielder->CharID == CHAR_ID_PETEY) {
        getAnimRelatedCoordinates(character, 9, &pos);
    } else if (fielder->throwingHandedness == 0) {
        getAnimRelatedCoordinates(character, 0x19, &pos);
    } else {
        getAnimRelatedCoordinates(character, 0x13, &pos);
    }
    PP.ballPos[target].x = pos.x;
    PP.ballPos[target].y = -pos.y;
    PP.ballPos[target].z = pos.z;
    pos.x = fielder->throwTarget.x - PP.ballPos[target].x;
    pos.y = fielder->throwTarget.y - PP.ballPos[target].y;
    pos.z = fielder->throwTarget.z - PP.ballPos[target].z;
    if (PP.ballState[target] == 4) {
        if (PP.ballKind[target] != 5) {
            f32 dist = dolsqrtf2(SQ(pos.x) + SQ(pos.z));
            f32 scale;
            if (p == 0 || p == 3) {
                scale = pP_ballPhysicsConsts[8] / dist;
            } else {
                scale = pP_ballPhysicsConsts[9] / dist;
            }
            PP_BALL_VEL(target).x = pos.x * scale;
            PP_BALL_VEL(target).z = pos.z * scale;
            PP_BALL_VEL(target).y = pP_ballPhysicsConsts[10];
        } else {
            s32 frames = lbl_3_data_21E68[23] + 10;
            PP_BALL_VEL(target).x = (fielder->throwTarget.x - PP.ballPos[target].x) / frames;
            PP_BALL_VEL(target).z = (fielder->throwTarget.z - PP.ballPos[target].z) / frames;
            PP_BALL_VEL(target).y = (-pP_ballPhysicsConsts[11] * frames) / 2.0f;
        }
        PP.ballState[target] = 6;
    } else {
        f32 frames = (f32)LERPToNewRange_Float(fielder->throwingArm, 0, 100, pP_throwFramesRange[0], pP_throwFramesRange[1]);
        PP_BALL_VEL(target).x = pos.x / frames;
        PP_BALL_VEL(target).y = pos.y / frames;
        PP_BALL_VEL(target).z = pos.z / frames;
        PP.ballState[target] = 5;
    }
    PP.ballFrames[target] = 0;
    if (PP.ballKind[target] == 5) {
        callSfx(0x308);
    }
}

// .text:0x0014443C size:0x2E0 mapped:0x807834D0
void pP_UpdatePiranhas(void) {
    f32 delta;
    int k;

    pP_ScheduleBigPiranha();
    for (k = 0; k < PP_SPAWNER_COUNT; k++) {
        PPSpawner* sp = PP_SPAWNER(k);
        SATURATING_INCREMENT(sp->_18);
        SATURATING_INCREMENT(sp->_1A);
        if (sp->_1E != 0) {
            SATURATING_INCREMENT(sp->_1E);
        }
        if (sp->mode == 0) {
            pP_UpdateHiddenPiranha(k);
        } else if (sp->mode == 1) {
            sp->_1C--;
            delta = pP_spawnerYRanges[sp->isBig * 2 + 1] - pP_spawnerYRanges[sp->isBig * 2];
            sp->pos.y = delta * ((f32)sp->_1A / (f32)lbl_3_data_21E68[5]) + pP_spawnerYRanges[sp->isBig * 2];
            if (sp->_1C <= 0) {
                sp->mode = 2;
                sp->_1A = 0;
            }
        } else if (sp->mode == 2) {
            ppStopSpawnerWaits();
            pP_PiranhaSpit(k);
        } else if (sp->mode == 3) {
            delta = pP_spawnerYRanges[sp->isBig * 2] - pP_spawnerYRanges[sp->isBig * 2 + 1];
            sp->pos.y = delta * ((f32)sp->_1A / (f32)lbl_3_data_21E68[6]) + pP_spawnerYRanges[sp->isBig * 2];
            if (sp->_1A >= lbl_3_data_21E68[6]) {
                sp->mode = 0;
                sp->_1A = 0;
                PP.holeUsed[sp->kind] = 0;
                if (PP.x_1CA3 != 0) {
                    PP.x_1CA3 = 0;
                }
            }
        } else if (sp->mode == 4) {
            if (sp->_1C != 0) {
                sp->_1C--;
            }
            if (sp->_1A >= lbl_3_data_21E68[8]) {
                sp->mode = 0;
                sp->_1A = 0;
            }
        }
    }
}

// .text:0x0014423C size:0x200 mapped:0x807832D0
void pP_ScheduleBigPiranha(void) {
    int low;
    int high;
    int k;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (PP.x_1CA3 != 0) {
        PPSpawner* sp = PP_SPAWNER(1);
        if (sp->mode != 2) {
            return;
        }
        if (sp->_18 < lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][PP.x_1CA4 * 3 - 1] * 60) {
            return;
        }
        sp->mode = 3;
        sp->_2E = 0;
        sp->_1A = 0;
        return;
    }
    if (PP.x_1CA4 >= 2) {
        return;
    }
    if (g_Minigame.multiPlayerInd == 0) {
        low = lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][PP.x_1CA4 * 3] * 60;
        high = lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][PP.x_1CA4 * 3 + 1] * 60;
    } else {
        low = lbl_3_data_21DC8[4][PP.x_1CA4 * 3] * 60;
        high = lbl_3_data_21DC8[4][PP.x_1CA4 * 3 + 1] * 60;
    }
    if (PP.frameCount < low || PP.frameCount > high) {
        PP.x_1CA2 = 0;
        return;
    }
    for (k = 0; k < PP_SPAWNER_COUNT; k++) {
        if (PP_SPAWNER(k)->mode != 0) {
            break;
        }
    }
    if (k < PP_SPAWNER_COUNT) {
        if (PP.x_1CA2 != 0) {
            return;
        }
        PP.x_1CA2 = 2;
        return;
    }
    {
        PPSpawner* sp = PP_SPAWNER(1);
        sp->mode = 1;
        sp->isBig = TRUE;
        sp->kind = 4;
        sp->hitsLeft = pP_hitsRequiredByKind[PP.x_1CA4 + 4];
        sp->_18 = 0;
        sp->_1A = 0;
        sp->_1C = lbl_3_data_21E68[5];
        sp->_20 = 0;
        sp->_2E = 0;
        sp->pos.y = pP_spawnerYRanges[3];
        sp->queue[0] = -1;
        sp->queue[1] = -1;
        sp->queue[2] = -1;
        sp->queue[3] = -1;
        PP.x_1CA3 = TRUE;
        PP.x_1CA2 = 0;
        PP.x_1CA4++;
    }
}

// .text:0x0014402C size:0x210 mapped:0x807830C0
void pP_UpdateHiddenPiranha(int idx) {
    int free[4];
    int* freeEnd;
    int freeCount;
    int k;

    if (g_Minigame.turnOverStatus == 0) {
        if (PP.spawner[idx]._1C < 0) {
            PP.spawner[idx]._1C = RandomInt_Game_Range(pP_spawnDelayRange[0], pP_spawnDelayRange[1]);
        } else if (PP.x_1CA3 == 0 && PP.x_1CA2 == 0) {
            PP.spawner[idx]._1C--;
            if (PP.spawner[idx]._1C == 0) {
                freeEnd = free;
                for (k = 0, freeCount = 0; k < 4; k++) {
                    if (PP.holeUsed[k] == 0) {
                        *freeEnd++ = k;
                        freeCount++;
                    }
                }
                PP.spawner[idx].kind = free[RandomInt_Sim(freeCount)];
                PP.holeUsed[PP.spawner[idx].kind] = TRUE;
                PP.spawner[idx].hitsLeft = pP_hitsRequiredByKind[PP.spawner[idx].kind];
                PP.spawner[idx]._1C = lbl_3_data_21E68[5];
                PP.spawner[idx]._18 = 0;
                PP.spawner[idx]._1A = 0;
                PP.spawner[idx]._1E = 0;
                PP.spawner[idx].mode = 1;
                PP.spawner[idx].isBig = 0;
                PP.spawner[idx].pos.y = pP_spawnerYRanges[1];
                PP.spawner[idx]._22 = lbl_3_data_21E04[0] + RandomInt_Game_Range(lbl_3_data_21E04[0], lbl_3_data_21E04[1]);
                PP.spawner[idx]._24 = PP.spawner[idx]._22;
                PP.spawner[idx]._34 = -1;
                PP.spawner[idx]._14 = 0.0f;
                PP.spawner[idx]._0C = 0.0f;
                PP.spawner[idx].angle = lbl_3_data_26698[idx];
            }
        }
    }
}

// .text:0x00143FAC size:0x80 mapped:0x80783040
void pP_UpdateActivePiranha(int idx) {
    int i;

    if (PP.x_1CA2 == 2) {
        for (i = 0; i < PP_SPAWNER_COUNT; i++) {
            PPSpawner* sp = PP_SPAWNER(i);
            if (sp->mode == 2) {
                sp->mode = 3;
                sp->_1A = 0;
            }
        }
    }
    pP_PiranhaSpit(idx);
}

// .text:0x001439EC size:0x5C0 mapped:0x80782A80
void pP_PiranhaSpit(int idx) {
    PPSpawner* sp = PP_SPAWNER(idx);

    if (sp->isBig != 0) {
        sp->_20++;
        if (sp->_20 == 1) {
            sp->_2E = 0;
        }
        if (sp->_20 >= lbl_3_data_21E68[12]) {
            int i;
            sp->_20 = 0;
            for (i = 0; i < PP_PLAYER_COUNT; i++) {
                pP_SpawnProjectile(idx, i);
                callSfx(0x2DA);
            }
            sp->_2E = 1;
        }
    } else if (sp->_2E != 0) {
        sp->_26++;
        if (sp->_26 == lbl_3_data_21E68[13]) {
            pP_SpawnProjectile(idx, sp->queue[0]);
            sp->_34 = -1;
            sp->queue[0] = sp->queue[1];
            sp->queue[1] = sp->queue[2];
            sp->queue[2] = sp->queue[3];
            sp->queue[3] = -1;
            if (sp->queue[0] < 0) {
                sp->_2E = 0;
            }
            sp->_26 = 0;
            callSfx(0x2DA);
        }
    }
}

// .text:0x00143770 size:0x27C mapped:0x80782804
static inline f32 ppAimAngle(f32 cosine) {
    return acos((f64)cosine);
}

BOOL pP_PiranhaAimAtPlayer(PPSpawner* sp) {
    int preferred[PP_PLAYER_COUNT];
    int fallback[PP_PLAYER_COUNT];
    Vec toFielder;
    Vec forward = ppForward();
    int preferredCount;
    int fallbackCount;
    f32 angle;

    if (sp->_2E == 0) {
        int* list;
        int* count;
        int i;

        for (i = 0; i < PP_PLAYER_COUNT; i++) {
            preferred[i] = -1;
        }
        preferredCount = 0;
        fallbackCount = 0;
        for (i = 0; i < PP_PLAYER_COUNT; i++) {
            if (PP.hitState[i] == 0) {
                if (PP.targeted[i] == 0) {
                    preferred[preferredCount] = i;
                    preferredCount++;
                }
                fallback[i] = i;
                fallbackCount++;
            }
        }
        if (preferredCount == 0) {
            if (fallbackCount == 0) {
                for (fallbackCount = 0; fallbackCount < PP_PLAYER_COUNT; fallbackCount++) {
                    fallback[fallbackCount] = fallbackCount;
                }
            }
            list = fallback;
            count = &fallbackCount;
        } else {
            list = preferred;
            count = &preferredCount;
        }
        sp->_35 = list[RandomInt_Sim(*count)];
        sp->_34 = PP.fielderIndex[sp->_35];
        PP.targeted[sp->_35] = TRUE;
    } else {
        sp->_34 = PP.fielderIndex[sp->queue[0]];
    }
    PSVECSubtract((Vec*)&g_Fielders[sp->_34].pos, (Vec*)sp, &toFielder);
    toFielder.y = 0.0f;
    if (PSVECMag(&toFielder)) {
        PSVECNormalize(&toFielder, &toFielder);
    }
    angle = ppAimAngle(PSVECDotProduct(&toFielder, &forward));
    if (toFielder.x < 0.0f) {
        angle = 360.0 * 0.017453292f - angle;
    }
    sp->angle = -angle;
    return TRUE;
}

// .text:0x00143714 size:0x5C mapped:0x807827A8
void pP_UpdateProjectiles(void) {
    int i;

    for (i = 0; i < PP_OBJECT_COUNT; i++) {
        if (PP_OBJECT(i)->state != 0) {
            pP_UpdateProjectile(i);
        }
    }
}

// .text:0x00143358 size:0x3BC mapped:0x807823EC
void pP_UpdateProjectile(int idx) {
    PPObject* obj = PP_OBJECT(idx);
    InMemFielder* fielder;
    Vec dir;
    f32 dx;
    f32 dz;
    f32 xx;
    f32 zz;
    f32 dist;
    int i;

    obj->_20++;
    if (obj->_20 > lbl_3_data_21E68[10]) {
        obj->state = 0;
        return;
    }
    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;
    if (obj->state == 2) {
        obj->vel.y += obj->_18;
    }
    if (obj->pos.y < pP_ballPhysicsConsts[13]) {
        if (obj->pos.z < 0.0f) {
            if (obj->state == 2) {
                PP.targeted[obj->_1C] = 0;
            }
            obj->state = 0;
            return;
        }
        obj->vel.y = -obj->vel.y;
    }
    for (i = 0; i < PP_PLAYER_COUNT; i++) {
        s8 fielderIndex = PP.fielderIndex[i];
        if (fielderIndex < 0) {
            continue;
        }
        fielder = &g_Fielders[fielderIndex];
        if (PP.playerState[i] != 0) {
            continue;
        }
        dx = obj->pos.x - fielder->pos.x;
        dz = obj->pos.z - fielder->pos.z;
        xx = dx * dx;
        zz = dz * dz;
        dist = dolsqrtf2(xx + zz);
        if (pP_ballPhysicsConsts[2] + fielderHitboxesForGarlicKnockout[fielder->Weight] > dist) {
            Vec unusedDir = {0.0f, 0.0f, -1.0f};
            if (obj->state == 2) {
                PP.targeted[obj->_1C] = 0;
            }
            obj->state = 0;
            if (PP.hitState[i] != 0) {
                return;
            }
            PP.hitState[i] = 1;
            PP.stateFrames[i] = lbl_3_data_21E68[14];
            PP.hitCount[i] = 0;
            dir.x = obj->vel.x;
            dir.y = 0.0f;
            dir.z = obj->vel.z;
            PSVECNormalize(&dir, &dir);
            fielder->xMovementDir = dir.x;
            fielder->zMovementDir = dir.z;
            fielder->currentVelocity = pP_ballPhysicsConsts[15];
            g_Minigame.hudPulseInd[i] = TRUE;
            rumblePlayer(g_Minigame.minigameControlStruct[0].characterIndex[i], 2);
            if (g_Minigame._1CB1[i] < 0xFFFE) {
                g_Minigame._1CB1[i]++;
            } else {
                g_Minigame._1CB1[i] = 0xFF;
            }
            return;
        }
    }
}

// .text:0x001430D0 size:0x288 mapped:0x80782164
void pP_SpawnProjectile(int arg, int owner) {
    PPObject* obj;
    int j;

    for (j = 0; j < PP_OBJECT_COUNT; j++) {
        if (PP_OBJECT(j)->state == 0) {
            break;
        }
    }
    if (j < PP_OBJECT_COUNT) {
        InMemFielder* fielder;
        f32 yOffset;
        f32 scaled;
        f32 dx;
        f32 dy;
        f32 dz;
        obj = PP_OBJECT(j);
        mm_GetPiranhaSpitPos(arg, &obj->pos);
        fielder = &g_Fielders[(s8)PP.fielderIndex[owner]];
        dx = pP_fielderStartPositions[PP.goalIndex[owner]].x - obj->pos.x;
        dy = pP_fielderStartPositions[PP.goalIndex[owner]].y - obj->pos.y;
        dz = pP_fielderStartPositions[PP.goalIndex[owner]].z - obj->pos.z;
        scaled = 0.01f * ((f32)barrelCollisionHitboxes[fielder->CharID] * charSizeMultipliers[fielder->CharID][0]);
        yOffset = lbl_3_data_21D2C[1] + scaled;
        dy += yOffset;
        obj->vel.x = dx / (f32)lbl_3_data_21E68[21];
        obj->vel.y = dy / (f32)lbl_3_data_21E68[21];
        obj->vel.z = dz / (f32)lbl_3_data_21E68[21];
        obj->state = 1;
        obj->_20 = 0;
        obj->_1C = owner;
        minigameTrail_setPoint(j, obj->pos.x, -obj->pos.y, obj->pos.z);
    }
}

// .text:0x00142DB4 size:0x31C mapped:0x80781E48
void pP_SpawnLobbedProjectile(int idx) {
    PPSpawner* sp = PP_SPAWNER(idx);
    PPObject* obj;
    int j;

    for (j = 0; j < PP_OBJECT_COUNT; j++) {
        if (PP_OBJECT(j)->state == 0) {
            break;
        }
    }
    if (j < PP_OBJECT_COUNT) {
        InMemFielder* fielder;
        f32 yOffset;
        f32 scaled;
        f32 dx;
        f32 dy;
        f32 dz;
        obj = PP_OBJECT(j);
        if (sp->isBig != 0) {
            obj->pos.x = pP_spawnerPositions[idx][3].x;
            obj->pos.y = pP_spawnerPositions[idx][3].y;
            obj->pos.z = pP_spawnerPositions[idx][3].z;
        } else {
            obj->pos.x = pP_spawnerPositions[idx][2].x;
            obj->pos.y = pP_spawnerPositions[idx][2].y;
            obj->pos.z = pP_spawnerPositions[idx][2].z;
        }
        obj->_22 = sp->_35;
        fielder = &g_Fielders[sp->_34];
        obj->_1C = sp->_35;
        dx = pP_fielderStartPositions[PP.goalIndex[sp->_35]].x - obj->pos.x;
        dy = pP_fielderStartPositions[PP.goalIndex[sp->_35]].y - obj->pos.y;
        dz = pP_fielderStartPositions[PP.goalIndex[sp->_35]].z - obj->pos.z;
        scaled = 0.01f * ((f32)barrelCollisionHitboxes[fielder->CharID] * charSizeMultipliers[fielder->CharID][0]);
        yOffset = lbl_3_data_21D2C[1] + scaled;
        dy += yOffset;
        obj->vel.x = dx / (f32)lbl_3_data_21E68[22];
        obj->vel.y = dy / (f32)lbl_3_data_21E68[22];
        obj->vel.z = dz / (f32)lbl_3_data_21E68[22];
        obj->_18 = 0.0f;
        obj->state = 2;
        obj->_20 = 0;
        minigameTrail_setPoint(j, obj->pos.x, -obj->pos.y, obj->pos.z);
    }
}

// .text:0x00142CA8 size:0x10C mapped:0x80781D3C
void pP_TallyScores(void) {
    int i;
    int j;

    for (i = 0; i < PP_PLAYER_COUNT; i++) {
        for (j = 0; j < (s32)PP_SCORE_ENTRY_COUNT; j++) {
            PP.pointsA[i] += PP.scoreEntries[i][j];
            PP.scoreEntries[i][j] = 0;
        }
        PP.scoreEntryCount[i] = 0;
    }
}

// .text:0x00142C18 size:0x90 mapped:0x80781CAC
void pP_InitAI(void) {
    PPAI* players = PP.ai;
    PPAI* ai;
    s8 i;

    memset(PP.aiWork, 0, sizeof(PP.aiWork));
    i = 0;
    do {
        u8 aiStrength;
        ai = &players[i];
        aiStrength = PP.aiStrength[i];
        ai->selection = 1;
        ai->timer = RandomInt_Game_Range(pP_aiActionDelayRanges[aiStrength][0], pP_aiActionDelayRanges[aiStrength][1]);
    } while (++i < PP_PLAYER_COUNT);
}

// .text:0x001428F0 size:0x328 mapped:0x80781984
u8 pP_AIThrow(s8 slot, u8 force) {
    int index = slot;
    PPAI* players = PP.ai;
    PPAI* ai;
    s8 character;
    u8 aiStrength;
    s8 target;
    s8 found;
    s8 selection;
    s8 i;
    u8 hit;
    s8 count;
    u8 targetKind;

    found = -1;
    hit = FALSE;
    count = 0;
    ai = &players[index];
    selection = ai->selection;
    character = PP.character[slot];
    aiStrength = PP.aiStrength[slot];
    if (PP.ai[slot].timer >= 0) {
        ai->timer--;
    }
    target = PP.heldBalls[slot][0];
    if (target < 0) {
        return FALSE;
    }
    i = 0;
    do {
        if (PP.spawner[i].mode == 2) {
            count++;
            if (PP.spawner[selection].kind == 4) {
                found = i;
                break;
            }
        }
        i++;
    } while (i < PP_SPAWNER_COUNT);
    if (found < 0 && ai->timer >= 0 && !force) {
        return FALSE;
    }
    targetKind = PP.ballKind[target];
    if (!(targetKind == 5 && (count == 0 || RandomInt_Game(100) < lbl_3_data_21EC0[aiStrength]))) {
        if (count == 0) {
            return FALSE;
        }
        if (RandomInt_Game(100) < lbl_3_data_21EBC[aiStrength]) {
            hit = TRUE;
        }
        if (!hit) {
            if (PP.spawner[selection].mode == 2) {
                u8 kind = PP.spawner[selection].kind;
                if (targetKind == kind || targetKind == 5 || kind == 4) {
                    hit = TRUE;
                }
            }
        }
        if (!hit) {
            i = 0;
            do {
                if (PP.spawner[i].mode == 2) {
                    u8 kind = PP.spawner[i].kind;
                    if (targetKind == kind || targetKind == 5 || kind == 4) {
                        selection = i;
                        hit = TRUE;
                        break;
                    }
                }
                i++;
            } while (i < PP_SPAWNER_COUNT);
        }
    }
    if (hit) {
        switch (selection) {
            case 0:
                g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_A | INPUT_BUTTON_RIGHT;
                g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_A | INPUT_BUTTON_RIGHT;
                break;
            case 1:
                g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_A | INPUT_BUTTON_UP;
                g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_A | INPUT_BUTTON_UP;
                break;
            case 2:
                g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_A | INPUT_BUTTON_LEFT;
                g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_A | INPUT_BUTTON_LEFT;
                break;
        }
        ai->selection = selection;
    } else {
        g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_B;
        g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_B;
    }
    ai->timer = RandomInt_Game_Range(pP_aiActionDelayRanges[aiStrength][0], pP_aiActionDelayRanges[aiStrength][1]);
    return TRUE;
}

// .text:0x00142570 size:0x380 mapped:0x80781604
int pP_AIFramesUntilHit(s8 slot) {
    int best;
    InMemFielder* fielder;
    u8 found;
    PPObject* obj;
    int frames;
    s8 i;
    f32 speed;
    f32 dx;
    f32 dz;
    f32 reach;
    f32 dist;

    fielder = &g_Fielders[PP.fielderIndex[slot]];
    reach = pP_ballPhysicsConsts[2] + fielderHitboxesForGarlicKnockout[fielder->Weight];
    best = 10000;
    found = FALSE;
    i = 0;
    do {
        obj = PP_OBJECT(i);
        if (obj->state != 0) {
            dx = fielder->pos.x - obj->pos.x;
            dz = fielder->pos.z - obj->pos.z;
            dist = dolsqrtf2(dx * dx + dz * dz);
            if (dist < reach) {
                return 0;
            }
            dx /= dist;
            dz /= dist;
            speed = dolsqrtf2(obj->vel.x * obj->vel.x + obj->vel.z * obj->vel.z);
            if (dx * (obj->vel.x / speed) + dz * (obj->vel.z / speed) >= 0.9994f) {
                frames = (int)((dist - reach) / speed);
                if (frames < best) {
                    best = frames;
                }
                found = TRUE;
            }
        }
    } while (++i < PP_OBJECT_COUNT);
    i = 0;
    do {
        if (PP.ballState[i] == 6 && PP.ballKind[i] == 5 && slot == -1 - PP.ballTarget[i]) {
            frames = lbl_3_data_21E68[23] - PP.ballFrames[i];
            if (frames >= 0) {
                if (frames < best) {
                    best = frames;
                }
                found = TRUE;
            }
        }
    } while (++i < PP_BALL_COUNT);
    return found ? best : -1;
}

// .text:0x00142284 size:0x2EC mapped:0x80781318
void pP_UpdateAI(void) {
    int target[PP_PLAYER_COUNT];
    PPAI* ai = PP.ai;
    s8 i;

    i = 0;
    do {
        s8 character = PP.character[i];
        if (character >= 0 && character < PP_PLAYER_COUNT) {
            target[i] = pP_AIFramesUntilHit(i);
            if (PP.aiControlled[i] != 0) {
                u8 aiStrength;
                memset(&g_Minigame.aiInputs[character], 0, sizeof(InputStruct));
                aiStrength = PP.aiStrength[i];
                switch (ai[i].state) {
                    case 0:
                        if (target[i] >= 0) {
                            switch (RandomIndexFromWeights(pP_aiActionWeights[aiStrength], 4)) {
                                case 0:
                                    if (target[i] > LERPToNewRange_Float(PP.hitCount[i], 0, lbl_3_data_21E68[19], lbl_3_data_21E68[2], lbl_3_data_21E68[3]) + 3) {
                                        if (pP_AIThrow(i, FALSE)) {
                                            ai[i].state = 1;
                                        }
                                    } else {
                                        g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_DOWN;
                                        g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_DOWN;
                                        ai[i].state = 2;
                                    }
                                    break;
                                case 1:
                                    if (target[i] > lbl_3_data_21E68[2] + 3) {
                                        if (pP_AIThrow(i, FALSE)) {
                                            ai[i].state = 1;
                                        }
                                    } else {
                                        g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_DOWN;
                                        g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_DOWN;
                                        ai[i].state = 2;
                                    }
                                    break;
                                case 2:
                                    g_Minigame.aiInputs[character].newButtonInput |= INPUT_BUTTON_DOWN;
                                    g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_DOWN;
                                    ai[i].state = 2;
                                    break;
                                case 3:
                                    if (pP_AIThrow(i, TRUE)) {
                                        ai[i].state = 1;
                                    }
                                    break;
                            }
                        } else {
                            if (pP_AIThrow(i, FALSE)) {
                                ai[i].state = 1;
                            }
                        }
                        break;
                    case 1:
                        if (PP.throwDirection[i] < 0) {
                            ai[i].state = 0;
                        }
                        break;
                    case 2:
                        g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_DOWN;
                        if (PP.playerState[i] != 1) {
                            ai[i].state = 3;
                        }
                        break;
                    case 3:
                        if (target[i] >= 0) {
                            g_Minigame.aiInputs[character].buttonInput |= INPUT_BUTTON_DOWN;
                        } else {
                            ai[i].state = 4;
                        }
                        break;
                    case 4:
                        if (PP.playerState[i] != 3) {
                            ai[i].state = 0;
                        }
                        break;
                }
            }
        } else {
            target[i] = -1;
        }
        i++;
    } while (i < PP_PLAYER_COUNT);
}

// .text:0x0014225C size:0x28 mapped:0x807812F0
void pP_SetPulseTevCallback(void) {
    DOSetTevSetupCallback(pP_PulseTevCallback);
}

static inline s32 ppTexelByteOffset(s32 texel) {
    return texel * 4;
}

// .text:0x00142088 size:0x1D4 mapped:0x8078111C
void pP_InitPulseTexture(void) {
    u32 y;
    u32 x;
    u32 offset;

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            offset = ppTexelByteOffset(pP_TiledTexelIndex(x, y, 4));
            if (offset < 32) {
                pP_pulseTexels[offset + 0] = pP_pulseTexels[offset + 2] = 255;
                pP_pulseTexels[offset + 1] = pP_pulseTexels[offset + 3] = 150;
            } else {
                pP_pulseTexels[offset + 0] = pP_pulseTexels[offset + 2] = 0;
                pP_pulseTexels[offset + 1] = pP_pulseTexels[offset + 3] = 0;
            }
        }
    }
    GXInitTexObj(&pP_pulseTexObj, pP_pulseTexels, 4, 4, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_DISABLE);
    GXInitTexObjLOD(&pP_pulseTexObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_DISABLE, GX_DISABLE, GX_ANISO_1);
    lbl_3_data_266A4 = -1;
    lbl_3_bss_B7E4 = 0;
    lbl_3_bss_B7C1 = 0;
}

// .text:0x00142030 size:0x58 mapped:0x807810C4
s32 pP_TiledTexelIndex(int x, int y, s32 width) {
    return (y / 4) * 4 * width + (x / 4) * 4 * 4 + (y % 4) * 4 + x % 4;
}

static inline u8* ppPulseTexel(s32 x, s32 y, s32 width) {
    return &pP_pulseTexels[pP_TiledTexelIndex(x, y, width)];
}

// .text:0x00141F30 size:0x100 mapped:0x80780FC4
void pP_UpdatePulseTexture(void) {
    int value;
    int i;

    lbl_3_bss_B7E4 += !PauseSimulation;
    if ((lbl_3_bss_B7E4 & 1) == 0) {
        u8* tex = ppPulseTexel(0, 0, 4);
        value = tex[0];
        value += lbl_3_data_266A4 * 2;
        if (value > 255) {
            value = 255;
        } else if (value < 0) {
            value = 0;
        }
        for (i = 0; i < 32; i += 2) {
            tex[i] = value;
        }
        DCFlushRange(pP_pulseTexels, 0x40);
        if (value + lbl_3_data_266A4 * 2 > 255 || value + lbl_3_data_266A4 * 2 < 0) {
            lbl_3_data_266A4 *= -1;
        }
    }
}

// .text:0x00141C8C size:0x2A4 mapped:0x80780D20
void pP_PulseTevCallback(void* model, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, s8* nStages, s8* nCoords) {
    Mtx texMtx;
    Mtx postMtx;
    Mtx trans;

    pP_UpdatePulseTexture();
    GXLoadTexObj(&pP_pulseTexObj, *map);
    PSMTXIdentity(texMtx);
    PSMTXScale(postMtx, 0.5f, -0.5f, 0.0f);
    PSMTXTrans(trans, 0.5f, 0.5f, 1.0f);
    PSMTXConcat(trans, postMtx, postMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0 + *map * 3, GX_MTX3x4);
    GXLoadTexMtxImm(postMtx, GX_PTTEXMTX0 + *map * 3, GX_MTX3x4);
    GXSetTexCoordGen2(*coord, GX_TG_MTX3X4, GX_TG_POS, GX_TEXMTX0 + *map * 3, GX_TRUE, GX_PTTEXMTX0 + *map * 3);
    GXSetTevOrder(*stage, *coord, *map, GX_COLOR_NULL);
    GXSetTevColorIn(*stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
    GXSetTevAlphaIn(*stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_ENABLE, GX_TEVPREV);
    (*stage)++;
    (*coord)++;
    (*map)++;
    (*nStages)++;
    (*nCoords)++;
    pP_CountPulseDraws();
}

// .text:0x00141C44 size:0x48 mapped:0x80780CD8
void pP_CountPulseDraws(void) {
    lbl_3_bss_B7C1++;
    if (lbl_3_bss_B7C1 >= 6) {
        lbl_3_bss_B7C1 = 0;
        DOClearTevSetupCallback();
    }
}
