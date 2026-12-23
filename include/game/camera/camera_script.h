#ifndef __GAME_CAMERA_CAMERA_SCRIPT_H_
#define __GAME_CAMERA_CAMERA_SCRIPT_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include "game/camera/camera_types.h"
#include "game/math/vectors.h"
#include "game/animation/animation_init.h"

// Commands of the camera scene scripts (camScene_*), run by camScript_runCommands. A script is a list of s32: a
// command and its arguments, one after the other. Commands that wait, and END, stop the script for the frame.
enum CAM_CMD {
    CAM_CMD_BEGIN = 1, // reset the interpreter settings; every script starts with it
    CAM_CMD_END = 2,
    CAM_CMD_WAIT = 3, // (frames)
    CAM_CMD_WAIT_MOTION_END = 4, // play the motion through
    CAM_CMD_SET_MOTION = 5, // (motion)
    CAM_CMD_SET_TARGET = 6, // (target); look at a CAM_TARGET
    CAM_CMD_SET_MOTION_LOOP = 7, // (on)
    CAM_CMD_SET_09B2 = 8, // (value); no effect
    CAM_CMD_SET_FILTER = 9, // (on); smooth the camera with the two springs
    CAM_CMD_SET_09B3 = 10, // (value); no effect
    CAM_CMD_SET_FOLLOW_TARGET = 11, // (on)
    CAM_CMD_SET_EYE_SPRING = 12, // (stiffness, damping, length); in thousandths
    CAM_CMD_SET_AIM_SPRING = 13, // (stiffness, damping, length); in thousandths
    CAM_CMD_SET_RANDOM_MOTION = 14, // (set, count); one of the first count motions of a CAM_MOTIONS set
    CAM_CMD_WAIT_PITCH_RELEASE = 15, // (offset); this and the waits below end that many frames after the event of the recorded play
    CAM_CMD_WAIT_SWING_START = 16, // (offset)
    CAM_CMD_WAIT_CONTACT = 17, // (offset)
    CAM_CMD_WAIT_PREDICTED_HIT = 18, // (offset)
    CAM_CMD_WAIT_DEAD_BALL = 19, // (offset)
    CAM_CMD_WAIT_BALL_HELD = 20, // (offset)
    CAM_CMD_WAIT_BODY_CHECK = 21, // (offset)
    CAM_CMD_WAIT_RUNNER_ADVANCE = 22, // (runner, offset)
    CAM_CMD_HOLD_SIMULATION = 23, // (frames); freeze the match, keep the camera moving
    CAM_CMD_SET_TARGET_BATTER_RUNNER = 24,
    CAM_CMD_WAIT_SCORER_ON_THIRD = 25, // (offset); skipped if the scorer started the play on third
    CAM_CMD_WAIT_RUNNER_SCORED = 26, // (offset)
    CAM_CMD_WAIT_SAC_FLY_ATTEMPT = 27, // (offset)
    CAM_CMD_SKIP_28 = 28, // (3 unused); only waits a frame
    CAM_CMD_GOTO_IF_SCORER_FROM_THIRD = 29, // (scene)
    CAM_CMD_SET_TARGET_FOLLOW = 30, // (target); look at a CAM_TARGET and move with it
    CAM_CMD_SET_TARGET_FOLLOW_HEADING = 31, // (target); the same, and turn with its heading
    CAM_CMD_GOTO_IF_BODY_CHECK = 32, // (scene)
    CAM_CMD_SET_TARGET_FIRST_CATCHER = 33, // the first fielder to hold the ball in the play
    CAM_CMD_WAIT_STRIKEOUT = 34, // (offset)
    CAM_CMD_SET_RANDOM_MOTION_BY_HIT_SIDE = 35, // (leftSet, rightSet, count)
    CAM_CMD_SET_RANDOM_MOTION_BY_BATTER_HAND = 36, // (leftHandedSet, rightHandedSet, count)
    CAM_CMD_SET_MOTION_BY_HIT_SIDE = 37, // (leftMotion, rightMotion)
    CAM_CMD_SET_MOTION_BY_BATTER_HAND = 38, // (leftHandedMotion, rightHandedMotion)
    CAM_CMD_SET_SCENE_LENGTH = 39, // (frames); frames of the whole screen, and restarts the script frame count
    CAM_CMD_ANIM_SETUP = 40, // (entry); apply an animSetupEntries row
    CAM_CMD_WAIT_LAST_FRAME = 41, // then hold the picture for the cut
    CAM_CMD_REQUEST_REPLAY = 42,
    CAM_CMD_REQUEST_REPLAY_2 = 43, // the same
    CAM_CMD_SKIP_44 = 44, // (unused)
    CAM_CMD_GOTO = 45, // (scene)
    CAM_CMD_ROLL_RANDOM = 46,
    CAM_CMD_SET_MOTION_ROLLED = 47, // (firstSet, setCount, index); the set comes from the last roll, so later shots match
    CAM_CMD_CROSSFADE = 48, // (frames); fade the last picture out over the new shot
    CAM_CMD_SET_MOTION_ROLLED_BY_BATTER_HAND = 49, // (leftHandedSet, rightHandedSet, setCount, index)
    CAM_CMD_WAIT_ANIM_END = 50, // (slot)
    CAM_CMD_SHOW_SLOT = 51, // (slot, shown)
    CAM_CMD_BALL_CAM_LOOK_AHEAD = 52, // (on); the ball cams turn on ballCamActive and set ballCamMode, see CAM_BALL_MODE
    CAM_CMD_BALL_CAM_LOOK_AHEAD_LEVEL = 53, // (on)
    CAM_CMD_BALL_CAM_LOOK_BACK = 54, // (on)
    CAM_CMD_BALL_CAM_LOOK_BACK_LEVEL = 55, // (on)
    CAM_CMD_BALL_CAM_BEHIND = 56, // (on)
    CAM_CMD_BALL_CAM_BEHIND_LEVEL = 57, // (on)
    CAM_CMD_BALL_CAM_AHEAD = 58, // (on)
    CAM_CMD_BALL_CAM_AHEAD_LEVEL = 59, // (on)
    CAM_CMD_WAIT_BIG_PLAY = 60, // (offset)
    CAM_CMD_BALL_CAM_TURN_WITH_PATH = 61, // (on)
    CAM_CMD_ANIM_SETUP_BY_BATTER_HAND = 62, // (leftHandedEntry, rightHandedEntry)
    CAM_CMD_SET_TARGET_DEFAULT_BONE = 63, // (unused)
    CAM_CMD_SET_SPLIT_SCREEN = 64, // (on)
    CAM_CMD_START_SPLIT_SCREEN = 65, // (scene, secondScene)
    CAM_CMD_START_SPLIT_SCREEN_BY_BATTER_HAND = 66, // (leftHandedScene, leftHandedSecondScene, rightHandedScene, rightHandedSecondScene)
    CAM_CMD_LOOP_START = 67, // (count); -1 for ever
    CAM_CMD_LOOP_END = 68,
    CAM_CMD_WAIT_WALK_END = 69, // (slot)
    CAM_CMD_WALK_TO = 70, // (walkTarget); send a slot to a camWalkTargets row
    CAM_CMD_GOTO_IF_LANDING_ZONE_BELOW_2 = 71, // (scene)
    CAM_CMD_ANIM_SETUP_BY_CAPTAIN = 72, // (captainEntry, otherEntry); by whether the row's fielder is the captain
    CAM_CMD_SET_TARGET_CAPTAIN = 73,
    CAM_CMD_SKIP_74 = 74,
    CAM_CMD_FIELDER_ANIM_SETUP = 75, // (entry); apply an animSetupFielderEntries row
    CAM_CMD_SET_TARGET_SCORER = 76,
    CAM_CMD_WAIT_CAPTAIN_ANIM_END = 77, // (unused)
    CAM_CMD_SET_TRACK_BONE = 78, // (on); read the target bone every frame
    CAM_CMD_START_SCREEN_PARTICLES = 79,
    CAM_CMD_STOP_SCREEN_PARTICLES = 80,
    CAM_CMD_SET_MOTION_HOME_RUN_BY_BATTER = 81, // 81-84: from a table by the batter's character
    CAM_CMD_SET_MOTION_SINGLE_BY_BATTER = 82,
    CAM_CMD_SET_MOTION_DOUBLE_BY_BATTER = 83,
    CAM_CMD_SET_MOTION_TRIPLE_BY_BATTER = 84,
    CAM_CMD_SET_MOTION_BY_CAPTAIN = 85,
    CAM_CMD_SET_MOTION_BY_CAPTAIN_2 = 86,
    CAM_CMD_SET_TARGET_BONE_FROM_FIELDER = 87, // (fielder)
    CAM_CMD_GIVE_CAPTAIN_CUP = 88, // for the Challenge difficulty
    CAM_CMD_TAKE_CAPTAIN_CUP = 89,
    CAM_CMD_ASSIGN_NON_CAPTAIN_SLOTS = 90,
    CAM_CMD_LOAD_FIELDER_MODELS = 91,
    CAM_CMD_WAIT_FIELDER_MODELS = 92,
    CAM_CMD_FADE_IN = 93,
    CAM_CMD_SKIP_94 = 94,
    CAM_CMD_FADE_OUT = 95,
    CAM_CMD_WAIT_SCREEN_COVERED = 96,
    CAM_CMD_SHOW_FIELDERS = 97, // (shown)
    CAM_CMD_WAIT_98 = 98, // (frames); the same as CAM_CMD_WAIT
    CAM_CMD_WALK_TO_AT_CHARACTER_SPEED = 99, // (walkTarget)
    CAM_CMD_QUEUE_ANIM_SETUP = 100, // (entry)
    CAM_CMD_WAIT_SCRIPT_FRAME = 101, // (frame)
    CAM_CMD_WALK_TO_DURING_ANIM = 102, // (walkTarget); arrive when the animation ends
    CAM_CMD_WAIT_CHAMPIONSHIP_POSE = 103,
    CAM_CMD_HOLD_PICTURE = 104, // (frames); keep the last picture over the new shot
    CAM_CMD_SET_CHAMPIONSHIP_SKIP = 105, // (on); let a button skip the scene
    CAM_CMD_SET_STADIUM_LIGHTS = 106, // (stadium)
};

