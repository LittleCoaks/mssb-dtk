#ifndef __GAME_CAMERA_CAMERA_TYPES_H_
#define __GAME_CAMERA_CAMERA_TYPES_H_

// Camera structs.

#include "mssbTypes.h"
#include "game/math/vectors.h"

// Ball positions kept for the live ball camera's smoothed target (camera_updateBallHistory).
#define BALL_POS_HISTORY_COUNT 10

// Set by a practice lesson to move the camera to the practice view, or back.
enum PRACTICE_VIEW_REQUEST {
    PRACTICE_VIEW_REQUEST_NONE = 0,
    PRACTICE_VIEW_REQUEST_GO_TO = 1,
    PRACTICE_VIEW_REQUEST_GO_BACK = 2,
};

// One sampled step of the camera spline (0x40 bytes). v[0..2] position, v[3..4] yaw and pitch, v[15] cumulative distance.
typedef struct CamSample {
    f32 v[16];
} CamSample;

// One control point of the camera spline (0x34 bytes).
typedef struct CamPoint {
    f32 v[13];
} CamPoint;

// Result block filled in by camMotion_evalTrack (0x88 bytes).
typedef struct CamEval {
    f32 m[4][4];
    f32 _40;
    f32 _44;
    f32 _48;
    f32 fov;
    f32 _50;
    f32 _54;
    VecXYZ eye;
    VecXYZ target;
    VecXYZ scale;
    f32 yaw;
    f32 pitch;
    u8 type; // CAM_TRACK
} CamEval; // size 0x88

// View description derived from an evaluated camera key (0x58 bytes).
typedef struct CamView {
    VecXYZ pos;
    VecXYZ tgt;
    VecXYZ axes[3];
    f32 fov;
    VecXYZ scale;
    f32 yaw;
    f32 pitch;
    u8 type;
} CamView;

// Camera script interpreter state, one per camera view at g_Camera + 0x120 (0x9BC bytes each).
// BEGIN CamScript
// Header of a loaded camera motion; the offsets are relocated to pointers on load.
typedef struct CamMotionHdr {
    /* 0x00 */ u8 _00[4];
    /* 0x04 */ u16 length;
    /* 0x06 */ s16 numTracks;
    /* 0x08 */ u8* streams[2]; // Stream 0 holds time keys. Channel N starts at stream N + 1.
} CamMotionHdr;

typedef struct CamSplineKey {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 pos[3];
    /* 0x10 */ f32 yaw;
    /* 0x14 */ f32 pitch;
    /* 0x18 */ f32 _18;
    /* 0x1C */ u32 frame;
} CamSplineKey;

// Camera path: control points copied from the script keys, and the samples computed from them (0x48 bytes).
typedef struct CamSpline {
    /* 0x00 */ CamPoint* pts;
    /* 0x04 */ s32 numPts;
    /* 0x08 */ s32 _08;
    /* 0x0C */ VecXYZ up;
    /* 0x18 */ CamSample* samples;
    /* 0x1C */ s32 segmentSteps; // samples taken in the segment being evaluated
    /* 0x20 */ s32 numSamples;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 curveType; // 0 is a uniform cubic B-spline, anything else a Catmull-Rom spline
    /* 0x2C */ f32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34;
    /* 0x38 */ s32 _38;
    /* 0x3C */ s32 _3C;
    /* 0x40 */ s32 _40;
    /* 0x44 */ f32 _44;
} CamSpline;

