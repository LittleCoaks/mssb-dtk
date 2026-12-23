#define SQRT2_LINKAGE static
#include "game/baserunning/play_result_tracking.h"
#define REP_HEADER_DATA_FN getRepHeaderData_playResultTracking
#include "header_rep_data.h"
#include "game/ball/ball_types.h"
#include "game/baserunning/runner.h"
#include "game/baserunning/runner_types.h"
#include "game/data_only/gameplay_tables.h"
#include "game/fielding/fielder_types.h"
#include "game/match_setup/game_logic_types.h"
#include "game/pitching/pitcher_types.h"
#include "game/replay/replay_inputs.h"
#include "game/stats/at_bat_types.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "game/fielding/fielder_ai.h"

#include "game/stats/result_stats.h"
#include "game/challenge/star_missions.h"
#include "game/math/saturating_increment.h"
#include "game/match_setup/roster_init.h"


#define FIELDER_STATS(f) BatterStats_P1_P2[g_GameLogic.teamFielding][g_Fielders[f].rosterLocation]
#define FIELDING_ORDER(i) g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][i]
#define FIELDING_POSITIONS(i) BatterStats_P1_P2[team][FIELDING_ORDER(i)[0]].currentPosition

// .text:0x000795A8 size:0x1C4 mapped:0x806B863C
void adjustTotalBasesOnHit(void) {
    int base;

    if (storedInningInfo.tentativeBatterBase > 0) {
        return;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        storedInningInfo.batterResultBase = BASE_HOME_SCORING;
        storedInningInfo.tentativeBatterBase = BASE_HOME_SCORING;
        return;
    }
    if (g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
        storedInningInfo.batterResultBase = BASE_SECOND;
        storedInningInfo.tentativeBatterBase = BASE_SECOND;
        return;
    }
    if (g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
        storedInningInfo.batterResultBase = BASE_HOME_SCORING;
        storedInningInfo.tentativeBatterBase = BASE_HOME_SCORING;
        return;
    }
    if (g_Ball.ballZoneAwayFromHome <= BALL_ZONE_IF_DIRT && g_Ball.ballState != BALL_STATE_HIT) {
        if (g_Runners[RUNNER_SLOT_BATTER].currentBase == BASE_HOME) {
            base = BASE_FIRST;
        } else if (g_Runners[RUNNER_SLOT_BATTER].percentTowardsNextBase < 0.3f) {
            if (g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY &&
                0.0f == g_Runners[RUNNER_SLOT_BATTER].percentTowardsNextBase) {
                base = g_Runners[RUNNER_SLOT_BATTER].currentBase - 1;
            } else {
                base = g_Runners[RUNNER_SLOT_BATTER].currentBase;
            }
        } else {
            base = g_Runners[RUNNER_SLOT_BATTER].nextBase;
        }
        storedInningInfo.tentativeBatterBase = -base;
    }
    if (g_Runners[RUNNER_SLOT_BATTER].currentBase == -storedInningInfo.tentativeBatterBase && storedInningInfo.tentativeBatterBase != 0) {
        storedInningInfo.tentativeBatterBase *= -1;
        if ((s8)g_Runners[RUNNER_SLOT_BATTER].baseOfFailedBodyCheck == storedInningInfo.tentativeBatterBase) {
#if VERSION >= VERSION_JP // the demos turn the result into "at most first base"
            storedInningInfo.tentativeBatterBase--;
#else
            storedInningInfo.tentativeBatterBase = -1;
#endif
        }
        storedInningInfo.batterResultBase = storedInningInfo.tentativeBatterBase;
        return;
    }
#if VERSION >= VERSION_US
    if (g_Runners[RUNNER_SLOT_BATTER].currentBase - 1 == -storedInningInfo.tentativeBatterBase &&
        storedInningInfo.tentativeBatterBase != 0 &&
        (s8)g_Runners[RUNNER_SLOT_BATTER].baseOfFailedBodyCheck == (1 - storedInningInfo.tentativeBatterBase) % NUM_BASES) {
        storedInningInfo.tentativeBatterBase *= -1;
        storedInningInfo.batterResultBase = storedInningInfo.tentativeBatterBase;
        return;
    }
#endif
    if (g_Runners[RUNNER_SLOT_BATTER].currentBase != BASE_HOME) {
        storedInningInfo.batterResultBase = g_Runners[RUNNER_SLOT_BATTER].currentBase;
    }
}

