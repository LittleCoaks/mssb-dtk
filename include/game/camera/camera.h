#ifndef __GAME_CAMERA_CAMERA_H_
#define __GAME_CAMERA_CAMERA_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

void camera_shakeCallback(camera_803c639c_s*);
void camera_stopShake(void);
void camera_startShake(void);
void camera_markBigPlayFrame(void);
void camera_markStoredOuts(void);
void camera_markHitAngle(void);
void camera_markStrikeout(void);
void camera_markBigPlayFielder(void);
void camera_markSacFlyAttempt(void);
void camera_markRunnerScored(void);
void camera_markRunnersOnThird(void);
void camera_markRunnerAdvance(int recordInd);
void camera_markBodyCheck(int recordInd);
void camera_markBallHeld(int recordInd);
void camera_markDeadBall(int recordInd);
void camera_markPredictedHit(int recordInd);
void camera_markContact(int recordInd);
void camera_markSwingStart(int recordInd);
void camera_markPitchRelease(int recordInd);
void camera_recordPlayMarks(void);
void camera_checkReplayEvents(void);
void camera_updateRequestedReplay(void);
void camera_requestReplay(void);
void camera_setReplayQueued(u8 queued);
void camera_resetPlayMarks(void);
void fn_3_15F18(void);
void camera_updateReplay(void);
void camera_updatePauseMenu(void);
void pauseMenuCameraAngle(void);
void camera_updateSoloMinigameResults(void);
void camera_startSoloMinigameResults(void);
void camera_updateGameResults(void);
void camera_startGameResults(void);
void camera_updateGameEnd(void);
void camera_updateInningChange(void);
void camera_updateGameStart(void);
int camera_getMinigameSceneOffset(void);
BOOL projectWorldToScreen(int* outX, int* outY, BOOL behindCameraOK, f32 pX, f32 pY, f32 pZ);
void camera_loadMenuView(void);
void camera_updateResultsView(void);
void bOD_Cam_moveBehindHit(void);
void bOD_Cam_liveBall(void);
void camera_bobombDerbyLiveBall(void);
void camera_loadBaserunningPracticeView(void);
void camera_blendPracticeView(void);
void camera_updatePracticeView(void);
void camera_setDefaultView(void);
void camera_loadMinigameHomePlateView(void);
void camera_matchLiveBall_regular_replay(void);
void camera_loadAtBatView(void);
void gameplay_Camera(void);
void camera_updateForGameStatus(void);
void camera_replay_pickShot(void);
void camera_replay_updateZoom(void);
void camera_replay_trackBall(void);
void camera_replay_startShot(void);
void camera_updateLiveBallReplay(void);
void camera_getViewPathAngles(int axis, f32* out);
void camera_startViewPath(s16 pathIdx);
void camera_updateViewPath(void);
void camera_zoomInDuringFielderAction_slide_clamber_wallJump(u8 type, u16 delay, f32 x, f32 y, f32 z);
void camera_updateActionZoom(void);
void camera_match_updateDistScale(void);
void camera_match_setMovement(void);
void matchCamera_setPastAndCurrentTarget(void);
void camera_resetLiveBallWrapper(void);
void camera_resetLiveBall(void);
void camera_matchLiveBall(void);
void camera_loadCurrentView(void);
u8 camera_getSceneID(void);
void fn_3_1C8A8(void);
void camera_aimFromAngles(BOOL useRadians);
void camera_applyToViewport(void);
void camera_resetForAtBat(void);
void camera_init(void);
void cameraControl(void);

#endif // !__GAME_CAMERA_CAMERA_H_

// Camera state defined in camera.c. Its types live in game/UnknownHomes_Game.h,
// which includes this header at its end; this block is outside the include
// guard so it is declared whichever of the two headers comes first.
#if defined(__UNKNOWN_HOMES_GAME_H_) && !defined(__GAME_CAMERA_CAMERA_GLOBALS_)
#define __GAME_CAMERA_CAMERA_GLOBALS_
extern inMemCamera *g_pCamera;
extern inMemCamera g_Camera;
extern CamScriptContext g_CamScriptContext;

extern u8 framesToSwitchCam[2];

#endif
