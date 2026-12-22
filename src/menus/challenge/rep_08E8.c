#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_08E8
#include "menus/challenge/rep_08E8.h"
#include "menus/system/menu_sounds.h"
#include "main/text/text.h"
#include "Dolphin/pad.h"
#include "Dolphin/OS/OSUtil.h"
#include "game/math/game_math.h"
#include "header_rep_data.h"
#include "main/model/actor_array.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXTransform.h"
#include "Dolphin/GX/GXEnum.h"
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXPixel.h"
#include "Dolphin/GX/GXTev.h"
#include "C3/light/light.h"
#include "static/UnknownHomes_Static.h"
#include "main/file/disk_read.h"
#include "game/challenge/challenge_state.h"
#include "menus/challenge/challenge_board.h"
#include "menus/challenge/challenge_map_models.h"
#include "main/model/actor_object.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "static/menu_control.h"
#include "menus/system/menu_camera.h"
#include "main/graphics/graphic.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/challenge/challenge_work.h"
#include "game/stats/result_stats.h"

#define HUGE_ANIM_OBJECT_T CharacterModel
#include "HugeAnimStruct.h"
#include "menus/challenge/challenge_tables.h"

extern u8 drawBufferIndex;
extern AssetLoadInstructions CharacterCaptainSelectModelFiles_text42BE8[];
extern DrawCallbackNode menuDebugGridCallbacks[2];
extern u16 fontGlyphWidths[];

extern u32 effectTexture;
extern u32 *challengeParticleBurst;
extern HugeAnimStruct *hugeAnimStructPtr;
extern u8 menuFxVolumes[];
extern Vec menuPreviewStickRotation;
extern Vec menuPreviewStickPrevPos;
extern Vec menuPreviewRotation;
extern Vec menuPreviewPrevPos;
extern Vec menuActorScale;
extern Vec menuActorScaleUnbounded;
s32 playMenuSound(s32 arg);
extern u32 g_MemoryStack[];
s32 loadPoolCharacter(s32 character, s32 item);
void menuCamera_snapToPreset(void);
void removeCurrentDrawingItem(void);
void advanceMorphTrack(void *state);
void applyMorphTrack(void *model, void *handle, void *state, s32 arg);
void challenge_readEventResult(void);
void challenge_leftoverTeammatesJoinBowserJr(void);
void sndFXStartEx(s32 fid, u8 vol, u8 pan, u8 studio);
void allocHandItemSets(s32 arg);
void *initHandItemActorBuffers(void);
ActorObjectEntry *getAnimObjectActor(void *obj);
// File_0x80052734.h declares these with int, which changes updateMenuActorModels.
camera_803c639c_s *getDrawCamera(s32 mode);
s32 getScissorMode(void);
s32 fn_800B3C04(s32 view, void *root, Mtx m);

static u16 numberGlyphs[16];
static u16 numberSeparator;
static u16 numberMinus;
static u16 numberSpace;
// Steps of menuPreview_loadCharacterTask.
typedef enum MenuPreviewLoadStep {
    PREVIEW_LOAD_SETUP = 0,
    PREVIEW_LOAD_CHARACTER = 1,
} MenuPreviewLoadStep;

static u8 previewLoadState;
static f32 stickMoveFacing;
static f32 previewFacing;

// Glyph codes in a glyph string: 0x4000 ends the string, 0x4002 and 0x4003 are the half and full width spaces.
#define GLYPH_STRING_END (TEXT_CONTROL_FLAG | TEXT_CODE_END)
#define GLYPH_HALF_SPACE (TEXT_CONTROL_FLAG | TEXT_CODE_HALF_SPACE)
#define GLYPH_FULL_SPACE (TEXT_CONTROL_FLAG | TEXT_CODE_SPACE)
// Descriptors per character in CharacterCaptainSelectModelFiles_text42BE8.
#define CAPTAIN_SELECT_MODEL_FILES_PER_CHARACTER 19

static inline void addCoins(s32 delta) {
    challengeState->previousCoins = challengeState->coins;
    challengeState->coins += delta;
    if (challengeState->coins > CHALLENGE_MAX_COINS) {
        challengeState->coins = CHALLENGE_MAX_COINS;
    }
    if (challengeState->coins < 0) {
        challengeState->coins = 0;
    }
}

void freeMemoryBlock(void *obj);
void spawnParticleRing(Vec *v, u32 *dst);
void fn_2_513E0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void drawActorObjectTable(ActorObjectTable *table, Mtx view);
void addDrawCallback(s32 phase, DrawCallbackNode *node);
void LITXForm(void *arg0, void *arg1);
void *_OSAllocFromHeap(s32 alignment, s32 size);
void *memcpy(void *dest, const void *src, u32 n);
void PSMTXCopy(const Mtx src, Mtx dest);
void updateCameraMatrices(void);
f64 atan2(f64 y, f64 x);

// .text:0x0004AEE4 size:0x2C8 mapped:0x80689F78
void challenge_applyOpponentMinigameResult(void) {
    GameInitVariables *gs = &g_d_GameSettings;
    s32 delta;

    challenge_readEventResult();
    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        menuWork->coinDeltaMinigameWin =
            challengeMinigameWinCoins[challengeState->minigameOpponent][gs->_3A];
        menuWork->coinDeltaMinigameScore =
            (f32)gs->_20[gs->_35][0] *
            challengeMinigameScoreCoins[challengeState->minigameOpponent][gs->_3A];
        delta = menuWork->coinDeltaMinigameWin + menuWork->coinDeltaMinigameScore;
        addCoins(delta);
        menuWork->coinDeltaMinigameWinSum = delta;
        menuWork->coinDeltaTotal = delta;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
        delta = challengeMinigameLossCoins[challengeState->minigameOpponent][gs->_3A];
        addCoins(delta);
        menuWork->coinDeltaMinigameLoss = delta;
        menuWork->coinDeltaTotal = delta;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_DRAW) {
        menuWork->coinDeltaDraw = 0;
        menuWork->coinDeltaTotal = 0;
    }

    if (challengeState->minigameLinesLeft[challengeState->minigameOpponent] > 0) {
        challengeState->minigameLinesLeft[challengeState->minigameOpponent]--;
    }
    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(challengeState->minigameOpponent)) == 0) {
            challengeState->minigameOpponentsBeatenCount++;
            challengeState->minigameOpponentsBeatenBits |= MINIGAME_OPPONENT_BIT(challengeState->minigameOpponent);
        }
    }
}

