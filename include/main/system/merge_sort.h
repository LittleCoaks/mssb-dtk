#ifndef __MAIN_SYSTEM_MERGE_SORT_H_
#define __MAIN_SYSTEM_MERGE_SORT_H_

#include "mssbTypes.h"

typedef s32 (*SortCompareFn)(const void*, const void*);

void mergeSort(void* base, void* scratch, u32 count, u32 size, SortCompareFn cmp);

#endif // !__MAIN_SYSTEM_MERGE_SORT_H_