// .text:0x00079414 size:0x194 mapped:0x806B84A8
void runnerResultCd_bunt(void) {
#if VERSION >= VERSION_JP
    int advanced;
    int nForced;
#endif
    int i;
    InMemRunnerType* runner;

    if (g_Ball.foulBuntStrikeoutInd) {
        storedInningInfo.playResultCode = PLAY_RESULT_CODE_FOUL_BUNT_TWO_STRIKES;
        return;
    }
    if (g_BallsStrikesOuts.storedOuts >= OUTS_PER_HALF_INNING - 1) {
        return;
    }
    if (g_RunningLogic.nOffensivePlayersAtStartOfPlay <= 1) {
        return;
    }
    if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_NONE &&
#if VERSION >= VERSION_US
        (g_Ball.ballState == BALL_STATE_HELD || g_Ball.ballState == BALL_STATE_THROWN ||
#else
        (g_Ball.ballState == BALL_STATE_THROWN ||
#endif
         g_FieldingLogic.ballHolderTargetBase >= 0 || g_FieldingLogic.runnerBeingTargettedForOut >= 0)) {
        storedInningInfo.playResultCode = PLAY_RESULT_CODE_PLAY_ONGOING;
    }
    if (storedInningInfo.playResultCode != PLAY_RESULT_CODE_PLAY_ONGOING &&
        storedInningInfo.playResultCode != PLAY_RESULT_CODE_0F) {
        return;
    }

#if VERSION >= VERSION_JP // the demos never look at force outs or at who advanced, only at the batter
    advanced = 0;
    nForced = 0;
    for (i = 1; i < RUNNER_SLOT_COUNT; i++) {
        if (g_Runners[i].forceOutCd != FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
            nForced++;
        }
    }
    for (i = 1; i < RUNNER_SLOT_COUNT; i++) {
        runner = &g_Runners[i];
        if (runner->currentBase > runner->startingBase_baseAchieved ||
            runner->runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
#if VERSION >= VERSION_US
            if (runner->currentBase == BASE_HOME_SCORING && runner->startingBase_baseAchieved == BASE_THIRD &&
                runner->runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY) {
                storedInningInfo.playResultCode = PLAY_RESULT_CODE_FIELDERS_CHOICE;
                break;
            }
#endif
            if (runner->forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
                advanced++;
            }
        } else if (runner->runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.playResultCode = PLAY_RESULT_CODE_FIELDERS_CHOICE;
            break;
        }
    }
    if (advanced != 0 && nForced == 0) {
        storedInningInfo.playResultCode = PLAY_RESULT_CODE_ALL_RUNNERS_SAFE;
    }
#else
    for (i = 1; i < RUNNER_SLOT_COUNT; i++) {
        runner = &g_Runners[i];
        if (runner->currentBase <= runner->startingBase_baseAchieved &&
            runner->runnerStatus != RUNNER_STATUS_SCORED_DURING_PLAY &&
            runner->runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.playResultCode = PLAY_RESULT_CODE_FIELDERS_CHOICE;
            break;
        }
    }
    if (g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY &&
        g_Runners[RUNNER_SLOT_BATTER].fractionalBasesRan < 1.0f) {
        storedInningInfo.playResultCode = PLAY_RESULT_CODE_ALL_RUNNERS_SAFE;
    }
#endif
}

// .text:0x00079338 size:0xDC mapped:0x806B83CC
void checkSacFlyPlayResult(void) {
    int i;

    if (g_BallsStrikesOuts.storedOuts == OUTS_PER_HALF_INNING - 1) {
        return;
    }
    if (g_BallsStrikesOuts.outs >= OUTS_PER_HALF_INNING) {
        return;
    }
    if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_NONE) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic.processErrorCode == FIELDING_ERROR_PENDING_DROPPED_FLY) {
            if (g_Ball.landingSpotZoneAwayFromHome >= BALL_ZONE_OF_SHALLOW) {
                storedInningInfo.playResultCode = PLAY_RESULT_CODE_OUTFIELD_CATCH_FOR_OUT;
            }
        }
    } else if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_OUTFIELD_CATCH_FOR_OUT &&
               g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
        for (i = 1; i < RUNNER_SLOT_COUNT; i++) {
            if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
                storedInningInfo.playResultCode = PLAY_RESULT_CODE_SAC_FLY_SCORED;
            }
        }
    }
}

// .text:0x00079040 size:0x2F8 mapped:0x806B80D4
void initialize_runnersBeingTargetedWhileBatterCanBeForcedOut(void) {
    int throwStrat;
    int runStrat;
    int frames;
    s16 base;

    if (storedInningInfo.runnersTargetedWhileBatterForceable != RUNNERS_TARGETED_UNINITIALIZED) {
        return;
    }
    if (g_Ball.fielderWBallIndex > FIELDING_POSITION_SHORTSTOP) {
        storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
    } else if (g_Runners[RUNNER_SLOT_BATTER].runnerStatus != RUNNER_STATUS_ON_FIELD || g_Runners[RUNNER_SLOT_BATTER].currentBase != BASE_HOME) {
        storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
    } else if (g_FieldingLogic.locationThrownTo == COVER_LOCATION_FIRST) {
        storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
    } else {
        frames = howManyFramesTheRunnerIsOutOfReach(RUNNER_SLOT_BATTER, TRUE, &throwStrat, &runStrat) + 10;
        if (g_Fielders[g_Ball.fielderWBallIndex].always0_ != 0) {
            frames += 20;
        }
        if (frames >= 0) {
            storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
            return;
        }
        base = g_FieldingLogic.locationThrownTo;
        storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NOT_THROWN_TO_BASE;
        if (base == COVER_LOCATION_HOME) {
            if (g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 3;
            }
            if (g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY &&
                g_Runners[RUNNER_SLOT_FROM_THIRD].timeStandingOnBase < 60) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 3;
            }
            if (g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD && g_Runners[RUNNER_SLOT_FROM_SECOND].currentBase == BASE_THIRD &&
                storedInningInfo.runnersTargetedWhileBatterForceable == 3) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 23;
            }
        } else if (base == COVER_LOCATION_THIRD) {
            if (g_Runners[RUNNER_SLOT_FROM_FIRST].runnerStatus == RUNNER_STATUS_ON_FIELD && g_Runners[RUNNER_SLOT_FROM_FIRST].currentBase == BASE_SECOND) {
                if (g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus == RUNNER_STATUS_ON_FIELD &&
                    g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                    storedInningInfo.runnersTargetedWhileBatterForceable = 123;
                } else if (g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                    storedInningInfo.runnersTargetedWhileBatterForceable = 13;
                } else if (g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                    storedInningInfo.runnersTargetedWhileBatterForceable = 12;
                } else {
                    storedInningInfo.runnersTargetedWhileBatterForceable = 1;
                }
            } else if (g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus == RUNNER_STATUS_ON_FIELD &&
                       g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 23;
            } else if (g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 3;
            } else if (g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 2;
            }
        } else if (base == COVER_LOCATION_SECOND) {
            if (g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD &&
                g_Runners[RUNNER_SLOT_FROM_FIRST].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 12;
            } else if (g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 2;
            } else if (g_Runners[RUNNER_SLOT_FROM_FIRST].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                storedInningInfo.runnersTargetedWhileBatterForceable = 1;
            }
        }
        if (storedInningInfo.runnersTargetedWhileBatterForceable == RUNNERS_TARGETED_NOT_THROWN_TO_BASE) {
            g_FieldingLogic.lastThrowingFielder = g_Ball.fielderWBallIndex;
        }
    }
}

