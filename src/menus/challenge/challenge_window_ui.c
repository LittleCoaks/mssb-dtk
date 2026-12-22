#include "menus/challenge/challenge_window_ui.h"
#include "main/text/text.h"
#include "game/challenge/challenge_state.h"
#include "main/ui/File_0x80034e20.h"
#include "menus/challenge/challenge_work.h"
#include "menus/system/menu_tables.h"
#include "menus/system/menu_work_buffer.h"

void overrideUIPartTexture(void *scene, s32 handle, u32 part, u32 element, s32 frame);
void moveUIRecordToPart(void *scene, s32 a, s32 b, s32 c);

extern s16 messageBubbleOpenFrames[];
extern s16 messageBubbleCloseFrames[];

static inline TextGraphicsObject *nodeOf(TextScene *scene, MenuEntry *entry) {
    return graphicsRelatedArray[scene->firstHandle + entry->handle].object;
}

static inline void nodeShow(TextGraphicsObject *node) {
    node->flags |= UI_FLAG_VISIBLE;
}

static inline void nodeHide(TextGraphicsObject *node) {
    node->flags &= ~UI_FLAG_VISIBLE;
}

static inline void nodeSetPlayMode(TextGraphicsObject *node, u8 value) {
    ((UIRecord *)node)->playMode = value;
}

static inline u32 nodeFrame(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

static inline void nodeSetFrame(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
}

// .text:0x0003745C size:0x4 mapped:0x806764F0
void fn_2_3745C(void) {
    return;
}

// .text:0x00037430 size:0x2C mapped:0x806764C4
void challengeBoard_hideLayoutRecord(TextScene *scene, MenuEntry *entry) {
    nodeHide(nodeOf(scene, entry));
}

// .text:0x0003735C size:0xD4 mapped:0x806763F0
void challengeBoard_updateStaticRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_INIT_UNUSED:
    case ENTRY_STATE_HIDE:
    case ENTRY_STATE_RELOAD:
    case 0x24:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000372AC size:0xB0 mapped:0x80676340
void challengeBoard_updateHiddenRecord(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000370F8 size:0x1B4 mapped:0x8067618C
void menuMessage_updateScreenDim(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    case ENTRY_STATE_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00036F44 size:0x1B4 mapped:0x80675FD8
void menuMessage_updateWindow(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    case ENTRY_STATE_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00036D04 size:0x240 mapped:0x80675D98
void menuMessage_updateBubble(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        nodeSetFrame(nodeOf(scene, entry), 0x000F0000);
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWING;
        break;
    case ENTRY_STATE_SHOWING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) >= messageBubbleOpenFrames[entry->index]) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        nodeSetFrame(nodeOf(scene, entry), (u32)messageBubbleOpenFrames[entry->index] << 16);
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) >= messageBubbleCloseFrames[entry->index]) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00036B30 size:0x1D4 mapped:0x80675BC4
void menuMessage_updateNextPageArrow(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->nextPageArrowShown[entry->row] != 0) {
            nodeShow(nodeOf(scene, entry));
        } else {
            nodeHide(nodeOf(scene, entry));
        }
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    }
}

// .text:0x0003697C size:0x1B4 mapped:0x80675A10
void menuMessage_updatePortraitFrame(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    case ENTRY_STATE_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00036750 size:0x22C mapped:0x806757E4
void menuMessage_updatePortrait(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if (entry->row == 0) {
            if (menuWork->portrait != 0xA) {
                overrideUIPartTexture(scene, entry->handle, 1, 0x54, menuWork->portrait);
            }
        } else {
            overrideUIPartTexture(scene, entry->handle, 1, 0x54, challengeState->captain);
        }
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWING;
        break;
    case ENTRY_STATE_SHOWING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) >= 0x15) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00036590 size:0x1C0 mapped:0x80675624
void menuMessage_updateChoiceCursor(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        moveUIRecordToPart(scene, 0x12, menuWork->choice, entry->handle);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        moveUIRecordToPart(scene, 0x12, menuWork->choice, entry->handle);
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    }
}

// .text:0x000363C8 size:0x1C8 mapped:0x8067545C
void menuMessage_updateTextChoiceCursor(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        moveUIRecordToPart(scene, 0x293, menuWork->choice + 1, entry->handle);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        moveUIRecordToPart(scene, 0x293, menuWork->choice + 1, entry->handle);
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    }
}

// .text:0x00036204 size:0x1C4 mapped:0x80675298
void menuMessage_updateBubbleBurstMarks(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    case ENTRY_STATE_SHOW:
        if (menuWork->bubbleKind[entry->row] == MESSAGE_BUBBLE_SPIKY_BURST) {
            nodeShow(nodeOf(scene, entry));
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        if (menuWork->bubbleKind[entry->row] == MESSAGE_BUBBLE_SPIKY_BURST) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        }
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00036074 size:0x190 mapped:0x80675108
void challenge_updateNewStarsNotice(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    case ENTRY_STATE_SHOW:
        nodeSetFrame(nodeOf(scene, entry), 0);
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00035EC0 size:0x1B4 mapped:0x80674F54
void challengePauseMenu_updateRoot(TextScene *scene, MenuEntry *entry) {
    takeRequestedState(entry);
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_INIT_UNUSED:
        break;
    case ENTRY_STATE_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}
