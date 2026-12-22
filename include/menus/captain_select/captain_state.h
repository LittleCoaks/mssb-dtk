#ifndef __MENUS_CAPTAIN_STATE_H_
#define __MENUS_CAPTAIN_STATE_H_

#include "main/model/actor_util.h"
#include "Dolphin/mtx.h"

#define CAP_PORT_COUNT 4

typedef struct {
    /* 0x00 */ Mtx viewMtx;
    /* 0x30 */ u16 pitch;
    /* 0x32 */ u16 yaw;
    /* 0x34 */ float sideSpeed;    // along the camera's right axis, per frame
    /* 0x38 */ float forwardSpeed; // along its yaw direction, per frame
    /* 0x3C */ Vec target;
    /* 0x48 */ Vec eye;
    /* 0x54 */ int _54; // only set to 0
} CaptainSelectCamera; // size: 0x58

/* One of the two draw buffers of a CapEntry. */
typedef struct {
    /* 0x00 */ void *buffer;
    /* 0x04 */ ActRelatedEffect effect;
    /* 0x60 */ s8 index;
    /* 0x61 */ s8 objIndex; // -1 while unused
    /* 0x62 */ u8 _62[2];
} CapBuffer; // size: 0x64

/* A captain model's pair of hand models: the records behind hugeAnimStruct.recordObjects. */
typedef struct {
    /* 0x00 */ CapBuffer bufs[2];
    /* 0xC8 */ u32 _C8;
    /* 0xCC */ u8 attached;
    /* 0xCD */ u8 _CD;
    /* 0xCE */ u8 _CE;
    /* 0xCF */ s8 _CF;
    /* 0xD0 */ s8 _D0;
    /* 0xD1 */ s8 _D1;
    /* 0xD2 */ u8 _D2[2];
} CapEntry; // size: 0xD4

/* One loaded captain model: the objects behind hugeAnimStruct.poolObjects. Define
 * HUGE_ANIM_OBJECT_T and HUGE_ANIM_RECORD_T to these before HugeAnimStruct.h. */
typedef struct {
    /* 0x000 */ void *actor;
    /* 0x004 */ u8 _004[4];
    /* 0x008 */ u32 *files;
    /* 0x00C */ u8 _00C[4];
    /* 0x010 */ void *animBanks[6];
    /* 0x028 */ u8 _028[4];
    /* 0x02C */ u8 *_2C;
    /* 0x030 */ CapEntry *entry;
    /* 0x034 */ f32 screenOffsetX;
    /* 0x038 */ f32 screenOffsetY;
    /* 0x03C */ f32 screenOffsetZ;
    /* 0x040 */ f32 _40;
    /* 0x044 */ f32 _44;
    /* 0x048 */ f32 _48;
    /* 0x04C */ f32 animSpeed;
    /* 0x050 */ u8 _050[0x62 - 0x50];
    /* 0x062 */ s16 currentAnim;
    /* 0x064 */ u8 _064[4];
    /* 0x068 */ s16 _68;
    /* 0x06A */ u8 _06A[0x162 - 0x6A];
    /* 0x162 */ u16 boneSlots[0x32];
    /* 0x1C6 */ u8 _1C6[0x252 - 0x1C6];
    /* 0x252 */ E(s8, CHAR_ID) charID;
    /* 0x253 */ u8 _253;
    /* 0x254 */ u8 _254;
    /* 0x255 */ s8 entryIdx;
    /* 0x256 */ u8 _256[0x25C - 0x256];
    /* 0x25C */ u8 _25C;
    /* 0x25D */ u8 visible;
    /* 0x25E */ u8 _25E[0x265 - 0x25E];
    /* 0x265 */ u8 _265;
    /* 0x266 */ u8 _266[0x268 - 0x266];
    /* 0x268 */ u8 _268;
    /* 0x269 */ u8 _269[3];
    /* 0x26C */ u8 _26C;
    /* 0x26D */ u8 _26D[0x27C - 0x26D];
} CapSlot; // size: 0x27C

#endif // !__MENUS_CAPTAIN_STATE_H_
