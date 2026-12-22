#ifndef __GAME_SOUND_M_SOUND_H_
#define __GAME_SOUND_M_SOUND_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

BOOL addToCircularBuffer(u8 arg1, u8 arg2, u8 arg3);
void sound_startReplayQueue(void);
void setStadiumSoundReverb(int stadiumID);
void sound_getCameraListenerVectors(Vec* pos, Vec* dir, Vec* lookDir);
void sound_removeListener(void);
void sound_removeAllEmitters(void);
void updateAndRemoveStadiumEmitter(int emitterID);
void sound_updateListener(struct SND_FVECTOR* pos, struct SND_FVECTOR* dir, struct SND_FVECTOR* heading);
void sound_addListener(struct SND_FVECTOR* pos);
void updateOrRemoveEmitter(int emitterID, Vec* pos, Vec* vel);
int initializeStadiumObjectEmitter(int soundId, Vec* pos, Vec* vel, int arg);
void sound_removeEmittersAndListener(void);
void initializeSoundEmitters(void);
void transitionToReplay(void);
void queueSceneMusic(int arg0);
BOOL fadeInMusicStep(u32 arg1, u8 arg2);
BOOL fadeOutMusicStep(u32 arg1, u8 arg2);
void makeSoundOfBallBouncing(void);
void handleGameSound(void);
void sound_updateFrame(void);
void soundControl(void);
void sound_initMatchSound(void);
void updateCrowdSounds(void);
void newAtBatPlaySound(void);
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
void sound_resetVolume(void);
void playOverSounds(long frames);
void sound_fadeOutMusic(void);
void sound_stopAllForExit(void);
BOOL sound_playCrowdSequence(int index);
void sound_playSequence(int index);
void sound_relocateSoundTables(void);

#endif // !__GAME_SOUND_M_SOUND_H_
