#ifndef __MENUS_SYSTEM_MENU_SOUNDS_H_
#define __MENUS_SYSTEM_MENU_SOUNDS_H_

// Menu sound effect ids. menuFxVolumes is indexed by id - MENU_SFX_CURSOR.
enum {
    MENU_SFX_CURSOR = 0x1B7,
    MENU_SFX_CONFIRM = 0x1B8,
    MENU_SFX_CANCEL = 0x1B9,
    MENU_SFX_LOCKED = 0x1BA, // a choice that is still locked
    MENU_SFX_OPEN = 0x1BF, // the Z menu or a detail view opens (also in character select)
};

#endif // !__MENUS_SYSTEM_MENU_SOUNDS_H_
