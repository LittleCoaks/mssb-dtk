#define SQRT2_LINKAGE static
#include "game/stadium/stadium_draw.h"
#define REP_HEADER_DATA_FN getRepHeaderData_stadiumDraw
#include "header_rep_data.h"
#include "game/stadium/stadium_framework.h"
#include "game/ball/collision_primitives.h"
#include "static/UnknownHomes_Static.h"
#include "Unknown/File_0x80052694.h"
#include "Unknown/File_0x80052734.h"
#include "Unknown/dvdsys.h"
#include "Unknown/File_0x80035ca4.h"
#include "Unknown/File_0x800acf14.h"
#include "C3/geoPalette/DisplayObject.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/OS/OSCache.h"
#include "C3/control.h"
#include "C3/geoPalette.h"
#include "game/animation/scene_effects.h"
#include "game/stadium/sta_c5.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "C3/geoPalette/geoPalette.h"
#include "Unknown/File_0x800bde8c.h"
#include "C3/skinning/SKNAsm.h"
#include "Unknown/File_0x800c0770.h"
#include "Unknown/File_0x8003a688.h"
#include "text/text.h"
#include "HugeAnimStruct.h"

struct {
    void* fanObject;
    u8 _04[20];
} lbl_3_bss_18;
extern u8 drawBufferIndex;
extern void* fn_80009028(void);
extern void fn_800BCDBC(void* block);
static const GXColor fogBlack = {0, 0, 0, 0};
extern void fn_80023F0C(void* source, void* destination, s32 sourceX, s32 sourceY,
                       s32 width, s32 height, s32 destinationX, s32 destinationY);
extern int checkObjectVisibility(int mode, void* box, MtxPtr matrix);
extern u8 lbl_3_common_bss_35154[];
extern void fn_8003A2C0(void);
extern void fn_8003AE5C(u8 mode);
extern u32 GXGetTexObjHeight(GXTexObj* texture);
typedef struct {
    u32 words[28];
} StadiumRenderEntry;
#define STADIUM_EXTRA_VIEW_COUNT 0
#define STADIUM_CONTROL_ENTRY_STRIDE 0x1C
#define STADIUM_RENDER_PAIR_STRIDE 0xE0
#define STADIUM_STYLE_RECORD_WORDS 24
#define STADIUM_STYLE_STADIUM_COUNT 7
typedef struct {
    u32 tag;
    void (*draw)(void*);
    StadiumCrowdAnim* slots[2];
} StadiumCrowdDrawTask;

typedef struct {
    /* 0x00 */ u8 _00[8];
    /* 0x08 */ Mtx transform;
    /* 0x38 */ Mtx view;
    /* 0x68 */ void* layout;
    /* 0x6C */ int viewIndex;
} StadiumDrawTask; // size: 0x70

typedef struct {
    f32 _00;
    f32 _04;
    f32 _08;
    u8 _0C;
    u8 _0D;
    u16 _0E;
} StadiumSunData;

// Draw state within g_UNK_StadiumDetails.
typedef struct {
    /* 0x000 */ u8 _000[8];
    /* 0x008 */ StadiumDrawTask _008[2];
    /* 0x0E8 */ StadiumDrawTask _0E8[2];
    /* 0x1C8 */ StadiumDrawTask _1C8[2];
    /* 0x2A8 */ StadiumDrawTask _2A8[2];
    /* 0x388 */ StadiumDrawTask _388[2][2];
    /* 0x548 */ StadiumDrawTask _548[2][2];
    /* 0x708 */ u8 _708[8];
    /* 0x710 */ f32 rotation;
    /* 0x714 */ u8 _714[0x738 - 0x714];
    /* 0x738 */ StadiumSunData lights[3];
    /* 0x768 */ f32 rotationSpeed;
} StadiumDrawState;

typedef struct {
    u32 tag;
    void (*draw)(void);
} StadiumDrawCallback;

typedef struct {
    u32 tag;
    void (*draw)(void*);
    s32 viewIndex;
} StadiumViewCallback;

#define STADIUM_DRAW_STATE ((StadiumDrawState*)&g_UNK_StadiumDetails)


