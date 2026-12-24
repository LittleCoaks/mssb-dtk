#ifndef __GAME_MATCH_SETUP_GAME_LOGIC_TYPES_H_
#define __GAME_MATCH_SETUP_GAME_LOGIC_TYPES_H_

// Match state: GameControlsStruct (g_GameLogic) and its enums, and SimulationControl.

#include "mssbTypes.h"

typedef enum _GAME_STATUS {
    /* 0x00 */ GAME_STATUS_DEFAULT,
    /* 0x01 */ GAME_STATUS_AT_BAT,
    /* 0x02 */ GAME_STATUS_LIVE_BALL,
    /* 0x03 */ GAME_STATUS_INNING_TRANSITION,
    /* 0x04 */ GAME_STATUS_LOAD_GAME,
    /* 0x05 */ GAME_STATUS_GAME_START_MOVIE,
    /* 0x06 */ GAME_STATUS_TRANSITION_TO_MINIGAME_START,
    /* 0x07 */ GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY,
    /* 0x08 */ GAME_STATUS_TRANSITION,
    /* 0x09 */ GAME_STATUS_END_OF_GAME,
    /* 0x0A */ GAME_STATUS_LOAD_RUNNERS, // loads the runners, then starts the next play
    /* 0x0B */ GAME_STATUS_PAUSED,
    /* 0x0C */ GAME_STATUS_0xC,
    /* 0x0D */ GAME_STATUS_HOW_TO_PLAY_SCREEN,
    /* 0x0E */ GAME_STATUS_MVP_END_GAME,
    /* 0x0F */ GAME_STATUS_TRANSITION_MINIGAME_POSTGAME,
    /* 0x10 */ GAME_STATUS_0x10,
    /* 0x11 */ GAME_STATUS_0x11,
    /* 0x12 */ GAME_STATUS_0x12,
    /* 0x13 */ GAME_STATUS_HOMERUN_END,
    /* 0x14 */ GAME_STATUS_HOMERUN_LAP,
    /* 0x15 */ GAME_STATUS_BATTER_CELEBRATION, // post replay
    /* 0x16 */ GAME_STATUS_VS_SCREEN,
    /* 0x17 */ GAME_STATUS_CHAMPIONSHIP,
    /* 0x18 */ GAME_STATUS_0x18,
    /* 0x19 */ GAME_STATUS_MINIGAME_NEW_ROUND,
    /* 0x1A */ GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING, // unsure
    /* 0x1B */ GAME_STATUS_0x1B,
    /* 0x1C */ GAME_STATUS_MINIGAME_SELECT,
    /* 0x1D */ GAME_STATUS_TOY_STADIUM_LOAD,
    /* 0x1E */ GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT,
    /* 0x1F */ GAME_STATUS_0x1F,
    /* 0x20 */ GAME_STATUS_0x20,
    /* 0x21 */ GAME_STATUS_MINIGAME_READY,
    /* 0x22 */ GAME_STATUS_MINIGAME_POST_MENU,
    /* 0x23 */ GAME_STATUS_0x23,
    /* 0x24 */ GAME_STATUS_0x24,
    /* 0x25 */ GAME_STATUS_0x25,
    /* 0x26 */ GAME_STATUS_0x26,
    /* 0x27 */ GAME_STATUS_0x27,
    /* 0x28 */ GAME_STATUS_0x28,
    /* 0x29 */ GAME_STATUS_0x29,
} GAME_STATUS;

typedef enum _SCENE_ID {
    /* 0 */ SCENE_ID_0,
    /* 1 */ SCENE_ID_AT_BAT,
    /* 2 */ SCENE_ID_LIVE_BALL,
    /* 3 */ SCENE_ID_REPLAY_AT_BAT,
    /* 4 */ SCENE_ID_REPLAY_LIVE_BALL,
} SCENE_ID;

