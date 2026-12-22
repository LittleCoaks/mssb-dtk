#define SQRT2_LINKAGE static
#include "game/practice/guided_practice.h"
#include "game/UnknownHomes_Game.h"
#include "game/camera/camera.h"
#include "game/match_setup/match_end.h"
#include "game/sound/m_sound.h"
#include "musyx/musyx.h"
#include "main/ui/File_0x800204cc.h"
#include "main/frontend/File_0x8004cc18.h"
#include "main/ui/File_0x80035838.h"
#define REP_HEADER_DATA_FN getRepHeaderData_guidedPractice
#include "header_rep_data.h"
#include "game/match_setup/pause_menu.h"
#include "HugeAnimStruct.h"
#include "main/file/assets.h"
#include "game/practice/practice_menu.h"
#include "game/batting/star_hit_sprites.h"
#include "main/effects/particle_effects.h"
#include "game/practice/player_control_transition.h"
#include "game/hud/match_hud_state.h"
#include "main/system/system_state.h"

extern SceneChangeState sceneTransition;
extern u8 menuFxVolumes[0x10];
extern void releaseRunnerObjects(void);
extern void QueueTextToDisplay(int popupCode, int unused);
extern void releaseAnimObject(int index);
extern void freeUIContainer(int id);

extern u8 practice_instructions_baserunning_level0[];
extern u8 practice_instructions_baserunning_level1[];
extern u8 practice_instructions_baserunning_level2[];
extern u8 practice_instructions_baserunning_level3[];
extern u8 practice_instructions_fielding_level0[];
extern u8 practice_instructions_fielding_level1[];
extern u8 practice_instructions_fielding_level2[];
extern u8 practice_instructions_fielding_level3[];
extern u8 practice_instructions_pitching_level0[];
extern u8 practice_instructions_pitching_level1[];
extern u8 practice_instructions_pitching_level2[];
extern u8 practice_instructions_pitching_level3[];
extern u8 practice_instructions_batting_level0[];
extern u8 practice_instructions_batting_level1[];
extern u8 practice_instructions_batting_level2[];
extern u8 practice_instructions_batting_level3[];

u8 practiceLineupCharIDs[28] = {
    0x00, 0x0D, 0x1D, 0x1E, 0x1F, 0x20, 0x18, 0x19, 0x1A, 0x01, 0x15, 0x16, 0x14, 0x17, 0x2B, 0x2C,
    0x10, 0x2D, 0x06, 0x04, 0x00, 0x09, 0x02, 0x05, 0x0A, 0x0B, 0x01, 0x00,
};

u8 practiceMenu_typeIconOrder[8] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00,
};

u8 practice_subMenu_length[28] = {
    0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x04, 0x05, 0x06, 0x07, 0x00, 0x00, 0x00,
};

typedef struct PracticeCompletionMenu {
    /* 0x0 */ u8 count;
    /* 0x1 */ u8 actions[4];
} PracticeCompletionMenu; // size: 0x5

PracticeCompletionMenu practiceCompletionMenu_actions[2] = {
    { 4, { 0, 1, 2, 3 } },
    { 3, { 1, 2, 3, 0 } },
};

u8 guidedPracticeThresholds[4][4] = {
    { 5, 5, 5, 5 },
    { 5, 5, 5, 5 },
    { 3, 3, 3, 3 },
    { 5, 5, 5, 5 },
};

s16 battingPractice_resultDelayFrames[1] = {
    90,
};

s16 hitVarsForFieldingPractice[10][3] = {
    { 100, 40, 1000 },
    { 100, 80, 1300 },
    { 100, 70, 800 },
    { 100, 50, 870 },
    { 100, 60, 940 },
    { 100, 20, 1100 },
    { 100, 30, 1170 },
    { 100, 60, 1240 },
    { 100, 70, 1310 },
    { 100, 50, 1390 },
};

s16 hitVarsForFieldingPractice_level1[10][3] = {
    { 130, 400, 1000 },
    { 100, 80, 1300 },
    { 130, 400, 800 },
    { 100, 50, 870 },
    { 130, 400, 940 },
    { 130, 400, 750 },
    { 100, 50, 1170 },
    { 130, 400, 1240 },
    { 100, 70, 1310 },
    { 130, 400, 1090 },
};

s16 hitVarsForFieldingPractice_level2[10][3] = {
    { 160, 250, 600 },
    { 130, 200, 650 },
    { 160, 250, 800 },
    { 160, 300, 900 },
    { 160, 250, 1100 },
    { 160, 250, 1200 },
    { 160, 250, 1250 },
    { 160, 250, 1300 },
    { 160, 250, 1350 },
    { 160, 250, 1400 },
};

s16 hitVarsForFieldingPractice_level3[10][3] = {
    { 160, 280, 750 },
    { 125, 370, 640 },
    { 155, 280, 1250 },
    { 150, 300, 910 },
    { 155, 250, 1100 },
    { 130, 350, 1100 },
    { 140, 250, 1250 },
    { 140, 280, 1220 },
    { 125, 365, 1350 },
    { 150, 240, 1400 },
};

s16 fieldingPractice_frameThresholds[8] = {
    60, 120, 90, 120, 300, 90, 120, 0,
};

u8 baserunningPractice_activeRunners[16] = {
    0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01,
};

u8 practiceMenu_baserunningPreviewChars[4] = {
    0x01, 0x00, 0x06, 0x0A,
};

s16 practicePitchDelayFrames[2] = { 90, 90 };

void* practice_instructions_pitchingPtrs[4] = { practice_instructions_pitching_level0, practice_instructions_pitching_level1, practice_instructions_pitching_level2, practice_instructions_pitching_level3 };

