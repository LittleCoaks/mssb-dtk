#ifndef __GAME_HUD_HUD_SCOREBOARD_H_
#define __GAME_HUD_HUD_SCOREBOARD_H_

#include "mssbTypes.h"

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

#endif // !__GAME_HUD_HUD_SCOREBOARD_H_
