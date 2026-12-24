#ifndef __GAME_MINIGAME_MINIGAME_FRAMEWORK_H_
#define __GAME_MINIGAME_MINIGAME_FRAMEWORK_H_

#include "mssbTypes.h"
#include "game/math/saturating_increment.h"
#include "main/system/video_rate.h"

// g_Minigame.winLossResult
typedef enum _MINIGAME_RESULT {
    MINIGAME_RESULT_NONE = 0,
    MINIGAME_RESULT_WIN = 1,
    MINIGAME_RESULT_LOSS = 2
} MINIGAME_RESULT;

// pauseControl._1D0: which menu is open. The solo and grand prix values pick the post-game menu's options.
typedef enum _MINIGAME_MENU_TYPE {
    MINIGAME_MENU_PAUSE = 9,
    MINIGAME_MENU_POST_SOLO = 10,
    MINIGAME_MENU_POST_SOLO_UNLOCKED = 11, // a new difficulty was unlocked
    MINIGAME_MENU_POST_NO_DIFFICULTY = 12, // multiplayer, or no difficulty is unlocked yet
    MINIGAME_MENU_PAUSE_GRAND_PRIX = 13,
    MINIGAME_MENU_POST_GRAND_PRIX = 14,
    MINIGAME_MENU_POST_GRAND_PRIX_LAST = 15, // after the last round
    MINIGAME_MENU_PAUSE_CHALLENGE = 16,
    TOY_FIELD_MENU_PAUSE = 17,
    TOY_FIELD_MENU_POST = 18
} MINIGAME_MENU_TYPE;

// Rounds in a grand prix. grandPrixRound counts the rounds started, so grandPrixRound >= this
// means the last round is being played.
#define GRAND_PRIX_ROUND_COUNT 6
// Each second of a minigame clock.
#define MINIGAME_FRAMES_PER_SECOND FRAMES_PER_SECOND
// Row 4 of the per-difficulty tables (time limits, inning limits, big plant times). Multiplayer games use it.
#define MINIGAME_TABLE_ROW_MULTIPLAYER 4
#define MINIGAME_SCORE_ROW_COUNT 5
#define MINIGAME_CHAR_TAKEN (-3) // selectSlots[].charID: another slot has this character, pick again

// g_Minigame.helpMenuResult
typedef enum _MINIGAME_HELP_RESULT {
    MINIGAME_HELP_RESULT_NONE = 0,
    MINIGAME_HELP_RESULT_START = 1,
    MINIGAME_HELP_RESULT_BACK = 2
} MINIGAME_HELP_RESULT;

// g_Minigame.helpPageMode
typedef enum _MINIGAME_HELP_MODE {
    MINIGAME_HELP_MODE_CHALLENGE = 0,
    MINIGAME_HELP_MODE_SOLO = 1,
    MINIGAME_HELP_MODE_MULTIPLAYER = 2
} MINIGAME_HELP_MODE;

// pauseControl._1D4 in minigamePauseHelpUpdate
typedef enum _MINIGAME_PAUSE_HELP_STAGE {
    MINIGAME_PAUSE_HELP_STAGE_INIT = 0,
    MINIGAME_PAUSE_HELP_STAGE_MENU_CLOSING = 1,
    MINIGAME_PAUSE_HELP_STAGE_SPAWN = 2, // the HUD creates its help scene in this frame
    MINIGAME_PAUSE_HELP_STAGE_OPENING = 3,
    MINIGAME_PAUSE_HELP_STAGE_OPEN = 4,
    MINIGAME_PAUSE_HELP_STAGE_CLOSING = 5
} MINIGAME_PAUSE_HELP_STAGE;

// values of minigamePauseMenuActions
typedef enum _MINIGAME_PAUSE_ACTION {
    MINIGAME_PAUSE_ACTION_RESUME = 0,
    MINIGAME_PAUSE_ACTION_RETRY = 1,
    MINIGAME_PAUSE_ACTION_HELP_PAGES = 2,
    MINIGAME_PAUSE_ACTION_HELP_BANNER = 3,
    MINIGAME_PAUSE_ACTION_MINIGAME_SELECT = 4,
    MINIGAME_PAUSE_ACTION_QUIT = 5
} MINIGAME_PAUSE_ACTION;

// values of postMinigameMenuActions
typedef enum _POST_MINIGAME_ACTION {
    POST_MINIGAME_ACTION_RETRY = 0,
    POST_MINIGAME_ACTION_CHARACTER_SELECT = 1,
    POST_MINIGAME_ACTION_DIFFICULTY_SELECT = 2,
    POST_MINIGAME_ACTION_MINIGAME_SELECT = 3,
    POST_MINIGAME_ACTION_QUIT = 4,
    POST_MINIGAME_ACTION_NEXT_DIFFICULTY = 5
} POST_MINIGAME_ACTION;

