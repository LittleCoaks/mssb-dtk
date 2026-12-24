#ifndef __GAME_MINIGAME_MINIGAME_TYPES_H_
#define __GAME_MINIGAME_MINIGAME_TYPES_H_

// State shared by the minigames: MiniGameStruct (g_Minigame) and its enums.
// The structs of one minigame are in that minigame's header.

#include "mssbTypes.h"
#include "game/math/vectors.h"
#include "game/minigame/barrel_batter.h"
#include "game/minigame/chain_chomp_sprint.h"
#include "game/minigame/minigame_powerup.h"
#include "game/minigame/piranha_panic.h"
#include "game/minigame/star_dash.h"
#include "game/minigame/wall_ball.h"
#include "main/system/input_types.h"
#include "game/minigame/toy_field.h"

#define MINIGAME_PLAYER_COUNT 4

typedef struct _MiniGameControlStruct {
    /*0x000*/ s8 characterIndex[MINIGAME_PLAYER_COUNT];
    /*0x004*/ u8 _4;
    /*0x005*/ u8 _5;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ u8 _9;
    /*0x00A*/ u8 _A;
    /*0x00B*/ u8 _B;
    /*0x00C*/ u8 aiControlledInd[MINIGAME_PLAYER_COUNT];
    /*0x010*/ u8 aIStrength[6];
} MiniGameControlStruct; // size: 0x16

/* Per-slot entry of the minigame selection screens, 9 bytes each, at
 * MiniGameStruct+0x19E8; charID is a CHAR_ID, -1 for an empty slot. */
typedef struct _MinigameSelectSlot {
    /*0x00*/ s8 charID;
    /*0x01*/ s8 confirmedInd; // the player locked in this character
    /*0x02*/ s8 loadedCharID; // character whose model is loaded, CHAR_ID_NONE if none
    /*0x03*/ s8 pendingCharID; // character being loaded, CHAR_ID_NONE if none
    /*0x04*/ s8 loadedHandedness; // FieldingArm * 2 + BattingStance of the loaded model
    /*0x05*/ s8 wantedHandedness;
    /*0x06*/ s8 onBottomControlInd; // cursor is on a bottom control instead of a character
    /*0x07*/ s8 charReadyInd; // the displayed model matches charID
    /*0x08*/ s8 charReadyPrevInd; // charReadyInd of the previous frame
} MinigameSelectSlot; // size: 0x9

/* MiniGameStruct+0x18CC..0x1903 (MiniGameControlStruct[2] and the three
 * index arrays after it), laid out as the per-player [4] arrays the code
 * actually indexes. */
typedef struct _MinigamePlayerSlots {
    /*0x000*/ s8 characterIndex[MINIGAME_PLAYER_COUNT];
    /*0x004*/ u8 charID[MINIGAME_PLAYER_COUNT]; // CharID of each participant's character, 0xFF = none
    /*0x008*/ u8 superstarBoostInd[MINIGAME_PLAYER_COUNT]; // stats boosted by superstarStatBonus
    /*0x00C*/ E(u8, BOOL) aiControlledInd[MINIGAME_PLAYER_COUNT];
    /*0x010*/ u8 aiStrength[MINIGAME_PLAYER_COUNT];
    /*0x014*/ s8 playOrder[MINIGAME_PLAYER_COUNT]; // shuffled participant order
    /*0x018*/ s8 shufflePool[MINIGAME_PLAYER_COUNT]; // slots not picked yet while the order is shuffled, -1 = picked
    /*0x01C*/ u8 rank[MINIGAME_PLAYER_COUNT]; // 1 = first, ties share a rank
    /*0x020*/ u8 rankCopy[MINIGAME_PLAYER_COUNT]; // rank as computed when the minigame ended
    /*0x024*/ u8 batterInd[MINIGAME_PLAYER_COUNT]; // slot is currently batting
    /*0x028*/ s8 participantSlot[MINIGAME_PLAYER_COUNT]; // player slot of the n-th participant (toy field: [0] pitcher, [1..2] fielders)
    /*0x02C*/ s8 fielderIndex[4];
    /*0x030*/ s8 runnerPlayerIndex[4]; // player slot of each runner
    /*0x034*/ s8 playerRunnerIndex[4]; // runner index of each player slot
} MinigamePlayerSlots; // size: 0x38

/*None	0
BobOmbDerby	1
WallBall	2
BarrelBatter	3
ChainChompSprint	4
PiranhaPanic	5
StarDash	6
MarioGrandPrix	7	*/

