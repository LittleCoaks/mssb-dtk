# What the demos do differently

`US_DEMO` and `JP_DEMO` were built on 2005-06-07, 15 days before the Japanese release, so they show the game shortly before it was finished. This page lists the functions that behave differently. [versions.md](versions.md) has the structs, tables and numbers, and the macros that select a version.

Unless a row names one of them, it is true of both demos. "The finished game" is the Japanese release and the later ones. Everything here was read from the code. Nobody has checked it in the running demos, so "bug" means that the code looks wrong.

In the source, `#if VERSION >= VERSION_JP` marks the code that the demos lack. The comment on the line says what they do.

## Boot, menus and saves

### Boot, main loop, files

| Function or file | In the demos |
|---|---|
| boot_scenes | No health warning. An extra opening screen with artwork and a jingle; it ends after 600 frames or on START/A, with a 30-frame fade. No opening movie, and the title never goes to a movie or demo match but restarts its sound. No active decoder calls. Only START picks the title port. Pressing START switches on the 3,600-frame idle reset. The US demo uses the red logo colour like the release, the JP demo the blue-green one. |
| text/main | Shows a "trial ended" screen (180 frames; 3,600 idle frames also end the trial). Checks reset first in the main loop. No disc read timeout; a disc error doesn't mute or pause. OSResetSystem gets 0, not 1. |
| rel_loader | Keeps its own records, always turns progressive scan off, doesn't wait for the music at game end. After a match it returns to the title screen, and to the menus only if the player quit. |
| build_date | US demo "05/06/07-21:39:14", JP demo "05/06/07-22:12:40" |
| dvdsys, disk_read | No ARAM copy without decompression. Thread priorities 30/14, not 14/8. The semaphore is set up for every file. |
| graphics | Draw thread priority 15, not 12 |
| character_files | Another ARAM pack size; StadiumFiles row 14 is Mario Stadium's file |
| process_code_update | Message without a step number |

### Sound and movies

| Function or file | In the demos |
|---|---|
| character_tables | Music only for Mario Stadium and Peach Garden, one stream less (home-in is stream 13, not 14), smaller replay/result/victory files, no superstarStatBonus, lower default scores, inningSetting byte 0x25 is 0 |
| sound_setup | 58-row audio file table, lower levels, reverb mix 0.4, one more menu volume entry |
| menu_sound, menu_music | Voice reverb 95, not 0. Another volume and sound for the second voice; the fade rises from 0. |
| jukebox | 48000 trigger samples, not 12000. Stop ends playback at once. An extra function, `jukeboxNext`, skips to the next track. |
| movie | No pause function. Close and stop don't check first; the decode result isn't kept. Skipping a Challenge movie uses movie_stop. |

### Menus

| Function or file | In the demos |
|---|---|
| character_select | Only Mario and Wario can be captains; others show texture 0x36. No random captain; every direction goes to the next free captain. A random character can be one a team already has. The message box doesn't unlock reset; its element numbers are one lower. |
| mb_subfunc | Random stadium is only Mario Stadium or Peach Garden. teamLogoDetermination always ends on the captain's first team name. setVariantsSelected has no NONE check. Fades use a fixed step per frame; a fade-out steps each channel. setupChallengeTeams also places the player's own team on resume, sets no handedness, and sorts chemistry with a bug (`list[side]` for `list[a]`). Star pitch/swing numbers are one lower. |
| challenge_progress | Scout mission table has 3 values; star buffs about half |
| stat_rating | Factors 0.28 / 0.27 / 9.0, total 10 |
| start_game | Removes the menu background on the Challenge back path |
| star progression, check_stars_move, star moves page | Text is hidden unless the difficulty is strictly higher |
| control_options, game_settings | No sound for L/R page switch. The Challenge mode values are set only while the settings aren't initialized yet, so later visits show the last values. `stadiumSelect` and `initGameSettingsScreenState` are part of `updateGameSettingsScreen` |
| game_setup_screen | Same controls header in Challenge |
| check_stars_menu | Doesn't draw the star list |
| scout_flag_menu | No Bowser Jr. case |
| menu_header | Title colour comes from an invisible record, title animation is replayed, ticker has no strings, one more row |
| z_menu | Portrait also shown on the star moves page. Animation 289/0x1AC isn't restarted; 0x19A is. |
| sprt | Layer records note layer 5 (unused). OSReport when layer 5's matrix changes. |

### Team management

