#ifndef __CHALLENGE_STATE_H_
#define __CHALLENGE_STATE_H_

#include "mssbTypes.h"
#include "game/challenge/challenge_items.h"
#include "menus/challenge/challenge_map_actors.h"
#include "menus/challenge/challenge_map_objects.h"

#define STAR_MISSIONS_PER_CHARACTER 10

typedef enum _CHALLENGE_CAPTAIN {
    CHALLENGE_CAPTAIN_NONE = -1, // no captain; menuWork->nextArea holds this when no next area is set
    CHALLENGE_CAPTAIN_MARIO,
    CHALLENGE_CAPTAIN_PEACH,
    CHALLENGE_CAPTAIN_WARIO,
    CHALLENGE_CAPTAIN_DK,
    CHALLENGE_CAPTAIN_YOSHI,
    CHALLENGE_CAPTAIN_BOWSER,
} CHALLENGE_CAPTAIN;

typedef enum _CHARACTER_VARIANT_CLASSIFICATION {
    CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT,
    CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT,
} CHARACTER_VARIANT_CLASSIFICATION;

// starMissionStatus: values >= 0 are progress counters (bit 0 / bit 4 also track the two halves of
// STAR_MISSION_TYPE_STAR_PITCH_AND_STAR_SWING); negative values mean completed.
typedef enum _STAR_MISSION_TRACKING {
    STAR_MISSION_TRACKING_COMPLETED_SAVED = -2, // completed in an earlier game and written to the save
    STAR_MISSION_TRACKING_COMPLETED_CONDITIONALLY = -1, // completed in this game; kept or reset by the game result
    STAR_MISSION_TRACKING_NOT_COMPLETED = 0,
    STAR_MISSION_TRACKING_TRACK1_COMPLETION = 1,
} STAR_MISSION_TRACKING;

// Completed values are negative (COMPLETED_SAVED and COMPLETED_CONDITIONALLY).
#define STAR_MISSION_IS_COMPLETED(status) ((status) < 0)

typedef enum _CHALLENGE_RECRUITMENT_CD {
    CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED,
    CHALLENGE_RECRUITMENT_CD_RECRUITED,
    CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM,
} CHALLENGE_RECRUITMENT_CD;

typedef struct _starMissionTrackingPair {
    /*0x000*/ E(s8, STAR_MISSION_TRACKING) starMissionStatus;
    /*0x001*/ u8 shownOnPauseMenu;
} starMissionTrackingPair;

// Per-character scout flag record: seeds the tracker's captain / variant and gives the scout flags
// needed to recruit the character, by difficulty and captain.
typedef struct _ScoutFlagTable {
    /*0x00*/ E(u8, CHALLENGE_CAPTAIN) challengeCaptain;
    /*0x01*/ E(s8, CHARACTER_VARIANT_CLASSIFICATION) variantClassification;
    /*0x02*/ u8 sizeClass; // 0 smallest to 4 largest; orders the ending's team picture
    /*0x03*/ E(u8, BOOL) flies;
    /*0x04*/ s8 flagsRequired[4][6]; // [difficulty][CHALLENGE_CAPTAIN]
} ScoutFlagTable; // size: 0x1C

extern ScoutFlagTable scoutFlagTables[]; // [(NUM_CHOOSABLE_CHARACTERS + 1)]

// This is pack disabled in ghidra.
typedef struct _ChallengeTrackingStruct {
    /*0x000*/ ScoutFlagTable* scoutFlagPointer;
    /*0x004*/ E(u8, CHALLENGE_CAPTAIN) challengeCaptain; // Created by retype action
    /*0x005*/ E(s8, CHARACTER_VARIANT_CLASSIFICATION) variantClassification;
    /*0x006*/ s8 scoutFlagsAchieved;
    /*0x007*/ u8 savedScoutFlagsAchieved; // copy taken before a match, put back if it is not won
    /*0x008*/ u8 minigamesWonBits; // bit per minigame opponent beaten with the character on the team
    /*0x009*/ starMissionTrackingPair inGameMissionTracker[STAR_MISSIONS_PER_CHARACTER];
    /*0x01D*/ starMissionTrackingPair saveFileMissionTracker[STAR_MISSIONS_PER_CHARACTER];
    /*0x031*/ E(u8, CHALLENGE_RECRUITMENT_CD) recruitmentStatus;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
} ChallengeTrackingStruct; // size: 0x34

