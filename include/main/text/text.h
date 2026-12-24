#ifndef __TEXT_TEXT_H_
#define __TEXT_TEXT_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/graphics/sprt.h"

#define TEXT_BLOCK_COUNT 30

// screenTextArray.textBanks indexes. Banks 0-6 are string banks: a game file of glyph strings
// (text/ in ZZZZ.dat, see docs/text.md) that a mode loads and relocateTextBank fixes up. A text ID
// is a string index within one bank, so code always passes the bank with it.
#define TEXT_BANK_MENUS 0          // text/menus.dat, loaded at boot (rel_loader.c); strings 1-7 are engine tables
#define TEXT_BANK_TEST 1           // text/test.dat (mb_subfunc.c testTextFileDescriptor)
#define TEXT_BANK_RECORDS 2        // text/records.dat: the Records book (dictionary.c) and Records screen
// Bank 3: no code in the decomp loads it.
#define TEXT_BANK_CHALLENGE 4      // text/challenge_dialogue.dat: Challenge mode dialogue (challenge_loadDialogueTextTask)
#define TEXT_BANK_PRACTICE 5       // text/practice.dat (guided_practice.c)
#define TEXT_BANK_MATCH 6          // text/match.dat, loaded by match_loading.c
#define TEXT_BANK_MENUS_SHIFTED 7  // set by initTextRendering: TEXT_BANK_MENUS one string on
#define TEXT_BANK_FONT 8           // the fonts' texture pages, one per TEXT_STYLE_x
#define TEXT_BANK_ICON 12          // the TEXT_CODE_ICON textures

// Text IDs named from the code that draws them (docs/text.md, "Menu text"). The bank is the
// second word of the name. A _BASE ID is the first of a run the code indexes.
#define TEXT_MENUS_CHARACTER_NAME_BASE US_JP(8, 6)          // + CHAR_ID: the star menus' character name
#define TEXT_MENUS_QUIT_PROMPT US_JP(0x89, 0x87)               // message box: quit prompt (exhibition pause, minigames, practice)
#define TEXT_MENUS_QUIT_PROMPT_NOT_EXHIBITION US_JP(0x8A, 0x88) // message box: the pause quit prompt outside exhibition matches
#define TEXT_MENUS_MVP_RECORDED US_JP(0x8B, 0x89)              // message box at match end; substring 0 is the MVP
#define TEXT_MENUS_MINIGAME_LEVEL_UNLOCKED_BASE US_JP(0x8C, 0x8A) // + level (1-3): message box, a minigame level unlocked
#define TEXT_MENUS_GRAND_PRIX_UNLOCKED US_JP(0x91, 0x8F)       // message box: Grand Prix unlocked
#define TEXT_MENUS_LOADING_CAPTION_BASE US_JP(0x92, 0x90)      // + loading picture (sceneTransition.textureFile): its caption
#define TEXT_MENUS_SCOUT_FLAG_HELP EU_VALUE(0x1C4, US_JP_DEMOS(0x1C1, 0x1B2, 0x1A6, 0x1A0))          // 4 lines, one per text record, of scoutFlagHelp_open's one-time panel
#define TEXT_MENUS_STAR_MISSION_HIDDEN EU_VALUE(0x1C8, US_JP_DEMOS(0x1C5, 0x1B6, 0x1AA, 0x1A4))      // a star mission not yet shown, open at this difficulty
#define TEXT_MENUS_STAR_MISSION_NEEDS_DIFFICULTY EU_VALUE(0x1C9, US_JP_DEMOS(0x1C6, 0x1B7, 0x1AB, 0x1A5)) // a star mission whose minScoutRow is above the difficulty
#define TEXT_RECORDS_CHARACTER_PROFILE_BASE 0x217 // + character: the Records screen's character profile

// ScreenText.state
#define TEXT_STATE_FREE 0
#define TEXT_STATE_HIDDEN 1
#define TEXT_STATE_SHOWN 2

// ScreenText.style: the font to draw with
#define TEXT_STYLE_LARGE 0
#define TEXT_STYLE_SMALL 1
#define TEXT_STYLE_SMALL_2 2 // same size as TEXT_STYLE_SMALL, other texture page
#define TEXT_STYLE_LARGE_2 3 // set only by TEXT_CODE_LARGE_FONT_2

// ScreenText.justify
#define TEXT_JUSTIFY_LEFT 0
#define TEXT_JUSTIFY_CENTER 1
#define TEXT_JUSTIFY_RIGHT 2

// ScreenText.verticalAlign
#define TEXT_ALIGN_TOP 0
#define TEXT_ALIGN_MIDDLE 1
#define TEXT_ALIGN_LAST_LINE 2 // the first line is drawn where the last one would be

