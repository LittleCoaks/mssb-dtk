#ifndef __GAME_HUD_HUD_SCOREBOARD_H_
#define __GAME_HUD_HUD_SCOREBOARD_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

typedef struct HudEventTiming {
    /*0x0*/ s16 elementIndex;
    /*0x2*/ s16 frameThreshold;
    /*0x4*/ s16 holdFrames;
    /*0x6*/ s16 yOffset;
} HudEventTiming; // size 0x8

// Frame of a team's port icon when the team is CPU-controlled. The port icon frames come before it: one per
// controller port, so the offset is PAD_MAX_CONTROLLERS (4).
#define TEAM_PORT_ICON_CPU_FRAME_OFFSET 4

typedef struct PauseOptionLayout {
    /* 0x00 */ u16 panelElement;
    /* 0x02 */ u16 labelElement;
    /* 0x04 */ u16 readyFrame;
    /* 0x06 */ u16 anchors[7];
} PauseOptionLayout;

typedef struct PauseOptionSet {
    /* 0x00 */ u16 rows;
    /* 0x02 */ u16 labelFrame;
    /* 0x04 */ u16 icons[7];
} PauseOptionSet;

extern PauseOptionLayout pauseOptionLayouts[];
extern PauseOptionSet pauseOptionSets[];
extern u8 pauseOptionExitFrames[][7];

void ballLandingMarker_update(void);
void ballLandingMarker_init(void);
void replayPendingHud_update(void);
void replayPendingHud_init(void);
void replayHud_update(void);
void replayHud_init(void);
void upcomingBattersHud_update(void);
void upcomingBattersHud_init(void);
void scoreboardHud_update(void);
void manageScoreboardGraphic(void);
struct HudDigitScene;
void scoreTicker_update(struct HudDigitScene* scene);
void homeRunScoreTicker_update(void);
void homeRunScoreTicker_init(void);
struct HudScene;
void updateRBIScoreDigits(struct HudScene* scene);
void graphics_ShowScoreUpdateOnRBI_ongoing(void);
void graphics_ShowScoreUpdateOnRBI_initial(void);
void endOfGameHud_update(void);
void endOfGameHud_init(void);
void teamLogosHud_update(void);
void teamLogosHud_init(void);
void championshipHud_update(void);
void championshipHud_init(void);
void scoutMissionProgress_update(void);
void scoutMissionProgress_init(void);
void scoutMissionBanner_update(void);
void scoutMissionBanner_init(void);
void scoutMissionStart_update(void);
void scoutMissionStart_init(void);
void scoutMissionCountdown_update(void);
void scoutMissionCountdown_init(void);
void scoutMissionIntro_update(void);
void scoutMissionIntro_init(void);
void starChanceVsHud_update(void);
void starChanceVsHud_init(void);
void HUD_ongoingStarChance(void);
void HUD_initStarChance(void);
void offscreenFielderIndicator_update(void);
void offscreenFielderIndicator_init(void);
void drawDiamondMiniMap_ongoing(void);
void drawDiamondMiniMap_init(void);
void toyfield_hud_turns_diamondMap(void);
void inGameEventBanner_update(void);
void inGameEventBanner_init(void);