// Saved Challenge-mode lineup slot.
typedef struct _SavedChallengeSlot {
    /*0x0*/ s16 charID;
    /*0x2*/ s8 battingOrder;
    /*0x3*/ union {
        u8 fieldingPosition;
        E(s8, FIELDING_POSITION) signedFieldingPosition;
    };
    /*0x4*/ u8 handedness; // FieldingArm * 2 + BattingStance
    /*0x5*/ u8 _5;
} SavedChallengeSlot; // size: 0x6

// ChallengeState.screenMode: what the map screen is showing. The map actors stop in FROZEN, GROWTH_MENU and
// MENU_OPEN (mapActors_updateTask). The map objects update their models in every mode except MENU_OPEN
// (challengeBoard_draw), and their task returns early in FROZEN, GROWTH_MENU and MENU_OPEN.
typedef enum ChallengeScreenMode {
    CHALLENGE_SCREEN_MODE_NORMAL = 0,         // the map
    CHALLENGE_SCREEN_MODE_FROZEN = 1,         // debug toggle: the map is drawn, the actors stop
    CHALLENGE_SCREEN_MODE_GROWTH_MENU = 2,    // full-screen growth menu, the map is not drawn
    CHALLENGE_SCREEN_MODE_MENU_OPEN = 3,      // a window or the pause menu is over the map
    CHALLENGE_SCREEN_MODE_NO_ACTORS = 4,      // the map actors are left out of the frame
} ChallengeScreenMode;

// ChallengeMapNode.state: where a map node stands.
typedef enum ChallengeNodeState {
    CHALLENGE_NODE_STATE_OPEN = 0,
    CHALLENGE_NODE_STATE_LOCKED = 1,   // its area is not open yet; mapEvent_openNextArea sets OPEN
    CHALLENGE_NODE_STATE_BEATEN = 2,   // beaten here; set while the marker shows (raiseCaptainMarker) or during the wait (markCaptainNode)
    CHALLENGE_NODE_STATE_DONE = 3,     // set when the wait after beating the captain ends, and for Bowser's node; BEATEN and DONE both show the marker
} ChallengeNodeState;

// ChallengeMapNode.eventKind: what happens when the player stops there.
typedef enum _CHALLENGE_NODE_KIND {
    CHALLENGE_NODE_CAPTAIN = 0,
    CHALLENGE_NODE_MINIGAME = 1, // no node starts with it
    CHALLENGE_NODE_EMPTY = 2,
    CHALLENGE_NODE_TOY_FIELD = 4,
    CHALLENGE_NODE_BARRIER = 5, // in front of Bowser's area
    CHALLENGE_NODE_SHOP = 6,
    CHALLENGE_NODE_WARP_7 = 7, // the secret map's two warps
    CHALLENGE_NODE_WARP_8 = 8
} CHALLENGE_NODE_KIND;

// A node of the Challenge map. challengeMapNodes holds the starting values for each captain.
// challenge_tables.h has the typedef, because model.c gives the name to a type of its own.
struct _ChallengeMapNode {
    /* 0x0 */ s16 index;
    /* 0x2 */ E(u8, CHALLENGE_CAPTAIN) area;    // captain whose area the node is in
    /* 0x3 */ E(u8, ChallengeNodeState) state;
    /* 0x4 */ E(u8, CHALLENGE_NODE_KIND) eventKind;
    /* 0x5 */ E(u8, CHALLENGE_CAPTAIN) captain; // 0xFF if none
    /* 0x6 */ E(u8, BOOL) isBlocked;            // set while Bowser's barrier stands
    /* 0x7 */ u8 minigameOpponent;              // 0xFF in every initial node
    /* 0x8 */ E(u8, BOOL) walkThrough;          // the player keeps walking the way he came
    /* 0x9 */ u8 _9;
}; // size: 0xA