| Function or file | In the demos |
|---|---|
| team_management | Closing the Z menu makes no sound. The L/R page sound plays even if the page is open. X works on the confirm button. Y refuses only in a Challenge game on two menu types, opens the star menu without sound, and has no superstar check. In 2P, A starts at once; only the last team plays its exit animation. The high-chemistry copy uses 4 of 9 bytes (bug). The batting order is set again after resuming a Challenge game. Handedness isn't saved. Leaving during a game closes the menu header. |
| team_management_load | One big function. Looks only at charIsStarred/superstarUnlocked, hides both marks, plates one lower. The fielding screen reads team 0's stars for both teams (bug). |
| team_management_screens, star moves page | Uses the in-game table's record numbers for four records in a game. Has one more record to close (0x1CA/0x130). |
| battingOrderProcessInputs | X on "done" plays the denied sound. The superstar button changes only the open screen's marks, and plays them backwards to take the star away. |
| moveCursor, showHighChemTeammates | The frame reset misses the cursor (bug). The chemistry list stops at the first empty entry. |
| team_management_screens, open | Checks a mission by the character's own number, wrong for colour variants |
| animateSwap | Looks only at charIsStarred, hides both marks without it, restarts the mark from frame 0, not 15 |
| startEnterRoster, startRosterViewChange | Old chemistry marks stay on. Star marks are set again at every screen change. |
| startCursorToConfirmInGame | A separate demo-only function; hides chemistry marks twice |
| updateCursorMove | Field-screen marks continue from their frame. When both teams have confirmed, it starts the exit itself, for this team only, and doesn't clear waitingForOtherTeam. |
| team_management_screens, cancel swap | Also plays back on the character under the cursor |
| team_management_screens, scene removal | Clears `lbl_803C3B10` and `lbl_803C3B14`, which are never read |
| orderchange, transferStatsToInMemRoster | Superstar adds 10 to both ball speeds and a fifth to the other stats. cursedBall is untouched; swapCharIsStarred isn't updated. |
| orderchange, nextRandSeed | A real function, not inlined |

### Model and effects

| Function or file | In the demos |
|---|---|
| applyMorphTrack | Shows the buffer the last call wrote and flips all buffers at the start. Writes back one address range at the end, not one per entry. |
| bindMorphTracksToActor | Same behaviour; the work is in the function itself, not a helper |
| model | blendScale of Yoshi, Koopa, Pianta, Noki etc. is set once at setup, not every frame. The 13th object loads the same animation bank as the others. loadSingleCharacter always asks for the lineup's first entry. Hand items aren't taken over from a character that is gone. Restored animations keep their frame, not +1. Huge-animation drawing doesn't set GXSetZCompLoc. An unused function has a pointer bug and always returns 0. |
| hand_foot_effects | No switch for animation effects, no first-frame flag for Mario's hand fire. Knockback dust doesn't check for Boo or which foot is down. |
| hand_items | No NULL check; special bat left as is |
| particle_effects | Other draw order values: burst/trail/ring 1, skid marks 0, firework 2, Daisy/Peach star 1, others 0. Drawing leaves the scene fog on. Reset doesn't stop drawing meanwhile. Skid marks don't set the depth mode. Rotating particles are counted and freed only with their group. |
| slide_effect, terrain_effects | No Ball Dash dust, grass gravity 0. Only bone 'F' is mirrored. |

### Memory card and save

| Function or file | In the demos |
|---|---|
| mcard | Load and save take values one by one, with no request record. mcardLoad sets the job number like the European release. The checksum is always written and checked. The file check always takes the caller's serial number. The write task doesn't look for a removed card and frees the save image itself. The read task ends one frame later. No mcardCrc16. |
| Save layout | Challenge slots come before the options. No block headers or CRC; one total size word (0xD514) is checked on load. No ARAM backup. |
| save_data | A new save stores `g_System._1E` as the rumble setting (bug). Storing or loading a slot copies the whole mirror size over the fields after the team management copy (bug). applyLoadedSaveData ORs in systemByte1E. Mode 4 loads only the two tables; mode 8 restarts a slot but keeps what carries over. |
| memoryCardTask | 31 steps of its own. Asks before creating a file. While creating, it looks at the task only during the 70-frame timer, so a longer save is never noticed (bug). No closeRequested when the card is removed. |
| writeSaveTask | IO errors are treated like any failure. Always shows the failed message and waits for it to close. |
| checkCardTask, startMemoryCardCheck | The first shows the "no card" message itself and waits. The second clears cardDeclined. |
| memoryCardCheckTask | Always checks, 29 steps, no "read failed" or "IO error" steps. "No" to delete does nothing. Messages stay until answered. |
| mcard_scene | Reset is locked while the card is in use, like US and unlike JP. An extra slot load/save task is never called; `unused_loadSaveTask` is absent; `unused_loadSaveSlotTask` doesn't count a wrong device as an inserted card. |
| mcard_message_box | The OK box still handles input in the frame it is asked to close and returns YES. The yes/no box can't be asked to close. The waiting message closes when the card timer runs out. resetAllowed isn't changed. The US demo uses sprite ids 419–421. |

## Menus, Challenge mode, debug module and SDK