// .text:0x00078AC4 size:0x57C mapped:0x806B7B58
void update_runnersBeingTargetedWhileBatterCanBeForcedOut(void) {
    int targeted = storedInningInfo.runnersTargetedWhileBatterForceable;
    BOOL batterSafeUnforced = FALSE;
    int i;
    u8 status;
    u8 runner2Status;
    u8 runner3Status;

    if (storedInningInfo.baserunnerTrackingState == BASERUNNER_TRACKING_NOT_STARTED && g_Ball.ballState == BALL_STATE_HELD) {
        storedInningInfo.baserunnerTrackingState = BASERUNNER_TRACKING_COMPLETE;
        if ((g_Runners[RUNNER_SLOT_BATTER].forceOutCd != FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE ||
             g_Runners[RUNNER_SLOT_BATTER].runnerStatus != RUNNER_STATUS_ON_FIELD) &&
            g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_CAUGHT && g_Ball.ballZoneAwayFromHome < BALL_ZONE_OF_SHALLOW &&
            estimatedThrowFramesBetweenTwoPoints(g_Ball.ballPosition.x, g_Ball.ballPosition.z,
                                                 base_MoundCoordinates[COVER_LOCATION_FIRST].x, base_MoundCoordinates[COVER_LOCATION_FIRST].z) + 75 <
                g_Runners[RUNNER_SLOT_BATTER].framesToNextBase) {
            storedInningInfo.baserunnerTrackingState = BASERUNNER_TRACKING_WAITING;
        }
    } else if (storedInningInfo.baserunnerTrackingState == BASERUNNER_TRACKING_NOT_STARTED && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR &&
               g_Ball.ballState != BALL_STATE_HELD && g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_ON_FIELD &&
               g_Runners[RUNNER_SLOT_BATTER].currentBase >= 1) {
        storedInningInfo.baserunnerTrackingState = BASERUNNER_TRACKING_COMPLETE;
    }

    if (storedInningInfo.baserunnerTrackingState == BASERUNNER_TRACKING_WAITING) {
        for (i = 1; i < RUNNER_SLOT_COUNT; i++) {
            if (g_Runners[i].baseStandingOn >= 0 ||
                g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
                storedInningInfo.runnerForcedCd[i - 1] = RUNNER_FORCE_CODE_REACHED_NEXT_BASE;
            }
        }
        for (i = 0; i < 3; i++) {
            if (storedInningInfo.runnerForcedCd[i] == RUNNER_FORCE_CODE_FORCED_TO_ADVANCE) {
                break;
            }
        }
        if (i >= 3) {
            storedInningInfo.baserunnerTrackingState = BASERUNNER_TRACKING_COMPLETE;
        }
    }

    if (g_Runners[RUNNER_SLOT_BATTER].forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE &&
        g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_ON_FIELD) {
        batterSafeUnforced = TRUE;
    }

    if (targeted == RUNNERS_TARGETED_NOT_THROWN_TO_BASE) {
        if (batterSafeUnforced) {
            g_FieldingLogic.processErrorCode = FIELDING_ERROR_CONFIRMED;
            storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
            g_Runners[RUNNER_SLOT_BATTER].runnerDidntReachOnError = 0;
            g_FieldingLogic.errorTypeCd = FIELDING_ERROR_TYPE_FAILED_RUNDOWN;
        }
        for (i = 0; i < RUNNER_SLOT_COUNT; i++) {
            if (g_Runners[i].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY &&
                g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
                break;
            }
        }
        return;
    }
    if (g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY && g_Runners[RUNNER_SLOT_BATTER].currentBase == BASE_HOME) {
        storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
    } else if ((u32)(targeted + 1) <= 1 || targeted == 4) {
        if (targeted == RUNNERS_TARGETED_UNINITIALIZED && g_Runners[RUNNER_SLOT_BATTER].currentBase >= 1 &&
            (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_LANDED || g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FIELDED)) {
            storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
        }
        if (storedInningInfo.runnersTargetedWhileBatterForceable == 4 && g_BallsStrikesOuts.howRunnerReachedBase == REACHED_BASE_TBD &&
            g_Runners[RUNNER_SLOT_BATTER].forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
            g_BallsStrikesOuts.howRunnerReachedBase = REACHED_BASE_FIELDERS_CHOICE_ERROR;
        }
    } else if (targeted >= 100) {
        if ((status = g_Runners[RUNNER_SLOT_FROM_FIRST].runnerStatus) == RUNNER_STATUS_OUT_DURING_PLAY ||
            (runner2Status = g_Runners[RUNNER_SLOT_FROM_SECOND].runnerStatus) == RUNNER_STATUS_OUT_DURING_PLAY ||
            (runner3Status = g_Runners[RUNNER_SLOT_FROM_THIRD].runnerStatus) == RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
        } else if (g_Runners[RUNNER_SLOT_FROM_FIRST].baseStandingOn >= 0 && status != RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = 23;
        } else if (g_Runners[RUNNER_SLOT_FROM_SECOND].baseStandingOn >= 0 && runner2Status != RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = 13;
        } else if (g_Runners[RUNNER_SLOT_FROM_THIRD].baseStandingOn >= 0 && runner3Status != RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = 12;
        }
    } else if (targeted >= 10) {
        if (g_Runners[targeted / 10].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY ||
            g_Runners[targeted % 10].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
        } else if (g_Runners[targeted / 10].baseStandingOn >= 0 &&
                   g_Runners[targeted / 10].runnerStatus != RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = targeted % 10;
        } else if (g_Runners[targeted % 10].baseStandingOn >= 0 &&
                   g_Runners[targeted % 10].runnerStatus != RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = targeted / 10;
        }
    } else {
        status = g_Runners[targeted].runnerStatus;
        if (status == RUNNER_STATUS_OUT_DURING_PLAY) {
            storedInningInfo.runnersTargetedWhileBatterForceable = RUNNERS_TARGETED_NONE;
        }
        if (((g_Runners[targeted].baseStandingOn >= 0 && status == RUNNER_STATUS_ON_FIELD) ||
             status == RUNNER_STATUS_SCORED_DURING_PLAY) &&
            batterSafeUnforced) {
            storedInningInfo.runnersTargetedWhileBatterForceable = 4;
        }
    }
}