extern UIRecordDescriptor toyFieldBallResultBannerRecords[];
extern s16 toyFieldBallResultBannerElements[];
extern UIRecordDescriptor toyFieldMiniMapRecords[];
extern UIRecordDescriptor toyFieldCoinsX2Records[];
extern UIRecordDescriptor toyFieldRunsScoredBannerRecords[];
extern u16 toyFieldRunsScoredBannerElements[];
extern UIRecordDescriptor toyFieldTurnEndBannerRecords[];
extern UIRecordDescriptor toyFieldOffScreenCharacterRecords[];
extern u16 offScreenArrowFrames[8];
extern UIRecordDescriptor minigameHudEventBannerRecords[];
extern u16 minigameHudEventBannerElements[];
extern UIRecordDescriptor minigameHudBannerRecords[];
extern u16 minigameHudBannerElements[];
extern UIRecordDescriptor minigameHudSelectInfoRecords[];
extern u16 minigameHudSelectInfoGameFrames[][2];
extern u16 minigameHudSelectInfoPracticeFrames[][2];
extern UIRecordDescriptor minigameHudCharSelectRecords[];
extern u16 minigameHudCharSelectElement[];
extern u16 minigameHudCharSelectFrame[];
extern u8 characterVariantIconFrames[];
extern u16 minigameHudCharSelectChallengeElements[];
extern UIRecordDescriptor minigameHudExtraOpponentRecords[];
extern u16 minigameHudExtraOpponentFrames[][2];
extern u8 minigameHudExtraOpponentAnchors[][8];

typedef struct MinigameDifficultyRecords {
    UIRecordDescriptor records[7];
    u8 tail[8];
} MinigameDifficultyRecords;
extern MinigameDifficultyRecords minigameHudDifficultyRecords;
extern UIRecordDescriptor minigameHudChallengeDifficultyRecords[];
extern u8 charSelect_handednessIconFrames[];
extern UIRecordDescriptor minigameHudSelectMenuRecords[];
extern u16 minigameHudSelectMenuFrames[];
extern u16 minigameHudSelectMenuGameElements[];
extern UIRecordDescriptor minigameHudResultBannerRecords[];
extern u16 minigameHudResultBannerElements[];
extern UIRecordDescriptor minigameHudHelpRecords[];
extern u16 minigameHudHelpGameElements[8][5];
extern s8 minigameHelpPageIDs[8][3][5];
extern u16 minigameHudHelpParticipantElements[];
extern UIRecordDescriptor minigameHudPauseHelpBannerRecords[];
extern u16 minigameHudPauseHelpBannerElements[][2];
extern UIRecordDescriptor practiceMenu_typeIcons_uiRecords[];
extern u16 practiceMenu_typeIconFrames[];
extern u16 practiceMenu_typeTitleElements[];
extern UIRecordDescriptor practiceMenu_charSelect_uiRecords[];
extern UIRecordDescriptor practiceMenu_subMenu_uiRecords[];
extern s16 practiceMenu_subMenuTextIds[][4];
extern UIRecordDescriptor practiceInstruction_uiRecords[];
extern u16 practiceInstruction_diagramElements[];
extern UIRecordDescriptor practiceGoalHud_uiRecords[];
extern UIRecordDescriptor practiceCompleteBanner_uiRecords[];
extern UIRecordDescriptor practiceGuidedMessage_uiRecords[];
extern HudEventTiming hudEventTimings[25];
extern UIRecordDescriptor ballStrikeOutHudRecords[];
extern UIRecordDescriptor scoreInningHudRecords[];
extern UIRecordDescriptor starGaugeHudRecords[2][51];
extern u16 characterClassIconFrames[];
extern u16 starGaugeIconFrames[];
extern u8 moonShotStarDrainFrames[];
extern UIRecordDescriptor pitchChargeGaugeHudRecords[];
extern UIRecordDescriptor chargeGaugeHudRecords[];
extern UIRecordDescriptor onBaseChemLinksRecords[];
extern UIRecordDescriptor outsIndicatorRecords[];
extern s16 offScreenCharacterBounds[8];
extern UIRecordDescriptor pauseOptionListRecords[];
extern UIRecordDescriptor pauseSubPanelRecords[];
extern UIRecordDescriptor pausePageIndicatorRecords[];
extern u16 pausePageIndicatorFrames[][3];
extern UIRecordDescriptor pauseControlsMenuRecords[];
extern u16 controlOptionLabelFrames[8];
extern u8 teamLogoElements[][2];

#endif // !__GAME_HUD_HUD_SCOREBOARD_H_