typedef enum _MINI_GAME_ID {
    MINI_GAME_ID_NONE = 0,
    MINI_GAME_ID_BOBOMB_DERBY = 1,
    MINI_GAME_ID_WALLBALL = 2,
    MINI_GAME_ID_BARREL_BATTER = 3,
    MINI_GAME_ID_CHAINCHOMP_SPRINT = 4,
    MINI_GAME_ID_PIRANHA_PANIC = 5,
    MINI_GAME_ID_STAR_DASH = 6,
    MINI_GAME_ID_MARIO_GRAND_PRIX = 7
} MINI_GAME_ID;

/*multiplayer/ChallengeEasy	0
ChallengeNormal	1
challengeHard	2
soloNonChallenge	3	*/
typedef enum _MINIGAME_DIFFICULTY {
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_EASY = 0,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_NORMAL = 1,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD = 2,
    MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE = 3
} MINIGAME_DIFFICULTY;

// g_Minigame.turnOverStatus
typedef enum _MINIGAME_TURN_STATUS {
    MINIGAME_TURN_STATUS_PLAYING = 0,
    MINIGAME_TURN_STATUS_JUST_ENDED = 1,
    MINIGAME_TURN_STATUS_COUNTDOWN = 2 // the end-of-turn countdown is running
} MINIGAME_TURN_STATUS;

// event banners queued with minigameQueueHudEvent
typedef enum _MINIGAME_HUD_EVENT {
    MINIGAME_HUD_EVENT_NONE = 0,
    MINIGAME_HUD_EVENT_GOAL_REACHED = 1,
    MINIGAME_HUD_EVENT_START = 2,
    MINIGAME_HUD_EVENT_TIME_UP = 3,
    MINIGAME_HUD_EVENT_NEW_ROUND = 4 // also shows the round number
} MINIGAME_HUD_EVENT;

// g_Minigame.charSelectState
typedef enum _MINIGAME_CHAR_SELECT_STATE {
    MINIGAME_CHAR_SELECT_STATE_PICK_CHARACTERS = 0,
    MINIGAME_CHAR_SELECT_STATE_OPPONENT_COUNT = 1, // how many CPU opponents to add
    MINIGAME_CHAR_SELECT_STATE_ADD_OPPONENTS = 2,
    MINIGAME_CHAR_SELECT_STATE_PICK_OPPONENTS = 3, // pick the CPU opponents' characters
    MINIGAME_CHAR_SELECT_STATE_OPPONENT_STRENGTH = 4,
    MINIGAME_CHAR_SELECT_STATE_DIFFICULTY = 5,
    MINIGAME_CHAR_SELECT_STATE_ADD_OPPONENTS_RANDOM = 6, // reached from the difficulty menu and in a grand prix
    MINIGAME_CHAR_SELECT_STATE_DONE = 7,
    MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM = 8 // the opponents are picked by the game
} MINIGAME_CHAR_SELECT_STATE;

// g_Minigame.selectSlotState
typedef enum _MINIGAME_SLOT_STATE {
    MINIGAME_SLOT_STATE_EMPTY = -1,
    MINIGAME_SLOT_STATE_HUMAN = 0,
    MINIGAME_SLOT_STATE_CPU = 1
} MINIGAME_SLOT_STATE;

// g_Minigame.endSequencePhase: the end-of-minigame sequence. Set in minigame_framework.c, toy_field.c and animation_dispatch.c.
typedef enum _END_SEQUENCE_PHASE {
    END_SEQUENCE_PHASE_IDLE = 0,
    END_SEQUENCE_PHASE_SWITCHER_START = 1,   // minigameEndSwitcher starts
    END_SEQUENCE_PHASE_RESULTS_START = 2,    // set in MINIGAME_END_STEP_SHOW_RESULTS_START


    END_SEQUENCE_PHASE_ANIMATIONS = 3,       // the end animations are playing (animation_dispatch.c)
} END_SEQUENCE_PHASE;

