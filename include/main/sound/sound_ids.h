#ifndef __MAIN_SOUND_SOUND_IDS_H_
#define __MAIN_SOUND_SOUND_IDS_H_

#include "mssbTypes.h"

/* Every sound group and sound effect of the game, named by what the code does when it plays the sound. Which sounds are in
 * which group comes from the game's sound data. "probable" marks a name that the code suggests but does not prove. A number
 * that is left out has no name yet, and the comment on its enum says why. docs/sounds.md explains how the sounds work.
 *
 * Tools read this file, so keep one name per line, as NAME = SOUND_ID(n), NAME = SOUND_GROUP_ID(n) or NAME = n. */

// The sound groups. A group is loaded and unloaded as a whole. Nothing loads 3 to 5, 40, 41 and 45.
typedef enum _SOUND_GROUP {
    SOUND_GROUP_DICTIONARY = SOUND_GROUP_ID(0), // sound 0
    SOUND_GROUP_STADIUM_DK = SOUND_GROUP_ID(1), // sounds 1 to 15
    SOUND_GROUP_STADIUM_PEACH = SOUND_GROUP_ID(2), // sounds 16 to 23
    SOUND_GROUP_STADIUM_TOY_FIELD = SOUND_GROUP_ID(6), // sounds 34 to 63
    SOUND_GROUP_VOICE_BOWSERJR = SOUND_GROUP_ID(7), // sounds 64 to 76
    SOUND_GROUP_VOICE_BRO = SOUND_GROUP_ID(8), // sounds 77 to 89
    SOUND_GROUP_VOICE_PARATROOPA = SOUND_GROUP_ID(9), // sounds 90 to 102
    SOUND_GROUP_VOICE_BIRDO = SOUND_GROUP_ID(10), // sounds 103 to 115
    SOUND_GROUP_VOICE_SHYGUY = SOUND_GROUP_ID(11), // sounds 116 to 128
    SOUND_GROUP_VOICE_TOADETTE = SOUND_GROUP_ID(12), // sounds 129 to 141
    SOUND_GROUP_VOICE_BOO = SOUND_GROUP_ID(13), // sounds 142 to 154
    SOUND_GROUP_VOICE_TOAD = SOUND_GROUP_ID(14), // sounds 155 to 167
    SOUND_GROUP_VOICE_KOOPA = SOUND_GROUP_ID(15), // sounds 168 to 180
    SOUND_GROUP_VOICE_WALUIGI = SOUND_GROUP_ID(16), // sounds 181 to 193
    SOUND_GROUP_VOICE_WARIO = SOUND_GROUP_ID(17), // sounds 194 to 206
    SOUND_GROUP_VOICE_BOWSER = SOUND_GROUP_ID(18), // sounds 207 to 219
    SOUND_GROUP_VOICE_BABYLUIGI = SOUND_GROUP_ID(19), // sounds 220 to 232
    SOUND_GROUP_VOICE_BABYMARIO = SOUND_GROUP_ID(20), // sounds 233 to 245
    SOUND_GROUP_VOICE_YOSHI = SOUND_GROUP_ID(21), // sounds 246 to 258
    SOUND_GROUP_VOICE_DAISY = SOUND_GROUP_ID(22), // sounds 259 to 271
    SOUND_GROUP_VOICE_PEACH = SOUND_GROUP_ID(23), // sounds 272 to 284
    SOUND_GROUP_VOICE_DIDDY = SOUND_GROUP_ID(24), // sounds 285 to 297
    SOUND_GROUP_VOICE_DK = SOUND_GROUP_ID(25), // sounds 298 to 310
    SOUND_GROUP_VOICE_LUIGI = SOUND_GROUP_ID(26), // sounds 311 to 323
    SOUND_GROUP_VOICE_MARIO = SOUND_GROUP_ID(27), // sounds 324 to 336
    SOUND_GROUP_MATCH = SOUND_GROUP_ID(28), // sounds 337 to 438, also loaded for practice and minigames
    SOUND_GROUP_MATCH_SONGS = SOUND_GROUP_ID(29), // songs, no sound effects
    SOUND_GROUP_MENU = SOUND_GROUP_ID(30), // sounds 439 to 451, always loaded
    SOUND_GROUP_MENU_SONGS = SOUND_GROUP_ID(31), // songs, no sound effects
    SOUND_GROUP_CHARACTER_SELECT = SOUND_GROUP_ID(32), // sounds 452 to 486
    SOUND_GROUP_VOICE_PIANTA = SOUND_GROUP_ID(33), // sounds 487 to 499
    SOUND_GROUP_VOICE_NOKI = SOUND_GROUP_ID(34), // sounds 500 to 512
    SOUND_GROUP_VOICE_MONTY = SOUND_GROUP_ID(35), // sounds 513 to 525
    SOUND_GROUP_VOICE_PARAGOOMBA = SOUND_GROUP_ID(36), // sounds 526 to 538
    SOUND_GROUP_VOICE_GOOMBA = SOUND_GROUP_ID(37), // sounds 539 to 551
    SOUND_GROUP_VOICE_DRYBONES = SOUND_GROUP_ID(38), // sounds 552 to 564
    SOUND_GROUP_VOICE_KINGBOO = SOUND_GROUP_ID(39), // sounds 565 to 577
    SOUND_GROUP_STADIUM_MARIO = SOUND_GROUP_ID(42), // sounds 584 to 585
    SOUND_GROUP_STADIUM_CASTLE = SOUND_GROUP_ID(43), // sounds 586 to 593
    SOUND_GROUP_STADIUM_PALACE = SOUND_GROUP_ID(44), // sounds 594 to 600
    SOUND_GROUP_VOICE_MAGIKOOPA = SOUND_GROUP_ID(46), // sounds 605 to 617
    SOUND_GROUP_VOICE_PETEY = SOUND_GROUP_ID(47), // sounds 618 to 630
    SOUND_GROUP_VOICE_TOADSWORTH = SOUND_GROUP_ID(48), // sounds 631 to 643
    SOUND_GROUP_CHALLENGE = SOUND_GROUP_ID(49), // sounds 644 to 712
    SOUND_GROUP_VOICE_DIXIE = SOUND_GROUP_ID(50), // sounds 713 to 725
    SOUND_GROUP_MINIGAME = SOUND_GROUP_ID(51), // sounds 726 to 782
    SOUND_GROUP_STADIUM_YOSHI = SOUND_GROUP_ID(52), // sounds 783 to 790
    SOUND_GROUP_TITLE = SOUND_GROUP_ID(53), // sounds 791 and 792
    SOUND_GROUP_PRACTICE_SONGS = SOUND_GROUP_ID(54), // songs, no sound effects
} SOUND_GROUP;

