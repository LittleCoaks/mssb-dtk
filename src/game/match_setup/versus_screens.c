#define SQRT2_LINKAGE static
#include "game/match_setup/versus_screens.h"
#include "game/challenge/scout_state.h"
#include "game/challenge/star_mission_data.h"
#define REP_HEADER_DATA_FN getRepHeaderData_versus_screens
#include "header_rep_data.h"

#include "game/UnknownHomes_Game.h"
#include "game/camera/camera_script.h"
#include "game/camera/camera.h"
#include "static/UnknownHomes_Static.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/scene_task_list.h"
#include "game/ball/ball_physics.h"
#include "game/pitching/pitcher.h"
#include "game/batting/batter.h"
#include "game/baserunning/runner.h"
#include "game/fielding/fielder.h"
#include "game/match_setup/ai_defaults.h"
#include "game/animation/animation_init.h"
#include "game/math/game_math.h"
#include "Dolphin/mtx.h"
#include "stl/math.h"
#include "stl/string.h"
#include "stl/stdlib.h"
#include "HugeAnimStruct.h"

#define VS_SITUATION_COUNT 33
#define VS_SCREEN_ENTRY_COUNT 13
#define CHARACTER_COUNT 55

extern void SetGameStatus(GAME_STATUS status);
extern BOOL checkForButtonPressToSkip(int a, int b);
extern void fn_8001D074(int index, int enable);
extern void resetAndRunAnimations(int arg);
extern void fn_3_8C104(int arg);
extern int fn_3_6B4C8(void);
extern void minigameWinnerStars_stop(void);
extern void camScript_stop(void);
extern void camScript_releaseFov(void);
extern void fn_3_21AA8(void);
extern void setScissorMode(int mode);
extern void transitionToReplay(void);
extern void replaceGameStructs_postReplay(int arg);
extern u32 playCharacterSound(int charID, int soundCode);
extern BOOL decideScoutFlagMission(void);

extern s8 lbl_803C6CF8[0x708];
extern u8 lbl_8037169C[0x1C];
extern u8 animRelated[0x124];
extern s16 lbl_3_data_7F7C[][4];

// One evaluated vsSituations row: the game state it requires (-1 = don't care) and the flags it
// records once chosen.
typedef struct VsSituation {
    /*0x00*/ s32 inningPhase;
    /*0x04*/ s32 _04;
    /*0x08*/ s32 outs;
    /*0x0C*/ s32 runnerOnFirst;
    /*0x10*/ s32 runnerOnSecond;
    /*0x14*/ s32 runnerOnThird;
    /*0x18*/ s32 leadRequirement;
    /*0x1C*/ s32 scoreOrder;
    /*0x20*/ s32 captainMatchup;
    /*0x24*/ s32 _24;
    /*0x28*/ s32 _28;
    /*0x2C*/ s32 _2C;
    /*0x30*/ s32 _30;
    /*0x34*/ s32 _34;
    /*0x38*/ s32 _38;
    /*0x3C*/ s32 _3C;
} VsSituation; // size: 0x40

