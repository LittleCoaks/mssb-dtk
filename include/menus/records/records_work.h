#ifndef __MENUS_RECORDS_RECORDS_WORK_H_
#define __MENUS_RECORDS_RECORDS_WORK_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"

// View of the save mirror (SaveMirror in main/mcard/save.h).
typedef struct RecordCharacterFlags {
    u8 _0000[0xCF18];
    /* 0xCF18 */ E(u8, BOOL) wasMvp[NUM_CHOOSABLE_CHARACTERS];
    u8 _CF4E[0xCF64 - 0xCF4E];
} RecordCharacterFlags;

extern RecordCharacterFlags lbl_80354768;

typedef struct SavedRecords {
    /* 0x000 */ RecordRankings rankings;
    /* 0x140 */ GrandPrixRecord grandPrixBest[32];  // by records character
    /* 0x400 */ s8 grandPrixBestPlace[32];          // 3 first, 2 second, 1 third, 0 none
    u8 _420[0x454 - 0x420];
} SavedRecords;

extern MenuWorkBuffer *menuWork;
extern struct {
    /* 0x00 */ u8 starUnlocked[NUM_CHOOSABLE_CHARACTERS];
    u8 _36[0xC6 - 0x36];
    /* 0xC6 */ u8 challengeTrophies[5][4]; // the last index is the trophy
    u8 _DA[0xF4 - 0xDA];
    /* 0xF4 */ u8 bowserUnlocked;
    u8 _F5[0xF8 - 0xF5];
} *superstarFlagsPtr;
extern SavedRecords *savedRecords;
extern s16 recordsMinigameTabToScoreTable[];

static inline void copyGrandPrixRanking(s32 tab, s32 i) {
    menuWork->rankings.minigames[tab][i].score = savedRecords->rankings.minigames[6][i].score;
    menuWork->rankings.minigames[tab][i].count = savedRecords->rankings.minigames[6][i].count;
    menuWork->rankings.minigames[tab][i].charID = savedRecords->rankings.minigames[6][i].charID;
}

static inline void copyMinigameRanking(s32 tab, s32 i) {
    menuWork->rankings.minigames[tab][i].score = savedRecords->rankings.minigames[recordsMinigameTabToScoreTable[tab]][i].score;
    menuWork->rankings.minigames[tab][i].count = savedRecords->rankings.minigames[recordsMinigameTabToScoreTable[tab]][i].count;
    menuWork->rankings.minigames[tab][i].charID = savedRecords->rankings.minigames[recordsMinigameTabToScoreTable[tab]][i].charID;
}

static inline void copyToyFieldRanking(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        menuWork->rankings.toyField[i].score = savedRecords->rankings.toyField[i].score;
        menuWork->rankings.toyField[i].charID = savedRecords->rankings.toyField[i].charID;
    }
}

#endif // !__MENUS_RECORDS_RECORDS_WORK_H_
