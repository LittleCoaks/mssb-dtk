#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_minigameHud
#include "game/minigame/minigame_hud.h"
#include "game/minigame/minigame_framework.h"
#include "main/challenge/unlocks.h"
#include "game/challenge/star_mission_data.h"
#include "game/hud/match_hud_state.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800363d8.h"
#include "static/UnknownHomes_Static.h"
#include "main/sound/File_0x80021410.h"
#include "game/camera/camera.h"
#include "musyx/musyx.h"
#include "game/sound/m_sound.h"
#include "game/math/game_math.h"
#include "Dolphin/stl.h"
#include "main/frontend/File_0x8004cc18.h"
#include "game/match_setup/match_scene.h"
#include "game/hud/hud_gauges.h"
#include "main/frontend/File_0x8004e5b4.h"
#include "game/batting/at_bat_results.h"
#include "main/ui/File_0x8003649c.h"
#include "game/match_setup/pause_menu.h"
#include "main/frontend/menu_header.h"
#include "game/stadium/sta_c2.h"
#include "game/minigame/toy_field_hud.h"
#include "game/minigame/minigame_tables.h"
#include "game/minigame/chain_chomp_sprint.h"
#include "main/system/system_state.h"

extern u8 menuFxVolumes[];
extern UIRecordDescriptor minigameHudEventBannerRecords[];
extern UIRecordDescriptor minigameHudResultBannerRecords[];
extern UIRecordDescriptor minigameHudPauseHelpBannerRecords[];
extern u16 minigameHudPauseHelpBannerElements[][2];
extern UIRecordDescriptor minigameHudHelpRecords[];
extern u16 minigameHudHelpGameElements[8][5];
extern u16 minigameHudHelpParticipantElements[];
extern s8 minigameHelpPageIDs[][3][5];
extern MenuScreenInfo menuHeaderScreens[];

// Scene states for minigameHudResultsScene.
typedef enum _MINIGAME_RESULTS_STATE {
    MINIGAME_RESULTS_STATE_SETUP,
    MINIGAME_RESULTS_STATE_ROWS_WAIT,
    MINIGAME_RESULTS_STATE_TOTAL_WAIT,
    MINIGAME_RESULTS_STATE_RANK_WAIT,
    MINIGAME_RESULTS_STATE_HOLD,
    MINIGAME_RESULTS_STATE_CLOSE,
    MINIGAME_RESULTS_STATE_DONE,
} MINIGAME_RESULTS_STATE;

// Scene states for minigameHudHighScoreTable.
typedef enum _MINIGAME_HIGH_SCORE_STATE {
    MINIGAME_HIGH_SCORE_STATE_SETUP,
    MINIGAME_HIGH_SCORE_STATE_ROW_SOUNDS,
} MINIGAME_HIGH_SCORE_STATE;

// Pause help banner states (scene->state), minigameHudPauseHelpBannerUpdate.
typedef enum _MINIGAME_PAUSE_HELP_BANNER_STATE {
    MINIGAME_PAUSE_HELP_BANNER_STATE_OPENING = 1,
    MINIGAME_PAUSE_HELP_BANNER_STATE_WAIT_LEAVE = 2,
    MINIGAME_PAUSE_HELP_BANNER_STATE_CLOSE = 3,
} MINIGAME_PAUSE_HELP_BANNER_STATE;

// Help panel states (scene->_1E), minigameHudHelpUpdate and minigameHudHelpInit.
typedef enum _MINIGAME_HELP_PANEL_STATE {
    MINIGAME_HELP_PANEL_STATE_CLOSED,
    MINIGAME_HELP_PANEL_STATE_OPENING,
    MINIGAME_HELP_PANEL_STATE_OPEN,
    MINIGAME_HELP_PANEL_STATE_CLOSING,
} MINIGAME_HELP_PANEL_STATE;

// Select info banner states (scene->state), minigameHudSelectInfoUpdate.
typedef enum _MINIGAME_SELECT_INFO_STATE {
    MINIGAME_SELECT_INFO_STATE_SETUP,
    MINIGAME_SELECT_INFO_STATE_SLIDE_IN,
    MINIGAME_SELECT_INFO_STATE_IDLE,
    MINIGAME_SELECT_INFO_STATE_SLIDE_OUT,
} MINIGAME_SELECT_INFO_STATE;

// Character select HUD states (scene->state), minigameHudCharSelectUpdate.
// SOLO_DONE and MULTI_DONE are set but not tested in this file.
// RESUME_WAIT is tested in minigameHudCharSelectUpdate, but nothing sets it.
typedef enum _MINIGAME_CHAR_SELECT_HUD_STATE {
    MINIGAME_CHAR_SELECT_HUD_STATE_SETUP,
    MINIGAME_CHAR_SELECT_HUD_STATE_INTRO,
    MINIGAME_CHAR_SELECT_HUD_STATE_SELECT,
    MINIGAME_CHAR_SELECT_HUD_STATE_SOLO_DONE = 3,
    MINIGAME_CHAR_SELECT_HUD_STATE_MULTI_DONE = 5,
    MINIGAME_CHAR_SELECT_HUD_STATE_CLOSE_WAIT = 6,
    MINIGAME_CHAR_SELECT_HUD_STATE_RESUME_WAIT = 7,
} MINIGAME_CHAR_SELECT_HUD_STATE;

// Extra opponent panel states (scene->state), minigameHudExtraOpponentUpdate.
typedef enum _MINIGAME_EXTRA_OPPONENT_STATE {
    MINIGAME_EXTRA_OPPONENT_STATE_START,
    MINIGAME_EXTRA_OPPONENT_STATE_INTRO,
    MINIGAME_EXTRA_OPPONENT_STATE_SELECT,
    MINIGAME_EXTRA_OPPONENT_STATE_CLOSE,
} MINIGAME_EXTRA_OPPONENT_STATE;

// Difficulty panel states (scene->state), minigameHudDifficultyUpdate.
typedef enum _MINIGAME_DIFFICULTY_STATE {
    MINIGAME_DIFFICULTY_STATE_START,
    MINIGAME_DIFFICULTY_STATE_INTRO,
    MINIGAME_DIFFICULTY_STATE_SELECT,
    MINIGAME_DIFFICULTY_STATE_CLOSE,
} MINIGAME_DIFFICULTY_STATE;

// Challenge difficulty panel states (scene->state), minigameHudChallengeDifficultyUpdate.
typedef enum _MINIGAME_CHALLENGE_DIFFICULTY_STATE {
    MINIGAME_CHALLENGE_DIFFICULTY_STATE_START,
    MINIGAME_CHALLENGE_DIFFICULTY_STATE_INTRO,
    MINIGAME_CHALLENGE_DIFFICULTY_STATE_SELECT,
    MINIGAME_CHALLENGE_DIFFICULTY_STATE_CLOSE,
} MINIGAME_CHALLENGE_DIFFICULTY_STATE;

// Select menu phases (scene->_18), minigameHudSelectMenuUpdate.
typedef enum _MINIGAME_SELECT_MENU_PHASE {
    MINIGAME_SELECT_MENU_PHASE_INTRO = 1,
    MINIGAME_SELECT_MENU_PHASE_ACTIVE = 2,
    MINIGAME_SELECT_MENU_PHASE_CLOSING = 3,
} MINIGAME_SELECT_MENU_PHASE;

// Start movie HUD states (scene->state), minigameHudStartMovie.
typedef enum _MINIGAME_START_MOVIE_STATE {
    MINIGAME_START_MOVIE_STATE_SETUP,
    MINIGAME_START_MOVIE_STATE_SHOWN,
} MINIGAME_START_MOVIE_STATE;

// Target points HUD states (scene->state), minigameHudTargetPoints.
typedef enum _MINIGAME_TARGET_POINTS_STATE {
    MINIGAME_TARGET_POINTS_STATE_SETUP,
    MINIGAME_TARGET_POINTS_STATE_UPDATE = 1,
} MINIGAME_TARGET_POINTS_STATE;

// Pitches remaining HUD states (scene->state), minigameHudPitchesRemaining.
typedef enum _MINIGAME_PITCHES_REMAINING_STATE {
    MINIGAME_PITCHES_REMAINING_STATE_SETUP,
    MINIGAME_PITCHES_REMAINING_STATE_UPDATE,
} MINIGAME_PITCHES_REMAINING_STATE;

// Round counter HUD states (scene->state), minigameHudRoundCounter.
typedef enum _MINIGAME_ROUND_COUNTER_STATE {
    MINIGAME_ROUND_COUNTER_STATE_SETUP,
    MINIGAME_ROUND_COUNTER_STATE_UPDATE,
} MINIGAME_ROUND_COUNTER_STATE;

// Timer HUD states (scene->state), minigameHudTimer. State 4 is also in the
// chase case but nothing here sets it, so it stays a number.
typedef enum _MINIGAME_TIMER_STATE {
    MINIGAME_TIMER_STATE_SETUP,
    MINIGAME_TIMER_STATE_RUN,
    MINIGAME_TIMER_STATE_CHASE,
} MINIGAME_TIMER_STATE;

// Player marker HUD states (scene->state), minigameHudPlayerMarkers.
typedef enum _MINIGAME_PLAYER_MARKERS_STATE {
    MINIGAME_PLAYER_MARKERS_STATE_SETUP,
    MINIGAME_PLAYER_MARKERS_STATE_UPDATE,
} MINIGAME_PLAYER_MARKERS_STATE;

// Bob-omb derby HUD states (scene->state), minigameHudBodStreak.
typedef enum _MINIGAME_BOD_STREAK_STATE {
    MINIGAME_BOD_STREAK_STATE_SETUP,
    MINIGAME_BOD_STREAK_STATE_UPDATE,
} MINIGAME_BOD_STREAK_STATE;

// Bob-omb derby king bomb bonus states (scene->state), minigameHudBodKingBombBonus.
typedef enum _MINIGAME_BOD_KING_BOMB_BONUS_STATE {
    MINIGAME_BOD_KING_BOMB_BONUS_STATE_SETUP,
    MINIGAME_BOD_KING_BOMB_BONUS_STATE_WAIT,
    MINIGAME_BOD_KING_BOMB_BONUS_STATE_SHOWN,
} MINIGAME_BOD_KING_BOMB_BONUS_STATE;

// Bob-omb derby streak bonus states (scene->state), minigameHudBodStreakBonus.
typedef enum _MINIGAME_BOD_STREAK_BONUS_STATE {
    MINIGAME_BOD_STREAK_BONUS_STATE_SETUP,
    MINIGAME_BOD_STREAK_BONUS_STATE_WAIT,
    MINIGAME_BOD_STREAK_BONUS_STATE_SHOWN,
} MINIGAME_BOD_STREAK_BONUS_STATE;

// Bob-omb derby home run points states (scene->state), minigameHudBodHomeRunPoints.
typedef enum _MINIGAME_BOD_HOME_RUN_STATE {
    MINIGAME_BOD_HOME_RUN_STATE_SETUP,
    MINIGAME_BOD_HOME_RUN_STATE_IDLE,
    MINIGAME_BOD_HOME_RUN_STATE_START,
    MINIGAME_BOD_HOME_RUN_STATE_TALLY,
    MINIGAME_BOD_HOME_RUN_STATE_ROWS_WAIT,
    MINIGAME_BOD_HOME_RUN_STATE_BANNER_WAIT,
} MINIGAME_BOD_HOME_RUN_STATE;

// Bob-omb derby distance states (scene->state), minigameHudBodDistance.
typedef enum _MINIGAME_BOD_DISTANCE_STATE {
    MINIGAME_BOD_DISTANCE_STATE_SETUP,
    MINIGAME_BOD_DISTANCE_STATE_UPDATE,
} MINIGAME_BOD_DISTANCE_STATE;

// Bob-omb derby pitch roulette states (scene->state), minigameHudBodPitchRoulette.
typedef enum _MINIGAME_BOD_PITCH_ROULETTE_STATE {
    MINIGAME_BOD_PITCH_ROULETTE_STATE_SETUP,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PRE_PITCH,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_CHOOSE,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_SPIN_START,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_SPIN,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_LANDED,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_APPLY,
    MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PITCH_END,
} MINIGAME_BOD_PITCH_ROULETTE_STATE;

// Wall ball scoreboard states (scene->state), minigameHudWallBallScoreboard.
typedef enum _MINIGAME_WALL_BALL_SCOREBOARD_STATE {
    MINIGAME_WALL_BALL_SCOREBOARD_STATE_SETUP,
    MINIGAME_WALL_BALL_SCOREBOARD_STATE_UPDATE,
} MINIGAME_WALL_BALL_SCOREBOARD_STATE;

// Wall ball turns remaining states (scene->state), minigameHudWallBallTurnsRemaining.
typedef enum _MINIGAME_WALL_BALL_TURNS_STATE {
    MINIGAME_WALL_BALL_TURNS_STATE_SETUP,
    MINIGAME_WALL_BALL_TURNS_STATE_IDLE,
    MINIGAME_WALL_BALL_TURNS_STATE_TURN_CHANGE,
} MINIGAME_WALL_BALL_TURNS_STATE;

// Wall ball points popup states (scene->state), minigameHudWallBallPointsPopup.
typedef enum _MINIGAME_WALL_BALL_POPUP_STATE {
    MINIGAME_WALL_BALL_POPUP_STATE_SETUP,
    MINIGAME_WALL_BALL_POPUP_STATE_SHOW,
    MINIGAME_WALL_BALL_POPUP_STATE_WAIT,
} MINIGAME_WALL_BALL_POPUP_STATE;

// Wall ball Bowser penalty states (scene->state), minigameHudWallBallBowserPenalty.
typedef enum _MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE {
    MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_SETUP,
    MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_ARM,
    MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_WAIT_NEXT_PLAY,
    MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_SHOWING,
} MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE;

// Barrel batter charge meter states (scene->state), minigameHudBarrelBatterChargeMeter.
typedef enum _MINIGAME_BARREL_CHARGE_METER_STATE {
    MINIGAME_BARREL_CHARGE_METER_STATE_SETUP,
    MINIGAME_BARREL_CHARGE_METER_STATE_UPDATE,
} MINIGAME_BARREL_CHARGE_METER_STATE;

// Barrel batter points states (scene->state), minigameHudBarrelBatterPoints.
typedef enum _MINIGAME_BARREL_BATTER_POINTS_STATE {
    MINIGAME_BARREL_BATTER_POINTS_STATE_SETUP,
    MINIGAME_BARREL_BATTER_POINTS_STATE_WAIT,
    MINIGAME_BARREL_BATTER_POINTS_STATE_SHOWN,
} MINIGAME_BARREL_BATTER_POINTS_STATE;

// Barrel batter barrels hit states (scene->state), minigameHudBarrelBatterBarrelsHit.
typedef enum _MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE {
    MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_SETUP,
    MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_WAIT,
    MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_SHOWN,
} MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE;

// Barrel batter bomb barrel states (scene->state), minigameHudBarrelBatterBombBarrel.
typedef enum _MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE {
    MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_SETUP,
    MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_WAIT,
    MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_SHOWN,
} MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE;

// Chain chomp scoreboard states (scene->state), minigameHudCcsScoreboard.
typedef enum _MINIGAME_CCS_SCOREBOARD_STATE {
    MINIGAME_CCS_SCOREBOARD_STATE_SETUP,
    MINIGAME_CCS_SCOREBOARD_STATE_UPDATE,
} MINIGAME_CCS_SCOREBOARD_STATE;

// Chain chomp target marker states (scene->state), minigameHudCcsTargetMarkers.
typedef enum _MINIGAME_CCS_TARGET_MARKERS_STATE {
    MINIGAME_CCS_TARGET_MARKERS_STATE_SETUP,
    MINIGAME_CCS_TARGET_MARKERS_STATE_WAIT,
    MINIGAME_CCS_TARGET_MARKERS_STATE_SHOWN,
} MINIGAME_CCS_TARGET_MARKERS_STATE;

// Star dash scoreboard states (scene->state), minigameHudStarDashScoreboard.
typedef enum _MINIGAME_STAR_DASH_SCOREBOARD_STATE {
    MINIGAME_STAR_DASH_SCOREBOARD_STATE_SETUP,
    MINIGAME_STAR_DASH_SCOREBOARD_STATE_UPDATE,
} MINIGAME_STAR_DASH_SCOREBOARD_STATE;

// Piranha panic scoreboard states (scene->state), minigameHudPiranhaPanicScoreboard.
typedef enum _MINIGAME_PIRANHA_SCOREBOARD_STATE {
    MINIGAME_PIRANHA_SCOREBOARD_STATE_SETUP,
    MINIGAME_PIRANHA_SCOREBOARD_STATE_UPDATE,
} MINIGAME_PIRANHA_SCOREBOARD_STATE;

// Grand prix roulette states (task->state and scene->state are the same field), minigameHudGrandPrixRoulette.
typedef enum _MINIGAME_GRAND_PRIX_ROULETTE_STATE {
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_SETUP,
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_WAIT_WINDUP,
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_SPIN_START,
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_SPIN,
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_LAND,
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_LAND_WAIT,
    MINIGAME_GRAND_PRIX_ROULETTE_STATE_DONE,
} MINIGAME_GRAND_PRIX_ROULETTE_STATE;

// Result code display states (scene->state), mm_DrawResultCode.
typedef enum _MINIGAME_RESULT_CODE_STATE {
    MINIGAME_RESULT_CODE_STATE_SETUP,
    MINIGAME_RESULT_CODE_STATE_SHOW_CODE,
    MINIGAME_RESULT_CODE_STATE_WAIT_REVEAL,
    MINIGAME_RESULT_CODE_STATE_REVEALED,
} MINIGAME_RESULT_CODE_STATE;

#define SET_MENU(id)                                              \
    menuNumber.screen = (id);                                         \
    menuNumber.prevLabel = menuNumber.label;                                \
    menuNumber.label = menuHeaderScreens[(id)].label


extern void calcGrandPrixPoints(s16* out, u8* in);
extern s16 sumGrandPrixPoints(s16* out);
extern u8 getGrandPrixRank(s16 score);

// Bytes of stadiumHazardSoundMix per stadium: 15 {volume, reverb} pairs.
#define HAZARD_SOUND_MIX_PER_STADIUM 0x1E

static inline void toyPlaySound(int sfx) {
    int stadiumID = g_d_GameSettings.StadiumID;
    SND_VOICEID voice = sndFXStartEx(stadiumHazardSoundIDBases[stadiumID] + sfx,
                                     g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                                         ? toyFieldHazardSoundMix[sfx * 2]
                                         : stadiumHazardSoundMix[stadiumID * HAZARD_SOUND_MIX_PER_STADIUM + sfx * 2],
                                     0x3F, 0);
    sndFXCtrl(voice, 0x5B,
              g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                  ? toyFieldHazardSoundMix[sfx * 2 + 1]
                  : stadiumHazardSoundMix[stadiumID * HAZARD_SOUND_MIX_PER_STADIUM + sfx * 2 + 1]);
}

extern u16 minigameHudResultBannerElements[];
extern s16 characterHeightsCm[54];
extern MenuNumber menuNumber;
extern u16 minigameHudEventBannerElements[];
extern void clearUITextureOverrides(DrawingSceneStruct* node, int arg);
extern s16 minigameScoreCaps[];
extern u16 minigameSoundIDs[];
extern u8 minigameSoundVolumes[];

extern void messageBox_init(void);
extern u8 sceneTransition[];
extern void initMenuHeaderScene(void);
extern void charGrid_init(void);
extern void charGrid_close(int arg0);
extern UIRecordDescriptor minigameHudChallengeDifficultyRecords[];
extern UIRecordDescriptor minigameHudDifficultyRecords[];
extern UIRecordDescriptor minigameHudSelectInfoRecords[];
extern UIRecordDescriptor minigameHudBannerRecords[];
extern UIRecordDescriptor minigameHudSelectMenuRecords[];
extern u16 minigameHudBannerElements[];
extern u16 minigameHudSelectMenuFrames[];
extern u16 minigameHudSelectMenuGameElements[];
extern u16 minigameHudCharSelectFrame[];
extern u16 minigameHudCharSelectElement[];
extern u8 characterVariantIconFrames[][5];
extern u8 charSelect_handednessIconFrames[];

extern u16 minigameHudSelectInfoPracticeFrames[][2];
extern u16 minigameHudSelectInfoGameFrames[][2];
extern UIRecordDescriptor minigameHudExtraOpponentRecords[];
extern UIRecordDescriptor minigameHudCharSelectRecords[];
extern u16 minigameHudCharSelectChallengeElements[];
extern u16 minigameHudExtraOpponentFrames[][2];
extern u8 minigameHudExtraOpponentAnchors[][8];

#define HUD_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
/* Record `i` of the group that starts at handle offset `base` within the node. */
#define HUD_RECORD_AT(scene, base, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + (i)].object)
/* Record `k` past record `i` (same record as HUD_RECORD_AT(scene, k, i), different address arithmetic). */
#define HUD_RECORD_PLUS(scene, i, k) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i) + (k)].object)

static s16 hudPlayerPositions[4][4] = {
    { 320, 0, 0, 0 },
    { 245, 395, 0, 0 },
    { 160, 320, 480, 0 },
    { 95, 245, 395, 545 },
};