// .text:0x0004ACF8 size:0x1EC mapped:0x80689D8C
void challenge_applyToyFieldResult(void) {
    GameInitVariables *gs = &g_d_GameSettings;

    challenge_readEventResult();
    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        addCoins(gs->challengeMinigame_baseCoinsEarned);
        menuWork->coinDeltaToyFieldWin = gs->challengeMinigame_baseCoinsEarned;
        menuWork->coinDeltaTotal = gs->challengeMinigame_baseCoinsEarned;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
        addCoins(challengeToyFieldLossCoins);
        menuWork->coinDeltaToyFieldLoss = (s16)challengeToyFieldLossCoins;
        menuWork->coinDeltaTotal = (s16)challengeToyFieldLossCoins;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_DRAW) {
        menuWork->coinDeltaDraw = 0;
        menuWork->coinDeltaTotal = 0;
    }

    if (challengeState->toyFieldLinesLeft > 0) {
        challengeState->toyFieldLinesLeft--;
    }
    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        if (challengeState->_4429 == 0) {
            challengeState->_4429 = 1;
        }
    }
}

// .text:0x0004AB1C size:0x1DC mapped:0x80689BB0
void challenge_applyCaptainMatchResult(void) {
    s32 score[2];
    int i;

    challenge_readEventResult();
    score[1] = StatsScreenScores.scores[0].total;
    score[0] = StatsScreenScores.scores[1].total;
    if (score[1] < 0) {
        score[1] = 0;
    }
    if (score[1] > 99) {
        score[1] = 99;
    }
    if (score[0] > 99) {
        score[0] = 99;
    }

    for (i = 0; i < TEAMS_PER_GAME; i++) {
        score[i] = (score[i] == 99);
    }

    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        menuWork->coinDeltaMatchWin1 = 0;
        menuWork->coinDeltaMatchWin2 = 0;
        menuWork->coinDeltaMatchWin3 = 0;
        menuWork->coinDeltaTotal = menuWork->coinDeltaMatchWin1 +
                                   menuWork->coinDeltaMatchWin2 +
                                   menuWork->coinDeltaMatchWin3;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
        menuWork->coinDeltaMatchLoss1 = 0;
        menuWork->coinDeltaMatchLoss2 = 0;
        menuWork->coinDeltaTotal = menuWork->coinDeltaMatchLoss1 +
                                   menuWork->coinDeltaMatchLoss2;
        } else if (menuWork->eventResult == CHALLENGE_RESULT_DRAW) {
        menuWork->coinDeltaDraw = 0;
        menuWork->coinDeltaTotal = 0;
    }

    if (!(challengeState->captain == CHALLENGE_CAPTAIN_BOWSER && challengeState->finalBowserMatch == 1)) {
        if ((challengeState->captainsMetBits & (1 << challengeState->opponentCaptain)) == 0) {
            challengeState->captainsMetBits |= 1 << challengeState->opponentCaptain;
        }
    }

    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER && challengeState->finalBowserMatch == 1) {
            challengeState->stage++;
        } else if ((challengeState->captainsBeatenBits & (1 << challengeState->opponentCaptain)) == 0) {
            challengeState->stage++;
            challengeState->captainsBeatenBits |= 1 << challengeState->opponentCaptain;
        }
    }
    challenge_leftoverTeammatesJoinBowserJr();
}

// .text:0x0004A6E8 size:0x434 mapped:0x8068977C
void challenge_setCoinResultLines(void) {
    s32 kind = menuControlPtr->sceneMode;

    if (kind == CHALLENGE_SCENE_MATCH) {
        if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaMatchWin1;
            menuWork->resultCoinLines[1] = menuWork->coinDeltaMatchWin2;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
        } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaMatchLoss1;
            menuWork->resultCoinLines[1] = menuWork->coinDeltaMatchLoss2;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
        } else {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaDraw;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
        }
    } else if (kind == CHALLENGE_SCENE_MINIGAME) {
        if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaMinigameWin;
            menuWork->resultCoinLines[1] = menuWork->coinDeltaMinigameScore;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
            menuWork->playingSound = playMenuSound(14);
        } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaMinigameLoss;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
            menuWork->playingSound = playMenuSound(15);
        } else {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaDraw;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
            menuWork->playingSound = playMenuSound(15);
        }
    } else if (kind == CHALLENGE_SCENE_BOWSERJR) {
        if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaBowserJrWin;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
        } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaBowserJrLoss;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
        } else {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaDraw;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
        }
    } else {
        if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaToyFieldWin;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
            menuWork->playingSound = playMenuSound(14);
        } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaToyFieldLoss;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
            menuWork->playingSound = playMenuSound(15);
        } else {
            menuWork->resultCoinLines[0] = menuWork->coinDeltaDraw;
            menuWork->resultCoinLines[1] = COIN_LINE_HIDDEN;
            menuWork->resultCoinLines[2] = COIN_LINE_HIDDEN;
            menuWork->resultCoinTotal = menuWork->coinDeltaTotal;
            menuWork->playingSound = playMenuSound(15);
        }
    }
}