GameFrameCounters FrameCountOfEntireGame = {0};
u32 lbl_3_data_23C[360] = {
    /* 0x000 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x010 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x020 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x030 */ 0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x040 */ 0x004001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x050 */ 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    /* 0x060 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x070 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x080 */ 0x43E10000, 0x42280000, 0x3FC00000, 0x3FC00000,
    /* 0x090 */ 0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x0A0 */ 0x0F8001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x0B0 */ 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08400000,
    /* 0x0C0 */ 0xFFDC9600, 0x00000000, 0x44000000, 0xFFDC9600,
    /* 0x0D0 */ 0x00000000, 0x44000000, 0xFFDC9600, 0x00000000,
    /* 0x0E0 */ 0x44000000, 0x42280000, 0x3FC00000, 0x3FC00000,
    /* 0x0F0 */ 0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x100 */ 0x0F8001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x110 */ 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08750000,
    /* 0x120 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x130 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x140 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x150 */ 0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x160 */ 0x0B4001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x170 */ 0x0B4001C0, 0x37F403C5, 0x00000000, 0x08600000,
    /* 0x180 */ 0x96AADC02, 0x42A00000, 0x43960000, 0x96AADC02,
    /* 0x190 */ 0x42A00000, 0x43960000, 0x96AADC02, 0x42A00000,
    /* 0x1A0 */ 0x43960000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x1B0 */ 0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x1C0 */ 0x0B4001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x1D0 */ 0x0B4001C0, 0x00000000, 0x00FFFF00, 0x08600000,
    /* 0x1E0 */ 0xAABED207, 0x00000000, 0x43BE0000, 0xAABED207,
    /* 0x1F0 */ 0x00000000, 0x43BE0000, 0xAABED207, 0x00000000,
    /* 0x200 */ 0x43BE0000, 0x42480000, 0x3F800000, 0x3F800000,
    /* 0x210 */ 0x0B8001C0, 0x42480000, 0x3F800000, 0x3F800000,
    /* 0x220 */ 0x008001C0, 0x42480000, 0x3F800000, 0x3F800000,
    /* 0x230 */ 0x0B8001C0, 0x392B92A6, 0x00000000, 0x08480000,
    /* 0x240 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x250 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x260 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x270 */ 0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x280 */ 0x004001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x290 */ 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    /* 0x2A0 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x2B0 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x2C0 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x2D0 */ 0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x2E0 */ 0x004001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x2F0 */ 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    /* 0x300 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x310 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x320 */ 0x43E10000, 0x42280000, 0x3FC00000, 0x3FC00000,
    /* 0x330 */ 0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x340 */ 0x0F8001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x350 */ 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08400000,
    /* 0x360 */ 0xFFDC9600, 0x00000000, 0x44000000, 0xFFDC9600,
    /* 0x370 */ 0x00000000, 0x44000000, 0xFFDC9600, 0x00000000,
    /* 0x380 */ 0x44000000, 0x42280000, 0x3FC00000, 0x3FC00000,
    /* 0x390 */ 0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x3A0 */ 0x0F8001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x3B0 */ 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08750000,
    /* 0x3C0 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x3D0 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x3E0 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x3F0 */ 0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x400 */ 0x0B4001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x410 */ 0x0B4001C0, 0x37F403C5, 0x00000000, 0x08600000,
    /* 0x420 */ 0x96AADC02, 0x42A00000, 0x43960000, 0x96AADC02,
    /* 0x430 */ 0x42A00000, 0x43960000, 0x96AADC02, 0x42A00000,
    /* 0x440 */ 0x43960000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x450 */ 0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x460 */ 0x0B4001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x470 */ 0x0B4001C0, 0x00000000, 0x00FFFF00, 0x08600000,
    /* 0x480 */ 0xAABED207, 0x00000000, 0x43BE0000, 0xAABED207,
    /* 0x490 */ 0x00000000, 0x43BE0000, 0xAABED207, 0x00000000,
    /* 0x4A0 */ 0x43BE0000, 0x42480000, 0x3F800000, 0x3F800000,
    /* 0x4B0 */ 0x0B8001C0, 0x42480000, 0x3F800000, 0x3F800000,
    /* 0x4C0 */ 0x008001C0, 0x42480000, 0x3F800000, 0x3F800000,
    /* 0x4D0 */ 0x0B8001C0, 0x392B92A6, 0x00000000, 0x08480000,
    /* 0x4E0 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x4F0 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x500 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x510 */ 0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x520 */ 0x004001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x530 */ 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    /* 0x540 */ 0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200,
    /* 0x550 */ 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000,
    /* 0x560 */ 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
    /* 0x570 */ 0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x580 */ 0x004001C0, 0x42A00000, 0x3F800000, 0x3F800000,
    /* 0x590 */ 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
};

static StadiumDrawCallback lbl_3_data_7DC[2] = {{2, fn_3_3818}, {2, fn_3_3818}};

u8 StadiumFiles_game[21][16] = {
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x16, 0x8A, 0x6C, 0x06, 0xCF, 0xD0, 0x00, 0x00, 0x0C, 0x69, 0xA8 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x13, 0x31, 0xE0, 0x06, 0xDC, 0x40, 0x00, 0x00, 0x0B, 0x67, 0xC4 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x11, 0x92, 0x4C, 0x06, 0xE7, 0xA8, 0x00, 0x00, 0x0A, 0x57, 0x64 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0F, 0xBA, 0xE0, 0x06, 0xF2, 0x00, 0x00, 0x00, 0x0B, 0xE0, 0x38 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0E, 0x5A, 0xC0, 0x06, 0xFD, 0xE8, 0x00, 0x00, 0x0B, 0x4F, 0xB8 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x13, 0x12, 0x00, 0x07, 0x09, 0x38, 0x00, 0x00, 0x0A, 0x31, 0x7C },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x11, 0xB6, 0x60, 0x07, 0x13, 0x70, 0x00, 0x00, 0x0D, 0x02, 0x94 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x11, 0xB6, 0x60, 0x07, 0x13, 0x70, 0x00, 0x00, 0x0D, 0x02, 0x94 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x11, 0xB6, 0x60, 0x07, 0x13, 0x70, 0x00, 0x00, 0x0D, 0x02, 0x94 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x14, 0x1C, 0x60, 0x07, 0x20, 0x78, 0x00, 0x00, 0x0C, 0xE9, 0x04 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x13, 0xCA, 0x40, 0x07, 0x2D, 0x68, 0x00, 0x00, 0x0C, 0xA5, 0x60 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x14, 0x1C, 0x60, 0x07, 0x20, 0x78, 0x00, 0x00, 0x0C, 0xE9, 0x04 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x16, 0xC1, 0x38, 0x07, 0x3A, 0x10, 0x00, 0x00, 0x0E, 0xD4, 0x1C },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x11, 0x57, 0xB8, 0x07, 0x48, 0xE8, 0x00, 0x00, 0x0C, 0xA8, 0x3C },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x16, 0xC1, 0x38, 0x07, 0x3A, 0x10, 0x00, 0x00, 0x0E, 0xD4, 0x1C },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0E, 0xB1, 0xC0, 0x07, 0x55, 0x98, 0x00, 0x00, 0x0A, 0x35, 0x10 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0E, 0xB1, 0xC0, 0x07, 0x55, 0x98, 0x00, 0x00, 0x0A, 0x35, 0x10 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0E, 0xB1, 0xC0, 0x07, 0x55, 0x98, 0x00, 0x00, 0x0A, 0x35, 0x10 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0x04, 0xE0, 0x07, 0x5F, 0xD0, 0x00, 0x00, 0x08, 0x73, 0x90 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0x04, 0xE0, 0x07, 0x5F, 0xD0, 0x00, 0x00, 0x08, 0x73, 0x90 },
    { 0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0x04, 0xE0, 0x07, 0x5F, 0xD0, 0x00, 0x00, 0x08, 0x73, 0x90 },
};

StadiumCrowdDrawTask lbl_3_data_93C[2] = {
    {2, updateStadiumCrowdTextures, {NULL, NULL}},
    {2, updateStadiumCrowdTextures, {NULL, NULL}},
};

u32 lbl_3_data_95C = 0xFFFFFF0A;

static StadiumDrawCallback lbl_3_data_960[5][2] = {
    {{2, fn_3_5BF0}, {2, fn_3_5BF0}},
    {{2, fn_3_5BF0}, {2, fn_3_5BF0}},
    {{2, fn_3_5BF0}, {2, fn_3_5BF0}},
    {{2, fn_3_5BF0}, {2, fn_3_5BF0}},
    {{2, fn_3_5BF0}, {0, fn_3_5BF0}},
};