static UIRecordDescriptor hudResultRecords[32] = {
    { 0, 0x6E, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { 0, 0x6D, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 1, 0.0f, 0, 1, 0 },
    { 0, 0x68, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { 0, 0x75, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 15 },
    { 0, 0x76, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 14 },
    { 0, 0x7A, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 13 },
    { 0, 0x7C, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 12 },
    { 0, 0x7B, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 11 },
    { 0, 0x7E, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 10 },
    { 0, 0x6F, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 9 },
    { 0, 0x70, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 8 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 7 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 6 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 5 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 4 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 3 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 2 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 1 },
    { 0, 0x88, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 0 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 7 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 6 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 5 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 4 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 3 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 2 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 1 },
    { 0, 0x89, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 20, 0.0f, 0, 1, 0 },
    { 0, 0x73, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { 0, 0x72, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { 0, 0x81, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

static u8 hudResultAnchors[6] = { 0xF, 0xE, 0xD, 0xC, 0xB, 0xA };

static u16 hudResultElements[8] = { 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x0 };

static u16 hudResultThresholds[8] = { 0x14, 0x1E, 0x28, 0x32, 0x3C, 0x46, 0x50, 0x5A };

static UIRecordDescriptor hudHighScoreRecords[106] = {
    { 0, US_JP(0xA9, 0xA7), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xB2, 0xB0), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xA8, 0xA6), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xA7, 0xA5), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 20, 0.0f, 0, 1, 0 },
    { 0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 4 },
    { 0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 3 },
    { 0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 2 },
    { 0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 1 },
    { 0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 0 },
    { 0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 0 },
    { 0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 0 },
    { 0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 0 },
    { 0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 0 },
    { 0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 0 },
    { 0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 1 },
    { 0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 1 },
    { 0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 1 },
    { 0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 1 },
    { 0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 1 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 15, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 16, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 17, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 18, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 19, 1, 0.0f, 0, 1, 0 },
    { 0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 2 },
    { 0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 2 },
    { 0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 2 },
    { 0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 2 },
    { 0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 2 },
    { 0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 3 },
    { 0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 3 },
    { 0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 3 },
    { 0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 3 },
    { 0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 3 },
    { 0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 30, 20, 0.0f, 0, 1, 0 },
    { 0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 31, 20, 0.0f, 0, 1, 0 },
    { 0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 32, 20, 0.0f, 0, 1, 0 },
    { 0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 33, 20, 0.0f, 0, 1, 0 },
    { 0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 34, 20, 0.0f, 0, 1, 0 },
    { 0, 0x14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 4 },
    { 0, 0x14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 4 },
    { 0, 0x14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 4 },
    { 0, 0x14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 4 },
    { 0, 0x14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 4 },
    { 0, 0x13, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 40, 20, 0.0f, 0, 1, 0 },
    { 0, 0x13, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 41, 20, 0.0f, 0, 1, 0 },
    { 0, 0x13, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 42, 20, 0.0f, 0, 1, 0 },
    { 0, 0x13, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 43, 20, 0.0f, 0, 1, 0 },
    { 0, 0x13, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 44, 20, 0.0f, 0, 1, 0 },
    { 0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 5 },
    { 0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 5 },
    { 0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 5 },
    { 0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 5 },
    { 0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 5 },
    { 0, 0x9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 6 },
    { 0, 0x9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 6 },
    { 0, 0x9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 6 },
    { 0, 0x9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 6 },
    { 0, 0x9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 6 },
    { 0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 55, 20, 0.0f, 0, 1, 0 },
    { 0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 56, 20, 0.0f, 0, 1, 0 },
    { 0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 57, 20, 0.0f, 0, 1, 0 },
    { 0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 58, 20, 0.0f, 0, 1, 0 },
    { 0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 59, 20, 0.0f, 0, 1, 0 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 7 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 8 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 9 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 20, 0.0f, 0, 1, 10 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 7 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 8 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 9 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 20, 0.0f, 0, 1, 10 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 7 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 8 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 9 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 20, 0.0f, 0, 1, 10 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 7 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 8 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 9 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 20, 0.0f, 0, 1, 10 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 7 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 8 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 9 },
    { 0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 9, 20, 0.0f, 0, 1, 10 },
    { 0, 0x5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 4 },
    { 0, 0x5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 3 },
    { 0, 0x5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 2 },
    { 0, 0x5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 1 },
    { 0, 0x5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 0 },
    { 0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 4 },
    { 0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 3 },
    { 0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 2 },
    { 0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 1 },
    { 0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 0 },
    { 0, 0x4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 90, 20, 0.0f, 0, 1, 0 },
    { 0, 0x4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 91, 20, 0.0f, 0, 1, 0 },
    { 0, 0x4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 92, 20, 0.0f, 0, 1, 0 },
    { 0, 0x4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 93, 20, 0.0f, 0, 1, 0 },
    { 0, 0x4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 94, 20, 0.0f, 0, 1, 0 },
    { 0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 4 },
    { 0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 3 },
    { 0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 2 },
    { 0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 1 },
    { 0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 20, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

static u16 hudHighScoreIcons[8] = { US_JP(0xB2, 0xB0), US_JP(0xAB, 0xA9), US_JP(0xAC, 0xAA), US_JP(0xAD, 0xAB), US_JP(0xAF, 0xAD), US_JP(0xAE, 0xAC), US_JP(0xB0, 0xAE), 0x0 };

static u16 hudHighScoreFrames[8] = { 0x6, 0x0, 0x1, 0x2, 0x4, 0x3, 0x5, 0x0 };

static u16 hudHighScoreDelays[5] = { 0x0, 0x4, 0x8, 0xC, 0x10 };

UIRecordDescriptor minigameHudStartMovieRecords[3] = {
    { 0, US_JP(0xA6, 0xA4), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xA5, 0xA3), { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudStartMovieElements[8] = { US_JP(0xA6, 0xA4), US_JP(0x9F, 0x9D), US_JP(0xA0, 0x9E), US_JP(0xA1, 0x9F), US_JP(0xA3, 0xA1), US_JP(0xA2, 0xA0), US_JP(0xA4, 0xA2), 0x0 };

UIRecordDescriptor minigameHudTargetPointsRecords[10] = {
    { 0, US_JP(0x147, 0x149), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x148, 0x14A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x146, 0x148), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x144, 0x146), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x142, 0x144), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x143, 0x145), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x143, 0x145), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x143, 0x145), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x143, 0x145), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 5 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudPitchesRemainingRecords[5] = {
    { 0, US_JP(0x14B, 0x14D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x149, 0x14B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x14C, 0x14E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x14A, 0x14C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudRoundCounterRecords[4] = {
    { 0, US_JP(0x13E, 0x140), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x13F, 0x141), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x13D, 0x13F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudCcsTimerRecords[3] = {
    { 0, US_JP(0x137, 0x139), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x136, 0x138), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudPiranhaTimerRecords[3] = {
    { 0, US_JP(0x133, 0x135), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x132, 0x134), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudStarTimerRecords[3] = {
    { 0, US_JP(0x13A, 0x13C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x139, 0x13B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudPlayerMarkersRecords[5] = {
    { 0, US_JP(0xB3, 0xB1), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xB3, 0xB1), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xB3, 0xB1), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xB3, 0xB1), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBodStreakRecords[4] = {
    { 0, US_JP(0x103, 0x102), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x101, 0x100), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x102, 0x101), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBodKingBombBonusRecords[3] = {
    { 0, US_JP(0x164, 0x166), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x165, 0x167), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBodStreakBonusRecords[3] = {
    { 0, US_JP(0x164, 0x166), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x162, 0x164), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBodHomeRunPointsRecords[6] = {
    { 0, US_JP(0x107, 0x106), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x105, 0x104), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x106, 0x105), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x106, 0x105), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x106, 0x105), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 3 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBodDistanceRecords[2] = {
    { 0, US_JP(0x168, 0x16A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBodPitchRouletteRecords[10] = {
    { 0, US_JP(0x156, 0x158), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x153, 0x155), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x158, 0x15A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x150, 0x152), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x150, 0x152), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x155, 0x157), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x151, 0x153), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x161, 0x163), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x160, 0x162), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudWallBallScoreboardRecords[50] = {
    { 0, US_JP(0x4D, 0x4B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4E, 0x4C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x4E, 0x4C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x4E, 0x4C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x4E, 0x4C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4C, 0x4A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4C, 0x4A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4C, 0x4A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4C, 0x4A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 1 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 13, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 14, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 15, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 16, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 7 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 7 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 7 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 7 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 4, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudWallBallTurnsRemainingRecords[5] = {
    { 0, US_JP(0x118, 0x11A), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x117, 0x119), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x114, 0x116), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x115, 0x117), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudWallBallPointsPopupRecords[6] = {
    { 0, US_JP(0x116, 0x118), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 9, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x112, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x113, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 9, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x119, 0x11B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x11A, 0x11C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudWallBallBowserPenaltyRecords[22] = {
    { 0, US_JP(0x4D, 0x4B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x57, 0x55), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x57, 0x55), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x57, 0x55), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x57, 0x55), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x56, 0x54), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 3 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBarrelBatterChargeMeterRecords[15] = {
    { 0, US_JP(0x120, 0x122), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x11E, 0x120), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x125, 0x127), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 7 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 8 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 9 },
    { 0, US_JP(0x122, 0x124), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 10 },
    { 0, US_JP(0x126, 0x128), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 11 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBarrelBatterPointsRecords[3] = {
    { 0, US_JP(0x131, 0x133), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x130, 0x132), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBarrelBatterBarrelsHitRecords[3] = {
    { 0, US_JP(0x12B, 0x12D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x129, 0x12B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudBarrelBatterBombBarrelRecords[3] = {
    { 0, US_JP(0x12E, 0x130), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x12D, 0x12F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudCcsScoreboardRecords[42] = {
    { 0, US_JP(0x5E, 0x5C), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x51, 0x4F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x51, 0x4F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x52, 0x50), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x52, 0x50), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 1 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 13, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 14, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 15, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 16, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x53, 0x51), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x53, 0x51), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x53, 0x51), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x53, 0x51), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 4, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudCcsTargetMarkersRecords[9] = {
    { 0, US_JP(0x135, 0x137), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x135, 0x137), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x135, 0x137), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x135, 0x137), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x134, 0x136), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x134, 0x136), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x134, 0x136), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x134, 0x136), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor starDashScoreboardRecords[46] = {
    { 0, US_JP(0x5E, 0x5C), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x54, 0x52), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x54, 0x52), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x55, 0x53), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x55, 0x53), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 1 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 13, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 14, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 15, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 16, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 4, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor piranhaPanicScoreboardRecords[38] = {
    { 0, US_JP(0x50, 0x4E), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x63, 0x61), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 0, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4F, 0x4D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4F, 0x4D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4F, 0x4D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x4F, 0x4D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 1 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 13, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 14, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 15, 1, 0.0f, 0, 1, 0 },
    { 0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 16, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 5, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 6, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 7, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0x64, 0x62), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 8, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 4, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor minigameHudGrandPrixRouletteRecords[23] = {
    { 0, US_JP(0x126, 0x122), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 22, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x12E, 0x12A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 21, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC3, 0xC1), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC5, 0xC3), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xCB, 0xC9), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xCA, 0xC8), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0xC9, 0xC7), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0xC8, 0xC6), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0xC7, 0xC5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0xC6, 0xC4), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0xC4, 0xC2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 9, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC4, 0xC2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 8, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC4, 0xC2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 7, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC4, 0xC2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 6, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC4, 0xC2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 5, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC4, 0xC2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 4, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 10, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x38, 0x36), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 11, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x39, 0x37), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 12, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x3B, 0x39), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 13, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x3A, 0x38), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 14, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0x3C, 0x3A), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 15, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u8 resultCodeEncodeTable[9][16] = {
    { 16, 23, 2, 15, 24, 6, 9, 20, 5, 13, 7, 22, 12, 18, 17, 0 },
    { 12, 1, 11, 2, 24, 10, 8, 6, 9, 19, 25, 21, 20, 5, 4, 14 },
    { 9, 6, 2, 20, 11, 24, 23, 10, 4, 17, 7, 15, 18, 1, 0, 5 },
    { 19, 6, 4, 9, 0, 8, 3, 7, 21, 24, 15, 17, 25, 12, 10, 22 },
    { 5, 22, 19, 13, 0, 10, 3, 24, 9, 4, 15, 18, 7, 1, 17, 20 },
    { 12, 15, 23, 7, 0, 5, 20, 2, 25, 19, 24, 17, 8, 14, 6, 10 },
    { 17, 18, 2, 13, 8, 25, 12, 15, 23, 3, 21, 5, 7, 6, 9, 24 },
    { 7, 17, 25, 16, 8, 4, 11, 21, 2, 0, 5, 13, 10, 20, 23, 12 },
    { 20, 1, 3, 17, 25, 23, 5, 22, 2, 16, 9, 8, 15, 19, 0, 11 },
};

UIRecordDescriptor resultCodeRecords[19] = {
    { 0, US_JP(0xBE, 0xBC), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 2, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC1, 0xBF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 2, UI_NO_PARENT, 3, 0.0f, 0, 1, 0 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 15 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 14 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 13 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 12 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 11 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 10 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 9 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 8 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 7 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 6 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 5 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 4 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 3 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 2 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 1 },
    { 0, US_JP(0xC0, 0xBE), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

static inline u32 hudRecordFrame(MinigameHudScene* scene, u32 i) {
    return HUD_RECORD(scene, i)->frame >> 16;
}

// Pitch roulette slot 5, the sixth of seven slots. Slot 6 is last (the king).
// Landing here picks a random pitch type.
#define BOD_ROULETTE_RANDOM_SLOT 5
// Number of slots on the pitch roulette. The slot index wraps after the last one.
#define BOD_ROULETTE_SLOT_COUNT 7

static inline u32 hudRecordFinished(UIRecord* rec) {
    return rec->animResult == 2;
}

// .text:0x0012D1F4 size:0x960
void minigameHudSpawnScenes(void) {
    u8 status = g_GameLogic.gameStatus;
    DrawingSceneStruct* node;

    if (status == GAME_STATUS_MINIGAME_SELECT || (u8)(status - GAME_STATUS_TOY_STADIUM_LOAD) <= 4
        || status == GAME_STATUS_0x28) {
        minigameHudMenuGraphics();
    } else if (status == GAME_STATUS_0x26) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1 && g_GameLogic.framesInGameStatus_copy == 0) {
            ((MinigameHudScene*)insertSceneTask(minigame_pointsTally, 2))->_18 = 1;
        }
    } else if (status == GAME_STATUS_0x29) {
        if (g_MatchHudState[0xD9] == 0 && g_GameLogic.framesOfExitingToMenu == 0) {
            insertSceneTask(minigameHudBannerInit, 2);
        }
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
            node = insertSceneTask(minigameHudGrandPrixRoulette, 2);
            *(DrawingSceneStruct**)&g_Minigame.resultsScene = node;
        }
    } else {
        if (status == GAME_STATUS_MINIGAME_POST_MENU) {
            if (pauseControl.state == MINIGAME_PAUSE_STATE_OPENING) {
                insertSceneTask(pauseOptionList_init, 2);
            }
        } else {
            g_MatchHudState[0xDA] = 0;
        }
        if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME || g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU) {
            minigameHudEndGameGraphics();
        } else if (g_GameLogic.gameStatus == GAME_STATUS_0x24) {
            if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1 && g_GameLogic.framesInGameStatus_copy == 0) {
                if (g_Minigame.humanPlayerCount == 1) {
                    insertSceneTask(mm_DrawResultCode, 2);
                }
                node = insertSceneTask(minigameHudResultsScene, 2);
                *(DrawingSceneStruct**)&g_Minigame.resultsScene = node;
            }
            if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_5 && g_GameLogic.framesInGameStatus_copy == 0) {
                insertSceneTask(minigameHudHighScoreTable, 2);
            }
        } else if (g_GameLogic.gameStatus == GAME_STATUS_0x27) {
            minigameHudGraphics0x27();
        } else if (g_GameLogic.gameStatus == GAME_STATUS_GAME_START_MOVIE) {
            if (sceneTransition[0x12] != 0 && g_Minigame.startMovieHudInd == 0) {
                insertSceneTask(minigameHudStartMovie, 2);
            }
        }
        if (g_Minigame.pauseInd != 0) {
            if (pauseControl.menuFrames == 1 && g_MatchHudState[MATCH_HUD_PAUSE_SUB_PANEL_OPEN] == 0) {
                insertSceneTask(pauseSubPanel_init, 2);
            }
            if (pauseControl.state == MINIGAME_PAUSE_STATE_HELP_BANNER) {
                if (pauseControl.minigameHelpState == MINIGAME_PAUSE_HELP_STAGE_SPAWN) {
                    insertSceneTask(minigameHudPauseHelpBannerInit, 2);
                }
            } else if (pauseControl.state == MINIGAME_PAUSE_STATE_HELP_PAGES) {
                if (pauseControl.minigameHelpState == MINIGAME_PAUSE_HELP_STAGE_SPAWN) {
                    insertSceneTask(minigameHudHelpInit, 2);
                }
            } else if (g_MatchHudState[MATCH_HUD_PAUSE_OPTIONS_OPEN] == 0) {
                insertSceneTask(pauseOptionList_init, 2);
            }
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
            minigameHudSpawnBobombDerby();
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL) {
            minigameHudSpawnWallBall();
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
            minigameHudSpawnBarrelBatter();
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_CHAINCHOMP_SPRINT) {
            minigameHudSpawnChainChompSprint();
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
            minigameHudSpawnStarDash();
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
            minigameHudSpawnPiranhaPanic();
        }
    }
}

// .text:0x0012CA90 size:0x764
void minigameHudMenuGraphics(void) {
    if (g_GameLogic.gameStatus >= GAME_STATUS_MINIGAME_SELECT && g_GameLogic.gameStatus <= GAME_STATUS_0x20
        && g_MatchHudState[0xD9] == 0 && g_GameLogic.framesOfExitingToMenu == 0) {
        insertSceneTask(minigameHudBannerInit, 2);
        insertSceneTask(initMenuHeaderScene, 2);
        if (g_Minigame.challengeModeInd != 0) {
            SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_CHARACTER_SELECT);
        } else {
            SET_MENU(MENU_HEADER_MINIGAME_SELECT);
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_SELECT) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1 && g_GameLogic.framesInGameStatus_copy == 0) {
            insertSceneTask(minigameHudSelectMenuInit, 2);
            if (g_MatchHudState[0xBC] == 0) {
                insertSceneTask(minigameHudSelectInfoInit, 2);
            }
        }
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_5 && g_GameLogic.framesInGameStatus_copy == 1) {
            messageBox_open(0, 1, 1, TEXT_BANK_MENUS, TEXT_MENUS_QUIT_PROMPT);
            insertSceneTask(messageBox_init, 2);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1 && g_GameLogic.framesInGameStatus_copy == 0) {
            if (g_MatchHudState[0xDC] == 0 && g_Minigame.charReselectInd == 0) {
                insertSceneTask(charGrid_init, 2);
                g_MatchHudState[0xDC] = 1;
            }
            if (g_MatchHudState[0xDA] != 1) {
                insertSceneTask(minigameHudCharSelectInit, 2);
            }
        }
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_2) {
            if (g_MatchHudState[0xDC] == 0 && g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_DIFFICULTY && g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM
                && g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_ADD_OPPONENTS_RANDOM) {
                insertSceneTask(charGrid_init, 2);
                g_MatchHudState[0xDC] = 1;
            }
            if (g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_OPPONENT_COUNT && g_GameLogic.framesInGameStatus_copy == 1) {
                insertSceneTask(minigameHudExtraOpponentInit, 2);
            }
            if (g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_DIFFICULTY || g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM) {
                if (g_GameLogic.framesInGameStatus_copy == 1 && g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_DIFFICULTY) {
                    charGrid_close(0);
                    g_MatchHudState[0xDC] = 0;
                    if (g_Minigame.challengeModeInd != 0) {
                        insertSceneTask(minigameHudChallengeDifficultyInit, 2);
                    } else {
                        insertSceneTask(minigameHudDifficultyInit, 2);
                    }
                }
                if (g_Minigame.grandPrixInd == 0) {
                    if (g_Minigame.challengeModeInd != 0) {
                        SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_DIFFICULTY);
                    } else {
                        SET_MENU(MENU_HEADER_MINIGAME_DIFFICULTY);
                    }
                }
            } else if (g_Minigame.charSelectState < MINIGAME_CHAR_SELECT_STATE_OPPONENT_STRENGTH) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    if (g_Minigame.challengeModeInd != 0) {
                        SET_MENU(MENU_HEADER_CHALLENGE_TOY_FIELD_CHARACTER_SELECT);
                    } else if (isAnySuperstarAvailable()) {
                        SET_MENU(MENU_HEADER_TOY_FIELD_CHARACTER_SELECT_SUPERSTARS);
                    } else {
                        SET_MENU(MENU_HEADER_TOY_FIELD_CHARACTER_SELECT);
                    }
                } else {
                    if (g_Minigame.challengeModeInd != 0) {
                        SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_CHARACTER_SELECT);
                    } else if (isAnySuperstarAvailable()) {
                        SET_MENU(MENU_HEADER_MINIGAME_CHARACTER_SELECT_SUPERSTARS);
                    } else {
                        SET_MENU(MENU_HEADER_MINIGAME_CHARACTER_SELECT);
                    }
                }
            }
        }
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_7) {
            charGrid_close(1);
            g_MatchHudState[0xDC] = 0;
        }
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_3) {
            charGrid_close(0);
            g_MatchHudState[0xDC] = 0;
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_READY) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_2 && g_GameLogic.framesInGameStatus_copy == 0) {
            insertSceneTask(minigameHudHelpInit, 2);
            if (g_Minigame.retryInd != 0 || g_Minigame.grandPrixInd != 0) {
                insertSceneTask(initMenuHeaderScene, 2);
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                if (g_Minigame.challengeModeInd != 0) {
                    SET_MENU(MENU_HEADER_CHALLENGE_TOY_FIELD_RULES);
                } else {
                    SET_MENU(MENU_HEADER_TOY_FIELD_RULES);
                }
            } else {
                if (g_Minigame.challengeModeInd != 0) {
                    SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_RULES);
                } else if (g_Minigame.grandPrixInd != 0) {
                    SET_MENU(MENU_HEADER_GRAND_PRIX_NEXT_GAME);
                } else {
                    SET_MENU(MENU_HEADER_MINIGAME_RULES);
                }
            }
            if (g_MatchHudState[0xD9] == 0) {
                insertSceneTask(minigameHudBannerInit, 2);
            }
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_0x28) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1) {
            insertSceneTask(minigameHudHelpInit, 2);
            SET_MENU(MENU_HEADER_GRAND_PRIX_START);
        }
    }
}

// .text:0x0012C984 size:0x10C
void minigameHudSpawnBobombDerby(void) {
    if (g_MatchHudState[0xB6] != 0) {
        memset(&g_Minigame.bOD_pitchTypeReadyInd, 0, 0xE);
        insertSceneTask(minigameHudBodPitchRoulette, 2);
        if (g_Minigame.multiPlayerInd != 0) {
            insertSceneTask(minigameHudRoundCounter, 2);
        }
        insertSceneTask(minigameHudPitchesRemaining, 2);
        insertSceneTask(minigameHudBodHomeRunPoints, 2);
        insertSceneTask(minigameHudBodDistance, 2);
        insertSceneTask(minigameHudBodStreak, 2);
        insertSceneTask(minigameHudTargetPoints, 2);
        insertSceneTask(minigameHud_atBatScores, 2);
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        insertSceneTask(minigameHudEventBannerInit, 2);
    }
    manageEventStates();
}

// .text:0x0012C868 size:0x11C
void minigameHudSpawnWallBall(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING) {
        memset(&g_Minigame.bOD_pitchTypeReadyInd, 0, 0xE);
        insertSceneTask(minigameHudWallBallBowserPenalty, 2);
        insertSceneTask(minigameHudWallBallPointsPopup, 2);
        if (g_Minigame.multiPlayerInd == 0 && g_Minigame.grandPrixInd == 0
            && g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
            insertSceneTask(minigameHudWallBallTurnsRemaining, 2);
        } else {
            insertSceneTask(minigameHudRoundCounter, 2);
            insertSceneTask(minigameHudPlayerMarkers, 2);
        }
        insertSceneTask(minigameHudTargetPoints, 2);
        insertSceneTask(minigameHudWallBallScoreboard, 2);
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        insertSceneTask(minigameHudEventBannerInit, 2);
        insertSceneTask(pitchChargeGaugeHud_init, 2);
    }
}

// .text:0x0012C74C size:0x11C
void minigameHudSpawnBarrelBatter(void) {
    if (g_MatchHudState[0xB6] != 0) {
        memset(&g_Minigame.bOD_pitchTypeReadyInd, 0, 0xE);
        if (g_Minigame.multiPlayerInd == 0) {
            insertSceneTask(minigameHudBarrelBatterBombBarrel, 2);
        }
        insertSceneTask(minigameHudBarrelBatterBarrelsHit, 2);
        insertSceneTask(minigameHudBarrelBatterPoints, 2);
        insertSceneTask(minigameHudBarrelBatterChargeMeter, 2);
        if (g_Minigame.multiPlayerInd != 0) {
            insertSceneTask(minigameHudRoundCounter, 2);
        }
        insertSceneTask(minigameHudPitchesRemaining, 2);
        insertSceneTask(minigameHudTargetPoints, 2);
        insertSceneTask(minigameHud_atBatScores, 2);
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        insertSceneTask(minigameHudEventBannerInit, 2);
    }
}

// .text:0x0012C684 size:0xC8
void minigameHudSpawnChainChompSprint(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING
        && g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
        memset(&g_Minigame.bOD_pitchTypeReadyInd, 0, 0xE);
        insertSceneTask(minigameHudPlayerMarkers, 2);
        insertSceneTask(minigameHudTimer, 2);
        insertSceneTask(minigameHudCcsTargetMarkers, 2);
        insertSceneTask(minigameHudTargetPoints, 2);
        insertSceneTask(minigameHudCcsScoreboard, 2);
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        insertSceneTask(minigameHudEventBannerInit, 2);
    }
}

// .text:0x0012C5CC size:0xB8
void minigameHudSpawnStarDash(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING
        && g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
        memset(&g_Minigame.bOD_pitchTypeReadyInd, 0, 0xE);
        insertSceneTask(minigameHudPlayerMarkers, 2);
        insertSceneTask(minigameHudTimer, 2);
        insertSceneTask(minigameHudTargetPoints, 2);
        insertSceneTask(minigameHudStarDashScoreboard, 2);
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        insertSceneTask(minigameHudEventBannerInit, 2);
    }
}

// .text:0x0012C514 size:0xB8
void minigameHudSpawnPiranhaPanic(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING
        && g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
        memset(&g_Minigame.bOD_pitchTypeReadyInd, 0, 0xE);
        insertSceneTask(minigameHudPlayerMarkers, 2);
        insertSceneTask(minigameHudTimer, 2);
        insertSceneTask(minigameHudTargetPoints, 2);
        insertSceneTask(minigameHudPiranhaPanicScoreboard, 2);
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        insertSceneTask(minigameHudEventBannerInit, 2);
    }
}

// .text:0x0012C3F0 size:0x124
void minigameHudBannerInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u16 element;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBannerRecords);
    g_MatchHudState[0xD9] = 1;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_SELECT || g_GameLogic.gameStatus == GAME_STATUS_0x1B
            || g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_LOAD) {
            element = minigameHudBannerElements[0];
        } else {
            element = minigameHudBannerElements[1];
        }
    } else if (g_Practice.practiceMenuScreen == 6) {
        element = minigameHudBannerElements[4];
    } else {
        element = minigameHudBannerElements[3];
    }
    HUD_RECORD(scene, 1)->elementIndex = element;
    HUD_RECORD(scene, 1)->frame = 0x28 << 16;
    scene->state = element;
    scene->_1E = 0;
    currentDrawingItem->func = minigameHudBannerUpdate;
}

// .text:0x0012C1AC size:0x244
void minigameHudBannerUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u16 element;
    u8 status;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES
        || g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        status = g_GameLogic.gameStatus;
        if (status == GAME_STATUS_GAME_START_MOVIE) {
            goto remove;
        }
        if (status == GAME_STATUS_0x28 || status == GAME_STATUS_MINIGAME_READY) {
            element = minigameHudBannerElements[2];
        } else if (status == GAME_STATUS_0x1B || status == GAME_STATUS_MINIGAME_SELECT
                   || status == GAME_STATUS_TOY_STADIUM_LOAD) {
            element = minigameHudBannerElements[0];
        } else {
            element = minigameHudBannerElements[1];
        }
    } else {
        if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_MENU) {
            goto remove;
        }
        if (g_Practice.practiceMenuScreen == 6) {
            element = minigameHudBannerElements[4];
        } else {
            element = minigameHudBannerElements[3];
        }
    }
    if (scene->state != element) {
        scene->state = element;
        scene->_1E = 1;
        HUD_RECORD(scene, 2)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 2)->frame = 0;
        HUD_RECORD(scene, 3)->elementIndex = element;
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
    } else if (scene->_1E != 0) {
        if ((HUD_RECORD(scene, 0)->frame >> 16) == 0) {
            HUD_RECORD(scene, 2)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 1)->elementIndex = scene->state;
            HUD_RECORD(scene, 0)->frame = 0x28 << 16;
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
            scene->_1E = 0;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[0xD9] = 0;
    menuNumber.removeNow = 1;
}

// .text:0x0012BFE8 size:0x1C4
void minigameHudSelectInfoInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudSelectInfoRecords);
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            HUD_RECORD(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
        } else {
            HUD_RECORD(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    g_MatchHudState[0xBC] = 1;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        scene->_20 = g_Practice.selectedPracticeType;
        HUD_RECORD(scene, 3)->elementIndex = 0x5F;
        HUD_RECORD(scene, 4)->elementIndex = 0x5C;
    } else {
        scene->_20 = minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor];
        HUD_RECORD(scene, 3)->elementIndex = 0x5E;
        HUD_RECORD(scene, 4)->elementIndex = 0x5B;
    }
    scene->_1A = 0;
    scene->state = MINIGAME_SELECT_INFO_STATE_SETUP;
    scene->_22 = 0;
    currentDrawingItem->func = minigameHudSelectInfoUpdate;
}