u8 practice_instructions_pitching_level0[184] = {
    0x21, 0x00, 0xB0, 0x1B, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x1C, 0x22, 0x00,
    0xB0, 0x68, 0x49, 0x00, 0x42, 0x01, 0x43, 0x01, 0x51, 0x00, 0x01, 0x00, 0x90, 0x3C, 0x14, 0x00,
    0x00, 0x02, 0x80, 0x0A, 0x01, 0x00, 0x80, 0x3C, 0x14, 0x00, 0x00, 0x01, 0x80, 0x0F, 0x01, 0x00,
    0x80, 0x3C, 0x14, 0x00, 0x00, 0x02, 0x80, 0x05, 0x04, 0x00, 0x52, 0x00, 0x41, 0x00, 0x23, 0x00,
    0x21, 0x00, 0xB0, 0x1D, 0x22, 0x00, 0xB0, 0x69, 0x42, 0x02, 0x43, 0x02, 0x01, 0x00, 0x80, 0x1E,
    0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0xE6, 0x04, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00,
    0xB0, 0x1E, 0x22, 0x00, 0xB0, 0x6A, 0x42, 0x01, 0x43, 0x03, 0x01, 0x00, 0x80, 0x1E, 0x13, 0x00,
    0x01, 0x00, 0x01, 0x00, 0x80, 0x5A, 0x14, 0x00, 0x00, 0x02, 0x80, 0x64, 0x01, 0x00, 0x80, 0x8C,
    0x04, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x1F, 0x22, 0x00, 0xB0, 0x6B, 0x42, 0x01,
    0x43, 0x04, 0x01, 0x00, 0x80, 0x1E, 0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0x5A, 0x14, 0x00,
    0x00, 0x01, 0x80, 0x64, 0x01, 0x00, 0x80, 0x96, 0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00,
    0x21, 0x00, 0xB0, 0x20, 0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_pitching_level1[108] = {
    0x21, 0x00, 0xB0, 0x21, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x22, 0x22, 0x00,
    0xB0, 0x6C, 0x49, 0x00, 0x42, 0x02, 0x43, 0x05, 0x14, 0x00, 0x01, 0x00, 0x80, 0x64, 0x01, 0x00,
    0x80, 0x46, 0x03, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x23, 0x22, 0x00, 0xB0, 0x6D,
    0x42, 0x02, 0x43, 0x06, 0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0xDC, 0x04, 0x00, 0x23, 0x00,
    0x41, 0x00, 0x21, 0x00, 0xB0, 0x24, 0x22, 0x00, 0xB0, 0x6D, 0x42, 0x02, 0x43, 0x06, 0x14, 0x00,
    0x01, 0x00, 0x80, 0x73, 0x01, 0x00, 0x80, 0x62, 0x01, 0x00, 0x80, 0xD2, 0x04, 0x00, 0x48, 0x00,
    0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x25, 0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_pitching_level2[60] = {
    0x21, 0x00, 0xB0, 0x26, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x27, 0x01, 0x00,
    0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x28, 0x49, 0x00, 0x22, 0x00, 0xB0, 0x6E, 0x42, 0x07,
    0x43, 0x07, 0x14, 0x00, 0x01, 0x04, 0x80, 0x0A, 0x01, 0x00, 0x80, 0xE6, 0x04, 0x00, 0x48, 0x00,
    0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x29, 0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_pitching_level3[84] = {
    0x21, 0x00, 0xB0, 0x2A, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x2B, 0x01, 0x00,
    0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x2C, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00,
    0xB0, 0x2D, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x2E, 0x49, 0x00, 0x22, 0x00,
    0xB0, 0x6F, 0x42, 0x08, 0x43, 0x08, 0x14, 0x00, 0x00, 0x20, 0x80, 0x0A, 0x13, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x80, 0xB4, 0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x2F,
    0x7F, 0x00, 0x00, 0x00,
};

void* practice_instructions_battingPtrs[4] = { practice_instructions_batting_level0, practice_instructions_batting_level1, practice_instructions_batting_level2, practice_instructions_batting_level3 };

u8 practice_instructions_batting_level0[148] = {
    0x21, 0x00, 0xB0, 0x30, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x31, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x70, 0x42, 0x01, 0x43, 0x09, 0x01, 0x00, 0x90, 0x3C, 0x12, 0x00, 0x00, 0x08,
    0x80, 0x0A, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x00, 0x02, 0x80, 0x0A, 0x01, 0x00, 0x80, 0x14,
    0x12, 0x00, 0x00, 0x04, 0x80, 0x0F, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x00, 0x01, 0x80, 0x0F,
    0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x00, 0x08, 0x80, 0x0A, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00,
    0x00, 0x02, 0x80, 0x05, 0x01, 0x00, 0x80, 0x06, 0x04, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00,
    0xB0, 0x32, 0x22, 0x00, 0xB0, 0x71, 0x42, 0x02, 0x43, 0x02, 0x01, 0x00, 0x80, 0x3C, 0x13, 0x00,
    0x01, 0x00, 0x33, 0x00, 0x32, 0x00, 0x00, 0x96, 0x00, 0x96, 0x04, 0xA6, 0x01, 0x00, 0x80, 0xDC,
    0x04, 0x00, 0x31, 0x00, 0x23, 0x00, 0x41, 0x00, 0x01, 0x00, 0x80, 0x3C, 0x21, 0x00, 0xB0, 0x37,
    0x48, 0x00, 0x7F, 0x00,
};

u8 practice_instructions_batting_level1[160] = {
    0x21, 0x00, 0xB0, 0x38, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x39, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x76, 0x42, 0x02, 0x43, 0x05, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x01, 0x00,
    0x80, 0xF8, 0x01, 0x00, 0x80, 0x46, 0x03, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x3A,
    0x22, 0x00, 0xB0, 0x77, 0x42, 0x02, 0x43, 0x06, 0x01, 0x00, 0x80, 0x3C, 0x13, 0x00, 0x01, 0x00,
    0x33, 0x01, 0x32, 0x00, 0x00, 0x98, 0x00, 0x64, 0x04, 0xA8, 0x01, 0x00, 0x80, 0xDC, 0x04, 0x00,
    0x31, 0x00, 0x23, 0x00, 0x41, 0x00, 0x01, 0x00, 0x80, 0x3C, 0x21, 0x00, 0xB0, 0x3B, 0x22, 0x00,
    0xB0, 0x77, 0x42, 0x02, 0x43, 0x06, 0x01, 0x00, 0x80, 0x14, 0x13, 0x00, 0x01, 0x00, 0x01, 0x00,
    0x80, 0x14, 0x12, 0x00, 0x01, 0x00, 0x81, 0x2C, 0x01, 0x00, 0x80, 0x5A, 0x33, 0x01, 0x32, 0x00,
    0x00, 0x9B, 0x01, 0x90, 0x04, 0x9D, 0x01, 0x00, 0x81, 0x0E, 0x04, 0x00, 0x31, 0x00, 0x23, 0x00,
    0x41, 0x00, 0x01, 0x00, 0x80, 0x3C, 0x21, 0x00, 0xB0, 0x3C, 0x48, 0x00, 0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_batting_level2[136] = {
    0x21, 0x00, 0xB0, 0x3D, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x3E, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x78, 0x42, 0x03, 0x43, 0x0D, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x02, 0x00,
    0x83, 0xE8, 0x01, 0x00, 0x80, 0x3C, 0x03, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x3F,
    0x22, 0x00, 0xB0, 0x79, 0x42, 0x01, 0x43, 0x09, 0x01, 0x00, 0x80, 0x14, 0x13, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x80, 0x0A, 0x12, 0x00, 0x02, 0x01, 0x80, 0x0A, 0x01, 0x00, 0x80, 0x0A, 0x12, 0x00,
    0x02, 0x02, 0x80, 0x0F, 0x01, 0x00, 0x80, 0x0F, 0x12, 0x00, 0x02, 0x01, 0x80, 0x03, 0x01, 0x00,
    0x80, 0x03, 0x12, 0x00, 0x02, 0x00, 0x80, 0xC8, 0x32, 0x00, 0x00, 0x32, 0x0F, 0xC7, 0x02, 0x30,
    0x01, 0x00, 0x80, 0xDC, 0x04, 0x00, 0x31, 0x00, 0x23, 0x00, 0x41, 0x00, 0x01, 0x00, 0x80, 0x3C,
    0x21, 0x00, 0xB0, 0x40, 0x48, 0x00, 0x7F, 0x00,
};

u8 practice_instructions_batting_level3[96] = {
    0x21, 0x00, 0xB0, 0x41, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x42, 0x01, 0x00,
    0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x43, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00,
    0xB0, 0x44, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x45, 0x49, 0x00, 0x22, 0x00,
    0xB0, 0x7A, 0x42, 0x08, 0x43, 0x08, 0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0x6E, 0x33, 0x02,
    0x32, 0x00, 0x00, 0xC3, 0x00, 0x3C, 0x04, 0xA8, 0x01, 0x00, 0x80, 0xB4, 0x04, 0x00, 0x31, 0x00,
    0x23, 0x00, 0x41, 0x00, 0x01, 0x00, 0x80, 0x3C, 0x21, 0x00, 0xB0, 0x46, 0x48, 0x00, 0x7F, 0x00,
};

void* practice_instructions_baserunningPtrs[4] = { practice_instructions_baserunning_level0, practice_instructions_baserunning_level1, practice_instructions_baserunning_level2, practice_instructions_baserunning_level3 };

u8 practice_instructions_baserunning_level0[144] = {
    0x21, 0x00, 0xB0, 0x47, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x48, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x7B, 0x42, 0x05, 0x43, 0x0F, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01, 0x01, 0x00,
    0x80, 0x78, 0x12, 0x00, 0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x23, 0x00,
    0x21, 0x00, 0xB0, 0x49, 0x22, 0x00, 0xB0, 0x7C, 0x42, 0x04, 0x43, 0x10, 0x12, 0x00, 0x04, 0x00,
    0x80, 0x01, 0x01, 0x00, 0x80, 0x96, 0x04, 0x00, 0x23, 0x00, 0x21, 0x00, 0xB0, 0x4A, 0x22, 0x00,
    0xB0, 0x7D, 0x42, 0x09, 0x43, 0x11, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01,
    0x01, 0x00, 0x80, 0x78, 0x12, 0x00, 0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x3C, 0x12, 0x00,
    0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x3C, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01, 0x01, 0x00,
    0x80, 0x28, 0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x4B, 0x7F, 0x00,
};

u8 practice_instructions_baserunning_level1[52] = {
    0x21, 0x00, 0xB0, 0x4C, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x4D, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x7E, 0x42, 0x03, 0x43, 0x12, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01, 0x15, 0x00,
    0x01, 0x00, 0x80, 0xC8, 0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x4E,
    0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_baserunning_level2[144] = {
    0x21, 0x00, 0xB0, 0x4F, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x50, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x7F, 0x42, 0x05, 0x43, 0x0F, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01, 0x01, 0x00,
    0x80, 0x78, 0x12, 0x00, 0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x28, 0x04, 0x00, 0x23, 0x00,
    0x21, 0x00, 0xB0, 0x51, 0x22, 0x00, 0xB0, 0x80, 0x42, 0x04, 0x43, 0x10, 0x12, 0x00, 0x04, 0x00,
    0x80, 0x01, 0x01, 0x00, 0x80, 0x96, 0x04, 0x00, 0x23, 0x00, 0x21, 0x00, 0xB0, 0x52, 0x22, 0x00,
    0xB0, 0x81, 0x42, 0x09, 0x43, 0x11, 0x01, 0x00, 0x80, 0x14, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01,
    0x01, 0x00, 0x80, 0x78, 0x12, 0x00, 0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x3C, 0x12, 0x00,
    0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x3C, 0x12, 0x00, 0x08, 0x00, 0x80, 0x01, 0x01, 0x00,
    0x80, 0x32, 0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x4B, 0x7F, 0x00,
};

u8 practice_instructions_baserunning_level3[108] = {
    0x21, 0x00, 0xB0, 0x54, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x55, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x82, 0x42, 0x01, 0x43, 0x19, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00,
    0xB0, 0x56, 0x12, 0x00, 0x08, 0x04, 0x80, 0x78, 0x01, 0x00, 0x80, 0x78, 0x12, 0x00, 0x04, 0x00,
    0x80, 0x01, 0x01, 0x00, 0x80, 0x3C, 0x12, 0x00, 0x08, 0x01, 0x80, 0x78, 0x01, 0x00, 0x80, 0x78,
    0x12, 0x00, 0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x3C, 0x12, 0x00, 0x08, 0x08, 0x80, 0x78,
    0x01, 0x00, 0x80, 0x78, 0x12, 0x00, 0x04, 0x00, 0x80, 0x01, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00,
    0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x57, 0x7F, 0x00,
};

void* practice_instructions_fieldingPtrs[4] = { practice_instructions_fielding_level0, practice_instructions_fielding_level1, practice_instructions_fielding_level2, practice_instructions_fielding_level3 };

u8 practice_instructions_fielding_level0[184] = {
    0x21, 0x00, 0xB0, 0x58, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x59, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x83, 0x42, 0x01, 0x43, 0x09, 0x01, 0x00, 0x90, 0x3C, 0x13, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x80, 0x75, 0x12, 0x00, 0x01, 0x00, 0x80, 0x08, 0x32, 0x00, 0x00, 0x64, 0x00, 0x50,
    0x04, 0xE2, 0x01, 0x00, 0x80, 0x64, 0x03, 0x00, 0x23, 0x00, 0x21, 0x00, 0xB0, 0x5A, 0x22, 0x00,
    0xB0, 0x84, 0x42, 0x02, 0x43, 0x18, 0x01, 0x00, 0x80, 0x14, 0x14, 0x00, 0x01, 0x02, 0x80, 0x01,
    0x01, 0x00, 0x80, 0x96, 0x03, 0x00, 0x31, 0x00, 0x23, 0x00, 0x41, 0x00, 0x01, 0x00, 0x90, 0x3C,
    0x21, 0x00, 0xB0, 0x5B, 0x22, 0x00, 0xB0, 0x85, 0x42, 0x07, 0x43, 0x19, 0x01, 0x00, 0x90, 0x3C,
    0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0x75, 0x12, 0x00, 0x01, 0x00, 0x80, 0x08, 0x32, 0x00,
    0x00, 0x8C, 0x00, 0x8C, 0x03, 0x20, 0x01, 0x00, 0x80, 0x64, 0x14, 0x00, 0x01, 0x08, 0x80, 0x02,
    0x01, 0x00, 0x80, 0x28, 0x14, 0x00, 0x01, 0x01, 0x80, 0x02, 0x01, 0x00, 0x80, 0x4B, 0x14, 0x00,
    0x01, 0x02, 0x80, 0x02, 0x01, 0x00, 0x80, 0xA0, 0x03, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00,
    0x21, 0x00, 0xB0, 0x5C, 0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_fielding_level1[112] = {
    0x21, 0x00, 0xB0, 0x5D, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x5E, 0x01, 0x00,
    0x90, 0x3C, 0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0x75, 0x12, 0x00, 0x01, 0x00, 0x80, 0x08,
    0x32, 0x00, 0x00, 0x6E, 0x00, 0x3C, 0x04, 0xB0, 0x01, 0x00, 0x80, 0x5A, 0x14, 0x00, 0x01, 0x00,
    0x80, 0x78, 0x01, 0x00, 0x80, 0x6E, 0x04, 0x00, 0x31, 0x00, 0x01, 0x00, 0x90, 0x3C, 0x21, 0x00,
    0xB0, 0x5F, 0x01, 0x00, 0x80, 0x78, 0x13, 0x00, 0x01, 0x00, 0x01, 0x00, 0x80, 0x75, 0x12, 0x00,
    0x01, 0x00, 0x80, 0x08, 0x32, 0x00, 0x00, 0x82, 0x01, 0x90, 0x02, 0xEE, 0x01, 0x00, 0x80, 0xB4,
    0x04, 0x00, 0x31, 0x00, 0x01, 0x00, 0x90, 0x3C, 0x21, 0x00, 0xB0, 0x61, 0x7F, 0x00, 0x00, 0x00,
};

u8 practice_instructions_fielding_level2[80] = {
    0x21, 0x00, 0xB0, 0x62, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x63, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x86, 0x42, 0x03, 0x43, 0x12, 0x01, 0x00, 0x80, 0x3C, 0x13, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x80, 0x75, 0x12, 0x00, 0x01, 0x00, 0x80, 0x08, 0x32, 0x00, 0x00, 0xA5, 0x00, 0xF8,
    0x04, 0xD8, 0x01, 0x00, 0x80, 0x3C, 0x14, 0x00, 0x00, 0x08, 0x80, 0xA0, 0x17, 0x00, 0x01, 0x00,
    0x80, 0xD2, 0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x64, 0x7F, 0x00,
};

u8 practice_instructions_fielding_level3[80] = {
    0x21, 0x00, 0xB0, 0x65, 0x01, 0x00, 0x80, 0x1E, 0x04, 0x00, 0x21, 0x00, 0xB0, 0x66, 0x49, 0x00,
    0x22, 0x00, 0xB0, 0x87, 0x42, 0x07, 0x43, 0x1B, 0x01, 0x00, 0x80, 0x32, 0x13, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x80, 0x75, 0x12, 0x00, 0x01, 0x00, 0x80, 0x08, 0x32, 0x00, 0x00, 0x8F, 0x01, 0x31,
    0x03, 0x9D, 0x01, 0x00, 0x80, 0x6E, 0x14, 0x00, 0x01, 0x02, 0x80, 0x0A, 0x01, 0x00, 0x80, 0x78,
    0x04, 0x00, 0x48, 0x00, 0x23, 0x00, 0x41, 0x00, 0x21, 0x00, 0xB0, 0x67, 0x7F, 0x00, 0x00, 0x00,
};

s16 practiceGoalHud_entries[4][4][4][2] = {
    {
        {
            { 1, 104 },
            { 2, 105 },
            { 3, 106 },
            { 4, 107 },
        },
        {
            { 5, 108 },
            { 6, 109 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 7, 110 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 8, 111 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
    },
    {
        {
            { 9, 112 },
            { 10, 113 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 11, 118 },
            { 12, 119 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 13, 120 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 14, 122 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
    },
    {
        {
            { 23, 131 },
            { 25, 133 },
            { 24, 132 },
            { 0, 0 },
        },
        {
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 26, 134 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 27, 135 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
    },
    {
        {
            { 15, 123 },
            { 16, 124 },
            { 17, 125 },
            { 0, 0 },
        },
        {
            { 18, 126 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
        {
            { 19, 127 },
            { 20, 128 },
            { 21, 129 },
            { 0, 0 },
        },
        {
            { 25, 130 },
            { 0, 0 },
            { 0, 0 },
            { 0, 0 },
        },
    },
};

s16 practiceGuidedMessage_textIds[16][2][3] = {
    {
        { 136, -1, -1 },
        { 137, -1, -1 },
    },
    {
        { 138, -1, -1 },
        { 139, -1, -1 },
    },
    {
        { 140, -1, -1 },
        { 141, -1, -1 },
    },
    {
        { 142, -1, -1 },
        { 143, -1, -1 },
    },
    {
        { 144, -1, -1 },
        { 145, -1, -1 },
    },
    {
        { 146, -1, -1 },
        { 147, -1, -1 },
    },
    {
        { 148, -1, -1 },
        { 149, -1, -1 },
    },
    {
        { 150, -1, -1 },
        { 151, -1, -1 },
    },
    {
        { 160, -1, -1 },
        { 161, -1, -1 },
    },
    {
        { 162, -1, -1 },
        { 163, -1, -1 },
    },
    {
        { 164, -1, -1 },
        { 165, -1, -1 },
    },
    {
        { 166, -1, -1 },
        { 167, -1, -1 },
    },
    {
        { 152, -1, -1 },
        { 153, -1, -1 },
    },
    {
        { 154, -1, -1 },
        { 155, -1, -1 },
    },
    {
        { 156, -1, -1 },
        { 157, -1, -1 },
    },
    {
        { 158, -1, -1 },
        { 159, -1, -1 },
    },
};

u8 PracticeScreenFiles[32] = {
    ASSET_BYTES(ASSET_TEXT_PRACTICE),
    ASSET_BYTES(ASSET_PROP_PITCHING_MACHINE),
};

u8 CommonUIFiles_practicePause[992] = {
    ASSET_BYTES(ASSET_TEX_IN_GAME_HUD_TEXT_COUNTS_TEAM_NAMES_RESULTS),
    ASSET_BYTES(ASSET_TEX_HUD_FRAMES),
    ASSET_BYTES(ASSET_TEX_CONTROLS_SCREEN),
    ASSET_BYTES(ASSET_TEX_RESULTS_AND_RANKING_SCREENS),
    ASSET_BYTES(ASSET_TEX_PLAY_CALL_TEXT_DOUBLE_LIGHTNING),
    ASSET_BYTES(ASSET_TEX_MENU_BARS_AND_CURSORS),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_BATTING_MARIO),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_PITCHING_BOWSER),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_3),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_4),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_5),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_6),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_7),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_8),
    ASSET_BYTES(ASSET_TEX_PRACTICE_ICONS_BALL_BAT_GOOD_JOB),
    ASSET_BYTES(ASSET_TEX_TEXT_GLYPH_SHEETS),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_MARIO),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_LUIGI),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_PEACH),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_DAISY),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_YOSHI),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_BIRDO),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_WARIO),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_BOWSER),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR),
    ASSET_BYTES(ASSET_TEX_HELP_TEXT_PAGES),
    ASSET_BYTES(ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS),
    ASSET_BYTES(ASSET_TEX_RECORDS_BOOK),
    ASSET_BYTES(ASSET_STADIUM_PREVIEWS),
    ASSET_BYTES(ASSET_TEX_OPTIONS_SCREEN_TEXT),
    ASSET_BYTES(ASSET_TEX_TITLE_SCREEN_LOGO_AND_ARTWORK),
    ASSET_BYTES(ASSET_TEX_TITLE_SCREEN_MARIO_AND_DK_ARTWORK),
    ASSET_BYTES(ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP),
    ASSET_BYTES(ASSET_TEX_CHARACTER_PORTRAITS_DOTTED),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_1),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_2),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_3),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_4),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_5),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_6),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_7),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WELCOME_TO_MARIO_SUPERSTAR_BASEBALL),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WHAT_S_A_STAR_CHANCE),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_STAR_CHANCE),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WHAT_S_CHEMISTRY),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WATCH_YOUR_STAMINA),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_BLOCKS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WATCH_OUT_FOR_BARRELS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_CAREFUL_WHEN_YOU_CROSS_THE_RIVER),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_A_KLAPTRAP),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_STAY_AWAY_FROM_CHAIN_CHOMPS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_FORECAST_SANDSTORMS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_TEAM_STARS_ARE_HIDDEN_IN_THE_SAND),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_PIRANHA_PLANT_INFESTATION),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_STAR_PIRANHA_PLANT),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_THWOMPS_CAN_BE_A_PAIN),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_DON_T_GET_BURNT),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_AIM_FOR_THE_STAR_PANEL),
};