// .text:0x00078730 size:0x394 mapped:0x806B77C4
void monitorForErrors(void) {
    int target;
    int idx;
    u8 error;
    s16 contact;

    if (g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_NONE) {
        if (g_FieldingLogic.pickoffTargetStatus != PICKOFF_TARGET_STATUS_ONGOING) {
            return;
        }
        if (g_FieldingLogic.runnerTargetedOnThrowDuringSteal < 0 && g_Ball.framesSinceHit > 160) {
            g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_NONE;
            return;
        }
        if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_PICKOFF &&
            g_FieldingLogic.runnerTargetedOnThrowDuringSteal >= 0) {
            target = g_FieldingLogic.runnerTargetedOnThrowDuringSteal;
            if (target <= 3) {
                if (g_Ball.looseThrowState == LOOSE_THROW_STATE_PASSED_TARGET) {
                    g_FieldingLogic.runnerTargetedOnThrowDuringSteal += 4;
                }
            } else if (target <= 7) {
                idx = target - 4;
                if (g_Runners[idx].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_PICKED_OFF_RUNNER_ADVANCED;
                    return;
                }
                if (g_Runners[idx].baseStandingOn >= idx + 1) {
                    g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_PICKED_OFF_RUNNER_ADVANCED;
                    return;
                }
            }
        }
        if (g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_STEAL) {
            return;
        }
        if (g_FieldingLogic.runnerTargetedOnThrowDuringSteal < 0) {
            return;
        }
        target = g_FieldingLogic.runnerTargetedOnThrowDuringSteal;
        if (target <= 3) {
            if (target == 3) {
                g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_NONE;
                return;
            }
            if (g_Ball.looseThrowState != LOOSE_THROW_STATE_PASSED_TARGET) {
                return;
            }
            g_FieldingLogic.runnerTargetedOnThrowDuringSteal += 4;
            return;
        }
        if (target > 7) {
            return;
        }
        idx = target - 4;
        if (g_Runners[idx].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
            g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_STEALING_RUNNER_ADVANCED;
            return;
        }
        if (g_Runners[idx].baseStandingOn >= idx + 2) {
            g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_STEALING_RUNNER_ADVANCED;
            return;
        }
        return;
    }

    error = g_FieldingLogic.processErrorCode;
    if (error == FIELDING_ERROR_CONFIRMED && g_Runners[RUNNER_SLOT_BATTER].currentBase >= 1) {
        g_BallsStrikesOuts.howRunnerReachedBase = REACHED_BASE_ON_ERROR;
        return;
    }
    if ((error == FIELDING_ERROR_PENDING_DROPPED_FLY || error == FIELDING_ERROR_PENDING_GROUNDBALL) &&
        g_Ball.lineDriveThroughPitcherInd == 0 && (s8)g_FieldingLogic.const_neg1 < 0 &&
        g_FieldingLogic.always0_suppressErrorInd == 0 && (contact = g_Ball.AtBat_ContactResult) != BALL_RESULT_TYPE_IN_AIR &&
        g_Ball.deadBallReason == DEAD_BALL_REASON_NONE) {
        if ((g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_ON_FIELD && g_Runners[RUNNER_SLOT_BATTER].fractionalBasesRan >= 1.0f) ||
            g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
            if (error == FIELDING_ERROR_PENDING_DROPPED_FLY) {
                g_FieldingLogic.errorTypeCd = FIELDING_ERROR_TYPE_DROPPED_FLY;
            } else {
                g_FieldingLogic.errorTypeCd = FIELDING_ERROR_TYPE_GROUNDBALL;
            }
            g_FieldingLogic.processErrorCode = FIELDING_ERROR_CONFIRMED;
            g_Runners[RUNNER_SLOT_BATTER].runnerDidntReachOnError = 0;
        }
        if (g_Runners[RUNNER_SLOT_BATTER].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY &&
            (g_Runners[RUNNER_SLOT_BATTER].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE || contact == BALL_RESULT_TYPE_CAUGHT)) {
            g_FieldingLogic.processErrorCode = FIELDING_ERROR_NONE;
        }
    }
    if (g_FieldingLogic.processErrorCode >= FIELDING_ERROR_PENDING_LATE_THROW_R0 && g_FieldingLogic.processErrorCode <= 7) {
        if ((g_Runners[g_FieldingLogic.processErrorCode - FIELDING_ERROR_PENDING_LATE_THROW_R0].runnerStatus == RUNNER_STATUS_ON_FIELD && g_Runners[g_FieldingLogic.processErrorCode - FIELDING_ERROR_PENDING_LATE_THROW_R0].baseStandingOn >= 0 &&
             g_Runners[g_FieldingLogic.processErrorCode - FIELDING_ERROR_PENDING_LATE_THROW_R0].forceOutCd <= FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) ||
            g_Runners[g_FieldingLogic.processErrorCode - FIELDING_ERROR_PENDING_LATE_THROW_R0].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
            g_FieldingLogic.processErrorCode = FIELDING_ERROR_CONFIRMED;
            g_Runners[RUNNER_SLOT_BATTER].runnerDidntReachOnError = 0;
            g_FieldingLogic.errorTypeCd = FIELDING_ERROR_TYPE_FAILED_RUNDOWN;
        }
        if (g_Runners[g_FieldingLogic.processErrorCode - FIELDING_ERROR_PENDING_LATE_THROW_R0].runnerStatus ==
            RUNNER_STATUS_OUT_DURING_PLAY) {
            g_FieldingLogic.processErrorCode = FIELDING_ERROR_NONE;
        }
    }
    if (g_FieldingLogic.processErrorCode != FIELDING_ERROR_CONFIRMED) {
        return;
    }
    if (g_BallsStrikesOuts.storedOuts != OUTS_PER_HALF_INNING - 1) {
        return;
    }
    g_Runners[RUNNER_SLOT_BATTER].runnerDidntReachOnError = 0;
    g_Runners[RUNNER_SLOT_FROM_FIRST].runnerDidntReachOnError = 0;
    g_Runners[RUNNER_SLOT_FROM_SECOND].runnerDidntReachOnError = 0;
    g_Runners[RUNNER_SLOT_FROM_THIRD].runnerDidntReachOnError = 0;
}

