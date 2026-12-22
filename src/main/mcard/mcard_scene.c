#include "main/mcard/mcard_scene.h"
#include "main/challenge/unlocks.h"
#include "main/mcard/mcard_message_box.h"
#include "main/system/scene_task_list.h"
#include "main/mcard/mcard.h"
#include "main/sound/File_0x80021410.h"
#include "main/mcard/save.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/ar.h"
#include "Dolphin/os.h"
#include "string.h"
#include "main/text/text.h"

/* Scene node used by the memory-card drawing script (currentDrawingItem). */
typedef struct SceneNode {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct SceneNode* prev;
    /* 0x08 */ struct SceneNode* next;
    /* 0x0C */ struct SceneNode* parent;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ u8 step;
    /* 0x15 */ u8 slot;
    /* 0x16 */ u8 arg16;
    /* 0x17 */ u8 chan;
    /* 0x18 */ u8 flag18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 mode1A;
    /* 0x1B */ u8 mode1B;
    /* 0x1C */ u8 result1C;
    /* 0x1D */ u8 flag1D;
    /* 0x1E */ u8 flag1E;
    /* 0x1F */ u8 _1F;
    /* 0x20 */ u8 idx20;
    /* 0x21 */ u8 _21;
} SceneNode;

extern u8 g_System[0x30];
extern u8 g_MinigameRecords[0x454];

extern u64 cardSerials[4];
extern ARQRequest saveBackupRequest;
u16 lbl_803CB830[4] = {'$', '$', '$', 0};
u32 saveBackupAram;
s32 saveBackupBusy;
extern u32 saveFileBlocks;
extern u32 saveBannerSize;
extern u32 saveIconSize;
const char saveFileName[] = "MarioBaseball";

static u8 lbl_800F7B00[0x40] = {
#include "card/lbl_800F7B00.inc"
};

static u8 sCardIcon[0x2380] = {
#include "card/sCardIcon.inc"
};

static u8 sCardBanner[0xE60] = {
#include "card/sCardBanner.inc"
};

static char sCardComment[0x40] = {
#include "card/sCardComment.inc"
};

static char sCardTitle[0x40] = {
#include "card/sCardTitle.inc"
};

void unused_loadSaveSlotTask(void);
u32 allocAramLow(u32 size);
void freeAramLow(void);
void memoryCardCheckTask(void);
void checkCardTask(void);
void readSaveTask(void);

void saveBackupTransferDone(u32 task) {
    saveBackupBusy = 0;
}

u8 getSavedOptionValue(s32 which) {
    u8 value = 0;

    switch (which) {
    case 0:
        value = g_SaveImage.options.enableMusic;
        break;
    case 1:
        value = g_SaveImage.options.soundMode;
        break;
    case 2:
        value = g_SaveImage.options.rumble;
        break;
    }
    return value;
}

static inline s32 cardResultCode(s32 result) {
    switch (result) {
    case 0:
        return 0x11;
    case -1:
        return 0xF;
    case -3:
        return 0;
    case -2:
        return 4;
    default:
        return -1;
    }
}

static inline s32 saveBlockMask(u32 flags, s32 block) {
    s32 mask = 0;

    if ((flags & 7) == 7) {
        mask = 0xF;
    } else if (flags & 2) {
        if (block == 3) {
            mask |= 3;
        } else {
            mask = 1 << (block + 1);
        }
    }
    return mask;
}

static inline void rememberCardSerial(u8 chan) {
    McardChannel* card = &mcardState.chan[chan];
    u64* slot = &cardSerials[chan];

    *slot = card->serialNo;
}

static inline void clearCardSerial(u8 chan) {
    u64* slot = &cardSerials[chan];

    *slot = 0;
}

static inline void startCardCheck(u8 slot, u8 arg16, u8 chan, u8 mode1A, u8 mode1B, u8 arg21) {
    SceneNode* child;

    child = (SceneNode*)insertSceneTask(checkCardTask, 0x8000);
    child->step = 0;
    child->slot = slot;
    child->arg16 = arg16;
    child->chan = chan;
    child->flag18 = 1;
    child->mode1A = mode1A;
    child->mode1B = mode1B;
    child->flag1D = 0;
    child->_21 = arg21;
    ((SceneNode*)currentDrawingItem)->state = 0;
}

void unused_loadSaveTask(void) {
    SceneNode* task = (SceneNode*)currentDrawingItem;
    SceneNode* child;
    SceneNode* parent;

    switch (cardResultCode(mcardState.chan[task->chan].probeResult)) {
    case 4:
    case 17:
        task->flag1E = 1;
        break;
    case 0:
        task->flag1D = 1;
        break;
    }
    switch (task->step) {
    case 0:
        mcardStartProbe();
        task->step = 1;
        return;
    case 1:
        task->flag1D = 0;
        startCardCheck(task->slot, task->arg16, task->chan, task->mode1A, task->mode1B, task->_21);
        task->step++;
        return;
    case 2:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->flag1D = 0;
            switch (((SceneNode*)currentDrawingItem)->state) {
            case 1:
                rememberCardSerial(task->chan);
                mcardShowMessage(&cardCheck, task->slot, 30, 0, 0);
                task->step = 8;
                return;
            case 6:
                rememberCardSerial(task->chan);
                task->step = 5;
                return;
            case 10:
                task->step = 13;
                task->result1C = 12;
                clearCardSerial(task->chan);
                return;
            case 7:
                task->step = 13;
                task->result1C = 12;
                rememberCardSerial(task->chan);
                return;
            case 9:
                clearCardSerial(task->chan);
                task->step = 3;
                return;
            }
        }
        break;
    case 3:
        mcardShowMessage(&cardCheck, task->slot, 1, 0, 0);
        setMemoryCardTimer(70);
        task->flag1D = 0;
        task->flag1E = 0;
        clearCardSerial(task->chan);
        task->step++;
        return;
    case 4:
        if (task->flag1E) {
            if (((SceneNode*)currentDrawingItem)->state != 0) {
                task->step = 13;
                task->result1C = 2;
                return;
            }
        } else if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->step = 13;
            task->result1C = 2;
            return;
        }
        break;
    case 5:
        if (task->flag1D) {
            task->step = 3;
            return;
        }
        mcardShowMessage(&cardCheck, task->slot, 16, 0, 0);
        setMemoryCardTimer(180);
        task->step++;
        return;
    case 6:
        if ((u16)tickMemoryCardTimer() == 0) {
            child = (SceneNode*)insertSceneTask(readSaveTask, 0x8000);
            child->step = 0;
            child->slot = task->slot;
            child->arg16 = task->arg16;
            child->chan = task->chan;
            child->flag18 = task->flag18;
            child->mode1A = task->mode1A;
            child->flag1D = 0;
            child->idx20 = task->idx20;
            child->mode1B = task->mode1B;
            ((SceneNode*)currentDrawingItem)->state = 0;
            task->step++;
            return;
        }
        break;
    case 7:
        switch (((SceneNode*)currentDrawingItem)->state) {
        case 1:
            applyLoadedSaveData(task->mode1B, task->idx20);
            task->result1C = 1;
            task->step = 12;
            return;
        case 9:
            mcardShowMessage(&cardCheck, task->slot, 33, 0, 0);
            setMemoryCardTimer(70);
            task->flag1D = 1;
            task->step = 8;
            clearCardSerial(task->chan);
            return;
        case 2:
        case 8:
            mcardShowMessage(&cardCheck, task->slot, 33, 0, 0);
            setMemoryCardTimer(70);
            task->step = 8;
            clearCardSerial(task->chan);
            return;
        case 4:
            mcardShowMessage(&cardCheck, task->slot, 37, 0, 0);
            setMemoryCardTimer(70);
            task->step = 8;
            return;
        }
        break;
    case 8:
        if ((u16)tickMemoryCardTimer() == 0) {
            task->flag1E = 0;
            task->step++;
            return;
        }
        break;
    case 9:
        if (task->flag1D) {
            if (task->flag1E) {
                if (((SceneNode*)currentDrawingItem)->state != 0) {
                    task->step = 1;
                    clearCardSerial(task->chan);
                    return;
                }
            } else if (((SceneNode*)currentDrawingItem)->state != 0) {
                task->step = 13;
                task->result1C = 12;
                return;
            }
        } else {
            task->step = 13;
            task->result1C = 12;
            return;
        }
        break;
    case 10:
        task->flag1E = 0;
        task->step = 11;
    case 11:
        if (task->flag1D) {
            if (task->flag1E) {
                if (((SceneNode*)currentDrawingItem)->state != 0) {
                    task->step = 13;
                    return;
                }
            } else if (((SceneNode*)currentDrawingItem)->state != 0) {
                task->step = 13;
                return;
            }
        } else if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->step = 13;
            return;
        }
        break;
    case 12:
        task->step = 13;
        return;
    case 13:
        mcardStopProbe();
        task->step++;
        return;
    case 14:
        parent = ((SceneNode*)currentDrawingItem)->parent;
        parent->state = task->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

