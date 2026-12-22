#include "menus/challenge/challenge_message.h"
#include "menus/challenge/menu_message_script.h"
#include "game/challenge/challenge_state.h"
#include "main/system/scene_task_list.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/pad.h"
#include "musyx/musyx.h"
#include "menus/challenge/challenge_windows.h"
#include "menus/challenge/rep_08E8.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_save_select.h"
#include "menus/challenge/challenge_tables.h"
#include "main/mcard/mcard_scene.h"
#include "game/match_setup/match_loading.h"
#include "menus/system/menu_work_buffer.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_challenge_message
#include "header_rep_data.h"


u16 menuMessageComposeBuffers[2][0x100];
u16 menuMessageNumberBuffers[2][0x100];
u16 menuMessageComposeLengths[2];
u16 menuMessageNumberLengths[2];
s32 menuMessageScriptBuffer[0x1000];
static u16 *lbl_2_bss_55E8[2];
static u32 lbl_2_bss_55F0[2];
static u32 lbl_2_bss_55F8[2];

s32 menuMessageScript0[16] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 941),
    MSG_TEXT(0, 942),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript1[13] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 943),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript2[19] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 944),
    MSG_TEXT(0, 945),
    MSG_TEXT(0, 946),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript3[1] = {
    MSG_END,
};

s32 menuMessageScript4[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 40),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 104),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 105),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(220, 256),
};

s32 menuMessageScript5[41] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 41),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 106),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 107),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 108),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(221, 257),
};

s32 menuMessageScript6[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 42),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 109),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(222, 258),
};

s32 menuMessageScript7[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 43),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 110),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(223, 259),
};

s32 menuMessageScript8[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 44),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 111),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(224, 260),
};

s32 menuMessageScript9[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 45),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 112),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(225, 261),
};

s32 menuMessageScript10[1] = {
    MSG_END,
};

s32 menuMessageScript11[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 47),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 113),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 114),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(227, 263),
};

s32 menuMessageScript12[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 48),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 115),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 116),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(228, 264),
};

s32 menuMessageScript13[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 49),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 117),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 118),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(229, 265),
};

s32 menuMessageScript14[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 50),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 119),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 120),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(230, 266),
};

s32 menuMessageScript15[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 51),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 121),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(231, 267),
};

s32 menuMessageScript16[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 52),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 122),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 123),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(232, 268),
};

s32 menuMessageScript17[1] = {
    MSG_END,
};

s32 menuMessageScript18[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 54),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 124),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 125),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(234, 270),
};

s32 menuMessageScript19[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 55),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 126),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 127),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(235, 271),
};

s32 menuMessageScript20[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 56),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 128),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 129),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(236, 272),
};

s32 menuMessageScript21[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 57),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 130),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(237, 273),
};

s32 menuMessageScript22[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 58),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 131),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 132),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(238, 274),
};

s32 menuMessageScript23[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 59),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 133),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 134),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(239, 275),
};

s32 menuMessageScript24[1] = {
    MSG_END,
};

s32 menuMessageScript25[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 61),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 135),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 136),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(241, 277),
};

s32 menuMessageScript26[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 62),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 137),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 138),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(242, 278),
};

s32 menuMessageScript27[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 63),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 139),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(243, 279),
};

s32 menuMessageScript28[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 64),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 140),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 141),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(244, 280),
};

s32 menuMessageScript29[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 65),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 142),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 143),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(245, 281),
};

s32 menuMessageScript30[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 66),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 144),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 145),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(246, 282),
};

s32 menuMessageScript31[1] = {
    MSG_END,
};

s32 menuMessageScript32[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 68),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 146),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 147),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(248, 284),
};

s32 menuMessageScript33[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 69),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 148),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(249, 285),
};

s32 menuMessageScript34[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 70),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 149),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(250, 286),
};

s32 menuMessageScript35[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 71),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 151),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 152),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(251, 287),
};

s32 menuMessageScript36[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 72),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 153),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 154),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(252, 288),
};

s32 menuMessageScript37[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 73),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 155),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 156),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(253, 289),
};

s32 menuMessageScript38[1] = {
    MSG_END,
};

s32 menuMessageScript39[1] = {
    MSG_END,
};

s32 menuMessageScript40[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(220, 256),
};

s32 menuMessageScript41[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(221, 257),
};

s32 menuMessageScript42[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(222, 258),
};

s32 menuMessageScript43[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(223, 259),
};

s32 menuMessageScript44[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(224, 260),
};

s32 menuMessageScript45[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(225, 261),
};

s32 menuMessageScript46[1] = {
    MSG_END,
};

s32 menuMessageScript47[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(227, 263),
};

s32 menuMessageScript48[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(228, 264),
};

s32 menuMessageScript49[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(229, 265),
};

s32 menuMessageScript50[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(230, 266),
};

s32 menuMessageScript51[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(231, 267),
};

s32 menuMessageScript52[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(232, 268),
};

s32 menuMessageScript53[1] = {
    MSG_END,
};

s32 menuMessageScript54[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(234, 270),
};

s32 menuMessageScript55[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(235, 271),
};

s32 menuMessageScript56[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(236, 272),
};

s32 menuMessageScript57[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(237, 273),
};

s32 menuMessageScript58[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(238, 274),
};

s32 menuMessageScript59[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(239, 275),
};

s32 menuMessageScript60[1] = {
    MSG_END,
};

s32 menuMessageScript61[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(241, 277),
};

s32 menuMessageScript62[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(242, 278),
};

s32 menuMessageScript63[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(243, 279),
};

s32 menuMessageScript64[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(244, 280),
};

s32 menuMessageScript65[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(245, 281),
};

s32 menuMessageScript66[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(246, 282),
};

s32 menuMessageScript67[1] = {
    MSG_END,
};

s32 menuMessageScript68[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(248, 284),
};

s32 menuMessageScript69[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(249, 285),
};

s32 menuMessageScript70[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(250, 286),
};

s32 menuMessageScript71[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(251, 287),
};

s32 menuMessageScript72[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(252, 288),
};

s32 menuMessageScript73[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(253, 289),
};

s32 menuMessageScript74[1] = {
    MSG_END,
};

s32 menuMessageScript75[1] = {
    MSG_END,
};

s32 menuMessageScript76[57] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 112),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 157),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 158),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 159),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 160),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 161),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(220, 256),
};

s32 menuMessageScript77[65] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 113),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 162),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 163),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 164),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 165),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 166),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 167),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(221, 257),
};

s32 menuMessageScript78[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 114),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 168),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(222, 258),
};

s32 menuMessageScript79[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 115),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 169),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(223, 259),
};

s32 menuMessageScript80[73] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 116),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 170),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 171),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 172),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 173),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 174),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 175),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 176),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(224, 260),
};

s32 menuMessageScript81[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 117),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 177),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(225, 261),
};

s32 menuMessageScript82[1] = {
    MSG_END,
};

s32 menuMessageScript83[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 119),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 178),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 179),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(227, 263),
};

s32 menuMessageScript84[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 120),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 180),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(228, 264),
};

s32 menuMessageScript85[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 121),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 181),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(229, 265),
};

s32 menuMessageScript86[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 122),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 183),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 184),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(230, 266),
};

s32 menuMessageScript87[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 123),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 185),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(231, 267),
};

s32 menuMessageScript88[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 124),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 186),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 187),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(232, 268),
};

s32 menuMessageScript89[1] = {
    MSG_END,
};

s32 menuMessageScript90[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 126),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 188),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 189),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(234, 270),
};

s32 menuMessageScript91[41] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 127),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 190),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 191),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 192),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(235, 271),
};

s32 menuMessageScript92[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 128),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 193),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 194),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(236, 272),
};

s32 menuMessageScript93[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 129),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 195),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(237, 273),
};

s32 menuMessageScript94[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 130),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 196),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 197),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(238, 274),
};

s32 menuMessageScript95[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 131),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 198),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 199),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(239, 275),
};

s32 menuMessageScript96[1] = {
    MSG_END,
};

s32 menuMessageScript97[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 133),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 200),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 201),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(241, 277),
};

s32 menuMessageScript98[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 134),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 202),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 203),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(242, 278),
};

s32 menuMessageScript99[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 135),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 204),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(243, 279),
};

s32 menuMessageScript100[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 136),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 205),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 206),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(244, 280),
};

s32 menuMessageScript101[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 137),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 207),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 208),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(245, 281),
};

s32 menuMessageScript102[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 138),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 209),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 210),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(246, 282),
};

s32 menuMessageScript103[1] = {
    MSG_END,
};

s32 menuMessageScript104[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 140),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 211),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 212),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(248, 284),
};

s32 menuMessageScript105[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 141),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 213),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(249, 285),
};

s32 menuMessageScript106[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 142),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 214),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 215),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(250, 286),
};

s32 menuMessageScript107[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 143),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 216),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 217),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(251, 287),
};

s32 menuMessageScript108[41] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 144),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 218),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 219),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 220),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(252, 288),
};

s32 menuMessageScript109[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 145),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 221),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 222),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(253, 289),
};

s32 menuMessageScript110[1] = {
    MSG_END,
};

s32 menuMessageScript111[1] = {
    MSG_END,
};

s32 menuMessageScript112[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(220, 256),
};

s32 menuMessageScript113[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(221, 257),
};

s32 menuMessageScript114[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(222, 258),
};

s32 menuMessageScript115[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(223, 259),
};

s32 menuMessageScript116[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(224, 260),
};

s32 menuMessageScript117[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(225, 261),
};

s32 menuMessageScript118[1] = {
    MSG_END,
};

s32 menuMessageScript119[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(227, 263),
};

s32 menuMessageScript120[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(228, 264),
};

s32 menuMessageScript121[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(229, 265),
};

s32 menuMessageScript122[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(230, 266),
};

s32 menuMessageScript123[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(231, 267),
};

s32 menuMessageScript124[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(232, 268),
};

s32 menuMessageScript125[1] = {
    MSG_END,
};

s32 menuMessageScript126[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(234, 270),
};

s32 menuMessageScript127[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(235, 271),
};

s32 menuMessageScript128[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(236, 272),
};

s32 menuMessageScript129[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(237, 273),
};

s32 menuMessageScript130[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(238, 274),
};

s32 menuMessageScript131[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(239, 275),
};

s32 menuMessageScript132[1] = {
    MSG_END,
};

s32 menuMessageScript133[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(241, 277),
};

s32 menuMessageScript134[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(242, 278),
};

s32 menuMessageScript135[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(243, 279),
};

s32 menuMessageScript136[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(244, 280),
};

s32 menuMessageScript137[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(245, 281),
};

s32 menuMessageScript138[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(246, 282),
};

s32 menuMessageScript139[1] = {
    MSG_END,
};

s32 menuMessageScript140[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(248, 284),
};

s32 menuMessageScript141[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(249, 285),
};

s32 menuMessageScript142[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(250, 286),
};

s32 menuMessageScript143[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(251, 287),
};

s32 menuMessageScript144[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(252, 288),
};

s32 menuMessageScript145[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(253, 289),
};

s32 menuMessageScript146[1] = {
    MSG_END,
};

s32 menuMessageScript147[1] = {
    MSG_END,
};

s32 menuMessageScript148[41] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 184),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 223),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 224),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 225),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(220, 256),
};

s32 menuMessageScript149[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 185),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 226),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 227),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(221, 257),
};

s32 menuMessageScript150[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 186),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 228),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(222, 258),
};

