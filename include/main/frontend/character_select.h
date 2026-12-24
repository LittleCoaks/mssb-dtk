#ifndef __MAIN_FRONTEND_CHARACTER_SELECT_H_
#define __MAIN_FRONTEND_CHARACTER_SELECT_H_

#include "mssbTypes.h"
#include "game/challenge/star_mission_data.h"
#include "main/frontend/css_variants.h"

/* Captain-select grid position -> character id (0x800FE5D4). */
extern u8 mapCaptainCursorPositionToCharID[]; // [NUM_CAPTAINS]

/* What messageBox_handleInput returns. The first choice (cursor 0) is "yes" or "OK". */
typedef enum _MESSAGE_BOX_INPUT {
    MESSAGE_BOX_INPUT_NONE,
    MESSAGE_BOX_INPUT_PICK_FIRST,  // just picked: the caller calls messageBox_close
    MESSAGE_BOX_INPUT_PICK_SECOND, // or B with the cursor on it
    MESSAGE_BOX_INPUT_CLOSED_FIRST, // the box has closed with this choice
    MESSAGE_BOX_INPUT_CLOSED_SECOND,
} MESSAGE_BOX_INPUT;

int messageBox_handleInput(u16 input);

// messageBox.state
typedef enum _MESSAGE_BOX_STATE {
    MESSAGE_BOX_STATE_SETUP = 0,        // messageBox_open: the text is not created yet
    MESSAGE_BOX_STATE_OPENING = 1,      // text is created; waits for the box to come in
    MESSAGE_BOX_STATE_WAIT_INPUT = 2,   // the box accepts input
    MESSAGE_BOX_STATE_CLOSING = 3,      // messageBox_close: the box goes out
    MESSAGE_BOX_STATE_CLOSED = 4,       // messageBox_forceClosed, or the box finished closing
} MESSAGE_BOX_STATE;

// messageBox (0xB4 bytes of .bss); only the fields these setters touch.
typedef struct MessageBoxState {
    /* 0x00 */ u8 isOpen;        // messageBox_open does nothing while nonzero
    /* 0x01 */ u8 layout;
    /* 0x02 */ u8 cursor;
    /* 0x03 */ E(u8, MESSAGE_BOX_STATE) state;        // 0 on setup, 3 via messageBox_close (unless already 4), 4 via messageBox_forceClosed
    /* 0x04 */ u8 hasBackground;
    /* 0x05 */ u8 _05;
    /* 0x06 */ s16 values[4];
    /* 0x0E */ s16 substrings[4];
    /* 0x16 */ u16 textChannel;
    /* 0x18 */ u16 textIndex;
    /* 0x1A */ s8 textBank;
    /* 0x1B */ u8 hasValues;
    /* 0x1C */ u8 hasSubstrings;
    /* 0x1D */ u8 waitingStyle;
    /* 0x1E */ u8 altChoiceElement;
    /* 0x1F */ u8 _1F;
} MessageBoxState; // size 0x20; the linker's common inflation gives it 0xB4

void messageBox_forceClosed(void);
void messageBox_close(void);
void messageBox_open(int layout, int hasBackground, int cursor, int textBank, int textIndex);
void messageBox_init(void);
void messageBox_setText(s32 bankIndex, s32 stringIndex);
void messageBox_setAutoConfirm(s32 frames);
void messageBox_resetAutoConfirm(void);

int challengeCaptainSelect_returnsCharID(u16 currentHeldInput, u16 newInput, u16 processedInput);

BOOL challengeCaptainGrid_close(BOOL arg0);
void challengeCaptainGrid_initValues(int port, BOOL allowRandom, int page);
void challengeCaptainGrid_init(void);
void challengeCaptainGrid_setCursor(s32 isCharID, s32 value);
void challengeCaptainGrid_setSlotTeam(int team, int charID, BOOL add);

// With isCharID clear each portN is a grid slot; set, each is a character
// whose grid slot is looked up. A negative value leaves that port alone.
void captainGrid_setCursors(BOOL isCharID, int port0, int port1, int port2, int port3);

#define CHAR_SELECT_GRID_SLOTS 0x24
#define CHAR_SELECT_GRID_COLUMNS 12 // slots per row; the grid has CHAR_SELECT_GRID_SLOTS / this rows
#define CHAR_SELECT_GRID_ROWS 3
#define CAPTAINS_PER_PAGE 6 // slots per captain grid page; Challenge page 0 shows five
#define CAPTAIN_GRID_ROWS 2 // rows of the regular captain grid (pages exist only in the Challenge grid)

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

typedef union CharSelectState {
    struct {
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
    };
    s8 raw[0x94]; // captain_select.c reads randomTimer through this: randomTimer[capIdx] swaps two registers there
} CharSelectState; // size 0x94

extern CharSelectState charSelectStruct;

void captainGrid_setSlotTeam(int team, int charID, BOOL add);

int captainSelect_processCursorMovement_getCharID(int captainIdx, u16 currentHeldInput, u16 newInput, u16 processedInput);

BOOL captainGrid_close(s32 arg);
void captainGrid_initValues(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void captainGrid_init(void);

void charGrid_setCursors(BOOL valuesAreCharIDs, int cursor0, int cursor1, int cursor2, int cursor3, BOOL excludeAllCursors);

extern u8 characterIconsOnCSS[0x24];

void charGrid_setSlotTeam(s32 team, s32 charID, BOOL add);

s32 charGrid_moveCursor(s32 port, u16 held, u16 pressed, u16 repeat, s32 mode);

void charGrid_initValues(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void charGrid_init(void);
s32 charGrid_close(s32 arg);
void resetCharGridTransitions(void);
int charGrid_separateCursors(int portA, int portB);
int getCursorCharacter(int team);
void markCharacterUnavailable(int charID);

extern MessageBoxState messageBox;
void messageBox_setSubstrings(s16 text0, s16 text1, s16 text2, s16 text3);

#endif // !__MAIN_FRONTEND_CHARACTER_SELECT_H_