### SDK

| Function | In the demos |
|---|---|
| dvd `stateBusy`, `cbForStateBusy`, `stateReady` | One more command, 16: stop the motor. The library remembers it and restarts the disc before the next command. |
| dvd `cbForStateError` | Sets the fatal state itself; in the finished game each caller does. |
| card `DoMount` | Reads the card's vendor. Cards of vendor 0xEC could use 512-byte pages, but only in a fast mode that nothing in the demos seems to turn on. |
| card `__CARDWritePage`, `__CARDEraseSector`, `BlockWriteCallback`, `__CARDWrite`, `SetupTimeoutAlarm` | Work with the card's page size. With 512-byte pages there is no erase first, and the time limit goes by block count. |
| vi `getTiming`, `VIConfigure`, `VIGetTvFormat` | Know a TV format 7 whose timing is set from outside (nothing seems to set it). |
| vi `__VIInit`, `VIConfigure` | Choose the clock by scan type, not by TV mode. |
| `WriteUARTN` | Does not turn interrupts off while writing. |
| `DBQueryData` | Restores interrupts only where it turned them off. |
| `SISetSamplingRate` | The second NTSC entry is 14 lines, 19 times (finished game: 15 lines, 18 times). |

### Debug

| Function | In the demos |
|---|---|
| character viewer | One set of motion files, no hand models, no ground texture. Clears 0x3120 bytes on leaving (finished game: 0x3154). |
| skin test | No models. |
| sound test | No sound files in its file table. Sound numbers in the demos' order, some other volumes and song values. |
| stadium viewer, test scenes | Peach Garden's practice row uses the minigames' file. |

### Captain select, title, main menu, options, records

| Function | In the demos |
|---|---|
| `captainSelectScreen_manager` | No fade in at the start and none out in Challenge mode. Same grid closing in all modes. Prints to the debug console. Exhibition fills the teams at random and goes straight to stadium select. |
| `captainSelect_initScreen`, `_APress`, `_checkForNewPlayer` | Second cursor starts on Wario (compares the cursor with a character number, a bug). A new player keeps the CPU's captain, only A/B of player 1 are kept, random state is not cleared, no cancel sound. |
| `captainSelect_updateCursors` | Checks "both captains locked" itself; `captainSelect_checkCaptainsLocked` does not exist. The captain's voice plays at once on A. In Challenge mode A does not lock the captain. |
| `captainSelect_loadChallengeCaptainRoster` | Does not reset the saved lineup. |
| `captainSelect_initState` | Restarts the team panels on the way back. |
| `resetForMainMenu` | Plays the header's closing animation. |
| `captainSelect_loadLights` | Uses the current stadium's lights. |
| `captainSelect_handleInputs` | With two players only A/B are read. No sound on closing details. R ignored while a direction is held. |
| `captainSelectScreenInputs` | R does not pick at random, Z does not open details. |
| `captainSelect_BPress` | Hides the model on cancel. |
| `captainSelectLoad_transferModel` | Sets the pose even if the first captain is not locked. |
| `title_checkMemoryCard` | No memory card check. |
| main menu | Cursor stops only on Exhibition and Mini Games. Memory card always counts as declined. Other fade places, none to captain select or options. Leftover unused "new game / continue" step. Bowser's Castle unlocked at the card check. Random match setup always uses the two fixed teams. |
| options | Overlay goes away as soon as the screen starts closing, no fade. Overlay animation starts at frame 0. Only the chosen value's mark is hidden. Second name picture not set, two texture overrides go to record 2. |
| records | Fades in before the page starts. Grand Prix record does not copy the character and works out the place from the best medal. MVP page draws with the dictionary's functions. |
| `challengeBoard_draw`, `dictionary_drawModels`, records MVP page | Do not switch back the early depth test at the end. |
| menu music | The two songs are in sound group 0x17, songs 1 and 2 (finished game: 0x1F, 0x13 and 0x14). |
| `fn_2_1A608` | Unused ten-second timer task. |

### Challenge mode