// .text:0x0004A340 size:0x3A8 mapped:0x806893D4
void challenge_fillTestMatchStats(void) {
    s32 i;
    s32 team;
    s32 other;
    s32 j;

    g_d_GameSettings.maybeHomeAway[0] = challengeState->captain;
    team = g_d_GameSettings.home_AwaySetting;
    other = team ^ 1;
    g_d_GameSettings.maybeHomeAway[1] = challengeState->mapNodes[challengeState->currentNode].captain;
    StatsScreenScores.inning = INNINGS_PER_GAME;

    StatsScreenScores.scores[0].total = 0;
    StatsScreenScores.scores[0].byInning[0] = 4;
    StatsScreenScores.scores[0].byInning[1] = 0;
    StatsScreenScores.scores[0].byInning[2] = 2;
    StatsScreenScores.scores[0].byInning[3] = 0;
    StatsScreenScores.scores[0].byInning[4] = 10;
    StatsScreenScores.scores[0].byInning[5] = 0;
    StatsScreenScores.scores[0].byInning[6] = 0;
    StatsScreenScores.scores[0].byInning[7] = 0;
    StatsScreenScores.scores[0].byInning[8] = 0;
    StatsScreenScores.scores[team].byInning[9] = 0;
    StatsScreenScores.scores[1].total = 0;
    StatsScreenScores.scores[1].byInning[0] = 0;
    StatsScreenScores.scores[1].byInning[1] = 0;
    StatsScreenScores.scores[1].byInning[2] = 0;
    StatsScreenScores.scores[1].byInning[3] = 0;
    StatsScreenScores.scores[1].byInning[4] = 0;
    StatsScreenScores.scores[1].byInning[5] = 0;
    StatsScreenScores.scores[1].byInning[6] = 0;
    StatsScreenScores.scores[1].byInning[7] = 0;
    StatsScreenScores.scores[1].byInning[8] = 0;
    StatsScreenScores.scores[1].byInning[9] = 0;
    StatsScreenScores.scores[1].byInning[10] = 0;
    StatsScreenScores.hits[team].total = 0;
    StatsScreenScores.hits[other].total = 0;
    StatsScreenScores.hits[0].total = 0;
    StatsScreenScores.hits[0].byInning[0] = 0;
    StatsScreenScores.hits[0].byInning[1] = 1;
    StatsScreenScores.hits[0].byInning[2] = 2;
    StatsScreenScores.hits[0].byInning[3] = 0;
    StatsScreenScores.hits[0].byInning[4] = 0;
    StatsScreenScores.hits[0].byInning[5] = 0;
    StatsScreenScores.hits[0].byInning[6] = 3;
    StatsScreenScores.hits[0].byInning[7] = 0;
    StatsScreenScores.hits[0].byInning[8] = 0;
    StatsScreenScores.hits[0].byInning[9] = 0;
    StatsScreenScores.hits[0].byInning[10] = 0;
    StatsScreenScores.hits[1].total = 1;
    StatsScreenScores.hits[1].byInning[0] = 0;
    StatsScreenScores.hits[1].byInning[1] = 0;
    StatsScreenScores.hits[1].byInning[2] = 3;
    StatsScreenScores.hits[1].byInning[3] = 0;
    StatsScreenScores.hits[1].byInning[4] = 0;
    StatsScreenScores.hits[1].byInning[5] = 0;
    StatsScreenScores.hits[1].byInning[6] = 0;
    StatsScreenScores.hits[1].byInning[7] = 0;
    StatsScreenScores.hits[1].byInning[8] = 12;
    StatsScreenScores.hits[1].byInning[9] = 0;
    StatsScreenScores.hits[1].byInning[10] = 0;
    StatsScreenScores.stealsAgainst[team] = 1;
    StatsScreenScores.stealsAgainst[other] = 1;

    for (i = 1; i <= StatsScreenScores.inning; i++) {
        StatsScreenScores.scores[0].total += StatsScreenScores.scores[0].byInning[i - 1];
        StatsScreenScores.scores[1].total += StatsScreenScores.scores[1].byInning[i - 1];
        StatsScreenScores.hits[0].total += StatsScreenScores.hits[0].byInning[i - 1];
        StatsScreenScores.hits[1].total += StatsScreenScores.hits[1].byInning[i - 1];
    }

    if (StatsScreenScores.scores[0].total > StatsScreenScores.scores[1].total) {
        StatsScreenScores.winnerSlot = 0;
    } else if (StatsScreenScores.scores[0].total < StatsScreenScores.scores[1].total) {
        StatsScreenScores.winnerSlot = 1;
    } else {
        StatsScreenScores.winnerSlot = WINNER_SLOT_TIE;
    }

    for (i = 0; i < 30; i++) {
        StatsScreenScores._A0[i] = -1;
    }

    for (i = 0; i < 3; i++) {
        plateAppearanceLog[0][i].rosterID = 0;
        plateAppearanceLog[0][i].rbis = 1;
        plateAppearanceLog[0][i].result = 10;
        StatsScreenScores._A0[i] = i;
    }

    for (i = 0; i < TEAMS_PER_GAME; i++) {
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            BatterStats_P1_P2[i][j].AtBats = (1 - i) * 12 + i * j;
            BatterStats_P1_P2[i][j].Hits = i + j;
            BatterStats_P1_P2[i][j].HR_W_RISP = j;
            BatterStats_P1_P2[i][j].RBI = j * 2;
            BatterStats_P1_P2[i][j].BasesStolen = i + 1;
            PitcherStats_P1_P2[i][j].outsAsPitcher = i * 10 + j * 3;
            PitcherStats_P1_P2[i][j].strikeouts = 2;
            PitcherStats_P1_P2[i][j].hitsAllowed = i + j + 2;
            PitcherStats_P1_P2[i][j].runsAllowed = 3;
        }
    }
}

// .text:0x0004A310 size:0x30 mapped:0x806893A4
s16 sAngDistance(s16 a, s16 b) {
    s32 d = a - b;
    s32 sign = d >> 31;
    s16 diff = (sign ^ d) - sign;
    if (diff > SANG_ANG_180) {
        diff = SANG_ANG_360 - diff;
    }
    return diff;
}

// .text:0x0004A2C4 size:0x4C mapped:0x80689358
s32 radToSAng(f32 angle) {
    if (angle < 0.0f) {
        angle = 6.2831855f + angle;
    }
    return (s32)(SANG_ANG_180 * angle / 3.1415927f);
}

// .text:0x0004A234 size:0x90 mapped:0x806892C8
s16 atan2ToSAng(f32 x, f32 y) {
    s16 angle;
    if (0.0f == x) {
        if (y >= 0.0f) {
            return SANG_ANG_90;
        }
        return SANG_ANG_270;
    }
    angle = 2048.0f * (f32)atan2(y, x) / 3.1415927f;
    if (angle < 0) {
        angle += SANG_ANG_360;
    }
    return angle;
}

// .text:0x0004A1E8 size:0x4C mapped:0x8068927C
f32 atan2Safe(f32 x, f32 y) {
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    return (f32)atan2(y, x);
}