s32 menuMessageScript151[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 187),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 229),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(223, 259),
};

s32 menuMessageScript152[41] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 188),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 230),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 231),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 232),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(224, 260),
};

s32 menuMessageScript153[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 189),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 233),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(225, 261),
};

s32 menuMessageScript154[1] = {
    MSG_END,
};

s32 menuMessageScript155[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 191),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 234),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(227, 263),
};

s32 menuMessageScript156[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 192),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 236),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 237),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(228, 264),
};

s32 menuMessageScript157[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 193),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 238),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 239),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(229, 265),
};

s32 menuMessageScript158[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 194),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 240),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 241),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(230, 266),
};

s32 menuMessageScript159[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 195),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 242),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(231, 267),
};

s32 menuMessageScript160[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 196),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 243),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 244),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(232, 268),
};

s32 menuMessageScript161[1] = {
    MSG_END,
};

s32 menuMessageScript162[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 198),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 245),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 246),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(234, 270),
};

s32 menuMessageScript163[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 199),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 247),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 248),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(235, 271),
};

s32 menuMessageScript164[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 200),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 249),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 250),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(236, 272),
};

s32 menuMessageScript165[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 201),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 251),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(237, 273),
};

s32 menuMessageScript166[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 202),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 252),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 253),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(238, 274),
};

s32 menuMessageScript167[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 203),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 254),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 255),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(239, 275),
};

s32 menuMessageScript168[1] = {
    MSG_END,
};

s32 menuMessageScript169[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 205),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 256),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 257),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(241, 277),
};

s32 menuMessageScript170[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 206),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 258),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 259),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(242, 278),
};

s32 menuMessageScript171[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 207),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 260),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(243, 279),
};

s32 menuMessageScript172[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 208),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 261),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 262),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(244, 280),
};

s32 menuMessageScript173[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 209),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 263),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 264),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(245, 281),
};

s32 menuMessageScript174[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 210),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 265),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 266),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(246, 282),
};

s32 menuMessageScript175[1] = {
    MSG_END,
};

s32 menuMessageScript176[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 212),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 267),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 268),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(248, 284),
};

s32 menuMessageScript177[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 213),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 269),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(249, 285),
};

s32 menuMessageScript178[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 214),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 270),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 271),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(250, 286),
};

s32 menuMessageScript179[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 215),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 272),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 273),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(251, 287),
};

s32 menuMessageScript180[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 216),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 274),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 275),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(252, 288),
};

s32 menuMessageScript181[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 217),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 276),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 277),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(253, 289),
};

s32 menuMessageScript182[1] = {
    MSG_END,
};

s32 menuMessageScript183[1] = {
    MSG_END,
};

s32 menuMessageScript184[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(220, 256),
};

s32 menuMessageScript185[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(221, 257),
};

s32 menuMessageScript186[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(222, 258),
};

s32 menuMessageScript187[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(223, 259),
};

s32 menuMessageScript188[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(224, 260),
};

s32 menuMessageScript189[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(225, 261),
};

s32 menuMessageScript190[1] = {
    MSG_END,
};

s32 menuMessageScript191[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(227, 263),
};

s32 menuMessageScript192[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(228, 264),
};

s32 menuMessageScript193[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(229, 265),
};

s32 menuMessageScript194[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(230, 266),
};

s32 menuMessageScript195[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(231, 267),
};

s32 menuMessageScript196[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(232, 268),
};

s32 menuMessageScript197[1] = {
    MSG_END,
};

s32 menuMessageScript198[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(234, 270),
};

s32 menuMessageScript199[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(235, 271),
};

s32 menuMessageScript200[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(236, 272),
};

s32 menuMessageScript201[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(237, 273),
};

s32 menuMessageScript202[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(238, 274),
};

s32 menuMessageScript203[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(239, 275),
};

s32 menuMessageScript204[1] = {
    MSG_END,
};

s32 menuMessageScript205[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(241, 277),
};

s32 menuMessageScript206[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(242, 278),
};

s32 menuMessageScript207[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(243, 279),
};

s32 menuMessageScript208[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(244, 280),
};

s32 menuMessageScript209[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(245, 281),
};

s32 menuMessageScript210[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(246, 282),
};

s32 menuMessageScript211[1] = {
    MSG_END,
};

s32 menuMessageScript212[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(248, 284),
};

s32 menuMessageScript213[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(249, 285),
};

s32 menuMessageScript214[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(250, 286),
};

s32 menuMessageScript215[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(251, 287),
};

s32 menuMessageScript216[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(252, 288),
};

s32 menuMessageScript217[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(253, 289),
};

s32 menuMessageScript218[1] = {
    MSG_END,
};

s32 menuMessageScript219[1] = {
    MSG_END,
};

s32 menuMessageScript220[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 278),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript221[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 279),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript222[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 280),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript223[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 281),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript224[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 282),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript225[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 283),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript226[1] = {
    MSG_END,
};

s32 menuMessageScript227[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 284),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript228[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 286),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript229[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 288),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript230[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 290),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript231[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 292),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript232[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 293),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript233[1] = {
    MSG_END,
};

s32 menuMessageScript234[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 295),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 296),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript235[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 297),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 298),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript236[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 299),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript237[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 301),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript238[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 302),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript239[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 304),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 305),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript240[1] = {
    MSG_END,
};

s32 menuMessageScript241[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 306),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 307),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript242[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 308),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 309),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript243[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 310),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript244[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 311),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript245[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 313),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript246[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 315),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 316),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript247[1] = {
    MSG_END,
};

s32 menuMessageScript248[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 317),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript249[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 319),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript250[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 320),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 321),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript251[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 322),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 323),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript252[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 324),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 325),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript253[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 326),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 327),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript254[1] = {
    MSG_END,
};

s32 menuMessageScript255[1] = {
    MSG_END,
};

s32 menuMessageScript256[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 328),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript257[30] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 329),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 330),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 331),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript258[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 332),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript259[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 333),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript260[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 334),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript261[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 335),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript262[1] = {
    MSG_END,
};

s32 menuMessageScript263[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 336),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript264[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 338),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript265[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 340),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript266[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 342),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 343),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript267[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 344),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript268[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 345),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript269[1] = {
    MSG_END,
};

s32 menuMessageScript270[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 347),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 348),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript271[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 349),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 350),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript272[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 351),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 352),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript273[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 353),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript274[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 354),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 355),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript275[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 356),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 357),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript276[1] = {
    MSG_END,
};

s32 menuMessageScript277[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 358),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 359),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript278[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 360),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 361),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript279[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 362),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript280[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 363),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 364),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript281[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 365),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript282[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 367),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 368),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript283[1] = {
    MSG_END,
};

s32 menuMessageScript284[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 369),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 370),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript285[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 371),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript286[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 372),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 373),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript287[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 374),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 375),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript288[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 376),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 377),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript289[22] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 378),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 379),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript290[1] = {
    MSG_END,
};

s32 menuMessageScript291[6] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_BUBBLES,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript328[1] = {
    MSG_END,
};

s32 menuMessageScript329[43] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 380),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 381),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 382),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 383),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript330[59] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 384),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 385),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 386),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 387),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 388),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 389),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript331[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 390),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript332[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 391),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript333[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 392),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript334[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 393),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript335[1] = {
    MSG_END,
};

s32 menuMessageScript336[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 394),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 395),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 396),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript337[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 397),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 398),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript338[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 399),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 400),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript339[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 401),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 402),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript340[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 403),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 404),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript341[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 405),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 406),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 407),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript342[1] = {
    MSG_END,
};

s32 menuMessageScript343[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 408),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 409),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 410),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript344[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 411),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 412),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 413),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript345[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 414),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 415),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript346[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 416),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript347[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 417),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 418),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript348[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 419),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 420),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript349[1] = {
    MSG_END,
};

s32 menuMessageScript350[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 421),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 422),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript351[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 423),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 424),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript352[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 425),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript353[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 426),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 427),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript354[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 428),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 429),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 430),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript355[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 431),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 432),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript356[1] = {
    MSG_END,
};

s32 menuMessageScript357[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 433),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 434),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript358[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 435),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript359[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 436),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 437),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript360[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 438),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 439),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript361[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 440),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 441),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript362[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 442),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 443),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript363[1] = {
    MSG_END,
};

s32 menuMessageScript292[1] = {
    MSG_END,
};

s32 menuMessageScript293[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 444),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 445),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 446),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript294[51] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 447),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 448),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 449),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 450),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 451),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript295[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 452),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript296[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 453),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript297[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 454),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript298[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 455),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript299[1] = {
    MSG_END,
};

s32 menuMessageScript300[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 456),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 457),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript301[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 458),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 459),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript302[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 460),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 461),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript303[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 462),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 463),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript304[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 464),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript305[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 465),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 466),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript306[1] = {
    MSG_END,
};

s32 menuMessageScript307[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 467),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 468),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript308[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 469),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 470),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript309[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 471),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 472),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript310[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 473),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript311[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 474),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 475),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript312[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 476),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 477),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript313[1] = {
    MSG_END,
};

s32 menuMessageScript314[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 478),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 479),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript315[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 480),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 481),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript316[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 482),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript317[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 483),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 484),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript318[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 485),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 486),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript319[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 487),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 488),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript320[1] = {
    MSG_END,
};

s32 menuMessageScript321[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 489),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 490),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript322[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 491),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript323[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 492),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript324[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 494),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript325[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 496),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript326[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 498),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript327[1] = {
    MSG_END,
};

s32 menuMessageScript364[1] = {
    MSG_END,
};

s32 menuMessageScript365[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 500),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 501),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript366[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 502),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 503),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript367[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 504),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript368[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 505),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript369[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 506),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 507),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 508),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript370[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 509),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript371[1] = {
    MSG_END,
};

s32 menuMessageScript372[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 510),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 511),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript373[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 512),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 513),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript374[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 514),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 515),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript375[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 516),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 517),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript376[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 518),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 519),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript377[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 520),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 521),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 522),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript378[1] = {
    MSG_END,
};

s32 menuMessageScript379[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 523),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript380[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 525),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 526),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript381[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 527),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 528),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript382[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 529),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript383[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 530),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 531),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript384[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 532),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 533),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript385[1] = {
    MSG_END,
};

s32 menuMessageScript386[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 534),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 535),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript387[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 536),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 537),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript388[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 538),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript389[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 539),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 540),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript390[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 541),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 542),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript391[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 543),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 544),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript392[1] = {
    MSG_END,
};

s32 menuMessageScript393[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 545),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 546),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript394[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 547),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript395[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 548),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 549),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript396[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 550),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 551),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript397[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 552),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 553),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript398[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 554),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 555),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript399[1] = {
    MSG_END,
};

s32 menuMessageScript400[1] = {
    MSG_END,
};

s32 menuMessageScript401[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 556),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 557),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 558),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript402[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 559),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 560),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript403[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 561),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript404[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 562),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript405[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 563),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 564),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 565),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript406[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 566),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript407[1] = {
    MSG_END,
};

