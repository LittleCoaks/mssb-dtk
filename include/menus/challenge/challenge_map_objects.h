#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_OBJECTS_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_OBJECTS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"

typedef void (*MapObjectDrawFn)(s32 idx);

#define CHALLENGE_MAP_OBJECT_COUNT 29

// Models placed on the Challenge map; indexes ChallengeState.mapObjects.
typedef enum {
    MAP_OBJECT_GROUND = 0,
    MAP_OBJECT_AREA_FIRST = 1, // one per CHALLENGE_CAPTAIN, then a second one for Wario's area
    MAP_OBJECT_AREA_LAST = 7,
    MAP_OBJECT_BARRIER = 8,    // closes Bowser's area
    MAP_OBJECT_BROKEN_BARRIER = 9,
    MAP_OBJECT_MARKER_FIRST = 10, // one per CHALLENGE_CAPTAIN, shown once that captain is beaten
    MAP_OBJECT_MARKER_LAST = 15,
    MAP_OBJECT_MARKER_EXTRA_FIRST = 16, // one per CHALLENGE_CAPTAIN, placed with its marker (MAP_OBJECT_MARKER_FIRST + n); model slot 11, no marker anim
    MAP_OBJECT_22 = 22,
    MAP_OBJECT_24 = 24, // removed once Bowser's area opens
    MAP_OBJECT_WARP_A = 25,
    MAP_OBJECT_WARP_B = 26,
    MAP_OBJECT_27 = 27, // next to the secret node
    MAP_OBJECT_COINS = 28, // dropped by Bowser Jr.
} MAP_OBJECT_ID;

// MapObject.state; indexes mapObjectStateFns.
typedef enum {
    MAP_OBJECT_STATE_HIDE = 0,
    MAP_OBJECT_STATE_SHOW = 1,
    MAP_OBJECT_STATE_LOOP_ANIM = 2,
    MAP_OBJECT_STATE_SHOW_B = 3, // same as SHOW
    MAP_OBJECT_STATE_NOTHING = 4,
    MAP_OBJECT_STATE_GROUND_ANIM = 5,
    MAP_OBJECT_STATE_FADE_IN_FIXED = 6,
    MAP_OBJECT_STATE_AREA_OPEN = 7,
    MAP_OBJECT_STATE_WARP_APPEAR = 8,
    MAP_OBJECT_STATE_WARP_USE = 9,
    MAP_OBJECT_STATE_GIVE_COINS = 10,
    MAP_OBJECT_STATE_BARRIER_BREAK = 11,
    MAP_OBJECT_STATE_MARKER_APPEAR = 12,
    MAP_OBJECT_STATE_FADE_IN = 13,
    MAP_OBJECT_STATE_FADE_OUT = 14,
    MAP_OBJECT_STATE_ANIM_AND_FADE_OUT = 15,
} MAP_OBJECT_STATE;

// Indexes mapObjectDrawFns.
typedef enum {
    MAP_OBJECT_DRAW_OPAQUE = 0,
    MAP_OBJECT_DRAW_BLENDED = 1,
    MAP_OBJECT_DRAW_FADE_IN_FIXED = 2, // 0.02 per frame
    MAP_OBJECT_DRAW_FADE_OUT = 3,
    MAP_OBJECT_DRAW_FADE_IN = 4,
    MAP_OBJECT_DRAW_FADE_OUT_AND_WAIT = 5, // stays invisible until the state function has hidden the model
} MAP_OBJECT_DRAW;

// MapObject.fadeStatus: how a fade-out draw function and the state function hand over.
typedef enum {
    MAP_OBJECT_FADE_RUNNING = 0,
    MAP_OBJECT_FADE_FINISHED = 1,
    MAP_OBJECT_FADE_HIDDEN = 2,
} MAP_OBJECT_FADE;

// MapObject.stopAnim, used by the looping state.
typedef enum {
    MAP_OBJECT_ANIM_KEEP = 0,
    MAP_OBJECT_ANIM_STOP_NOW = 1,
    MAP_OBJECT_ANIM_STOP_AT_START = 2, // when the loop comes back to frame 0
} MAP_OBJECT_ANIM_STOP;

typedef struct MapObject MapObject;
typedef void (*MapObjectFn)(MapObject *obj);

