#ifndef __UNKNOWN_HOMES_STATIC_H_
#define __UNKNOWN_HOMES_STATIC_H_

#include "mssbTypes.h"
#include "Dolphin/pad.h"
#include "Dolphin/mtx.h"
#include "game/character_stats.h"   // CharacterStats
#include "game/challenge/challenge_items.h"
#include "main/frontend/game_set_up_step.h" // GameSetUpStep
#include "game/stats/result_stats.h" // WINNER_SLOT, NO_HITTER_STATE

typedef enum _P2_CPU_CODE {
    /* 0 */ P2_CPU_CODE_1_PLAYER_GAME,   // team 1 (P2 side) is the CPU
    /* 1 */ P2_CPU_CODE_2_PLAYER_GAME,   // both sides human
    /* 2 */ P2_CPU_CODE_CPU_VS_CPU,      // both teams AI; transitions auto-advance like the demo
    /* 3 */ P2_CPU_CODE_CPU_VS_1_PLAYER, // team 0 (P1 side) is the CPU, the human plays team 1
} P2_CPU_CODE;

// Which REL is loaded. Set in rel_loader.c: none while the boot REL loads, menu, then game.
typedef enum _ACTIVE_REL {
    ACTIVE_REL_NONE, // set at REL_LOADER_START, before a REL is loaded
    ACTIVE_REL_MENU,
    ACTIVE_REL_GAME, // InGame/Minigame/Practice/etc
} ACTIVE_REL;

typedef struct _GameInitVariables {
    /*0x00*/ u32 loadingTipsShown; // bit i: loading tip i has been shown
    /*0x04*/ u16 FrameCountWhileNotAtMainMenu;
    /*0x06*/ E(u8, ACTIVE_REL) activeRel;
    /*0x07*/ E(u8, GAME_TYPE) GameModeSelected;
    /*0x08*/ bool exhibitionMatchInd;
    /*0x09*/ E(u8, STADIUM_ID) StadiumID;
    /*0x0A*/ u8 miniGameStadiumIndicator;
    /*0x0B*/ u8 _0B;
    /*0x0C*/ u8 maybeHomeAway[2];
    /*0x0E*/ u8 home_AwaySetting;   // "bats first" setting (0x800E870A)
    /*0x0F*/ u8 _0F;
    /*0x10*/ E(u8, P2_CPU_CODE) p2_CPU_match_code;
    /*0x11*/ bool minigamesEnabled;
    /*0x12*/ u8 minigameUnlockLevel; // 0 none, 1 Star Dash, 2 also the Grand Prix
    /*0x13*/ u8 quitFromPause;
    /*0x14*/ u8 minigameUnlockedDifficulty[6]; // [MINI_GAME_ID - 1]: the highest difficulty open
    /*0x1A*/ u8 characterUnlocked[6]; // indexed like unlockableCharacter_noDupeNoGapCharID
    /*0x20*/ s16 minigameResults[4][2]; // [player slot]: points, then rank
    /*0x30*/ s16 challengeMinigame_baseCoinsEarned;
    /*0x32*/ s8 bJMatchRelated;
    /*0x33*/ u8 minigameID;
    /*0x34*/ u8 humanTeamNumber;
    /*0x35*/ u8 humanMinigameSlot;
    /*0x36*/ u8 humanMinigameCharID;
    /*0x37*/ u8 challengeDifficulty; // unsure
    /*0x38*/ u8 minigameResultRank; // 1 won, 0 a draw or no win, else the rank
    /*0x39*/ u8 bJMatchInd;
    /*0x3A*/ u8 minigameDifficulty;
    /*0x3B*/ u8 someChallengeModeFlag;
    /*0x3C*/ E(s8, BOOL) challengeShopItemActive[CHALLENGE_SHOP_ITEM_COUNT];
    /*0x50*/ u8 PlayerPorts[2];
    /*0x52*/ u8 _52;
    /*0x53*/ u8 _53;
    /*0x54*/ u8 stadiumLightsRow; // StadiumID, plus 7 for minigames
    /*0x55*/ u8 matchUnloaded; // the match has been torn down
    /*0x56*/ u8 _56;
    /*0x57*/ u8 _57;
} GameInitVariables; // size: 0x58

extern GameInitVariables g_d_GameSettings;

// The object immediately after g_d_GameSettings, .data:0x800E8754 size:0x28.
// Offsets are anchored on memory, from the old Ghidra export's recorded
// addresses (see ProjectRio-ASM docs/rename_map.md): 0x800E8758 -> +0x04,
// 0x800E8759 -> +0x05.
typedef struct _GameControlOptions {
    /*0x000*/ bool autoBatting;
    /*0x001*/ bool autoPitching;
    /*0x002*/ bool autoRunning;
    /*0x003*/ bool autoFielding;
    /*0x004*/ bool dropSpot;
    /*0x005*/ bool _5;
    /*0x006*/ bool easyBatting;
} GameControlOptions; // size: 0x7

typedef struct _InningSettings {
    /*0x00*/ u8 inningCount;
    u8 _pad_1[0x2];
    /*0x03*/ u8 aiDifficulty;
    /*0x04*/ u8 starSkillsSetting;
    /*0x05*/ u8 runsNeededForMercy;
    u8 _pad_6[0x1];
    /*0x07*/ GameControlOptions controlOptions[4];
    u8 _pad_23[0x5];
} InningSettings; // size: 0x28

extern InningSettings inningSetting;

#include "static/menu_control.h"

typedef struct {
    /*0x00*/ Mtx44 proj;
    /*0x40*/ Mtx view;
    /*0x70*/ Vec eye;
    /*0x7C*/ Vec target;
    /*0x88*/ Vec Up;
    artificial_padding(0x88, 0xa4, Vec);
    /*0xA4*/ f32 zoom; // unsure
} camera_803c639c_s; // size: 0xA8

typedef void (*fn_800528AC_parameter)(camera_803c639c_s*);

/* The four camera blocks at 0x803C639C (0x2A0 bytes); cameras[2].proj
 * (0x803C64EC) is the projection the menus' 3D previews are drawn with. */
extern camera_803c639c_s cameras[4];