// Camera scenes: the scripts in camSceneScripts, started with camera_switchScene. The stadium scenes go by
// STADIUM_ID, the minigame ones by camera_getMinigameSceneOffset.
enum CAM_SCENE {
    /*   0 */ CAM_SCENE_UNUSED0,
    /*   1 */ CAM_SCENE_UNUSED1,
    /*   2 */ CAM_SCENE_UNUSED2,
    /*   3 */ CAM_SCENE_UNUSED3,
    /*   4 */ CAM_SCENE_UNUSED4,
    /*   5 */ CAM_SCENE_UNUSED5,
    /*   6 */ CAM_SCENE_UNUSED6,
    /*   7 */ CAM_SCENE_UNUSED7,
    /*   8 */ CAM_SCENE_GAME_START_MARIO_STADIUM,
    /*   9 */ CAM_SCENE_GAME_START_BOWSERS_CASTLE,
    /*  10 */ CAM_SCENE_GAME_START_WARIO_PALACE,
    /*  11 */ CAM_SCENE_GAME_START_YOSHI_PARK,
    /*  12 */ CAM_SCENE_GAME_START_PEACH_GARDEN,
    /*  13 */ CAM_SCENE_GAME_START_DK_JUNGLE,
    /*  14 */ CAM_SCENE_GAME_START_TOY_FIELD,
    /*  15 */ CAM_SCENE_INNING_CHANGE_MARIO_STADIUM,
    /*  16 */ CAM_SCENE_INNING_CHANGE_BOWSERS_CASTLE,
    /*  17 */ CAM_SCENE_INNING_CHANGE_WARIO_PALACE,
    /*  18 */ CAM_SCENE_INNING_CHANGE_YOSHI_PARK,
    /*  19 */ CAM_SCENE_INNING_CHANGE_PEACH_GARDEN,
    /*  20 */ CAM_SCENE_INNING_CHANGE_DK_JUNGLE,
    /*  21 */ CAM_SCENE_INNING_CHANGE_TOY_FIELD,
    /*  22 */ CAM_SCENE_GAME_END_MARIO_STADIUM,
    /*  23 */ CAM_SCENE_GAME_END_BOWSERS_CASTLE,
    /*  24 */ CAM_SCENE_GAME_END_WARIO_PALACE,
    /*  25 */ CAM_SCENE_GAME_END_YOSHI_PARK,
    /*  26 */ CAM_SCENE_GAME_END_PEACH_GARDEN,
    /*  27 */ CAM_SCENE_GAME_END_DK_JUNGLE,
    /*  28 */ CAM_SCENE_GAME_END_TOY_FIELD,
    /*  29 */ CAM_SCENE_PAUSE_MARIO_STADIUM,
    /*  30 */ CAM_SCENE_PAUSE_BOWSERS_CASTLE,
    /*  31 */ CAM_SCENE_PAUSE_WARIO_PALACE,
    /*  32 */ CAM_SCENE_PAUSE_YOSHI_PARK,
    /*  33 */ CAM_SCENE_PAUSE_PEACH_GARDEN,
    /*  34 */ CAM_SCENE_PAUSE_DK_JUNGLE,
    /*  35 */ CAM_SCENE_PAUSE_TOY_FIELD,
    /*  36 */ CAM_SCENE_MINIGAME_START_BOBOMB_DERBY,
    /*  37 */ CAM_SCENE_MINIGAME_START_STAR_DASH,
    /*  38 */ CAM_SCENE_MINIGAME_START_CHAIN_CHOMP_SPRINT,
    /*  39 */ CAM_SCENE_MINIGAME_START_PIRANHA_PANIC,
    /*  40 */ CAM_SCENE_MINIGAME_START_WALL_BALL,
    /*  41 */ CAM_SCENE_MINIGAME_START_BARREL_BATTER,
    /*  42 */ CAM_SCENE_MINIGAME_START_TOY_FIELD,
    /*  43 */ CAM_SCENE_MINIGAME_INNING_CHANGE_BOBOMB_DERBY,
    /*  44 */ CAM_SCENE_MINIGAME_INNING_CHANGE_STAR_DASH,
    /*  45 */ CAM_SCENE_MINIGAME_INNING_CHANGE_CHAIN_CHOMP_SPRINT,
    /*  46 */ CAM_SCENE_MINIGAME_INNING_CHANGE_PIRANHA_PANIC,
    /*  47 */ CAM_SCENE_MINIGAME_INNING_CHANGE_WALL_BALL,
    /*  48 */ CAM_SCENE_MINIGAME_INNING_CHANGE_BARREL_BATTER,
    /*  49 */ CAM_SCENE_MINIGAME_INNING_CHANGE_TOY_FIELD,
    /*  50 */ CAM_SCENE_MINIGAME_END_BOBOMB_DERBY,
    /*  51 */ CAM_SCENE_MINIGAME_END_STAR_DASH,
    /*  52 */ CAM_SCENE_MINIGAME_END_CHAIN_CHOMP_SPRINT,
    /*  53 */ CAM_SCENE_MINIGAME_END_PIRANHA_PANIC,
    /*  54 */ CAM_SCENE_MINIGAME_END_WALL_BALL,
    /*  55 */ CAM_SCENE_MINIGAME_END_BARREL_BATTER,
    /*  56 */ CAM_SCENE_MINIGAME_END_TOY_FIELD,
    /*  57 */ CAM_SCENE_CHALLENGE_START_MARIO_STADIUM,
    /*  58 */ CAM_SCENE_CHALLENGE_START_BOWSERS_CASTLE,
    /*  59 */ CAM_SCENE_CHALLENGE_START_WARIO_PALACE,
    /*  60 */ CAM_SCENE_CHALLENGE_START_YOSHI_PARK,
    /*  61 */ CAM_SCENE_CHALLENGE_START_PEACH_GARDEN,
    /*  62 */ CAM_SCENE_CHALLENGE_START_DK_JUNGLE,
    /*  63 */ CAM_SCENE_REPLAY_HOME_RUN1,
    /*  64 */ CAM_SCENE_REPLAY_HOME_RUN2,
    /*  65 */ CAM_SCENE_REPLAY_HOME_RUN3,
    /*  66 */ CAM_SCENE_REPLAY_RBI_HIT1,
    /*  67 */ CAM_SCENE_REPLAY_RBI_HIT2,
    /*  68 */ CAM_SCENE_REPLAY_RBI_HIT_FROM_THIRD,
    /*  69 */ CAM_SCENE_REPLAY_SAC_FLY,
    /*  70 */ CAM_SCENE_REPLAY_STRIKEOUT1,
    /*  71 */ CAM_SCENE_REPLAY_STRIKEOUT2,
    /*  72 */ CAM_SCENE_REPLAY_BIG_CATCH,
    /*  73 */ CAM_SCENE_UNUSED73,
    /*  74 */ CAM_SCENE_REPLAY_BIG_CATCH_BODY_CHECK,
    /*  75 */ CAM_SCENE_REPLAY_FORCE_OUT,
    /*  76 */ CAM_SCENE_HOME_RUN_TROT,
    /*  77 */ CAM_SCENE_UNUSED77,
    /*  78 */ CAM_SCENE_UNUSED78,
    /*  79 */ CAM_SCENE_HOME_RUN_CELEBRATION,
    /*  80 */ CAM_SCENE_UNUSED80,
    /*  81 */ CAM_SCENE_UNUSED81,
    /*  82 */ CAM_SCENE_SINGLE_CELEBRATION,
    /*  83 */ CAM_SCENE_DOUBLE_CELEBRATION,
    /*  84 */ CAM_SCENE_TRIPLE_CELEBRATION,
    /*  85 */ CAM_SCENE_STAR_CHANCE_SECOND,
    /*  86 */ CAM_SCENE_STAR_CHANCE_THIRD,
    /*  87 */ CAM_SCENE_STAR_CHANCE_SECOND_THIRD,
    /*  88 */ CAM_SCENE_STAR_CHANCE_BASES_LOADED,
    /*  89 */ CAM_SCENE_STAR_CHANCE_MATCHUP,
    /*  90 */ CAM_SCENE_STAR_CHANCE_FINAL_TWO_OUTS,
    /*  91 */ CAM_SCENE_STAR_CHANCE_SECOND_CLOSE_UP,
    /*  92 */ CAM_SCENE_STAR_CHANCE_THIRD_CLOSE_UP,
    /*  93 */ CAM_SCENE_STAR_CHANCE_SECOND_THIRD_CLOSE_UP,
    /*  94 */ CAM_SCENE_STAR_CHANCE_BASES_LOADED_CLOSE_UP,
    /*  95 */ CAM_SCENE_UNUSED95,
    /*  96 */ CAM_SCENE_STAR_CHANCE_MATCHUP_SPLIT,
    /*  97 */ CAM_SCENE_SPLIT_LEFT_HANDED_A,
    /*  98 */ CAM_SCENE_SPLIT_LEFT_HANDED_B,
    /*  99 */ CAM_SCENE_SPLIT_RIGHT_HANDED_B,
    /* 100 */ CAM_SCENE_SPLIT_RIGHT_HANDED_A,
    /* 101 */ CAM_SCENE_CHAMPIONSHIP_WALK_OFF,
    /* 102 */ CAM_SCENE_CHAMPIONSHIP,
#if VERSION < VERSION_JP // the demos have four more scripts here; 104 is the championship, the use of the others is unknown
    CAM_SCENE_DEMO_103,
    CAM_SCENE_DEMO_104,
    CAM_SCENE_DEMO_105,
    CAM_SCENE_DEMO_106,
#endif
    /* 103 */ CAM_SCENE_TOY_FIELD_TURN_END,
    /* 104 */ CAM_SCENE_GAME_RESULTS,
    /* 105 */ CAM_SCENE_SOLO_MINIGAME_RESULTS,
    /* 106 */ CAM_SCENE_STAR_CHANCE_PLAY_OVER,
    /* 107 */ CAM_SCENE_STAR_CHANCE_SETUP1,
    /* 108 */ CAM_SCENE_UNUSED_SPLIT,
    /* 109 */ CAM_SCENE_UNUSED109,
    CAM_SCENE_COUNT,
};