static StadiumViewCallback lbl_3_data_9B0[4][2] = {
    {{2, fn_3_5BCC, 0}, {2, fn_3_5BCC, 0}},
    {{2, fn_3_5BCC, 1}, {2, fn_3_5BCC, 1}},
    {{2, fn_3_5BCC, 2}, {2, fn_3_5BCC, 2}},
    {{2, fn_3_5BCC, 3}, {2, fn_3_5BCC, 3}},
};

void (*lbl_3_data_A10[2])(Mtx view, int flag, u32 pass) = { 0, 0 };

#define STADIUM_ATLAS_SKIP_FLAG 0x4000
#define STADIUM_ATLAS_PAGED_FLAG 0x8000
#define STADIUM_ATLAS_COLUMNS 46
#define STADIUM_ATLAS_CELL_SIZE 22
#define STADIUM_ATLAS_HALF_CELL_SIZE 11
#define STADIUM_ATLAS_CELLS_PER_PAGE (STADIUM_ATLAS_COLUMNS * STADIUM_ATLAS_COLUMNS)
#define STADIUM_ATLAS_HALF_COLUMNS (STADIUM_ATLAS_COLUMNS * 2)

typedef struct {
    void* pixels;
    u8 _04[4];
    u16 height;
    u16 width;
    u8 _0C[0x20 - 0xC];
} StadiumTextureBuffer;

typedef struct {
    u8 id;
    u8 frame;
    u8 timer;
} StadiumTileAnimation;

void fn_3_64DC(void) {
    u8 stadium = g_d_GameSettings.StadiumID;
    u8 variant = g_d_GameSettings.miniGameStadiumIndicator;
    ARAMTransfer(StadiumFiles_game[stadium * 3 + variant], 0, 0, 0);
}

s16 rebaseStadiumPointerTable(void* base, void*** tableOut) {
    s16 count = *(u16*)base;
    void** table = (void**)((u8*)base + 4);
    void** cursor;
    int remaining;
    cursor = *tableOut = table;

    for (remaining = count; remaining >= 0; remaining--) {
        *cursor = (u8*)((u32)*cursor + (u32)base);
        cursor++;
    }

    return count;
}

void updateStadiumFileHeaders(void* file) {
    u8* bytes = (u8*)file;
    u8* actor = bytes + *(u32*)(bytes + 0);
    u8* geometry = bytes + *(u32*)(bytes + 0xC);
    u8* texture = bytes + *(u32*)(bytes + 0x14);
    u8* pointerBlock = bytes + *(u32*)(bytes + 8);
    s16 pointerCount;
    s32 index;

    pointerCount = rebaseStadiumPointerTable(pointerBlock,
        (void***)&g_UNK_StadiumDetails.pCollisionBoxes);
    g_UNK_StadiumDetails.numCollisionBoxes = pointerCount;
    AdjustActorPointers(actor);
    AdjustGEOPalettePointers((DODisplayDataPtr)geometry);
    convertTextureHeader(texture);
    UpdateTexturePalettePointers((UnkTexPalGeo*)geometry, texture);
    haveActLayoutPointToGeoHeader(actor, geometry);
    ProcessActorBonesForShadows((ActorLayoutFile*)actor);
    *(void**)(((u8*)&g_UNK_StadiumDetails) + 4) = texture;

    PSMTXIdentity((MtxPtr)(((u8*)&g_UNK_StadiumDetails) + 0xF0));
    *(u32*)(((u8*)&g_UNK_StadiumDetails) + 0xE8) = 2;
    *(void**)(((u8*)&g_UNK_StadiumDetails) + 0xEC) = (void*)CTRLBuildMatrixRelated;
    *(void**)(((u8*)&g_UNK_StadiumDetails) + 0x150) = actor;
    *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x158) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0xE8);
    *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x2A8) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0xE8);
    *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x318) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0xE8);
    for (index = 0; index < STADIUM_EXTRA_VIEW_COUNT; index++) {
        *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x548 + index * STADIUM_RENDER_PAIR_STRIDE) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0xE8);
        *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x5B8 + index * STADIUM_RENDER_PAIR_STRIDE) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0xE8);
    }

    actor = bytes + *(u32*)(bytes + 4);
    geometry = bytes + *(u32*)(bytes + 0x10);
    AdjustActorPointers(actor);
    AdjustGEOPalettePointers((DODisplayDataPtr)geometry);
    UpdateTexturePalettePointers((UnkTexPalGeo*)geometry, texture);
    haveActLayoutPointToGeoHeader(actor, geometry);
    *(u32*)(((u8*)&g_UNK_StadiumDetails) + 8) = 2;
    *(void**)(((u8*)&g_UNK_StadiumDetails) + 0xC) = (void*)CTRLBuildMatrixRelated;
    *(void**)(((u8*)&g_UNK_StadiumDetails) + 0x70) = actor;
    *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x78) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 8);
    *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x1C8) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 8);
    *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x238) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 8);
    for (index = 0; index < STADIUM_EXTRA_VIEW_COUNT; index++) {
        *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x388 + index * STADIUM_RENDER_PAIR_STRIDE) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 8);
        *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 0x3F8 + index * STADIUM_RENDER_PAIR_STRIDE) = *(StadiumRenderEntry*)(((u8*)&g_UNK_StadiumDetails) + 8);
    }

    {
        typedef struct StadiumStyleRecord {
            u32 words[STADIUM_STYLE_RECORD_WORDS];
        } StadiumStyleRecord;
        u32* selected = lbl_3_data_23C +
            (g_d_GameSettings.miniGameStadiumIndicator * STADIUM_STYLE_STADIUM_COUNT + g_d_GameSettings.StadiumID) * STADIUM_STYLE_RECORD_WORDS;
        *(StadiumStyleRecord*)(((u8*)&g_UNK_StadiumDetails) + 0x714) = *(StadiumStyleRecord*)selected;
    }
    *(void**)(((u8*)&g_UNK_StadiumDetails) + 0) = texture + 4;
    ((u8*)&g_UNK_StadiumDetails)[0x774] = 0;
    fn_8003AE5C(((u8*)&g_UNK_StadiumDetails)[0x771]);

    texture = bytes + *(u32*)(bytes + 0x28);
    convertTextureHeader(texture);
    *(void**)(lbl_3_common_bss_35154 + 0x3B4) = texture + 4;
    setSunLocation(g_d_GameSettings.StadiumID, g_d_GameSettings.miniGameStadiumIndicator);

    if (*(u32*)(bytes + 0x2C) != 0) {
        pointerBlock = bytes + *(u32*)(bytes + 0x2C);
        pointerCount = rebaseStadiumPointerTable(pointerBlock,
            (void***)&g_UNK_StadiumDetails.pCollisionBoxes_778);
        g_UNK_StadiumDetails.numCollisionBoxes_77C = pointerCount;
    } else {
        g_UNK_StadiumDetails.numCollisionBoxes_77C = 0;
    }
    if (*(u32*)(bytes + 0x30) != 0) {
        texture = bytes + *(u32*)(bytes + 0x30);
        convertTextureHeader(texture);
        GXTexObjRelated((TextureRecord*)texture);
    }
    maybeUpdateFunctionPointer(fn_3_35F0);
}

