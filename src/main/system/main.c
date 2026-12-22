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

/* Holding all three for 30 frames requests a reset. */
#define RESET_COMBO (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)
#define RESET_COMBO_FRAMES 30

// 0x80008E00-0x800096DC: one translation unit by its .sbss (docs/splits.md,
// 2026-11-21): main, the former File_0x80008fd0.c (PostRetraceCallback) and
// the unowned setBlackScreenCallback ... registerBaseSceneTasks, which have no C yet.

extern void initShadowMaps(s32 a);
extern void initDiscErrorTexture(void);
extern void initDebugFontTexture(void);
extern void initializeDVDSystem(void);
extern void setDiskReadTimeout(s32 a, s32 b);
extern void StartThreadForReadingFromDisk(void);
extern void f_initSound(void);
extern void initInputDevices(void);
extern void resetAllDrawingStructs_tonop(void);
extern void initMemoryCards(void);
extern void initUISystem(void);
extern void resetUIRecords(void);
extern void VIFlush(void);
extern void VIWaitForRetrace(void);
extern u32 OSGetResetCode(void);
extern void initParticleSystem(void);
extern void initScreenBlur(void);
extern void resetEffectState(void);
extern void resetCharGridTransitions(void);
extern void loadDefaultMinigameRecords(void);
extern s32 OSWaitSemaphore(void *sem);
extern void *GXSetCurrentGXThread(void);
extern void GXFlush(void);
extern void GXSetDrawSync(u16 token);
extern u16 GXReadDrawSync(void);
extern void wakeDrawThread(s32 a);
extern void applyCharacterActorControls(void);
extern void drawShadowMap(void);
extern void drawScene3D(void);
extern void readControllers(void);
extern s32 restoreMasterVolume(void (*fn)(void));
extern s32 muteMasterVolume(void (*fn)(void));
extern void setDiscErrorScreen(s32 a);
extern void runSceneTasks(void);
extern void flushSpriteLayers(void);
extern void captureBlurFrame(void);
extern u8 GetDrawShadows(void);
extern void DrawShadows(u8 enable);
extern void waitRetraceAndCopyDisp(void);
extern s32 getProgressiveMode(void);
extern void DVDDumpWaitingQueue(void);
extern s32 rand(void);
extern void AIResetStreamSampleCount(void);
extern void AISetStreamPlayState(u32 state);
extern void soundQuit(void);
extern void recalibrateControllers(void);

SystemState g_System;

/* The two per-frame draw-callback lists (0x40 each), indexed by drawBufferIndex. */
static u8 drawCallbackLists[0x80];

/* .sbss, declared in reverse address order (MWCC emits .sbss last-declared first). */
void* menuControlVariables;
u8 lbl_803CBBC4[8];
u8 resetButtonPressed;
u8 resetComboTriggered;
u8 drawBufferIndex;
void* activeDecoder;
void (*blackScreenCallback)(void);
u8 resetComboReleasedFrames;
s32 resetComboHeldFrames;
s32 resetEnabled;
s32 mutedForDiscError;
u8 discErrorActive;
s32 discErrorStatus;

/* All-zero clear colour (black) used when shadows are drawn. */
__declspec(section ".sdata2") const u32 shadowClearColor;

extern void updateModelAnimations(void);

void setBlackScreenCallback(void (*callback)(void)) {
    blackScreenCallback = callback;
}

// Records whether the drive reports an error, and which one.
static inline void updateDiscErrorStatus(void) {
    switch (*(s8*)&g_DiskLoader.driveStatus) {
    case 0:
        discErrorActive = 0;
        break;
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        discErrorStatus = *(s8*)&g_DiskLoader.driveStatus;
        discErrorActive = 1;
        break;
    }
}

// Counts the reset combo; returns nonzero when main should leave its loop.
static inline s32 resetRequested(u8 cur) {
    u16 held;

    held = g_PadInput[0].hold;
    if (resetEnabled != 0) {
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
        if ((u32)resetComboHeldFrames >= RESET_COMBO_FRAMES) {
            resetComboTriggered = 1;
        }
    }

    if (g_System.consoleMenuRequested != 0) {
        return 1;
    }
    if (resetButtonPressed != 0 || resetComboTriggered != 0) {
        if (OSGetResetButtonState() == 0 && !(cur != 0 && *(s8*)&g_DiskLoader.driveStatus == -1)) {
            if (g_System.resetAllowed != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 checkResetRequested(void) {
    updateDiscErrorStatus();
    return resetRequested(discErrorActive);
}


void PostRetraceCallback(u32 retraceCount) {
    if (OSGetResetButtonState() && resetEnabled != 0) {
        resetButtonPressed = 1;
    }
}

void enableReset(void) {
    resetEnabled = TRUE;
}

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

void main(void) {
    void* sem;
    u32 mode = 0;
    s32 ret;
    u32 status;
    u16 token;
    u8 cur;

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
    g_System.resetAllowed = 0;
    g_System.resetComboReleased = 0;
    g_System.consoleMenuRequested = 0;
    g_System.resetCode = OSGetResetCode();
    initParticleSystem();
    initScreenBlur();
    resetEffectState();
    g_System.animationsFrozen = 0;
    resetCharGridTransitions();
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
        }
        mode = cur;

        if (activeDecoder != NULL) {
            status = movie_getStatus(activeDecoder);
            if ((s32)cur != 0 && (status == 1 || (status & 0x80000000) != 0)) {
                movie_pause(activeDecoder);
            } else if ((s32)cur == 0 && movie_getStatus(activeDecoder) == 2) {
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
            VISetBlack(1);
            VIFlush();
            VIWaitForRetrace();
            getProgressiveMode();
            blackScreenCallback();
            VISetBlack(0);
            VIFlush();
            VIWaitForRetrace();
        }

        blackScreenCallback = NULL;
    } while (!resetRequested(cur));

    DVDDumpWaitingQueue();
    GXSetCurrentGXThread();
    token = (u16)rand();
    GXSetDrawSync(token);
    GXFlush();
    while (GXReadDrawSync() != token) {
    }
    AIRegisterStreamCallback(0);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
    soundQuit();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    recalibrateControllers();

    if (g_System.consoleMenuRequested != 0) {
        PADControlMotor(0, PAD_MOTOR_STOP_HARD);
        PADControlMotor(1, PAD_MOTOR_STOP_HARD);
        PADControlMotor(2, PAD_MOTOR_STOP_HARD);
        PADControlMotor(3, PAD_MOTOR_STOP_HARD);
        OSResetSystem(1, 0, 1);
    } else {
        mode = 0;
        if (DVDCheckDisk() != 0 && mutedForDiscError == 0) {
            mode = 1;
        }
        mode = (mode == 0);
        PADControlMotor(0, PAD_MOTOR_STOP_HARD);
        PADControlMotor(1, PAD_MOTOR_STOP_HARD);
        PADControlMotor(2, PAD_MOTOR_STOP_HARD);
        PADControlMotor(3, PAD_MOTOR_STOP_HARD);
        OSResetSystem(mode, (getProgressiveMode() ? 2 : 0) | 1, 0);
    }
}
