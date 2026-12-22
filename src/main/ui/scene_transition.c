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
// File_0x800204cc.c plus loadSceneTransitionTexture, loadStadiumUIFile, transitionOverlayTask, startTransitionOverlayTask,
// updateSceneTransition and initSceneTransition, which have no C yet.

SceneChangeState sceneTransition;
extern int rand(void);
extern void drawLoadingTipTexture(DrawingSceneStruct* item);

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

UIRecordDescriptor transitionRecordDescs[6] = {
    { 0, 0x14, { 0 }, 0x00000000, 0, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0x15, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0x10, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 0, 0xD, { 0 }, 0xFFFFFFFF, 1, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { 1, 0xE, { 0 }, 0xFFFFFFFF, 0, 1, UI_NO_PARENT, 0, { 0 }, 1, 0 },
    { UI_DESC_END },
};

UIRecordDescriptor transitionOverlayRecordDescs[2] = {
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 1, UI_NO_PARENT, 13, { 0 }, 1, 0 },
    { UI_DESC_END },
};

u32 portraitFrameByCaptain[6] = {0, 1, 2, 3, 4, 5};

u16 randomTransitionElements[2] = {0x15, 0x09};
__declspec(section ".sdata") u8 stadiumUIFileIndex[12] = {0, 1, 2, 3, 4, 5, 6};

#define ITEM_U16(item, off) (*(u16*)((u8*)(item) + (off)))
#define ITEM_FRAME(item) ITEM_U16(item, 0x18)
#define ITEM_TEXT(item) ITEM_U16(item, 0x1C)
#define REC(item, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(item))->firstHandle + (n)].object)

void startTransitionOverlayTask(void);

void startTransitionOverlayTask(void);

BOOL loadSceneTransitionTexture(s32 file) {
    MatchFileDescriptor* desc;

    if (sceneTransition.textureStage == 0) {
        desc = &CommonUIFiles_main[file + 0x2D];
        sceneTransition.texture = allocateAlignedMemoryBlock(0x20, desc->_4 & 0x0FFFFFFF);
        ARAMTransfer(desc, (s32)sceneTransition.texture, 1, 0);
        sceneTransition.textureFile = file;
        sceneTransition.textureAlpha = 0;
        sceneTransition.textureStage++;
    } else if (sceneTransition.textureStage == 1) {
        if (g_DiskLoader.loadStatus.bytes[1] != 1) {
            return FALSE;
        }
        convertTextureHeader(sceneTransition.texture);
        sceneTransition.textureEnd = (u8*)sceneTransition.texture + *(u16*)((u8*)sceneTransition.texture + 0x20) * 0x20 + 4;
        sceneTransition.textureStage = 2;
        return TRUE;
    }
    return FALSE;
}

BOOL loadStadiumUIFile(void) {
    return loadUIContainer(&CommonUIFiles_main[stadiumUIFileIndex[g_d_GameSettings.StadiumID] + 0x26], 0xD) != 0;
}

