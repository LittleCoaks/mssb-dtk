#include "main/system/File_0x80008fd0.h"
#include "main/system/File_0x80009180.h"
#include "main/graphics/graphic.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80035168.h"

/* START | X | B (PAD_BUTTON_*; Dolphin/pad.h clashes with the local OS prototypes here): holding
 * all three for 30 frames requests a reset. */
#define RESET_COMBO 0x1600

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
extern void fn_80052188(void);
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
extern u32 fn_800AD490(void *p);
extern void fn_800AD914(void *p);
extern void fn_800AD95C(void *p, u8 b);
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
extern void AIRegisterStreamCallback(s32 cb);
extern void AIResetStreamSampleCount(void);
extern void AISetStreamPlayState(u32 state);
extern void soundQuit(void);
extern void recalibrateControllers(void);
extern void PADControlMotor(s32 chan, u32 command);
extern void OSResetSystem(s32 reset, u32 code, s32 doForceMenu);
extern s32 DVDCheckDisk(void);

extern u8 g_PadInput[0x80];
extern u8 g_Graphic[0x398];
extern s8 lbl_803C6CF8[0x708];
u8 lbl_80366158[0x30]; // the state of the REL loader and of the reset
extern s32 OSGetResetButtonState(void);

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
s32 lbl_803CBBA8;
u8 g_SceneMode;
s32 lbl_803CBBA0;

/* All-zero clear colour (black) used when shadows are drawn. */
__declspec(section ".sdata2") const u32 lbl_803CD300;

extern void updateModelAnimations(void);

void setBlackScreenCallback(void (*callback)(void)) {
    blackScreenCallback = callback;
}

// Latches the selected-scene mode (lbl_803CBBA0/g_SceneMode) from the scene id.
static inline void updateSceneMode(void) {
    switch (lbl_803C6CF8[0x722]) {
    case 0:
        g_SceneMode = 0;
        break;
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        lbl_803CBBA0 = lbl_803C6CF8[0x722];
        g_SceneMode = 1;
        break;
    }
}

// Mode update plus the reset-combo counters; returns nonzero when main should leave its loop.
static inline s32 resetRequested(u8 cur) {
    u16 held;

    held = *(u16*)g_PadInput;
    if (resetEnabled != 0) {
        if ((held & RESET_COMBO) != RESET_COMBO) {
            if (lbl_80366158[0x20] == 0 || lbl_80366158[0x23] == 0) {
                if (resetComboReleasedFrames >= 5) {
                    lbl_80366158[0x23] = 1;
                }
            }
            resetComboHeldFrames = 0;
            resetComboReleasedFrames = resetComboReleasedFrames + 1;
        } else {
            if (lbl_80366158[0x20] != 0 && lbl_80366158[0x23] != 0) {
                resetComboReleasedFrames = 0;
                resetComboHeldFrames = resetComboHeldFrames + 1;
            }
        }
        if ((u32)resetComboHeldFrames >= 0x1E) {
            resetComboTriggered = 1;
        }
    }

    if (lbl_80366158[0x21] != 0) {
        return 1;
    }
    if (resetButtonPressed != 0 || resetComboTriggered != 0) {
        if (OSGetResetButtonState() == 0 && !(cur != 0 && lbl_803C6CF8[0x722] == -1)) {
            if (lbl_80366158[0x20] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 checkResetRequested(void) {
    updateSceneMode();
    return resetRequested(g_SceneMode);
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

u8 getSceneMode(void) {
    updateSceneMode();
    return g_SceneMode;
}

void uiDrawTask(void) {
    updateAndDrawUIRecords();
}

void modelAnimationTask(void) {
    updateSceneMode();
    if (g_SceneMode != 1) {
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
    lbl_80366158[0x20] = 0;
    lbl_80366158[0x23] = 0;
    lbl_80366158[0x21] = 0;
    *(u32 *)(lbl_80366158 + 0xC) = OSGetResetCode();
    initParticleSystem();
    initScreenBlur();
    resetEffectState();
    lbl_80366158[0x28] = 0;
    fn_80052188();
    loadDefaultMinigameRecords();

    sem = g_Graphic + 0x388;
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

        updateSceneMode();

        cur = g_SceneMode;
        if (mode != cur) {
            if (cur == 0) {
                ret = restoreMasterVolume((void (*)(void))checkResetRequested);
                lbl_803CBBA8 = 0;
            } else {
                ret = muteMasterVolume((void (*)(void))checkResetRequested);
                lbl_803CBBA8 = 1;
            }
            if (ret != 0) {
                break;
            }
        }
        mode = cur;

        if (activeDecoder != NULL) {
            status = fn_800AD490(activeDecoder);
            if ((s32)cur != 0 && (status == 1 || (status & 0x80000000) != 0)) {
                fn_800AD914(activeDecoder);
            } else if ((s32)cur == 0 && fn_800AD490(activeDecoder) == 2) {
                fn_800AD95C(activeDecoder, ((u8 *)activeDecoder)[0x1B9]);
            }
        }

        if (cur != 0) {
            setDiscErrorScreen(lbl_803CBBA0);
        } else {
            runSceneTasks();
            flushSpriteLayers();
        }

        OSWaitSemaphore(sem);
        GXSetCurrentGXThread();
        captureBlurFrame();
        while (*(volatile u8 *)(g_Graphic + 0x396) != 0) {
        }
        GXSetCurrentGXThread();
        GXFlush();
        if (GetDrawShadows() != 0) {
            GXColor clear = *(GXColor *)&lbl_803CD300;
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

    if (lbl_80366158[0x21] != 0) {
        PADControlMotor(0, 2);
        PADControlMotor(1, 2);
        PADControlMotor(2, 2);
        PADControlMotor(3, 2);
        OSResetSystem(1, 0, 1);
    } else {
        mode = 0;
        if (DVDCheckDisk() != 0 && lbl_803CBBA8 == 0) {
            mode = 1;
        }
        mode = (mode == 0);
        PADControlMotor(0, 2);
        PADControlMotor(1, 2);
        PADControlMotor(2, 2);
        PADControlMotor(3, 2);
        OSResetSystem(mode, (getProgressiveMode() ? 2 : 0) | 1, 0);
    }
}