// The entries of audioFileTable. Each file holds the one or two groups in the comment.
typedef enum _SOUND_FILE {
    SOUND_FILE_MENU = 0,             // SOUND_GROUP_MENU
    SOUND_FILE_MATCH = 1,            // SOUND_GROUP_MATCH, SOUND_GROUP_MATCH_SONGS
    SOUND_FILE_MENU_SONGS = 2,       // SOUND_GROUP_MENU_SONGS
    SOUND_FILE_PRACTICE = 3,         // SOUND_GROUP_MATCH, SOUND_GROUP_PRACTICE_SONGS
    SOUND_FILE_DICTIONARY = 4,       // SOUND_GROUP_DICTIONARY
    SOUND_FILE_VOICE_BASE = 5,       // plus the character index (findCharacterID): the SOUND_GROUP_VOICE_ groups
    SOUND_FILE_CHARACTER_SELECT = 37, // SOUND_GROUP_CHARACTER_SELECT
    SOUND_FILE_CHALLENGE = 38,       // SOUND_GROUP_CHALLENGE
    SOUND_FILE_STADIUM_BASE = 39,    // plus the STADIUM_ID: the SOUND_GROUP_STADIUM_ groups
    SOUND_FILE_MINIGAME = 46,        // SOUND_GROUP_MINIGAME
    SOUND_FILE_TITLE = 47,           // SOUND_GROUP_TITLE
} SOUND_FILE;

