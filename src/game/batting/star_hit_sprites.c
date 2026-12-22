#include "game/batting/star_hit_sprites.h"
#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_star_hit_sprites
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation/scene_effects.h"
#include "game/animation/scene_fx.h"
#include "game/ball/ball_visuals.h"
#include "game/camera/camera.h"
#include "static/UnknownHomes_Static.h"
#include "game/batting/charge_effects.h"
#include "game/math/game_math.h"
#include "game/pitching/perfect_pitch_gfx.h"
#include "HugeAnimStruct.h"

// The four Dry Bones have a second model that replaces the character when a pitch hits them. It is
// entry charId - CHAR_ID_DRYBONES_GRAY + FIRST_DRY_BONES_MODEL of both model tables.
#define FIRST_DRY_BONES_MODEL 17

typedef struct _AtBatActor {
    /*0x000*/ u8 _000[0x34];
    /*0x034*/ VecXYZ pos;
    /*0x040*/ VecXYZ rot;
    /*0x04C*/ u8 _04C[0x252 - 0x4C];
    /*0x252*/ E(s8, CHAR_ID) charId;
} AtBatActor;

#define ANIM_OBJ(i) ((AtBatActor*)hugeAnimStruct.objects[i])

// Which captain star swing or star pitch effect is playing.
typedef enum _CAPTAIN_STAR_EFFECT {
    /* 0 */ CAPTAIN_STAR_EFFECT_NONE,
    /* 1 */ CAPTAIN_STAR_EFFECT_FIREBALL, // Mario, Luigi
    /* 2 */ CAPTAIN_STAR_EFFECT_PRINCESS, // Peach, Daisy
    /* 3 */ CAPTAIN_STAR_EFFECT_EGG,      // Yoshi, Birdo
    /* 4 */ CAPTAIN_STAR_EFFECT_BULLET,   // Bowser, Bowser Jr.
    /* 5 */ CAPTAIN_STAR_EFFECT_GARLIC,   // Wario, Waluigi
} CAPTAIN_STAR_EFFECT;

typedef struct _AtBatEffectState {
    /*0x00*/ u8 _00[0xC8];
    /*0xC8*/ u8 pitcherChargePhase; // 0 not started, 1 playing, 2 over for this pitch
    /*0xC9*/ E(u8, BOOL) batterChargeActive;
    /*0xCA*/ E(u8, CAPTAIN_STAR_EFFECT) captainStarEffect;
    /*0xCB*/ u8 _CB[0xD4 - 0xCB];
    /*0xD4*/ E(u8, BOOL) dryBonesHitByPitchActive;
    /*0xD5*/ u8 _D5[0x124 - 0xD5];
} AtBatEffectState;

// Which part of the swing animation the batter is in; set by animation_dispatch.c.
typedef enum _BATTER_SWING_ANIM {
    /* 0 */ BATTER_SWING_ANIM_NONE,
    /* 1 */ BATTER_SWING_ANIM_SLAP,
    /* 2 */ BATTER_SWING_ANIM_CHARGE,
    /* 3 */ BATTER_SWING_ANIM_SLAP_FOLLOW_THROUGH,
    /* 4 */ BATTER_SWING_ANIM_CHARGE_FOLLOW_THROUGH,
    /* 9 */ BATTER_SWING_ANIM_DONE = 9,
} BATTER_SWING_ANIM;

typedef struct _BatterSwingAnimState {
    /*0x00*/ u8 _00[2];
    /*0x02*/ s16 swingAnimFrames;
    /*0x04*/ u8 _04[6];
    /*0x0A*/ E(u8, BATTER_SWING_ANIM) swingAnim;
} BatterSwingAnimState;

typedef struct _CameraAngleState {
    /*0x0*/ u8 _0[4];
    /*0x4*/ f32 cameraYaw;
} CameraAngleState;

extern AtBatEffectState g_MatchHudState;
extern BatterSwingAnimState lbl_3_common_bss_32220;
extern CameraAngleState lbl_3_common_bss_3223C;

extern void fn_80011578(void);