void writeSaveTask(void) {
    SceneNode* task = (SceneNode*)currentDrawingItem;
    McardRequest req;
    OSCalendarTime time;
    u64* serial;
    SceneNode* parent;

    switch (cardResultCode(mcardState.chan[task->chan].probeResult)) {
    case 4:
    case 17:
        task->flag1E = 1;
        break;
    case 0:
        task->flag1D = 1;
        break;
    }
    switch (task->step) {
    case 0:
        task->flag1E = 0;
        task->flag1D = 0;
        task->step = 1;
    case 1:
        mcardCheckSpace(task->chan, task->flag18, (s16)saveFileBlocks, saveFileName, cardSerials[task->chan]);
        task->step++;
        return;
    case 2:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            if (task->flag1D) {
                task->step = 10;
                return;
            }
            switch (mcardState.status) {
            case 5:
                mcardShowMessage(&cardCheck, task->slot, 14, 0, 0);
                task->step++;
                return;
            case 6:
                mcardShowMessage(&cardCheck, task->slot, 15, 0, 0);
                task->step++;
                return;
            case 16:
                task->step = 14;
                return;
            case 17:
                task->step = 5;
                return;
            case 3:
            case 13:
                task->step = 12;
                return;
            default:
                task->step = 10;
                return;
            }
        }
        break;
    case 3:
        if (task->flag1D) {
            if (cardCheck.result) {
                task->step = 16;
                task->result1C = 9;
                return;
            }
        } else {
            switch (cardCheck.result) {
            case 2:
                g_System[0x21] = 1;
                task->step = 4;
                return;
            case 1:
            case 3:
            case 4:
                task->step = 16;
                task->result1C = 2;
                return;
            }
        }
        break;
    case 5:
        if (task->flag1D) {
            task->step = 10;
            return;
        }
        mcardShowMessage(&cardCheck, task->slot, 12, 0, 0);
        setMemoryCardTimer(50);
        task->step++;
        return;
    case 6:
        if ((u16)tickMemoryCardTimer() == 0) {
            OSTicksToCalendarTime(OSGetTime(), &time);
            mcardBuildHeader(saveFileName, sCardBanner, saveBannerSize, sCardIcon, saveIconSize, 3, 0,
                               &sCardTitle[32], &sCardComment[32], saveFileBlocks);
            req.fileName = NULL;
            req.buffer = &g_SaveImage;
            req.size = sizeof(g_SaveImage);
            req.chan = task->chan;
            req.async = task->flag18;
            req.attr = 4;
            req.callback = stampSaveDataCrc;
            req.callbackArg = saveBlockMask(task->mode1B, task->idx20);
            req.flags = 1;
            serial = &cardSerials[task->chan];
            mcardSave(&req, *serial);
            task->step++;
            return;
        }
        break;
    case 7:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            switch (mcardState.status) {
            case 17:
                if (task->mode1A == 0) {
                    task->step = 16;
                    task->result1C = 1;
                    return;
                }
                task->step = 8;
                return;
            case 16:
                task->step = 14;
                return;
            case 3:
            case 13:
                task->step = 12;
                return;
            case 0:
            default:
                task->step = 10;
                return;
            }
        }
        break;
    case 8:
        mcardShowMessage(&cardCheck, task->slot, 24, 0, 0);
        task->step++;
        return;
    case 9:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->step = 16;
            task->result1C = 1;
            return;
        }
        break;
    case 10:
        task->step = 16;
        task->result1C = 2;
        return;
    case 12:
        task->step = 16;
        task->result1C = 5;
        return;
    case 14:
        if (task->flag1D) {
            task->step = 16;
            task->result1C = 9;
            return;
        }
        mcardShowMessage(&cardCheck, task->slot, 19, 0, 0);
        task->step++;
        return;
    case 15:
        if (task->flag1D) {
            if (((SceneNode*)currentDrawingItem)->state != 0) {
                task->step = 16;
                task->result1C = 9;
                return;
            }
        } else if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->step = 16;
            task->result1C = 8;
            return;
        }
        break;
    case 16:
        parent = ((SceneNode*)currentDrawingItem)->parent;
        parent->state = task->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

void mcardFormatScene(void) {
    SceneNode* node = (SceneNode*)currentDrawingItem;
    s32 probe;
    s32 status;

    probe = mcardState.chan[node->chan].probeResult;
    switch (probe) {
    case 0:
        status = 0x11;
        break;
    case -1:
        status = 0xF;
        break;
    case -3:
        status = 0;
        break;
    case -2:
        status = 4;
        break;
    default:
        status = -1;
        break;
    }
    switch (status) {
    case 4:
    case 0x11:
        node->flag1E = 1;
        break;
    case 0:
        node->flag1D = 1;
        break;
    }

    switch (node->step) {
    case 0:
        mcardShowMessage(&cardCheck, node->slot, 8, 0, 0);
        node->flag1D = 0;
        setMemoryCardTimer(0x32);
        node->step++;
        break;
    case 1:
        if ((u16)tickMemoryCardTimer() != 0) {
            break;
        }
        if (node->flag1D) {
            node->flag1E = 0;
            node->result1C = 9;
            node->step = 3;
        } else {
            mcardFormat(node->chan, node->flag18, cardSerials[node->chan]);
            node->step = 2;
        }
        break;
    case 2:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            if (mcardState.status == 0x11) {
                ((SceneNode*)currentDrawingItem)->parent->state = 1;
                text_freeAllBlocks();
                removeCurrentDrawingItem();
            } else {
                node->step = 3;
                if (node->flag1D) {
                    node->result1C = 9;
                } else {
                    switch (mcardState.status) {
                    case 0xD:
                        node->result1C = 5;
                        node->step = 4;
                        break;
                    case 0x10:
                        node->result1C = 8;
                        break;
                    case 0:
                        node->result1C = 9;
                        break;
                    default:
                        node->result1C = 2;
                        break;
                    }
                }
            }
            node->flag1E = 0;
        }
        break;
    case 3:
        mcardShowMessage(&cardCheck, node->slot, 0xA, 0, 0);
        node->step = 5;
        break;
    case 4:
        mcardShowMessage(&cardCheck, node->slot, 9, 0, 0);
        node->step = 5;
        break;
    case 5:
        if (node->flag1D) {
            if (node->flag1E) {
                switch (cardCheck.result) {
                case 1:
                case 2:
                    node->result1C = 7;
                    node->step = 6;
                    break;
                case 3:
                case 4:
                    node->result1C = 2;
                    node->step = 6;
                    break;
                }
            } else {
                switch (cardCheck.result) {
                case 1:
                case 2:
                    node->result1C = 7;
                    node->step = 6;
                    break;
                case 3:
                case 4:
                    node->result1C = 2;
                    node->step = 6;
                    break;
                }
            }
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->result1C = 7;
                node->step = 6;
                break;
            case 3:
            case 4:
                node->result1C = 2;
                node->step = 6;
                break;
            }
        }
        break;
    case 6:
        ((SceneNode*)currentDrawingItem)->parent->state = node->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

void startMemoryCardTask(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f, u8 g, u8 h, u8 i) {
    SceneNode* item = (SceneNode*)insertSceneTask(memoryCardTask, 0x8000);

    item->step = 0;
    item->slot = a;
    item->arg16 = b;
    item->chan = c;
    item->flag18 = d;
    item->_19 = e;
    item->mode1A = f;
    item->mode1B = g;
    item->flag1D = 0;
    item->idx20 = h;
    item->_21 = i;
    cardSerials[c] = 0;
    item->_1F = 2;
    ((SceneNode*)currentDrawingItem)->state = 0;
}

static inline void startCardSave(u8 slot, u8 arg16, u8 chan, u8 mode1A, u8 mode1B) {
    SceneNode* child;

    child = (SceneNode*)insertSceneTask(writeSaveTask, 0x8000);
    child->step = 0;
    child->slot = slot;
    child->arg16 = arg16;
    child->chan = chan;
    child->flag18 = 1;
    child->mode1A = mode1A;
    child->mode1B = mode1B;
    child->flag1D = 0;
    ((SceneNode*)currentDrawingItem)->state = 0;
}

static inline void fillSaveHeader(SaveImage* save) {
    save->options.soundMode = audioFileDescriptors._397;
    save->options.enableMusic = audioFileDescriptors.enableMusic;
    save->options.rumble = g_System[0x1F];
    memcpy(save->options.superstarUnlocked, superstarUnlocked, sizeof(save->options.superstarUnlocked));
    memcpy(save->options._148, g_MinigameRecords, sizeof(save->options._148));
    save->options.settings12 = g_d_GameSettings._12;
    memcpy(save->options.settings14, g_d_GameSettings._14, sizeof(save->options.settings14));
    memcpy(save->options.characterUnlocked, g_d_GameSettings.characterUnlocked, sizeof(save->options.characterUnlocked));
    save->options.settings00 = g_d_GameSettings._00;
}

