#define SQRT2_LINKAGE static
#include "game/hud/hud_scoreboard.h"
#include "main/frontend/menu_header.h"
#include "game/challenge/scout_state.h"
#include "game/UnknownHomes_Game.h"
#include "game/sound/m_sound.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "musyx/musyx.h"
#include "game/camera/camera.h"
#include "game/hud/match_hud_state.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x8003649c.h"
#include "main/ui/File_0x800363d8.h"
#include "main/system/scene_task_list.h"
#include "game/minigame/toy_field_hud.h"
#include "game/stadium/stadium_framework.h"
#define REP_HEADER_DATA_FN getRepHeaderData_hudScoreboard
#include "header_rep_data.h"
#include "game/match_setup/pause_menu.h"

extern MenuNumber menuNumber;

// The scene node's view of its record span in graphicsRelatedArray plus the
// small per-node state words the scoreboard functions keep at +0x18..+0x20.
typedef struct HudScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 frameCount;
    /*0x1A*/ union {
        u16 holdFrames; // frames the element has been held on screen
        u16 rowCount;   // scout mission progress: characters listed
    };
    /*0x1C*/ union {
        struct {
            u16 eventId; // row of hudEventTimings
            u16 phase;   // 0 playing in, 1 held, 2 playing out
        };
        u16 missionId;      // scout mission banner: the SCOUT_MISSION it was opened for
        u16 openReason;     // scout mission progress: 0 match, 1 star chance VS screen, 2 mission success
        u16 markerShown[3]; // ball landing marker: which of its three records are playing
    };
} HudScene;

// Why a scout mission progress panel is open, in HudScene.openReason.
typedef enum _SCOUT_PROGRESS_REASON {
    SCOUT_PROGRESS_REASON_MATCH,
    SCOUT_PROGRESS_REASON_STAR_CHANCE_VS,
    SCOUT_PROGRESS_REASON_MISSION_SUCCESS
} SCOUT_PROGRESS_REASON;

typedef struct HudEventTiming {
    /*0x0*/ s16 elementIndex;
    /*0x2*/ s16 frameThreshold;
    /*0x4*/ s16 holdFrames;
    /*0x6*/ s16 yOffset;
} HudEventTiming; // size 0x8

// The phase of an event banner, in HudScene.phase.
typedef enum _EVENT_BANNER_PHASE {
    EVENT_BANNER_PHASE_PLAYING_IN,
    EVENT_BANNER_PHASE_HOLD,
    EVENT_BANNER_PHASE_PLAYING_OUT
} EVENT_BANNER_PHASE;


// Largest score the HUD shows (two digits).
#define HUD_SCORE_MAX 99
// Sound effects played with the event banners.
#define SFX_HUD_OUT 0x15C
#define SFX_HUD_SAFE 0x15D
#define SFX_HUD_SIDE_OVER 0x165
#define SFX_HUD_STRIKE 0x15A
#define SFX_HUD_BALL 0x15B
#define SFX_HUD_WALK 0x162
#define SFX_HUD_HIT_BY_PITCH 0x163
#define SFX_HUD_GAME_START 0x15E
#define SFX_HUD_PAUSED 0x15F
#define SFX_HUD_STAR_CHANCE 0x1A9
#define SFX_HUD_GAME_END 0x160
#define SFX_HUD_FOUL 0x164
#define SFX_HUD_FAIR 0x166
#define SFX_HUD_INFIELD_FLY 0x167