AnimSetupEntry lbl_3_data_1D28[18] = {
    { {0.0f, 0.0f, 15.0f}, 0.0f, 2, 0, 0, 0, 1, 0, 0, 0, {0, 0} },
    { {0.0f, 0.0f, -3.0f}, 0.0f, 2, 0, 1, 0, 1, 0, 0, 0, {0, 0} },
    { {2e+01f, 0.0f, 25.0f}, 0.6f, 2, 0, 2, 0, 1, 0, 0, 0, {0, 0} },
    { {12.0f, 0.0f, 4e+01f}, 0.0f, 2, 0, 3, 0, 1, 0, 0, 0, {0, 0} },
    { {-2e+01f, 0.0f, 25.0f}, -0.6f, 2, 0, 4, 0, 1, 0, 0, 0, {0, 0} },
    { {-12.0f, 0.0f, 4e+01f}, 0.0f, 2, 0, 5, 0, 1, 0, 0, 0, {0, 0} },
    { {-4e+01f, 0.0f, 67.0f}, 0.0f, 2, 0, 6, 0, 1, 0, 0, 0, {0, 0} },
    { {0.0f, 0.0f, 85.0f}, 0.0f, 2, 0, 7, 0, 1, 0, 0, 0, {0, 0} },
    { {4e+01f, 0.0f, 67.0f}, 0.0f, 2, 0, 8, 0, 1, 0, 0, 0, {0, 0} },
    { {-0.0f, 0.0f, 0.6f}, -0.85f, 59, 0, 9, 2, 1, 0, 0, 0, {0, 0} },
    { {0.15f, 0.0f, 0.3f}, -0.85f, 60, 40, 9, 2, 1, 0, 0, 0, {0, 0} },
    { {0.1f, 0.0f, 0.5f}, -0.85f, 60, 0, 9, 2, 1, 0, 0, 0, {0, 0} },
    { {0.0f, -0.09f, 16.8f}, 0.0f, 69, 0, 0, 0, 1, 0, 0, 0, {0, 0} },
    { {0.0f, -0.09f, 16.8f}, 0.0f, 69, 0, 0, 0, 1, 0, 0, 0, {0, 0} },
    { {-1.2f, 0.0f, -2.2f}, -2.9f, 69, 0, 1, 0, 1, 0, 0, 0, {0, 0} },
    { {-1.2f, 0.0f, -2.2f}, -2.9f, 69, 0, 1, 0, 1, 0, 0, 0, {0, 0} },
    { {0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, {0, 0} },
    { {0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, {0, 0} }
};

u8 lbl_3_data_1F20[8] = {18, 23, 11, 14, 10, 254, 0, 0};

u8 lbl_3_data_1F28[8] = {18, 24, 11, 14, 16, 254, 0, 0};

u8 lbl_3_data_1F30[8] = {18, 26, 12, 15, 17, 2, 9, 254};

u8 lbl_3_data_1F38[8] = {18, 25, 13, 14, 17, 4, 10, 254};

u8 *animSetupScripts[4] = {
    lbl_3_data_1F20, lbl_3_data_1F28, lbl_3_data_1F30, lbl_3_data_1F38,
};

s8 lbl_3_data_1F50[VS_SITUATION_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1,
};

s32 lbl_3_data_1F74[VS_SITUATION_COUNT] = {
    85, 86, 87, 88, 85, 86, 87, 88,
    89, 85, 86, 87, 88, 89, 91, 92,
    93, 94, 91, 92, 93, 94, 96, 91,
    92, 93, 94, 96, 96, 90, 90, 96,
    96,
};

s32 homerun_cameraSceneIDs[CHARACTER_COUNT] = {
    79, 79, 79, 79, 79, 79, 79, 79,
    79, 79, 79, 79, 79, 79, 79, 79,
    79, 79, 79, 79, 79, 79, 79, 79,
    79, 79, 79, 79, 79, 79, 79, 79,
    79, 79, 79, 79, 79, 79, 79, 79,
    79, 79, 79, 79, 79, 79, 79, 79,
    79, 79, 79, 79, 79, 79, 79,
};

s32 lbl_3_data_20D4[CHARACTER_COUNT] = {
    82, 82, 82, 82, 82, 82, 82, 82,
    82, 82, 82, 82, 82, 82, 82, 82,
    82, 82, 82, 82, 82, 82, 82, 82,
    82, 82, 82, 82, 82, 82, 82, 82,
    82, 82, 82, 82, 82, 82, 82, 82,
    82, 82, 82, 82, 82, 82, 82, 82,
    82, 82, 82, 82, 82, 82, 82,
};

s32 lbl_3_data_21B0[CHARACTER_COUNT] = {
    83, 83, 83, 83, 83, 83, 83, 83,
    83, 83, 83, 83, 83, 83, 83, 83,
    83, 83, 83, 83, 83, 83, 83, 83,
    83, 83, 83, 83, 83, 83, 83, 83,
    83, 83, 83, 83, 83, 83, 83, 83,
    83, 83, 83, 83, 83, 83, 83, 83,
    83, 83, 83, 83, 83, 83, 83,
};

s32 lbl_3_data_228C[CHARACTER_COUNT] = {
    84, 84, 84, 84, 84, 84, 84, 84,
    84, 84, 84, 84, 84, 84, 84, 84,
    84, 84, 84, 84, 84, 84, 84, 84,
    84, 84, 84, 84, 84, 84, 84, 84,
    84, 84, 84, 84, 84, 84, 84, 84,
    84, 84, 84, 84, 84, 84, 84, 84,
    84, 84, 84, 84, 84, 84, 84,
};

s32 lbl_3_data_2368[6] = {101, 101, 101, 101, 101, 101};

s32 lbl_3_data_2380[6] = {102, 102, 102, 102, 102, 102};

VsSituation vsSituations[VS_SITUATION_COUNT] = {
    { 1, -1, -1, -1, 1, 0, -1, -1, -1, 0, 1, -1, 96, 0, 0, 0 },
    { 1, -1, -1, -1, 0, 1, -1, -1, -1, 0, 1, -1, 97, 0, 0, 0 },
    { 1, -1, -1, 0, 1, 1, -1, -1, -1, 0, 1, -1, 98, 0, 0, 0 },
    { 1, -1, -1, 1, 1, 1, -1, -1, -1, 0, 1, -1, 99, 0, 0, 0 },
    { 2, -1, -1, -1, 1, 0, 1, -1, -1, 0, 1, -1, 96, 0, 0, 0 },
    { 2, -1, -1, -1, 0, 1, 1, -1, -1, 0, 1, -1, 97, 0, 0, 0 },
    { 2, -1, -1, 0, 1, 1, 1, -1, -1, 0, 1, -1, 98, 0, 0, 0 },
    { 2, -1, -1, 1, 1, 1, -1, -1, -1, 0, 1, -1, 99, 0, 0, 0 },
    { 2, -1, -1, -1, 1, -1, -1, -1, 1, 0, 1, 1, 100, 0, 0, 0 },
    { 3, -1, -1, -1, 1, 0, 1, -1, -1, 0, 1, -1, 96, 0, 0, 0 },
    { 3, -1, -1, -1, 0, 1, 1, -1, -1, 0, 1, -1, 97, 0, 0, 0 },
    { 3, -1, -1, 0, 1, 1, 1, -1, -1, 0, 1, -1, 98, 0, 0, 0 },
    { 3, -1, -1, 1, 1, 1, -1, -1, -1, 0, 1, -1, 99, 0, 0, 0 },
    { 3, -1, -1, -1, 1, -1, -1, -1, 1, 0, 1, 1, 100, 0, 0, 0 },
    { 1, -1, -1, -1, 1, 0, -1, -1, -1, 0, 1, 1, 96, 0, 0, 0 },
    { 1, -1, -1, -1, 0, 1, -1, -1, -1, 0, 1, 1, 97, 0, 0, 0 },
    { 1, -1, -1, 0, 1, 1, -1, -1, -1, 0, 1, 1, 98, 0, 0, 0 },
    { 1, -1, -1, 1, 1, 1, -1, -1, -1, 0, 1, 1, 99, 0, 0, 0 },
    { 2, -1, -1, -1, 1, 0, 2, -1, -1, 0, 1, 1, 96, 0, 0, 0 },
    { 2, -1, -1, -1, 0, 1, 2, -1, -1, 0, 1, 1, 97, 0, 0, 0 },
    { 2, -1, -1, 0, 1, 1, 2, -1, -1, 0, 1, 1, 98, 0, 0, 0 },
    { 2, -1, -1, 1, 1, 1, -1, -1, -1, 0, 1, 1, 99, 0, 0, 0 },
    { 2, -1, -1, -1, 1, -1, -1, -1, 1, 0, 1, 1, 100, 0, 0, 0 },
    { 3, -1, -1, -1, 1, 0, 2, -1, -1, 0, 1, 1, 96, 0, 0, 0 },
    { 3, -1, -1, -1, 0, 1, 2, -1, -1, 0, 1, 1, 97, 0, 0, 0 },
    { 3, -1, -1, 0, 1, 1, 2, -1, -1, 0, 1, 1, 98, 0, 0, 0 },
    { 3, -1, -1, 1, 1, 1, -1, -1, -1, 0, 1, 1, 99, 0, 0, 0 },
    { 3, -1, -1, -1, 1, -1, -1, -1, 1, 0, 1, 1, 100, 0, 0, 0 },
    { 1, -1, -1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 100, 0, 0, 0 },
    { 4, -1, 2, -1, -1, -1, -1, 0, -1, 0, 1, 1, 99, 0, 0, 0 },
    { 4, -1, 2, -1, -1, -1, -1, 1, -1, 0, 1, 1, 99, 0, 0, 0 },
    { 4, -1, -1, -1, -1, -1, -1, -1, 1, 0, 1, 1, 100, 0, 0, 0 },
    { 4, -1, -1, -1, -1, -1, -1, -1, 1, 0, 1, 1, 100, 0, 0, 0 },
};

u8 vsMatchupTable[CHARACTER_COUNT][CHARACTER_COUNT] = {
    { 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

s32 lbl_3_data_37AC[CHARACTER_COUNT] = {
    56, 57, 58, 59, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 77, 77,
    78, 78, 78, 79, 80, 69, 69, 69,
    69, 81, 81, 81, 81, 82, 83, 84,
    85, 86, 68, 76, 72, 72, 72, 72,
    87, 87, 87, 87, 79, 79, 26,
};

s32 lbl_3_data_3888[CHARACTER_COUNT] = {
    120, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 121, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118,
};

s32 lbl_3_data_3964[CHARACTER_COUNT] = {
    120, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 121, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118, 118,
    118, 118, 118, 118, 118, 118, 118,
};

typedef struct VsScreenEntry {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ f32 angle;
    /*0x10*/ f32 targetAngle;
    /*0x14*/ f32 offset;
    /*0x18*/ f32 _18;
    /*0x1C*/ f32 radius;
    /*0x20*/ u8 _20[8];
    /*0x28*/ u8 done;
    /*0x29*/ u8 active;
    /*0x2A*/ u8 _2A[2];
} VsScreenEntry; // size: 0x2C

typedef struct VsScreenState {
    /*0x000*/ VsScreenEntry entries[VS_SCREEN_ENTRY_COUNT];
    /*0x23C*/ s16 frame;
    /*0x23E*/ s16 endFrame;
    /*0x240*/ s16 _240[VS_SCREEN_ENTRY_COUNT];
    /*0x25A*/ s16 _25A;
    /*0x25C*/ u8 _25C;
    /*0x25D*/ u8 _25D;
    /*0x25E*/ u8 _25E;
    /*0x25F*/ u8 _25F;
    /*0x260*/ s8 situation;
    /*0x261*/ u8 _261[VS_SCREEN_ENTRY_COUNT];
    /*0x26E*/ u8 _26E[VS_SCREEN_ENTRY_COUNT];
    /*0x27B*/ s8 _27B;
    /*0x27C*/ s8 _27C;
    /*0x27D*/ u8 _27D;
    /*0x27E*/ u8 _27E;
    /*0x27F*/ s8 _27F;
    /*0x280*/ s8 _280;
} VsScreenState;

extern VsScreenState *lbl_3_common_bss_1323C;

typedef struct VsAnimObject {
    /*0x00*/ u8 _00[0x62];
    /*0x62*/ s16 _62;
    /*0x64*/ s16 _64;
    /*0x66*/ s16 _66;
    /*0x68*/ s16 _68;
    /*0x6A*/ s16 _6A;
} VsAnimObject;

#define ANIM_OBJ(i) ((VsAnimObject*)hugeAnimStruct.objects[i])

typedef struct VsFadeItem {
    /*0x00*/ u8 _00[0x1E];
    /*0x1E*/ u16 frame;
    /*0x20*/ u16 alpha;
    /*0x22*/ s16 _22;
} VsFadeItem;

typedef struct VsFadeParams {
    /*0x00*/ f32 _00;
    /*0x04*/ u8 _04[0x10];
    /*0x14*/ s16 _14;
    /*0x16*/ u8 _16;
    /*0x17*/ u8 _17;
    /*0x18*/ u8 _18;
    /*0x19*/ u8 _19;
    /*0x1A*/ u8 _1A;
    /*0x1B*/ u8 _1B;
    /*0x1C*/ u8 _1C;
    /*0x1D*/ u8 _1D;
} VsFadeParams;

extern VsFadeParams lbl_803C5090;

s32 lbl_3_data_3A40[55] = {
    0x78, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x76, 0x76, 0x79, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
};

s32 lbl_3_data_3B1C[6] = {
    0x11C, 0x11D, 0x11E, 0x11A, 0x11F, 0x11B,
};

s32 lbl_3_data_3B34[6] = {
    0x11C, 0x11D, 0x11E, 0x11A, 0x11F, 0x11B,
};

s32 lbl_3_data_3B4C[54] = {
    0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9,
    0x9, 0x4E, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9,
    0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9,
    0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9,
    0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x34, 0x9,
    0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9,
    0x9, 0x9, 0x9, 0x9, 0x9, 0x9,
};

static struct {
    s32 state;
    u8 _04[0x24];
} lbl_3_bss_A0;
static s32 lbl_3_bss_9C;
static s32 pad_05_00000098_bss;

static inline void vsScreenAdvanceFrame(void) {
    if (lbl_3_common_bss_1323C->frame < 0x7FFE) {
        lbl_3_common_bss_1323C->frame++;
    } else {
        lbl_3_common_bss_1323C->frame = 0x7FFF;
    }
}

static inline void vsScreenBegin(int mode) {
    s32 i;

    for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
        lbl_3_common_bss_1323C->_240[i] = -1;
        memset(&lbl_3_common_bss_1323C->entries[i], 0, sizeof(VsScreenEntry));
        lbl_3_common_bss_1323C->_261[i] = 0;
    }
    resetAndRunAnimations(0);
    lbl_3_common_bss_1323C->_25C = 1;
    lbl_3_common_bss_1323C->frame = 0;
    lbl_3_common_bss_1323C->_27C = 0;
    lbl_3_common_bss_1323C->_25D = mode;
    lbl_3_common_bss_1323C->_25F = 1;
    lbl_3_common_bss_1323C->_27D = 0;
    lbl_3_common_bss_1323C->_27E = 0;
    lbl_3_common_bss_1323C->_25A = 0;
    lbl_3_common_bss_1323C->_280 = 1;
}

// .text:0x00024708 size:0x2E0 mapped:0x8066379C
void fn_3_24708(void) {
    VsAnimObject *obj;
    InMemRunnerType *runner;
    s32 i;

    for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
        f32 dist;

        obj = ANIM_OBJ(i);

        if (obj == NULL) {
            continue;
        }
        if (lbl_3_common_bss_1323C->entries[i].active != 1) {
            continue;
        }
        if (lbl_3_common_bss_1323C->_27F == 3 && lbl_3_common_bss_1323C->entries[i].radius > (f32)obj->_68) {
        } else if (i <= 8) {
            dist = PSVECDistance((Vec *)&g_Fielders[i], (Vec *)&lbl_3_common_bss_1323C->entries[i]);
        } else if (i <= 12) {
            Mtx m;
            Vec v;
            f32 diff;

            runner = &g_Runners[i - 9];
            lbl_3_common_bss_1323C->entries[i].targetAngle =
                ATAN2F(-(lbl_3_common_bss_1323C->entries[i].pos.x - runner->position.x),
                       -(lbl_3_common_bss_1323C->entries[i].pos.z - runner->position.z));
            PSMTXRotRad(m, 'Y', lbl_3_common_bss_1323C->entries[i].angle);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = lbl_3_common_bss_1323C->entries[i].offset;
            PSMTXMultVec(m, &v, &v);
            runner->position.x = runner->position.x - v.x;
            runner->position.z = runner->position.z - v.z;
            diff = radianAngleReduction(lbl_3_common_bss_1323C->entries[i].angle - lbl_3_common_bss_1323C->entries[i].targetAngle);
            if ((diff < 0.02 && diff > 0.0f) || (diff > -0.02 && diff < 0.0f)) {
            } else if (diff < 0.0f) {
                lbl_3_common_bss_1323C->entries[i].angle += 0.017453292f;
            } else {
                lbl_3_common_bss_1323C->entries[i].angle -= 0.017453292f;
            }
            runner->runningAngle = lbl_3_common_bss_1323C->entries[i].angle;
            dist = PSVECDistance((Vec *)runner, (Vec *)&lbl_3_common_bss_1323C->entries[i]);
        }

        if (lbl_3_common_bss_1323C->_27F == 3) {
            if (obj->_68 == 0) {
                lbl_3_common_bss_1323C->entries[i].done = 1;
                lbl_3_common_bss_1323C->entries[i].active = 0;
            }
        } else if (dist < 3.0f) {
            lbl_3_common_bss_1323C->entries[i].done = 1;
            lbl_3_common_bss_1323C->entries[i].active = 0;
        }
    }
}

// .text:0x00024630 size:0xD8 mapped:0x806636C4
void vsScreen_finish(void) {
    s32 i;

    setScissorMode(1);
    for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
        lbl_3_common_bss_1323C->_261[i] = 0;
    }
    lbl_3_common_bss_1323C->_25C = 0;
}

// .text:0x00024598 size:0x98 mapped:0x8066362C
void vsScreen_advanceAndFadeOut(void) {
    vsScreenAdvanceFrame();
    if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame - 7) {
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
    }
    if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
        g_GameLogic.gameStatusStep = g_GameLogic.gameStatusStep + 1;
    }
}