static inline void initializeSaveFile(void) {
    SaveImage* const save = &g_SaveImage;
    s32 i;

    memset(save, 0, sizeof(SaveImage) - sizeof(save->padding));
    memset(g_SaveImage.padding, 0xEE, sizeof(g_SaveImage.padding));
    fillSaveHeader(save);
    g_SaveImage.header.size = sizeof(SaveBlockHeader) + sizeof(SaveOptions);
    i = SAVE_CHALLENGE_SLOTS - 1;
    do {
        g_SaveImage.challenge[i].header.size = sizeof(SaveChallengeSlot);
    } while (i-- != 0);
}

static inline void copySaveBlocks(u8 mask, u8 slot, SaveImage* save, u8* challengeSlotUsed) {
    SaveChallengeSlot* block = g_SaveImage.challenge;
    s32 i;

    fillSaveHeader(save);
    memcpy(g_SaveImage.options._000, lbl_80354768._CF18, sizeof(lbl_80354768._CF18));
    memcpy(g_SaveImage.options._036, lbl_80354768._CF4E, sizeof(lbl_80354768._CF4E));
    g_SaveImage.header.size = sizeof(SaveBlockHeader) + sizeof(SaveOptions);
    for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
        if ((mask & 2) && i == slot) {
            memcpy(&lbl_80354768.challenge[i], &g_Challenge, sizeof(g_Challenge));
            lbl_80354768.challengeSlotUsed[slot] = 1;
            challengeSlotUsed[slot] = 1;
        }
        memcpy(&block[i].state, &lbl_80354768.challenge[i], sizeof(block[i].state));
        block[i].header.size = sizeof(SaveChallengeSlot);
    }
    memcpy(challengeSlotUsed, lbl_80354768.challengeSlotUsed, sizeof(lbl_80354768.challengeSlotUsed));
}

static inline void storeSaveSlots(u8 mask, u8 slot) {
    SaveImage* const save = &g_SaveImage;
    u8* challengeSlotUsed = g_SaveImage.options.challengeSlotUsed;

    copySaveBlocks(mask, slot, save, challengeSlotUsed);
}

static inline void createSave(SceneNode* task) {
    SaveImage* const save = &g_SaveImage;
    u8 slot;
    u8 mask;
    u8* challengeSlotUsed;

    initializeSaveFile();
    g_System[0x20] = 0;
    slot = task->idx20;
    mask = task->mode1B;
    challengeSlotUsed = g_SaveImage.options.challengeSlotUsed;
    copySaveBlocks(mask, slot, save, challengeSlotUsed);
}

static inline void clearSaveBlock(u8 slot) {
    memset(&lbl_80354768.challenge[slot], 0, sizeof(lbl_80354768.challenge[slot]));
    memcpy(&g_SaveImage.challenge[slot].state, &lbl_80354768.challenge[slot],
           sizeof(g_SaveImage.challenge[slot].state));
    lbl_80354768.challengeSlotUsed[slot] = 0;
    g_SaveImage.options.challengeSlotUsed[slot] = 0;
    g_SaveImage.challenge[slot].header.size = sizeof(SaveChallengeSlot);
    g_SaveImage.header.size = sizeof(SaveBlockHeader) + sizeof(SaveOptions);
}

static inline void askCardRetry(SceneNode* task) {
    switch (cardCheck.result) {
    case 1:
    case 2:
        task->step = 8;
        return;
    case 3:
    case 4:
        task->step = 45;
        if (cardCheck.unk52 == 3) {
            task->result1C = 1;
            return;
        }
        if (task->mode1A == 4 || cardCheck.unk52 == 2) {
            task->result1C = 11;
            return;
        }
        task->result1C = 12;
        return;
    }
}

static inline void retryOrQuit(SceneNode* task) {
    if (task->flag1D) {
        if (task->flag1E) {
            cardCheck.unk46 = 1;
            task->step = 1;
            return;
        }
        askCardRetry(task);
    } else {
        askCardRetry(task);
    }
}