void fn_3_5E60(void) {
    u8* block = (u8*)hugeAnimStruct.stadiumFileHeader;
    unregisterObjectByID(5);
    fn_800BCDBC(block + *(u32*)(block + 0x10));
    fn_800BCDBC(block + *(u32*)(block + 0xC));
    fn_800ACFB0(hugeAnimStruct.stadiumFileHeader);
}

static inline StadiumTileAnimation* getCrowdFan(StadiumCrowdAnim* animation, s32 index) {
    return &((StadiumTileAnimation*)animation->fans)[index];
}

// .text:0x00005C68 size:0x1F8 mapped:0x80644CFC
void updateStadiumCrowdTextures(void* context) {
    StadiumCrowdDrawTask* pair = context;
    StadiumCrowdAnim* animation;
    s32 index;
    s32 pass;
    s32 changed;
    s32 frame;
    s32 dstX;
    s32 dstY;
    s32 srcX;
    s32 srcY;

    GXSetCullMode(GX_CULL_BACK);
    SetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, fogBlack);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    pass = ARRAY_COUNT(pair->slots);
    while (pass--) {
        animation = pair->slots[pass];
        if (animation == NULL) {
            continue;
        }
        changed = 0;
        for (index = 0; index < animation->fanCount; index++) {
            if (getCrowdFan(animation, index)->timer-- == 0) {
                getCrowdFan(animation, index)->frame = (getCrowdFan(animation, index)->frame + 1) % animation->framesPerLoop;
                dstY = (index / 8) * 64;
                dstX = (index % 8) * 32;
                frame = ((const u8*)animation->layout)[getCrowdFan(animation, index)->frame];
                if (pass != 0) {
                    srcX = ((const u8(*)[2][2])animation->sequence)[getCrowdFan(animation, index)->id][frame][0] * 32;
                    srcY = ((const u8(*)[2][2])animation->sequence)[getCrowdFan(animation, index)->id][frame][1] * 64;
                } else {
                    srcX = ((const u8(*)[4][2])animation->sequence)[getCrowdFan(animation, index)->id][frame][0] * 32;
                    srcY = ((const u8(*)[4][2])animation->sequence)[getCrowdFan(animation, index)->id][frame][1] * 64;
                }
                fn_80023F0C(animation->frames, animation->altFrames, srcX, srcY, 32, 64, dstX, dstY);
                getCrowdFan(animation, index)->timer = animation->phaseRange;
                changed++;
            }
        }
        if (changed) {
            StadiumTextureBuffer* destination = animation->altFrames;

            DCStoreRange(destination->pixels, destination->width * destination->height);
        }
    }
    if (lbl_3_bss_18.fanObject != 0) {
        ((void (*)(void))lbl_3_bss_18.fanObject)();
    }
    GXSetZCompLoc(FALSE);
}

// .text:0x00005BF0 size:0x78 mapped:0x80644C84
void fn_3_5BF0(void) {
    u8* stadium = (u8*)&g_UNK_StadiumDetails;
    GXColor color;
    if (lbl_3_bss_18.fanObject != 0) {
        ((void (*)(void))lbl_3_bss_18.fanObject)();
    }
    color = *(GXColor*)(stadium + 0x714);
    SetFog((GXFogType)stadium[0x717], *(f32*)(stadium + 0x718), *(f32*)(stadium + 0x71C),
           1.0f, 512.0f, color);
}

// .text:0x00005BCC size:0x24 mapped:0x80644C60
void fn_3_5BCC(void* context) {
    StadiumViewCallback* callback = context;

    setScissorAndProjection(callback->viewIndex);
}

// .text:0x00005BAC size:0x20 mapped:0x80644C40
void drawStadium(void) {
    drawStadiumObjects();
}

