#include "main/sound/File_0x800628d4.h"
#include "main/frontend/mb_subfunc.h"
#include "static/UnknownHomes_Static.h"
#include "main/sound/File_0x80021410.h"
#include "main/sound/File_0x80062a94.h"

// 0x80062764-0x80062948: one translation unit by its .data (docs/splits.md,
// 2026-11-21): menu sound helpers (draw-item registration, audio group pushes, per-id
// sound-effect start) and playPlayerSelectedSound.

typedef struct DrawItemRequest {
    /* 0x00 */ s32 id;
    /* 0x04 */ void (*callback)(void);
    /* 0x08 */ void* item;
} DrawItemRequest;

void onMenuSoundGroupLoaded(void);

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

DrawItemRequest menuSoundGroupRequest = { 0x25, onMenuSoundGroupLoaded, NULL };

extern u16 characterSelectedSounds[0x22];
extern u16 menuSoundIDs[];
extern void requestAudioGroupLoad(void* request);
extern void pushSoundGroup(s32 id, void* block);

void requestMenuSoundGroupLoad(void* item) {
    menuSoundGroupRequest.item = item;
    requestAudioGroupLoad(&menuSoundGroupRequest);
}

BOOL isSoundPlaying(SND_VOICEID voice) {
    return sndFXCheck(voice) != SND_ID_ERROR;
}

int pushDictionaryAudioGroup(void) {
    pushSoundGroup(0, audioFileDescriptors.files[4]);
    return 0;
}

int pushChallengeSoundGroup(void) {
    pushSoundGroup(0x31, audioFileDescriptors.files[0x26]);
    return 0;
}

void onMenuSoundGroupLoaded(void) {
    pushSoundGroup(0x20, audioFileDescriptors.files[0x25]);
}

int pushMenuSoundGroup(void) {
    pushSoundGroup(0x20, audioFileDescriptors.files[0x25]);
    return 0;
}

SND_VOICEID playMenuSound(int index) {
    return sndFXStartEx(menuSoundIDs[index], menuSoundVolumes[index], 0x3F, SND_STUDIO_DEFAULT);
}

static inline SND_VOICEID startMenuVoice(u8* vol, u16 id) {
    SND_VOICEID voice = sndFXStartEx(id, *vol, 0x3F, SND_STUDIO_DEFAULT);
    sndFXCtrl(voice, 0x5B, 0);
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
