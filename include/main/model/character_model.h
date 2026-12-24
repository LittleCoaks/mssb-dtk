#ifndef __MODEL_CHARACTER_MODEL_H_
#define __MODEL_CHARACTER_MODEL_H_

#include "mssbTypes.h"
#include "C3/actor.h"
#include "main/model/morph_tracks.h"

struct ANIMBank;

/* A bone id that a model does not have. CharacterModel.partBones holds this. */
#define NO_BONE 0xFFFF

/* The files of one character in CharacterFiles, and its hand models in CharacterHandFiles. */
#define CHARACTER_FILE_COUNT 19
/* Some of the files of one character, as an index from its first entry in CharacterFiles. */
#define CHAR_FILE_MODEL_LOD 1
#define CHAR_FILE_ANIM_CUTSCENE_SELECT 15
#define HAND_FILES_PER_CHARACTER 6

/* Some of the part ids that CharacterModel.partBones is indexed by. The left and
 * right names come from the debug character viewer (src/debug/character_viewer.c). */
enum PART {
    PART_LEFT_HAND = 0x13, // a right-handed fielder's glove goes here
    PART_RIGHT_HAND = 0x19,
    PART_LEFT_FOOT = 0x1E,
    PART_RIGHT_FOOT = 0x22,
};

/* A file loaded for one hand: a hand item model or a hand pose. */
typedef struct HandPart {
    /* 0x00 */ void** loaded; // relocated part table: four offsets at [0..3]
    /* 0x04 */ MorphEffect effect;
    /* 0x60 */ u8 slot;
    /* 0x61 */ s8 objIndex;
    /* 0x62 */ u8 _62[2];
} HandPart;

/* The items a character holds; a character has a separate set for each arm and stance. */
typedef struct HandItemSet {
    /* 0x00 */ HandPart blocks[2];
    /* 0xC8 */ void* texPalette;
    /* 0xCC */ u8 ready;
    /* 0xCD */ u8 fieldingArm;
    /* 0xCE */ u8 battingStance;
    /* 0xCF */ E(s8, CHAR_ID) charId;
    /* 0xD0 */ s8 objIndex;     // object using this set, -1 when free
    /* 0xD1 */ s8 lastObjIndex; // the user before that
    /* 0xD2 */ u8 _D2[2];
} HandItemSet;

/* CharacterModel.banks index. The ANIM_ID_* ranges in model.c pick the bank for an animation id.
 * The order differs from SLOT_BANK_* in model.c (hugeAnimStruct.slotAnimBanks), which is a different array. */
enum ANIM_BANK {
    ANIM_BANK_BATTING,
    ANIM_BANK_RUNNER,
    ANIM_BANK_FIELDER,
    ANIM_BANK_PITCHING,
    ANIM_BANK_CATCHER,
    ANIM_BANK_EVENT,
    ANIM_BANK_KIND_COUNT, // 6
};

/* CharacterModel.nextStart: when the animation in the next... fields starts. */
typedef enum ANIM_START {
    ANIM_START_NONE = 0,
    ANIM_START_NOW = 1,
    ANIM_START_AFTER_CURRENT = 2, // when the playing animation wraps to frame 0
    ANIM_START_RESTART = 3,       // AnimateCharacter argument: NOW, even if it is already playing
} ANIM_START;

/* CharacterModel.drawMode: how the object is drawn. */
typedef enum DRAW_MODE {
    DRAW_MODE_HIDDEN = 0,
    DRAW_MODE_NORMAL = 1,
    DRAW_MODE_NOT_DRAWN = 2,  // set by dust effects
    DRAW_MODE_SHADOW_FADE = 3, // the shadow fades with the height
} DRAW_MODE;

/* One character on the field: its model, animation banks and animation state.
 * hugeAnimStruct.pool holds 13 of these and hugeAnimStruct.objects points at
 * the one used for each object index.
 *
 * An animation has three sets of settings: playing, next, and queued behind
 * next. AnimateCharacter fills next and QueueCharacterAnimation fills queued. */
