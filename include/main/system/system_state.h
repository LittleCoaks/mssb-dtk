#ifndef __SYSTEM_SYSTEM_STATE_H_
#define __SYSTEM_SYSTEM_STATE_H_

#include "mssbTypes.h"

/* SystemState.bootEntry: where the boot scenes start. */
typedef enum _BOOT_ENTRY {
    BOOT_ENTRY_COLD = 0,   // power on: health warning, logos, movie, title
    BOOT_ENTRY_RESET = 1,  // restarted by the game's own reset: logos, movie, title
    BOOT_ENTRY_TITLE = 2,  // back from the demo match: title only
#if VERSION < VERSION_JP // only the demos have this screen
    BOOT_ENTRY_ARTWORK = 3, // artwork screen, then title
#endif
} BOOT_ENTRY;

/* SystemState.demoState */
typedef enum _DEMO_STATE {
    DEMO_STATE_NONE = 0,
    DEMO_STATE_RUNNING = 1,
    DEMO_STATE_ENDED = 2,
} DEMO_STATE;

/* State that outlives a REL: the loader's heap range, the reset, and what the next REL reads.
 * Offsets are for the USA release; the Japanese one has no reset code and one more byte. */
typedef struct SystemState {
    /* 0x00 */ u32 heapLo;           // moved up once the resident data is loaded
    /* 0x04 */ u32 heapHi;
    /* 0x08 */ u32 heapLoAfterRel;
#if VERSION >= VERSION_US
    /* 0x0C */ u32 resetCode;        // OSGetResetCode at boot; the game's reset passes 1, plus 2 for progressive scan
#endif
    /* 0x10 */ u8 _10[0x1C - 0x10];
    /* 0x1C */ u8 matchExitCode;     // nonzero: game.rel is done
    /* 0x1D */ u8 menuEntry;         // MENU_ENTRY
    /* 0x1E */ u8 _1E;
    /* 0x1F */ u8 rumbleOn;
    /* 0x20 */ u8 resetAllowed;
    /* 0x21 */ u8 consoleMenuRequested; // reset to the GameCube menu
#if VERSION >= VERSION_JP // the demos have one byte less here; purpose unknown
    /* 0x22 */ u8 _22;
#endif
    /* 0x23 */ u8 resetComboReleased; // the reset buttons have been up for 5 frames
    /* 0x24 */ u8 _24;            // in the demos, 1 lets the game reset itself after 3,600 frames without input
#if VERSION <= VERSION_JP
    /* 0x21 in GYQJ01 */ u8 restartedByGame; // the reset code was 1
#endif
    /* 0x25 */ u8 unk25;             // cleared by the loader every frame
    /* 0x26 */ u8 unk26;             // cleared by the loader every frame
    /* 0x27 */ u8 titlePort;         // the port that pressed Start on the title screen
    /* 0x28 */ u8 animationsFrozen;
    /* 0x29 */ u8 bootEntry;         // BOOT_ENTRY
    /* 0x2A */ u8 demoState;         // DEMO_STATE
#if VERSION >= VERSION_EU
    /* 0x2B */ u8 is50Hz;            // 0 at 60 Hz, 1 at 50 Hz (video_rate.h)
    /* 0x2C */ u8 _2C[0x30 - 0x2C];
#elif VERSION >= VERSION_US
    /* 0x2B */ u8 _2B[0x30 - 0x2B];
#endif
} SystemState; // size 0x30, 0x28 in GYQJ01

extern SystemState g_System;

/* OSGetResetCode's bit for a restart that the game asked for. The low bits are the code it passed. */
#define OS_RESET_CODE_FROM_GAME 0x80000000
#if VERSION >= VERSION_EU
#define RESET_CODE_60HZ 2
#define RESET_CODE_HEALTH_WARNING_SHOWN 4 // start from the logos
#define RESET_CODE_VIDEO_RATE_CHOSEN 8    // don't ask for 50 or 60 Hz again
#define HAS_RESET_CODE(bit) ((g_System.resetCode & (OS_RESET_CODE_FROM_GAME | (bit))) == (OS_RESET_CODE_FROM_GAME | (bit)))
#endif

#endif // !__SYSTEM_SYSTEM_STATE_H_
