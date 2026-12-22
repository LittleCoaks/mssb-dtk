#ifndef __MENUS_OPTIONS_OPTIONS_SCREEN_H_
#define __MENUS_OPTIONS_OPTIONS_SCREEN_H_

#include "mssbTypes.h"
#include "main/model/File_0x800bdd74.h"

// The process codes the options screen gives updateCharacterSelectProcessCode; options_updateUITask
// plays the animation for each.
enum {
    OPTIONS_PROCESS_OPEN = 0x59,
    OPTIONS_PROCESS_CLOSE = 0x5A,
    OPTIONS_PROCESS_MOVE = 0x5B, // the cursor moved, or while editing the value changed
    OPTIONS_PROCESS_TOGGLE_EDIT = 0x5C,
};

enum {
    OPTIONS_ITEM_MUSIC = 0,
    OPTIONS_ITEM_SOUND_MODE = 1,
    OPTIONS_ITEM_RUMBLE = 2,
    OPTIONS_ITEM_COUNT = 3,
};

// OptionsState.soundMode. The values match audioFileDescriptors.soundMode.
enum {
    OPTIONS_SOUND_MODE_MONO = 0,
    OPTIONS_SOUND_MODE_STEREO = 1,
    OPTIONS_SOUND_MODE_SURROUND = 2,
    OPTIONS_SOUND_MODE_COUNT = 3,
};

// gameSetUpStep.stepFlags row of the options screen.
#define OPTIONS_STEP_ROW 13

/* Working copy of the options being edited (sound mode, music, rumble). */
typedef struct {
    /* 0x00 */ u16 screen;
    /* 0x02 */ s16 cursor; // OPTIONS_ITEM_*
    /* 0x04 */ s16 prevCursor;
    /* 0x06 */ s8 music;
    /* 0x07 */ s8 soundMode; // OPTIONS_SOUND_MODE_*
    /* 0x08 */ s8 rumble;
    /* 0x09 */ s8 prevSoundMode;
    /* 0x0A */ s8 _0A; // written by left and right on the music row, never read
    /* 0x0B */ E(u8, BOOL) editing;
    /* 0x0C */ u8 _0C;
    /* 0x0D */ E(u8, BOOL) musicWasOn;
    /* 0x0E */ E(u8, BOOL) closeMenu;    // the closing animation is over
    /* 0x0F */ E(u8, BOOL) closeOverlay;
} OptionsState; // size: 0x10

extern OptionsState optionsWork;

void options_setActorLight(ActorObjectEntry *entry);
void options_saveSettings(void);
void options_revertSettings(void);
BOOL options_haveSettingsChanged(void);
void fn_2_195D8(void);
void options_applySetting(void);
void options_loadCurrentSettings(void);
void options_handleInput(u8 port);
void optionsScreen(void);

#endif // !__MENUS_OPTIONS_OPTIONS_SCREEN_H_