// .text:0x00078574 size:0x1BC mapped:0x806B7608
void checkForLateThrowError(int throwingFielder) {
    int late = FALSE;
    int runner;
    int frames;

    if (g_FieldingLogic.runnerTargetedOnThrowDuringSteal == -1) {
        if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_PICKOFF) {
            if (g_Runners[g_FieldingLogic.locationThrownTo].runnerStatus != RUNNER_STATUS_ON_FIELD) {
                g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_NONE;
                return;
            }
            g_FieldingLogic.runnerTargetedOnThrowDuringSteal = g_FieldingLogic.locationThrownTo;
        }
        if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_STEAL) {
            runner = (g_FieldingLogic.locationThrownTo + 3) & 3;
            if (g_Runners[runner].runnerStatus != RUNNER_STATUS_ON_FIELD) {
                g_FieldingLogic.pickoffTargetStatus = PICKOFF_TARGET_STATUS_NONE;
                return;
            }
            g_FieldingLogic.runnerTargetedOnThrowDuringSteal = runner;
        }
    }
    if (g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_NONE || g_Ball.numberOfThrowsDuringPlay > 1 ||
        g_FieldingLogic.locationThrownTo < 0 || g_FieldingLogic.locationThrownTo > COVER_LOCATION_THIRD) {
        return;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
        return;
    }
    if ((s8)storedInningInfo.batterResultBase >= 1) {
        return;
    }
    if (g_Ball.ballZoneAwayFromHome >= BALL_ZONE_OF_SHALLOW) {
        return;
    }
    if (g_BallsStrikesOuts.outs > g_BallsStrikesOuts.storedOuts) {
        return;
    }
    runner = (g_FieldingLogic.locationThrownTo + 3) & 3;
    if (g_Runners[runner].runnerStatus != RUNNER_STATUS_ON_FIELD) {
        return;
    }
    frames = g_Ball.framesUntilThrowReachesDest + 15;
    if (g_Runners[runner].forceOutCd == FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
        if (g_FieldingLogic.locationThrownTo != g_Runners[runner].baseRunningTowards) {
            return;
        }
        if (g_FieldingLogic.locationThrownTo == g_Runners[runner].currentBase) {
            return;
        }
        frames += 30;
    }
    if (frames < g_Runners[runner].framesToNextBase) {
        late = TRUE;
    }
    if (late) {
        g_FieldingLogic.lastThrowingFielder = throwingFielder;
        g_FieldingLogic.processErrorCode = runner + FIELDING_ERROR_PENDING_LATE_THROW_R0;
    }
}