UIRecordDescriptor toyFieldBasesMiniMapRecords[] = {
    { 0x0, US_JP(0xA1, 0x9B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA4, 0x9E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA3, 0x9D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA3, 0x9D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA3, 0x9D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, UI_NO_PARENT, 0xE, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor toyFieldBallResultBannerRecords[] = {
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0xE, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

s16 toyFieldBallResultBannerElements[] = {
    -1, -1, -1, 50, 48, 49, -1, -1,
    -1, -1, -1, -1, -1, 0,
};

UIRecordDescriptor toyFieldMiniMapRecords[] = {
    { 0x0, US_JP(0x49, 0x47), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x48, 0x46), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor toyFieldCoinsX2Records[] = {
    { 0x0, 0x7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0xE, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor toyFieldRunsScoredBannerRecords[] = {
    { 0x0, 0x27, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0xE, 0.0f, 0, 1, 0 },
    { 0x0, 0x23, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0xE, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 toyFieldRunsScoredBannerElements[] = {
    0x23, 0x24, 0x25, 0x26,
};

UIRecordDescriptor toyFieldTurnEndBannerRecords[] = {
    { 0x0, 0x3C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0xE, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor toyFieldOffScreenCharacterRecords[] = {
    { 0x0, US_JP(0x16B, 0x16D), { 100.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x8, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x16B, 0x16D), { 200.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x8, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x16B, 0x16D), { 300.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x8, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x16C, 0x16E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x3, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0x16C, 0x16E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 1, 0x3, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0x16C, 0x16E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 2, 0x3, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0x16D, 0x16F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x16D, 0x16F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 1, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x16D, 0x16F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 2, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 1, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 2, 0x1, 0.0f, 0, 1, 2 },
    { UI_DESC_END },
};

u16 offScreenArrowFrames[8] = {
    0x3, 0x2, 0x0, 0x4, 0x6, 0x1, 0x5, 0x7,
};

UIRecordDescriptor minigameHudEventBannerRecords[] = {
    { 0x0, US_JP(0xFB, 0xFA), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x4, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudEventBannerElements[] = {
    0x0, US_JP(0xFB, 0xFA), US_JP(0xFD, 0xFC), US_JP(0xFC, 0xFB), US_JP(0x13B, 0x13D), 0x0,
};

UIRecordDescriptor minigameHudBannerRecords[] = {
    { 0x0, EU_US_JP(0x12E, 0x12D, 0x129), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x16, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x124, 0x123, 0x11F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x16, 0, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x12E, 0x12D, 0x129), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x16, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x124, 0x123, 0x11F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x16, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x12F, 0x12E, 0x12A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x15, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudBannerElements[] = {
    EU_US_JP(0x12A, 0x129, 0x125), EU_US_JP(0x125, 0x124, 0x120), EU_US_JP(0x127, 0x126, 0x122), EU_US_JP(0x12B, 0x12A, 0x126), EU_US_JP(0x125, 0x124, 0x120), 0x0,
};

UIRecordDescriptor minigameHudSelectInfoRecords[] = {
    { 0x0, 0x63, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x62, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x61, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x5E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 2, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x5B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 2, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x2E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x37, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 5, 0xB, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudSelectInfoGameFrames[][2] = {
    {
        0x7, 0x7,
    },
    {
        0x0, 0x0,
    },
    {
        0x1, 0x1,
    },
    {
        0x2, 0x2,
    },
    {
        0x4, 0x4,
    },
    {
        0x3, 0x3,
    },
    {
        0x5, 0x5,
    },
    {
        0x6, 0x6,
    },
};

u16 minigameHudSelectInfoPracticeFrames[][2] = {
    {
        0x1, 0x1,
    },
    {
        0x2, 0x2,
    },
    {
        0x4, 0x4,
    },
    {
        0x3, 0x3,
    },
    {
        0x0, 0x0,
    },
};

UIRecordDescriptor minigameHudCharSelectRecords[] = {
    { 0x0, 0x46, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x13, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 5, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 6, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 7, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 8, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x46, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 18, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 19, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 20, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 21, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 26, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 27, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 28, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 29, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x3E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 34, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x3E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 35, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x3E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 36, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x3E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 37, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x50, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x50, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x50, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x50, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x53, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x53, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x53, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x53, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 17, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x4F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 42, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x4F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 43, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x4F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 44, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x4F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 45, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x52, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x52, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x52, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x52, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x51, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 54, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x51, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 55, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x51, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 56, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x51, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 57, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x82, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 46, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x82, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 47, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x82, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 48, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x82, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 49, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x39, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 17, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 67, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 67, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 67, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 67, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x41, 0x3F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudCharSelectElement[] = {
    0x46,
};

u16 minigameHudCharSelectFrame[] = {
    0xE,
};

u8 characterVariantIconFrames[] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x4, 0x1, 0x0,
    0x0, 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x1,
    0x2, 0x3, 0x4, 0x6, 0x1, 0x4, 0x0, 0x0,
    0x0, 0x2, 0x1, 0x3, 0x0, 0x0, 0x2, 0x1,
    0x4, 0x0, 0x0, 0x4, 0x1, 0x2, 0x0, 0x0,
    0x2, 0x1, 0x4, 0x3, 0x0, 0x0, 0x4, 0x1,
    US_JP(0x2, 0x6), 0x0, 0x0, 0x0,
};

u16 minigameHudCharSelectChallengeElements[] = {
    US_JP(0x47, 0x45), US_JP(0x41, 0x3F), US_JP(0x42, 0x40), US_JP(0x43, 0x41), US_JP(0x45, 0x43), US_JP(0x44, 0x42), US_JP(0x46, 0x44), 0x0,
};

UIRecordDescriptor minigameHudExtraOpponentRecords[] = {
    { 0x0, 0x34, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x33, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x31, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x2E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x2E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x2E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x2E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudExtraOpponentFrames[][2] = {
    {
        0x16, 0x1C,
    },
    {
        0x16, 0x1C,
    },
};

u8 minigameHudExtraOpponentAnchors[][8] = {
    {
        0x8, 0x7, 0x6, 0x5, 0x4, 0x3, 0x2, 0x1,
    },
    {
        0x6, 0x5, 0x4, 0x0, 0x3, 0x2, 0x1, 0x0,
    },
};

struct {
    UIRecordDescriptor records[7];
    u8 tail[8];
} minigameHudDifficultyRecords = {
    {
        { 0x0, 0x6C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
        { 0x0, 0x6A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
        { 0x0, 0x69, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 3 },
        { 0x0, 0x69, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 2 },
        { 0x0, 0x69, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 1 },
        { 0x0, 0x69, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
        { UI_DESC_END },
    },
    { 0x2, 0x1, 0x0, 0x0, 0x3, 0x2, 0x1, 0x0 },
};

UIRecordDescriptor minigameHudChallengeDifficultyRecords[] = {
    { 0x0, 0x6C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x68, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x65, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x66, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x67, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
    { 0x0, 0x46, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x14, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x13, 0, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x46, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x6, 5, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x6, 5, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x6, 5, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x6, 5, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 10, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 11, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 12, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 13, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 18, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 19, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 20, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 21, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x42, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 26, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 27, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 28, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x41, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 29, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x39, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 5, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 5, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 35, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 35, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 35, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 35, 0x9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u8 charSelect_handednessIconFrames[] = {
    0x0, 0x1, 0x2, 0x3,
};

UIRecordDescriptor minigameHudSelectMenuRecords[] = {
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 1, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 2, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 3, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 4, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 5, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 6, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 7, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 8, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 9, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 10, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 11, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 12, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x37, 0x35), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 13, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x139, 0x138, 0x134), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x138, 0x137, 0x133), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 21, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x137, 0x136, 0x132), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 21, 0x1, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

u16 minigameHudSelectMenuFrames[] = {
    0x0, 0xA, 0x14, 0x1E, 0x28, 0x32, 0x3C, 0x0,
    0x0, US_JP(0x3F, 0x3D), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x8, 0xFF, 0x300, 0x0, 0x0, 0x0, 0x1, 0x0,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x7, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x3,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x7, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x4,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x7, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x5,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x6, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x6,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x7, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x2,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x7, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x1,
    0x0, US_JP(0x37, 0x35), 0x0, 0x0, 0x0, 0x0, 0xFFFF, 0xFFFF,
    0x7, 0x0, 0x300, 0x0, 0x0, 0x0, 0x1, 0x0,
    0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
};

u16 minigameHudSelectMenuGameElements[] = {
    US_JP(0x3E, 0x3C), US_JP(0x37, 0x35), US_JP(0x38, 0x36), US_JP(0x39, 0x37), US_JP(0x3B, 0x39), US_JP(0x3A, 0x38), US_JP(0x3C, 0x3A), US_JP(0x3D, 0x3B),
};

UIRecordDescriptor minigameHudResultBannerRecords[] = {
    { 0x0, US_JP(0xDF, 0xDD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x5, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xDF, 0xDD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x5, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xDF, 0xDD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x5, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xDF, 0xDD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x5, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudResultBannerElements[] = {
    US_JP(0xDF, 0xDD), US_JP(0xE6, 0xE4), US_JP(0xE2, 0xE0), US_JP(0xE1, 0xDF), US_JP(0xE3, 0xE1), US_JP(0xE5, 0xE3), US_JP(0xE4, 0xE2), US_JP(0xE0, 0xDE),
    US_JP(0xFF, 0xFE), US_JP(0xFE, 0xFD), US_JP(0x100, 0x0FF), 0x0,
};

UIRecordDescriptor minigameHudHelpRecords[] = {
    { 0x0, EU_US_JP(0x139, 0x138, 0x134), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x138, 0x137, 0x133), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x137, 0x136, 0x132), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x11, 0.0f, 0, 1, 0 },
    { 0x0, 0x7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 3, 0x11, 0.0f, 0, 1, 0 },
    { 0x0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 3, 0x11, 0.0f, 0, 1, 0 },
    { 0x0, 0xBA, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x11, 0.0f, 0, 1, 0 },
    { 0x0, 0x5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 9, 0x3, 0.0f, 0, 1, 3 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 9, 0x3, 0.0f, 0, 1, 2 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 9, 0x3, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 9, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 10, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 11, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 12, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 13, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 10, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 11, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 12, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 13, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, 0x6, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 10, 0x3, 0.0f, 0, 1, 2 },
    { 0x0, 0x6, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 11, 0x3, 0.0f, 0, 1, 2 },
    { 0x0, 0x6, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 12, 0x3, 0.0f, 0, 1, 2 },
    { 0x0, 0x6, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 13, 0x3, 0.0f, 0, 1, 2 },
    { 0x0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x15, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 26, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0xF6, 0xF5, 0xF1), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0xF5, 0xF4, 0xF0), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 28, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0xF7, 0xF6, 0xF2), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 28, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0xF4, 0xF3, 0xEF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 28, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0xF2, 0xF1, 0xED), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 31, 0x1, 0.0f, 0, 1, 4 },
    { 0x0, EU_US_JP(0xF2, 0xF1, 0xED), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 31, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0xF2, 0xF1, 0xED), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 31, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0xF2, 0xF1, 0xED), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 31, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0xF2, 0xF1, 0xED), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 31, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0xA, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 37, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0xE, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 37, 0x3, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 39, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 37, 0x3, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudHelpGameElements[8][5] = {
    {
        0x9, 0x8, 0x0, 0x0, 0xA,
    },
    {
        0x8, 0x7, 0xA, 0xB, 0x9,
    },
    {
        0x8, 0x7, 0xA, 0xB, 0x9,
    },
    {
        0x8, 0x7, 0xA, 0xB, 0x9,
    },
    {
        0x8, 0x7, 0xA, 0xB, 0x9,
    },
    {
        0x8, 0x7, 0xA, 0xB, 0x9,
    },
    {
        0x8, 0x7, 0xA, 0xB, 0x9,
    },
    {
        0x6, 0x5, 0x8, 0x9, 0x7,
    },
};

s8 minigameHelpPageIDs[8][3][5] = {
    {
        {
            0, 1, 2, -1, -1,
        },
        {
            0, 1, 2, -1, -1,
        },
        {
            0, 1, 2, -1, -1,
        },
    },
    {
        {
            0, 3, -1, -1, -1,
        },
        {
            1, 3, -1, -1, -1,
        },
        {
            2, 4, -1, -1, -1,
        },
    },
    {
        {
            0, 3, -1, -1, -1,
        },
        {
            1, 4, -1, -1, -1,
        },
        {
            2, 3, -1, -1, -1,
        },
    },
    {
        {
            0, 3, -1, -1, -1,
        },
        {
            1, 3, -1, -1, -1,
        },
        {
            2, 4, -1, -1, -1,
        },
    },
    {
        {
            0, 3, -1, -1, -1,
        },
        {
            1, 3, -1, -1, -1,
        },
        {
            2, 3, -1, -1, -1,
        },
    },
    {
        {
            0, 3, -1, -1, -1,
        },
        {
            1, 3, -1, -1, -1,
        },
        {
            2, 3, -1, -1, -1,
        },
    },
    {
        {
            0, 3, -1, -1, -1,
        },
        {
            1, 3, -1, -1, -1,
        },
        {
            2, 3, -1, -1, -1,
        },
    },
    {
        {
            0, 1, -1, -1, -1,
        },
        {
            0, 1, -1, -1, -1,
        },
        {
            0, 1, -1, -1, -1,
        },
    },
};

u16 minigameHudHelpParticipantElements[] = {
    0x2, 0x3, 0x4, 0x5,
};

UIRecordDescriptor minigameHudPauseHelpBannerRecords[] = {
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x2, UI_NO_PARENT, 0x11, 0.0f, 0, 1, 0 },
    { 0x0, 0x0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x2, 0, 0x11, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 minigameHudPauseHelpBannerElements[][2] = {
    {
        0x1, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x0, EU_US_JP(0x124, 0x123, 0x11F),
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0xFFFF, 0xFFFF,
    },
    {
        0x16, 0xFF,
    },
    {
        0x100, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x0, EU_US_JP(0x12F, 0x12E, 0x12A),
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0xFFFF, 0xFFFF,
    },
    {
        0x115, 0xFF,
    },
    {
        0x100, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x1, 0x0,
    },
    {
        0x3, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
    {
        0x0, 0x0,
    },
};

UIRecordDescriptor practiceMenu_typeIcons_uiRecords[] = {
    { 0x0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 4 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 3 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 2 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 1, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 2, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 3, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 4, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 5, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 4 },
    { 0x0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 3 },
    { 0x0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 2 },
    { 0x0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x2, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0xB, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 practiceMenu_typeIconFrames[] = {
    0x1, 0x2, 0x4, 0x3, 0x0, 0x0,
};

u16 practiceMenu_typeTitleElements[] = {
    0x3, 0x4, 0x5, 0x6, 0x7, 0x0,
};

UIRecordDescriptor practiceMenu_charSelect_uiRecords[] = {
    { 0x0, 0x46, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x13, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x45, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x13, 0, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x46, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x47, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 2, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x48, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 2, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x49, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 4, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x44, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 2, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x43, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 6, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x50, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 2, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x53, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 2, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x4F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 8, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x52, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 2, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x51, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 11, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x82, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 9, 0x1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor practiceMenu_subMenu_uiRecords[] = {
    { 0x0, 0x74, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x73, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x76, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 11 },
    { 0x0, 0x76, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 10 },
    { 0x0, 0x76, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 9 },
    { 0x0, 0x76, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 8 },
    { 0x0, 0x75, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 1, 0x9, 0.0f, 0, 1, 3 },
    { 0x0, 0x75, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 1, 0x9, 0.0f, 0, 1, 2 },
    { 0x0, 0x75, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 1, 0x9, 0.0f, 0, 1, 1 },
    { 0x0, 0x75, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 1, 0x9, 0.0f, 0, 1, 0 },
    { 0x0, 0x71, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 7 },
    { 0x0, 0x71, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 6 },
    { 0x0, 0x71, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 5 },
    { 0x0, 0x71, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 1, 0x9, 0.0f, 0, 1, 4 },
    { 0x1, 0x72, { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x1, 0x72, { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x1, 0x72, { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { 0x1, 0x72, { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

s16 practiceMenu_subMenuTextIds[][4] = {
    {
        7, 8, 9, 10,
    },
    {
        11, 12, 13, 14,
    },
    {
        15, 16, 17, 18,
    },
    {
        19, 20, 21, 22,
    },
    {
        25, 26, 23, 24,
    },
};

UIRecordDescriptor practiceInstruction_uiRecords[] = {
    { 0x0, 0x3E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x36, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0xB, 0.0f, 0, 1, 4 },
    { 0x0, 0x23, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x33, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 0, 0xB, 0.0f, 0, 1, 2 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 0, 0xB, 0.0f, 0, 1, 3 },
    { 0x0, 0x20, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 5, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x3C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0xB, 0.0f, 0, 1, 5 },
    { 0x0, 0x25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x1, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x1, 0x31, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 0, 0xB, 0.0f, 0, 1, 2 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 11, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 11, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 11, 0xB, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 practiceInstruction_diagramElements[] = {
    0x0, 0x2A, 0x25, 0x27, 0x2B, 0x2D, 0x28, 0x26,
    0x29, 0x2C,
};

UIRecordDescriptor practiceGoalHud_uiRecords[] = {
    { 0x0, 0x3A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x38, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0xB, 0.0f, 0, 1, 4 },
    { 0x0, 0x39, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0xB, 0.0f, 0, 1, 3 },
    { 0x0, 0x39, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0xB, 0.0f, 0, 1, 2 },
    { 0x0, 0x39, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x39, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x34, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 2, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x34, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 3, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x34, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 4, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x34, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 5, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 2, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 3, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 4, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x3F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 5, 0xB, 0.0f, 0, 1, 1 },
    { 0x0, 0x20, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 10, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x20, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 11, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x20, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 12, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x20, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 13, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x31, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 2, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x31, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 3, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x31, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 4, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x31, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 5, 0xB, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor practiceCompleteBanner_uiRecords[] = {
    { 0x0, 0x35, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor practiceGuidedMessage_uiRecords[] = {
    { 0x0, 0x3E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x2F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, 0, 0xB, 0.0f, 0, 1, 0 },
    { 0x0, 0x36, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, 0, 0xB, 0.0f, 0, 1, 4 },
    { 0x0, 0x3C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, 0, 0xB, 0.0f, 0, 1, 5 },
    { 0x1, 0x30, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, UI_NO_PARENT, 0xB, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

HudEventTiming hudEventTimings[25] = {
    { -1, 0, 0, 0 },
    { US_JP(187, 181), 45, 10, -70 },
    { US_JP(223, 217), 11, 39, 0 },
    { US_JP(220, 214), US_JP(28, 18), 37, -70 },
    { US_JP(219, 213), 8, 47, -70 },
    { US_JP(186, 180), 0, 0, -40 },
    { US_JP(222, 216), 9, 46, 0 },
    { US_JP(218, 212), US_JP(70, 60), 55, 0 },
    { US_JP(252, 246), 12, 40, 0 },
    { US_JP(247, 241), 7, 48, 0 },
    { US_JP(249, 243), US_JP(8, 7), 48, 0 },
    { US_JP(248, 242), US_JP(31, 28), 27, 0 },
    { US_JP(251, 245), 0, 0, 0 },
    { US_JP(250, 244), 0, 0, 0 },
    { US_JP(254, 248), 0, 0, 0 },
    { US_JP(156, 150), 0, 0, 0 },
    { US_JP(253, 247), 12, 25, 0 },
    { US_JP(250, 244), 0, 0, 0 },
    { US_JP(187, 181), 45, 50, 0 },
    { -1, 0, 0, 0 },
    { US_JP(217, 211), US_JP(70, 60), 55, 0 },
    { 61, 71, 90, 0 },
    { US_JP(221, 215), US_JP(22, 13), 30, 0 },
    { US_JP(216, 210), US_JP(33, 28), 32, 0 },
    { US_JP(224, 218), 39, 21, 0 },
};

u16 homeRunBannerElements[10] = {
    US_JP(156, 150), US_JP(114, 112), US_JP(115, 113), US_JP(124, 122), US_JP(151, 143), US_JP(153, 147), US_JP(129, 127), US_JP(131, 129), US_JP(152, 144), 0,
};

UIRecordDescriptor hudEventBannerRecords[2] = {
    { 0x0, US_JP(0xFB, 0xF5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor ballLandingMarkerRecords[] = {
    { 0x0, 0x3, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor diamondMiniMapRecords[] = {
    { 0x0, US_JP(0xA1, 0x9B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA7, 0xA1), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA7, 0xA1), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA7, 0xA1), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA7, 0xA1), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 1, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 3, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 4, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA3, 0x9D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA3, 0x9D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA3, 0x9D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA6, 0xA0), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xA0, 0x9A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

f32 diamondMiniMapTransform[] = {
    556.0f, 102.0f, 2.29999995f, 2.29999995f, 1.27101526e-37f, 1.60161778e-37f, 1.27100517e-37f, 9.36725424e-38f,
};

UIRecordDescriptor offscreenFielderIndicatorRecords[] = {
    { 0x0, US_JP(0x10B, 0x105), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x9, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor ballStrikeOutHudRecords[] = {
    { 0x0, US_JP(0x105, 0x0FF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x106, 0x100), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor scoreInningHudRecords[] = {
    { 0x0, US_JP(0x114, 0x10E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x118, 0x112), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x11A, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x115, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x117, 0x111), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x5, 4, 0xF, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x5, 4, 0x10, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x111, 0x10B), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x111, 0x10B), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x111, 0x10B), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x113, 0x10D), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x113, 0x10D), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x113, 0x10D), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x113, 0x10D), { 0.0f, 0.0f }, 0xFFFFFF00, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x113, 0x10D), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x113, 0x10D), { 0.0f, 0.0f }, 0xFFFFFF00, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor starGaugeHudRecords[2][51] = {
    {
        { 0x0, 0x2C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x1C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x1A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 2 },
        { 0x0, 0x21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 8 },
        { 0x0, 0x21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 9 },
        { 0x0, 0x1E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 12 },
        { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 5, 0x1, 0.0f, 0, 1, 0 },
        { 0x0, 0x1D, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 15 },
        { 0x0, 0x1D, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 14 },
        { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 7, 0x1, 0.0f, 0, 1, 0 },
        { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 8, 0x1, 0.0f, 0, 1, 0 },
        { 0x0, 0x29, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 19 },
        { 0x0, 0x2B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 18 },
        { 0x0, 0x23, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 5 },
        { 0x0, 0x23, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 4 },
        { 0x0, 0x25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0x2, 0.0f, 0, 1, 23 },
        { 0x0, 0x25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0x2, 0.0f, 0, 1, 22 },
        { 0x0, 0x10, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 17, 0x2, 0.0f, 0, 1, 4 },
        { 0x0, 0x12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 17, 0x2, 0.0f, 0, 1, 5 },
        { 0x0, 0x1F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 26 },
        { 0x0, 0x24, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 28 },
        { 0x0, 0x26, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 30 },
        { 0x0, US_JP(0x2E, 0x2D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 14 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 13 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 12 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 11 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 10 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 4 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 3 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 2 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 1 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 14 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 13 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 12 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 11 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 10 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 4 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 3 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 2 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 1 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, US_JP(0x2F, 0x2E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x16, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 44, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, US_JP(0x2F, 0x2E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x16, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 46, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x27, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 0, 0x2, 0.0f, 0, 1, 33 },
        { 0x0, 0x27, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 0, 0x2, 0.0f, 0, 1, 32 },
        { UI_DESC_END },
    },
    {
        { 0x0, 0x2C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x1B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 1 },
        { 0x0, 0x19, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 3 },
        { 0x0, 0x21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 10 },
        { 0x0, 0x21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 11 },
        { 0x0, 0x1E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 13 },
        { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 5, 0x1, 0.0f, 0, 1, 0 },
        { 0x0, 0x1D, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 17 },
        { 0x0, 0x1D, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 16 },
        { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 7, 0x1, 0.0f, 0, 1, 0 },
        { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 8, 0x1, 0.0f, 0, 1, 0 },
        { 0x0, 0x29, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 21 },
        { 0x0, 0x2B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 20 },
        { 0x0, 0x23, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 7 },
        { 0x0, 0x23, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 6 },
        { 0x0, 0x25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0x2, 0.0f, 0, 1, 25 },
        { 0x0, 0x25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 0, 0x2, 0.0f, 0, 1, 24 },
        { 0x0, 0x10, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 17, 0x2, 0.0f, 0, 1, 6 },
        { 0x0, 0x12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 17, 0x2, 0.0f, 0, 1, 7 },
        { 0x0, 0x1F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 27 },
        { 0x0, 0x24, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 29 },
        { 0x0, 0x26, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 0, 0x2, 0.0f, 0, 1, 31 },
        { 0x0, US_JP(0x2E, 0x2D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 19 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 18 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 17 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 16 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 15 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 9 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 8 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 7 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 6 },
        { 0x0, 0x17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, 23, 0x2, 0.0f, 0, 1, 5 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 19 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 18 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 17 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 16 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 15 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 9 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 8 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 7 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 6 },
        { 0x0, 0x18, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 23, 0x2, 0.0f, 0, 1, 5 },
        { 0x0, US_JP(0x2F, 0x2E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x16, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 44, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, US_JP(0x2F, 0x2E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x16, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x7, 46, 0x2, 0.0f, 0, 1, 0 },
        { 0x0, 0x27, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 0, 0x2, 0.0f, 0, 1, 35 },
        { 0x0, 0x27, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x7, 0, 0x2, 0.0f, 0, 1, 34 },
        { UI_DESC_END },
    },
};

u16 characterClassIconFrames[] = {
    0x0, 0x1, 0x2, 0x3,
};

u16 starGaugeIconFrames[] = {
    0xC, 0x0, 0x6, 0x2, 0x8, 0x4, 0xA, 0x5,
    0xB, 0x3, 0x9, 0x1, 0x7, 0x0,
};

u8 moonShotStarDrainFrames[] = {
    0x11, 0x15, 0x1B, 0x23, 0x2D, 0x0, 0x0, 0x0,
};

UIRecordDescriptor pitchChargeGaugeHudRecords[] = {
    { 0x0, US_JP(0x4B, 0x4A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x47, 0x46), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x48, 0x47), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4A, 0x49), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4F, 0x4E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x46, 0x45), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4D, 0x4C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4C, 0x4B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 6, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor chargeGaugeHudRecords[] = {
    { 0x0, US_JP(0x4B, 0x4A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x47, 0x46), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x49, 0x48), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4A, 0x49), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4E, 0x4D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x46, 0x45), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4D, 0x4C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x4C, 0x4B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 6, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x50, 0x4F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, 0, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
    { 0x0, US_JP(0x108, 0x102), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor onBaseChemLinksRecords[] = {
    { 0x0, 0x10, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, 0x11, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, 0x12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 0, 0x2, 0.0f, 0, 1, 3 },
    { UI_DESC_END },
};

UIRecordDescriptor outsIndicatorRecords[] = {
    { 0x0, US_JP(0xD5, 0xCF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { 0x0, US_JP(0xD4, 0xCE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { 0x0, US_JP(0xD4, 0xCE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { UI_DESC_END },
};

s16 offScreenCharacterBounds[8] = {
    0, 56, 640, 584, 16, 64, 432, 384,
};

UIRecordDescriptor pauseOptionListRecords[] = {
    { 0x0, US_JP(0xD1, 0xCF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x2, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xDA, 0xD8), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x2, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0xBE, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x2, 1, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xCE, 0xCD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x2, 1, 0x1, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

UIRecordDescriptor pauseSubPanelRecords[] = {
    { 0x0, US_JP(0xD1, 0xCF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x8, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

PauseOptionLayout pauseOptionLayouts[] = {
    { US_JP(0xD6, 0xD4), 0xBF, 15, { 2, 1, 0, 0, 0, 0, 0 } },
    { US_JP(0xD5, 0xD3), 0xBE, 15, { 3, 2, 1, 0, 0, 0, 0 } },
    { US_JP(0xD7, 0xD5), 0xC0, 17, { 4, 3, 2, 1, 0, 0, 0 } },
    { US_JP(0xD8, 0xD6), 0xC0, 17, { 5, 4, 3, 2, 1, 0, 0 } },
    { US_JP(0xD9, 0xD7), 0xC1, 17, { 6, 5, 4, 3, 2, 1, 0 } },
    { US_JP(0xDA, 0xD8), 0xC2, 23, { 7, 6, 5, 4, 3, 2, 1 } },
};

PauseOptionSet pauseOptionSets[] = {
    { 5, 1, { 0, 4, 2, 5, 3, 0, 0 } },
    { 4, 1, { 0, 2, 5, 3, 0, 0, 0 } },
    { 7, 1, { 0, 30, 29, 4, 2, 5, 3 } },
    { 6, 1, { 0, 30, 29, 2, 5, 3, 0 } },
    { 5, 0, { 11, 8, 14, 12, 3, 0, 0 } },
    { 4, 0, { 11, 8, 12, 3, 0, 0, 0 } },
    { 5, 0, { 11, 8, 15, 12, 3, 0, 0 } },
    { 4, 2, { 14, 6, 12, 3, 0, 0, 0 } },
    { 3, 2, { 6, 12, 3, 0, 0, 0, 0 } },
    { 6, 0, { 0, 26, 7, 8, 9, 3, 0 } },
    { 5, 2, { 6, 13, 15, 9, 3, 0, 0 } },
    { 5, 2, { 27, 6, 15, 9, 3, 0, 0 } },
    { 4, 2, { 6, 15, 9, 3, 0, 0, 0 } },
    { 5, 0, { 0, 7, 8, 17, 3, 0, 0 } },
    { 3, 2, { 16, 17, 3, 0, 0, 0, 0 } },
    { 4, 2, { 6, 15, 17, 3, 0, 0, 0 } },
    { 4, 0, { 0, 7, 8, 18, 0, 0, 0 } },
    { 4, 1, { 0, 7, 8, 3, 0, 0, 0 } },
    { 3, 2, { 6, 15, 3, 0, 0, 0, 0 } },
};

u8 pauseOptionExitFrames[][7] = {
    { 6, 10, 0, 0, 0, 0, 0 },
    { 6, 8, 10, 0, 0, 0, 0 },
    { 6, 8, 10, 12, 0, 0, 0 },
    { 6, 8, 10, 12, 14, 0, 0 },
    { 6, 8, 10, 12, 14, 17, 0 },
    { 6, 8, 10, 12, 14, 17, 23 },
};

UIRecordDescriptor pausePageIndicatorRecords[] = {
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, UI_NO_PARENT, 0x13, 0.0f, 0, 1, 0 },
    { 0x0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 0, 0x13, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 pausePageIndicatorFrames[][3] = {
    {
        0x1, 0x0, 0x2,
    },
    {
        0x3, 0x0, 0x4,
    },
};

UIRecordDescriptor pauseControlsMenuRecords[] = {
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x16, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x11E, 0x11D, 0x119), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x115, 0x114, 0x110), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 2, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x11D, 0x11C, 0x118), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 2, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 3, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 13, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 14, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 15, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 16, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 13, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 14, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 15, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 16, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x113, 0x112, 0x10E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 2, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 25, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x115, 0x114, 0x110), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x11D, 0x11C, 0x118), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x114, 0x113, 0x10F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x116, 0x115, 0x111), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 3 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 2 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x11A, 0x119, 0x115), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 27, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 37, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 38, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 39, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x118, 0x117, 0x113), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 40, 0x1, 0.0f, 0, 1, 1 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 37, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 38, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 39, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x119, 0x118, 0x114), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 40, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, EU_US_JP(0x113, 0x112, 0x10E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 49, 0x1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 controlOptionLabelFrames[8] = {
    0x1, 0x0, 0x1, 0xE, 0x1, 0xE, 0x3, 0x2,
};

UIRecordDescriptor starChanceHudRecords[] = {
    { 0x0, US_JP(0x35, 0x34), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor starChanceVsHudRecords[] = {
    { 0x0, US_JP(0x9F, 0x99), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor scoutMissionIntroDescriptors[] = {
    { 0x0, US_JP(0x5B, 0x59), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x5C, 0x5A), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x65, 0x63), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x65, 0x63), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, 1, 0x2, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

u16 scoutMissionBannerFrames[] = {
    0x0, 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6,
    0x7, 0x8, 0x9, 0xA, 0xB, 0x0,
};

struct {
    UIRecordDescriptor records[2];
    u8 tail[28];
} scoutMissionCountdownDescriptors = {
    {
        { 0x0, US_JP(0x59, 0x57), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
        { UI_DESC_END },
    },
    { 0x6, 0xFF, 0xFF, 0xFF, 0xFF, 0x1, 0x2, 0xFF, 0xFF, 0xFF, 0x5, 0x6, 0x7, 0xFF, 0xFF, 0x0, 0x1, 0x2, 0x3, 0xFF, 0x4, 0x5, 0x6, 0x7, 0x8, 0x0, 0x0, 0x0 },
};

UIRecordDescriptor scoutMissionStartDescriptors[] = {
    { 0x0, US_JP(0x5D, 0x5B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x5E, 0x5C), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x65, 0x63), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, 1, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor scoutMissionBannerDescriptors[] = {
    { 0x0, US_JP(0x66, 0x64), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x67, 0x65), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x65, 0x63), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor scoutMissionProgressDescriptors[] = {
    { 0x0, US_JP(0x60, 0x5E), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x62, 0x60), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x61, 0x5F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 1, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0x61, 0x5F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 1, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0x61, 0x5F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 1, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0x61, 0x5F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 2, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 2, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 2, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 2, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 2, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 3, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 3, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 3, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 3, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 3, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 3, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 4, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 4, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 4, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 4, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 4, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 4, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 5, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 5, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 5, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 5, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 5, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0x5F, 0x5D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x3, 5, 0x2, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

u8 scoutMissionProgressRowBases[] = {
    0x6, 0xC, 0x12, 0x18,
};

UIRecordDescriptor teamLogosHudRecords[] = {
    { 0x0, US_JP(0xB7, 0xB1), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xB3, 0xAD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xB4, 0xAE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0xF, 0.0f, 0, 1, 0 },
    { 0x0, 0x0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 2, 0x10, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xB5, 0xAF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xB6, 0xB0), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor endOfGameRecords[] = {
    { 0x0, US_JP(0xE1, 0xDB), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xEC, 0xE6), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0xED, 0xE7), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0xF, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0xF, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0xF, 0.0f, 0, 1, 2 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 2, 0x10, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 2, 0x10, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 2, 0x10, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0xE5, 0xDF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 6 },
    { 0x0, US_JP(0xEB, 0xE5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 8 },
    { 0x0, US_JP(0xEB, 0xE5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 7 },
    { 0x0, US_JP(0xEB, 0xE5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, US_JP(0xEB, 0xE5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, US_JP(0xE7, 0xE1), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 9 },
    { 0x0, US_JP(0xB9, 0xB3), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xB9, 0xB3), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xE2, 0xDC), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 0, 0x2, 0.0f, 0, 1, 10 },
    { UI_DESC_END },
};

UIRecordDescriptor rbiScoreUpdateRecords[] = {
    { 0x0, US_JP(0xF5, 0xEF), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF3, 0xED), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0xF, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 1, 0x10, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF4, 0xEE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF4, 0xEE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF4, 0xEE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF4, 0xEE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF4, 0xEE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xF4, 0xEE), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor homeRunScoreTickerRecords[18] = {
    { 0x0, 0xE, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 0, 0xF, 0.0f, 0, 1, 1 },
    { 0x0, 0x1, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x5, 0, 0x10, 0.0f, 0, 1, 0 },
    { 0x0, 0xD, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0xF, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, 4, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, 4, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, 4, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, 4, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, 4, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x2, 0x5, 4, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 4, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 4, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 4, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 4, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 4, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, 0xC, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, 4, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor scoreboardRecords[29] = {
    { 0x0, US_JP(0xC6, 0xC0), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC1, 0xBB), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x7, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xD2, 0xCC), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 1, 0x2, 0.0f, 0, 1, 15 },
    { 0x0, US_JP(0xD2, 0xCC), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x6, 1, 0x2, 0.0f, 0, 1, 14 },
    { 0x0, 0x0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 2, 0xF, 0.0f, 0, 1, 0 },
    { 0x0, 0x0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x6, 3, 0x10, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 13 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 12 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 11 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 10 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 9 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 8 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 7 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 6 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 5 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 4 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 3 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 2 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 1 },
    { 0x0, US_JP(0xC3, 0xBD), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x6, 1, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 scoreboardOneDigitElements[2] = {US_JP(0xC2, 0xBC), US_JP(0xC3, 0xBD)};

u8 scoreboardColumnCloseFrames[12] = {
    0x5, 0x7, 0xB, 0x9, 0xD, 0x11, 0xF, 0x13, 0x15, 0x17, 0x19, 0x0,
};

u8 wideScoreboardAnchorSubs[24] = {
    0x17, 0x15, 0x14, 0x13, 0x12, 0x11, 0x10, 0xF,
    0xE, 0xD, 0xC, 0xB, 0x16, 0xA, 0x9, 0x8,
    0x7, 0x6, 0x5, 0x4, 0x3, 0x2, 0x1, 0x0,
};

UIRecordDescriptor upcomingBattersHudRecords[] = {
    { 0x0, US_JP(0x3E, 0x3D), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0xB, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x40, 0x3F), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x42, 0x41), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, US_JP(0x43, 0x42), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, 2, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, 3, 0x1, 0.0f, 0, 1, 0 },
    { 0x0, 0x83, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x0, 0x4, 4, 0x1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u16 upcomingBattersStadiumElements[] = {
    US_JP(0x41, 0x40), US_JP(0x42, 0x41), US_JP(0x41, 0x40), US_JP(0x42, 0x41), US_JP(0x41, 0x40), US_JP(0x42, 0x41),
};

UIRecordDescriptor replayPendingHudRecords[] = {
    { 0x0, US_JP(0xB1, 0xAB), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor replayHudRecords[] = {
    { 0x0, US_JP(0xB0, 0xAA), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x5, UI_NO_PARENT, 0x2, 0.0f, 0, 0, 0 },
    { 0x0, US_JP(0xB2, 0xAC), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x3, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor championshipHudRecords[] = {
    { 0x0, US_JP(0x6D, 0x6B), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x1, 0x4, UI_NO_PARENT, 0x2, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

u8 teamLogoElements[][2] = {
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
    {
        0x0, 0x1,
    },
};

extern u8 audioFileDescriptors[0x39C];

// The diamond minimap node: four per-base slots (base index + 10 * phase) on
// top of the usual frame counters.
typedef struct MiniMapScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 frameCount;
    /*0x1A*/ u16 phase;
    /*0x1C*/ u16 slots[4];
} MiniMapScene;

// The home-run score ticker node: the two team scores as currently drawn, and
// the two they are counting up to.
typedef struct HudDigitScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 frameCount;
    /*0x1A*/ u16 settled;
    /*0x1C*/ u16 counts[4]; // [0..1] shown, [2..3] target
} HudDigitScene;

#define SHOWN(scene, t) ((scene)->counts[(t)])
#define TARGET(scene, t) ((scene)->counts[2 + (t)])

#define REC(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
#define REC_PREV(scene, i) ((UIRecord*)(&graphicsRelatedArray[(scene)->firstHandle + (i)])[-1].object)
#define REC_PREV_AT(scene, i, off) ((UIRecord*)(&graphicsRelatedArray[(scene)->firstHandle + (i) + (off)])[-1].object)
#define REC_AT(scene, i, off) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i) + (off)].object)

static inline BOOL hudRecordFinished(UIRecord* rec) {
    return rec->animResult == UI_ANIM_ENDED ? TRUE : FALSE;
}

// .text:0x00096CA4 size:0x4A0 mapped:0x806D5D38
void inGameEventBanner_init(void) {
    int stadiumID;
    HudScene* scene = (HudScene*)currentDrawingItem;
    int elementIndex;
    s16 ourScore;
    s16 theirScore;
    int nearLead;

    if (g_HudEventQueue.currentEvent == HUD_BANNER_GAME_END && g_MatchHudState[MATCH_HUD_SCORE_POPUP] != 0) {
        return;
    }
    scene->eventId = g_HudEventQueue.currentEvent;
    elementIndex = hudEventTimings[scene->eventId].elementIndex;
    if (g_d_GameSettings.minigamesEnabled == 0 && (elementIndex == US_JP(0xBB, 0xB5) || elementIndex == US_JP(0xFD, 0xF7))) {
        if (++g_MatchHudState[MATCH_HUD_OUT_BANNERS] == 2) {
            scene->eventId = HUD_BANNER_DOUBLE_PLAY;
        }
        if (g_MatchHudState[MATCH_HUD_OUT_BANNERS] == 3) {
            scene->eventId = HUD_BANNER_TRIPLE_PLAY;
        }
        elementIndex = hudEventTimings[scene->eventId].elementIndex;
    }
    switch (g_HudEventQueue.currentEvent) {
    case HUD_BANNER_OUT:
        playSoundEffect(SFX_HUD_OUT);
        break;
    case HUD_BANNER_SAFE:
        playSoundEffect(SFX_HUD_SAFE);
        break;
    case HUD_BANNER_SIDE_OVER:
        playSoundEffect(SFX_HUD_SIDE_OVER);
        break;
    case HUD_BANNER_STRIKE:
        playSoundEffect(SFX_HUD_STRIKE);
        break;
    case HUD_BANNER_BALL:
        playSoundEffect(SFX_HUD_BALL);
        break;
    case HUD_BANNER_WALK:
        playSoundEffect(SFX_HUD_WALK);
        break;
    case HUD_BANNER_HIT_BY_PITCH:
        playSoundEffect(SFX_HUD_HIT_BY_PITCH);
        break;
    case HUD_BANNER_GAME_START:
        playSoundEffect(SFX_HUD_GAME_START);
        break;
    case 18:
        playSoundEffect(SFX_HUD_OUT);
        break;
    case HUD_BANNER_PAUSED:
        playSoundEffect(SFX_HUD_PAUSED);
        break;
    case HUD_BANNER_GAME_END:
    case HUD_BANNER_MERCY_END:
        playSoundEffect(SFX_HUD_GAME_END);
        break;
    case HUD_BANNER_FOUL:
        playSoundEffect(SFX_HUD_FOUL);
        break;
    case HUD_BANNER_FAIR:
        playSoundEffect(SFX_HUD_FAIR);
        break;
    case HUD_BANNER_INFIELD_FLY:
        playSoundEffect(SFX_HUD_INFIELD_FLY);
        break;
    case HUD_BANNER_TOY_FIELD_NEXT_TURN:
        if (audioFileDescriptors[0x398] == 1) {
            SND_VOICEID voice;

            stadiumID = g_d_GameSettings.StadiumID;
            voice = sndFXStartEx(stadiumHazardSoundIDBases[stadiumID] + 0x19,
                                 g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                                     ? toyFieldHazardSoundMix[0x32]
                                     : stadiumHazardSoundMix[stadiumID * HAZARD_SOUND_MIX_PER_STADIUM + 0x32],
                                 SOUND_PAN_CENTER, 0);
            sndFXCtrl(voice, 0x5B,
                      g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                          ? toyFieldHazardSoundMix[0x33]
                          : stadiumHazardSoundMix[stadiumID * HAZARD_SOUND_MIX_PER_STADIUM + 0x33]);
        }
        break;
    case HUD_BANNER_STRIKEOUT:
        playSoundEffect(SFX_HUD_STRIKE);
        break;
    case HUD_BANNER_BUNT_STRIKEOUT:
        playSoundEffect(SFX_HUD_FOUL);
        break;
    }
    hudEventBannerRecords[0].elementIndex = elementIndex;
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD && scene->eventId == HUD_BANNER_HOME_RUN) {
        nearLead = 0;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            hudEventBannerRecords[0].elementIndex =
                homeRunBannerElements[g_RunningLogic.nOffensivePlayersAtStartOfPlay - 1];
        } else {
            ourScore = g_Scores.battingTeamScoreAtStartOfPlay;
            theirScore = g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total;
            if (ourScore < theirScore && ourScore + g_RunningLogic.nOffensivePlayersAtStartOfPlay > theirScore) {
                nearLead = 1;
            }
            if (g_Scores.Inning >= g_Scores.inningLimit && g_Scores.halfInning != 0 &&
                ourScore + g_RunningLogic.nOffensivePlayersAtStartOfPlay > theirScore) {
                if (nearLead) {
                    if (g_RunningLogic.nOffensivePlayersAtStartOfPlay == 4) {
                        hudEventBannerRecords[0].elementIndex = homeRunBannerElements[8];
                    } else {
                        hudEventBannerRecords[0].elementIndex = homeRunBannerElements[7];
                    }
                } else {
                    hudEventBannerRecords[0].elementIndex = homeRunBannerElements[6];
                }
            } else if (nearLead) {
                if (g_RunningLogic.nOffensivePlayersAtStartOfPlay == 4) {
                    hudEventBannerRecords[0].elementIndex = homeRunBannerElements[5];
                } else {
                    hudEventBannerRecords[0].elementIndex = homeRunBannerElements[4];
                }
            } else {
                hudEventBannerRecords[0].elementIndex =
                    homeRunBannerElements[g_RunningLogic.nOffensivePlayersAtStartOfPlay - 1];
            }
        }
    }
    if (scene->eventId == HUD_BANNER_TOY_FIELD_NEXT_TURN) {
        hudEventBannerRecords[0].tag = 0xE;
    } else {
        hudEventBannerRecords[0].tag = 2;
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, hudEventBannerRecords);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        REC(scene, 0)->pos.y = hudEventTimings[scene->eventId].yOffset;
    }
    scene->frameCount = 0;
    scene->holdFrames = 0;
    scene->phase = EVENT_BANNER_PHASE_PLAYING_IN;
    currentDrawingItem->func = inGameEventBanner_update;
}

// .text:0x0009698C size:0x318 mapped:0x806D5A20
void inGameEventBanner_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (scene->frameCount < 0xFFFE) {
        scene->frameCount++;
    } else {
        scene->frameCount = 0xFFFF;
    }
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_Stats.replayInd != 0) {
        goto remove;
    }
    if (scene->eventId == HUD_BANNER_HOME_RUN) {
        if (REC(scene, 0)->animResult == UI_ANIM_ENDED) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                insertSceneTask(toyFieldHud_runsScoredBannerInit, 2);
            }
            goto remove;
        }
        if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
            g_GameLogic.gameStatus != GAME_STATUS_DEFAULT && g_GameLogic.gameStatus != GAME_STATUS_HOMERUN_LAP) {
            goto remove;
        }
    } else if (scene->phase == EVENT_BANNER_PHASE_PLAYING_OUT) {
        if (REC(scene, 0)->animResult == UI_ANIM_ENDED ||
            g_GameLogic.hudElementLoadingInd != 0) {
            goto remove;
        }
        if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
            g_GameLogic.gameStatus != GAME_STATUS_DEFAULT) {
            goto remove;
        }
    } else if (scene->phase == EVENT_BANNER_PHASE_HOLD) {
        if (g_GameLogic.hudElementLoadingInd != 0 ||
            (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
            g_GameLogic.gameStatus != GAME_STATUS_DEFAULT)) {
            goto remove;
        }
    }
    if (scene->phase == EVENT_BANNER_PHASE_PLAYING_IN) {
        if ((REC(scene, 0)->frame >> 16) >= (u32)hudEventTimings[scene->eventId].frameThreshold) {
            scene->phase = EVENT_BANNER_PHASE_HOLD;
            REC(scene, 0)->playMode = UI_PLAY_STOP;
        }
    } else if (scene->phase == EVENT_BANNER_PHASE_HOLD) {
        if (g_HudEventQueue.queue[0] != 0 || (g_d_GameSettings.exhibitionMatchInd == 0 && g_MatchHudState[MATCH_HUD_SCOUT_RESULT] != 0)) {
            REC(scene, 0)->playMode = UI_PLAY_FORWARD;
            scene->phase = EVENT_BANNER_PHASE_PLAYING_OUT;
        } else {
            if (scene->holdFrames < 0xFFFE) {
                scene->holdFrames++;
            } else {
                scene->holdFrames = 0xFFFF;
            }
            if (scene->holdFrames >= hudEventTimings[scene->eventId].holdFrames) {
                REC(scene, 0)->playMode = UI_PLAY_FORWARD;
                scene->phase = EVENT_BANNER_PHASE_PLAYING_OUT;
            }
        }
    }
    if (scene->eventId == HUD_BANNER_STRIKEOUT || scene->eventId == HUD_BANNER_BUNT_STRIKEOUT) {
        if (scene->frameCount == 0x23) {
            playSoundEffect(SFX_HUD_OUT);
        }
    }
    return;
// The exits above share this block. Moving the checks into an inline helper changes the code.
remove:
    g_HudEventQueue.currentEvent = HUD_BANNER_NONE;
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x00096914 size:0x78 mapped:0x806D59A8
void toyfield_hud_turns_diamondMap(void) {
    if (g_MatchHudState[MATCH_HUD_MINI_MAP_SHOWN] == 0 && g_GameLogic.hudElementLoadingInd != 0) {
        insertSceneTask(drawDiamondMiniMap_init, 2);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            insertSceneTask(toyFieldHud_turnCounterInit, 2);
        }
    }
}

// MiniMapScene.slots[] for the Toy Field diamond. A slot holds the base a runner is at (1 to 3, or
// BASE_HOME_SCORING). TOY_MINIMAP_SLOT_REACHED is added once that runner has reached its target base, so
// slot % TOY_MINIMAP_SLOT_REACHED gives the base again.
typedef enum _TOY_MINIMAP_SLOT {
    TOY_MINIMAP_SLOT_EMPTY = 9, // no runner was on this base at the start of the play
    TOY_MINIMAP_SLOT_REACHED = 10,
} TOY_MINIMAP_SLOT;

// .text:0x0009669C size:0x278 mapped:0x806D5730
void drawDiamondMiniMap_init(void) {
    MiniMapScene* scene = (MiniMapScene*)currentDrawingItem;
    int i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        addGraphicsElementToScene((DrawingSceneStruct*)scene, toyFieldBasesMiniMapRecords);
        for (i = 1; i < 4; i++) {
            if ((&g_Minigame.toyField_runnerOnHome)[i] != 0) {
                REC_AT(scene, 1, i)->flags |= UI_FLAG_VISIBLE;
                REC_AT(scene, 1, i)->playMode = UI_PLAY_STOP;
                scene->slots[i] = i;
            } else {
                scene->slots[i] = TOY_MINIMAP_SLOT_EMPTY;
            }
            REC_AT(scene, 1, i)->frame = (i - 1) << 16;
        }
        if (g_Minigame.toyField_basesLoadedTurns != 0) {
            REC(scene, 5)->flags |= UI_FLAG_VISIBLE;
        }
    } else {
        addGraphicsElementToScene((DrawingSceneStruct*)scene, diamondMiniMapRecords);
        for (i = 9; i < 12; i++) {
            REC(scene, i)->frame = (i - 9) << 16;
        }
        for (i = 0; i < 4; i++) {
            if (g_Runners[i].charID >= 0) {
                REC_AT(scene, 5, i)->frame = g_Runners[i].charID << 16;
            }
        }
    }
    g_MatchHudState[MATCH_HUD_MINI_MAP_SHOWN] = 1;
    scene->frameCount = 0;
    scene->phase = 0;
    scene->slots[0] = 0;
    currentDrawingItem->func = drawDiamondMiniMap_ongoing;
}

// .text:0x000959BC size:0xCE0 mapped:0x806D4A50
static inline void setMiniMapAlpha(MiniMapScene* scene, int alpha) {
    s32 i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        for (i = 1; i < 6; i++) {
            REC(scene, i)->rgba = (REC(scene, i)->rgba & ~0xFF) | alpha;
        }
    } else {
        for (i = 1; i < 14; i++) {
            REC(scene, i)->rgba = (REC(scene, i)->rgba & ~0xFF) | alpha;
        }
    }
}

void drawDiamondMiniMap_ongoing(void) {
    MiniMapScene* scene = (MiniMapScene*)currentDrawingItem;
    int bit;
    int i;
    int j;
    int phase;
    int alpha;
    BOOL anyReady;

    if (scene->frameCount < 0xFFFE) {
        scene->frameCount++;
    } else {
        scene->frameCount = 0xFFFF;
    }
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.tutorialState == TUTORIAL_STATE_LOADING ||
            g_Practice.completionMenuActive != 0) {
            goto remove;
        }
    }
    if (scene->phase != 0) {
        if (scene->phase < 0xFFFE) {
            scene->phase++;
        } else {
            scene->phase = 0xFFFF;
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        if (g_Minigame.framesSincePanelHit == 1) {
            anyReady = FALSE;
            for (i = 0; i < 4; i++) {
                if ((&g_Minigame.toyField_runnerBase0)[i] > i) {
                    anyReady = TRUE;
                }
            }
            if (anyReady) {
                scene->phase = 1;
            }
        }
        if (scene->phase != 0) {
            for (i = 0; i < 4; i++) {
                REC_AT(scene, 1, i)->flags &= ~UI_FLAG_VISIBLE;
            }
            phase = (scene->phase - 1) % 45;
            // In the records below, % NUM_BASES maps home plate (4) to 0, the first base record.
            if (phase == 0) {

                for (i = 0; i < 4; i++) {
                    int state = scene->slots[i] % TOY_MINIMAP_SLOT_REACHED;

                    if (state == BASE_HOME_SCORING) {
                        scene->slots[i] = TOY_MINIMAP_SLOT_REACHED + BASE_HOME_SCORING;
                    } else if (state < (&g_Minigame.toyField_runnerBase0)[i]) {
                        scene->slots[i]++;
                        REC(scene, scene->slots[i] % TOY_MINIMAP_SLOT_REACHED % NUM_BASES + 1)->flags |= UI_FLAG_VISIBLE;
                    } else if (state > 0 && state < BASE_HOME_SCORING && state == (&g_Minigame.toyField_runnerBase0)[i]) {
                        REC(scene, state % NUM_BASES + 1)->flags |= UI_FLAG_VISIBLE;
                        if (scene->slots[i] < TOY_MINIMAP_SLOT_REACHED) {
                            scene->slots[i] += TOY_MINIMAP_SLOT_REACHED;
                        }
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                u16 slot = scene->slots[i];
                bit = slot % TOY_MINIMAP_SLOT_REACHED % NUM_BASES + 1;


                if (slot <= (&g_Minigame.toyField_runnerBase0)[i]) {
                    if (bit == 1) {
                        REC(scene, bit)->flags |= UI_FLAG_VISIBLE;
                    } else if (phase <= 15 || phase > 30) {
                        REC(scene, bit)->flags |= UI_FLAG_VISIBLE;
                    }
                    g_Minigame._1925 |= 1 << (bit - 1);
                } else if (slot >= TOY_MINIMAP_SLOT_REACHED) {
                    g_Minigame._1925 |= 1 << (bit - 1);
                    REC(scene, bit)->flags |= UI_FLAG_VISIBLE;
                }
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            REC_AT(scene, 9, i)->flags &= ~UI_FLAG_VISIBLE;
        }
        for (i = 0; i < 4; i++) {
            InMemRunnerType* runner = &g_Runners[i];
            int idx = i + 1;
            int base;

            if (!(runner->runnerStatus == RUNNER_STATUS_ON_FIELD && g_BallsStrikesOuts.outs < OUTS_PER_HALF_INNING)) {
                REC(scene, idx)->flags &= ~UI_FLAG_VISIBLE;
            } else {
                if (i == 0) {
                    int sinceHit = g_Ball.framesSinceHit;

                    if (sinceHit >= 1) {
                        if (runner->runnerStatus == RUNNER_STATUS_ON_FIELD ||
                            runner->runnerStatus == RUNNER_STATUS_WALK_WHILE_STEALING) {
                            if (sinceHit < 16) {
                                REC(scene, idx)->rgba = (REC(scene, idx)->rgba & ~0xFF) | (sinceHit << 4);
                            } else {
                                REC(scene, idx)->rgba = (REC(scene, idx)->rgba & ~0xFF) | 0xFF;
                            }
                        }
                    } else {
                        REC(scene, idx)->flags &= ~UI_FLAG_VISIBLE;
                        continue;
                    }
                } else {
                    REC(scene, idx)->rgba = (REC(scene, idx)->rgba & ~0xFF) | 0xFF;
                }
                REC(scene, idx)->flags |= UI_FLAG_VISIBLE;
                {
                    f32 mapX = diamondMiniMapTransform[2] * runner->position.x;
                    f32 mapY = diamondMiniMapTransform[3] * -runner->position.z;

                    mapX += diamondMiniMapTransform[0];
                    mapY += diamondMiniMapTransform[1];
                    REC(scene, idx)->pos.x = mapX;
                    REC(scene, idx)->pos.y = mapY;
                }
                base = runner->currentBase;
                if (base >= BASE_FIRST && base <= BASE_THIRD) {
                    REC_PREV_AT(scene, 9, base)->flags |= UI_FLAG_VISIBLE;
                }
            }
        }
        REC(scene, 12)->flags &= ~UI_FLAG_VISIBLE;
        if (g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
            for (i = 1; i < 4; i++) {
                if (g_Runners[i].runnerStatus != RUNNER_STATUS_NONE && g_Runners[i].steal_forcedBaseToGoToOnWalk != STEAL_FORCED_BASE_NONE) {
                    REC(scene, 12)->flags |= UI_FLAG_VISIBLE;
                    for (j = i; j < 4; j++) {
                        if (g_Runners[j].stealingStatus == STEALING_STATUS_PERFECT_STEAL) {
                            break;
                        }
                    }
                    if (j < 4) {
                        REC(scene, 12)->elementIndex = US_JP(0xA2, 0x9C);
                    } else {
                        REC(scene, 12)->elementIndex = US_JP(0xA6, 0xA0);
                    }
                    break;
                }
            }
        }
        REC(scene, 13)->flags &= ~UI_FLAG_VISIBLE;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE &&
            g_GameLogic.teamIsCPU[g_GameLogic.teamBatting] == 0 &&
            g_GameLogic.autoRunningInd[g_GameLogic.battingTeamIsHome] != 0) {
            REC(scene, 13)->flags |= UI_FLAG_VISIBLE;
        }
    }
    if (scene->frameCount <= 0x10) {
        alpha = scene->frameCount << 4;
        if (alpha > 0xFF) {
            alpha = 0xFF;
        }
        setMiniMapAlpha(scene, alpha);
    }
    if (pauseControl.isPaused != 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        alpha = 0xF0 - (pauseControl.counter << 4);
        if (alpha <= 0) {
            goto remove;
        }
        setMiniMapAlpha(scene, alpha);
    }
    if (g_GameLogic.hudHiddenBetweenPlays != 0 || g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION ||
        g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME || g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
        goto remove;
    }
    return;
// The exits above share this block. Moving the checks into an inline helper changes the code.
remove:
    g_MatchHudState[MATCH_HUD_MINI_MAP_SHOWN] = 0;
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x00095970 size:0x4C mapped:0x806D4A04
void offscreenFielderIndicator_init(void) {
    addGraphicsElementToScene(currentDrawingItem, offscreenFielderIndicatorRecords);
    currentDrawingItem->func = offscreenFielderIndicator_update;
}

// .text:0x00095620 size:0x350 mapped:0x806D46B4
void offscreenFielderIndicator_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    s16 selected;
    InMemFielder* fielder;
    int x;
    int y;
    f32 screenX;
    f32 screenY;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_FIELDING ||
            g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BASERUNNING ||
            g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING ||
            g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING) {
            if (g_Practice.frames_sincePracticeCompleted != 0) {
                REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
                return;
            }
        } else {
            REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
            return;
        }
    }
    if (g_Stats.replayInd != 0) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else if (g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else if (g_GameLogic.teamIsCPU[g_GameLogic.teamFielding] != 0) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else if (g_GameLogic.teamAIInd[g_GameLogic.fieldingTeamIsHome] != 0 &&
               g_GameLogic.autoFielding[g_GameLogic.fieldingTeamIsHome] != 0) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else if (g_FieldingLogic.secondaryFielderActiveInd != 0) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else if ((selected = g_FieldingLogic.selectedFielder) < 0) {
        REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        fielder = &g_Fielders[selected];
        REC(scene, 0)->flags |= UI_FLAG_VISIBLE;
        screenY = -2.0f - fielder->actionYOffset;
        projectWorldToScreen(&x, &y, FALSE, fielder->pos.x, screenY, fielder->pos.z);
        screenX = x;
        screenY = y;
        REC(scene, 0)->pos.x = screenX;
        REC(scene, 0)->pos.y = screenY;
        REC(scene, 0)->rgba = (REC(scene, 0)->rgba & 0xFF) | 0xFFFFFF00;
    }
}

// .text:0x000955CC size:0x54 mapped:0x806D4660
void HUD_initStarChance(void) {
    addGraphicsElementToScene(currentDrawingItem, starChanceHudRecords);
    playSoundEffect(SFX_HUD_STAR_CHANCE);
    currentDrawingItem->func = HUD_ongoingStarChance;
}

// .text:0x00095568 size:0x64 mapped:0x806D45FC
void HUD_ongoingStarChance(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || REC(scene, 0)->animResult == UI_ANIM_ENDED) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x0009551C size:0x4C mapped:0x806D45B0
void starChanceVsHud_init(void) {
    addGraphicsElementToScene(currentDrawingItem, starChanceVsHudRecords);
    currentDrawingItem->func = starChanceVsHud_update;
}

// .text:0x000954C4 size:0x58 mapped:0x806D4558
void starChanceVsHud_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_STAR_CHANCE_VS) {
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x000953FC size:0xC8 mapped:0x806D4490
void scoutMissionIntro_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoutMissionIntroDescriptors);
    REC(scene, 2)->frame = scoutMissionBannerFrames[scoutState.scoutMissionID] << 16;
    REC(scene, 3)->frame = scoutMissionBannerFrames[scoutState.scoutMissionID] << 16;
    g_MatchHudState[MATCH_HUD_SCOUT_RESULT] = 0;
    g_MatchHudState[MATCH_HUD_SCOUT_MISSION] = 0;
    currentDrawingItem->func = scoutMissionIntro_update;
}

// .text:0x0009538C size:0x70 mapped:0x806D4420
void scoutMissionIntro_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_STAR_CHANCE_VS) {
        insertSceneTask(scoutMissionBanner_init, 2);
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x000952DC size:0xB0 mapped:0x806D4370
void scoutMissionCountdown_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_SCOUT_COUNTDOWN_SHOWN] != 0) {
        removeCurrentDrawingItem();
    } else {
        addGraphicsElementToScene((DrawingSceneStruct*)scene, scoutMissionCountdownDescriptors.records);
        if (scoutState.scoutResult == SCOUT_RESULT_FAILED) {
            REC(scene, 0)->elementIndex = US_JP(0x5A, 0x58);
        }
        g_MatchHudState[MATCH_HUD_SCOUT_COUNTDOWN_SHOWN] = 1;
        currentDrawingItem->func = scoutMissionCountdown_update;
    }
}

// .text:0x000951B4 size:0x128 mapped:0x806D4248
void scoutMissionCountdown_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        if (g_GameLogic.gameStatus == GAME_STATUS_HOMERUN_LAP) {
            REC(scene, 0)->playMode = UI_PLAY_FORWARD;
        }
        if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL || g_GameLogic.gameStatus == GAME_STATUS_HOMERUN_LAP) {
            return;
        }
    } else {
        if (g_HudEventQueue.currentEvent == HUD_BANNER_NONE || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
            REC(scene, 0)->playMode = UI_PLAY_FORWARD;
        }
        if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && scoutState.scoutCountdown != 0 &&
            (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL)) {
            return;
        }
    }
    g_MatchHudState[MATCH_HUD_SCOUT_RESULT] = 0;
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x00095124 size:0x90 mapped:0x806D41B8
void scoutMissionStart_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoutMissionStartDescriptors);
    REC(scene, 2)->frame = scoutMissionBannerFrames[scoutState.scoutMissionID] << 16;
    currentDrawingItem->func = scoutMissionStart_update;
}

// .text:0x00095098 size:0x8C mapped:0x806D412C
void scoutMissionStart_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || REC(scene, 0)->animResult == UI_ANIM_ENDED) {
        insertSceneTask(scoutMissionBanner_init, 2);
        g_MatchHudState[MATCH_HUD_SCOUT_MISSION] = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00095000 size:0x98 mapped:0x806D4094
void scoutMissionBanner_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoutMissionBannerDescriptors);
    REC(scene, 2)->frame = scoutMissionBannerFrames[scoutState.scoutMissionID] << 16;
    scene->missionId = scoutState.scoutMissionID;
    currentDrawingItem->func = scoutMissionBanner_update;
}

// .text:0x00094E68 size:0x198 mapped:0x806D3EFC
void scoutMissionBanner_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (!(g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 ||
          (scene->missionId != scoutState.scoutMissionID && scoutState.scoutResult != SCOUT_RESULT_SUCCEEDED) ||
          g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION ||
          (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION && scoutState.scoutResult != SCOUT_RESULT_PENDING) ||
          (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT && scoutState.scoutResult == SCOUT_RESULT_SUCCEEDED))) {
        if (g_Stats.replayInd != 0) {
            REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
            REC(scene, 1)->flags &= ~UI_FLAG_VISIBLE;
        } else if (g_GameLogic.gameStatus <= GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
            REC(scene, 0)->flags |= UI_FLAG_VISIBLE;
            REC(scene, 1)->flags |= UI_FLAG_VISIBLE;
        } else {
            REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
            REC(scene, 1)->flags &= ~UI_FLAG_VISIBLE;
        }
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00094BC4 size:0x2A4 mapped:0x806D3C58
void scoutMissionProgress_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    int i;
    int k;
    int shown;
    int achieved;

    if (g_MatchHudState[MATCH_HUD_SCOUT_RESULT] != 0) {
        scene->openReason = SCOUT_PROGRESS_REASON_MISSION_SUCCESS;
    } else if (g_GameLogic.gameStatus == GAME_STATUS_STAR_CHANCE_VS) {
        scene->openReason = SCOUT_PROGRESS_REASON_STAR_CHANCE_VS;
    } else {
        scene->openReason = SCOUT_PROGRESS_REASON_MATCH;
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoutMissionProgressDescriptors);
    for (i = 0, shown = 0; i < PLAYERS_PER_TEAM; i++) {
        if (scoutState.entries[i].active != 0) {
            int base = scoutMissionProgressRowBases[shown];

            REC(scene, base)->frame = scoutState.entries[i].trackerIdx << 16;
            for (k = 0; k < 5; k++) {
                int slot = base + k + 1;

                if (k >= scoutState.entries[i].max) {
                    REC(scene, slot)->flags &= ~UI_FLAG_VISIBLE;
                } else {
                    REC(scene, slot)->flags |= UI_FLAG_VISIBLE;
                    REC(scene, slot)->playMode = UI_PLAY_STOP;
                    REC(scene, slot)->frame = 0;
                    achieved = *(const s8*)&scoutState.entries[i].achieved;
                    if (k < achieved) {
                        REC(scene, slot)->frame = US_JP(1, 60) << 16;
                    } else if (k < scoutState.entries[i].amount + achieved) {
                        if (scene->openReason == SCOUT_PROGRESS_REASON_MISSION_SUCCESS) {
                            REC(scene, slot)->frame = 40 << 16;
                        } else {
                            REC(scene, slot)->frame = US_JP(60, 1) << 16;
                        }
                        REC(scene, slot)->playMode = UI_PLAY_FORWARD;
                    }
                }
            }
            shown++;
        }
    }
    if (shown < 0) {
        removeCurrentDrawingItem();
    } else {
        REC(scene, 1)->frame = (shown - 1) << 16;
        scene->rowCount = shown;
        currentDrawingItem->func = scoutMissionProgress_update;
    }
}

// .text:0x0009497C size:0x248 mapped:0x806D3A10
void scoutMissionProgress_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    int i;
    int k;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0) {
        if (g_HudEventQueue.currentEvent == HUD_BANNER_NONE || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
            REC(scene, 0)->playMode = UI_PLAY_FORWARD;
            REC(scene, 2)->playMode = UI_PLAY_FORWARD;
            REC(scene, 3)->playMode = UI_PLAY_FORWARD;
            REC(scene, 4)->playMode = UI_PLAY_FORWARD;
            REC(scene, 5)->playMode = UI_PLAY_FORWARD;
        }
        if (scene->openReason == SCOUT_PROGRESS_REASON_MISSION_SUCCESS) {
            if (g_MatchHudState[MATCH_HUD_SCOUT_RESULT] == 0) {
                goto remove;
            }
        } else if (scene->openReason != SCOUT_PROGRESS_REASON_MATCH) {
            if (g_GameLogic.gameStatus != GAME_STATUS_STAR_CHANCE_VS) {
                goto remove;
            }
        } else if (g_MatchHudState[MATCH_HUD_SCOUT_MISSION] == 0) {
            goto remove;
        }
        if (scene->openReason != SCOUT_PROGRESS_REASON_MISSION_SUCCESS) {
            for (i = 0; i < scene->rowCount; i++) {
                for (k = 1; k <= 5; k++) {
                    if ((graphicsRelatedArray[scoutMissionProgressRowBases[i] + k + scene->firstHandle].object->frame >> 16) > 40) {
                        graphicsRelatedArray[scoutMissionProgressRowBases[i] + k + scene->firstHandle].object->frame = US_JP(60, 1) << 16;
                    }
                }
            }
        }
        return;
    }
// The exits above share this block. Moving the checks into an inline helper changes the code.
remove:
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x00094930 size:0x4C mapped:0x806D39C4
void championshipHud_init(void) {
    addGraphicsElementToScene(currentDrawingItem, championshipHudRecords);
    currentDrawingItem->func = championshipHud_update;
}

// .text:0x000948B8 size:0x78 mapped:0x806D394C
void championshipHud_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_CHAMPIONSHIP || REC(scene, 0)->animResult == UI_ANIM_ENDED) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

static inline int teamIconFrame(int team) {
    return g_GameLogic.teamPort[team] + g_GameLogic.teamIsCPU[team] * TEAM_PORT_ICON_CPU_FRAME_OFFSET;
}

// .text:0x00094760 size:0x158 mapped:0x806D37F4
void teamLogosHud_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, teamLogosHudRecords);
    REC(scene, 3)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][0];
    REC(scene, 4)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][0];
    REC(scene, 3)->frame = g_GameLogic.logo[0].variationID << 16;
    REC(scene, 4)->frame = g_GameLogic.logo[1].variationID << 16;
    overrideUIPartTexture(scene, 5, 1, 0x25, teamIconFrame(g_GameLogic.homeTeamInd));
    overrideUIPartTexture(scene, 6, 1, 0x25, teamIconFrame(g_GameLogic.homeTeamInd ^ 1));
    currentDrawingItem->func = teamLogosHud_update;
}

// .text:0x00094708 size:0x58 mapped:0x806D379C
void teamLogosHud_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatusStep > 9) {
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x00094194 size:0x574 mapped:0x806D3228
void endOfGameHud_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    int i;
    int score;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, endOfGameRecords);
    if (g_Scores.scores[0].total == g_Scores.scores[1].total) {
        REC(scene, 9)->elementIndex = US_JP(0xE6, 0xE0);
    }
    if (g_GameLogic.winType != WIN_TYPE_5 && g_GameLogic.winType != WIN_TYPE_6) {
        REC(scene, 17)->flags &= ~UI_FLAG_VISIBLE;
    }
    for (i = 0; i < 3; i++) {
        REC_AT(scene, 3, i)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][1];
        REC_AT(scene, 6, i)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][1];
        REC_AT(scene, 3, i)->frame = g_GameLogic.logo[0].variationID << 16;
        REC_AT(scene, 6, i)->frame = g_GameLogic.logo[1].variationID << 16;
    }

    if (g_Scores.scores[0].total < 10) {
        REC(scene, 10)->flags &= ~UI_FLAG_VISIBLE;
        overrideUIPartTexture(scene, 0xB, 1, US_JP(0xF6, 0xF0), g_Scores.scores[0].total);
    } else {
        score = g_Scores.scores[0].total;
        if (score > HUD_SCORE_MAX) {
            score = HUD_SCORE_MAX;
        }
        overrideUIPartTexture(scene, 0xA, 1, US_JP(0xF6, 0xF0), score / 10);
        overrideUIPartTexture(scene, 0xB, 1, US_JP(0xF6, 0xF0), score % 10);
    }

    if (g_Scores.scores[1].total < 10) {
        if (g_GameLogic.winType == WIN_TYPE_3 || g_GameLogic.winType == WIN_TYPE_6) {
            overrideUIPartTexture(scene, 0xC, 1, US_JP(0xF6, 0xF0), g_Scores.scores[1].total);
            overrideUIPartTexture(scene, 0xD, 1, US_JP(0xF6, 0xF0), 10);
        } else {
            overrideUIPartTexture(scene, 0xC, 1, US_JP(0xF6, 0xF0), g_Scores.scores[1].total);
            REC(scene, 13)->flags &= ~UI_FLAG_VISIBLE;
        }
    } else {
        score = g_Scores.scores[1].total;
        if (score > HUD_SCORE_MAX) {
            score = HUD_SCORE_MAX;
        }
        overrideUIPartTexture(scene, 0xC, 1, US_JP(0xF6, 0xF0), score / 10);
        overrideUIPartTexture(scene, 0xD, 1, US_JP(0xF6, 0xF0), score % 10);
    }

    if (g_Scores.winnerCd == 0) {
        REC(scene, 1)->elementIndex = US_JP(0xEC, 0xE6);
        REC(scene, 2)->elementIndex = US_JP(0xE9, 0xE3);
        REC(scene, 15)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 4)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 5)->flags |= UI_FLAG_VISIBLE;
    } else if (g_Scores.winnerCd == 1) {
        REC(scene, 1)->elementIndex = US_JP(0xE8, 0xE2);
        REC(scene, 2)->elementIndex = US_JP(0xED, 0xE7);
        REC(scene, 16)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 7)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 8)->flags |= UI_FLAG_VISIBLE;
    } else {
        for (i = 10; i < 14; i++) {
            REC(scene, i)->elementIndex = US_JP(0xEA, 0xE4);
        }
        REC(scene, 1)->elementIndex = US_JP(0xE3, 0xDD);
        REC(scene, 2)->elementIndex = US_JP(0xE4, 0xDE);
        REC(scene, 14)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 15)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 16)->flags &= ~UI_FLAG_VISIBLE;
    }
    currentDrawingItem->func = endOfGameHud_update;
}

// .text:0x0009413C size:0x58 mapped:0x806D31D0
void endOfGameHud_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_END_OF_GAME) {
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x00093D5C size:0x3E0 mapped:0x806D2DF0
void graphics_ShowScoreUpdateOnRBI_initial(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, rbiScoreUpdateRecords);
    REC(scene, 2)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][1];
    REC(scene, 3)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][1];
    REC(scene, 2)->frame = g_GameLogic.logo[0].variationID << 16;
    REC(scene, 3)->frame = g_GameLogic.logo[1].variationID << 16;
    REC(scene, 4)->frame = 0 << 16;
    REC(scene, 5)->frame = 1 << 16;
    REC(scene, 6)->frame = 2 << 16;
    REC(scene, 7)->frame = 3 << 16;
    REC(scene, 8)->frame = 4 << 16;
    REC(scene, 9)->frame = 5 << 16;

    updateRBIScoreDigits(scene);
    g_MatchHudState[MATCH_HUD_SCORE_POPUP] = 1;
    scene->frameCount = 0;
    currentDrawingItem->func = graphics_ShowScoreUpdateOnRBI_ongoing;
}

// .text:0x00093960 size:0x3FC mapped:0x806D29F4
void graphics_ShowScoreUpdateOnRBI_ongoing(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_SCORE_POPUP] == 2) {
        g_MatchHudState[MATCH_HUD_SCORE_POPUP] = 1;
        scene->frameCount = 0;
    }
    if (scene->frameCount < 0xFFFE) {
        scene->frameCount++;
    } else {
        scene->frameCount = 0xFFFF;
    }
    if (!(g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION && g_GameLogic.gameStatusStep == 9) ||
        (g_GameLogic.gameStatus == GAME_STATUS_END_OF_GAME && g_GameLogic.gameStatusStep == 4) ||
        (g_GameLogic.gameStatus == GAME_STATUS_GAME_START_MOVIE && (g_GameLogic.gameStatusStep == 0xA || g_GameLogic.gameStatusStep == 0xB)) ||
        ((g_HudEventQueue.currentEvent == HUD_BANNER_GROUND_RULE_DOUBLE || g_HudEventQueue.currentEvent == HUD_BANNER_BALL_DEAD) && scene->frameCount > 30) ||
        g_GameLogic.gameStatus == GAME_STATUS_TRANSITION || g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_TO_MINIGAME_START ||
        (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && scene->frameCount > 90))) {
        updateRBIScoreDigits(scene);
    } else {
        g_MatchHudState[MATCH_HUD_SCORE_POPUP] = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00093688 size:0x2D8 mapped:0x806D271C
void updateRBIScoreDigits(HudScene* scene) {
    int score;

    if (g_Scores.scores[0].total >= 10) {
        score = g_Scores.scores[0].total;
        if (score >= HUD_SCORE_MAX) {
            score = HUD_SCORE_MAX;
        }
        REC(scene, 4)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 5)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 6)->flags |= UI_FLAG_VISIBLE;
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 5, 2, US_JP(0xF6, 0xF0), score / 10);
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 6, 3, US_JP(0xF6, 0xF0), score % 10);
    } else {
        REC(scene, 4)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 4, 1, US_JP(0xF6, 0xF0), g_Scores.scores[0].total);
    }

    score = g_Scores.scores[1].total;
    if (score >= 10) {
        if (score >= HUD_SCORE_MAX) {
            score = HUD_SCORE_MAX;
        }
        REC(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 8)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 9)->flags |= UI_FLAG_VISIBLE;
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 8, 5, US_JP(0xF6, 0xF0), score / 10);
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 9, 6, US_JP(0xF6, 0xF0), score % 10);
    } else {
        REC(scene, 7)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 8)->flags &= ~UI_FLAG_VISIBLE;
        REC(scene, 9)->flags &= ~UI_FLAG_VISIBLE;
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 7, 4, US_JP(0xF6, 0xF0), g_Scores.scores[1].total);
    }
}

// .text:0x00093544 size:0x144 mapped:0x806D25D8
void homeRunScoreTicker_init(void) {
    HudDigitScene* scene = (HudDigitScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, homeRunScoreTickerRecords);
    REC(scene, 1)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][1];
    REC(scene, 2)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][1];
    REC(scene, 1)->frame = g_GameLogic.logo[0].variationID << 16;
    REC(scene, 2)->frame = g_GameLogic.logo[1].variationID << 16;
    if (g_GameLogic.battingTeamIsHome == 0) {
        SHOWN(scene, 0) = g_Scores.battingTeamScoreAtStartOfPlay;
        SHOWN(scene, 1) = g_Scores.scores[1].total;
    } else {
        SHOWN(scene, 0) = g_Scores.scores[0].total;
        SHOWN(scene, 1) = g_Scores.battingTeamScoreAtStartOfPlay;
    }
    TARGET(scene, 0) = SHOWN(scene, 0);
    TARGET(scene, 1) = SHOWN(scene, 1);
    scoreTicker_update(scene);
    scene->frameCount = 0;
    scene->settled = 0;
    currentDrawingItem->func = homeRunScoreTicker_update;
}

// .text:0x000933CC size:0x178 mapped:0x806D2460
void homeRunScoreTicker_update(void) {
    HudDigitScene* scene = (HudDigitScene*)currentDrawingItem;

    if (scene->frameCount < 0xFFFE) {
        scene->frameCount++;
    } else {
        scene->frameCount = 0xFFFF;
    }
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && g_GameLogic.gameStatus == GAME_STATUS_HOMERUN_END) {
        scoreTicker_update(scene);
        if (scene->settled == 0 && (REC(scene, 0)->frame >> 16) >= 21) {
            REC(scene, 0)->playMode = UI_PLAY_STOP;
            REC(scene, 3)->playMode = UI_PLAY_STOP;
            REC(scene, 4)->playMode = UI_PLAY_STOP;
            scene->settled = 1;
        }
        if (scene->frameCount >= 30 && (scene->frameCount - 30) % 27 == 0) {
            int team = g_GameLogic.battingTeamIsHome;

            if (TARGET(scene, team) < g_Scores.scores[team].total) {
                TARGET(scene, team)++;
            }
        }
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        g_MatchHudState[MATCH_HUD_HOME_RUN_TICKER_SHOWN] = 0;
    }
}

// .text:0x00092CD8 size:0x6F4 mapped:0x806D1D6C
void scoreTicker_update(HudDigitScene* scene) {
    UIRecord* sprite;
    int i;
    int t;
    int firstDigit;
    int secondDigit;
    int done;

    for (i = 0; i < 4; i++) {
        if (scene->counts[i] >= 100) {
            scene->counts[i] = 99;
        }
    }
    if (scene->settled == 0) {
        if ((REC(scene, 11)->frame >> 16) >= 20 || (REC(scene, 12)->frame >> 16) >= 20) {
            for (i = 0; i < 6; i++) {
                REC_AT(scene, 11, i)->playMode = UI_PLAY_STOP;
                REC_AT(scene, 11, i)->frame = 20 << 16;
            }
        }
    }
    for (t = 0; t < 2; t++) {
        if (t == 0) {
            firstDigit = 11;
            secondDigit = 5;
        } else {
            firstDigit = 14;
            secondDigit = 8;
        }
        if (TARGET(scene, t) == SHOWN(scene, t)) {
            if (SHOWN(scene, t) < 10) {
                REC_AT(scene, firstDigit, 1)->flags &= ~UI_FLAG_VISIBLE;
                REC_AT(scene, firstDigit, 2)->flags &= ~UI_FLAG_VISIBLE;
                REC(scene, firstDigit)->flags |= UI_FLAG_VISIBLE;
                overrideUIPartTexture(scene, firstDigit, 1, US_JP(0xF6, 0xF0), SHOWN(scene, t));
            } else {
                REC(scene, firstDigit)->flags &= ~UI_FLAG_VISIBLE;
                REC_AT(scene, firstDigit, 1)->flags |= UI_FLAG_VISIBLE;
                REC_AT(scene, firstDigit, 2)->flags |= UI_FLAG_VISIBLE;
                overrideUIPartTexture(scene, firstDigit + 1, 1, US_JP(0xF6, 0xF0), SHOWN(scene, t) / 10);
                overrideUIPartTexture(scene, firstDigit + 2, 1, US_JP(0xF6, 0xF0), SHOWN(scene, t) % 10);
            }
            for (i = 0; i < 3; i++) {
                REC_AT(scene, firstDigit, i)->frame = 20 << 16;
                REC_AT(scene, secondDigit, i)->frame = 45 << 16;
                REC_AT(scene, secondDigit, i)->flags &= ~UI_FLAG_VISIBLE;
            }
        } else {
            done = 0;
            if (SHOWN(scene, t) < 10) {
                REC(scene, firstDigit)->playMode = UI_PLAY_FORWARD;
                sprite = REC(scene, firstDigit);
                if ((int)(sprite->frame >> 16) >= 45) {
                    done = 1;
                    sprite->playMode = UI_PLAY_STOP;
                }
            } else {
                REC_AT(scene, firstDigit, 1)->playMode = UI_PLAY_FORWARD;
                REC_AT(scene, firstDigit, 2)->playMode = UI_PLAY_FORWARD;
                if ((REC_AT(scene, firstDigit, 1)->frame >> 16) >= 45) {
                    done = 1;
                    REC_AT(scene, firstDigit, 1)->playMode = UI_PLAY_STOP;
                    REC_AT(scene, firstDigit, 2)->playMode = UI_PLAY_STOP;
                }
            }
            if (TARGET(scene, t) < 10) {
                REC(scene, secondDigit)->flags |= UI_FLAG_VISIBLE;
                REC(scene, secondDigit)->playMode = UI_PLAY_FORWARD;
                overrideUIPartTexture(scene, secondDigit, 1, US_JP(0xF6, 0xF0), TARGET(scene, t));
                if ((REC(scene, secondDigit)->frame >> 16) >= 70) {
                    REC(scene, secondDigit)->playMode = UI_PLAY_STOP;
                    done++;
                }
            } else {
                REC_AT(scene, secondDigit, 1)->flags |= UI_FLAG_VISIBLE;
                REC_AT(scene, secondDigit, 2)->flags |= UI_FLAG_VISIBLE;
                REC_AT(scene, secondDigit, 1)->playMode = UI_PLAY_FORWARD;
                REC_AT(scene, secondDigit, 2)->playMode = UI_PLAY_FORWARD;
                overrideUIPartTexture(scene, secondDigit + 1, 1, US_JP(0xF6, 0xF0), TARGET(scene, t) / 10);
                overrideUIPartTexture(scene, secondDigit + 2, 1, US_JP(0xF6, 0xF0), TARGET(scene, t) % 10);
                if ((REC_AT(scene, secondDigit, 1)->frame >> 16) >= 70) {
                    done++;
                    REC_AT(scene, secondDigit, 1)->playMode = UI_PLAY_STOP;
                    REC_AT(scene, secondDigit, 2)->playMode = UI_PLAY_STOP;
                }
            }
            if (done >= 2) {
                SHOWN(scene, t) = TARGET(scene, t);
            }
        }
    }
}

// .text:0x00091FC4 size:0xD14 mapped:0x806D1058

#define SHOW_INNING_COLUMN(scene, col, inning, runs)                                                        \
    do {                                                                                                    \
        REC_PREV_AT((scene), 6, (col))->flags |= UI_FLAG_VISIBLE;                                           \
        (runs) = g_Scores.scores[0].byInning[(inning) - 1];                                                 \
        if ((runs) >= HUD_SCORE_MAX) {                                                                      \
            (runs) = HUD_SCORE_MAX;                                                                         \
        }                                                                                                   \
        if ((runs) < 10) {                                                                                  \
            REC_PREV_AT((scene), 6, (col))->elementIndex = scoreboardOneDigitElements[0];                   \
            overrideUIPartTexture((scene), (col) + 5, 1, US_JP(0xC4, 0xBE), (runs));                        \
        } else {                                                                                            \
            overrideUIPartTexture((scene), (col) + 5, 2, US_JP(0xC4, 0xBE), (runs) % 10);                   \
            overrideUIPartTexture((scene), (col) + 5, 1, US_JP(0xC4, 0xBE), (runs) / 10);                   \
        }                                                                                                   \
        if ((inning) < g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] || ((inning) == g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] && g_MatchHudState[MATCH_HUD_SCOREBOARD_HALF_INNING] != 0)) { \
            REC_PREV_AT((scene), 0x11, (col))->flags |= UI_FLAG_VISIBLE;                                    \
            (runs) = g_Scores.scores[1].byInning[(inning) - 1];                                             \
            if ((runs) >= HUD_SCORE_MAX) {                                                                  \
                (runs) = HUD_SCORE_MAX;                                                                     \
            }                                                                                               \
            if ((runs) < 10) {                                                                              \
                if ((inning) >= g_Scores.Inning &&                                                          \
                    (g_GameLogic.winType == WIN_TYPE_3 || g_GameLogic.winType == WIN_TYPE_6)) {             \
                    overrideUIPartTexture((scene), (col) + 0x10, 2, US_JP(0xC4, 0xBE), 0xB);                \
                    overrideUIPartTexture((scene), (col) + 0x10, 1, US_JP(0xC4, 0xBE), (runs));             \
                } else {                                                                                    \
                    REC_PREV_AT((scene), 0x11, (col))->elementIndex = scoreboardOneDigitElements[0];        \
                    overrideUIPartTexture((scene), (col) + 0x10, 1, US_JP(0xC4, 0xBE), (runs));             \
                }                                                                                           \
            } else {                                                                                        \
                overrideUIPartTexture((scene), (col) + 0x10, 2, US_JP(0xC4, 0xBE), (runs) % 10);            \
                overrideUIPartTexture((scene), (col) + 0x10, 1, US_JP(0xC4, 0xBE), (runs) / 10);            \
            }                                                                                               \
        } else if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME) {                                    \
            REC_PREV_AT((scene), 0x11, (col))->flags |= UI_FLAG_VISIBLE;                                    \
            REC_PREV_AT((scene), 0x11, (col))->elementIndex = scoreboardOneDigitElements[0];                \
            overrideUIPartTexture((scene), (col) + 0x10, 1, US_JP(0xC4, 0xBE), 10);                         \
        }                                                                                                   \
    } while (0)

void manageScoreboardGraphic(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    BOOL wideBoard = FALSE;
    s32 value;
    int col;
    int inning;
    int runs;

    if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] == 12) {
        scoreboardRecords[0].elementIndex = US_JP(0xC9, 0xC3);
        wideBoard = TRUE;
        scoreboardRecords[1].elementIndex = US_JP(0xC1, 0xBB);
    } else if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] == 11) {
        scoreboardRecords[0].elementIndex = US_JP(0xC8, 0xC2);
        wideBoard = TRUE;
        scoreboardRecords[1].elementIndex = US_JP(0xC1, 0xBB);
    } else if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] == 10) {
        scoreboardRecords[0].elementIndex = US_JP(0xC7, 0xC1);
        wideBoard = TRUE;
        scoreboardRecords[1].elementIndex = US_JP(0xC1, 0xBB);
    } else if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] > 5 || g_Scores.inningLimit > 5) {
        scoreboardRecords[0].elementIndex = US_JP(0xC6, 0xC0);
        wideBoard = TRUE;
        scoreboardRecords[1].elementIndex = US_JP(0xC1, 0xBB);
    } else {
        scoreboardRecords[0].elementIndex = US_JP(0xCA, 0xC4);
        scoreboardRecords[1].elementIndex = US_JP(0xC5, 0xBF);
    }
    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoreboardRecords);
    if (wideBoard) {
        REC(scene, 2)->anchorSub = wideScoreboardAnchorSubs[0];
        REC(scene, 3)->anchorSub = wideScoreboardAnchorSubs[12];
        for (value = 0; value < 11; value++) {
            REC_AT(scene, 6, value)->anchorSub = wideScoreboardAnchorSubs[value + 1];
            REC_AT(scene, 0x11, value)->anchorSub = wideScoreboardAnchorSubs[value + 13];
        }
    }
    REC(scene, 4)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][0];
    REC(scene, 5)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][0];
    REC(scene, 4)->frame = g_GameLogic.logo[0].variationID << 16;
    REC(scene, 5)->frame = g_GameLogic.logo[1].variationID << 16;
    if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] >= 1) {
        REC(scene, 15)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 16)->flags |= UI_FLAG_VISIBLE;
        value = g_Scores.scores[0].total;
        if (value >= HUD_SCORE_MAX) {
            value = HUD_SCORE_MAX;
        }
        if (value < 10) {
            REC(scene, 15)->elementIndex = scoreboardOneDigitElements[0];
            overrideUIPartTexture(scene, 0xF, 1, US_JP(0xC4, 0xBE), value);
        } else {
            overrideUIPartTexture(scene, 0xF, 2, US_JP(0xC4, 0xBE), value % 10);
            overrideUIPartTexture(scene, 0xF, 1, US_JP(0xC4, 0xBE), value / 10);
        }
        value = g_Scores.hits[0].total;
        if (value >= HUD_SCORE_MAX) {
            value = HUD_SCORE_MAX;
        }
        if (value < 10) {
            REC(scene, 16)->elementIndex = scoreboardOneDigitElements[0];
            overrideUIPartTexture(scene, 0x10, 1, US_JP(0xC4, 0xBE), value);
        } else {
            overrideUIPartTexture(scene, 0x10, 2, US_JP(0xC4, 0xBE), value % 10);
            overrideUIPartTexture(scene, 0x10, 1, US_JP(0xC4, 0xBE), value / 10);
        }
    }
    if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] >= 2 || g_MatchHudState[MATCH_HUD_SCOREBOARD_HALF_INNING] != 0) {
        REC(scene, 26)->flags |= UI_FLAG_VISIBLE;
        REC(scene, 27)->flags |= UI_FLAG_VISIBLE;
        value = g_Scores.scores[1].total;
        if (value >= HUD_SCORE_MAX) {
            value = HUD_SCORE_MAX;
        }
        if (value < 10) {
            REC(scene, 26)->elementIndex = scoreboardOneDigitElements[0];
            overrideUIPartTexture(scene, 0x1A, 1, US_JP(0xC4, 0xBE), value);
        } else {
            overrideUIPartTexture(scene, 0x1A, 2, US_JP(0xC4, 0xBE), value % 10);
            overrideUIPartTexture(scene, 0x1A, 1, US_JP(0xC4, 0xBE), value / 10);
        }
        value = g_Scores.hits[1].total;
        if (value >= HUD_SCORE_MAX) {
            value = HUD_SCORE_MAX;
        }
        if (value < 10) {
            REC(scene, 27)->elementIndex = scoreboardOneDigitElements[0];
            overrideUIPartTexture(scene, 0x1B, 1, US_JP(0xC4, 0xBE), value);
        } else {
            overrideUIPartTexture(scene, 0x1B, 2, US_JP(0xC4, 0xBE), value % 10);
            overrideUIPartTexture(scene, 0x1B, 1, US_JP(0xC4, 0xBE), value / 10);
        }
    }
    if (g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] >= 10) {
        col = 1;
        value = 10;
        for (; col <= 9; col++, value++) {
            if (value <= g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING]) {
                inning = value;
            } else {
                if (value == g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] + 1) {
                    continue;
                }
                inning = col;
            }
            SHOW_INNING_COLUMN(scene, col, inning, runs);
        }
    } else {
        for (col = 1; col <= g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING]; col++) {
            SHOW_INNING_COLUMN(scene, col, col, runs);
        }
    }
    g_MatchHudState[MATCH_HUD_SCOREBOARD_REMOVE] = 0;
    g_MatchHudState[MATCH_HUD_SCOREBOARD_CLOSE] = 0;
    scene->holdFrames = 0;
    currentDrawingItem->func = scoreboardHud_update;
}

