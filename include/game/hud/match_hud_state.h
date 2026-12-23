#ifndef __GAME_HUD_MATCH_HUD_STATE_H_
#define __GAME_HUD_MATCH_HUD_STATE_H_

#include "mssbTypes.h"

// g_HudEventQueue.hudPopupCode: which marker the scoreboard HUD shows at the ball, then clears.
typedef enum _HUD_POPUP_CODE {
    HUD_POPUP_CODE_NONE,                     // 0: no popup pending
    HUD_POPUP_CODE_PERFECT_PITCH,            // 1: perfect pitch
    HUD_POPUP_CODE_HIT_CONTACT,              // 2: hit contact, marker element 1 (from the trajectory table)
    HUD_POPUP_CODE_HIT_CONTACT_ALT, // 3: hit contact, marker element 2: set for the hit table's second kind, and when the stick cancels a high fly

    HUD_POPUP_CODE_BIG_PLAY,                 // 4: big play, set by fielding and baserunning
} HUD_POPUP_CODE;

typedef struct {
    /* 0x0 */ s16 framesInCurrentEvent;
    /* 0x2 */ u8 queue[5];
    /* 0x7 */ E(u8, HUD_BANNER) currentEvent;
    /* 0x8 */ E(u8, HUD_POPUP_CODE) hudPopupCode; // read and cleared by the scoreboard HUD: 1 perfect pitch, 2 or 3 hit contact, 4 big play
} HudEventQueue;

// A byte of g_MatchHudState by its place in the full releases. The demos lack 0xB5 (scout countdown), 0xC5 (home run
// ticker) and 0xD3 (toy field side over), so the bytes after those come earlier.
#if VERSION >= VERSION_JP
#define MATCH_HUD_BYTE(index) (index)
#define MATCH_HUD_STATE_SIZE 0x124
#else
#define MATCH_HUD_BYTE(index) ((index) - ((index) > 0xB5) - ((index) > 0xC5) - ((index) > 0xD3))
#define MATCH_HUD_STATE_SIZE 0x120
#endif

// Indices into g_MatchHudState[]. Its bytes from 0x96 up tell the HUD scene tasks what to open and close,
// and hold a few load steps. The practice and minigame HUDs use the bytes not listed here.
// The bytes below 0x7C hold the minigames' shared files, effects and textures (PMCommonAssets in minigame_models.c).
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
    MATCH_HUD_OUT_BANNERS = 0xA9, // out and strikeout banners opened this play; the 2nd and 3rd become double and triple plays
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
#if VERSION >= VERSION_JP // not in the demos
    MATCH_HUD_SCOUT_COUNTDOWN_SHOWN = 0xB5,
#endif
    MATCH_HUD_TURN_HUD_PENDING = MATCH_HUD_BYTE(0xB6), // set when a minigame turn's batter has loaded; the turn HUD spawns and clears it
    MATCH_HUD_MENU_CURSOR = MATCH_HUD_BYTE(0xB9), // the minigame or PRACTICE_TYPE the select menu points at
    MATCH_HUD_MENU_CURSOR_MOVING = MATCH_HUD_BYTE(0xBB), // the select menu is animating to a new entry
    MATCH_HUD_MENU_INFO_SHOWN = MATCH_HUD_BYTE(0xBC), // the select menus' info panel
    MATCH_HUD_MENU_CURSOR_DIRECTION = MATCH_HUD_BYTE(0xBD), // practice menu: 1 previous, 2 next
    MATCH_HUD_PRACTICE_TYPE_ICONS_SHOWN = MATCH_HUD_BYTE(0xC0),
    MATCH_HUD_PRACTICE_SUB_MENU_SHOWN = MATCH_HUD_BYTE(0xC1),
    MATCH_HUD_PRACTICE_SUB_MENU_PRE_OPENED = MATCH_HUD_BYTE(0xC2), // the submenu starts already open, for the character select
    MATCH_HUD_PAGE_INDICATOR_BUSY = MATCH_HUD_BYTE(0xC3),
#if VERSION >= VERSION_JP // not in the demos
    MATCH_HUD_HOME_RUN_TICKER_SHOWN = 0xC5,