// SOUND_GROUP_MATCH, played with playSoundEffect and playSoundEffectAtPosition.
// Nothing plays 337, 338, 340, 345, 353, 371, 373 to 380, 384 to 386, 393 to 395, 415 and 426.
typedef enum _SFX_MATCH {
    SFX_BUNT = SOUND_ID(339),
    SFX_CROWD_BUILD_UP = SOUND_ID(341), // the ball is in play and something may happen
    SFX_CROWD_CHEER = SOUND_ID(342), // a hit lands, a runner reaches base or a home run
    SFX_CROWD_BATTER_OUT = SOUND_ID(343), // the batter is out on a routine ball, or a deep foul lands close to the line; probable
    SFX_CROWD_RUNNER_OUT = SOUND_ID(344), // a stealing runner is out, or a foul leaves the park close to the pole; probable
    SFX_HUD_STRIKE = SOUND_ID(346),
    SFX_HUD_BALL = SOUND_ID(347),
    SFX_HUD_OUT = SOUND_ID(348),
    SFX_HUD_SAFE = SOUND_ID(349),
    SFX_HUD_GAME_START = SOUND_ID(350),
    SFX_HUD_PAUSED = SOUND_ID(351),
    SFX_HUD_GAME_END = SOUND_ID(352), // also a mercy end
    SFX_HUD_WALK = SOUND_ID(354),
    SFX_HUD_HIT_BY_PITCH = SOUND_ID(355),
    SFX_HUD_FOUL = SOUND_ID(356),
    SFX_HUD_SIDE_OVER = SOUND_ID(357),
    SFX_HUD_FAIR = SOUND_ID(358),
    SFX_HUD_INFIELD_FLY = SOUND_ID(359),
    SFX_SWING_SLAP = SOUND_ID(360), // a swing without a charge
    SFX_SWING_CHARGE = SOUND_ID(361), // a charged swing or a star swing
    SFX_PITCH_MISS_SLOW = SOUND_ID(362), // the pitch passes the batter, below speed 0x91
    SFX_PITCH_MISS_FAST = SOUND_ID(363), // the pitch passes the batter, speed 0x91 or more
    SFX_BALL_CAUGHT = SOUND_ID(364), // probable
    SFX_THROW_NORMAL = SOUND_ID(365),
    SFX_THROW_FAST = SOUND_ID(366), // a boosted smash throw
    SFX_BOBBLE = SOUND_ID(367), // a fielder bobbles the ball; probable
    SFX_HIT_BY_PITCH = SOUND_ID(368),
    SFX_RUNNER_SLIDE = SOUND_ID(369),
    SFX_WALL_HIT = SOUND_ID(370), // Mario Stadium, DK Jungle and Toy Field; probable
    SFX_RUNNER_TURNAROUND = SOUND_ID(372), // a runner turns around
    SFX_PITCH_CHANGEUP = SOUND_ID(381),
    SFX_BALL_BOUNCE = SOUND_ID(382), // where a stadium has no sound of its own; probable
    SFX_BALL_IN_AIR = SOUND_ID(383), // its pitch follows the height of the ball
    SFX_BAT_CONTACT = SOUND_ID(387), // contact that is neither nice nor perfect
    SFX_BAT_CONTACT_NICE = SOUND_ID(388), // nice, perfect or dead center contact, and star swings
    SFX_BAT_CONTACT_DEAD_CENTER = SOUND_ID(389), // played on top of SFX_BAT_CONTACT_NICE for dead center contact and star swings
    SFX_PITCH_NORMAL = SOUND_ID(390), // the ball leaves the hand without a charge
    SFX_PITCH_CHARGED = SOUND_ID(391), // a charged pitch, not perfect
    SFX_PITCH_PERFECT = SOUND_ID(392), // a perfectly charged pitch
    SFX_STAR_PITCH_WARIO_WALUIGI = SOUND_ID(396),
    SFX_STAR_PITCH_DK_DIDDY = SOUND_ID(397),
    SFX_STAR_PITCH_YOSHI_BIRDO = SOUND_ID(398),
    SFX_STAR_PITCH_MARIO_LUIGI = SOUND_ID(399),
    SFX_STAR_PITCH_BOWSER = SOUND_ID(400),
    SFX_STAR_SWING_WARIO_WALUIGI = SOUND_ID(401),
    SFX_STAR_SWING_DK_DIDDY = SOUND_ID(402),
    SFX_STAR_SWING_YOSHI_BIRDO = SOUND_ID(403),
    SFX_STAR_SWING_MARIO_LUIGI = SOUND_ID(404),
    SFX_STAR_SWING_BOWSER = SOUND_ID(405),
    SFX_CROWD_CHEER_EXTRA = SOUND_ID(406), // played with SFX_CROWD_CHEER, not in replays; probable
    SFX_NEXT_BATTER = SOUND_ID(407), // between two batters, when the half inning goes on and no run was walked in; probable
    SFX_RUN_SCORED = SOUND_ID(408),
    SFX_STAR_SWING_PEACH_DAISY = SOUND_ID(409),
    SFX_STAR_PITCH_PEACH_DAISY = SOUND_ID(410),
    SFX_STAR_SWING_PEACH_FALL = SOUND_ID(411), // Peach's star swing ball starts to fall
    SFX_BODY_CHECK = SOUND_ID(412),
    SFX_STAR_EARNED = SOUND_ID(413),
    SFX_STAR_ACTIVATE = SOUND_ID(414), // a star pitch or star swing starts
    SFX_BOUNCE_ROUGH_TERRAIN = SOUND_ID(416), // collision type ROUGH_TERRAIN in Peach Garden
    SFX_BALL_HIT_STONE = SOUND_ID(417), // Bowser's Castle ground and walls, Wario Palace and Peach Garden walls, Peach Garden dirt; probable
    SFX_BALL_SPLASH = SOUND_ID(418), // water in Peach Garden and DK Jungle, the pit in Bowser's Castle; probable
    SFX_WALL_HIT_YOSHI_PARK = SOUND_ID(419),
    SFX_BOUNCE_YOSHI_GRASS = SOUND_ID(420), // collision type GRASS in Yoshi Park
    SFX_STAR_EFFECT_START = SOUND_ID(421), // the effect of a star pitch or star swing starts
    SFX_CAPTAIN_STAR_BURST = SOUND_ID(422), // the burst of a captain's star pitch or star swing
    SFX_STAR_CHANCE_VS = SOUND_ID(423), // a star chance on the VS screen
    SFX_FIELDING_ABILITY = SOUND_ID(424), // laser, quick throw, sliding, tongue, suction, magical and super catches
    SFX_HUD_STAR_CHANCE = SOUND_ID(425),
    SFX_CHEMISTRY_LINK = SOUND_ID(427), // a throw or assist between two characters with good chemistry; probable
    SFX_BIG_PLAY_MARKER = SOUND_ID(428),
    SFX_PRACTICE_COMPLETE = SOUND_ID(429),
    SFX_PITCHING_MACHINE_FIRE = SOUND_ID(430), // practice level FREE_BATTING, where the machine pitches
    SFX_BAT_CONTACT_DK = SOUND_ID(431), // DK's hits
    SFX_BAT_CONTACT_PETEY = SOUND_ID(432), // Petey Piranha's hits
    SFX_SCOUT_FLAG = SOUND_ID(433), // a scout flag lights up during a match
    SFX_STAR_PITCH_SWERVE = SOUND_ID(434), // Wario's or Waluigi's star pitch swerves
    SFX_GARLIC_SPLIT = SOUND_ID(435), // the garlic of Wario's or Waluigi's star swing splits off
    SFX_CHARGE_RELEASE_NORMAL = SOUND_ID(436), // the charge ends outside the perfect window (Wall Ball and pitching practice)
    SFX_CHARGE_RELEASE_PERFECT = SOUND_ID(437), // the charge ends in the perfect window (Wall Ball and pitching practice)
    SFX_MARIO_HAND_FIRE = SOUND_ID(438), // fire on Mario's hand; the demos never play it
} SFX_MATCH;

