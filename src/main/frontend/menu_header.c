#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x800363d8.h"
#include "main/text/text.h"
#include "main/frontend/menu_header.h"
#include "main/frontend/menu_numbers.h"

// 0x800531D0-0x800542C4: menuHeader_updateTicker, menuHeader_update and initMenuHeaderScene, with the
// .data table that only initMenuHeaderScene reads (docs/splits.md, round 4).
// initMenuHeaderScene builds the menu header scene (title banner, screen icon and a
// ticker of up to ten text strings); menuHeader_update is its per-frame task and
// menuHeader_updateTicker steps the ticker.

#define TICKER_SLOT_FREE 0xFF

// Record handles in menuHeaderUIRecords.
#define REC_TICKER_FRAME 9   // the ticker window, hidden when the screen has no strings
#define REC_TICKER_SCROLL 10 // 10 + i scrolls ticker string i
#define REC_TICKER_OPEN 21   // the ticker's open animation; parent of string 0's text
#define REC_TICKER_TEXT 22   // 22 + i is the text record of ticker string i
// Record 5 (layout element 0xF0) is the title: a texture, which overrideUIPartTexture takes from
// frame titleFrame of element 0xEF. The ticker strings are the only font text here.


#define REC(node, h) ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + (h)].object)
#define REC_AT(node, base, i) ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + (base) + (i)].object)

