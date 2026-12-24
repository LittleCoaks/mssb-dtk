#ifndef __GAME_FRAME_COUNTS_H_
#define __GAME_FRAME_COUNTS_H_

#include "main/system/video_rate.h"

/* Counts of frames that the European release keeps in two tables with a column for each video rate. The other
 * releases have them as numbers in the code. */
#if VERSION >= VERSION_EU
extern s16 batterFrameCounts[7][VIDEO_RATES];
extern s16 fielderFrameCounts[14][VIDEO_RATES];
#define BATTER_FRAME_COUNT(row, at60Hz) batterFrameCounts[row][VIDEO_RATE]
#define FIELDER_FRAME_COUNT(row, at60Hz) fielderFrameCounts[row][VIDEO_RATE]
#else
#define BATTER_FRAME_COUNT(row, at60Hz) (at60Hz)
#define FIELDER_FRAME_COUNT(row, at60Hz) (at60Hz)
#endif

// Row 4 of batterFrameCounts and row 0 of fielderFrameCounts are never read.
#define BATTER_RUN_DELAY_FRAMES BATTER_FRAME_COUNT(0, 30)       // from the hit until the batter starts to run
#define HOME_RUN_WATCH_FRAMES BATTER_FRAME_COUNT(1, 90)         // the same after a home run
#define BUNT_WATCH_FRAMES BATTER_FRAME_COUNT(2, 5)              // from a fair bunt until the batter's animation may change
#define BATTER_FIDGET_FRAMES BATTER_FRAME_COUNT(3, 600)         // the wait for a pitch before the batter fidgets
#define LAST_CHARGE_START_FRAMES BATTER_FRAME_COUNT(5, 8)       // left of the windup when a charge has to have started
#define SWING_ANIM_LEAD_FRAMES BATTER_FRAME_COUNT(6, 6)         // before the ball reaches the batter, when the swing animation starts

#define SLIDE_OR_BODY_CHECK_FRAMES FIELDER_FRAME_COUNT(1, 6)    // left of a slide when a tag is decided, and from the throw's arrival until a body check can happen
#define TAG_COMPLETE_FRAMES FIELDER_FRAME_COUNT(2, 1)           // from the start of a tag until it lands, and how far a chasing fielder is projected
#define TAG_ANIMATION_FRAMES FIELDER_FRAME_COUNT(3, 15)         // length of a tag
#define CATCHER_WAIT_FRAMES FIELDER_FRAME_COUNT(4, 45)          // that the catcher waits after a third strike gets away
#define FIELDER_SETTLE_FRAMES FIELDER_FRAME_COUNT(5, 60)        // from the start of a pitch until fielders are in place
#define THROW_BUFFER_FRAMES FIELDER_FRAME_COUNT(6, 15)          // from the pickup, while a throw can be buffered during the catch animation
#define CATCHER_HOME_PLATE_FRAMES FIELDER_FRAME_COUNT(7, 120)   // from the hit, while the catcher watches a runner from third
#define TAG_DELAY_FRAMES FIELDER_FRAME_COUNT(8, 15)             // from the pickup until a runner can be tagged
#define FIELDER_STOP_FRAMES FIELDER_FRAME_COUNT(9, 30)          // with 15 more, the most that movingFramesCounter counts down
#define FIELDER_ACCEL_FRAMES FIELDER_FRAME_COUNT(10, 15)        // to reach full speed
#define FLY_BALL_LANDING_FRAMES FIELDER_FRAME_COUNT(11, 120)    // left before a fly ball lands, when the fielder under it looks up
#define THROW_WINDUP_FRAMES FIELDER_FRAME_COUNT(12, 15)         // the estimate before a throw was made
#define LONG_THROW_WINDUP_FRAMES FIELDER_FRAME_COUNT(13, 45)    // the estimate while g_FieldingLogic._010d is set

#endif // !__GAME_FRAME_COUNTS_H_