// .text:0x0004A18C size:0x5C mapped:0x80689220
f32 wrapAngleRad(f32 angle) {
    if (angle >= 3.1415927f) {
        while (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
    }
    if (angle < -3.1415927f) {
        while (angle < -3.1415927f) {
            angle = 6.2831855f + angle;
        }
    }
    return angle;
}

// .text:0x0004A150 size:0x3C mapped:0x806891E4
s16 wrapAngleS16(s16 angle) {
    if (angle < 0) {
        while (angle < 0) {
            angle += SANG_ANG_360;
        }
    }
    if (angle >= SANG_ANG_360) {
        while (angle >= SANG_ANG_360) {
            angle -= SANG_ANG_360;
        }
    }
    return angle;
}

// .text:0x0004A0C4 size:0x8C mapped:0x80689158
s32 glyphStrcmp(u16 *a, u16 *b) {
    for (;;) {
        u16 ca = *a;
        u16 cb;
        s32 diff;
        if ((ca & 0xC000) == 0xC000) {
            return -1;
        }
        cb = *b;
        if ((cb & 0xC000) == 0xC000) {
            return 1;
        }
        if (ca != GLYPH_STRING_END || cb != GLYPH_STRING_END) {
            if (ca == GLYPH_STRING_END) {
                return -1;
            }
            if (cb == GLYPH_STRING_END) {
                return 1;
            }
            diff = ca - cb;
            if (diff != 0) {
                return diff;
            }
            a++;
            b++;
            continue;
        }
        return 0;
    }
}

// .text:0x0004A094 size:0x30 mapped:0x80689128
u16 *glyphStrcpy(u16 *dst, u16 *src) {
    u16 *start = dst;
    while (*src != GLYPH_STRING_END) {
        *dst++ = *src++;
    }
    *dst = *src;
    return start;
}

// .text:0x0004A068 size:0x2C mapped:0x806890FC
s32 glyphStrlen(u16 *str) {
    u16 *p = str;
    while (*p != GLYPH_STRING_END) {
        p++;
    }
    return p - str;
}

// .text:0x00049F7C size:0xEC mapped:0x80689010
u16 *glyphStrInsert(u16 *str, s32 capacity, u16 ch, s32 pos) {
    s32 len = glyphStrlen(str);
    if (len < pos || ch == GLYPH_STRING_END || len + 2 > capacity) {
        return NULL;
    }
    for (; len >= pos; len--) {
        str[len + 1] = str[len];
    }
    str[pos] = ch;
    return str;
}

// .text:0x00049EFC size:0x80 mapped:0x80688F90
s32 glyphStringPixelWidth(u16 *str, u16 idx) {
    u16 c;
    s32 total = 0;
    while ((c = *str) != GLYPH_STRING_END) {
        if (c == GLYPH_FULL_SPACE) {
            total += fontGlyphWidths[idx];
        } else if (c == GLYPH_HALF_SPACE) {
            total += (u32)fontGlyphWidths[idx] >> 1;
        } else if (!(c & TEXT_CONTROL_FLAG)) {
            if (c & 0x8000) {
                total += fontGlyphWidths[idx];
            } else {
                total += (u32)fontGlyphWidths[idx] >> 1;
            }
        }
        str++;
    }
    return total;
}

// .text:0x00049E5C size:0xA0 mapped:0x80688EF0
void fn_2_49E5C(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9) {
    void *tmp = _OSAllocFromHeap(0x10, 0x40);
    formatNumberGlyphs(tmp, p3, p4, p5, p6);
    fn_2_513E0(tmp, p1, p2, 0, p6, p7, p8, p9);
    if (tmp != NULL) {
        freeMemoryBlock(tmp);
    }
}

// .text:0x00049DB8 size:0xA4 mapped:0x80688E4C
void fn_2_49DB8(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10) {
    void *tmp = _OSAllocFromHeap(0x10, 0x40);
    formatNumberGlyphs(tmp, p3, p4, p6, p7);
    fn_2_513E0(tmp, p1, p2, p5, p7, p8, p9, p10);
    if (tmp != NULL) {
        freeMemoryBlock(tmp);
    }
}

u32 strlen(const char *str);

enum { NUMBER_FONTS = 15 };

enum {
    NUMBER_FULL_WIDTH = 1,
    NUMBER_PAD = 2,
    NUMBER_ZERO_PAD = 4,
    NUMBER_HEX = 8,
    NUMBER_ALT_FONT = 0x10,
    NUMBER_TWO_DECIMALS = 0x20,
    NUMBER_THREE_DECIMALS = 0x40,
    NUMBER_ONE_DECIMAL = 0x80
};

// .text:0x0004917C size:0xC3C mapped:0x80688210
u16 *formatNumberGlyphs(void *output, s32 value, s32 flags, s32 width, s32 unused) {
    char digits[12];
    char *start;
    s32 count = 0;
    s32 i;
    s32 j;
    s32 digit;
    s32 hexValue;
    s32 decimalValue;

    if (flags & NUMBER_TWO_DECIMALS) {
        flags |= NUMBER_ZERO_PAD;
        /* Both signs reserve three columns for two decimal places. */
        if (value < 0) {
            width = 3;
        } else {
            width = 3;
        }
    } else if (flags & NUMBER_THREE_DECIMALS) {
        flags |= NUMBER_ZERO_PAD;
        width = 4;
    } else if (flags & NUMBER_ONE_DECIMAL) {
        flags |= NUMBER_ZERO_PAD;
        width = 2;
    }

    if (flags & NUMBER_HEX) {
        if (value == 0) {
            digits[0] = ' ';
            digits[1] = ' ';
            digits[2] = ' ';
            digits[3] = ' ';
            digits[4] = ' ';
            digits[5] = ' ';
            digits[6] = ' ';
            digits[7] = '0';
            digits[8] = 0;
        } else {
            digits[8] = 0;
            hexValue = value;
            i = 7;
            start = &digits[7];
            while (hexValue != 0) {
                digit = hexValue % 16;
                if (digit < 10) {
                    *start = digit + '0';
                } else {
                    *start = digit + 'a' - 10;
                }
                hexValue /= 16;
                start--;
                i--;
            }
            for (; i >= 0; i--) {
                digits[i] = ' ';
            }
        }
    } else if (value == 0) {
        for (i = 0; i < 9; i++) {
            digits[i] = ' ';
        }
        digits[9] = '0';
        digits[10] = 0;
    } else {
        j = (value < -999999999) + 10;
        digits[j] = 0;
        j--;
        decimalValue = value;
        if (decimalValue < 0) {
            decimalValue *= -1;
        }
        start = &digits[j];
        while (decimalValue != 0) {
            *start = decimalValue % 10 + '0';
            decimalValue /= 10;
            j--;
            start--;
        }
        if (value < 0) {
            if ((flags & NUMBER_TWO_DECIMALS) || (flags & NUMBER_THREE_DECIMALS) || (flags & NUMBER_ONE_DECIMAL)) {
                digits[j] = ' ';
            } else {
                digits[j] = '-';
            }
            j--;
        }
        for (; j >= 0; j--) {
            digits[j] = ' ';
        }
    }

    if (!(flags & (NUMBER_PAD | NUMBER_ZERO_PAD))) {
        width = 0;
    }
    start = digits + strlen(digits) - width;
    while (start != digits && start[-1] != ' ') {
        start--;
    }

    if ((flags & NUMBER_ZERO_PAD) && (flags & NUMBER_FULL_WIDTH)) {
        numberSeparator = *menuWork->numberFonts[8];
    } else if ((flags & NUMBER_ZERO_PAD) && (flags & NUMBER_ALT_FONT)) {
        numberSeparator = *menuWork->numberFonts[14];
    } else if (flags & NUMBER_ZERO_PAD) {
        numberSeparator = *menuWork->numberFonts[13];
    } else if (flags & NUMBER_FULL_WIDTH) {
        numberSeparator = GLYPH_FULL_SPACE;
    } else {
        numberSeparator = GLYPH_HALF_SPACE;
    }
    numberSpace = (flags & NUMBER_FULL_WIDTH) + GLYPH_HALF_SPACE;

    while (*start != 0) {
        if (*start == ' ') {
            numberGlyphs[count] = numberSeparator;
        } else if (*start == '-') {
            if (flags & NUMBER_ALT_FONT) {
                numberGlyphs[count] = *menuWork->numberFonts[12];
            } else if (flags & NUMBER_FULL_WIDTH) {
                numberGlyphs[count] = *menuWork->numberFonts[11];
            } else {
                numberGlyphs[count] = *menuWork->numberFonts[12];
            }
        } else if (*start >= '0' && *start <= '9') {
            if (flags & NUMBER_ALT_FONT) {
                numberGlyphs[count] = menuWork->numberFonts[14][*start - '0'];
            } else if (flags & NUMBER_FULL_WIDTH) {
                numberGlyphs[count] = menuWork->numberFonts[8][*start - '0'];
            } else {
                numberGlyphs[count] = menuWork->numberFonts[13][*start - '0'];
            }
        } else {
            if (flags & NUMBER_ALT_FONT) {
                numberGlyphs[count] = menuWork->numberFonts[14][*start - 'a' + 12];
            } else if (flags & NUMBER_FULL_WIDTH) {
                numberGlyphs[count] = menuWork->numberFonts[6][*start - 'a'];
            } else {
                numberGlyphs[count] = menuWork->numberFonts[9][*start - 'a'];
            }
        }
        count++;
        start++;
    }
    numberGlyphs[count] = GLYPH_STRING_END;

    if (flags & NUMBER_ALT_FONT) {
        numberSeparator = menuWork->numberFonts[14][10];
    } else if (flags & NUMBER_FULL_WIDTH) {
        numberSeparator = menuWork->numberFonts[13][10];
    } else {
        numberSeparator = menuWork->numberFonts[13][10];
    }
    if (flags & NUMBER_ALT_FONT) {
        numberMinus = *menuWork->numberFonts[12];
    } else if (flags & NUMBER_FULL_WIDTH) {
        numberMinus = *menuWork->numberFonts[11];
    } else {
        numberMinus = *menuWork->numberFonts[12];
    }

    if (flags & NUMBER_TWO_DECIMALS) {
        glyphStrInsert(numberGlyphs, 16, numberSeparator, count - 2);
        if (value < 0) {
            glyphStrInsert(numberGlyphs, 16, numberMinus, count - 4);
        }
    } else if (flags & NUMBER_THREE_DECIMALS) {
        glyphStrInsert(numberGlyphs, 16, numberSeparator, count - 3);
        if (value < 0) {
            glyphStrInsert(numberGlyphs, 16, numberMinus, count - 5);
        }
    } else if (flags & NUMBER_ONE_DECIMAL) {
        glyphStrInsert(numberGlyphs, 16, numberSeparator, count - 1);
        if (value < 0) {
            glyphStrInsert(numberGlyphs, 16, numberMinus, count - 3);
        }
    }
    if (output != NULL) {
        glyphStrcpy(output, numberGlyphs);
    }
    return numberGlyphs;
}

// .text:0x0004906C size:0x110 mapped:0x80688100
void initNumberFonts(void) {
    s32 i;

    for (i = 0; i < NUMBER_FONTS; i++) {
        TextBank *bank = screenTextArray.textBanks[menuWork->textBank];
        s32 offset = i * (s32)sizeof(*bank->strings);

        menuWork->numberFonts[i] = *(u16 **)((u8 *)bank->strings + offset);
    }
}

// .text:0x00048DB4 size:0x2B8 mapped:0x80687E48
static inline void setLightColor(void *light, GXColor color) {
    LITInitColor(light, &color);
}

void initMenuModelLights(void) {
    GXColor color2 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor color1 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor color0 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor color3 = { 0xFF, 0xFF, 0xFF, 0xFF }; // The fourth light reuses color2.

    LITAlloc(&hugeAnimStruct.lights[0]);
    LITAlloc(&hugeAnimStruct.lights[1]);
    LITAlloc(&hugeAnimStruct.lights[2]);
    LITAlloc(&hugeAnimStruct.lights[3]);

    LITInitAttn(hugeAnimStruct.lights[0], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStruct.lights[0], 5.0f, -40.0f, -35.0f);
    LITInitDir(hugeAnimStruct.lights[0], 0.0f, 0.0f, 0.0f);
    setLightColor(hugeAnimStruct.lights[0], color0);
    LITInitDir(hugeAnimStruct.lights[0], -5.0f, -40.0f, -35.0f);

    LITInitAttn(hugeAnimStruct.lights[1], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStruct.lights[1], -5.0f, -45.0f, -30.0f);
    LITInitDir(hugeAnimStruct.lights[1], 0.0f, 0.0f, 0.0f);
    setLightColor(hugeAnimStruct.lights[1], color1);

    LITInitAttn(hugeAnimStruct.lights[2], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStruct.lights[2], 0.0f, -40.0f, -35.0f);
    LITInitDir(hugeAnimStruct.lights[2], 0.0f, 0.0f, 0.0f);
    setLightColor(hugeAnimStruct.lights[2], color2);

    LITInitAttn(hugeAnimStruct.lights[3], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStruct.lights[3], 0.0f, -40.0f, -35.0f);
    LITInitDir(hugeAnimStruct.lights[3], 0.0f, 0.0f, 0.0f);
    setLightColor(hugeAnimStruct.lights[3], color2);
}

// .text:0x00048D54 size:0x60 mapped:0x80687DE8
void transformMenuModelLights(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        LITXForm(hugeAnimStruct.lights[i], getCameraByMode(0)->view);
    }
}

