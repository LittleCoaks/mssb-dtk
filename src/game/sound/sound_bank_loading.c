#define SQRT2_LINKAGE static
#include "game/sound/sound_bank_loading.h"
#include "game/challenge/star_mission_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/sound/File_0x80021410.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x8003649c.h"
#include "main/ui/File_0x80034cec.h"
#include "main/system/memory_stack.h"
#include "main/frontend/mb_subfunc.h"

// audioFileDescriptors.files slots. Character files are at SOUND_FILE_CHARACTER_BASE + the character index,
// stadium files at SOUND_FILE_STADIUM_BASE + the stadium ID.
#define SOUND_FILE_CHARACTER_BASE 5
#define SOUND_FILE_MINIGAME 1
#define SOUND_FILE_PRACTICE 3
#define SOUND_FILE_MENU 0x25
#define SOUND_FILE_STADIUM_BASE 0x27

// characterBankLoadStep in soundBank_loadTwoCharactersStep. Even steps 2 and 4 wait for the file that started.
typedef enum _TWO_CHARACTER_LOAD_STEP {
    TWO_CHARACTER_LOAD_START_FIRST = 1,
    TWO_CHARACTER_LOAD_START_SECOND = 3,
    TWO_CHARACTER_LOAD_DONE = 5,
} TWO_CHARACTER_LOAD_STEP;

extern u8 characterSoundGroupIds[NUM_BASE_CHARACTERS];
extern u8 stadiumSoundGroupIds[8];

void popSoundGroupChecked(void);
void startAudioFileLoaderTask(u8 id, int (*callback)(void));
void pushSoundGroup(int id, void *block);
void pushMenuSoundGroup(void);

// .text:0x000910AC size:0x48
int soundBank_pushMinigameGroups(void) {
    pushSoundGroup(0x1C, audioFileDescriptors.files[SOUND_FILE_MINIGAME]);
    pushSoundGroup(0x1D, audioFileDescriptors.files[SOUND_FILE_MINIGAME]);
    return 0;
}

// .text:0x00091064 size:0x48
int soundBank_pushPracticeGroups(void) {
    pushSoundGroup(0x1C, audioFileDescriptors.files[SOUND_FILE_PRACTICE]);
    pushSoundGroup(0x36, audioFileDescriptors.files[SOUND_FILE_PRACTICE]);
    return 0;
}

// .text:0x00090F48 size:0x11C
int soundBank_pushCharacterGroup(void) {
    s32 charId;
    s32 id;
    s32 slot;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        charId = sound_crowd_EffectsStruct.characterBankCharID;
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES ||
               g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        charId = g_Minigame.playerSlots.charID[(u32)sound_crowd_EffectsStruct.characterBankLoadStep >> 1];
    } else if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME) {
        charId = sound_crowd_EffectsStruct.characterBankCharID;
    } else {
        slot = audioFileDescriptors._399[1];
        charId = inMemRoster[slot / PLAYERS_PER_TEAM][slot % PLAYERS_PER_TEAM].stats.CharID;
    }

    id = findCharacterID(charId);
    slot = id + SOUND_FILE_CHARACTER_BASE;
    pushSoundGroup(characterSoundGroupIds[id], audioFileDescriptors.files[slot]);
    return 0;
}

