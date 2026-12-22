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

extern u8 characterSoundGroupIds[32];
extern u8 stadiumSoundGroupIds[8];

void popSoundGroupChecked(void);
void startAudioFileLoaderTask(u8 id, int (*callback)(void));
void pushSoundGroup(int id, void *block);
void pushMenuSoundGroup(void);

// .text:0x000910AC size:0x48
int soundBank_pushMinigameGroups(void) {
    pushSoundGroup(0x1C, audioFileDescriptors.files[1]);
    pushSoundGroup(0x1D, audioFileDescriptors.files[1]);
    return 0;
}

// .text:0x00091064 size:0x48
int soundBank_pushPracticeGroups(void) {
    pushSoundGroup(0x1C, audioFileDescriptors.files[3]);
    pushSoundGroup(0x36, audioFileDescriptors.files[3]);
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
        charId = inMemRoster[slot / 9][slot % 9].stats.CharID;
    }

    id = findCharacterID(charId);
    slot = id + 5;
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
                    if (sound_crowd_EffectsStruct.characterBankLoadStep >= 8) {
                        g_Minigame.charSoundGroupsLoadedInd = TRUE;
                        return TRUE;
                    }
                    return FALSE;
                }
            }
        }
        target = findCharacterID(target);
        startAudioFileLoaderTask((u8)(target + 5), soundBank_pushCharacterGroup);
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        if (++sound_crowd_EffectsStruct.characterBankLoadStep >= 8) {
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
        for (player = 0; player < 4; player++) {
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
        if (player < 4) {
            fileSlot = findCharacterID(inMemRoster[0][slot].stats.CharID) + 5;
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
        startAudioFileLoaderTask((u8)(id + 5), soundBank_pushCharacterGroup);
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
        sound_crowd_EffectsStruct.characterBankLoadStep = 1;
    }
    if (sound_crowd_EffectsStruct.characterBankLoadStep == 1 || sound_crowd_EffectsStruct.characterBankLoadStep == 3) {
        if (sound_crowd_EffectsStruct.characterBankLoadStep == 1) {
            sound_crowd_EffectsStruct.characterBankCharID = first;
        } else {
            if (second < 0) {
                return TRUE;
            }
            sound_crowd_EffectsStruct.characterBankCharID = second;
        }
        id = findCharacterID(sound_crowd_EffectsStruct.characterBankCharID);
        cur->state = 0;
        startAudioFileLoaderTask((u8)(id + 5), soundBank_pushCharacterGroup);
        sound_crowd_EffectsStruct.characterBankLoadStep++;
    } else if (cur->state != 0) {
        if (++sound_crowd_EffectsStruct.characterBankLoadStep == 5) {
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
    slot = findCharacterID(charID) + 5;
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
        startAudioFileLoaderTask((u8)(g_d_GameSettings.StadiumID + 0x27), soundBank_pushStadiumGroup);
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
    slot = stadiumID + 0x27;
    freeMemoryBlock(audioFileDescriptors.files[slot]);
    audioFileDescriptors.files[slot] = NULL;
}

// .text:0x00090928 size:0x88
BOOL soundBank_loadMenuGroupStep(void) {
    DrawingSceneStruct *cur = currentDrawingItem;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        startAudioFileLoaderTask(0x25, (int (*)(void))pushMenuSoundGroup);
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
    freeMemoryBlock(audioFileDescriptors.files[0x25]);
    audioFileDescriptors.files[0x25] = NULL;
}

// .text:0x00090860 size:0x88
BOOL soundBank_loadMinigameStep(void) {
    DrawingSceneStruct *cur = currentDrawingItem;

    if (sound_crowd_EffectsStruct.characterBankLoadStep == 0) {
        startAudioFileLoaderTask(1, soundBank_pushMinigameGroups);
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
    freeMemoryBlock(audioFileDescriptors.files[1]);
    audioFileDescriptors.files[1] = NULL;
}

// .text:0x00090798 size:0x84
int soundBank_pushStadiumGroup(void) {
    s32 idx = ((g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) ? STADIUM_ID_TOY_FIELD : g_d_GameSettings.StadiumID) + 0x27;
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