UIRecordDescriptor menuHeaderUIRecords[34] = {
    { 0, 0xEC, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xB8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xB8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE8, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 4, 0, 1, 0.0f, 0, 1, 0 },
    { 0, 0xED, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 4, 0, 1, 0.0f, 0, 1, 1 },
    { 0, 0xF0, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 4, 0, 1, 0.0f, 0, 1, 2 },
    { 0, 0xEE, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 4, 0, 1, 0.0f, 0, 1, 3 },
    { 0, 0xB7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 4, 1, 1, 0.0f, 0, 1, 0 },
    { 0, 0xB7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 4, 2, 1, 0.0f, 0, 1, 0 },
    { 0, 0xEA, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 4, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE5, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 0xE6, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 10, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 21, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 11, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 12, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 13, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 14, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 15, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 16, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 17, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 18, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 19, 1, 0.0f, 0, 1, 0 },
    { 1, 0xE4, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 3, 20, 1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

MenuScreenInfo menuHeaderScreens[] = {
    { 0, 0, 0, 0, 2, 241, 245, 1 },
    { 0, 1, 0, 0, 3, 245, 252, 1 },
    { 0, 1, 0, 0, 3, 437, 446, 1 },
    { 0, 4, 0, 0, 2, 420, 426, 1 },
    { 0, 4, 0, 0, 5, 252, 258, 1 },
    { 0, 2, 0, 0, 2, 258, 261, 1 },
    { 0, 20, 0, 0, 2, 261, 270, 1 },
    { 0, 36, 0, 0, 1, 270, 278, 1 },
    { 0, 32, 0, 0, 2, 285, 288, 1 },
    { 0, 36, 0, 0, 0, 278, 285, 1 },
    { 0, 8, 0, 0, 2, 401, 404, 1 },
    { 1, 33, 1, 1, 2, NO_TICKER, 65535, 0 },
    { 1, 7, 1, 1, 2, 335, 336, 0 },
    { 1, 0, 1, 1, 2, 336, 339, 1 },
    { 1, 34, 1, 1, 2, 339, 340, 0 },
    { 1, 34, 1, 1, 1, 340, 341, 0 },
    { 1, 33, 1, 1, 2, NO_TICKER, 65535, 0 },
    { 1, 35, 1, 1, 2, 372, 373, 1 },
    { 1, 34, 1, 1, 2, 373, 374, 1 },
    { 1, 1, 1, 1, 4, 341, 345, 1 },
    { 1, 20, 1, 1, 2, 351, 354, 1 },
    { 1, 36, 1, 1, 1, 354, 362, 1 },
    { 1, 4, 1, 1, 2, 345, 351, 1 },
    { 1, 5, 1, 1, 2, NO_TICKER, 65535, 0 },
    { 1, 8, 1, 1, 2, NO_TICKER, 65535, 0 },
    { 1, 9, 1, 1, 2, NO_TICKER, 65535, 0 },
    { 1, 28, 1, 1, 2, NO_TICKER, 65535, 0 },
    { 1, 36, 1, 1, 0, 362, 369, 1 },
    { 1, 32, 1, 1, 2, 369, 372, 1 },
    { 1, 8, 1, 1, 2, 404, 408, 1 },
    { 1, 19, 1, 1, 1, 418, 419, 0 },
    { 1, 28, 1, 1, 2, 419, 420, 0 },
    { 1, 11, 1, 1, 0, 374, 378, 1 },
    { 1, 18, 1, 1, 2, 378, 382, 1 },
    { 1, 31, 1, 1, 2, 382, 385, 1 },
    { 1, 11, 1, 1, 0, 385, 389, 1 },
    { 1, 7, 1, 1, 2, 436, 437, 0 },
    { 1, 18, 1, 1, 2, 389, 392, 1 },
    { 1, 31, 1, 1, 2, 392, 395, 1 },
    { 1, 35, 1, 1, 0, 395, 396, 0 },
    { 1, 35, 1, 1, 0, 396, 397, 0 },
    { 1, 35, 1, 1, 0, 397, 398, 0 },
    { 1, 35, 1, 1, 0, 398, 399, 0 },
    { 1, 34, 1, 1, 0, 399, 400, 0 },
    { 1, 34, 1, 1, 0, 400, 401, 0 },
    { 1, 35, 1, 1, 0, 408, 409, 0 },
    { 2, 11, 2, 2, 2, 426, 431, 1 },
    { 2, 11, 2, 2, 2, 288, 293, 1 },
    { 2, 18, 2, 2, 2, 322, 326, 1 },
    { 2, 5, 2, 2, 2, NO_TICKER, 65535, 0 },
    { 2, 31, 2, 2, 2, 326, 329, 1 },
    { 3, 12, 3, 3, 2, 301, 302, 0 },
    { 3, 11, 3, 3, 2, 431, 436, 1 },
    { 3, 11, 3, 3, 2, 302, 307, 1 },
    { 3, 7, 3, 3, 2, 436, 446, 0 },
    { 3, 18, 3, 3, 2, 329, 332, 1 },
    { 3, 31, 3, 3, 2, 332, 335, 1 },
    { 3, 18, 3, 3, 2, 409, 412, 1 },
    { 3, 31, 3, 3, 2, 412, 415, 1 },
    { 3, 18, 3, 3, 0, 415, 418, 1 },
    { 4, 13, 4, 4, 2, 307, 308, 0 },
    { 4, 14, 4, 4, 2, 308, 309, 0 },
    { 4, 11, 4, 4, 2, 309, 313, 1 },
    { 4, 22, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 23, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 22, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 23, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 24, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 25, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 22, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 23, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 24, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 25, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 22, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 23, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 24, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 25, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 22, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 23, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 24, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 25, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 22, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 4, 23, 4, 4, 2, NO_TICKER, 65535, 0 },
    { 5, 6, 5, 5, 2, 313, 314, 0 },
    { 5, 29, 5, 5, 2, 314, 315, 0 },
    { 5, 15, 5, 5, 1, 316, 317, 0 },
    { 5, 15, 5, 5, 1, 317, 318, 0 },
    { 5, 16, 5, 5, 1, 318, 319, 0 },
    { 5, 17, 5, 5, 1, 320, 321, 0 },
    { 5, 17, 5, 5, 1, 319, 320, 0 },
    { 5, 29, 5, 5, 2, 317, 318, 0 },
    { 7, 3, 7, 7, 2, 321, 322, 0 },
    { 6, 21, 6, 6, 2, NO_TICKER, 65535, 0 },
};

void menuHeader_updateTicker(DrawingSceneStruct *node) {
    s32 i;
    s32 width;

    if (menuHeaderScreens[menuNumber.screen].firstString != NO_TICKER) {
        if (menuNumber.tickerState == 0) {
            for (i = 0; i < menuNumber.tickerCount; i++) {
                REC_AT(node, REC_TICKER_TEXT, i)->flags |= UI_FLAG_VISIBLE;
            }
            REC(node, REC_TICKER_FRAME)->flags |= UI_FLAG_VISIBLE;
            if ((REC(node, REC_TICKER_FRAME)->frame >> 16) == 15) {
                if (menuNumber.tickerOpening == 0) {
                    width = calculateTextBlockWidth(menuNumber.textBlocks[0]);
                    for (i = 0; i < TICKER_MAX; i++) {
                        menuNumber.tickerSlots[i] = TICKER_SLOT_FREE;
                    }
                    menuNumber.tickerCurrent = 0;
                    REC(node, REC_TICKER_SCROLL)->frame = width << 16;
                    REC(node, REC_TICKER_SCROLL)->playMode = UI_PLAY_STOP;
                    REC(node, REC_TICKER_OPEN)->frame = 0;
                    REC(node, REC_TICKER_OPEN)->flags |= UI_FLAG_VISIBLE;
                    if (menuHeaderScreens[menuNumber.screen].unkE != 0) {
                        REC(node, REC_TICKER_OPEN)->playMode = UI_PLAY_FORWARD;
                        menuNumber.tickerOpening = 1;
                    } else {
                        REC(node, REC_TICKER_OPEN)->playMode = UI_PLAY_STOP;
                    }
                }
                if ((REC(node, REC_TICKER_OPEN)->frame >> 16) > 15 && menuNumber.tickerOpening != 0) {
                    menuNumber.tickerState = 1;
                    menuNumber.tickerOpening = 0;
                }
            }
        } else if (menuNumber.tickerState == 1) {
            if ((REC(node, REC_TICKER_OPEN)->frame >> 16) == 0x73) {
                menuNumber.tickerState = 2;
                REC(node, REC_TICKER_SCROLL)->playMode = UI_PLAY_FORWARD;
            }
        } else if (menuNumber.tickerState == 2) {
            calculateTextBlockWidth(menuNumber.textBlocks[menuNumber.tickerCurrent]);
            width = calculateTextBlockWidth(menuNumber.textBlocks[menuNumber.tickerCurrent]);
            if ((REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->frame >> 16) > width) {
                menuNumber.tickerSlots[menuNumber.tickerCurrent] = menuNumber.tickerCurrent;
                if (++menuNumber.tickerCurrent == menuNumber.tickerCount) {
                    menuNumber.tickerCurrent = 0;
                }
                REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->flags |= UI_FLAG_VISIBLE;
                REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->frame = 0;
                REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerCurrent)->playMode = UI_PLAY_FORWARD;
            }
            for (i = 0; i < TICKER_MAX; i++) {
                if (menuNumber.tickerSlots[i] != TICKER_SLOT_FREE && (REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->frame >> 16) == 0x500) {
                    REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->frame = 0;
                    REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->playMode = UI_PLAY_STOP;
                    REC_AT(node, REC_TICKER_SCROLL, menuNumber.tickerSlots[i])->flags &= ~UI_FLAG_VISIBLE;
                }
            }
        }
    } else if (menuNumber.tickerState != 0) {
        for (i = 0; i < TICKER_MAX; i++) {
            REC_AT(node, REC_TICKER_TEXT, i)->flags &= ~UI_FLAG_VISIBLE;
            REC_AT(node, REC_TICKER_SCROLL, i)->frame = 0;
            REC_AT(node, REC_TICKER_SCROLL, i)->playMode = UI_PLAY_STOP;
        }
        REC(node, REC_TICKER_FRAME)->flags &= ~UI_FLAG_VISIBLE;
        REC(node, REC_TICKER_OPEN)->frame = 0;
        REC(node, REC_TICKER_OPEN)->playMode = UI_PLAY_STOP;
        menuNumber.tickerState = 0;
    }
}

// Stops a forward-playing record once it reaches `frame`.
static inline u8 stopAtFrame(UIRecord *rec, s32 frame) {
    if ((s32)(rec->frame >> 16) >= frame) {
        rec->playMode = UI_PLAY_STOP;
        return TRUE;
    }
    return FALSE;
}

// Stops a backward-playing record once it is back at frame 0.
static inline u8 stopAtStart(UIRecord *rec) {
    if ((s32)(rec->frame >> 16) <= 0) {
        rec->playMode = UI_PLAY_STOP;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL flagSet(u8 flag) {
    return flag != 0 ? TRUE : FALSE;
}

void menuHeader_update(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 i;
    s32 done;

    if (flagSet(menuNumber.removeNow)) {
        menuNumber.removeNow = 0;
    } else {
        switch (menuNumber.unk6) {
        case 0:
            if (menuNumber.unk4 == 0) {
                menuNumber.unk4 = 1;
                REC(node, 0)->frame = 0;
            }
            if (menuNumber.closeRequest != 0) {
                REC(node, 0)->playMode = UI_PLAY_FORWARD;
                REC(node, REC_TICKER_FRAME)->playMode = UI_PLAY_BACKWARD;
                menuNumber.closeRequest = 0;
                menuNumber.closing = 1;
            }
            if (menuNumber.closing == 0) {
                if ((s32)(REC(node, 0)->frame >> 16) >= 20) {
                    REC(node, 0)->playMode = UI_PLAY_STOP;
                }
            } else if (menuNumber.closing != 0) {
                done = 0;
                done += stopAtFrame(REC(node, 0), 40) != FALSE;
                done += stopAtStart(REC(node, REC_TICKER_FRAME)) != FALSE;
                if (done == 2) {
                    menuNumber.closing = 0;
                    menuNumber.unk4 = 0;
                    menuNumber.closed = 1;
                }
            }
            if (menuNumber.prevScreen != menuNumber.screen || menuNumber.prevUnk3 != menuNumber.unk3) {
                REC(node, 6)->frame = (menuNumber.unk3 + menuHeaderScreens[menuNumber.screen].category) << 16;
                overrideUIPartTexture(node, 5, 1, 0xEF, menuHeaderScreens[menuNumber.screen].titleFrame);
                REC(node, 5)->frame = menuHeaderScreens[menuNumber.screen].unk6 << 16;
                REC(node, 6)->frame = menuHeaderScreens[menuNumber.screen].unk4 << 16;
                REC(node, 1)->frame = 0;
                REC(node, 2)->frame = 10 << 16;
                REC(node, 1)->playMode = UI_PLAY_FORWARD;
                REC(node, 2)->playMode = UI_PLAY_BACKWARD;
                REC(node, 7)->frame = menuNumber.label << 16;
                if (menuNumber.unk27 != 0) {
                    REC(node, 8)->frame = menuNumber.label << 16;
                    menuNumber.unk27 = 0;
                } else {
                    REC(node, 8)->frame = menuNumber.prevLabel << 16;
                }
                menuNumber.tickerCount = menuHeaderScreens[menuNumber.screen].endString - menuHeaderScreens[menuNumber.screen].firstString;
                if (menuNumber.tickerCount == 0) {
                    REC(node, REC_TICKER_FRAME)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (i = 0; i < TICKER_MAX; i++) {
                    if (i < menuNumber.tickerCount) {
                        REC_AT(node, REC_TICKER_TEXT, i)->flags |= UI_FLAG_VISIBLE;
                        if (menuNumber.textBlocks[i] != -1) {
                            text_setPtrToWhereCharsAreStored(menuNumber.textBlocks[i], TEXT_BANK_MENUS, i + menuHeaderScreens[menuNumber.screen].firstString);
                        } else {
                            menuNumber.textBlocks[i] = text_initializeNewChannel((UnkText988Arg *)node, REC_TICKER_TEXT + i, 0, TEXT_BANK_MENUS, i + menuHeaderScreens[menuNumber.screen].firstString, 0);
                        }
                    } else {
                        REC_AT(node, REC_TICKER_TEXT, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                    if (i == 0) {
                        REC_AT(node, REC_TICKER_SCROLL, i)->flags |= UI_FLAG_VISIBLE;
                    }
                    REC_AT(node, REC_TICKER_SCROLL, i)->frame = 0;
                    REC_AT(node, REC_TICKER_SCROLL, i)->playMode = UI_PLAY_STOP;
                    if (i != 0) {
                        REC_AT(node, REC_TICKER_SCROLL, i)->frame = 0;
                        REC_AT(node, REC_TICKER_SCROLL, i)->flags &= ~UI_FLAG_VISIBLE;
                        REC_AT(node, REC_TICKER_TEXT, i)->frame = 0;
                        REC_AT(node, REC_TICKER_TEXT, i)->flags &= ~UI_FLAG_VISIBLE;
                    }
                }
                menuNumber.tickerState = 0;
                menuNumber.tickerOpening = 0;
            }
            menuHeader_updateTicker(node);
            break;
        case 1:
            if (menuNumber.unk7 == 0) {
                REC(node, 0)->playMode = UI_PLAY_BACKWARD;
                REC(node, 3)->flags &= ~UI_FLAG_VISIBLE;
                menuNumber.unk7 = 1;
            } else {
                done = 0;
                done += stopAtStart(REC(node, 0)) != FALSE;
                if (done == 1) {
                    menuNumber.unk7 = 0;
                    menuNumber.unk6 = 0;
                }
            }
            break;
        case 2:
            if (menuNumber.unk7 == 0) {
                REC(node, 0)->playMode = UI_PLAY_FORWARD;
                REC(node, 3)->flags |= UI_FLAG_VISIBLE;
                menuNumber.unk7 = 1;
            } else {
                done = 0;
                done += stopAtFrame(REC(node, 0), 20) != FALSE;
                if (done == 1) {
                    menuNumber.unk7 = 0;
                    menuNumber.unk6 = 0;
                }
            }
            break;
        }
        menuNumber.prevScreen = menuNumber.screen;
        menuNumber.prevUnk3 = menuNumber.unk3;
        if (menuNumber.closed == 0) {
            return;
        }
    }
    menuNumber.prevScreen = 0;
    menuNumber.screen = 0;
    menuNumber.tickerState = 0;
    menuNumber.unk21 = 0;
    menuNumber.unk22 = 0;
    menuNumber.unk3 = 0;
    for (i = 0; i < TICKER_MAX; i++) {
        text_freeBlock(menuNumber.textBlocks[i]);
    }
    detachSceneText(node);
    removeGraphicsElementFromScene(node);
    removeCurrentDrawingItem();
}

static inline void clearTextBlocks(void) {
    s32 j;

    for (j = 0; j < TICKER_MAX; j++) {
        menuNumber.textBlocks[j] = -1;
    }
}

void initMenuHeaderScene(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 i;

    menuNumber.closed = 0;
    menuNumber.closing = 0;
    menuNumber.closeRequest = 0;
    menuNumber.unk4 = 0;
    clearTextBlocks();
    addGraphicsElementToScene(node, menuHeaderUIRecords);
    REC(node, 6)->frame = (menuNumber.unk3 + menuHeaderScreens[menuNumber.screen].category) << 16;
    REC(node, 5)->frame = menuHeaderScreens[menuNumber.screen].unk6 << 16;
    overrideUIPartTexture(node, 5, 1, 0xEF, menuHeaderScreens[menuNumber.screen].titleFrame);
    REC(node, 4)->frame = menuHeaderScreens[menuNumber.screen].unk4 << 16;
    REC(node, 3)->frame = menuHeaderScreens[menuNumber.screen].unk6 << 16;
    menuNumber.unk27 = 1;
    REC(node, 7)->frame = menuNumber.label << 16;
    REC(node, 8)->frame = menuNumber.prevLabel << 16;
    if (menuHeaderScreens[menuNumber.screen].firstString != NO_TICKER) {
        menuNumber.tickerCount = menuHeaderScreens[menuNumber.screen].endString - menuHeaderScreens[menuNumber.screen].firstString;
        for (i = 0; i < TICKER_MAX; i++) {
            if (i < menuNumber.tickerCount) {
                menuNumber.textBlocks[i] = text_initializeNewChannel((UnkText988Arg *)node, REC_TICKER_TEXT + i, 0, TEXT_BANK_MENUS, i + menuHeaderScreens[menuNumber.screen].firstString, 0);
            } else {
                menuNumber.textBlocks[i] = text_initializeNewChannel((UnkText988Arg *)node, REC_TICKER_TEXT + i, 0, TEXT_BANK_MENUS, menuHeaderScreens[menuNumber.screen].firstString, 0);
            }
        }
    } else {
        REC(node, REC_TICKER_FRAME)->flags &= ~UI_FLAG_VISIBLE;
    }
    menuNumber.removeNow = 0;
    currentDrawingItem->func = menuHeader_update;
}
