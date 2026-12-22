#ifndef __FRONTEND_FILE_0X8004E5B4_H_
#define __FRONTEND_FILE_0X8004E5B4_H_

#include "mssbTypes.h"
#include "game/challenge/star_mission_data.h"

#define CHAR_SELECT_GRID_SLOTS 0x24

/* charSelectStruct (0x803C6028) as the team add/remove helpers see it. The
 * menus REL still addresses the rest of the object as a raw byte array. */
typedef struct CharSelectState {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s16 cursorPos[4];                    // per-port grid slot, -1 = none
    /* 0x20 */ E(s16, CHAR_ID) selectedCharID[4];
    /* 0x28 */ s8 slotTeam[CHAR_SELECT_GRID_SLOTS]; // owning team per grid slot, -1 = free
    /* 0x4C */ s8 slotUnavailable[CHAR_SELECT_GRID_SLOTS];
    /* 0x70 */ u8 _70[4];
    /* 0x74 */ u8 markerVariant[4];
    /* 0x78 */ u8 cursorTimer[4];
    /* 0x7C */ u8 _7C[3];
    /* 0x7F */ s8 randomTimer[4];
    /* 0x83 */ u8 variantIndex[9];
    /* 0x8C */ u8 captainPage;
    /* 0x8D */ u8 activePort;
    /* 0x8E */ u8 _8E;
    /* 0x8F */ u8 _8F;
    /* 0x90 */ u8 _90;
    /* 0x91 */ u8 _91[3];
} CharSelectState; // size 0x94

extern CharSelectState charSelectStruct;

void captainGrid_setSlotTeam(int team, int charID, BOOL add);

#endif // !__FRONTEND_FILE_0X8004E5B4_H_
