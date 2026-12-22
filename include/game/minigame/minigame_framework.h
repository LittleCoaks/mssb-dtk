#ifndef __GAME_MINIGAME_MINIGAME_FRAMEWORK_H_
#define __GAME_MINIGAME_MINIGAME_FRAMEWORK_H_

#include "mssbTypes.h"
#include "game/math/saturating_increment.h"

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
// The game runs at 60 frames per second.
#define MINIGAME_FRAMES_PER_SECOND 60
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

// Results of exitMenu_main (match_setup/match_end.c), the "quit?" prompt. Its own header is outside the minigame folder.
typedef enum _MINIGAME_EXIT_PROMPT_RESULT {
    MINIGAME_EXIT_PROMPT_CONFIRM = 1, // leave
    MINIGAME_EXIT_PROMPT_CANCEL = 2   // stay
} MINIGAME_EXIT_PROMPT_RESULT;

typedef struct _MinigameResultsScene {
    u8 _00[0x18];
    u16 _18;
    u16 _1A;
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
    MiniGrandPrixScoreInput grandPrixBest[32];
    s8 grandPrixBestPlace[32];
    u8 _420[0x34];
} MinigameRecords;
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
u32 AI_getPort(s8);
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

#endif // !__GAME_MINIGAME_MINIGAME_FRAMEWORK_H_