| Function | In the demos |
|---|---|
| `challenge_playMovie2Task`, `3Task` | No movies on the disc: opens an empty record, goes on if that fails, skips the pauses. |
| `challenge_openingTask`, `challenge_boardMain` | Green screen clear colour when leaving the opening, on the board fade in and after the ending. The board saves with `MCARD_OPERATION_SAVE_CHALLENGE`. |
| `challengeModeScreen`, `challenge_endingTextTask` | No stream 13 music. The scene fades right after the scroll and the music is not faded. |
| `challenge_playerGrowthTask`, `challenge_showPostGameGrowthTask` | Header label unchanged. A also closes the item history. Always starts on the first page. Player not put in the standing state on the map. |
| `growthRoster_updateNonSuperstarPlate` | No check for recruited characters. |
| `challengeShop_task`, `challengeShop_updateRowSoldMark` | Lets the player buy the item already held. No mark for it, no animation after a scroll. |
| `challenge_showEndingTeamTask` | Timers 240 and 360 frames (finished game: 100 and 180). |
| `updateMenuSceneActors` | Hands stay on the first frame of their animation. |
| `challengeMap_warpTask` | Warp object reacts at timer 18 (finished game: 12). |
| `challenge_updateCastleOpeningLightning` | Finished lightning stays on screen. |
| debug menu | No sounds on the coins row. |
| map actors | Run-away always goes to node 40 and stops. No looping win, lose or tie poses. Patrolling host is put exactly on the node. Every captain walks at 0.04. |
| `mapEvent_*` results | Hold the pose for a set time, not until the animation ends. `playerBeatsHost` 60 frames (finished game: 360). `playerTie` uses the losing pose. |
| map models | No character models. Always hand category 5. The blend is not restarted on bat and pitch animations. The mirrored argument is ignored. No special blend for Yoshi and Wario. |
| tables, messages | Map nodes 22 to 24 and one object lie elsewhere. Arrows stay on screen in scripts 601 and 602. |
| save file menu (`challenge_save_select`) | Close and leave are one step. Opens without a card. Action cursor not set on opening. A failed save after the ending asks again. Continue and "strong first" read the file from the card again. The list does not wrap. Delete shows "deleted" only for OK or declined, retry goes back to choosing. |
| `challenge_save_select_ui` | Closes without an animation. No shop mark on files without an item in some redraws. Empty file under the cursor not marked on opening. After a cancelled copy the cursor stays on the other file. Saving shows the captain again. Item wait frame 21 (finished game: 10), item picture override 1 (finished game: 4). |

### Character and stadium select

| Function | In the demos |
|---|---|
| `css_startMenuHeader` | No separate header for unlocked superstars. |
| `css_applyChallengeOpponentPreset`, `css_loadScreen` | Loads preset rosters for both teams in every mode (Exhibition picks one of four pairs), then gives both teams positions. |
| `css_loadChallengeOpponentRoster` | Slots of recruited characters are empty (-1), not 0x36. |
| `css_confirmTeam`, `css_updateLineupEditor` | No CPU difficulty question. Leaving with R clears the swap and plays no sound. No sound on a variant change. Last cursor position not kept. |
| `copyInfoToInMemRoster`, `cssResetRosterStruct` | No saved handedness. Saved positions are not checked for duplicates. |
| `characterSelectABDirectionInputs`, `closeZMenu` | No sound on switching detail pages or closing them. |
| `characterSelectBPress` | Does not check that the slot is filled. Lineup cursors and swap state not reset on return to captain select. |
| `characterSelectControls` | With two players input waits for the cursor lock. L plays its sound for characters without variants. Y plays the cancel sound, in Challenge mode too. |
| `css_randomFillByChemistry` | Locks characters again and marks only this team's variants. |
| `team_select_ui` | Star moves page has its own character panel. Main details page restarts its animation on every redraw. Lineup edit does not check that a character was picked. The swap mark uses the field position as roster slot (demo bug). Main menu does not fade in, and the background task starts only there. |
| `selectStadiumScreen` | No game settings screen: confirm fades to the match at once with the attract-mode settings. Back goes to captain select with only the captains taken. |
| `stadiumSelectControls` | Cursor stops only on Mario Stadium and Peach Garden. R does nothing. A and B do not wait for the last step. |
| `stadium_select_ui` | The other four stadiums always look locked. The second picture does not show the lock. The scene goes on after its removal. |

## The match

### Match flow, menus, screens