s32 menuMessageScript408[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 567),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 568),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript409[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 569),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 570),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript410[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 571),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 572),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript411[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 573),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 574),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript412[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 575),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript413[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 576),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 577),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript414[1] = {
    MSG_END,
};

s32 menuMessageScript415[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 578),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 579),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 580),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript416[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 581),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 582),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript417[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 583),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 584),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 585),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript418[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 586),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript419[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 587),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 588),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript420[35] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 589),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 590),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 591),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript421[1] = {
    MSG_END,
};

s32 menuMessageScript422[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 592),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 593),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript423[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 594),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 595),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript424[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 596),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript425[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 597),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 598),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript426[43] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 599),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 600),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 601),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 602),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript427[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 603),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 604),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript428[1] = {
    MSG_END,
};

s32 menuMessageScript429[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_BOWSER),
    MSG_SHOW_BUBBLE(1, 1),
    MSG_TEXT(1, 605),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 606),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript430[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_MARIO),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 607),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript431[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_PEACH),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 608),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 609),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript432[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_WARIO),
    MSG_SHOW_BUBBLE(0, 3),
    MSG_TEXT(0, 610),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 611),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript433[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_DK),
    MSG_SHOW_BUBBLE(1, 2),
    MSG_TEXT(1, 612),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 613),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript434[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, CHALLENGE_CAPTAIN_YOSHI),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 614),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 615),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript435[1] = {
    MSG_END,
};

s32 menuMessageScript436[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 616),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript442[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 617),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript448[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 618),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript454[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 619),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript437[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 620),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript443[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 621),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript449[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 622),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript455[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 623),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript438[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 624),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript444[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 625),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript450[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 626),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript456[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 627),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript439[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 628),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript445[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 629),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript451[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 630),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript457[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 631),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript440[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 632),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript446[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 633),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript452[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 634),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript458[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 635),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript441[1] = {
    MSG_END,
};

s32 menuMessageScript447[1] = {
    MSG_END,
};

s32 menuMessageScript453[1] = {
    MSG_END,
};

s32 menuMessageScript459[1] = {
    MSG_END,
};

s32 menuMessageScript460[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 636),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript466[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 637),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript472[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 638),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript478[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 639),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript461[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 640),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript467[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 641),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript473[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 642),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript479[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 643),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript462[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 644),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript468[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 645),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript474[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 646),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript480[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 647),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript463[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 648),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript469[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 649),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript475[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 650),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript481[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 651),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript464[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 652),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript470[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 653),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript476[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 654),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript482[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 655),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript465[1] = {
    MSG_END,
};

s32 menuMessageScript471[1] = {
    MSG_END,
};

s32 menuMessageScript477[1] = {
    MSG_END,
};

s32 menuMessageScript483[1] = {
    MSG_END,
};

s32 menuMessageScript484[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 656),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript490[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 657),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript496[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 658),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript502[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 659),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript485[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 660),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript491[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 661),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript497[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 662),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript503[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 663),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript486[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 664),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript492[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 665),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript498[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 666),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript504[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 667),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript487[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 668),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript493[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 669),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript499[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 670),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript505[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 671),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript488[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 672),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript494[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 673),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript500[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 674),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript506[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 675),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript489[1] = {
    MSG_END,
};

s32 menuMessageScript495[1] = {
    MSG_END,
};

s32 menuMessageScript501[1] = {
    MSG_END,
};

s32 menuMessageScript507[1] = {
    MSG_END,
};

s32 menuMessageScript508[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 676),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript514[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 677),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript520[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 678),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript526[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 679),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript509[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 680),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript515[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 681),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript521[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 682),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript527[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 683),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript510[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 684),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript516[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 685),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript522[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 686),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript528[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 687),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript511[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 688),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript517[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 689),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript523[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 690),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript529[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 691),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript512[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 692),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript518[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 693),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript524[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 694),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript530[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 695),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript513[1] = {
    MSG_END,
};

s32 menuMessageScript519[1] = {
    MSG_END,
};

s32 menuMessageScript525[1] = {
    MSG_END,
};

s32 menuMessageScript531[1] = {
    MSG_END,
};

s32 menuMessageScript532[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 696),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript538[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 697),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript544[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 698),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript550[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 699),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript533[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 700),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript539[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 701),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript545[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 702),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript551[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 703),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript534[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 704),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript540[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 705),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript546[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 706),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript552[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 707),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript535[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 708),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript541[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 709),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript547[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 710),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript553[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 711),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript536[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 712),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript542[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 713),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript548[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 714),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript554[19] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_BOWSER_JR),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 715),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript537[1] = {
    MSG_END,
};

s32 menuMessageScript543[1] = {
    MSG_END,
};

s32 menuMessageScript549[1] = {
    MSG_END,
};

s32 menuMessageScript555[1] = {
    MSG_END,
};

s32 menuMessageScript556[81] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 558),
    MSG_OPEN_WINDOWS(1, 1, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 716),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 717),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 718),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 719),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 720),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 721),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(0, 2),
    MSG_TEXT(0, 722),
    MSG_HIDE_BUBBLE(0),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 723),
    MSG_HIDE_BUBBLE(1),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(559, 560),
};

s32 menuMessageScript557[33] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 558),
    MSG_OPEN_WINDOWS(1, 1, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 724),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 725),
    MSG_HIDE_BUBBLE(0),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(559, 560),
};

s32 menuMessageScript558[11] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(0),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(559, 560),
};

s32 menuMessageScript559[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 726),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript560[14] = {
    MSG_SET_CANCEL(1, 291),
    MSG_SHOW_BUBBLE(1, 0),
    MSG_TEXT(1, 728),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript561[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 730),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 731),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript562[27] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 291),
    MSG_OPEN_WINDOWS(1, 1, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(1, 3),
    MSG_TEXT(1, 732),
    MSG_HIDE_BUBBLE(1),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 733),
    MSG_SET_CANCEL(0, 0),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript563[19] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT_NO_BUTTON_0(753),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_3,
    MSG_HIDE_CHOICES,
    MSG_BRANCH_3(565, 566, 611),
};

s32 menuMessageScript564[11] = {
    MSG_TEXT_NO_BUTTON_0(753),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_3,
    MSG_HIDE_CHOICES,
    MSG_BRANCH_3(565, 566, 611),
};

s32 menuMessageScript565[12] = {
    MSG_HIDE_CHOICES,
    MSG_TEXT(0, 34),
    MSG_TEXT(0, 35),
    MSG_TEXT(0, 36),
    MSG_JUMP(564),
};

s32 menuMessageScript566[12] = {
    MSG_HIDE_CHOICES,
    MSG_TEXT(0, 37),
    MSG_TEXT(0, 38),
    MSG_TEXT(0, 39),
    MSG_JUMP(564),
};

s32 menuMessageScript567[7] = {
    MSG_BEGIN,
    MSG_START_YES_NO(4),
    MSG_WAIT_YES_NO,
    MSG_BRANCH_YES_NO(568, 569),
};

s32 menuMessageScript568[30] = {
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 947),
    MSG_TEXT(0, 948),
    MSG_TEXT(0, 949),
    MSG_TEXT(0, 950),
    MSG_TEXT(0, 951),
    MSG_TEXT(0, 952),
    MSG_TEXT(0, 953),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript569[1] = {
    MSG_END,
};

s32 menuMessageScript570[46] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 22),
    MSG_TEXT(0, 23),
    MSG_TEXT(0, 24),
    MSG_TEXT(0, 25),
    MSG_TEXT(0, 26),
    MSG_TEXT(0, 27),
    MSG_TEXT(0, 28),
    MSG_TEXT(0, 29),
    MSG_TEXT(0, 30),
    MSG_TEXT(0, 31),
    MSG_TEXT(0, 32),
    MSG_TEXT(0, 33),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript571[49] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 40),
    MSG_TEXT(0, 41),
    MSG_TEXT(0, 42),
    MSG_TEXT(0, 43),
    MSG_TEXT(0, 44),
    MSG_TEXT(0, 45),
    MSG_TEXT(0, 46),
    MSG_TEXT(0, 47),
    MSG_TEXT(0, 48),
    MSG_TEXT(0, 49),
    MSG_TEXT(0, 50),
    MSG_TEXT(0, 51),
    MSG_TEXT(0, 52),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript572[49] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 53),
    MSG_TEXT(0, 54),
    MSG_TEXT(0, 55),
    MSG_TEXT(0, 56),
    MSG_TEXT(0, 57),
    MSG_TEXT(0, 58),
    MSG_TEXT(0, 59),
    MSG_TEXT(0, 60),
    MSG_TEXT(0, 61),
    MSG_TEXT(0, 62),
    MSG_TEXT(0, 63),
    MSG_TEXT(0, 64),
    MSG_TEXT(0, 65),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript573[52] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 66),
    MSG_TEXT(0, 67),
    MSG_TEXT(0, 68),
    MSG_TEXT(0, 69),
    MSG_TEXT(0, 70),
    MSG_TEXT(0, 71),
    MSG_TEXT(0, 72),
    MSG_TEXT(0, 73),
    MSG_TEXT(0, 74),
    MSG_TEXT(0, 75),
    MSG_TEXT(0, 76),
    MSG_TEXT(0, 77),
    MSG_TEXT(0, 78),
    MSG_TEXT(0, 79),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript574[49] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 80),
    MSG_TEXT(0, 81),
    MSG_TEXT(0, 82),
    MSG_TEXT(0, 83),
    MSG_TEXT(0, 84),
    MSG_TEXT(0, 85),
    MSG_TEXT(0, 86),
    MSG_TEXT(0, 87),
    MSG_TEXT(0, 88),
    MSG_TEXT(0, 89),
    MSG_TEXT(0, 90),
    MSG_TEXT(0, 91),
    MSG_TEXT(0, 92),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript575[43] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 93),
    MSG_TEXT(0, 94),
    MSG_TEXT(0, 95),
    MSG_TEXT(0, 96),
    MSG_TEXT(0, 97),
    MSG_TEXT(0, 98),
    MSG_TEXT(0, 99),
    MSG_TEXT(0, 100),
    MSG_TEXT(0, 101),
    MSG_TEXT(0, 102),
    MSG_TEXT(0, 103),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript576[17] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT_NO_BUTTON_0(736),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_2,
    MSG_HIDE_CHOICES,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript577[23] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 603),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 744),
    MSG_TEXT(0, 749),
    MSG_SET_CANCEL(0, 0),
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript578[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 744),
    MSG_TEXT_NO_BUTTON(0, 750),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript579[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 744),
    MSG_TEXT_NO_BUTTON(0, 751),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript580[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 744),
    MSG_TEXT_NO_BUTTON(0, 752),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript581[23] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 603),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 745),
    MSG_TEXT(0, 749),
    MSG_SET_CANCEL(0, 0),
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript582[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 745),
    MSG_TEXT_NO_BUTTON(0, 750),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript583[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 745),
    MSG_TEXT_NO_BUTTON(0, 751),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript584[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 745),
    MSG_TEXT_NO_BUTTON(0, 752),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript585[23] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 603),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 746),
    MSG_TEXT(0, 749),
    MSG_SET_CANCEL(0, 0),
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript586[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 746),
    MSG_TEXT_NO_BUTTON(0, 750),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript587[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 746),
    MSG_TEXT_NO_BUTTON(0, 751),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript588[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 746),
    MSG_TEXT_NO_BUTTON(0, 752),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript589[23] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 603),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 747),
    MSG_TEXT(0, 749),
    MSG_SET_CANCEL(0, 0),
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript590[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 747),
    MSG_TEXT_NO_BUTTON(0, 750),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript591[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 747),
    MSG_TEXT_NO_BUTTON(0, 751),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript592[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 747),
    MSG_TEXT_NO_BUTTON(0, 752),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript593[23] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 603),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 748),
    MSG_TEXT(0, 749),
    MSG_SET_CANCEL(0, 0),
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript594[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 748),
    MSG_TEXT_NO_BUTTON(0, 750),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript595[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 748),
    MSG_TEXT_NO_BUTTON(0, 751),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript596[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 601),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 748),
    MSG_TEXT_NO_BUTTON(0, 752),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript597[23] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 604),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 739),
    MSG_TEXT(0, 740),
    MSG_SET_CANCEL(0, 0),
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript598[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 602),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 739),
    MSG_TEXT_NO_BUTTON(0, 741),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(2),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript599[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 602),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 739),
    MSG_TEXT_NO_BUTTON(0, 742),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(2),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript600[25] = {
    MSG_BEGIN,
    MSG_SET_CANCEL(1, 602),
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT(0, 739),
    MSG_TEXT_NO_BUTTON(0, 743),
    MSG_SET_CANCEL(0, 0),
    MSG_START_YES_NO(2),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript601[10] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(1),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript602[10] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_ARROWS,
    MSG_HIDE_BUBBLES,
    MSG_START_YES_NO(2),
    MSG_WAIT_YES_NO,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript603[7] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_BUBBLES,
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript604[7] = {
    MSG_SET_CANCEL(0, 0),
    MSG_HIDE_BUBBLES,
    MSG_2E,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript605[17] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_LAKITU),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT_NO_BUTTON_0(735),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_2,
    MSG_HIDE_CHOICES,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript606[22] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_HAMMER_BRO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 756),
    MSG_TEXT(0, 0),
    MSG_TEXT_NO_BUTTON_0(765),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_HIDE_CHOICES,
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript607[13] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_HAMMER_BRO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 768),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript608[13] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_HAMMER_BRO),
    MSG_SHOW_BUBBLE(0, 1),
    MSG_TEXT(0, 767),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript609[18] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, MSG_PORTRAIT_TOAD),
    MSG_SHOW_BUBBLE(0, 0),
    MSG_TEXT_NO_BUTTON_0(850),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_2,
    MSG_HIDE_CHOICES,
    MSG_BRANCH_2(610, 611),
};