#undef SHOW_INNING_COLUMN

// .text:0x00091E4C size:0x178 mapped:0x806D0EE0
void scoreboardHud_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    int i;
    int frame;

    do {
        if (g_MatchHudState[MATCH_HUD_SCOREBOARD_REMOVE] != 0) {
            break;
        }
        if (g_MatchHudState[MATCH_HUD_SCOREBOARD_CLOSE] != 0) {
            REC(scene, 0)->playMode = UI_PLAY_BACKWARD;
            REC(scene, 1)->playMode = UI_PLAY_BACKWARD;
            frame = REC(scene, 1)->frame >> 16;
            for (i = 0; i < 11; i++) {
                if (frame <= scoreboardColumnCloseFrames[i]) {
                    if (i == 0) {
                        REC(scene, 2)->playMode = UI_PLAY_BACKWARD;
                        REC(scene, 3)->playMode = UI_PLAY_BACKWARD;
                    }
                    REC_AT(scene, 6, i)->playMode = UI_PLAY_BACKWARD;
                    REC_AT(scene, 0x11, i)->playMode = UI_PLAY_BACKWARD;
                }
            }
            scene->holdFrames++;
            if (scene->holdFrames >= FRAMES(45)) {
                break;
            }
        }
        return;
    } while (0);
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    if (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION) {
        menuNumber.removeNow = 1;
    }
}

