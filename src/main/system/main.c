#include "main/system/File_0x80008fd0.h"
#include "main/system/File_0x80009180.h"
#include "main/graphics/graphic.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80035168.h"
#include "main/system/system_state.h"
#include "main/file/dvd_cancel.h"
#include "main/graphics/graphic_state.h"
#include "main/movie/movie.h"
#include "Dolphin/pad.h"
#include "static/UnknownHomes_Static.h"
#include "game/match_setup/game_rel_entry.h"
#include "main/frontend/File_0x80050fe8.h"
#include "main/effects/particle_effects.h"
#include "main/system/progressive_mode.h"
#include "main/system/scene_task_run.h"
#include "main/system/controller_init.h"
#include "main/sound/File_0x800219b4.h"
#include "main/sound/sound.h"
#include "main/file/character_files.h"
#include "main/file/dvd_init.h"
#include "main/text/text.h"
#include "main/graphics/screen_capture.h"
#include "main/graphics/shadow_map.h"
#include "main/system/video_rate.h"
#include "main/frontend/mb_subfunc.h"

/* Holding all three for 30 frames requests a reset. */
#define RESET_COMBO (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)
#define RESET_COMBO_FRAMES 30

// 0x80008E00-0x800096DC: one translation unit by its .sbss (docs/splits.md,
// 2026-11-21): main, the former File_0x80008fd0.c (PostRetraceCallback) and
// the unowned setBlackScreenCallback ... registerBaseSceneTasks, which have no C yet.

extern void initDebugFontTexture(void);
extern void initUISystem(void);
extern void resetUIRecords(void);
extern void VIWaitForRetrace(void);
extern void loadDefaultMinigameRecords(void);
extern s32 OSWaitSemaphore(void *sem);
extern void *GXSetCurrentGXThread(void);
extern void wakeDrawThread(s32 a);
extern void applyCharacterActorControls(void);
extern void drawShadowMap(void);
extern void drawScene3D(void);
extern s32 restoreMasterVolume(void (*fn)(void));
extern s32 muteMasterVolume(void (*fn)(void));
extern void flushSpriteLayers(void);
extern s32 rand(void);
#if VERSION <= VERSION_JP
extern void OSReport(const char* format, ...);
// These follow character_tables.c's strings with no 8-byte alignment between, so the two files were
// probably one. Both are defined there.
extern const char lbl_800E4DCC[];
extern const char lbl_800E4DEC[];
#endif

SystemState g_System;

/* The two per-frame draw-callback lists (0x40 each), indexed by drawBufferIndex. */
static u8 drawCallbackLists[0x80];

/* .sbss, declared in reverse address order (MWCC emits .sbss last-declared first). */
MenuControl* menuControlVariables;
u8 lbl_803CBBC4[8];
u8 resetButtonPressed;
u8 resetComboTriggered;
u8 drawBufferIndex;
void* activeDecoder;
void (*blackScreenCallback)(void);
u8 resetComboReleasedFrames;
#if VERSION >= VERSION_US
s32 resetComboHeldFrames;
s32 resetEnabled;
s32 mutedForDiscError;
#else
u8 resetComboHeldFrames;
#endif
u8 discErrorActive;
s32 discErrorStatus;

/* All-zero clear colour (black) used when shadows are drawn. */
__declspec(section ".sdata2") const u32 shadowClearColor;

#if VERSION >= VERSION_EU
s32 screenHeights[2][3] = {
    { 448, 448, 448 }, // 60 Hz
    { 496, 496, 496 }, // 50 Hz
};
static u32 motorsOff[4] = { PAD_MOTOR_STOP_HARD, PAD_MOTOR_STOP_HARD, PAD_MOTOR_STOP_HARD, PAD_MOTOR_STOP_HARD };

extern void OSReport(const char* format, ...);
extern const char motorsOffMessage[];
#endif

extern void updateModelAnimations(void);

void setBlackScreenCallback(void (*callback)(void)) {
    blackScreenCallback = callback;
}

// Records whether the drive reports an error, and which one.
static inline void updateDiscErrorStatus(void) {
    switch (*(s8*)&g_DiskLoader.driveStatus) {
    case DVD_STATE_END:
        discErrorActive = 0;
        break;
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_RETRY:
        discErrorStatus = *(s8*)&g_DiskLoader.driveStatus;
        discErrorActive = 1;
        break;
    }
}