void changeSceneWithPortrait(E(u8, SCENE_TRANSITION) request, s8 charID) {
    if (charID >= 0) {
        sceneTransition.transitionPortraitCharID = charID;
    }
    if (request == SCENE_TRANSITION_OVERLAY_PLAY) {
        sceneTransition.state = SCENE_TRANSITION_OVERLAY_PLAY;
        sceneTransition.requestDuration = 1;
        insertSceneTask(startTransitionOverlayTask, 2);
        return;
    }
    if (request == SCENE_TRANSITION_FADE_IN || request == SCENE_TRANSITION_RANDOM_IN || request == SCENE_TRANSITION_LOADING_IN) {
        u8 current = sceneTransition.state;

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
    sceneTransition.request = request;
    sceneTransition.requestDuration = 1;
}

void startTransitionOverlayTask(void);

void changeScene(E(u8, SCENE_TRANSITION) request, u16 duration) {
    if (request == SCENE_TRANSITION_OVERLAY_PLAY) {
        sceneTransition.requestDuration = duration;
        sceneTransition.state = SCENE_TRANSITION_OVERLAY_PLAY;
        insertSceneTask(startTransitionOverlayTask, 2);
        return;
    }
    if (request == SCENE_TRANSITION_FADE_IN || request == SCENE_TRANSITION_RANDOM_IN || request == SCENE_TRANSITION_LOADING_IN) {
        u8 current = sceneTransition.state;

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
    sceneTransition.request = request;
    sceneTransition.requestDuration = duration;
}

void transitionOverlayTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (sceneTransition.state == SCENE_TRANSITION_OVERLAY_PLAY && REC(item, 0)->animResult == UI_ANIM_ENDED) {
        sceneTransition.done = TRUE;
        sceneTransition.state = SCENE_TRANSITION_NONE;
    } else {
        sceneTransition.done = FALSE;
        return;
    }
    sceneTransition.overlayActive = FALSE;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void startTransitionOverlayTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (sceneTransition.overlayActive != 0) {
        removeCurrentDrawingItem();
    } else {
        addGraphicsElementToScene(item, transitionOverlayRecordDescs);
        if (sceneTransition.state == SCENE_TRANSITION_OVERLAY_PLAY) {
            REC(item, 0)->playMode = UI_PLAY_FORWARD;
            REC(item, 0)->frame = 0;
        }
        REC(item, 0)->flags |= UI_FLAG_VISIBLE;
        sceneTransition.overlayActive = TRUE;
        currentDrawingItem->func = transitionOverlayTask;
    }
}

void updateSceneTransition(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8 prev = sceneTransition.state;
    s32 i;

    sceneTransition.covered = FALSE;
    if (prev == SCENE_TRANSITION_NONE) {
        if (sceneTransition.request == SCENE_TRANSITION_FADE_OUT) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_FADE_HOLD;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_FADE_OUT;
                ITEM_FRAME(item) = 0;
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_RANDOM_OUT) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_RANDOM_HOLD;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_RANDOM_OUT;
                ITEM_FRAME(item) = 0;
                REC(item, 1)->elementIndex = randomTransitionElements[rand() % 2];
                REC(item, 1)->frame = 0;
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_OVERLAY_PLAY) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_OVERLAY_SKIPPED;
            } else {
                sceneTransition.state = SCENE_TRANSITION_OVERLAY_PLAY;
                sceneTransition.duration = sceneTransition.requestDuration;
                ITEM_FRAME(item) = 0;
                insertSceneTask(startTransitionOverlayTask, 2);
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_OVERLAY_SHOW) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_OVERLAY_SKIPPED;
            } else {
                sceneTransition.state = SCENE_TRANSITION_OVERLAY_SHOW;
                insertSceneTask(startTransitionOverlayTask, 2);
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_PORTRAIT_IN) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_PORTRAIT_HOLD;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_PORTRAIT_IN;
                ITEM_FRAME(item) = 0;
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_PORTRAIT_OUT) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_PORTRAIT_HOLD;
            } else {
                sceneTransition.state = SCENE_TRANSITION_PORTRAIT_OUT;
                REC(item, 2)->frame = 0;
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_LOADING_IN) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_LOADING_HOLD;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_LOADING_IN;
                ITEM_FRAME(item) = 0;
            }
        } else if (sceneTransition.request == SCENE_TRANSITION_LOADING_OUT) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_LOADING_HOLD;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_LOADING_OUT;
            }
            ITEM_TEXT(item) = text_initializeNewChannel((UnkText988Arg*)item, 4, 0, TEXT_BANK_MENUS, TEXT_MENUS_LOADING_CAPTION_BASE, 0);
            REC(item, 4)->flags |= UI_FLAG_VISIBLE;
            REC(item, 4)->rgba &= ~0xFF;
            screenTextArray.blocks[ITEM_TEXT(item)].justify = 1;
            screenTextArray.blocks[ITEM_TEXT(item)].verticalAlign = 1;
        }
    }

    switch (sceneTransition.state) {
    case SCENE_TRANSITION_FADE_OUT:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.state = SCENE_TRANSITION_FADE_HOLD;
            sceneTransition.fade = 0xFF;
        } else {
            sceneTransition.fade = ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    case SCENE_TRANSITION_FADE_HOLD:
        sceneTransition.fade = 0xFF;
        if (sceneTransition.request == SCENE_TRANSITION_FADE_IN) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_NONE;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_FADE_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        sceneTransition.covered = TRUE;
        break;
    case SCENE_TRANSITION_FADE_IN:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.done = TRUE;
            sceneTransition.state = SCENE_TRANSITION_NONE;
        } else {
            sceneTransition.fade = 0xFF - ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    case SCENE_TRANSITION_RANDOM_OUT:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.state = SCENE_TRANSITION_RANDOM_HOLD;
        } else {
            sceneTransition.fade = ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    case SCENE_TRANSITION_RANDOM_HOLD:
        sceneTransition.fade = 0xFF;
        if (sceneTransition.request == SCENE_TRANSITION_RANDOM_IN) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_NONE;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_RANDOM_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        sceneTransition.covered = TRUE;
        break;
    case SCENE_TRANSITION_RANDOM_IN:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.done = TRUE;
            sceneTransition.state = SCENE_TRANSITION_NONE;
        } else {
            sceneTransition.fade = 0xFF - ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    case SCENE_TRANSITION_PORTRAIT_OUT:
        REC(item, 2)->playMode = UI_PLAY_FORWARD;
        sceneTransition.state = SCENE_TRANSITION_PORTRAIT_HOLD;
        break;
    case SCENE_TRANSITION_PORTRAIT_HOLD:
        sceneTransition.fade = 0xFF;
        if (sceneTransition.request == SCENE_TRANSITION_PORTRAIT_IN) {
            sceneTransition.state = SCENE_TRANSITION_PORTRAIT_IN;
            sceneTransition.duration = 6;
            ITEM_FRAME(item) = 0;
        }
        if ((REC(item, 2)->frame >> 16) >= 10) {
            sceneTransition.covered = TRUE;
        }
        break;
    case SCENE_TRANSITION_PORTRAIT_IN:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.done = TRUE;
            sceneTransition.state = SCENE_TRANSITION_NONE;
        } else {
            sceneTransition.fade = 0xFF - ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    case SCENE_TRANSITION_LOADING_OUT:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.state = SCENE_TRANSITION_LOADING_HOLD;
        } else {
            sceneTransition.fade = ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    case SCENE_TRANSITION_LOADING_HOLD:
        sceneTransition.fade = 0xFF;
        if (sceneTransition.request == SCENE_TRANSITION_LOADING_IN) {
            if (sceneTransition.requestDuration == 0) {
                sceneTransition.state = SCENE_TRANSITION_NONE;
            } else {
                sceneTransition.duration = sceneTransition.requestDuration;
                sceneTransition.state = SCENE_TRANSITION_LOADING_IN;
                ITEM_FRAME(item) = 0;
            }
        }
        sceneTransition.covered = TRUE;
        break;
    case SCENE_TRANSITION_LOADING_IN:
        ITEM_FRAME(item)++;
        if (sceneTransition.duration <= ITEM_FRAME(item)) {
            sceneTransition.done = TRUE;
            sceneTransition.state = SCENE_TRANSITION_NONE;
            sceneTransition.textureStage = 0;
            text_freeBlock(ITEM_TEXT(item));
            detachSceneText(item);
        } else {
            sceneTransition.fade = 0xFF - ITEM_FRAME(item) * 0xFF / sceneTransition.duration;
        }
        break;
    }

    if (sceneTransition.state >= SCENE_TRANSITION_FADE_IN && sceneTransition.state <= SCENE_TRANSITION_FADE_OUT) {
        sceneTransition.done = FALSE;
        REC(item, 0)->flags |= UI_FLAG_VISIBLE;
        REC(item, 0)->rgba = (REC(item, 0)->rgba & ~0xFF) | sceneTransition.fade;
    } else {
        REC(item, 0)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (sceneTransition.state >= SCENE_TRANSITION_RANDOM_OUT && sceneTransition.state <= SCENE_TRANSITION_RANDOM_IN) {
        sceneTransition.done = FALSE;
        REC(item, 1)->flags |= UI_FLAG_VISIBLE;
        REC(item, 1)->rgba = (REC(item, 1)->rgba & ~0xFF) | sceneTransition.fade;
    } else {
        REC(item, 1)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (sceneTransition.state >= SCENE_TRANSITION_PORTRAIT_IN && sceneTransition.state <= SCENE_TRANSITION_PORTRAIT_OUT) {
        sceneTransition.done = FALSE;
        REC(item, 2)->flags |= UI_FLAG_VISIBLE;
        for (i = 2; i <= 13; i++) {
            setUIPartTextureFromElement(item, 2, i, 0x13, portraitFrameByCaptain[*(u8*)&sceneTransition.transitionPortraitCharID]);
        }
    } else {
        REC(item, 2)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (sceneTransition.state >= SCENE_TRANSITION_LOADING_IN && sceneTransition.state <= SCENE_TRANSITION_LOADING_OUT) {
        sceneTransition.done = FALSE;
        REC(item, 3)->flags |= UI_FLAG_VISIBLE;
        REC(item, 3)->rgba = (REC(item, 3)->rgba & ~0xFF) | sceneTransition.fade;
        drawLoadingTipTexture(item);
    } else {
        REC(item, 3)->flags &= ~UI_FLAG_VISIBLE;
        REC(item, 4)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (sceneTransition.request == SCENE_TRANSITION_FADE_IN) {
        if (sceneTransition.state == SCENE_TRANSITION_FADE_OUT || prev == SCENE_TRANSITION_FADE_OUT) {
            return;
        }
    } else if (sceneTransition.request == SCENE_TRANSITION_FADE_OUT) {
        if (sceneTransition.state == SCENE_TRANSITION_FADE_IN || prev == SCENE_TRANSITION_FADE_IN) {
            return;
        }
    }
    sceneTransition.request = SCENE_TRANSITION_NONE;
}

void initSceneTransition(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    addGraphicsElementToScene(item, transitionRecordDescs);
    REC(item, 0)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 1)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 2)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 3)->flags &= ~UI_FLAG_VISIBLE;
    REC(item, 4)->flags &= ~UI_FLAG_VISIBLE;
    sceneTransition.fade = 0;
    sceneTransition.state = SCENE_TRANSITION_NONE;
    sceneTransition.request = SCENE_TRANSITION_NONE;
    sceneTransition.covered = FALSE;
    sceneTransition.done = FALSE;
    sceneTransition.overlayActive = FALSE;
    sceneTransition._17 = 0;
    sceneTransition.texture = NULL;
    sceneTransition.textureStage = 0;
    sceneTransition.textureAlpha = 0;
    sceneTransition.textureFileLast = 0xFF;
    ITEM_TEXT(item) = 0;
    ITEM_U16(item, 0x1E) = 0;
    ITEM_FRAME(item) = 0;
    ITEM_U16(item, 0x1A) = 0;
    currentDrawingItem->func = updateSceneTransition;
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
