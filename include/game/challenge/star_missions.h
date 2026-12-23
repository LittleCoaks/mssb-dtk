#ifndef __GAME_CHALLENGE_STAR_MISSIONS_H_
#define __GAME_CHALLENGE_STAR_MISSIONS_H_

#include "mssbTypes.h"
#include "game/challenge/scout_state.h"

#define AFTER_ACTION_CATCH(id) US_JP_DEMO(id, id, (id) - 1) // the demos lack the entry before these

// First argument of starMissionsQuantityBased: the fielding / running event being counted.
typedef enum _STAR_MISSION_EVENT {
    STAR_MISSION_EVENT_NOTE_BLOCK_HIT = 0,
    STAR_MISSION_EVENT_BALL_FIELDED = 1,
    STAR_MISSION_EVENT_BIG_PLAY = 2,
#if VERSION >= VERSION_JP // the demos do not count catches made with a dive
    STAR_MISSION_EVENT_ACTION_CATCH = 3,
#endif
    STAR_MISSION_EVENT_CATCH_ANIM_6 = AFTER_ACTION_CATCH(4),
    STAR_MISSION_EVENT_CATCH_ANIM_5 = AFTER_ACTION_CATCH(5),
    STAR_MISSION_EVENT_TAG = AFTER_ACTION_CATCH(6),
    STAR_MISSION_EVENT_CHEMISTRY_THROW = AFTER_ACTION_CATCH(7),
    STAR_MISSION_EVENT_LASER_THROW_OUT = AFTER_ACTION_CATCH(8),
    STAR_MISSION_EVENT_HANDLED_BALL_NO_THROW = AFTER_ACTION_CATCH(9),
    STAR_MISSION_EVENT_STOLEN_BASE = AFTER_ACTION_CATCH(10),
    STAR_MISSION_EVENT_RUN_SCORED = AFTER_ACTION_CATCH(11),
    STAR_MISSION_EVENT_BODY_CHECK = AFTER_ACTION_CATCH(12),
} STAR_MISSION_EVENT;

// First argument of starMissionsMinigamesSpecialAction, named after the minigame that reports it.
typedef enum _STAR_MISSION_MINIGAME_EVENT {
    STAR_MISSION_MINIGAME_EVENT_BOBOMB_DERBY_HIT = 0,
    STAR_MISSION_MINIGAME_EVENT_WALL_BALL_NOTE_BLOCKS = 1,
    STAR_MISSION_MINIGAME_EVENT_BARREL_BATTER_BARRELS = 2,
    STAR_MISSION_MINIGAME_EVENT_CHAIN_CHOMP_SPRINT = 3,
    STAR_MISSION_MINIGAME_EVENT_PIRANHA_PANIC = 5,
    STAR_MISSION_MINIGAME_EVENT_UNKNOWN_6 = 6,
    STAR_MISSION_MINIGAME_EVENT_TOY_FIELD = 7,
} STAR_MISSION_MINIGAME_EVENT;

void starMissionsQuantityBased(E(int, STAR_MISSION_EVENT) missionType, int rosterLocation);
void challenge_postPitchStarMissionTracking(void);
void starMissionsOffensive_StarChange_DoublePlay(int result, int rbis);
void starMissionsWholeGame(void);
#if VERSION < VERSION_JP // only the demos have these two
void fn_3_160A1C(void);
void fn_3_160964(void);
#endif
void recruitWholeTeamAfterMercy(void);
BOOL anyScoutPairIncomplete(void);
BOOL isScoutTargetFlagAvailable(void);
BOOL anyScoutFlagIncomplete(void);
void snapshotScoutFlagProgress(void);
void assignScoutFlagRewardRandom(void);
void assignScoutFlagRewardToTarget(void);
void applyScoutFlagRewards(void);
void awardScoutFlagsSequential(void);
void scoutFlag_checkMissionSuccess(void);
void clearScoutState(void);
void resetScoutChanceTier_duplicate(void);
void resetScoutChanceTier(void);
BOOL shouldScoutMissionBeEnabled(E(int, SCOUT_MISSION) mission);
BOOL decideScoutFlagMission(void);
void practice_updatePropModels(void);

void starMissionsMinigamesTotalPoints(void);
void starMissionsMinigamesSpecialAction(E(int, STAR_MISSION_MINIGAME_EVENT) missionType, int points, int barrelsHit);

#endif // !__GAME_CHALLENGE_STAR_MISSIONS_H_