extern void setCameraShakeCallback(fn_800528AC_parameter);
extern camera_803c639c_s* getCameraByMode(int);
extern int loadAndAnimateCharacter(int, int);
extern f32 LinearInterpolateToNewRange(f32 value, f32 prevMin, f32 prevMax, f32 nextMin, f32 nextMax);

/* g_PadInput: the pad state readControllers fills each frame, one 0x20-byte
 * PadInput per port (0x80 bytes) from PADRead. bat_sim.c passes hold/trg/rep
 * to menuInput; UpdateControllerInputs reads the stick and trigger bytes. */
typedef struct PadInput {
    /* 0x00 */ E(u16, INPUT_BUTTON) hold;
    /* 0x02 */ E(u16, INPUT_BUTTON) trg;  // newly pressed
    /* 0x04 */ E(u16, INPUT_BUTTON) rep;  // auto-repeat
    /* 0x06 */ E(u16, INPUT_BUTTON) prev;
    /* 0x08 */ s8 err;          // PADStatus.err from the last PADRead
    /* 0x09 */ u8 rumbleState;  // 0: idle, 1: start requested, 2: running
    /* 0x0A */ u8 rumbleTimer;  // frames left while running
    /* 0x0B */ u8 rumbleStop;   // 0: stop hard at once; else the rumble ends with PADControlMotor(rumbleStop & ~PAD_MOTOR_RUMBLE)
    /* 0x0C */ s8 repeatDelay;  // frames until auto-repeat starts; <0 once repeating
    /* 0x0D */ s8 repeatTimer;  // frames until the next auto-repeat
    /* 0x0E */ u8 _0E[0x10 - 0x0E];
    /* 0x10 */ s8 stickX;
    /* 0x11 */ s8 stickY;
    /* 0x12 */ s8 substickX;
    /* 0x13 */ s8 substickY;
    /* 0x14 */ u8 triggerL;
    /* 0x15 */ u8 triggerR;
    /* 0x16 */ u8 analogA;
    /* 0x17 */ u8 analogB;
    /* 0x18 */ u32 stickButtons; // stick directions as button bits, before the shift
    /* 0x1C */ u8 _1C[0x20 - 0x1C];
} PadInput; // size: 0x20
extern PadInput g_PadInput[PAD_MAX_CONTROLLERS];

/* Whole-buffer view of g_PadInput that some units cast a port's address to;
 * only the fields read directly are declared. */
typedef struct {
    /* 0x00 */ E(u16, INPUT_BUTTON) hold;
    /* 0x02 */ E(u16, INPUT_BUTTON) trg;
    /* 0x04 */ E(u16, INPUT_BUTTON) rep;
    /* 0x06 */ E(u16, INPUT_BUTTON) prev;
    /* 0x08 */ u8 _08[0x20 - 0x08];
} PadInputPort; // size: 0x20

typedef union {
    struct {
        /* 0x00 */ u16 _00; // controller 1 held
        /* 0x02 */ u16 _02; // controller 1 newly pressed
        artificial_padding(2, 0x22, u16);
        /* 0x22 */ u16 _22; // controller 2 newly pressed
        artificial_padding(0x22, 0x42, u16);
        /* 0x42 */ u16 _42; // controller 3 newly pressed
        artificial_padding(0x42, 0x62, u16);
        /* 0x62 */ u16 _62; // controller 4 newly pressed
        artificial_padding(0x62, 0x70, u16);
        /* 0x70 */ s8 _70; // controller 4 stickX
        /* 0x71 */ s8 _71; // controller 4 stickY
        /* 0x72 */ s8 _72; // controller 4 substickX
        /* 0x73 */ s8 _73; // controller 4 substickY
        /* 0x74 */ u8 _74; // controller 4 triggerL
        /* 0x75 */ u8 _75; // controller 4 triggerR
    };
    PadInputPort pads[PAD_MAX_CONTROLLERS];
} PadInputBuffer;

/* ---- Static_Stats_Tables (0x8034E9A0, 0x5240 bytes) ------------------------
 * Layouts from the Ghidra type export (Static_MSSB_Data); only the members
 * that are known are named, the rest is explicit padding. */
typedef struct {
    /* 0x0 */ u16 currentHeldInput;
    /* 0x2 */ u16 newInput;
    /* 0x4 */ u16 processedInput;
} controllerInputStruct; // size: 0x6

typedef struct {
    /* 0x00 */ s16 _00;
    /* 0x02 */ u8 onFieldForAPitch;
    /* 0x03 */ u8 plateAppearances;
    /* 0x04 */ u8 AtBats;
    /* 0x05 */ u8 Hits;
    /* 0x06 */ u8 Singles;
    /* 0x07 */ u8 Doubles;
    /* 0x08 */ u8 Triples;
    /* 0x09 */ u8 HomeRuns;
    /* 0x0A */ u8 BuntSuccesses;
    /* 0x0B */ u8 SacFlies;
    /* 0x0C */ u8 GIDP;
    /* 0x0D */ u8 Strikeouts;
    /* 0x0E */ u8 Walks_4Balls;
    /* 0x0F */ u8 Walks_Hit;
    /* 0x10 */ u8 RBI;
    /* 0x11 */ u8 runs;
    /* 0x12 */ u8 BasesStolen;
    /* 0x13 */ u8 AB_W_RISP;
    /* 0x14 */ u8 hits_W_RISP;
    /* 0x15 */ u8 runnersAdvancedAgainst;
    /* 0x16 */ u8 fielder_playsInvolvedIn;
    /* 0x17 */ u8 RBI_W_RISP;
    /* 0x18 */ u8 HR_W_RISP;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 currentPosition[8];
    /* 0x22 */ u8 _22; // never written outside the reset in initializeStats; MVPCalculation weights it 5 points
    /* 0x23 */ u8 BigPlays;
    /* 0x24 */ u8 StarHitsActivated;
    /* 0x25 */ u8 _25;
} StatisticsBatter; // size: 0x26