// .text:0x0000567C size:0x530 mapped:0x80644710
void drawStadiumObjects(void) {
    int i;
    StadiumSunData* light;
    StadiumDrawTask* task;

    switch (g_GameLogic.sceneID) {
    case SCENE_ID_AT_BAT:
    case SCENE_ID_LIVE_BALL:
        light = &STADIUM_DRAW_STATE->lights[g_GameLogic.sceneID - 1];
        break;
    default:
        light = &STADIUM_DRAW_STATE->lights[2];
        break;
    }
    if (hugeAnimStruct._307E == 0) {
        return;
    }
    lbl_3_common_bss_35154[0x3E0] = g_GameLogic.sceneID != SCENE_ID_AT_BAT;
    if (lbl_3_common_bss_35154[0x3E0]) {
        sunRelated(fn_80052768_getCamera(0)->view);
    }
    fn_3_B8C08(fn_80052768_getCamera(0)->view);
    STADIUM_DRAW_STATE->rotation += STADIUM_DRAW_STATE->rotationSpeed;
    if (STADIUM_DRAW_STATE->rotation >= 6.2831855f) {
        STADIUM_DRAW_STATE->rotation -= 6.2831855f;
    }

    if (returnScissorMode() >= 2) {
        task = &STADIUM_DRAW_STATE->_2A8[drawBufferIndex];
        task->viewIndex = 1;
        PSMTXCopy(returnFloatFromModeIndex(1)->view, task->view);
        addDrawCallback(0, task);
        addDrawCallback(0, &lbl_3_data_960[1][drawBufferIndex]);
        task = &STADIUM_DRAW_STATE->_1C8[drawBufferIndex];
        task->viewIndex = 1;
        PSMTXRotRad(task->transform, 'Y', STADIUM_DRAW_STATE->rotation);
        PSMTXCopy(returnFloatFromModeIndex(1)->view, task->view);
        if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_BOBOMB_DERBY) {
            addDrawCallback(0, task);
        }
        addDrawCallback(0, &lbl_3_data_9B0[1][drawBufferIndex]);
    }
    if (returnScissorMode() > 2) {
        for (i = 0; i < STADIUM_EXTRA_VIEW_COUNT; i++) {
            task = &STADIUM_DRAW_STATE->_548[i][drawBufferIndex];
            task->viewIndex = i + 2;
            PSMTXCopy(returnFloatFromModeIndex(i + 2)->view, task->view);
            addDrawCallback(0, task);
            addDrawCallback(0, &lbl_3_data_960[i + 2][drawBufferIndex]);
            task = &STADIUM_DRAW_STATE->_388[i][drawBufferIndex];
            task->viewIndex = i + 2;
            PSMTXRotRad(task->transform, 'Y', STADIUM_DRAW_STATE->rotation);
            PSMTXCopy(returnFloatFromModeIndex(i + 2)->view, task->view);
            if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_BOBOMB_DERBY) {
                addDrawCallback(0, task);
            }
            addDrawCallback(0, &lbl_3_data_9B0[i + 2][drawBufferIndex]);
        }
    }
    task = &STADIUM_DRAW_STATE->_0E8[drawBufferIndex];
    task->viewIndex = 0;
    PSMTXCopy(returnFloatFromModeIndex(0)->view, task->view);
    addDrawCallback(0, task);
    addDrawCallback(0, &lbl_3_data_960[0][drawBufferIndex]);
    addDrawCallback(0, &lbl_3_data_7DC[drawBufferIndex]);
    task = &STADIUM_DRAW_STATE->_008[drawBufferIndex];
    task->viewIndex = 0;
    PSMTXRotRad(task->transform, 'Y', STADIUM_DRAW_STATE->rotation);
    PSMTXCopy(returnFloatFromModeIndex(0)->view, task->view);
    addDrawCallback(0, task);
    addDrawCallback(0, &lbl_3_data_9B0[0][drawBufferIndex]);

    switch (g_d_GameSettings.StadiumID) {
    case STADIUM_ID_PEACH_GARDEN:
    case STADIUM_ID_MARIO_STADIUM:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
            lbl_3_data_93C[drawBufferIndex].slots[0] = stadiumObjectCollision.crowd;
            lbl_3_data_93C[drawBufferIndex].slots[1] = stadiumObjectCollision.crowdAlt;
            break;
        }
    default:
        lbl_3_data_93C[drawBufferIndex].slots[0] = NULL;
        lbl_3_data_93C[drawBufferIndex].slots[1] = NULL;
        break;
    }
    addDrawCallback(0, &lbl_3_data_93C[drawBufferIndex]);
    if (lbl_3_common_bss_35154[0x3E0] != 0) {
        drawSun();
    }
    lbl_803C5090[0x1D] = light->_0C;
    *(f32*)(lbl_803C5090 + 0) = light->_00;
    *(f32*)(lbl_803C5090 + 4) = 1.0f / fn_80052768_getCamera(0)->zoom;
    lbl_803C5090[0x17] = light->_0D;
    *(f32*)(lbl_803C5090 + 8) = light->_04;
    *(f32*)(lbl_803C5090 + 0xC) = light->_08;
    *(u16*)(lbl_803C5090 + 0x14) = light->_0E;
    lbl_803C5090[0x18] = 0;
    lbl_803C5090[0x1A] = 0xFF;
    lbl_803C5090[0x1B] = 0xFF;
    lbl_803C5090[0x1C] = 0xFF;
    fn_8003A2C0();
}

// .text:0x00005518 size:0x164 mapped:0x806445AC
void updateStadiumScoreboardTexture(void) {
    s16 offsets[7] = {0x49, 0x95, 0x1DB, 0x121, 0x1B2, 0xFB, 0};
    StadiumTextureBuffer* textures = g_UNK_StadiumDetails._00;
    StadiumTextureBuffer* scoreTexture = &textures[offsets[g_d_GameSettings.StadiumID]];
    void* texture;

    fn_3_4984();
    GXSetTexCopySrc(0, 0, 512, 480);
    GXSetTexCopyDst(512, 480, GX_CTF_R4, GX_FALSE);
    inningScoreDisplayRelated(g_d_GameSettings.StadiumID);
    texture = scoreTexture->pixels;
    GXDrawDone();
    GXCopyTex(texture, TRUE);
    GXPixModeSync();
}

// .text:0x000053E0 size:0x138 mapped:0x80644474
void fn_3_53E0(const u16* encoded, s16* column, s16* row, s16* width, s16* height, s16* page) {
    int value = *encoded;
    if (value & STADIUM_ATLAS_SKIP_FLAG) {
        return;
    }
    if (value & STADIUM_ATLAS_PAGED_FLAG) {
        u16 remainder;
        value &= 0x7FFF;
        *page = value / STADIUM_ATLAS_CELLS_PER_PAGE;
        remainder = value % STADIUM_ATLAS_CELLS_PER_PAGE;
        *column = remainder % STADIUM_ATLAS_COLUMNS;
        *row = (remainder / STADIUM_ATLAS_COLUMNS) * STADIUM_ATLAS_CELL_SIZE;
        *column *= STADIUM_ATLAS_CELL_SIZE;
        *width = STADIUM_ATLAS_CELL_SIZE;
        *height = STADIUM_ATLAS_CELL_SIZE;
    } else {
        *column = value % STADIUM_ATLAS_HALF_COLUMNS;
        *row = (value / STADIUM_ATLAS_HALF_COLUMNS) * STADIUM_ATLAS_CELL_SIZE;
        *column = (((*column / 2) * 2) + (*column % 2)) * STADIUM_ATLAS_HALF_CELL_SIZE;
        *width = STADIUM_ATLAS_HALF_CELL_SIZE;
        *height = STADIUM_ATLAS_CELL_SIZE;
        *page = 0;
    }
}