// .text:0x0006AB58 size:0x368 mapped:0x806A9BEC
void updateAtBatEffects(void) {
    VecXYZ* eye = &g_Camera._2840;
    VecXYZ* target = &g_Camera._284C;
    int type;

    lbl_3_common_bss_3223C.cameraYaw = game_atan2(target->z - eye->z, target->x - eye->x);
    updateBatterSwingTrailEffect();
    updateBatterChargeEffect();
    updatePitcherChargeEffect();
    animateStarHits_Pitches();
    dryBonesHitByPitch_update();
    if (g_Ball.framesSinceHit == 0 && (g_SceneEffects.flags & 3) == 0) {
        if (g_Batter.captainStarSwingActivated != 0 || g_Batter.didNonCaptainStarSwingConnect != 0) {
            type = 4;
        } else if (g_Batter.hitGeneralType == BAT_CONTACT_TYPE_BUNT) {
            type = 0;
        } else if (g_Batter.deadCenterContactInd != 0) {
            type = 3;
        } else if (g_Batter.contactType == HIT_CONTACT_TYPE_PERFECT) {
            type = 2;
        } else {
            type = 1;
        }
        if (g_Batter.batterHand == BATTING_HAND_RIGHT) {
            setContactWordSprite(type, g_Batter.hitContactPos.x, -g_Batter.hitContactPos.y, g_Batter.hitContactPos.z);
        } else {
            setContactWordSprite(type, -g_Batter.hitContactPos.x, -g_Batter.hitContactPos.y, g_Batter.hitContactPos.z);
        }
    }
}

// .text:0x0006AB30 size:0x28 mapped:0x806A9BC4
void stopAllEffects(void) {
    pauseAnimations();
    perfectPitchTrail_stopAll();
    fn_80011578();
}

// .text:0x0006AA98 size:0x98 mapped:0x806A9B2C
void updateBatterSwingTrailEffect(void) {
    u8 swingAnim;

    if (g_Batter.charID == CHAR_ID_DK || g_Batter.charID == CHAR_ID_DIDDY || g_Batter.charID == CHAR_ID_YOSHI) {
        return;
    }
    swingAnim = lbl_3_common_bss_32220.swingAnim;
    if (swingAnim != BATTER_SWING_ANIM_NONE) {
        if (swingAnim == BATTER_SWING_ANIM_SLAP_FOLLOW_THROUGH || swingAnim == BATTER_SWING_ANIM_CHARGE_FOLLOW_THROUGH) {
            batterSwingTrail_fadeOut();
        } else if (swingAnim == BATTER_SWING_ANIM_DONE) {
            batterSwingTrail_stop();
        } else if (lbl_3_common_bss_32220.swingAnimFrames == 2 && swingAnim == BATTER_SWING_ANIM_CHARGE) {
            batterSwingTrail_start();
        }
    }
}

// .text:0x0006A9B0 size:0xE8 mapped:0x806A9A44
void updateBatterChargeEffect(void) {
    int actor;

    if (g_d_GameSettings.minigamesEnabled != FALSE) {
        actor = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.rosterID];
    } else {
        actor = 9;
    }
    if (g_Batter.chargeStatus == CHARGE_SWING_STAGE_CHARGEUP) {
        if (g_Batter.chargeFrames == 1) {
            chargeEffect_start(actor);
            g_MatchHudState.batterChargeActive = TRUE;
        } else {
            f32 charge = 100.0f * g_Batter.chargeUp;
            f32 release = 100.0f * g_Batter.chargeDown;
            applyChargeAnimationEffect(actor, charge, release, charge >= 100.0f);
        }
    } else if (g_MatchHudState.batterChargeActive != FALSE) {
        chargeEffect_end(actor, TRUE);
        g_MatchHudState.batterChargeActive = FALSE;
    }
}