struct MapObject {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec target;
    /* 0x18 */ f32 velocityX;
    /* 0x1C */ f32 velocityZ;
    /* 0x20 */ f32 directionX; // cleared when speed is 0, as MapActor.direction is
    /* 0x24 */ f32 directionZ;
    /* 0x28 */ f32 rotationY;
    /* 0x2C */ f32 moveHeading; // radians
    /* 0x30 */ f32 speed;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ f32 _40;
    /* 0x44 */ f32 debugHeading; // radians
    /* 0x48 */ u8 _48[0x78 - 0x48];
    /* 0x78 */ s32 index; // MAP_OBJECT_ID
    /* 0x7C */ int modelIndex; // starts equal to index, as MapActor.modelIndex does; never read
    /* 0x80 */ f32 _80;
    /* 0x84 */ f32 opacity; // 0 to 1
    /* 0x88 */ f32 hopPhase; // radians
    /* 0x8C */ f32 fadeStep; // opacity change per frame
    /* 0x90 */ s16 step;     // index into the state's own step table
    /* 0x92 */ s16 _92;
    /* 0x94 */ s16 _94;
    /* 0x96 */ u8 _96[0x9C - 0x96];
    /* 0x9C */ s16 timerFrames;
    /* 0x9E */ u8 _9E[2];
    /* 0xA0 */ E(s16, MAP_OBJECT_FADE) fadeStatus;
    /* 0xA2 */ u8 _A2[4];
    /* 0xA6 */ s16 drawStep; // step of the current draw function
    /* 0xA8 */ E(u8, MAP_OBJECT_ANIM_STOP) stopAnim;
    /* 0xA9 */ u8 _A9;
    /* 0xAA */ E(u8, BOOL) isVisible; // copied to MenuActorEntry.visible every frame; only ever cleared (the map shows objects through MapObjectAnims.visible)
    /* 0xAB */ E(u8, MAP_OBJECT_STATE) state;
    /* 0xAC */ u8 _AC;
    /* 0xAD */ u8 _AD;
    /* 0xAE */ s8 _AE;
    /* 0xAF */ u8 _AF[0xB2 - 0xAF];
    /* 0xB2 */ u8 _B2;
    /* 0xB3 */ u8 _B3;
    /* 0xB4 */ u8 coinsDropped; // 1 once the coins are dropped for the player
    /* 0xB5 */ E(u8, BOOL) isHopping;
    /* 0xB6 */ u8 _B6[2];
    /* 0xB8 */ MapObjectFn handler;
}; // size: 0xBC

// Animation banks of the map objects, and which objects are shown.
typedef struct MapObjectAnims {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ struct ANIMBank *byObject[10]; // [0] ground, [1]-[7] areas, [8] and [9] barrier
    /* 0x34 */ struct ANIMBank *marker;
    /* 0x38 */ struct ANIMBank *object22;
    /* 0x3C */ struct ANIMBank *object24;
    /* 0x40 */ struct ANIMBank *object27;
    /* 0x44 */ struct ANIMBank *warpA;
    /* 0x48 */ struct ANIMBank *warpB;
    /* 0x4C */ struct ANIMBank *coins;
    /* 0x50 */ u8 visible[CHALLENGE_MAP_OBJECT_COUNT];
    /* 0x6D */ u8 _6D[7];
} MapObjectAnims; // size: 0x74

