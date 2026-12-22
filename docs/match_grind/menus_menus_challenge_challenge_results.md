# menus/menus/challenge/challenge_results  (.text 100.00%, 16/16 functions matched)

Status: complete

## Open questions
- Keep a local pointer to challengeRecruitMask and keep challenge_buildRecruitMask out of line (`#pragma dont_inline`, known debt) so the scan stays out of challenge_prepareToyField. The menus module uses high and low relocations at .text+0x4C3FA and +0x4C406 for 0x80361C18; it clears 54 bytes, the tracker stride is 0x34, the saved unlock bytes start at 0x80361B20, and the load at 0x800411BC sets a copy length of 0xF7 that excludes the mask.
