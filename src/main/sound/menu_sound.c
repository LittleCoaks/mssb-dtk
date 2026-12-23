#include "main/sound/menu_sound.h"
#include "main/frontend/mb_subfunc.h"
#include "main/team_management/roster_data.h"
#include "main/sound/sound_setup.h"
#include "main/sound/menu_music.h"

// 0x80062764-0x80062948: one translation unit by its .data (docs/splits.md,
// 2026-11-21): menu sound helpers (draw-item registration, audio group pushes, per-id
// sound-effect start) and playPlayerSelectedSound.

void pushMenuSoundGroupWhenLoaded(AudioGroupRequest* request);

// Per-character menu voice volumes (0x7F = full).
u8 menuVoiceVolumes[0x24] = {
    0x6E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x00, 0x00,
};

// Per-sound-effect volumes for playMenuSound.
u8 menuSoundVolumes[0x48] = {
    0x4B, 0x7F, 0x46, 0x7F, 0x6B, 0x7F, 0x64, 0x6B, 0x75, 0x75, 0x7F, 0x5C,
    0x7F, 0x7F, 0x7F, 0x6B, 0x7F, 0x64, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x73, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x6B, 0x69, 0x75, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x00, 0x00, 0x00,
};

AudioGroupRequest menuSoundGroupRequest = { 0x25, pushMenuSoundGroupWhenLoaded, NULL };


void requestMenuSoundGroupLoad(void* item) {
    menuSoundGroupRequest.task = item;
    requestAudioGroupLoad(&menuSoundGroupRequest);
}

BOOL isSoundPlaying(SND_VOICEID voice) {
    return sndFXCheck(voice) != SND_ID_ERROR;
}

int pushDictionaryAudioGroup(void) {
    pushSoundGroup(SOUND_GROUP_ID(0), audioFileDescriptors.files[4]);
    return 0;
}

int pushChallengeSoundGroup(void) {
    pushSoundGroup(SOUND_GROUP_ID(0x31), audioFileDescriptors.files[0x26]);
    return 0;
}

void pushMenuSoundGroupWhenLoaded(AudioGroupRequest* request) {
    pushSoundGroup(SOUND_GROUP_ID(0x20), audioFileDescriptors.files[0x25]);
}

int pushMenuSoundGroup(void) {
    pushSoundGroup(SOUND_GROUP_ID(0x20), audioFileDescriptors.files[0x25]);
    return 0;
}

SND_VOICEID playMenuSound(int index) {
    return sndFXStartEx(menuSoundIDs[index], menuSoundVolumes[index], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
}

static inline SND_VOICEID startMenuVoice(u8* vol, u16 id) {
    SND_VOICEID voice = sndFXStartEx(id, *vol, SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
    sndFXCtrl(voice, SND_MIDICTRL_REVERB, DEMO_VALUE(95, 0));
    return voice;
}

SND_VOICEID playPlayerSelectedSound(int charID) {
#if VERSION >= VERSION_US
    Static_Stats_Tables.useAltVoiceIndex = 1;
#endif
    return startMenuVoice(menuVoiceVolumes, characterSelectedSounds[findCharacterID(charID)]);
}

// Asks menuMusicTask to stop the second menu voice.
void stopMenuVoice2(void) {
    menuMusic.stopping2 = TRUE;
}
