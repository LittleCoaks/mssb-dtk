#include "main/text/text.h"
#include "main/text/text_draw_conditional.h"

void drawTextGroup(s32 group) {
    s32 i;

    for (i = 0; i < TEXT_BLOCK_COUNT; i++) {
        if (screenTextArray.blocks[i].state == TEXT_STATE_SHOWN && group == screenTextArray.blocks[i].drawGroup) {
            DrawText(i);
        }
    }
}