// .text:0x000240F8 size:0x4A0 mapped:0x8066318C
void postReplayBatterCelebration(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 i;

    switch (g_GameLogic.gameStatusStep) {
    case 0:
        if (lbl_803C6CF8[0x715] == 1) {
            *(s16 *)((u8 *)g_pCamera + 0xAAA) = 1;
            *(s16 *)((u8 *)g_pCamera + 0xAAE) = 2;
            insertSceneTask(fn_3_21DE4, 6);
            g_GameLogic.gameStatusStep = 1;
        }
        break;
    case 1:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        vsScreenBegin(5);
        if (g_Runners[0].baseStandingOn == 1) {
            camera_switchScene(lbl_3_data_20D4[g_Runners[0].charID]);
        } else if (g_Runners[0].baseStandingOn == 2) {
            camera_switchScene(lbl_3_data_21B0[g_Runners[0].charID]);
        } else if (g_Runners[0].baseStandingOn == 3) {
            camera_switchScene(lbl_3_data_228C[g_Runners[0].charID]);
        } else {
            camera_switchScene(lbl_3_data_20D4[g_Runners[0].charID]);
        }
        g_GameLogic.gameStatusStep = 2;
        break;
    case 2:
        g_GameLogic.framesInGameStatus_copy = 0;
        g_GameLogic.gameStatusStep = 3;
    case 3:
        fn_3_24708();
        vsScreenAdvanceFrame();
        if (checkForButtonPressToSkip(1, 0x1100) && lbl_3_common_bss_1323C->frame < lbl_3_common_bss_1323C->endFrame - 8 &&
            settings->GameModeSelected != GAME_TYPE_DEMO) {
            if (g_GameLogic.framesInGameStatus_copy > 0x3C) {
                lbl_3_common_bss_1323C->_27C = 1;
                lbl_3_common_bss_1323C->frame = lbl_3_common_bss_1323C->endFrame - 8;
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            }
        } else if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame - 7) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
            g_GameLogic.gameStatusStep = 5;
        }
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            if (i == 0 || i == 1 || i == 9) {
                fn_8001D074(i, 1);
            } else {
                fn_8001D074(i, 0);
            }
        }
        break;
    case 5:
        vsScreen_finish();
        camScript_stop();
        camScript_releaseFov();
        replaceGameStructs_postReplay(1);
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            fn_8001D074(i, 1);
        }
        break;
    }

    if (ANIM_OBJ(9)->_62 == 0x3A) {
        if (ANIM_OBJ(9)->_6A == lbl_3_data_7F7C[characterStaticIndexes[g_Batter.charID].requirementRow][2]) {
            playCharacterSound(g_Batter.charID, 0);
        }
    }
}