// .text:0x00004F90 size:0x450 mapped:0x80644024
void drawStadiumScoreDigits(GXTexObj* texture, s16 x, s16 y, s16 value, u8 digitSlots,
                  GXColor foreground, GXColor background, u8 outline) {
    u16** glyphs = screenTextArray.textBanks[0]->strings;
    s16 count;
    s16 digit;
    s16 remaining;
    s16 width;
    s16 column;
    s16 row;
    s16 cellWidth;
    s16 cellHeight;
    s16 page;
    s32 i;

    if (value > 99) {
        value = 99;
    }
    if (value >= 10) {
        count = 2;
    } else {
        count = 1;
    }
    if (outline) {
        if (value != 0) {
            count++;
        } else {
            count = 1;
        }
    }
    if (count > digitSlots) {
        width = digitSlots * 16 / count;
    } else {
        width = 16;
    }
    x = x + digitSlots * 16 - width;
    remaining = value;
    if (outline) {
        GXClearVtxDesc();
        GXSetTevColor(GX_TEVREG0, foreground);
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetNumTexGens(0);
        GXSetNumChans(1);
        GXSetNumTevStages(1);
        GXSetLineWidth(18, GX_TO_ZERO);
        GXBegin(GX_LINES, GX_VTXFMT0, 4);
        GXPosition3f32(x, y, -0.5f);
        GXPosition3f32(x + width, y + 18, -0.5f);
        GXPosition3f32(x + width, y, -0.5f);
        GXPosition3f32(x, y + 18, -0.5f);
        GXEnd();
        GXSetLineWidth(6, GX_TO_ZERO);
        x -= width;
        count--;
    }
    for (i = 0; i < count; i++) {
        digit = remaining % 10;
        fn_3_53E0(glyphs[digit], &column, &row, &cellWidth, &cellHeight, &page);
        fn_3_42CC(texture, x, y, x + width, y + 18, column, row, cellWidth, cellHeight, foreground, background, 0);
        x -= width;
        remaining /= 10;
    }
}

// .text:0x00004A38 size:0x558 mapped:0x80643ACC
void inningScoreDisplayRelated(u8 stadium) {
    GXTexObj texture;
    GXColor colors[7][2] = {
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
        {{0x66, 0x66, 0x66, 0xFF}, {0, 0, 0, 0xFF}},
    };
    s16 deadA[7] = {72, 148, 506, 288, 433, 252, 72};
    s16 deadB[7] = {0};
    s16 deadC[7][2] = {{16, 18}, {16, 18}, {16, 18}, {16, 18}, {16, 18}, {16, 18}, {16, 18}};
    s16 deadD[4] = {32, 16, 0, 0};
    s16 deadE[7][2] = {{6, 192}, {0, 138}};
    s16 deadF[7][2] = {{6, 214}, {0, 159}};
    s16 deadG[7][2] = {0};
    s16 firstInning[7] = {10, 9};
    s16 topInnings[7][2] = {{28, 192}, {18, 138}};
    s16 bottomInnings[7][2] = {{28, 214}, {18, 159}};
    s16 topTotal[7][2] = {{250, 192}, {180, 138}};
    s16 bottomTotal[7][2] = {{250, 214}, {180, 159}};
    u8 digitSlots[7] = {1, 1};
    s16 inningStep[7][2] = {{22, 18}, {18, 18}};
    s16 deadH[7][2] = {0};
    s16 deadI[7][2] = {0};
    s16 deadJ[7][2] = {{22, 18}, {18, 18}};
    s16 deadK[7][2] = {{0, 272}, {198, 138}};
    s16 deadL[7][2] = {{0, 298}, {198, 159}};
    u8 deadM[7] = {1, 1};
    s16 deadN[7][2] = {{24, 272}, {216, 138}};
    s16 deadO[7][2] = {{24, 298}, {216, 159}};
    s16 deadP[7][2] = {{0, 336}, {0, 362}, {0, 388}, {261, 117}, {261, 139}, {261, 161}};
    s16 deadQ[7][2] = {0};
    s16 deadR[7][2] = {0};
    s16 deadS[7][2] = {{16, 18}, {16, 16}};
    s16 deadT[7][2] = {{26, 18}, {21, 18}};
    s32 firstVisibleInning;
    s32 inning;
    s32 lastInning;
    s32 offset;
    u8 outline;

    GXInitTexObjLOD(&texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    firstVisibleInning = 1;
    if (g_Scores.Inning >= firstInning[stadium] + 1) {
        firstVisibleInning = firstInning[stadium] + 1;
    }
    lastInning = g_Scores.Inning;
    offset = 0;
    for (inning = firstVisibleInning; inning <= lastInning; inning++) {
        if (inning == g_Scores.Inning && g_Scores.scores[0].byInning[inning - 1] == 0 &&
            g_Scores.halfInning == 0 && g_GameLogic.EventTriggers_EndOfGame == 0) {
            break;
        }
        drawStadiumScoreDigits(&texture, topInnings[stadium][0] + offset,
                     topInnings[stadium][1], g_Scores.scores[0].byInning[inning - 1], 1,
                     colors[stadium][0], colors[stadium][1], 0);
        offset += inningStep[stadium][0];
    }
    drawStadiumScoreDigits(&texture, topTotal[stadium][0], topTotal[stadium][1],
                 g_Scores.scores[0].total, digitSlots[stadium],
                 colors[stadium][0], colors[stadium][1], 0);

    if (g_GameLogic.EventTriggers_EndOfGame == 0) {
        lastInning = g_Scores.Inning + g_Scores.halfInning;
    } else {
        lastInning = g_Scores.inningLimit + 1;
    }
    offset = 0;
    for (; firstVisibleInning < lastInning; firstVisibleInning++) {
        if (firstVisibleInning >= g_Scores.inningLimit && g_Scores.scores[1].total > g_Scores.scores[0].total) {
            outline = TRUE;
        } else {
            outline = FALSE;
        }
        if (firstVisibleInning == g_Scores.Inning && g_Scores.scores[1].byInning[firstVisibleInning - 1] == 0 &&
            outline == 0 && g_GameLogic.EventTriggers_EndOfGame == 0) {
            break;
        }
        drawStadiumScoreDigits(&texture, bottomInnings[stadium][0] + offset,
                     bottomInnings[stadium][1], g_Scores.scores[1].byInning[firstVisibleInning - 1], 1,
                     colors[stadium][0], colors[stadium][1], outline);
        offset += inningStep[stadium][0];
    }
    drawStadiumScoreDigits(&texture, bottomTotal[stadium][0], bottomTotal[stadium][1],
                 g_Scores.scores[1].total, digitSlots[stadium],
                 colors[stadium][0], colors[stadium][1], 0);
}

// .text:0x00004984 size:0xB4 mapped:0x80643A18
void fn_3_4984(void) {
    Mtx identity;
    Mtx44 projection;
    GXSetZMode(TRUE, GX_ALWAYS, TRUE);
    GXSetScissor(0, 0, 640, 448);
    C_MTXOrtho(projection, 0.0f, 480.0f,
               0.0f, 640.0f,
               0.5f, 1.5f);
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
    GXSetCullMode(GX_CULL_NONE);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 0);
    GXSetCurrentMtx(0);
}