// .text:0x00091D1C size:0x130 mapped:0x806D0DB0
void upcomingBattersHud_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, upcomingBattersHudRecords);
    REC(scene, 3)->elementIndex = upcomingBattersStadiumElements[g_d_GameSettings.StadiumID];
    for (i = 0; i < 3; i++) {
        int slot = g_GameLogic.currentBatterPerTeam[g_GameLogic.fieldingTeamIsHome] + i;

        if (slot > PLAYERS_PER_TEAM) {
            slot -= PLAYERS_PER_TEAM;
        }
        REC_AT(scene, 5, i)->frame =
            inMemRoster[g_GameLogic.teamFielding]
                       [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][slot][0]]
                           .stats.CharID
            << 16;
    }
    overrideUIPartTexture(scene, 1, 4, 7, g_d_GameSettings.StadiumID);
    currentDrawingItem->func = upcomingBattersHud_update;
}

// .text:0x00091CCC size:0x50 mapped:0x806D0D60
void upcomingBattersHud_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_MatchHudState[MATCH_HUD_SCOREBOARD_REMOVE] != 0) {
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x00091C70 size:0x5C mapped:0x806D0D04
void replayHud_init(void) {
    addGraphicsElementToScene(currentDrawingItem, replayHudRecords);
    g_MatchHudState[MATCH_HUD_REPLAY_SHOWN] = 1;
    currentDrawingItem->func = replayHud_update;
}

// .text:0x00091B9C size:0xD4 mapped:0x806D0C30
void replayHud_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0) {
        if ((REC(scene, 0)->frame >> 16) >= 75) {
            REC(scene, 1)->flags |= UI_FLAG_VISIBLE;
        }
        if ((g_Stats.replayInd != 0 || g_Stats.replayPending != REPLAY_PENDING_NONE) && g_GameLogic.gameStatus != GAME_STATUS_INNING_TRANSITION &&
            g_GameLogic.gameStatus != GAME_STATUS_PAUSED && g_GameLogic.gameStatus != GAME_STATUS_MVP_END_GAME) {
            return;
        }
    }
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[MATCH_HUD_REPLAY_SHOWN] = 0;
    g_MatchHudState[MATCH_HUD_REPLAY_REQUESTED] = 0;
}

