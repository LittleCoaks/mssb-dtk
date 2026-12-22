#define REP_HEADER_DATA_FN getRepHeaderData_menus_settings_reset
#include "header_rep_data.h"
#include "menus/system/model_state_reset.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "HugeAnimStruct.h"

// .text:0x00019F2C size:0x288 mapped:0x80658FC0
void settingValuesTo0(void) {
    s32 i;

    hugeAnimStruct._0000 = 0;
    hugeAnimStruct.archive = NULL;
    for (i = 0; i < HUGE_ANIM_MODEL_SOURCE_COUNT * 3; i++) {
        hugeAnimStruct.sourceWords[i] = 0;
    }

    hugeAnimStruct.stadiumObjectLoading = NULL;
    for (i = 0; i < 21; i++) {
        hugeAnimStruct._000C[i] = 0;
    }

    for (i = 0; i < HUGE_ANIM_ACTOR_TABLE_COUNT; i++) {
        hugeAnimStruct.actorTables[i] = NULL;
    }
    for (i = 0; i < HUGE_ANIM_LIGHT_COUNT; i++) {
        hugeAnimStruct.lights[i] = NULL;
    }
    for (i = 0; i < 21; i++) {
        hugeAnimStruct._00BC[i] = 0;
    }

    hugeAnimStruct._0110 = 0;
    for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
        memset(hugeAnimStruct.pool[i], 0, HUGE_ANIM_OBJECT_SIZE);
    }

    hugeAnimStruct.actLayout = NULL;
    hugeAnimStruct.animBank = NULL;
    hugeAnimStruct.modelData = NULL;
    for (i = 0; i < HUGE_ANIM_BANK_COUNT; i++) {
        hugeAnimStruct.animBanks[i] = NULL;
    }

    hugeAnimStruct.starAnimRelated = NULL;
    hugeAnimStruct.actorEntries = NULL;
    hugeAnimStruct._2D98 = 0;
    hugeAnimStruct.hookA = NULL;
    hugeAnimStruct.hookB = NULL;
}