// mode of minigame_rankPlayers
typedef enum _MINIGAME_RANK_BY {
    MINIGAME_RANK_BY_POINTS = 0,
    MINIGAME_RANK_BY_GRAND_PRIX_TOTAL = 1,
    MINIGAME_RANK_BY_GRAND_PRIX_PREV_TOTAL = 2
} MINIGAME_RANK_BY;

// g_GameLogic.gameStatusStep in minigameStartSwitcher (the intro before the first pitch)
typedef enum _MINIGAME_START_STEP {
    MINIGAME_START_STEP_SCENE_START = 0,
    MINIGAME_START_STEP_WAIT_CHAR_LOAD = 1,
    MINIGAME_START_STEP_WAIT_ANIM_BANKS = 2,
    MINIGAME_START_STEP_WAIT_PLAYER_SOUND = 3,
    // 4 is never set
    MINIGAME_START_STEP_INTRO_BEGIN = 5,
    MINIGAME_START_STEP_INTRO_WAIT = 6,
    MINIGAME_START_STEP_INTRO_FADE_OUT = 7,
    MINIGAME_START_STEP_GAME_START = 8,
} MINIGAME_START_STEP;

// g_GameLogic.gameStatusStep in minigameEndSwitcher (after the last inning or a grand prix round)
typedef enum _MINIGAME_END_STEP {
    MINIGAME_END_STEP_START = 0, // fades in; awards coins when not an exhibition, else checks for a new record and unlocks
    MINIGAME_END_STEP_SHOW_RESULTS_START = 1,
    MINIGAME_END_STEP_RESULTS_WAIT = 2,
    MINIGAME_END_STEP_SAVE = 3,
    MINIGAME_END_STEP_AFTER_SAVE = 4,
    MINIGAME_END_STEP_DIFFICULTY_UNLOCKED = 5,
    MINIGAME_END_STEP_GRAND_PRIX_UNLOCKED = 6,
    MINIGAME_END_STEP_HIDDEN_SCREEN = 7, // entered with Z, Y and B held; after 30 frames, a new B press goes back to RESULTS_WAIT
    MINIGAME_END_STEP_NEXT_SCREEN = 8, // picks the next game status
    MINIGAME_END_STEP_CHALLENGE_PORTRAIT = 9,
    MINIGAME_END_STEP_CHALLENGE_EXIT = 10,
} MINIGAME_END_STEP;

/* What the framework reads of the scene in g_Minigame.resultsScene: MinigameResultsHudScene after a game, MinigameGrandPrixRouletteScene
 * between grand prix rounds. */
typedef struct _MinigameResultsScene {
    /*0x00*/ u8 _00[0x18];
    /*0x18*/ u16 holdReached;        // results: 1 once the numbers have finished
    union {
        /*0x1A*/ u16 closeRequested; // results: set to 1 when the player continues
        /*0x1A*/ u16 rouletteDone;   // roulette: 1 once it has finished
    };
} MinigameResultsScene;

typedef struct {
    s32 score;
    s16 count;
    s16 charID;
} MinigameResultEntry;

typedef struct {
    s16 vals[6];
    u8 bytes[6];
    u8 placeRank;
    u8 extra;
    u8 charID;
} MiniGrandPrixScoreInput;

// The saved minigame records. scores[0] is Toy Field, 1 to 6 are the minigames by MINI_GAME_ID, 7 is the Grand Prix; the best comes first.
typedef struct {
    MinigameResultEntry scores[8][5];
    MiniGrandPrixScoreInput grandPrixBest[NUM_BASE_CHARACTERS];
    s8 grandPrixBestPlace[NUM_BASE_CHARACTERS];
    u8 _420[0x34];
} MinigameRecords;
// Typed view of the same block that save.h declares as a byte array; keep both.
extern MinigameRecords g_MinigameRecords;