// .text:0x0012BB64 size:0x484
void minigameHudSelectInfoUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 mode;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceMenuScreen == 6) {
            goto remove;
        }
        if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_MENU) {
            goto remove;
        }
    } else if (g_GameLogic.gameStatus != GAME_STATUS_MINIGAME_SELECT) {
        goto remove;
    }
    if (mode == GAME_TYPE_PRACTICE) {
        HUD_RECORD(scene, 3)->frame = minigameHudSelectInfoPracticeFrames[g_Practice.selectedPracticeType][0] << 16;
        HUD_RECORD(scene, 4)->frame = minigameHudSelectInfoPracticeFrames[g_Practice.selectedPracticeType][1] << 16;
        if (scene->_20 != g_Practice.selectedPracticeType) {
            scene->_22 = 1;
        }
    } else {
        if (g_d_GameSettings._12 < 1
            && (minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor] == MINI_GAME_ID_STAR_DASH
                || minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor] == MINI_GAME_ID_MARIO_GRAND_PRIX)) {
            HUD_RECORD(scene, 3)->frame = minigameHudSelectInfoGameFrames[0][0] << 16;
            HUD_RECORD(scene, 4)->frame = minigameHudSelectInfoGameFrames[0][1] << 16;
        } else if (g_d_GameSettings._12 < 2 && minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor] == MINI_GAME_ID_MARIO_GRAND_PRIX) {
            HUD_RECORD(scene, 3)->frame = minigameHudSelectInfoGameFrames[0][0] << 16;
            HUD_RECORD(scene, 4)->frame = minigameHudSelectInfoGameFrames[0][1] << 16;
        } else {
            HUD_RECORD(scene, 3)->frame = minigameHudSelectInfoGameFrames[minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor]][0] << 16;
            HUD_RECORD(scene, 4)->frame = minigameHudSelectInfoGameFrames[minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor]][1] << 16;
        }
        if (scene->_20 != minigameSelectMenuGameIDs[(s8)g_Minigame.selectMenuCursor]) {
            scene->_22 = 1;
        }
    }
    if (scene->state == MINIGAME_SELECT_INFO_STATE_SETUP) {
        scene->state = MINIGAME_SELECT_INFO_STATE_SLIDE_IN;
    } else if (scene->state == MINIGAME_SELECT_INFO_STATE_SLIDE_IN) {
        if ((s32)(HUD_RECORD(scene, 2)->frame >> 16) >= 0xE) {
            scene->state = MINIGAME_SELECT_INFO_STATE_IDLE;
        }
    } else if (scene->state == MINIGAME_SELECT_INFO_STATE_IDLE) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (g_Practice.practiceMenuScreen == 5 && g_Practice.practiceState == PRACTICE_STATE_3) {
                scene->state = MINIGAME_SELECT_INFO_STATE_SLIDE_OUT;
            }
        } else if (g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT) {
            if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_6 && g_Minigame.charSelectOpponentSlot == 0x1F) { // never true: the slot is -1 to 3
                scene->state = MINIGAME_SELECT_INFO_STATE_SLIDE_OUT;
            }
        } else if (g_GameLogic.gameStatus == GAME_STATUS_0x20) {
            if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_5) {
                scene->state = MINIGAME_SELECT_INFO_STATE_SLIDE_OUT;
            }
        }
    } else if (scene->state == MINIGAME_SELECT_INFO_STATE_SLIDE_OUT) {
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        HUD_RECORD(scene, 2)->playMode = UI_PLAY_BACKWARD;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if ((s32)(HUD_RECORD(scene, 6)->frame >> 16) > 9) {
                HUD_RECORD(scene, 6)->frame = 9 << 16;
            }
            HUD_RECORD(scene, 6)->playMode = UI_PLAY_BACKWARD;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    text_freeBlock(scene->_1E);
    detachSceneText(scene);
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[0xBC] = 0;
}

// .text:0x0012B7A0 size:0x3C4
void minigameHudCharSelectInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int i;

    scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_SETUP;
    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudCharSelectRecords);
    i = 0;
    do {
        overrideUIPartTexture(scene, i + 0xD, 1, 0x1A, i);
        HUD_RECORD_AT(scene, 0x32, i)->frame = i << 16;
        HUD_RECORD_AT(scene, 0x3E, i)->frame = 0x36 << 16;
        i++;
    } while (i < MINIGAME_PLAYER_COUNT);
    i = 0;
    do {
        overrideUIPartTexture(scene, i + 0x44, 1, 0x3C, i);
        i++;
    } while (i < MINIGAME_PLAYER_COUNT);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        if (g_Minigame.challengeModeInd != 0) {
            SET_MENU(MENU_HEADER_CHALLENGE_TOY_FIELD_CHARACTER_SELECT);
        } else if (isAnySuperstarAvailable()) {
            SET_MENU(MENU_HEADER_TOY_FIELD_CHARACTER_SELECT_SUPERSTARS);
        } else {
            SET_MENU(MENU_HEADER_TOY_FIELD_CHARACTER_SELECT);
        }
    } else {
        if (g_Minigame.challengeModeInd != 0) {
            SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_CHARACTER_SELECT);
        } else if (isAnySuperstarAvailable()) {
            SET_MENU(MENU_HEADER_MINIGAME_CHARACTER_SELECT_SUPERSTARS);
        } else {
            SET_MENU(MENU_HEADER_MINIGAME_CHARACTER_SELECT);
        }
    }
    if (g_Minigame.challengeModeInd != 0) {
        HUD_RECORD(scene, 0x48)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 0x48)->elementIndex = minigameHudCharSelectChallengeElements[g_d_GameSettings._33];
        for (i = 2; i < 5; i++) {
            HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 4, i)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 12, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    g_MatchHudState[0xDA] = 1;
    scene->_18 = 0;
    scene->_1A = 0;
    currentDrawingItem->func = minigameHudCharSelectUpdate;
}

// .text:0x0012A910 size:0xE90
void minigameHudCharSelectUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    UIRecord* rec;
    u32 status;
    int i;
    int j;
    int count;
    int last;
    int active;

    scene->_18++;
    scene->_1A++;
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    status = g_GameLogic.gameStatus;
    if (status != GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT && status != GAME_STATUS_0x20
        && (status != GAME_STATUS_0x1F || g_GameLogic.gameStatusStep != TRANSITION_CALCULATION_TYPE_0)) {
        goto remove;
    }
    if (scene->state == MINIGAME_CHAR_SELECT_HUD_STATE_SETUP) {
        scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_INTRO;
    } else if (scene->state == MINIGAME_CHAR_SELECT_HUD_STATE_INTRO) {
        rec = HUD_RECORD(scene, 0);
        if ((s32)(rec->frame >> 16) >= minigameHudCharSelectFrame[0]) {
            rec->playMode = UI_PLAY_STOP;
            HUD_RECORD(scene, 17)->playMode = UI_PLAY_STOP;
            scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_SELECT;
        }
    } else if (scene->state == MINIGAME_CHAR_SELECT_HUD_STATE_SELECT) {
        for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
            if (g_Minigame.selectSlotState[i] >= MINIGAME_SLOT_STATE_HUMAN) {
                if (g_Minigame.selectSlots[i].charID >= 0 && g_Minigame.selectSlots[i].charReadyInd != 0) {
                    HUD_RECORD_AT(scene, 9, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    rec = HUD_RECORD_AT(scene, 9, i);
                    if ((s32)(rec->frame >> 16) < 10) {
                        rec->playMode = UI_PLAY_FORWARD;
                    } else if ((s32)(rec->frame >> 16) > 10) {
                        rec->playMode = UI_PLAY_BACKWARD;
                    } else {
                        rec->playMode = UI_PLAY_STOP;
                    }
                }
                HUD_RECORD_AT(scene, 13, i)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD_AT(scene, 1, i)->playMode = UI_PLAY_FORWARD;
            } else {
                HUD_RECORD_AT(scene, 9, i)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD_AT(scene, 13, i)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD_AT(scene, 1, i)->playMode = UI_PLAY_BACKWARD;
            }
        }
        for (j = 0; j < MINIGAME_PLAYER_COUNT; j++) {
            if (g_Minigame.selectSlotState[j] == MINIGAME_SLOT_STATE_HUMAN) {
                overrideUIPartTexture(scene, j + 0xD, 1, 0x1A, j);
            } else if (g_Minigame.selectSlotState[j] == MINIGAME_SLOT_STATE_CPU) {
                overrideUIPartTexture(scene, j + 0xD, 1, 0x1A, j + 4);
            }
        }
        if (g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_OPPONENT_STRENGTH) {
            HUD_RECORD(scene, 66)->anchorSub = 3 - g_Minigame.charSelectOpponentSlot;
            HUD_RECORD(scene, 67)->anchorSub = 3 - g_Minigame.charSelectOpponentSlot;
            HUD_RECORD(scene, 66)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 67)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 4; i++) {
                if (g_Minigame.playerSlots.aiStrength[g_Minigame.charSelectOpponentSlot] == i) {
                    HUD_RECORD_AT(scene, 68, i)->playMode = UI_PLAY_FORWARD;
                    if ((s32)(HUD_RECORD_AT(scene, 68, i)->frame >> 16) >= 50) {
                        HUD_RECORD_AT(scene, 68, i)->frame = 10 << 16;
                    }
                } else {
                    HUD_RECORD_AT(scene, 68, i)->playMode = UI_PLAY_STOP;
                    HUD_RECORD_AT(scene, 68, i)->frame = 0;
                }
            }
        } else {
            HUD_RECORD(scene, 66)->playMode = UI_PLAY_BACKWARD;
            HUD_RECORD(scene, 67)->playMode = UI_PLAY_BACKWARD;
        }
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_6) {
            count = 0;
            for (j = 0; j < MINIGAME_PLAYER_COUNT; j++) {
                if (g_Minigame.selectSlotState[j] == MINIGAME_SLOT_STATE_HUMAN) {
                    last = j;
                    count++;
                }
            }
            if (count > 1 || g_Minigame.grandPrixInd != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_MULTI_DONE;
                g_MatchHudState[0xDB] = 4;
            } else {
                scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_SOLO_DONE;
                g_MatchHudState[0xDB] = last;
            }
            scene->_1A = 0;
        } else if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_3) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
                scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_CLOSE_WAIT;
                scene->_1A = 0;
            }
        }
    } else if (scene->state == MINIGAME_CHAR_SELECT_HUD_STATE_CLOSE_WAIT) {
        if (scene->_1A == 1) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 17)->playMode = UI_PLAY_FORWARD;
        }
        if ((s32)(HUD_RECORD(scene, 0)->frame >> 16) >= 30) {
            goto remove;
        }
    } else if (scene->state == MINIGAME_CHAR_SELECT_HUD_STATE_RESUME_WAIT) {
        if (scene->_1A >= 30) {
            if (g_MatchHudState[0xDB] != 4) {
                HUD_RECORD(scene, 0)->elementIndex = minigameHudCharSelectElement[0];
                HUD_RECORD(scene, 0)->frame = minigameHudCharSelectFrame[0] << 16;
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
                HUD_RECORD(scene, 17)->elementIndex = minigameHudCharSelectElement[0];
                HUD_RECORD(scene, 17)->frame = minigameHudCharSelectFrame[0] << 16;
                HUD_RECORD(scene, 17)->playMode = UI_PLAY_STOP;
            }
            scene->state = MINIGAME_CHAR_SELECT_HUD_STATE_SELECT;
        }
    }
    for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
        active = FALSE;
        if (g_Minigame.selectSlotState[i] >= MINIGAME_SLOT_STATE_HUMAN) {
            if (g_Minigame.challengeModeInd == 0 || i == g_d_GameSettings._35) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    if (g_Minigame.selectSlots[i].charID >= 0) {
                        active = TRUE;
                    }
                } else if (g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM || (s8)g_Minigame.soloPlayerSlot == i) {
                    active = TRUE;
                }
            }
        }
        if (active) {
            HUD_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_FORWARD;
        } else {
            HUD_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_BACKWARD;
        }
#if VERSION >= VERSION_US
        if (g_Minigame.selectSlots[i].charID < 0 || g_Minigame.selectSlots[i].charReadyInd == 0) {
#else
        if (g_Minigame.selectSlots[i].charID < 0) {
#endif
            HUD_RECORD_AT(scene, 18, i)->flags &= ~UI_FLAG_VISIBLE;
        } else {
            HUD_RECORD_AT(scene, 18, i)->flags |= UI_FLAG_VISIBLE;
        }
        HUD_RECORD_AT(scene, 22, i)->frame = charSelect_handednessIconFrames[g_Minigame.battingHandedness[i]] << 16;
    }
    for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
        active = FALSE;
        if (g_Minigame.selectSlotState[i] >= MINIGAME_SLOT_STATE_HUMAN) {
            if (g_Minigame.challengeModeInd == 0 || i == g_d_GameSettings._35) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    if (g_Minigame.selectSlots[i].charID >= 0 && g_Minigame.selectSlots[i].confirmedInd == 0) {
                        active = TRUE;
                    }
                } else if (g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM || (s8)g_Minigame.soloPlayerSlot == i) {
                    if (g_Minigame.selectSlots[i].charID >= 0 && g_Minigame.selectSlots[i].onBottomControlInd == 0 && g_Minigame.selectSlots[i].confirmedInd == 0) {
                        active = TRUE;
                    }
                }
            }
        }
#if VERSION >= VERSION_US
        if (active && characterStaticIndexes[g_Minigame.selectSlots[i].charID].variantGroup != 0 && g_Minigame.selectSlots[i].charReadyInd != 0) {
#else
        if (active && characterStaticIndexes[g_Minigame.selectSlots[i].charID].variantGroup != 0) {
#endif
            HUD_RECORD_AT(scene, 30, i)->flags |= UI_FLAG_VISIBLE;
        } else {
            HUD_RECORD_AT(scene, 30, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
        active = FALSE;
        if (g_Minigame.selectSlotState[i] >= MINIGAME_SLOT_STATE_HUMAN) {
            if (g_Minigame.challengeModeInd == 0 || i == g_d_GameSettings._35) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    if (g_Minigame.selectSlots[i].charID >= 0) {
                        active = TRUE;
                    }
                } else if (g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM || (s8)g_Minigame.soloPlayerSlot == i) {
                    if (g_Minigame.selectSlots[i].charID >= 0 && g_Minigame.selectSlots[i].onBottomControlInd == 0) {
                        active = TRUE;
                    }
                }
            }
        }
        if (active
            && ((g_d_GameSettings.exhibitionMatchInd != 0 && superstarUnlocked[g_Minigame.selectSlots[i].charID] != 0)
                || (g_d_GameSettings.exhibitionMatchInd == 0
                    && g_Challenge.charIsSuperstar[g_Minigame.selectSlots[i].charID] != 0))
#if VERSION >= VERSION_US
            && g_Minigame.selectSlots[i].charReadyInd != 0) {
#else
        ) {
#endif
            HUD_RECORD_AT(scene, 34, i)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 34, i)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD_AT(scene, 38, i)->playMode = UI_PLAY_FORWARD;
            if (g_Minigame.playerSlots.superstarBoostInd[i] != 0) {
                if (HUD_RECORD_AT(scene, 38, i)->elementIndex == 0x3E) {
                    HUD_RECORD_AT(scene, 38, i)->elementIndex = 0x40;
                    HUD_RECORD_AT(scene, 38, i)->frame = 0;
                }
            } else {
                if (HUD_RECORD_AT(scene, 38, i)->elementIndex == 0x40) {
                    HUD_RECORD_AT(scene, 38, i)->elementIndex = 0x3E;
                    HUD_RECORD_AT(scene, 38, i)->frame = 0;
                }
            }
        } else {
            HUD_RECORD_AT(scene, 34, i)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 34, i)->frame = 0;
            HUD_RECORD_AT(scene, 34, i)->playMode = UI_PLAY_STOP;
            HUD_RECORD_AT(scene, 38, i)->frame = 0;
            HUD_RECORD_AT(scene, 38, i)->playMode = UI_PLAY_STOP;
        }
    }
    for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
#if VERSION >= VERSION_US
        if (g_Minigame.selectSlotState[i] >= MINIGAME_SLOT_STATE_HUMAN && g_Minigame.selectSlots[i].charID >= 0 && g_Minigame.selectSlots[i].charReadyInd != 0) {
#else
        if (g_Minigame.selectSlotState[i] >= 0 && g_Minigame.selectSlots[i].charID >= 0) {
#endif
            if (g_Minigame.selectSlots[i].charID != (HUD_RECORD_AT(scene, 62, i)->frame >> 16)) {
                HUD_RECORD_AT(scene, 42, i)->frame = 0;
                HUD_RECORD_AT(scene, 46, i)->frame = 0;
            }
            HUD_RECORD_AT(scene, 42, i)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 42, i)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD_AT(scene, 46, i)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 46, i)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD_AT(scene, 62, i)->frame = g_Minigame.selectSlots[i].charID << 16;
            HUD_RECORD_AT(scene, 54, i)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 54, i)->playMode = UI_PLAY_FORWARD;
            last = characterVariantIconFrames[characterStaticIndexes[g_Minigame.selectSlots[i].charID].variantGroup][characterStaticIndexes[g_Minigame.selectSlots[i].charID].variantIndex];
            HUD_RECORD_AT(scene, 58, i)->frame = last << 16;
        } else {
            HUD_RECORD_AT(scene, 42, i)->frame = 0;
            HUD_RECORD_AT(scene, 42, i)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 46, i)->frame = 0;
            HUD_RECORD_AT(scene, 46, i)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD_AT(scene, 62, i)->frame = 0x36 << 16;
            HUD_RECORD_AT(scene, 54, i)->frame = 0;
            HUD_RECORD_AT(scene, 54, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[0xDA] = 2;
}

// .text:0x0012A6C4 size:0x24C
void minigameHudExtraOpponentInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int i;

    scene->_1E = 0;
    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudExtraOpponentRecords);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        scene->_1E = 1;
        HUD_RECORD(scene, 1)->elementIndex = 0x30;
        HUD_RECORD(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
    }
    for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
        HUD_RECORD_AT(scene, 4, i)->anchorSub = minigameHudExtraOpponentAnchors[scene->_1E][i];
    }
    HUD_RECORD(scene, 3)->anchorSub = minigameHudExtraOpponentAnchors[scene->_1E][(s8)g_Minigame.extraOpponentCursor + 4];
    i = 0;
    do {
        overrideUIPartTexture(scene, i + 4, 1, 0x32, i + 4);
        if (i > g_Minigame.maxExtraOpponents || i < g_Minigame.minExtraOpponents) {
            HUD_RECORD_AT(scene, 4, i)->frame = 6 << 16;
        } else {
            HUD_RECORD_AT(scene, 4, i)->frame = 0;
        }
        i++;
    } while (i < MINIGAME_PLAYER_COUNT);
    setUIPartTextureFromElement((DrawingSceneStruct*)scene, 2, 1, 0x35, 1);
    scene->_18 = 0;
    scene->_1A = 0;
    scene->state = MINIGAME_EXTRA_OPPONENT_STATE_START;
    currentDrawingItem->func = minigameHudExtraOpponentUpdate;
}

// .text:0x0012A3F0 size:0x2D4
void minigameHudExtraOpponentUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    UIRecord* rec;
    int i;

    SATURATING_INCREMENT_U16(scene->_18);
    SATURATING_INCREMENT_U16(scene->_1A);
    if (scene->state == MINIGAME_EXTRA_OPPONENT_STATE_START) {
        scene->state++;
    } else if (scene->state == MINIGAME_EXTRA_OPPONENT_STATE_INTRO) {
        rec = HUD_RECORD(scene, 1);
        if ((s32)(rec->frame >> 16) >= minigameHudExtraOpponentFrames[scene->_1E][0]) {
            rec->playMode = UI_PLAY_STOP;
            scene->state = MINIGAME_EXTRA_OPPONENT_STATE_SELECT;
        }
    } else if (scene->state == MINIGAME_EXTRA_OPPONENT_STATE_SELECT) {
        HUD_RECORD(scene, 3)->anchorSub = minigameHudExtraOpponentAnchors[scene->_1E][(s8)g_Minigame.extraOpponentCursor + 4];
        for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
            if (i > g_Minigame.maxExtraOpponents || i < g_Minigame.minExtraOpponents) {
                HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_STOP;
                HUD_RECORD_AT(scene, 4, i)->frame = 6 << 16;
            } else if (i == (s8)g_Minigame.extraOpponentCursor) {
                HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_FORWARD;
                if ((s32)(HUD_RECORD_AT(scene, 4, i)->frame >> 16) >= 5) {
                    HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_STOP;
                }
            } else {
                HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_STOP;
                HUD_RECORD_AT(scene, 4, i)->frame = 0;
            }
        }
        if (g_Minigame.charSelectState != MINIGAME_CHAR_SELECT_STATE_OPPONENT_COUNT) {
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            scene->state = MINIGAME_EXTRA_OPPONENT_STATE_CLOSE;
        }
    } else if (scene->state == MINIGAME_EXTRA_OPPONENT_STATE_CLOSE) {
        if ((s32)(HUD_RECORD(scene, 1)->frame >> 16) >= minigameHudExtraOpponentFrames[scene->_1E][1]) {
            goto remove;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x0012A2B8 size:0x138
void minigameHudDifficultyInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int n;
    int i;

    n = (&g_d_GameSettings._13)[g_Minigame.GameMode_MiniGame];
    if (g_Minigame.challengeModeInd != 0) {
        n = 2;
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudDifficultyRecords);
    for (i = 0; i < 4; i++) {
        if (n >= i) {
            overrideUIPartTexture(scene, i + 2, 1, 0x6B, i);
        } else {
            overrideUIPartTexture(scene, i + 2, 1, 0x6B, 4);
        }
    }
    scene->state = MINIGAME_DIFFICULTY_STATE_START;
    if (g_MatchHudState[0xBF] != 0) {
        HUD_RECORD(scene, 0)->frame = 0x16 << 16;
        scene->state = MINIGAME_DIFFICULTY_STATE_SELECT;
    }
    scene->_18 = 0;
    scene->_1A = 0;
    g_MatchHudState[0xBE] = 1;
    currentDrawingItem->func = minigameHudDifficultyUpdate;
}

// .text:0x00129FF8 size:0x2C0
void minigameHudDifficultyUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int i;

    SATURATING_INCREMENT_U16(scene->_18);
    SATURATING_INCREMENT_U16(scene->_1A);
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT) {
        goto remove;
    }
    if (scene->state == MINIGAME_DIFFICULTY_STATE_START) {
        scene->state++;
    } else if (scene->state == MINIGAME_DIFFICULTY_STATE_INTRO) {
        if ((s32)(HUD_RECORD(scene, 0)->frame >> 16) >= 0xF) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
            scene->state++;
        }
    } else if (scene->state == MINIGAME_DIFFICULTY_STATE_SELECT) {
        for (i = 0; i < 4; i++) {
            if (i == (s8)g_Minigame.selectedDifficulty) {
                if (g_Minigame.charSelectState >= MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM || g_GameLogic.gameStatusStep >= TRANSITION_CALCULATION_TYPE_6) {
                    if ((HUD_RECORD_AT(scene, 2, i)->frame >> 16) <= 0x37) {
                        HUD_RECORD_AT(scene, 2, i)->frame = 0x37 << 16;
                    }
                    HUD_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    if ((HUD_RECORD_AT(scene, 2, i)->frame >> 16) >= 0x37) {
                        HUD_RECORD_AT(scene, 2, i)->frame = 5 << 16;
                    }
                    HUD_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_FORWARD;
                }
            } else {
                HUD_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_STOP;
                HUD_RECORD_AT(scene, 2, i)->frame = 0;
            }
        }
        if (g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_PICK_CHARACTERS) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            scene->state = MINIGAME_DIFFICULTY_STATE_CLOSE;
        }
    } else if (scene->state == MINIGAME_DIFFICULTY_STATE_CLOSE) {
        if ((s32)(HUD_RECORD(scene, 0)->frame >> 16) <= 0) {
            goto remove;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[0xBE] = 0;
}

// .text:0x00129F48 size:0xB0
void minigameHudChallengeDifficultyInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudChallengeDifficultyRecords);
    scene->state = MINIGAME_CHALLENGE_DIFFICULTY_STATE_START;
    if (g_MatchHudState[0xBF] != 0) {
        HUD_RECORD(scene, 0)->frame = 0x16 << 16;
        scene->state = MINIGAME_CHALLENGE_DIFFICULTY_STATE_SELECT;
    }
    scene->_18 = 0;
    scene->_1A = 0;
    g_MatchHudState[0xBE] = 1;
    currentDrawingItem->func = minigameHudChallengeDifficultyUpdate;
}

// .text:0x00129C88 size:0x2C0
void minigameHudChallengeDifficultyUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int i;

    SATURATING_INCREMENT_U16(scene->_18);
    SATURATING_INCREMENT_U16(scene->_1A);
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT) {
        goto remove;
    }
    if (scene->state == MINIGAME_CHALLENGE_DIFFICULTY_STATE_START) {
        scene->state++;
    } else if (scene->state == MINIGAME_CHALLENGE_DIFFICULTY_STATE_INTRO) {
        if ((s32)(HUD_RECORD(scene, 0)->frame >> 16) >= 0xF) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
            scene->state++;
        }
    } else if (scene->state == MINIGAME_CHALLENGE_DIFFICULTY_STATE_SELECT) {
        for (i = 0; i < 3; i++) {
            if (i == (s8)g_Minigame.selectedDifficulty) {
                if (g_Minigame.charSelectState >= MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM || g_GameLogic.gameStatusStep >= TRANSITION_CALCULATION_TYPE_6) {
                    if ((HUD_RECORD_AT(scene, 2, i)->frame >> 16) <= 0x5A) {
                        HUD_RECORD_AT(scene, 2, i)->frame = 0x5A << 16;
                    }
                    HUD_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    if ((HUD_RECORD_AT(scene, 2, i)->frame >> 16) >= 0x5A) {
                        HUD_RECORD_AT(scene, 2, i)->frame = 0xA << 16;
                    }
                    HUD_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_FORWARD;
                }
            } else {
                HUD_RECORD_AT(scene, 2, i)->playMode = UI_PLAY_STOP;
                HUD_RECORD_AT(scene, 2, i)->frame = 0;
            }
        }
        if (g_Minigame.charSelectState == MINIGAME_CHAR_SELECT_STATE_PICK_CHARACTERS) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            scene->state = MINIGAME_CHALLENGE_DIFFICULTY_STATE_CLOSE;
        }
    } else if (scene->state == MINIGAME_CHALLENGE_DIFFICULTY_STATE_CLOSE) {
        if ((s32)(HUD_RECORD(scene, 0)->frame >> 16) <= 0) {
            goto remove;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[0xBE] = 0;
}

// .text:0x00129A18 size:0x270
void minigameHudSelectMenuInit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int n;
    int i;
    int j;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudSelectMenuRecords);
    HUD_RECORD(scene, 0)->frame = 0;
    scene->state = 0;
    n = (s8)g_Minigame.selectMenuCursor;
    if (n >= 5) {
        scene->state = n - 4;
    }
    for (i = 0, j = 0; i < 7; i++) {
        HUD_RECORD_AT(scene, 0xE, i)->elementIndex = minigameHudSelectMenuGameElements[minigameSelectMenuGameIDs[i]];
        if (g_d_GameSettings._12 < 1 && minigameSelectMenuGameIDs[i] == MINI_GAME_ID_STAR_DASH) {
            HUD_RECORD_AT(scene, 0xE, i)->elementIndex = minigameHudSelectMenuGameElements[0];
        } else if (g_d_GameSettings._12 < 2 && minigameSelectMenuGameIDs[i] == MINI_GAME_ID_MARIO_GRAND_PRIX) {
            HUD_RECORD_AT(scene, 0xE, i)->elementIndex = minigameHudSelectMenuGameElements[0];
        }
        if (i < scene->state) {
            HUD_RECORD(scene, i)->frame = minigameHudSelectMenuFrames[0] << 16;
        } else if (j >= 5) {
            HUD_RECORD(scene, i)->frame = minigameHudSelectMenuFrames[6] << 16;
        } else {
            j++;
            HUD_RECORD(scene, i)->frame = minigameHudSelectMenuFrames[j] << 16;
        }
    }
    g_MatchHudState[0xDA] = 0;
    g_MatchHudState[0xBB] = 0;
    SET_MENU(MENU_HEADER_MINIGAME_SELECT);
    g_MatchHudState[0xBA] = g_MatchHudState[0xB9];
    g_MatchHudState[0xBD] = 0;
    scene->_18 = MINIGAME_SELECT_MENU_PHASE_INTRO;
    scene->_1E = 0;
    currentDrawingItem->func = minigameHudSelectMenuUpdate;
}

