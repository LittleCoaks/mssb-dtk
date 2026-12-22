#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_OBJECTS_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_OBJECTS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ u8 _pad0[0x78 - 0x48];
    /* 0x78 */ s32 index;
    /* 0x7C */ int unk7C;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ f32 unk84;
    /* 0x88 */ f32 unk88;
    /* 0x8C */ f32 unk8C;
    /* 0x90 */ s16 state;
    /* 0x92 */ s16 unk92;
    /* 0x94 */ s16 unk94;
    /* 0x96 */ u8 _pad1[0x9C - 0x96];
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ u8 _pad2[2];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 _pad3[4];
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ u8 unkA8;
    /* 0xA9 */ u8 unkA9;
    /* 0xAA */ u8 unkAA;
    /* 0xAB */ u8 unkAB;
    /* 0xAC */ u8 unkAC;
    /* 0xAD */ u8 unkAD;
    /* 0xAE */ s8 unkAE;
    /* 0xAF */ u8 _pad4[0xB2 - 0xAF];
    /* 0xB2 */ u8 unkB2;
    /* 0xB3 */ u8 unkB3;
    /* 0xB4 */ u8 unkB4;
    /* 0xB5 */ u8 unkB5;
    /* 0xB6 */ u8 _pad5[0xBC - 0xB6];
} UnkObjBC; // size 0xBC

typedef struct {
    /* 0x0000 */ u8 _pad0[0x1610];
    /* 0x1610 */ Vec unk1610;
    /* 0x161C */ u8 _pad1[0x16E8 - 0x161C];
    /* 0x16E8 */ Vec unk16E8;
    /* 0x16F4 */ u8 _pad2[0x21E0 - 0x16F4];
    /* 0x21E0 */ UnkObjBC objs[29];
    /* 0x372C */ u8 _pad3[0x43BE - 0x372C];
    /* 0x43BE */ s16 unk43BE;
} Unk1A8248;   // only the objs[]/unk1610/unk16E8/unk43BE regions are known; element count unverified

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ int unk4;
    /* 0x08 */ u8 _pad0[0x0E - 0x08];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 _pad1[0x54 - 0x10];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 unk59;
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 unk5B;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ u8 _pad2[0x90 - 0x64];
} UnkElem90; // size 0x90

typedef struct {
    /* 0x00 */ u8 _pad0[0x34];
    /* 0x34 */ UnkElem90 elems[16];
} Unk340140Inner;

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ u8 unk4[0x0C];
    /* 0x10 */ u8 _pad0[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 _pad1[0x26 - 0x18];
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 _pad2;
} UnkRec28; // size 0x28

typedef struct {
    /* 0x0000 */ u8 _pad0[0x68];
    /* 0x0068 */ Unk340140Inner *unk68;
    /* 0x006C */ u8 _pad1[0x2D94 - 0x6C];
    /* 0x2D94 */ UnkRec28 *unk2D94;
    /* 0x2D98 */ u8 _pad2[0x3078 - 0x2D98];
    /* 0x3078 */ u16 unk3078;
} Unk340140;

typedef struct {
    /* 0x00 */ u8 _pad0[0x0C];
    /* 0x0C */ int unkC[10];
    /* 0x34 */ int unk34;
    /* 0x38 */ int unk38;
    /* 0x3C */ int unk3C;
    /* 0x40 */ int unk40;
    /* 0x44 */ int unk44;
    /* 0x48 */ int unk48;
    /* 0x4C */ int unk4C;
} Unk3401BC;