// .text:0x000042CC size:0x6B8 mapped:0x80643360
void fn_3_42CC(GXTexObj* texture, s16 left, s16 top, s16 right, s16 bottom,
                  s16 textureX, s16 textureY, s16 textureWidth, s16 textureHeight,
                  GXColor foreground, GXColor background, u8 alternate) {
    volatile f32* fifo = (volatile f32*)GXFIFO_ADDR;
    f32 x0 = left;
    f32 y0 = top;
    f32 x1 = right;
    f32 y1 = bottom;
    // The SDK returns these as u16; the repo's GX prototypes declare u32.
    u32 texWidth = GXGetTexObjWidth(texture);
    u32 texHeight = GXGetTexObjHeight(texture);
    f32 u0 = (f32)textureX / (u16)texWidth;
    f32 v0 = (f32)textureY / (u16)texHeight;
    f32 u1 = (f32)(textureX + textureWidth) / (u16)texWidth;
    f32 v1 = (f32)(textureY + textureHeight) / (u16)texHeight;

    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTevColor(GX_TEVREG0, foreground);
    GXSetTevColor(GX_TEVREG1, background);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    if (!(alternate & 1)) {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0, GX_CC_C1);
    } else {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ONE, GX_CC_C0, GX_CC_C1);
    }
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        f32 outerTop = y0 - 1.0f;
        f32 outerLeft = x0 - 1.0f;
        f32 outerRight = x1 + 1.0f;
        f32 outerBottom = y1 + 1.0f;

        *fifo = outerLeft; *fifo = outerTop; *fifo = -0.5f;
        *fifo = outerRight; *fifo = outerTop; *fifo = -0.5f;
        *fifo = outerRight; *fifo = outerBottom; *fifo = -0.5f;
        *fifo = outerLeft; *fifo = outerBottom; *fifo = -0.5f;
    }

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(2);
    if (!(alternate & 1)) {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_C1);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    } else {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ONE);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_C1);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    }
    GXLoadTexObj(texture, GX_TEXMAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    *fifo = x0; *fifo = y0; *fifo = -0.5f; *fifo = u0; *fifo = v0;
    *fifo = x1; *fifo = y0; *fifo = -0.5f; *fifo = u1; *fifo = v0;
    *fifo = x1; *fifo = y1; *fifo = -0.5f; *fifo = u1; *fifo = v1;
    *fifo = x0; *fifo = y1; *fifo = -0.5f; *fifo = u0; *fifo = v1;
}

// .text:0x00003EE8 size:0x3E4 mapped:0x80642F7C
void drawStadiumTextureRect(void* textureRecord, s16 left, s16 top, s16 right, s16 bottom,
                  s16 textureX, s16 textureY, s16 textureWidth, s16 textureHeight) {
    StadiumTextureBuffer* record = textureRecord;
    GXTexObj texture;
    u16 height = record->height;
    u16 width = record->width;
    f32 x0 = left;
    f32 y0 = top;
    f32 x1 = right;
    f32 y1 = bottom;
    f32 s0 = (f32)textureX / width;
    f32 t0 = (f32)textureY / height;
    f32 s1 = (f32)(textureX + textureWidth) / width;
    f32 t1 = (f32)(textureY + textureHeight) / height;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };

    GXInitTexObj(&texture, record->pixels, width, height, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texture, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, -0.5f);
    GXTexCoord2f32(s0, t0);
    GXPosition3f32(x1, y0, -0.5f);
    GXTexCoord2f32(s1, t0);
    GXPosition3f32(x1, y1, -0.5f);
    GXTexCoord2f32(s1, t1);
    GXPosition3f32(x0, y1, -0.5f);
    GXTexCoord2f32(s0, t1);
    GXEnd();
}

// .text:0x00003BE8 size:0x300 mapped:0x80642C7C
void drawStadiumTextureRectFixed(void* textureRecord, s16 left, s16 top, s16 right, s16 bottom,
                  s16 textureX, s16 textureY, s16 textureWidth, s16 textureHeight) {
    StadiumTextureBuffer* record = textureRecord;
    GXTexObj texture;
    f32 x0 = left;
    f32 y0 = top;
    f32 x1 = right;
    f32 y1 = bottom;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };

    GXInitTexObj(&texture, record->pixels, record->width, record->height, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 9);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, -0.5f);
    GXTexCoord2s16(textureX, textureY);
    GXPosition3f32(x1, y0, -0.5f);
    GXTexCoord2s16(textureX + textureWidth, textureY);
    GXPosition3f32(x1, y1, -0.5f);
    GXTexCoord2s16(textureX + textureWidth, textureY + textureHeight);
    GXPosition3f32(x0, y1, -0.5f);
    GXTexCoord2s16(textureX, textureY + textureHeight);
    GXEnd();
}

