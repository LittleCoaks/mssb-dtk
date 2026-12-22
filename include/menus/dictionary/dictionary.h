#ifndef __MENUS_DICTIONARY_DICTIONARY_H_
#define __MENUS_DICTIONARY_DICTIONARY_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "main/ui/File_0x80034e20.h"

typedef void (*DictionaryUpdate)(TextScene *scene, TextHandleRec *rec);

typedef struct {
    /* 0x0 */ DictionaryUpdate func;
    /* 0x4 */ s16 slot;
    /* 0x6 */ s16 row;
    /* 0x8 */ s16 group;
    /* 0xA */ s16 handle;
    /* 0xC */ s16 index;
    /* 0xE */ s16 _0E;
} MenuRowDef;

extern UIRecordDescriptor lbl_2_data_1FFB4[49];
extern MenuRowDef dictionaryRowLayout[43];

void dictionary_loadTask(void);
void fn_2_54B38(void);
void fn_2_54BAC(void);
void dictionaryScreen(void);
s32 fn_2_5597C(void);
void fn_2_55A40(void);
void fn_2_55AD4(TextScene *scene, TextHandleRec *rec);
void fn_2_55C5C(TextScene *scene, TextHandleRec *rec);
void fn_2_55DD8(TextScene *scene, TextHandleRec *rec);
void fn_2_55FD8(TextScene *scene, TextHandleRec *rec);
void fn_2_56160(TextScene *scene, TextHandleRec *rec);
void fn_2_563C0(TextScene *scene, TextHandleRec *rec);
void fn_2_56688(TextScene *scene, TextHandleRec *rec);
void fn_2_5699C(TextScene *scene, TextHandleRec *rec);
void fn_2_56C34(TextScene *scene, TextHandleRec *rec);
void fn_2_56E8C(TextScene *scene, TextHandleRec *rec);
void fn_2_570E4(TextScene *scene, TextHandleRec *rec);
void fn_2_57294(TextScene *scene, TextHandleRec *rec);
void fn_2_5754C(TextScene *scene, TextHandleRec *rec);
void fn_2_57724(TextScene *scene, TextHandleRec *rec);
void fn_2_5786C(TextScene *scene, TextHandleRec *rec);

#endif // !__MENUS_DICTIONARY_DICTIONARY_H_
