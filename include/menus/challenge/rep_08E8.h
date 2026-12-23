#ifndef __MENUS_CHALLENGE_REP_08E8_H_
#define __MENUS_CHALLENGE_REP_08E8_H_

#include "mssbTypes.h"

void challengeMap_spawnActorBurst(s32 actor, s32 unused);
BOOL challenge_isBowserCampaignComplete(void);
void challenge_addCoins(s32 delta);
void menuList_moveCursor(s16 *cursor, s16 *page, s16 count, s16 pageSize, u32 flags);
void menuList_movePage(s16 *cursor, s16 *page, s16 count, s16 pageSize, s16 flags);
void fn_2_474F8(void);
void freeMenuAnimBank(void);
void allocMenuAnimBank(void);
void freeMenuModelData(void);
void allocMenuModelData(void);
void initMenuPreviewSlots(void);
void fn_2_47AFC(void);
struct ActorObjectTable;
void updateMenuActorModels(struct ActorObjectTable *table);
void updateMenuSceneActors(void);
void updateMenuSceneCamera(void);
void drawMenuActorTable(void);
void menuPreview_loadCharacterTask(void);
void drawMenuDebugGrid(void);
void addMenuDebugGridDrawCallback(void);
void menuPreview_moveWithStick(void);
void menuPreview_updateFacing(void);
void menuPreview_resetTransform(void);
void transformMenuModelLights(void);
void initMenuModelLights(void);
void initNumberFonts(void);
u16 *formatNumberGlyphs(void *output, s32 value, s32 flags, s32 width, s32 unused);
void fn_2_49DB8(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10);
void fn_2_49E5C(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
s32 glyphStringPixelWidth(u16 *str, u16 idx);
u16 *glyphStrInsert(u16 *str, s32 capacity, u16 ch, s32 pos);
s32 glyphStrlen(u16 *str);
u16 *glyphStrcpy(u16 *dst, u16 *src);
s32 glyphStrcmp(u16 *a, u16 *b);
s16 wrapAngleS16(s16 angle);
f32 wrapAngleRad(f32 angle);
f32 atan2Safe(f32 x, f32 y);
s16 atan2ToSAng(f32 x, f32 y);
s32 radToSAng(f32 angle);
s16 sAngDistance(s16 a, s16 b);
void challenge_fillTestMatchStats(void);
void challenge_setCoinResultLines(void);
void challenge_applyCaptainMatchResult(void);
void challenge_applyToyFieldResult(void);
void challenge_applyOpponentMinigameResult(void);

#endif // !__MENUS_CHALLENGE_REP_08E8_H_