// SOUND_GROUP_MENU. menuFxVolumes is indexed by id - MENU_SFX_CURSOR.
// Nothing plays 443, 444 and 451.
typedef enum _MENU_SFX {
    MENU_SFX_CURSOR = SOUND_ID(439),
    MENU_SFX_CONFIRM = SOUND_ID(440),
    MENU_SFX_CANCEL = SOUND_ID(441),
    MENU_SFX_DENIED = SOUND_ID(442), // a press that does nothing here
    MENU_SFX_MINIGAME_START = SOUND_ID(445),
    MENU_SFX_MINIGAME_END = SOUND_ID(446), // time is up or the last turn is over
    MENU_SFX_OPEN = SOUND_ID(447), // a menu, list or page opens
    MENU_SFX_SCORE_UPDATE = SOUND_ID(448), // a minigame score changes; probable
    MENU_SFX_TALLY_TICK = SOUND_ID(449), // the points tally counts up; probable
    MENU_SFX_MESSAGE_WAIT = SOUND_ID(450), // a message box with the waiting layout; probable
} MENU_SFX;

// SOUND_GROUP_CHARACTER_SELECT. SFX_SELECTED_ is what a character says when picked, see playPlayerSelectedSound.
typedef enum _SFX_CHARACTER_SELECT {
    SFX_SELECTED_MARIO = SOUND_ID(452),
    SFX_SELECTED_LUIGI = SOUND_ID(453),
    SFX_SELECTED_PEACH = SOUND_ID(454),
    SFX_SELECTED_DAISY = SOUND_ID(455),
    SFX_SELECTED_WARIO = SOUND_ID(456),
    SFX_SELECTED_WALUIGI = SOUND_ID(457),
    SFX_SELECTED_DK = SOUND_ID(458),
    SFX_SELECTED_DIDDY = SOUND_ID(459),
    SFX_SELECTED_YOSHI = SOUND_ID(460),
    SFX_SELECTED_BIRDO = SOUND_ID(461),
    SFX_SELECTED_BOWSER = SOUND_ID(462),
    SFX_SELECTED_BOWSERJR = SOUND_ID(463),
    SFX_SELECTED_MONTY = SOUND_ID(464),
    SFX_SELECTED_PIANTA_BLUE = SOUND_ID(465),
    SFX_SELECTED_NOKI_BLUE = SOUND_ID(466),
    SFX_SELECTED_TOADSWORTH = SOUND_ID(467),
    SFX_SELECTED_TOAD_RED = SOUND_ID(468),
    SFX_SELECTED_TOADETTE = SOUND_ID(469),
    SFX_SELECTED_BOO = SOUND_ID(470),
    SFX_SELECTED_KINGBOO = SOUND_ID(471),
    SFX_SELECTED_PETEY = SOUND_ID(472),
    SFX_SELECTED_GOOMBA = SOUND_ID(473),
    SFX_SELECTED_PARAGOOMBA = SOUND_ID(474),
    SFX_SELECTED_KOOPA_GREEN = SOUND_ID(475),
    SFX_SELECTED_PARATROOPA_RED = SOUND_ID(476),
    SFX_SELECTED_SHYGUY_RED = SOUND_ID(477),
    SFX_SELECTED_BABYMARIO = SOUND_ID(478),
    SFX_SELECTED_BABYLUIGI = SOUND_ID(479),
    SFX_SELECTED_DRYBONES_GRAY = SOUND_ID(480),
    SFX_SELECTED_BRO_HAMMER = SOUND_ID(481),
    SFX_SELECTED_DIXIE = SOUND_ID(482),
    SFX_SELECTED_MAGIKOOPA_BLUE = SOUND_ID(483),
    SFX_MENU_MUSIC = SOUND_ID(484), // a music loop played as a sound effect
    SFX_SELECTED_BIRDO_ALT = SOUND_ID(485), // Birdo's other voice, see useAltVoiceIndex
    SFX_SCOUT_FLAG_MENU = SOUND_ID(486), // a scout flag lights up in the menus
} SFX_CHARACTER_SELECT;

