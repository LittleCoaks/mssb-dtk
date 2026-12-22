#ifndef __MENUS_CHALLENGE_MENU_MESSAGE_SCRIPT_H_
#define __MENUS_CHALLENGE_MENU_MESSAGE_SCRIPT_H_

// Menu message scripts: the bytecode that menuMessage_step (challenge_message.c) runs to show
// Challenge mode dialogue. A script is an s32 array of opcodes, each followed by its operands.
// menuMessageScriptTable holds every script; menuMessage_start, menuMessage_reload and
// menuMessage_setScript take an index into it, and MSG_JUMP and the branch opcodes jump to one.
// The script is copied into a work buffer before it runs, because the wait opcodes overwrite
// the opcode word under pc while they wait and restore it from savedOpcode when they finish.
//
// Every text operand is a string index in the bank that menuMessage_init selected (always
// TEXT_BANK_CHALLENGE, text/challenge_dialogue.dat). See docs/text.md.
//
// Window 0 is the main dialogue window and window 1 the second one. A window shows its text
// through a text channel in the Challenge board scene (challenge_board.c).

typedef enum MenuMessageOp {
    MSG_OP_BEGIN = 0x00,                // reset the choice, the next-page arrows and the cancel target
    MSG_OP_END = 0x01,                  // stop; menuMessage_step returns 1
    MSG_OP_WAIT = 0x02,                 // frames: pause
    MSG_OP_CLEAR_BUFFER = 0x03,         // buffer: empty compose buffer 0 or 1
    MSG_OP_APPEND_STRING = 0x04,        // buffer, text: append a string to a compose buffer
    MSG_OP_05 = 0x05,                   // set MenuScriptState._196F30
    MSG_OP_APPEND_STRING_VAR = 0x06,    // buffer, text, var: append string text + variables[var]
    MSG_OP_APPEND_STRING_SUM = 0x07,    // buffer, text, offset: append string text + offset
    MSG_OP_SET_TEXT = 0x08,             // text: put text in window 0 without waiting
    MSG_OP_NOP = 0x09,                  // three ignored operands
    MSG_OP_TEXT = 0x0B,                 // window, text: type out text, then wait for A
    MSG_OP_WAIT_BUTTON = 0x0C,          // internal: MSG_OP_TEXT waiting for A
    MSG_OP_WAIT_TYPING = 0x0D,          // internal: MSG_OP_TEXT waiting for the text to finish
    MSG_OP_OPEN_WINDOWS = 0x0E,         // window0, window1, portrait: open the windows marked 1
    MSG_OP_WAIT_OPEN = 0x0F,            // internal
    MSG_OP_CLOSE_WINDOWS = 0x10,        // close the open windows and bubbles
    MSG_OP_WAIT_CLOSE = 0x11,           // internal
    MSG_OP_SHOW_CHOICES = 0x12,         // show the choice list (menu group 14)
    MSG_OP_HIDE_CHOICES = 0x13,         // hide the choice list
    MSG_OP_CHOOSE_2 = 0x14,             // let the player pick one of two lines with Up/Down and A; B picks the last
    MSG_OP_WAIT_COUNTER = 0x15,         // internal: waits for waitCounter, which nothing sets
    MSG_OP_WAIT_TASK = 0x16,            // internal
    MSG_OP_RESTART = 0x17,              // restart the current script
    MSG_OP_JUMP = 0x18,                 // script: run another script
    MSG_OP_CHOOSE_3 = 0x19,             // as MSG_OP_CHOOSE_2 with three lines
    MSG_OP_SHOW_BUBBLE = 0x1A,          // window, kind: open a window's speech bubble (0 round, 1 cloud, 2 spiky, 3 spiky with burst marks)
    MSG_OP_WAIT_BUBBLE = 0x1B,          // internal
    MSG_OP_TEXT_NO_BUTTON_0 = 0x1C,     // text: type out text in window 0; don't wait for A
    MSG_OP_WAIT_TEXT_NO_BUTTON_0 = 0x1D, // internal
    MSG_OP_JUMP_IF_FIRST = 0x1E,        // script: jump if the player picked the first line
    MSG_OP_BRANCH_3 = 0x1F,             // script0, script1, script2: jump by the line picked
    MSG_OP_CLEAR_BUFFERS = 0x20,        // empty both compose buffers
    MSG_OP_APPEND_NUMBER = 0x21,        // buffer, var, flags: append variables[var] as digits
    MSG_OP_START_YES_NO = 0x22,         // style: start the left/right two-option prompt
    MSG_OP_WAIT_YES_NO = 0x23,          // wait for the prompt to finish
    MSG_OP_BRANCH_YES_NO = 0x24,        // yes, no: jump by the prompt's result (B counts as no)
    MSG_OP_TEXT_NO_BUTTON = 0x25,       // window, text: type out text; don't wait for A
    MSG_OP_WAIT_TEXT_NO_BUTTON = 0x26,  // internal
    MSG_OP_BRANCH_2 = 0x27,             // script0, script1: jump by the line picked
    MSG_OP_HIDE_BUBBLE = 0x28,          // window: hide window 0's or 1's bubble, or both with 2
    MSG_OP_WAIT_HIDE_BUBBLE = 0x29,     // internal
    MSG_OP_HIDE_PORTRAIT = 0x2A,        // hide window 0's portrait (menu group 4)
    MSG_OP_WAIT_HIDE_PORTRAIT = 0x2B,   // internal
    MSG_OP_SHOW_PORTRAIT = 0x2C,        // portrait: show icon portrait by window 0
    MSG_OP_WAIT_SHOW_PORTRAIT = 0x2D,   // internal
    MSG_OP_2E = 0x2E,                   // set MenuScriptState._1976DE
    MSG_OP_SHOW_TEXT_CHOICE_CURSOR = 0x2F,        // show the cursor of a choice made inside the message text
    MSG_OP_HIDE_TEXT_CHOICE_CURSOR = 0x30,        // hide that cursor
    MSG_OP_HIDE_BUBBLES = 0x32,         // hide both windows' bubbles
    MSG_OP_WAIT_HIDE_BUBBLES = 0x33,    // internal
    MSG_OP_SET_CANCEL = 0x34,           // enable, script: with enable 1, Start jumps to script
    MSG_OP_SHOW_ARROW_0 = 0x35,         // show window 0's next-page arrow
    MSG_OP_HIDE_ARROW_0 = 0x36,         // hide window 0's next-page arrow
    MSG_OP_SHOW_ARROW_1 = 0x37,         // show window 1's next-page arrow
    MSG_OP_SHOW_ARROW_1_2 = 0x38,       // same as MSG_OP_SHOW_ARROW_1
    MSG_OP_HIDE_ARROWS = 0x39           // hide both next-page arrows
} MenuMessageOp;

