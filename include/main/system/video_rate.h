#ifndef __SYSTEM_VIDEO_RATE_H_
#define __SYSTEM_VIDEO_RATE_H_

#include "main/system/system_state.h"

/* The European release runs at 60 or 50 frames a second. The player picks one at boot, and g_System.is50Hz
 * holds the choice. The game steps once per frame, so its tuning tables have a row for each rate, and a count of
 * frames written in the code goes through FRAMES. The other releases only run at 60. */
#if VERSION >= VERSION_EU
#define VIDEO_RATES 2                // the rows of a table: 60 Hz, 50 Hz
#define VIDEO_RATE g_System.is50Hz   // the row in use
#define FRAMES(n) framesAtVideoRate(n)
#define FRAMES_PER_SECOND framesPerSecond
#define BOTH_RATES(at60Hz, at50Hz) at60Hz, at50Hz // for a table whose last index is the rate
#define ANIMATION_STEP animationFrameStep          // how far an animation moves in a frame
#define SCALE_TO_FRAME(x, scale) ((x) * (scale))
#define FRAME_SCALE (g_System.is50Hz ? 1.2f : 1.0f) // for a change per frame
#define SCALE_VEC_TO_FRAME(v, scale) PSVECScale(v, scale, v)
#define IS_ANIMATION_FRAME(frame, frameAt60Hz) isAnimationFrame(frame, frameAt60Hz)
#define IS_LOOP_START(frame) ((frame) - animationFrameStep < 0.0f) // for the frames since a loop began

int framesAtVideoRate(int framesAt60Hz);
void setVideoRate(BOOL is50Hz);

// main/frontend/menu_graphics_load.c
extern s32 videoIs50Hz;        // the video mode; g_System.is50Hz follows it
extern s32 framesPerSecond;    // 50 or 60
extern f32 animationFrameStep; // how far a character animation moves in a frame: 0.5 at 60 Hz, 0.6 at 50 Hz
s32 isVideoRateChosen(void);
void setVideoRateChosen(s32 chosen);
BOOL isAnimationFrame(f32 frame, f32 frameAt60Hz);
void changeVideoRate(s32 is50Hz);
void initVideoRate(s32 is50Hz);
#else
#define VIDEO_RATES 1
#define VIDEO_RATE 0
#define FRAMES(n) (n)
#define FRAMES_PER_SECOND 60
#define BOTH_RATES(at60Hz, at50Hz) at60Hz
#define ANIMATION_STEP 0.5f
#define FRAME_SCALE 1.0f
#define SCALE_TO_FRAME(x, scale) (x)
#define SCALE_VEC_TO_FRAME(v, scale) ((void)0)
#define IS_ANIMATION_FRAME(frame, frameAt60Hz) ((frame) == (frameAt60Hz))
#define IS_LOOP_START(frame) (0.0f == (frame))
#endif

#endif // !__SYSTEM_VIDEO_RATE_H_