s32 menuMessageScript610[1] = {
    MSG_END,
};

s32 menuMessageScript611[2] = {
    MSG_CLOSE_WINDOWS,
    MSG_END,
};

s32 menuMessageScript612[9] = {
    MSG_BEGIN,
    MSG_TEXT_NO_BUTTON_0(851),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_2,
    MSG_HIDE_CHOICES,
    MSG_END,
};

s32 menuMessageScript613[9] = {
    MSG_BEGIN,
    MSG_TEXT_NO_BUTTON_0(852),
    MSG_SHOW_CHOICES,
    MSG_WAIT(3),
    MSG_CHOOSE_2,
    MSG_HIDE_CHOICES,
    MSG_END,
};

s32 menuMessageScript614[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(853),
    MSG_END,
};

s32 menuMessageScript615[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(854),
    MSG_END,
};

s32 menuMessageScript616[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(856),
    MSG_END,
};

s32 menuMessageScript617[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(857),
    MSG_END,
};

s32 menuMessageScript618[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(858),
    MSG_END,
};

s32 menuMessageScript619[7] = {
    MSG_BEGIN,
    MSG_TEXT_NO_BUTTON(0, 859),
    MSG_WAIT(10),
    MSG_END,
};

s32 menuMessageScript620[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(920),
    MSG_END,
};

s32 menuMessageScript621[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(900),
    MSG_END,
};

s32 menuMessageScript622[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(901),
    MSG_END,
};

s32 menuMessageScript623[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(902),
    MSG_END,
};

s32 menuMessageScript624[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(903),
    MSG_END,
};

s32 menuMessageScript625[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(904),
    MSG_END,
};

s32 menuMessageScript626[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(905),
    MSG_END,
};

s32 menuMessageScript627[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(906),
    MSG_END,
};

s32 menuMessageScript628[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(907),
    MSG_END,
};

s32 menuMessageScript629[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(908),
    MSG_END,
};

s32 menuMessageScript630[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(909),
    MSG_END,
};

s32 menuMessageScript631[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(910),
    MSG_END,
};

s32 menuMessageScript632[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(911),
    MSG_END,
};

s32 menuMessageScript633[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(912),
    MSG_END,
};

s32 menuMessageScript634[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(913),
    MSG_END,
};

s32 menuMessageScript635[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(914),
    MSG_END,
};

s32 menuMessageScript636[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(915),
    MSG_END,
};

s32 menuMessageScript637[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(916),
    MSG_END,
};

s32 menuMessageScript638[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(917),
    MSG_END,
};

s32 menuMessageScript639[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(918),
    MSG_END,
};

s32 menuMessageScript640[4] = {
    MSG_BEGIN,
    MSG_SET_TEXT(919),
    MSG_END,
};

