#include "main/ui/File_0x800203e0.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80035838.h"
#include "main/ui/File_0x8003649c.h"
#include "main/system/memory_stack.h"
#include "main/graphics/texture_header.h"
#include "main/file/dvdsys.h"
#include "game/match_setup/match_loading.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "main/file/dvd_cancel.h"
#include "main/file/assets.h"

// 0x80020278-0x80021188: one translation unit by its .sdata and .data order
// (docs/splits.md, 2026-11-21): the former File_0x800203e0.c and
// File_0x800204cc.c plus loadSceneTransitionTexture, loadStadiumUIFile, fn_8002059C, fn_80020624,
// fn_800206FC and initSceneTransition, which have no C yet.

SceneChangeState lbl_8037169C;
extern int rand(void);
extern void fn_8001FE00(DrawingSceneStruct* item);

MatchFileDescriptor CommonUIFiles_main[62] = {
    { ASSET_TEX_IN_GAME_HUD_TEXT_COUNTS_TEAM_NAMES_RESULTS },
    { ASSET_TEX_HUD_FRAMES },
    { ASSET_TEX_CONTROLS_SCREEN },
    { ASSET_TEX_RESULTS_AND_RANKING_SCREENS },
    { ASSET_TEX_PLAY_CALL_TEXT_DOUBLE_LIGHTNING },
    { ASSET_TEX_MENU_BARS_AND_CURSORS },
    { ASSET_TEX_HELP_SCREENS_BATTING_MARIO },
    { ASSET_TEX_HELP_SCREENS_PITCHING_BOWSER },
    { ASSET_TEX_HELP_SCREENS_3 },
    { ASSET_TEX_HELP_SCREENS_4 },
    { ASSET_TEX_HELP_SCREENS_5 },
    { ASSET_TEX_HELP_SCREENS_6 },
    { ASSET_TEX_HELP_SCREENS_7 },
    { ASSET_TEX_HELP_SCREENS_8 },
    { ASSET_TEX_PRACTICE_ICONS_BALL_BAT_GOOD_JOB },
    { ASSET_TEX_TEXT_GLYPH_SHEETS },
    { ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS },
    { ASSET_TEX_TEAM_NAME_LOGOS_MARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_LUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_PEACH },
    { ASSET_TEX_TEAM_NAME_LOGOS_DAISY },
    { ASSET_TEX_TEAM_NAME_LOGOS_YOSHI },
    { ASSET_TEX_TEAM_NAME_LOGOS_BIRDO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR },
    { ASSET_TEX_HELP_TEXT_PAGES },
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
    { ASSET_TEX_RECORDS_BOOK },
    { ASSET_STADIUM_PREVIEWS },
    { ASSET_TEX_OPTIONS_SCREEN_TEXT },
    { ASSET_TEX_TITLE_SCREEN_LOGO_AND_ARTWORK },
    { ASSET_TEX_TITLE_SCREEN_MARIO_AND_DK_ARTWORK },
    { ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP },
    { ASSET_TEX_CHARACTER_PORTRAITS_DOTTED },
    { ASSET_TEX_BLANK_TEXTURE_1 },
    { ASSET_TEX_BLANK_TEXTURE_2 },
    { ASSET_TEX_BLANK_TEXTURE_3 },
    { ASSET_TEX_BLANK_TEXTURE_4 },
    { ASSET_TEX_BLANK_TEXTURE_5 },
    { ASSET_TEX_BLANK_TEXTURE_6 },
    { ASSET_TEX_BLANK_TEXTURE_7 },
    { ASSET_TEX_LOADING_TIP_WELCOME_TO_MARIO_SUPERSTAR_BASEBALL },
    { ASSET_TEX_LOADING_TIP_WHAT_S_A_STAR_CHANCE },
    { ASSET_TEX_LOADING_TIP_STAR_CHANCE },
    { ASSET_TEX_LOADING_TIP_WHAT_S_CHEMISTRY },
    { ASSET_TEX_LOADING_TIP_WATCH_YOUR_STAMINA },
    { ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_BLOCKS },
    { ASSET_TEX_LOADING_TIP_WATCH_OUT_FOR_BARRELS },
    { ASSET_TEX_LOADING_TIP_CAREFUL_WHEN_YOU_CROSS_THE_RIVER },
    { ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_A_KLAPTRAP },
    { ASSET_TEX_LOADING_TIP_STAY_AWAY_FROM_CHAIN_CHOMPS },
    { ASSET_TEX_LOADING_TIP_FORECAST_SANDSTORMS },
    { ASSET_TEX_LOADING_TIP_TEAM_STARS_ARE_HIDDEN_IN_THE_SAND },
    { ASSET_TEX_LOADING_TIP_PIRANHA_PLANT_INFESTATION },
    { ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_STAR_PIRANHA_PLANT },
    { ASSET_TEX_LOADING_TIP_THWOMPS_CAN_BE_A_PAIN },
    { ASSET_TEX_LOADING_TIP_DON_T_GET_BURNT },
    { ASSET_TEX_LOADING_TIP_AIM_FOR_THE_STAR_PANEL },
};