void minigameSimulation(void);
void minigames_init(void);
void minigames_0x1B(void);
void minigames_0x25(void);
void minigames_setupChallengeRoster(void);
void minigames_startStadiumLoad(void);
BOOL minigames_isStadiumLoading(void);
void minigameQueueHudEvent(E(u8, MINIGAME_HUD_EVENT) eventType, s16 delayFrames);
void toyFieldStadiumLoad(void);
void minigameSelectSwitcher(void);
void minigameSelectMenuUpdate(void);
void toyFieldCharSelectSwitcher(void);
void minigameCharSelectUpdate(void);
void minigameCharLoadQueueUpdate(void);
void minigameCharSelectReset(void);
void minigames_fillRoster(void);
void minigames_loadCharStats(int slot, int charID);
void minigames_pickOpponentsAndLoadStats(void);
void minigameReadySwitcher(void);
void minigameHelpMenuUpdate(void);
void minigameBackToCharSelect(void);
void minigameStartSwitcher(void);
void minigames_0x23(void);
void minigames_shufflePlayOrder(void);
void minigameEndSwitcher(void);
void minigameEndHook(void);
void minigameBuildResultEntry(MinigameResultEntry* out);
MinigameResultEntry* minigameGetScoreTable(void);
int minigameGetScoreRank(MinigameResultEntry* entry);
void minigameUpdateHighScores(void);
void minigameResultsSwitcher(void);
void postMinigame(void);
void postMinigameMenuUpdate(void);
BOOL checkForPauses(void);
void minigamePause(void);
void minigamePauseMenuUpdate(void);
void minigamePauseHelpUpdate(void);
u32 minigame_checkIfAIInputIs_Algorithmic_Or_ControllerBased(s8);
u32 minigame_getCcsAIControlledInd(s8 player);
u32 minigame_getAiInputInd(s8);
u32 minigame_getAIDrivenInputInd(s8 player);
int minigame_compareDisplayedPoints(const void* a, const void* b);
int minigame_getLeadingPlayer(void);
BOOL minigame_displayedPointsAllTied(void);
u32 minigame_pointsAllTied(void);
int minigame_comparePoints(const void* a, const void* b);
int minigame_compareGrandPrixTotals(const void* a, const void* b);
int minigame_compareGrandPrixPrevTotals(const void* a, const void* b);
void minigame_rankPlayers(u8 (*order)[2], int mode); // mode: MINIGAME_RANK_BY
BOOL minigame_grandPrixHasPlayed(u32 mode);
void minigameStartGrandPrix(void);
void minigames_0x28(void);
void minigameGrandPrixNextRound(void);
void minigameFillGrandPrixScoreInput(MiniGrandPrixScoreInput* input);
void minigames_0x26(void);
void minigames_0x27(void);
void minigameGrandPrixCheckWin(void);
void minigameAwardCoins(void);
void minigame_playItemSpawnSfx(void);

// g_GameLogic.gameStatusStep in minigameSelectSwitcher
typedef enum _MINIGAME_SELECT_STEP {
    MINIGAME_SELECT_STEP_FADE_IN_START = 0,
    MINIGAME_SELECT_STEP_WAIT_FADE_IN = 1,
    MINIGAME_SELECT_STEP_MENU = 2,
    MINIGAME_SELECT_STEP_WAIT_CONFIRM = 3, // a game was picked; wait for its menu to close
    MINIGAME_SELECT_STEP_CONFIRM = 4,
    MINIGAME_SELECT_STEP_EXIT_PROMPT = 5, // B was pressed; exitMenu_main asks whether to leave
    MINIGAME_SELECT_STEP_FADE_OUT = 6,
    MINIGAME_SELECT_STEP_LEAVE = 7,
} MINIGAME_SELECT_STEP;

// g_GameLogic.gameStatusStep in toyFieldCharSelectSwitcher
typedef enum _TOY_FIELD_CHAR_SELECT_STEP {
    TOY_FIELD_CHAR_SELECT_STEP_SETUP = 0,
    TOY_FIELD_CHAR_SELECT_STEP_FADE_IN = 1,
    TOY_FIELD_CHAR_SELECT_STEP_PICK = 2, // minigameCharSelectUpdate runs here
    TOY_FIELD_CHAR_SELECT_STEP_EXIT_PROMPT = 3, // toy field only
    TOY_FIELD_CHAR_SELECT_STEP_BACK_FADE_OUT = 4,
    TOY_FIELD_CHAR_SELECT_STEP_EXIT_TO_MENU = 5, // toy field only
    TOY_FIELD_CHAR_SELECT_STEP_START_FADE_OUT = 6,
    TOY_FIELD_CHAR_SELECT_STEP_START = 7,
} TOY_FIELD_CHAR_SELECT_STEP;