typedef enum _SECONDARY_GAME_MODE {
    /* 0x00 */ SECONDARY_GAME_MODE_NONE, // also exhibition
    /* 0x01 */ SECONDARY_GAME_MODE_TOY_FIELD,
    /* 0x02 */ SECONDARY_GAME_MODE_MINI_GAME_MENU,
    /* 0x03 */ SECONDARY_GAME_MODE_BOBOMB_DERBY,
    /* 0x04 */ SECONDARY_GAME_MODE_WALLBALL,
    /* 0x05 */ SECONDARY_GAME_MODE_BARREL_BATTER,
    /* 0x06 */ SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT,
    /* 0x07 */ SECONDARY_GAME_MODE_PIRANHA_PANIC,
    /* 0x08 */ SECONDARY_GAME_MODE_STAR_DASH,
    /* 0x09 */ SECONDARY_GAME_MODE_0x9,
    /* 0x0A */ SECONDARY_GAME_MODE_PRACTICE_MENU,
    /* 0x0B */ SECONDARY_GAME_MODE_PRACTICE_PITCHING,
    /* 0x0C */ SECONDARY_GAME_MODE_PRACTICE_BATTING,
    /* 0x0D */ SECONDARY_GAME_MODE_PRACTICE_FIELDING,
    /* 0x0E */ SECONDARY_GAME_MODE_PRACTICE_BASERUNNING,
    /* 0x0F */ SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING,
    /* 0x10 */ SECONDARY_GAME_MODE_FREE_FIELDING,
    /* 0x11 */ SECONDARY_GAME_MODE_RETURN_TO_MENU,
    /* 0x12 */ SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN,
} SECONDARY_GAME_MODE;

typedef enum _TRANSITION_CALCULATION_TYPE {
    TRANSITION_CALCULATION_TYPE_0,
    TRANSITION_CALCULATION_TYPE_1,
    TRANSITION_CALCULATION_TYPE_2,
    TRANSITION_CALCULATION_TYPE_3,
    TRANSITION_CALCULATION_TYPE_4,
    TRANSITION_CALCULATION_TYPE_5,
    TRANSITION_CALCULATION_TYPE_6,
    TRANSITION_CALCULATION_TYPE_7,
    TRANSITION_CALCULATION_TYPE_8,
    TRANSITION_CALCULATION_TYPE_9,
    TRANSITION_CALCULATION_TYPE_10,
    TRANSITION_CALCULATION_TYPE_11,
} TRANSITION_CALCULATION_TYPE;

typedef enum _WIN_TYPE {
    WIN_TYPE_0,
    WIN_TYPE_1,
    WIN_TYPE_2,
    WIN_TYPE_3,
    WIN_TYPE_4,
    WIN_TYPE_5,
    WIN_TYPE_6,
} WIN_TYPE;

typedef struct _LogoInfoStruct {
    int ID;
    int variationID;
    int captain;  // unsure
} LogoInfoStruct; // size: 0xC

typedef enum _STAR_CHANCE_STATE {
    STAR_CHANCE_STATE_NONE,
    STAR_CHANCE_STATE_ACTIVE,
    STAR_CHANCE_STATE_WON_BY_FIELDING_TEAM, // an out was made
    STAR_CHANCE_STATE_WON_BY_BATTING_TEAM
} STAR_CHANCE_STATE;

