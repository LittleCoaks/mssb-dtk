#ifndef __SOUND_MENU_SOUND_H_
#define __SOUND_MENU_SOUND_H_

#include "mssbTypes.h"
#include "musyx/musyx.h"

SND_VOICEID playPlayerSelectedSound(int charID);

SND_VOICEID playMenuSound(int index);
BOOL isSoundPlaying(SND_VOICEID voice);
void requestMenuSoundGroupLoad(void* item);
int pushMenuSoundGroup(void);
int pushChallengeSoundGroup(void);
int pushDictionaryAudioGroup(void);
void stopMenuVoice2(void);

#endif // !__SOUND_MENU_SOUND_H_