#endif
    MATCH_HUD_PRACTICE_GOAL_SHOWN = MATCH_HUD_BYTE(0xC6),
    MATCH_HUD_MINI_MAP_SHOWN = MATCH_HUD_BYTE(0xC7),
    MATCH_HUD_BALL_BURST_STYLE = MATCH_HUD_BYTE(0xCA), // passed to ballCollisionBurst_spawn; only ever cleared
    MATCH_HUD_BALL_STAR_TYPE = MATCH_HUD_BYTE(0xCB), // CAPTAIN_STAR_TYPE; picks the ball model
    MATCH_HUD_BALL_TRAIL_ACTIVE = MATCH_HUD_BYTE(0xCC),
    MATCH_HUD_SCOREBOARD_REMOVE = MATCH_HUD_BYTE(0xCD),
    MATCH_HUD_SCOREBOARD_CLOSE = MATCH_HUD_BYTE(0xCE), // plays the closing animation, then removes it
    MATCH_HUD_SCOREBOARD_INNING = MATCH_HUD_BYTE(0xCF),
    MATCH_HUD_SCOREBOARD_HALF_INNING = MATCH_HUD_BYTE(0xD0),
    MATCH_HUD_END_FILES_LOADED = MATCH_HUD_BYTE(0xD1), // the end-of-game UI files are registered
    MATCH_HUD_STAT_BOOK_BUSY = MATCH_HUD_BYTE(0xD2),
#if VERSION >= VERSION_JP // not in the demos
    MATCH_HUD_TOY_FIELD_SIDE_OVER_QUEUED = 0xD3,
#endif
    MATCH_HUD_TOY_FIELD_SCORE_SHOWN = MATCH_HUD_BYTE(0xD6), // the toy field score HUD is open
    MATCH_HUD_MENU_BANNER_SHOWN = MATCH_HUD_BYTE(0xD9), // the banner of the minigame, toy field and practice menus
    MATCH_HUD_CHAR_SELECT_HUD = MATCH_HUD_BYTE(0xDA), // 1 the minigame character select HUD is open, 2 it was removed
} MATCH_HUD;

// Codes for QueueTextToDisplay. They index hudEventTimings, whose element is the banner that plays.
typedef enum _HUD_BANNER {
    HUD_BANNER_NONE = 0,
    HUD_BANNER_OUT = 1,
    HUD_BANNER_SAFE = 2,
    HUD_BANNER_FOUL = 3,
    HUD_BANNER_FAIR = 4,
    HUD_BANNER_SIDE_OVER = 5, // third out
    HUD_BANNER_INFIELD_FLY = 6,
    HUD_BANNER_GROUND_RULE_DOUBLE = 7,
    HUD_BANNER_STRIKE = 8,
    HUD_BANNER_BALL = 9,
    HUD_BANNER_WALK = 10,
    HUD_BANNER_HIT_BY_PITCH = 11,
    HUD_BANNER_GAME_START = 12,
    HUD_BANNER_GAME_END = 13,
    HUD_BANNER_PAUSED = 14,
    HUD_BANNER_HOME_RUN = 15, // the element comes from homeRunBannerElements
    HUD_BANNER_STRIKEOUT = 16,
    HUD_BANNER_MERCY_END = 17,
    HUD_BANNER_BALL_DEAD = 20,
    HUD_BANNER_TOY_FIELD_NEXT_TURN = 21,
#if VERSION >= VERSION_JP // the demos have no banner for a bunt strikeout
    HUD_BANNER_BUNT_STRIKEOUT, // 22, foul bunt with two strikes
#endif
    HUD_BANNER_DOUBLE_PLAY,
    HUD_BANNER_TRIPLE_PLAY,
    HUD_BANNER_COUNT // 25
} HUD_BANNER;

// A HUD that is opened by one flag and then reports back: the flag is 1 to ask for it, and 2 once it is open.
typedef enum _HUD_OPEN_STATE {
    HUD_OPEN_STATE_CLOSED = 0,
    HUD_OPEN_STATE_REQUESTED = 1,
    HUD_OPEN_STATE_OPENED = 2
} HUD_OPEN_STATE;

extern u8 g_MatchHudState[MATCH_HUD_STATE_SIZE];

// The entries marked s16 above.
#define MATCH_HUD_S16(index) (*(s16*)&g_MatchHudState[index])

#endif // !__GAME_HUD_MATCH_HUD_STATE_H_
