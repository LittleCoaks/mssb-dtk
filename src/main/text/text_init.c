#include "main/text/text_init.h"
#include "main/text/text.h"

// Glyph remap table, filled at init from bank 0's string 7.
extern u16 glyphRemapTable[];

void initTextRendering(void) {
    u16* src;
    s32 i;

    screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED] = (TextBank*)screenTextArray.textBanks[TEXT_BANK_MENUS]->strings;
    screenTextArray.digitGlyphs = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[1];
    screenTextArray._7F0 = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[2];
    screenTextArray._7F8 = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[6];
    screenTextArray.glyphBase = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[5];

    src = screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED]->strings[6];
    i = 0;
    while (1) {
        if (src[i] == 0x4001) {
            return;
        }
        glyphRemapTable[i] = src[i];
        i++;
    }
}