static inline void incrementCapped(s16* value) {
    if (*value < 0x7FFE) {
        (*value)++;
    } else {
        *value = 0x7FFF;
    }
}

void practiceResetPauseMenuState(void) {
    g_Practice.frames_onPauseScreen = 0;
    pauseControl.state = PRACTICE_PAUSE_STATE_OPEN;
    pauseControl.cursor = 0;
}

void practice_updateCompletionMenu(void) {
    g_System.animationsFrozen = 1;
    incrementCapped(&g_Practice.frames_onPauseScreen);
    incrementCapped(&g_Practice.frames_onPauseScreen2);
    incrementCapped(&pauseControl.menuFrames);
    incrementCapped(&pauseControl.counter);
    incrementCapped(&pauseControl.stateFrames);
    incrementCapped(&g_Practice.frames_onGuidedMessage);

    switch (pauseControl.state) {
    case PRACTICE_COMPLETION_STATE_OPEN: {
        if (g_Practice.practiceLevel == practice_subMenu_length[g_Practice.selectedPracticeType * 5] - 1) {
            pauseControl.optionSet = PRACTICE_OPTION_SET_COMPLETION_LAST_LEVEL;
        } else {
            pauseControl.optionSet = PRACTICE_OPTION_SET_COMPLETION;
        }
        pauseControl.port = g_Practice.playerPort;
        g_Practice.frames_onPauseScreen2 = 0;
        pauseControl.state = PRACTICE_COMPLETION_STATE_APPEAR;
        break;
    }
    case PRACTICE_COMPLETION_STATE_APPEAR:
        if (g_Practice.frames_onPauseScreen2 > 30) {
            pauseControl.state = PRACTICE_COMPLETION_STATE_CHOOSE;
        }
        break;
    case PRACTICE_COMPLETION_STATE_CHOOSE:
        practiceMenuLogic();
        pauseControl.stateFrames = 0;
        break;
    case PRACTICE_COMPLETION_STATE_RETRY_FADE:
    case PRACTICE_COMPLETION_STATE_NEXT_LEVEL_FADE:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        pauseControl.state++;
        break;
    case PRACTICE_COMPLETION_STATE_RETRY:
    case PRACTICE_COMPLETION_STATE_NEXT_LEVEL:
        if (sceneTransition.covered != 0) {
            g_Practice.loadingGuidedPractice = 0;
            pauseControl.optionListExit = OPTION_LIST_EXIT_NOW;
            g_Practice.pauseMenuActive = 0;
            hugeAnimStruct._307D = 0;
            if (pauseControl.state == PRACTICE_COMPLETION_STATE_NEXT_LEVEL) {
                g_Practice.practiceState = PRACTICE_STATE_0;
                g_Practice.practiceLevel++;
                g_Practice.tutorialState = TUTORIAL_STATE_LOADING;
                g_Practice.framesSincePracticeMenuDefaultTransition = 0;
            } else {
                g_Practice.practiceState = PRACTICE_STATE_0;
                g_Practice.transitioningIndicator = 1;
                g_Practice.tutorialState = TUTORIAL_STATE_HANDING_OVER;
                g_Practice.framesSincePracticeMenuDefaultTransition = 0;
            }
        }
        break;
    case PRACTICE_COMPLETION_STATE_PRACTICE_MENU_FADE:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        pauseControl.state = PRACTICE_COMPLETION_STATE_PRACTICE_MENU;
        break;
    case PRACTICE_COMPLETION_STATE_PRACTICE_MENU:
        if (sceneTransition.covered != 0) {
            g_Practice.loadingGuidedPractice = 0;
            pauseControl.optionListExit = OPTION_LIST_EXIT_NOW;
            g_Practice.pauseMenuActive = 0;
            hugeAnimStruct._307D = 0;
            hugeAnimStruct._307E = 0;
            practiceMenu_setScreen(PRACTICE_MENU_SCREEN_TYPE_SELECT);
            g_Practice.returnToPracticeMenuState = 1;
            g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_PRACTICE_MENU;
            g_Practice.totalFrames = 0;
            g_Practice.framesInCurrTransitionState = 0;
            g_Practice.practiceState = PRACTICE_STATE_0;
            releaseRunnerObjects();
            transitionToReplay();
        }
        break;
    case PRACTICE_COMPLETION_STATE_QUIT_PROMPT: {
        int menuResult = exitMenu_main(g_Controls[pauseControl.port].newButtonInput);
        switch (menuResult) {
        case 1:
            if (g_Practice.progressNeedsSave != 0) {
                messageBox_forceClosed();
                endGame_resetSaveStage();
            } else {
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            }
            pauseControl.state = PRACTICE_COMPLETION_STATE_QUIT;
            break;
        case 2:
            pauseControl.state = PRACTICE_COMPLETION_STATE_CHOOSE;
            break;
        }
        break;
    }
    case PRACTICE_COMPLETION_STATE_QUIT:
        if (g_Practice.progressNeedsSave != 0) {
            if (endGame_memoryCardSaveStep(3) != 0) {
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
                g_Practice.progressNeedsSave = 0;
            }
        } else if (sceneTransition.covered != 0) {
            g_GameLogic.framesOfExitingToMenu = 1;
            pauseControl.optionListExit = OPTION_LIST_EXIT_NOW;
            messageBox_forceClosed();
        }
        break;
    default:
        break;
    }
}