// SOUND_GROUP_MINIGAME, played with callSfx.
// Nothing plays 751 to 753, 770 and 772.
typedef enum _SFX_MINIGAME {
    SFX_MINI_BOBOMB_LAUNCH = SOUND_ID(726), // the machine launches a bob-omb
    SFX_MINI_FIREWORK_SMALL = SOUND_ID(727), // the smaller fireworks of Bob-omb Derby, patterns 4 to 7
    SFX_MINI_FIREWORK_BIG = SOUND_ID(728), // the bigger fireworks, patterns 0 to 3 and 8 to 12
    SFX_MINI_FIREWORK_KING_BOMB = SOUND_ID(729), // the firework after a home run off a King Bob-omb
    SFX_MINI_PIRANHA_SPIT = SOUND_ID(730),
    SFX_MINI_PIRANHA_CROUCH = SOUND_ID(731),
    SFX_MINI_PIRANHA_BALL_HIT = SOUND_ID(732), // probable
    SFX_MINI_GEM = SOUND_ID(733), // a gem of Chain Chomp Sprint, not the big one; probable
    SFX_MINI_CHAIN_CHOMP_HOP_PEAK = SOUND_ID(734), // probable
    SFX_MINI_CHAIN_CHOMP_LAND = SOUND_ID(735),
    SFX_MINI_CHAIN_CHOMP_LAUNCH = SOUND_ID(736),
    SFX_MINI_WALL_BALL_WALL_HIT = SOUND_ID(737),
    SFX_MINI_WALL_BALL_NORMAL_BREAK = SOUND_ID(738),
    SFX_MINI_BARREL_EXPLODE = SOUND_ID(739),
    SFX_MINI_BARREL_LAND = SOUND_ID(740), // probable
    SFX_MINI_BARREL_LAND_ON_BARREL = SOUND_ID(741), // probable
    SFX_MINI_BARREL_MACHINE_WINDUP = SOUND_ID(742),
    SFX_MINI_STAR_DASH_STUN = SOUND_ID(743),
    SFX_MINI_STAR_DASH_COINS_SCATTER = SOUND_ID(744), // also coins that appear; probable
    SFX_MINI_STAR_DASH_COIN_COLLECT = SOUND_ID(745),
    SFX_MINI_BIG_GEM = SOUND_ID(746), // the gem worth the most in Chain Chomp Sprint; probable
    SFX_MINI_NOTE_BLOCK_HIT = SOUND_ID(747),
    SFX_MINI_NOTE_BLOCK_BREAK = SOUND_ID(748), // the pitch is too strong for the block; probable
    SFX_MINI_STAR_HELD_MUSIC = SOUND_ID(749), // a music loop played as a sound effect while someone holds the star in Star Dash
    SFX_MINI_GOAL_REACHED = SOUND_ID(750),
    SFX_MINI_BOBOMB_ROULETTE_SPIN = SOUND_ID(754), // loops until the roulette stops
    SFX_MINI_BOBOMB_ROULETTE_STOP = SOUND_ID(755),
    SFX_MINI_WALL_BALL_WALL_DROP = SOUND_ID(756),
    SFX_MINI_POWERUP_SLOW_DOWN = SOUND_ID(757),
    SFX_MINI_POWERUP_SPEED_UP = SOUND_ID(758),
    SFX_MINI_THWOMP_LAND = SOUND_ID(759),
    SFX_MINI_NEW_ROUND = SOUND_ID(760),
    SFX_MINI_GRAND_PRIX_ROULETTE_SPIN = SOUND_ID(761),
    SFX_MINI_GRAND_PRIX_ROULETTE_STOP = SOUND_ID(762),
    SFX_MINI_GRAND_PRIX_TALLY = SOUND_ID(763), // the points tally opens in a Grand Prix; probable
    SFX_MINI_CHARGE_METER_PULSE = SOUND_ID(764), // repeats while the charge meter is full
    SFX_MINI_TEN_SECONDS_LEFT = SOUND_ID(765),
    SFX_MINI_COUNTDOWN_TICK = SOUND_ID(766), // each of the last ten seconds
    SFX_MINI_WALL_BALL_BOWSER_BREAK = SOUND_ID(767),
    SFX_MINI_WALL_BALL_BOWSER_HIT = SOUND_ID(768), // the points of the Bowser wall pop up; probable
    SFX_MINI_DIFFICULTY_UNLOCKED = SOUND_ID(769),
    SFX_MINI_THWOMP_AFTER_LAND = SOUND_ID(771), // 10 frames after the thwomp lands; probable
    SFX_MINI_RESULTS_TICK = SOUND_ID(773), // also a row of the high score table; probable
    SFX_MINI_RESULTS_TOTAL = SOUND_ID(774), // probable
    SFX_MINI_RESULTS_RANK = SOUND_ID(775), // probable
    SFX_MINI_BOMB_THROW = SOUND_ID(776),
    SFX_MINI_BOMB_EXPLODE = SOUND_ID(777),
    SFX_MINI_COIN_BAG_OPEN = SOUND_ID(778),
    SFX_MINI_ITEM_SPAWN = SOUND_ID(779), // an item appears in Chain Chomp Sprint or Star Dash
    SFX_MINI_GRAND_PRIX_TALLY_FINAL = SOUND_ID(780), // the points tally after the last round; probable
    SFX_MINI_THWOMP_HIT_PLAYER = SOUND_ID(781),
    SFX_MINI_BARREL_MACHINE_SPARKS = SOUND_ID(782), // probable
} SFX_MINIGAME;