// .text:0x00091B50 size:0x4C mapped:0x806D0BE4
void replayPendingHud_init(void) {
    addGraphicsElementToScene(currentDrawingItem, replayPendingHudRecords);
    currentDrawingItem->func = replayPendingHud_update;
}

// .text:0x00091AC8 size:0x88 mapped:0x806D0B5C
void replayPendingHud_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && g_Stats.replayInd == 0 &&
        (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT)) {
        return;
    }
    removeGraphicsElementFromScene(node);
    removeCurrentDrawingItem();
    g_MatchHudState[MATCH_HUD_REPLAY_PENDING_SHOWN] = 0;
}

// .text:0x00091A60 size:0x68 mapped:0x806D0AF4
void ballLandingMarker_init(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, ballLandingMarkerRecords);
    scene->frameCount = 0;
    scene->markerShown[0] = 0;
    scene->markerShown[1] = 0;
    scene->markerShown[2] = 0;
    currentDrawingItem->func = ballLandingMarker_update;
}

// .text:0x00091520 size:0x540 mapped:0x806D05B4
void ballLandingMarker_update(void) {
    HudScene* scene = (HudScene*)currentDrawingItem;
    int x;
    int y;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0) {
        if (scene->frameCount < 0xFFFE) {
            scene->frameCount++;
        } else {
            scene->frameCount = 0xFFFF;
        }
        if (g_HudEventQueue.hudPopupCode != HUD_POPUP_CODE_NONE) {
            if (g_Stats.replayInd != 0) {
                g_HudEventQueue.hudPopupCode = HUD_POPUP_CODE_NONE;
                return;
            }
            if (g_GameLogic.framesOfExitingToMenu != 0) {
                g_HudEventQueue.hudPopupCode = HUD_POPUP_CODE_NONE;
                return;
            }
            projectWorldToScreen(&x, &y, FALSE, g_Ball.ballPosition.x, -g_Ball.ballPosition.y,
                       g_Ball.ballPosition.z);
            switch (g_HudEventQueue.hudPopupCode) {
            case HUD_POPUP_CODE_PERFECT_PITCH:
                if (scene->markerShown[0] == 0) {
                    REC(scene, 0)->frame = 0;
                    REC(scene, 0)->flags |= UI_FLAG_VISIBLE;
                    REC(scene, 0)->playMode = UI_PLAY_FORWARD;
                    REC(scene, 0)->pos.x = x;
                    REC(scene, 0)->pos.y = y;
                    scene->markerShown[0] = 1;
                }
                break;
            case HUD_POPUP_CODE_HIT_CONTACT:
                if (scene->markerShown[1] == 0) {
                    REC(scene, 1)->frame = 0;
                    REC(scene, 1)->flags |= UI_FLAG_VISIBLE;
                    REC(scene, 1)->playMode = UI_PLAY_FORWARD;
                    REC(scene, 1)->elementIndex = 1;
                    REC(scene, 1)->pos.x = x;
                    REC(scene, 1)->pos.y = y;
                    scene->markerShown[1] = 1;
                }
                break;
            case HUD_POPUP_CODE_HIT_CONTACT_ALT:
                if (scene->markerShown[1] == 0) {
                    REC(scene, 1)->frame = 0;
                    REC(scene, 1)->flags |= UI_FLAG_VISIBLE;
                    REC(scene, 1)->playMode = UI_PLAY_FORWARD;
                    REC(scene, 1)->elementIndex = 2;
                    REC(scene, 1)->pos.x = x;
                    REC(scene, 1)->pos.y = y;
                    scene->markerShown[1] = 1;
                }
                break;
            case HUD_POPUP_CODE_BIG_PLAY:
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                    g_HudEventQueue.hudPopupCode = HUD_POPUP_CODE_NONE;
                    return;
                }
                if (scene->markerShown[2] == 0) {
                    REC(scene, 2)->frame = 0;
                    REC(scene, 2)->flags |= UI_FLAG_VISIBLE;
                    REC(scene, 2)->playMode = UI_PLAY_STOP;
                    REC(scene, 2)->pos.x = 0.0f;
                    REC(scene, 2)->pos.y = 0.0f;
                    scene->markerShown[2] = 1;
                }
                break;
            }
            scene->frameCount = 0;
            g_HudEventQueue.hudPopupCode = HUD_POPUP_CODE_NONE;
        } else {
            if (scene->markerShown[0] != 0 && hudRecordFinished(REC(scene, 0))) {
                REC(scene, 0)->flags &= ~UI_FLAG_VISIBLE;
                scene->markerShown[0] = 0;
            }
            if (scene->markerShown[1] != 0) {
                if (hudRecordFinished(REC(scene, 1))) {
                    REC(scene, 1)->flags &= ~UI_FLAG_VISIBLE;
                    scene->markerShown[1] = 0;
                }
            }
            if (scene->markerShown[2] != 0) {
                if (scene->frameCount == 30) {
                    playSoundEffect(0x1AC);
                    REC(scene, 2)->playMode = UI_PLAY_FORWARD;
                }
                if (hudRecordFinished(REC(scene, 2))) {
                    REC(scene, 2)->flags &= ~UI_FLAG_VISIBLE;
                    scene->markerShown[2] = 0;
                }
            }
        }
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}