// ScreenText.maxLettersToDraw
#define TEXT_LETTERS_UNLIMITED (-1)
#define TEXT_LETTERS_DONE 10000 // the whole string has been typed out
// Letters showing before a press skips the reveal, and before Challenge plays its typing sound.
#define TEXT_LETTERS_SHOWN_MIN 3

// Glyph string codes. With TEXT_CONTROL_FLAG set, the low 14 bits are a TextControlCode. Otherwise the
// code is a glyph: an index into glyphRemapTable, or the font cell itself with TEXT_GLYPH_DIRECT_FLAG.
#define TEXT_CONTROL_FLAG 0x4000
#define TEXT_CONTROL_MASK 0x3FFF
#define TEXT_GLYPH_DIRECT_FLAG 0x8000
#define TEXT_GLYPH_MASK 0x7FFF

typedef enum _TextControlCode {
    TEXT_CODE_END = 0,
    TEXT_CODE_NEWLINE = 1,
    TEXT_CODE_HALF_SPACE = 2,
    TEXT_CODE_SPACE = 3,
    TEXT_CODE_COLOR = 5,            // 10 colours; the first is the block's own
    TEXT_CODE_NUMBER = 0xF,         // ScreenText.insertedValues[0..3]
    TEXT_CODE_SUBSTRING = 0x19,     // ScreenText.substringIndices[0..3], from bank 0 string 0x3E
    TEXT_CODE_SUBSTRING_2 = 0x23,   // handled as TEXT_CODE_SUBSTRING + 10, so it reads past the array
    TEXT_CODE_ICON = 0x2D,          // 9 textures
    TEXT_CODE_LARGE_FONT_2 = 0x37,
    TEXT_CODE_RESET_FONT = 0x38,
    TEXT_CODE_ALT_FONT_ON = 0x39,
    TEXT_CODE_ALT_FONT_OFF = 0x3A,
    TEXT_CODE_LETTER_DELAY = 0x42,  // 9 speeds, in steps of 10
    TEXT_CODE_SOUND = 0x4B,         // 40 sounds, played in Challenge mode
    TEXT_CODE_SOUND_LAST = 0x72
} TextControlCode;

// A menu record (UIRecord, ui/ui_records.h) that shows a channel's text: the text engine
// reads its layout element, colour and matrix.
typedef struct TextGraphicsObject {
    /* 0x00 */ struct TextGraphicsObject* parent; // NULL = top level
    /* 0x04 */ u8 _04[0x8];
    /* 0x0C */ Mtx mtx;
    /* 0x3C */ u8 _3C[0x18];
    /* 0x54 */ u32 flags; // UI_FLAG_x
    /* 0x58 */ u32 rgba;
    /* 0x5C */ u32 frame; // 16.16 fixed
    /* 0x60 */ u32 rate;
    /* 0x64 */ u16 elementIndex;
    /* 0x66 */ u8 textureSlot;
    /* 0x67 */ u8 layer;
} TextGraphicsObject;

// graphicsRelatedArray (0x80371C30): 8 bytes per handle. A scene node's
// records are entries [node->firstHandle .. +handleCount); scene is the
// owning node on the node's first entry only.
typedef struct GraphicsArrayEntry {
    /* 0x0 */ TextGraphicsObject* object;
    /* 0x4 */ u32 scene;
} GraphicsArrayEntry; // size 0x8

// A bank of glyph-string pointers (the game's text data); blocks can only
// point at strings from these banks or at a channel's own graphics text.
typedef struct TextBank {
    /* 0x0 */ u16 count;           // number of strings; relocateTextBank turns their file offsets into pointers
    /* 0x2 */ u16 _2;
    /* 0x4 */ u16* strings[1];
} TextBank;

typedef struct ScreenText {
    /* 0x00 */ MtxPtr mtx;              // matrix of the channel's record, if that has a parent
    /* 0x04 */ u16* bankText;           // glyph string taken from a TextBank
    /* 0x08 */ u32 color;               // RGBA
    /* 0x0C */ u32 shadowColor;         // 0 = no shadow
    /* 0x10 */ u16 x;
    /* 0x12 */ u16 y;
    /* 0x14 */ s16 shadowX;             // shadow's offset from the text
    /* 0x16 */ s16 shadowY;
    /* 0x18 */ s16 insertedValues[4];   // numbers drawn by TEXT_CODE_NUMBER
    /* 0x20 */ s16 substringIndices[4]; // bank 0 strings spliced in by TEXT_CODE_SUBSTRING
    /* 0x28 */ s16 maxLettersToDraw;    // TEXT_LETTERS_x
    /* 0x2A */ u8 state;                // TEXT_STATE_x
    /* 0x2B */ u8 drawGroup;
    /* 0x2C */ u8 style;                // TEXT_STYLE_x
    /* 0x2D */ s8 letterSpacing;
    /* 0x2E */ s8 lineSpacing;
    /* 0x2F */ u8 justify;              // TEXT_JUSTIFY_x
    /* 0x30 */ u8 verticalAlign;        // TEXT_ALIGN_x
    /* 0x31 */ u8 letterDelay;          // frames between letters while the text types out
    /* 0x32 */ u8 letterTimer;          // counts up to letterDelay
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 doneTyping;           // the whole string has been drawn, or a button skipped to it
    /* 0x35 */ u8 soundPlayed;          // set once the string's TEXT_CODE_SOUND has played
    /* 0x36 */ u8 useAltFont;           // BOOL, set by TEXT_CODE_ALT_FONT_ON
    /* 0x37 */ u8 _37;
} ScreenText; // size 0x38