// .text:0x0012955C size:0x4BC
void minigameHudSelectMenuUpdate(void) {
    MinigameHudScene* scene;
    UIRecord* rec;
    int i;
    int idx;

    scene = (MinigameHudScene*)currentDrawingItem;
    g_MatchHudState[0xBB] = 0;
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (scene->_18 == MINIGAME_SELECT_MENU_PHASE_INTRO) {
        for (i = 7; i < 14; i++) {
            rec = HUD_RECORD(scene, i);
            if ((rec->frame >> 16) >= 8) {
                rec->playMode = UI_PLAY_STOP;
                scene->_18 = MINIGAME_SELECT_MENU_PHASE_ACTIVE;
            }
        }
    } else if (scene->_18 == MINIGAME_SELECT_MENU_PHASE_ACTIVE) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_3) {
            scene->_18 = MINIGAME_SELECT_MENU_PHASE_CLOSING;
            return;
        }
        for (i = 0; i < 7; i++) {
            if (i == (s8)g_Minigame.selectMenuCursor) {
                HUD_RECORD_PLUS(scene, i, 7)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD_PLUS(scene, i, 14)->playMode = UI_PLAY_FORWARD;
            } else {
                rec = HUD_RECORD_PLUS(scene, i, 7);
                if ((rec->frame >> 16) > 8) {
                    rec->playMode = UI_PLAY_BACKWARD;
                    g_MatchHudState[0xBB] = 1;
                } else {
                    rec->playMode = UI_PLAY_STOP;
                }
                HUD_RECORD_PLUS(scene, i, 14)->playMode = UI_PLAY_STOP;
                HUD_RECORD_PLUS(scene, i, 14)->frame = 0;
            }
        }
        if (*(s8*)&g_Minigame.selectMenuCursor < scene->state) {
            for (i = 0; i < 7; i++) {
                idx = i - (s8)g_Minigame.selectMenuCursor + 1;
                if (idx >= 6) {
                    idx = 6;
                }
                if ((HUD_RECORD(scene, i)->frame >> 16) < minigameHudSelectMenuFrames[idx]) {
                    HUD_RECORD(scene, i)->playMode = UI_PLAY_FORWARD;
                    g_MatchHudState[0xBB] = 1;
                } else {
                    HUD_RECORD(scene, i)->playMode = UI_PLAY_STOP;
                }
            }
            if (g_MatchHudState[0xBB] == 0) {
                scene->state = (s8)g_Minigame.selectMenuCursor;
            }
        } else if (*(s8*)&g_Minigame.selectMenuCursor > scene->state + 4) {
            for (i = 0; i < 7; i++) {
                idx = 5 - (s8)g_Minigame.selectMenuCursor + i;
                if (idx < 0) {
                    idx = 0;
                }
                if ((HUD_RECORD(scene, i)->frame >> 16) > minigameHudSelectMenuFrames[idx]) {
                    HUD_RECORD(scene, i)->playMode = UI_PLAY_BACKWARD;
                    g_MatchHudState[0xBB] = 1;
                } else {
                    HUD_RECORD(scene, i)->playMode = UI_PLAY_STOP;
                }
            }
            if (g_MatchHudState[0xBB] == 0) {
                scene->state = (s8)g_Minigame.selectMenuCursor - 4;
            }
        }
    } else {
        // BUG: an assignment where a comparison was meant, so it is always true
        if ((scene->_18 = MINIGAME_SELECT_MENU_PHASE_CLOSING) != 0) {
            for (i = 7; i < 14; i++) {
                HUD_RECORD(scene, i)->playMode = UI_PLAY_BACKWARD;
            }
            HUD_RECORD(scene, 21)->playMode = UI_PLAY_BACKWARD;
            if ((HUD_RECORD_AT(scene, 7, (s8)g_Minigame.selectMenuCursor)->frame >> 16) == 0) {
                goto remove;
            }
        }
    }
    if (scene->state == 0) {
        HUD_RECORD(scene, 22)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        HUD_RECORD(scene, 22)->flags |= UI_FLAG_VISIBLE;
    }
    if (scene->state < 2) {
        HUD_RECORD(scene, 23)->flags |= UI_FLAG_VISIBLE;
    } else {
        HUD_RECORD(scene, 23)->flags &= ~UI_FLAG_VISIBLE;
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x00129458 size:0x104
void minigameHudEndGameGraphics(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME && g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1) {
        g_MatchHudState[0xB7] = 0;
        g_MatchHudState[0xB6] = 0;
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY && g_Minigame.multiPlayerInd == 0
            && g_Minigame.grandPrixInd == 0 && g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
            insertSceneTask(mm_DrawResultCode, 2);
        }
        insertSceneTask(minigameHud_finalScores, 2);
        insertSceneTask(minigameHudResultBannerInit, 2);
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU) {
        if (pauseControl.state == MINIGAME_PAUSE_STATE_EXIT || g_GameLogic.framesOfExitingToMenu != 0) {
            g_MatchHudState[0xB7] = 1;
        }
    }
}

// .text:0x001293D0 size:0x88
void minigameHudGraphics0x27(void) {
    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
        insertSceneTask(minigameHudResultBannerInit, 2);
    }
    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_5 && g_GameLogic.framesInGameStatus_copy == 1) {
        insertSceneTask(messageBox_init, 2);
    }
    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_6) {
        messageBox_close();
    }
}

// .text:0x00129370 size:0x60 mapped:0x80768404
void minigameHudResultBannerInit(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    addGraphicsElementToScene(node, minigameHudResultBannerRecords);
    ((MinigameHudScene*)node)->_18 = 0;
    ((MinigameHudScene*)node)->_1A = 0;
    currentDrawingItem->func = minigameHudResultBannerUpdate;
}

// .text:0x00128C18 size:0x758 mapped:0x80767CAC
void minigameHudResultBannerUpdate(void) {
    VecXYZ pos;
    int x;
    int y;
    s32 i;
    s32 count;
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u8 id;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        if (pauseControl.state == TOY_FIELD_PAUSE_STATE_POST_EXIT) {
            goto remove;
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU) {
        if (pauseControl.state == MINIGAME_PAUSE_STATE_EXIT) {
            goto remove;
        }
        if (g_GameLogic.framesOfExitingToMenu != 0) {
            goto remove;
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_0x26 || g_GameLogic.gameStatus == GAME_STATUS_0x24) {
        goto remove;
    }
    if (g_MatchHudState[0xB8] == 2) {
        g_MatchHudState[0xB8] = 0;
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        return;
    }
    if (g_MatchHudState[0xB8] == 0) {
        return;
    }
    g_MatchHudState[0xB8] = 0;
    if (g_GameLogic.gameStatus == GAME_STATUS_0x27 && g_Minigame.grandPrixFinalHumanCount == 1) {
        i = FALSE;
        for (count = 0; count < MINIGAME_PLAYER_COUNT; count++) {
            if (g_Minigame.grandPrixRanks[count][0] == g_Minigame.soloPlayerSlot && g_Minigame.grandPrixRanks[count][1] == 0) {
                i = TRUE;
                break;
            }
        }
        if (g_Minigame.grandPrixRanks[0][1] == 0 && g_Minigame.grandPrixRanks[1][1] == 0 && g_Minigame.grandPrixRanks[2][1] == 0
            && g_Minigame.grandPrixRanks[3][1] == 0) {
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[2];
        } else if (i) {
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[8];
        } else {
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[10];
        }
        HUD_RECORD(scene, 0)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 0)->frame = 0;
        HUD_RECORD(scene, 0)->pos.x = 0.0f;
        HUD_RECORD(scene, 0)->pos.y = 0.0f;
        return;
    }
    if (g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE
        || (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_Minigame.soloPlayerSlot >= 0
            && g_Minigame.newRecordRank != 0)) {
        if (g_Minigame.newRecordRank == 1) {
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[7];
        } else if (g_Minigame.newRecordRank != 0) {
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[6];
        } else {
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[5];
        }
        HUD_RECORD(scene, 0)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 0)->frame = 0;
        HUD_RECORD(scene, 0)->pos.x = 0.0f;
        HUD_RECORD(scene, 0)->pos.y = 0.0f;
        return;
    }
    if (g_Minigame.miniGameNumberOfParticipants > 1) {
        if (g_Minigame.challenge_minigame_haven_tWonYetIndicator != 0) {
            HUD_RECORD(scene, 0)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 0)->elementIndex = minigameHudResultBannerElements[2];
            HUD_RECORD(scene, 0)->pos.x = 0.0f;
            HUD_RECORD(scene, 0)->pos.y = 0.0f;
        } else {
            for (i = 0, count = 0; i < MINIGAME_PLAYER_COUNT; i++) {
                if (g_Minigame.playerSlots.rank[i] == 1) {
                    getAnimRelatedCoordinates(g_Minigame.playerSlots.characterIndex[i], 9, &pos);
                    id = g_Minigame.playerSlots.charID[i];
                    pos.y = (f32)((0.01f * -(f32)characterHeightsCm[id]) * charSizeMultipliers[id][0]) - 0.5f;
                    projectWorldToScreen(&x, &y, 0, pos.x, pos.y, pos.z);
                    x = hudPlayerPositions[g_Minigame.miniGameNumberOfParticipants - 1][i];
                    HUD_RECORD(scene, count)->flags |= UI_FLAG_VISIBLE;
                    HUD_RECORD(scene, count)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD(scene, count)->pos.x = x;
                    HUD_RECORD(scene, count)->pos.y = y;
                    HUD_RECORD(scene, count)->elementIndex = minigameHudResultBannerElements[1];
                    count++;
                }
            }
        }
        return;
    }
    if (g_Minigame.pointsReqToWin_challenge != 0) {
        count = 0;
        for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
            if (g_Minigame.playerSlots.characterIndex[i] >= 0) {
                HUD_RECORD(scene, count)->flags |= UI_FLAG_VISIBLE;
                HUD_RECORD(scene, count)->playMode = UI_PLAY_FORWARD;
                if (g_Minigame.winLossResult == MINIGAME_RESULT_WIN) {
                    HUD_RECORD(scene, count)->elementIndex = minigameHudResultBannerElements[0];
                } else {
                    HUD_RECORD(scene, count)->elementIndex = minigameHudResultBannerElements[4];
                }
                count++;
            }
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    if (g_Minigame.challengeModeInd != 0) {
        menuNumber.removeNow = 1;
    }
}

// .text:0x00128B90 size:0x88 mapped:0x80767C24
void minigameHudPauseHelpBannerInit(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    minigameHudPauseHelpBannerRecords[0].elementIndex = minigameHudPauseHelpBannerElements[g_Minigame.GameMode_MiniGame][0];
    minigameHudPauseHelpBannerRecords[1].elementIndex = minigameHudPauseHelpBannerElements[g_Minigame.GameMode_MiniGame][1];
    addGraphicsElementToScene(node, minigameHudPauseHelpBannerRecords);
    ((MinigameHudScene*)node)->state = MINIGAME_PAUSE_HELP_BANNER_STATE_OPENING;
    currentDrawingItem->func = minigameHudPauseHelpBannerUpdate;
}

// .text:0x00128A38 size:0x158 mapped:0x80767ACC
void minigameHudPauseHelpBannerUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    UIRecord* rec;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (scene->state == MINIGAME_PAUSE_HELP_BANNER_STATE_OPENING) {
        rec = HUD_RECORD(scene, 0);
        if ((rec->frame >> 16) >= 10) {
            rec->playMode = UI_PLAY_STOP;
            scene->state++;
        }
        return;
    }
    if (scene->state == MINIGAME_PAUSE_HELP_BANNER_STATE_WAIT_LEAVE) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            if (pauseControl.state == PAUSE_HELP_STATE_LEAVE) {
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                scene->state++;
            }
        } else {
            if (pauseControl.minigameHelpState == MINIGAME_PAUSE_HELP_STAGE_CLOSING) {
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                scene->state++;
            }
        }
        return;
    }
    if (scene->state == MINIGAME_PAUSE_HELP_BANNER_STATE_CLOSE) {
        if ((HUD_RECORD(scene, 0)->frame >> 16) >= 0x14) {
            goto remove;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x00127B68 size:0xED0 mapped:0x80766BFC
void minigameHudResultsScene(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    MinigameHudScene* self = (MinigameHudScene*)currentDrawingItem;
    s16 out[8];
    MiniGrandPrixScoreInput in;
    s16 diff;
    s16 step;
    u32 i;
    int slot;
    int character;
    s16 n;

    if (scene->state >= MINIGAME_RESULTS_STATE_DONE) {
        *(u32*)&g_Minigame.resultsScene = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (g_GameLogic.gameStatus != GAME_STATUS_0x24) {
        *(u32*)&g_Minigame.resultsScene = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    minigameFillGrandPrixScoreInput(&in);
    calcGrandPrixPoints(out, (u8*)&in);
    switch (scene->state) {
    case MINIGAME_RESULTS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, hudResultRecords);
        slot = (s8)g_Minigame.soloPlayerSlot;
        character = g_Minigame.playerSlots.characterIndex[slot];
        HUD_RECORD(scene, 2)->frame = inMemRoster[0][character].stats.CharID << 16;
        i = 0;
        do {
            HUD_RECORD(scene, in.bytes[i] + 3)->anchorSub = hudResultAnchors[i];
            i++;
        } while (i < GRAND_PRIX_ROUND_COUNT);
        n = in.vals[0];
        if (n > 9999) {
            n = 9999;
        }
        overrideUIPartTexture(scene, 4, 4, 6, n >= 1000 ? n % 10000 / 1000 : 10);
        overrideUIPartTexture(scene, 4, 3, 6, n >= 100 ? n % 1000 / 100 : 10);
        overrideUIPartTexture(scene, 4, 2, 6, n >= 10 ? n % 100 / 10 : 10);
        overrideUIPartTexture(scene, 4, 1, 6, n % 10);
        n = in.vals[1];
        if (n > 9999) {
            n = 9999;
        }
        if (n >= 1000) {
            HUD_RECORD(scene, 5)->elementIndex = 0x76;
        } else if (n >= 100) {
            HUD_RECORD(scene, 5)->elementIndex = 0x77;
        } else if (n >= 10) {
            HUD_RECORD(scene, 5)->elementIndex = 0x78;
        } else {
            HUD_RECORD(scene, 5)->elementIndex = 0x79;
        }
        overrideUIPartTexture(scene, 5, 4, 6, n % 10000 / 1000);
        overrideUIPartTexture(scene, 5, 3, 6, n % 1000 / 100);
        overrideUIPartTexture(scene, 5, 2, 6, n % 100 / 10);
        overrideUIPartTexture(scene, 5, 1, 6, n % 10);
        n = in.vals[2];
        if (n > 9999) {
            n = 9999;
        }
        overrideUIPartTexture(scene, 6, 4, 6, n >= 1000 ? n % 10000 / 1000 : 10);
        overrideUIPartTexture(scene, 6, 3, 6, n >= 100 ? n % 1000 / 100 : 10);
        overrideUIPartTexture(scene, 6, 2, 6, n >= 10 ? n % 100 / 10 : 10);
        overrideUIPartTexture(scene, 6, 1, 6, n % 10);
        n = in.vals[3];
        if (n > 99) {
            n = 99;
        }
        if (n >= 10) {
            HUD_RECORD(scene, 7)->elementIndex = 0x7C;
        } else {
            HUD_RECORD(scene, 7)->elementIndex = 0x7D;
        }
        overrideUIPartTexture(scene, 7, 2, 6, n % 100 / 10);
        overrideUIPartTexture(scene, 7, 1, 6, n % 10);
        n = in.vals[4];
        if (n > 999) {
            n = 999;
        }
        overrideUIPartTexture(scene, 8, 3, 6, n >= 100 ? n % 1000 / 100 : 10);
        overrideUIPartTexture(scene, 8, 2, 6, n >= 10 ? n % 100 / 10 : 10);
        overrideUIPartTexture(scene, 8, 1, 6, n % 10);
        n = in.vals[5];
        if (n > 999) {
            n = 999;
        }
        if (n >= 100) {
            HUD_RECORD(scene, 9)->elementIndex = 0x7E;
        } else if (n >= 10) {
            HUD_RECORD(scene, 9)->elementIndex = 0x7F;
        } else {
            HUD_RECORD(scene, 9)->elementIndex = 0x80;
        }
        overrideUIPartTexture(scene, 9, 3, 6, n % 1000 / 100);
        overrideUIPartTexture(scene, 9, 2, 6, n % 100 / 10);
        overrideUIPartTexture(scene, 9, 1, 6, n % 10);
        overrideUIPartTexture(scene, 10, 1, 0x71, in.placeRank);
        n = in.extra;
        if (n > 99) {
            n = 99;
        }
        overrideUIPartTexture(scene, 11, 2, 6, n >= 10 ? n % 100 / 10 : 10);
        overrideUIPartTexture(scene, 11, 1, 6, n % 10);
        n = sumGrandPrixPoints(out);
        if (n > 9999) {
            n = 9999;
        }
        overrideUIPartTexture(scene, 0x1D, 4, 0x74, n % 10000 / 1000);
        overrideUIPartTexture(scene, 0x1D, 3, 0x74, n % 1000 / 100);
        overrideUIPartTexture(scene, 0x1D, 2, 0x74, n % 100 / 10);
        overrideUIPartTexture(scene, 0x1D, 1, 0x74, n % 10);
        n = sumGrandPrixPoints(out);
        if (n > 9999) {
            n = 9999;
        }
        HUD_RECORD(scene, 30)->elementIndex = hudResultElements[(u8)getGrandPrixRank(n)];
        scene->state = MINIGAME_RESULTS_STATE_ROWS_WAIT;
        break;
    case MINIGAME_RESULTS_STATE_ROWS_WAIT:
        if (hudRecordFinished(HUD_RECORD(scene, 0)) != FALSE) {
            if (hudRecordFinished(HUD_RECORD(scene, 1))) {
                if (hudRecordFinished(HUD_RECORD(scene, 3))) {
                    HUD_RECORD(scene, 28)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD(scene, 29)->playMode = UI_PLAY_FORWARD;
                    callSfx(minigameSoundIDs[0x30]);
                    scene->state = MINIGAME_RESULTS_STATE_TOTAL_WAIT;
                }
            }
        }
        break;
    case MINIGAME_RESULTS_STATE_TOTAL_WAIT:
        if (hudRecordFinished(HUD_RECORD(scene, 29)) != FALSE) {
            HUD_RECORD(scene, 30)->playMode = UI_PLAY_FORWARD;
            callSfx(minigameSoundIDs[0x31]);
            scene->state = MINIGAME_RESULTS_STATE_RANK_WAIT;
        }
        break;
    case MINIGAME_RESULTS_STATE_RANK_WAIT:
        if (hudRecordFinished(HUD_RECORD(scene, 30))) {
            scene->state = MINIGAME_RESULTS_STATE_HOLD;
        }
        break;
    case MINIGAME_RESULTS_STATE_HOLD:
        scene->_18 = 1;
        if (scene->_1A != 0) {
            scene->state = MINIGAME_RESULTS_STATE_CLOSE;
        }
        break;
    case MINIGAME_RESULTS_STATE_CLOSE:
        scene->state = MINIGAME_RESULTS_STATE_DONE;
        break;
    case MINIGAME_RESULTS_STATE_DONE:
        break;
    }
    i = 0;
    do {
        if (hudRecordFrame(scene, 3) >= hudResultThresholds[i]) {
            if ((HUD_RECORD(scene, 3)->frame >> 16) == hudResultThresholds[i]) {
                callSfx(minigameSoundIDs[0x2F]);
            }
            if (i < GRAND_PRIX_ROUND_COUNT) {
                diff = out[in.bytes[i] - 1] - self->shownValues[i];
            } else if (i == 6) {
                diff = out[6] - self->shownValues[i];
            } else {
                diff = out[7] - self->shownValues[i];
            }
            if (diff != 0) {
                step = diff / 3;
                if (step != 0) {
                    self->shownValues[i] += step;
                } else {
                    self->shownValues[i] += 1;
                }
            }
            n = self->shownValues[i];
            if (n > 999) {
                n = 999;
            }
        } else {
            n = 0;
        }
        overrideUIPartTexture(scene, i + 0x14, 3, 0x74, n % 1000 / 100);
        overrideUIPartTexture(scene, i + 0x14, 2, 0x74, n % 100 / 10);
        overrideUIPartTexture(scene, i + 0x14, 1, 0x74, n % 10);
    } while (++i < 8);
}

// .text:0x001274B4 size:0x6B4 mapped:0x80766548
void minigameHudHighScoreTable(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    MinigameResultEntry* entry;
    s16 count;
    u32 i;
    s16 score;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_HIGH_SCORE_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, hudHighScoreRecords);
        if (g_Minigame.grandPrixInd != 0) {
            HUD_RECORD(scene, 1)->elementIndex = US_JP(0xB1, 0xAF);
        } else {
            HUD_RECORD(scene, 1)->elementIndex = hudHighScoreIcons[g_Minigame.GameMode_MiniGame];
        }
        if (g_Minigame.grandPrixInd == FALSE && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_NONE) {
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        }
        entry = minigameGetScoreTable();
        for (i = 0; i < MINIGAME_SCORE_ROW_COUNT; i++) {
            if (g_Minigame.grandPrixInd != 0) {
                HUD_RECORD_AT(scene, 5, i)->frame = 7 << 16;
            } else {
                HUD_RECORD_AT(scene, 5, i)->frame = hudHighScoreFrames[g_Minigame.GameMode_MiniGame] << 16;
            }
            HUD_RECORD_AT(scene, 0x14, i)->frame = (u32)entry[i].charID << 16;
            overrideUIPartTexture(scene, i + 0x32, 1, 0x12, i);
            score = entry[i].score;
            if (g_Minigame.grandPrixInd != 0) {
                if (score > 9999) {
                    score = 9999;
                }
            } else if (score > minigameScoreCaps[g_Minigame.GameMode_MiniGame]) {
                score = minigameScoreCaps[g_Minigame.GameMode_MiniGame];
            }
            overrideUIPartTexture(scene, 0x41 + i * 4, 1, 0x16, score % 10000 / 1000);
            overrideUIPartTexture(scene, 0x42 + i * 4, 1, 0x16, score % 1000 / 100);
            overrideUIPartTexture(scene, 0x43 + i * 4, 1, 0x16, score % 100 / 10);
            overrideUIPartTexture(scene, 0x44 + i * 4, 1, 0x16, score % 10);
            if (g_Minigame.grandPrixInd != 0) {
                HUD_RECORD_AT(scene, 0x5F, i)->frame = (u8)getGrandPrixRank(entry[i].score) << 16;
                HUD_RECORD_AT(scene, 0x5A, i)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD_AT(scene, 0x64, i)->playMode = UI_PLAY_FORWARD;
            } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
                count = entry[i].count;
                if (count > 999) {
                    count = 999;
                }
                if (count >= 100) {
                    overrideUIPartTexture(scene, i + 0x55, 5, 6, count % 1000 / 100);
                } else {
                    overrideUIPartTexture(scene, i + 0x55, 5, 6, 10);
                }
                if (count >= 10) {
                    overrideUIPartTexture(scene, i + 0x55, 4, 6, count % 100 / 10);
                } else {
                    overrideUIPartTexture(scene, i + 0x55, 4, 6, 10);
                }
                overrideUIPartTexture(scene, i + 0x55, 3, 6, count % 10);
                HUD_RECORD_AT(scene, 0x55, i)->playMode = UI_PLAY_FORWARD;
            }
        }
        scene->state = MINIGAME_HIGH_SCORE_STATE_ROW_SOUNDS;
        break;
    case MINIGAME_HIGH_SCORE_STATE_ROW_SOUNDS:
        for (i = 0; i < MINIGAME_SCORE_ROW_COUNT; i++) {
            if (i != g_Minigame.newRecordRow) {
                minigameHudSeekRecordFrame(scene, i + 10, 10);
            }
            if ((HUD_RECORD(scene, 4)->frame >> 16) == hudHighScoreDelays[i]) {
                if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_NONE) {
                    callSfx(minigameSoundIDs[0x2F]);
                } else {
                    toyPlaySound(0x1D);
                }
            }
        }
        break;
    }
}

