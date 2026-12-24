#ifndef __GAME_MATCH_SETUP_VERSUS_SCREENS_H_
#define __GAME_MATCH_SETUP_VERSUS_SCREENS_H_

#include "mssbTypes.h"
#include "game/animation/animation_init.h"

// Length of the character-indexed tables in this file. The last entry (NUM_CHOOSABLE_CHARACTERS) has no character,
// and nothing here reads it: every lookup uses a charID from 0 to NUM_CHOOSABLE_CHARACTERS - 1.
#define CHARACTER_TABLE_LENGTH (NUM_CHOOSABLE_CHARACTERS + 1)

#define VS_SITUATION_COUNT 33
// Row 0x1C of vsSituations, a pair marked in vsMatchupTable, or a captain against a captain (specialMatchup 1). Exhibition games pick it from the table; the Challenge scout star mission reuses it.
#define VS_SITUATION_SPECIAL_MATCHUP 0x1C

// One evaluated vsSituations row: the game state it requires (-1 = don't care) and the flags it
// records once chosen.
typedef struct VsSituation {
    /*0x00*/ s32 inningPhase;
    /*0x04*/ s32 unused_04;
    /*0x08*/ s32 outs;
    /*0x0C*/ s32 runnerOnFirst;
    /*0x10*/ s32 runnerOnSecond;
    /*0x14*/ s32 runnerOnThird;
    /*0x18*/ s32 tyingRunThreat; // compared with vsScreen_getTyingRunThreat
    /*0x1C*/ s32 scoreOrder;
    /*0x20*/ s32 specialMatchup;
    /*0x24*/ s32 oncePerGame;
    /*0x28*/ s32 oncePerInning;
    /*0x2C*/ s32 unused_2C;
    /*0x30*/ s32 priority;
    /*0x34*/ s32 usedThisGame;
    /*0x38*/ s32 usedThisInning;
    /*0x3C*/ s32 captainsUsed;
} VsSituation; // size: 0x40

extern VsSituation vsSituations[VS_SITUATION_COUNT];

// The camera script that started a crossfade or picture hold. The demos use the script that runs now.
#define FADE_CAMERA_SCRIPT DEMO_VALUE(g_CamScriptContext.script, (&g_pCamera->scripts[0]))

void cutscene_crossfadeTask(void);
void cutscene_holdPictureTask(void);
BOOL chooseVsScreenSituation(void);
BOOL isCaptainFielderAnimFinished(int unused);
BOOL isActorAnimFinished(int index);
void resetVsSituationsForInning(void);
void fn_3_22944(void);
void resetVsSituations(void);
BOOL vsScreen_isHumanTrailing(void);
int vsScreen_getTyingRunThreat(void);
void versusScreen_emptyLoop(void);
void championshipScreen(void);
void vsScreenSetup_update(void);
void vsScreen_update(void);
void homeRunTrot(void);
void homeRunEnd(void);
void postReplayBatterCelebration(void);
void vsScreen_advanceAndFadeOut(void);
void vsScreen_finish(void);
void cutscene_moveActorsToTargets(void);

extern AnimSetupEntry animSetupScriptEntries[18];
extern u8 *animSetupScripts[4];
extern s32 homeRunCameraMotionIDs[]; // [CHARACTER_TABLE_LENGTH]
extern s32 singleCameraMotionIDs[]; // [CHARACTER_TABLE_LENGTH]
extern s32 doubleCameraMotionIDs[]; // [CHARACTER_TABLE_LENGTH]
extern s32 tripleCameraMotionIDs[]; // [CHARACTER_TABLE_LENGTH]
extern s32 captainCameraMotionIDs[6];
extern s32 championshipCameraMotionIDs[6];
extern s32 cameraTargetBodyParts[]; // model part the camera looks at

#endif // !__GAME_MATCH_SETUP_VERSUS_SCREENS_H_
