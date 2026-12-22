#include "main/team_management/default_records.h"
#include "main/sound/File_0x80062a94.h"
#include "static/UnknownHomes_Static.h"
#include "static/menu_control.h"
#include "game/character_stats.h"
#include "game/challenge/star_mission_data.h"

f32 charSizeMultipliers[NUM_CHOOSABLE_CHARACTERS][2] = {
    { 1.18f, 1.1f }, { 1.18f, 1.1f }, { 1.11f, 1.0f },
    { 1.18f, 1.15f }, { 1.18f, 1.08f }, { 1.18f, 1.1f },
    { 1.18f, 1.1f }, { 1.2f, 1.1f }, { 1.2f, 1.18f },
    { 1.0f, 0.8f }, { 1.18f, 1.06f }, { 1.0f, 0.8f },
    { 1.18f, 1.1f }, { 1.4f, 1.32f }, { 1.2f, 1.12f },
    { 1.4f, 1.32f }, { 1.2f, 1.12f }, { 1.18f, 1.1f },
    { 1.0f, 0.92f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.2f, 1.08f }, { 1.2f, 1.08f }, { 1.2f, 1.08f },
    { 1.2f, 1.12f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.2f, 1.12f }, { 1.4f, 1.32f }, { 1.4f, 1.32f },
    { 1.4f, 1.32f }, { 1.4f, 1.32f }, { 1.4f, 1.32f },
    { 1.2f, 1.12f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.2f, 1.12f }, { 1.2f, 1.12f }, { 1.1f, 0.7f },
    { 1.18f, 1.15f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.18f, 1.1f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.2f, 1.12f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.2f, 1.12f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
    { 1.2f, 1.12f }, { 1.2f, 1.12f }, { 1.2f, 1.12f },
};

f32 ballScaleFactors[13][3] = {
    { 1.5f, 2.0f, 1.5f },
    { 1.5f, 2.5f, 1.5f },
    { 1.5f, 2.5f, 1.5f },
    { 1.5f, 2.5f, 1.5f },
    { 1.5f, 2.5f, 1.5f },
    { 1.7f, 3.0f, 1.7f },
    { 1.2f, 2.5f, 1.2f },
    { 1.5f, 2.5f, 1.5f },
    { 1.5f, 2.5f, 1.5f },
    { 1.0f, 1.7f, 1.0f },
    { 1.2f, 2.0f, 1.2f },
    { 1.5f, 2.5f, 1.5f },
    { 1.5f, 2.5f, 1.5f },
};

u8 lbl_800E854C[12] = { 0, 1, 4, 5, 10, 11, 6, 17, 2, 3, 9, 19 };

CharStaticIndex characterStaticIndexes[NUM_CHOOSABLE_CHARACTERS] = {
    { 0, CHAR_ID_MARIO, 0, 1, 1, 0 },
    { 0, CHAR_ID_LUIGI, 1, 1, 1, 0 },
    { 0, CHAR_ID_DK, 2, 1, 1, 0 },
    { 0, CHAR_ID_DIDDY, 3, 1, 1, 0 },
    { 0, CHAR_ID_PEACH, 4, 1, 1, 0 },
    { 0, CHAR_ID_DAISY, 5, 1, 1, 0 },
    { 0, CHAR_ID_YOSHI, 6, 1, 1, 0 },
    { 0, CHAR_ID_BABYMARIO, 7, 1, 0, 0 },
    { 0, CHAR_ID_BABYLUIGI, 8, 1, 0, 0 },
    { 0, CHAR_ID_BOWSER, 9, 1, 1, 0 },
    { 0, CHAR_ID_WARIO, 10, 1, 1, 0 },
    { 0, CHAR_ID_WALUIGI, 11, 1, 1, 0 },
    { 1, CHAR_ID_KOOPA_GREEN, 12, 1, 0, 0 },
    { 2, CHAR_ID_TOAD_RED, 13, 1, 0, 0 },
    { 0, CHAR_ID_BOO, 14, 1, 0, 0 },
    { 0, CHAR_ID_TOADETTE, 15, 1, 0, 0 },
    { 3, CHAR_ID_SHYGUY_RED, 16, 1, 0, 0 },
    { 0, CHAR_ID_BIRDO, 17, 1, 1, 0 },
    { 0, CHAR_ID_MONTY, 18, 1, 0, 0 },
    { 0, CHAR_ID_BOWSERJR, 19, 1, 1, 0 },
    { 4, CHAR_ID_PARATROOPA_RED, 20, 1, 0, 0 },
    { 5, CHAR_ID_PIANTA_BLUE, 21, 1, 0, 0 },
    { 5, CHAR_ID_PIANTA_BLUE, 21, 0, 0, 1 },
    { 5, CHAR_ID_PIANTA_BLUE, 21, 0, 0, 2 },
    { 6, CHAR_ID_NOKI_BLUE, 22, 1, 0, 0 },
    { 6, CHAR_ID_NOKI_BLUE, 22, 0, 0, 1 },
    { 6, CHAR_ID_NOKI_BLUE, 22, 0, 0, 2 },
    { 7, CHAR_ID_BRO_HAMMER, 23, 1, 0, 0 },
    { 0, CHAR_ID_TOADSWORTH, 24, 1, 0, 0 },
    { 2, CHAR_ID_TOAD_RED, 13, 0, 0, 1 },
    { 2, CHAR_ID_TOAD_RED, 13, 0, 0, 2 },
    { 2, CHAR_ID_TOAD_RED, 13, 0, 0, 3 },
    { 2, CHAR_ID_TOAD_RED, 13, 0, 0, 4 },
    { 8, CHAR_ID_MAGIKOOPA_BLUE, 25, 1, 0, 0 },
    { 8, CHAR_ID_MAGIKOOPA_BLUE, 25, 0, 0, 1 },
    { 8, CHAR_ID_MAGIKOOPA_BLUE, 25, 0, 0, 2 },
    { 8, CHAR_ID_MAGIKOOPA_BLUE, 25, 0, 0, 3 },
    { 0, CHAR_ID_KINGBOO, 26, 1, 0, 0 },
    { 0, CHAR_ID_PETEY, 27, 1, 0, 0 },
    { 0, CHAR_ID_DIXIE, 28, 1, 0, 0 },
    { 0, CHAR_ID_GOOMBA, 29, 1, 0, 0 },
    { 0, CHAR_ID_PARAGOOMBA, 30, 1, 0, 0 },
    { 1, CHAR_ID_KOOPA_GREEN, 12, 0, 0, 1 },
    { 4, CHAR_ID_PARATROOPA_RED, 20, 0, 0, 1 },
    { 3, CHAR_ID_SHYGUY_RED, 16, 0, 0, 1 },
    { 3, CHAR_ID_SHYGUY_RED, 16, 0, 0, 2 },
    { 3, CHAR_ID_SHYGUY_RED, 16, 0, 0, 3 },
    { 3, CHAR_ID_SHYGUY_RED, 16, 0, 0, 4 },
    { 9, CHAR_ID_DRYBONES_GRAY, 31, 1, 0, 0 },
    { 9, CHAR_ID_DRYBONES_GRAY, 31, 0, 0, 1 },
    { 9, CHAR_ID_DRYBONES_GRAY, 31, 0, 0, 2 },
    { 9, CHAR_ID_DRYBONES_GRAY, 31, 0, 0, 3 },
    { 7, CHAR_ID_BRO_HAMMER, 23, 0, 0, 1 },
    { 7, CHAR_ID_BRO_HAMMER, 23, 0, 0, 2 },
};

E(u8, CHAR_ID) recordsCharacterToCharID[32] = {
    CHAR_ID_MARIO, CHAR_ID_LUIGI, CHAR_ID_DK, CHAR_ID_DIDDY,
    CHAR_ID_PEACH, CHAR_ID_DAISY, CHAR_ID_YOSHI, CHAR_ID_BABYMARIO,
    CHAR_ID_BABYLUIGI, CHAR_ID_BOWSER, CHAR_ID_WARIO, CHAR_ID_WALUIGI,
    CHAR_ID_KOOPA_GREEN, CHAR_ID_TOAD_RED, CHAR_ID_BOO, CHAR_ID_TOADETTE,
    CHAR_ID_SHYGUY_RED, CHAR_ID_BIRDO, CHAR_ID_MONTY, CHAR_ID_BOWSERJR,
    CHAR_ID_PARATROOPA_RED, CHAR_ID_PIANTA_BLUE, CHAR_ID_NOKI_BLUE, CHAR_ID_BRO_HAMMER,
    CHAR_ID_TOADSWORTH, CHAR_ID_MAGIKOOPA_BLUE, CHAR_ID_KINGBOO, CHAR_ID_PETEY,
    CHAR_ID_DIXIE, CHAR_ID_GOOMBA, CHAR_ID_PARAGOOMBA, CHAR_ID_DRYBONES_GRAY,
};

s8 lbl_800E86BC[17][3] = {
    { -1, 100, 0 }, { -1, 50, 10 }, { -1, 50, 10 }, { -1, 50, 10 },
    { -1, 30, 5 }, { 4, 30, 5 }, { 5, 30, 5 }, { 5, 30, 5 },
    { 5, 30, 5 }, { 2, 30, 5 }, { 2, 30, 5 }, { 2, 30, 5 },
    { 3, 30, 5 }, { 3, 30, 5 }, { 1, 30, 5 }, { 1, 30, 5 },
    { 1, 30, 5 },
};

SuperstarStatBonus superstarStatBonus = { 50, 50, 50, 50, 50, 50, 50, 20, 20, 50, 50, 50 };

GameInitVariables g_d_GameSettings = {
    0, 0, 0, GAME_TYPE_EXHIBITION_GAME, 1, STADIUM_ID_MARIO_STADIUM, 0, 0, { 0, 1 }, 1,
};

InningSettings inningSetting = {
    9, { 12, 3 }, 2, 1, 0, { 1 },
    {
        { 0, 0, 0, 0, 1, 1, 0 },
        { 0, 0, 0, 0, 1, 1, 0 },
        { 0, 0, 0, 0, 1, 1, 0 },
        { 0, 0, 0, 0, 1, 1, 0 },
    },
    { 1, 0, 1 },
};

MenuControl g_MenuControl = {
    0, 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
};

__declspec(section ".rodata") const char lbl_800E63A0[] = "snd/my_snd_h/mario_01_h.adp";
__declspec(section ".rodata") const char lbl_800E63BC[] = "snd/my_snd_h/koopa_h.adp";
__declspec(section ".rodata") const char lbl_800E63D8[] = "snd/my_snd_h/wario_h.adp";
__declspec(section ".rodata") const char lbl_800E63F4[] = "snd/my_snd_h/yoshi_h.adp";
__declspec(section ".rodata") const char lbl_800E6410[] = "snd/my_snd_h/peach_h.adp";
__declspec(section ".rodata") const char lbl_800E642C[] = "snd/my_snd_h/donkey_h.adp";
__declspec(section ".rodata") const char lbl_800E6448[] = "snd/my_snd_h/replay_h.adp";
__declspec(section ".rodata") const char lbl_800E6464[] = "snd/my_snd_h/result_h.adp";
__declspec(section ".rodata") const char lbl_800E6480[] = "snd/my_snd_h/cha_victry_h.adp";
__declspec(section ".rodata") const char lbl_800E64A0[] = "snd/my_snd_h/toy_h.adp";
__declspec(section ".rodata") const char lbl_800E64B8[] = "snd/my_snd_h/cha_map_h.adp";
__declspec(section ".rodata") const char lbl_800E64D4[] = "snd/my_snd_h/cha_demo_h.adp";
__declspec(section ".rodata") const char lbl_800E64F0[] = "snd/my_snd_h/cha_end_jin_h.adp";
__declspec(section ".rodata") const char lbl_800E6510[] = "snd/my_snd_h/cha_s_roll_h.adp";
__declspec(section ".rodata") const char lbl_800E6530[] = "snd/my_snd_h/home_in_h.adp";
#if VERSION <= VERSION_JP
// main() in main/system/main.c reports these.
__declspec(section ".rodata") const char lbl_800E4DCC[] = "########< Goto IPL!! >########\n";
__declspec(section ".rodata") const char lbl_800E4DEC[] = "########< Restart!! >########\n";
#endif

StreamDescriptor streamDescriptors[15] = {
    { lbl_800E63A0, 0x1070000, 0, 0x1070000 },
    { lbl_800E63BC, 0x1040000, 0, 0x1040000 },
    { lbl_800E63D8, 0x1020000, 0, 0x1020000 },
    { lbl_800E63F4, 0x1070000, 0, 0x1070000 },
    { lbl_800E6410, 0x1088000, 0, 0x1088000 },
    { lbl_800E642C, 0x1040000, 0, 0x1040000 },
    { lbl_800E6448, 0xA18000, 0, 0xA18000 },
    { lbl_800E6464, 0xA18000, 0, 0xA18000 },
    { lbl_800E6480, 0xAC0000, 0, 0xAC0000 },
    { lbl_800E64A0, 0x1010000, 0, 0x1010000 },
    { lbl_800E64B8, 0x9A8000, 0, 0x9A8000 },
    { lbl_800E64D4, 0x198000, 0, 0x198000 },
    { lbl_800E64F0, 0x38000, 0, 0x38000 },
    { lbl_800E6510, 0xC40000, 0, 0xC40000 },
    { lbl_800E6530, 0x40000, 0, 0x40000 },
};

u8 lbl_800E88A4[] = {
    127, 64, 127, 64, 127, 64, 127, 64, 127, 64, 127, 64, 127, 64, 127, 64,
    127, 64, 127, 64, 127, 64,   0,  0, 127, 64, 127, 64, 127, 64,   0,  0,
};

DefaultResultEntry lbl_800E88C4[6][5] = {
    {
        { 3000, 280, CHAR_ID_BOWSER },
        { 2500, 270, CHAR_ID_DK },
        { 2000, 260, CHAR_ID_WARIO },
        { 1500, 250, CHAR_ID_PIANTA_BLUE },
        { 1000, 240, CHAR_ID_BOWSERJR },
    },
    {
        { 2500, 0, CHAR_ID_PEACH },
        { 2000, 0, CHAR_ID_DAISY },
        { 1500, 0, CHAR_ID_LUIGI },
        { 1000, 0, CHAR_ID_BABYMARIO },
        { 500, 0, CHAR_ID_TOAD_RED },
    },
    {
        { 3000, 0, CHAR_ID_MARIO },
        { 2500, 0, CHAR_ID_MAGIKOOPA_BLUE },
        { 2000, 0, CHAR_ID_DIDDY },
        { 1500, 0, CHAR_ID_SHYGUY_RED },
        { 1000, 0, CHAR_ID_DAISY },
    },
    {
        { 40, 0, CHAR_ID_BABYMARIO },
        { 30, 0, CHAR_ID_YOSHI },
        { 20, 0, CHAR_ID_DIDDY },
        { 15, 0, CHAR_ID_DAISY },
        { 10, 0, CHAR_ID_PARATROOPA_GREEN },
    },
    {
        { 90, 0, CHAR_ID_MARIO },
        { 80, 0, CHAR_ID_LUIGI },
        { 70, 0, CHAR_ID_DK },
        { 60, 0, CHAR_ID_DIDDY },
        { 50, 0, CHAR_ID_PEACH },
    },
    {
        { 100, 0, CHAR_ID_BOWSER },
        { 80, 0, CHAR_ID_BOWSERJR },
        { 70, 0, CHAR_ID_KINGBOO },
        { 60, 0, CHAR_ID_PARAGOOMBA },
        { 50, 0, CHAR_ID_YOSHI },
    },
};

DefaultResultEntry lbl_800E8A2C[5] = {
    { 350, 0, CHAR_ID_MARIO },
    { 300, 0, CHAR_ID_LUIGI },
    { 250, 0, CHAR_ID_DK },
    { 150, 0, CHAR_ID_DIDDY },
    { 100, 0, CHAR_ID_PEACH },
};

DefaultResultEntry lbl_800E8A68[5] = {
    { 5500, 0, CHAR_ID_MARIO },
    { 5000, 0, CHAR_ID_DK },
    { 4500, 0, CHAR_ID_YOSHI },
    { 4000, 0, CHAR_ID_BOWSER },
    { 3500, 0, CHAR_ID_WARIO },
};

/* .sdata. Like the tables above, these are globals that other files and the
 * RELs read. */
f32 lbl_803CB740[2] = { 0.4f, 1.0f }; // ball scale in Toy Field, by scene
/* requirementRow of each unlockable character: Monty Mole, Toadette, Petey
 * Piranha, Baby Luigi, Dixie Kong and Hammer Bro, in the order of
 * GameInitVariables.characterUnlocked. */
u8 unlockableCharacter_noDupeNoGapCharID[6] = { 18, 15, 27, 8, 28, 23 };
u32 lbl_803CB750 = 1; // random number state