void mapObject_drawFadeOutAndWait(s32 idx);
void mapObject_drawFadeIn(s32 idx);
void mapObject_drawFadeOut(s32 idx);
void mapObject_drawFadeInFixed(s32 idx);
void mapObject_drawBlended(s32 idx);
void mapObject_drawOpaque(s32 idx);
void mapObject_setDrawFn(s32 idx, s32 drawFn);
int mapObject_getCoinsDropped(int idx);
void mapObject_setCoinsDropped(int idx, u8 val);
void mapObject_setAnimStop(int idx, u8 stop);
void mapObject_getAnimTime(int idx);
void mapObject_setCoinsAnim(int idx, s16 sequence);
void mapObject_setWarpBAnim(int idx, s16 sequence);
void mapObject_setWarpAAnim(int idx, s16 sequence);
void mapObject_setObject27Anim(int idx, s16 sequence);
void mapObject_setObject24Anim(int idx, s16 sequence);
void mapObject_setObject22Anim(int idx, s16 sequence);
void mapObject_setMarkerAnim(int idx, s16 sequence);
void mapObject_setAreaAnim(int idx, s16 sequence);
void mapObject_setBarrierAnim(int idx, s16 sequence);
void mapObject_setGroundAnim(int idx);
void mapObjects_updateModels(void);
void mapObject_applySpeed(int idx);
void mapObject_debugMoveWithStick(int idx);
void mapObject_debugUpdate(void);
void mapObject_placeAt(int idx, void *pos, f32 rotationY);
void mapObject_placeCup(int idx);
void mapObject_placeOnMap(int idx);
void mapObjects_reset(void);
void mapObjects_init(void);
void mapObject_playAnimAndFadeOut_done(MapObject *obj);
void mapObject_playAnimAndFadeOut_end(MapObject *obj);
void mapObject_playAnimAndFadeOut_fade(MapObject *obj);
void mapObject_playAnimAndFadeOut_start(MapObject *obj);
void mapObject_playAnimAndFadeOut(MapObject *obj);
void mapObject_fadeOut_done(MapObject *obj);
void mapObject_fadeOut_hide(MapObject *obj);
void mapObject_fadeOut_start(MapObject *obj);
void mapObject_fadeOut(MapObject *obj);
void mapObject_fadeIn_idle2(MapObject *obj);
void mapObject_fadeIn_idle(MapObject *obj);
void mapObject_fadeIn_start(MapObject *obj);
void mapObject_fadeIn(MapObject *obj);
void mapObject_markerAppear_waitAnim(MapObject *obj);
void mapObject_markerAppear_wait(MapObject *obj);
void mapObject_markerAppear_start(MapObject *obj);
void mapObject_markerAppear(MapObject *obj);
void mapObject_barrierBreak_done(MapObject *obj);
void mapObject_barrierBreak_end(MapObject *obj);
void mapObject_barrierBreak_fade(MapObject *obj);
void mapObject_barrierBreak_start(MapObject *obj);
void mapObject_barrierBreak(MapObject *obj);
void mapObject_updateHop(MapObject *obj, f32 groundY);
void mapObject_giveCoins_end(MapObject *obj);
void mapObject_giveCoins_hop(MapObject *obj);
void mapObject_giveCoins_start(MapObject *obj);
void mapObject_giveCoins(MapObject *obj);
void mapObject_warpUse_waitAnim(MapObject *obj);
void mapObject_warpUse_wait(MapObject *obj);
void mapObject_warpUse_start(MapObject *obj);
void mapObject_warpUse(MapObject *obj);
void mapObject_warpAppear_waitAnim(MapObject *obj);
void mapObject_warpAppear_wait(MapObject *obj);
void mapObject_warpAppear_start(MapObject *obj);
void mapObject_warpAppear(MapObject *obj);
void mapObject_areaOpen_waitAnim(MapObject *obj);
void mapObject_areaOpen_wait(MapObject *obj);
void mapObject_areaOpen_start(MapObject *obj);
void mapObject_areaOpen(MapObject *obj);
void mapObject_fadeInFixed_idle2(MapObject *obj);
void mapObject_fadeInFixed_idle(MapObject *obj);
void mapObject_fadeInFixed_start(MapObject *obj);
void mapObject_fadeInFixed(MapObject *obj);
void mapObject_playGroundAnim_idle2(MapObject *obj);
void mapObject_playGroundAnim_idle(MapObject *obj);
void mapObject_playGroundAnim_start(MapObject *obj);
void mapObject_playGroundAnim(MapObject *obj);
void mapObject_doNothing_idle2(MapObject *obj);
void mapObject_doNothing_idle(MapObject *obj);
void mapObject_doNothing_start(MapObject *obj);
void mapObject_doNothing(MapObject *obj);
void mapObject_showB_idle2(MapObject *obj);
void mapObject_showB_idle(MapObject *obj);
void mapObject_showB_start(MapObject *obj);
void mapObject_showB(MapObject *obj);
void mapObject_loopAnim_stopped(MapObject *obj);
void mapObject_loopAnim_checkStop(MapObject *obj);
void mapObject_loopAnim_start(MapObject *obj);

extern MapObjectFn mapObjectHideSteps[2];
extern MapObjectFn mapObjectShowSteps[3];
extern MapObjectFn mapObjectLoopAnimSteps[3];
extern MapObjectFn mapObjectStateFns[16];
extern MapObjectDrawFn mapObjectDrawFns[6];

#endif // !__MENUS_CHALLENGE_CHALLENGE_MAP_OBJECTS_H_