#pragma dont_inline on
// .text:0x0006A83C size:0x174 mapped:0x806A98D0
void updatePitcherChargeEffect(void) {
    int actor = 0;
    s16 timer = g_Pitcher.pitchTotalTimeCounter;
    VecXYZ coords;
    u8 phase;
    int handPart; // body part for getAnimRelatedCoordinates

    if (timer <= 0) {
        g_MatchHudState.pitcherChargePhase = 0;
        return;
    }
    phase = g_MatchHudState.pitcherChargePhase;
    if (phase >= 2) {
        return;
    }
    if (g_d_GameSettings.minigamesEnabled != FALSE) {
        actor = g_Minigame.minigameControlStruct[0].characterIndex[(s8)g_Minigame.minigamePlayerSelectedOrder];
    }
    if (timer < 0) {
        return;
    }
    if (g_Pitcher.TypeOfPitch != 0 || g_Pitcher.ChargePitchType != 0) {
        if (phase == 0) {
            pitcherCharge_start(actor, g_Pitcher.starPitchType);
            g_MatchHudState.pitcherChargePhase = 1;
        }
        if (g_MatchHudState.pitcherChargePhase == 1) {
            if (g_Ball.pitchHangtimeCounter == 1 || g_GameLogic.gameStatus != GAME_STATUS_AT_BAT) {
                pitcherCharge_end(actor, TRUE);
                g_MatchHudState.pitcherChargePhase = 2;
            } else {
                handPart = 0x1A;
                if (g_Pitcher.handedness != 0) {
                    handPart = 0x14;
                }
                getAnimRelatedCoordinates(actor, handPart, &coords);
                pitcherCharge_update(actor, g_Pitcher.windupCountdownUntilBallReleased, g_Pitcher.pitchChargeUpAnimationProportion);
            }
        }
    }
}

#pragma dont_inline reset

