#include "main/model/actor_array.h"
#include "main/system/memory_stack.h"
#include "main/model/File_0x800bdd74.h"
#include "HugeAnimStruct.h"


void initActorArray(int count) {
    int i;

    actorBuffers[0] = _OSAllocFromHeap(0x20, count * ACTOR_BUFFER_SIZE);
    i = 1;
    do {
        actorBuffers[i] = actorBuffers[i - 1] + ACTOR_BUFFER_SIZE;
    } while (++i < count);
    actorSize = ACTOR_BUFFER_SIZE;
    hugeAnimStruct.actorTables[0] = ActorObjectInitTable(HUGE_ANIM_OBJECT_COUNT);
}
