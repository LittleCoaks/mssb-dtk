# main/main/sound/jukebox  (.text 100.00%, 23/23 functions matched)
Status: complete

## Open questions
- The lbl_803CC1xx names are placeholders; they are not confirmed names.
- DVDPrepareStreamAsync, DVDStopStreamAtEndAsync, DVDGetStreamPlayAddrAsync and DVDGetStreamErrorStatusAsync are prototyped locally. The Dolphin dvd.h versions have different callback types. Other units declare jukeboxRemoveTrack, fn_800A88C0 and jukeboxClearQueue with other signatures; no header prototypes were added.
