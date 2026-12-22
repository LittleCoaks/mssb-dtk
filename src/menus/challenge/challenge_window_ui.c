#include "menus/challenge/challenge_window_ui.h"
#include "main/text/text.h"
#include "game/challenge/challenge_state.h"
#include "main/ui/File_0x80034e20.h"

s16 largeMenuTable_getRequestedState(void *arg0);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
void fn_80036134(void *scene, s32 a, s32 b, s32 c);

extern u8 *menuWork;
extern ChallengeState *challengeState;
extern s16 lbl_2_data_C8F8[];
extern s16 lbl_2_data_C904[];

#define WORK_BASE() (menuWork + 0x190000)

static inline s16 workS16(s32 off) {
    return *(s16 *)(WORK_BASE() + off);
}

static inline s16 workTableS16(s32 off, s32 index) {
    return ((s16 *)(WORK_BASE() + off))[index];
}

static inline TextGraphicsObject *nodeOf(TextScene *scene, TextHandleRec *rec) {
    return graphicsRelatedArray[scene->firstHandle + rec->handle].object;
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
void fn_2_37430(TextScene *scene, TextHandleRec *rec) {
    nodeHide(nodeOf(scene, rec));
}

// .text:0x0003735C size:0xD4 mapped:0x806763F0
void fn_2_3735C(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        rec->state = 0x25;
        break;
    case 1:
    case 5:
    case 8:
    case 0x24:
    case 0x25:
        break;
    }
}

// .text:0x000372AC size:0xB0 mapped:0x80676340
void fn_2_372AC(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        rec->state = 0x26;
        break;
    case 2:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 0x25:
        break;
    }
}

// .text:0x000370F8 size:0x1B4 mapped:0x8067618C
void fn_2_370F8(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00036F44 size:0x1B4 mapped:0x80675FD8
void fn_2_36F44(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00036D04 size:0x240 mapped:0x80675D98
void fn_2_36D04(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0x000F0000);
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 3;
        break;
    case 3:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= lbl_2_data_C8F8[rec->unk10]) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 0x25;
        }
        break;
    case 5:
        nodeSetFrame(nodeOf(scene, rec), (u32)lbl_2_data_C8F8[rec->unk10] << 16);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= lbl_2_data_C904[rec->unk10]) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00036B30 size:0x1D4 mapped:0x80675BC4
void fn_2_36B30(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        if (workTableS16(0x7298, rec->unkA) != 0) {
            nodeShow(nodeOf(scene, rec));
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
        rec->state = 6;
        break;
    case 6:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x0003697C size:0x1B4 mapped:0x80675A10
void fn_2_3697C(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00036750 size:0x22C mapped:0x806757E4
void fn_2_36750(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        if (rec->unkA == 0) {
            if (workS16(0x72AA) != 0xA) {
                load_Icon(scene, rec->handle, 1, 0x54, workS16(0x72AA));
            }
        } else {
            load_Icon(scene, rec->handle, 1, 0x54, challengeState->captain);
        }
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 3;
        break;
    case 3:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 0x15) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 0x25;
        }
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00036590 size:0x1C0 mapped:0x80675624
void fn_2_36590(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        fn_80036134(scene, 0x12, workS16(0x72B0), rec->handle);
        rec->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x12, workS16(0x72B0), rec->handle);
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
        rec->state = 6;
        break;
    case 6:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x000363C8 size:0x1C8 mapped:0x8067545C
void fn_2_363C8(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        fn_80036134(scene, 0x293, workS16(0x72B0) + 1, rec->handle);
        rec->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x293, workS16(0x72B0) + 1, rec->handle);
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
        rec->state = 6;
        break;
    case 6:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00036204 size:0x1C4 mapped:0x80675298
void fn_2_36204(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
        break;
    case 2:
        if (workTableS16(0x72AC, rec->unkA) == 3) {
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        }
        rec->state = 0x25;
        break;
    case 5:
        if (workTableS16(0x72AC, rec->unkA) == 3) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
        }
        rec->state = 6;
        break;
    case 6:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00036074 size:0x190 mapped:0x80675108
void fn_2_36074(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
        rec->state = 6;
        break;
    case 6:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00035EC0 size:0x1B4 mapped:0x80674F54
void fn_2_35EC0(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}