#pragma dont_inline on
void practiceMenuLogic(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPort];
    s32 menu = 0;

    if (g_Practice.practiceLevel == PRACTICE_LEVEL_LAST_GUIDED) {
        menu = 1;
    }

    if (input->newButtonInput & INPUT_BUTTON_A) {
        if (g_Practice.currentMessageDoneTyping != 0) {
            switch (practiceCompletionMenu_actions[menu].actions[pauseControl.cursor]) {
            case 0:
                pauseControl.state = PRACTICE_COMPLETION_STATE_NEXT_LEVEL_FADE;
                break;
            case 1:
                pauseControl.state = PRACTICE_COMPLETION_STATE_RETRY_FADE;
                break;
            case 2:
                pauseControl.state = PRACTICE_COMPLETION_STATE_PRACTICE_MENU_FADE;
                break;
            case 3:
                exitMenu_resetFrame();
                pauseControl.state = PRACTICE_COMPLETION_STATE_QUIT_PROMPT;
                break;
            }
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
        }
    } else if (input->repeatButtonInput & INPUT_BUTTON_DOWN) {
        pauseControl.cursor++;
        if (pauseControl.cursor >= practiceCompletionMenu_actions[menu].count) {
            pauseControl.cursor = 0;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (input->repeatButtonInput & INPUT_BUTTON_UP) {
        pauseControl.cursor--;
        if (pauseControl.cursor < 0) {
            pauseControl.cursor = practiceCompletionMenu_actions[menu].count - 1;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    }
}

#pragma dont_inline reset

BOOL practice_checkForPause(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPort];

    if (hugeAnimStruct.loadSlots[0].state != 0) {
        return FALSE;
    }
    if (hugeAnimStruct.loadSlots[1].state != 0) {
        return FALSE;
    }
    if (g_Practice.frames_sincePracticeCompleted != 0 || g_Practice.goalReachedInd != 0) {
        return FALSE;
    }
    if (g_GameLogic.framesInGameStatus < 0x1E || sceneTransition.state != SCENE_TRANSITION_NONE) {
        return FALSE;
    }
    if (g_Practice.pauseMenuLoading != 0) {
        g_System.animationsFrozen = 1;
        g_Practice.frames_sinceTimeCalled++;
        if (g_Practice.frames_sinceTimeCalled >= 0x3C) {
            practiceOpenPauseMenu();
        }
        return TRUE;
    }
    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY && g_Pitcher.pitchTotalTimeCounter > 0) {
        return FALSE;
    }
    if (input->newButtonInput & INPUT_BUTTON_START) {
        g_System.animationsFrozen = 1;
        QueueTextToDisplay(HUD_BANNER_PAUSED, 0);
        g_Practice.pauseMenuLoading = 1;
        g_Practice.frames_sinceTimeCalled = 0;
        return TRUE;
    }
    return FALSE;
}
void practiceOpenPauseMenu(void) {
    g_Practice.pauseMenuLoading = 0;
    g_Practice.pauseMenuActive = 1;
    practiceResetPauseMenuState();
}

