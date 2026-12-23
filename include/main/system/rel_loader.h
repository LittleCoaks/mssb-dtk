#ifndef __SYSTEM_REL_LOADER_H_
#define __SYSTEM_REL_LOADER_H_

#include "mssbTypes.h"
#include "Dolphin/OS/OSModule.h"

// Which REL is loaded. Set in rel_loader.c: none while the boot REL loads, menu, then game.
typedef enum _ACTIVE_REL {
    ACTIVE_REL_NONE, // set at REL_LOADER_START, before a REL is loaded
    ACTIVE_REL_MENU,
    ACTIVE_REL_GAME, // InGame/Minigame/Practice/etc
} ACTIVE_REL;

// Path records handed to ConvertPathToEntryNum, which reads the leading path.
typedef struct {
    /* 0x0 */ char* path;
    /* 0x4 */ u32 unk4[3];
} FileEntry;

extern FileEntry aaaaDatFileDescriptor;
extern FileEntry zzzzDatFileDescriptor;
extern const char aaaaDatPath[];
extern const char zzzzDatPath[];

/* RelLoaderNode.loaderState */
typedef enum _REL_LOADER {
    REL_LOADER_START = 0,          // heap, sound, then the font pages
    REL_LOADER_BUTTON_ICONS = 1,
    REL_LOADER_TEXT_BANK = 2,
    REL_LOADER_INIT_TEXT = 3,
    REL_LOADER_WAIT_TEXT = 4,
    REL_LOADER_PORTRAITS = 5,      // then the scene transition
    REL_LOADER_GLYPHS = 6,         // then the common sound group
    REL_LOADER_RESIDENT_DONE = 7,  // picks how the menu starts
    REL_LOADER_LOAD_MENU = 8,
    REL_LOADER_LINK_MENU = 9,
    REL_LOADER_RUN_MENU = 10,
    REL_LOADER_LOAD_GAME = 11,
    REL_LOADER_LINK_GAME = 12,
    REL_LOADER_GAME_ENDING = 13,   // passes straight to RUN_GAME
    REL_LOADER_RUN_GAME = 14,
} REL_LOADER;

// The loader's view of relLoaderNode, the DrawingSceneStruct it runs on.
typedef struct RelLoaderNode {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 childResult;    // DrawingSceneStruct.state: 0 until the child task or the REL is done
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ OSModuleHeader* module;
    /* 0x18 */ u16 loaderState;    // REL_LOADER
    /* 0x1A */ u8 _1A[0x1C - 0x1A];
    /* 0x1C */ u32 moduleSize;
} RelLoaderNode;

void handleLoadingProcess(void);

#endif // !__SYSTEM_REL_LOADER_H_
