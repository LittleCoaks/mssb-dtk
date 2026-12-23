#ifndef _BUILDSETTINGS_H
#define _BUILDSETTINGS_H

/* Game versions in build date order. configure.py passes the one being built as VERSION. Its list must match. */
#define VERSION_US_DEMO 0 // 2005-06-07 21:39, the USA and Europe demo
#define VERSION_JP_DEMO 1 // 2005-06-07 22:12
#define VERSION_JP 2      // GYQJ01, 2005-06-22
#define VERSION_US 3      // GYQE01, 2005-07-23
#define VERSION_EU 4      // GYQP01, 2005-09-23

#ifndef VERSION
#define VERSION VERSION_US
#endif

/* The two builds for Japan. Use this for the language, and VERSION for what changed over time. */
#define REGION_JP (VERSION == VERSION_JP || VERSION == VERSION_JP_DEMO)

/* A value that differs between the Japanese builds and the later ones, such as a sprite or text number. */
#if VERSION >= VERSION_US
#define US_JP(us, jp) us
#else
#define US_JP(us, jp) jp
#endif

/* As US_JP, for a value that goes with the language: the USA demo has the USA value. */
#if REGION_JP
#define LANG_US_JP(us, jp) jp
#else
#define LANG_US_JP(us, jp) us
#endif
/* As US_JP, for a value that the demos have their own number for: one for both, or one for each. */
#if VERSION >= VERSION_JP
#define US_JP_DEMO(us, jp, demo) US_JP(us, jp)
#define US_JP_DEMOS(us, jp, us_demo, jp_demo) US_JP(us, jp)
#else
#define US_JP_DEMO(us, jp, demo) demo
#define US_JP_DEMOS(us, jp, us_demo, jp_demo) LANG_US_JP(us_demo, jp_demo)
#endif
/* A value that only the demos have another number for. */
#if VERSION >= VERSION_JP
#define DEMO_VALUE(demo, value) value
#else
#define DEMO_VALUE(demo, value) demo
#endif
/* A value that differs between the European release and the earlier ones. A value that depends on the frame rate
 * the player picked goes through main/system/video_rate.h. */
#if VERSION >= VERSION_EU
#define EU_VALUE(eu, us) eu
#else
#define EU_VALUE(eu, us) us
#endif

/* A value that differs in all three. */
#define EU_US_JP(eu, us, jp) EU_VALUE(eu, US_JP(us, jp))

// The following are constants that mods might be interested in tweaking.
// #define GENERATOR_CACHE_HEAP_SIZE 0xA000
// #define CHALLENGE_COURSE_COUNT    30

#endif