// .text:0x00023CEC size:0x40C mapped:0x80662D80
void homeRunEnd(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 i;

    switch (g_GameLogic.gameStatusStep) {
    case 0:
        if (lbl_803C6CF8[0x715] == 1) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            g_GameLogic.gameStatusStep = 1;
            g_GameLogic.framesInGameStatus_copy = 0;
        }
        break;
    case 1:
        vsScreenBegin(3);
        camera_switchScene(homerun_cameraSceneIDs[g_Runners[0].charID]);
        g_GameLogic.framesInGameStatus_copy = 0;
        g_GameLogic.gameStatusStep = 2;
        break;
    case 2:
        fn_3_24708();
        vsScreenAdvanceFrame();
        if (checkForButtonPressToSkip(1, 0x1100) && lbl_3_common_bss_1323C->frame < lbl_3_common_bss_1323C->endFrame - 7 &&
            settings->GameModeSelected != GAME_TYPE_DEMO) {
            if (g_GameLogic.framesInGameStatus_copy > 0x3C) {
                lbl_3_common_bss_1323C->_27C = 1;
                lbl_3_common_bss_1323C->frame = lbl_3_common_bss_1323C->endFrame - 8;
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            }
        } else if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame - 7) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
            g_GameLogic.gameStatusStep = 4;
        }
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            if (i == 0 || i == 1 || i == 9) {
                fn_8001D074(i, 1);
            } else {
                fn_8001D074(i, 0);
            }
        }
        break;
    case 4:
        vsScreen_finish();
        camScript_stop();
        camScript_releaseFov();
        replaceGameStructs_postReplay(1);
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            fn_8001D074(i, 1);
        }
        break;
    }

    if (ANIM_OBJ(9)->_62 == 0x3C) {
        if (ANIM_OBJ(9)->_6A == lbl_3_data_7F7C[characterStaticIndexes[g_Batter.charID].requirementRow][0]) {
            playCharacterSound(g_Batter.charID, 0);
        }
    }
}

