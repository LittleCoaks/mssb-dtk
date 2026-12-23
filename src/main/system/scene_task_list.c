#include "main/system/scene_task_list.h"
#include "main/system/main.h"

// DSS_Head1 starts with a head and tail sentinel for each list; the rest are free items.
#define DRAWING_ITEM_COUNT 64
#define DRAWING_LIST_COUNT 3
#define DRAWING_SENTINEL_COUNT (DRAWING_LIST_COUNT * 2)

DrawingSceneStruct relLoaderNode = { PrepFilesToBeLoaded };
u16 DrawingStructArray_Count2 = 0;
u16 DrawingStructArray_Count1 = 0;
volatile u16 DrawingStructArray_SearchIndex = 0;
DrawingSceneStruct *currentDrawingItem = NULL;

DrawingSceneStruct DSS_Head1[DRAWING_ITEM_COUNT];

static inline DrawingSceneStruct *getPrevDrawingItem(DrawingSceneStruct *item) {
    return item->prev;
}

void removeCurrentDrawingItem(void) {
    if (DrawingStructArray_Count1 == 0) {
        return;
    }

    getPrevDrawingItem(currentDrawingItem)->next = currentDrawingItem->next;
    currentDrawingItem->next->prev = getPrevDrawingItem(currentDrawingItem);
    currentDrawingItem->func = NULL;
    DrawingStructArray_Count1--;
}

DrawingSceneStruct *insertSceneTask(void (*func)(void), u32 priority) {
    DrawingSceneStruct *prev;
    DrawingSceneStruct *next;
    DrawingSceneStruct *item;
    u16 idx;

    do {
        idx = DrawingStructArray_SearchIndex + 1;
        DrawingStructArray_SearchIndex = idx;
        idx = idx & (DRAWING_ITEM_COUNT - 1);
        DrawingStructArray_SearchIndex = idx;
    } while (DSS_Head1[idx].func != NULL);

    next = &DSS_Head1[DrawingStructArray_Count2 * 2];
    do {
        next = next->next;
    } while (next->priority < (u16)priority);

    prev = next->prev;
    item = &DSS_Head1[idx];
    next->prev = item;
    prev->next = item;
    item->func = func;
    item->prev = prev;
    item->next = next;
    item->currentDrawingItem = currentDrawingItem;
    item->state = 0;
    item->priority = priority;
    DrawingStructArray_Count1++;
    *(u32 *)&item->unk_14 = 0;
    item->unk_18[0] = item->unk_18[1] = 0;
    item->unk_20[0] = item->unk_20[1] = 0;
    item->unk_28[0] = item->unk_28[1] = 0;
    item->unk_30[0] = item->unk_30[1] = 0;
    item->unk_38[0] = item->unk_38[1] = 0;
    return item;
}

// Makes an empty list: its sentinels hold the lowest and highest priority, so every item
// is inserted between them.
static inline void initDrawingList(DrawingSceneStruct *head, DrawingSceneStruct *tail) {
    head->prev = NULL;
    head->next = tail;
    head->currentDrawingItem = &relLoaderNode;
    head->state = 0;
    head->priority = 0;
    tail->prev = head;
    tail->next = NULL;
    tail->currentDrawingItem = &relLoaderNode;
    tail->state = 0;
    tail->priority = 0xFFFF;
}

static inline void initDrawingLists(void) {
    int i;
    DrawingSceneStruct *list;

    list = DSS_Head1;
    i = DRAWING_LIST_COUNT;
    do {
        initDrawingList(&list[0], &list[1]);
        list += 2;
    } while (--i != 0);
}

static inline void freeDrawingItems(void) {
    int i;
    DrawingSceneStruct *item;

    item = &DSS_Head1[DRAWING_SENTINEL_COUNT];
    i = DRAWING_ITEM_COUNT - DRAWING_SENTINEL_COUNT;
    do {
        item->func = NULL;
        item++;
    } while (--i != 0);

    DrawingStructArray_Count1 = 0;
    DrawingStructArray_Count2 = 0;
    DrawingStructArray_SearchIndex = DRAWING_SENTINEL_COUNT - 1;
}

// resetAllDrawingStructs, plus a do-nothing function on every sentinel.
void resetAllDrawingStructs_tonop(void) {
    int i;
    DrawingSceneStruct *item;

    initDrawingLists();
    freeDrawingItems();

    item = DSS_Head1;
    i = DRAWING_SENTINEL_COUNT;
    do {
        item->func = nop_function;
        item++;
    } while (--i != 0);
}

void resetAllDrawingStructs(void) {
    int i;
    DrawingSceneStruct *list;

    list = DSS_Head1;
    i = DRAWING_LIST_COUNT;
    do {
        initDrawingList(&list[0], &list[1]);
        list += 2;
    } while (--i != 0);

    freeDrawingItems();
}

void setDrawingListHeadFunctions(void (*func)(void)) {
    DrawingSceneStruct *list;
    int i;

    if (func == NULL) {
        func = nop_function;
    }

    list = DSS_Head1;
    i = DRAWING_LIST_COUNT;
    do {
        list->func = func;
        list += 2;
    } while (--i != 0);
}

void nop_function(void) {
}