void memoryCardTask(void) {
    SceneNode* task = (SceneNode*)currentDrawingItem;
    McardRequest req;
    OSCalendarTime time;
    SceneNode* child;
    SceneNode* parent;
    u64* slot;
    s32 msg;

    switch (cardResultCode(mcardState.chan[task->chan].probeResult)) {
    case 4:
    case 17:
        task->flag1E = 1;
        break;
    case 0:
        task->flag1D = 1;
        break;
    }
    switch (task->step) {
    case 0:
        if (cardCheck.unk47) {
            task->step = 45;
            task->result1C = 11;
            return;
        }
        mcardStartProbe();
        g_System[0x20] = 1;
        task->step = 1;
        return;
    case 1:
        if (task->mode1A == 1) {
            if (cardCheck.unk52 == 1 || cardCheck.unk52 == 3) {
                mcardShowMessage(&cardCheck, task->slot, 27, 0, 0);
            }
            task->step++;
            return;
        }
        task->step = 8;
        clearCardSerial(task->chan);
        return;
    case 2:
        if (task->mode1A == 1) {
            if (cardCheck.unk52 == 1 || cardCheck.unk52 == 3) {
                switch (cardCheck.result) {
                case 2:
                    task->step = 8;
                    clearCardSerial(task->chan);
                    return;
                case 3:
                case 4:
                    task->step = 45;
                    task->result1C = 11;
                    return;
                }
            } else {
                task->step = 8;
                clearCardSerial(task->chan);
                return;
            }
        }
        break;
    case 3:
        mcardShowMessage(&cardCheck, task->slot, (u8)lbl_803CB830[task->_1F + 3], 1, 0);
        task->step++;
        return;
    case 4:
        switch (((SceneNode*)currentDrawingItem)->state) {
        case 2:
            task->step = 45;
            task->result1C = 11;
            return;
        case 3:
        case 4:
            task->step = 1;
            return;
        }
        break;
    case 5:
        msg = 0;
        g_System[0x20] = 1;
        if (task->mode1A == 4 && task->_21 != 4) {
            msg = 18;
        } else if (cardCheck.unk52 != 1) {
            switch (task->_21) {
            case 0:
                msg = 29;
                break;
            case 1:
                msg = 33;
                break;
            case 2:
                msg = 43;
                break;
            case 3:
                msg = 48;
                break;
            case 4:
                msg = 18;
                break;
            }
        }
        mcardShowMessage(&cardCheck, task->slot, msg, 1, 0);
        if (task->_21 == 2 || task->_21 == 3) {
            task->step = 7;
            return;
        }
        task->step++;
        return;
    case 6:
        if (cardCheck.unk52 == 1) {
            task->step = 45;
            task->result1C = 1;
            return;
        }
        switch (cardCheck.result) {
        case 2:
            task->step = 45;
            if (cardCheck.unk52 == 3) {
                task->result1C = 1;
                return;
            }
            task->result1C = 11;
            return;
        case 3:
        case 4:
            if (cardCheck.unk52 == 2) {
                task->step = 45;
            } else {
                task->step = 1;
            }
            task->result1C = 7;
            return;
        }
        break;
    case 7:
        switch (cardCheck.result) {
        case 2:
            task->step = 8;
            return;
        case 3:
        case 4:
            if (cardCheck.unk52 == 2) {
                task->step = 45;
            } else {
                task->step = 1;
            }
            task->result1C = 7;
            return;
        }
        break;
    case 8:
        startCardCheck(task->slot, task->arg16, task->chan, task->mode1A, task->mode1B, task->_21);
        task->step++;
        return;
    case 9:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->flag1D = 0;
            switch (((SceneNode*)currentDrawingItem)->state) {
            case 1:
                rememberCardSerial(task->chan);
                task->step = 10;
                return;
            case 6:
                rememberCardSerial(task->chan);
                if (task->_21 == 2) {
                    task->step = 41;
                    return;
                }
                task->step = 27;
                return;
            case 10:
                task->step = 5;
                return;
            case 8:
                task->step = 5;
                return;
            case 7:
                if (cardCheck.unk52 == 2) {
                    task->step = 45;
                    task->result1C = 7;
                    return;
                }
                if (cardCheck.unk52 == 4 || cardCheck.unk52 == 5) {
                    task->step = 45;
                    task->result1C = 11;
                    return;
                }
                task->step = 1;
                return;
            case 13:
                rememberCardSerial(task->chan);
                task->step = 16;
                return;
            case 9:
                clearCardSerial(task->chan);
                task->step = 12;
                return;
            case 11:
                task->step = 45;
                if (task->mode1A == 4 || cardCheck.unk52 == 2) {
                    task->result1C = 11;
                    return;
                }
                task->result1C = 12;
                return;
            }
        }
        break;
    case 10:
        mcardCheckSpace(task->chan, task->flag18, (s16)saveFileBlocks, saveFileName, cardSerials[task->chan]);
        task->step++;
        return;
    case 11:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            switch (mcardState.status) {
            case 0:
                clearCardSerial(task->chan);
                task->step = 12;
                break;
            case 5:
                mcardShowMessage(&cardCheck, task->slot, 64, 0, 0);
                task->step = 37;
                break;
            case 6:
                mcardShowMessage(&cardCheck, task->slot, 63, 0, 0);
                task->step = 39;
                break;
            case 16:
                mcardShowMessage(&cardCheck, task->slot, 19, 0, 0);
                rememberCardSerial(task->chan);
                task->step = 37;
                break;
            case 14:
            case 17:
                task->step = 18;
                break;
            case 1:
                mcardShowMessage(&cardCheck, task->slot, 21, 0, 0);
                task->step = 37;
                break;
            case 8:
                task->step = 27;
                break;
            default:
                switch (task->_21) {
                case 2:
                    msg = 43;
                    break;
                case 3:
                    msg = 48;
                    break;
                default:
                    msg = 23;
                    break;
                }
                mcardShowMessage(&cardCheck, task->slot, msg, 0, 0);
                task->step = 37;
                break;
            }
            task->flag1E = 0;
            return;
        }
        break;
    case 12:
        g_System[0x20] = 1;
        mcardShowMessage(&cardCheck, task->slot, 1, 0, 0);
        task->flag1D = 0;
        task->flag1E = 0;
        clearCardSerial(task->chan);
        task->step++;
        return;
    case 13:
        switch (cardCheck.result) {
        case 1:
        case 2:
            task->step = 8;
            return;
        case 3:
        case 4:
            if (task->mode1A == 4 || cardCheck.unk52 == 2) {
                task->result1C = 11;
            } else {
                task->result1C = 12;
            }
            task->step = 45;
            return;
        }
        break;
    case 14:
        if (task->flag1D) {
            cardCheck.unk46 = 1;
            task->step = 12;
            return;
        }
        task->step = 16;
        return;
    case 15:
        if (task->flag1D) {
            cardCheck.unk46 = 1;
            task->step = 12;
            return;
        }
        switch (cardCheck.result) {
        case 1:
        case 2:
            task->step = 16;
            return;
        case 3:
        case 4:
            task->step = 5;
            return;
        }
        break;
    case 16:
        createSave(task);
        startCardSave(task->slot, task->arg16, task->chan, task->mode1A, task->mode1B);
        mcardShowMessage(&cardCheck, task->slot, 22, 0, 0);
        task->step++;
        return;
    case 17:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            cardCheck.unk46 = 1;
            task->flag1D = 0;
            switch (((SceneNode*)currentDrawingItem)->state) {
            case 1:
                task->step = 45;
                task->result1C = 1;
                mcardShowMessage(&cardCheck, task->slot, 24, 0, 0);
                return;
            case 8:
                task->result1C = 8;
                task->step = 45;
                return;
            case 2:
            case 3:
                clearCardSerial(task->chan);
                mcardShowMessage(&cardCheck, task->arg16, 68, 0, 0);
                task->step = 7;
                return;
            case 9:
                clearCardSerial(task->chan);
                task->step = 12;
                return;
            }
        }
        break;
    case 18:
        if (task->flag1D) {
            cardCheck.unk46 = 1;
            task->step = 12;
            return;
        }
        mcardShowMessage(&cardCheck, task->slot, 62, 0, 0);
        task->step++;
        return;
    case 19:
        if (task->flag1D) {
            cardCheck.unk46 = 1;
            task->step = 12;
            return;
        }
        switch (cardCheck.result) {
        case 1:
        case 2:
            task->step = 20;
            return;
        }
        break;
    case 20:
        saveBackupBusy = 1;
        saveBackupAram = allocAramLow(sizeof(g_SaveImage));
        DCFlushRange(&g_SaveImage, sizeof(g_SaveImage));
        ARQPostRequest(&saveBackupRequest, 0x4000, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW,
                       (u32)&g_SaveImage, saveBackupAram, sizeof(g_SaveImage), saveBackupTransferDone);
        task->step++;
    case 21:
        if (saveBackupBusy == 0) {
            if (task->flag1D) {
                cardCheck.unk46 = 1;
                task->step = 12;
                return;
            }
            if (task->_21 == 3) {
                clearSaveBlock(task->idx20);
            } else {
                storeSaveSlots(task->mode1B, task->idx20);
            }
            g_System[0x20] = 0;
            startCardSave(task->slot, task->arg16, task->chan, task->mode1A, task->mode1B);
            mcardShowMessage(&cardCheck, task->slot, 12, 0, 0);
            task->step++;
            return;
        }
        break;
    case 22:
        if (((SceneNode*)currentDrawingItem)->state == 0) {
            break;
        }
        if (mcardState.status == 17) {
            task->step = 24;
        } else {
            task->step = 23;
        }
    case 23:
        if (task->step == 23) {
            saveBackupBusy = 2;
            DCInvalidateRange(&g_SaveImage, sizeof(g_SaveImage));
            ARQPostRequest(&saveBackupRequest, 0x4000, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                           saveBackupAram, (u32)&g_SaveImage, sizeof(g_SaveImage), saveBackupTransferDone);
            task->step = 24;
        }
    case 24:
        if (saveBackupBusy != 0) {
            break;
        }
        if (mcardState.status != 17) {
            applyLoadedSaveData(7, 3);
        }
        if (saveBackupAram != 0) {
            freeAramLow();
            saveBackupAram = 0;
        }
        task->step = 25;
    case 25:
        task->flag1D = 0;
        switch (((SceneNode*)currentDrawingItem)->state) {
        case 1:
            cardCheck.unk46 = 1;
            task->step = 43;
            task->result1C = 1;
            return;
        case 5:
            mcardShowMessage(&cardCheck, task->slot, 69, 0, 0);
            task->step = 26;
            return;
        case 9:
        default:
            mcardShowMessage(&cardCheck, task->slot, 68, 0, 0);
            clearCardSerial(task->chan);
            task->step = 26;
            return;
        }
        break;
    case 26:
        switch (cardCheck.result) {
        case 1:
        case 2:
            task->step = 8;
            return;
        case 3:
        case 4:
            if (task->mode1A == 0) {
                task->step = 5;
                return;
            }
            if (cardCheck.unk52 == 3) {
                task->result1C = 1;
                task->step = 45;
                return;
            }
            if (task->mode1A == 4 || cardCheck.unk52 == 2) {
                task->result1C = 11;
            } else {
                task->result1C = 12;
            }
            task->step = 45;
            return;
        }
        break;
    case 27:
        child = (SceneNode*)insertSceneTask(readSaveTask, 0x8000);
        child->step = 0;
        child->slot = task->slot;
        child->arg16 = task->arg16;
        child->chan = task->chan;
        child->flag18 = task->flag18;
        child->mode1A = task->mode1A;
        child->flag1D = 0;
        child->idx20 = task->idx20;
        child->mode1B = task->mode1B;
        ((SceneNode*)currentDrawingItem)->state = 0;
        task->step++;
    case 28:
        switch (((SceneNode*)currentDrawingItem)->state) {
        case 1:
            if (task->mode1B & 2) {
                if (g_SaveImage.options.challengeSlotUsed[task->idx20] != 0) {
                    task->step = 29;
                    return;
                }
                task->step = 31;
                return;
            }
            task->step = 31;
            return;
        case 9:
            if (task->mode1A != 5) {
                mcardShowMessage(&cardCheck, task->slot, 23, 0, 0);
            } else {
                mcardShowMessage(&cardCheck, task->slot, 48, 0, 0);
            }
            setMemoryCardTimer(50);
            task->step = 37;
            clearCardSerial(task->chan);
            return;
        case 8:
            rememberCardSerial(task->chan);
            mcardShowMessage(&cardCheck, task->slot, 19, 0, 0);
            task->step = 37;
            return;
        case 2:
            if (task->_21 == 2) {
                cardCheck.result = 2;
            } else if (task->mode1A != 5) {
                mcardShowMessage(&cardCheck, task->slot, 23, 0, 0);
            } else {
                mcardShowMessage(&cardCheck, task->slot, 48, 0, 0);
            }
            setMemoryCardTimer(50);
            task->step = 37;
            return;
        case 4:
            task->step = 29;
            return;
        }
        break;
    case 29:
        if (task->mode1A != 4) {
            if (task->flag1D) {
                cardCheck.unk46 = 1;
                task->step = 12;
                return;
            }
            task->step = 31;
            return;
        }
        task->step = 31;
        return;
    case 30:
        if (task->flag1D) {
            if (cardCheck.result != 0) {
                cardCheck.unk46 = 1;
                task->step = 12;
                return;
            }
        } else {
            switch (cardCheck.result) {
            case 2:
                task->step = 31;
                return;
            case 3:
            case 4:
                task->step = 45;
                task->result1C = 7;
                return;
            }
        }
        break;
    case 31:
        g_System[0x20] = 0;
        if (task->flag1D) {
            if (task->mode1A != 5) {
                mcardShowMessage(&cardCheck, task->slot, 23, 0, 0);
            } else {
                mcardShowMessage(&cardCheck, task->slot, 48, 0, 0);
            }
            setMemoryCardTimer(50);
            clearCardSerial(task->chan);
            task->step = 37;
            return;
        }
        switch (task->_21) {
        case 3:
            mcardShowMessage(&cardCheck, task->slot, 50, 0, 0);
            break;
        case 2:
            mcardShowMessage(&cardCheck, task->slot, 44, 0, 0);
            break;
        default:
            mcardShowMessage(&cardCheck, task->slot, 22, 0, 0);
            break;
        }
        if (task->mode1A == 4) {
            storeSaveSlots(task->mode1B, task->idx20);
        } else {
            storeSaveSlots(7, 3);
        }
        setMemoryCardTimer(50);
        task->step++;
        return;
    case 32:
        saveBackupBusy = 1;
        saveBackupAram = allocAramLow(sizeof(g_SaveImage));
        DCFlushRange(&g_SaveImage, sizeof(g_SaveImage));
        ARQPostRequest(&saveBackupRequest, 0x4000, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW,
                       (u32)&g_SaveImage, saveBackupAram, sizeof(g_SaveImage), saveBackupTransferDone);
        task->step++;
    case 33:
        if (saveBackupBusy == 0 && (u16)tickMemoryCardTimer() == 0) {
            if (task->flag1D) {
                cardCheck.unk46 = 1;
                task->step = 12;
                return;
            }
            if (task->mode1A != 5) {
                storeSaveSlots(task->mode1B, task->idx20);
            } else {
                clearSaveBlock(task->idx20);
            }
            OSTicksToCalendarTime(OSGetTime(), &time);
            mcardBuildHeader(saveFileName, sCardBanner, saveBannerSize, sCardIcon, saveIconSize, 3, 0,
                               &sCardTitle[32], &sCardComment[32], saveFileBlocks);
            req.fileName = NULL;
            req.buffer = &g_SaveImage;
            req.size = sizeof(g_SaveImage);
            req.chan = task->chan;
            req.async = task->flag18;
            req.attr = 4;
            req.callback = stampSaveDataCrc;
            req.callbackArg = saveBlockMask(task->mode1B, task->idx20);
            req.flags = 1;
            slot = &cardSerials[task->chan];
            mcardSave(&req, *slot);
            task->step++;
            return;
        }
        break;
    case 34:
        if (((SceneNode*)currentDrawingItem)->state == 0) {
            break;
        }
        if (mcardState.status == 17) {
            task->step = 36;
        } else {
            task->step = 35;
        }
    case 35:
        if (task->step == 35) {
            saveBackupBusy = 2;
            DCInvalidateRange(&g_SaveImage, sizeof(g_SaveImage));
            ARQPostRequest(&saveBackupRequest, 0x4000, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                           saveBackupAram, (u32)&g_SaveImage, sizeof(g_SaveImage), saveBackupTransferDone);
            task->step = 36;
        }
    case 36:
        if (saveBackupBusy != 0) {
            break;
        }
        if (mcardState.status != 17) {
            applyLoadedSaveData(7, 3);
        }
        if (saveBackupAram != 0) {
            freeAramLow();
            saveBackupAram = 0;
        }
        storeSaveSlots(7, 3);
        switch (mcardState.status) {
        case 17:
            task->result1C = 1;
            task->step = 43;
            return;
        case 0:
            clearCardSerial(task->chan);
            task->step = 12;
            return;
        case 12:
        case 16:
            rememberCardSerial(task->chan);
            task->step = 37;
            return;
        case 3:
        case 13:
            if (task->_21 == 2) {
                mcardShowMessage(&cardCheck, task->slot, 71, 0, 0);
            } else if (task->mode1A != 5) {
                mcardShowMessage(&cardCheck, task->slot, 70, 0, 0);
            } else {
                mcardShowMessage(&cardCheck, task->slot, 72, 0, 0);
            }
            setMemoryCardTimer(50);
            task->step = 37;
            return;
        default:
            if (task->_21 == 2) {
                mcardShowMessage(&cardCheck, task->slot, 43, 0, 0);
            } else if (task->mode1A != 5) {
                mcardShowMessage(&cardCheck, task->slot, 23, 0, 0);
            } else {
                mcardShowMessage(&cardCheck, task->slot, 48, 0, 0);
            }
            task->step = 37;
            setMemoryCardTimer(50);
            return;
        }
        break;
    case 37:
        task->flag1E = 0;
        task->step++;
    case 38:
        g_System[0x20] = 1;
        if ((u16)tickMemoryCardTimer() == 0) {
            retryOrQuit(task);
        }
        break;
    case 39:
        task->flag1E = 0;
        task->step++;
    case 40:
        retryOrQuit(task);
        break;
    case 41:
        if ((u8)validateChallengeSave() != 0) {
            task->step = 27;
            return;
        }
        mcardShowMessage(&cardCheck, task->slot, 54, 0, 0);
        task->step = 42;
        return;
    case 42:
        switch (cardCheck.result) {
        case 1:
        case 2:
            task->step = 5;
            return;
        }
        break;
    case 43:
        switch (task->_21) {
        case 3:
            mcardShowMessage(&cardCheck, task->slot, 51, 0, 0);
            break;
        case 2:
            mcardShowMessage(&cardCheck, task->slot, 45, 0, 0);
            break;
        case 5:
            cardCheck.result = 2;
            break;
        case 4:
        default:
            mcardShowMessage(&cardCheck, task->slot, 24, 0, 0);
            break;
        }
        setMemoryCardTimer(50);
        g_System[0x20] = 1;
        task->step++;
        return;
    case 44:
        if ((u16)tickMemoryCardTimer() == 0 && cardCheck.result != 0) {
            task->step++;
            return;
        }
        break;
    case 45:
        mcardStopProbe();
        task->step++;
        return;
    case 46:
        g_System[0x20] = 1;
        if (cardCheck.unk44) {
            if (cardCheck.unk49) {
                cardCheck.unk48 = 1;
                mcardShowMessage(&cardCheck, task->slot, 77, 0, 0);
            }
            parent = ((SceneNode*)currentDrawingItem)->parent;
            parent->state = task->result1C;
            text_freeAllBlocks();
            removeCurrentDrawingItem();
        }
        break;
    }
}