void practice_updatePauseMenu(void) {
    g_System.animationsFrozen = 1;
    incrementCapped(&g_Practice.frames_onPauseScreen);
    incrementCapped(&g_Practice.frames_onPauseScreen2);
    incrementCapped(&pauseControl.menuFrames);
    incrementCapped(&pauseControl.counter);
    incrementCapped(&pauseControl.stateFrames);

    switch (pauseControl.state) {
    case PRACTICE_PAUSE_STATE_OPEN:
        if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
            pauseControl.optionSet = PRACTICE_OPTION_SET_PAUSE_FREEPLAY;
        } else if (g_Practice.practiceLevel == practice_subMenu_length[g_Practice.selectedPracticeType * 5] - 1) {
            pauseControl.optionSet = PRACTICE_OPTION_SET_PAUSE_LAST_LEVEL;
        } else {
            pauseControl.optionSet = PRACTICE_OPTION_SET_PAUSE;
        }
        g_Practice.frames_onPauseScreen2 = 0;
        pauseControl.state = PRACTICE_PAUSE_STATE_APPEAR;
        break;
    case PRACTICE_PAUSE_STATE_APPEAR:
        if (g_Practice.frames_onPauseScreen2 > 30) {
            pauseControl.state = PRACTICE_PAUSE_STATE_CHOOSE;
        }
        break;
    case PRACTICE_PAUSE_STATE_CHOOSE:
        practicePauseMenuControl();
        break;
    case PRACTICE_PAUSE_STATE_HELP:
        practicePause_updateInfoPages();
        break;
    case PRACTICE_PAUSE_STATE_START_RESUME:
        pauseControl.optionListExit = OPTION_LIST_EXIT_ANIMATE;
        g_Practice.frames_onPauseScreen2 = 0;
        pauseControl.state = PRACTICE_PAUSE_STATE_RESUME;
        break;
    case PRACTICE_PAUSE_STATE_RESUME:
        if (g_Practice.frames_onPauseScreen2 > 30) {
            g_Practice.pauseMenuActive = 0;
        }
        break;
    case PRACTICE_PAUSE_STATE_PRACTICE_MENU_FADE:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        if (sceneTransition.covered != 0) {
            pauseControl.state = PRACTICE_PAUSE_STATE_PRACTICE_MENU;
        }
        break;
    case PRACTICE_PAUSE_STATE_PRACTICE_MENU:
    case PRACTICE_PAUSE_STATE_LESSON_MENU: {
        int i;
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING || g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING) {
            i = 0;
            do {
                releaseAnimObject(i + 9);
                i++;
            } while (i < 4);
        }
        pauseControl.optionListExit = OPTION_LIST_EXIT_NOW;
        g_Practice.pauseMenuActive = 0;
        hugeAnimStruct._307D = 0;
        hugeAnimStruct._307E = 0;
        if (pauseControl.state == PRACTICE_PAUSE_STATE_LESSON_MENU) {
            practiceMenu_setScreen(PRACTICE_MENU_SCREEN_CHARACTER_SELECT);
        } else {
            practiceMenu_setScreen(PRACTICE_MENU_SCREEN_TYPE_SELECT);
        }
        g_Practice.returnToPracticeMenuState = 1;
        g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_PRACTICE_MENU;
        g_Practice.totalFrames = 0;
        g_Practice.framesInCurrTransitionState = 0;
        g_Practice.practiceState = PRACTICE_STATE_0;
        releaseRunnerObjects();
        stopAllEffects();
        transitionToReplay();
        break;
    }
    case PRACTICE_PAUSE_STATE_LESSON_MENU_FADE:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        if (sceneTransition.covered != 0) {
            pauseControl.state = PRACTICE_PAUSE_STATE_LESSON_MENU;
        }
        break;
    case PRACTICE_PAUSE_STATE_NEXT_LEVEL_FADE:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        if (sceneTransition.covered != 0) {
            pauseControl.state = PRACTICE_PAUSE_STATE_NEXT_LEVEL;
        }
        break;
    case PRACTICE_PAUSE_STATE_NEXT_LEVEL:
        pauseControl.optionListExit = OPTION_LIST_EXIT_NOW;
        g_Practice.pauseMenuActive = FALSE;
        hugeAnimStruct._307D = 0;
        g_Practice.practiceLevel++;
        g_Practice.practiceState = PRACTICE_STATE_0;
        g_Practice.tutorialState = TUTORIAL_STATE_LOADING;
        g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        break;
    case PRACTICE_PAUSE_STATE_QUIT_PROMPT: {
        int menuResult = exitMenu_main(g_Controls[pauseControl.port].newButtonInput);
        switch (menuResult) {
        case 1:
            pauseControl.state = PRACTICE_PAUSE_STATE_QUIT;
            if (g_Practice.progressNeedsSave != 0) {
                messageBox_forceClosed();
                endGame_resetSaveStage();
            } else {
                changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            }
            break;
        case 2:
            pauseControl.state = PRACTICE_PAUSE_STATE_CHOOSE;
            break;
        }
        break;
    }
    case PRACTICE_PAUSE_STATE_QUIT:
        if (g_Practice.progressNeedsSave != 0) {
            if (endGame_memoryCardSaveStep(3) != 0) {
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
                g_Practice.progressNeedsSave = 0;
            }
        } else if (sceneTransition.covered != 0) {
            g_GameLogic.framesOfExitingToMenu = 1;
            pauseControl.optionListExit = OPTION_LIST_EXIT_NOW;
            messageBox_forceClosed();
        }
        break;
    default:
        break;
    }
}