UIRecordDescriptor lbl_800EF3B0[6] = {
    { 0, 0x14, { 0 }, 0x00000000, 0, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0x15, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0x10, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0xD, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 1, 0xE, { 0 }, 0xFFFFFFFF, 0, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor lbl_800EF470[2] = {
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 1, UI_NO_PARENT, 13, { 0 }, 1, 0 },
    { UI_DESC_END },
};

u32 lbl_800EF4B0[6] = {0, 1, 2, 3, 4, 5};

u16 lbl_803CB7C8[2] = {0x15, 0x09};
__declspec(section ".sdata") u8 lbl_803CB7CC[12] = {0, 1, 2, 3, 4, 5, 6};

#define ITEM_U16(item, off) (*(u16*)((u8*)(item) + (off)))
#define ITEM_FRAME(item) ITEM_U16(item, 0x18)
#define ITEM_TEXT(item) ITEM_U16(item, 0x1C)
#define REC(item, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(item))->firstHandle + (n)].object)

void fn_80020624(void);

void fn_80020624(void);

BOOL loadSceneTransitionTexture(s32 file) {
    MatchFileDescriptor* desc;

    if (lbl_8037169C.textureStage == 0) {
        desc = &CommonUIFiles_main[file + 0x2D];
        lbl_8037169C.texture = allocateAlignedMemoryBlock(0x20, desc->_4 & 0x0FFFFFFF);
        ARAMTransfer(desc, (s32)lbl_8037169C.texture, 1, 0);
        lbl_8037169C.textureFile = file;
        lbl_8037169C.textureAlpha = 0;
        lbl_8037169C.textureStage++;
    } else if (lbl_8037169C.textureStage == 1) {
        if (g_DiskLoader.loadStatus.bytes[1] != 1) {
            return FALSE;
        }
        convertTextureHeader(lbl_8037169C.texture);
        lbl_8037169C.textureEnd = (u8*)lbl_8037169C.texture + *(u16*)((u8*)lbl_8037169C.texture + 0x20) * 0x20 + 4;
        lbl_8037169C.textureStage = 2;
        return TRUE;
    }
    return FALSE;
}

BOOL loadStadiumUIFile(void) {
    return diskReadRelated(&CommonUIFiles_main[lbl_803CB7CC[g_d_GameSettings.StadiumID] + 0x26], 0xD) != 0;
}

void challenge_setTransitionScreenCharacterPortrait(E(u8, SCENE_TRANSITION) request, s8 charID) {
    if (charID >= 0) {
        lbl_8037169C.transitionPortraitCharID = charID;
    }
    if (request == SCENE_TRANSITION_OVERLAY_PLAY) {
        lbl_8037169C.state = SCENE_TRANSITION_OVERLAY_PLAY;
        lbl_8037169C.requestDuration = 1;
        insertSceneTask(fn_80020624, 2);
        return;
    }
    if (request == SCENE_TRANSITION_FADE_IN || request == SCENE_TRANSITION_RANDOM_IN || request == SCENE_TRANSITION_LOADING_IN) {
        u8 current = lbl_8037169C.state;

        if (current >= SCENE_TRANSITION_RANDOM_OUT && current <= SCENE_TRANSITION_RANDOM_IN) {
            request = SCENE_TRANSITION_RANDOM_IN;
        } else if (current >= SCENE_TRANSITION_PORTRAIT_IN && current <= SCENE_TRANSITION_PORTRAIT_OUT) {
            request = SCENE_TRANSITION_PORTRAIT_IN;
        } else if (current >= SCENE_TRANSITION_LOADING_IN && current <= SCENE_TRANSITION_LOADING_OUT) {
            request = SCENE_TRANSITION_LOADING_IN;
        } else {
            request = SCENE_TRANSITION_FADE_IN;
        }
    }
    lbl_8037169C.request = request;
    lbl_8037169C.requestDuration = 1;
}

void fn_80020624(void);

void changeScene(E(u8, SCENE_TRANSITION) request, u16 duration) {
    if (request == SCENE_TRANSITION_OVERLAY_PLAY) {
        lbl_8037169C.requestDuration = duration;
        lbl_8037169C.state = SCENE_TRANSITION_OVERLAY_PLAY;
        insertSceneTask(fn_80020624, 2);
        return;
    }
    if (request == SCENE_TRANSITION_FADE_IN || request == SCENE_TRANSITION_RANDOM_IN || request == SCENE_TRANSITION_LOADING_IN) {
        u8 current = lbl_8037169C.state;

        if (current >= SCENE_TRANSITION_RANDOM_OUT && current <= SCENE_TRANSITION_RANDOM_IN) {
            request = SCENE_TRANSITION_RANDOM_IN;
        } else if (current >= SCENE_TRANSITION_PORTRAIT_IN && current <= SCENE_TRANSITION_PORTRAIT_OUT) {
            request = SCENE_TRANSITION_PORTRAIT_IN;
        } else if (current >= SCENE_TRANSITION_LOADING_IN && current <= SCENE_TRANSITION_LOADING_OUT) {
            request = SCENE_TRANSITION_LOADING_IN;
        } else {
            request = SCENE_TRANSITION_FADE_IN;
        }
    }
    lbl_8037169C.request = request;
    lbl_8037169C.requestDuration = duration;
}

void fn_8002059C(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (lbl_8037169C.state == SCENE_TRANSITION_OVERLAY_PLAY && REC(item, 0)->unk69[0] == 2) {
        lbl_8037169C.done = TRUE;
        lbl_8037169C.state = SCENE_TRANSITION_NONE;
    } else {
        lbl_8037169C.done = FALSE;
        return;
    }
    lbl_8037169C.overlayActive = FALSE;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void fn_80020624(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (lbl_8037169C.overlayActive != 0) {
        removeCurrentDrawingItem();
    } else {
        addGraphicsElementToScene(item, lbl_800EF470);
        if (lbl_8037169C.state == SCENE_TRANSITION_OVERLAY_PLAY) {
            REC(item, 0)->playMode = UI_PLAY_FORWARD;
            REC(item, 0)->frame = 0;
        }
        REC(item, 0)->flags |= UI_FLAG_VISIBLE;
        lbl_8037169C.overlayActive = TRUE;
        currentDrawingItem->func = fn_8002059C;
    }
}

void fn_800206FC(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8 prev = lbl_8037169C.state;
    s32 i;

    lbl_8037169C.covered = FALSE;
    if (prev == SCENE_TRANSITION_NONE) {
        if (lbl_8037169C.request == SCENE_TRANSITION_FADE_OUT) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_FADE_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_FADE_OUT;
                ITEM_FRAME(item) = 0;
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_RANDOM_OUT) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_RANDOM_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_RANDOM_OUT;
                ITEM_FRAME(item) = 0;
                REC(item, 1)->elementIndex = lbl_803CB7C8[rand() % 2];
                REC(item, 1)->frame = 0;
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_OVERLAY_PLAY) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_OVERLAY_SKIPPED;
            } else {
                lbl_8037169C.state = SCENE_TRANSITION_OVERLAY_PLAY;
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                ITEM_FRAME(item) = 0;
                insertSceneTask(fn_80020624, 2);
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_OVERLAY_SHOW) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_OVERLAY_SKIPPED;
            } else {
                lbl_8037169C.state = SCENE_TRANSITION_OVERLAY_SHOW;
                insertSceneTask(fn_80020624, 2);
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_PORTRAIT_IN) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_PORTRAIT_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_PORTRAIT_IN;
                ITEM_FRAME(item) = 0;
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_PORTRAIT_OUT) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_PORTRAIT_HOLD;
            } else {
                lbl_8037169C.state = SCENE_TRANSITION_PORTRAIT_OUT;
                REC(item, 2)->frame = 0;
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_LOADING_IN) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_LOADING_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_LOADING_IN;
                ITEM_FRAME(item) = 0;
            }
        } else if (lbl_8037169C.request == SCENE_TRANSITION_LOADING_OUT) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_LOADING_HOLD;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_LOADING_OUT;
            }
            ITEM_TEXT(item) = text_initializeNewChannel((UnkText988Arg*)item, 4, 0, TEXT_BANK_MENUS, TEXT_MENUS_LOADING_CAPTION_BASE, 0);
            REC(item, 4)->flags |= UI_FLAG_VISIBLE;
            REC(item, 4)->rgba &= ~0xFF;
            screenTextArray.blocks[ITEM_TEXT(item)].justify = 1;
            screenTextArray.blocks[ITEM_TEXT(item)].verticalAlign = 1;
        }
    }

    switch (lbl_8037169C.state) {
    case SCENE_TRANSITION_FADE_OUT:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.state = SCENE_TRANSITION_FADE_HOLD;
            lbl_8037169C.fade = 0xFF;
        } else {
            lbl_8037169C.fade = ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_FADE_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.request == SCENE_TRANSITION_FADE_IN) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_NONE;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_FADE_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        lbl_8037169C.covered = TRUE;
        break;
    case SCENE_TRANSITION_FADE_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.state = SCENE_TRANSITION_NONE;
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_RANDOM_OUT:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.state = SCENE_TRANSITION_RANDOM_HOLD;
        } else {
            lbl_8037169C.fade = ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_RANDOM_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.request == SCENE_TRANSITION_RANDOM_IN) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_NONE;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_RANDOM_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        lbl_8037169C.covered = TRUE;
        break;
    case SCENE_TRANSITION_RANDOM_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.state = SCENE_TRANSITION_NONE;
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_PORTRAIT_OUT:
        REC(item, 2)->playMode = UI_PLAY_FORWARD;
        lbl_8037169C.state = SCENE_TRANSITION_PORTRAIT_HOLD;
        break;
    case SCENE_TRANSITION_PORTRAIT_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.request == SCENE_TRANSITION_PORTRAIT_IN) {
            lbl_8037169C.state = SCENE_TRANSITION_PORTRAIT_IN;
            lbl_8037169C.duration = 6;
            ITEM_FRAME(item) = 0;
        }
        if ((REC(item, 2)->frame >> 16) >= 10) {
            lbl_8037169C.covered = TRUE;
        }
        break;
    case SCENE_TRANSITION_PORTRAIT_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.state = SCENE_TRANSITION_NONE;
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_LOADING_OUT:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.state = SCENE_TRANSITION_LOADING_HOLD;
        } else {
            lbl_8037169C.fade = ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    case SCENE_TRANSITION_LOADING_HOLD:
        lbl_8037169C.fade = 0xFF;
        if (lbl_8037169C.request == SCENE_TRANSITION_LOADING_IN) {
            if (lbl_8037169C.requestDuration == 0) {
                lbl_8037169C.state = SCENE_TRANSITION_NONE;
            } else {
                lbl_8037169C.duration = lbl_8037169C.requestDuration;
                lbl_8037169C.state = SCENE_TRANSITION_LOADING_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        lbl_8037169C.covered = TRUE;
        break;
    case SCENE_TRANSITION_LOADING_IN:
        ITEM_FRAME(item)++;
        if (lbl_8037169C.duration <= ITEM_FRAME(item)) {
            lbl_8037169C.done = TRUE;
            lbl_8037169C.state = SCENE_TRANSITION_NONE;
            lbl_8037169C.textureStage = 0;
            text_freeBlock(ITEM_TEXT(item));
            fn_8000F8F4(item);
        } else {
            lbl_8037169C.fade = 0xFF - ITEM_FRAME(item) * 0xFF / lbl_8037169C.duration;
        }
        break;
    }

    if (lbl_8037169C.state >= SCENE_TRANSITION_FADE_IN && lbl_8037169C.state <= SCENE_TRANSITION_FADE_OUT) {
        lbl_8037169C.done = FALSE;
        REC(item, 0)->flags |= UI_FLAG_VISIBLE;
        REC(item, 0)->rgba = (REC(item, 0)->rgba & ~0xFF) | lbl_8037169C.fade;
    } else {
        REC(item, 0)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (lbl_8037169C.state >= SCENE_TRANSITION_RANDOM_OUT && lbl_8037169C.state <= SCENE_TRANSITION_RANDOM_IN) {
        lbl_8037169C.done = FALSE;
        REC(item, 1)->flags |= UI_FLAG_VISIBLE;
        REC(item, 1)->rgba = (REC(item, 1)->rgba & ~0xFF) | lbl_8037169C.fade;
    } else {
        REC(item, 1)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (lbl_8037169C.state >= SCENE_TRANSITION_PORTRAIT_IN && lbl_8037169C.state <= SCENE_TRANSITION_PORTRAIT_OUT) {
        lbl_8037169C.done = FALSE;
        REC(item, 2)->flags |= UI_FLAG_VISIBLE;
        for (i = 2; i <= 13; i++) {
            setIndicatorSlotState(item, 2, i, 0x13, lbl_800EF4B0[*(u8*)&lbl_8037169C.transitionPortraitCharID]);
        }
    } else {
        REC(item, 2)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (lbl_8037169C.state >= SCENE_TRANSITION_LOADING_IN && lbl_8037169C.state <= SCENE_TRANSITION_LOADING_OUT) {
        lbl_8037169C.done = FALSE;
        REC(item, 3)->flags |= UI_FLAG_VISIBLE;
        REC(item, 3)->rgba = (REC(item, 3)->rgba & ~0xFF) | lbl_8037169C.fade;
        fn_8001FE00(item);
    } else {
        REC(item, 3)->flags &= ~UI_FLAG_VISIBLE;
        REC(item, 4)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (lbl_8037169C.request == SCENE_TRANSITION_FADE_IN) {
        if (lbl_8037169C.state == SCENE_TRANSITION_FADE_OUT || prev == SCENE_TRANSITION_FADE_OUT) {
            return;
        }
    } else if (lbl_8037169C.request == SCENE_TRANSITION_FADE_OUT) {
        if (lbl_8037169C.state == SCENE_TRANSITION_FADE_IN || prev == SCENE_TRANSITION_FADE_IN) {
            return;
        }
    }
    lbl_8037169C.request = SCENE_TRANSITION_NONE;
}

void initSceneTransition(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    addGraphicsElementToScene(item, lbl_800EF3B0);
    REC(item, 0)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 1)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 2)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 3)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 4)->flags &= ~UI_FLAG_VISIBLE;
    lbl_8037169C.fade = 0;
    lbl_8037169C.state = SCENE_TRANSITION_NONE;
    lbl_8037169C.request = SCENE_TRANSITION_NONE;
    lbl_8037169C.covered = FALSE;
    lbl_8037169C.done = FALSE;
    lbl_8037169C.overlayActive = FALSE;
    lbl_8037169C._17 = 0;
    lbl_8037169C.texture = NULL;
    lbl_8037169C.textureStage = 0;
    lbl_8037169C.textureAlpha = 0;
    lbl_8037169C.textureFileLast = 0xFF;
    ITEM_TEXT(item) = 0;
    ITEM_U16(item, 0x1E) = 0;
    ITEM_FRAME(item) = 0;
    ITEM_U16(item, 0x1A) = 0;
    currentDrawingItem->func = fn_800206FC;
}

// Restores full master volume. The callback argument is unused.
s32 restoreMasterVolume(void (*callback)(void)) {
    sndMasterVolume(0x7F, 1, TRUE, TRUE);
    return 0;
}

// Mutes the master volume. The callback argument is unused.
s32 muteMasterVolume(void (*callback)(void)) {
    sndMasterVolume(0, 1, TRUE, TRUE);
    return 0;
}
