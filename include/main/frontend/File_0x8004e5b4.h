#ifndef __FRONTEND_FILE_0X8004E5B4_H_
#define __FRONTEND_FILE_0X8004E5B4_H_

#include "mssbTypes.h"
#include "game/challenge/star_mission_data.h"

#define CHAR_SELECT_GRID_SLOTS 0x24
#define CHAR_SELECT_GRID_COLUMNS 12 // slots per row; the grid has CHAR_SELECT_GRID_SLOTS / this rows
#define CHAR_SELECT_GRID_ROWS 3
#define CAPTAINS_PER_PAGE 6 // slots per captain grid page; Challenge page 0 shows five
#define CAPTAIN_GRID_ROWS 2 // rows of the regular captain grid (pages exist only in the Challenge grid)
#define CSS_VARIANT_GROUPS 9 // characters that have colour variants (variantCharIDs rows)
#define CSS_VARIANTS_PER_GROUP 5 // variantCharIDs columns, padded with CHAR_ID_NONE

/* charSelectStruct (0x803C6028) as the team add/remove helpers see it. The
 * menus REL still addresses the rest of the object as a raw byte array. */
typedef enum _GRID_KIND {
    GRID_CHARACTERS = 0,
    GRID_CAPTAINS = 1,
    GRID_CHALLENGE_CAPTAINS = 2,
} GRID_KIND;

typedef enum _GRID_FLAG {
    GRID_FLAG_HIDE_LOCKED = 0,
    GRID_FLAG_READY = 1,       // the open animation has finished
} GRID_FLAG;

typedef enum _GRID_CLOSE {
    GRID_CLOSE_NONE = 0,
    GRID_CLOSE_ANIMATE = 1,
    GRID_CLOSE_DONE = 2,
    GRID_CLOSE_NOW = 3,    // remove the scene without an animation
    GRID_CLOSE_CROSS = 4,  // close while the other grid opens
} GRID_CLOSE;

typedef struct CharSelectState {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s16 cursorPos[4];                    // per-port grid slot, -1 = none
    /* 0x20 */ E(s16, CHAR_ID) selectedCharID[4];
    /* 0x28 */ s8 slotTeam[CHAR_SELECT_GRID_SLOTS]; // owning team per grid slot, -1 = free
    /* 0x4C */ s8 slotUnavailable[CHAR_SELECT_GRID_SLOTS];
    /* 0x70 */ u8 _70[4];
    /* 0x74 */ u8 markerVariant[4];
    /* 0x78 */ u8 cursorTimer[4];
    /* 0x7C */ u8 gridClose[3];                    // GRID_CLOSE, one per GRID_KIND
    /* 0x7F */ s8 randomTimer[4];
    /* 0x83 */ u8 variantIndex[CSS_VARIANT_GROUPS];
    /* 0x8C */ u8 captainPage;
    /* 0x8D */ u8 activePort;
    /* 0x8E */ u8 captainGridActive;               // 1 shown, 2 done
    /* 0x8F */ u8 charGridFromCaptains;            // the character grid opens as the captain grid leaves
    /* 0x90 */ u8 captainGridFromCharacters;       // the captain grid opens as the character grid leaves
    /* 0x91 */ u8 gridFlags[3];                    // indexed by GRID_FLAG
} CharSelectState; // size 0x94

extern CharSelectState charSelectStruct;

void captainGrid_setSlotTeam(int team, int charID, BOOL add);

#endif // !__FRONTEND_FILE_0X8004E5B4_H_