// Groups with a sound or two.
typedef enum _SFX_OTHER {
    SFX_DICTIONARY_MUSIC = SOUND_ID(0), // loops while the dictionary is open
    SFX_TITLE_ARTWORK = SOUND_ID(791), // the artwork screen, which only the demos have
    SFX_TITLE = SOUND_ID(792), // the title screen; the attract mode starts when it ends
} SFX_OTHER;

// The 13 sounds of a character: what playCharacterSound adds to characterSoundIDBases. The names are the developers' own
// labels in the debug sound test (POWER_UP_P, POWER_UP_B, ... in sound_test.c), which are in this order. It has no label for
// the last one, 12, and nothing plays that.
typedef enum _VOICE {
    VOICE_HAPPY = 0, // good contact, a home run, a good throw or assist
    VOICE_POWER_UP_PITCHER = 1, // nothing plays it
    VOICE_POWER_UP_BATTER = 2, // the batter starts to charge
    VOICE_SWING_WIDE = 3, // the batter strikes out on a charged swing, and on a walk
    VOICE_STRUCK_OUT = 4, // the batter strikes out
    VOICE_RELEASE_FAST = 5, // a charged pitch or a strong throw
    VOICE_RELEASE_G_FAST = 6, // a perfect or star pitch
    VOICE_NO_1 = 7, // the character wins
    VOICE_MAX_SWING_OUT = 8, // nothing plays it
    VOICE_LOSE = 9, // the character loses
    VOICE_DEAD_BALL = 10, // the character is hit by a pitch, knocked down or bobbles the ball
    VOICE_FIRE_BALL = 11, // the character is on fire or flies into the wall
    VOICE_COUNT = 13
} VOICE;

// The sounds of each stadium: what playStadiumHazardSound and the emitters add to stadiumHazardSoundIDBases. The sound id
// is the first id of the stadium, given above each enum, plus the value.

// Mario Stadium: sounds 584 to 585.
typedef enum _MARIO_SOUND {
    MARIO_SOUND_SEAGULL = 0,
    MARIO_SOUND_AMBIENT_LOOP = 1, // probable
} MARIO_SOUND;

// Bowser's Castle: sounds 586 to 593. Nothing plays 0, 1 and 7.
typedef enum _CASTLE_SOUND {
    CASTLE_SOUND_FIREBALL_BALL_HIT = 2, // a fireball hits the ball
    CASTLE_SOUND_FIREBALL_LAUNCH = 3,
    CASTLE_SOUND_THWOMP_HIT = 4, // the ball hits a thwomp
    CASTLE_SOUND_THWOMP_SLAM = 5,
    CASTLE_SOUND_LIGHTNING_STRIKE = 6,
} CASTLE_SOUND;

// Wario Palace: sounds 594 to 600.
typedef enum _PALACE_SOUND {
    PALACE_SOUND_SAND_STAR_HIT = 0, // the ball hits a sand star
    PALACE_SOUND_TORNADO_CARRY = 1, // the ball is caught in the tornado; probable
    PALACE_SOUND_CHOMP_LANDING = 2,
    PALACE_SOUND_CHOMP_HOP_PEAK = 3, // a chomp reaches the top of a hop
    PALACE_SOUND_CHOMP_TARGETED = 4, // a chomp goes after a ball or a fielder; probable
    PALACE_SOUND_CHOMP_BALL_HIT = 5, // the ball hits a chomp
    PALACE_SOUND_CHAIN_LINK_CLANK = 6, // probable
} PALACE_SOUND;