typedef struct _GameControlsStruct {
    /*0x000*/ int team0IsHome; // as a team number this is the away team, which bats first; ^ 1 is the home team
    /*0x004*/ int teamBatting;
    /*0x008*/ int teamFielding;
    /*0x00C*/ int battingTeamIsHome;  // side at bat: 0 away (top), 1 home; indexes scores[], battingOrder[]
    /*0x010*/ int fieldingTeamIsHome; // the other side
    /*0x014*/ u32 AIDifficulty0Special3Weak[2];
    /*0x01C*/ u32 _1C[2];
    /*0x024*/ LogoInfoStruct logo[TEAMS_PER_GAME];
    /*0x03C*/ int battingOrderAndPositionMapping[TEAMS_PER_GAME][10][2]; // first Pair Is Pitcher
    /*0x0DC*/ int currentBatterPerTeam[TEAMS_PER_GAME];
    /*0x0E4*/ u32 runnerAIInd[TEAMS_PER_GAME];
    /*0x0EC*/ u32 teamPort[TEAMS_PER_GAME]; // controller port
    /*0x0F4*/ s32 Team_CaptainRosterLoc[TEAMS_PER_GAME];
    /*0x0FC*/ u16 framesInGameStatus;      // frames since the last SetGameStatus
    /*0x0FE*/ u16 framesInGameStatusStep; // counted alongside framesInGameStatus, and also set to 0 at most changes of gameStatusStep
    /*0x100*/ s16 CountdownUntilFade;
    /*0x102*/ s16 _102;
    /*0x104*/ s16 framePlayEnd;
    /*0x106*/ s16 framesInAtBatScene;
    /*0x108*/ s16 _108;
    /*0x10A*/ s16 framesInLiveBallScene;
    /*0x10C*/ s16 frameCountdownAtBeginningOfAtBatLockout;
    /*0x10E*/ u16 scoreBook_teamDisplayed;
    /*0x110*/ u16 scoreBook_batter_pitcherStatsDisplayed;
    /*0x112*/ u16 scoreBook_scrollIndex;
    /*0x114*/ s16 _114;
    /*0x116*/ s16 scoreBook_logoFadeDirectionLeft_Right;
    /*0x118*/ s16 _118;
    /*0x11A*/ s16 endGameScreenShown; // -1 none, 0 scoreboard, 1 stat book
    /*0x11C*/ s16 _11C;
    /*0x11E*/ E(u8, GAME_STATUS) gameStatus;
    /*0x11F*/ E(u8, GAME_STATUS) gameStatus_prev;
    /*0x120*/ E(u8, SCENE_ID) sceneID;
    /*0x121*/ E(u8, SECONDARY_GAME_MODE) secondaryGameMode;
    /*0x122*/ u8 framesOfExitingToMenu;
    /*0x123*/ u8 unused_always0;
    /*0x124*/ u8 _124;
    /*0x125*/ E(u8, TRANSITION_CALCULATION_TYPE) gameStatusStep; // step inside gameStatus, reset by SetGameStatus
    /*0x126*/ u8 homeRunWordAnimationCompletedInd;
    /*0x127*/ u8 EventTriggers_EndOfGame;
    /*0x128*/ u8 exitingToMenu;
    /*0x129*/ u8 gameStartBannerShownInd;
    /*0x12A*/ u8 playBatterWalkupAnimation;
    /*0x12B*/ u8 playersResetPending; // the next pitch puts everyone back on their starting spots (the screen faded out)
    /*0x12C*/ u8 playersJustReset;    // playersResetPending was set when this pitch was prepared
    /*0x12D*/ u8 hudShowRequestedInd; // the at-bat HUD is created on this frame
    /*0x12E*/ u8 hudHiddenBetweenPlays;
    /*0x12F*/ u8 _12F;
    /*0x130*/ E(u8, WIN_TYPE) winType;
    /*0x131*/ u8 pausesThisHalfInning[TEAMS_PER_GAME];
    /*0x133*/ u8 pausesThisAtBat[TEAMS_PER_GAME];
    /*0x135*/ u8 writeOnly_always0;
    /*0x136*/ u8 writeOnly_always0_2;
    /*0x137*/ s8 championshipTeam; // team that just won the final Challenge match, -1 none
    /*0x138*/ u8 playOver;
    /*0x139*/ u8 pitcherChangedInd; // changed on the pause menu; the VS screen then shows the new pitcher
    /*0x13A*/ u8 playEndFadeOutStarted; // the fade-out at the end of a play has begun
    /*0x13B*/ u8 gameOverInd;
    /*0x13C*/ u8 scoutFlag_VsScreenInd;
    /*0x13D*/ u8 humanMvpInd; // a human player won the MVP in a single-player game of 5 innings or more
    /*0x13E*/ u8 teamIsCPU[TEAMS_PER_GAME];
    /*0x140*/ u8 pitcherAIInd[TEAMS_PER_GAME];
    /*0x142*/ u8 fieldingAIInd[TEAMS_PER_GAME]; // indexed by side, unlike teamIsCPU
    /*0x144*/ u8 autoFielding[TEAMS_PER_GAME];
    /*0x146*/ u8 batterAIInd[TEAMS_PER_GAME];
    /*0x148*/ u8 autoRunningInd[TEAMS_PER_GAME];
    /*0x14A*/ u8 TeamStars[TEAMS_PER_GAME];
    /*0x14C*/ E(u8, STAR_CHANCE_STATE) starChanceState;
    /*0x14D*/ u8 stadiumStarObtained;
    /*0x14E*/ u8 PauseSimulationFrameCount;
    /*0x14F*/ u8 freeFieldingPracticeInd;
    /*0x150*/ frame_t frame_exitMenuShowing;
    /*0x152*/ frame_t frames_memoryCardWriteOnMVP;
    /*0x154*/ u8 endGameStage;
    /*0x155*/ u8 rosterLoc_skippingCap; // counter used while the rosters are filled
    /*0x156*/ u8 _156;
    /*0x157*/ u8 _157;
} GameControlsStruct; // size: 0x158

typedef struct _UnkSimulationRelatedStruct {
    /*0x00*/ u32 randomCounter; // RandomInt_Sim state
    /*0x04*/ u8 loadStep;
    /*0x05*/ u8 holdInd;    // skip the simulation for holdFrames frames
    /*0x06*/ u8 holdFrames;
    /*0x07*/ u8 _07;
    /*0x08*/ u8 demoExitInd; // START was pressed in the demo
    /*0x09*/ u8 demoExitLoadCancelled;
    // padding 2 bytes
} SimulationControl; // size: 0xC

#endif // !__GAME_MATCH_SETUP_GAME_LOGIC_TYPES_H_