void unused_loadSaveSlotTask(void) {
    SceneNode* task = (SceneNode*)currentDrawingItem;
    SceneNode* child;
    SceneNode* parent;

    switch (cardResultCode(mcardState.chan[task->chan].probeResult)) {
    case 4:
    case 17:
        task->flag1E = 1;
        break;
    case 0:
        task->flag1D = 1;
        break;
    }
    switch (task->step) {
    case 0:
        if (cardCheck.unk47) {
            task->step = 18;
            task->result1C = 11;
            return;
        }
        mcardStartProbe();
        task->step = 1;
        return;
    case 1:
        task->step = 4;
        return;
    case 2:
        switch (cardCheck.result) {
        case 1:
        case 2:
            clearCardSerial(task->chan);
            task->step = 4;
            return;
        case 3:
        case 4:
            task->step = 18;
            task->result1C = 12;
            return;
        }
        break;
    case 4:
        task->flag1D = 0;
        startCardCheck(task->slot, task->arg16, task->chan, task->mode1A, task->mode1B, task->_21);
        task->step++;
        return;
    case 5:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->flag1D = 0;
            switch (((SceneNode*)currentDrawingItem)->state) {
            case 1:
                rememberCardSerial(task->chan);
                mcardShowMessage(&cardCheck, task->slot, 30, 0, 0);
                task->step = 12;
                return;
            case 6:
                rememberCardSerial(task->chan);
                task->step = 8;
                return;
            case 10:
                mcardShowMessage(&cardCheck, task->slot, 33, 0, 0);
                task->step = 12;
                task->result1C = 12;
                clearCardSerial(task->chan);
                return;
            case 7:
                task->step = 18;
                task->result1C = 12;
                rememberCardSerial(task->chan);
                return;
            case 8:
                task->step = 18;
                task->result1C = 12;
                return;
            case 9:
                clearCardSerial(task->chan);
                task->step = 6;
                return;
            }
        }
        break;
    case 6:
        mcardShowMessage(&cardCheck, task->slot, 1, 0, 0);
        task->flag1D = 0;
        task->flag1E = 0;
        clearCardSerial(task->chan);
        task->step++;
        return;
    case 7:
        if (task->flag1E) {
            if (((SceneNode*)currentDrawingItem)->state != 0) {
                task->step = 1;
                return;
            }
        } else if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->step = 18;
            task->result1C = 12;
            return;
        }
        break;
    case 8:
        if (task->flag1D) {
            task->step = 6;
            return;
        }
        mcardShowMessage(&cardCheck, task->slot, 34, 0, 0);
        setMemoryCardTimer(180);
        task->step++;
        return;
    case 9:
        if ((u16)tickMemoryCardTimer() == 0) {
            child = (SceneNode*)insertSceneTask(readSaveTask, 0x8000);
            child->step = 0;
            child->slot = task->slot;
            child->arg16 = task->arg16;
            child->chan = task->chan;
            child->flag18 = task->flag18;
            child->mode1A = task->mode1A;
            child->flag1D = 0;
            child->idx20 = task->idx20;
            child->mode1B = task->mode1B;
            ((SceneNode*)currentDrawingItem)->state = 0;
            task->step++;
            return;
        }
        break;
    case 10:
        switch (((SceneNode*)currentDrawingItem)->state) {
        case 1:
            if ((task->mode1B & 2) && g_SaveImage.options.challengeSlotUsed[task->idx20] == 0) {
                mcardShowMessage(&cardCheck, task->slot, 30, 0, 0);
                task->step = 15;
                task->result1C = 12;
                return;
            }
            applyLoadedSaveData(task->mode1B, task->idx20);
            task->result1C = 1;
            task->step = 17;
            return;
        case 9:
            mcardShowMessage(&cardCheck, task->slot, 33, 0, 0);
            task->flag1D = 1;
            task->step = 12;
            clearCardSerial(task->chan);
            return;
        case 8:
            mcardShowMessage(&cardCheck, task->slot, 19, 0, 0);
            rememberCardSerial(task->chan);
            task->step = 12;
            return;
        case 2:
            mcardShowMessage(&cardCheck, task->slot, 33, 0, 0);
            task->step = 12;
            clearCardSerial(task->chan);
            return;
        case 4:
            mcardShowMessage(&cardCheck, task->slot, 37, 0, 0);
            task->step = 14;
            return;
        }
        break;
    case 11:
        if (task->flag1D) {
            cardCheck.unk46 = 1;
            task->step = 6;
            clearCardSerial(task->chan);
            return;
        }
        switch (cardCheck.result) {
        case 1:
        case 2:
            task->step = 1;
            task->step = 1;
            return;
        }
        break;
    case 12:
        task->flag1E = 0;
        task->step++;
        return;
    case 13:
        if (task->flag1D) {
            if (task->flag1E) {
                switch (cardCheck.result) {
                case 1:
                case 2:
                    task->step = 1;
                    clearCardSerial(task->chan);
                    return;
                }
            } else {
                switch (cardCheck.result) {
                case 1:
                case 2:
                    task->step = 18;
                    task->result1C = 12;
                    return;
                }
            }
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                task->step = 18;
                task->result1C = 12;
                return;
            }
        }
        break;
    case 14:
        switch (cardCheck.result) {
        case 1:
        case 2:
            mcardShowMessage(&cardCheck, task->slot, 33, 0, 0);
            task->step = 12;
            return;
        }
        break;
    case 15:
        task->flag1E = 0;
        task->step = 16;
    case 16:
        if (task->flag1D) {
            if (task->flag1E) {
                if (((SceneNode*)currentDrawingItem)->state != 0) {
                    task->step = 1;
                    return;
                }
            } else if (((SceneNode*)currentDrawingItem)->state != 0) {
                task->step = 18;
                return;
            }
        } else if (((SceneNode*)currentDrawingItem)->state != 0) {
            task->step = 18;
            return;
        }
        break;
    case 17:
        if ((u16)tickMemoryCardTimer() == 0) {
            task->step = 18;
            return;
        }
        break;
    case 18:
        mcardStopProbe();
        task->step++;
        return;
    case 19:
        if (cardCheck.unk49) {
            cardCheck.unk48 = 1;
            mcardShowMessage(&cardCheck, task->slot, 77, 0, 0);
        }
        parent = ((SceneNode*)currentDrawingItem)->parent;
        parent->state = task->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