// Counts the reset combo; returns nonzero when main should leave its loop.
static inline s32 resetRequested(u8 cur) {
    u16 held;

    held = g_PadInput[0].hold;
#if VERSION >= VERSION_US
    if (resetEnabled != 0)
#endif
    {
        if ((held & RESET_COMBO) != RESET_COMBO) {
            if (g_System.resetAllowed == 0 || g_System.resetComboReleased == 0) {
                if (resetComboReleasedFrames >= 5) {
                    g_System.resetComboReleased = 1;
                }
            }
            resetComboHeldFrames = 0;
            resetComboReleasedFrames = resetComboReleasedFrames + 1;
        } else {
            if (g_System.resetAllowed != 0 && g_System.resetComboReleased != 0) {
                resetComboReleasedFrames = 0;
                resetComboHeldFrames = resetComboHeldFrames + 1;
            }
        }
#if VERSION >= VERSION_US
        if ((u32)resetComboHeldFrames >= RESET_COMBO_FRAMES) {
#else
        if (resetComboHeldFrames >= RESET_COMBO_FRAMES) {
#endif
            resetComboTriggered = 1;
        }
    }

    if (g_System.consoleMenuRequested != 0) {
        return 1;
    }
    if (resetButtonPressed != 0 || resetComboTriggered != 0) {
        if (OSGetResetButtonState() == 0 && !(cur != 0 && *(s8*)&g_DiskLoader.driveStatus == DVD_STATE_FATAL_ERROR)) {
            if (g_System.resetAllowed != 0) {
                return 1;
            }
        }
    }
    return 0;
}

#if VERSION >= VERSION_US
s32 checkResetRequested(void) {
    updateDiscErrorStatus();
    return resetRequested(discErrorActive);
}
#endif


void PostRetraceCallback(u32 retraceCount) {
#if VERSION >= VERSION_US
    if (OSGetResetButtonState() && resetEnabled != 0) {
#else
    if (OSGetResetButtonState()) {
#endif
        resetButtonPressed = 1;
    }
}

#if VERSION >= VERSION_US
void enableReset(void) {
    resetEnabled = TRUE;
}
#endif

void* setActiveDecoder(void* p) {
    void* old = activeDecoder;

    activeDecoder = p;
    return old;
}

u8 isDiscErrorActive(void) {
    updateDiscErrorStatus();
    return discErrorActive;
}

void uiDrawTask(void) {
    updateAndDrawUIRecords();
}

void modelAnimationTask(void) {
    updateDiscErrorStatus();
    if (discErrorActive != 1) {
        updateModelAnimations();
    }
}

void registerBaseSceneTasks(void) {
    insertSceneTask(modelAnimationTask, 0x6000);
    insertSceneTask(uiDrawTask, 0x7000);
}

// Nothing in the European release, which has already stopped them.
static inline void stopMotors(void) {
#if VERSION <= VERSION_US
    PADControlMotor(0, PAD_MOTOR_STOP_HARD);
    PADControlMotor(1, PAD_MOTOR_STOP_HARD);
    PADControlMotor(2, PAD_MOTOR_STOP_HARD);
    PADControlMotor(3, PAD_MOTOR_STOP_HARD);
#endif
}

void main(void) {
    void* sem;
    u32 mode = 0;
    s32 ret;
    u32 status;
    u16 token;
    u8 cur;
#if VERSION >= VERSION_EU
    u32 code;

    OSReport("start!");
#endif
    initRenderMode(NULL, 0x40000, 0x10);
    initShadowMaps(1);
    initDiscErrorTexture();
    initDebugFontTexture();
    initializeDVDSystem();
    setDiskReadTimeout(1, 0x438);
    StartThreadForReadingFromDisk();
    f_initSound();
    initInputDevices();
    resetAllDrawingStructs_tonop();
    initDrawCallbackList((DrawCallbackNode *)(drawCallbackLists + (drawBufferIndex << 6)), 0x10);
    initMemoryCards();
    DrawShadows(0);
    initUISystem();
    resetUIRecords();
    resetButtonPressed = 0;
    resetComboTriggered = 0;
    VISetPostRetraceCallback(PostRetraceCallback);
#if VERSION >= VERSION_EU
    resetEnabled = TRUE;
    g_System.resetAllowed = 1;
    g_System.resetComboReleased = 1;
#elif VERSION >= VERSION_US
    g_System.resetAllowed = 0;
#else
    g_System.resetAllowed = 1;
#endif
#if VERSION <= VERSION_US
    g_System.resetComboReleased = 0;
#endif
    g_System.consoleMenuRequested = 0;
#if VERSION >= VERSION_US
    g_System.resetCode = OSGetResetCode();
#else
    g_System.restartedByGame = OSGetResetCode() == 1;
#endif
    initParticleSystem();
    initScreenBlur();
    resetEffectState();
    g_System.animationsFrozen = 0;
    resetCharGridTransitions();
#if VERSION >= VERSION_EU
    if (HAS_RESET_CODE(RESET_CODE_VIDEO_RATE_CHOSEN)) {
        initVideoRate(OSGetEuRgb60Mode() == 0);
    } else {
        initVideoRate(1);
    }
    setHealthWarningShown(HAS_RESET_CODE(RESET_CODE_HEALTH_WARNING_SHOWN));
    setVideoRateChosen(HAS_RESET_CODE(RESET_CODE_VIDEO_RATE_CHOSEN));
#endif
    loadDefaultMinigameRecords();

    sem = &g_Graphic.doneSemaphore;
    do {
        if (mode == 0) {
            applyCharacterActorControls();
            drawShadowMap();
        }
        wakeDrawThread(1);
        OSWaitSemaphore(sem);
        GXSetCurrentGXThread();
        if (mode == 0) {
            drawScene3D();
        }
        wakeDrawThread(0);
        drawBufferIndex ^= 1;
        readControllers();
        initDrawCallbackList((DrawCallbackNode *)(drawCallbackLists + (drawBufferIndex << 6)), 0x10);

        updateDiscErrorStatus();

        cur = discErrorActive;
        if (mode != cur) {
#if VERSION >= VERSION_US
            if (cur == 0) {
                ret = restoreMasterVolume((void (*)(void))checkResetRequested);
                mutedForDiscError = 0;
            } else {
                ret = muteMasterVolume((void (*)(void))checkResetRequested);
                mutedForDiscError = 1;
            }
            if (ret != 0) {
                break;
            }
#else
            if (cur == 0) {
                sndMasterVolume(0x7F, 1, 1, 1);
            } else {
                sndMasterVolume(0, 1, 1, 1);
            }
#endif
        }
        mode = cur;

        if (activeDecoder != NULL) {
            status = movie_getStatus(activeDecoder);
            if ((s32)cur != 0 && (status == MOVIE_PLAYING || (status & MOVIE_STATUS_DRIVE_ERROR) != 0)) {
                movie_pause(activeDecoder);
            } else if ((s32)cur == 0 && movie_getStatus(activeDecoder) == MOVIE_PAUSED) {
                movie_play(activeDecoder, ((MovieDecoder *)activeDecoder)->mode);
            }
        }

        if (cur != 0) {
            setDiscErrorScreen(discErrorStatus);
        } else {
            runSceneTasks();
            flushSpriteLayers();
        }

        OSWaitSemaphore(sem);
        GXSetCurrentGXThread();
        captureBlurFrame();
        while (*(volatile u8 *)&g_Graphic.drawing != 0) {
        }
        GXSetCurrentGXThread();
        GXFlush();
        if (GetDrawShadows() != 0) {
            GXColor clear = *(GXColor *)&shadowClearColor;
            GXSetCopyClear(clear, 0x00FFFFFF);
        }

        waitRetraceAndCopyDisp();
        if (blackScreenCallback != NULL) {
            VISetBlack(TRUE);
            VIFlush();
            VIWaitForRetrace();
#if VERSION >= VERSION_EU
            ((void (*)(s32))blackScreenCallback)(videoIs50Hz != 1);
#else
            getProgressiveMode();
            blackScreenCallback();
#endif
            VISetBlack(FALSE);
            VIFlush();
            VIWaitForRetrace();
        }

        blackScreenCallback = NULL;
    } while (!resetRequested(cur));

#if VERSION >= VERSION_EU
    PADControlAllMotors(motorsOff);
    OSReport(motorsOffMessage);
#endif
#if VERSION >= VERSION_US
    DVDDumpWaitingQueue();
#endif
    GXSetCurrentGXThread();
    token = (u16)rand();
    GXSetDrawSync(token);
    GXFlush();
    while (GXReadDrawSync() != token) {
    }
#if VERSION >= VERSION_US
    AIRegisterStreamCallback(0);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
#endif
    soundQuit();
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    recalibrateControllers();

    if (g_System.consoleMenuRequested != 0) {
#if VERSION <= VERSION_JP
        OSReport(lbl_800E4DCC);
#endif
        stopMotors();
        OSResetSystem(1, 0, 1);
    } else {
#if VERSION >= VERSION_US
        mode = 0;
        if (DVDCheckDisk() != 0 && mutedForDiscError == 0
#if VERSION >= VERSION_EU
            && DVDGetDriveStatus() != DVD_STATE_WAITING
#endif
        ) {
            mode = 1;
        }
        mode = (mode == 0);
#else
        OSReport(lbl_800E4DEC);
#endif
        stopMotors();
#if VERSION >= VERSION_EU
        if (!mode) {
            code = (videoIs50Hz != 1 ? RESET_CODE_60HZ : 0) | 1 | (isHealthWarningShown() ? RESET_CODE_HEALTH_WARNING_SHOWN : 0) |
                   (isVideoRateChosen() ? RESET_CODE_VIDEO_RATE_CHOSEN : 0);
        } else {
            code = 1;
        }
        OSResetSystem(mode, code, 0);
#elif VERSION >= VERSION_US
        OSResetSystem(mode, (getProgressiveMode() ? 2 : 0) | 1, 0);
#else
        if (resetComboTriggered) {
            OSResetSystem(0, 1, 0);
        } else {
            OSResetSystem(0, 1, 0);
        }
#endif
    }
}