// .text:0x0006A414 size:0x428 mapped:0x806A94A8
void animateStarHits_Pitches(void) {
    if (g_Pitcher.pitchTotalTimeCounter <= 0) {
        if (g_MatchHudState.captainStarEffect != CAPTAIN_STAR_EFFECT_NONE) {
            captainStarEffect_stop();
            g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_NONE;
        }
        return;
    }
    if (g_Pitcher.starPitchType != CAPTAIN_STAR_TYPE_NONE || g_Pitcher.nonCaptainStarPitchTriggeredType != 0) {
        queueStarPitchEffect(0, g_Pitcher.starPitchType, g_Pitcher.windupCountdownUntilBallReleased);
    }
    if (g_Ball.pitchHangtimeCounter == 1) {
        captainStarEffect_start(FALSE, g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
        switch (g_Pitcher.starPitchType) {
            case CAPTAIN_STAR_TYPE_MARIO:
            case CAPTAIN_STAR_TYPE_LUIGI:
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_FIREBALL;
                break;
            case CAPTAIN_STAR_TYPE_PEACH:
            case CAPTAIN_STAR_TYPE_DAISY:
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_PRINCESS;
                break;
            case CAPTAIN_STAR_TYPE_YOSHI:
            case CAPTAIN_STAR_TYPE_BIRDO:
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_EGG;
                break;
            case CAPTAIN_STAR_TYPE_BOWSER:
            case CAPTAIN_STAR_TYPE_BOWSERJR:
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_BULLET;
                break;
        }
        return;
    }
    if (g_MatchHudState.captainStarEffect == CAPTAIN_STAR_EFFECT_FIREBALL) {
        captainStarEffect_update(g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z, g_Ball.framesSinceHit >= 1);
        if ((g_Ball.framesSinceHit >= 0 || g_Ball.postPitchResultCounter >= 0 || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT)
            && g_Ball.currentStarSwing != CAPTAIN_STAR_TYPE_MARIO && g_Ball.currentStarSwing != CAPTAIN_STAR_TYPE_LUIGI) {
            captainStarEffect_stop();
            g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_NONE;
            return;
        }
    }
    if (g_MatchHudState.captainStarEffect == CAPTAIN_STAR_EFFECT_EGG) {
        captainStarEffect_update(g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z, g_Ball.framesSinceHit >= 1);
        if ((g_Ball.framesSinceHit >= 0 || g_Ball.postPitchResultCounter >= 0 || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT)
            && g_Ball.currentStarSwing != CAPTAIN_STAR_TYPE_YOSHI && g_Ball.currentStarSwing != CAPTAIN_STAR_TYPE_BIRDO) {
            captainStarEffect_stop();
            g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_NONE;
            return;
        }
    }
    if (g_Ball.framesSinceHit == 1) {
        switch (g_Ball.currentStarSwing) {
            case CAPTAIN_STAR_TYPE_MARIO:
            case CAPTAIN_STAR_TYPE_LUIGI:
                captainStarEffect_start(TRUE, g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_FIREBALL;
                break;
            case CAPTAIN_STAR_TYPE_PEACH:
            case CAPTAIN_STAR_TYPE_DAISY:
                captainStarEffect_start(TRUE, g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
                break;
            case CAPTAIN_STAR_TYPE_YOSHI:
            case CAPTAIN_STAR_TYPE_BIRDO:
                captainStarEffect_start(TRUE, g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_EGG;
                break;
            case CAPTAIN_STAR_TYPE_BOWSER:
            case CAPTAIN_STAR_TYPE_BOWSERJR:
                captainStarEffect_start(TRUE, g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_BULLET;
                break;
            case CAPTAIN_STAR_TYPE_WARIO:
            case CAPTAIN_STAR_TYPE_WALUIGI:
                captainStarEffect_start(TRUE, g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z);
                g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_GARLIC;
                break;
        }
    }
    if (g_MatchHudState.captainStarEffect != CAPTAIN_STAR_EFFECT_NONE) {
        captainStarEffect_update(g_Ball.AtBat_Contact_BallPos.x, -g_Ball.AtBat_Contact_BallPos.y, g_Ball.AtBat_Contact_BallPos.z, g_Ball.framesSinceHit >= 1);
        if ((g_Ball.framesSinceHit >= 0 || g_Ball.postPitchResultCounter >= 0 || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT)
            && g_Ball.currentStarSwing == 0) {
            captainStarEffect_stop();
            g_MatchHudState.captainStarEffect = CAPTAIN_STAR_EFFECT_NONE;
        }
    }
}

// .text:0x0006A400 size:0x14 mapped:0x806A9494
void dryBonesHitByPitch_stop(void) {
    g_MatchHudState.dryBonesHitByPitchActive = FALSE;
}

// .text:0x0006A300 size:0x100 mapped:0x806A9394
void dryBonesHitByPitch_update(void) {
    AtBatActor* actor;
    BallModel* model;

    if (g_MatchHudState.dryBonesHitByPitchActive == FALSE) {
        return;
    }
    actor = ANIM_OBJ(9);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        actor = ANIM_OBJ((s8)g_Minigame.rosterID);
    }
    if (actor->charId == CHAR_ID_DRYBONES_GRAY) {
        model = &BALL_MODELS[FIRST_DRY_BONES_MODEL + 0];
    } else if (actor->charId == CHAR_ID_DRYBONES_GREEN) {
        model = &BALL_MODELS[FIRST_DRY_BONES_MODEL + 1];
    } else if (actor->charId == CHAR_ID_DRYBONES_RED) {
        model = &BALL_MODELS[FIRST_DRY_BONES_MODEL + 2];
    } else {
        model = &BALL_MODELS[FIRST_DRY_BONES_MODEL + 3];
    }
    model->visible = TRUE;
    model->pos.x = actor->pos.x;
    model->pos.y = -actor->pos.y;
    model->pos.z = actor->pos.z;
    model->rot.x = actor->rot.x;
    model->rot.y = -actor->rot.y;
    model->rot.z = actor->rot.z;
}

// .text:0x0006A2A4 size:0x5C mapped:0x806A9338
// Plays the animation of a Dry Bones hit by a pitch from its first frame.
void dryBonesHitByPitch_start(E(s8, CHAR_ID) charId) {
    ActorObjectEntry* model =
        &hugeAnimStruct.actorTables[1]->entries[charId - (CHAR_ID_DRYBONES_GRAY - FIRST_DRY_BONES_MODEL)];

    g_MatchHudState.dryBonesHitByPitchActive = TRUE;
    model->boneParam = 2;
    model->frame = 0.0f;
    model->framePending = TRUE;
    model->speed = 1.0f;
    model->speedPending = TRUE;
}
