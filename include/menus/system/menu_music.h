#ifndef __MENUS_SYSTEM_MENU_MUSIC_H_
#define __MENUS_SYSTEM_MENU_MUSIC_H_

#include "mssbTypes.h"

typedef struct MenuSongEntry {
    /* 0x00 */ u16 sgid;
    /* 0x02 */ u16 sid;
    /* 0x04 */ u16 arr;
} MenuSongEntry; // size 0x6

// Menu music slots: each plays one sequence. playMenuMusic and stopMenuMusicSlot take one.
#define MENU_MUSIC_SLOT_COUNT 4

void startMenuSoundEffectFadeOut(u16 frames);
void menuSoundEffectFadeStep(void);
void stopMenuSoundEffect(void);
void setMenuSoundEffectVolume(u8 volume);
void setMenuMusicSlotVolume(u16 slot, u16 time, u8 mode);
void playMenuMusicIfChanged(u16 slot, s16 song);
void playMenuMusic(u16 slot, s16 song);
void stopAllMenuMusic(void);
void stopMenuMusicSlot(u16 slot);
void initMenuMusic(void **arg0);

#endif // !__MENUS_SYSTEM_MENU_MUSIC_H_
