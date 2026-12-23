#ifndef __MENUS_CAPTAIN_SELECT_CAPTAIN_SELECT_H_
#define __MENUS_CAPTAIN_SELECT_CAPTAIN_SELECT_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"   // controllerInputStruct, Static_Stats_Tables
#include "menus/captain_select/captain_state.h"

void captainSelect_debugMoveCamera(controllerInputStruct *input);
void checkForNewPlayer(void);
// state argument of captainSelect_setModelAnim
enum {
    CAP_MODEL_ANIM_SELECT,   // captain chosen (A): plays the select animation, then the selected pose
    CAP_MODEL_ANIM_DESELECT, // captain not chosen, or cancelled (B): plays the idle pose
};

void captainSelect_setModelAnim(u8 port, int state);
void captainSelect_handleCursor(u8 port, controllerInputStruct *input);
void captainSelect_randomizeCaptainForSlot(int slot);
void captainSelect_requestModelLoad(u8 idx);
BOOL captainSelect_requestModelLoadWhenCursorRests(int cursor, int previousCursor, u8 slot, int showModel);
void captainSelect_BPress(u8 port);
void captainSelect_APress(u8 port);
void stepCursorLeftRight(s32 *value, u8 port, int max);
void captainSelectScreenInputs(int port, u16 currentHeldInput, u16 newInput, u16 processedInput);
void captainSelect_handleInputs(int port);
void onlySetPort1ToActiveOnInitialCapSSLoad(void);
void captainSelect_updateCamera(void);
void captainSelect_transformLights(void);
void captainSelect_loadLights(void);
void captainSelect_setupCameraProjection(void);

extern CaptainSelectCamera captainSelectCamera;

#endif // !__MENUS_CAPTAIN_SELECT_CAPTAIN_SELECT_H_