void *menuMessageScriptTable[641] = {
    menuMessageScript0, menuMessageScript1, menuMessageScript2, menuMessageScript3, menuMessageScript4, menuMessageScript5,
    menuMessageScript6, menuMessageScript7, menuMessageScript8, menuMessageScript9, menuMessageScript10, menuMessageScript11,
    menuMessageScript12, menuMessageScript13, menuMessageScript14, menuMessageScript15, menuMessageScript16, menuMessageScript17,
    menuMessageScript18, menuMessageScript19, menuMessageScript20, menuMessageScript21, menuMessageScript22, menuMessageScript23,
    menuMessageScript24, menuMessageScript25, menuMessageScript26, menuMessageScript27, menuMessageScript28, menuMessageScript29,
    menuMessageScript30, menuMessageScript31, menuMessageScript32, menuMessageScript33, menuMessageScript34, menuMessageScript35,
    menuMessageScript36, menuMessageScript37, menuMessageScript38, menuMessageScript39, menuMessageScript40, menuMessageScript41,
    menuMessageScript42, menuMessageScript43, menuMessageScript44, menuMessageScript45, menuMessageScript46, menuMessageScript47,
    menuMessageScript48, menuMessageScript49, menuMessageScript50, menuMessageScript51, menuMessageScript52, menuMessageScript53,
    menuMessageScript54, menuMessageScript55, menuMessageScript56, menuMessageScript57, menuMessageScript58, menuMessageScript59,
    menuMessageScript60, menuMessageScript61, menuMessageScript62, menuMessageScript63, menuMessageScript64, menuMessageScript65,
    menuMessageScript66, menuMessageScript67, menuMessageScript68, menuMessageScript69, menuMessageScript70, menuMessageScript71,
    menuMessageScript72, menuMessageScript73, menuMessageScript74, menuMessageScript75, menuMessageScript76, menuMessageScript77,
    menuMessageScript78, menuMessageScript79, menuMessageScript80, menuMessageScript81, menuMessageScript82, menuMessageScript83,
    menuMessageScript84, menuMessageScript85, menuMessageScript86, menuMessageScript87, menuMessageScript88, menuMessageScript89,
    menuMessageScript90, menuMessageScript91, menuMessageScript92, menuMessageScript93, menuMessageScript94, menuMessageScript95,
    menuMessageScript96, menuMessageScript97, menuMessageScript98, menuMessageScript99, menuMessageScript100, menuMessageScript101,
    menuMessageScript102, menuMessageScript103, menuMessageScript104, menuMessageScript105, menuMessageScript106, menuMessageScript107,
    menuMessageScript108, menuMessageScript109, menuMessageScript110, menuMessageScript111, menuMessageScript112, menuMessageScript113,
    menuMessageScript114, menuMessageScript115, menuMessageScript116, menuMessageScript117, menuMessageScript118, menuMessageScript119,
    menuMessageScript120, menuMessageScript121, menuMessageScript122, menuMessageScript123, menuMessageScript124, menuMessageScript125,
    menuMessageScript126, menuMessageScript127, menuMessageScript128, menuMessageScript129, menuMessageScript130, menuMessageScript131,
    menuMessageScript132, menuMessageScript133, menuMessageScript134, menuMessageScript135, menuMessageScript136, menuMessageScript137,
    menuMessageScript138, menuMessageScript139, menuMessageScript140, menuMessageScript141, menuMessageScript142, menuMessageScript143,
    menuMessageScript144, menuMessageScript145, menuMessageScript146, menuMessageScript147, menuMessageScript148, menuMessageScript149,
    menuMessageScript150, menuMessageScript151, menuMessageScript152, menuMessageScript153, menuMessageScript154, menuMessageScript155,
    menuMessageScript156, menuMessageScript157, menuMessageScript158, menuMessageScript159, menuMessageScript160, menuMessageScript161,
    menuMessageScript162, menuMessageScript163, menuMessageScript164, menuMessageScript165, menuMessageScript166, menuMessageScript167,
    menuMessageScript168, menuMessageScript169, menuMessageScript170, menuMessageScript171, menuMessageScript172, menuMessageScript173,
    menuMessageScript174, menuMessageScript175, menuMessageScript176, menuMessageScript177, menuMessageScript178, menuMessageScript179,
    menuMessageScript180, menuMessageScript181, menuMessageScript182, menuMessageScript183, menuMessageScript184, menuMessageScript185,
    menuMessageScript186, menuMessageScript187, menuMessageScript188, menuMessageScript189, menuMessageScript190, menuMessageScript191,
    menuMessageScript192, menuMessageScript193, menuMessageScript194, menuMessageScript195, menuMessageScript196, menuMessageScript197,
    menuMessageScript198, menuMessageScript199, menuMessageScript200, menuMessageScript201, menuMessageScript202, menuMessageScript203,
    menuMessageScript204, menuMessageScript205, menuMessageScript206, menuMessageScript207, menuMessageScript208, menuMessageScript209,
    menuMessageScript210, menuMessageScript211, menuMessageScript212, menuMessageScript213, menuMessageScript214, menuMessageScript215,
    menuMessageScript216, menuMessageScript217, menuMessageScript218, menuMessageScript219, menuMessageScript220, menuMessageScript221,
    menuMessageScript222, menuMessageScript223, menuMessageScript224, menuMessageScript225, menuMessageScript226, menuMessageScript227,
    menuMessageScript228, menuMessageScript229, menuMessageScript230, menuMessageScript231, menuMessageScript232, menuMessageScript233,
    menuMessageScript234, menuMessageScript235, menuMessageScript236, menuMessageScript237, menuMessageScript238, menuMessageScript239,
    menuMessageScript240, menuMessageScript241, menuMessageScript242, menuMessageScript243, menuMessageScript244, menuMessageScript245,
    menuMessageScript246, menuMessageScript247, menuMessageScript248, menuMessageScript249, menuMessageScript250, menuMessageScript251,
    menuMessageScript252, menuMessageScript253, menuMessageScript254, menuMessageScript255, menuMessageScript256, menuMessageScript257,
    menuMessageScript258, menuMessageScript259, menuMessageScript260, menuMessageScript261, menuMessageScript262, menuMessageScript263,
    menuMessageScript264, menuMessageScript265, menuMessageScript266, menuMessageScript267, menuMessageScript268, menuMessageScript269,
    menuMessageScript270, menuMessageScript271, menuMessageScript272, menuMessageScript273, menuMessageScript274, menuMessageScript275,
    menuMessageScript276, menuMessageScript277, menuMessageScript278, menuMessageScript279, menuMessageScript280, menuMessageScript281,
    menuMessageScript282, menuMessageScript283, menuMessageScript284, menuMessageScript285, menuMessageScript286, menuMessageScript287,
    menuMessageScript288, menuMessageScript289, menuMessageScript290, menuMessageScript291, menuMessageScript292, menuMessageScript293,
    menuMessageScript294, menuMessageScript295, menuMessageScript296, menuMessageScript297, menuMessageScript298, menuMessageScript299,
    menuMessageScript300, menuMessageScript301, menuMessageScript302, menuMessageScript303, menuMessageScript304, menuMessageScript305,
    menuMessageScript306, menuMessageScript307, menuMessageScript308, menuMessageScript309, menuMessageScript310, menuMessageScript311,
    menuMessageScript312, menuMessageScript313, menuMessageScript314, menuMessageScript315, menuMessageScript316, menuMessageScript317,
    menuMessageScript318, menuMessageScript319, menuMessageScript320, menuMessageScript321, menuMessageScript322, menuMessageScript323,
    menuMessageScript324, menuMessageScript325, menuMessageScript326, menuMessageScript327, menuMessageScript328, menuMessageScript329,
    menuMessageScript330, menuMessageScript331, menuMessageScript332, menuMessageScript333, menuMessageScript334, menuMessageScript335,
    menuMessageScript336, menuMessageScript337, menuMessageScript338, menuMessageScript339, menuMessageScript340, menuMessageScript341,
    menuMessageScript342, menuMessageScript343, menuMessageScript344, menuMessageScript345, menuMessageScript346, menuMessageScript347,
    menuMessageScript348, menuMessageScript349, menuMessageScript350, menuMessageScript351, menuMessageScript352, menuMessageScript353,
    menuMessageScript354, menuMessageScript355, menuMessageScript356, menuMessageScript357, menuMessageScript358, menuMessageScript359,
    menuMessageScript360, menuMessageScript361, menuMessageScript362, menuMessageScript363, menuMessageScript364, menuMessageScript365,
    menuMessageScript366, menuMessageScript367, menuMessageScript368, menuMessageScript369, menuMessageScript370, menuMessageScript371,
    menuMessageScript372, menuMessageScript373, menuMessageScript374, menuMessageScript375, menuMessageScript376, menuMessageScript377,
    menuMessageScript378, menuMessageScript379, menuMessageScript380, menuMessageScript381, menuMessageScript382, menuMessageScript383,
    menuMessageScript384, menuMessageScript385, menuMessageScript386, menuMessageScript387, menuMessageScript388, menuMessageScript389,
    menuMessageScript390, menuMessageScript391, menuMessageScript392, menuMessageScript393, menuMessageScript394, menuMessageScript395,
    menuMessageScript396, menuMessageScript397, menuMessageScript398, menuMessageScript399, menuMessageScript400, menuMessageScript401,
    menuMessageScript402, menuMessageScript403, menuMessageScript404, menuMessageScript405, menuMessageScript406, menuMessageScript407,
    menuMessageScript408, menuMessageScript409, menuMessageScript410, menuMessageScript411, menuMessageScript412, menuMessageScript413,
    menuMessageScript414, menuMessageScript415, menuMessageScript416, menuMessageScript417, menuMessageScript418, menuMessageScript419,
    menuMessageScript420, menuMessageScript421, menuMessageScript422, menuMessageScript423, menuMessageScript424, menuMessageScript425,
    menuMessageScript426, menuMessageScript427, menuMessageScript428, menuMessageScript429, menuMessageScript430, menuMessageScript431,
    menuMessageScript432, menuMessageScript433, menuMessageScript434, menuMessageScript435, menuMessageScript436, menuMessageScript437,
    menuMessageScript438, menuMessageScript439, menuMessageScript440, menuMessageScript441, menuMessageScript442, menuMessageScript443,
    menuMessageScript444, menuMessageScript445, menuMessageScript446, menuMessageScript447, menuMessageScript448, menuMessageScript449,
    menuMessageScript450, menuMessageScript451, menuMessageScript452, menuMessageScript453, menuMessageScript454, menuMessageScript455,
    menuMessageScript456, menuMessageScript457, menuMessageScript458, menuMessageScript459, menuMessageScript460, menuMessageScript461,
    menuMessageScript462, menuMessageScript463, menuMessageScript464, menuMessageScript465, menuMessageScript466, menuMessageScript467,
    menuMessageScript468, menuMessageScript469, menuMessageScript470, menuMessageScript471, menuMessageScript472, menuMessageScript473,
    menuMessageScript474, menuMessageScript475, menuMessageScript476, menuMessageScript477, menuMessageScript478, menuMessageScript479,
    menuMessageScript480, menuMessageScript481, menuMessageScript482, menuMessageScript483, menuMessageScript484, menuMessageScript485,
    menuMessageScript486, menuMessageScript487, menuMessageScript488, menuMessageScript489, menuMessageScript490, menuMessageScript491,
    menuMessageScript492, menuMessageScript493, menuMessageScript494, menuMessageScript495, menuMessageScript496, menuMessageScript497,
    menuMessageScript498, menuMessageScript499, menuMessageScript500, menuMessageScript501, menuMessageScript502, menuMessageScript503,
    menuMessageScript504, menuMessageScript505, menuMessageScript506, menuMessageScript507, menuMessageScript508, menuMessageScript509,
    menuMessageScript510, menuMessageScript511, menuMessageScript512, menuMessageScript513, menuMessageScript514, menuMessageScript515,
    menuMessageScript516, menuMessageScript517, menuMessageScript518, menuMessageScript519, menuMessageScript520, menuMessageScript521,
    menuMessageScript522, menuMessageScript523, menuMessageScript524, menuMessageScript525, menuMessageScript526, menuMessageScript527,
    menuMessageScript528, menuMessageScript529, menuMessageScript530, menuMessageScript531, menuMessageScript532, menuMessageScript533,
    menuMessageScript534, menuMessageScript535, menuMessageScript536, menuMessageScript537, menuMessageScript538, menuMessageScript539,
    menuMessageScript540, menuMessageScript541, menuMessageScript542, menuMessageScript543, menuMessageScript544, menuMessageScript545,
    menuMessageScript546, menuMessageScript547, menuMessageScript548, menuMessageScript549, menuMessageScript550, menuMessageScript551,
    menuMessageScript552, menuMessageScript553, menuMessageScript554, menuMessageScript555, menuMessageScript556, menuMessageScript557,
    menuMessageScript558, menuMessageScript559, menuMessageScript560, menuMessageScript561, menuMessageScript562, menuMessageScript563,
    menuMessageScript564, menuMessageScript565, menuMessageScript566, menuMessageScript567, menuMessageScript568, menuMessageScript569,
    menuMessageScript570, menuMessageScript571, menuMessageScript572, menuMessageScript573, menuMessageScript574, menuMessageScript575,
    menuMessageScript576, menuMessageScript577, menuMessageScript578, menuMessageScript579, menuMessageScript580, menuMessageScript581,
    menuMessageScript582, menuMessageScript583, menuMessageScript584, menuMessageScript585, menuMessageScript586, menuMessageScript587,
    menuMessageScript588, menuMessageScript589, menuMessageScript590, menuMessageScript591, menuMessageScript592, menuMessageScript593,
    menuMessageScript594, menuMessageScript595, menuMessageScript596, menuMessageScript597, menuMessageScript598, menuMessageScript599,
    menuMessageScript600, menuMessageScript601, menuMessageScript602, menuMessageScript603, menuMessageScript604, menuMessageScript605,
    menuMessageScript606, menuMessageScript607, menuMessageScript608, menuMessageScript609, menuMessageScript610, menuMessageScript611,
    menuMessageScript612, menuMessageScript613, menuMessageScript614, menuMessageScript615, menuMessageScript616, menuMessageScript617,
    menuMessageScript618, menuMessageScript619, menuMessageScript620, menuMessageScript621, menuMessageScript622, menuMessageScript623,
    menuMessageScript624, menuMessageScript625, menuMessageScript626, menuMessageScript627, menuMessageScript628, menuMessageScript629,
    menuMessageScript630, menuMessageScript631, menuMessageScript632, menuMessageScript633, menuMessageScript634, menuMessageScript635,
    menuMessageScript636, menuMessageScript637, menuMessageScript638, menuMessageScript639, menuMessageScript640,
};

u16 menuMessageFontGlyphWidths[8] = {
    0x0012, 9, 0x0012, 0x0012, 0x002E, 0x002E, 0x0168, 0x0168,
};

u16 lbl_2_data_1F3B0[24] = {
    0x4000, 0x1000, 0x8000, 0x2000, 0x0101, 0x0100, 0, 0xFF00,
    0xFFFF, 0, 0xFF00, 0, 0xFFFF, 0xFF00, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

u32 lbl_2_data_1F3E0[2] = {
    0x46, 0xBE,
};

u32 lbl_2_data_1F3E8[2] = {
    0x23, 0x115,
};
extern u8 menuFxVolumes[];

void *memcpy(void *destination, const void *source, u32 size);
void *_OSAllocFromHeap(s32 alignment, s32 size);
void freeMemoryBlock(void *block);

extern u8 menuActorScale[];
extern MatchFileDescriptor challengeMapTexturesFileDescriptorChallengeScript;
extern u8 challengeCaptainCharIDs[];
extern MatchFileDescriptor menuFontFileDescriptor;
extern MatchFileDescriptor ChallengeTexFiles[7];
extern MatchFileDescriptor stadiumPreviewsFileDescriptor;
extern MatchFileDescriptor menuBarsFileDescriptor;
extern u32 g_MemoryStack[];

void startMemoryCardTask(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void setMemoryStackRange(s32 lo, s32 hi);
void freeUIContainer(s32 id);
s32 loadUIContainer(void *arg0, s32 arg1);
void removeGraphicsElementFromScene(void *node);
void addGraphicsElementToScene(void *node, const void *descriptors);
void challenge_buildRecruitMask(void);

static inline ChallengeTrackingStruct *getChallengeRecord(s32 index) {
    return &challengeState->characters[index];
}

static inline void backupScoutFlags(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *record = getChallengeRecord(i);
        record->savedScoutFlagsAchieved = record->scoutFlagsAchieved;
    }
}

static inline void backupMissionRecords(void) {
    s32 i;
    s32 j;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *record = getChallengeRecord(i);
        for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
            record->saveFileMissionTracker[j].starMissionStatus = record->inGameMissionTracker[j].starMissionStatus;
            record->saveFileMissionTracker[j].shownOnPauseMenu = record->inGameMissionTracker[j].shownOnPauseMenu;
        }
    }
}

