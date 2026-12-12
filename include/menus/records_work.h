#ifndef __MENUS_RECORDS_WORK_H_
#define __MENUS_RECORDS_WORK_H_

#include "mssbTypes.h"

typedef struct RecordScore {
    s32 value;
    s16 _4;
    s16 index;
} RecordScore;

typedef struct RecordRankings {
    RecordScore overall[5];
    RecordScore groups[7][5];
} RecordRankings;

typedef struct CharacterRecord {
    /* 0x00 */ s16 values[6];
    /* 0x0C */ u8 flags[6];
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
} CharacterRecord; // size: 0x16

typedef struct SavedRecords {
    /* 0x000 */ RecordRankings rankings;
    /* 0x140 */ CharacterRecord characters[32];
    /* 0x400 */ s8 _400[32];
    u8 _420[0x454 - 0x420];
} SavedRecords;

typedef struct RecordsWork {
    u8 _000000[0x1972BC];
    /* 0x1972BC */ u8 _1972BC;
    u8 _1972BD[3];
    /* 0x1972C0 */ u8 _1972C0;
    u8 _1972C1[3];
    /* 0x1972C4 */ RecordRankings rankings;
    /* 0x197404 */ CharacterRecord character;
    /* 0x19741A */ CharacterRecord original;
    /* 0x197430 */ s16 summary[8];
    /* 0x197440 */ s16 originalSummary[8];
    u8 _197450[0x1976A0 - 0x197450];
    /* 0x1976A0 */ s32 debugSelection;
    /* 0x1976A4 */ s32 _1976A4;
    u8 _1976A8[0x1976FA - 0x1976A8];
    /* 0x1976FA */ s16 selectedGroup;
    u8 _1976FC[2];
    /* 0x1976FE */ s16 _1976FE;
    u8 _197700[6];
    /* 0x197706 */ s16 selectedCharacter;
    u8 _197708[0x19785E - 0x197708];
    /* 0x19785E */ s8 _19785E;
    u8 _19785F[3];
    /* 0x197862 */ s8 showSampleRecords;
    /* 0x197863 */ s8 activePort;
} RecordsWork;

extern RecordsWork *lbl_2_bss_1A824C;
extern struct {
    /* 0x00 */ u8 starUnlocked[NUM_CHOOSABLE_CHARACTERS];
    u8 _36[0xC6 - 0x36];
    /* 0xC6 */ u8 flags[5][4];
    u8 _DA[0xF4 - 0xDA];
    /* 0xF4 */ u8 _F4;
    u8 _F5[0x130 - 0xF5];
} *lbl_2_bss_1A8244;
extern SavedRecords *lbl_2_bss_1A8240;
extern s16 lbl_2_data_20C48[];

static inline void copyLastScore(s32 i, s32 j) {
    lbl_2_bss_1A824C->rankings.groups[i][j].value = lbl_2_bss_1A8240->rankings.groups[6][j].value;
    lbl_2_bss_1A824C->rankings.groups[i][j]._4 = lbl_2_bss_1A8240->rankings.groups[6][j]._4;
    lbl_2_bss_1A824C->rankings.groups[i][j].index = lbl_2_bss_1A8240->rankings.groups[6][j].index;
}

static inline void copyMappedScore(s32 i, s32 j) {
    lbl_2_bss_1A824C->rankings.groups[i][j].value = lbl_2_bss_1A8240->rankings.groups[lbl_2_data_20C48[i]][j].value;
    lbl_2_bss_1A824C->rankings.groups[i][j]._4 = lbl_2_bss_1A8240->rankings.groups[lbl_2_data_20C48[i]][j]._4;
    lbl_2_bss_1A824C->rankings.groups[i][j].index = lbl_2_bss_1A8240->rankings.groups[lbl_2_data_20C48[i]][j].index;
}

static inline void copyOverallRecords(void) {
    s32 j;

    for (j = 0; j < 5; j++) {
        lbl_2_bss_1A824C->rankings.overall[j].value = lbl_2_bss_1A8240->rankings.overall[j].value;
        lbl_2_bss_1A824C->rankings.overall[j].index = lbl_2_bss_1A8240->rankings.overall[j].index;
    }
}

#endif // !__MENUS_RECORDS_WORK_H_
