#define SQRT2_LINKAGE static
#include "main/challenge/challenge_progress.h"
#include "main/system/sub.h"
#include "game/challenge/star_mission_data.h"
#include "game/UnknownHomes_Game.h"

ScoutMission scoutMissionTable[13] = {
    /*  0 */ {{0, 0, 0, 0}, {0, 0, 0, 0}, 0, {0, 0, 0, 0}, 0, 0},
    /*  1 */ {{40, 30, 30, 30}, {20, 20, 20, 20}, 0, {1, 1, 0, 0}, 1, 0},
    /*  2 */ {{20, 20, 10, 10}, {20, 20, 20, 20}, 1, {1, 1, 1, 0}, 1, 0},
    /*  3 */ {{25, 30, 40, 50}, {10, 10, 10, 10}, 1, {3, 0, 0, 0}, 1, 0},
    /*  4 */ {{0, 10, 20, 30}, {0, 5, 10, 15}, 1, {4, 0, 0, 0}, 1, 0},
    /*  5 */ {{5, 10, 20, 30}, {5, 5, 10, 15}, 1, {3, 0, 0, 0}, 1, 0},
    /*  6 */ {{0, 10, 20, 30}, {0, 5, 10, 10}, 1, {3, 0, 0, 0}, 1, 0},
    /*  7 */ {{30, 30, 30, 30}, {10, 10, 10, 10}, 1, {2, 0, 0, 0}, 1, 0},
    /*  8 */ {{20, 20, 20, 20}, {10, 10, 10, 10}, 1, {3, 0, 0, 0}, 0, 0},
    /*  9 */ {{0, 10, 20, 30}, {0, 0, 0, 0}, 1, {2, 0, 0, 0}, 0, 0},
    /* 10 */ {{0, 10, 20, 30}, {0, 0, 0, 0}, 1, {2, 0, 0, 0}, 0, 0},
    /* 11 */ {{5, 10, 20, 30}, {0, 0, 0, 0}, 1, {2, 0, 0, 0}, 0, 0},
    /* 12 */ {{100, 100, 100, 100}, {0, 0, 0, 0}, 1, {3, 0, 0, 0}, 0, 0},
};