static inline void reloadMenuScript(void) {
    memcpy(menuMessageScriptBuffer, menuMessageScriptTable[menuWork->messageScriptID], sizeof(menuMessageScriptBuffer));
    menuWork->messagePc = menuMessageScriptBuffer;
}

static inline void cancelMenuScript(void) {
    menuWork->messageCancelled = TRUE;
    menuWork->messageScriptID = menuWork->cancelScriptID;
    reloadMenuScript();
}

static inline void waitMenuScript(s32 waitOpcode) {
    menuWork->messageSavedOpcode = menuWork->messagePc[0];
    menuWork->messagePc[0] = waitOpcode;
}

static inline void hideWindowTexts(void) {
    HIDE_GROUP(MAP_GROUP_CHOICES) = TRUE;
    HIDE_GROUP(MAP_GROUP_WINDOW_0_TEXT) = TRUE;
    HIDE_GROUP(MAP_GROUP_WINDOW_1_TEXT) = TRUE;
}

static inline void openScriptWindow(s32 window, s32 value, s32 waitOpcode) {
    menuWork->windowTextIDs[window] = value;
    if (window == 0) {
        SHOW_GROUP(MAP_GROUP_WINDOW_0_TEXT) = TRUE;
    } else {
        SHOW_GROUP(MAP_GROUP_WINDOW_1_TEXT) = TRUE;
    }
    menuWork->nextPageArrowShown[window] = 0;
    menuWork->activeWindow = window;
    waitMenuScript(waitOpcode);
}

void *memset(void *destination, s32 value, u32 size);

void menuMessage_init(u8 arg0) {
    memset(menuWork->numberFonts, 0, 0x1E90);
    menuWork->textBank = arg0;
    initNumberFonts();
}

u32 menuMessage_getString(s32 idx, u16 mode) {
    TextBank *bank;

    if (mode == 0) {
        bank = screenTextArray.textBanks[menuWork->textBank];
        return (u32)bank->strings[idx];
    } else {
        bank = screenTextArray.textBanks[menuWork->textBank];
        return (u32)bank->strings[idx];
    }
}

u16 menuMessage_getStringWidth(s32 index, u16 font) {
    u16 width = 0;
    u16 glyph;
    u16 *text;
    u16 advance;

    text = (u16 *)menuMessage_getString(index, font);
    for (;;) {
        glyph = *text++;
        if (glyph & 0x4000) {
            switch (glyph & 0x3FFF) {
            case 2:
                width += menuMessageFontGlyphWidths[font] / 2;
                break;
            case 3:
                width += menuMessageFontGlyphWidths[font];
                break;
            default:
                return (u16)width;
            }
        } else {
            if (glyph & 0x8000) {
                advance = menuMessageFontGlyphWidths[font];
            } else {
                advance = menuMessageFontGlyphWidths[font] / 2;
            }
            width += advance;
        }
    }
}

u16 glyphTextWidthForFont(u16 *text, u16 font) {
    u16 glyph;
    u16 advance;
    u16 width = 0;

    for (;;) {
        glyph = *text++;
        if (glyph & 0x4000) {
            switch (glyph & 0x3FFF) {
            case 2:
                width += menuMessageFontGlyphWidths[font] / 2;
                break;
            case 3:
                width += menuMessageFontGlyphWidths[font];
                break;
            default:
                return (u16)width;
            }
        } else {
            if (glyph & 0x8000) {
                advance = menuMessageFontGlyphWidths[font];
            } else {
                advance = menuMessageFontGlyphWidths[font] / 2;
            }
            width += advance;
        }
    }
}

void fn_2_513E4(void) {
    return;
}

void fn_2_513E0(void) {
    return;
}

void fn_2_513DC(void) {
    return;
}

void fn_2_5135C(u8 *arg0, s32 idx) {
    s32 n;

    n = *(u16 *)(arg0 + 0x10);
    if (n % lbl_2_data_1F3B0[idx] != 1) {
        return;
    }
    lbl_2_bss_55F0[idx] = lbl_2_data_1F3E0[idx];
    lbl_2_bss_55F8[idx] = lbl_2_data_1F3E8[idx];
    lbl_2_bss_55E8[idx] = menuWork->_1954AC[idx];
}

void menuMessage_countGlyphs(s32 idx) {
    u16 *p = menuWork->_1954AC[idx];
    u16 c;

    for (;;) {
        c = *p++;
        if (c & 0x4000) {
            switch (c & 0x3FFF) {
            case 0:
                return;
            case 1:
            case 2:
            case 3:
            case 5:
                break;
            }
            menuWork->glyphCounts[idx]++;
        } else {
            menuWork->glyphCounts[idx]++;
        }
    }
}

// .text:0x000512B8 size:0x8
u32 fn_2_512B8(void) {
    return 0;
}

// .text:0x000512B4 size:0x4
void fn_2_512B4(void) {
}

// .text:0x00051190 size:0x124
void fn_2_51190(u32 arg0, u32 arg1) {
    s32 i;

    menuWork->_196FE0 = 1;
    menuWork->_196FE4 = 1;
    for (i = 0; i < 0xA8; i++) {
        menuWork->_196FE8[i] = 0;
    }
    menuWork->windowTextIDs[0] = arg0;
    menuWork->_196F30 = arg1;
    menuWork->_196FCA[0] = 0;
    menuWork->nextPageArrowShown[0] = 0;
    menuWork->enableWindow[0] = 0;
}

// .text:0x0005118C size:0x4
void fn_2_5118C(void) {
}

// .text:0x000510A8 size:0xE4
void menuMessage_clearComposeBuffers(void) {
    s32 i;

    menuMessageComposeLengths[1] = 0;
    menuMessageComposeLengths[0] = 0;
    menuWork->_196FCA[1] = 1;
    menuWork->_196FCA[0] = 1;
    for (i = 0; i < 0x100; i++) {
        menuMessageComposeBuffers[0][i] = 0;
        menuMessageComposeBuffers[1][i] = 0;
    }
}

// .text:0x00050FC8 size:0xE0
void menuMessage_clearComposeBuffer(s32 idx) {
    s32 i;

    menuMessageComposeLengths[idx] = 0;
    menuWork->_196FCA[idx] = 1;
    for (i = 0; i < 0x100; i++) {
        menuMessageComposeBuffers[idx][i] = 0;
    }
}

// .text:0x00050F20 size:0xA8
void menuMessage_appendString(s32 idx, s32 sel, u16 *p) {
    u16 **table = screenTextArray.textBanks[menuWork->textBank]->strings;
    u16 c;

    if (menuMessageComposeLengths[idx] != 0) {
        menuMessageComposeLengths[idx]--;
    }
    p = sel == -1 ? p : table[sel];
    do {
        c = *p++;
        menuMessageComposeBuffers[idx][menuMessageComposeLengths[idx]] = c;
        menuMessageComposeLengths[idx]++;
        if (menuMessageComposeLengths[idx] == 0x100) {
            return;
        }
    } while (!(c & 0x4000) || (c & 0x3FFF));
}

// .text:0x00050E5C size:0xC4
void menuMessage_clearNumberBuffer(s32 idx) {
    s32 i;

    menuMessageNumberLengths[idx] = 0;
    for (i = 0; i < 0x100; i++) {
        menuMessageNumberBuffers[idx][i] = 0;
    }
}

// .text:0x00050DB4 size:0xA8
void menuMessage_appendToNumberBuffer(s32 idx, s32 sel, u16 *p) {
    u16 **table = screenTextArray.textBanks[menuWork->textBank]->strings;
    u16 *src;
    u16 c;

    if (menuMessageNumberLengths[idx] != 0) {
        menuMessageNumberLengths[idx]--;
    }
    src = sel == -1 ? p : table[sel];
    do {
        c = *src++;
        menuMessageNumberBuffers[idx][menuMessageNumberLengths[idx]] = c;
        menuMessageNumberLengths[idx]++;
        if (menuMessageNumberLengths[idx] == 0x100) {
            return;
        }
    } while (!(c & 0x4000) || (c & 0x3FFF));
}

// .text:0x00050D40 size:0x74
void menuMessage_appendNumberBuffer(s32 idx) {
    u16 *src;
    u16 c;

    if (menuMessageComposeLengths[idx] != 0) {
        menuMessageComposeLengths[idx]--;
    }
    src = menuMessageNumberBuffers[idx];
    do {
        c = *src++;
        menuMessageComposeBuffers[idx][menuMessageComposeLengths[idx]] = c;
        menuMessageComposeLengths[idx]++;
        if (menuMessageComposeLengths[idx] == 0x100) {
            return;
        }
    } while (!(c & 0x4000) || (c & 0x3FFF));
}

// .text:0x00050CC0 size:0x80
void menuMessage_start(s16 arg0) {
    DrawingSceneStruct *task;

    menuWork->messageScriptID = arg0;
    menuWork->_196FCA[1] = 0;
    menuWork->_196FCA[0] = 0;
    menuWork->enableWindow[1] = 0;
    menuWork->enableWindow[0] = 0;
    task = insertSceneTask(menuMessage_runTask, 4);
    ((ChallengeTask *)task)->phase = 0;
}

// .text:0x00050BF4 size:0xCC
void menuMessage_reload(s16 arg0) {
    menuWork->_196FD4 = 0;
    menuWork->_196FD2 = 0;
    menuWork->messageScriptID = arg0;
    menuWork->_196FCA[1] = 0;
    menuWork->_196FCA[0] = 0;
    menuWork->enableWindow[1] = 0;
    menuWork->enableWindow[0] = 0;
    reloadMenuScript();
    menuMessage_step();
}

// .text:0x00050B0C size:0xE8
void menuMessage_setScript(s16 arg0, s16 arg1) {
    menuWork->_196FD4 = 0;
    menuWork->_196FD2 = 0;
    menuWork->messageScriptID = arg0;
    menuWork->_196F30 = menuWork->_196F34 = arg1;
    menuWork->_196FCA[1] = 0;
    menuWork->_196FCA[0] = 0;
    menuWork->enableWindow[1] = 0;
    menuWork->enableWindow[0] = 0;
    reloadMenuScript();
    menuMessage_step();
}

// .text:0x000509A4 size:0x168
void menuMessage_runTask(void) {
    DrawingSceneStruct *task = currentDrawingItem;
    s16 result;

    switch (((ChallengeTask *)task)->phase) {
    case 0:
        menuWork->_196FD4 = 0;
        menuWork->_196FD2 = 0;
        reloadMenuScript();
        (((ChallengeTask *)task)->phase)++;
    case 1:
        result = menuMessage_step();
        if (result != 0) {
            switch (result) {
            case 1:
                currentDrawingItem->currentDrawingItem->state = 1;
                removeCurrentDrawingItem();
                break;
            default:
                currentDrawingItem->currentDrawingItem->state = 1;
                removeCurrentDrawingItem();
                break;
            }
            ((ChallengeTask *)task)->phase = 0;
        }
        break;
    case 2:
        break;
    }
    if (menuWork->skipEvent == 1) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ((ChallengeTask *)task)->phase = 0;
    }
}

// .text:0x00050898 size:0x10C
void fn_2_50898(u32 arg0) {
    s32 i;

    menuWork->windowTextIDs[0] = arg0;
    menuWork->_196FE0 = 1;
    menuWork->_196FE4 = 1;
    for (i = 0; i < 0xA8; i++) {
        menuWork->_196FE8[i] = 0;
    }
    menuWork->_196FD2 = 1;
    menuWork->_196F30 = 1;
    menuWork->nextPageArrowShown[0] = 0;
}