| Function | In the demos |
|---|---|
| rumblePlayer calls (batter, pitcher) | the caller passes the team's controller port. `fielder.c` and `runner.c` still pass the team number, so they rumble the port with that number |
| isSkipButtonPressedForPlayer, checkForButtonPressToSkip | in minigames only the port that pressed Start on the title screen can skip |
| control options (initGameState, pause menu, landing marker) | stored by port but read by team |
| initGameState | extra-innings limit is the inning count, without 3 extra |
| initMatchSettingsAndStartLoad | doesn't clear demoExitLoadCancelled, challengeMinigame_baseCoinsEarned, bJMatchRelated |
| exitToMenuControl | doesn't stop streamed music |
| _prolog, pause menu exit | after a match the demos go to the title screen; only a match that was quit goes back to the menus |
| loadMatchFiles, gameStartMovie_update | no loading tip texture |
| pause menu | exhibition pause has only resume, how to play and quit; opening it doesn't pause animations or restart particles; loadingCatcher stays set in one case; no Challenge headers; no Practice exception for the page indicator; header handled differently on closing; championship HUD starts at step 1; home run ticker state not recorded |
| demo_checkForExit | prints a debug line; waits for a running disc load, doesn't cancel it |
| initializeGame | both teams always start with five team stars |
| baseballMatchSimulation | also loads the next batter's models during a pause |
| endPlayAndPickNextStatus, newPitch, practiceNewBatter | never switch animation effects off and on |
| endAtBatNonHit | no limit on the music fade; doesn't stop music before a replay |
| handleDeadBall | bug: marks the runner from second twice, not the one from third; leaves the contact result "in air" |
| checkIfPlayOver | clears the play-over flag after 90 frames; a foul that ends the game ends the play after the short wait; scout result after a steal or pickoff shown only for the "steal second" mission |
| processScoreChanges | holds back runs also on home runs and ground rule doubles when the last-out rules apply |
| postReplayBatterCelebration, homeRunTrot | don't hold the last picture; one step fewer; homeRunTrot can be skipped later, and then jumps to 31 frames before the end |
| homeRunEnd | frame counter cleared one step later |
| starChanceVsScreen | finishes in the cutscene step |
| chooseVsScreenSituation | checks for Bowser's last match, not map place |
| vsScreen_getTyingRunThreat | bug: start value -1 counts as true, so the result is always 1 or 2; signed score difference, doesn't check who leads |
| championshipScreen | no captain loading, no captain voice, camera scene 104 |
| endOfMatch | camera script stopped before the fade; music not stopped at the end; a HUD load step not cleared |
| endOfGame_menuControl | leaves the screen after 1200 frames; cursor can't move to the stat book |
| matchEndGameScreenFunction | music starts before the MVP is loaded |
| endGame_memoryCardSaveStep | never saves after the MVP screen |
| mvpScoreboard_init | same options in Challenge mode |
| startChallengeModeMatch | coins cleared only for Challenge matches; long match goes by Bowser's last matches, not map place |

### Camera

| Function | In the demos |
|---|---|
| CAM_CMD_WAIT_LAST_FRAME, CAM_CMD_SET_SCENE_LENGTH | the picture is held when the next scene sets its length (unless a fade or hold is running), not at the last frame |
| crossfade and hold picture | use the running camera script, not script 0 |
| camera commands 103 to 106 | don't exist (championship pose wait, hold picture, championship skip, stadium lights) |
| CAM_CMD_BEGIN | doesn't clear trackBoneInd |
| camera_replay | strikeout replay is one of three at random; the finished game always takes the second |
| camScript_getTargetPosition | takes one bone sample, not up to three; no special case for the fielder of a big catch |
| camScript_updateView | also smooths the first frames of a new target |
| loadFielderModelsTask | also loads the captain's model again; no check for an empty slot |
| championship scripts | two scripts, three copies each; wait for the captain's animation, not a fixed pose time; no stadium lights; no command turns skipping off while models load |
| big catch replay | follows the flying ball and freezes the match for 20 frames before the catch |
| star chance play over | one motion for left- and right-handed batters |
| strikeout replays, hit celebrations | don't follow the bone every frame |
| home run celebration | doesn't wait at least 180 frames |
| animSetupEntries rows 41, 42 | runners on second and third face -35 and -125 degrees, against -43 and -130 |

### Pitching and batting

| Function | In the demos |
|---|---|
| getAdjustedPitcherStamina | negative amounts become 0, so stamina never goes down |
| pitcherRelief_pickReliever | candidate must be above the limit, not at it; reads the class of roster entry 9 |
| pitcherAISelectPitch | one set of charge pitch odds, whatever runners are on |
| pitcherAINewBatter | no extra wait on the first pitch of a scout mission |
| batterHumanControlled | doesn't clear isStarSwing at the start of a swing |
| animateStarHits_Pitches | star hit effect doesn't start while the star pitch effect is on |
| contactWord_update, contactWord_loadModels | star overlay alpha changes every frame; keeps the same task |
| batterSwingTrail_draw | only the counters freeze, not the whole trail |
| charge effects | second slot used whenever the first isn't the actor's; stopAll stops the glows but leaves the slots in use |
| pitcher fire effect | its unused storage is 12 words, not 15 |

### Ball and fielding

