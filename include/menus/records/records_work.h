#ifndef __MENUS_RECORDS_RECORDS_WORK_H_
#define __MENUS_RECORDS_RECORDS_WORK_H_

#include "mssbTypes.h"

typedef struct RecordCharacterFlags {
    u8 _0000[0xCF18];
    /* 0xCF18 */ u8 flags[NUM_CHOOSABLE_CHARACTERS];
    u8 _CF4E[0xCF64 - 0xCF4E];
} RecordCharacterFlags;

extern RecordCharacterFlags lbl_80354768;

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
    u8 _1972BD;
    /* 0x1972BE */ s16 _1972BE;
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
    u8 _197700[2];
    /* 0x197702 */ s16 _197702;
    u8 _197704[2];
    /* 0x197706 */ s16 selectedCharacter;
    /* 0x197708 */ s16 cursorColumn;
    /* 0x19770A */ s16 cursorRow;
    u8 _19770C[0x19772E - 0x19770C];
    /* 0x19772E */ s16 _19772E;
    /* 0x197730 */ s16 _197730;
    /* 0x197732 */ s16 _197732;
    u8 _197734[0x197746 - 0x197734];
    /* 0x197746 */ s16 _197746;
    u8 _197748[0x197845 - 0x197748];
    /* 0x197845 */ u8 _197845;
    /* 0x197846 */ u8 _197846;
    u8 _197847;
    /* 0x197848 */ u8 _197848;
    u8 _197849;
    /* 0x19784A */ u8 _19784A;
    u8 _19784B[0x19785E - 0x19784B];
    /* 0x19785E */ s8 _19785E;
    u8 _19785F[3];
    /* 0x197862 */ s8 showSampleRecords;
    /* 0x197863 */ s8 activePort;
} RecordsWork;

extern RecordsWork *menuWork;
extern struct {
    /* 0x00 */ u8 starUnlocked[NUM_CHOOSABLE_CHARACTERS];
    u8 _36[0xC6 - 0x36];
    /* 0xC6 */ u8 flags[5][4];
    u8 _DA[0xF4 - 0xDA];
    /* 0xF4 */ u8 _F4;
    u8 _F5[0xF8 - 0xF5];
} *superstarFlagsPtr;
extern SavedRecords *savedRecords;
extern s16 recordsMinigameTabToScoreTable[];

static inline void copyLastScore(s32 i, s32 j) {
    menuWork->rankings.groups[i][j].value = savedRecords->rankings.groups[6][j].value;
    menuWork->rankings.groups[i][j]._4 = savedRecords->rankings.groups[6][j]._4;
    menuWork->rankings.groups[i][j].index = savedRecords->rankings.groups[6][j].index;
}

static inline void copyMappedScore(s32 i, s32 j) {
    menuWork->rankings.groups[i][j].value = savedRecords->rankings.groups[recordsMinigameTabToScoreTable[i]][j].value;
    menuWork->rankings.groups[i][j]._4 = savedRecords->rankings.groups[recordsMinigameTabToScoreTable[i]][j]._4;
    menuWork->rankings.groups[i][j].index = savedRecords->rankings.groups[recordsMinigameTabToScoreTable[i]][j].index;
}

static inline void copyOverallRecords(void) {
    s32 j;

    for (j = 0; j < 5; j++) {
        menuWork->rankings.overall[j].value = savedRecords->rankings.overall[j].value;
        menuWork->rankings.overall[j].index = savedRecords->rankings.overall[j].index;
    }
}

#endif // !__MENUS_RECORDS_RECORDS_WORK_H_
