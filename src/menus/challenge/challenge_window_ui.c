#include "menus/challenge/challenge_window_ui.h"
#include "main/text/text.h"
#include "game/challenge/challenge_state.h"
#include "main/ui/File_0x80034e20.h"
#include "menus/challenge/challenge_work.h"

s16 largeMenuTable_getRequestedState(void *arg0);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
void fn_80036134(void *scene, s32 a, s32 b, s32 c);

extern MenuWorkBuffer *menuWork;
extern ChallengeState *challengeState;
extern s16 messageAccentOpenFrames[];
extern s16 messageAccentCloseFrames[];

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
void fn_2_37430(TextScene *scene, MenuEntry *entry) {
    nodeHide(nodeOf(scene, entry));
}

// .text:0x0003735C size:0xD4 mapped:0x806763F0
void fn_2_3735C(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case 1:
    case MENU_ENTRY_HIDE:
    case 8:
    case 0x24:
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000372AC size:0xB0 mapped:0x80676340
void fn_2_372AC(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x000370F8 size:0x1B4 mapped:0x8067618C
void fn_2_370F8(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00036F44 size:0x1B4 mapped:0x80675FD8
void menuMessage_updateWindow(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00036D04 size:0x240 mapped:0x80675D98
void menuMessage_updateAccent(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        nodeSetFrame(nodeOf(scene, entry), 0x000F0000);
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) >= messageAccentOpenFrames[entry->index]) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_HIDE:
        nodeSetFrame(nodeOf(scene, entry), (u32)messageAccentOpenFrames[entry->index] << 16);
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) >= messageAccentCloseFrames[entry->index]) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00036B30 size:0x1D4 mapped:0x80675BC4
void menuMessage_updateNextPageArrow(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        if (menuWork->nextPageArrowShown[entry->row] != 0) {
            nodeShow(nodeOf(scene, entry));
        } else {
            nodeHide(nodeOf(scene, entry));
        }
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    }
}

// .text:0x0003697C size:0x1B4 mapped:0x80675A10
void menuMessage_updatePortraitFrame(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00036750 size:0x22C mapped:0x806757E4
void menuMessage_updatePortrait(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        if (entry->row == 0) {
            if (menuWork->portrait != 0xA) {
                load_Icon(scene, entry->handle, 1, 0x54, menuWork->portrait);
            }
        } else {
            load_Icon(scene, entry->handle, 1, 0x54, challengeState->captain);
        }
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWING;
        break;
    case MENU_ENTRY_SHOWING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) >= 0x15) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_SHOWN;
        }
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00036590 size:0x1C0 mapped:0x80675624
void menuMessage_updateChoiceCursor(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        fn_80036134(scene, 0x12, menuWork->choice, entry->handle);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        fn_80036134(scene, 0x12, menuWork->choice, entry->handle);
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    }
}

// .text:0x000363C8 size:0x1C8 mapped:0x8067545C
void menuMessage_updateChoiceText(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case MENU_ENTRY_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        fn_80036134(scene, 0x293, menuWork->choice + 1, entry->handle);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_SHOWN:
        fn_80036134(scene, 0x293, menuWork->choice + 1, entry->handle);
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    }
}

// .text:0x00036204 size:0x1C4 mapped:0x80675298
void menuMessage_updateAccentKind3(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        if (menuWork->accentKind[entry->row] == 3) {
            nodeShow(nodeOf(scene, entry));
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        }
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        if (menuWork->accentKind[entry->row] == 3) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        }
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00036074 size:0x190 mapped:0x80675108
void challenge_updateNewStarsNotice(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        nodeSetFrame(nodeOf(scene, entry), 0);
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}

// .text:0x00035EC0 size:0x1B4 mapped:0x80674F54
void challenge_updatePausePanel(TextScene *scene, MenuEntry *entry) {
    s16 requested = largeMenuTable_getRequestedState(entry);
    if (requested != -1) {
        entry->state = requested;
    }
    switch (entry->state) {
    case MENU_ENTRY_INIT:
        nodeHide(nodeOf(scene, entry));
        entry->state = MENU_ENTRY_IDLE;
        break;
    case 1:
        break;
    case MENU_ENTRY_SHOW:
        nodeShow(nodeOf(scene, entry));
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_FORWARD);
        entry->state = MENU_ENTRY_SHOWN;
        break;
    case MENU_ENTRY_HIDE:
        nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_BACKWARD);
        entry->state = MENU_ENTRY_HIDING;
        break;
    case MENU_ENTRY_HIDING:
        if ((nodeFrame(nodeOf(scene, entry)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, entry), UI_PLAY_STOP);
            entry->state = MENU_ENTRY_HIDDEN;
        }
        break;
    case MENU_ENTRY_HIDDEN:
        nodeHide(nodeOf(scene, entry));
        break;
    case MENU_ENTRY_SHOWN:
        break;
    }
}