// .text:0x00023890 size:0x45C mapped:0x80662924
void homeRunTrot(void) {
    DrawingSceneStruct *cur = currentDrawingItem;
    GameInitVariables *settings = &g_d_GameSettings;
    s32 i;

    switch (g_GameLogic.gameStatusStep) {
    case 0:
        if (lbl_803C6CF8[0x715] == 1) {
            *(s16 *)((u8 *)g_pCamera + 0xAAA) = 1;
            *(s16 *)((u8 *)g_pCamera + 0xAAE) = 2;
            insertSceneTask(fn_3_21DE4, 6);
            g_GameLogic.gameStatusStep = 1;
        }
        break;
    case 1:
        vsScreenBegin(4);
        camera_switchScene(0x4C);
        g_GameLogic.gameStatusStep = 2;
        break;
    case 2: {
        VsFadeItem *item;

        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        lbl_3_common_bss_1323C->_27E = 1;
        item = (VsFadeItem *)insertSceneTask(fn_3_21AA8, 4);
        cur->state = 0;
        item->_22 = 0;
        item->frame = 0;
        g_GameLogic.gameStatusStep = 3;
        break;
    }
    case 3:
        fn_3_24708();
        vsScreenAdvanceFrame();
        if (checkForButtonPressToSkip(1, 0x1100)) {
            if (lbl_3_common_bss_1323C->frame < lbl_3_common_bss_1323C->endFrame - 0x1F && settings->GameModeSelected != GAME_TYPE_DEMO &&
                g_GameLogic.framesInGameStatus_copy > 0x3C && animRelated[0xB1] == 0) {
                lbl_3_common_bss_1323C->_27C = 1;
                lbl_3_common_bss_1323C->frame = lbl_3_common_bss_1323C->endFrame - 0x1F;
            }
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame - 0x1F) {
            animRelated[0xB1] = 1;
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
            g_GameLogic.gameStatusStep = 5;
        }
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            if (i == 0 || i == 1 || i == 9) {
                fn_8001D074(i, 1);
            } else {
                fn_8001D074(i, 0);
            }
        }
        break;
    case 4:
        break;
    case 5:
        lbl_3_common_bss_1323C->_27E = 0;
        vsScreen_finish();
        camScript_stop();
        camScript_releaseFov();
        g_GameLogic.gameStatusStep = 6;
        break;
    case 6:
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            fn_8001D074(i, 1);
        }
        transitionToReplay();
        if (lbl_3_common_bss_1323C->_27C != 0) {
            SetGameStatus(g_GameLogic.gameStatus_prev);
            g_Stats.replayPending = 2;
        } else {
            SetGameStatus(g_GameLogic.gameStatus_prev);
            g_Stats.replayPending = 2;
        }
        break;
    }
}

// .text:0x000234BC size:0x3D4 mapped:0x80662550
void starChanceVsScreenProcess(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 i;

    switch (g_GameLogic.gameStatusStep) {
    case 0:
        if (lbl_803C6CF8[0x715] == 1) {
            if (g_GameLogic.playOverInd == 0 && chooseVsScreenSituation() == 0) {
                lbl_3_common_bss_1323C->_25C = 0;
                changeScene(SCENE_TRANSITION_FADE_IN, 6);
                camScript_releaseFov();
                SetGameStatus(GAME_STATUS_DEFAULT);
            } else {
                setDefaultInMemBall();
                setDefaultInMemPitcher();
                setDefaultInMemBatter();
                running_setDefaultRunners();
                setDefaultInMemFielder();
                setDefaultAIValues();
                g_Pitcher.playStartOfGameAnimation = 0;
                g_GameLogic.scoutFlag_VsScreenInd = 1;
                g_GameLogic.gameStatusStep = 1;
            }
        }
        break;
    case 1:
        vsScreenBegin(0);
        if (g_GameLogic.playOverInd == 1) {
            camera_switchScene(0x6A);
        } else {
            camera_switchScene(lbl_3_data_1F74[lbl_3_common_bss_1323C->situation]);
        }
        g_GameLogic.framesInGameStatus_copy = 0;
        g_GameLogic.gameStatusStep = 2;
        break;
    case 2:
        fn_3_24708();
        if (lbl_3_common_bss_1323C->frame == 9) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
        }
        vsScreenAdvanceFrame();
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            fn_8001D074(i, 1);
        }
        if (checkForButtonPressToSkip(1, 0x1100)) {
            if (lbl_3_common_bss_1323C->frame < lbl_3_common_bss_1323C->endFrame - 7 && settings->GameModeSelected != GAME_TYPE_DEMO &&
                g_GameLogic.framesInGameStatus_copy > 0x3C) {
                lbl_3_common_bss_1323C->frame = lbl_3_common_bss_1323C->endFrame - 8;
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            }
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
            g_GameLogic.gameStatusStep = 3;
        }
        break;
    case 3:
        vsScreen_finish();
        camScript_stop();
        camScript_releaseFov();
        SetGameStatus(GAME_STATUS_DEFAULT);
        break;
    }
}