// .text:0x00003904 size:0x2E4 mapped:0x80642998
void drawStadiumAtlasText(s16 x, s16 y, int textIndex, const GXColor* foreground,
                  const GXColor* background, u8 alternate) {
    GXTexObj texture;
    s16 column;
    s16 row;
    s16 cellWidth;
    s16 cellHeight;
    f32 drawWidth;
    f32 drawHeight;
    u16 code;
    u16* text;
    s16 initialX;

    text = screenTextArray.textBanks[0]->strings[textIndex];
    initialX = x;
    while (TRUE) {
        code = *text++;
        if (code & STADIUM_ATLAS_SKIP_FLAG) {
            switch (code & 0x3FFF) {
            case 0:
                return;
            case 2:
                x += STADIUM_ATLAS_HALF_CELL_SIZE;
                break;
            case 3:
                x += STADIUM_ATLAS_CELL_SIZE;
                break;
            case 1:
                x = initialX;
                y += STADIUM_ATLAS_CELL_SIZE;
                break;
            }
            continue;
        }
        if (code & STADIUM_ATLAS_PAGED_FLAG) {
            code &= 0x7FFF;
            code %= STADIUM_ATLAS_CELLS_PER_PAGE;
            column = code % STADIUM_ATLAS_COLUMNS;
            row = (code / STADIUM_ATLAS_COLUMNS) * STADIUM_ATLAS_CELL_SIZE;
            column = column * STADIUM_ATLAS_CELL_SIZE;
            cellWidth = STADIUM_ATLAS_CELL_SIZE;
            cellHeight = STADIUM_ATLAS_CELL_SIZE;
            drawWidth = 16.0f;
            drawHeight = 18.0f;
        } else {
            column = code % STADIUM_ATLAS_HALF_COLUMNS;
            row = (code / STADIUM_ATLAS_HALF_COLUMNS) * STADIUM_ATLAS_CELL_SIZE;
            column = (column % 2 + column / 2 * 2) * STADIUM_ATLAS_HALF_CELL_SIZE;
            cellWidth = STADIUM_ATLAS_HALF_CELL_SIZE;
            cellHeight = STADIUM_ATLAS_CELL_SIZE;
            drawWidth = 8.0f;
            drawHeight = 18.0f;
        }
        GXInitTexObjLOD(&texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        fn_3_42CC(&texture, x, y, x + drawWidth, y + drawHeight, column, row, cellWidth, cellHeight, *foreground, *background, alternate & 1);
        x += drawWidth;
    }
}

void fn_3_38E8(void (*func)(Mtx view, int flag, u32 pass)) {
    lbl_3_data_A10[drawBufferIndex] = func;
}

void fn_3_3818(void) {
    int slot = !drawBufferIndex;
    if (lbl_3_data_A10[slot] != 0) {
        int mode = ((int (*)(void))returnScissorMode)() - 1;
        do {
            camera_803c639c_s* camera;
            setScissorAndProjection(mode);
            camera = returnFloatFromModeIndex(mode);
            lbl_3_data_A10[!drawBufferIndex](camera->view, 0, 0);
        } while (mode-- != 0);
        lbl_3_data_A10[!drawBufferIndex] = 0;
    }
}

void CTRLBuildMatrixRelated(void* object) {
    u8* base = (u8*)object;
    u8* entry;
    MtxPtr modelMatrix = (MtxPtr)(base + 8);
    MtxPtr viewMatrix = (MtxPtr)(base + 0x38);
    int index;
    u8* list = *(u8**)(base + 0x68);
    u8* child;
    u8* table = *(u8**)(list + 0x10);

    entry = list;
    for (index = 0; index < *(u16*)(list + 6); entry += STADIUM_CONTROL_ENTRY_STRIDE, index++) {
        u16 objectIndex = *(u16*)(entry + 0x34);
        if (objectIndex == U16_MAX) {
            continue;
        }
        child = *(u8**)(*(u8**)(table + 0x10) + objectIndex * 8);
        CTRLBuildMatrix((Control*)*(void**)(entry + 0x20), (MtxPtr)(child + 0x18));
        PSMTXConcat(modelMatrix, (MtxPtr)(child + 0x18), (MtxPtr)(child + 0x18));
        {
            Mtx temporary;
            f32 corners[8][3];
            PSMTXConcat(viewMatrix, (MtxPtr)(child + 0x18), temporary);
            corners[0][0] = *(f32*)(child + 0x58); corners[0][1] = *(f32*)(child + 0x60); corners[0][2] = *(f32*)(child + 0x64);
            corners[1][0] = *(f32*)(child + 0x54); corners[1][1] = *(f32*)(child + 0x60); corners[1][2] = *(f32*)(child + 0x64);
            corners[2][0] = *(f32*)(child + 0x54); corners[2][1] = *(f32*)(child + 0x60); corners[2][2] = *(f32*)(child + 0x68);
            corners[3][0] = *(f32*)(child + 0x58); corners[3][1] = *(f32*)(child + 0x60); corners[3][2] = *(f32*)(child + 0x68);
            corners[4][0] = *(f32*)(child + 0x58); corners[4][1] = *(f32*)(child + 0x5C); corners[4][2] = *(f32*)(child + 0x64);
            corners[5][0] = *(f32*)(child + 0x54); corners[5][1] = *(f32*)(child + 0x5C); corners[5][2] = *(f32*)(child + 0x64);
            corners[6][0] = *(f32*)(child + 0x54); corners[6][1] = *(f32*)(child + 0x5C); corners[6][2] = *(f32*)(child + 0x68);
            corners[7][0] = *(f32*)(child + 0x58); corners[7][1] = *(f32*)(child + 0x5C); corners[7][2] = *(f32*)(child + 0x68);
            if (!checkObjectVisibility(*(int*)(base + 0x6C), corners, temporary)) {
                continue;
            }
        }
        if (*(u16*)(entry + 0x3A) & 1) {
            GXSetZMode(TRUE, GX_ALWAYS, TRUE);
        } else {
            GXSetZMode(TRUE, GX_LEQUAL, TRUE);
        }
        switch (*(u16*)(entry + 0x3A) & 6) {
        case 2:
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
            break;
        case 4:
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCCOL, GX_BL_ZERO, GX_LO_CLEAR);
            break;
        default:
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
        }
        DOVARender((struct DODisplayObj*)child, viewMatrix, 0, 0);
    }
}

void fn_3_35F0(void) {
    if (fn_80009028() == 0) {
        GXColor clearColor = *(GXColor*)((u8*)&g_UNK_StadiumDetails + 0x76C);
        GXSetCopyClear(clearColor, 0xFFFFFF);
    }
}

void fn_3_35E4(int fanObject) {
    lbl_3_bss_18.fanObject = (void*)fanObject;
}

void* setFanObjPtr(void) {
    return lbl_3_bss_18.fanObject;
}