typedef struct {
    /* 0x00 */ u16 battersFaced;
    /* 0x02 */ u16 runsAllowed;
    /* 0x04 */ u16 earnedRunsAllowed;
    /* 0x06 */ u16 walks;
    /* 0x08 */ u16 battersHit;
    /* 0x0A */ u16 hitsAllowed;
    /* 0x0C */ u16 homeRunsAllowed;
    /* 0x0E */ u16 pitchesThrown;
    /* 0x10 */ u16 stamina;
    /* 0x12 */ u8 wasPitcher;
    /* 0x13 */ u8 wins;
    /* 0x14 */ u8 losses;
    /* 0x15 */ u8 saves;
    /* 0x16 */ u8 reliefWins;
    /* 0x17 */ u8 completeGames;
    /* 0x18 */ u8 shutouts;
    /* 0x19 */ u8 holds;
    /* 0x1A */ u8 outsAsPitcher;
    /* 0x1B */ u8 maxPitchSpeed;
    /* 0x1C */ u8 strikeouts;
    /* 0x1D */ u8 starPitchesThrown;
} StatisticsPitcher; // size: 0x1E

typedef struct {
    /* 0x00 */ E(u8, CHAR_ID) charID[PLAYERS_PER_TEAM];
    /* 0x09 */ u8 _09[0x12 - 0x09]; // 0x0A in all 48 retail presets
} ChallengePreset; // size: 0x12

typedef union {
    ChallengePreset presets[4];
    struct {
        /* 0x00 */ u8 charID[PLAYERS_PER_TEAM];
        /* 0x09 */ u8 _09[0x12 - 0x09];
        /* 0x12 */ u8 altLineup1CharID[PLAYERS_PER_TEAM];
        /* 0x1B */ u8 _1B[0x48 - 0x1B];
    };
} ChallengeRoster; // size: 0x48

// playerAppearances: one entry per roster slot, per team.
typedef struct {
    /* 0x0 */ u8 a : 5;
    u8 : 3;
    u8 : 2;
    /* 0x1 */ u8 lineupSlot : 4;
    u8 : 2;
    /* 0x2 */ u8 firstInning : 4;
    u8 lastInning : 4;
    /* 0x3 */ u8 position : 4;
    u8 f : 4;
} PlayerAppearance; // size: 0x4

// plateAppearanceLog: 100 entries per team.
typedef struct {
    /* 0x0 */ u16 inning : 5;
    u16 battingOrder : 4;
    u16 fielder : 4;
    u16 rbis : 3;
    /* 0x2 */ s8 rosterID;
    /* 0x3 */ u8 result;
} PlateAppearanceRecord; // size: 0x4