void practicePauseMenuControl(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPort];
    int menuLength = 5;

    if (pauseControl.optionSet == PRACTICE_OPTION_SET_PAUSE_FREEPLAY) {
        menuLength = 5;
    } else if (pauseControl.optionSet == PRACTICE_OPTION_SET_PAUSE_LAST_LEVEL) {
        menuLength = 4;
    }
    if (input->newButtonInput & INPUT_BUTTON_START) {
        sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
        pauseControl.state = PRACTICE_PAUSE_STATE_START_RESUME;
    } else if (input->newButtonInput & INPUT_BUTTON_A) {
        sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
        if (pauseControl.optionSet == PRACTICE_OPTION_SET_PAUSE_FREEPLAY) {
            switch (pauseControl.cursor) {
            case 0:
                pauseControl.state = PRACTICE_PAUSE_STATE_START_RESUME;
                break;
            case 1:
                pauseControl.practiceHelpState = PRACTICE_HELP_STATE_OPEN;
                pauseControl.state = PRACTICE_PAUSE_STATE_HELP;
                break;
            case 2:
                pauseControl.state = PRACTICE_PAUSE_STATE_LESSON_MENU_FADE;
                break;
            case 3:
                pauseControl.state = PRACTICE_PAUSE_STATE_PRACTICE_MENU_FADE;
                break;
            case 4:
                exitMenu_resetFrame();
                pauseControl.stateFrames = 0;
                pauseControl.state = PRACTICE_PAUSE_STATE_QUIT_PROMPT;
                break;
            }
        } else if (pauseControl.optionSet == PRACTICE_OPTION_SET_PAUSE_LAST_LEVEL) {
            switch (pauseControl.cursor) {
            case 0:
                pauseControl.state = PRACTICE_PAUSE_STATE_START_RESUME;
                break;
            case 1:
                pauseControl.practiceHelpState = PRACTICE_HELP_STATE_OPEN;
                pauseControl.state = PRACTICE_PAUSE_STATE_HELP;
                break;
            case 2:
                pauseControl.state = PRACTICE_PAUSE_STATE_PRACTICE_MENU_FADE;
                break;
            case 3:
                exitMenu_resetFrame();
                pauseControl.stateFrames = 0;
                pauseControl.state = PRACTICE_PAUSE_STATE_QUIT_PROMPT;
                break;
            }
        } else {
            switch (pauseControl.cursor) {
            case 0:
                pauseControl.state = PRACTICE_PAUSE_STATE_START_RESUME;
                break;
            case 1:
                pauseControl.practiceHelpState = PRACTICE_HELP_STATE_OPEN;
                pauseControl.state = PRACTICE_PAUSE_STATE_HELP;
                break;
            case 2:
                pauseControl.state = PRACTICE_PAUSE_STATE_NEXT_LEVEL_FADE;
                break;
            case 3:
                pauseControl.state = PRACTICE_PAUSE_STATE_PRACTICE_MENU_FADE;
                break;
            case 4:
                exitMenu_resetFrame();
                pauseControl.stateFrames = 0;
                pauseControl.state = PRACTICE_PAUSE_STATE_QUIT_PROMPT;
                break;
            }
        }
    } else if (input->newButtonInput & INPUT_BUTTON_B) {
        if (pauseControl.cursor != 0) {
            pauseControl.cursor = 0;
        } else {
            pauseControl.state = PRACTICE_PAUSE_STATE_START_RESUME;
        }
        sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
    } else if (input->repeatButtonInput & INPUT_BUTTON_DOWN) {
        pauseControl.cursor++;
        if (pauseControl.cursor >= menuLength) {
            pauseControl.cursor = 0;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (input->repeatButtonInput & INPUT_BUTTON_UP) {
        pauseControl.cursor--;
        if (pauseControl.cursor < 0) {
            pauseControl.cursor = menuLength - 1;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    }
}

void practicePause_updateInfoPages(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPort];

    switch (pauseControl.practiceHelpState) {
    case PRACTICE_HELP_STATE_OPEN:
        pauseControl.helpPage = 1;
        pauseControl.helpPageCount = 3;
        pauseControl.optionListExit = OPTION_LIST_EXIT_ANIMATE;
        pauseControl.practiceHelpState = PRACTICE_HELP_STATE_LOAD;
        break;
    case PRACTICE_HELP_STATE_LOAD:
        if (loadUIContainer(CommonUIFiles_practicePause + 0x20, 0x13) != 0) {
            pauseControl.practiceHelpState = PRACTICE_HELP_STATE_WAIT_FOR_LIST;
        }
        break;
    case PRACTICE_HELP_STATE_WAIT_FOR_LIST:
        if (pauseControl.optionListExit == OPTION_LIST_EXIT_DONE) {
            pauseControl.practiceHelpState = PRACTICE_HELP_STATE_START_APPEAR;
        }
        break;
    case PRACTICE_HELP_STATE_START_APPEAR:
        pauseControl.practiceHelpState = PRACTICE_HELP_STATE_APPEAR;
        break;
    case PRACTICE_HELP_STATE_APPEAR:
        if (g_MatchHudState[MATCH_HUD_PAGE_INDICATOR_BUSY] == 0) {
            pauseControl.practiceHelpState = PRACTICE_HELP_STATE_INPUT;
        }
        break;
    case PRACTICE_HELP_STATE_INPUT:
        if (g_MatchHudState[MATCH_HUD_PAGE_INDICATOR_BUSY] == 0) {
            if (input->newButtonInput & INPUT_BUTTON_B) {
                pauseControl.practiceHelpState = PRACTICE_HELP_STATE_START_LEAVE;
                sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            } else if ((input->repeatButtonInput & INPUT_BUTTON_LEFT) && pauseControl.helpPage != 0) {
                pauseControl.helpPage--;
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            } else if (input->repeatButtonInput & INPUT_BUTTON_RIGHT) {
                if (pauseControl.helpPage < pauseControl.helpPageCount - 1) {
                    pauseControl.helpPage++;
                    sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
                }
            }
        }
        break;
    case PRACTICE_HELP_STATE_START_LEAVE:
        pauseControl.practiceHelpState = PRACTICE_HELP_STATE_LEAVE;
        break;
    case PRACTICE_HELP_STATE_LEAVE:
        if (g_MatchHudState[MATCH_HUD_PAGE_INDICATOR_BUSY] == 0) {
            freeUIContainer(0x13);
            pauseControl.state = PRACTICE_PAUSE_STATE_OPEN;
        }
        break;
    default:
        break;
    }
}

void practice_resetInstructionState(void) {
    g_Practice.framesOnAllInstructions = 0;
    g_Practice._164 = 0;
    g_Practice.framesOnCurrInstruction = 0;
    g_Practice.laukituTextChannelIndex = -1;
    g_Practice.lakituTextIndex_stored = -1;
    g_Practice.diagramTextChannelIndex = -1;
    g_Practice.diagramTitleTextIndex_stored = -1;
    g_Practice.cpuCommandDuration = 0;
    g_Practice.instructionNumber = 0;
    g_Practice.currentMessageDoneTyping = FALSE;
    g_Practice.commandIndex = 0;
    g_Practice.allInstructionsComplete = FALSE;
    g_Practice.instructionComplete_readyToAdvance = FALSE;
    g_Practice.allowPlayToEndIndicator = FALSE;
    g_Practice.completionMenuActive = FALSE;
    g_Practice.goalReachedInd = 0;
    g_Practice.goalProgress = 0;
    g_Practice.diagramElement = 0;
    g_Practice.diagramFrame = 0;
    g_Practice.practice_runner_countInputForMashing = 0;
    g_Practice.practice_fielding_enableSprinting = FALSE;
    g_Practice.scriptedSwingMode = 0;
    g_Practice.diagramPanelShown = FALSE;
    g_Practice.cpu_heldButtons[0] = 0;
    g_Practice.cpu_heldButtons[1] = 0;
    g_Practice.cpu_inputDuration[0] = 0;
    g_Practice.cpu_inputDuration[1] = 0;
    g_Practice.frames_sincePracticeCompleted = 0;
    g_Practice.pitcherAIInd = FALSE;
    g_Practice.batterAIInd = FALSE;
    g_GameLogic.pitcherAIInd[0] = g_GameLogic.pitcherAIInd[1] = FALSE;
    g_GameLogic.batterAIInd[0] = g_GameLogic.batterAIInd[1] = FALSE;
    g_GameLogic.teamAIInd[0] = g_GameLogic.teamAIInd[1] = FALSE;
    g_GameLogic.autoFielding[0] = g_GameLogic.autoFielding[1] = FALSE;
    g_GameLogic.autoRunningInd[0] = g_GameLogic.autoRunningInd[1] = FALSE;
    practiceResetInputs();
}

void practiceResetInputs(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        g_Practice.inputs[i].controlStickAngle = -1;
        g_Practice.inputs[i].controlStickMagnitude = 0;
        g_Practice.inputs[i].buttonInput = 0;
        g_Practice.inputs[i].newButtonInput = 0;
        g_Practice.inputs[i].repeatButtonInput = 0;
        g_Practice.inputs[i].right_left = 0;
        g_Practice.inputs[i].up_down = 0;
        g_Practice.inputs[i].rightTriggerDistance = 0;
        g_Practice.inputs[i].leftTriggerDistance = 0;
    }
}

