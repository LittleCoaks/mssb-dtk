#ifndef __GAME_BALL_BALL_VISUALS_H_
#define __GAME_BALL_BALL_VISUALS_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"
#include "Dolphin/vec.h"
#include "HugeAnimStruct.h"

// The word shown with a contact.
typedef enum _CONTACT_WORD_KIND {
    CONTACT_WORD_BUNT,
    CONTACT_WORD_SOUR_OR_NICE,
    CONTACT_WORD_PERFECT,
    CONTACT_WORD_DEAD_CENTER,
    CONTACT_WORD_STAR,
} CONTACT_WORD_KIND;

// One entry of the hugeAnimStruct ball model table at +0x2D90.
typedef struct BallModel {
    /*0x00*/ u8 _00[4];
    /*0x04*/ Vec pos;
    /*0x10*/ Vec rot;
    /*0x1C*/ u8 _1C[0x26 - 0x1C];
    /*0x26*/ E(u8, BOOL) visible;
    /*0x27*/ u8 _27;
} BallModel; // size 0x28

#define BALL_MODELS ((BallModel*)hugeAnimStruct.starAnimRelated)

void ballTrail_initTextures(TextureHeader* textures);
void ballTrail_startFade(u16 frames);
void setupBallTrailEffect(int type, u16 duration);
void ballTrail_update(void);
void ballTrail_recordAndQueueDraw(void);
void displayBallTrail(void);
void ballSpinSetting(void);
void hideBallModels(void);
void ballVisuals_resetStarTypeAndTrail(void);
void battingGuide_update(void);
void ballVisuals_updateLandingMarker(void);
void ballShadow_update(BOOL visible);
void ballAnimations(void);
void spawnContactWordSprite(void);
void AnimBlr(void);
void fn_3_6A254(void);
void fn_3_6A258(void);
void hideBallModels17To20(void);

#endif // !__GAME_BALL_BALL_VISUALS_H_