typedef struct _MiniGameStruct {
    /*0x000*/ PPSpawner pP_spawners[3];
    /*0x0A8*/ union {
        PPProjectile pP_projectiles[40];
        SDFireBarFlame sD_fireBarFlames[40]; // 10 flames per fire bar
    };
    /*0x6E8*/ VecXYZ sD_starPos;
    /*0x6F4*/ VecXYZ sD_starPath[3];
    /*0x718*/ u8 _718[12];
    /*0x724*/ s16 sD_starFrames;
    /*0x726*/ s16 sD_starPathFrames;
    /*0x728*/ s16 sD_starPathDuration;
    /*0x72A*/ E(u8, BOOL) sD_starActiveInd;
    /*0x72B*/ u8 sD_starBounces;
    /*0x72C*/ WallBallWall wallBallWalls[7];
    /*0x860*/ BB_barrelStruct barrels[15];
    /*0xB6C*/ SDCoinBag sD_coinBag;
    /*0xBB0*/ SDThwomp sD_thwomps[4];
    /*0xCB0*/ MinigamePowerupStruct powerup;
    /* Pool of the coins of Toy Field, Wall Ball, Chain Chomp Sprint and Star Dash
     * and of the balls of Piranha Panic. */
    /*0xCD0*/ union {
        VecXYZ coinPos[100];
        VecXYZ pP_ballPos[50];
    };
    /*0x1180*/ union {
        VecXYZ coinVelocity[100];
        VecXYZ pP_ballVelocity[50];
    };
    /*0x1630*/ f32 coinBasePathPos[100]; // Chain Chomp Sprint
    /*0x17C0*/ u32 minigameElapsedFrames;
    /*0x17C4*/ u32 minigameFramesRemaining;
    /*0x17C8*/ union {
        s16 coinFrameCounter[100];
        s16 pP_ballFrames[50];
    };
    /*0x1890*/ s16 miniGameCurrentPoints[MINIGAME_PLAYER_COUNT];
    /*0x1898*/ s16 miniGameLatestPoints[MINIGAME_PLAYER_COUNT];
    /*0x18A0*/ u16 bOD_fireworkBurstCount;
    /*0x18A2*/ union {
        struct {
            /*0x18A2*/ s16 bB_bombBarrelHitInd_bOD_hrYaw;
            /*0x18A4*/ s16 bB_bombBarrelID_bOD_hrPitch;
        };
        s16 ccsSpecialItemFrames[2]; // Chain Chomp Sprint: elapsed-frame thresholds
        s16 charSelectOpponentSlot; // character select: opponent slot whose AI strength is being chosen, -1 = none
    };
    /*0x18A6*/ s16 bOD_fireworksTimer;
    /*0x18A8*/ s16 bODControllerInputAllowedInd;
    /*0x18AA*/ s16 framesSincePanelHit;
    /*0x18AC*/ u8 pad12[12];
    /*0x18B8*/ s16 toyField_slotSpinFrames;
    /*0x18BA*/ s16 toyField_slotResultFrames;
    /*0x18BC*/ s16 minigamePoints_current_Latest[MINIGAME_PLAYER_COUNT][2];
    /*0x18CC*/ union {
        struct {
            /*0x18CC*/ MiniGameControlStruct minigameControlStruct[2];
            /*0x18F8*/ u8 minigameFielderIndex[4];
            /*0x18FC*/ u8 runnerPlayerIndexU8[4]; // u8 view of playerSlots.runnerPlayerIndex
            /*0x1900*/ u8 playerRunnerIndexU8[4]; // u8 view of playerSlots.playerRunnerIndex
        };
        MinigamePlayerSlots playerSlots;
    };
    /*0x1904*/ s8 minigamePlayerSelectedOrder; // -1 when no player is selected
    /*0x1905*/ s8 rosterID;
    /*0x1906*/ u8 miniGameNumberOfParticipants;
    /*0x1907*/ u8 humanPlayerCount;
    /*0x1908*/ s8 soloPlayerSlot;
    /*0x1909*/ u8 multiPlayerInd;
    /*0x190A*/ u8 challengeModeInd;
    /*0x190B*/ E(u8, MINIGAME_TURN_STATUS) turnOverStatus;
    /*0x190C*/ u8 turnNumberWithinRound;
    /*0x190D*/ u8 toyField_maxOuts;
    /*0x190E*/ u8 _190E; // only ever set to 0
    /*0x190F*/ u8 toyField_turnsThisRound;
    /*0x1910*/ u8 toyField_outsRemaining;
    /*0x1911*/ u8 _1911; // set on the first turn of a round, never read
    /*0x1912*/ u8 batterTurnOverInd; // the next pitch goes to the next batter, or the game ends
    /*0x1913*/ u8 _1913;
    /*0x1914*/ u8 toyField_runnerOnHome;
    /*0x1915*/ u8 toyField_runnerOnFirst;
    /*0x1916*/ u8 toyField_runnerOnSecond;
    /*0x1917*/ u8 toyField_runnerOnThird;
    /*0x1918*/ u8 toyField_prevRunnerOn[4]; // toyField_runnerOn* at the start of the turn
    /*0x191C*/ s8 toyField_runnerBase0;
    /*0x191D*/ s8 toyField_runnerBase1;
    /*0x191E*/ s8 toyField_runnerBase2;
    /*0x191F*/ s8 toyField_runnerBase3;
    /*0x1920*/ E(u8, TOY_FIELD_RESULT) toyField_turnResult; // the result points are given for: ballResult, or a walk, strikeout or full set of panels
    /*0x1921*/ u8 toyField_runsScored;
    /*0x1922*/ u8 activeFielderSlot;
    /*0x1923*/ u8 minigameRelatedIndex;
    /*0x1924*/ u8 runnerNum;
    /*0x1925*/ u8 _1925; // bases drawn on the diamond map, never read
    /*0x1926*/ u8 toyField_firstPanelHitCode;
    /*0x1927*/ E(u8, TOY_FIELD_REEL_STATE) toyField_reelState[3]; // slot machine reels: 0 spinning, 1 slowing, 2 stopping, 3 stopped
    /*0x192A*/ u8 toyField_reelPos[3]; // symbol index 0..6 shown on each reel
    /*0x192D*/ E(u8, TOY_FIELD_SLOT_EVENT) toyField_slotEvent; // event awarded by the slot machine
    /*0x192E*/ u8 toyField_reelTarget[3]; // symbol each reel stops on
    /*0x1931*/ E(u8, TOY_FIELD_REEL_HUD_STAGE) toyField_reelHudStage[3];
    /*0x1934*/ u8 toyField_slotStage; // 0 spinning, 2 apply the event, 3 applied
    /*0x1935*/ union {
        struct {
            /*0x1935*/ s8 toyField_eventActor;
            /*0x1936*/ s8 toyField_eventVictim;
        };
        s8 toyField_eventPlayers[4];
    };
    /*0x1939*/ u8 toyField_coinsRemaining;
    /*0x193A*/ union {
        u8 coinState[100];
        E(u8, PP_BALL_STATE) pP_ballState[100];
    };
    /*0x199E*/ u8 toyField_coinLifetimeRow;
    /*0x199F*/ u8 panelHitInd;
    /*0x19A0*/ u8 toyField_pointsCountingInd; // displayed points are still counting down
    /*0x19A1*/ u8 _19A1;
    /*0x19A2*/ u8 toyField_basesLoadedTurns; // turns left of the bases loaded event
    /*0x19A3*/ u8 _19A3;
    /*0x19A4*/ bool TF_ballDespawnedInd;
    /*0x19A5*/ u8 toyField_walkupAnimPendingInd;
    /*0x19A6*/ u8 toyField_allHitsTurns; // turns left of the event that replaces every panel by a hit
    /*0x19A7*/ u8 _19A7; // set from minigameStartSwitcher, never read
    /*0x19A8*/ u8 challenge_minigame_haven_tWonYetIndicator;
    /*0x19A9*/ E(u8, END_SEQUENCE_PHASE) endSequencePhase;
    /*0x19AA*/ u8 newRecordInd;
    /*0x19AB*/ u8 charSoundGroupsLoadedInd;
    /*0x19AC*/ f32 lastKnownBallPosX;
    /*0x19B0*/ f32 lastKnownBallPosZ;
    /*0x19B4*/ s16 toyField_selectedTurns;
    /*0x19B6*/ s16 toyField_turnNumber;
    /*0x19B8*/ s16 TF_framesSinceHittingPanel;
    /*0x19BA*/ s16 toyField_allPanelsBonusFrames;
    /*0x19BC*/ s16 toyField_framesSinceTurnEndText;
    /*0x19BE*/ u8 toyField_roleRecord[MINIGAME_PLAYER_COUNT][2]; // per player: [0] last role, [1] turns in a row in it
    /*0x19C6*/ u8 toyField_turnPlayer;
    /*0x19C7*/ u8 toyField_newBatterInd; // the batter's actor has to be loaded
    /*0x19C8*/ u8 toyField_bouncePanelResult;
    /*0x19C9*/ E(u8, TOY_FIELD_RESULT) toyField_ballResult; // what the batted ball did
    /*0x19CA*/ u8 toyField_next_CoinsX2_TurnNumber;
    /*0x19CB*/ u8 toyField_pointMultiplier;
    /*0x19CC*/ u8 toyfield_waitFor_CoinsX2_AnimationToEnd;
    /*0x19CD*/ u8 toyField_runsAwardState; // 1 award the points, 2 awarded, 3 banner finished
    /*0x19CE*/ u8 toyField_allPanelsBonusState; // 0 none, 1..2 awarding, 3 done
    /*0x19CF*/ u8 toyField_allPanelsHitFrames;
    /*0x19D0*/ u8 toyField_turnPlayerRunsHomeInd;
    /*0x19D1*/ u8 _19D1;
    /*0x19D2*/ u16 charChangeFrames[MINIGAME_PLAYER_COUNT]; // frames since each slot's cursor last changed character
    /*0x19DA*/ E(s8, MINIGAME_SLOT_STATE) selectSlotState[MINIGAME_PLAYER_COUNT];
    /*0x19DE*/ E(u8, MINIGAME_CHAR_SELECT_STATE) charSelectState;
    /*0x19DF*/ u8 nextGameStatus;
    /*0x19E0*/ u8 charReselectInd;
    /*0x19E1*/ u8 selectMenuCursor;
    /*0x19E2*/ u8 _19E2; // only ever set to 0
    /*0x19E3*/ u8 extraOpponentCursor;
    /*0x19E4*/ u8 selectedDifficulty;
    /*0x19E5*/ u8 _19E5;
    /*0x19E6*/ u8 targetParticipantCount;
    /*0x19E7*/ u8 joinedPlayerCount;
    /*0x19E8*/ MinigameSelectSlot selectSlots[MINIGAME_PLAYER_COUNT];
    /*0x1A0C*/ s8 charLoadSlot;
    /*0x1A0D*/ u8 minExtraOpponents;
    /*0x1A0E*/ u8 maxExtraOpponents;
    /*0x1A0F*/ s8 charLoadQueue[MINIGAME_PLAYER_COUNT]; // slots waiting for their character model, -1 = empty
    /*0x1A13*/ u8 charLoadPending[MINIGAME_PLAYER_COUNT];
    /*0x1A17*/ u8 battingHandedness[MINIGAME_PLAYER_COUNT];
    /*0x1A1B*/ u8 charLoadStartedInd;
    /*0x1A1C*/ u8 menuMusicStartedInd;
    /*0x1A1D*/ u8 helpMenuResult; // MINIGAME_HELP_RESULT
    /*0x1A1E*/ u8 helpPage;
    /*0x1A1F*/ u8 helpPageDelay;
    /*0x1A20*/ u8 helpPageMode; // MINIGAME_HELP_MODE
    /*0x1A21*/ u8 helpPageCount;
    /*0x1A22*/ u8 helpPageDirLeft;
    /*0x1A23*/ u8 toyField_settingsRow;
    /*0x1A24*/ u8 toyField_inningOptions[2]; // [0] = innings option, inningLimit = [0] * 2 + 1
    /*0x1A26*/ s16 pointsReqToWin_challenge;
    /*0x1A28*/ s16 hudEventDelayFrames;
    /*0x1A2A*/ E(u8, MINI_GAME_ID) GameMode_MiniGame;
    /*0x1A2B*/ E(u8, MINIGAME_DIFFICULTY) soloMinigameDifficulty;
    /*0x1A2C*/ s8 loadedStadiumID;
    /*0x1A2D*/ u8 miniGameTurnCounter;
    /*0x1A2E*/ u8 bB_pitchesRemainingInTurn;
    /*0x1A2F*/ u8 bODRoundStartingNumPitches;
    /*0x1A30*/ u8 pad17[7];
    /*0x1A37*/ u8 winLossResult;
    /*0x1A38*/ u8 retryInd;
    /*0x1A39*/ u8 nextDifficultyInd;
    /*0x1A3A*/ E(u8, CCS_TIME_PHASE) ccs_timePhase;
    /*0x1A3B*/ u8 pauseInd;
    /*0x1A3C*/ u8 grandPrixInd;
    /*0x1A3D*/ u8 grandPrixFinalHumanCount;
    /*0x1A3E*/ u8 grandPrixFinalInd;
    /*0x1A3F*/ u8 grandPrixWonInd;
    /*0x1A40*/ u8 minigameInactiveInd;
    /*0x1A41*/ E(u8, MINIGAME_HUD_EVENT) hudEventType;
    /*0x1A42*/ u8 hudEventBannerActiveInd;
    /*0x1A43*/ u8 newRecordRank;
    /*0x1A44*/ u8 difficultyUnlockedInd;
    /*0x1A45*/ u8 grandPrixUnlockedInd;
    /*0x1A46*/ u8 grandPrixNewBestInd[2]; // [0]: a grand prix best record was beaten
#if VERSION >= VERSION_JP // the demos do not keep the last pitcher position
    /*0x1A48*/ f32 wallBall_lastPitcherX;
    /*0x1A4C*/ f32 wallBall_lastPitcherZ;
#endif
    /*0x1A50*/ VecXZ wallBallWaitingLocations[MINIGAME_PLAYER_COUNT];
    /*0x1A70*/ s16 wallBallPitcherRotationCounter;
    /*0x1A72*/ s16 postBallStoppedCounter;
    /*0x1A74*/ s16 wallBallPitchPower;
    /*0x1A76*/ s16 wallBallPitchPowerRemaining;
    /*0x1A78*/ s16 _1A78; // only ever set to 0
    /*0x1A7A*/ s16 wallBall_noteBlockExtraPoints;
    /*0x1A7C*/ u8 wallBall_noteBlockRows[2]; // [0] this turn, [1] last turn
    /*0x1A7E*/ u8 wallBallRotatePitchersInd;
    /*0x1A7F*/ E(u8, WALL_BALL_GAME_STATE) wallBallGameState;
    /*0x1A80*/ u8 _1A80; // 0 at the start, 7 once the walls are chosen, never read
    /*0x1A81*/ bool ballStoppedBreakingWallsInd;
    /*0x1A82*/ u8 wallIndexTracker[7];
    /*0x1A89*/ u8 wallBall_hitNoteBlock;
    /*0x1A8A*/ u8 wallBall_hitBowserWall;
    /*0x1A8B*/ s8 wallBall_bowserWallIndex;
    /*0x1A8C*/ u8 wallBall_finishPitcherAnimInd;
    /*0x1A8D*/ u8 _1A8D;
    /*0x1A8E*/ s16 bOD_HitPowerOfEachChar[MINIGAME_PLAYER_COUNT];
    /*0x1A96*/ u8 bOD_celebrationAnimTimers[10];
    /*0x1AA0*/ u8 bODHistory[MINIGAME_PLAYER_COUNT][10];
    /*0x1AC8*/ u8 _1AC8; // only ever set to 0
    /*0x1AC9*/ u8 barrelBatter_BODPitchSelectionType;
    /*0x1ACA*/ u8 minigamePitchSpeedAdjustment;
    /*0x1ACB*/ u8 bOD_HRStreak;
    /*0x1ACC*/ u8 bODCharacterHRStreakTracker[MINIGAME_PLAYER_COUNT][2];
    /*0x1AD4*/ u8 bOD_hrFireworksLaunchedInd;
    /*0x1AD5*/ u8 bOD_KingBombInd;
    /*0x1AD6*/ u8 bODAngleIndexBasedOnHitPower;
    /*0x1AD7*/ u8 bOD_hitFinishedInd;
    /*0x1AD8*/ u8 bOD_kingBombTurn;
    /*0x1AD9*/ u8 bOD_kingBombInning;
    /*0x1ADA*/ u8 barrelBatterChargeMeter;
    /*0x1ADB*/ u8 barrelBatter_scoreCalculatedInd;
    /*0x1ADC*/ s8 barrelBatter_hitBarrelID;
    /*0x1ADD*/ u8 barrelBatter_barrelsHit;
    /*0x1ADE*/ u8 _1ADE[2];
    /*0x1AE0*/ ChainChompSprintStruct ccs;
    /*0x1B34*/ s16 pP_swingFrames[MINIGAME_PLAYER_COUNT]; // Piranha Panic, per player, up to pP_ballOwner
    /*0x1B3C*/ s16 pP_stateFrames[MINIGAME_PLAYER_COUNT];
    /*0x1B44*/ s16 pP_downFrames[MINIGAME_PLAYER_COUNT];
    /*0x1B4C*/ s16 _1B4C; // set to 60, never read
    /*0x1B4E*/ s16 _1B4E; // set to a big piranha time, never read
    /*0x1B50*/ s16 pP_hitCount[MINIGAME_PLAYER_COUNT];
    /*0x1B58*/ u8 pP_scoreEntries[MINIGAME_PLAYER_COUNT][10];
    /*0x1B80*/ u8 pP_scoreEntryCount[MINIGAME_PLAYER_COUNT];
    /*0x1B84*/ u8 pP_ballKind[50];
    /*0x1BB6*/ union {
        struct {
            /*0x1BB6*/ s8 pP_ballOwner[50];
            /*0x1BE8*/ s8 pP_ballTarget[50];
        };
        s8 pP_ballOwnerAndTarget[100];
    };
    /*0x1C1A*/ E(u8, BOOL) pP_heldBallGrowingInd[50]; // held balls pulse between two sizes
    /*0x1C4C*/ u8 pP_heldBallScaleFrames[50];
    /*0x1C7E*/ s8 pP_heldBalls[MINIGAME_PLAYER_COUNT][3];
    /*0x1C8A*/ u8 pP_spawnCount[MINIGAME_PLAYER_COUNT];
    /*0x1C8E*/ u8 pP_throwBall[MINIGAME_PLAYER_COUNT];
    /*0x1C92*/ s8 pP_throwDirection[MINIGAME_PLAYER_COUNT];
    /*0x1C96*/ u8 pP_unk1C96[4];
    /*0x1C9A*/ E(u8, PP_HIT_STATE) pP_hitState[MINIGAME_PLAYER_COUNT];
    /*0x1C9E*/ E(u8, BOOL) pP_targetedInd[MINIGAME_PLAYER_COUNT];
    /*0x1CA2*/ u8 pP_bigPiranhaPendingState; // 0 none, 2 the other plants have to leave first
    /*0x1CA3*/ E(u8, BOOL) pP_bigPiranhaActiveInd;
    /*0x1CA4*/ u8 pP_bigPiranhasSpawned;
    /*0x1CA5*/ E(u8, PP_CROUCH_STATE) pP_playerState[MINIGAME_PLAYER_COUNT];
    /*0x1CA9*/ E(u8, BOOL) pP_holeUsedInd[4]; // one per ball colour, kinds 0 to 3 (the big plant's kind 4 also writes here)
    /*0x1CAD*/ u8 pP_goalIndex[MINIGAME_PLAYER_COUNT];
    /*0x1CB1*/ u8 pP_timesHit[MINIGAME_PLAYER_COUNT]; // read by a star mission
    /*0x1CB5*/ u8 _1CB5[3];
    /*0x1CB8*/ VecXYZ starDashCollisionPushDelta[MINIGAME_PLAYER_COUNT];
    /*0x1CE8*/ SDFireBar sD_fireBars[4];
    /*0x1D48*/ f32 sD_fireBarExtent; // 0..1 while growing/shrinking
    /*0x1D4C*/ f32* sD_powerupSpeedFactor; // speed multiplier of the player holding a powerup
    /*0x1D50*/ s16 sD_coinSpawnTimer;
    /*0x1D52*/ s16 sD_starSpawnTimer;
    /*0x1D54*/ u16 sD_coinSpawnCount;
    /*0x1D56*/ s16 sD_starHolderFrames;
    /*0x1D58*/ s16 powerupHoldFrames;
    /*0x1D5A*/ s16 sD_stunFrames[MINIGAME_PLAYER_COUNT];
    /*0x1D62*/ s16 sD_fireBarFrames;
    /*0x1D64*/ s16 sD_fireBarAngles[4];
    /*0x1D6C*/ u8 sD_spawnedCoins;
    /*0x1D6D*/ union {
        u8 starDashStarHolder; // player slot, -1 = nobody
        s8 starDashStarHolderSigned;
    };
    /*0x1D6E*/ u8 starDashStunType[MINIGAME_PLAYER_COUNT]; // 0 none, 1 just hit, 2 stunned, 3 protected
    /*0x1D72*/ u8 starDashFireBarPhase; // 0 off, 1 growing, 2 out, 3 shrinking
    /*0x1D73*/ u8 sD_fireBarWave;
    /*0x1D74*/ s8 playerIDWithPowerup[2];
    /*0x1D76*/ s16 _1D76;
    /*0x1D78*/ u8 _1D78[4]; // indexed by a thwomp's owner, only ever set to 0
    /*0x1D7C*/ InputStruct aiInputs[MINIGAME_PLAYER_COUNT]; // synthetic pad input of AI-controlled players, read in place of g_Controls
    /*0x1DBC*/ u8 isAIControlled[MINIGAME_PLAYER_COUNT];
    /*0x1DC0*/ u8 ccs_aiControlledInd[MINIGAME_PLAYER_COUNT];
    /*0x1DC4*/ u8 portOfAIBeingProcessed[MINIGAME_PLAYER_COUNT];
    /*0x1DC8*/ u8 aiDrivenInputInd[MINIGAME_PLAYER_COUNT];
    /*0x1DCC*/ union {
        struct {
            /*0x1DCC*/ s16 ai_wbChargePower_bbSwingFrame;
            /*0x1DCE*/ u8 ai_wbThrowType_bbVertAngle;
            /*0x1DCF*/ u8 wallBallAISwitchVar;
            /*0x1DD0*/ s16 minigameAICountDownTillAction;
            /*0x1DD2*/ u8 _1DD2[6];
            /*0x1DD8*/ s16 _1DD8;
            /*0x1DDA*/ u8 _1DDA[18];
        };
        struct {
            /*0x1DCC*/ s16 bB_aiSwingFrame;
            /*0x1DCE*/ u16 bB_aiVertButton; // INPUT_BUTTON
            /*0x1DD0*/ s8 bB_aiSwingStage;
            /*0x1DD1*/ u8 bB_aiSwingChosenInd;
            /*0x1DD2*/ s8 bB_aiPrefersFewestBarrelsInd;
        };
        struct {
            /*0x1DCC*/ s16 bOD_aiChargeStartFrame; // AI starts holding A once the windup countdown reaches this
            /*0x1DCE*/ s16 bOD_aiReleaseLeadFrames; // AI releases A this many frames before the pitch becomes unhittable
            /*0x1DD0*/ E(u8, BOOL) bOD_aiDecidedInd; // bOD_BatterAI already ran for this pitch
        };
        ChainChompSprintAI ccsAI[MINIGAME_PLAYER_COUNT];
        PPAI pP_ai[MINIGAME_PLAYER_COUNT];
        SDAIState sD_aiState;
    };
    /*0x1DF4*/ union {
        struct {
            /*0x1DF4*/ u8 bOD_pitchTypeReadyInd; // the pitch roulette stopped, the pitch may start
            /*0x1DF5*/ E(u8, BARREL_BATTER_PITCH_NUM) bODPitchType;
            /*0x1DF6*/ u8 bOD_randomPitchInd; // the roulette landed on the random slot
            /*0x1DF7*/ u8 bOD_hrHudEvent; // set by a home run, cleared by the HUD
            /*0x1DF8*/ u8 _1DF8[4];
        };
        u8 hudPulseInd[MINIGAME_PLAYER_COUNT]; // star dash / piranha panic / toy field: per-player flag set by the game, cleared by the HUD
        s16 ccsDisplayedPoints[MINIGAME_PLAYER_COUNT]; // Chain Chomp Sprint
        s16 bB_totalPoints;        // Barrel Batter
    };
    /*0x1DFC*/ u8 ccs_biteHudPending[4]; // a runner was bitten by the chomp, the HUD plays its animation
    /*0x1E00*/ union {
        struct {
            /*0x1E00*/ u8 ccs_targetHudPending; // the chomp picked targets, the HUD marks them
            /*0x1E01*/ u8 _1E01[0x1E2C - 0x1E01];
        };
        struct {
            /*0x1E00*/ u8 _1E00_pad[2];
            /*0x1E02*/ u8 startMovieHudInd; // the game start HUD overlay exists
            /*0x1E03*/ u8 newRecordRow; // row of the new record in the top 5 table, 5 = none
            /*0x1E04*/ struct _MinigameResultsScene* resultsScene;
            /*0x1E08*/ u8 grandPrixRanks[MINIGAME_PLAYER_COUNT][2];
            /*0x1E10*/ s16 grandPrixPoints[6]; // solo player's points per grand prix game, indexed by GameMode_MiniGame - 1 (6 = GRAND_PRIX_ROUND_COUNT)
            /*0x1E1C*/ u8 grandPrixOrder[6]; // MINI_GAME_ID of each round, shuffled; 6 = GRAND_PRIX_ROUND_COUNT
            /*0x1E22*/ u8 grandPrixTotals[MINIGAME_PLAYER_COUNT]; // running grand prix points per player
            /*0x1E26*/ u8 grandPrixPrevTotals[MINIGAME_PLAYER_COUNT]; // totals before the current round
            /*0x1E2A*/ u8 grandPrixRound;
            /*0x1E2B*/ u8 _1E2B;
        };
    };
} MiniGameStruct; // size: 0x1E2C

extern MiniGameStruct g_Minigame;

#endif // !__GAME_MINIGAME_MINIGAME_TYPES_H_