// .text:0x00126604 size:0xEB0 mapped:0x80765698
void minigameHudHelpInit(void) {
    int n;
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int i;
    int k;
    int slot;
    int mode;

    mode = g_Minigame.GameMode_MiniGame;
    if (g_GameLogic.gameStatus == GAME_STATUS_0x28) {
        mode = MINI_GAME_ID_MARIO_GRAND_PRIX;
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudHelpRecords);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.gameStatus == GAME_STATUS_PAUSED) {
        for (i = 0; i < 6; i++) {
            HUD_RECORD(scene, i)->layer = 2;
        }
    }
    HUD_RECORD(scene, 9)->elementIndex = minigameHudHelpParticipantElements[g_Minigame.miniGameNumberOfParticipants - 1];
    HUD_RECORD(scene, 8)->elementIndex = minigameHudHelpGameElements[mode][4];
    i = 0;
    for (k = 0; k < MINIGAME_PLAYER_COUNT; k++) {
        if (g_Minigame.playerSlots.characterIndex[k] >= 0) {
            slot = g_Minigame.playerSlots.characterIndex[k];
            HUD_RECORD_AT(scene, 0xE, i)->frame = slot << 16;
            if (g_Minigame.playerSlots.aiControlledInd[k] != 0) {
                slot += 4;
            }
            HUD_RECORD_AT(scene, 0x16, i)->frame = slot << 16;
            HUD_RECORD_AT(scene, 0x12, i)->frame = g_Minigame.playerSlots.charID[i] << 16;
            i++;
            if (i >= g_Minigame.miniGameNumberOfParticipants) {
                break;
            }
        }
    }
    if (g_Minigame.grandPrixInd != 0 || g_Minigame.multiPlayerInd != 0
        || g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        for (i = 0x25; i < 0x2A; i++) {
            HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    } else if (g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
        HUD_RECORD(scene, 0x29)->flags |= UI_FLAG_VISIBLE;
        n = g_MinigameRecords.scores[g_Minigame.GameMode_MiniGame][0].score;
        HUD_RECORD(scene, 0x28)->frame = g_MinigameRecords.scores[g_Minigame.GameMode_MiniGame][0].charID << 16;
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
            HUD_RECORD(scene, 0x26)->elementIndex = 0xD;
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
                overrideUIPartTexture(scene, 0x26, 6, 0x12, g_Minigame.soloMinigameDifficulty + 4);
            } else {
                overrideUIPartTexture(scene, 0x26, 6, 0x12, g_Minigame.soloMinigameDifficulty);
            }
            if (n > 999) {
                n = 999;
            }
            if (n < 100) {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, n / 100 % 10);
            }
            if (n < 10) {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, n / 10 % 10);
            }
            overrideUIPartTexture(scene, 0x26, 3, 0x13, n % 10);
        } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_CHAINCHOMP_SPRINT) {
            HUD_RECORD(scene, 0x26)->elementIndex = 0xC;
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
                overrideUIPartTexture(scene, 0x26, 5, 0x12, g_Minigame.soloMinigameDifficulty + 4);
            } else {
                overrideUIPartTexture(scene, 0x26, 5, 0x12, g_Minigame.soloMinigameDifficulty);
            }
            if (n > 99) {
                n = 99;
            }
            if (n < 10) {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, n / 10);
            }
            overrideUIPartTexture(scene, 0x26, 2, 0x13, n % 10);
        } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
            HUD_RECORD(scene, 0x26)->elementIndex = 0xB;
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
                overrideUIPartTexture(scene, 0x26, 7, 0x12, g_Minigame.soloMinigameDifficulty + 4);
            } else {
                overrideUIPartTexture(scene, 0x26, 7, 0x12, g_Minigame.soloMinigameDifficulty);
            }
            overrideUIPartTexture(scene, 0x26, 1, 0x13, 10);
            if (n > 999) {
                n = 999;
            }
            if (n < 100) {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, n / 100 % 10);
            }
            if (n < 10) {
                overrideUIPartTexture(scene, 0x26, 3, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 3, 0x13, n / 10 % 10);
            }
            overrideUIPartTexture(scene, 0x26, 4, 0x13, n % 10);
        } else {
            HUD_RECORD(scene, 0x26)->elementIndex = 0xB;
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
                overrideUIPartTexture(scene, 0x26, 7, 0x12, g_Minigame.soloMinigameDifficulty + 4);
            } else {
                overrideUIPartTexture(scene, 0x26, 7, 0x12, g_Minigame.soloMinigameDifficulty);
            }
            if (n > 9999) {
                n = 9999;
            }
            if (n < 1000) {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, n / 1000);
            }
            if (n < 100) {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, n / 100 % 10);
            }
            if (n < 10) {
                overrideUIPartTexture(scene, 0x26, 3, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 3, 0x13, n / 10 % 10);
            }
            overrideUIPartTexture(scene, 0x26, 4, 0x13, n % 10);
        }
    } else {
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY
            || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
            HUD_RECORD(scene, 0x26)->elementIndex = 0x11;
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
                overrideUIPartTexture(scene, 0x26, 7, 0x12, g_Minigame.soloMinigameDifficulty + 4);
            } else {
                overrideUIPartTexture(scene, 0x26, 7, 0x12, g_Minigame.soloMinigameDifficulty);
            }
            if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
                n = bOD_challenge_nPitches_Points[g_Minigame.soloMinigameDifficulty][1];
            } else {
                n = bB_challengePointsRequired[g_Minigame.soloMinigameDifficulty];
            }
            if (n < 1000) {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 1, 0x13, n / 1000);
            }
            if (n < 100) {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 2, 0x13, n / 100 % 10);
            }
            if (n < 10) {
                overrideUIPartTexture(scene, 0x26, 3, 0x13, 10);
            } else {
                overrideUIPartTexture(scene, 0x26, 3, 0x13, n / 10 % 10);
            }
            overrideUIPartTexture(scene, 0x26, 4, 0x13, n % 10);
        } else {
            HUD_RECORD(scene, 0x26)->elementIndex = 0x10;
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
                overrideUIPartTexture(scene, 0x26, 3, 0x12, g_Minigame.soloMinigameDifficulty + 4);
            } else {
                overrideUIPartTexture(scene, 0x26, 3, 0x12, g_Minigame.soloMinigameDifficulty);
            }
        }
        HUD_RECORD(scene, 0x27)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (g_Minigame.multiPlayerInd != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
        || g_GameLogic.gameStatus == GAME_STATUS_0x28) {
        HUD_RECORD(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
    } else if (g_d_GameSettings.exhibitionMatchInd == 0) {
        overrideUIPartTexture(scene, 5, 1, minigameHudHelpGameElements[mode][3], g_Minigame.soloMinigameDifficulty + 4);
    } else {
        overrideUIPartTexture(scene, 5, 1, minigameHudHelpGameElements[mode][3], g_Minigame.soloMinigameDifficulty);
    }
    HUD_RECORD(scene, 3)->elementIndex = minigameHudHelpGameElements[mode][0];
    HUD_RECORD(scene, 4)->elementIndex = minigameHudHelpGameElements[mode][1];
    HUD_RECORD(scene, 5)->elementIndex = minigameHudHelpGameElements[mode][2];
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.gameStatus != GAME_STATUS_PAUSED) {
        overrideUIPartTexture(scene, 0x20, 1, US_JP(0x116, 0x112), 0xF);
        overrideUIPartTexture(scene, 0x21, 1, US_JP(0x116, 0x112), 0x10);
        overrideUIPartTexture(scene, 0x22, 1, US_JP(0x116, 0x112), 0x11);
        overrideUIPartTexture(scene, 0x23, 1, US_JP(0x116, 0x112), 0x12);
        overrideUIPartTexture(scene, 0x24, 1, US_JP(0x116, 0x112), 0x13);
        HUD_RECORD_AT(scene, 0x20, g_Minigame.toyField_inningOptions[0])->elementIndex = US_JP(0xF2, 0xEE);
    } else {
        HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (g_Minigame.pauseInd != 0) {
        for (i = 0; i < 6; i++) {
            HUD_RECORD(scene, i)->layer = 2;
        }
    }
    scene->state = g_Minigame.helpPage;
    scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSED;
    scene->_20 = 0;
    currentDrawingItem->func = minigameHudHelpUpdate;
}

// .text:0x001258C0 size:0xD44 mapped:0x80764954
void minigameHudHelpUpdate(void) {
    MinigameHudScene* scene;
    int i;

    scene = (MinigameHudScene*)currentDrawingItem;
    g_MatchHudState[0xC4] = 0;
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_0x29) {
        goto remove;
    }
    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_9) {
        goto remove;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_0x28) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_6) {
            goto remove;
        }
    } else if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_11) {
        goto remove;
    }
    if (scene->_1E == MINIGAME_HELP_PANEL_STATE_CLOSED) {
        scene->state = g_Minigame.helpPage;
        HUD_RECORD(scene, 28)->flags &= ~UI_FLAG_VISIBLE;
        if (scene->state == 0) {
            HUD_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 9)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 8)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 26)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 37)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 3)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 7)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 9)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 8)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 26)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 6)->flags |= UI_FLAG_VISIBLE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                HUD_RECORD(scene, 28)->flags |= UI_FLAG_VISIBLE;
                HUD_RECORD(scene, 28)->playMode = UI_PLAY_FORWARD;
            }
            if (g_Minigame.challengeModeInd != 0) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    SET_MENU(MENU_HEADER_CHALLENGE_TOY_FIELD_START);
                } else {
                    SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_START);
                }
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                SET_MENU(MENU_HEADER_TOY_FIELD_START);
            } else if (g_Minigame.grandPrixInd != 0) {
                if (g_GameLogic.gameStatus == GAME_STATUS_0x28) {
                    SET_MENU(MENU_HEADER_GRAND_PRIX_START);
                } else {
                    SET_MENU(MENU_HEADER_GRAND_PRIX_NEXT_GAME);
                }
            } else {
                SET_MENU(MENU_HEADER_MINIGAME_START);
            }
        } else {
            if (g_Minigame.multiPlayerInd != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                || g_GameLogic.gameStatus == GAME_STATUS_0x28) {
                HUD_RECORD(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
            } else if (g_Minigame.helpPage == 2) {
                HUD_RECORD(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
            } else {
                HUD_RECORD(scene, 5)->flags |= UI_FLAG_VISIBLE;
            }
            HUD_RECORD(scene, 4)->frame = minigameHelpPageIDs[g_Minigame.GameMode_MiniGame][g_Minigame.helpPageMode][g_Minigame.helpPage - 1] << 16;
            if (scene->_20 == 0) {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD(scene, 3)->frame = 0;
            } else {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD(scene, 3)->frame = 0x14 << 16;
            }
            HUD_RECORD(scene, 3)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 9)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 8)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 26)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            if (g_Minigame.challengeModeInd != 0) {
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    SET_MENU(MENU_HEADER_CHALLENGE_TOY_FIELD_RULES);
                } else {
                    SET_MENU(MENU_HEADER_CHALLENGE_MINIGAME_RULES);
                }
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                SET_MENU(MENU_HEADER_TOY_FIELD_RULES);
            } else if (g_GameLogic.gameStatus == GAME_STATUS_0x28) {
                SET_MENU(MENU_HEADER_GRAND_PRIX_RULES);
            } else {
                SET_MENU(MENU_HEADER_MINIGAME_RULES);
            }
        }
        g_MatchHudState[0xC4] = 1;
        scene->_1E = MINIGAME_HELP_PANEL_STATE_OPENING;
    } else if (scene->_1E == MINIGAME_HELP_PANEL_STATE_OPENING) {
        if (scene->state == 0) {
            if (hudRecordFinished(HUD_RECORD(scene, 7))) {
                scene->_1E = MINIGAME_HELP_PANEL_STATE_OPEN;
            }
        } else if (scene->_20 == 0) {
            if ((HUD_RECORD(scene, 3)->frame >> 16) >= 10) {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
                scene->_1E = MINIGAME_HELP_PANEL_STATE_OPEN;
            }
        } else {
            if ((HUD_RECORD(scene, 3)->frame >> 16) <= 10) {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
                scene->_1E = MINIGAME_HELP_PANEL_STATE_OPEN;
            }
        }
        g_MatchHudState[0xC4] = 1;
    } else if (scene->_1E == MINIGAME_HELP_PANEL_STATE_OPEN) {
        if (scene->state == 0) {
            if (scene->state != g_Minigame.helpPage) {
                HUD_RECORD(scene, 7)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD(scene, 9)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD(scene, 8)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD(scene, 26)->playMode = UI_PLAY_BACKWARD;
                HUD_RECORD(scene, 37)->playMode = UI_PLAY_BACKWARD;
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    HUD_RECORD(scene, 28)->playMode = UI_PLAY_BACKWARD;
                }
                scene->_20 = 0;
                scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSING;
            }
        } else if (scene->state != g_Minigame.helpPage) {
            if (g_Minigame.helpPageDirLeft == 0) {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
                scene->_20 = 0;
            } else {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_BACKWARD;
                scene->_20 = 1;
            }
            scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSING;
        } else if (g_Minigame.pauseInd != 0
                   || (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.gameStatus == GAME_STATUS_PAUSED)) {
            if (pauseControl.minigameHelpState == MINIGAME_PAUSE_HELP_STAGE_CLOSING) {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
                scene->_20 = 0;
                scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSING;
            }
        }
    } else if (scene->_1E == MINIGAME_HELP_PANEL_STATE_CLOSING) {
        if (scene->state == 0) {
            if ((HUD_RECORD(scene, 7)->frame >> 16) == 0) {
                HUD_RECORD(scene, 7)->playMode = UI_PLAY_STOP;
                HUD_RECORD(scene, 9)->playMode = UI_PLAY_STOP;
                HUD_RECORD(scene, 8)->playMode = UI_PLAY_STOP;
                HUD_RECORD(scene, 26)->playMode = UI_PLAY_STOP;
                scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSED;
            }
        } else {
            if (scene->_20 == 0) {
                if ((HUD_RECORD(scene, 3)->frame >> 16) >= 0x14) {
                    HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
                    scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSED;
                }
            } else {
                if ((HUD_RECORD(scene, 3)->frame >> 16) == 0) {
                    HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
                    scene->_1E = MINIGAME_HELP_PANEL_STATE_CLOSED;
                }
            }
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        }
        if (g_Minigame.pauseInd != 0
            || (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.gameStatus == GAME_STATUS_PAUSED)) {
            if (pauseControl.minigameHelpState == MINIGAME_PAUSE_HELP_STAGE_CLOSING && scene->_1E == MINIGAME_HELP_PANEL_STATE_CLOSED) {
                goto remove;
            }
        }
        g_MatchHudState[0xC4] = 1;
    }
    if (scene->state == 0) {
        if (g_Minigame.toyField_settingsRow == 0) {
            HUD_RECORD(scene, 27)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 5; i++) {
                if (g_Minigame.toyField_inningOptions[0] != i) {
                    HUD_RECORD_AT(scene, 0x20, i)->elementIndex = US_JP(0xF1, 0xED);
                    HUD_RECORD_AT(scene, 0x20, i)->frame = 0;
                    HUD_RECORD_AT(scene, 0x20, i)->playMode = UI_PLAY_STOP;
                } else {
                    if ((HUD_RECORD_AT(scene, 0x20, i)->frame >> 16) > 10) {
                        HUD_RECORD_AT(scene, 0x20, i)->frame = 10 << 16;
                    }
                    HUD_RECORD_AT(scene, 0x20, i)->elementIndex = US_JP(0xF2, 0xEE);
                    HUD_RECORD_AT(scene, 0x20, i)->playMode = UI_PLAY_BACKWARD;
                }
            }
            HUD_RECORD(scene, 30)->playMode = UI_PLAY_STOP;
            HUD_RECORD(scene, 30)->frame = 0;
        } else {
            HUD_RECORD(scene, 27)->frame = 0;
            HUD_RECORD(scene, 27)->playMode = UI_PLAY_STOP;
            for (i = 0; i < 5; i++) {
                if ((HUD_RECORD_AT(scene, 0x20, i)->frame >> 16) >= 10) {
                    HUD_RECORD_AT(scene, 0x20, i)->elementIndex = US_JP(0xF1, 0xED);
                }
                if (g_Minigame.toyField_inningOptions[0] != i) {
                    HUD_RECORD_AT(scene, 0x20, i)->frame = 0;
                    HUD_RECORD_AT(scene, 0x20, i)->playMode = UI_PLAY_STOP;
                } else {
                    HUD_RECORD_AT(scene, 0x20, i)->playMode = UI_PLAY_FORWARD;
                }
            }
            HUD_RECORD(scene, 30)->playMode = UI_PLAY_FORWARD;
        }
    }
    return;
remove: // shared exit; writing it out at each goto changes the code
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    if (g_GameLogic.gameStatus == GAME_STATUS_0x29) {
        menuNumber.removeNow = 1;
    }
}

// .text:0x00125850 size:0x70 mapped:0x807648E4
void minigameHudEventBannerInit(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    addGraphicsElementToScene(node, minigameHudEventBannerRecords);
    g_Minigame.hudEventBannerActiveInd = 0;
    ((MinigameHudScene*)node)->_18 = 0;
    ((MinigameHudScene*)node)->_1A = 0;
    ((MinigameHudScene*)node)->state = MINIGAME_HUD_EVENT_NONE;
    currentDrawingItem->func = minigameHudEventBannerUpdate;
}

// .text:0x00125604 size:0x24C mapped:0x80764698
void minigameHudEventBannerUpdate(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;

    if (g_Minigame.minigameInactiveInd == 0) {
        SATURATING_INCREMENT_U16(scene->_18);
        if (scene->state == MINIGAME_HUD_EVENT_NONE) {
            if (g_Minigame.hudEventType != MINIGAME_HUD_EVENT_NONE) {
                g_Minigame.hudEventDelayFrames--;
                if (g_Minigame.hudEventDelayFrames <= 0) {
                    HUD_RECORD(scene, 0)->elementIndex = minigameHudEventBannerElements[g_Minigame.hudEventType];
                    HUD_RECORD(scene, 0)->flags |= UI_FLAG_VISIBLE;
                    HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD(scene, 0)->frame = 0;
                    if (g_Minigame.hudEventType == MINIGAME_HUD_EVENT_NEW_ROUND) {
                        overrideUIPartTexture(scene, 0, 1, US_JP(0x13C, 0x13E), g_Scores.Inning - 1);
                        callSfx(0x2F8);
                    }
                    scene->state = g_Minigame.hudEventType;
                    scene->_18 = 0;
                    g_Minigame.hudEventBannerActiveInd = 1;
                    g_Minigame.hudEventType = MINIGAME_HUD_EVENT_NONE;
                }
            }
        } else {
            if (hudRecordFinished(HUD_RECORD(scene, 0))) {
                if (scene->state == MINIGAME_HUD_EVENT_NEW_ROUND) {
                    clearUITextureOverrides((DrawingSceneStruct*)scene, 0);
                }
                HUD_RECORD(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
                g_Minigame.hudEventBannerActiveInd = 0;
                g_Minigame.hudEventType = MINIGAME_HUD_EVENT_NONE;
                scene->state = MINIGAME_HUD_EVENT_NONE;
            }
            if (scene->state == MINIGAME_HUD_EVENT_START) {
                if (scene->_18 == 0x46) {
                    sndFXStartEx(0x1BD, menuFxVolumes[6], 0x3F, 0);
                }
            } else if (scene->state == MINIGAME_HUD_EVENT_GOAL_REACHED) {
                if (scene->_18 == 1 && audioFileDescriptors.enableMusic == 1) {
                    callSfx(0x2EE);
                }
            }
        }
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x001254F8 size:0x10C mapped:0x8076458C
void minigameHudStartMovie(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;

    if (g_GameLogic.gameStatus != GAME_STATUS_GAME_START_MOVIE) {
        g_Minigame.startMovieHudInd = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_START_MOVIE_STATE_SETUP:
        g_Minigame.startMovieHudInd = 1;
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudStartMovieRecords);
        HUD_RECORD(scene, 0)->elementIndex = minigameHudStartMovieElements[g_Minigame.GameMode_MiniGame];
        if (g_Minigame.grandPrixInd != 0 && g_Minigame.grandPrixRound >= GRAND_PRIX_ROUND_COUNT) {
            HUD_RECORD(scene, 1)->flags |= UI_FLAG_VISIBLE;
        }
        scene->state = MINIGAME_START_MOVIE_STATE_SHOWN;
        break;
    case MINIGAME_START_MOVIE_STATE_SHOWN:
        break;
    }
}

// .text:0x00125480 size:0x78 mapped:0x80764514
u32 minigameHudAnyRecordPlaying(MinigameHudScene* scene) {
    UIRecord* rec;
    u32 i;

    for (i = 0; i < scene->handleCount; i++) {
        rec = HUD_RECORD(scene, i);

        if (rec->playMode == UI_PLAY_FORWARD) {
            if (!hudRecordFinished(rec)) {
                return 1;
            }
        } else if (rec->playMode == UI_PLAY_BACKWARD) {
            if ((rec->frame >> 16) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x00125424 size:0x5C mapped:0x807644B8
u32 minigameHudSeekRecordFrame(MinigameHudScene* scene, int handle, u32 targetFrame) {
    UIRecord* rec = HUD_RECORD(scene, handle);

    if ((rec->frame >> 16) < targetFrame) {
        rec->playMode = UI_PLAY_FORWARD;
        return 0;
    }
    if ((rec->frame >> 16) > targetFrame) {
        rec->playMode = UI_PLAY_BACKWARD;
        return 0;
    }
    rec->playMode = UI_PLAY_STOP;
    return 1;
}

// .text:0x0012536C size:0xB8 mapped:0x80764400
u32 minigameHudShouldRemove(void) {
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_MatchHudState[0xB7] != 0) {
        return TRUE;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_POSTGAME) {
        return TRUE;
    }
    if (g_Minigame.pauseInd != 0) {
        if (pauseControl.state == MINIGAME_PAUSE_STATE_EXIT || pauseControl.state == MINIGAME_PAUSE_STATE_QUIT) {
            return TRUE;
        }
        if (pauseControl.state == MINIGAME_PAUSE_STATE_RETRY) {
            return TRUE;
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME && g_GameLogic.framesInGameStatus == 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x00124CE0 size:0x68C mapped:0x80763D74
void minigameHudTargetPoints(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 target;
    s16 maxTarget;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_TARGET_POINTS_STATE_SETUP:
        if (g_Minigame.multiPlayerInd != 0) {
            removeCurrentDrawingItem();
            return;
        } else if (g_Minigame.multiPlayerInd == 0 && g_Minigame.grandPrixInd == 0
                   && g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
            scene->_1E = 1;
        } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY
                   || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
            scene->_1E = 0;
        } else {
            removeCurrentDrawingItem();
            return;
        }
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudTargetPointsRecords);
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
            HUD_RECORD(scene, 0)->frame = 0;
            HUD_RECORD(scene, 2)->frame = 0;
            break;
        case MINI_GAME_ID_WALLBALL:
            HUD_RECORD(scene, 0)->frame = 1 << 16;
            HUD_RECORD(scene, 2)->frame = 1 << 16;
            break;
        case MINI_GAME_ID_BARREL_BATTER:
            HUD_RECORD(scene, 0)->frame = 2 << 16;
            HUD_RECORD(scene, 2)->frame = 2 << 16;
            break;
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
            HUD_RECORD(scene, 0)->frame = 4 << 16;
            HUD_RECORD(scene, 2)->frame = 4 << 16;
            break;
        case MINI_GAME_ID_PIRANHA_PANIC:
            HUD_RECORD(scene, 0)->frame = 3 << 16;
            HUD_RECORD(scene, 2)->frame = 3 << 16;
            break;
        case MINI_GAME_ID_STAR_DASH:
            HUD_RECORD(scene, 0)->frame = 5 << 16;
            HUD_RECORD(scene, 2)->frame = 5 << 16;
            break;
        }
        HUD_RECORD(scene, 3)->frame = scene->_1E << 16;
        HUD_RECORD(scene, 4)->elementIndex = US_JP(0x142, 0x144) + (scene->_1E != 0 ? -1 : 0);
        HUD_RECORD(scene, 5)->frame = 0x3D << 16;
        HUD_RECORD(scene, 6)->frame = 0x3D << 16;
        HUD_RECORD(scene, 7)->frame = 0x3D << 16;
        HUD_RECORD(scene, 8)->frame = 0x3D << 16;
        scene->state = MINIGAME_TARGET_POINTS_STATE_UPDATE;
        break;
    case MINIGAME_TARGET_POINTS_STATE_UPDATE:
        if (scene->_1E != 0) {
            target = g_MinigameRecords.scores[g_Minigame.GameMode_MiniGame][0].score;
        } else {
            target = g_Minigame.pointsReqToWin_challenge;
        }
        maxTarget = minigameScoreCaps[g_Minigame.GameMode_MiniGame];
        if (target > maxTarget) {
            target = maxTarget;
        }
        overrideUIPartTexture(scene, 5, 1, US_JP(0x145, 0x147), target % 10000 / 1000);
        overrideUIPartTexture(scene, 6, 1, US_JP(0x145, 0x147), target % 1000 / 100);
        overrideUIPartTexture(scene, 7, 1, US_JP(0x145, 0x147), target % 100 / 10);
        overrideUIPartTexture(scene, 8, 1, US_JP(0x145, 0x147), target % 10);
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
            if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            } else {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            }
            break;
        case MINI_GAME_ID_WALLBALL:
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            break;
        case MINI_GAME_ID_BARREL_BATTER:
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            break;
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
            if (g_Minigame.ccs.chompState != CCS_CHOMP_STATE_CHASE) {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            } else {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            }
            break;
        case MINI_GAME_ID_PIRANHA_PANIC:
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            break;
        case MINI_GAME_ID_STAR_DASH:
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            break;
        }
        break;
    }
}

// .text:0x00124738 size:0x5A8 mapped:0x807637CC
void minigameHudPitchesRemaining(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    int n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_PITCHES_REMAINING_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudPitchesRemainingRecords);
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
            overrideUIPartTexture(scene, 1, 4, US_JP(0x14D, 0x14F), 1);
        }
        scene->state = MINIGAME_PITCHES_REMAINING_STATE_UPDATE;
        break;
    case MINIGAME_PITCHES_REMAINING_STATE_UPDATE:
        if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT && g_GameLogic.framesInGameStatus == 0) {
            if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
                scene->scratch[0] = g_Minigame.bODRoundStartingNumPitches - g_Minigame.miniGameTurnCounter;
                scene->scratch[1] = g_Minigame.miniGameTurnCounter;
            } else {
                scene->scratch[0] = g_Minigame.bB_pitchesRemainingInTurn;
            }
        }
        n = ((s8*)scene->scratch)[0];
        if (n > 99) {
            n = 99;
        }
        if (n > 1) {
            HUD_RECORD(scene, 1)->frame = 0;
            if (n >= 10) {
                overrideUIPartTexture(scene, 1, 1, US_JP(0x14E, 0x150), n % 100 / 10);
            } else {
                overrideUIPartTexture(scene, 1, 1, US_JP(0x14E, 0x150), 10);
            }
            overrideUIPartTexture(scene, 1, 2, US_JP(0x14E, 0x150), n % 10);
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
            HUD_RECORD(scene, 2)->frame = 0;
        } else {
            HUD_RECORD(scene, 1)->frame = 1 << 16;
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        }
        if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
            if (g_Minigame.multiPlayerInd == 0 && g_Minigame.grandPrixInd == 0
                && g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
                if (g_Minigame.bODRoundStartingNumPitches <= scene->scratch[1] && scene->scratch[1] < 0x13) {
                    HUD_RECORD(scene, 1)->frame = 1 << 16;
                    HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
                    HUD_RECORD(scene, 2)->frame = 0;
                    HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
                } else {
                    HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
                    HUD_RECORD(scene, 3)->frame = 0;
                }
            }
            if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
                if ((s8)scene->scratch[0] <= 1 && g_Pitcher.pitcherActionState >= PITCHER_ACTION_STATE_NO_CONTACT) {
                    HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                } else {
                    minigameHudSeekRecordFrame(scene, 0, 14);
                }
            } else {
                if ((HUD_RECORD(scene, 0)->frame >> 16) != 0) {
                    UIRecord* rec = HUD_RECORD(scene, 0);
                    u32 reached;

                    if ((rec->frame >> 16) < 0x18) {
                        rec->playMode = UI_PLAY_FORWARD;
                        reached = FALSE;
                    } else if ((rec->frame >> 16) > 0x18) {
                        rec->playMode = UI_PLAY_BACKWARD;
                        reached = FALSE;
                    } else {
                        rec->playMode = UI_PLAY_STOP;
                        reached = TRUE;
                    }
                    if (reached) {
                        HUD_RECORD(scene, 0)->frame = 0;
                    }
                }
            }
        } else {
            if (g_Minigame.bB_pitchesRemainingInTurn == 0 && g_GameLogic.gameStatus != GAME_STATUS_DEFAULT
                && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            } else {
                minigameHudSeekRecordFrame(scene, 0, 14);
            }
        }
        break;
    }
}

