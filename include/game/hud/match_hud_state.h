#ifndef __GAME_HUD_MATCH_HUD_STATE_H_
#define __GAME_HUD_MATCH_HUD_STATE_H_

#include "mssbTypes.h"

// Indices into animRelated[]. Its bytes from 0x96 up tell the HUD scene tasks what to open and close,
// and hold a few load steps. The practice and minigame HUDs use the bytes not listed here.
typedef enum _MATCH_HUD {
    MATCH_HUD_REMOVE_ALL = 0x96, // every HUD task removes itself while set
    MATCH_HUD_LIVE_BALL_SHOWN = 0x97, // outs indicator, or the toy field's off-screen player pictures
    MATCH_HUD_SCORE_POPUP = 0x98, // 1 on screen, 2 a run scored while it was on screen
    MATCH_HUD_RUN_SCORED = 0x99, // set for one frame
    MATCH_HUD_ACTOR_LOAD_STEP = 0x9A, // loading runners, the MVP or the championship captain
    MATCH_HUD_FIELDERS_LOAD_STEP = 0x9B,
    MATCH_HUD_PITCHER_LOAD_STEP = 0x9C,
    MATCH_HUD_LOAD_BATTER_CHAR = 0x9E, // s16 CHAR_ID, -1 once loaded
    MATCH_HUD_LOAD_NEXT_BATTER_CHAR = 0xA0, // s16 CHAR_ID, -1 once loaded
    MATCH_HUD_LOAD_NEXT_BATTER_CHAR_2 = 0xA2, // s16 CHAR_ID, -1 once loaded; set to the same character
    MATCH_HUD_TRANSITION_TEXTURE_LOADED = 0xA4,
    MATCH_HUD_AT_BAT_SHOWN = 0xA5, // ball/strike/out, score, star gauge and chemistry link HUDs
    MATCH_HUD_AT_BAT_FADE_IN = 0xA6, // alpha, counts up to 0xFF
    MATCH_HUD_AT_BAT_FADE_OUT = 0xA7, // alpha, 0xFF until the fade starts, 0 when gone
    MATCH_HUD_STAR_GAUGE_SHOWN = 0xA8,
    MATCH_HUD_REPEATED_BANNERS = 0xA9, // times the banner with element 0xBB or 0xFD opened this play
    MATCH_HUD_PAUSE_SUB_PANEL_OPEN = 0xAA,
    MATCH_HUD_PAUSE_OPTIONS_OPEN = 0xAB,
    MATCH_HUD_STAR_CHANCE = 0xAC, // 1 open its HUD, 2 opened
    MATCH_HUD_SPLIT_SCREEN = 0xAD, // set by the camera script; opens the star chance VS HUD
    MATCH_HUD_VS_MATCHUP = 0xAE, // a VS screen showed this batter against this pitcher
    MATCH_HUD_VS_MATCHUP_PITCHER = 0xAF, // roster ID
    MATCH_HUD_REPLAY_SHOWN = 0xB0,
    MATCH_HUD_REPLAY_REQUESTED = 0xB1,
    MATCH_HUD_REPLAY_PENDING_SHOWN = 0xB2,
    MATCH_HUD_SCOUT_MISSION = 0xB3, // 1 open its HUD, 2 opened
    MATCH_HUD_SCOUT_RESULT = 0xB4, // 1 open the countdown, 2 opened
    MATCH_HUD_SCOUT_COUNTDOWN_SHOWN = 0xB5,
    MATCH_HUD_PAGE_INDICATOR_BUSY = 0xC3,
    MATCH_HUD_HOME_RUN_TICKER_SHOWN = 0xC5,
    MATCH_HUD_MINI_MAP_SHOWN = 0xC7,
    MATCH_HUD_SCOREBOARD_REMOVE = 0xCD,
    MATCH_HUD_SCOREBOARD_CLOSE = 0xCE, // plays the closing animation, then removes it
    MATCH_HUD_SCOREBOARD_INNING = 0xCF,
    MATCH_HUD_SCOREBOARD_HALF_INNING = 0xD0,
    MATCH_HUD_END_FILES_LOADED = 0xD1, // the end-of-game UI files are registered
    MATCH_HUD_STAT_BOOK_BUSY = 0xD2,
    MATCH_HUD_TOY_FIELD_TEXT_5_SHOWN = 0xD3, // text code 5 is queued once per play on the toy field
} MATCH_HUD;

extern u8 animRelated[0x124];

#endif // !__GAME_HUD_MATCH_HUD_STATE_H_