// .text:0x0004EB9C size:0x1CFC mapped:0x8068DC30
s16 menuMessage_step(void) {
    DrawingSceneStruct *task = currentDrawingItem;
    DrawingSceneStruct *child;
    s32 textHandles[2];
    s32 idx;
    s32 val;
    s32 key;
    BOOL confirmed;
    s32 flags;
    u16 *text;

    if (menuWork->messageDelay != 0) {
        menuWork->messageDelay--;
        return 0;
    }
    textHandles[0] = menuWork->textHandles[0];
    textHandles[1] = menuWork->textHandles[1];
    for (;;) {
        switch (menuWork->messagePc[0]) {
        case MSG_OP_BEGIN:
            menuWork->choice = 0;
            menuWork->nextPageArrowShown[1] = 0;
            menuWork->nextPageArrowShown[0] = 0;
            menuWork->cancelScriptID = 0;
            menuWork->messageCancelled = FALSE;
            menuWork->messagePc++;
            continue;
        case MSG_OP_END:
            menuWork->messageCancelled = FALSE;
            return 1;
        case MSG_OP_TEXT:
            openScriptWindow(menuWork->messagePc[1], menuWork->messagePc[2], MSG_OP_WAIT_TYPING);
            break;
        case MSG_OP_TEXT_NO_BUTTON:
            openScriptWindow(menuWork->messagePc[1], menuWork->messagePc[2], MSG_OP_WAIT_TEXT_NO_BUTTON);
            break;
        case MSG_OP_SET_TEXT:
            menuWork->windowTextIDs[0] = menuWork->messagePc[1];
            SHOW_GROUP(MAP_GROUP_WINDOW_0_TEXT) = 1;
            menuWork->nextPageArrowShown[0] = 0;
            menuWork->messagePc += 2;
            continue;
        case MSG_OP_TEXT_NO_BUTTON_0:
            idx = 0;
            menuWork->windowTextIDs[idx] = menuWork->messagePc[1];
            if (idx == 0) {
                SHOW_GROUP(MAP_GROUP_WINDOW_0_TEXT) = TRUE;
            } else {
                SHOW_GROUP(MAP_GROUP_WINDOW_1_TEXT) = TRUE;
            }
            menuWork->nextPageArrowShown[idx] = 0;
            menuWork->activeWindow = idx;
            waitMenuScript(MSG_OP_WAIT_TEXT_NO_BUTTON_0);
            break;
        case MSG_OP_WAIT_TYPING:
            if (screenTextArray.blocks[textHandles[menuWork->activeWindow]].doneTyping == 1) {
                menuWork->messagePc[0] = MSG_OP_WAIT_BUTTON;
            } else if ((g_PadInput[menuWork->activePort].trg & PAD_BUTTON_START) && menuWork->messageCanCancel == 1) {
                cancelMenuScript();
            }
            break;
        case MSG_OP_WAIT_TEXT_NO_BUTTON:
            if (screenTextArray.blocks[textHandles[menuWork->activeWindow]].doneTyping == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 3;
            } else if ((g_PadInput[menuWork->activePort].trg & PAD_BUTTON_START) && menuWork->messageCanCancel == 1) {
                cancelMenuScript();
            }
            break;
        case MSG_OP_WAIT_TEXT_NO_BUTTON_0:
            if (screenTextArray.blocks[textHandles[menuWork->activeWindow]].doneTyping == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 2;
            } else if ((g_PadInput[menuWork->activePort].trg & PAD_BUTTON_START) && menuWork->messageCanCancel == 1) {
                cancelMenuScript();
            }
            break;
        case MSG_OP_WAIT_BUTTON:
            idx = menuWork->activeWindow;
            menuWork->nextPageArrowShown[idx] = 1;
            if (g_PadInput[menuWork->activePort].trg & PAD_BUTTON_A) {
                menuWork->_196FCA[1] = 0;
                menuWork->_196FCA[0] = 0;
                menuWork->nextPageArrowShown[idx] = 0;
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 3;
            } else if ((g_PadInput[menuWork->activePort].trg & PAD_BUTTON_START) && menuWork->messageCanCancel == 1) {
                cancelMenuScript();
            }
            break;
        case MSG_OP_CHOOSE_2:
            menuWork->choosing = TRUE;
            confirmed = FALSE;
            if (g_PadInput[menuWork->activePort].rep & PAD_BUTTON_UP) {
                menuWork->choice = (menuWork->choice + 1) % 2;
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            } else if (g_PadInput[menuWork->activePort].rep & PAD_BUTTON_DOWN) {
                menuWork->choice = (menuWork->choice + 1) % 2;
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            }
            if (g_PadInput[menuWork->activePort].trg & PAD_BUTTON_A) {
                sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
                confirmed = TRUE;
            } else if (g_PadInput[menuWork->activePort].trg & PAD_BUTTON_B) {
                if (menuWork->choice == 0) {
                    menuWork->choice = 1;
                } else {
                    confirmed = TRUE;
                }
                sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            }
            if (confirmed) {
                menuWork->_196FCA[1] = 0;
                menuWork->_196FCA[0] = 0;
                menuWork->choosing = FALSE;
                menuWork->messagePc++;
            }
            break;
        case MSG_OP_CHOOSE_3:
            menuWork->choosing = TRUE;
            confirmed = FALSE;
            if (g_PadInput[menuWork->activePort].rep & PAD_BUTTON_UP) {
                menuWork->choice = (menuWork->choice + 2) % 3;
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            } else if (g_PadInput[menuWork->activePort].rep & PAD_BUTTON_DOWN) {
                menuWork->choice = (menuWork->choice + 1) % 3;
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            }
            if (g_PadInput[menuWork->activePort].trg & PAD_BUTTON_A) {
                sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
                confirmed = TRUE;
            } else if (g_PadInput[menuWork->activePort].trg & PAD_BUTTON_B) {
                if (menuWork->choice == 0 || menuWork->choice == 1) {
                    menuWork->choice = 2;
                } else {
                    confirmed = TRUE;
                }
                sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            }
            if (confirmed) {
                menuWork->_196FCA[1] = 0;
                menuWork->_196FCA[0] = 0;
                menuWork->choosing = FALSE;
                menuWork->messagePc++;
            }
            break;
        case MSG_OP_WAIT:
            menuWork->messageDelay = menuWork->messagePc[1];
            menuWork->messagePc += 2;
            break;
        case MSG_OP_WAIT_COUNTER:
            if (menuWork->messageWaitCounter-- == 0) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
            }
            break;
        case MSG_OP_WAIT_TASK:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
            }
            break;
        case MSG_OP_CLEAR_BUFFERS:
            menuMessage_clearComposeBuffers();
            menuWork->messagePc++;
            continue;
        case MSG_OP_CLEAR_BUFFER:
            val = menuWork->messagePc[1];
            menuMessage_clearComposeBuffer(val);
            menuWork->messagePc += 2;
            continue;
        case MSG_OP_APPEND_STRING:
            menuMessage_appendString(menuWork->messagePc[1], menuWork->messagePc[2], NULL);
            menuWork->messagePc += 3;
            continue;
        case MSG_OP_05:
            menuWork->_196F30 = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_APPEND_STRING_VAR:
            idx = menuWork->messagePc[1];
            menuMessage_appendString(idx, menuWork->messagePc[2] + menuWork->messageVariables[menuWork->messagePc[3]], NULL);
            menuWork->messagePc += 4;
            continue;
        case MSG_OP_APPEND_STRING_SUM:
            menuMessage_appendString(menuWork->messagePc[1], menuWork->messagePc[2] + menuWork->messagePc[3], NULL);
            menuWork->messagePc += 4;
            continue;
        case MSG_OP_NOP:
            menuWork->messagePc += 4;
            continue;
        case MSG_OP_OPEN_WINDOWS:
            child = insertSceneTask(menuMessage_openWindowsTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            menuWork->enableWindow[0] = menuWork->messagePc[1];
            menuWork->enableWindow[1] = menuWork->messagePc[2];
            menuWork->portrait = menuWork->messagePc[3];
            task->state = 0;
            waitMenuScript(MSG_OP_WAIT_OPEN);
            continue;
        case MSG_OP_WAIT_OPEN:
            if (task->state == 1) {
                if (menuWork->enableWindow[0] == 1) {
                    menuWork->windowVisible[0] = TRUE;
                }
                if (menuWork->enableWindow[1] == 1) {
                    menuWork->windowVisible[1] = TRUE;
                }
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 4;
            }
            break;
        case MSG_OP_SHOW_BUBBLE:
            child = insertSceneTask(menuMessage_showBubblesTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            ((ChallengeTask *)child)->bubbleStart[1] = 0;
            ((ChallengeTask *)child)->bubbleStart[0] = 0;
            if (menuWork->messagePc[1] == 0) {
                menuWork->bubbleShown[0] = 1;
                menuWork->bubbleKind[0] = menuWork->messagePc[2];
                ((ChallengeTask *)child)->bubbleStart[0] = 1;
            } else if (menuWork->messagePc[1] == 1) {
                menuWork->bubbleShown[1] = 1;
                menuWork->bubbleKind[1] = menuWork->messagePc[2];
                ((ChallengeTask *)child)->bubbleStart[1] = 1;
            }
            task->state = 0;
            waitMenuScript(MSG_OP_WAIT_BUBBLE);
            continue;
        case MSG_OP_WAIT_BUBBLE:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 3;
            }
            break;
        case MSG_OP_CLOSE_WINDOWS:
            if (menuWork->enableWindow[0] == 1) {
                menuWork->windowVisible[0] = FALSE;
            }
            if (menuWork->enableWindow[1] == 1) {
                menuWork->windowVisible[1] = FALSE;
            }
            hideWindowTexts();
            child = insertSceneTask(menuMessage_closeWindowsTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            task->state = 0;
            waitMenuScript(MSG_OP_WAIT_CLOSE);
            continue;
        case MSG_OP_WAIT_CLOSE:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc++;
            }
            break;
        case MSG_OP_SHOW_CHOICES:
            SHOW_GROUP(MAP_GROUP_CHOICES) = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_HIDE_CHOICES:
            HIDE_GROUP(MAP_GROUP_CHOICES) = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_SHOW_TEXT_CHOICE_CURSOR:
            SHOW_GROUP(MAP_GROUP_TEXT_CHOICE_CURSOR) = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_HIDE_TEXT_CHOICE_CURSOR:
            HIDE_GROUP(MAP_GROUP_TEXT_CHOICE_CURSOR) = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_RESTART:
            reloadMenuScript();
            break;
        case MSG_OP_JUMP:
            menuWork->messageScriptID = menuWork->messagePc[1];
            reloadMenuScript();
            break;
        case MSG_OP_JUMP_IF_FIRST:
            if (menuWork->choice == 0) {
                menuWork->messageScriptID = menuWork->messagePc[1];
                reloadMenuScript();
            } else {
                menuWork->messagePc += 2;
            }
            break;
        case MSG_OP_APPEND_NUMBER:
            idx = menuWork->messagePc[1];
            key = menuWork->messagePc[2];
            flags = menuWork->messagePc[3];
            menuMessage_clearNumberBuffer(idx);
            val = menuWork->messageVariables[key];
            text = _OSAllocFromHeap(0x10, 0xC);
            formatNumberGlyphs(text, val, flags, 4, 1);
            menuMessage_appendToNumberBuffer(idx, -1, text);
            menuMessage_appendNumberBuffer(idx);
            if (text != NULL) {
                freeMemoryBlock(text);
            }
            menuWork->messagePc += 4;
            continue;
        case MSG_OP_START_YES_NO:
            menuWork->yesNoStyle = menuWork->messagePc[1];
            menuWork->yesNoKind = yesNoPromptKinds[menuWork->yesNoStyle];
            menuWork->yesNoFirstAnswer = 0;
            child = insertSceneTask(menuMessage_yesNoTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            task->state = 0;
            menuWork->messagePc += 2;
            continue;
        case MSG_OP_WAIT_YES_NO:
            if (task->state != 0) {
                menuWork->messagePc++;
            }
            break;
        case MSG_OP_BRANCH_YES_NO:
            if (task->state == 1) {
                menuWork->messageScriptID = menuWork->messagePc[1];
                reloadMenuScript();
            } else if (task->state == 2 || task->state == 3) {
                menuWork->messageScriptID = menuWork->messagePc[2];
                reloadMenuScript();
            }
            break;
        case MSG_OP_BRANCH_2:
            if (menuWork->choice == 0) {
                menuWork->messageScriptID = menuWork->messagePc[1];
                reloadMenuScript();
            } else {
                menuWork->messageScriptID = menuWork->messagePc[2];
                reloadMenuScript();
            }
            break;
        case MSG_OP_BRANCH_3:
            if (menuWork->choice == 0) {
                menuWork->messageScriptID = menuWork->messagePc[1];
                reloadMenuScript();
            } else if (menuWork->choice == 1) {
                menuWork->messageScriptID = menuWork->messagePc[2];
                reloadMenuScript();
            } else {
                menuWork->messageScriptID = menuWork->messagePc[3];
                reloadMenuScript();
            }
            break;
        case MSG_OP_HIDE_BUBBLE:
            val = menuWork->messagePc[1];
            child = insertSceneTask(menuMessage_hideBubblesTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            ((ChallengeTask *)child)->arg = val;
            task->state = 0;
            hideWindowTexts();
            waitMenuScript(MSG_OP_WAIT_HIDE_BUBBLE);
            continue;
        case MSG_OP_WAIT_HIDE_BUBBLE:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 2;
            }
            break;
        case MSG_OP_HIDE_BUBBLES:
            child = insertSceneTask(menuMessage_hideBubblesTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            ((ChallengeTask *)child)->arg = 2;
            task->state = 0;
            hideWindowTexts();
            waitMenuScript(MSG_OP_WAIT_HIDE_BUBBLES);
            continue;
        case MSG_OP_WAIT_HIDE_BUBBLES:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc++;
            }
            break;
        case MSG_OP_HIDE_PORTRAIT:
            child = insertSceneTask(menuMessage_hidePortraitTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            ((ChallengeTask *)child)->arg = 0;
            task->state = 0;
            hideWindowTexts();
            waitMenuScript(MSG_OP_WAIT_HIDE_PORTRAIT);
            continue;
        case MSG_OP_WAIT_HIDE_PORTRAIT:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc++;
            }
            break;
        case MSG_OP_SHOW_PORTRAIT:
            menuWork->portrait = menuWork->messagePc[1];
            child = insertSceneTask(menuMessage_showPortraitTask, 2);
            ((ChallengeTask *)child)->phase = 0;
            ((ChallengeTask *)child)->arg = 0;
            task->state = 0;
            hideWindowTexts();
            waitMenuScript(MSG_OP_WAIT_SHOW_PORTRAIT);
            continue;
        case MSG_OP_WAIT_SHOW_PORTRAIT:
            if (task->state == 1) {
                menuWork->messagePc[0] = menuWork->messageSavedOpcode;
                menuWork->messagePc += 2;
            }
            break;
        case MSG_OP_2E:
            menuWork->yesNoAnswer = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_SET_CANCEL:
            menuWork->messageCanCancel = menuWork->messagePc[1];
            if (menuWork->messageCanCancel == 1) {
                menuWork->cancelScriptID = menuWork->messagePc[2];
            }
            menuWork->messagePc += 3;
            continue;
        case MSG_OP_SHOW_ARROW_0:
            menuWork->nextPageArrowShown[0] = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_HIDE_ARROW_0:
            menuWork->nextPageArrowShown[0] = 0;
            menuWork->messagePc++;
            continue;
        case MSG_OP_SHOW_ARROW_1:
            menuWork->nextPageArrowShown[1] = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_SHOW_ARROW_1_2:
            menuWork->nextPageArrowShown[1] = 1;
            menuWork->messagePc++;
            continue;
        case MSG_OP_HIDE_ARROWS:
            menuWork->nextPageArrowShown[0] = 0;
            menuWork->nextPageArrowShown[1] = 0;
            menuWork->messagePc++;
            continue;
        }
        return 0;
    }
}