// camMotionSets: groups of motions a script picks from.
enum CAM_MOTIONS {
    /*  0 */ CAM_MOTIONS_UNUSED0,
    /*  1 */ CAM_MOTIONS_UNUSED1,
    /*  2 */ CAM_MOTIONS_UNUSED2,
    /*  3 */ CAM_MOTIONS_BODY_CHECK_HIT_LEFT,
    /*  4 */ CAM_MOTIONS_BODY_CHECK_HIT_RIGHT,
    /*  5 */ CAM_MOTIONS_UNUSED5,
    /*  6 */ CAM_MOTIONS_UNUSED6,
    /*  7 */ CAM_MOTIONS_HOME_RUN_TROT,
    /*  8 */ CAM_MOTIONS_REPLAY_PITCH_A,
    /*  9 */ CAM_MOTIONS_BATTER_CLOSE_UP_RIGHT_HANDED,
    /* 10 */ CAM_MOTIONS_BATTER_CLOSE_UP_LEFT_HANDED,
    /* 11 */ CAM_MOTIONS_STAR_CHANCE_MATCHUP_RIGHT_HANDED,
    /* 12 */ CAM_MOTIONS_STAR_CHANCE_MATCHUP_LEFT_HANDED,
    /* 13 */ CAM_MOTIONS_STAR_CHANCE_MATCHUP,
    /* 14 */ CAM_MOTIONS_STAR_CHANCE_SECOND_CLOSE_UP,
    /* 15 */ CAM_MOTIONS_STAR_CHANCE_SECOND_THIRD_CLOSE_UP,
    /* 16 */ CAM_MOTIONS_STAR_CHANCE_THIRD_CLOSE_UP,
    /* 17 */ CAM_MOTIONS_STAR_CHANCE_BASES_LOADED_CLOSE_UP,
    /* 18 */ CAM_MOTIONS_STAR_CHANCE_SECOND,
    /* 19 */ CAM_MOTIONS_STAR_CHANCE_THIRD,
    /* 20 */ CAM_MOTIONS_STAR_CHANCE_SECOND_THIRD,
    /* 21 */ CAM_MOTIONS_UNUSED21,
    /* 22 */ CAM_MOTIONS_SPLIT_LEFT_HANDED_A,
    /* 23 */ CAM_MOTIONS_SPLIT_RIGHT_HANDED_B,
    /* 24 */ CAM_MOTIONS_SPLIT_LEFT_HANDED_B,
    /* 25 */ CAM_MOTIONS_SPLIT_RIGHT_HANDED_A,
    /* 26 */ CAM_MOTIONS_HOME_RUN_BALL_HIT_LEFT,
    /* 27 */ CAM_MOTIONS_HOME_RUN_BALL_HIT_RIGHT,
    /* 28 */ CAM_MOTIONS_HOME_RUN_PITCH,
    /* 29 */ CAM_MOTIONS_REPLAY_PITCH_B,
    /* 30 */ CAM_MOTIONS_REPLAY_HIT_LEFT,
    /* 31 */ CAM_MOTIONS_REPLAY_HIT_RIGHT,
    /* 32 */ CAM_MOTIONS_RBI_CONTACT_HIT_LEFT,
    /* 33 */ CAM_MOTIONS_RBI_CONTACT_HIT_RIGHT,
    /* 34 */ CAM_MOTIONS_UNUSED34,
    /* 35 */ CAM_MOTIONS_UNUSED35,
    /* 36 */ CAM_MOTIONS_SCORING_RUNNER,
    /* 37 */ CAM_MOTIONS_RUN_SCORED,
    /* 38 */ CAM_MOTIONS_STRIKEOUT_PITCHER,
    /* 39 */ CAM_MOTIONS_UNUSED39,
    /* 40 */ CAM_MOTIONS_UNUSED40,
    /* 41 */ CAM_MOTIONS_UNUSED41,
    /* 42 */ CAM_MOTIONS_UNUSED42,
    /* 43 */ CAM_MOTIONS_UNUSED43,
    /* 44 */ CAM_MOTIONS_INNING_CHANGE_MARIO_STADIUM,
    /* 45 */ CAM_MOTIONS_INNING_CHANGE_PEACH_GARDEN,
    /* 46 */ CAM_MOTIONS_INNING_CHANGE_WARIO_PALACE,
    /* 47 */ CAM_MOTIONS_INNING_CHANGE_YOSHI_PARK,
    /* 48 */ CAM_MOTIONS_INNING_CHANGE_DK_JUNGLE,
    /* 49 */ CAM_MOTIONS_INNING_CHANGE_BOWSERS_CASTLE,
    /* 50 */ CAM_MOTIONS_UNUSED50,
    /* 51 */ CAM_MOTIONS_UNUSED51,
    /* 52 */ CAM_MOTIONS_UNUSED52,
    /* 53 */ CAM_MOTIONS_UNUSED53,
    /* 54 */ CAM_MOTIONS_UNUSED54,
#if VERSION < VERSION_JP // the demos have one set for both sides, so the sets after it are one lower
    CAM_MOTIONS_CATCH,
#else
    /* 55 */ CAM_MOTIONS_CATCH_HIT_LEFT,
    /* 56 */ CAM_MOTIONS_CATCH_HIT_RIGHT,
#endif
    /* 57 */ CAM_MOTIONS_TOY_FIELD_START1,
    /* 58 */ CAM_MOTIONS_TOY_FIELD_START2,
    /* 59 */ CAM_MOTIONS_TOY_FIELD_START3,
    /* 60 */ CAM_MOTIONS_TOY_FIELD_INNING_CHANGE1,
    /* 61 */ CAM_MOTIONS_TOY_FIELD_INNING_CHANGE2,
    /* 62 */ CAM_MOTIONS_TOY_FIELD_INNING_CHANGE3,
    /* 63 */ CAM_MOTIONS_RESULTS,
    /* 64 */ CAM_MOTIONS_GAME_RESULTS_END,
    /* 65 */ CAM_MOTIONS_STAR_CHANCE_PLAY_OVER,
    /* 66 */ CAM_MOTIONS_UNUSED66,
    /* 67 */ CAM_MOTIONS_SOLO_MINIGAME_RESULTS_END,
};