// .text:0x00048D08 size:0x4C mapped:0x80687D9C
void menuPreview_resetTransform(void) {
    CharacterModel *player = &hugeAnimStruct.poolObjects[menuWork->previewSlot];

    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rotation.x = 0.0f;
    player->rotation.y = 0.0f;
    player->rotation.z = 0.0f;
}

// .text:0x00048BE0 size:0x128 mapped:0x80687C74
void menuPreview_updateFacing(void) {
    Vec pos;
    Vec delta;
    CharacterModel *player = &hugeAnimStruct.poolObjects[menuWork->previewSlot];

    memcpy(&pos, &player->pos, sizeof(Vec));
    PSVECSubtract(&pos, &menuPreviewPrevPos, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    if (0.0f != delta.x || 0.0f != delta.z) {
        previewFacing = atan2Safe(delta.z, delta.x);
    }
    memcpy(&menuPreviewPrevPos, &player->pos, sizeof(Vec));
    player->pos.x = pos.x;
    player->pos.y = pos.y;
    player->pos.z = pos.z;
    player->rotation.x = menuPreviewRotation.x;
    player->rotation.y = previewFacing;
    player->rotation.z = menuPreviewRotation.z;
}

// .text:0x00048A1C size:0x1C4 mapped:0x80687AB0
void menuPreview_moveWithStick(void) {
    Vec pos;
    Vec delta;
    CharacterModel *player = &hugeAnimStruct.poolObjects[menuWork->previewSlot];

    memcpy(&pos, &player->pos, sizeof(Vec));
    PSVECSubtract(&pos, &menuPreviewStickPrevPos, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    pos.x += g_PadInput[menuWork->activePort].stickX / 768.0f;
    pos.z += g_PadInput[menuWork->activePort].stickY / 768.0f;
    if (0.0f != delta.x || 0.0f != delta.z) {
        stickMoveFacing = atan2Safe(delta.z, delta.x);
    }
    memcpy(&menuPreviewStickPrevPos, &player->pos, sizeof(Vec));
    player->pos.x = pos.x;
    player->pos.y = pos.y;
    player->pos.z = pos.z;
    player->rotation.x = menuPreviewStickRotation.x;
    player->rotation.y = stickMoveFacing;
    player->rotation.z = menuPreviewStickRotation.z;
}

// .text:0x000489DC size:0x40 mapped:0x80687A70
void addMenuDebugGridDrawCallback(void) {
    addDrawCallback(12, &menuDebugGridCallbacks[drawBufferIndex]);
}

// .text:0x000487A0 size:0x23C mapped:0x80687834
void drawMenuDebugGrid(void) {
    s32 i;
    f32 f;

    GXLoadPosMtxImm(getCameraByMode(0)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetColorUpdate(GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    for (i = -24; i < 25; i++) {
        f = i;
        GXBegin(GX_LINES, GX_VTXFMT0, 4);
        GXPosition3f32(-24.0f, 0.0f, f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXPosition3f32(24.0f, 0.0f, f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXPosition3f32(f, 0.0f, -24.0f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXPosition3f32(f, 0.0f, 24.0f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXEnd();
    }
}

static inline void resetSelectionSlots(void) {
    hugeAnimStruct.runnerCharId[0] = -1;
    hugeAnimStruct.runnerCharId[1] = -1;
    hugeAnimStruct.runnerCharId[2] = -1;
    hugeAnimStruct.runnerCharId[3] = -1;
    hugeAnimStruct.loadState = CHAR_LOAD_IDLE;
    HUGE_ANIM_FLAG(0x2D7B) = 0;
    HUGE_ANIM_FLAG(0x2D7C) = 0;
}

// .text:0x000481F4 size:0x5AC mapped:0x80687288
void menuPreview_loadCharacterTask(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;
    E(u8, CHAR_ID) character = challengeState->captainCharID;

    switch (previewLoadState) {
    case PREVIEW_LOAD_SETUP:
        menuWork->memoryLow = g_MemoryStack[1];
        menuWork->memoryHigh = g_MemoryStack[2];

        initMenuModelLights();
        menuCamera_snapToPreset();
        initMenuPreviewSlots();
        hugeAnimStruct.loadState = CHAR_LOAD_IDLE;
        previewLoadState = PREVIEW_LOAD_CHARACTER;
        break;
    case PREVIEW_LOAD_CHARACTER:
        if (loadPoolCharacter(character, task->arg) != 0) {
            menuWork->previewSlot = task->arg;
            menuPreview_resetTransform();
            previewLoadState = PREVIEW_LOAD_SETUP;
            hugeAnimStruct.loadState = CHAR_LOAD_IDLE;
            currentDrawingItem->currentDrawingItem->state = SCENE_STATE_DONE;
            removeCurrentDrawingItem();
        }
        break;
    }
}

// .text:0x000481B8 size:0x3C mapped:0x8068724C
void drawMenuActorTable(void) {
    drawActorObjectTable(hugeAnimStruct.actorTables[0], getCameraByMode(0)->view);
}

// .text:0x00047FF8 size:0x1C0 mapped:0x8068708C
void updateMenuSceneCamera(void) {
    Mtx44 proj;
    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    transformMenuModelLights();
    if (menuWork->debugCameraActive != 0) {
        if (menuWork->debugCameraKind == DEBUG_CAMERA_KIND_MAP_PLAYER) {
            if (menuWork->debugCameraToggle == 0) {
                mapActor_debugUpdatePlayer();
            } else {
                mapActor_debugUpdatePlayer();
                menuCamera_update(menuCamera.view);
            }
        } else if (menuWork->debugCameraKind == DEBUG_CAMERA_KIND_MAP_OBJECT) {
            mapObject_debugUpdate();
        } else {
            menuCamera_update(menuCamera.view);
        }
    } else {
        menuCamera_update(menuCamera.view);
    }
    memcpy(&getCameraByMode(0)->eye, &menuCamera.eye, sizeof(Vec));
    memcpy(&getCameraByMode(0)->target, &menuCamera.target, sizeof(Vec));
    getCameraByMode(0)->zoom = menuCamera.fov;
    PSMTXCopy(menuCamera.view, getCameraByMode(0)->view);
    updateCameraMatrices();
}

// .text:0x00047CFC size:0x2FC mapped:0x80686D90
static inline void updateHandAnim(MorphEffect *hand, ActorObjectEntry *model) {
    MorphTrackState *control = &hand->ctl;

    if (control != NULL) {
        control->speed = 0.5f;
    }
    if (control != NULL) {
        control->active = TRUE;
    }
    advanceMorphTrack(control);
    applyMorphTrack(model, hand->file, &hand->ctl, -1);
}

void updateMenuSceneActors(void) {
    Mtx44 proj;
    Vec scale;
    CharacterModel *model;
    s32 i;
    ActorObjectEntry *entry;
    f32 speed;
    f32 toDegrees;

    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    mapModels_updateActorAnims();

    toDegrees = 57.295776f;
    speed = 0.5f;
    for (i = 0; i < menuWork->actorCount; i++) {
        model = &hugeAnimStruct.poolObjects[i];
        entry = &hugeAnimStruct.actorTables[0]->entries[i];
        entry->applyControl = model->drawMode & 1;
        CTRLSetTranslation(&entry->control, model->pos.x, model->pos.y, model->pos.z);
        CTRLSetRotation(&entry->control, toDegrees * model->rotation.x, toDegrees * model->rotation.y,
                        toDegrees * model->rotation.z);

        if (menuWork->cameraUnbounded == 0) {
            memcpy(&scale, &menuActorScale, sizeof(Vec));
            if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER && i == 0) {
                PSVECScale(&scale, 0.8f, &scale);
                CTRLSetScale(&entry->control, scale.x, scale.y, scale.z);
            } else {
                CTRLSetScale(&entry->control, scale.x, scale.y, scale.z);
            }
        } else {
            memcpy(&scale, &menuActorScaleUnbounded, sizeof(Vec));
            CTRLSetScale(&entry->control, scale.x, scale.y, scale.z);
        }
        entry->speed = speed;
        entry->speedPending = TRUE;

        if (model->handItems != NULL && model->handItems->blocks[0].effect.header != NULL &&
            model->handItems->blocks[1].effect.header != NULL && model->handItems->ready) {
            updateHandAnim(&model->handItems->blocks[0].effect,
                           &((ActorObjectTable *)hugeAnimStruct._013C)->entries[model->handItems->blocks[0].slot]);
            updateHandAnim(&model->handItems->blocks[1].effect,
                           &((ActorObjectTable *)hugeAnimStruct._013C)->entries[model->handItems->blocks[1].slot]);
        }
    }
    updateMenuActorModels(hugeAnimStruct.actorTables[0]);
}

// .text:0x00047B24 size:0x1D8 mapped:0x80686BB8
void updateMenuActorModels(ActorObjectTable *table) {
    MtxPtr view;
    Actor *actor;
    u16 i;
    u16 k;
    Mtx mtx;
    ActorObjectEntry *entry;
    CharacterModel *model;
    u8 boneFlag;

    if (hugeAnimStructPtr->drawMode == HUGE_ANIM_DRAW_OBJECTS) {
        return;
    }
    for (i = 0; i < table->count; i++) {
        model = hugeAnimStruct.objectPtrs[i];
        if (model != NULL && model->drawMode) {
            entry = getAnimObjectActor(model);
            if (entry->actor != NULL) {
                if (entry->animPending) {
                    ACTSetAnimation(entry->actor, entry->anim, NULL, entry->seqNum, 0.0f, entry->blendTime);
                }
                if (entry->framePending) {
                    setActorAnimFrame(entry->actor, entry->frame);
                }
                if (entry->speedPending) {
                    ACTSetSpeed(entry->actor, entry->speed);
                }
                if (entry->loopAnim & 2) {
                    boneFlag = entry->loopAnim & 1;
                    updateBoneParam(entry->actor, boneFlag);
                }
                Set_FUN_800b2b6c((UnkB2B4C *)entry->actor, entry->mirrorBones);
                if (entry->applyControl) {
                    applyActorControl(entry);
                }
                for (k = 0; k < getScissorMode(); k++) {
                    view = getDrawCamera(k)->view;
                    PSMTXTrans(mtx, model->pos.x, model->pos.y, model->pos.z);
                    PSMTXConcat(view, mtx, mtx);
                    actor = entry->actor;
                    // Two draw bits for each view.
                    actor->unk98 = (actor->unk98 & (u8)~(3 << (k * 3))) | ((u8)fn_800B3C04(k, actor, mtx) << (k * 3));
                }
                entry->animPending = FALSE;
                entry->framePending = FALSE;
                entry->speedPending = FALSE;
                entry->loopAnim &= 1;
            }
        }
    }
}

// .text:0x00047AFC size:0x28 mapped:0x80686B90
void fn_2_47AFC(void) {
    s32 i;
    for (i = 0; i < 13; i++) {
    }
}

// .text:0x000478F4 size:0x208 mapped:0x80686988
void initMenuPreviewSlots(void) {
    s32 i;

    allocMenuModelData();
    allocMenuAnimBank();
    initActorArray(HUGE_ANIM_OBJECT_COUNT);
    allocHandItemSets(4);
    hugeAnimStruct._013C = initHandItemActorBuffers();
    for (i = 0; i < 4; i++) {
        hugeAnimStruct.poolObjects[i].actorSlot = i;
        hugeAnimStruct.objectPtrs[i] = NULL;
        hugeAnimStruct.slotOwner[i] = -1;
        hugeAnimStruct.poolObjects[i].player = -1;
    }
    for (i = 0; i < 9; i++) {
        ((s8 *)&hugeAnimStruct._2D7A[5])[i] = -1;
    }
    resetSelectionSlots();
}

// .text:0x000477C0 size:0x134 mapped:0x80686854
void allocMenuModelData(void) {
    u32 maxSize = 0;
    u32 size;
    s32 index;
    s32 i;
    u8 *pool;
    u8 *next;

    /* Retail advances 19 descriptors per character, past the end of the local descriptor list. */
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        index = i * CAPTAIN_SELECT_MODEL_FILES_PER_CHARACTER;
        size = CharacterCaptainSelectModelFiles_text42BE8[index].flagsAndSize & 0x0FFFFFFF;
        if (maxSize < size) {
            maxSize = size;
        }
    }
    maxSize = OSRoundUp32B(maxSize);
    pool = _OSAllocFromHeap(0x20, maxSize * 4);
    hugeAnimStruct.modelData = pool;
    next = pool;
    for (i = 0; i < 4; i++) {
        hugeAnimStruct.poolObjects[i].modelData = next;
        next += maxSize;
    }
}

// .text:0x0004777C size:0x44 mapped:0x80686810
void freeMenuModelData(void) {
    void *obj = hugeAnimStruct.modelData;
    if (obj != NULL) {
        freeMemoryBlock(obj);
        hugeAnimStruct.modelData = NULL;
    }
}

// .text:0x00047540 size:0x23C mapped:0x806865D4
void allocMenuAnimBank(void) {
    u32 max2;
    u32 max1;
    u32 max3;
    u32 max0;
    s32 i;
    u32 size;
    u8 *buf;

    max1 = 0;
    max0 = 0;
    max3 = 0;
    max2 = 0;

    for (i = 0; i < 4; i++) {
        size = CharacterCaptainSelectModelFiles_text42BE8[i * CAPTAIN_SELECT_MODEL_FILES_PER_CHARACTER + 4].flagsAndSize & 0x0FFFFFFF;
        if (max2 < size) {
            max2 = size;
        }
        size = CharacterCaptainSelectModelFiles_text42BE8[i * CAPTAIN_SELECT_MODEL_FILES_PER_CHARACTER + 3].flagsAndSize & 0x0FFFFFFF;
        if (max1 < size) {
            max1 = size;
        }
        size = CharacterCaptainSelectModelFiles_text42BE8[i * CAPTAIN_SELECT_MODEL_FILES_PER_CHARACTER + 5].flagsAndSize & 0x0FFFFFFF;
        if (max3 < size) {
            max3 = size;
        }
        size = CharacterCaptainSelectModelFiles_text42BE8[i * CAPTAIN_SELECT_MODEL_FILES_PER_CHARACTER + 2].flagsAndSize & 0x0FFFFFFF;
        if (max0 < size) {
            max0 = size;
        }
    }

    hugeAnimStruct._2C94[1] = max2 = OSRoundUp32B(max2);
    hugeAnimStruct._2C94[0] = max1 = OSRoundUp32B(max1);
    hugeAnimStruct._2C94[2] = max3 = OSRoundUp32B(max3);
    hugeAnimStruct._2C90 = max0 = OSRoundUp32B(max0);
    buf = _OSAllocFromHeap(0x20, (max2 + max1 + max3 + max0) * 4);
    hugeAnimStruct.animBank = buf;
    for (i = 0; i < 4; i++) {
        hugeAnimStruct._2CEC[i * 5] = (s32)buf;
        buf += max2;
        hugeAnimStruct._2CEC[i * 5 + 1] = (s32)buf;
        buf += max1;
        hugeAnimStruct._2CEC[i * 5 + 2] = (s32)buf;
        buf += max3;
        hugeAnimStruct._2CEC[i * 5 + 3] = (s32)buf;
        buf += max0;
        hugeAnimStruct.poolObjects[i].banks[0] = 0;
        hugeAnimStruct.poolObjects[i].banks[3] = 0;
        hugeAnimStruct.poolObjects[i].banks[4] = 0;
        hugeAnimStruct.poolObjects[i].banks[1] = 0;
        hugeAnimStruct.poolObjects[i].banks[2] = 0;
    }
}

// .text:0x000474FC size:0x44 mapped:0x80686590
void freeMenuAnimBank(void) {
    void *obj = hugeAnimStruct.animBank;
    if (obj != NULL) {
        freeMemoryBlock(obj);
        hugeAnimStruct.animBank = NULL;
    }
}

// .text:0x000474F8 size:0x4 mapped:0x8068658C
void fn_2_474F8(void) {
    return;
}

enum {
    CURSOR_WRAP = 1,
    PAGE_WRAP = 2,
    PAGE_ALLOW_PARTIAL = 4,
    PAGE_LOCKED = 8,
    CURSOR_SILENT = 0x10
};

// .text:0x000472C4 size:0x234 mapped:0x80686358
void menuList_movePage(s16 *cursor, s16 *page, s16 count, s16 pageSize, s16 flags) {
    s16 lastPage;
    s16 lastPageSize;
    s16 step;
    int offset;

    if (count == 0) {
        return;
    }
    if ((pageSize == 0) | (count < pageSize)) {
        pageSize = count;
    }
    if (count % pageSize != 0) {
        lastPageSize = count % pageSize;
    } else {
        lastPageSize = pageSize;
    }
    if (flags & PAGE_ALLOW_PARTIAL) {
        lastPage = count - lastPageSize;
    } else {
        lastPage = count - pageSize;
    }
    switch (g_PadInput[menuWork->activePort].rep) {
    case PAD_TRIGGER_R:
    case PAD_BUTTON_DOWN:
        if (!(flags & PAGE_LOCKED) && page != NULL && count > pageSize) {
            step = pageSize - *page % pageSize;
            offset = *page;
            if (offset == lastPage) {
                if (flags & PAGE_WRAP) {
                    *page = 0;
                } else {
                    *page = lastPage;
                    return;
                }
            } else {
                offset = (s16)(offset + step);
                *page = offset;
                if (offset > lastPage) {
                    *page = lastPage;
                }
            }
            *cursor = 0;
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
        }
        break;
    case PAD_TRIGGER_L:
    case PAD_BUTTON_UP:
        if (!(flags & PAGE_LOCKED) && page != NULL && count > pageSize) {
            step = *page % pageSize;
            if (step == 0) {
                step = pageSize;
            }
            if (*page <= 0) {
                if (flags & PAGE_WRAP) {
                    *page = lastPage;
                    *cursor = 0;
                    sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
                }
            } else {
                *page -= step;
                *cursor = 0;
                sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
            }
        }
        break;
    }
}

// .text:0x00046D94 size:0x530 mapped:0x80685E28
void menuList_moveCursor(s16 *cursor, s16 *page, s16 count, s16 pageSize, u32 flags) {
    s16 lastPage;
    s16 lastPageSize;
    s16 step;

    if (count == 0) {
        return;
    }
    if ((pageSize == 0) | (count < pageSize)) {
        pageSize = count;
    }
    if (count % pageSize != 0) {
        lastPageSize = count % pageSize;
    } else {
        lastPageSize = pageSize;
    }
    if (flags & PAGE_ALLOW_PARTIAL) {
        lastPage = count - lastPageSize;
    } else {
        lastPage = count - pageSize;
    }
    switch (g_PadInput[menuWork->activePort].rep) {
    case PAD_BUTTON_UP:
        if (page != NULL) {
            if (--*cursor < 0) {
                if (*page != 0) {
                    (*page)--;
                    if (!(flags & CURSOR_SILENT)) {
                        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
                    }
                } else if (flags & CURSOR_WRAP) {
                    if (flags & PAGE_ALLOW_PARTIAL) {
                        *cursor = lastPageSize - 1;
                    } else {
                        *cursor = pageSize - 1;
                    }
                    *page = lastPage;
                    if (!(flags & CURSOR_SILENT)) {
                        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
                    }
                    break;
                }
                (*cursor)++;
            } else if (!(flags & CURSOR_SILENT)) {
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
            }
        } else {
            if (--*cursor < 0) {
                if (flags & CURSOR_WRAP) {
                    *cursor = count - 1;
                    if (!(flags & CURSOR_SILENT)) {
                        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
                    }
                } else {
                    (*cursor)++;
                }
            } else if (!(flags & CURSOR_SILENT)) {
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
            }
        }
        break;
    case PAD_BUTTON_DOWN:
        if (page != NULL) {
            if (*cursor + *page >= count - 1) {
                if (*page < lastPage) {
                    (*page)++;
                    (*cursor)--;
                } else if (flags & CURSOR_WRAP) {
                    *cursor = 0;
                    *page = 0;
                } else {
                    break;
                }
                if (!(flags & CURSOR_SILENT)) {
                    sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
                }
            } else if (*cursor >= pageSize - 1) {
                if (*page < lastPage) {
                    (*page)++;
                } else if (flags & CURSOR_WRAP) {
                    *cursor = 0;
                    *page = 0;
                } else {
                    break;
                }
                if (!(flags & CURSOR_SILENT)) {
                    sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
                }
            } else {
                (*cursor)++;
                if (!(flags & CURSOR_SILENT)) {
                    sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
                }
            }
        } else {
            if (++*cursor >= count) {
                if (flags & CURSOR_WRAP) {
                    *cursor = 0;
                } else {
                    (*cursor)--;
                    break;
                }
            }
            if (!(flags & CURSOR_SILENT)) {
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
            }
        }
        break;
    case PAD_TRIGGER_R:
        if (!(flags & PAGE_LOCKED) && page != NULL && count > pageSize) {
            int offset = *page;

            step = pageSize - offset % pageSize;
            if (offset == lastPage) {
                if (flags & PAGE_WRAP) {
                    *page = 0;
                } else {
                    *page = lastPage;
                    return;
                }
            } else {
                offset = (s16)(offset + step);
                *page = offset;
                if (offset > lastPage) {
                    *page = lastPage;
                }
            }
            *cursor = 0;
            if (!(flags & CURSOR_SILENT)) {
                sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
            }
        }
        break;
    case PAD_TRIGGER_L:
        if (!(flags & PAGE_LOCKED) && page != NULL && count > pageSize) {
            step = *page % pageSize;
            if (step == 0) {
                step = pageSize;
            }
            if (*page <= 0) {
                if (flags & PAGE_WRAP) {
                    *page = lastPage;
                    *cursor = 0;
                    if (!(flags & CURSOR_SILENT)) {
                        sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
                    }
                }
            } else {
                *page -= step;
                *cursor = 0;
                if (!(flags & CURSOR_SILENT)) {
                    sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, 0);
                }
            }
        }
        break;
    }
}

// .text:0x00046D34 size:0x60 mapped:0x80685DC8
void challenge_addCoins(s32 delta) {
    addCoins(delta);
}

// .text:0x00046D00 size:0x34 mapped:0x80685D94
BOOL challenge_isBowserCampaignComplete(void) {
    if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER && challengeState->stage >= 6) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x00046C88 size:0x78 mapped:0x80685D1C
void challengeMap_spawnActorBurst(s32 actor) {
    Vec v;
    mapActor_getNearbyHost(MAP_ACTOR_PLAYER);
    mapActor_getPos(actor, &v);
    PSVECScale(&v, 2.0f, &v);
    *challengeParticleBurst = effectTexture;
    spawnParticleRing(&v, challengeParticleBurst);
}
