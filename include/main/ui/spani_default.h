#ifndef __UI_SPANI_DEFAULT_H_
#define __UI_SPANI_DEFAULT_H_

#include "main/ui/ui_records.h"
#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

/* Frees every UIRecord of `node` by handle (never walks children). */
void removeGraphicsElementFromScene(DrawingSceneStruct* node);

/* Claims the first free UIRecord (flags == 0) in menuGraphicsStructures and
 * fills it from one UIRecordDescriptor. */
UIRecord* allocateGraphicsSlot(UIRecordDescriptor* desc);

/* The 2D UI draw pass: walks menuGraphicsStructures[uiDrawLoopStart ..
 * uiDrawLoopEnd), steps each record's frame by rate per playMode, draws it,
 * then runs the text pass. */
void updateAndDrawUIRecords(void);

extern u8 uiContainerLoadStep;
extern u8 loadingContainerSlot;
extern void* loadingContainerFile;
extern s32 loadingContainerTag;

s32 loadUIContainer(void *arg0, s32 arg1);

void unregisterUIContainer(int id);

struct LayoutFrameInfo* getUIPartFrame(int id, int handle, u16 index, s16 partSel);

void overrideUIPartTexture(void *scene, int handle, u32 part, u32 element, int frame);

void setUIPartTextureFromElement(DrawingSceneStruct* node, int slot, int handle, int elementBase, int state);

void setUIFrustumScale(f32 arg0);

#endif // !__UI_SPANI_DEFAULT_H_