// .text:0x001243A4 size:0x394 mapped:0x80763438
void minigameHudRoundCounter(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 inning;
    u32 limit;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_ROUND_COUNTER_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudRoundCounterRecords);
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
            HUD_RECORD(scene, 0)->frame = 0;
            break;
        case MINI_GAME_ID_WALLBALL:
            HUD_RECORD(scene, 0)->frame = 1 << 16;
            break;
        case MINI_GAME_ID_BARREL_BATTER:
            HUD_RECORD(scene, 0)->frame = 2 << 16;
            break;
        }
        scene->state = MINIGAME_ROUND_COUNTER_STATE_UPDATE;
        break;
    case MINIGAME_ROUND_COUNTER_STATE_UPDATE:
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
            inning = g_Scores.Inning;
            limit = g_Scores.inningLimit;
            break;
        case MINI_GAME_ID_WALLBALL:
            inning = g_Scores.Inning;
            limit = g_Scores.inningLimit;
            break;
        case MINI_GAME_ID_BARREL_BATTER:
            inning = g_Scores.Inning;
            limit = g_Scores.inningLimit;
            break;
        }
        if (limit > 9) {
            limit = 9;
        }
        if (inning > limit) {
            inning = limit;
        }
        overrideUIPartTexture(scene, 2, 1, US_JP(0x140, 0x142), inning);
        overrideUIPartTexture(scene, 2, 4, US_JP(0x140, 0x142), limit);
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
            if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            } else {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            }
            break;
        case MINI_GAME_ID_WALLBALL:
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            break;
        case MINI_GAME_ID_BARREL_BATTER:
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            break;
        }
        if (g_System.animationsFrozen != 0) {
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
        } else {
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        }
        break;
    }
}

// .text:0x00123EBC size:0x4E8 mapped:0x80762F50
void minigameHudTimer(void) {
    MinigameHudScene* scene;
    u32 n;
    u32 j;

    scene = (MinigameHudScene*)currentDrawingItem;
    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_TIMER_STATE_SETUP:
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
            addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudCcsTimerRecords);
            break;
        case MINI_GAME_ID_PIRANHA_PANIC:
            addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudPiranhaTimerRecords);
            break;
        case MINI_GAME_ID_STAR_DASH:
            addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudStarTimerRecords);
            break;
        }
        scene->state = MINIGAME_TIMER_STATE_RUN;
        break;
    case MINIGAME_TIMER_STATE_RUN:
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
            minigameHudSeekRecordFrame(scene, 0, 12);
            if (g_Minigame.ccs.chompState == CCS_CHOMP_STATE_CHASE) {
                scene->state = MINIGAME_TIMER_STATE_CHASE;
            }
            break;
        case MINI_GAME_ID_PIRANHA_PANIC:
            minigameHudSeekRecordFrame(scene, 0, 10);
            break;
        case MINI_GAME_ID_STAR_DASH:
            minigameHudSeekRecordFrame(scene, 0, 10);
            break;
        }
        break;
    case MINIGAME_TIMER_STATE_CHASE:
    case 4:
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        if (g_Minigame.ccs.chompState != CCS_CHOMP_STATE_CHASE) {
            if (hudRecordFinished(HUD_RECORD(scene, 0)) != FALSE) {
                HUD_RECORD(scene, 0)->frame = 0;
                scene->state = MINIGAME_TIMER_STATE_RUN;
            }
        }
        break;
    }
    n = g_Minigame.minigameFramesRemaining * 100 / 60;
    if (n > 9999) {
        n = 9999;
    }
    j = 0;
    do {
        overrideUIPartTexture(scene, 1, j * 4 + 1, US_JP(0x138, 0x13A), n % 10000 / 1000);
        overrideUIPartTexture(scene, 1, j * 4 + 2, US_JP(0x138, 0x13A), n % 1000 / 100);
        overrideUIPartTexture(scene, 1, j * 4 + 3, US_JP(0x138, 0x13A), n % 100 / 10);
        overrideUIPartTexture(scene, 1, j * 4 + 4, US_JP(0x138, 0x13A), n % 10);
        j++;
    } while (j < 2);
    if (n < 1000) {
        if (g_System.animationsFrozen != 0) {
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
        } else {
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
        }
    } else {
        HUD_RECORD(scene, 1)->frame = 0;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
    }
}

// .text:0x00123990 size:0x52C mapped:0x80762A24
void minigameHudPlayerMarkers(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 i;
    s16 x;
    s16 y;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_PLAYER_MARKERS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudPlayerMarkersRecords);
        i = 0;
        do {
            switch (g_Minigame.GameMode_MiniGame) {
            case MINI_GAME_ID_WALLBALL:
                HUD_RECORD(scene, i)->elementIndex = US_JP(0xB3, 0xB1);
                break;
            case MINI_GAME_ID_CHAINCHOMP_SPRINT:
                HUD_RECORD(scene, i)->elementIndex = US_JP(0xB5, 0xB3);
                break;
            case MINI_GAME_ID_PIRANHA_PANIC:
                HUD_RECORD(scene, i)->elementIndex = US_JP(0xB4, 0xB2);
                break;
            case MINI_GAME_ID_STAR_DASH:
                HUD_RECORD(scene, i)->elementIndex = US_JP(0xB6, 0xB4);
                break;
            }
            i++;
        } while (i < MINIGAME_PLAYER_COUNT);
        i = 0;
        do {
            if (g_Minigame.playerSlots.characterIndex[i] < 0) {
                HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
            } else if (g_Minigame.playerSlots.aiControlledInd[i] != 0) {
                overrideUIPartTexture(scene, i, 1, 6, g_Minigame.playerSlots.characterIndex[i] + 4);
            } else {
                overrideUIPartTexture(scene, i, 1, 6, g_Minigame.playerSlots.characterIndex[i]);
            }
            i++;
        } while (i < MINIGAME_PLAYER_COUNT);
        scene->state = MINIGAME_PLAYER_MARKERS_STATE_UPDATE;
        break;
    case MINIGAME_PLAYER_MARKERS_STATE_UPDATE:
        i = 0;
        do {
            if (g_Minigame.playerSlots.characterIndex[i] >= 0) {
                switch (g_Minigame.GameMode_MiniGame) {
                case MINI_GAME_ID_WALLBALL:
                    worldToScreen(g_Pitcher.pitcher.x, 0.0f, g_Pitcher.pitcher.z, &x, &y);
                    if (i == (s8)g_Minigame.minigamePlayerSelectedOrder && g_Pitcher.pitcherActionState == PITCHER_ACTION_STATE_PRE_PITCH) {
                        HUD_RECORD(scene, i)->flags |= UI_FLAG_VISIBLE;
                    } else {
                        HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                    break;
                case MINI_GAME_ID_CHAINCHOMP_SPRINT:
                    worldToScreen(g_Runners[i].position.x, g_Runners[i].position.y, g_Runners[i].position.z, &x, &y);
                    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING) {
                        HUD_RECORD(scene, i)->flags |= UI_FLAG_VISIBLE;
                    } else {
                        HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                    break;
                case MINI_GAME_ID_PIRANHA_PANIC:
                case MINI_GAME_ID_STAR_DASH:
                    worldToScreen(g_Fielders[(s8)g_Minigame.minigameFielderIndex[i]].pos.x,
                                g_Fielders[(s8)g_Minigame.minigameFielderIndex[i]].pos.y,
                                g_Fielders[(s8)g_Minigame.minigameFielderIndex[i]].pos.z, &x, &y);
                    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING) {
                        HUD_RECORD(scene, i)->flags |= UI_FLAG_VISIBLE;
                    } else {
                        HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                    break;
                default:
                    x = 0x28A;
                    y = 0x1EA;
                    HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
                    break;
                }
                HUD_RECORD(scene, i)->pos.x = x;
                HUD_RECORD(scene, i)->pos.y = y;
            }
            i++;
        } while (i < MINIGAME_PLAYER_COUNT);
        break;
    }
}

// .text:0x001235B8 size:0x3D8 mapped:0x8076264C
void minigameHudBodStreak(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 n;
    u32 digit;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BOD_STREAK_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBodStreakRecords);
        scene->state = MINIGAME_BOD_STREAK_STATE_UPDATE;
        break;
    case MINIGAME_BOD_STREAK_STATE_UPDATE:
        if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT
            && g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] >= 2) {
            HUD_RECORD(scene, 0)->frame = (g_Batter.batterHand != 0) << 16;
            n = g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0];
            if (n > 99) {
                n = 99;
            }
            if (n < 10) {
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
                digit = n % 10;
                overrideUIPartTexture(scene, 1, 4, US_JP(0x104, 0x103), digit);
                overrideUIPartTexture(scene, 1, 5, US_JP(0x104, 0x103), digit);
                overrideUIPartTexture(scene, 1, 6, US_JP(0x104, 0x103), digit);
                HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
                HUD_RECORD(scene, 2)->frame = 0;
            } else {
                HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
                digit = n % 10;
                overrideUIPartTexture(scene, 2, 4, US_JP(0x104, 0x103), digit);
                overrideUIPartTexture(scene, 2, 5, US_JP(0x104, 0x103), digit);
                overrideUIPartTexture(scene, 2, 6, US_JP(0x104, 0x103), digit);
                digit = n % 100 / 10;
                overrideUIPartTexture(scene, 2, 7, US_JP(0x104, 0x103), digit);
                overrideUIPartTexture(scene, 2, 8, US_JP(0x104, 0x103), digit);
                overrideUIPartTexture(scene, 2, 9, US_JP(0x104, 0x103), digit);
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
                HUD_RECORD(scene, 1)->frame = 0;
            }
        } else {
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_BACKWARD;
        }
        break;
    }
}

// .text:0x001231D4 size:0x3E4 mapped:0x80762268
void minigameHudBodKingBombBonus(void) {
    DrawingSceneStruct* node = currentDrawingItem;
    MinigameHudScene* parent = (MinigameHudScene*)node->currentDrawingItem;
    MinigameHudScene* scene = (MinigameHudScene*)node;
    u32 total;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BOD_KING_BOMB_BONUS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBodKingBombBonusRecords);
        scene->state = MINIGAME_BOD_KING_BOMB_BONUS_STATE_WAIT;
        break;
    case MINIGAME_BOD_KING_BOMB_BONUS_STATE_WAIT:
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        if (parent->_1A == 1) {
            if (g_Minigame.bOD_KingBombInd != 0) {
                if (g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0] >= 2) {
                    HUD_RECORD(scene, 0)->elementIndex = US_JP(0x164, 0x166);
                    HUD_RECORD(scene, 1)->anchorSub = 0;
                } else {
                    HUD_RECORD(scene, 0)->elementIndex = US_JP(0x163, 0x165);
                    HUD_RECORD(scene, 1)->anchorSub = 0;
                }
                total = bOD_scoreConsts[BOD_SCORE_KING_BOMB_BONUS];
                if (total > 9999) {
                    total = 9999;
                }
                if (total >= 1000) {
                    overrideUIPartTexture(scene, 1, 4, US_JP(0x167, 0x169), total % 10000 / 1000);
                } else if (total >= 100) {
                    overrideUIPartTexture(scene, 1, 4, US_JP(0x167, 0x169), 11);
                } else {
                    overrideUIPartTexture(scene, 1, 4, US_JP(0x167, 0x169), 10);
                }
                if (total >= 100) {
                    overrideUIPartTexture(scene, 1, 3, US_JP(0x167, 0x169), total % 1000 / 100);
                } else if (total >= 10) {
                    overrideUIPartTexture(scene, 1, 3, US_JP(0x167, 0x169), 11);
                } else {
                    overrideUIPartTexture(scene, 1, 3, US_JP(0x167, 0x169), 10);
                }
                if (total >= 10) {
                    overrideUIPartTexture(scene, 1, 2, US_JP(0x167, 0x169), total % 100 / 10);
                } else {
                    overrideUIPartTexture(scene, 1, 2, US_JP(0x167, 0x169), 11);
                }
                overrideUIPartTexture(scene, 1, 1, US_JP(0x167, 0x169), total % 10);
                scene->state = MINIGAME_BOD_KING_BOMB_BONUS_STATE_SHOWN;
            }
        }
        break;
    case MINIGAME_BOD_KING_BOMB_BONUS_STATE_SHOWN:
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        if (parent->_1A != 1) {
            scene->state = MINIGAME_BOD_KING_BOMB_BONUS_STATE_WAIT;
        }
        break;
    }
}

// .text:0x00122D24 size:0x4B0 mapped:0x80761DB8
void minigameHudBodStreakBonus(void) {
    DrawingSceneStruct* node = currentDrawingItem;
    MinigameHudScene* parent = (MinigameHudScene*)node->currentDrawingItem;
    MinigameHudScene* scene = (MinigameHudScene*)node;
    u32 streak;
    u32 total;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BOD_STREAK_BONUS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBodStreakBonusRecords);
        scene->state = MINIGAME_BOD_STREAK_BONUS_STATE_WAIT;
        break;
    case MINIGAME_BOD_STREAK_BONUS_STATE_WAIT:
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        if (parent->_1A == 1) {
            streak = g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0];
            if (streak < 2) {
                break;
            }
            if (g_Minigame.bOD_KingBombInd != 0) {
                HUD_RECORD(scene, 0)->elementIndex = US_JP(0x164, 0x166);
                HUD_RECORD(scene, 1)->anchorSub = 1;
            } else {
                HUD_RECORD(scene, 0)->elementIndex = US_JP(0x163, 0x165);
                HUD_RECORD(scene, 1)->anchorSub = 0;
            }
            streak = g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0];
            if (streak > 99) {
                streak = 99;
            }
            if (streak >= 10) {
                overrideUIPartTexture(scene, 1, 6, US_JP(0x166, 0x168), streak % 100 / 10);
            } else {
                overrideUIPartTexture(scene, 1, 6, US_JP(0x166, 0x168), 10);
            }
            overrideUIPartTexture(scene, 1, 5, US_JP(0x166, 0x168), streak % 10);
            total = bOD_scoreConsts[BOD_SCORE_STREAK_BONUS] * g_Minigame.bODCharacterHRStreakTracker[g_Minigame.rosterID][0];
            if (total > 9999) {
                total = 9999;
            }
            if (total >= 1000) {
                overrideUIPartTexture(scene, 1, 4, US_JP(0x167, 0x169), total % 10000 / 1000);
            } else if (total >= 100) {
                overrideUIPartTexture(scene, 1, 4, US_JP(0x167, 0x169), 11);
            } else {
                overrideUIPartTexture(scene, 1, 4, US_JP(0x167, 0x169), 10);
            }
            if (total >= 100) {
                overrideUIPartTexture(scene, 1, 3, US_JP(0x167, 0x169), total % 1000 / 100);
            } else if (total >= 10) {
                overrideUIPartTexture(scene, 1, 3, US_JP(0x167, 0x169), 11);
            } else {
                overrideUIPartTexture(scene, 1, 3, US_JP(0x167, 0x169), 10);
            }
            if (total >= 10) {
                overrideUIPartTexture(scene, 1, 2, US_JP(0x167, 0x169), total % 100 / 10);
            } else {
                overrideUIPartTexture(scene, 1, 2, US_JP(0x167, 0x169), 11);
            }
            overrideUIPartTexture(scene, 1, 1, US_JP(0x167, 0x169), total % 10);
            scene->state = MINIGAME_BOD_STREAK_BONUS_STATE_SHOWN;
        }
        break;
    case MINIGAME_BOD_STREAK_BONUS_STATE_SHOWN:
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        if (parent->_1A != 1) {
            scene->state = MINIGAME_BOD_STREAK_BONUS_STATE_WAIT;
        }
        break;
    }
}

// .text:0x001226D4 size:0x650 mapped:0x80761768
void minigameHudBodHomeRunPoints(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    MiniGameStruct* mg = &g_Minigame;
    u32 n;
    u32 digit;
    u32 k;
    int diff;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BOD_HOME_RUN_STATE_SETUP:
        insertSceneTask(minigameHudBodStreakBonus, ((DrawingSceneStruct*)scene)->priority);
        insertSceneTask(minigameHudBodKingBombBonus, ((DrawingSceneStruct*)scene)->priority);
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBodHomeRunPointsRecords);
        scene->state = MINIGAME_BOD_HOME_RUN_STATE_IDLE;
        break;
    case MINIGAME_BOD_HOME_RUN_STATE_IDLE:
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 0)->frame = 0;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 1)->frame = 0;
        HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 2)->frame = 0;
        HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 3)->frame = 0;
        HUD_RECORD(scene, 4)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 4)->frame = 0;
        if (mg->bOD_hrHudEvent != 0) {
            mg->bOD_hrHudEvent = 0;
            scene->_18 = 0;
            scene->_1A = 0;
            scene->state = MINIGAME_BOD_HOME_RUN_STATE_START;
        }
        break;
    case MINIGAME_BOD_HOME_RUN_STATE_START:
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 1)->frame = 0;
        HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 2)->frame = 0;
        HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 3)->frame = 0;
        HUD_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 4)->frame = 0;
        scene->state = MINIGAME_BOD_HOME_RUN_STATE_TALLY;
        break;
    case MINIGAME_BOD_HOME_RUN_STATE_TALLY:
        if (minigameHudSeekRecordFrame(scene, 0, 0x10)) {
            SATURATING_INCREMENT_U16(scene->_18);
            if (scene->_18 >= minigameHudBodHomeRunPointsDelays[scene->_1A]) {
                scene->_18 = 0;
                scene->_1A++;
            }
            if (scene->_1A == 2) {
                scene->state = MINIGAME_BOD_HOME_RUN_STATE_ROWS_WAIT;
            }
        }
        break;
    case MINIGAME_BOD_HOME_RUN_STATE_ROWS_WAIT:
        if (hudRecordFinished(HUD_RECORD(scene, 4)) != FALSE && hudRecordFinished(HUD_RECORD(scene, 3))
            && hudRecordFinished(HUD_RECORD(scene, 2)) && hudRecordFinished(HUD_RECORD(scene, 1))) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            scene->state = MINIGAME_BOD_HOME_RUN_STATE_BANNER_WAIT;
        }
        break;
    case MINIGAME_BOD_HOME_RUN_STATE_BANNER_WAIT:
        if (hudRecordFinished(HUD_RECORD(scene, 0))) {
            scene->state = MINIGAME_BOD_HOME_RUN_STATE_IDLE;
        }
        break;
    }
    if (scene->_1A != 0) {
        diff = g_Minigame.miniGameLatestPoints[g_Minigame.rosterID] - scene->_1E;
        if (diff != 0) {
            if (diff / 4 != 0) {
                scene->_1E += diff / 4;
            } else {
                scene->_1E += diff / __abs(diff);
            }
        }
    } else {
        scene->_1E = g_Ball.Hit_HorizontalPower;
    }
    n = scene->_1E;
    if (n > 999) {
        n = 999;
    }
    if (n >= 100) {
        HUD_RECORD(scene, 0)->elementIndex = US_JP(0x107, 0x106);
    } else if (n >= 10) {
        HUD_RECORD(scene, 0)->elementIndex = US_JP(0x109, 0x108);
    } else {
        HUD_RECORD(scene, 0)->elementIndex = US_JP(0x10A, 0x109);
    }
    digit = n % 1000 / 100;
    k = 1;
    do {
        overrideUIPartTexture(scene, 4, k, US_JP(0x11B, 0x11D), digit);
        k++;
    } while (k <= 3);
    digit = n % 100 / 10;
    k = 1;
    do {
        overrideUIPartTexture(scene, 3, k, US_JP(0x11B, 0x11D), digit);
        k++;
    } while (k <= 3);
    digit = n % 10;
    k = 1;
    do {
        overrideUIPartTexture(scene, 2, k, US_JP(0x11B, 0x11D), digit);
        k++;
    } while (k <= 3);
}

// .text:0x00122334 size:0x3A0 mapped:0x807613C8
void minigameHudBodDistance(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    MiniGameStruct* mg = &g_Minigame;
    int diff;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BOD_DISTANCE_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBodDistanceRecords);
        scene->state = MINIGAME_BOD_DISTANCE_STATE_UPDATE;
        break;
    case MINIGAME_BOD_DISTANCE_STATE_UPDATE:
        if (mg->bOD_hrHudEvent != 0) {
            scene->_1E = 1;
        }
        if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
            if (scene->_1E != 0) {
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            } else {
                minigameHudSeekRecordFrame(scene, 0, 10);
            }
            if (g_Ball.deadBallReason != 0 && g_Ball.bODQualifyingHitInd != 0) {
                diff = g_Ball.Hit_HorizontalPower - scene->_20;
                if (diff != 0) {
                    if (diff / 4 != 0) {
                        scene->_20 += diff / 4;
                    } else {
                        scene->_20 += diff / __abs(diff);
                    }
                }
            } else if (g_Ball.AtBat_ContactResult != 1 && g_Ball.hitWallInd == 0) {
                scene->_20 = g_Ball.ballDistanceFromHome;
            }
            n = scene->_20;
            if (n > 999) {
                n = 999;
            }
            if (n >= 100) {
                overrideUIPartTexture(scene, 0, 3, US_JP(0x169, 0x16B), n % 1000 / 100);
            } else {
                overrideUIPartTexture(scene, 0, 3, US_JP(0x169, 0x16B), 10);
            }
            if (n >= 10) {
                overrideUIPartTexture(scene, 0, 2, US_JP(0x169, 0x16B), n % 100 / 10);
            } else {
                overrideUIPartTexture(scene, 0, 2, US_JP(0x169, 0x16B), 10);
            }
            overrideUIPartTexture(scene, 0, 1, US_JP(0x169, 0x16B), n % 10);
        } else {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
            HUD_RECORD(scene, 0)->frame = 0;
            scene->_1E = 0;
            scene->_20 = 0;
        }
        break;
    }
}