// Camera script interpreter state, one per screen half (g_Camera.scripts). The play marks (0x954-0x9A6) are only
// ever written in scripts[0], by the camera_mark functions in camera.c.
typedef struct CamScript {
    /* 0x000 */ s32* cmd;       // next command, see CAM_CMD
    /* 0x004 */ s32* loopStart; // CAM_CMD_LOOP_START
    /* 0x008 */ s32 waitFrames;
    /* 0x00C */ s32 loopCount; // -1 loops forever
    /* 0x010 */ s32 loopsDone;
    /* 0x014 */ s32 holdSimulationFrames; // the match is frozen while this counts down
    /* 0x018 */ s32 finishedInd;
    /* 0x01C */ CamSpline spline;
    /* 0x064 */ VecXYZ motionEye; // the motion's own view, before the target is applied
    u8 _pad070[0x18];
    /* 0x088 */ VecXYZ motionTarget;
    /* 0x094 */ u32* motionTable; // the loaded camera_data_sets file: offsets to the motions. Only set in scripts[0].
    /* 0x098 */ VecXYZ* debugPoints;
    /* 0x09C */ CamSplineKey* splineKeys;
    /* 0x0A0 */ f32 fov; // radians
    /* 0x0A4 */ f32 motionYaw;
    /* 0x0A8 */ f32 motionPitch;
    // camFilterStep state. The aim vector is the look-at point, or yaw and pitch in x and y when the motion has no target.
    /* 0x0AC */ VecXYZ eyeFilterPrevIn;
    /* 0x0B8 */ VecXYZ eyeFilterPrevOut;
    /* 0x0C4 */ VecXYZ aimFilterPrevIn;
    /* 0x0D0 */ VecXYZ aimFilterPrevOut;
    /* 0x0DC */ VecXYZ lastTargetPos; // returned for CAM_TARGET_LAST_POSITION
    /* 0x0E8 */ VecXYZ heldBonePos;   // bone position used while trackBoneInd is 0
    u8 _pad0F4[0xC];
    /* 0x100 */ f32 eyeSpringStiffness;
    /* 0x104 */ f32 eyeSpringDamping;
    /* 0x108 */ f32 eyeSpringLength;
    /* 0x10C */ f32 aimSpringStiffness;
    /* 0x110 */ f32 aimSpringDamping;
    /* 0x114 */ f32 aimSpringLength;
    /* 0x118 */ u32 motionTime;   // frame << 16
    /* 0x11C */ u32 motionLength; // frame << 16
    /* 0x120 */ s32 numMotions;
    /* 0x124 */ s32 numSplineKeys;
    /* 0x128 */ s32 splineSegmentSteps[0x200]; // spline samples between two keys
    /* 0x928 */ s32 _0928;                     // cleared, never read
    /* 0x92C */ s32 sceneId;                   // CAM_SCENE
    /* 0x930 */ s32 outsBeforePlay;            // -1 until stored
    /* 0x934 */ s32 randomRoll;                // picks a motion set in CAM_CMD_SET_MOTION_ROLLED
    /* 0x938 */ s32 targetBone;                // model part to look at, -1 for the character's default
    /* 0x93C */ s32 prevTargetBone;
    /* 0x940 */ s16 motionId; // index in motionTable
    /* 0x942 */ s16 prevMotionId;
    /* 0x944 */ s16 updateState; // 0 runs commands, 1 only waits for runningInd to clear
    /* 0x946 */ s16 targetId;    // CAM_TARGET
    /* 0x948 */ s16 prevTargetId;
    /* 0x94A */ s16 _094A; // cleared, never read
    /* 0x94C */ s16 targetOffsetIdx;
    /* 0x94E */ s16 targetCharId;
    /* 0x950 */ s16 boneSampleFrames; // frames since heldBonePos was taken, up to 3
    /* 0x952 */ s16 scriptFrame;      // CAM_CMD_WAIT_SCRIPT_FRAME compares with it
    // Frame of the play (g_Stats.playFrameCounter) each event happened on, for the replay scripts.
    /* 0x954 */ s16 pitchReleaseFrame;
    /* 0x956 */ s16 swingStartFrame;
    /* 0x958 */ s16 contactFrame;
    /* 0x95A */ s16 predictedHitFrame;
    /* 0x95C */ s16 predictedHitCount; // frames a hit outcome has been predicted for
    /* 0x95E */ s16 deadBallFrame;
    /* 0x960 */ s16 ballHeldFrame;
    /* 0x962 */ s16 bodyCheckFrame;
    /* 0x964 */ s16 runnerAdvanceFrames[4];
    /* 0x96C */ s16 runnerOnThirdFrames[4]; // last frame each runner stood on third
    /* 0x974 */ s16 runnerScoredFrame;
    /* 0x976 */ s16 sacFlyAttemptFrame;
    /* 0x978 */ s16 bigPlayFielderFrame;
    /* 0x97A */ s16 lastFielderWithBall;
    /* 0x97C */ s16 strikeoutFrame;
    /* 0x97E */ s16 _097E; // 0x97E-0x982 are set to -1 and never read
    /* 0x980 */ s16 _0980;
    /* 0x982 */ s16 _0982;
    /* 0x984 */ s16 bigPlayFrame;
    /* 0x986 */ s16 hitAngle; // -1 until contact
    // Pictures of the last frame drawn over the new shot (the tasks are in versus_screens.c).
    /* 0x988 */ u16 crossfadeActive;
    /* 0x98A */ u16 holdPictureActive;
    /* 0x98C */ u16 crossfadeFrames;
    /* 0x98E */ u16 holdPictureFrames;
    /* 0x990 */ u8* motion; // buffer with the current motion, a CamMotionHdr
    // The same events as flags, set while a replay plays.
    /* 0x994 */ u8 pitchReleasedInd;
    /* 0x995 */ u8 swingStartedInd;
    /* 0x996 */ u8 contactInd;
    /* 0x997 */ u8 predictedHitInd;
    /* 0x998 */ u8 deadBallInd;
    /* 0x999 */ u8 ballHeldInd;
    /* 0x99A */ u8 bodyCheckInd;
    /* 0x99B */ u8 runnerAdvancedInd[4];
    /* 0x99F */ u8 lastRunnerScored;
    /* 0x9A0 */ u8 runnerScoredInd[4];
    /* 0x9A4 */ u8 bigPlayFielderAction;
    /* 0x9A5 */ u8 replayQueuedInd;
    /* 0x9A6 */ u8 deadBallReason;
    /* 0x9A7 */ u8 motionTrackType; // CAM_TRACK
    /* 0x9A8 */ u8 ballCamActive;   // the ball sets the eye, in the way ballCamMode says
    /* 0x9A9 */ u8 ballCamMode;     // CAM_BALL_MODE
    /* 0x9AA */ u8 followHeadingInd; // turn the eye with the target's heading
    /* 0x9AB */ u8 activeInd;
    /* 0x9AC */ u8 useScriptFov; // the viewport's zoom comes from fov, not g_Camera.zoom
    /* 0x9AD */ u8 playMotionOnlyInd; // never set: play the motion without a script
    /* 0x9AE */ u8 runningInd;
    /* 0x9AF */ u8 _09AF; // 0x9AF and 0x9B0 are set with runningInd and never read
    /* 0x9B0 */ u8 _09B0;
    /* 0x9B1 */ u8 motionLoopInd;
    /* 0x9B2 */ u8 _09B2; // set by CAM_CMD_SET_09B2, never read
    /* 0x9B3 */ u8 _09B3; // set by CAM_CMD_SET_09B3, never read
    /* 0x9B4 */ u8 filterInd;       // smooth the eye and the aim with camFilterStep
    /* 0x9B5 */ u8 followTargetInd; // move the eye along with the target
    /* 0x9B6 */ u8 _09B6;           // only ever cleared; fn_3_100018 tests it
    /* 0x9B7 */ u8 trackBoneInd;    // read the target bone every frame
    /* 0x9B8 */ u8 replayRequested;
    /* 0x9B9 */ u8 splitScreenInd;
    u8 _pad9BA[0x2];
} CamScript; // size 0x9BC