// What a script looks at. 0-8 are the fielders by position.
enum CAM_TARGET {
    CAM_TARGET_PITCHER = 0,
    CAM_TARGET_BATTER_RUNNER = 9,
    CAM_TARGET_RUNNER_FROM_FIRST = 10,
    CAM_TARGET_RUNNER_FROM_SECOND = 11,
    CAM_TARGET_RUNNER_FROM_THIRD = 12,
    CAM_TARGET_BALL = 13,
    CAM_TARGET_NONE = 14,          // the motion's own target
    CAM_TARGET_LAST_POSITION = 15, // where the last target was
};

// Kinds of track in a camera motion.
enum CAM_TRACK {
    CAM_TRACK_OBJECT = 0,
    CAM_TRACK_CAMERA = 1,
    CAM_TRACK_AIMED_CAMERA = 2, // looks at another track, or at the script's target
};

// How the ball places the eye. LEVEL keeps the eye and the target at the ball's height.
enum CAM_BALL_MODE {
    CAM_BALL_MODE_LOOK_AHEAD = 0, // on the ball, looking the way it goes
    CAM_BALL_MODE_LOOK_AHEAD_LEVEL = 1,
    CAM_BALL_MODE_LOOK_BACK = 2, // just behind the ball, looking the way it came
    CAM_BALL_MODE_LOOK_BACK_LEVEL = 3,
    CAM_BALL_MODE_BEHIND = 4, // on the line of its path, as far back in z as the motion's eye
    CAM_BALL_MODE_BEHIND_LEVEL = 5,
    CAM_BALL_MODE_AHEAD = 6, // the same distance in front
    CAM_BALL_MODE_AHEAD_LEVEL = 7,
    CAM_BALL_MODE_TURN_WITH_PATH = 8, // the motion's eye, turned around the ball by its heading
};

