#ifndef __GAME_ANIMATION_ANIMATION_INIT_H_
#define __GAME_ANIMATION_ANIMATION_INIT_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation/anim_object.h"

/* One row of the setup tables (animSetupEntries, animSetupFielderEntries, animSetupScriptEntries). */
typedef struct AnimSetupEntry {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ f32 direction;
    /*0x10*/ s16 animId;
    /*0x12*/ s16 startFrame;
    /*0x14*/ u8 slot;
    /*0x15*/ u8 _15;
    /*0x16*/ u8 loop;
    /*0x17*/ u8 startMode;
    /*0x18*/ E(u8, BOOL) keepRootMotion;
    /*0x19*/ E(u8, BOOL) keepPosition;
    /*0x1A*/ u8 _1A[2];
} AnimSetupEntry; // size: 0x1C

void animSetup_applyFielderEntry(int setupIndex);
void animSetup_applyEntry(int setupIndex, int queueAnim);
void animSetup_resetState(int mode);
void animSetup_clearSlots(void);
void fn_3_24F20(void);
void animSetup_startScript(int scriptIndex);
void initVsSituations(void);

#endif // !__GAME_ANIMATION_ANIMATION_INIT_H_