// .text:0x00121908 size:0xA2C mapped:0x8076099C
void minigameHudBodPitchRoulette(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u16* timer = &((MinigameHudScene*)currentDrawingItem)->_18;
    MiniGameStruct* mg = &g_Minigame;
    u32 i;
    u32 n;
    u8 playMode;
    u32 tier;

    if (minigameHudShouldRemove()) {
        if (scene->state != MINIGAME_BOD_PITCH_ROULETTE_STATE_SETUP) {
            if (scene->sndHandle != SND_ID_ERROR) {
                sndFXKeyOff(scene->sndHandle);
                sndFXCtrl(scene->sndHandle, 7, 0);
                scene->sndHandle = SND_ID_ERROR;
            }
        }
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (scene->sndHandle != SND_ID_ERROR) {
        sndFXCtrl(scene->sndHandle, 7, g_Minigame.pauseInd != 0 ? 0 : minigameSoundVolumes[0x1C]);
    }
    switch (scene->state) {
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBodPitchRouletteRecords);
        HUD_RECORD(scene, 8)->flags &= ~UI_FLAG_VISIBLE;
        scene->_1E = RandomInt_Sim(6);
        scene->sndHandle = SND_ID_ERROR;
        scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PRE_PITCH;
        // fallthrough
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PRE_PITCH:
        mg->bOD_pitchTypeReadyInd = 0;
        if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT && g_Pitcher.pitcherActionState == PITCHER_ACTION_STATE_PRE_PITCH) {
            scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_CHOOSE;
        }
        break;
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_CHOOSE:
        if (g_Batter.batterHand != 0) {
            HUD_RECORD(scene, 0)->elementIndex = US_JP(0x156, 0x158);
            HUD_RECORD(scene, 1)->elementIndex = US_JP(0x153, 0x155);
            HUD_RECORD(scene, 6)->elementIndex = US_JP(0x151, 0x153);
            HUD_RECORD(scene, 7)->frame = 0;
        } else {
            HUD_RECORD(scene, 0)->elementIndex = US_JP(0x157, 0x159);
            HUD_RECORD(scene, 1)->elementIndex = US_JP(0x154, 0x156);
            HUD_RECORD(scene, 6)->elementIndex = US_JP(0x152, 0x154);
            HUD_RECORD(scene, 7)->frame = 1 << 16;
        }
        if (g_Minigame.multiPlayerInd == 0 && g_Minigame.grandPrixInd == 0) {
            if (g_Minigame.multiPlayerInd == 0 && g_Minigame.grandPrixInd == 0
                && g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
                tier = g_Minigame.miniGameTurnCounter / 5;
                if (tier >= 4) {
                    tier = 3;
                }
            } else {
                tier = g_Minigame.soloMinigameDifficulty;
            }
            if (g_Minigame.miniGameTurnCounter % 10 == g_Minigame.bOD_kingBombTurn) {
                scene->_20 = BARREL_BATTER_PITCH_NUM_KING;
            } else {
                scene->_20 = RandomIndexFromWeights(&bOD_bB_pitchRouletteWeights[tier * 6], 6);
            }
            scene->_22 = 1;
        } else if (g_Minigame.grandPrixInd != 0 && g_Minigame.humanPlayerCount == 1
                   && g_Minigame.playerSlots.aiControlledInd[g_Minigame.rosterID] == 0) {
            if (g_Minigame.miniGameTurnCounter % 10 == g_Minigame.bOD_kingBombTurn && g_Scores.Inning == g_Minigame.bOD_kingBombInning) {
                scene->_20 = BARREL_BATTER_PITCH_NUM_KING;
            } else {
                scene->_20 = RandomIndexFromWeights(bOD_bB_pitchRouletteWeightsDefault, 6);
            }
            scene->_22 = 1;
        } else {
            scene->_20 = RandomInt_Sim(6);
            scene->_22 = 1;
        }
        scene->_18 = 0;
        scene->_1A = 0;
        scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_SPIN_START;
        // fallthrough
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_SPIN_START:
        playMode = g_Minigame.pauseInd == 0;
        HUD_RECORD(scene, 1)->playMode = playMode;
        HUD_RECORD(scene, 6)->playMode = playMode;
        if (hudRecordFinished(HUD_RECORD(scene, 6)) != FALSE) {
            if (hudRecordFinished(HUD_RECORD(scene, 1))) {
                scene->sndHandle = callSfx(minigameSoundIDs[0x1C]);
                scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_SPIN;
            }
        }
        break;
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_SPIN:
        SATURATING_INCREMENT_U16(*timer);
        if (g_Minigame.humanPlayerCount - (g_Minigame.playerSlots.aiControlledInd[g_Minigame.rosterID] == 0)) {
            if (*timer >= 0x6E) {
                if (bOD_bB_pitchRouletteTypes[(scene->_1E + 1U) % BOD_ROULETTE_SLOT_COUNT] == scene->_20) {
                    scene->_1A = 1;
                }
            }
            i = 0;
            do {
                if (g_Minigame.playerSlots.characterIndex[i] >= 0 && g_Minigame.playerSlots.characterIndex[i] < 4
                    && i != g_Minigame.rosterID && g_Minigame.playerSlots.aiControlledInd[i] == 0
                    && g_Minigame.pauseInd == 0
                    && (g_Controls[g_Minigame.playerSlots.characterIndex[i]].newButtonInput & INPUT_BUTTON_A)) {
                    scene->_1A = 1;
                    break;
                }
                i++;
            } while (i < MINIGAME_PLAYER_COUNT);
            if (scene->_1A ? FALSE : TRUE) {
                HUD_RECORD(scene, 8)->flags |= UI_FLAG_VISIBLE;
            } else {
                HUD_RECORD(scene, 8)->flags &= ~UI_FLAG_VISIBLE;
            }
        } else {
            if (*timer >= 0x32) {
                if (bOD_bB_pitchRouletteTypes[(scene->_1E + 1U) % BOD_ROULETTE_SLOT_COUNT] == scene->_20) {
                    scene->_1A = 1;
                }
            }
        }
        HUD_RECORD(scene, 2)->playMode = g_Minigame.pauseInd == 0;
        if (hudRecordFinished(HUD_RECORD(scene, 2)) != FALSE) {
            HUD_RECORD(scene, 2)->frame = 0;
            scene->_1E = (scene->_1E + 1U) % BOD_ROULETTE_SLOT_COUNT;
            if (scene->_1A != 0) {
                HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
                sndFXKeyOff(scene->sndHandle);
                sndFXCtrl(scene->sndHandle, 7, 0);
                scene->sndHandle = SND_ID_ERROR;
                callSfx(minigameSoundIDs[0x1D]);
                scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_LANDED;
            }
        }
        break;
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_LANDED:
        HUD_RECORD(scene, 3)->playMode = g_Minigame.pauseInd == 0;
        if (hudRecordFinished(HUD_RECORD(scene, 3)) != FALSE) {
            HUD_RECORD(scene, 3)->frame = 0;
            HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
            scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_APPLY;
        }
        break;
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_APPLY:
        playMode = UI_PLAY_BACKWARD;
        if (g_Minigame.pauseInd != 0) {
            playMode = UI_PLAY_STOP;
        }
        HUD_RECORD(scene, 1)->playMode = playMode;
        HUD_RECORD(scene, 6)->playMode = playMode;
        if ((HUD_RECORD(scene, 6)->frame >> 16) == 0 && (HUD_RECORD(scene, 1)->frame >> 16) == 0) {
            mg->bOD_pitchTypeReadyInd = 1;
            mg->bODPitchType = bOD_bB_pitchRouletteTypes[scene->_1E];
            if (mg->bODPitchType == BOD_ROULETTE_RANDOM_SLOT) {
                do {
                    mg->bODPitchType = RandomInt_Sim(5);
                } while (scene->_22 != 0 && mg->bODPitchType == BARREL_BATTER_PITCH_NUM_KING);
                mg->bOD_randomPitchInd = 1;
            } else {
                mg->bOD_randomPitchInd = 0;
            }
            scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PITCH_END;
        }
        break;
    case MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PITCH_END:
        if (g_Pitcher.pitcherActionState != PITCHER_ACTION_STATE_PRE_PITCH) {
            scene->state = MINIGAME_BOD_PITCH_ROULETTE_STATE_WAIT_PRE_PITCH;
        }
        break;
    }
    n = bOD_bB_pitchRouletteTypes[scene->_1E];
    overrideUIPartTexture(scene, 3, 1, US_JP(0x15B, 0x15D), n);
    overrideUIPartTexture(scene, 3, 2, US_JP(0x15C, 0x15E), n);
    n = bOD_bB_pitchRouletteTypes[(scene->_1E + 1U) % BOD_ROULETTE_SLOT_COUNT];
    overrideUIPartTexture(scene, 4, 1, US_JP(0x15B, 0x15D), n);
    overrideUIPartTexture(scene, 4, 2, US_JP(0x15C, 0x15E), n);
}

// .text:0x00121304 size:0x604 mapped:0x80760398
void minigameHudWallBallScoreboard(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    MinigameHudScene* scoreboard = (MinigameHudScene*)currentDrawingItem;
    int leader;
    u32 flag;
    s8 slot;
    int character;
    int diff;
    u32 n;
    u32 i;
    u32 changed = 0;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    } else {
        switch (scene->state) {
        case MINIGAME_WALL_BALL_SCOREBOARD_STATE_SETUP:
            addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudWallBallScoreboardRecords);
            i = 0;
            do {
                slot = g_Minigame.playerSlots.playOrder[i];
                if (slot < 0) {
                    HUD_RECORD_AT(scene, 1, i)->flags &= ~UI_FLAG_VISIBLE;
                } else {
                    character = g_Minigame.playerSlots.characterIndex[slot];
                    overrideUIPartTexture(scene, 9 + i, 1, US_JP(0x65, 0x63), character);
                    HUD_RECORD_AT(scene, 0x11, i)->frame = inMemRoster[0][character].stats.CharID << 16;
                }
                i++;
            } while (i < MINIGAME_PLAYER_COUNT);
            i = 0;
            do {
                HUD_RECORD_AT(scene, 0x2D, i)->flags &= ~UI_FLAG_VISIBLE;
                i++;
            } while (i < MINIGAME_PLAYER_COUNT);
            scene->state = MINIGAME_WALL_BALL_SCOREBOARD_STATE_UPDATE;
            break;
        case MINIGAME_WALL_BALL_SCOREBOARD_STATE_UPDATE:
            leader = minigame_getLeadingPlayer();
            flag = minigame_displayedPointsAllTied();
            i = 0;
            do {
                slot = g_Minigame.playerSlots.playOrder[i];
                if (slot >= 0) {
                    diff = g_Minigame.miniGameCurrentPoints[slot] - g_Minigame.minigamePoints_current_Latest[slot][0];
                    if (diff != 0) {
                        if (diff > 0) {
                            scoreboard->scratch[slot] = 1;
                        }
                        if (diff / 8 != 0) {
                            g_Minigame.minigamePoints_current_Latest[slot][0] += diff / 8;
                        } else {
                            g_Minigame.minigamePoints_current_Latest[slot][0] += diff / __abs(diff);
                        }
                        changed = 1;
                    } else {
                        g_Minigame.minigamePoints_current_Latest[slot][0] = g_Minigame.miniGameCurrentPoints[slot];
                        if (scoreboard->scratch[slot] != 0) {
                            scoreboard->scratch[slot] = 0;
                            HUD_RECORD_AT(scene, 0x19, i)->frame = 0;
                            HUD_RECORD_AT(scene, 0x19, i)->playMode = UI_PLAY_FORWARD;
                            HUD_RECORD_AT(scene, 0x1D, i * 4)->frame = 0;
                            HUD_RECORD_AT(scene, 0x1E, i * 4)->frame = 0;
                            HUD_RECORD_AT(scene, 0x1F, i * 4)->frame = 0;
                            HUD_RECORD_AT(scene, 0x20, i * 4)->frame = 0;
                        }
                    }
                    n = g_Minigame.minigamePoints_current_Latest[slot][0];
                    if (n > 9999) {
                        n = 9999;
                    }
                    overrideUIPartTexture(scene, i * 4 + 0x1D, 1, US_JP(0x66, 0x64), n % 10000 / 1000);
                    overrideUIPartTexture(scene, i * 4 + 0x1E, 1, US_JP(0x66, 0x64), n % 1000 / 100);
                    overrideUIPartTexture(scene, i * 4 + 0x1F, 1, US_JP(0x66, 0x64), n % 100 / 10);
                    overrideUIPartTexture(scene, i * 4 + 0x20, 1, US_JP(0x66, 0x64), n % 10);
                    if (i == g_Minigame.turnNumberWithinRound) {
                        minigameHudSeekRecordFrame(scene, i + 1, 10);
                    } else {
                        minigameHudSeekRecordFrame(scene, i + 1, 0);
                    }
                    if (flag == 0 && g_Minigame.minigamePoints_current_Latest[slot][0] == g_Minigame.minigamePoints_current_Latest[leader][0]) {
                        HUD_RECORD_AT(scene, 0x2D, i)->flags |= UI_FLAG_VISIBLE;
                    } else {
                        HUD_RECORD_AT(scene, 0x2D, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                }
                i++;
            } while (i < MINIGAME_PLAYER_COUNT);
            break;
        }
        if (changed != 0) {
            sndFXStartEx(0x1C0, menuFxVolumes[9], 0x3F, 0);
        }
    }
}

// .text:0x00120FF8 size:0x30C mapped:0x8076008C
void minigameHudWallBallTurnsRemaining(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    UIRecord* rec;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_WALL_BALL_TURNS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudWallBallTurnsRemainingRecords);
        HUD_RECORD(scene, 2)->frame = 13 << 16;
        scene->_1E = scene->_20 = g_Scores.inningLimit;
        scene->state = MINIGAME_WALL_BALL_TURNS_STATE_IDLE;
        break;
    case MINIGAME_WALL_BALL_TURNS_STATE_IDLE:
        if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
            scene->_1E = g_Scores.inningLimit - (g_Scores.Inning - 1);
        }
        n = scene->_1E;
        if (n > 9) {
            n = 9;
        }
        overrideUIPartTexture(scene, 1, 1, US_JP(0x14E, 0x150), n % 10);
        rec = HUD_RECORD(scene, 0);
        if ((rec->frame >> 16) < 10) {
            rec->playMode = UI_PLAY_FORWARD;
        } else if ((rec->frame >> 16) > 10) {
            rec->playMode = UI_PLAY_BACKWARD;
        } else {
            rec->playMode = UI_PLAY_STOP;
        }
        if (scene->_20 != scene->_1E) {
            if (scene->_20 < scene->_1E) {
                HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD(scene, 2)->frame = 0;
            } else if (scene->_20 - scene->_1E == 2) {
                HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD(scene, 3)->frame = 0;
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                scene->state = MINIGAME_WALL_BALL_TURNS_STATE_TURN_CHANGE;
            }
            scene->_20 = scene->_1E;
        }
        break;
    case MINIGAME_WALL_BALL_TURNS_STATE_TURN_CHANGE:
        if (hudRecordFinished(HUD_RECORD(scene, 0)) != FALSE) {
            HUD_RECORD(scene, 0)->frame = 10 << 16;
            scene->state = MINIGAME_WALL_BALL_TURNS_STATE_IDLE;
        }
        break;
    }
}

// .text:0x00120F5C size:0x9C mapped:0x8075FFF0
int minigameHudWallBallHitPoints(void) {
    s16 multiplier = 1;

    if (g_Minigame.multiPlayerInd != 0 || g_Minigame.grandPrixInd != 0
        || g_Minigame.soloMinigameDifficulty != MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
        if (g_Scores.Inning == g_Scores.inningLimit) {
            multiplier = wallBall_lastInningMultiplier;
        }
    }
    if (g_Minigame.wallBall_hitNoteBlock == 1) {
        return wallBall_pitchPowerAndCoinTable[10] * multiplier;
    }
    return g_Minigame.miniGameLatestPoints[(s8)g_Minigame.minigamePlayerSelectedOrder] * multiplier;
}

// .text:0x0012089C size:0x6C0 mapped:0x8075F930
void minigameHudWallBallPointsPopup(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        scene->_1E = 1;
    }
    switch (scene->state) {
    case MINIGAME_WALL_BALL_POPUP_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudWallBallPointsPopupRecords);
        scene->state = MINIGAME_WALL_BALL_POPUP_STATE_SHOW;
        break;
    case MINIGAME_WALL_BALL_POPUP_STATE_SHOW:
        HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 3)->frame = 0;
        HUD_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 0)->frame = 0;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 1)->frame = 0;
        HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 2)->frame = 0;
        HUD_RECORD(scene, 4)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 4)->frame = 0;
        if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT) {
            break;
        }
        if (g_Pitcher.pitcherActionState != PITCHER_ACTION_STATE_NO_CONTACT && g_Minigame.ballStoppedBreakingWallsInd == 0) {
            break;
        }
        if (g_Minigame.wallBall_hitBowserWall != 0) {
            callSfx(0x300);
            HUD_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
            if (g_Minigame.multiPlayerInd != 0 || g_Minigame.grandPrixInd != 0
                || g_Minigame.soloMinigameDifficulty != MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
                n = g_Minigame.miniGameCurrentPoints[(s8)g_Minigame.minigamePlayerSelectedOrder] / 2;
                if (n != 0) {
                    if (n > 999) {
                        n = 999;
                    }
                    if (n >= 100) {
                        overrideUIPartTexture(scene, 4, 4, US_JP(0x11C, 0x11E), 11);
                        overrideUIPartTexture(scene, 4, 3, US_JP(0x11C, 0x11E), n % 1000 / 100);
                    } else if (n >= 10) {
                        overrideUIPartTexture(scene, 4, 4, US_JP(0x11C, 0x11E), 10);
                        overrideUIPartTexture(scene, 4, 3, US_JP(0x11C, 0x11E), 11);
                    } else {
                        overrideUIPartTexture(scene, 4, 4, US_JP(0x11C, 0x11E), 10);
                        overrideUIPartTexture(scene, 4, 3, US_JP(0x11C, 0x11E), 10);
                    }
                    if (n >= 10) {
                        overrideUIPartTexture(scene, 4, 2, US_JP(0x11C, 0x11E), n % 100 / 10);
                    } else {
                        overrideUIPartTexture(scene, 4, 2, US_JP(0x11C, 0x11E), 11);
                    }
                    overrideUIPartTexture(scene, 4, 1, US_JP(0x11C, 0x11E), n % 10);
                    HUD_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
                }
            }
        } else {
            n = minigameHudWallBallHitPoints();
            if (n > 999) {
                n = 999;
            }
            if (n >= 100) {
                overrideUIPartTexture(scene, 3, 3, US_JP(0x11B, 0x11D), n % 1000 / 100);
            } else {
                overrideUIPartTexture(scene, 3, 3, US_JP(0x11B, 0x11D), 10);
            }
            if (n >= 10) {
                overrideUIPartTexture(scene, 3, 2, US_JP(0x11B, 0x11D), n % 100 / 10);
            } else {
                overrideUIPartTexture(scene, 3, 2, US_JP(0x11B, 0x11D), 10);
            }
            overrideUIPartTexture(scene, 3, 1, US_JP(0x11B, 0x11D), n % 10);
            HUD_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
            if (g_Minigame.wallBall_hitNoteBlock == 1) {
                HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            }
        }
        scene->_1E = 0;
        scene->state = MINIGAME_WALL_BALL_POPUP_STATE_WAIT;
        break;
    case MINIGAME_WALL_BALL_POPUP_STATE_WAIT:
        if (!minigameHudAnyRecordPlaying(scene)) {
            if (scene->_1E != 0) {
                scene->state = MINIGAME_WALL_BALL_POPUP_STATE_SHOW;
            }
        }
        break;
    }
}

// .text:0x0012026C size:0x630 mapped:0x8075F300
void minigameHudWallBallBowserPenalty(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    s16* popup = (s16*)currentDrawingItem; // popup[0x12 + i] is popupPoints[i]; the field changes the code
    u32 i;
    u32 k;
    s16 half;
    s16 third;
    s16 points;
    u32 type;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
        scene->_1E = 1;
    }
    switch (scene->state) {
    case MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudWallBallBowserPenaltyRecords);
        scene->state = MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_ARM;
        break;
    case MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_ARM:
        i = 0;
        do {
            for (k = 0; k < 4; k++) {
                HUD_RECORD_AT(scene, 5 + k, i * 4)->playMode = UI_PLAY_STOP;
                HUD_RECORD_AT(scene, 5 + k, i * 4)->frame = 0;
            }
            i++;
        } while (i < MINIGAME_PLAYER_COUNT);
        if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT) {
            break;
        }
        if (g_Pitcher.pitcherActionState != PITCHER_ACTION_STATE_NO_CONTACT && g_Minigame.ballStoppedBreakingWallsInd == 0) {
            break;
        }
        if (g_Minigame.wallBall_hitBowserWall == 0) {
            break;
        }
        if (g_Minigame.multiPlayerInd == 0 && g_Minigame.grandPrixInd == 0
            && g_Minigame.soloMinigameDifficulty == MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE) {
            break;
        }
        half = g_Minigame.miniGameCurrentPoints[(s8)g_Minigame.minigamePlayerSelectedOrder] / 2;
        third = half / 3;
        i = 0;
        do {
            if (g_Minigame.playerSlots.playOrder[i] >= 0) {
                if (i == g_Minigame.turnNumberWithinRound) {
                    popup[0x12 + i] = -half;
                } else {
                    popup[0x12 + i] = third;
                }
            } else {
                popup[0x12 + i] = 0;
            }
            i++;
        } while (i < MINIGAME_PLAYER_COUNT);
        scene->_1E = 0;
        scene->state = MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_WAIT_NEXT_PLAY;
        break;
    case MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_WAIT_NEXT_PLAY:
        if (scene->_1E == 0) {
            break;
        }
        i = 0;
        do {
            points = popup[0x12 + i];
            if (points != 0) {
                if (points < 0) {
                    n = -points;
                    if (n > 999) {
                        n = 999;
                    }
                    type = US_JP(0x59, 0x57);
                } else {
                    n = points;
                    if (n > 999) {
                        n = 999;
                    }
                    type = US_JP(0x5A, 0x58);
                }
                if (n != 0) {
                    if (n >= 100) {
                        HUD_RECORD_AT(scene, 1, i)->frame = 2 << 16;
                    } else if (n >= 10) {
                        HUD_RECORD_AT(scene, 1, i)->frame = 1 << 16;
                    } else {
                        HUD_RECORD_AT(scene, 1, i)->frame = 0;
                    }
                    overrideUIPartTexture(scene, i * 4 + 5, 1, type, 11);
                    overrideUIPartTexture(scene, i * 4 + 6, 1, type, n % 1000 / 100);
                    overrideUIPartTexture(scene, i * 4 + 7, 1, type, n % 100 / 10);
                    overrideUIPartTexture(scene, i * 4 + 8, 1, type, n % 10);
                    HUD_RECORD_AT(scene, 5, i * 4)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD_AT(scene, 6, i * 4)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD_AT(scene, 7, i * 4)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD_AT(scene, 8, i * 4)->playMode = UI_PLAY_FORWARD;
                }
            }
            i++;
        } while (i < MINIGAME_PLAYER_COUNT);
        scene->state = MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_SHOWING;
        break;
    case MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_SHOWING:
        if (!minigameHudAnyRecordPlaying(scene)) {
            scene->state = MINIGAME_WALL_BALL_BOWSER_PENALTY_STATE_ARM;
        }
        break;
    }
}

// .text:0x0011FDB0 size:0x4BC mapped:0x8075EE44
void minigameHudBarrelBatterChargeMeter(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 i;
    u32 j;
    u32 limit;
    s16 hrPitch;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BARREL_CHARGE_METER_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBarrelBatterChargeMeterRecords);
        i = 0;
        HUD_RECORD(scene, 0)->elementIndex = US_JP(0x120, 0x122) + (g_Batter.batterHand != 0 ? -1 : 0);
        do {
            j = 1;
            do {
                overrideUIPartTexture(scene, i + 3, j, US_JP(0x121, 0x123), i);
                j++;
            } while (j <= 4);
            i++;
        } while (i < 10);
        scene->state = MINIGAME_BARREL_CHARGE_METER_STATE_UPDATE;
        break;
    case MINIGAME_BARREL_CHARGE_METER_STATE_UPDATE:
        hrPitch = g_Minigame.bB_bombBarrelID_bOD_hrPitch;
        if (hrPitch >= 0 && hrPitch < 15) {
            limit = 10;
        } else {
            limit = g_Minigame.barrelBatterChargeMeter;
            if (limit > 10) {
                limit = 10;
            }
        }
        if (scene->_1E < limit) {
            scene->_1E = scene->_1E + 1;
        } else {
            scene->_1E = limit;
        }
        if (scene->_1E <= 3) {
            i = 0;
            do {
                HUD_RECORD_AT(scene, 3, i)->elementIndex = US_JP(0x122, 0x124);
                i++;
            } while (i < 10);
            HUD_RECORD(scene, 13)->elementIndex = US_JP(0x126, 0x128);
        } else if (scene->_1E <= 6) {
            i = 0;
            do {
                HUD_RECORD_AT(scene, 3, i)->elementIndex = US_JP(0x123, 0x125);
                i++;
            } while (i < 10);
            HUD_RECORD(scene, 13)->elementIndex = US_JP(0x127, 0x129);
        } else {
            i = 0;
            do {
                HUD_RECORD_AT(scene, 3, i)->elementIndex = US_JP(0x124, 0x126);
                i++;
            } while (i < 10);
            HUD_RECORD(scene, 13)->elementIndex = US_JP(0x128, 0x12A);
        }
        for (i = 0; i < scene->_1E; i++) {
            HUD_RECORD_AT(scene, 3, i)->rgba = (HUD_RECORD_AT(scene, 3, i)->rgba & 0xFFFFFF00) | 0xFF;
        }
        for (; i < 10; i++) {
            HUD_RECORD_AT(scene, 3, i)->rgba &= 0xFFFFFF00;
        }
        break;
    }
    if (scene->_1E >= bB_dropConsts[2]) {
        if (g_Minigame.pauseInd == 0) {
            if (g_d_GameSettings.FrameCountWhileNotAtMainMenu % 45 == 0) {
                callSfx(0x2FC);
            }
        }
    }
}

// .text:0x0011FA58 size:0x358 mapped:0x8075EAEC
void minigameHudBarrelBatterPoints(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    s16 points;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BARREL_BATTER_POINTS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBarrelBatterPointsRecords);
        scene->state = MINIGAME_BARREL_BATTER_POINTS_STATE_WAIT;
        break;
    case MINIGAME_BARREL_BATTER_POINTS_STATE_WAIT:
        HUD_RECORD(scene, 0)->frame = (g_Batter.batterHand == BATTING_HAND_RIGHT) << 16;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 1)->frame = 0;
        if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
            if (g_Minigame.barrelBatter_scoreCalculatedInd != 0) {
                points = g_Minigame.bB_totalPoints;
                if (points > 0) {
                    g_Minigame.bB_totalPoints = 0;
                    n = points;
                    if (n > 9999) {
                        n = 9999;
                    }
                    overrideUIPartTexture(scene, 1, 4, US_JP(0x11B, 0x11D), n >= 1000 ? n % 10000 / 1000 : 10);
                    overrideUIPartTexture(scene, 1, 3, US_JP(0x11B, 0x11D), n >= 100 ? n % 1000 / 100 : 10);
                    overrideUIPartTexture(scene, 1, 2, US_JP(0x11B, 0x11D), n >= 10 ? n % 100 / 10 : 10);
                    overrideUIPartTexture(scene, 1, 1, US_JP(0x11B, 0x11D), n % 10);
                    HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
                    scene->state = MINIGAME_BARREL_BATTER_POINTS_STATE_SHOWN;
                }
            }
        }
        break;
    case MINIGAME_BARREL_BATTER_POINTS_STATE_SHOWN:
        if (hudRecordFinished(HUD_RECORD(scene, 1))) {
            if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
                scene->state = MINIGAME_BARREL_BATTER_POINTS_STATE_WAIT;
            }
        }
        break;
    }
}