// .text:0x00077914 size:0xC60 mapped:0x806B69A8
void postPlayTrackStats(void) {
    int pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0];
    StatisticsPitcher* pitcherStats = &PitcherStats_P1_P2[g_GameLogic.teamFielding][pitcher];
    s16 result = AT_BAT_RESULT_NONE;
    int fielder = -1;
    int rbis = 0;
    u8 end;
    s8 base;
    int team;
    int i;
    int k;

    if (g_Stats.replayInd != 0) {
        return;
    }
    if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_FOUL && !g_Ball.foulBuntStrikeoutInd) {
        return;
    }

    if (g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_NONE &&
        g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_UNUSED_4) {
        steal_pickoff_incrementSteal_runsStats();
        StatsScreenScores.scores[g_GameLogic.teamBatting].byInning[g_Scores.Inning - 1] =
            g_Scores.scores[g_GameLogic.battingTeamIsHome].byInning[g_Scores.Inning - 1];
        StatsScreenScores.scores[g_GameLogic.teamBatting].total =
            g_Scores.scores[g_GameLogic.battingTeamIsHome].total;
        StatsScreenScores.hits[g_GameLogic.teamBatting].byInning[g_Scores.Inning - 1] =
            g_Scores.hits[g_GameLogic.battingTeamIsHome].byInning[g_Scores.Inning - 1];
        StatsScreenScores.hits[g_GameLogic.teamBatting].total =
            g_Scores.hits[g_GameLogic.battingTeamIsHome].total;
        StatsScreenScores.stealsAgainst[g_GameLogic.teamBatting] =
            g_Scores.stealSuccesses[g_GameLogic.battingTeamIsHome];
        StatsScreenScores.stealsAgainst[g_GameLogic.teamFielding] =
            g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome];

        if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_STEAL) {
            if (g_FieldingLogic.runnerTargetedOnThrowDuringSteal != 0) {
                if (FIELDER_STATS(FIELDING_POSITION_CATCHER).fielder_playsInvolvedIn < 0xFE) {
                    FIELDER_STATS(FIELDING_POSITION_CATCHER).fielder_playsInvolvedIn++;
                } else {
                    FIELDER_STATS(FIELDING_POSITION_CATCHER).fielder_playsInvolvedIn = 0xFF;
                }
            }
            if (g_FieldingLogic.pickoffTargetStatus == PICKOFF_TARGET_STATUS_STEALING_RUNNER_ADVANCED) {
                if (g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome] < 0xFE) {
                    g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome]++;
                } else {
                    g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome] = 0xFF;
                }
                if (FIELDER_STATS(FIELDING_POSITION_CATCHER).runnersAdvancedAgainst < 0xFE) {
                    FIELDER_STATS(FIELDING_POSITION_CATCHER).runnersAdvancedAgainst++;
                } else {
                    FIELDER_STATS(FIELDING_POSITION_CATCHER).runnersAdvancedAgainst = 0xFF;
                }
            }
        }
        if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_PICKOFF) {
            if (g_FieldingLogic.runnerTargetedOnThrowDuringSteal != 0) {
                if (FIELDER_STATS(FIELDING_POSITION_PITCHER).fielder_playsInvolvedIn < 0xFE) {
                    FIELDER_STATS(FIELDING_POSITION_PITCHER).fielder_playsInvolvedIn++;
                } else {
                    FIELDER_STATS(FIELDING_POSITION_PITCHER).fielder_playsInvolvedIn = 0xFF;
                }
            }
            if (g_FieldingLogic.pickoffTargetStatus == PICKOFF_TARGET_STATUS_STEALING_RUNNER_ADVANCED) {
                if (g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome] < 0xFE) {
                    g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome]++;
                } else {
                    g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome] = 0xFF;
                }
                if (FIELDER_STATS(FIELDING_POSITION_PITCHER).runnersAdvancedAgainst < 0xFE) {
                    FIELDER_STATS(FIELDING_POSITION_PITCHER).runnersAdvancedAgainst++;
                } else {
                    FIELDER_STATS(FIELDING_POSITION_PITCHER).runnersAdvancedAgainst = 0xFF;
                }
            }
        }
        if (g_Pitcher.strikeOutOrWalk != AT_BAT_END_STRIKEOUT && g_Pitcher.strikeOutOrWalk != AT_BAT_END_WALK) {
            if (g_BallsStrikesOuts.outs > g_BallsStrikesOuts.storedOuts) {
                if (pitcherStats->outsAsPitcher < 0xFF - g_BallsStrikesOuts.outs - g_BallsStrikesOuts.storedOuts) {
                    pitcherStats->outsAsPitcher += g_BallsStrikesOuts.outs - g_BallsStrikesOuts.storedOuts;
                } else {
                    pitcherStats->outsAsPitcher = 0xFF;
                }
                if (g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total >
                    g_Scores.scores[g_GameLogic.battingTeamIsHome].total) {
                    pitchingInfo_A_H[g_GameLogic.fieldingTeamIsHome][pitcher].outsWhileLeading +=
                        g_BallsStrikesOuts.outs - g_BallsStrikesOuts.storedOuts;
                }
            }
            storedInningInfo.rbisWaitingToBeAddedToScore = 0;
            // The at-bat goes on, so skip recording its result.
            goto updatePositions;
        }
    }

    end = g_Pitcher.strikeOutOrWalk;
    if (end == AT_BAT_END_STRIKEOUT || storedInningInfo.playResultCode == PLAY_RESULT_CODE_FOUL_BUNT_TWO_STRIKES) {
        result = AT_BAT_RESULT_STRIKEOUT;
        if (storedInningInfo.consecutiveStrikeouts[g_GameLogic.fieldingTeamIsHome] < 0xFE) {
            storedInningInfo.consecutiveStrikeouts[g_GameLogic.fieldingTeamIsHome]++;
        } else {
            storedInningInfo.consecutiveStrikeouts[g_GameLogic.fieldingTeamIsHome] = 0xFF;
        }
    } else {
        storedInningInfo.consecutiveStrikeouts[g_GameLogic.fieldingTeamIsHome] = 0;
        if (end == AT_BAT_END_WALK) {
            result = AT_BAT_RESULT_WALK;
            if (storedInningInfo.consecutiveWalks < 0xFE) {
                storedInningInfo.consecutiveWalks++;
            } else {
                storedInningInfo.consecutiveWalks = 0xFF;
            }
            if (storedInningInfo.consecutiveWalksOrHBP < 0xFE) {
                storedInningInfo.consecutiveWalksOrHBP++;
            } else {
                storedInningInfo.consecutiveWalksOrHBP = 0xFF;
            }
        } else {
            storedInningInfo.consecutiveWalks = 0;
            if (end == AT_BAT_END_HIT_BY_PITCH) {
                result = AT_BAT_RESULT_HIT_BY_PITCH;
                if (storedInningInfo.consecutiveHBP < 0xFE) {
                    storedInningInfo.consecutiveHBP++;
                } else {
                    storedInningInfo.consecutiveHBP = 0xFF;
                }
                if (storedInningInfo.consecutiveWalksOrHBP < 0xFE) {
                    storedInningInfo.consecutiveWalksOrHBP++;
                } else {
                    storedInningInfo.consecutiveWalksOrHBP = 0xFF;
                }
            } else {
                storedInningInfo.consecutiveHBP = 0;
                storedInningInfo.consecutiveWalksOrHBP = 0;
                if (g_Ball.fielderWithBallIndexStored2 == FIELDING_POSITION_NONE) {
                    if (g_Ball.fielderWithBallIndexStored >= 0) {
                        g_Ball.fielderWithBallIndexStored2 = g_Ball.fielderWithBallIndexStored;
                    } else if (g_Ball.ballZoneAwayFromHome >= BALL_ZONE_OF_SHALLOW) {
                        if (g_Ball.ballAngleFromHome < 0x340) {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_RIGHT_FIELD;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_RIGHT_FIELD;
                        } else if (g_Ball.ballAngleFromHome < 0x4C0) {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_CENTER_FIELD;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_CENTER_FIELD;
                        } else {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_LEFT_FIELD;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_LEFT_FIELD;
                        }
                    } else {
                        if (g_Ball.ballPosition.z < 8.0f) {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_CATCHER;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_CATCHER;
                        }
                        if (g_Ball.ballAngleFromHome < 0x300) {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_FIRST_BASE;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_FIRST_BASE;
                        } else if (g_Ball.ballAngleFromHome < 0x400) {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_SECOND_BASE;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_SECOND_BASE;
                        } else if (g_Ball.ballAngleFromHome < 0x500) {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_SHORTSTOP;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_SHORTSTOP;
                        } else {
                            g_Ball.fielderWithBallIndexStored = FIELDING_POSITION_THIRD_BASE;
                            g_Ball.fielderWithBallIndexStored2 = FIELDING_POSITION_THIRD_BASE;
                        }
                    }
                }
                if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_SAC_FLY_SCORED) {
                    result = AT_BAT_RESULT_SAC_FLY;
#if VERSION >= VERSION_JP // the demos also count it when the play result is still open
                } else if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_ALL_RUNNERS_SAFE) {
#else
                } else if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_ALL_RUNNERS_SAFE ||
                           storedInningInfo.playResultCode == PLAY_RESULT_CODE_PLAY_ONGOING) {
#endif
                    result = AT_BAT_RESULT_BUNT;
                } else if (g_FieldingLogic.processErrorCode == FIELDING_ERROR_CONFIRMED) {
                    fielder = g_FieldingLogic.lastThrowingFielder;
                    result = AT_BAT_RESULT_ERROR;
                } else if (storedInningInfo.runnersTargetedWhileBatterForceable ==
                               RUNNERS_TARGETED_NOT_THROWN_TO_BASE &&
                           g_Runners[RUNNER_SLOT_BATTER].forceOutCd != FORCE_OUT_TYPE_OUT_ON_FORCE) {
                    fielder = g_FieldingLogic.lastThrowingFielder;
                    result = AT_BAT_RESULT_ERROR;
                } else if (storedInningInfo.runnersTargetedWhileBatterForceable > 0) {
                    result = AT_BAT_RESULT_FIELDERS_CHOICE;
                } else if ((s8)storedInningInfo.batterResultBase >= 1) {
                    base = storedInningInfo.batterResultBase;
                    result = base + (AT_BAT_RESULT_SINGLE - 1);
                    if (base <= BASE_THIRD) {
                        fielder = g_Ball.fielderWithBallIndexStored2;
                    }
                    g_Scores.hits[g_GameLogic.battingTeamIsHome].byInning[g_Scores.Inning - 1]++;
                    g_Scores.hits[g_GameLogic.battingTeamIsHome].total++;
                    if (base >= BASE_HOME_SCORING && g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
                        if (storedInningInfo.consecutiveHits < 0xFE) {
                            storedInningInfo.consecutiveHits++;
                        } else {
                            storedInningInfo.consecutiveHits = 0xFF;
                        }
                    } else {
                        storedInningInfo.consecutiveHits = 0;
                    }
                } else if (storedInningInfo.nRunnersForcedOut >= 2) {
                    result = AT_BAT_RESULT_DOUBLE_PLAY;
                } else if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT ||
                           g_FieldingLogic.infieldFlyIndicator == 2) {
                    if (g_Ball.fieldedTerritory == FIELDED_TERRITORY_FOUL) {
                        result = AT_BAT_RESULT_CAUGHT_FOUL;
                    } else if (g_Ball.Hit_VerticalAngle > 160) {
                        result = AT_BAT_RESULT_CAUGHT;
                    } else {
                        result = AT_BAT_RESULT_CAUGHT_LINE_DRIVE;
                    }
                    fielder = g_Ball.fielderWithBallIndexStored2;
                } else {
                    result = AT_BAT_RESULT_OUT;
                    fielder = g_Ball.fielderWithBallIndexStored2;
                }
            }
        }
    }

    if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_NONE) {
        return;
    }
    if ((s8)storedInningInfo.batterResultBase >= 1) {
        if (storedInningInfo.consecutiveHits2 < 0xFE) {
            storedInningInfo.consecutiveHits2++;
        } else {
            storedInningInfo.consecutiveHits2 = 0xFF;
        }
    } else {
        storedInningInfo.consecutiveHits2 = 0;
        storedInningInfo.consecutiveHits = 0;
    }
    if (result != AT_BAT_RESULT_DOUBLE_PLAY && g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_UNUSED_4) {
        rbis = storedInningInfo.rbisWaitingToBeAddedToScore;
    }
    storedInningInfo.batterIDStored = g_Batter.rosterID;
    storedInningInfo.fielderWithBallIndexStored = g_Ball.fielderWithBallIndexStored2;
    storedInningInfo.rbisWaitingToBeAddedToScoreStored = rbis;
    storedInningInfo.storedOuts = g_BallsStrikesOuts.storedOuts;
    for (i = 4; i > 0; i--) {
        storedInningInfo.atBatResultHistory[i] = storedInningInfo.atBatResultHistory[i - 1];
    }
    storedInningInfo.atBatResultHistory[0] = result;
    if (result == AT_BAT_RESULT_STRIKEOUT || (u16)(result - AT_BAT_RESULT_OUT) <= 2 ||
        result == AT_BAT_RESULT_DOUBLE_PLAY || result == AT_BAT_RESULT_CAUGHT_FOUL) {
        storedInningInfo.consecutiveABsWithOuts[g_GameLogic.battingTeamIsHome]++;
    } else {
        storedInningInfo.consecutiveABsWithOuts[g_GameLogic.battingTeamIsHome] = 0;
    }
    SATURATING_INCREMENT(storedInningInfo.pitching[g_GameLogic.fieldingTeamIsHome].nABs);
    updateStatsBasedOnABResult(g_Batter.rosterID, result, fielder, rbis);
    g_Stats.prevAtBatResult = result;
    if (g_RunningLogic.runnersInScoringPosition != 0) {
        storedInningInfo.lastAtBatHadRunnerInScoringPosition[g_GameLogic.battingTeamIsHome]
                            [g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome]] = 1;
    } else {
        storedInningInfo.lastAtBatHadRunnerInScoringPosition[g_GameLogic.battingTeamIsHome]
                            [g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome]] = 0;
    }

