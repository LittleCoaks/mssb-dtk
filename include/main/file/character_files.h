#ifndef __FILE_CHARACTER_FILES_H_
#define __FILE_CHARACTER_FILES_H_

#include "mssbTypes.h"
#include "main/model/character_model.h"
#include "game/match_setup/match_loading.h"

// Loads hand item `part` (0-5, see handItemPatterns) of character slot `charSlot` into `dest`
// (allocated when NULL), from ARAM (AramCharacterFiles) or disc (CharacterHandFiles).
void* loadCharacterHandItem(s32 charSlot, s32 part, void* dest);

void updateCharacterFileLoad(void);

void* loadHandPoseEventSetFile(s32 slot, void* dest);
void* loadCharacterSelectAnimFile(s32 slot, void* dest);
void* loadCharacterModelFile(s32 index, void* dest);
void initAramCharacterFileCache(void);
s32 loadStadiumFileAsync(s32 file, s32 variant);
void cancelStadiumFileLoad(void);
void initMemoryCards(void);
void fn_80021AC0(s32 port, s32 state);
void fn_80021AC4(void);
void fn_80021AC8(void);

extern MatchFileDescriptor StadiumFiles[]; // [NUM_STADIUMS * STADIUM_VARIANT_COUNT]
extern MatchFileDescriptor CharacterFiles[]; // [NUM_CHOOSABLE_CHARACTERS * CHARACTER_FILE_COUNT]
extern MatchFileDescriptor CharacterHandFiles[]; // [NUM_CHOOSABLE_CHARACTERS * HAND_FILES_PER_CHARACTER]
// Hand pose event sets: 29 are used. The table has one more entry than that.
#define HAND_POSE_EVENT_SET_COUNT 29
extern MatchFileDescriptor HandPoseEventSetFiles[HAND_POSE_EVENT_SET_COUNT + 1];

#endif // !__FILE_CHARACTER_FILES_H_
