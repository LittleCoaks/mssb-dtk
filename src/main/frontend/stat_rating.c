#include <string.h>
#include "mssbTypes.h"
#include "game/minigame/minigame_framework.h"
#include "main/frontend/stat_rating.h"

// .text 0x8006C100-0x8006C398: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20): the solo Grand Prix score. An input holds the raw score of each of the six
// mini-games (vals), the order they were played in (bytes, 1-6), the final place (placeRank)
// and the Grand Prix points total (extra). Each raw score is capped and scaled; the place and
// the total add two more parts. A part stops at 999 and the sum at 9999.

#define MINIGAME_COUNT 6
#define GRAND_PRIX_PARTS (MINIGAME_COUNT + 2) // the mini-games, the place and the total
#define PART_CAP 999
#define SUM_CAP 9999
// The indexes of the place and the total in parts[] (after the six mini-game parts).
#define GRAND_PRIX_PART_PLACE 6
#define GRAND_PRIX_PART_TOTAL 7
// Rank index for a value under every real threshold (grandPrixRankThresholds[0] to [5]), and the place index of last place in grandPrixPlacePoints.
#define GRAND_PRIX_RANK_BELOW_ALL 6
#define GRAND_PRIX_LAST_PLACE 3

f32 minigameScoreFactors[6] = {
    DEMO_VALUE(0.28f, 0.29f), 3.3f, DEMO_VALUE(0.27f, 0.3f), 20.0f, 9.1f, DEMO_VALUE(9.0f, 8.3f),
};
s16 grandPrixRankThresholds[8] = { 7000, 6500, 6000, 5500, 5000, 4000, 0, 0 };
s16 minigameScoreCaps[8] = { 999, 9999, 9999, 9999, 99, 999, 999, 0 };
s16 grandPrixPlacePoints[4] = { 999, 600, 200, 0 };
s16 grandPrixTotalFactor[4] = { DEMO_VALUE(10, 15), 0, 0, 0 };

// The capped and scaled score of mini-game `game` (1-6).
static inline s16 scaledScore(MiniGrandPrixScoreInput* input, u8 game) {
    s16 raw = input->vals[game - 1];
    s16 points;

    if (raw > minigameScoreCaps[game]) {
        raw = minigameScoreCaps[game];
    }
    points = (s16)(raw * minigameScoreFactors[game - 1]);
    if (points > PART_CAP) {
        points = PART_CAP;
    }
    return points;
}

// 0 for the best rank, 6 below every threshold.
u8 getGrandPrixRank(s16 value) {
    u32 i;

    i = 0;
    do {
        if (value >= grandPrixRankThresholds[i]) {
            return i;
        }
        i++;
    } while (i < 7);
    return GRAND_PRIX_RANK_BELOW_ALL;
}

static inline int sumParts(s16* parts) {
    int total = 0;
    s16* p = parts;
    u32 i = 0;

    do {
        i++;
        total += *p;
        p++;
    } while (i < MINIGAME_COUNT);
    total += parts[GRAND_PRIX_PART_PLACE];
    total += parts[GRAND_PRIX_PART_TOTAL];
    if ((s16)total > SUM_CAP) {
        total = SUM_CAP;
    }
    return total;
}

static inline void fillParts(s16* parts, MiniGrandPrixScoreInput* input) {
    u32 i;
    s16 place;
    s16 total;

    i = 0;
    do {
        u8 game = input->bytes[i];

        parts[game - 1] = scaledScore(input, game);
        i++;
    } while (i < MINIGAME_COUNT);
    place = grandPrixPlacePoints[input->placeRank];
    if (place > PART_CAP) {
        place = PART_CAP;
    }
    parts[GRAND_PRIX_PART_PLACE] = place;
    total = input->extra * grandPrixTotalFactor[0];
    if (total > PART_CAP) {
        total = PART_CAP;
    }
    parts[GRAND_PRIX_PART_TOTAL] = total;
}

int calcGrandPrixTotal(MiniGrandPrixScoreInput* input) {
    s16 parts[GRAND_PRIX_PARTS];

    fillParts(parts, input);
    return sumParts(parts);
}

// The same as sumParts, written out: a call to the inline allocates registers differently.
int sumGrandPrixPoints(s16* parts) {
    int total = 0;
    s16* p = parts;
    u32 i = 0;

    do {
        i++;
        total += *p;
        p++;
    } while (i < MINIGAME_COUNT);
    total += parts[GRAND_PRIX_PART_PLACE];
    total += parts[GRAND_PRIX_PART_TOTAL];
    if ((s16)total > SUM_CAP) {
        total = SUM_CAP;
    }
    return total;
}

// The same as fillParts, written out for the same reason.
void calcGrandPrixPoints(s16* parts, MiniGrandPrixScoreInput* input) {
    u32 i;
    s16 place;
    s16 total;

    i = 0;
    do {
        u8 game = input->bytes[i];

        parts[game - 1] = scaledScore(input, game);
        i++;
    } while (i < MINIGAME_COUNT);
    place = grandPrixPlacePoints[input->placeRank];
    if (place > PART_CAP) {
        place = PART_CAP;
    }
    parts[GRAND_PRIX_PART_PLACE] = place;
    total = input->extra * grandPrixTotalFactor[0];
    if (total > PART_CAP) {
        total = PART_CAP;
    }
    parts[GRAND_PRIX_PART_TOTAL] = total;
}

// No scores, the mini-games in order and last place.
void initGrandPrixScoreInput(MiniGrandPrixScoreInput* input) {
    u32 i;

    memset(input, 0, sizeof(MiniGrandPrixScoreInput));
    i = 0;
    do {
        input->bytes[i] = i + 1;
        i++;
    } while (i < MINIGAME_COUNT);
    input->placeRank = GRAND_PRIX_LAST_PLACE;
}