| Function | In the demos |
|---|---|
| ballVisuals_updateLandingMarker | hidden while the ball is invisible, not for Peach's and Daisy's swings |
| ballAnimations | ball shown until 10 frames after the hit state, against 1 |
| fake landing spot | no Peach and Daisy distances (fielderActionConstants has 39 entries) |
| recordFoulBall | foul text shown even when a foul bunt is the third strike |
| liveBallHitPhysics | Daisy's effect not ended when the ball is touched early |
| ballCollisionLogic | in a pit, a landed ball can also be called foul |
| setDefaultInMemPitcher, fielder.c | never set or clear unused_pitcherIsFielder |
| fielderKnockback | no early exit when the countdown is 1 or less |
| autoMovement10_HasBall | doesn't check that the fielder still covers the base |
| fielderDust_draw | writes the Z buffer |
| processFielderKnockout | doesn't clear the catch animation frames |
| fielderOnFirePosAndVelo, fielder_setOnFire | don't count frames on fire; knockback goes on after the fire |
| updateVariablesPostCatch, mag_BirdoSlidingCatchSetCoordinates | don't clear Peach's hidden ball flag; handled-ball mission leaves out jump and clamber catch missions; "safe" text up to 120 frames after reaching home, against 60 |
| checkForCatchBallAction | bobble knockback starts during the catch animation; no fielding practice check |
| jumpSetPosAndVelo | running into something only stops the jump |
| wallSplat_setPosAndVelo | uses the fielding team's rumble also in minigames |
| fielding_updateFacingAndCollisions | no pause check |
| selectBestFielder | when A is within the threshold, B's distance also becomes 0 |
| moveFielder_CheckForAndSetJump | a collision keeps the dash |
| autoMovement17_runningOffField | a fielder on fire also loses the ball |
| autoMovement5, updateBallLandedFielderSelection | distance limit 20 against 15; ball speed limit 0.2 against 0.25 |
| fielderTrackingBall_initialVariableSetting | no exception for egg swings |
| fielding_assignCutoffFielder | a cutoff man standing still keeps the job |
| setInitialFielderMovements_CoverBases | catcher keeps home when he goes for the ball |
| updateFielderPosition_checkFielderCollision | no wall check in Toy Field; unclimbable walls left out; a thwomp gives "pushed" |
| setStandingOnBaseVariables | a fielder with the ball keeps a base someone else covers |
| minigame_handleFielderCollisions | no wall check after pushing fielders apart |
| updateFielderDirectionFacing | also turns a knocked back fielder |
| handleBodyCheck2 | bug: rumbles the batting team |
| processFielderJumpAI | the CPU dives even if the fielder gets there in time |

### Baserunning

| Function | In the demos |
|---|---|
| running_updateForceStatus | the infield fly still forces runners |
| running_beginFrame_checkForceOut | force outs also after a catch |
| running_beginFrame_updateTaggedStates | only a tag on a runner in an action counts for the star mission |
| running_updateMovementRestrictions | ignores which way the runner ahead goes; gap for different bases 0.1 against 0.15, also when he stands on a base |
| runnerAI_gradeHitDropChance | ignores the fielder's reach and the ball's height |
| runnerAI_setRunningDirection | leaves the target base alone during an action |
| running_updateBaseArrival | skips runners scoring on a foul; no dugout run for a runner past home at the end of the game in an action |
| running_updateRunner_chooseDirection | the cooldown also holds back the game's own direction changes |
| running_getDirectionOverride | restrictions hold back only a runner who has stopped |
| running_triggerSlideOrBodyCheck | any fielder with the ball counts, not only the one covering the base |
| running_calcSpeedVariables | no pause check |
| releaseRunnerActors | keeps all runners in status 0xA; no Practice exception for the batter |

### Animation and effects

| Function | In the demos |
|---|---|
| practice_showOnlySelectedCharacter | doesn't wait for the character's ready flag |
| animSetup_applyEntry, applyFielderEntry | mirror left-handers also in menu animations; mirror left-handed fielders |
| loadFieldingTeamGraphics | doesn't change the Magikoopas' arm and stance at the end of the game |
| championshipScreen_loadCaptain | doesn't exist |
| fielderAnimations_setAnimation | doesn't check that the fielder still has the ball; doesn't end the throw animation when hit, knocked out or on fire; tag state not cleared after a body check; Wall Ball pitchers can switch to the fielder's stance; blends after the windup |
| pitcherAnimation | no animation end between Wall Ball turns; no exception for row 0xB; pitcher not put on the ground at the end |
| runnerAnimation_general | slide sound also in replays and scenes; on-base animation without kept root motion |
| wallJumpAnimLeadFrames, celebrationVoiceFrames | one value per character; no championship column |
| updateSceneEffects | effects also paused on the MVP screen; no sound for Mario's hand catching fire |
| extendFootSkidMarks | demo only, never called: skid marks at both feet; its helper `fn_8001AE44` writes past its matrix |

### Statistics

| Function | In the demos |
|---|---|
| steal_pickoff_incrementSteal_runsStats | runs scored on a steal or pickoff not counted |
| postPitchStatUpdating | pitcher also tires after a pickoff or steal |
| updateStatsBasedOnABResult | the CPU team's runs also count for star missions |
| MVPCalculation | saves the MVP by character id, not record place |
| runnerResultCd_bunt | looks only at the batter, not at force outs or advances |
| adjustTotalBasesOnHit | a failed body check gives "at most first base" |
| postPlayTrackStats | an unfinished play result also counts as "all runners safe" |