// .text:0x0004EB64 size:0x38 mapped:0x8068DBF8
BOOL loadChallengeMapTextures(void) {
    return loadUIContainer(&challengeMapTexturesFileDescriptorChallengeScript, 0x8) != 0;
}

// .text:0x0004EB2C size:0x38 mapped:0x8068DBC0
BOOL loadMenuBars(void) {
    return loadUIContainer(&menuBarsFileDescriptor, 0x15) != 0;
}

// .text:0x0004EAF4 size:0x38 mapped:0x8068DB88
BOOL loadStadiumPreviews(void) {
    return loadUIContainer(&stadiumPreviewsFileDescriptor, 0xC) != 0;
}

// .text:0x0004EABC size:0x38 mapped:0x8068DB50
BOOL loadChallengeTextures(void) {
    return loadUIContainer(ChallengeTexFiles, 0x17) != 0;
}

// .text:0x0004E9A8 size:0x114 mapped:0x8068DA3C
// ChallengeTexFiles[1 + captain], the captain's artwork. The code reaches the table from menuActorScale, 0x3C4 bytes
// before it in the same data section; using the table's own name gives other code.
#define ARTWORK_FILE(captain) (scale + (0x3C4 + sizeof(MatchFileDescriptor) * (1 + (captain))))
BOOL loadChallengeCaptainFiles(void) {
    u8 *scale = menuActorScale;

    switch (challengeState->captain) {
        case CHALLENGE_CAPTAIN_MARIO:
            if (loadUIContainer(ARTWORK_FILE(CHALLENGE_CAPTAIN_MARIO), 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_PEACH:
            if (loadUIContainer(ARTWORK_FILE(CHALLENGE_CAPTAIN_PEACH), 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_WARIO:
            if (loadUIContainer(ARTWORK_FILE(CHALLENGE_CAPTAIN_WARIO), 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_DK:
            if (loadUIContainer(ARTWORK_FILE(CHALLENGE_CAPTAIN_DK), 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_YOSHI:
            if (loadUIContainer(ARTWORK_FILE(CHALLENGE_CAPTAIN_YOSHI), 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_BOWSER:
            if (loadUIContainer(ARTWORK_FILE(CHALLENGE_CAPTAIN_BOWSER), 0x18) == 0) {
                return FALSE;
            }
            break;
        default:
            break;
    }
    return TRUE;
}

// .text:0x0004E970 size:0x38 mapped:0x8068DA04
BOOL loadMenuFont(void) {
    return loadUIContainer(&menuFontFileDescriptor, 0x17) != 0;
}

// .text:0x0004E94C size:0x24 mapped:0x8068D9E0
void freeChallengeMapTextures(void) {
    freeUIContainer(0x8);
}

// .text:0x0004E928 size:0x24 mapped:0x8068D9BC
void freeMenuBars(void) {
    freeUIContainer(0x15);
}

// .text:0x0004E904 size:0x24 mapped:0x8068D998
void freeStadiumPreviews(void) {
    freeUIContainer(0xC);
}

// .text:0x0004E8E0 size:0x24 mapped:0x8068D974
void freeChallengeTextures(void) {
    freeUIContainer(0x17);
}

// .text:0x0004E8BC size:0x24 mapped:0x8068D950
void freeChallengeCaptainFiles(void) {
    freeUIContainer(0x18);
}

// .text:0x0004E898 size:0x24 mapped:0x8068D92C
void freeMenuFont(void) {
    freeUIContainer(0x17);
}

// .text:0x0004E878 size:0x20 mapped:0x8068D90C
void addSceneElements(void *node, const void *descriptors) {
    addGraphicsElementToScene(node, descriptors);
}

// .text:0x0004E858 size:0x20 mapped:0x8068D8EC
void removeSceneElements(void *node) {
    removeGraphicsElementFromScene(node);
}

// .text:0x0004E824 size:0x34 mapped:0x8068D8B8
void saveMenuHeapMarks(void) {
    menuWork->memoryLow = g_MemoryStack[1];
    menuWork->memoryHigh = g_MemoryStack[2];
}

// .text:0x0004E7EC size:0x38 mapped:0x8068D880
void restoreMenuHeapMarks(void) {
    setMemoryStackRange(menuWork->memoryLow, menuWork->memoryHigh);
}

// .text:0x0004E7A4 size:0x48 mapped:0x8068D838
void startSaveOptionsCardTask(void) {
    startMemoryCardTask(0, 0, 0, 1, 1, MCARD_OPERATION_SAVE_OPTIONS, 1, 3, MCARD_DIALOG_SAVE);
}

// .text:0x0004E1C0 size:0x5E4 mapped:0x8068D254
void challenge_prepareCaptainMatch(void) {
    if (challengeState->finalBowserMatch == 0) {
        menuWork->eventResult = CHALLENGE_RESULT_NONE;
        challengeState->opponentCaptain =
            challengeState->mapNodes[challengeState->currentNode].captain;
        challengeState->opponentCaptainCharID =
            challengeCaptainCharIDs[challengeState->opponentCaptain];
        challenge_buildRecruitMask();
        challengeState->itemEquipped = 0;
        backupScoutFlags();
        backupMissionRecords();
    } else {
        menuWork->eventResult = CHALLENGE_RESULT_NONE;
        challengeState->opponentCaptain = CHALLENGE_CAPTAIN_MARIO;
        challengeState->opponentCaptainCharID = CHAR_ID_MARIO;
        challenge_buildRecruitMask();
        challengeState->itemEquipped = 0;
        backupScoutFlags();
        backupMissionRecords();
    }
}

// .text:0x0004DEE8 size:0x2D8 mapped:0x8068CF7C
void challenge_prepareBowserJrMatch(void) {
    menuWork->eventResult = CHALLENGE_RESULT_NONE;
    challengeState->opponentCaptain = CHALLENGE_CAPTAIN_PEACH;
    challengeState->opponentCaptainCharID = CHAR_ID_BOWSERJR;
    challengeState->itemEquipped = 0;
    backupScoutFlags();
    backupMissionRecords();
}

// .text:0x0004DC24 size:0x2C4 mapped:0x8068CCB8
void fn_2_4DC24(void) {
    menuWork->eventResult = CHALLENGE_RESULT_NONE;
    challengeState->opponentCaptain = CHALLENGE_CAPTAIN_PEACH;
    backupScoutFlags();
    backupMissionRecords();
}

// .text:0x0004D960 size:0x2C4 mapped:0x8068C9F4
void fn_2_4D960(void) {
    menuWork->eventResult = CHALLENGE_RESULT_NONE;
    challengeState->opponentCaptain = CHALLENGE_CAPTAIN_PEACH;
    backupScoutFlags();
    backupMissionRecords();
}
