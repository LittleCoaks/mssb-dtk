#ifndef __MAIN_TEAM_MANAGEMENT_ROSTER_DATA_H_
#define __MAIN_TEAM_MANAGEMENT_ROSTER_DATA_H_

// The rosters, lineups and statistics defined in roster_data.c.

#include "mssbTypes.h"
#include "Dolphin/pad.h"
#include "game/character_stats.h"
#include "main/system/scene_task_list.h"
#include "main/ui/ui_records.h"
#include "game/stats/result_stats.h"

extern CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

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

#endif // !__MAIN_TEAM_MANAGEMENT_ROSTER_DATA_H_