typedef struct CharacterModel {
    /* 0x000 */ Actor* actor;
    /* 0x004 */ u8 _004[4];
    /* 0x008 */ void* modelData;
    /* 0x00C */ void* secondaryModelData;
    /* 0x010 */ union {
        struct ANIMBank* banks[ANIM_BANK_KIND_COUNT];
        struct {
            /* 0x010 */ struct ANIMBank* battingBank;   // animations 75-104
            /* 0x014 */ struct ANIMBank* runnerBank;    // 45-60
            /* 0x018 */ struct ANIMBank* fielderBank;   // 0-44
            /* 0x01C */ struct ANIMBank* pitchingBank;  // 63-74
            /* 0x020 */ struct ANIMBank* catcherBank;   // 61-62
            /* 0x024 */ struct ANIMBank* eventBank;     // 105 and up
        };
    };
    /* 0x028 */ u8 _028[4];
    /* 0x02C */ HandPart* handPose; // hand pose morphs
    /* 0x030 */ HandItemSet* handItems; // both hands
    /* 0x034 */ Vec pos;
    /* 0x040 */ Vec rotation; // radians
    /* 0x04C */ f32 speed;    // animation time per frame
    /* 0x050 */ u8 _050[0x5C - 0x50];
    /* 0x05C */ u32 tevCallback;
    /* 0x060 */ s16 prevAnimId;
    /* 0x062 */ s16 animId;
    /* 0x064 */ s16 nextAnimId;
    /* 0x066 */ s16 queuedAnimId;
    /* 0x068 */ s16 animFrame;
    /* 0x06A */ s16 framesInAnim; // stops at 600
    /* 0x06C */ s16 nextStartFrame;
    /* 0x06E */ s16 queuedStartFrame;
#if VERSION >= VERSION_JP // the demos have no forced frame
    /* 0x070 */ s16 forcedAnimFrame; // replaces animFrame for one update; -1 for none
#endif
    /* 0x072 */ u16 mirrorBones[(0x162 - 0x72) / 2]; // bone index map for the mirrored model, by bone index
    /* 0x162 */ u16 partBones[(0x252 - 0x162) / 2]; // bone array index by bone id, 0xFFFF if absent
    /* 0x252 */ E(s8, CHAR_ID) charId;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 objIndex;
    /* 0x255 */ s8 actorSlot;
    /* 0x256 */ u8 team;
    /* 0x257 */ s8 player;
    /* 0x258 */ u8 mode;
    /* 0x259 */ u8 variant;
    /* 0x25A */ u8 fieldingArm;
    /* 0x25B */ u8 battingStance;
    /* 0x25C */ u8 active;
    /* 0x25D */ E(u8, DRAW_MODE) drawMode;
    /* 0x25E */ E(u8, ANIM_START) nextStart;
    /* 0x25F */ u8 loop;
    /* 0x260 */ u8 nextLoop;
    /* 0x261 */ u8 queuedLoop;
    /* 0x262 */ u8 keepRootMotion;
    /* 0x263 */ u8 nextKeepRootMotion;
    /* 0x264 */ u8 queuedKeepRootMotion;
    /* 0x265 */ u8 mirrored;
    /* 0x266 */ u8 nextMirrored;
    /* 0x267 */ u8 queuedMirrored;
    /* 0x268 */ u8 rootMotionKept; // keepRootMotion as last applied to the actor
    /* 0x269 */ u8 blendFrames;
    /* 0x26A */ u8 nextBlendFrames;
    /* 0x26B */ u8 queuedBlendFrames;
    /* 0x26C */ u8 isBatOrPitch; // animations 63-104
    /* 0x26D */ u8 nextIsBatOrPitch;
    /* 0x26E */ u8 queuedIsBatOrPitch;
    /* 0x26F */ u8 freezeFrame; // holds the animation for one update
    /* 0x270 */ u8 _270[3];
    /* 0x273 */ u8 _273;
    /* 0x274 */ u8 isHoldingBall;
    /* 0x275 */ u8 surfaceType; // ground under the feet
    /* 0x276 */ u8 footFlags;
    /* 0x277 */ u8 alpha; // of the body and its shadow; 0 draws neither
    /* 0x278 */ u8 isBatter; // object index 9
    /* 0x279 */ u8 _279;
#if VERSION >= VERSION_JP // the demos have no Ball Dash flag
    /* 0x27A */ u8 ballDashing; // set by the fielding code while the fielder runs with the ball and has Ball Dash
    /* 0x27B */ u8 _27B;
#endif
} CharacterModel; // size: 0x27C

struct ActorObjectEntry;

/* Scratch of the scene task that fades a Boo with its animation (startActorFadeTask). */
typedef struct ActorFadeTask {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ struct ActorObjectEntry* entry;
    /* 0x18 */ CharacterModel* obj;
    /* 0x1C */ E(s8, CHAR_ID) charId; // the task ends when obj has another character
} ActorFadeTask;

/* The mode argument of initMatchModelMemory: the roster of a match, or the practice set-up. */
enum MODEL_MEMORY_MODE {
    MODEL_MEMORY_MATCH = 0,    /* the roster of the match */
    MODEL_MEMORY_PRACTICE = 2, /* practice: the batter and fielders of the practice set-up */
};

void initMatchModelMemory(int mode);

#endif // !__MODEL_CHARACTER_MODEL_H_