// .text:0x000230D4 size:0x3E8 mapped:0x80662168
void fn_3_230D4(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 i;

    switch (g_GameLogic.gameStatusStep) {
    case 0:
        if (lbl_803C6CF8[0x715] == 1) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            vsScreen_finish();
            camScript_stop();
            camScript_releaseFov();
            SetGameStatus(GAME_STATUS_DEFAULT);
        }
        break;
    case 1:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        vsScreenBegin(1);
        camera_switchScene(0x6B);
        g_GameLogic.framesInGameStatus_copy = 0;
        g_GameLogic.gameStatusStep = 2;
        break;
    case 2:
        if (lbl_3_common_bss_1323C->frame == 9) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
        }
        vsScreenAdvanceFrame();
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            fn_8001D074(i, 1);
        }
        if (checkForButtonPressToSkip(1, 0x1100)) {
            if (lbl_3_common_bss_1323C->frame < lbl_3_common_bss_1323C->endFrame - 7 && settings->GameModeSelected != GAME_TYPE_DEMO &&
                g_GameLogic.framesInGameStatus_copy > 0x3C) {
                lbl_3_common_bss_1323C->frame = lbl_3_common_bss_1323C->endFrame - 8;
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            }
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
            vsScreen_finish();
            camScript_stop();
            camScript_releaseFov();
            SetGameStatus(GAME_STATUS_DEFAULT);
        }
        break;
    }
}

// .text:0x00022C20 size:0x4B4 mapped:0x80661CB4
void championshipScreen(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    StoredInningInfo *inning = &storedInningInfo;
    s32 i;

    switch (g_GameLogic.gameStatusStep) {
    case 0:
        if (lbl_803C6CF8[0x715] == 1) {
            minigameWinnerStars_stop();
            animRelated[0x9A] = 0;
            g_GameLogic.gameStatusStep = 1;
        }
        break;
    case 1:
        if (fn_3_6B4C8()) {
            g_GameLogic.gameStatusStep = 2;
        }
        break;
    case 2:
        fn_3_8C104(-1);
        vsScreenBegin(2);
        {
            ChallengeState *tracker = &g_Challenge;

            if (inning->goAheadRunOccurrences != 0) {
                camera_switchScene(lbl_3_data_2368[tracker->captain]);
            } else {
                camera_switchScene(lbl_3_data_2380[tracker->captain]);
            }
        }
        g_GameLogic.framesInGameStatus_copy = 0;
        g_GameLogic.gameStatusStep = 3;
        break;
    case 3:
        if (lbl_3_common_bss_1323C->frame == 9) {
            changeScene(SCENE_TRANSITION_FADE_IN, 0x5A);
        }
        vsScreenAdvanceFrame();
        for (i = 0; i < VS_SCREEN_ENTRY_COUNT; i++) {
            fn_8001D074(i, 1);
        }
        if (checkForButtonPressToSkip(1, 0x1100) && lbl_3_common_bss_1323C->frame < lbl_3_common_bss_1323C->endFrame - 0x5B &&
            settings->GameModeSelected != GAME_TYPE_DEMO) {
            if (lbl_3_common_bss_1323C->_280 == 1 && g_GameLogic.framesInGameStatus_copy > 0x3C) {
                lbl_3_common_bss_1323C->frame = lbl_3_common_bss_1323C->endFrame - 0x5C;
                changeScene(SCENE_TRANSITION_FADE_OUT, 0x5A);
                sound_crowd_EffectsStruct.musicFadeState = 1;
                sound_crowd_EffectsStruct.musicFadeFrames = 0x5A;
            }
        } else if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame - 0x5B) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 0x5A);
            sound_crowd_EffectsStruct.musicFadeState = 1;
            sound_crowd_EffectsStruct.musicFadeFrames = 0x5A;
        }
        if (lbl_3_common_bss_1323C->frame == lbl_3_common_bss_1323C->endFrame) {
            g_GameLogic.gameStatusStep = 4;
        }
        break;
    case 4:
        if (lbl_8037169C[0x13] != 0) {
            vsScreen_finish();
            camScript_stop();
            camScript_releaseFov();
            g_GameLogic.gameStatusStep = 5;
        }
        break;
    case 5:
        g_GameLogic.exitingToMenu = 1;
        g_GameLogic.framesOfExitingToMenu = 1;
        break;
    }

    {
        int team = scoutState.humanTeam;
        int charID = inMemRoster[team][g_GameLogic.Team_CaptainRosterLoc[team]].stats.CharID;

        if (lbl_3_common_bss_1323C->frame == lbl_3_data_7F7C[characterStaticIndexes[charID].requirementRow][3]) {
            playCharacterSound(charID, 7);
        }
    }
}

// .text:0x00022C10 size:0x10 mapped:0x80661CA4
void versusScreen_seemsToDoNothing(void) {
    s32 i;

    for (i = 13; i != 0; i--) {
    }
}