### Sound

| Function | In the demos |
|---|---|
| stream commands in m_sound | no queue: they go straight to the jukebox and wait there; queueSceneMusic adds the track and skips to it with `jukeboxNext` (demo only); no check for music being off |
| m_sound data | Toy Field reverb 100/120 against 120/127; some sequence volumes 100 against 85, one against 105; crowd songs in sound group 25 against 29; practice sequence starts 0,0; home run end stream 0xD against 0xE |
| setStadiumSoundReverb call | in practice also waits for the game start movie |
| soundControl | no countdown to the stadium music; status 0x26 stops music in steps 6 and 7; only Bob-omb Derby and Barrel Batter can end with the loss music; replay music ends 12 frames before the end against 30; stadium music restarts in a live ball after a cutscene's music, also plays in late close games, and stops before a replay |
| handleGameSound | sounds go on while paused; charge shout also outside the at-bat; star pitch sound ended after every at-bat |

### Missions

| Function | In the demos |
|---|---|
| scoutFlag_checkMissionSuccess | after a steal or pickoff every mission goes on; a steal during a pickoff doesn't count; any out counts for "retire the flagged batter"; no fielder's choice check for "reach base"; a walked-in run doesn't count; "take the lead" looks only at the current score; the Bowser Jr. game foresees only a game-ending home run |
| starMissionsWholeGame | "home run with a teammate" checked after the game (bug: looks up the player with the mission's number); stops at the first MVP mission; Bowser flag goes by Bowser's last match |
| starMissionsOffensive_StarChange_DoublePlay | stadium star counts for the fielding team; double play goes by the play result and 3 catches against 5; charge hits count any charge and star swings; one of Diddy and Dixie is enough |
| challenge_postPitchStarMissionTracking | doesn't count star chances |
| starMissionsQuantityBased | stops at the first mission completed |
| starMissionsMinigamesTotalPoints | checks saved missions again; "beat character" looks only at the first player with that character |
| fn_3_160A1C, fn_3_160964 | demo only, never started: tasks that wait ten seconds and end |

**Balance data:** batter hitboxes and hit-by-pitch boxes differ, as do the throw windup frame and the CPU batter tables (timing, misread, slip, fooled, steal odds). Body check odds are 20 lower. runnerTimingConsts is -15 against -20, the first pitcher stamina value 99 against 10, and an MVP weight 15 against 10.

## Stadiums, HUD, minigames, practice and replays

"Releases" means JP, US and EU.

### Stadiums

| Function | In the demos |
|---|---|
| stadiumStar_award | The star counts as obtained only if the team's stars aren't already full |
| updateStadiumCrowdTextures, marioStadium_updateCrowdForCamera | Don't turn off the early depth test (`GXSetZCompLoc(FALSE)` is missing) |
| StadiumFiles_game | Peach Garden's third (practice) slot holds Mario Stadium's file |
| Scoreboard digits | Draw the live score and count; there is no stored copy |
| sta_c4 debris | Applies the pending frame, speed and loop on every update. BUG: the slot stores the block's index, so it is never freed, and the search runs over 52 entries, past the end of the array |
| sta_c4 placement | Two rows are mystery blocks |
| sta_c5 water | The distortion is drawn and moved from the lower surface's preDraw |
| sta_c5 cannon | The cosine isn't clamped; the cannon can fire after the ball is fielded |
| sta_c5 Klaptrap | A hit doesn't change a catch that has already started |
| sta_c1 lightning | Pointer isn't cleared on removal; lightning goes on in the championship scene |
| castleFireball_update | Contains the fielder test (a separate task in the releases); a fireball can burn a fielder after the play |
| sta_c1 loading | Thwomps and star pads load in minigames too; only fireballs are left out |

### HUD

| Function | In the demos |
|---|---|
| draw_initStarGaugeHud | Reads the exhibition superstar table in Challenge mode too |
| endOfGameHud_init | Lacks record 17 (win types 5 and 6) |
| draw_ScoreInningHud | The ordinal suffix sprite is 0x10E (0x110 in the releases). USA demo only; the Japanese versions have no suffix |
| pauseOptionSets | Exhibition has 3 options (0, 5, 3); set 9 has 4; set 12 has 2 and icon 28. Pause label and portrait sprites are one lower |
| hudEventTimings | One banner is held 7 frames in both demos and JP, 8 in the US and EU releases ("frames" is a guess) |

### All minigames

| Function | In the demos |
|---|---|
| Each game's load function | HUD popups aren't cleared |
| kinoko_updateRibbons, kinoko_buildRibbonEdges | Ribbons stay when the minigame stops; the fallback side vector is (0,-1,0), not (-1,0,0) |
| minigameWinnerSpotlight_draw | The beam doesn't turn to face the camera |
| minigameUpdateResultsScene | Tests the postgame status against the secondary mode, so characters are never hidden there. Doesn't wait for the save. Shows winners on the first frame. Has the spotlight in Toy Field too. Sets no winners after a lost game and keeps the last MVP |
| graphicsFunction_minigames | Shadow map is off for all results |
| updateMinigameFielderAnimations | The fielder's actor is always shown |
| minigames_0x28 | Help opens on the page it was left on |
| minigamePauseMenuUpdate | Same four options in every mode |
| minigamePause, minigameSelectSwitcher | Quitting also calls `setReturnToMenuAfterMatch(1)` |
| postMinigameMenuUpdate, postMinigame | The same two options in every mode; quits without asking |
| minigameResultsSwitcher | Z alone opens the hidden screen; B or Z closes it |
| minigameEndSwitcher | Music plays on; waits for a button in Challenge mode too; the hidden screen can't be opened there |
| minigames_loadCharStats | Superstar adds a fifth to most ratings (+10 to pitch speeds) instead of using the bonus table |
| minigameReadySwitcher, minigames_init | A solo game is always for points (difficulty 3) |
| minigameCharSelectUpdate | No superstar boost in Challenge mode. No difficulty menu. Byte 0x7F isn't reset. Characters still loading are ignored when backing out |
| minigameSelectMenuUpdate | The cursor can't be moved; Barrel Batter is second in the order |
| minigame_hud | The Grand Prix roulette has a record 22 that plays while the wheel spins. No scroll arrows. Every game but Bob-omb Derby is shown locked. Select info reads the chosen game, not the cursor, and tests one unlock level for Star Dash and Grand Prix together. Event banner sound plays with music off. Superstar icon is hidden once confirmed. Header stays while difficulty is chosen. Piranha Panic's scoreboard sound or volume number is one higher |

### Single minigames

| Function | In the demos |
|---|---|
| toyFieldHud_coinsX2Update, inGameEventBanner_init, toyField_updateAllPanelsBonus, toyFieldLiveBallOutcome | Sound plays with music off too |
| toyField_resetPlayStructs | Animations and stadium particles aren't restarted |
| minigameAwardCoins (Challenge Toy Field) | The winner gets a percentage of the lead over last place; a loser loses a percentage of the gap to the winner. The finished game uses the winner's points or a fixed amount |
| ccs_loadPalaceObjects | Hit markers aren't stopped when the stadium unloads |
| chainChomp_updateTrailEffect | The effect doesn't end when the minigame stops |
| ccs_finishAfterFade, chainChompSprintEndGame | The dust effect is started again |
| ccs_updateGameEnd | Counts down during a chase too |
| ccs_chompTargetThresholds[2][1] | 100, not 110 |
| mm_UpdateChainChompItems, mm_UpdateChainChompPowerup | Scattered coins stay after the turn; the power-up blinks while Chomps attack too |
| sD_UpdateStuns, sD_CheckCoinBag | Players aren't pushed out of walls; the coin bag stays when time runs out |
| Wall Ball | The fielder moves to the pitcher's position at turn end. End sound is in `wallBallPostgame`. Effects aren't re-enabled. Pitchers are placed on the next frame's update. AI offset chance rows 2-4 are 5 higher |
| Barrel Batter, Bob-omb Derby | End sound is in `bB_endGame` / `bOD_Postgame`; animations and particles aren't restarted between pitches |
| piranhaPanic_bombExplosionParams | Numbers are 2 lower |

### Practice

| Function | In the demos |
|---|---|
| fieldingPracticeCheckPlayEnd (get-out lesson) | The play also ends while the ball is still in the air |
| practice_mainMenu_stateHandling | drawMode isn't turned off |
| practiceMenu_updateCharacterSelect, practiceMenu_charSelect_update | No row of controls below the characters; cursor buttons come from the player's own pad |
| practiceGuidedMessage_update, practiceCompleteBanner_init | Record 3 is left alone; sound plays with music off |
| freeFieldingPracticeTransition | Outs don't restart after three |
| practice_finishLoading | Four HUD bytes aren't cleared |
| Pause and completion menus | Music plays on when returning to the menu |
| practice_checkForPause | Pausing is allowed during a fade and in the first half second |

### Replays

| Function | In the demos |
|---|---|
| replay_start | HUD byte 0xC8 isn't cleared |
| useReplayInputs | No fade out after an RBI hit with the batter safe either |
| replaceGameStructs_postReplay | The camera resets after a home run too; stadium music is queued at once at volume 0 (`jukeboxNext`); the ball trail isn't faded |
| fn_3_7C190 | Japanese demo only: Start during a hit asks for a replay. Empty in the USA demo |
| determineIfReplayShouldPlay | Wants exactly two outs (same effect in practice) |
