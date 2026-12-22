#ifndef __SYSTEM_SCENE_TASK_LIST_H_
#define __SYSTEM_SCENE_TASK_LIST_H_

#include "mssbTypes.h"

/* A per-frame drawing-script node. +0x10.. is scratch the node's func owns;
 * the uses seen so far:
 *  - 2D menu scenes (addGraphicsElementToScene): +0x14 u16 firstHandle,
 *    +0x16 u16 handleCount -- the node's records are
 *    graphicsRelatedArray[firstHandle + handle].object.
 *  - the audio file loader task (audioFileLoaderTask, 0x80021758):
 *    +0x14 push callback, +0x18 u8 state, +0x19 u8 audio file index.
 *  - relLoaderNode (0x80111300): +0x10 loaderFinished, +0x18 u16 loader state.
 *  - some debug.rel scenes keep a f32 at +0x14. */
typedef struct DrawingSceneStruct {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct DrawingSceneStruct *prev;
    /* 0x08 */ struct DrawingSceneStruct *next;
    /* 0x0C */ struct DrawingSceneStruct *currentDrawingItem;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ f32 unk_14;      // menu scenes: u16 firstHandle, u16 handleCount
    /* 0x18 */ u32 unk_18[2];
    /* 0x20 */ u32 unk_20[2];
    /* 0x28 */ u32 unk_28[2];
    /* 0x30 */ u32 unk_30[2];
    /* 0x38 */ u32 unk_38[2];
} DrawingSceneStruct; // size 0x40

/* DrawingSceneStruct.state. A child task sets it when it has finished. Its parent or its own loop reads it and decides what to do;
 * the task runner never reads it. */
#define SCENE_STATE_DONE 1

extern DrawingSceneStruct DSS_Head1[64];
extern DrawingSceneStruct relLoaderNode;    // 0x80111300: the root node the REL loader state machine runs on
extern DrawingSceneStruct *currentDrawingItem;
extern u16 DrawingStructArray_Count1;
extern u16 DrawingStructArray_Count2;
extern volatile u16 DrawingStructArray_SearchIndex;

void removeCurrentDrawingItem(void);
#ifndef DRAWING_PRIORITY_U16
DrawingSceneStruct *insertSceneTask(void (*func)(void), u32 priority);
#else
/* debug.rel character_viewer was built against a u16 priority: an int argument is narrowed
 * by the implicit conversion (clrlwi scheduled after the other argument setup).
 * The definition and the DOL callers take u32 (u16 regresses both). */
DrawingSceneStruct *insertSceneTask(void (*func)(void), u16 priority);
#endif
void resetAllDrawingStructs_tonop(void);
void resetAllDrawingStructs(void);
void setDrawingListHeadFunctions(void (*func)(void));
void nop_function(void);

#endif // !__SYSTEM_SCENE_TASK_LIST_H_
