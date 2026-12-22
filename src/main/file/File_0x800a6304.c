#include "main/file/File_0x800a6304.h"

lbl_803C6780_struct aramStack;

void freeAramHigh(void)
{
    if (aramStack.count2 != 0)
    {
        aramStack.tempValue += aramStack.values2[aramStack.count2]._04;
        aramStack.values2[aramStack.count2--]._04 = aramStack.values2[aramStack.count2]._00 = 0;
    }
}

u32 allocAramHigh(u32 param_1)
{
    u32 new_val;
    u32 base;

    param_1 = ALIGN_NEXT(param_1, 32);
    base = aramStack.values2[aramStack.count2]._00;
    aramStack.count2++;

    new_val = aramStack.values2[aramStack.count2]._00 = base - param_1;
    aramStack.values2[aramStack.count2]._04 = param_1;

    aramStack.tempValue = new_val - (aramStack.values1[aramStack.count1]._00 + aramStack.values1[aramStack.count1]._04);

    return aramStack.values2[aramStack.count2]._00;
}

void freeAramLow(void)
{
    if (aramStack.count1 != 0)
    {
        aramStack.tempValue += aramStack.values1[aramStack.count1]._04;

        aramStack.values1[aramStack.count1--]._04 = aramStack.values1[aramStack.count1]._00 = 0;
    }
}

u32 allocAramLow(u32 param_1)
{
    u32 new_val;
    u32 base;

    param_1 = ALIGN_NEXT(param_1, 32);
    base = aramStack.values1[aramStack.count1]._00;
    new_val = base + aramStack.values1[aramStack.count1++]._04;

    aramStack.values1[aramStack.count1]._00 = new_val;
    aramStack.values1[aramStack.count1]._04 = param_1;

    aramStack.tempValue = aramStack.values2[aramStack.count2]._00 - (new_val + param_1);

    return aramStack.values1[aramStack.count1]._00;
}

void initAramStack()
{
    memset(&aramStack, 0, sizeof(aramStack));
    aramStack.values1[0]._00 = 0x00804000;
    aramStack.values2[0]._00 = 0x01000000;
    aramStack.tempValue = 0x7fc000;
}