typedef struct {
    /* 0x0000 */ CharacterStats characterStats[NUM_CHOOSABLE_CHARACTERS / CHAR_STATS_PER_ROW][CHAR_STATS_PER_ROW]; // the master stat table, indexed [charID / 9][charID % 9] (copied into inMemRoster)
    /* 0x21C0 */ u8 _21C0[0x4380 - 0x21C0];
    /* 0x4380 */ ChallengeRoster challengeRosters[NUM_CAPTAINS]; // captain-select order; [11] is Bowser Jr.'s (Ghidra: bjChallengeRoster)
    /* 0x46E0 */ int captainSelectedID[TEAMS_PER_GAME];
    /* 0x46E8 */ void* captainSelectStackLo; // g_MemoryStack when captain select started, to go back to
    /* 0x46EC */ void* _46EC;
    /* 0x46F0 */ void* menuStackLo; // the same for the menus
    /* 0x46F4 */ void* menuStackHi;
    /* 0x46F8 */ s8 playerNumberByPort[PAD_MAX_CONTROLLERS];
    /* 0x46FC */ s8 portsActiveInMatch[PAD_MAX_CONTROLLERS];
    /* 0x4700 */ u8 screenVisited[4]; // main menu, captain, character and stadium select
    /* 0x4704 */ u8 gameSettingsInitialized;
    /* 0x4705 */ u8 _4705[3];
    /* 0x4708 */ u8 mainMenuOptionSelectedIndex;
    /* 0x4709 */ u8 capLocationInOrder[TEAMS_PER_GAME];
    /* 0x470B */ u8 captainRosterIndex[2];
    /* 0x470D */ u8 teamName[TEAMS_PER_GAME];
    /* 0x470F */ u8 startingChemStars[TEAMS_PER_GAME];
    /* 0x4711 */ u8 challengeDifficulty; // chosen for a new Challenge game
    /* 0x4712 */ u8 savedMainMenuCursor;
    /* 0x4713 */ u8 savedMainMenuPrevCursor;
    /* 0x4714 */ u8 _4714[0x4720 - 0x4714];
    /* 0x4720 */ int unk4720[2];
    /* 0x4728 */ u8 mode;
    /* 0x4729 */ u8 player2Ind;
    /* 0x472A */ u8 sceneAlive;     // 0x803530CA: nonzero while a menu scene is up
    /* 0x472B */ u8 _472B;
    /* 0x472C */ controllerInputStruct controllerInputs[PAD_MAX_CONTROLLERS];
    /* 0x4744 */ u8 _4744[4];
    /* 0x4748 */ struct DrawingSceneStruct* menuBackgroundScene;
    /* 0x474C */ struct MenuScene* teamPanelsScene;
    /* 0x4750 */ u8 _4750;
    /* 0x4751 */ u8 mainMenuMoveHeld;  // a held direction keeps the main menu cursor moving
    /* 0x4752 */ u8 mainMenuHoldEnded; // it was let go; the next animation starts part way in
    /* 0x4753 */ u8 _4753;
    /* 0x4754 */ u8 selectedChallengeFile;
    /* 0x4755 */ u8 captainModelSource; // CAP_LOAD_SOURCE_*
    /* 0x4756 */ u8 saveSelectMode;     // SAVE_SELECT_MODE_*
    /* 0x4757 */ u8 charOnCharacterGridSelected[NUM_CHOOSABLE_CHARACTERS]; // "taken" table, one byte per CHAR_ID (0x803530F7)
    /* 0x478D */ u8 captainChemistryOrder[TEAMS_PER_GAME][NUM_CHOOSABLE_CHARACTERS]; // every CHAR_ID, sorted by chemistry with the team's captain (Ghidra: battingOrderIndex[9])
    /* 0x47F9 */ s8 highChemTeammates[TEAMS_PER_GAME][PLAYERS_PER_TEAM][PLAYERS_PER_TEAM]; // per roster slot: teammates whose chemistry with it is >= 90 (100 excluded), -1 elsewhere, sorted ascending
    /* 0x489B */ u8 charIsStarred[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    /* 0x48AD */ u8 _48AD;
#if VERSION >= VERSION_US
    /* 0x48AE */ u8 useAltVoiceIndex; // set before findCharacterID; makes it return the alternate index for slot 0x11, then cleared
#endif
    /* 0x48AF */ u8 removeMenuBackground;
    /* 0x48B0 */ u8 _48B0;
    /* 0x48B1 */ u8 removeTeamPanels;
    /* 0x48B2 */ u8 removeTeamPanelsAtOnce; // without the closing animation
    /* 0x48B3 */ u8 menuMusicStopRequested; // set by stopMenuMusic; no reader found
    /* 0x48B4 */ u8 _48B4[0x48C0 - 0x48B4];
} Static_MSSB_Data; // size: 0x48C0

extern Static_MSSB_Data Static_Stats_Tables;

/* Two objects split out of the tail of the old 0x4C28-byte Static_Stats_Tables
 * symbol: references to them carry their own @ha/@l relocation in the target. */
extern PlayerAppearance playerAppearances[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern PlateAppearanceRecord plateAppearanceLog[2][100];

/* The original symbol table gave Static_Stats_Tables a size of 0x51F8, but
 * every reference past 0x4C28 is to exactly +0x4C28, +0x4E44 or +0x50F0:
 * three separate globals that follow it in .bss. Split out in
 * config/GYQE01/symbols.txt so references get their own @ha/@l relocation. */
extern StatisticsPitcher PitcherStats_P1_P2[TEAMS_PER_GAME][PLAYERS_PER_TEAM]; // 0x803535C8
extern StatisticsBatter BatterStats_P1_P2[TEAMS_PER_GAME][PLAYERS_PER_TEAM];   // 0x803537E4

typedef union {
    struct {
        /* 0x00 */ u16 total;
        /* 0x02 */ u16 byInning[MAX_INNINGS];
    };
    u16 all[19];
} StatsScreenScore; // size: 0x26

// Copies of g_Scores kept for the stats screens (0x80353A90).
typedef struct {
    /* 0x00 */ u8 _00[8];
    /* 0x08 */ StatsScreenScore scores[TEAMS_PER_GAME];
    /* 0x54 */ StatsScreenScore hits[TEAMS_PER_GAME];
    /* 0xA0 */ s8 homeRunHitters[0xBE - 0xA0];
    /* 0xBE */ struct {
        s8 pitcher;
        u8 inning;
    } pitcherLog[TEAMS_PER_GAME][10];
    /* 0xE6 */ s8 catcherLog[TEAMS_PER_GAME][5];
    /* 0xF0 */ u8 stealsAgainst[TEAMS_PER_GAME];
    /* 0xF2 */ E(u8, WINNER_SLOT) winnerSlot;
    /* 0xF3 */ s8 winningPitcher;
    /* 0xF4 */ s8 losingPitcher;
    /* 0xF5 */ s8 savePitcher;
    /* 0xF6 */ u8 inning;
    /* 0xF7 */ E(u8, NO_HITTER_STATE) noHitterKind;
    /* 0xF8 */ s8 goAheadRunPitcher;    // pitcher who allowed the latest go-ahead run
    /* 0xF9 */ s8 walkOffRunner;        // runner who scored the walk-off winning run
    /* 0xFA */ s8 walkOffBatter;        // batter at the plate for the walk-off
    /* 0xFB */ s8 walkOffHomeRunBatter; // batter, only if the walk-off was a home run
    /* 0xFC */ s8 lateGoAheadHitTeam;   // unsure: gated on g_Scores.inningPhase >= 3
    /* 0xFD */ s8 lateGoAheadHitBatter; // unsure: same gate
    /* 0xFE */ s8 goAheadRbiTeam;       // batting team on the latest go-ahead play
    /* 0xFF */ s8 goAheadRbiBatter;     // batter on the latest go-ahead play
    /* 0x100 */ s8 goAheadRbiWasHit; // 1 if goAheadRbiBatter reached base on the play
    /* 0x101 */ s8 mvpRosterLoc[TEAMS_PER_GAME];
    /* 0x103 */ s8 mvpCharID;
    /* 0x104 */ E(u8, MVP_KIND) mvpKind;
    /* 0x105 */ s8 _105[0x108 - 0x105];
} StatsScreenScoresStruct; // size: 0x108

extern StatsScreenScoresStruct StatsScreenScores;

/* The original symbol table gave Static_Stats_Tables a size of 0x5240,
 * but its last 0x48 bytes (0x80353B98) are a separate global: the menus
 * REL's css_clearCpuRoster (src/menus/character_select/character_select.c) writes the identical field
 * offsets (0x2a/0x2e/0x32/.../0x46) into both this object and the
 * unrelated lineUpInfoStruct just past it, which only produces the
 * target's distinct @ha/@l relocation if it is its own symbol. Split out
 * in config/GYQE01/symbols.txt as lbl_80353B98. It has the same
 * per-team, per-slot lineup layout as lineUpInfoStruct, but its roster
 * slot is unsigned (see LineUpInfoUnsignedSlot). */
typedef struct {
    s8 rosterSlot;
    s8 battingOrder;
    E(s8, FIELDING_POSITION) fieldingPosition;
    E(s8, BOOL) inLineup;
} LineUpInfo;

/* LineUpInfo with an unsigned roster slot. The other fields can hold -1. */
typedef struct {
    u8 rosterSlot;
    s8 battingOrder;
    E(s8, FIELDING_POSITION) fieldingPosition;
    E(s8, BOOL) inLineup;
} LineUpInfoUnsignedSlot;

extern LineUpInfoUnsignedSlot lbl_80353B98[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

/* Captain-select grid position -> character id (0x800FE5D4). */
extern u8 mapCaptainCursorPositionToCharID[NUM_CAPTAINS];

/* ---- cursorPositions (0x803C6724, 0x5C bytes) ------------------------------
 * Two per-port cursor bytes, then the drafted rosters. */
typedef struct {
    /* 0x00 */ E(s8, CHAR_ID) rosterCharID[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    /* 0x12 */ union {
        u8 positionSwapMapping[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
        E(s8, FIELDING_POSITION) signedPositionSwapMapping[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    };
    /* 0x24 */ u8 chemWCaptain[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    /* 0x36 */ u8 unused[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    /* 0x48 */ u8 rosterSpotFilledInd[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
} structCharSelect; // size: 0x5A

typedef struct {
    /* 0x00 */ u8 cursor[2];
    /* 0x02 */ structCharSelect roster;   // rosterCharID[p][0] (0x803C6726 / 0x803C672F) is player p's captain
} CursorPositions_s; // size: 0x5C

extern CursorPositions_s cursorPositions;

/* ---- g_MatchInfo (0x803C5EA4, 0x3C bytes) --------------------------------- */
typedef struct {
    /* 0x00 */ u8 _00[5];
    /* 0x05 */ u8 player2Ind2;
    /* 0x06 */ u8 _06[0x11 - 0x06];
    /* 0x11 */ u8 challengeHeaderStarted; // the Challenge menu header is up
    /* 0x12 */ u8 _12[0x36 - 0x12];
    /* 0x36 */ u8 menuBackgroundChangeRequested; // asks the menu background to change; cleared once the change starts
    /* 0x37 */ u8 prevMenuBackground;    // element 0x123 + n, the background being replaced
    /* 0x38 */ u8 menuBackground;        // element 0x123 + n
    /* 0x39 */ u8 _39[0x3C - 0x39];
} MatchInfo_s; // size: 0x3C

extern MatchInfo_s g_MatchInfo;

/* ---- gameSetupScreenState (0x16 bytes; stadiumSelect clears all of it) ------------- */
typedef struct {
    /* 0x00 */ s16 selected[4];                 // gameSetup_init copies gameSettings.selected here
    /* 0x08 */ u8 _08[0x15 - 0x08];
    /* 0x15 */ E(u8, BOOL) removeRequested;     // the game setup screen removes itself and clears this
} GameSetupScreenState; // size: 0x16

extern GameSetupScreenState gameSetupScreenState;

/* ---- g_TeamManagement (0x803297E0, 0x24C98 bytes) ---------------------------
 * State of the pre-game and pause-menu team-management screens (roster
 * order, fielding alignment, Z info window, star/scout-flag/check-stars
 * menus) plus a few neighbouring menu flags (captain-select random cursor,
 * loadMatchRelInd). playerInputs[] at 0 are the controller inputs those
 * screens read while paused. Formerly aiPosSwapInputs, after Ghidra's
 * 32-byte "aiPosSwapInputs?" at 0x803297E0; dtk sized the symbol over the
 * whole block, which still holds unlabelled bss (Ghidra has byte arrays at
 * +0x6820, +0xA820 and +0x10000 onward). */

/* g_TeamManagement.teamManagementProcessID (Ghidra: teamManagementMenuProcesses). */
typedef enum _TEAM_MANAGEMENT_PROCESS {
    TEAM_MANAGEMENT_PROCESS_INITIALIZE = 0,
    TEAM_MANAGEMENT_PROCESS_LOAD = 1,
    TEAM_MANAGEMENT_PROCESS_ON_SCREEN = 2,
    TEAM_MANAGEMENT_PROCESS_STAR_MENU_UNUSED = 3,
    TEAM_MANAGEMENT_PROCESS_SCOUT_FLAGS_MENU = 4,
    TEAM_MANAGEMENT_PROCESS_CHALLENGE_STARS_MENU = 5,
    TEAM_MANAGEMENT_PROCESS_CONFIRM_START_MATCH = 6, // the message box before a match starts; nothing found that sets it
    TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2 = 10,
    TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_1 = 12,
    TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_2 = 13,
    TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1 = 14,
} TEAM_MANAGEMENT_PROCESS;

/* g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber
 * (Ghidra: challengeCheckStarsLoadingScreenNum). */
typedef enum _CHECK_STARS_SCENE {
    CHECK_STARS_SCENE_NONE = 0,
    CHECK_STARS_SCENE_LOAD = 1,
    CHECK_STARS_SCENE_EXIT = 2,
    CHECK_STARS_SCENE_MOVE_IN_CHAR_LIST = 3,
    CHECK_STARS_SCENE_MOVE_IN_STAR_LIST = 4,
    CHECK_STARS_SCENE_LOAD_CHAR_VIEW = 5,
    CHECK_STARS_SCENE_EXIT_CHAR_VIEW = 6,
} CHECK_STARS_SCENE;

/* g_TeamManagement.teamMenuType[port] (Ghidra: enumSwapMenuType,
 * teamManagement_menuType): written by the pause menu's positionSwap from
 * the chosen option, read by pauseMenu_openTeamManagement (match_scene.c)
 * to pick the menu. */
typedef enum _TEAM_MENU_TYPE {
    /* 0 */ TEAM_MENU_TYPE_FIELDER_SWAP, // also the regular pre-game menu
    /* 1 */ TEAM_MENU_TYPE_BATTER_SWAP,  // R/L/X and in-game A on a player are refused
    /* 2 */ TEAM_MENU_TYPE_SCOUT_FLAGS,  // challenge scout flag menu
    /* 3 */ TEAM_MENU_TYPE_STAR_MISSIONS, // challenge star menu
} TEAM_MENU_TYPE;

/* g_TeamManagement.starMenuDrawStep: the request battingOrderProcessInputs
 * services, then clears. */
typedef enum _STAR_MENU_DRAW_STEP {
    /* 0 */ STAR_MENU_DRAW_STEP_NONE,
    /* 1 */ STAR_MENU_DRAW_STEP_OPEN,         // Y in challenge mode -> starMissionMenu_open
    /* 2 */ STAR_MENU_DRAW_STEP_CURSOR_MOVED, // starMenuCursor -> starMissionMenu_moveCursor
    /* 3 */ STAR_MENU_DRAW_STEP_CLOSE,        // A/B in starMenuCursor
} STAR_MENU_DRAW_STEP;

/* g_TeamManagement.zMenuPage[team], and the captain-select/character-select
 * Z menu page (cssWork.zMenuPage[team]): Z opens on page 0; left/right
 * switch. */
typedef enum _Z_MENU_PAGE {
    /* 0 */ Z_MENU_PAGE_MAIN,
    /* 1 */ Z_MENU_PAGE_STAR_MOVES, // star swing/pitch (zMenuLoadStarMovesPage, zMenuLoadStarMovesPageInGame)
} Z_MENU_PAGE;

/* g_TeamManagement.scoutFlagMenuState: scoutFlagMenu_update's state machine. */
typedef enum _SCOUT_FLAG_MENU_STATE {
    /* 0 */ SCOUT_FLAG_MENU_STATE_IDLE,
    /* 1 */ SCOUT_FLAG_MENU_STATE_OPEN,       // set on entry (initTeamManagementScreen)
    /* 2 */ SCOUT_FLAG_MENU_STATE_SHOW_FLAGS, // after the open animation: plays the flag animations
    /* 3 */ SCOUT_FLAG_MENU_STATE_CLOSE,      // B (updateTeamManagementProcess); then requests scene removal
} SCOUT_FLAG_MENU_STATE;

/* Per-port process codes passed to updateCharacterSelectProcessCode and
 * dispatched on via gameSetUpStep[0x5D + i]: by css_updateTeamPanels (team_panels.c)
 * for captain select (gameSetUpStep[0] == 1) and character select
 * (gameSetUpStep[0] == 2), and by teamManagementGraphics_steadyState for
 * team management. The value space is shared by all of these screens (and
 * by other menus, e.g. game settings and the options screen, whose codes
 * are left as literals). 0x0C (only toggles a slot highlight), 0x39
 * (initTeamManagementScreen, 1P game not entered from screen 0xA) and 0x46
 * (scoutFlagHelpOpen dismissed) are also left as literals. */
typedef enum _CHAR_SELECT_PROCESS {
    /* Captain select */
    /* 0x01 */ CHAR_SELECT_PROCESS_CAP_LOAD = 0x01,                // screen entry, or P2 joins
    /* 0x02 */ CHAR_SELECT_PROCESS_CAP_EXIT = 0x02,                // B back to the previous screen
    /* 0x03 */ CHAR_SELECT_PROCESS_CAP_CURSOR_MOVE = 0x03,
    /* 0x04 */ CHAR_SELECT_PROCESS_CAP_CANCEL = 0x04,              // captain deselected
    /* 0x05 */ CHAR_SELECT_PROCESS_CAP_CANCEL_P1_LOCKED = 0x05,    // deselected while P1's captain stays locked
    /* 0x06 */ CHAR_SELECT_PROCESS_CAP_1P_CHOOSE_CPU = 0x06,       // 1P game: P1 now picks the CPU captain
    /* 0x07 */ CHAR_SELECT_PROCESS_CAP_DONE = 0x07,                // both captains chosen, leaving
    /* 0x08 */ CHAR_SELECT_PROCESS_CAP_RETURN = 0x08,              // back from character select
    /* Character select */
    /* 0x09 */ CHAR_SELECT_PROCESS_CSS_LOAD = 0x09,
    /* 0x0A */ CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT = 0x0A, // or challenge mode not from screen 0xB
    /* 0x0B */ CHAR_SELECT_PROCESS_CSS_EXIT = 0x0B,                // backing out of the screen
    /* 0x0C */ CHAR_SELECT_PROCESS_CSS_SHOW_LINEUP_CURSOR = 0x0C,  // showLineupCursor
    /* 0x0D */ CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID = 0x0D,         // onto or off the character grid
    /* 0x0E */ CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE = 0x0E,
    /* 0x0F */ CHAR_SELECT_PROCESS_CSS_SELECT_CHARACTER = 0x0F,    // css_startSelectCharacterAnim
    /* 0x10 */ CHAR_SELECT_PROCESS_CSS_REMOVE_CHARACTER = 0x10,
    /* 0x11 */ CHAR_SELECT_PROCESS_CSS_READY = 0x11,               // css_startReadyAnim
    /* 0x12 */ CHAR_SELECT_PROCESS_CSS_UNREADY = 0x12,             // css_startUnreadyAnim
    /* 0x13 */ CHAR_SELECT_PROCESS_CSS_LEAVE = 0x13,               // both ports: leaving forward to the match
    /* 0x14 */ CHAR_SELECT_PROCESS_CSS_ROSTER_COMPLETE = 0x14,     // all 9 filled, cursor jumps to DONE
    /* 0x15 */ CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE = 0x15, // B on DONE/random: back into the lineup
    /* 0x16 */ CHAR_SELECT_PROCESS_CSS_RANDOM_FILL = 0x16,         // css_startRandomFillAnim
    /* 0x17 */ CHAR_SELECT_PROCESS_CSS_CURSOR_TO_DONE = 0x17,      // css_setLineupCursorDone
    /* 0x18 */ CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH = 0x18, // cursor between DONE (9) and random (10)
    /* 0x19 */ CHAR_SELECT_PROCESS_CSS_CLEAR_ROSTER = 0x19,        // then cssRandomFillRoster
    /* 0x1A */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER = 0x1A,   // R: fielding-position editor
    /* 0x1B */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT = 0x1B,
    /* 0x1C */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_PICK = 0x1C,    // A: swap source chosen, or the swap made
    /* 0x1D */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_CANCEL = 0x1D,  // B: swap source dropped
    /* 0x1E */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_OPEN = 0x1E,
    /* 0x1F */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CANCEL = 0x1F,
    /* 0x20 */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CURSOR_MOVE = 0x20,
    /* 0x21 */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CONFIRM = 0x21,
    /* Stadium select */
    /* 0x24 */ CHAR_SELECT_PROCESS_STADIUM_EXIT = 0x24,           // B back to the previous screen
    /* 0x25 */ CHAR_SELECT_PROCESS_STADIUM_CONFIRM = 0x25,        // stadium chosen, on to the game settings
    /* 0x26 */ CHAR_SELECT_PROCESS_STADIUM_RETURN = 0x26,         // back from the game settings
    /* 0x27 */ CHAR_SELECT_PROCESS_STADIUM_ENTER = 0x27,
    /* 0x28 */ CHAR_SELECT_PROCESS_STADIUM_CURSOR_MOVE = 0x28,
    /* 0x31 */ CHAR_SELECT_PROCESS_STADIUM_LEAVE = 0x31,          // game settings confirmed
    /* Team management */
    /* 0x38 */ CHAR_SELECT_PROCESS_TM_LOAD = 0x38,             // initTeamManagementScreen
    /* 0x39 */ CHAR_SELECT_PROCESS_TM_START_RETURN_ENTRY = 0x39, // not in game: teamManagement_startReturnEntry
    /* 0x3A */ CHAR_SELECT_PROCESS_TM_RETURN_TO_CSS = 0x3A,    // B on the confirm row
    /* 0x3B */ CHAR_SELECT_PROCESS_TM_CURSOR_MOVE = 0x3B,      // cursor moved or player picked for a swap
    /* 0x3C */ CHAR_SELECT_PROCESS_TM_CHANGE_ROSTER_VIEW = 0x3C, // L/R
    /* 0x3D */ CHAR_SELECT_PROCESS_TM_CURSOR_ENTER_ROSTER = 0x3D, // off the confirm row into the roster
    /* 0x3E */ CHAR_SELECT_PROCESS_TM_CURSOR_TO_CONFIRM = 0x3E, // cursor onto the confirm row (position 0)
    /* 0x3F */ CHAR_SELECT_PROCESS_TM_1P_TO_CPU_TEAM = 0x3F,   // 1P game: own team confirmed, edit the CPU team
    /* 0x40 */ CHAR_SELECT_PROCESS_TM_1P_TO_OWN_TEAM = 0x40,   // 1P game: B back from the CPU team
    /* 0x41 */ CHAR_SELECT_PROCESS_TM_WAIT_FOR_OTHER_TEAM = 0x41, // 2P game: confirmed first
    /* 0x42 */ CHAR_SELECT_PROCESS_TM_CANCEL_CONFIRM = 0x42,
    /* 0x43 */ CHAR_SELECT_PROCESS_TM_EXIT = 0x43,
    /* 0x44 */ CHAR_SELECT_PROCESS_TM_CANCEL_SWAP = 0x44,
    /* 0x45 */ CHAR_SELECT_PROCESS_TM_SHOW_SCOUT_FLAGS = 0x45, // challenge, 1P: after both entry animations
    /* 0x46 */ CHAR_SELECT_PROCESS_TM_SHOW_SCOUT_FLAG_PANEL = 0x46, // scout flag help closed: record 0x1D2 shows
    /* Main menu (mainMenu_updateButtonScene) */
    /* 0x54 */ CHAR_SELECT_PROCESS_MAIN_MENU_OPEN = 0x54,
    /* 0x55 */ CHAR_SELECT_PROCESS_MAIN_MENU_NO_ANIM = 0x55,   // never sent
    /* 0x56 */ CHAR_SELECT_PROCESS_MAIN_MENU_CURSOR_MOVE = 0x56,
    /* 0x57 */ CHAR_SELECT_PROCESS_MAIN_MENU_IDLE = 0x57,      // the selected button loops
    /* 0x58 */ CHAR_SELECT_PROCESS_MAIN_MENU_CONFIRM = 0x58,
} CHAR_SELECT_PROCESS;

/* One per-port step byte of gameSetUpStep's 14 x 6 step table
 * (gameSetUpStep[1 + 6 * row + port]; updateCharacterSelectProcessCode
 * clears every row). Each process starts its animation and locks the
 * cursor (START), waits for it (PLAYING), then unlocks the cursor (DONE).
 * Row 2 (gameSetUpStep[0xD + port]) is the captain-select and
 * character-select action step (css_updateTeamPanels and its handlers), row 9
 * (gameSetUpStep[0x37 + port]) the team-management one (GameSetUpStep,
 * frontend/game_set_up_step.h). */
typedef enum _SET_UP_STEP {
    /* 0 */ SET_UP_STEP_START,
    /* 1 */ SET_UP_STEP_PLAYING, // after makeCursorUnmovable
    /* 2 */ SET_UP_STEP_DONE,    // after makeCursorMovable
} SET_UP_STEP;

/* g_TeamManagement.rosterView (Ghidra: enum_rosterView). */
typedef enum _ROSTER_VIEW {
    ROSTER_VIEW_BATTING_ORDER = 0,
    ROSTER_VIEW_DEFENSIVE_ALIGNMENT = 1,
} ROSTER_VIEW;

typedef struct {
    /* 0x0000 */ controllerInputStruct playerInputs[PAD_MAX_CONTROLLERS]; // indexed by Static_Stats_Tables.playerNumberByPort
    /* 0x0018 */ u8 swapSlots[2][2];
    /* 0x001C */ u8 _001C[0xCF38 - 0x1C];
    /* 0xCF38 */ E(u16, TEAM_MANAGEMENT_PROCESS) teamManagementProcessID; // 0x80336718
    /* 0xCF3A */ s8 teamThatPaused;                 // -1 before a team is chosen
    /* 0xCF3B */ u8 playerWhoPaused;
    /* 0xCF3C */ u8 charSelectedToBeSwapped[TEAMS_PER_GAME];
    /* 0xCF3E */ u8 charSelectedToBeSwappedSlot[TEAMS_PER_GAME];
    /* 0xCF40 */ u8 editingCpuTeam;                        // 1P game: set with onePlayerEditingTeam when P1 moves on to the CPU team
    /* 0xCF41 */ u8 unkCF41;                        // only ever cleared (initTeamManagementScreen)
    /* 0xCF42 */ u8 onMainPauseMenu;
    /* 0xCF43 */ u8 onePlayerEditingTeam;           // 1P game: team index player 1 is editing (0 = own, 1 = CPU)
    /* 0xCF44 */ u8 _CF44;
    /* 0xCF45 */ E(u8, BOOL) removeSceneRequested;  // set on exit; teamManagementGraphics_steadyState removes the scene
    /* 0xCF46 */ s8 teamManagement_cursorPos[TEAMS_PER_GAME];
    /* 0xCF48 */ s8 teamManagement_prevCursorPos[TEAMS_PER_GAME];
    /* 0xCF4A */ u8 onFieldingAlignmentScreen2[2];
    /* 0xCF4C */ u8 prevOnFieldingAlignmentScreen2[2];                     // copy of onFieldingAlignmentScreen2 before a left/right press
    /* 0xCF4E */ E(u8, BOOL) teamConfirmed[TEAMS_PER_GAME];      // A on "done"; input is then masked to B only
    /* 0xCF50 */ E(u8, BOOL) waitingForOtherTeam[TEAMS_PER_GAME]; // 2P game: confirmed while the other team was not
    /* 0xCF52 */ E(u8, ROSTER_VIEW) rosterView[TEAMS_PER_GAME];
    /* 0xCF54 */ E(u8, ROSTER_VIEW) prevRosterView[TEAMS_PER_GAME]; // rosterView before an L/R press
    /* 0xCF56 */ E(u8, BOOL) swapCompleted[TEAMS_PER_GAME];      // set when the second A completes a swap
    /* 0xCF58 */ E(u8, BOOL) stanceChangeRequested[2]; // X: battingOrderProcessInputs cycles the stance
    /* 0xCF5A */ u8 _CF5A;
    /* 0xCF5B */ E(u8, BOOL) entryAnimDone[2];      // 1P game: both must finish before the cursors unlock
    /* 0xCF5D */ E(u8, BOOL) capSS_isRandomizingCursor[2]; // per captain slot: R in captain select
    /* 0xCF5F */ u8 loadMatchRelInd;                 // non-zero: leaving returns to screen 4; main_menu passes it to randomizeMatchSetup
    /* 0xCF60 */ u8 _CF60;
    /* 0xCF61 */ E(u8, BOOL) zMenuOpen[TEAMS_PER_GAME];          // Z toggles the per-character info window
    /* 0xCF63 */ E(u8, BOOL) zMenuPageLoaded[2];
    /* 0xCF65 */ E(u8, BOOL) zMenuActive[TEAMS_PER_GAME];        // window open or still animating closed
    /* 0xCF67 */ E(u8, Z_MENU_PAGE) zMenuPage[TEAMS_PER_GAME];
    /* 0xCF69 */ u8 unkCF69;                        // scoutFlagHelp_update sets this and unkCF6A once
    /* 0xCF6A */ u8 unkCF6A;
    /* 0xCF6B */ u8 scoutFlagHelpCloseRequested;                        // set when scoutFlagHelpOpen is dismissed with A/B; scoutFlagHelp_update then unloads its scene
    /* 0xCF6C */ u8 scoutFlagHelpTextBlocks[4];                     // scoutFlagHelp_open's text_initializeNewChannel handles
    /* 0xCF70 */ u8 scoutFlagHelpOpen;                        // challenge: set on resuming saved teams; blocks input until A/B
    /* 0xCF71 */ E(u8, BOOL) starMenuOpen;          // Y in challenge mode
    /* 0xCF72 */ E(u8, BOOL) starMenuActive;        // cleared once the close step finishes
    /* 0xCF73 */ E(u8, BOOL) starMenuStepStarted;   // the current starMenuDrawStep has done its setup
    /* 0xCF74 */ E(u8, STAR_MENU_DRAW_STEP) starMenuDrawStep;
    /* 0xCF75 */ s8 starMenuCursorPos;
    /* 0xCF76 */ s8 starMenuPrevCursorPos;
    /* 0xCF77 */ u8 _CF77;
    /* 0xCF78 */ E(s16, CHAR_ID) starMenuCharID;
    /* 0xCF7A */ u8 textBlocks[3];                  // text_initializeNewChannel handles, freed with text_freeBlock
    /* 0xCF7D */ E(u8, SCOUT_FLAG_MENU_STATE) scoutFlagMenuState;
    /* 0xCF7E */ E(u8, BOOL) scoutFlagMenuStepStarted; // scoutFlagMenu_update: current state has done its setup
    /* 0xCF7F */ E(u8, BOOL) scoutFlagMenuRemoveRequested; // set when the close animation ends
    /* 0xCF80 */ s8 scoutFlagsRequired[PLAYERS_PER_TEAM];          // per inMemRoster[1] player
    /* 0xCF89 */ s8 scoutFlagsAchieved[PLAYERS_PER_TEAM];
    /* 0xCF92 */ E(u8, CHECK_STARS_SCENE) challengeCheckStarsMenuSceneLoadingNumber;
    /* 0xCF93 */ u8 challengeCheckStarsMenuLoadingInd;
    /* 0xCF94 */ E(u8, BOOL) checkStarsMenuRemoveRequested; // set when the close animation ends
    /* 0xCF95 */ s8 checkStarsMenuPrevCharIndex;
    /* 0xCF96 */ s8 checkStarsMenuCharIndex;
    /* 0xCF97 */ s8 checkStarsMenuPrevStarIndex;
    /* 0xCF98 */ s8 checkStarsMenuStarIndex;
    /* 0xCF99 */ E(u8, BOOL) checkStarsMenuCharViewOpen;
    /* 0xCF9A */ u8 numberOfChallengeStarsForPlayer;
    /* 0xCF9B */ u8 _CF9B;
    /* 0xCF9C */ s16 playerIndexNoVariants;         // index into g_Challenge
    /* 0xCF9E */ E(u8, BOOL) inProgress_superStarAPlayer[2]; // 0x8033677E; Y on an unlocked superstar
    /* 0xCFA0 */ u8 _CFA0;
    /* 0xCFA1 */ E(u8, BOOL) challengeLoadingNormalMatchInd; // challenge: set on resuming saved teams, cleared once copied back
    /* 0xCFA2 */ E(u8, TEAM_MENU_TYPE) teamMenuType[PAD_MAX_CONTROLLERS];   // per port
} TeamManagementState_s; // size: 0xCFA8

// The object is 0x24C98 bytes and nothing is known to use the rest. The type
// stops here because MWCC 2.6 only keeps loads of other globals ordered after
// stores into an object whose declared size is below 0xFFFF bytes. A unit that
// defines TEAM_MANAGEMENT_LOCAL_VIEW declares the object itself.
#ifndef TEAM_MANAGEMENT_LOCAL_VIEW
extern TeamManagementState_s g_TeamManagement;
#endif

/* ---- g_InputBuffer (0x802E9F20, 0x60 bytes) --------------------------------
 * The four PADStatus records PADRead fills each frame sit at +0x20. */
typedef struct {
    /* 0x00 */ u8 _00[0x20];
    /* 0x20 */ PADStatus pads[PAD_MAX_CONTROLLERS];
    /* 0x50 */ u8 _50[0x10];
} InputBuffer_s; // size: 0x60

extern InputBuffer_s g_InputBuffer;

#endif // !__UNKNOWN_HOMES_STATIC_H_

