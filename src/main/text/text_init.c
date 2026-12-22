#include "main/text/text_init.h"
#include "main/text/text.h"

// Glyph remap table, filled at init from bank 0's string 7.
extern u16 glyphRemapTable[];

void initTextRendering(void) {
#if VERSION >= VERSION_US
    u16* src;
    s32 i;

#endif
    screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED] = (TextBank*)screenTextArray.textBanks[TEXT_BANK_MENUS]->strings;
#if VERSION >= VERSION_US
    screenTextArray.digitGlyphs = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[1];
    screenTextArray.unk7F0 = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[2];
    screenTextArray.unk7F8 = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[6];
    screenTextArray.glyphBase = screenTextArray.textBanks[TEXT_BANK_MENUS]->strings[5];
#else
    screenTextArray.digitGlyphs = screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED]->strings[0];
    screenTextArray.unk7F0 = screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED]->strings[1];
    screenTextArray.unk7F8 = screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED]->strings[4];
    screenTextArray.glyphBase = screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED]->strings[3];
#endif
#if VERSION >= VERSION_US

    src = screenTextArray.textBanks[TEXT_BANK_MENUS_SHIFTED]->strings[6];
    i = 0;
    while (1) {
        if (src[i] == 0x4001) {
            return;
        }
        glyphRemapTable[i] = src[i];
        i++;
    }
#endif
}