updatePositions: // goto: skips the at-bat result; a wrapping if does not match
    team = g_GameLogic.teamFielding;
    for (i = 0; i <= 9; i++) {
        for (k = 0; k < 8; k++) {
            if (FIELDING_POSITIONS(i)[k] != 0) {
                break;
            }
        }
        if (k < 8) {
            continue;
        }
        if (i == 0) {
            FIELDING_POSITIONS(i)[0] = 1;
            continue;
        }
        switch (FIELDING_ORDER(i)[1]) {
            case FIELDING_POSITION_PITCHER:
                FIELDING_POSITIONS(i)[0] = 1;
                break;
            case FIELDING_POSITION_CATCHER:
                FIELDING_POSITIONS(i)[1] = 1;
                break;
            case FIELDING_POSITION_FIRST_BASE:
                FIELDING_POSITIONS(i)[2] = 1;
                break;
            case FIELDING_POSITION_SECOND_BASE:
                FIELDING_POSITIONS(i)[3] = 1;
                break;
            case FIELDING_POSITION_THIRD_BASE:
                FIELDING_POSITIONS(i)[4] = 1;
                break;
            case FIELDING_POSITION_SHORTSTOP:
                FIELDING_POSITIONS(i)[5] = 1;
                break;
            case FIELDING_POSITION_LEFT_FIELD:
            case FIELDING_POSITION_CENTER_FIELD:
            case FIELDING_POSITION_RIGHT_FIELD:
                FIELDING_POSITIONS(i)[6] = 1;
                break;
            case LINEUP_POSITION_DH:
                FIELDING_POSITIONS(i)[7] = 1;
                break;
        }
    }
    if (g_FieldingLogic.bigPlayFielderIndex >= 0) {
        if (FIELDER_STATS(g_FieldingLogic.bigPlayFielderIndex).BigPlays < 0xFE) {
            FIELDER_STATS(g_FieldingLogic.bigPlayFielderIndex).BigPlays++;
        } else {
            FIELDER_STATS(g_FieldingLogic.bigPlayFielderIndex).BigPlays = 0xFF;
        }
    }
    if (!g_d_GameSettings.exhibitionMatchInd) {
        starMissionsOffensive_StarChange_DoublePlay(result, rbis);
    }
}