void startMemoryCardCheck(void) {
    SceneNode* item = (SceneNode*)insertSceneTask(memoryCardCheckTask, 0x8000);

    item->step = 0;
    item->slot = 0;
    item->arg16 = 0;
    item->chan = 0;
    item->flag18 = 0;
    item->mode1A = 0;
    item->mode1B = 7;
    item->flag1D = 0;
    item->_21 = 0;
    ((SceneNode*)currentDrawingItem)->state = 0;
    cardSerials[1] = 0;
    cardSerials[0] = 0;
}

#define MCARD_SPAWN_CHECK_NODE(taskFn)                          \
    do {                                                        \
        newNode = (SceneNode*)insertSceneTask(taskFn, 0x8000); \
        newNode->step = 0;                                      \
        newNode->slot = node->slot;                             \
        newNode->arg16 = node->arg16;                           \
        newNode->chan = node->chan;                             \
        newNode->flag18 = node->flag18;                         \
        newNode->mode1A = node->mode1A;                         \
        newNode->flag1D = 0;                                    \
        newNode->idx20 = node->idx20;                           \
        newNode->mode1B = node->mode1B;                         \
        ((SceneNode*)currentDrawingItem)->state = 0;            \
        node->step++;                                           \
    } while (0)

static inline u8 isSlotFlagValid(u8 flag) {
    BOOL known = FALSE;

    if (flag == 0 || flag == 1) {
        known = TRUE;
    }
    return known != FALSE;
}

static inline u8 isSaveImageValid(void) {
    SaveImage* save = &g_SaveImage;
    SaveChallengeSlot* block = save->challenge;
    s32 slot;
    s32 i;
    s32 j;

    for (slot = 0; slot < SAVE_CHALLENGE_SLOTS; slot++) {
        if ((isSlotFlagValid(g_SaveImage.options.challengeSlotUsed[slot]) & 1) == 0) {
            return 0;
        }
        if ((block[slot].state._1606 != 0 && block[slot].state._441B == 0) || block[slot].state._441B != 0) {
            for (i = 0; i < 9; i++) {
                for (j = 0; j < 9; j++) {
                    if (block[slot].state.savedLineup[i].charID == block[slot].state.savedLineup[j].charID &&
                        i != j) {
                        return 0;
                    }
                }
            }
            if (block[slot].state.difficulty >= 4) {
                return 0;
            }
            if (block[slot].state._43BC < 0 || block[slot].state._43BC > 1000) {
                return 0;
            }
        }
    }
    return 1;
}