void practice_giveAndDemonstrateInstructions(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPort];

    incrementCapped(&g_Practice.framesOnAllInstructions);
    if (g_Practice.instructionComplete_readyToAdvance == 0 && g_Practice.allInstructionsComplete == 0) {
        incrementCapped(&g_Practice.framesOnCurrInstruction);
    }
    if (g_Practice.tutorialState == TUTORIAL_STATE_DEMONSTRATION && (input->newButtonInput & INPUT_BUTTON_START)) {
        if (g_Practice.tutorialState != TUTORIAL_STATE_HANDING_OVER) {
            g_Practice.practiceState = PRACTICE_STATE_0;
            g_Practice.tutorialState = TUTORIAL_STATE_HANDING_OVER;
            g_Practice.framesSincePracticeMenuDefaultTransition = 0;
        }
    } else if (g_Practice.allInstructionsComplete != 0) {
        if (input->newButtonInput & INPUT_BUTTON_A) {
            if (g_Practice.tutorialState != TUTORIAL_STATE_HANDING_OVER) {
                g_Practice.practiceState = PRACTICE_STATE_0;
                g_Practice.tutorialState = TUTORIAL_STATE_HANDING_OVER;
                g_Practice.framesSincePracticeMenuDefaultTransition = 0;
            }
        }
    } else {
        playPracticeCPUInputs();
    }
}

int setUpPlayerTryingSkill(void) {
    // Kept goto: a break in case 3 makes every other case set its own return value.
    u16 framesInTransition;

    if (g_Practice.transitioningIndicator == 0) {
        g_System.animationsFrozen = 1;
        switch (g_Practice.practiceState) {
        case PRACTICE_STATE_0:
            g_Practice.framesInCurrTransitionState = 0;
            g_Practice.practiceState++;
            break;
        case PRACTICE_STATE_1:
            framesInTransition = *(u16*)&g_Practice.framesInCurrTransitionState;
            if (framesInTransition > 30) {
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
                g_Practice.practiceState++;
            }
            break;
        case PRACTICE_STATE_2:
            if (sceneTransition.covered != 0) {
                g_Practice.practiceState++;
            }
            break;
        case PRACTICE_STATE_3:
            goto transition;
        default:
            break;
        }
    } else {
transition:
        resetParticleSystem();
        transitionToPlayerControl();
        return TRUE;
    }
    return FALSE;
}

static inline void setCpuStickFromButtons(InputStruct* input) {
    if ((input->buttonInput & INPUT_BUTTON_RIGHT) && (input->buttonInput & INPUT_BUTTON_UP)) {
        input->controlStickAngle = 0x200;
    } else if ((input->buttonInput & INPUT_BUTTON_UP) && (input->buttonInput & INPUT_BUTTON_LEFT)) {
        input->controlStickAngle = 0x600;
    } else if ((input->buttonInput & INPUT_BUTTON_LEFT) && (input->buttonInput & INPUT_BUTTON_DOWN)) {
        input->controlStickAngle = 0xA00;
    } else if ((input->buttonInput & INPUT_BUTTON_DOWN) && (input->buttonInput & INPUT_BUTTON_RIGHT)) {
        input->controlStickAngle = 0xE00;
    } else if (input->buttonInput & INPUT_BUTTON_RIGHT) {
        input->controlStickAngle = 0;
    } else if (input->buttonInput & INPUT_BUTTON_UP) {
        input->controlStickAngle = 0x400;
    } else if (input->buttonInput & INPUT_BUTTON_LEFT) {
        input->controlStickAngle = 0x800;
    } else if (input->buttonInput & INPUT_BUTTON_DOWN) {
        input->controlStickAngle = 0xC00;
    }
    if (input->controlStickAngle >= 0) {
        input->controlStickMagnitude = 0x40;
    }
}