typedef struct TextChannel {
    /* 0x0 */ TextGraphicsObject* graphics;
    /* 0x4 */ u16 blockIndex;
    /* 0x6 */ u16 frame; // which frame of the element places and colours the block
} TextChannel; // size 0x8

// The 30 ScreenText blocks and the 30-entry channel table live in one
// linker object (screenTextArray, 0x80366B18, size 0x800), so both are
// addressed through this single containing struct.
typedef struct ScreenTextPool {
    /* 0x000 */ ScreenText blocks[TEXT_BLOCK_COUNT];
    /* 0x690 */ TextChannel channels[TEXT_BLOCK_COUNT];
    /* 0x780 */ u8* fontTextureFile; // its first four words are the offsets of fontTextures
    /* 0x784 */ u8* fontTextures[4];
    /* 0x794 */ u8* iconTextureFile;
    /* 0x798 */ TextBank* textBanks[21]; // [0..6] string banks; [7] is overwritten at init with bank 0's strings base; [8..20] font-page textures
    /* 0x7EC */ u16* digitGlyphs;   // cached bank 0 string 1: digit glyph codes 0-9, [10] = minus sign
    /* 0x7F0 */ u16* _7F0;          // cached bank 0 string 2
    /* 0x7F4 */ u16* glyphBase;     // cached bank 0 string 5: [0] = first glyph cell covered by the metrics tables
    /* 0x7F8 */ u16* glyphEnd;      // cached bank 0 string 6: [0] = the glyph cell where the metrics tables end
    /* 0x7FC */ u8 texCoordScaleX;  // scales glyph pixel coords into 1/0x400 texcoord units
    /* 0x7FD */ u8 texCoordScaleY;
    /* 0x7FE */ u8 skipFlags;      // per-port bitmask: allow button-press text fast-forward
    /* 0x7FF */ u8 _pad7FF;
} ScreenTextPool; // size 0x800

// The scene node's view of its records (ui/ui_records.h).
typedef struct MenuScene UnkText988Arg;

extern ScreenTextPool screenTextArray;
extern GraphicsArrayEntry graphicsRelatedArray[];

s32 text_initializeNewChannel(UnkText988Arg* arg0, s32 handle, u16 frame, s32 bankIndex, s32 stringIndex, s32 fadeRGBA);

s32 initializeTextParameters(s32 bankIndex, s32 stringIndex, s32 x, s32 y, u8 drawGroup, s32 color, s32 style);

void text_setSubstringIndices(s32 blockIndex, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void text_setInsertedValues(s32 blockIndex, u16 arg1, u16 arg2, u16 arg3, u16 arg4);
void text_startLetterReveal(s32 blockIndex, s32 arg1, s32 maxLetters);
void text_setPtrToWhereCharsAreStored(s32 blockIndex, s32 bankIndex, s32 stringIndex);
void text_freeAllBlocks(void);
void text_freeBlock(s32 blockIndex);

s32 calculateTextBlockWidth(s32 blockIndex);

// One vertex of a textured sprite quad: position, RGBA color, and
// texture coordinates in 1/0x400 texture units.
void drawTransformedSprite(s32 x, s32 y, u16 s, u16 t, u16 w, u32 color, s32 style, MtxPtr mtx);

void DrawText(s32 blockIndex);

void initDiscErrorTexture(void);

void setDiscErrorScreen(s32 arg0);
#if VERSION < VERSION_JP // only the demos end after a time
void showTrialEndedScreen(void);
#endif
void setTextSkipPorts(int a, int b, int c, int d);
void detachSceneText(void* scene);

extern u16 glyphRemapTable[0x80]; // filled at init from bank 0's string 7
void updateTextBlockFromRecord(TextGraphicsObject* graphics, BOOL visible);

#endif // !__TEXT_TEXT_H_