void memoryCardCheckTask(void) {
    SceneNode* node = (SceneNode*)currentDrawingItem;
    SceneNode* newNode;
    s32 status;

    switch (mcardState.chan[node->chan].probeResult) {
    case 0:
        status = 0x11;
        break;
    case -1:
        status = 0xF;
        break;
    case -3:
        status = 0;
        break;
    case -2:
        status = 4;
        break;
    default:
        status = -1;
        break;
    }
    switch (status) {
    case 4:
    case 0x11:
        node->flag1E = 1;
        break;
    case 0:
        node->flag1D = 1;
        break;
    }

    switch (node->step) {
    case 0:
        if (cardCheck.unk47 != 0) {
            node->step = 0x22;
            node->result1C = 0xB;
        } else if (cardCheck._00[0] != 0) {
            node->step = 0x22;
            node->result1C = 1;
        } else {
            mcardStartProbe();
            g_System[0x20] = 1;
            node->step = 1;
        }
        break;

    case 1:
        node->flag1D = 0;
        startCardCheck(node->slot, node->arg16, node->chan, node->mode1A, node->mode1B, node->_21);
        node->step++;
        break;

    case 2:
        if (currentDrawingItem->state != 0) {
            node->flag1D = 0;
            switch (currentDrawingItem->state) {
            case 1:
                cardSerials[node->chan] = mcardState.chan[node->chan].serialNo;
                node->step = 0xB;
                break;
            case 6:
                cardSerials[node->chan] = mcardState.chan[node->chan].serialNo;
                node->step = 0x10;
                break;
            case 10:
                node->step = 3;
                break;
            case 7:
                cardSerials[node->chan] = 0;
                node->step = 1;
                break;
            case 13:
                cardSerials[node->chan] = mcardState.chan[node->chan].serialNo;
                node->step = 0xB;
                break;
            case 8:
                cardSerials[node->chan] = 0;
                node->step = 1;
                break;
            case 9:
                cardCheck.unk44 = 1;
                node->step = 5;
                break;
            }
        }
        break;

    case 3:
        cardSerials[node->chan] = 0;
        node->result1C = 0xA;
        node->step++;
        mcardShowMessage(&cardCheck, node->slot, 2, 0, 0);
        break;

    case 4:
        switch (cardCheck.result) {
        case 1:
        case 2:
            cardCheck.unk47 = 1;
            node->step = 0x21;
            node->result1C = 0xB;
            break;
        case 3:
        case 4:
            node->step = 1;
            break;
        }
        break;

    case 5:
        if (cardCheck.unk44 != 0) {
            cardSerials[node->chan] = 0;
            mcardShowMessage(&cardCheck, node->slot, 1, 0, 0);
            node->flag1D = 0;
            node->flag1E = 0;
            node->step++;
        }
        break;

    case 6:
        switch (cardCheck.result) {
        case 1:
        case 2:
            node->step = 1;
            cardSerials[node->chan] = 0;
            break;
        case 3:
        case 4:
            node->step = 3;
            break;
        }
        break;

    case 7:
        if ((tickMemoryCardTimer() & 0xFFFF) == 0) {
            mcardCheckSpace(node->chan, node->flag18, (s16)saveFileBlocks, saveFileName,
                            cardSerials[node->chan]);
            node->step++;
        }
        break;

    case 8:
        if (currentDrawingItem->state != 0) {
            switch (mcardState.status) {
            case 0:
            case 8:
            case 16:
                node->step = 5;
                break;
            case 5:
                mcardShowMessage(&cardCheck, node->slot, 0xF, 0, 0);
                node->step = 9;
                break;
            case 6:
                mcardShowMessage(&cardCheck, node->slot, 0xE, 0, 0);
                node->step = 9;
                break;
            case 17:
                node->step = 0xD;
                break;
            default:
                node->step = 1;
                cardSerials[node->chan] = 0;
                break;
            }
        }
        break;

    case 9:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                g_System[0x21] = 1;
                node->step = 0xA;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 10:
        break;

    case 11:
        if (node->flag1D != 0) {
            node->step = 5;
        } else {
            node->step++;
            mcardShowMessage(&cardCheck, node->slot, 0xB, 0, 0);
        }
        break;

    case 12:
        if (node->flag1D != 0) {
            cardCheck.unk09 = 1;
            if (currentDrawingItem->state != 0) {
                cardCheck.unk46 = 1;
                cardCheck.unk09 = 0;
                node->step = 5;
            }
        } else if (node->flag1E != 0) {
            switch (cardCheck.result) {
            case 1:
            case 2:
                mcardShowMessage(&cardCheck, node->slot, 0, 0, 0);
                node->step = 7;
                setMemoryCardTimer(0x32);
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        } else {
            cardCheck.unk46 = 1;
            node->step = 5;
        }
        break;

    case 13:
        if ((tickMemoryCardTimer() & 0xFFFF) == 0) {
            g_System[0x20] = 0;
            initializeSaveFile();
            startCardSave(node->slot, node->arg16, node->chan, node->mode1A, node->mode1B);
            node->step++;
        }
        break;

    case 14:
        if (currentDrawingItem->state != 0) {
            node->flag1D = 0;
            switch (currentDrawingItem->state) {
            case 1:
                node->step = 0x21;
                node->result1C = 1;
                break;
            case 8:
                node->step = 3;
                break;
            case 5:
                mcardShowMessage(&cardCheck, node->slot, 0x45, 0, 0);
                node->step = 0xF;
                break;
            case 2:
            case 3:
                mcardShowMessage(&cardCheck, node->slot, 0x44, 0, 0);
                node->step = 0xF;
                break;
            case 9:
                node->step = 5;
                break;
            }
            g_System[0x20] = 1;
        }
        break;

    case 15:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 1;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 16:
        if (node->flag1D != 0) {
            node->step = 5;
        } else {
            mcardShowMessage(&cardCheck, node->slot, (u8)((node->mode1A == 0) ? 0x10 : 0x22), 0, 0);
            setMemoryCardTimer(0xB4);
            node->step++;
        }
        break;

    case 17:
        if ((tickMemoryCardTimer() & 0xFFFF) == 0) {
            newNode = (SceneNode*)insertSceneTask(readSaveTask, 0x8000);
            newNode->step = 0;
            newNode->slot = node->slot;
            newNode->arg16 = node->arg16;
            newNode->chan = node->chan;
            newNode->flag18 = node->flag18;
            newNode->mode1A = node->mode1A;
            newNode->flag1D = 0;
            newNode->idx20 = node->idx20;
            newNode->mode1B = node->mode1B;
            currentDrawingItem->state = 0;
            node->step++;
        }
        break;

    case 18:
        switch (currentDrawingItem->state) {
        case 1:
            if (!isSaveImageValid()) {
                node->step = 0x14;
            } else {
                applyLoadedSaveData(node->mode1B, 3);
                node->step = 0x21;
                node->result1C = 1;
            }
            break;
        case 2:
        case 4:
            node->step = 0x14;
            break;
        case 5:
            mcardShowMessage(&cardCheck, node->slot, 0x11, 0, 0);
            node->step = 0x20;
            break;
        case 9:
            cardSerials[node->chan] = 0;
        case 8:
            mcardShowMessage(&cardCheck, node->slot, 0x11, 0, 0);
            node->step = 0x20;
            break;
        }
        node->flag1E = 0;
        break;

    case 19:
        if (node->flag1D != 0) {
            if (currentDrawingItem->state != 0) {
                node->step = 1;
                cardSerials[node->chan] = 0;
            }
        } else {
            if (currentDrawingItem->state != 0) {
                node->step = 1;
                cardSerials[node->chan] = 0;
            }
        }
        break;

    case 20:
        mcardShowMessage(&cardCheck, node->slot, 0x27, 0, 0);
        node->step = 0x15;
    case 21:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 0x16;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 22:
        if (cardCheck.unk44 != 0) {
            if (node->flag1D != 0) {
                node->step = 5;
            } else {
                mcardShowMessage(&cardCheck, node->slot, 0x28, 0, 0);
                node->step = 0x17;
            }
        }
        break;

    case 23:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 0x18;
                setMemoryCardTimer(0x32);
                break;
            }
        }
        break;

    case 24:
        if (node->flag1D != 0) {
            node->step = 5;
        } else {
            mcardDelete(node->chan, node->flag18, cardSerials[node->chan]);
            node->step = 0x19;
        }
        break;

    case 25:
        if (currentDrawingItem->state != 0 && cardCheck.unk44 != 0) {
            node->step = 0xD;
        }
        break;

    case 26:
        mcardShowMessage(&cardCheck, node->slot, 0x39, 0, 0);
        node->step = 0x1B;
        break;

    case 27:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                mcardShowMessage(&cardCheck, node->slot, 0x3A, 0, 0);
                setMemoryCardTimer(0x64);
                node->step = 0x1C;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 28:
        if ((tickMemoryCardTimer() & 0xFFFF) == 0) {
            newNode = (SceneNode*)insertSceneTask(memoryCardTask, 0x8000);
            newNode->step = 0;
            newNode->slot = 0;
            newNode->arg16 = 0;
            newNode->chan = 0;
            newNode->flag18 = 0;
            newNode->_19 = 1;
            newNode->mode1A = 1;
            newNode->mode1B = 7;
            newNode->flag1D = 0;
            newNode->idx20 = 3;
            newNode->_21 = 5;
            cardSerials[0] = 0;
            newNode->_1F = 2;
            currentDrawingItem->state = 0;
            node->step = 0x1D;
        }
        break;

    case 29:
        if (currentDrawingItem->state != 0) {
            switch (currentDrawingItem->state) {
            case 1:
                mcardShowMessage(&cardCheck, node->slot, 0x3B, 0, 0);
                node->step = 0x1E;
                break;
            default:
                mcardShowMessage(&cardCheck, node->slot, 0x3C, 0, 0);
                node->step = 0x1F;
                break;
            }
        }
        break;

    case 30:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->result1C = 1;
                node->step = 0x22;
                break;
            }
        }
        break;

    case 31:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 3;
                break;
            }
        }
        break;

    case 32:
        if (node->flag1D != 0) {
            cardCheck.unk46 = 1;
            node->step = 5;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 1;
                break;
            case 3:
            case 4:
                node->step = 3;
                break;
            }
        }
        break;

    case 33:
        fn_8004A328(&cardCheck);
        mcardStopProbe();
        node->step++;
        break;

    case 34:
        if (cardCheck.unk49 != 0) {
            cardCheck.unk48 = 1;
            mcardShowMessage(&cardCheck, node->slot, 0x4D, 0, 0);
        }
        ((SceneNode*)currentDrawingItem)->parent->state = node->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

