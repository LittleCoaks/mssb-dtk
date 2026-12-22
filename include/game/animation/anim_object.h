#ifndef __GAME_ANIMATION_ANIM_OBJECT_H_
#define __GAME_ANIMATION_ANIM_OBJECT_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

/* AnimObject.footFlags, updated once per frame by updateFootFlags. The two feet are bones 0x1E and 0x22. */
typedef enum FOOT_FLAG {
    FOOT_FLAG_DASHING = 0x01,
    FOOT_FLAG_1E_ON_GROUND = 0x02,
    FOOT_FLAG_22_ON_GROUND = 0x04,
    FOOT_FLAG_1E_WAS_ON_GROUND = 0x08, // on the previous frame
    FOOT_FLAG_22_WAS_ON_GROUND = 0x10
} FOOT_FLAG;

/* One of the 13 animated characters in hugeAnimStruct's pool: 0-8 fielders, 9 batter, 10-12 runners.
 * main/model/model.c owns the pool. The game files that draw or move characters share this view. */
typedef struct AnimObject {
    /*0x000*/ u8 _000[0x0C];
    /*0x00C*/ void* secondaryModelData;
    /*0x010*/ u8 _010[0x30 - 0x10];
    /*0x030*/ u32 owner; // record of the hand-held models, 0 = none
    /*0x034*/ VecXYZ pos;
    /*0x040*/ VecXYZ rotation; // radians; y is the facing direction
    /*0x04C*/ f32 speed;       // animation speed, 1 = one animation frame per frame
    /*0x050*/ u8 _050[0x5C - 0x50];
    /*0x05C*/ void* tevCallback; // adds a TEV stage to the character's material, NULL = none (charge_effects.c)
    /*0x060*/ u8 _060[0x62 - 0x60];
    /*0x062*/ s16 animId;
    /*0x064*/ s16 nextAnimId;   // requested by AnimateCharacter, taken up on the next update
    /*0x066*/ s16 queuedAnimId; // played when the current one ends, -1 = none
    /*0x068*/ s16 framesLeft;
    /*0x06A*/ s16 frame; // frames the current animation has played
    /*0x06C*/ u8 _06C[0x70 - 0x6C];
    /*0x070*/ s16 _70;
    /*0x072*/ u8 _072[0x162 - 0x72];
    /*0x162*/ u16 partBones[(0x252 - 0x162) / 2];
    /*0x252*/ E(s8, CHAR_ID) charId;
    /*0x253*/ u8 _253;
    /*0x254*/ s8 objIndex; // this object's place in the pool
    /*0x255*/ s8 actorSlot;
    /*0x256*/ u8 _256;
    /*0x257*/ s8 rosterLoc;
    /*0x258*/ u8 _258[0x25A - 0x258];
    /*0x25A*/ u8 fieldingArm;
    /*0x25B*/ u8 battingStance;
    /*0x25C*/ u8 _25C;
    /*0x25D*/ u8 displayState; // 0 = hidden
    /*0x25E*/ u8 startMode;    // how the current animation was started, AnimateCharacter's fourth argument
    /*0x25F*/ u8 _25F[0x26F - 0x25F];
    /*0x26F*/ E(u8, BOOL) holdFrame; // keep the current pose for this update
    /*0x270*/ u8 _270[0x273 - 0x270];
    /*0x273*/ u8 _273;
    /*0x274*/ u8 _274;
    /*0x275*/ u8 terrain;     // low 7 bits: ground type under the character
    /*0x276*/ u8 footFlags;   // enum FOOT_FLAG
    /*0x277*/ u8 _277;
    /*0x278*/ u8 firstRunner; // set on the batter-runner's object
    /*0x279*/ u8 footLanded;  // feet that touched down this frame: 1 = bone 0x22, 2 = bone 0x1E
    /*0x27A*/ u8 _27A[2];
} AnimObject; // size: 0x27C

// Per-fielder animation bookkeeping (g_FielderAnimSlots).
typedef struct AnimSlot {
    /*0x00*/ f32 speed;
    /*0x04*/ u8 _04[0x10 - 0x04];
    /*0x10*/ VecXYZ pos;
    /*0x1C*/ VecXYZ prevPos;
    /*0x28*/ f32 orientation;
    /*0x2C*/ VecXYZ target;
    /*0x38*/ s16 _38;
    /*0x3A*/ s16 _3A;
    /*0x3C*/ s16 _3C;
    /*0x3E*/ s16 _3E;
    /*0x40*/ u8 throwingHandedness;
    /*0x41*/ u8 _41;
    /*0x42*/ u8 rootMotionActive;
    /*0x43*/ u8 throwState;
    /*0x44*/ u8 tagAnimPlaying;
    /*0x45*/ u8 underFlyBall;
    /*0x46*/ u8 catchAnimId;
    /*0x47*/ u8 _47;
    /*0x48*/ u8 targetValid;
    /*0x49*/ u8 _49;
    /*0x4A*/ s16 countdown;
    /*0x4C*/ u8 pendingCatchAnimation;
    /*0x4D*/ u8 lastCatchAnimation;
    /*0x4E*/ u8 catchVerticalZone;
    /*0x4F*/ u8 catchAnimPlaying;
    /*0x50*/ u8 catchHoldFrames;
    /*0x51*/ u8 state;
    /*0x52*/ u8 _52[2];
} AnimSlot; // size 0x54

#endif // !__GAME_ANIMATION_ANIM_OBJECT_H_
