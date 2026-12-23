#ifndef __MENUS_CHALLENGE_CHALLENGE_STAR_MISSIONS_H_
#define __MENUS_CHALLENGE_CHALLENGE_STAR_MISSIONS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "main/graphics/graphic.h"
#include "game/match_setup/match_loading.h"
#include "main/effects/dust.h"

// Element of the saved-lineup style sort in sortEntriesByKey.
typedef struct _SortEntry {
    /*0x0*/ s32 key;
    /*0x4*/ s32 value;
} SortEntry; // size: 0x8

void challenge_showMinigameAndCoinMissions(void);
void challenge_showRecruitAndCaptainMissions(void);
void challenge_showSecretMapMissions(void);
void challenge_showMissionsByStarCountSkipShown(void);
void challenge_showDifficultyAndLineupMissions(void);
void challenge_showMissionsByStarCount(void);
void challenge_checkCoinMissions(void);
void challenge_checkEventResultMissions(void);
void challenge_checkClearMissions(void);
void challenge_checkShopPurchaseMissions(void);
void challenge_checkStarItemMissions(void);
void challenge_checkPlayedWithoutKoopaGreen(void);
BOOL challenge_isInSavedLineup(int charID);
BOOL challenge_lineupHasMarioAndLuigi(void);
BOOL challenge_lineupHasFiveToads(void);
void sortEntriesByKey(SortEntry *entries);
void challenge_buildEndingTeamLists(void);
int countCharacterStarMissions(int charIdx);

extern Vec menuActorScale;
extern Vec menuActorScaleUnbounded;
extern MatchFileDescriptor CharacterCaptainSelectModelFiles_text42BE8[NUM_CHOOSABLE_CHARACTERS];
extern DrawCallbackNode menuDebugGridCallbacks[2];
extern u16 fontGlyphWidths[2];
extern MatchFileDescriptor challengeMapTexturesFileDescriptorChallengeScript;
extern MatchFileDescriptor menuBarsFileDescriptor;
extern MatchFileDescriptor stadiumPreviewsFileDescriptor;
extern MatchFileDescriptor ChallengeTexFiles[7];
extern MatchFileDescriptor menuFontFileDescriptor;
extern Vec menuPreviewRotation;
extern Vec menuPreviewPrevPos;
extern Vec menuPreviewStickRotation;
extern Vec menuPreviewStickPrevPos;
extern ParticleBurstParams *challengeParticleBurst;

#endif // !__MENUS_CHALLENGE_CHALLENGE_STAR_MISSIONS_H_