void mapObject_drawFadeOutAndWait(int idx);
void mapObject_drawFadeIn(int idx);
void mapObject_drawFadeOut(int idx);
void mapObject_drawFadeInFixed(int idx);
void mapObject_drawBlended(void);
void mapObject_drawOpaque(void);
void mapObject_setDrawFn(s32 idx, s32 entryIdx);
int fn_2_8F720(int idx);
void fn_2_8F73C(int idx, u8 val);
void mapObject_setAnimStop(int idx, u8 val);
void mapObject_getAnimTime(int idx);
void mapObject_setCoinsAnim(int idx, s16 arg1);
void mapObject_setWarpBAnim(int idx, s16 arg1);
void mapObject_setWarpAAnim(int idx, s16 arg1);
void mapObject_setObject27Anim(int idx, s16 arg1);
void mapObject_setObject24Anim(int idx, s16 arg1);
void mapObject_setObject22Anim(int idx, s16 arg1);
void mapObject_setMarkerAnim(int idx, s16 arg1);
void mapObject_setAreaAnim(int idx, s16 arg1);
void mapObject_setBarrierAnim(int idx, s16 arg1);
void mapObject_setGroundAnim(int idx);
void mapObjects_updateModels(void);
void mapObject_applySpeed(int idx);
void mapObject_debugMoveWithStick(int idx);
void mapObject_debugUpdate(void);
void mapObject_placeAt(int idx, void *src, f32 f);
void mapObject_placeCup(int idx);
void mapObject_placeOnMap(int idx);
void mapObjects_reset(void);
void mapObjects_init(void);
void mapObject_playAnimAndFadeOut_done(UnkObjBC *obj);
void mapObject_playAnimAndFadeOut_end(UnkObjBC *obj);
void mapObject_playAnimAndFadeOut_fade(UnkObjBC *obj);
void mapObject_playAnimAndFadeOut_start(UnkObjBC *obj);
void mapObject_playAnimAndFadeOut(UnkObjBC *obj);
void mapObject_fadeOut_done(UnkObjBC *obj);
void mapObject_fadeOut_hide(UnkObjBC *obj);
void mapObject_fadeOut_start(UnkObjBC *obj);
void mapObject_fadeOut(UnkObjBC *obj);
void mapObject_fadeIn_idle2(UnkObjBC *obj);
void mapObject_fadeIn_idle(UnkObjBC *obj);
void mapObject_fadeIn_start(UnkObjBC *obj);
void mapObject_fadeIn(UnkObjBC *obj);
void mapObject_markerAppear_waitAnim(UnkObjBC *obj);
void mapObject_markerAppear_wait(UnkObjBC *obj);
void mapObject_markerAppear_start(UnkObjBC *obj);
void mapObject_markerAppear(UnkObjBC *obj);
void mapObject_barrierBreak_done(UnkObjBC *obj);
void mapObject_barrierBreak_end(UnkObjBC *obj);
void mapObject_barrierBreak_fade(UnkObjBC *obj);
void mapObject_barrierBreak_start(UnkObjBC *obj);
void mapObject_barrierBreak(UnkObjBC *obj);
void mapObject_updateHop(UnkObjBC *obj, f32 limit);
void mapObject_giveCoins_end(UnkObjBC *obj);
void mapObject_giveCoins_hop(UnkObjBC *obj);
void mapObject_giveCoins_start(UnkObjBC *obj);
void mapObject_giveCoins(UnkObjBC *obj);
void mapObject_warpUse_waitAnim(UnkObjBC *obj);
void mapObject_warpUse_wait(UnkObjBC *obj);
void mapObject_warpUse_start(UnkObjBC *obj);
void mapObject_warpUse(UnkObjBC *obj);
void mapObject_warpAppear_waitAnim(UnkObjBC *obj);
void mapObject_warpAppear_wait(UnkObjBC *obj);
void mapObject_warpAppear_start(UnkObjBC *obj);
void mapObject_warpAppear(UnkObjBC *obj);
void mapObject_areaOpen_waitAnim(UnkObjBC *obj);
void mapObject_areaOpen_wait(UnkObjBC *obj);
void mapObject_areaOpen_start(UnkObjBC *obj);
void mapObject_areaOpen(UnkObjBC *obj);
void mapObject_fadeInFixed_idle2(UnkObjBC *obj);
void mapObject_fadeInFixed_idle(UnkObjBC *obj);
void mapObject_fadeInFixed_start(UnkObjBC *obj);
void mapObject_fadeInFixed(UnkObjBC *obj);
void mapObject_playGroundAnim_idle2(UnkObjBC *obj);
void mapObject_playGroundAnim_idle(UnkObjBC *obj);
void mapObject_playGroundAnim_start(UnkObjBC *obj);
void mapObject_playGroundAnim(UnkObjBC *obj);
void mapObject_doNothing_idle2(UnkObjBC *obj);
void mapObject_doNothing_idle(void);
void mapObject_doNothing_start(UnkObjBC *obj);
void mapObject_doNothing(UnkObjBC *obj);
void mapObject_showB_idle2(UnkObjBC *obj);
void mapObject_showB_idle(void);
void mapObject_showB_start(UnkObjBC *obj);
void mapObject_showB(UnkObjBC *obj);
void mapObject_loopAnim_stopped(UnkObjBC *obj);
void mapObject_loopAnim_checkStop(UnkObjBC *obj);
void mapObject_loopAnim_start(UnkObjBC *obj);

#endif // !__MENUS_CHALLENGE_CHALLENGE_MAP_OBJECTS_H_
