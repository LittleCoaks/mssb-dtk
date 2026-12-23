#include "main/sound/menu_music.h"
#include "main/sound/sound_setup.h"
#include "main/system/scene_task_list.h"
#include "main/team_management/roster_data.h"
#include "Dolphin/os.h"
#include "musyx/musyx.h"

MenuMusicState menuMusic;
u8 menuMusicStartVolume = 0x69;
u8 menuVoice2Volume = DEMO_VALUE(0x69, 0x7D);

void dictionaryMusicTask(void) {
    if (audioFileDescriptors.enableMusic) {
        if (!menuMusic.playing2) {
            menuMusic.handle2 = sndFXStartEx(SFX_DICTIONARY_MUSIC, menuVoice2Volume, SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            menuMusic.playing2 = TRUE;
            menuMusic.stopping2 = FALSE;
        }
        if (menuMusic.stopping2) {
            sndFXKeyOff(menuMusic.handle2);
            menuMusic.handle2 = 0;
            menuMusic.stopping2 = FALSE;
            menuMusic.playing2 = FALSE;
            removeCurrentDrawingItem();
        }
    } else {
        sndFXKeyOff(menuMusic.handle2);
        menuMusic.handle2 = 0;
        menuMusic.stopping2 = FALSE;
        menuMusic.playing2 = FALSE;
        OSReport("sound end \n");
        removeCurrentDrawingItem();
    }
}

void resetMenuMusic(void) {
    Static_Stats_Tables.menuMusicStopRequested = 0;
    menuMusic.handle = 0;
    menuMusic.stopping = 0;
    menuMusic.playing = 0;
}

void stopMenuMusic(void) {
    menuMusic.stopping = 1;
    Static_Stats_Tables.menuMusicStopRequested = 1;
}

void startMenuMusic(void) {
    if (audioFileDescriptors.enableMusic) {
        if (!menuMusic.playing) {
            menuMusic.handle = sndFXStartEx(SFX_MENU_MUSIC, menuMusicStartVolume, SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            menuMusic.playing = TRUE;
            menuMusic.stopping = FALSE;
            menuMusic.fade = 0;
            menuMusic.fadeStep = 0;
        }
        if (menuMusic.fade) {
            menuMusic.fadeStep++;
            if (menuMusic.fadeStep >= menuMusic.fade) {
                menuMusic.stopping = TRUE;
            } else {
#if VERSION >= VERSION_JP
                sndFXCtrl(menuMusic.handle, SND_MIDICTRL_VOLUME, menuMusicStartVolume - menuMusicStartVolume * menuMusic.fadeStep / menuMusic.fade);
#else // in the demos the volume rises from 0 before the music stops
                sndFXCtrl(menuMusic.handle, SND_MIDICTRL_VOLUME, menuMusicStartVolume * menuMusic.fadeStep / menuMusic.fade);
#endif
            }
        }
        if (menuMusic.stopping) {
            sndFXKeyOff(menuMusic.handle);
            menuMusic.stopping = FALSE;
            menuMusic.handle = 0;
            menuMusic.playing = FALSE;
            removeCurrentDrawingItem();
        }
    } else {
        sndFXKeyOff(menuMusic.handle);
        menuMusic.handle = 0;
        menuMusic.stopping = FALSE;
        menuMusic.playing = FALSE;
        OSReport("sound end \n");
        removeCurrentDrawingItem();
    }
}