// Yoshi Park: sounds 783 to 790.
typedef enum _YOSHI_SOUND {
    YOSHI_SOUND_PLANT_CATCH = 0,
    YOSHI_SOUND_PLANT_SPIT = 1,
    YOSHI_SOUND_PLANT_STAR_HIT = 2, // the ball hits a plant for a star; probable
    YOSHI_SOUND_PLANT_POP_UP = 3, // a plant comes up for the ball
    YOSHI_SOUND_PLANT_KNOCKOUT = 4, // a plant knocks a fielder out
    YOSHI_SOUND_AMBIENT_LOOP = 5,
    YOSHI_SOUND_AMBIENT_A = 6, // at random times; probable
    YOSHI_SOUND_AMBIENT_B = 7, // at random times; probable
} YOSHI_SOUND;

// Peach Garden: sounds 16 to 23. Nothing plays 6.
typedef enum _PEACH_SOUND {
    PEACH_SOUND_NOTE_BLOCK_HIT = 0,
    PEACH_SOUND_USED_BLOCK_HIT = 1,
    PEACH_SOUND_BRICK_BLOCK_HIT = 2,
    PEACH_SOUND_FOUNTAIN_LOOP = 3,
    PEACH_SOUND_BALL_DUST = 4, // the ball kicks up dust
    PEACH_SOUND_FIELDER_DUST = 5, // probable
    PEACH_SOUND_FIELDER_SPLASH = 7,
} PEACH_SOUND;

// DK Jungle: sounds 1 to 15. Nothing plays 13 and 14.
typedef enum _DK_SOUND {
    DK_SOUND_CANNON_FIRE = 0,
    DK_SOUND_BARREL_BOUNCE = 1,
    DK_SOUND_BARREL_ROLL_LOOP = 2, // probable
    DK_SOUND_BARREL_BREAK = 3,
    DK_SOUND_BARREL_HIT_FIELDER = 4,
    DK_SOUND_BARREL_HIT_BY_BALL = 5,
    DK_SOUND_AMBIENT_A = 6, // probable
    DK_SOUND_AMBIENT_B = 7, // probable
    DK_SOUND_KLAPTRAP_CHASE_SPLASH = 8, // splashes of a klaptrap that chases a fielder; probable
    DK_SOUND_KLAPTRAP_HIT = 9,
    DK_SOUND_KLAPTRAP_ATTACH = 10,
    DK_SOUND_KLAPTRAP_FLATTEN = 11,
    DK_SOUND_FIELDER_SPLASH = 12,
} DK_SOUND;

// Toy Field: sounds 34 to 63. Nothing plays 4, 8, 13, 15 and 19.
typedef enum _TOY_FIELD_SOUND {
    TOY_FIELD_SOUND_HIT_RESULT = 0, // single to home run
    TOY_FIELD_SOUND_STEAL_POINTS = 1,
    TOY_FIELD_SOUND_SLOT_REELS_SPIN = 2, // probable
    TOY_FIELD_SOUND_SLOT_REEL_STOP = 3,
    TOY_FIELD_SOUND_BASES_LOADED = 5,
    TOY_FIELD_SOUND_STEAL_ONE_HIT = 6, // steal from one player; probable
    TOY_FIELD_SOUND_STEAL_LEADER_HIT = 7, // steal from the leader; probable
    TOY_FIELD_SOUND_LOSE_POINTS = 9, // probable
    TOY_FIELD_SOUND_SWAP_POINTS = 10,
    TOY_FIELD_SOUND_ALL_HITS = 11,
    TOY_FIELD_SOUND_COIN = 12,
    TOY_FIELD_SOUND_TALLY = 14, // the points tally opens, outside a Grand Prix
    TOY_FIELD_SOUND_STEAL_ONE_START = 16,
    TOY_FIELD_SOUND_STEAL_ALL_START = 17, // steal from all
    TOY_FIELD_SOUND_STEAL_ALL_ARROWS = 18, // probable
    TOY_FIELD_SOUND_PANEL_HIT = 20,
    TOY_FIELD_SOUND_BALL_DESPAWN = 21, // the ball disappears after it hit a panel; probable
    TOY_FIELD_SOUND_FIELDER_CATCH = 22, // probable
    TOY_FIELD_SOUND_WALL_PANEL_HIT = 23,
    TOY_FIELD_SOUND_BALL_BOUNCE = 24,
    TOY_FIELD_SOUND_NEXT_TURN = 25, // the next turn banner
    TOY_FIELD_SOUND_ALL_PANELS_BONUS = 26,
    TOY_FIELD_SOUND_COINS_X2 = 27,
    TOY_FIELD_SOUND_RUNS_SCORED = 28,
    TOY_FIELD_SOUND_HIGH_SCORE_ROW = 29, // a row of the high score table; probable
} TOY_FIELD_SOUND;