void playPracticeCPUInputs(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPort];
    s16 i;
    s16* commandList;

    g_Practice.inputs[0].newButtonInput = 0;
    g_Practice.inputs[1].newButtonInput = 0;

    if (g_Practice.instructionComplete_readyToAdvance != 0) {
        if (g_Practice.currentMessageDoneTyping != 0 && (input->newButtonInput & INPUT_BUTTON_A)) {
            g_Practice.instructionComplete_readyToAdvance = 0;
            g_Practice.framesOnCurrInstruction = 0;
            g_Practice.currentMessageDoneTyping = 0;
            g_Practice.instructionNumber++;
        }
        if (g_Practice.instructionComplete_readyToAdvance == 1) {
            g_System.animationsFrozen = 1;
        }
        g_Practice.skipPracticeFrameInd = 1;
        return;
    }

    if (g_Practice.scriptPauseFrames != 0) {
        g_Practice.scriptPauseFrames--;
        if (g_Practice.scriptPauseFrames != 0) {
            g_System.animationsFrozen = 1;
            g_Practice.skipPracticeFrameInd = 1;
            return;
        }
    }

    practiceResetInputs();

    for (i = 0; i < 2; i++) {
        if (g_Practice.cpu_inputDuration[i] != 0) {
            g_Practice.cpu_inputDuration[i]--;
            if (g_Practice.cpu_inputDuration[i] != 0) {
                g_Practice.inputs[i].buttonInput = g_Practice.cpu_heldButtons[i];
                setCpuStickFromButtons(&g_Practice.inputs[i]);
            }
        }
    }

    if (g_Practice.cpuCommandDuration != 0) {
        g_Practice.cpuCommandDuration--;
        if (g_Practice.cpuCommandDuration != 0) {
            return;
        }
    }

    commandList = g_Practice.commandList;

    for (;;) {
        s16 cmd = commandList[g_Practice.commandIndex];
        s16 key = (s16)(cmd & 0xFF00);
        s16 team;

        switch (key) {
        case 0x100:
            g_Practice.commandIndex++;
            g_Practice.cpuCommandDuration = commandList[g_Practice.commandIndex] & 0xFFF;
            g_Practice.commandIndex++;
            return;
        case 0x200:
            g_Practice.commandIndex++;
            g_Practice.scriptPauseFrames = commandList[g_Practice.commandIndex] & 0xFFF;
            g_Practice.commandIndex++;
            return;
        case 0x300:
            g_Practice.instructionComplete_readyToAdvance = 1;
            g_Practice.commandIndex++;
            return;
        case 0x400:
            g_Practice.instructionComplete_readyToAdvance = 2;
            g_Practice.commandIndex++;
            return;
        case 0x1100:
        case 0x1300:
            team = (key == 0x1100) ? (s16)g_GameLogic.teamBatting : (s16)g_GameLogic.teamFielding;
            g_Practice.commandIndex++;
            g_Practice.inputs[team].newButtonInput |= commandList[g_Practice.commandIndex] & 0xFFF;
            break;
        case 0x1200:
        case 0x1400:
            team = (key == 0x1200) ? (s16)g_GameLogic.teamBatting : (s16)g_GameLogic.teamFielding;
            g_Practice.commandIndex++;
            g_Practice.cpu_heldButtons[team] = commandList[g_Practice.commandIndex];
            g_Practice.inputs[team].buttonInput |= g_Practice.cpu_heldButtons[team];
            g_Practice.inputs[team].newButtonInput |= g_Practice.cpu_heldButtons[team];
            g_Practice.commandIndex++;
            setCpuStickFromButtons(&g_Practice.inputs[team]);
            g_Practice.cpu_inputDuration[team] = commandList[g_Practice.commandIndex] & 0xFFF;
            break;
        case 0x1500:
            g_Practice.practice_runner_countInputForMashing = 1;
            break;
        case 0x1600:
            g_Practice.practice_runner_countInputForMashing = 0;
            break;
        case 0x1700:
            g_Practice.practice_fielding_enableSprinting = 1;
            break;
        case 0x1800:
            g_Practice.practice_fielding_enableSprinting = 0;
            break;
        case 0x2100:
            g_Practice.commandIndex++;
            g_Practice.lakituTextIndex = commandList[g_Practice.commandIndex] & 0xFFF;
            break;
        case 0x2200:
            g_Practice.commandIndex++;
            g_Practice.diagramTitleTextIndex = commandList[g_Practice.commandIndex] & 0xFFF;
            break;
        case 0x2300:
            g_Practice.diagramTitleTextIndex = 0;
            break;
        case 0x3100:
            g_Practice.allowPlayToEndIndicator = 1;
            break;
        case 0x3200:
            g_Practice.commandIndex++;
            g_Practice.practice_hitHorizontalPower = commandList[g_Practice.commandIndex];
            g_Practice.commandIndex++;
            g_Practice.practice_hitVerticalAngle = commandList[g_Practice.commandIndex];
            g_Practice.commandIndex++;
            g_Practice.practice_hitHorizontalAngle = commandList[g_Practice.commandIndex];
            break;
        case 0x3300:
            g_Practice.scriptedSwingMode = (u8)cmd;
            g_Practice.scriptedSwingMode = (u8)cmd + 1;
            break;
        case 0x4100:
            g_Practice.diagramElement = 0;
            g_Practice.diagramFrame = 0;
            break;
        case 0x4200:
            g_Practice.diagramElement = (u8)cmd;
            break;
        case 0x4300:
            g_Practice.diagramFrame = (u8)cmd;
            break;
        case 0x4800:
            g_Practice.diagramPanelShown = 0;
            break;
        case 0x4900:
            g_Practice.diagramPanelShown = 1;
            break;
        case 0x5100:
            g_Camera.practiceViewRequest = 1;
            g_Camera.practiceView = (u8)cmd;
            break;
        case 0x5200:
            g_Camera.practiceViewRequest = 2;
            break;
        case 0x7F00:
            g_Practice.allInstructionsComplete = 1;
            g_System.animationsFrozen = 1;
            return;
        default:
            break;
        }
        g_Practice.commandIndex++;
    }
}

void practiceStartGuidedMessage(int messageSet, int variant) {
    g_Practice.loadingGuidedPractice = 1;
    g_Practice.guidedMessageSceneStarted = 0;
    g_Practice.guidedMessageSet = messageSet;
    g_Practice.guidedMessageVariant = variant;
    g_Practice.guidedMessageIndex = 0;
    g_Practice.frames_onGuidedMessage = 0;
}

BOOL loadGuidedPractice(void) {
    InputStruct* input = &g_Controls[g_Practice.playerPortByte];

    if (g_Practice.loadingGuidedPractice == 0) {
        return FALSE;
    }
    if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        return FALSE;
    }
    incrementCapped(&g_Practice.frames_onGuidedMessage);
    if (g_Practice.frames_onGuidedMessage > 0x5A && (input->newButtonInput & (INPUT_BUTTON_START | INPUT_BUTTON_A))) {
        g_Practice.guidedMessageIndex++;
        if (g_Practice.guidedMessageIndex >= 3 || practiceGuidedMessage_textIds[g_Practice.guidedMessageSet][g_Practice.guidedMessageVariant][g_Practice.guidedMessageIndex] < 0) {
            g_Practice.loadingGuidedPractice = 0;
        }
    }
    return TRUE;
}