// .text:0x0011F778 size:0x2E0 mapped:0x8075E80C
void minigameHudBarrelBatterBarrelsHit(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBarrelBatterBarrelsHitRecords);
        scene->state = MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_WAIT;
        break;
    case MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_WAIT:
        HUD_RECORD(scene, 0)->frame = (g_Batter.batterHand == BATTING_HAND_RIGHT) << 16;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 1)->frame = 0;
        if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
            if (g_Minigame.barrelBatter_scoreCalculatedInd != 0 && g_Minigame.barrelBatter_barrelsHit >= 2) {
                n = g_Minigame.barrelBatter_barrelsHit;
                if (n > 99) {
                    n = 99;
                }
                if (n < 10) {
                    HUD_RECORD(scene, 1)->elementIndex = US_JP(0x12A, 0x12C);
                } else {
                    HUD_RECORD(scene, 1)->elementIndex = US_JP(0x129, 0x12B);
                }
                overrideUIPartTexture(scene, 1, 5, US_JP(0x12C, 0x12E), n % 100 / 10);
                overrideUIPartTexture(scene, 1, 4, US_JP(0x12C, 0x12E), n % 10);
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
                scene->state = MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_SHOWN;
            }
        }
        break;
    case MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_SHOWN:
        if (hudRecordFinished(HUD_RECORD(scene, 1))) {
            if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
                scene->state = MINIGAME_BARREL_BATTER_BARRELS_HIT_STATE_WAIT;
            }
        }
        break;
    }
}

// .text:0x0011F508 size:0x270 mapped:0x8075E59C
void minigameHudBarrelBatterBombBarrel(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 n;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudBarrelBatterBombBarrelRecords);
        scene->state = MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_WAIT;
        break;
    case MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_WAIT:
        HUD_RECORD(scene, 0)->frame = (g_Batter.batterHand == BATTING_HAND_RIGHT) << 16;
        HUD_RECORD(scene, 1)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 1)->frame = 0;
        if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
            if (g_Minigame.barrelBatter_scoreCalculatedInd != 0 && g_Minigame.bB_bombBarrelHitInd_bOD_hrYaw != 0) {
                n = bB_turnConsts[BB_TURN_CONST_BOMB_BONUS_PITCHES];
                if (n > 9) {
                    n = 9;
                }
                overrideUIPartTexture(scene, 1, 2, US_JP(0x12F, 0x131), n % 10);
                HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
                scene->state = MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_SHOWN;
            }
        }
        break;
    case MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_SHOWN:
        if (hudRecordFinished(HUD_RECORD(scene, 1))) {
            if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
                scene->state = MINIGAME_BARREL_BATTER_BOMB_BARREL_STATE_WAIT;
            }
        }
        break;
    }
}

// .text:0x0011F4B4 size:0x54 mapped:0x8075E548
void minigameHudCcsAddGemPoints(int player, int bonus) {
    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_CHAINCHOMP_SPRINT) {
        return;
    }
    g_Minigame.ccsDisplayedPoints[player] += ccs_itemGemCounts[bonus ? 2 : 0].points;
}

// .text:0x0011F480 size:0x34 mapped:0x8075E514
void minigameHudCcsSyncDisplayedPoints(void) {
    u32 i;

    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_CHAINCHOMP_SPRINT) {
        return;
    }
    i = 0;
    do {
        g_Minigame.ccsDisplayedPoints[i] = g_Minigame.miniGameCurrentPoints[i];
        i++;
    } while (i < MINIGAME_PLAYER_COUNT);
}

// .text:0x0011F02C size:0x454 mapped:0x8075E0C0
void minigameHudCcsScoreboard(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    MinigameHudScene* scoreboard = (MinigameHudScene*)currentDrawingItem;
    u32 i;
    int leader;
    u32 flag;
    u32 n;
    u32 changed = 0;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    } else {
        switch (scene->state) {
        case MINIGAME_CCS_SCOREBOARD_STATE_SETUP:
            addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudCcsScoreboardRecords);
            i = 0;
            do {
                overrideUIPartTexture(scene, 9 + i, 1, US_JP(0x65, 0x63), i);
                HUD_RECORD_AT(scene, 0x11, i)->frame = inMemRoster[0][i].stats.CharID << 16;
            } while (++i < MINIGAME_PLAYER_COUNT);
            i = 0;
            do {
                HUD_RECORD_AT(scene, 0x25, i)->flags &= ~UI_FLAG_VISIBLE;
            } while (++i < MINIGAME_PLAYER_COUNT);
            scene->state = MINIGAME_CCS_SCOREBOARD_STATE_UPDATE;
            break;
        case MINIGAME_CCS_SCOREBOARD_STATE_UPDATE:
            leader = minigame_getLeadingPlayer();
            flag = minigame_displayedPointsAllTied();
            i = 0;
            do {
                if (g_Minigame.ccs_biteHudPending[i] != 0) {
                    g_Minigame.ccs_biteHudPending[i] = 0;
                    HUD_RECORD_AT(scene, 1, i)->frame = 0;
                    HUD_RECORD_AT(scene, 1, i)->playMode = UI_PLAY_FORWARD;
                }
                if (g_Minigame.ccsDisplayedPoints[i] > g_Minigame.miniGameCurrentPoints[i]) {
                    g_Minigame.ccsDisplayedPoints[i] = g_Minigame.miniGameCurrentPoints[i];
                }
                if (g_Minigame.ccsDisplayedPoints[i] - g_Minigame.minigamePoints_current_Latest[i][0] > 0) {
                    g_Minigame.minigamePoints_current_Latest[i][0]++;
                    scoreboard->scratch[i] = 1;
                    changed = 1;
                } else if (g_Minigame.ccsDisplayedPoints[i] - g_Minigame.minigamePoints_current_Latest[i][0] < 0) {
                    g_Minigame.minigamePoints_current_Latest[i][0]--;
                    changed = 1;
                } else if (scoreboard->scratch[i] != 0) {
                    scoreboard->scratch[i] = 0;
                    HUD_RECORD_AT(scene, 0x19, i)->frame = 0;
                    HUD_RECORD_AT(scene, 0x19, i)->playMode = UI_PLAY_FORWARD;
                    HUD_RECORD_AT(scene, 0x1D, i * 2)->frame = 0;
                    HUD_RECORD_AT(scene, 0x1E, i * 2)->frame = 0;
                }
                n = g_Minigame.minigamePoints_current_Latest[i][0];
                if (n > 99) {
                    n = 99;
                }
                overrideUIPartTexture(scene, i * 2 + 0x1D, 1, US_JP(0x66, 0x64), n % 100 / 10);
                overrideUIPartTexture(scene, i * 2 + 0x1E, 1, US_JP(0x66, 0x64), n % 10);
                if (flag == 0 && g_Minigame.minigamePoints_current_Latest[i][0] == g_Minigame.minigamePoints_current_Latest[leader][0]) {
                    HUD_RECORD_AT(scene, 0x25, i)->flags |= UI_FLAG_VISIBLE;
                } else {
                    HUD_RECORD_AT(scene, 0x25, i)->flags &= ~UI_FLAG_VISIBLE;
                }
            } while (++i < MINIGAME_PLAYER_COUNT);
            break;
        }
        if (changed != 0) {
            sndFXStartEx(0x1C0, menuFxVolumes[9], 0x3F, 0);
        }
    }
}

// .text:0x0011EC28 size:0x404 mapped:0x8075DCBC
void minigameHudCcsTargetMarkers(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 i;
    u32 j;
    s16 x;
    s16 y;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_CCS_TARGET_MARKERS_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, minigameHudCcsTargetMarkersRecords);
        scene->state = MINIGAME_CCS_TARGET_MARKERS_STATE_WAIT;
        break;
    case MINIGAME_CCS_TARGET_MARKERS_STATE_WAIT:
        i = 0;
        do {
            HUD_RECORD(scene, i)->playMode = UI_PLAY_STOP;
            HUD_RECORD(scene, i)->frame = 0;
            i++;
        } while (i < 8);
        if (g_Minigame.ccs_targetHudPending != 0) {
            g_Minigame.ccs_targetHudPending = 0;
            if (g_Minigame.ccs.targetCount != 0) {
                for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
                    if (g_Minigame.ccs.targetInd[i] == 1) {
                        HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_FORWARD;
                        worldToScreen(g_Runners[i].position.x, g_Runners[i].position.y, g_Runners[i].position.z, &x, &y);
                        if (x < 0x50) {
                            x = 0x50;
                        } else if (x > 0x230) {
                            x = 0x230;
                        }
                        HUD_RECORD_AT(scene, 4, i)->pos.x = x;
                        HUD_RECORD_AT(scene, 4, i)->pos.y = y;
                    }
                }
            } else {
                i = 0;
                do {
                    HUD_RECORD(scene, i)->playMode = UI_PLAY_FORWARD;
                    worldToScreen(g_Runners[i].position.x, g_Runners[i].position.y, g_Runners[i].position.z, &x, &y);
                    if (x < 0x50) {
                        x = 0x50;
                    } else if (x > 0x230) {
                        x = 0x230;
                    }
                    HUD_RECORD(scene, i)->pos.x = x;
                    HUD_RECORD(scene, i)->pos.y = y;
                    i++;
                } while (i < MINIGAME_PLAYER_COUNT);
            }
            scene->state = MINIGAME_CCS_TARGET_MARKERS_STATE_SHOWN;
        }
        break;
    case MINIGAME_CCS_TARGET_MARKERS_STATE_SHOWN:
        j = 0;
        do {
            if (HUD_RECORD(scene, j)->playMode != UI_PLAY_STOP && !hudRecordFinished(HUD_RECORD(scene, j))) {
                break;
            }
            j++;
        } while (j < 8);
        if (j >= 8) {
            scene->state = MINIGAME_CCS_TARGET_MARKERS_STATE_WAIT;
        }
        break;
    }
}

void minigameHudStarDashScoreboard(void) {
    u32 tied;
    u32 i;
    s32 leader;
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    s32 diff;
    u32 points;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_STAR_DASH_SCOREBOARD_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, starDashScoreboardRecords);
        i = 0;
        do {
            overrideUIPartTexture(scene, 9 + i, 1, US_JP(0x65, 0x63), i);
            HUD_RECORD_AT(scene, 0x11, i)->frame = inMemRoster[0][i].stats.CharID << 16;
        } while (++i < MINIGAME_PLAYER_COUNT);
        i = 0;
        do {
            HUD_RECORD_AT(scene, 0x29, i)->flags &= ~UI_FLAG_VISIBLE;
        } while (++i < MINIGAME_PLAYER_COUNT);
        scene->state = MINIGAME_STAR_DASH_SCOREBOARD_STATE_UPDATE;
        break;
    case MINIGAME_STAR_DASH_SCOREBOARD_STATE_UPDATE:
        leader = minigame_getLeadingPlayer();
        tied = minigame_displayedPointsAllTied();
        i = 0;
        do {
            if (g_Minigame.hudPulseInd[i] != 0) {
                g_Minigame.hudPulseInd[i] = 0;
                HUD_RECORD_AT(scene, 1, i)->frame = 0;
                HUD_RECORD_AT(scene, 1, i)->playMode = UI_PLAY_FORWARD;
            }
            diff = g_Minigame.miniGameCurrentPoints[i] - g_Minigame.minigamePoints_current_Latest[i][0];
            if (diff > 0) {
                g_Minigame.minigamePoints_current_Latest[i][0]++;
                scene->scratch[i] = TRUE;
            } else if (diff < 0) {
                g_Minigame.minigamePoints_current_Latest[i][0]--;
            } else if (scene->scratch[i] != 0) {
                scene->scratch[i] = FALSE;
                HUD_RECORD_AT(scene, 0x19, i)->frame = 0;
                HUD_RECORD_AT(scene, 0x19, i)->playMode = UI_PLAY_FORWARD;
                HUD_RECORD_AT(scene, 0x1D, i * 3)->frame = 0;
                HUD_RECORD_AT(scene, 0x1E, i * 3)->frame = 0;
                HUD_RECORD_AT(scene, 0x1F, i * 3)->frame = 0;
            }
            points = g_Minigame.minigamePoints_current_Latest[i][0];
            if (points > 999) {
                points = 999;
            }
            overrideUIPartTexture(scene, 0x1D + i * 3, 1, US_JP(0x66, 0x64), points % 1000 / 100);
            overrideUIPartTexture(scene, 0x1E + i * 3, 1, US_JP(0x66, 0x64), points % 100 / 10);
            overrideUIPartTexture(scene, 0x1F + i * 3, 1, US_JP(0x66, 0x64), points % 10);
            if (!tied && g_Minigame.minigamePoints_current_Latest[i][0] == g_Minigame.minigamePoints_current_Latest[leader][0]) {
                HUD_RECORD_AT(scene, 0x29, i)->flags |= UI_FLAG_VISIBLE;
            } else {
                HUD_RECORD_AT(scene, 0x29, i)->flags &= ~UI_FLAG_VISIBLE;
            }
        } while (++i < MINIGAME_PLAYER_COUNT);
        break;
    }
}

void minigameHudPiranhaPanicScoreboard(void) {
    u32 tied;
    u32 i;
    s32 leader;
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 moved = FALSE;
    s32 diff;
    u32 points;

    if (minigameHudShouldRemove()) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_PIRANHA_SCOREBOARD_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, piranhaPanicScoreboardRecords);
        i = 0;
        do {
            overrideUIPartTexture(scene, 9 + i, 1, US_JP(0x65, 0x63), i);
            HUD_RECORD_AT(scene, 0x11, i)->frame = inMemRoster[0][i].stats.CharID << 16;
        } while (++i < MINIGAME_PLAYER_COUNT);
        i = 0;
        do {
            HUD_RECORD_AT(scene, 0x21, i)->flags &= ~UI_FLAG_VISIBLE;
        } while (++i < MINIGAME_PLAYER_COUNT);
        scene->state = MINIGAME_PIRANHA_SCOREBOARD_STATE_UPDATE;
        break;
    case MINIGAME_PIRANHA_SCOREBOARD_STATE_UPDATE:
        leader = minigame_getLeadingPlayer();
        tied = minigame_displayedPointsAllTied();
        i = 0;
        do {
            if (g_Minigame.hudPulseInd[i] != 0) {
                g_Minigame.hudPulseInd[i] = 0;
                HUD_RECORD_AT(scene, 1, i)->frame = 0;
                HUD_RECORD_AT(scene, 1, i)->playMode = UI_PLAY_FORWARD;
            }
            diff = g_Minigame.miniGameCurrentPoints[i] - g_Minigame.minigamePoints_current_Latest[i][0];
            if (diff > 0) {
                g_Minigame.minigamePoints_current_Latest[i][0]++;
                moved = TRUE;
                scene->scratch[i] = TRUE;
            } else if (diff < 0) {
                moved = TRUE;
                g_Minigame.minigamePoints_current_Latest[i][0]--;
            } else if (scene->scratch[i] != 0) {
                scene->scratch[i] = FALSE;
                HUD_RECORD_AT(scene, 0x15, i * 3)->frame = 0;
                HUD_RECORD_AT(scene, 0x16, i * 3)->frame = 0;
                HUD_RECORD_AT(scene, 0x17, i * 3)->frame = 0;
            }
            points = g_Minigame.minigamePoints_current_Latest[i][0];
            if (points > 999) {
                points = 999;
            }
            overrideUIPartTexture(scene, 0x15 + i * 3, 1, US_JP(0x66, 0x64), points % 1000 / 100);
            overrideUIPartTexture(scene, 0x16 + i * 3, 1, US_JP(0x66, 0x64), points % 100 / 10);
            overrideUIPartTexture(scene, 0x17 + i * 3, 1, US_JP(0x66, 0x64), points % 10);
            if (!tied && g_Minigame.minigamePoints_current_Latest[i][0] == g_Minigame.minigamePoints_current_Latest[leader][0]) {
                HUD_RECORD_AT(scene, 0x21, i)->flags |= UI_FLAG_VISIBLE;
            } else {
                HUD_RECORD_AT(scene, 0x21, i)->flags &= ~UI_FLAG_VISIBLE;
            }
        } while (++i < MINIGAME_PLAYER_COUNT);
        break;
    }
    if (moved) {
        sndFXStartEx(0x1C0, menuFxVolumes[9], 0x3F, 0);
    }
}

void minigameHud_startPointsTally(void) {
    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_1 && g_GameLogic.framesInGameStatus_copy == 0) {
        ((MinigameHudScene*)insertSceneTask(minigame_pointsTally, 2))->_18 = 1;
    }
}

void minigameHudGrandPrixRoulette(void) {
    MinigameHudScene* task = (MinigameHudScene*)currentDrawingItem;
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u32 i;
    u32 next;

    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_4) {
        if (task->state != MINIGAME_GRAND_PRIX_ROULETTE_STATE_SETUP) {
            if (task->sndHandle != SND_ID_ERROR) {
                sndFXKeyOff(task->sndHandle);
                sndFXCtrl(task->sndHandle, 7, 0);
                task->sndHandle = SND_ID_ERROR;
            }
        }
        g_Minigame.resultsScene = NULL;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (task->state) {
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)task, minigameHudGrandPrixRouletteRecords);
        if (g_Minigame.grandPrixRound >= 1) {
            scene->_1E = g_Minigame.grandPrixOrder[g_Minigame.grandPrixRound - 1] - 1;
        }
        task->sndHandle = SND_ID_ERROR;
        scene->state = MINIGAME_GRAND_PRIX_ROULETTE_STATE_WAIT_WINDUP;
        break;
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_WAIT_WINDUP:
        if (HUD_RECORD(task, 3)->frame >> 16 == 0x37) {
            HUD_RECORD(task, 3)->playMode = UI_PLAY_STOP;
            task->state = MINIGAME_GRAND_PRIX_ROULETTE_STATE_SPIN_START;
        }
        break;
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_SPIN_START:
        HUD_RECORD(task, 3)->playMode = UI_PLAY_FORWARD;
        i = 0;
        do {
            HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_FORWARD;
        } while (++i < GRAND_PRIX_ROUND_COUNT);
        task->sndHandle = callSfx(minigameSoundIDs[0x23]);
        scene->state = MINIGAME_GRAND_PRIX_ROULETTE_STATE_SPIN;
        break;
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_SPIN:
        if (hudRecordFinished(HUD_RECORD(task, 3)) != FALSE) {
            HUD_RECORD(task, 3)->frame = 0x37 << 16;
            i = 0;
            do {
                HUD_RECORD_AT(scene, 4, i)->frame = 0;
            } while (++i < GRAND_PRIX_ROUND_COUNT);
            scene->_1E--;
            if ((s16)scene->_1E < 0) {
                scene->_1E = GRAND_PRIX_ROUND_COUNT - 1;
            }
            if (scene->_1E == g_Minigame.grandPrixOrder[g_Minigame.grandPrixRound - 1] - 1) {
                scene->_18++;
                if (scene->_18 >= 2) {
                    HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
                    i = 0;
                    do {
                        HUD_RECORD_AT(scene, 4, i)->playMode = UI_PLAY_STOP;
                    } while (++i < GRAND_PRIX_ROUND_COUNT);
                    scene->state = MINIGAME_GRAND_PRIX_ROULETTE_STATE_LAND;
                }
            }
        }
        break;
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_LAND:
        sndFXKeyOff(task->sndHandle);
        sndFXCtrl(task->sndHandle, 7, 0);
        task->sndHandle = SND_ID_ERROR;
        callSfx(minigameSoundIDs[0x24]);
        HUD_RECORD(scene, 10)->playMode = UI_PLAY_FORWARD;
        scene->state = MINIGAME_GRAND_PRIX_ROULETTE_STATE_LAND_WAIT;
        break;
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_LAND_WAIT:
        if (hudRecordFinished(HUD_RECORD(task, 10))) {
            task->state = MINIGAME_GRAND_PRIX_ROULETTE_STATE_DONE;
        }
        break;
    case MINIGAME_GRAND_PRIX_ROULETTE_STATE_DONE:
        task->_1A = 1;
        break;
    }
    i = 0;
    do {
        next = (scene->_1E + i) % GRAND_PRIX_ROUND_COUNT + 1;

        HUD_RECORD_AT(scene, 10, i)->firstChild = HUD_RECORD(scene, next + 15);
        HUD_RECORD(scene, next + 15)->parent = HUD_RECORD_AT(scene, 10, i);
        if (HUD_RECORD_AT(scene, 10, i)->playMode == UI_PLAY_STOP) {
            HUD_RECORD_AT(scene, 10, i)->frame = (minigame_grandPrixHasPlayed(next) == 0) << 16;
        }
    } while (++i < GRAND_PRIX_ROUND_COUNT);
}

void minigameHudStartGrandPrixRoulette(void) {
    if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_0) {
        g_Minigame.resultsScene = (MinigameResultsScene*)insertSceneTask(minigameHudGrandPrixRoulette, 2);
    }
}

u16 mm_Crc16(u8* data, u32 len) {
    u32 crc = 0;
    u32 byte;
    u32 i;
    s32 j;

    for (i = 0; i < len; i++) {
        byte = data[i];
        for (j = 0; j < 8; j++) {
            if ((crc ^ byte) & 1) {
                crc >>= 1;
                crc ^= 0x8408;
            } else {
                crc >>= 1;
            }
            byte >>= 1;
        }
    }
    return crc;
}

void mm_EncodeResultCode(u8* out, u8* raw, u8 seed, u8 key) {
    MinigameResultEntry rec;
    u32 count;
    BOOL grandPrix;
    u32 score;
    s16 charID;
    u32 bits;
    u32 reserved;
    u32 crc;
    u32 i;

    minigameBuildResultEntry(&rec);
    if (g_Minigame.grandPrixInd != 0) {
        score = rec.score;
        grandPrix = TRUE;
        count = RandomInt_Sim(1000);
    } else {
        score = rec.score;
        grandPrix = FALSE;
        count = rec.count;
    }
    if (score > 9999) {
        score = 9999;
    }
    if (count > 999) {
        count = 999;
    }
    charID = rec.charID;
    bits = seed;
    reserved = 0;
    raw[0] = grandPrix;
    raw[1] = score;
    raw[2] = score >> 8;
    raw[3] = count;
    raw[4] = count >> 8;
    raw[5] = charID;
    raw[6] = reserved;
    raw[7] = seed;
    crc = mm_Crc16(raw, 8);

    out[0] = key;
    out[1] = crc & 3;
    i = 2;
    do {
        out[i] = (crc >> i) & 1;
    } while (++i < 16);
    out[1] |= (bits & 1) << 2;
    i = 1;
    do {
        out[i * 2 + 1] |= ((bits >> i) & 1) << 1;
    } while (++i < 8);
    i = 0;
    do {
        out[i * 2 + 2] |= ((score >> (i * 2)) & 3) << 1;
    } while (++i < 7);
    out[1] |= grandPrix << 3;
    i = 0;
    do {
        out[i * 2 + 2] |= ((reserved >> i) & 1) << 3;
    } while (++i < 5);
    i = 0;
    do {
        out[i * 2 + 3] |= ((count >> (i * 2)) & 3) << 2;
    } while (++i < 5);
    out[12] |= (charID & 1) << 3;
    out[13] |= ((charID >> 1) & 3) << 2;
    out[14] |= ((charID >> 3) & 1) << 3;
    out[15] |= ((charID >> 4) & 3) << 2;
    i = 1;
    do {
        out[i] = resultCodeEncodeTable[out[0] % 9][out[i]];
    } while (++i < 16);
}

void mm_DrawResultCode(void) {
    MinigameHudScene* scene = (MinigameHudScene*)currentDrawingItem;
    u8 raw[8];
    u8 code[16];
    u32 i;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (g_Minigame.grandPrixInd != 0) {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_4) {
            removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
            removeCurrentDrawingItem();
            return;
        }
        if (g_GameLogic.gameStatus != GAME_STATUS_0x24) {
            removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
            removeCurrentDrawingItem();
            return;
        }
    } else {
        if (g_GameLogic.gameStatusStep == TRANSITION_CALCULATION_TYPE_3) {
            removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
            removeCurrentDrawingItem();
            return;
        }
        if (g_GameLogic.gameStatus != GAME_STATUS_MVP_END_GAME) {
            removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
            removeCurrentDrawingItem();
            return;
        }
    }
    if (g_Minigame.humanPlayerCount != 1) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    switch (scene->state) {
    case MINIGAME_RESULT_CODE_STATE_SETUP:
        addGraphicsElementToScene((DrawingSceneStruct*)scene, resultCodeRecords);
        if (g_Minigame.grandPrixInd != 0) {
            HUD_RECORD(scene, 0)->elementIndex = US_JP(0xBF, 0xBD);
            scene->_1E = 3;
        } else {
            HUD_RECORD(scene, 0)->elementIndex = US_JP(0xBE, 0xBC);
            scene->_1E = 7;
        }
        scene->_20 = RandomInt_Sim(0x100);
        scene->_22 = RandomInt_Sim(0x1A);
        scene->state = MINIGAME_RESULT_CODE_STATE_SHOW_CODE;
        // fallthrough
    case MINIGAME_RESULT_CODE_STATE_SHOW_CODE:
        mm_EncodeResultCode(code, raw, scene->_20, scene->_22);
        for (i = 0; i < 16; i++) {
            overrideUIPartTexture(scene, 2 + i, 1, US_JP(0xBD, 0xBB), code[i]);
            overrideUIPartTexture(scene, 2 + i, 2, US_JP(0xBD, 0xBB), code[i]);
        }
        scene->state = MINIGAME_RESULT_CODE_STATE_WAIT_REVEAL;
        break;
    case MINIGAME_RESULT_CODE_STATE_WAIT_REVEAL:
        if (g_GameLogic.gameStatusStep == scene->_1E) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 0)->frame = 0;
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            HUD_RECORD(scene, 1)->frame = 0;
            i = 0;
            do {
                HUD_RECORD_AT(scene, 2, i)->frame = 0;
                i++;
            } while (i < 16);
            scene->state = MINIGAME_RESULT_CODE_STATE_REVEALED;
        }
        break;
    case MINIGAME_RESULT_CODE_STATE_REVEALED:
        if (g_GameLogic.gameStatusStep != scene->_1E) {
            HUD_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
            HUD_RECORD(scene, 0)->frame = 20 << 16;
            HUD_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            scene->state = MINIGAME_RESULT_CODE_STATE_WAIT_REVEAL;
        }
        break;
    }
}