// Whole Challenge-mode state block: per-character star mission tracking, then lineup and scout flag state.
typedef struct _ChallengeState {
    /*0x0000*/ ChallengeTrackingStruct characters[NUM_CHOOSABLE_CHARACTERS];
    /*0x0AF8*/ ChallengeTrackingStruct carriedCharacters[NUM_CHOOSABLE_CHARACTERS]; // characters[] as the last campaign left them
    /*0x15F0*/ u8 carriedSecretMapUsed;
    /*0x15F1*/ s8 carriedItems[20]; // every item owned at the end of an earlier campaign of this file
    /*0x1605*/ u8 _1605;
    /*0x1606*/ s8 fileCleared; // set when a campaign reaches its ending
    /*0x1607*/ u8 _1607[0x1610 - 0x1607];
    /*0x1610*/ union {
        MapActor mapActors[CHALLENGE_MAP_ACTOR_COUNT]; // indexed by MAP_ACTOR_ID
        struct { // the map nodes of the first two actors
            u8 _1610[0x16BE - 0x1610];
            /*0x16BE*/ s16 previousNode; // the player's
            /*0x16C0*/ s16 targetNode;
            /*0x16C2*/ s16 currentNode;
            /*0x16C4*/ u8 _16C4[0x1796 - 0x16C4];
            /*0x1796*/ s16 bowserJrPreviousNode;
            /*0x1798*/ s16 bowserJrTargetNode;
            /*0x179A*/ s16 bowserJrCurrentNode;
        };
    };
    /*0x21E0*/ MapObject mapObjects[CHALLENGE_MAP_OBJECT_COUNT]; // indexed by MAP_OBJECT_ID
    /*0x372C*/ u8 _372C[0x40B8 - 0x372C];
    /*0x40B8*/ SavedChallengeSlot savedLineup[PLAYERS_PER_TEAM];
    /*0x40EE*/ struct _ChallengeMapNode mapNodes[51];
    /*0x42EC*/ s32 gamesPlayed;
    /*0x42F0*/ u8 _42F0[0x43BC - 0x42F0];
    /*0x43BC*/ s16 coins; // the save check rejects values outside 0..1000
    /*0x43BE*/ s16 previousCoins; // before the last change
    /*0x43C0*/ s16 scoutTargetTrackerIdx; // characters[] index of the character the current scout mission is about
    /*0x43C2*/ s8 itemOwned[0x43D6 - 0x43C2]; // indexed by CHALLENGE_SHOP_ITEM
    /*0x43D6*/ u8 charIsSuperstar[NUM_CHOOSABLE_CHARACTERS]; // indexed by CHAR_ID; challenge-mode counterpart of superstarUnlocked
    /*0x440C*/ u8 areaOpen[0x4415 - 0x440C]; // indexed by CHALLENGE_CAPTAIN
    /*0x4415*/ u8 difficulty; // row of the scout flag max tables and the CPU star buff tables
#if VERSION >= VERSION_JP // the demos keep no copy of the cleared difficulty
    /*0x4416*/ u8 clearedDifficulty; // save select shows it on a cleared file; also set when a campaign starts
#endif
    /*0x4417*/ u8 _4417;
    /*0x4418*/ u8 bowserJrCounter; // 0 to 5; a match against Bowser Jr. adds 1 when won, takes 1 when lost
    /*0x4419*/ u8 bowserJrCounterStart; // bowserJrCounter's value when the campaign started; never read
    /*0x441A*/ E(u8, BOOL) barrierBreakPending; // Bowser's area is open, but its barrier still stands
    /*0x441B*/ u8 inProgress; // cleared when the ending starts
    /*0x441C*/ E(u8, CHALLENGE_CAPTAIN) captain; // column of the scout flag max tables
    /*0x441D*/ E(u8, CHAR_ID) captainCharID;
    /*0x441E*/ E(u8, CHALLENGE_CAPTAIN) opponentCaptain;
    /*0x441F*/ union {
        E(u8, CHAR_ID) opponentCaptainCharID;
        E(s8, CHAR_ID) signedOpponentCaptainCharID;
    };
    /*0x4420*/ u8 minigameOpponent; // 0 to 4, the last one met on the map
    /*0x4421*/ u8 _4421;
    /*0x4422*/ u8 stage; // column of challengeIntermediateStarBUffs_CPU; >= 4 / >= 5 gate the Bowser fight handling
    /*0x4423*/ u8 minigameOpponentsBeatenCount;
    /*0x4424*/ E(u8, BOOL) clearedThisCampaign; // set by challenge_markCleared, cleared by both campaign starts; never read
    /*0x4425*/ u8 _4425; // set with fileCleared by challenge_markCleared, cleared only by a new campaign on an uncleared file; never read
    /*0x4426*/ u8 captainsBeatenBits; // bit per CHALLENGE_CAPTAIN
    /*0x4427*/ u8 captainsMetBits;
    /*0x4428*/ u8 minigameOpponentsBeatenBits;
    /*0x4429*/ u8 toyFieldWon;
    /*0x442A*/ E(u8, BOOL) secretMapUsed;
    /*0x442B*/ u8 bowserJrMeetings; // these four stop at 3
    /*0x442C*/ u8 bowserJrWins;
    /*0x442D*/ u8 bowserJrLosses;
    /*0x442E*/ u8 bowserJrDraws;
    /*0x442F*/ E(u8, BOOL) bowserJrOnMap;
    /*0x4430*/ u8 _4430;
    /*0x4431*/ u8 minigameOpponentMet[5];
    /*0x4436*/ u8 _4436;
    /*0x4437*/ s8 _4437;
    /*0x4438*/ u8 _4438;
    /*0x4439*/ E(u8, BOOL) barrierStands; // the barrier in front of Bowser's area
    /*0x443A*/ u8 _443A; // the debug menu's fade page cycles 0x443B, 0x443D, 0x4437, 0x4440, 0x4442 and 0x443A through 0-3
                         // and 0x443F through 0-2, beside the *PlainFade flags; nothing else reads them
    /*0x443B*/ s8 _443B;
    /*0x443C*/ s8 minigamePlainFade; // 1: fade out before the minigame instead of showing the captains' portraits
    /*0x443D*/ s8 _443D;
    /*0x443E*/ s8 bowserJrPlainFade;
    /*0x443F*/ s8 _443F;
    /*0x4440*/ s8 _4440;
    /*0x4441*/ s8 toyFieldPlainFade;
    /*0x4442*/ s8 _4442;
    /*0x4443*/ s8 matchPlainFade;
    /*0x4444*/ u8 _4444;
    /*0x4445*/ u8 resumeSavedTeams;
    /*0x4446*/ E(u8, BOOL) castleOpenShown;       // the map showed that Bowser's area opened
    /*0x4447*/ E(u8, BOOL) finalMatchOpenShown; // the same for Bowser's own last match
    /*0x4448*/ s8 walkDirection; // challengeMapNodeLinks column
    /*0x4449*/ u8 _4449;
    /*0x444A*/ E(u8, BOOL) itemEquipped; // set by buying an item that can be equipped, cleared by the next match
    /*0x444B*/ E(s8, CHALLENGE_SHOP_ITEM) currentShopItem; // CHALLENGE_SHOP_ITEM_NONE if none
    /*0x444C*/ E(s8, CHALLENGE_SHOP_ITEM) previousShopItem;
    /*0x444D*/ E(u8, BOOL) recruitedChar[NUM_CHOOSABLE_CHARACTERS];
    /*0x4483*/ u8 newSuperstar[NUM_CHOOSABLE_CHARACTERS]; // indexed by CHAR_ID; every mission done in the last match
    /*0x44B9*/ s8 starEarned[NUM_CHOOSABLE_CHARACTERS]; // indexed by CHAR_ID; a mission done in the last match
    /*0x44EF*/ s8 finalBowserMatch; // Bowser's last match, in his own castle
    /*0x44F0*/ s8 finalBowserMatchPlayed;
    /*0x44F1*/ u8 scoutMissionPending; // set when a scout mission starts, cleared when it hands over to a star mission
    /*0x44F2*/ E(u8, ChallengeScreenMode) screenMode; // see ChallengeScreenMode
    /*0x44F3*/ E(u8, BOOL) eventActive; // the map's actors only touch the player while it is clear
    /*0x44F4*/ E(s8, BOOL) isEndingScene;
    /*0x44F5*/ u8 _44F5;
    /*0x44F6*/ E(u8, BOOL) lostOrDrew;
    /*0x44F7*/ E(u8, BOOL) playedWithoutKoopaGreen; // some match was played without him
    /*0x44F8*/ s8 minigameLinesLeft[5]; // 3 at first, by minigame opponent; picks the script of the next talk
    /*0x44FD*/ s8 toyFieldLinesLeft;
    /*0x44FE*/ s8 captainLastResult[6]; // 0 win, 1 loss, 2 draw
    /*0x4504*/ s8 bowserJrLastResult;
    /*0x4505*/ E(u8, BOOL) introShown;
    /*0x4506*/ u8 _4506[2];
} ChallengeState; // size: 0x4508

extern ChallengeState g_Challenge;

// Byte offset of a ChallengeState member, for code that walks the block through a byte pointer.
#define CHALLENGE_STATE_OFFSET(member) ((u32) & ((ChallengeState*)0)->member)

// Innings rules by challengeDifficulty.
typedef struct _ChallengeInningRule {
    /*0x0*/ u8 inningLimit;
    /*0x1*/ u8 finalBossInningLimit; // used against Bowser's team
    /*0x2*/ u8 mercyThreshold;       // run lead that ends the game
} ChallengeInningRule; // size: 0x3

extern ChallengeInningRule challengeInnings[4];

#endif
