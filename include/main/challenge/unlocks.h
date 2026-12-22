#ifndef __CHALLENGE_UNLOCKS_H_
#define __CHALLENGE_UNLOCKS_H_

#include "mssbTypes.h"

// The save options store the first 0xF7 bytes.
extern u8 superstarUnlocked[0xF8];

/* superstarUnlocked indexes past the per-character flags. */
#define UNLOCK_CHALLENGE_DIFFICULTY_CLEARED 0xE4 /* 0xE4 + difficulty: Challenge mode beaten on that difficulty. */
#define UNLOCK_CHALLENGE_BOWSER             0xF4 /* Bowser playable in challenge mode; row of challengeCaptainCharIDArray */
#define UNLOCK_BOWSERS_CASTLE               0xF5
#define UNLOCK_CHALLENGE_FILE               0xF6 /* challenge save file last used, 0-2 */

extern u8 challengeRecruitMask[NUM_CHOOSABLE_CHARACTERS];

#endif // !__CHALLENGE_UNLOCKS_H_