// .text:0x00022ABC size:0x154 mapped:0x80661B50
int fn_3_22ABC(void) {
    GameScoresControlsStruct *scores = &g_Scores;
    BOOL trailing = FALSE;
    int runners;

    runners = 0;
    if (g_Runners[1].rosterID != -1) {
        runners++;
    }
    if (g_Runners[2].rosterID != -1) {
        runners++;
    }
    if (g_Runners[3].rosterID != -1) {
        runners++;
    }
    if (__abs(scores->scoreDifference) <= 4 && runners == 3 &&
        scores->scores[g_GameLogic.battingTeamIsHome].total <=
            scores->scores[g_GameLogic.fieldingTeamIsHome].total) {
        trailing = TRUE;
    }

    runners = 0;
    if (g_Runners[2].rosterID != -1) {
        runners++;
    }
    if (g_Runners[3].rosterID != -1) {
        runners++;
    }
    if (__abs(scores->scoreDifference) <= runners && runners > 0 &&
        scores->scores[g_GameLogic.battingTeamIsHome].total <=
            scores->scores[g_GameLogic.fieldingTeamIsHome].total) {
        trailing = TRUE;
    }

    if (trailing) {
        if (g_Batter.aiControlledInd != 0) {
            return 1;
        } else {
            return 2;
        }
    }
    return -1;
}

// .text:0x00022A20 size:0x9C mapped:0x80661AB4
BOOL fn_3_22A20(void) {
    if (g_Batter.aiControlledInd) {
        if (g_Scores.scores[g_GameLogic.battingTeamIsHome].total <
            g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total) {
            return FALSE;
        }
        return TRUE;
    }
    if (g_Scores.scores[g_GameLogic.battingTeamIsHome].total <
        g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x00022948 size:0xD8 mapped:0x806619DC
void resetVsSituations(void) {
    s32 i;

    for (i = 0; i < VS_SITUATION_COUNT; i++) {
        vsSituations[i]._34 = 0;
        vsSituations[i]._38 = 0;
        vsSituations[i]._3C = 0;
    }
    lbl_3_common_bss_1323C->_27B = 0;
}

// .text:0x00022944 size:0x4 mapped:0x806619D8
void fn_3_22944(void) {
    return;
}

// .text:0x00022850 size:0xF4 mapped:0x806618E4
void resetSomethingRelatedToVersus(void) {
    s32 i;

    for (i = 0; i < VS_SITUATION_COUNT; i++) {
        vsSituations[i]._38 = 0;
        vsSituations[i]._3C = 0;
    }
    lbl_3_common_bss_1323C->_27B = 0;
}

// .text:0x0002281C size:0x34 mapped:0x806618B0
BOOL fn_3_2281C(int index) {
    if (ANIM_OBJ(index) == NULL) {
        return TRUE;
    }
    return ANIM_OBJ(index)->_68 == 0;
}

// .text:0x0002273C size:0xE0 mapped:0x806617D0
BOOL fn_3_2273C(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].rosterLocSkippingCap == 0) {
            if (ANIM_OBJ(i) == NULL) {
                return TRUE;
            }
            if (ANIM_OBJ(i)->_68 == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// .text:0x00021F14 size:0x828 mapped:0x80660FA8
BOOL chooseVsScreenSituation(void) {
    ChallengeState* tracker = &g_Challenge;
    GameInitVariables* settings = &g_d_GameSettings;
    ScoutState* scout = &scoutState;
    BOOL scoutMission = FALSE;
    BOOL ok;
    int i;
    int result;
    VsScreenState* state;
    s8 idx;

    if (settings->exhibitionMatchInd == 0) {
        if (tracker->opponentCaptain == CHALLENGE_CAPTAIN_BOWSER ||
            tracker->_16C2 == 0x2A) {
            scoutMission = FALSE;
        } else {
            scoutMission = decideScoutFlagMission();
        }
    }

    if (settings->exhibitionMatchInd == 0) {
        if (scoutMission) {
            if (scoutMissionTable[scout->scoutMissionID].starMission != 0) {
                lbl_3_common_bss_1323C->situation = 0x1C;
                tracker->scoutMissionPending = 0;
                return TRUE;
            }
        }
        return FALSE;
    }

    lbl_3_common_bss_1323C->situation = -1;
    for (i = 0; i < VS_SITUATION_COUNT; i++) {
        if (i == 45) {
            i = 45;
        }
        ok = TRUE;

        if (g_Scores.inningPhase != vsSituations[i].inningPhase) {
            if (vsSituations[i].inningPhase == 1 && g_Scores.inningPhase != 1 && g_Scores.inningPhase != 0) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase != 1 && (g_Scores.inningPhase == 1 || g_Scores.inningPhase == 0)) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase == 2 && g_Scores.inningPhase != 2) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase != 2 && g_Scores.inningPhase == 2) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase == 3 && g_Scores.inningPhase != 3) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase != 3 && g_Scores.inningPhase == 3) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase == 4 && g_Scores.inningPhase < 4) {
                ok = FALSE;
            } else if (vsSituations[i].inningPhase != 4 && g_Scores.inningPhase >= 4) {
                ok = FALSE;
            }
        }

        if (vsSituations[i].outs != -1 && g_BallsStrikesOuts.outs != vsSituations[i].outs) {
            ok = FALSE;
        }

        if (vsSituations[i].runnerOnFirst != -1) {
            if (vsSituations[i].runnerOnFirst == 1 && g_Runners[1].rosterID == -1) {
                ok = FALSE;
            } else if (vsSituations[i].runnerOnFirst == 0 && g_Runners[1].rosterID != -1) {
                ok = FALSE;
            }
        }
        if (vsSituations[i].runnerOnSecond != -1) {
            if (vsSituations[i].runnerOnSecond == 1 && g_Runners[2].rosterID == -1) {
                ok = FALSE;
            } else if (vsSituations[i].runnerOnSecond == 0 && g_Runners[2].rosterID != -1) {
                ok = FALSE;
            }
        }
        if (vsSituations[i].runnerOnThird != -1) {
            if (vsSituations[i].runnerOnThird == 1 && g_Runners[3].rosterID == -1) {
                ok = FALSE;
            } else if (vsSituations[i].runnerOnThird == 0 && g_Runners[3].rosterID != -1) {
                ok = FALSE;
            }
        }

        if (vsSituations[i].leadRequirement != -1) {
            result = fn_3_22ABC();
            if (vsSituations[i].leadRequirement == 0 && result != 0) {
                ok = FALSE;
            }
            if (vsSituations[i].leadRequirement == 1 && result != 1) {
                ok = FALSE;
            }
            if (vsSituations[i].leadRequirement == 2 && result != 2) {
                ok = FALSE;
            }
        }

        if (vsSituations[i].scoreOrder != -1) {
            result = fn_3_22A20();
            if (vsSituations[i].scoreOrder == 0 && result != 0) {
                ok = FALSE;
            } else if (vsSituations[i].scoreOrder == 1 && result != 1) {
                ok = FALSE;
            }
        }

        if (vsSituations[i].captainMatchup != -1) {
            if (vsSituations[i].captainMatchup == 1 && vsMatchupTable[g_Batter.charID][g_Pitcher.charID] == 0) {
                if (g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamBatting] != g_Batter.charID ||
                    g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamFielding] != g_Pitcher.charID) {
                    ok = FALSE;
                }
            } else if (vsSituations[i].captainMatchup == 0 &&
                       vsMatchupTable[g_Batter.charID][g_Pitcher.charID] == 1) {
                ok = FALSE;
            }
        }
        if (vsSituations[i]._24 != -1 && vsSituations[i]._24 != 0 && vsSituations[i]._34 != 0) {
            ok = FALSE;
        }
        if (vsSituations[i]._28 != -1 && vsSituations[i]._28 != 0) {
            if (vsSituations[i]._38 != 0) {
                if (vsSituations[i].captainMatchup == 1 && vsMatchupTable[g_Batter.charID][g_Pitcher.charID] == 1) {
                    if (g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamBatting] == g_Batter.charID &&
                        g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamFielding] == g_Pitcher.charID) {
                        if (vsSituations[i]._3C != 0) {
                            ok = FALSE;
                        }
                    } else {
                        ok = FALSE;
                    }
                } else {
                    ok = FALSE;
                }
            } else if (lbl_3_common_bss_1323C->_27B >= vsSituations[i]._30) {
                ok = FALSE;
            }
        }
        if (ok) {
            lbl_3_common_bss_1323C->situation = i;
        }
    }
    state = lbl_3_common_bss_1323C;
    idx = state->situation;
    if (idx != -1) {
        if (!settings->exhibitionMatchInd && lbl_3_data_1F50[idx] == 1) {
            state->situation = -1;
            return FALSE;
        }
        if (vsSituations[idx]._24 == 1) {
            vsSituations[idx]._34 = 1;
        }
        if (vsSituations[state->situation]._28 == 1) {
            vsSituations[state->situation]._38 = 1;
            if (vsSituations[state->situation].captainMatchup == 1 &&
                vsMatchupTable[g_Batter.charID][g_Pitcher.charID] == 1) {
                if (g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamBatting] == g_Batter.charID &&
                    g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamFielding] == g_Pitcher.charID) {
                    vsSituations[state->situation]._3C = 1;
                }
                animRelated[0xAE] = 1;
                animRelated[0xAF] = g_Pitcher.rosterID;
            }
        }
        state->_27B = vsSituations[state->situation]._30;
        return TRUE;
    }
    return FALSE;
}

