#include "menus/challenge/text_33E70.h"
#include "game/challenge/challenge_state.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "menus/challenge/challenge_board.h"

s16 largeMenuTable_getRequestedState(void *arg0);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
s32 text_initializeNewChannel(UnkText988Arg *arg0, s32 indexOffset, u16 arg2, s32 arg3, s32 arg4, s32 useFlag8);
void text_setPtrToWhereCharsAreStored(s32 blockIndex, s32 bankIndex, s32 stringIndex);

extern ChallengeWork *menuWork;
extern ChallengeState *challengeState;
extern s16 coinResultLineIcons[][12]; // [line][ChallengeResultKind]

// .text:0x00035DB4 size:0x10C mapped:0x80674E48
void challengePauseMenu_updateElement190(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00035A14 size:0x3A0 mapped:0x80674AA8
void challengePauseMenu_updateOption(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    s32 selected;
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        load_Icon(scene, entry->handle, 1, 0xCF, entry->index);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 3) {
            ENTRY_RECORD(scene, entry)->frame = 3 << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        selected = WORK_S16(WORK_PAUSE_CURSOR);
        if (selected == entry->row) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 8) {
                ENTRY_RECORD(scene, entry)->frame = 8 << 16;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            } else {
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
            }
        } else if ((ENTRY_RECORD(scene, entry)->frame >> 16) <= 3) {
            ENTRY_RECORD(scene, entry)->frame = 3 << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        }
        break;
    case MENU_ENTRY_HIDE:
        selected = WORK_S16(WORK_PAUSE_CURSOR);
        if (selected == entry->row) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        }
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        selected = WORK_S16(WORK_PAUSE_CURSOR);
        if (selected == entry->row) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xB) {
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_HIDDEN;
            }
        } else if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x00035860 size:0x1B4 mapped:0x806748F4
void challengeSavePrompt_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00035754 size:0x10C mapped:0x806747E8
void challengeSavePrompt_updateBacking(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000353FC size:0x358 mapped:0x80674490
void challengeSavePrompt_updateCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 5) {
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_SHOWN:
        if (WORK_S16(WORK_SAVE_ANSWER) == 0) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) <= 5) {
                ENTRY_RECORD(scene, entry)->frame = 5 << 16;
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            } else {
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
            }
        } else if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xA) {
            ENTRY_RECORD(scene, entry)->frame = 0xA << 16;
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        }
        break;
    case MENU_ENTRY_HIDE:
        if (WORK_S16(WORK_SAVE_ANSWER) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        } else {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        }
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if (WORK_S16(WORK_SAVE_ANSWER) == 0) {
            if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
                ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
                entry->state = MENU_ENTRY_HIDDEN;
            }
        } else if ((ENTRY_RECORD(scene, entry)->frame >> 16) >= 0xF) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    }
}

// .text:0x0003523C size:0x1C0 mapped:0x806742D0
void challengeSavePrompt_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xFF;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle,
                                                       (u16)entry->index, TEXT_BANK_CHALLENGE, 0x312, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    ENTRY_RECORD(scene, entry)->rgba = (ENTRY_RECORD(scene, entry)->rgba & ~0xFF) | entry->alpha;
}

// .text:0x00035088 size:0x1B4 mapped:0x8067411C
void difficultyUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00034F6C size:0x11C mapped:0x80674000
void difficultyUnlockPopup_updateElement196(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00034D70 size:0x1FC mapped:0x80673E04
void difficultyUnlockPopup_updateText(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->alpha = 0xFF;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle,
                                                       (u16)entry->index, TEXT_BANK_CHALLENGE, 0x306, 0);
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_CHALLENGE, challengeState->difficulty + 0x305);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        screenTextArray.blocks[entry->textChannel].justify = 1;
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    }
    screenTextArray.blocks[entry->textChannel].justify = 1;
    ENTRY_RECORD(scene, entry)->rgba = (ENTRY_RECORD(scene, entry)->rgba & ~0xFF) | entry->alpha;
}

// .text:0x00034BCC size:0x1A4 mapped:0x80673C60
void difficultyUnlockPopup_updateElement204(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        s16 oldTimer = entry->timer;
        entry->timer = oldTimer - 1;
        if (oldTimer <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000349F8 size:0x1D4 mapped:0x80673A8C
void difficultyUnlockPopup_updateDifficultyIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->frame = 0;
        load_Icon(scene, entry->handle, 1, 0xCD, challengeState->difficulty - 1);
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 3;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        s16 oldTimer = entry->timer;
        entry->timer = oldTimer - 1;
        if (oldTimer <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00034844 size:0x1B4 mapped:0x806738D8
void coinResult_updateRoot(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000346D8 size:0x16C mapped:0x8067376C
void coinResult_updateElement32(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x29;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        s16 oldTimer = entry->timer;
        entry->timer = oldTimer - 1;
        if (oldTimer <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00034524 size:0x1B4 mapped:0x806735B8
void coinResult_updateElement40(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x0003439C size:0x188 mapped:0x80673430
void coinResult_updateElement36(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x29;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        s16 oldTimer = entry->timer;
        entry->timer = oldTimer - 1;
        if (oldTimer <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00034214 size:0x188 mapped:0x806732A8
void coinResult_updateElement37(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        entry->timer = 0x29;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING: {
        s16 oldTimer = entry->timer;
        entry->timer = oldTimer - 1;
        if (oldTimer <= 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        }
        break;
    }
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00034060 size:0x1B4 mapped:0x806730F4
void coinResult_updateElement38(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00033E70 size:0x1F0 mapped:0x80672F04
void coinResult_updateLineIcon(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != -1) {
        entry->state = result;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        ENTRY_RECORD(scene, entry)->flags |= UI_FLAG_VISIBLE;
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_FORWARD;
        load_Icon(scene, entry->handle, 1, 0x2E,
                 coinResultLineIcons[entry->row][menuWork->resultKind]);
        break;
    case MENU_ENTRY_HIDE:
        ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((ENTRY_RECORD(scene, entry)->frame >> 16) == 0) {
            ENTRY_RECORD(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        ENTRY_RECORD(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}
