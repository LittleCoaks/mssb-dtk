#ifndef __MENUS_SYSTEM_MENU_SOUNDS_H_
#define __MENUS_SYSTEM_MENU_SOUNDS_H_

#include "mssbTypes.h"

// Menu sound effect ids. menuFxVolumes is indexed by id - MENU_SFX_CURSOR.
enum {
    MENU_SFX_CURSOR = SOUND_ID(0x1B7),
    MENU_SFX_CONFIRM = SOUND_ID(0x1B8),
    MENU_SFX_CANCEL = SOUND_ID(0x1B9),
    MENU_SFX_DENIED = SOUND_ID(0x1BA), // a press that does nothing here
    MENU_SFX_OPEN = SOUND_ID(0x1BF), // a menu, list or page opens
};

#endif // !__MENUS_SYSTEM_MENU_SOUNDS_H_