// .text:0x00021DE4 size:0x130 mapped:0x80660E78
void fn_3_21DE4(void) {
    VsFadeItem *item = (VsFadeItem *)currentDrawingItem;

    switch (lbl_3_bss_9C) {
    case 0:
        item->frame = 0;
        item->alpha = 0xFF;
        lbl_803C5090._1D = 9;
        lbl_803C5090._00 = 1.0f;
        lbl_803C5090._14 = 0x1C0;
        lbl_803C5090._19 = 1;
        lbl_803C5090._18 = 0;
        lbl_803C5090._1A = 0xFF;
        lbl_803C5090._1B = 0xFF;
        lbl_803C5090._1C = 0xFF;
        lbl_803C5090._17 = 0xFF;
        lbl_3_bss_9C = lbl_3_bss_9C + 1;
        break;
    case 1:
        lbl_803C5090._1D = 8;
        lbl_803C5090._00 = 1.0f;
        lbl_803C5090._14 = 0x1C0;
        lbl_803C5090._19 = 1;
        lbl_803C5090._18 = 0;
        lbl_803C5090._1A = 0xFF;
        lbl_803C5090._1B = 0xFF;
        lbl_803C5090._1C = 0xFF;
        lbl_803C5090._17 = 0xFF;
        item->frame = item->frame + 1;
        if (*(u16 *)((u8 *)g_pCamera + 0xAAE) <= item->frame) {
            *(s16 *)((u8 *)g_pCamera + 0xAAA) = 0;
            removeCurrentDrawingItem();
            lbl_3_bss_9C = 0;
        }
        break;
    case 2:
        break;
    }
}

// .text:0x00021C90 size:0x154 mapped:0x80660D24
void fn_3_21C90(void) {
    VsFadeItem *item = (VsFadeItem *)currentDrawingItem;

    switch (lbl_3_bss_A0.state) {
    case 0:
        item->frame = 0;
        item->alpha = 0xFF;
        lbl_803C5090._1D = 9;
        lbl_803C5090._00 = 1.0f;
        lbl_803C5090._14 = 0x1C0;
        lbl_803C5090._19 = 1;
        lbl_803C5090._18 = 0;
        lbl_803C5090._1A = 0xFF;
        lbl_803C5090._1B = 0xFF;
        lbl_803C5090._1C = 0xFF;
        lbl_803C5090._17 = item->alpha;
        lbl_3_bss_A0.state = lbl_3_bss_A0.state + 1;
        break;
    case 1:
        lbl_803C5090._1D = 8;
        lbl_803C5090._00 = 1.0f;
        lbl_803C5090._14 = 0x1C0;
        lbl_803C5090._19 = 1;
        lbl_803C5090._18 = 0;
        lbl_803C5090._1A = 0xFF;
        lbl_803C5090._1B = 0xFF;
        lbl_803C5090._1C = 0xFF;
        lbl_803C5090._17 = item->alpha;
        item->frame = item->frame + 1;
        if (*(u16 *)((u8 *)g_pCamera + 0xAAC) <= item->frame) {
            *(s16 *)((u8 *)g_pCamera + 0xAA8) = 0;
            removeCurrentDrawingItem();
            lbl_3_bss_A0.state = 0;
        } else {
            item->alpha = 0xFF - (item->frame * 0xFF) / *(u16 *)((u8 *)g_pCamera + 0xAAC);
        }
        break;
    case 2:
        break;
    }
}
