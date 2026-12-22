#include "menus/captain_select/debug_unlocks.h"
#include "main/challenge/unlocks.h"
#include "menus/character_select/css_work.h"
#include "Dolphin/pad.h"

typedef enum DebugUnlockPage {
    DEBUG_UNLOCK_ROOT,
    DEBUG_UNLOCK_CHARACTERS,
    DEBUG_UNLOCK_STARS,
    DEBUG_UNLOCK_STADIUMS,
    DEBUG_UNLOCK_DIFFICULTIES,
    DEBUG_UNLOCK_PAGE_COUNT,
} DebugUnlockPage;

enum {
    DEBUG_CHARACTER_COUNT = sizeof(g_d_GameSettings.characterUnlocked),
    DEBUG_STADIUM_COUNT = 6,
    DEBUG_DIFFICULTY_COUNT = 4,
};

#if VERSION >= VERSION_EU
// The stadium page has two rows: Bowser's Castle, then Bowser for Challenge mode.
enum {
    DEBUG_FLAG_BOWSERS_CASTLE,
    DEBUG_FLAG_CHALLENGE_BOWSER,
    DEBUG_FLAG_COUNT,
};

static u8 lbl_2_bss_E68[0x3B8];
static s32 debugFlagRow;
#endif


// .text:0x00014220 size:0x354 mapped:0x806532B4
void debugUnlocks_update(controllerInputStruct *input) {
    switch (capSelectState.debugUnlockPage) {
    case DEBUG_UNLOCK_ROOT:
        debugUnlocks_updateRootPage(input);
        break;
    case DEBUG_UNLOCK_CHARACTERS:
        debugUnlocks_updateCharacterPage(input);
        break;
    case DEBUG_UNLOCK_STARS:
        debugUnlocks_updateStarPage(input);
        break;
    case DEBUG_UNLOCK_STADIUMS:
        debugUnlocks_updateStadiumPage(input);
        break;
    case DEBUG_UNLOCK_DIFFICULTIES:
        debugUnlocks_updateDifficultyPage(input);
        break;
    }
}

// .text:0x00014164 size:0xBC mapped:0x806531F8
void debugUnlocks_updateRootPage(controllerInputStruct *input) {
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugUnlockCursor--;
        if (capSelectState.debugUnlockCursor == DEBUG_UNLOCK_ROOT) {
            capSelectState.debugUnlockCursor = DEBUG_UNLOCK_DIFFICULTIES;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugUnlockCursor++;
        if (capSelectState.debugUnlockCursor == DEBUG_UNLOCK_PAGE_COUNT) {
            capSelectState.debugUnlockCursor = DEBUG_UNLOCK_CHARACTERS;
        }
    } else if (input->newInput & PAD_BUTTON_A) {
        capSelectState.debugUnlockPage = capSelectState.debugUnlockCursor;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockCharacter = 0;
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
        capSelectState.debugUnlockCursor = DEBUG_UNLOCK_CHARACTERS;
        capSelectState.debugUnlockMenu = 0;
    }
}

// .text:0x0001406C size:0xF8 mapped:0x80653100
void debugUnlocks_updateCharacterPage(controllerInputStruct *input) {
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugUnlockCharacter--;
        if (capSelectState.debugUnlockCharacter < 0) {
            capSelectState.debugUnlockCharacter = DEBUG_CHARACTER_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugUnlockCharacter++;
        if (capSelectState.debugUnlockCharacter == DEBUG_CHARACTER_COUNT) {
            capSelectState.debugUnlockCharacter = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        g_d_GameSettings.characterUnlocked[capSelectState.debugUnlockCharacter] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        g_d_GameSettings.characterUnlocked[capSelectState.debugUnlockCharacter] ^= 1;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
}

// .text:0x00013D70 size:0x2FC mapped:0x80652E04
void debugUnlocks_updateStarPage(controllerInputStruct *input) {
    s32 i;

    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugStarCharacter--;
        if (capSelectState.debugStarCharacter < 0) {
            capSelectState.debugStarCharacter = CHAR_ID_MAX;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugStarCharacter++;
        if (capSelectState.debugStarCharacter == NUM_CHOOSABLE_CHARACTERS) {
            capSelectState.debugStarCharacter = CHAR_ID_MIN;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        superstarUnlocked[capSelectState.debugStarCharacter] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        superstarUnlocked[capSelectState.debugStarCharacter] ^= 1;
    } else if (input->newInput & PAD_BUTTON_Y) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            superstarUnlocked[i] = TRUE;
        }
    } else if (input->newInput & PAD_BUTTON_X) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            superstarUnlocked[i] = FALSE;
        }
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
}

// .text:0x00013CA0 size:0xD0 mapped:0x80652D34
void debugUnlocks_updateStadiumPage(controllerInputStruct *input) {
#if VERSION >= VERSION_EU
    if (input->processedInput & PAD_BUTTON_UP) {
        debugFlagRow--;
        if (debugFlagRow < 0) {
            debugFlagRow = DEBUG_FLAG_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        debugFlagRow++;
        if (debugFlagRow > DEBUG_FLAG_COUNT - 1) {
            debugFlagRow = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT || input->processedInput & PAD_BUTTON_RIGHT) {
        if (debugFlagRow != DEBUG_FLAG_BOWSERS_CASTLE) {
            superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] ^= 1;
        } else {
            superstarUnlocked[UNLOCK_BOWSERS_CASTLE] ^= 1;
        }
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
#else
    /* All six stadium rows toggle the one Bowser's Castle flag. */
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugStadium--;
        if (capSelectState.debugStadium < 0) {
            capSelectState.debugStadium = DEBUG_STADIUM_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugStadium++;
        if (capSelectState.debugStadium == DEBUG_STADIUM_COUNT) {
            capSelectState.debugStadium = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        superstarUnlocked[UNLOCK_BOWSERS_CASTLE] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        superstarUnlocked[UNLOCK_BOWSERS_CASTLE] ^= 1;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
#endif
}

// .text:0x00013BA4 size:0xFC mapped:0x80652C38
void debugUnlocks_updateDifficultyPage(controllerInputStruct *input) {
    if (input->processedInput & PAD_BUTTON_UP) {
        capSelectState.debugDifficulty--;
        if (capSelectState.debugDifficulty < 0) {
            capSelectState.debugDifficulty = DEBUG_DIFFICULTY_COUNT - 1;
        }
    } else if (input->processedInput & PAD_BUTTON_DOWN) {
        capSelectState.debugDifficulty++;
        if (capSelectState.debugDifficulty == DEBUG_DIFFICULTY_COUNT) {
            capSelectState.debugDifficulty = 0;
        }
    } else if (input->processedInput & PAD_BUTTON_LEFT) {
        superstarUnlocked[UNLOCK_CHALLENGE_DIFFICULTY_CLEARED + capSelectState.debugDifficulty] ^= 1;
    } else if (input->processedInput & PAD_BUTTON_RIGHT) {
        superstarUnlocked[UNLOCK_CHALLENGE_DIFFICULTY_CLEARED + capSelectState.debugDifficulty] ^= 1;
    } else if (input->newInput & PAD_BUTTON_B) {
        capSelectState.debugDifficulty = 0;
        capSelectState.debugUnlockPage = DEBUG_UNLOCK_ROOT;
    }
}