// One macro per instruction. Each expands to the opcode and its operands, so a script reads as
// a list of instructions and compiles to the same words.
#define MSG_BEGIN MSG_OP_BEGIN
#define MSG_END MSG_OP_END
#define MSG_WAIT(frames) MSG_OP_WAIT, (frames)
#define MSG_CLEAR_BUFFER(buffer) MSG_OP_CLEAR_BUFFER, (buffer)
#define MSG_APPEND_STRING(buffer, text) MSG_OP_APPEND_STRING, (buffer), (text)
#define MSG_05 MSG_OP_05
#define MSG_APPEND_STRING_VAR(buffer, text, var) MSG_OP_APPEND_STRING_VAR, (buffer), (text), (var)
#define MSG_APPEND_STRING_SUM(buffer, text, offset) MSG_OP_APPEND_STRING_SUM, (buffer), (text), (offset)
#define MSG_SET_TEXT(text) MSG_OP_SET_TEXT, (text)
#define MSG_NOP(a, b, c) MSG_OP_NOP, (a), (b), (c)
#define MSG_TEXT(window, text) MSG_OP_TEXT, (window), (text)
#define MSG_OPEN_WINDOWS(window0, window1, portrait) MSG_OP_OPEN_WINDOWS, (window0), (window1), (portrait)
#define MSG_CLOSE_WINDOWS MSG_OP_CLOSE_WINDOWS
#define MSG_SHOW_CHOICES MSG_OP_SHOW_CHOICES
#define MSG_HIDE_CHOICES MSG_OP_HIDE_CHOICES
#define MSG_CHOOSE_2 MSG_OP_CHOOSE_2
#define MSG_RESTART MSG_OP_RESTART
#define MSG_JUMP(script) MSG_OP_JUMP, (script)
#define MSG_CHOOSE_3 MSG_OP_CHOOSE_3
#define MSG_SHOW_BUBBLE(window, kind) MSG_OP_SHOW_BUBBLE, (window), (kind)
#define MSG_TEXT_NO_BUTTON_0(text) MSG_OP_TEXT_NO_BUTTON_0, (text)
#define MSG_JUMP_IF_FIRST(script) MSG_OP_JUMP_IF_FIRST, (script)
#define MSG_BRANCH_3(script0, script1, script2) MSG_OP_BRANCH_3, (script0), (script1), (script2)
#define MSG_CLEAR_BUFFERS MSG_OP_CLEAR_BUFFERS
#define MSG_APPEND_NUMBER(buffer, var, flags) MSG_OP_APPEND_NUMBER, (buffer), (var), (flags)
#define MSG_START_YES_NO(style) MSG_OP_START_YES_NO, (style)
#define MSG_WAIT_YES_NO MSG_OP_WAIT_YES_NO
#define MSG_BRANCH_YES_NO(yes, no) MSG_OP_BRANCH_YES_NO, (yes), (no)
#define MSG_TEXT_NO_BUTTON(window, text) MSG_OP_TEXT_NO_BUTTON, (window), (text)
#define MSG_BRANCH_2(script0, script1) MSG_OP_BRANCH_2, (script0), (script1)
#define MSG_HIDE_BUBBLE(window) MSG_OP_HIDE_BUBBLE, (window)
#define MSG_HIDE_PORTRAIT MSG_OP_HIDE_PORTRAIT
#define MSG_SHOW_PORTRAIT(portrait) MSG_OP_SHOW_PORTRAIT, (portrait)
#define MSG_2E MSG_OP_2E
#define MSG_SHOW_TEXT_CHOICE_CURSOR MSG_OP_SHOW_TEXT_CHOICE_CURSOR
#define MSG_HIDE_TEXT_CHOICE_CURSOR MSG_OP_HIDE_TEXT_CHOICE_CURSOR
#define MSG_HIDE_BUBBLES MSG_OP_HIDE_BUBBLES
#define MSG_SET_CANCEL(enable, script) MSG_OP_SET_CANCEL, (enable), (script)
#define MSG_SHOW_ARROW_0 MSG_OP_SHOW_ARROW_0
#define MSG_HIDE_ARROW_0 MSG_OP_HIDE_ARROW_0
#define MSG_SHOW_ARROW_1 MSG_OP_SHOW_ARROW_1
#define MSG_SHOW_ARROW_1_2 MSG_OP_SHOW_ARROW_1_2
#define MSG_HIDE_ARROWS MSG_OP_HIDE_ARROWS

// MSG_OPEN_WINDOWS portrait: a CHALLENGE_CAPTAIN value, one of these, or MSG_NO_PORTRAIT.
#define MSG_PORTRAIT_LAKITU 6
#define MSG_PORTRAIT_BOWSER_JR 7
#define MSG_PORTRAIT_HAMMER_BRO 8
#define MSG_PORTRAIT_TOAD 9
#define MSG_NO_PORTRAIT 10

#endif // !__MENUS_CHALLENGE_MENU_MESSAGE_SCRIPT_H_
