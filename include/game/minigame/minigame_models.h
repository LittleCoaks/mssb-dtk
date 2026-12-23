#ifndef __GAME_MINIGAME_MINIGAME_MODELS_H_
#define __GAME_MINIGAME_MINIGAME_MODELS_H_

#include "mssbTypes.h"
#include "game/hud/match_hud_state.h"
#include "game/math/vectors.h"
#include "main/model/morph_tracks.h"

/* One entry of the model table at hugeAnimStruct+0x2D94 (the other files call
 * it BallModel/bombModels); update is the per-frame callback and is passed the
 * entry's index. */
typedef struct {
    /*0x00*/ void (*update)(int);
    /*0x04*/ VecXYZ pos;
    /*0x10*/ VecXYZ rot;
    /*0x1C*/ u8 _1C[0x26 - 0x1C];
    /*0x26*/ E(u8, BOOL) visible;
    /*0x27*/ u8 _27;
} PMEffect; // size: 0x28

void mm_HidePlayerMarkers(void);
void mm_ClearFirst40Effects(void);
void mm_PlaceExtraPipes(void);
void mm_ResetPiranhas(void);
void mm_HideWallBallEffects(void);
void mm_ResetPitchingMachine(void);
void mm_ResetModels(void);
void mm_SetPowerupFrame(int idx);
void mm_UpdateStarDashPowerup(void);
void mm_DrawThwompShadow(int idx);
void mm_UpdateThwomps(void);
void mm_UpdateFireBarHub(void);
void mm_DrawStarGlow(int idx);
void mm_UpdateStar(void);
void mm_UpdateCoinBag(void);
void mm_UpdateStarDashCoins(void);
void mm_GetPiranhaSpitPos(int slot, VecXYZ* out);
void mm_PlacePlayerMarkers(void);
void mm_UpdateFlameSprites(void);
void mm_AddFlameSprites(void);
void mm_UpdateFlameShadows(void);
void mm_SetPipeFrame(int idx);
void mm_PlacePiranhaPipes(void);
void mm_SetPiranhaColour(int idx);
void mm_SetPiranhaAnim(int slot, int kind, int frame, int divisor, u8 flag);
void mm_UpdatePiranhaAnim(int slot);
void mm_UpdatePiranhas(void);
void mm_AttachPulseTexture(int idx);
void mm_SetPiranhaBallColour(int idx);
void mm_UpdatePiranhaBalls(void);
f32 mm_GetItemScale(u8 kind);
void mm_UpdateChainChompPowerup(void);
void mm_UpdateChainChompItems(void);
void mm_StartBarrelMachineAnim(void);
void mm_StartBarrelAnim(int idx);
f32 mm_GetPitchingMachineScale(void);
void mm_UpdateBarrelBatterMachine(void);
void mm_FlashBombBarrel(int idx);
void mm_SetBarrelColour(int idx);
void mm_UpdateBarrels(void);
void mm_EmptyHook(void);
void mm_UpdateWallBallCoins(void);
u32 mm_ScanModelBones(int idx);
void mm_StartWallAnim(int idx, int kind);
void mm_UpdateWallBallBlocks(void);
void mm_PlacePitchingMachine(PMEffect* fx, int idx);
void mm_UpdatePitchingMachine(void);
void mm_UpdateModels(void);
void mm_LoadPiranhaPanicModels(void);
void mm_LoadStarDashModels(void);
void mm_LoadChainChompModels(void);
void mm_LoadBarrelBatterModels(void);
void mm_LoadWallBallModels(void);
void mm_LoadBobombDerbyModels(void);
void mm_CleanupResources(void);
void mm_UnloadModels(void);
void mm_LoadModels(void);
void mm_LoadModelAsset(int asset, int start, int count, int animation, int skin);
void mm_ParseCommonArchive(void);
int mm_LoadCommonArchiveStep(void);

/* The start of g_MatchHudState, which holds files, effects and textures the minigames share.
 * The first effect's controller starts at g_MatchHudState + 0x10. */
typedef struct {
    /*0x00*/ void* files[1];
    /*0x04*/ MorphEffect effects[1];
    /*0x60*/ void* skin;
    /*0x64*/ void* textures[3];
    /*0x70*/ struct ANIMBank* animations[3];
} PMCommonAssets;

#define PM_ASSETS (*(PMCommonAssets*)g_MatchHudState)

#endif // !__GAME_MINIGAME_MINIGAME_MODELS_H_
