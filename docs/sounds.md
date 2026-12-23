# Sounds

[sound_ids.h](../include/main/sound/sound_ids.h) names the sound groups, the sound effects and the audio files. This page explains how they fit together.

## Groups, files and ids

MusyX, the sound library, keeps sounds in **groups**. A group has to be pushed before its sounds can play. The game has 55 group numbers and uses 49 of them. A group holds either sound effects or songs.

A sound effect has one **id** in the whole game, from 0 to 792, whatever group it is in. Play it with `sndFXStartEx(id, volume, pan, studio)` or one of the functions below.

`audioFileTable` lists the **files** on the disc, and each file has one or two groups. `SOUND_FILE` names its entries.

| Function | Takes | Sounds |
|---|---|---|
| `playSoundEffect`, `playSoundEffectAtPosition` | an id, `SFX_...` | the match, 337 to 438 |
| `callSfx` | an id, `SFX_MINI_...` | minigames, 726 to 782. It stops the game if a minigame isn't running. |
| `playCharacterSound` | a character and a `VOICE_...` | the 13 sounds of a character |
| `playStadiumHazardSound` | a `<STADIUM>_SOUND_...` | the stadium that is loaded |
| `playChallengeSound` | a `CHALLENGE_SOUND_...` | Challenge mode, 644 to 712 |
| `playPlayerSelectedSound` | a character | what a character says when picked, `SFX_SELECTED_...` |

The last four add the number to a base or look it up in a table, so the constants are positions in the group. The comment on each enum has the first id.

Sound effects of the menus, `MENU_SFX_...`, are in a group that is always loaded, so they work everywhere. Most other sounds are silent outside their mode, because their group isn't loaded.

## The demos

The demos number the groups and the ids from the other end. `SOUND_ID`, `SOUND_GROUP_ID` and `VOICE_ID_BASE` in `mssbTypes.h` convert the numbers, and the names already use them. Write every number as the finished game has it.

## Where the names come from

- **Groups:** the sound data on the disc lists the ids in each group.
- **Character voices:** the debug sound test has the developers' own labels, in the order of the 13 sounds.
- **Everything else:** the code that plays the sound. The name says what happens in the game at that moment. Nobody has checked the names by ear.

A comment with "probable" marks a name that the code suggests but does not prove. Ids that nothing plays have no name.

Challenge mode also plays sounds from codes inside its message texts. The `CHALLENGE_SOUND_TALK_...` names come from who speaks in the messages that contain the code. Bowser Jr. speaks in every message with his sounds. For the other captains it is the most common speaker, and it fits the order of the win and loss sounds.