ScoutFlagTable scoutFlagTables[55] = {
    /*  0 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN, 1, 0, {{0, 3, 3, 3, 3, 0}, {0, 3, 4, 4, 3, 0}, {0, 4, 4, 4, 4, 0}, {0, 5, 5, 5, 5, 0}}},
    /*  1 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN, 2, 0, {{0, 2, 2, 2, 2, 0}, {0, 2, 3, 3, 2, 0}, {0, 3, 3, 3, 3, 0}, {0, 4, 4, 4, 4, 0}}},
    /*  2 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN, 3, 0, {{3, 3, 3, 0, 2, 0}, {4, 4, 4, 0, 3, 0}, {4, 4, 4, 0, 4, 0}, {5, 5, 5, 0, 5, 0}}},
    /*  3 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN, 0, 0, {{1, 1, 1, 0, 1, 0}, {2, 2, 2, 0, 2, 0}, {3, 3, 3, 0, 3, 0}, {3, 3, 3, 0, 3, 0}}},
    /*  4 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN, 2, 0, {{3, 0, 3, 3, 3, 0}, {3, 0, 4, 4, 3, 0}, {4, 0, 4, 4, 4, 0}, {5, 0, 5, 5, 5, 0}}},
    /*  5 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN, 2, 0, {{2, 0, 2, 2, 2, 0}, {2, 0, 3, 3, 3, 0}, {3, 0, 3, 3, 3, 0}, {4, 0, 4, 4, 4, 0}}},
    /*  6 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN, 2, 0, {{3, 3, 3, 3, 0, 0}, {3, 3, 4, 4, 0, 0}, {4, 4, 4, 4, 0, 0}, {5, 5, 5, 5, 0, 0}}},
    /*  7 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 0, 0, {{2, 1, 2, 2, 0, 3}, {2, 2, 3, 3, 0, 4}, {3, 3, 3, 3, 0, 4}, {4, 4, 4, 4, 0, 5}}},
    /*  8 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 0, 0, {{2, 1, 2, 2, 0, 3}, {2, 2, 3, 3, 0, 4}, {3, 3, 3, 3, 0, 4}, {4, 4, 4, 4, 0, 5}}},
    /*  9 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN, 4, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 10 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN, 2, 0, {{3, 3, 0, 3, 3, 0}, {4, 4, 0, 4, 4, 0}, {4, 4, 0, 4, 4, 0}, {5, 5, 0, 5, 5, 0}}},
    /* 11 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN, 3, 0, {{2, 2, 0, 2, 2, 0}, {3, 3, 0, 3, 3, 0}, {3, 3, 0, 3, 3, 0}, {4, 4, 0, 4, 4, 0}}},
    /* 12 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 0, 0, {{1, 1, 1, 0, 1, 3}, {1, 1, 1, 0, 1, 4}, {2, 2, 2, 0, 2, 4}, {3, 3, 3, 0, 3, 5}}},
    /* 13 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 0, 0, {{1, 0, 1, 1, 1, 3}, {1, 0, 2, 2, 2, 4}, {3, 0, 3, 3, 3, 4}, {4, 0, 4, 4, 4, 5}}},
    /* 14 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 1, 1, {{1, 1, 0, 1, 1, 3}, {2, 2, 0, 2, 2, 4}, {2, 2, 0, 2, 2, 4}, {3, 3, 0, 3, 3, 5}}},
    /* 15 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 1, 0, {{1, 0, 2, 2, 2, 3}, {3, 0, 3, 3, 3, 4}, {3, 0, 3, 3, 3, 4}, {4, 0, 4, 4, 4, 5}}},
    /* 16 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 1, 0, {{1, 1, 1, 1, 0, 3}, {2, 2, 2, 2, 0, 4}, {3, 3, 3, 3, 0, 4}, {4, 4, 4, 4, 0, 5}}},
    /* 17 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN, 2, 0, {{1, 1, 2, 2, 0, 0}, {3, 3, 3, 3, 0, 0}, {3, 3, 3, 3, 0, 0}, {4, 4, 4, 4, 0, 0}}},
    /* 18 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 0, 0, {{0, 1, 1, 1, 1, 3}, {0, 2, 2, 2, 2, 4}, {0, 3, 3, 3, 3, 4}, {0, 4, 4, 4, 4, 5}}},
    /* 19 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 20 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 1, 1, {{1, 1, 1, 0, 1, 3}, {1, 1, 1, 0, 1, 4}, {2, 2, 2, 0, 2, 4}, {3, 3, 3, 0, 3, 5}}},
    /* 21 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 4, 0, {{0, 2, 2, 2, 2, 3}, {0, 3, 3, 3, 3, 4}, {0, 3, 3, 3, 3, 4}, {0, 4, 4, 4, 4, 5}}},
    /* 22 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 4, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 23 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 4, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 24 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 0, 0, {{0, 2, 2, 2, 2, 3}, {0, 3, 3, 3, 3, 4}, {0, 3, 3, 3, 3, 4}, {0, 4, 4, 4, 4, 5}}},
    /* 25 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 26 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 27 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 28 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 1, 0, {{2, 0, 2, 2, 2, 3}, {2, 0, 3, 3, 3, 4}, {3, 0, 3, 3, 3, 4}, {4, 0, 4, 4, 4, 5}}},
    /* 29 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 30 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 31 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 32 */ {CHALLENGE_CAPTAIN_PEACH, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 33 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 0, 0, {{2, 2, 0, 2, 2, 3}, {2, 2, 0, 2, 2, 4}, {3, 3, 0, 3, 3, 4}, {4, 4, 0, 4, 4, 5}}},
    /* 34 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 35 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 36 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 37 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 4, 0, {{1, 1, 0, 1, 1, 3}, {2, 2, 0, 2, 2, 4}, {3, 3, 0, 3, 3, 4}, {4, 4, 0, 4, 4, 5}}},
    /* 38 */ {CHALLENGE_CAPTAIN_WARIO, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 4, 0, {{1, 1, 0, 1, 1, 3}, {2, 2, 0, 2, 2, 4}, {3, 3, 0, 3, 3, 4}, {4, 4, 0, 4, 4, 5}}},
    /* 39 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 0, 0, {{1, 1, 1, 0, 1, 3}, {2, 2, 2, 0, 2, 4}, {2, 2, 2, 0, 2, 4}, {3, 3, 3, 0, 3, 5}}},
    /* 40 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 0, 0, {{1, 1, 1, 0, 1, 3}, {1, 1, 1, 0, 1, 4}, {2, 2, 2, 0, 2, 4}, {2, 2, 2, 0, 2, 5}}},
    /* 41 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 1, 1, {{1, 1, 1, 0, 1, 3}, {2, 2, 2, 0, 2, 4}, {2, 2, 2, 0, 2, 4}, {3, 3, 3, 0, 3, 5}}},
    /* 42 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 43 */ {CHALLENGE_CAPTAIN_DK, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 1, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 44 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 45 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 46 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 47 */ {CHALLENGE_CAPTAIN_YOSHI, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 48 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 49 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 50 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 51 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 0, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 52 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 53 */ {CHALLENGE_CAPTAIN_BOWSER, CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
    /* 54 */ {CHALLENGE_CAPTAIN_MARIO, CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN, 1, 0, {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}},
};

StarMissionRequirement starMissionRequirementsTable[32][10] = {
    { // row 0: Min
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 6, 0, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 20, STAR_MISSION_FLAG_MIN_DIFFICULTY_1 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_BOBOMB_DERBY), {0, 0}},
        {STAR_MISSION_TYPE_STAR_SWING_RBIS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUN_WITH_RBIS, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_RBIS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NO_HITTER, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUN_WITH_RBIS, 4, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
    },
    { // row 1: Luigi
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 7, 0, {0, 0}},
        {STAR_MISSION_TYPE_UNK_35, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 20, STAR_MISSION_FLAG_MIN_DIFFICULTY_1 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_BARREL_BATTER), {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_RANK, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_NONE), {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_3 | STAR_MISSION_FLAG_BOWSER_UNLOCK, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 2: Dk
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 2, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 14, 0, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STAR_SWING_RBIS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_RBI_OFF_PITCHER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_LASER_THROW_OUTS, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUN_WITH_DIDDY_AND_DIXIE_ON_BASE, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
    },
    { // row 3: Diddy
        {STAR_MISSION_TYPE_RUNS_SCORED, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 15, 0, {0, 0}},
        {STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 7, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 17, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HIT_OFF_PITCHER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_UNK_38, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 4: Peach
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 8, 0, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 9, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 5, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 30, STAR_MISSION_FLAG_MIN_DIFFICULTY_2 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_WALLBALL), {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT_AGAINST_CAPTAIN, 9, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_RECRUIT_CHARACTERS, 1, 0, {3, 0}},
    },
    { // row 5: Daisy
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 9, 0, {0, 0}},
        {STAR_MISSION_TYPE_RBIS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_UNK_52, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HITS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_DOUBLE_PLAY_WITH, 4, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 6: Yoshi
        {STAR_MISSION_TYPE_STOLEN_BASES, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 12, 0, {0, 0}},
        {STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BUNT_HITS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HITS, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 100, STAR_MISSION_FLAG_MIN_DIFFICULTY_2 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_PIRANHA_PANIC), {0, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_UNK_37, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
    },
    { // row 7: Babymario
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BEAT_BOWSERJR, 0, 0, {1, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_RBI_OFF_PITCHER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_UNK_42, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 8: Babyluigi
        {STAR_MISSION_TYPE_STOLEN_BASES, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BUNT_FORCES_IN_RUN, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STAR_CHANCES, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_UNK_54, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_STOLEN_BASES, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 9: Bowser
        {STAR_MISSION_TYPE_RBIS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 16, 0, {0, 0}},
        {STAR_MISSION_TYPE_CHARGE_HITS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STAR_SWING_RBIS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BODY_CHECKS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUN_WITH_RBIS, 4, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
    },
    { // row 10: Wario
        {STAR_MISSION_TYPE_HITS, 2, 0, {0, 0}},
        {STAR_MISSION_TYPE_COLLECT_COINS, 2, 0, {0, 9}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 10, 0, {0, 0}},
        {STAR_MISSION_TYPE_HIT_OFF_PITCHER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_UNK_53, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 20, STAR_MISSION_FLAG_MIN_DIFFICULTY_2 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_NONE), {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUN_OFF_PITCHER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_RBIS, 5, STAR_MISSION_FLAG_MIN_DIFFICULTY_3, {0, 0}},
    },
    { // row 11: Waluigi
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 11, 0, {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_LASER_THROW_OUTS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HITS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_WIN_ALL_MINIGAMES, 0, 0, {3, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 12: KoopaGreen, KoopaRed
        {STAR_MISSION_TYPE_RBIS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_COMPLETE_GAME, 0, STAR_MISSION_FLAG_REQUIRES_WIN, {0, 0}},
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HITS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 13: ToadRed, ToadBlue, ToadYellow, ToadGreen, ToadPurple
        {STAR_MISSION_TYPE_SHOP_PURCHASE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BODY_CHECKS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 14: Boo
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 3, 0, {0, 0}},
        {STAR_MISSION_TYPE_HITS, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 15: Toadette
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NOTE_BLOCK_HITS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 16: ShyguyRed, ShyguyBlue, ShyguyYellow, ShyguyGreen, ShyguyBlack
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 10, STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_BOBOMB_DERBY), {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 5, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 17: Birdo
        {STAR_MISSION_TYPE_RBIS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 13, 0, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BEAT_CAPTAIN, 1, 0, {1, 0}},
        {STAR_MISSION_TYPE_MINIGAME_POINTS, 30, STAR_MISSION_FLAG_MIN_DIFFICULTY_2 | STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_CHAINCHOMP_SPRINT), {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_3 | STAR_MISSION_FLAG_BOWSER_UNLOCK, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 18: Monty
        {STAR_MISSION_TYPE_STOLEN_BASES, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BUNT_FORCES_IN_RUN, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STAR_CHANCES, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BUNT_HITS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_UNK_39, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 19: Bowserjr
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_GET_STAR_ITEM, 17, 0, {0, 0}},
        {STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKE_OUT_BATTER, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUN_WITH_TEAMMATE, 9, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_3 | STAR_MISSION_FLAG_BOWSER_UNLOCK, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 20: ParatroopaRed, ParatroopaGreen
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_COMPLETE_GAME, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_UNK_35, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 21: PiantaBlue, PiantaRed, PiantaYellow
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 2, 0, {0, 0}},
        {STAR_MISSION_TYPE_RBIS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_LASER_THROW_OUTS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 22: NokiBlue, NokiRed, NokiGreen
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STOLEN_BASES, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_COMPLETE_GAME, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 23: BroHammer, BroFire, Max
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 2, 0, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 24: Toadsworth
        {STAR_MISSION_TYPE_FIELD_BALLS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STOLEN_BASES, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_WIN_ALL_MINIGAMES, 0, 0, {2, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 25: MagikoopaBlue, MagikoopaRed, MagikoopaGreen, MagikoopaYellow
        {STAR_MISSION_TYPE_BUNTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAY_CATCHES, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 26: Kingboo
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STAR_CHANCES, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_CHARGE_HITS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_UNK_35, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2 | STAR_MISSION_FLAG_BOWSER_UNLOCK, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 27: Petey
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 2, 0, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_RANK, 1, STAR_MISSION_FLAG_MINI_GAME(MINI_GAME_ID_PIRANHA_PANIC), {0, 0}},
        {STAR_MISSION_TYPE_HOME_RUNS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_SHUTOUT_AGAINST_CAPTAIN, 0, STAR_MISSION_FLAG_REQUIRES_WIN | STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BODY_CHECKS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_FIELD_BALLS, 5, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 28: Dixie
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_HIT_AT_LEAST_BASES, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_BEAT_CAPTAIN, 1, 0, {2, 0}},
        {STAR_MISSION_TYPE_UNK_38, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 29: Goomba
        {STAR_MISSION_TYPE_HITS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BUNTS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_MINIGAME_BEAT_CHARACTER, 13, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STOLEN_BASES, 2, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 30: Paragoomba
        {STAR_MISSION_TYPE_BUNT_FORCES_IN_RUN, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_RUNS_SCORED, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_UNK_35, 1, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_RBIS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
    { // row 31: DrybonesGray, DrybonesGreen, DrybonesRed, DrybonesBlue
        {STAR_MISSION_TYPE_RBIS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_BIG_PLAYS, 1, 0, {0, 0}},
        {STAR_MISSION_TYPE_WIN_AS_MVP, 0, STAR_MISSION_FLAG_MIN_DIFFICULTY_1, {0, 0}},
        {STAR_MISSION_TYPE_STRIKEOUTS, 3, STAR_MISSION_FLAG_MIN_DIFFICULTY_2, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
        {STAR_MISSION_TYPE_NONE, 0, 0, {0, 0}},
    },
};

StarMissionDisplayRule starMissionDisplayRules[32][10] = {
    { // row 0
        {456, 0, 0, 0, 0},
        {457, 0, 0, 0, 0},
        {458, 0, 0, 0, 0},
        {459, 1, 2, 1, 0},
        {460, 1, 2, 1, 0},
        {461, 1, 2, 1, 0},
        {462, 1, 4, 2, 0},
        {463, 1, 4, 2, 0},
        {464, 1, 4, 2, 0},
        {465, 1, 6, 3, 0},
    },
    { // row 1
        {466, 0, 0, 0, 0},
        {467, 0, 0, 0, 0},
        {468, 0, 0, 0, 0},
        {469, 1, 2, 1, 0},
        {470, 1, 2, 1, 0},
        {471, 1, 4, 2, 0},
        {472, 1, 4, 2, 0},
        {473, 1, 6, 3, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 2
        {474, 0, 0, 0, 0},
        {475, 0, 0, 0, 0},
        {476, 0, 0, 0, 0},
        {477, 1, 2, 1, 0},
        {478, 1, 2, 1, 0},
        {479, 1, 2, 1, 0},
        {480, 1, 4, 2, 0},
        {481, 1, 4, 2, 0},
        {482, 1, 4, 2, 0},
        {483, 1, 6, 3, 0},
    },
    { // row 3
        {484, 0, 0, 0, 0},
        {485, 0, 0, 0, 0},
        {486, 0, 0, 0, 0},
        {487, 1, 2, 1, 0},
        {488, 1, 2, 1, 0},
        {489, 1, 4, 2, 0},
        {490, 1, 4, 2, 0},
        {491, 1, 6, 3, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 4
        {492, 0, 0, 0, 0},
        {493, 0, 0, 0, 0},
        {494, 0, 0, 0, 0},
        {495, 1, 2, 1, 0},
        {496, 1, 2, 1, 0},
        {497, 1, 2, 1, 0},
        {498, 1, 4, 2, 0},
        {499, 1, 4, 2, 0},
        {500, 1, 4, 2, 0},
        {501, 1, 6, 3, 0},
    },
    { // row 5
        {502, 0, 0, 0, 0},
        {503, 0, 0, 0, 0},
        {504, 0, 0, 0, 0},
        {505, 1, 2, 1, 0},
        {506, 1, 2, 1, 0},
        {507, 1, 4, 2, 0},
        {508, 1, 4, 2, 0},
        {509, 1, 6, 3, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 6
        {510, 0, 0, 0, 0},
        {511, 0, 0, 0, 0},
        {512, 0, 0, 0, 0},
        {513, 1, 2, 1, 0},
        {514, 1, 2, 1, 0},
        {515, 1, 2, 1, 0},
        {516, 1, 4, 2, 0},
        {517, 1, 4, 2, 0},
        {518, 1, 4, 2, 0},
        {519, 1, 6, 3, 0},
    },
    { // row 7
        {520, 0, 0, 0, 0},
        {521, 0, 0, 0, 0},
        {522, 1, 1, 1, 0},
        {523, 1, 1, 1, 0},
        {524, 1, 1, 2, 0},
        {525, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 8
        {526, 0, 0, 0, 0},
        {527, 0, 0, 0, 0},
        {528, 1, 1, 1, 0},
        {529, 1, 1, 1, 0},
        {530, 1, 1, 2, 0},
        {531, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 9
        {532, 0, 0, 0, 0},
        {533, 0, 0, 0, 0},
        {534, 0, 0, 0, 0},
        {535, 1, 2, 1, 0},
        {536, 1, 2, 1, 0},
        {537, 1, 2, 1, 0},
        {538, 1, 4, 2, 0},
        {539, 1, 4, 2, 0},
        {540, 1, 4, 2, 0},
        {541, 1, 6, 3, 0},
    },
    { // row 10
        {542, 0, 0, 0, 0},
        {543, 0, 0, 0, 0},
        {544, 0, 0, 0, 0},
        {545, 1, 2, 1, 0},
        {546, 1, 2, 1, 0},
        {547, 1, 2, 1, 0},
        {548, 1, 4, 2, 0},
        {549, 1, 4, 2, 0},
        {550, 1, 4, 2, 0},
        {551, 1, 6, 3, 0},
    },
    { // row 11
        {552, 0, 0, 0, 0},
        {553, 0, 0, 0, 0},
        {554, 0, 0, 0, 0},
        {555, 1, 2, 1, 0},
        {556, 1, 2, 1, 0},
        {557, 1, 4, 2, 0},
        {558, 1, 4, 2, 0},
        {559, 1, 6, 3, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 12
        {560, 0, 0, 0, 0},
        {561, 0, 0, 0, 0},
        {562, 1, 1, 1, 0},
        {563, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 13
        {564, 0, 0, 0, 0},
        {565, 0, 0, 0, 0},
        {566, 1, 1, 1, 0},
        {567, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 14
        {568, 0, 0, 0, 0},
        {569, 0, 0, 0, 0},
        {570, 1, 1, 1, 0},
        {571, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 15
        {572, 0, 0, 0, 0},
        {573, 0, 0, 0, 0},
        {574, 1, 1, 1, 0},
        {575, 1, 1, 1, 0},
        {576, 1, 1, 2, 0},
        {577, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 16
        {578, 0, 0, 0, 0},
        {579, 0, 0, 0, 0},
        {580, 1, 1, 1, 0},
        {581, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 17
        {582, 0, 0, 0, 0},
        {583, 0, 0, 0, 0},
        {584, 0, 0, 0, 0},
        {585, 1, 2, 1, 0},
        {586, 1, 2, 1, 0},
        {587, 1, 4, 2, 0},
        {588, 1, 4, 2, 0},
        {589, 1, 6, 3, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 18
        {590, 0, 0, 0, 0},
        {591, 0, 0, 0, 0},
        {592, 1, 1, 1, 0},
        {593, 1, 1, 1, 0},
        {594, 1, 1, 2, 0},
        {595, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 19
        {596, 0, 0, 0, 0},
        {597, 0, 0, 0, 0},
        {598, 0, 0, 0, 0},
        {599, 1, 2, 1, 0},
        {600, 1, 2, 1, 0},
        {601, 1, 4, 2, 0},
        {602, 1, 4, 2, 0},
        {603, 1, 6, 3, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 20
        {604, 0, 0, 0, 0},
        {605, 0, 0, 0, 0},
        {606, 1, 1, 1, 0},
        {607, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 21
        {608, 0, 0, 0, 0},
        {609, 0, 0, 0, 0},
        {610, 1, 1, 1, 0},
        {611, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 22
        {612, 0, 0, 0, 0},
        {613, 0, 0, 0, 0},
        {614, 1, 1, 1, 0},
        {615, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 23
        {616, 0, 0, 0, 0},
        {617, 0, 0, 0, 0},
        {618, 1, 1, 1, 0},
        {619, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 24
        {620, 0, 0, 0, 0},
        {621, 0, 0, 0, 0},
        {622, 1, 1, 1, 0},
        {623, 1, 1, 1, 0},
        {624, 1, 1, 2, 0},
        {625, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 25
        {626, 0, 0, 0, 0},
        {627, 0, 0, 0, 0},
        {628, 1, 1, 1, 0},
        {629, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 26
        {630, 0, 0, 0, 0},
        {631, 0, 0, 0, 0},
        {632, 1, 1, 1, 0},
        {633, 1, 1, 1, 0},
        {634, 1, 1, 2, 0},
        {635, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 27
        {636, 0, 0, 0, 0},
        {637, 0, 0, 0, 0},
        {638, 1, 1, 1, 0},
        {639, 1, 1, 1, 0},
        {640, 1, 1, 2, 0},
        {641, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 28
        {642, 0, 0, 0, 0},
        {643, 0, 0, 0, 0},
        {644, 1, 1, 1, 0},
        {645, 1, 1, 1, 0},
        {646, 1, 1, 2, 0},
        {647, 1, 3, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 29
        {648, 0, 0, 0, 0},
        {649, 0, 0, 0, 0},
        {650, 1, 1, 1, 0},
        {651, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 30
        {652, 0, 0, 0, 0},
        {653, 0, 0, 0, 0},
        {654, 1, 1, 1, 0},
        {655, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
    { // row 31
        {656, 0, 0, 0, 0},
        {657, 0, 0, 0, 0},
        {658, 1, 1, 1, 0},
        {659, 1, 2, 2, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
        {455, -1, 0, 0, 0},
    },
};

s16 starRankTextIDs[34] = {
    660, 665, 669, 674, 678, 683, 687, 691, 695, 699, 703, 708, 712, 715, 718, 721, 725, 728, 732, 736, 740, 743, 746, 749, 752, 756, 759, 763, 767, 771, 774, 777, 780, 0,
};

s16 starMenuSizes[6] = {
    10, 8, 6, 4, 0, 0,
};

s16 starRecordMenuSizes[6] = {
    3, 2, 1, 0, 0, 0,
};

s16 starRankByMissionCount[5][11] = {
    {0, 0, 1, 1, 1, 2, 2, 3, 3, 3, 4},
    {0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3},
    {0, 0, 1, 1, 2, 2, 3, 3, 3, 3, 3},
    {0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

static inline int countStarMissions(int charID) {
    int i;
    int count;

    if (characterStaticIndexes[charID].hasOwnStarMissions == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 10; i++) {
        if (challengeStarRelatedInd(charID, i)) {
            count++;
        }
    }
    return count;
}

void challengeDrawStarsOnMissionMenu(void) {
    int c;
    int m;
    StarMissionDisplayRule* rule;
    int mode;
    int minStars;
    int minScoutRow;
    int scoutRow;

    scoutRow = g_Challenge.difficulty;
    for (c = 0; c < 54; c++) {
        if (characterStaticIndexes[c].hasOwnStarMissions == 1 && (int)g_Challenge.characters[c].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            for (m = 0; m < 10; m++) {
                rule = &starMissionDisplayRules[characterStaticIndexes[c].requirementRow][m];
                mode = rule->mode;
                minStars = rule->minStars;
                minScoutRow = rule->minScoutRow;
                if (mode == 0) {
                    g_Challenge.characters[c].inGameMissionTracker[m].shownOnPauseMenu = TRUE;
                }
                if (challengeStarRelatedInd(c, m)) {
                    g_Challenge.characters[c].inGameMissionTracker[m].shownOnPauseMenu = TRUE;
                }
                if (mode == 1 && countStarMissions(c) >= minStars && scoutRow >= minScoutRow) {
                    g_Challenge.characters[c].inGameMissionTracker[m].shownOnPauseMenu = TRUE;
                }
            }
        }
    }
}

BOOL challenge_hasRecruitedEnoughNonBowserCharacters(void) {
    int i;
    int count = 0;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if ((int)g_Challenge.characters[i].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED &&
            (int)g_Challenge.characters[i].challengeCaptain != CHALLENGE_CAPTAIN_BOWSER) {
            count++;
        }
    }
    return count >= 28;
}

int challenge_countRecruitedCharacters(void) {
    int i;
    int count = 0;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if ((int)g_Challenge.characters[i].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            count++;
        }
    }
    return count;
}

BOOL challenge_isCharRecruited(int charID) {
    ChallengeTrackingStruct* t = &g_Challenge.characters[charID];

    return (s8)t->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED;
}

u8 challengeCaptainCharIDs[6] = {
    CHAR_ID_MARIO, CHAR_ID_PEACH, CHAR_ID_WARIO, CHAR_ID_DK, CHAR_ID_YOSHI, CHAR_ID_BOWSER,
};

void challenge_leftoverTeammatesJoinBowserJr(void) {
    BOOL captainJoined[ARRAY_COUNT(challengeCaptainCharIDs)];
    ChallengeState* cs = &g_Challenge;
    ChallengeTrackingStruct* character;
    int k;
    int c;
    int captain = cs->captain;

    for (k = 0; k < (int)ARRAY_COUNT(challengeCaptainCharIDs); k++) {
        captainJoined[k] = FALSE;
    }
    for (c = 0; c < NUM_CHOOSABLE_CHARACTERS; c++) {
        character = &cs->characters[c];
        for (k = 0; k < (int)ARRAY_COUNT(challengeCaptainCharIDs); k++) {
            if (c == challengeCaptainCharIDs[k] &&
                (s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED && captain != k) {
                captainJoined[k] = TRUE;
            }
        }
    }
    for (k = 0; k < (int)ARRAY_COUNT(challengeCaptainCharIDs); k++) {
        if (captainJoined[k] && (s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED) {
            for (c = 0; c < NUM_CHOOSABLE_CHARACTERS; c++) {
                character = &cs->characters[c];
                if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED &&
                    (s8)character->challengeCaptain == k) {
                    character->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM;
                }
            }
        }
    }
}

f32 challengeIntermediateStarBuffs[5][11] = {
    {0.0f, 0.0f, 10.0f, 10.0f, 10.0f, 20.0f, 20.0f, 25.0f, 25.0f, 25.0f, 30.0f},
    {0.0f, 0.0f, 10.0f, 10.0f, 10.0f, 20.0f, 20.0f, 20.0f, 25.0f, 25.0f, 25.0f},
    {0.0f, 0.0f, 10.0f, 10.0f, 18.0f, 18.0f, 22.0f, 22.0f, 22.0f, 22.0f, 22.0f},
    {0.0f, 0.0f, 10.0f, 10.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

f32 challengeIntermediateStarBUffs_CPU[4][7] = {
    {-10.0f, -10.0f, -5.0f, -5.0f, 10.0f, 10.0f, 0.0f},
    {0.0f, 0.0f, 5.0f, 5.0f, 15.0f, 15.0f, 0.0f},
    {5.0f, 5.0f, 10.0f, 10.0f, 20.0f, 20.0f, 0.0f},
    {10.0f, 10.0f, 15.0f, 15.0f, 25.0f, 25.0f, 0.0f},
};

ChallengeInningRule challengeInnings[4] = {
    {3, 5, 10},
    {3, 5, 10},
    {3, 5, 10},
    {5, 7, 10},
};

void challenge_checkRecruitment(void) {
    int i;
    u8 diff;
    u8 cap;
    int recruited;
    ChallengeState* cs;

    cs = &g_Challenge;
    diff = cs->difficulty;
    cap = cs->captain;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct* t = &cs->characters[i];
        recruited = (s8)t->recruitmentStatus;
        if (recruited == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            continue;
        }
        if ((s8)t->scoutFlagsAchieved != t->scoutFlagPointer->flagsRequired[diff][cap] ||
            t->scoutFlagPointer->flagsRequired[diff][cap] == 0) {
            continue;
        }
        if ((int)cs->opponentCaptainCharID == CHAR_ID_BOWSERJR) {
            if (recruited == CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM) {
                t->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
                cs->recruitedChar[i] = TRUE;
            }
        } else if (recruited != CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM && (s8)t->challengeCaptain == cs->opponentCaptain) {
            t->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
            cs->recruitedChar[i] = TRUE;
        }
    }
}

f32 intermediateStatBuffForScoutFlags(void) {
    return challengeIntermediateStarBUffs_CPU[g_Challenge.difficulty][g_Challenge.stage];
}

f32 intermediateStatBuffForCompletedMissions(int charID) {
    ChallengeTrackingStruct* t = &g_Challenge.characters[charID];
    int count;
    int i;

    if (characterStaticIndexes[charID].hasOwnStarMissions == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < 10; i++) {
            if (t->inGameMissionTracker[i].starMissionStatus < 0) {
                count++;
            }
        }
    }
    return challengeIntermediateStarBuffs[t->variantClassification][count];
}

int challenge_getStarRank(int charID) {
    ChallengeTrackingStruct* tracker = &g_Challenge.characters[charID];

    return starRankByMissionCount[tracker->variantClassification][countStarMissions(charID)];
}

int determineIfMissionDescriptionIsShown(int charID) {
    ChallengeTrackingStruct* t = &g_Challenge.characters[charID];
    int count;
    int i;

    if (characterStaticIndexes[charID].hasOwnStarMissions == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < STAR_MISSIONS_PER_CHARACTER; i++) {
            if (t->inGameMissionTracker[i].starMissionStatus < 0) {
                count++;
            }
        }
    }
    return starRankByMissionCount[t->variantClassification][count];
}

int countStarMissionsCompleted(int charID) {
    ChallengeState* cs = &g_Challenge;
    ChallengeTrackingStruct* t;
    int count;
    int i;

    if (characterStaticIndexes[charID].hasOwnStarMissions == 0) {
        return 0;
    }
    t = &cs->characters[charID];
    count = 0;
    for (i = 0; i < STAR_MISSIONS_PER_CHARACTER; i++) {
        if (t->inGameMissionTracker[i].starMissionStatus < 0) {
            count++;
        }
    }
    return count;
}