void checkCardTask(void) {
    SceneNode* node = (SceneNode*)currentDrawingItem;
    SceneNode* newNode;
    s32 probe;
    s32 status;
    u8 msg = 0;
    u8 savedSlot;
    u8 saved16;
    u8 savedChan;
    u8 saved18;
    u8 saved1A;

    probe = mcardState.chan[node->chan].probeResult;
    switch (probe) {
    case 0:
        status = 0x11;
        break;
    case -1:
        status = 0xF;
        break;
    case -3:
        status = 0;
        break;
    case -2:
        status = 4;
        break;
    default:
        status = -1;
        break;
    }
    switch (status) {
    case 4:
    case 0x11:
        node->flag1E = 1;
        break;
    case 0:
        node->flag1D = 1;
        break;
    }

    switch (node->step) {
    case 0:
        node->flag1D = 0;
        mcardShowMessage(&cardCheck, node->slot, 0, 0, 0);
        setMemoryCardTimer(0x64);
        node->step++;
        break;
    case 1:
        if ((u16)tickMemoryCardTimer() == 0) {
            node->step++;
        }
        break;
    case 2:
        if (node->flag1D) {
            node->step = 3;
        } else {
            node->step = 5;
        }
        break;
    case 3:
        node->flag1D = 0;
        node->flag1E = 0;
        node->step++;
        break;
    case 4:
        if (node->flag1E) {
            node->step = 0xE;
            node->result1C = 7;
        } else {
            node->step = 0xE;
            node->result1C = 9;
        }
        break;
    case 5:
        node->flag1D = 0;
        mcardCheckFile(node->chan, node->flag18, saveFileName, cardSerials[node->chan], node->mode1A ? FALSE : TRUE);
        node->step++;
        break;
    case 6:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            if (node->flag1D) {
                node->step = 3;
            } else {
                switch (mcardState.status) {
                case 0:
                    node->step = 3;
                    break;
                case 0x10:
                    node->step = 7;
                    break;
                case 1:
                    if (node->mode1A != 0) {
                        node->step = 7;
                    } else {
                        node->step = 0xA;
                    }
                    break;
                case 2:
                    if (node->mode1A != 0) {
                        node->step = 7;
                    } else {
                        node->step = 9;
                    }
                    break;
                case 3:
                case 4:
                case 7:
                    node->step = 7;
                    break;
                case 8:
                    node->step = 0xE;
                    node->result1C = 6;
                    break;
                case 0x11:
                    node->step = 0xE;
                    node->result1C = 1;
                    break;
                }
            }
        }
        break;
    case 7:
        switch (mcardState.status) {
        case 1:
            msg = (u8)(node->mode1A == 0 ? 6 : 0x15);
            break;
        case 2:
            msg = (u8)(node->mode1A == 0 ? 5 : 0x14);
            break;
        case 3:
            msg = 0x42;
            break;
        case 4:
            msg = 0x41;
            break;
        case 7:
            msg = 0x43;
            break;
        case 0x10:
            if (node->_21 == 3) {
                msg = 0x31;
            } else if (node->_21 == 2) {
                msg = 0x2A;
            } else if (node->mode1A == 2) {
                msg = 0x20;
            } else {
                msg = 0x13;
            }
            break;
        }
        mcardShowMessage(&cardCheck, node->slot, msg, 0, 0);
        setMemoryCardTimer(0x64);
        node->step++;
        break;
    case 8:
        if ((u16)tickMemoryCardTimer() != 0) {
            break;
        }
        if (node->flag1D) {
            cardCheck.unk46 = 1;
            node->step = 3;
        } else if (cardCheck.msgId == 5 || cardCheck.msgId == 6) {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 0xC;
                break;
            case 3:
            case 4:
                node->step = 0xE;
                node->result1C = 0xA;
                break;
            }
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 0;
                break;
            case 3:
            case 4:
                node->step = 0xE;
                if (node->mode1A == 0) {
                    node->result1C = 0xA;
                } else {
                    node->result1C = 0xB;
                }
                break;
            }
        }
        break;
    case 9:
        if (node->flag1D) {
            node->step = 3;
        } else {
            mcardShowMessage(&cardCheck, node->slot, 5, 1, 0);
            node->step = 0xB;
        }
        break;
    case 0xA:
        if (node->flag1D) {
            node->step = 3;
        } else {
            mcardShowMessage(&cardCheck, node->slot, 6, 1, 0);
            node->step = 0xB;
        }
        break;
    case 0xB:
        if (node->flag1D) {
            cardCheck.unk46 = 1;
            node->step = 3;
        } else {
            switch (cardCheck.result) {
            case 1:
            case 2:
                node->step = 0xC;
                break;
            case 3:
            case 4:
                node->step = 0xE;
                node->result1C = 0xA;
                break;
            }
        }
        break;
    case 0xC:
        saved1A = node->mode1A;
        saved18 = node->flag18;
        savedChan = node->chan;
        saved16 = node->arg16;
        savedSlot = node->slot;
        newNode = (SceneNode*)insertSceneTask(mcardFormatScene, 0x8000);
        newNode->step = 0;
        newNode->slot = savedSlot;
        newNode->arg16 = saved16;
        newNode->chan = savedChan;
        newNode->flag18 = saved18;
        newNode->mode1A = saved1A;
        newNode->flag1D = 0;
        ((SceneNode*)currentDrawingItem)->state = 0;
        node->step++;
        break;
    case 0xD:
        switch (((SceneNode*)currentDrawingItem)->state) {
        case 1:
            node->step = 0xE;
            node->result1C = 0xD;
            break;
        case 2:
            node->step = 0xE;
            node->result1C = 0xA;
            break;
        case 8:
            node->step = 0xE;
            node->result1C = 7;
            break;
        case 5:
            node->step = 0xE;
            node->result1C = 0xA;
            break;
        case 9:
            node->step = 0xE;
            node->result1C = 0xA;
            break;
        case 7:
            node->step = 0;
            node->result1C = 7;
            break;
        }
        break;
    case 0xE:
        ((SceneNode*)currentDrawingItem)->parent->state = node->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

static inline u32 saveSizeErrors(SaveImage* save, u32 flags, s32 block) {
    s32 mask = saveBlockMask(flags, block);
    u32 bad = 0;
    s32 i;

    for (i = 0; i < 1 + SAVE_CHALLENGE_SLOTS; i++) {
        if (mask & (1 << i)) {
            if (i == 0) {
                if (save->header.size != sizeof(SaveBlockHeader) + sizeof(SaveOptions)) {
                    bad |= 1 << i;
                }
            } else if (((SaveBlockHeader*)((u8*)save + 0x5F8 + (i - 1) * sizeof(SaveChallengeSlot)))->size !=
                       sizeof(SaveChallengeSlot)) {
                bad |= 1 << i;
            }
        }
    }
    return bad;
}

void readSaveTask(void) {
    SceneNode* task = (SceneNode*)currentDrawingItem;
    McardRequest req;
    u64* slot;
    SceneNode* parent;

    switch (cardResultCode(mcardState.chan[task->chan].probeResult)) {
    case 0:
    case 4:
        task->flag1D = 1;
        break;
    }
    switch (task->step) {
    case 0:
        task->flag1D = 0;
        req.chan = task->chan;
        req.async = task->flag18;
        req.buffer = &g_SaveImage;
        req.size = sizeof(g_SaveImage);
        req.fileName = saveFileName;
        req.attr = 0;
        req.callback = checkSaveDataCrc;
        req.callbackArg = saveBlockMask(task->mode1B, task->idx20);
        req.flags = 1;
        slot = &cardSerials[task->chan];
        mcardLoad(&req, *slot);
        task->step++;
        return;
    case 1:
        if (((SceneNode*)currentDrawingItem)->state != 0) {
            if (task->flag1D) {
                task->result1C = 9;
            } else {
                switch (mcardState.status) {
                case 17:
                    if (saveSizeErrors(&g_SaveImage, task->mode1B, task->idx20) == 0) {
                        task->result1C = 1;
                    } else {
                        task->result1C = 4;
                    }
                    break;
                case 0:
                    task->result1C = 9;
                    break;
                case 16:
                    task->result1C = 8;
                    break;
                case 11:
                    task->result1C = 4;
                    break;
                case 3:
                    task->result1C = 5;
                    break;
                default:
                    task->result1C = 2;
                    break;
                }
            }
            task->step = 2;
        }
        return;
    case 2:
        parent = ((SceneNode*)currentDrawingItem)->parent;
        parent->state = task->result1C;
        text_freeAllBlocks();
        removeCurrentDrawingItem();
        break;
    }
}

SaveImage g_SaveImage;
u64 cardSerials[4];
ARQRequest saveBackupRequest;