// Challenge mode: what playChallengeSound takes, an index into challengeSoundIDs. The sound id is 644 plus the
// value. Nothing plays 10, 18, 19, 22, 47, 53, 54 and 61. Each captain has five sounds in a row, from 18: two to
// talk, one for a win, one for a loss, and a third to talk. Codes in the text of messages play the TALK sounds
// (TEXT_CODE_SOUND in text.c).
typedef enum _CHALLENGE_SOUND {
    CHALLENGE_SOUND_FOOTSTEP = 0,
    CHALLENGE_SOUND_FOOTSTEP_BOWSER = 1,
    CHALLENGE_SOUND_TEXT_TICK = 2,
    CHALLENGE_SOUND_CAPTAIN_BEATEN = 3,
    CHALLENGE_SOUND_AREA_OPEN = 4,
    CHALLENGE_SOUND_BARRIER_BREAK = 5,
    CHALLENGE_SOUND_MINIGAME_START = 6,
    CHALLENGE_SOUND_BOWSER_JR_COUNTER_UP = 7,
    CHALLENGE_SOUND_BOWSER_JR_COUNTER_DOWN = 8,
    CHALLENGE_SOUND_BOWSER_JR_APPEAR = 9,
    CHALLENGE_SOUND_MATCH_START = 11, // a match or Toy Field starts, and a warp ends; probable
    CHALLENGE_SOUND_SHOP_BUY = 12,
    CHALLENGE_SOUND_TEAM_PHOTO = 13,
    CHALLENGE_SOUND_RESULT_WIN = 14,
    CHALLENGE_SOUND_RESULT_LOSS = 15, // also for a draw
    CHALLENGE_SOUND_SHOP_OPEN = 16,
    CHALLENGE_SOUND_WINDOW = 17, // a message window opens or closes
    CHALLENGE_SOUND_WIN_MARIO = 20,
    CHALLENGE_SOUND_LOSS_MARIO = 21,
    CHALLENGE_SOUND_TALK_1_PEACH = 23, // probable
    CHALLENGE_SOUND_TALK_2_PEACH = 24, // probable
    CHALLENGE_SOUND_WIN_PEACH = 25,
    CHALLENGE_SOUND_LOSS_PEACH = 26,
    CHALLENGE_SOUND_TALK_3_PEACH = 27, // probable
    CHALLENGE_SOUND_TALK_1_WARIO = 28, // probable
    CHALLENGE_SOUND_TALK_2_WARIO = 29, // probable
    CHALLENGE_SOUND_WIN_WARIO = 30,
    CHALLENGE_SOUND_LOSS_WARIO = 31,
    CHALLENGE_SOUND_TALK_3_WARIO = 32, // probable
    CHALLENGE_SOUND_TALK_1_DK = 33, // probable
    CHALLENGE_SOUND_TALK_2_DK = 34, // probable
    CHALLENGE_SOUND_WIN_DK = 35,
    CHALLENGE_SOUND_LOSS_DK = 36,
    CHALLENGE_SOUND_TALK_3_DK = 37, // probable
    CHALLENGE_SOUND_TALK_1_YOSHI = 38, // probable
    CHALLENGE_SOUND_TALK_2_YOSHI = 39, // probable
    CHALLENGE_SOUND_WIN_YOSHI = 40,
    CHALLENGE_SOUND_LOSS_YOSHI = 41,
    CHALLENGE_SOUND_TALK_3_YOSHI = 42, // probable
    CHALLENGE_SOUND_TALK_1_BOWSER = 43, // probable
    CHALLENGE_SOUND_TALK_2_BOWSER = 44, // probable
    CHALLENGE_SOUND_WIN_BOWSER = 45,
    CHALLENGE_SOUND_LOSS_BOWSER = 46,
    CHALLENGE_SOUND_TALK_1_BOWSERJR = 48,
    CHALLENGE_SOUND_TALK_2_BOWSERJR = 49,
    CHALLENGE_SOUND_WIN_BOWSERJR = 50,
    CHALLENGE_SOUND_LOSS_BOWSERJR = 51,
    CHALLENGE_SOUND_TALK_3_BOWSERJR = 52,
    CHALLENGE_SOUND_COIN_COUNT = 55,
    CHALLENGE_SOUND_UNLOCK = 56, // a captain, superstar, star item or difficulty is unlocked
    CHALLENGE_SOUND_PLAYERS_JOINED = 57,
    CHALLENGE_SOUND_FINAL_AREA_1 = 58, // frame 166 of the cutscene that opens the final area
    CHALLENGE_SOUND_FINAL_AREA_2 = 59, // frame 246 of the cutscene that opens the final area
    CHALLENGE_SOUND_FINAL_AREA_3 = 60, // frame 316 of the cutscene that opens the final area
    CHALLENGE_SOUND_FINAL_AREA_4 = 62, // frame 326 of the cutscene that opens the final area
    CHALLENGE_SOUND_STARS_EARNED = 63,
    CHALLENGE_SOUND_COINS_GIVEN = 64,
    CHALLENGE_SOUND_CAPTAIN_MARKER_RAISE = 65,
    CHALLENGE_SOUND_SECRET_MAP = 66, // a warp appears with the secret map
    CHALLENGE_SOUND_ITEM_USE = 67,
    CHALLENGE_SOUND_ENDING_TEAM = 68,
} CHALLENGE_SOUND;

#endif // !__MAIN_SOUND_SOUND_IDS_H_
