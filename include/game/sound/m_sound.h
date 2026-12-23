#ifndef __GAME_SOUND_M_SOUND_H_
#define __GAME_SOUND_M_SOUND_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

// Minigame sound ids, then a 0 that ends the list.
#define MINIGAME_SOUND_ID_COUNT 57


// What soundControl plays, by the moment that asks for it. Up to 0x12 they index crowdSequenceTable.
typedef enum MUSIC_TRACK {
    MUSIC_TRACK_NONE = -1,
    MUSIC_TRACK_GAME_START = 0, // also the home run in practice
    MUSIC_TRACK_GAME_END = 1,
    MUSIC_TRACK_INNING_CHANGE = 2,
    MUSIC_TRACK_HOME_RUN = 3,
    MUSIC_TRACK_CUTSCENE = 4,
    MUSIC_TRACK_MINIGAME_WON = 5,
    MUSIC_TRACK_MINIGAME_START = 6,
    MUSIC_TRACK_MINIGAME_LOST = 7,
    MUSIC_TRACK_STAR_CHANCE_CUTSCENE = 8, // camera script event 0x60 on the versus screen
    MUSIC_TRACK_SCOUT_MISSION_VS = 9,
    MUSIC_TRACK_SCOUT_MISSION_WON = 0xA,
    MUSIC_TRACK_SCOUT_MISSION_FAILED = 0xB,
    MUSIC_TRACK_CHALLENGE_MINIGAME_WON = 0xC,
    MUSIC_TRACK_CHALLENGE_MINIGAME_LOST = 0xD,
    MUSIC_TRACK_NEW_RECORD_FIRST_PLACE = 0xE,
    MUSIC_TRACK_NEW_RECORD = 0xF,
    MUSIC_TRACK_STAR_CHANCE_VS = 0x10,
    MUSIC_TRACK_BATTER_CELEBRATION = 0x11,
    MUSIC_TRACK_SCOUT_MISSION_AT_BAT = 0x12,
    MUSIC_TRACK_STAR_DASH_STAR_HELD = 0x13, // sound effect 0x2ED while a player holds the star
    MUSIC_TRACK_STADIUM = 0x15, // streamed
    MUSIC_TRACK_REPLAY = 0x16, // streamed
    MUSIC_TRACK_HOME_RUN_END = 0x17 // streamed
} MUSIC_TRACK;

BOOL queueStreamCommand(u8 command, u8 streamId, u8 volume);
void sound_startStreamCommandQueue(void);
void setStadiumSoundReverb(int stadiumID);
void sound_getCameraListenerVectors(Vec* pos, Vec* dir, Vec* lookDir);
void sound_removeListener(void);
void sound_removeAllEmitters(void);
void updateAndRemoveStadiumEmitter(int emitterID);
void sound_updateListener(struct SND_FVECTOR* pos, struct SND_FVECTOR* dir, struct SND_FVECTOR* heading);
void sound_addListener(struct SND_FVECTOR* pos);
void updateOrRemoveEmitter(int emitterID, Vec* pos, Vec* vel);
int initializeStadiumObjectEmitter(int soundId, Vec* pos, Vec* vel, int emitterType);
void sound_removeEmittersAndListener(void);
void initializeSoundEmitters(void);
void stopStreamedMusic(void);
void queueSceneMusic(int volume);
BOOL fadeInMusicStep(u32 framesLeft, u8 volume);
BOOL fadeOutMusicStep(u32 framesLeft, u8 targetVolume);
void makeSoundOfBallBouncing(void);
void handleGameSound(void);
void sound_updateFrame(void);
void soundControl(void);
void sound_initMatchSound(void);
void updateCrowdSounds(void);
void stopCrowdReactionSounds(void);
void adjustBallSoundEffectBasedOnHeight(void);
void initializeSounds(void);
u32 playSoundEffectAtPosition(int soundNumber, f32 x, f32 y, f32 z);
u32 callSfx(int soundId);
u32 playCharacterSoundScaled(int charID, int soundCode);
u32 playCharacterSound(int charID, int soundCode);
u32 playSoundEffect(int soundNumber);

// Played when any fielding ability activates (laser, quick throw, sliding,
// tongue, suction, magical and super catches).
#define SFX_FIELDING_ABILITY 0x1A8
// Played when a star is earned or awarded (pitcher.c and stadium_star.c).
#define SFX_STAR_EARNED 0x19D
void sound_resetVolume(void);
void fadeOutMusicOverFrames(long frames);
void sound_fadeOutMusic(void);
void sound_stopAllForExit(void);
BOOL sound_playCrowdSequence(int index);
void sound_playSequence(int index);
void sound_relocateSoundTables(void);

// sound_crowd_EffectsStruct.crowdReactionStage. The stage only goes up, except that stopCrowdReactionSounds resets it.
// Nothing sets 3 to 8. The tests are "less than" (m_sound.c), so 9 only has to be above CHEER (2) for a home run or a
// foul to replace any earlier stage. Why 9 and not 3 is not shown by the code.

typedef enum _CROWD_REACTION_STAGE {
    CROWD_REACTION_QUIET = 0,
    CROWD_REACTION_BUILD_UP = 1,
    CROWD_REACTION_CHEER = 2,        // also set when a runner is out during play
    CROWD_REACTION_HOME_RUN_OR_FOUL = 9, // a home run, or a foul ball that stays foul
} CROWD_REACTION_STAGE;

extern u8 characterSoundGroupIds[]; // [NUM_BASE_CHARACTERS]
extern u8 stadiumSoundGroupIds[8];
extern u16 minigameSoundIDs[MINIGAME_SOUND_ID_COUNT + 1];
extern u8 minigameSoundVolumes[60];
extern u8 coinSoundCooldownFrames[4];

#endif // !__GAME_SOUND_M_SOUND_H_