// .text:0x00090DD8 size:0x170
BOOL soundBank_loadMinigamePlayersStep(void) {
    DrawingSceneStruct *cur = currentDrawingItem;
    s32 player = sound_crowd_EffectsStruct.characterBankLoadStep >> 1;
    s32 target;
    s32 i;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0 || sound_crowd_EffectsStruct.characterBankLoadStep == 2 ||
        sound_crowd_EffectsStruct.characterBankLoadStep == 4 || sound_crowd_EffectsStruct.characterBankLoadStep == 6) {
        if (g_Minigame.playerSlots.characterIndex[player] < 0) {
            sound_crowd_EffectsStruct.characterBankLoadStep += 2;
            return FALSE;
        }
        target = characterStaticIndexes[g_Minigame.playerSlots.charID[player]].trackerIdx;
        if (player != 0) {
            for (i = 0; i < player; i++) {
                if (target == characterStaticIndexes[g_Minigame.playerSlots.charID[i]].trackerIdx) {
                    sound_crowd_EffectsStruct.characterBankLoadStep += 2;
                    if (sound_crowd_EffectsStruct.characterBankLoadStep >= MINIGAME_PLAYER_COUNT * 2) {
                        g_Minigame.charSoundGroupsLoadedInd = TRUE;
                        return TRUE;
                    }
                    return FALSE;
                }
            }
        }
        target = findCharacterID(target);
        startAudioFileLoaderTask((u8)(target + SOUND_FILE_CHARACTER_BASE), soundBank_pushCharacterGroup);
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        if (++sound_crowd_EffectsStruct.characterBankLoadStep >= MINIGAME_PLAYER_COUNT * 2) {
            g_Minigame.charSoundGroupsLoadedInd = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x00090CB0 size:0x128
void soundBank_unloadMinigamePlayers(void) {
    s32 slot;
    s32 player;
    s32 earlier;
    BOOL duplicate;
    s32 fileSlot;

    if (!g_Minigame.charSoundGroupsLoadedInd) {
        return;
    }
    for (slot = 3; slot >= 0; slot--) {
        for (player = 0; player < MINIGAME_PLAYER_COUNT; player++) {
            if (g_Minigame.playerSlots.characterIndex[player] == slot) {
                duplicate = FALSE;
                for (earlier = 0; earlier < player; earlier++) {
                    if (characterStaticIndexes[g_Minigame.playerSlots.charID[player]].trackerIdx ==
                        characterStaticIndexes[g_Minigame.playerSlots.charID[earlier]].trackerIdx) {
                        duplicate = TRUE;
                        break;
                    }
                }
                if (!duplicate) {
                    break;
                }
            }
        }
        if (player < MINIGAME_PLAYER_COUNT) {
            fileSlot = findCharacterID(inMemRoster[0][slot].stats.CharID) + SOUND_FILE_CHARACTER_BASE;
            if (audioFileDescriptors.files[fileSlot] != NULL) {
                popSoundGroupChecked();
                freeMemoryBlock(audioFileDescriptors.files[fileSlot]);
                audioFileDescriptors.files[fileSlot] = NULL;
            }
        }
    }
}

// .text:0x00090C14 size:0x9C
BOOL soundBank_loadCharacterStep(int charID) {
    DrawingSceneStruct *cur = currentDrawingItem;
    s32 id;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        sound_crowd_EffectsStruct.characterBankCharID = charID;
        id = findCharacterID(charID);
        cur->state = 0;
        startAudioFileLoaderTask((u8)(id + SOUND_FILE_CHARACTER_BASE), soundBank_pushCharacterGroup);
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        sound_crowd_EffectsStruct.characterBankLoadStep++;
        return TRUE;
    }
    return FALSE;
}

// .text:0x00090B14 size:0x100
BOOL soundBank_loadTwoCharactersStep(int first, int second) {
    DrawingSceneStruct *cur = currentDrawingItem;
    s32 id;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        sound_crowd_EffectsStruct.characterBankLoadStep = TWO_CHARACTER_LOAD_START_FIRST;
    }
    if (sound_crowd_EffectsStruct.characterBankLoadStep == TWO_CHARACTER_LOAD_START_FIRST ||
        sound_crowd_EffectsStruct.characterBankLoadStep == TWO_CHARACTER_LOAD_START_SECOND) {
        if (sound_crowd_EffectsStruct.characterBankLoadStep == TWO_CHARACTER_LOAD_START_FIRST) {
            sound_crowd_EffectsStruct.characterBankCharID = first;
        } else {
            if (second < 0) {
                return TRUE;
            }
            sound_crowd_EffectsStruct.characterBankCharID = second;
        }
        id = findCharacterID(sound_crowd_EffectsStruct.characterBankCharID);
        cur->state = 0;
        startAudioFileLoaderTask((u8)(id + SOUND_FILE_CHARACTER_BASE), soundBank_pushCharacterGroup);
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        if (++sound_crowd_EffectsStruct.characterBankLoadStep == TWO_CHARACTER_LOAD_DONE) {
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x00090AB0 size:0x64
void soundBank_unloadCharacter(int charID) {
    s32 slot;

    if (charID < 0) {
        return;
    }
    slot = findCharacterID(charID) + SOUND_FILE_CHARACTER_BASE;
    if (audioFileDescriptors.files[slot] != NULL) {
        popSoundGroupChecked();
        freeMemoryBlock(audioFileDescriptors.files[slot]);
        audioFileDescriptors.files[slot] = NULL;
    }
}

// .text:0x00090A18 size:0x98
BOOL soundBank_loadStadiumStep(void) {
    DrawingSceneStruct *cur = currentDrawingItem;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        startAudioFileLoaderTask((u8)(g_d_GameSettings.StadiumID + SOUND_FILE_STADIUM_BASE), soundBank_pushStadiumGroup);
        cur->state = 0;
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000909B0 size:0x68
void soundBank_unloadStadium(void) {
    s32 stadiumID;
    s32 slot;

    popSoundGroupChecked();
    stadiumID = STADIUM_ID_TOY_FIELD;
    if (g_d_GameSettings.StadiumID != STADIUM_ID_TOY_FIELD) {
        stadiumID = g_d_GameSettings.StadiumID;
    }
    slot = stadiumID + SOUND_FILE_STADIUM_BASE;
    freeMemoryBlock(audioFileDescriptors.files[slot]);
    audioFileDescriptors.files[slot] = NULL;
}

// .text:0x00090928 size:0x88
BOOL soundBank_loadMenuGroupStep(void) {
    DrawingSceneStruct *cur = currentDrawingItem;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        startAudioFileLoaderTask(SOUND_FILE_MENU, (int (*)(void))pushMenuSoundGroup);
        cur->state = 0;
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000908E8 size:0x40
void soundBank_unloadMenuGroup(void) {
    popSoundGroupChecked();
    freeMemoryBlock(audioFileDescriptors.files[SOUND_FILE_MENU]);
    audioFileDescriptors.files[SOUND_FILE_MENU] = NULL;
}

// .text:0x00090860 size:0x88
BOOL soundBank_loadMinigameStep(void) {
    DrawingSceneStruct *cur = currentDrawingItem;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        startAudioFileLoaderTask(SOUND_FILE_MINIGAME, soundBank_pushMinigameGroups);
        cur->state = 0;
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x0009081C size:0x44
void soundBank_unloadMinigame(void) {
    popSoundGroupChecked();
    popSoundGroupChecked();
    freeMemoryBlock(audioFileDescriptors.files[SOUND_FILE_MINIGAME]);
    audioFileDescriptors.files[SOUND_FILE_MINIGAME] = NULL;
}

// .text:0x00090798 size:0x84
int soundBank_pushStadiumGroup(void) {
    s32 idx = ((g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) ? STADIUM_ID_TOY_FIELD : g_d_GameSettings.StadiumID) + SOUND_FILE_STADIUM_BASE;
    s32 slot = (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) ? STADIUM_ID_TOY_FIELD : g_d_GameSettings.StadiumID;

    pushSoundGroup(stadiumSoundGroupIds[slot], audioFileDescriptors.files[idx]);
    return 0;
}

// .text:0x00090764 size:0x34
int soundBank_pushMinigameStadiumGroup(void) {
    pushSoundGroup(0x33, audioFileDescriptors.files[0x2E]);
    return 0;
}

// .text:0x00090754 size:0x10
void fn_3_90754(u8 *base, u8 a, u8 b) {
    base[0x11820] = a;
    base[0x11821] = b;
}