void camScript_initMotions(void);
void camScript_startMotion(void);
int camSpline_findDistanceFrom(int idx, f32 dist);
int camSpline_findDistance(f32 dist);
void camSpline_sampleCurve(void);
void camSpline_getSample(u32 idx, VecXYZ* outPos, f32* outExtra);
void camSpline_rebuild(void);
void camSpline_reset(int idx);
void camSpline_resetBoth(void);
void camScript_update(void);
BOOL camScript_isFinished(void);
void loadFielderModelsTask(void);
BOOL camScript_runCommands(void);
BOOL fn_3_100018(void);
void camScript_advanceTime(void);
BOOL camScript_updateSimulationHold(void);
void camScript_updateView(void);
void camScript_snapView(void);
void camFilterLookAt(VecXYZ* target);
void camFilterAngles(f32* angles);
void camFilterPosition(void);
void camScript_loadMotionView(void);
void camera_aimFromRadianAngles(void);
void camScript_initFilters(void);
void camEvalViewAtTime(u8* script, u32 time, s16 trackIdx, u8 depth, CamView* out);
void camMtx_getNegZAxis(Vec* out, Mtx44 m);
void camMtx_getZAxis(Vec* out, Mtx44 m);
void camMtx_getYAxis(Vec* out, Mtx44 m);
void camView_getNegZAxis(Vec* out, CamView* view);
void camMotion_evalTrack(u8* script, u32 time, s16 trackIdx, u8 depth, CamEval* view);
void fn_3_1054CC(void);
void camSpline_addMotionKey(CamMotionHdr* script, u32 time, s16 trackIdx);
void camVecLerp(Vec* out, Vec* to, Vec* from, f32 fraction);
void camQuatToMtx(f32* quat, Mtx out);
void camEval_reset(CamEval* eval);
u32 camMotion_findTimeKey(u8* script, u32 time);
void camMotion_relocate(u8* data);
void camDebugPoints_draw(void);
void camDebug_drawRect(s16 x, s16 y, s16 w, s16 h);
void camDebugPoints_add(f32 x, f32 y, f32 z);
void camDebugPoints_clear(void);
BOOL camGetActorBonePosition(int idx, int bone, Vec* out);
void camScript_getTargetPosition(VecXYZ* v);
int camMotionTable_count(u32* table);
u8* camMotionTable_getEntry(u32* table, int idx);
void camScript_resetMotion(void);
void camScript_releaseFov(void);
void camScript_stop(void);
void camera_switchScene(int scene);
void camera_replay(void);
Vec camFilterStep(Vec prevOut, Vec cur, Vec prevIn, f32 scale, f32 stiffness, f32 damping, f32 length);


void camScript_initScripts(void);
BOOL camScript_loadMotionFile(void);
void camScript_allocMotionBuffers(void);

extern AnimSetupEntry animSetupEntries[113];
extern u32 animSetupFielderEntries[];

#endif // !__GAME_CAMERA_CAMERA_SCRIPT_H_