// g_Camera. The match camera is in the first part, the script interpreters for the two screen halves follow, and the
// view they all produce is at the end (eye, target, zoom).
typedef struct {
    /* 0x0000 */ s16 viewIdx; // row of cameraFixedViews
    // Move through up to three fixed views (camera_updateViewPath).
    /* 0x0002 */ u16 viewPathIdx;
    /* 0x0004 */ s16 pathViews[3];
    /* 0x000A */ s16 pathSegmentFrames[2];
    /* 0x000E */ s16 pathSegmentFrame;
    /* 0x0010 */ s16 pathFrame;
    /* 0x0012 */ u8 pathViewCount;
    /* 0x0013 */ u8 pathSegment;
    /* 0x0014 */ u8 pathDoneInd;
    /* 0x0015 */ u8 pathSplineInd; // spline through the views, else straight lines
    artificial_padding(0x15, 0x18, u8);
    // Live ball camera (camera_matchLiveBall).
    /* 0x0018 */ VecXYZ liveTarget;
    /* 0x0024 */ VecXYZ livePrevTarget;
    /* 0x0030 */ VecXYZ liveLead; // how far liveTarget runs ahead of the averaged ball position
    /* 0x003C */ VecXYZ ballPosHistory[BALL_POS_HISTORY_COUNT]; // averaged to smooth the target, [0] = latest
    /* 0x00B4 */ VecXYZ frozenBallPos;      // used in place of the ball once it is dead
    /* 0x00C0 */ f32 _0C0;                  // cleared, never read
    /* 0x00C4 */ f32 liveDist;
    /* 0x00C8 */ f32 liveYaw;
    /* 0x00CC */ f32 livePitch;
    /* 0x00D0 */ f32 liveDistScale;
    /* 0x00D4 */ f32 deepHitLeadX; // extra lead on a hit landing over 50 from home
    /* 0x00D8 */ f32 deepHitLeadZ;
    /* 0x00DC */ f32 deepHitLeadDist;
    /* 0x00E0 */ s16 deepHitLeadFrames; // -1 until the hit is measured
    /* 0x00E2 */ u8 ballPosFrozenInd;
    /* 0x00E3 */ u8 targetBlendFrames; // frames left to blend from livePrevTarget, after a garlic star swing
    // Replay of a live ball (camera_updateLiveBallReplay): fixed eyes from liveBallReplayShots.
    /* 0x00E4 */ VecXYZ replayEye;
    /* 0x00F0 */ VecXYZ replayTarget;
    /* 0x00FC */ VecXYZ replayTargetGoal;
    /* 0x0108 */ VecXYZ _108; // cleared, never read
    /* 0x0114 */ f32 replayZoom;
    /* 0x0118 */ s16 replayCamFrames;
    /* 0x011A */ s16 replayShotFrames;
    /* 0x011C */ u8 replayShot;
    artificial_padding(0x11C, 0x120, u8);
    /* 0x0120 */ CamScript scripts[4]; // one per screen half; [2] and [3] are never used
    // View a practice lesson blends to (camera_updatePracticeView).
    /* 0x2810 */ s16 practiceView; // row of practiceViews
    /* 0x2812 */ s16 practiceViewFrames;
    /* 0x2814 */ s16 practiceBlendFrame;
    /* 0x2816 */ s16 practiceBlendLength;
    /* 0x2818 */ u8 practiceViewActive;
    /* 0x2819 */ E(u8, PRACTICE_VIEW_REQUEST) practiceViewRequest;
    /* 0x281A */ u8 practiceViewState;   // 0 blending in, 1 there, 2 blending out
    // Close-up of a fielder action or body check (camera_updateActionZoom).
    /* 0x281C */ VecXYZ actionZoomEye;
    /* 0x2828 */ VecXYZ actionZoomTarget;
    /* 0x2834 */ f32 actionZoomZoom;
    /* 0x2838 */ s16 actionZoomFrame;
    /* 0x283A */ s16 actionZoomLength;
    /* 0x283C */ s16 actionZoomDelay;
    /* 0x283E */ u8 actionZoomActive;
    /* 0x283F */ u8 actionZoomType; // row of actionZoomParams
    // The view that is drawn.
    /* 0x2840 */ VecXYZ eye;
    /* 0x284C */ VecXYZ target;
    /* 0x2858 */ VecXYZ viewEye; // eye of the fixed view or motion being loaded; copied to eye with the target
    artificial_padding(0x2860, 0x2870, f32);
    /* 0x2870 */ f32 viewYawRad;
    /* 0x2874 */ f32 viewPitchRad;
    /* 0x2878 */ f32 zoom;
    /* 0x287C */ f32 moveForward; // added to viewEye once, then cleared
    /* 0x2880 */ f32 moveSideways;
    /* 0x2884 */ VecXYZ targetVelocity; // Bob-omb Derby: keeps the target drifting once the hit is over
    /* 0x2890 */ VecXYZ prevEye;
    /* 0x289C */ s16 viewYaw;
    /* 0x289E */ s16 viewPitch;
    /* 0x28A0 */ s16 atBatCamFrames;
    artificial_padding(0x28A0, 0x28a6, s16);
    /* 0x28A6 */ u8 _28A6; // cleared, never read
    /* 0x28A7 */ u8 defaultAtBatView;
    /* 0x28A8 */ u8 viewport;           // screen half being updated
    /* 0x28A9 */ u8 splitScreenStarted; // a script just started a second viewport: update both again
    /* 0x28AA */ u8 _28AA[0x28B0 - 0x28AA]; // not yet labelled; g_Camera's common .bss slot is 0x28B0
} inMemCamera; // size: 0x28B0

typedef struct {
    /* 0x0000 */ CamScript* script; // interpreter being run, &g_Camera.scripts[g_Camera.viewport]
    /* 0x0004 */ u8 _0004[0x240 - 0x4];   // not yet labelled
} CamScriptContext; // size: 0x240 (0x2AF4 in the symbol map: mwld's common-size inflation)

#endif // !__GAME_CAMERA_CAMERA_TYPES_H_
