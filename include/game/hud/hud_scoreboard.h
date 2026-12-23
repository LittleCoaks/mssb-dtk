#ifndef __GAME_HUD_HUD_SCOREBOARD_H_
#define __GAME_HUD_HUD_SCOREBOARD_H_

#include "mssbTypes.h"
#include "game/hud/match_hud_state.h"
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
extern HudEventTiming hudEventTimings[HUD_BANNER_COUNT];
// The rows of ballStrikeOutHudRecords. The lights are rows 1 to 7.
enum {
    REC_BSO_STRIKE_1 = 1,
    REC_BSO_STRIKE_2 = 2,
    REC_BSO_BALL_1 = 3,
    REC_BSO_BALL_2 = 4,
    REC_BSO_BALL_3 = 5,
    REC_BSO_OUT_1 = 6,   // rows 6 and 7 are hidden when the outs are hidden
    REC_BSO_OUT_2 = 7,
};
extern UIRecordDescriptor ballStrikeOutHudRecords[];
// The rows of scoreInningHudRecords. Rows 0, 1, 2, 4 and 16 are not named.
enum {
    REC_SCORE_INNING_SUFFIX = 3,        // the ordinal suffix of the inning number
    REC_SCORE_LOGO_TEAM_0 = 5,          // team logos, from g_GameLogic.logo
    REC_SCORE_LOGO_TEAM_1 = 6,
    REC_SCORE_INNING_ONE_DIGIT = 7,     // the inning number under ten
    REC_SCORE_INNING_ONES = 8,          // from ten on: the ones digit
    REC_SCORE_INNING_TENS = 9,          // from ten on: the tens digit
    REC_SCORE_TEAM_0_ONE_DIGIT = 10,    // g_Scores.scores[0] under ten
    REC_SCORE_TEAM_0_ONES = 11,         // g_Scores.scores[0] from ten on: the ones digit
    REC_SCORE_TEAM_0_TENS = 12,         // ... and the tens digit
    REC_SCORE_TEAM_1_ONE_DIGIT = 13,    // g_Scores.scores[1] under ten
    REC_SCORE_TEAM_1_ONES = 14,         // g_Scores.scores[1] from ten on: the ones digit
    REC_SCORE_TEAM_1_TENS = 15,         // ... and the tens digit
};
extern UIRecordDescriptor scoreInningHudRecords[];
// The rows of starGaugeHudRecords. Both hands use the same rows. "Fielding" is the team in the field.
enum {
    REC_STAR_GAUGE_FIELDING_STAR_ICON = 3,   // the captain star icon of the fielding pitcher
    REC_STAR_GAUGE_BATTING_STAR_ICON = 4,
    REC_STAR_GAUGE_NEXT_BATTER = 6,          // portrait of the batter after the current one
    REC_STAR_GAUGE_FIELDING_PITCHER = 9,     // portrait
    REC_STAR_GAUGE_BATTER = 10,              // portrait
    REC_STAR_GAUGE_FIELDING_CLASS = 13,      // class icon
    REC_STAR_GAUGE_BATTING_CLASS = 14,
    REC_STAR_GAUGE_FIELDING_PORT = 15,       // the team port icon
    REC_STAR_GAUGE_BATTING_PORT = 16,
    REC_STAR_GAUGE_CHEM_LINKS = 17,          // chem links of the batter; children 18 and 19
    REC_STAR_GAUGE_VS_MATCHUP = 21,          // shown for the matchup against the pitcher
    REC_STAR_GAUGE_STAR_CHANCE = 22,         // shown during a star chance
    REC_STAR_GAUGE_FIELDING_STARS = 0x22,    // five rows: the fielding team stars
    REC_STAR_GAUGE_BATTING_STARS = 0x27,     // five rows: the batting team stars
    REC_STAR_GAUGE_GAIN_BANNER = 44,         // a team gains a star
    REC_STAR_GAUGE_GAIN_TEXT = 45,           // its text, moved to the team's side
    REC_STAR_GAUGE_LOSE_BANNER = 46,         // a team loses a star
    REC_STAR_GAUGE_LOSE_TEXT = 47,
    REC_STAR_GAUGE_FIELDING_SUPERSTAR = 48,  // shown when the pitcher is a superstar
    REC_STAR_GAUGE_BATTING_SUPERSTAR = 49,   // shown when the batter is a superstar
};
extern UIRecordDescriptor starGaugeHudRecords[2][51];
extern u16 characterClassIconFrames[];
extern u16 starGaugeIconFrames[];
extern u8 moonShotStarDrainFrames[];
// The rows of pitchChargeGaugeHudRecords
enum {
    REC_PITCH_CHARGE_PERFECT = 2,      // plays forward on a perfect charge
    REC_PITCH_CHARGE_FILL = 3,         // frame: the charge so far
    REC_PITCH_CHARGE_BURST = 6,        // shown on a slider or perfect charge
    REC_PITCH_CHARGE_BURST_ANIM = 7,   // child of the burst
};
extern UIRecordDescriptor pitchChargeGaugeHudRecords[];
// The rows of chargeGaugeHudRecords
enum {
    REC_CHARGE_GAUGE_BAR = 2,          // the charge bar: its element changes on the way down
    REC_CHARGE_GAUGE_FILL = 3,         // frame: the charge so far, or full
    REC_CHARGE_GAUGE_BURST = 6,        // shown while a swing is charged
    REC_CHARGE_GAUGE_BURST_ANIM = 7,   // child of the burst
};
extern UIRecordDescriptor chargeGaugeHudRecords[];
// The rows of onBaseChemLinksRecords. Each link is shown while its base has a runner.
enum {
    REC_CHEM_LINKS_GROUP = 0,
    REC_CHEM_LINKS_THIRD_BASE = 1,
    REC_CHEM_LINKS_SECOND_BASE = 2,
    REC_CHEM_LINKS_FIRST_BASE = 3,
};
extern UIRecordDescriptor onBaseChemLinksRecords[];
extern UIRecordDescriptor outsIndicatorRecords[];
extern s16 offScreenCharacterBounds[8];
// The rows of pauseOptionListRecords. Row 0 is not named.
enum {
    REC_PAUSE_OPTION_PANEL = 1,        // the panel behind the options; its element comes from pauseOptionLayouts
    REC_PAUSE_OPTION_LABEL = 2,        // the label of the list, with the frame from pauseOptionSets
    REC_PAUSE_OPTION_ROWS = 3,         // seven rows, one per option
};
extern UIRecordDescriptor pauseOptionListRecords[];
// The row of pauseSubPanelRecords
enum {
    REC_PAUSE_SUB_PANEL = 0,
};
extern UIRecordDescriptor pauseSubPanelRecords[];
// The rows of pausePageIndicatorRecords
enum {
    REC_PAUSE_PAGE_FADE = 0,           // fades the indicator in and out
    REC_PAUSE_PAGE_DOTS = 1,           // the dots, with the frame from pausePageIndicatorFrames
};
extern UIRecordDescriptor pausePageIndicatorRecords[];
extern u16 pausePageIndicatorFrames[][3];
// The rows of pauseControlsMenuRecords. Each team has four options: a label row that plays on the cursor and a toggle row.
enum {
    REC_PAUSE_CONTROLS_PORT_TEAM_0 = 4,
    REC_PAUSE_CONTROLS_PORT_TEAM_1 = 28,
    REC_PAUSE_CONTROLS_CAPTAIN_TEAM_0 = 26,  // captain portrait, frame from Static_Stats_Tables.captainSelectedID
    REC_PAUSE_CONTROLS_CAPTAIN_TEAM_1 = 50,
    REC_PAUSE_CONTROLS_OPTION_TEAM_0 = 5,    // four rows: the option labels
    REC_PAUSE_CONTROLS_OPTION_TEAM_1 = 29,
    REC_PAUSE_CONTROLS_TOGGLE_TEAM_0 = 9,    // four rows: the on and off switches
    REC_PAUSE_CONTROLS_TOGGLE_TEAM_1 = 33,
};
extern UIRecordDescriptor pauseControlsMenuRecords[];
extern u16 controlOptionLabelFrames[8];
extern u8 teamLogoElements[][2];

#endif // !__GAME_HUD_HUD_SCOREBOARD_H_
