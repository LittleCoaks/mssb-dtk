#ifndef __MENUS_RECORDS_RECORDS_WORK_H_
#define __MENUS_RECORDS_RECORDS_WORK_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"

// The minigame rankings (RecordRankings.minigames): six minigame tabs, then the Grand Prix last.
#define RECORDS_RANKING_TABS 7
#define RECORDS_RANKING_GRAND_PRIX 6
// Places kept in each ranking, and in the toy field ranking.
#define RECORDS_RANKING_ROWS 5
// Minigames in a Grand Prix: GrandPrixRecord.minigameScores.
#define RECORDS_GRAND_PRIX_MINIGAMES 6

// Medal of a saved Grand Prix record, as grandPrixBestPlace holds it. recordsMedalNames is indexed by it.
enum {
    RECORD_MEDAL_NONE,
    RECORD_MEDAL_BRONZE,
    RECORD_MEDAL_SILVER,
    RECORD_MEDAL_GOLD,
};
// The medals above, RECORD_MEDAL_NONE to RECORD_MEDAL_GOLD.
#define RECORD_MEDAL_COUNT 4

// View of the save mirror (SaveMirror in main/mcard/save.h).
typedef struct RecordCharacterFlags {
    u8 _0000[0xCF18];
    /* 0xCF18 */ E(u8, BOOL) wasMvp[NUM_CHOOSABLE_CHARACTERS];
    u8 _CF4E[0xCF64 - 0xCF4E];
} RecordCharacterFlags;

// Same address as save.h g_SaveMirror (SaveMirror); this module reads it as RecordCharacterFlags.
extern RecordCharacterFlags g_SaveMirror;

typedef struct SavedRecords {
    /* 0x000 */ RecordRankings rankings;
    /* 0x140 */ GrandPrixRecord grandPrixBest[NUM_BASE_CHARACTERS];  // by records character
    /* 0x400 */ s8 grandPrixBestPlace[NUM_BASE_CHARACTERS];          // 3 first, 2 second, 1 third, 0 none
    u8 _420[0x454 - 0x420];
} SavedRecords;

extern SavedRecords *savedRecords;
extern s16 recordsMinigameTabToScoreTable[];

static inline void copyGrandPrixRanking(s32 tab, s32 i) {
    menuWork->rankings.minigames[tab][i].score = savedRecords->rankings.minigames[RECORDS_RANKING_GRAND_PRIX][i].score;
    menuWork->rankings.minigames[tab][i].count = savedRecords->rankings.minigames[RECORDS_RANKING_GRAND_PRIX][i].count;
    menuWork->rankings.minigames[tab][i].charID = savedRecords->rankings.minigames[RECORDS_RANKING_GRAND_PRIX][i].charID;
}

static inline void copyMinigameRanking(s32 tab, s32 i) {
    menuWork->rankings.minigames[tab][i].score = savedRecords->rankings.minigames[recordsMinigameTabToScoreTable[tab]][i].score;
    menuWork->rankings.minigames[tab][i].count = savedRecords->rankings.minigames[recordsMinigameTabToScoreTable[tab]][i].count;
    menuWork->rankings.minigames[tab][i].charID = savedRecords->rankings.minigames[recordsMinigameTabToScoreTable[tab]][i].charID;
}

static inline void copyToyFieldRanking(void) {
    s32 i;

    for (i = 0; i < RECORDS_RANKING_ROWS; i++) {
        menuWork->rankings.toyField[i].score = savedRecords->rankings.toyField[i].score;
        menuWork->rankings.toyField[i].charID = savedRecords->rankings.toyField[i].charID;
    }
}

#endif // !__MENUS_RECORDS_RECORDS_WORK_H_