// g_GameLogic.gameStatusStep in minigameReadySwitcher (before a minigame starts)
typedef enum _MINIGAME_READY_STEP {
    MINIGAME_READY_STEP_SETUP = 0,
    MINIGAME_READY_STEP_LOAD_UI = 1,
    MINIGAME_READY_STEP_LOAD_SOUND = 2, // a retry goes back to this step, then to HELP_RESULT
    MINIGAME_READY_STEP_LOAD_STADIUM_SOUND = 3,
    MINIGAME_READY_STEP_ALLOC_ANIM_BANKS = 4, // falls through to STADIUM_SETUP
    MINIGAME_READY_STEP_STADIUM_SETUP = 5,
    MINIGAME_READY_STEP_WAIT_STADIUM = 6,
    MINIGAME_READY_STEP_LOAD_STADIUM_UI = 7,
    MINIGAME_READY_STEP_HELP_RESULT = 8, // the help menu is open; waits for a START or BACK result
    MINIGAME_READY_STEP_START_GAME = 9, // fade out done; starts the game
    MINIGAME_READY_STEP_BACK_FADE_OUT = 10,
    MINIGAME_READY_STEP_BACK_TO_CHAR_SELECT = 11,
} MINIGAME_READY_STEP;

// g_GameLogic.gameStatusStep in minigameResultsSwitcher (the results screen and the post-game menu)

typedef enum _MINIGAME_RESULTS_STEP {
    MINIGAME_RESULTS_STEP_START = 0,
    MINIGAME_RESULTS_STEP_WAIT_SCENE = 1, // grand prix only; waits until the results scene's _18 is set
    MINIGAME_RESULTS_STEP_SHOW = 2,
    MINIGAME_RESULTS_STEP_HIDDEN_SCREEN = 3, // entered with Z, Y and B held; after 30 frames, a new B press goes back to SHOW
    MINIGAME_RESULTS_STEP_CLOSE_SCENE = 4,
    MINIGAME_RESULTS_STEP_WAIT_BEFORE_PROMPT = 5,
    MINIGAME_RESULTS_STEP_PRESS_TO_CONTINUE = 6,
    MINIGAME_RESULTS_STEP_SAVE = 7,
    MINIGAME_RESULTS_STEP_PREPARE_POST_MENU = 8,
    MINIGAME_RESULTS_STEP_WAIT_BEFORE_POST_MENU = 9,
    MINIGAME_RESULTS_STEP_POST_MENU = 10,
} MINIGAME_RESULTS_STEP;

// g_GameLogic.gameStatusStep in minigames_0x26 (points after a grand prix round)
typedef enum _MINIGAME_GRAND_PRIX_TALLY_STEP {
    MINIGAME_GRAND_PRIX_TALLY_STEP_ADD_POINTS = 0, // adds the round's points to the totals and ranks the players
    MINIGAME_GRAND_PRIX_TALLY_STEP_WAIT_FIRST_PAGE = 1, // step 1 frame 0 inserts minigame_pointsTally (HUD); waits 120 frames
    MINIGAME_GRAND_PRIX_TALLY_STEP_FIRST_PAGE = 2, // up to 1800 frames, or a press of A or START
    MINIGAME_GRAND_PRIX_TALLY_STEP_WAIT_SECOND_PAGE = 3, // waits 120 frames
    MINIGAME_GRAND_PRIX_TALLY_STEP_SECOND_PAGE = 4, // up to 1800 frames, or a press of A or START
    MINIGAME_GRAND_PRIX_TALLY_STEP_FADE_OUT = 5, // the fade starts only when grandPrixRound reaches GRAND_PRIX_ROUND_COUNT
    MINIGAME_GRAND_PRIX_TALLY_STEP_WAIT_BEFORE_NEXT = 6,
    MINIGAME_GRAND_PRIX_TALLY_STEP_NEXT_SCREEN = 7, // the final results after the last round, else the post-game menu
} MINIGAME_GRAND_PRIX_TALLY_STEP;

// g_GameLogic.gameStatusStep in minigames_0x27 (the grand prix final results)
typedef enum _MINIGAME_GRAND_PRIX_FINAL_STEP {
    MINIGAME_GRAND_PRIX_FINAL_STEP_SETUP = 0,
    MINIGAME_GRAND_PRIX_FINAL_STEP_FADE_IN = 1, // leaves after 300 frames
    MINIGAME_GRAND_PRIX_FINAL_STEP_WAIT_PRESS = 2, // leaves only on a press of A or START
    MINIGAME_GRAND_PRIX_FINAL_STEP_ADVANCE = 6,
    MINIGAME_GRAND_PRIX_FINAL_STEP_WAIT_BEFORE_END = 7,
    MINIGAME_GRAND_PRIX_FINAL_STEP_END = 8,
} MINIGAME_GRAND_PRIX_FINAL_STEP;

extern f32 bOD_bB_maxMovement[4];
extern s16 bODPowerThresholdsForVertAngles[6];
extern s16 bOD_hitVertAngleRanges[7][2];

#endif // !__GAME_MINIGAME_MINIGAME_FRAMEWORK_H_
