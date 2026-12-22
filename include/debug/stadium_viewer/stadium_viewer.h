#ifndef __DEBUG_STADIUM_VIEWER_STADIUM_VIEWER_H_
#define __DEBUG_STADIUM_VIEWER_STADIUM_VIEWER_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"
#include "Dolphin/gd.h"
#include "Dolphin/mtx.h"

struct DbgActorSet;
struct DbgOffsetTable;
struct StadiumFile;

typedef struct DlVertex {
    Vec pos;
    u16 key;
    u16 pad;
} DlVertex;

typedef struct DlPrim {
    u8 pad0;
    u8 type;
    u16 count;
    DlVertex verts[1];
} DlPrim;

/* The collision part of a stadium file: one box (min x, y, z, max x, y, z) and one primitive list
 * per part. */
typedef struct CollisionList {
    f32 (*boxes)[6];
    DlPrim *prims[1];
} CollisionList;

typedef struct StadiumDrawNode {
    /*0x00*/ u32 link;
    /*0x04*/ void (*draw)(struct StadiumDrawNode *);
    /*0x08*/ Mtx local;
    /*0x38*/ Mtx world;
    /*0x68*/ struct DbgActorSet *model;
} StadiumDrawNode;

/* The state of the stadium viewer and its collision display. It starts like DbgCamera. */
typedef struct StadiumView {
    /*0x000*/ Mtx view;
    /*0x030*/ u16 pitch;
    /*0x032*/ u16 yaw;
    /*0x034*/ f32 strafe;
    /*0x038*/ f32 forward;
    /*0x03C*/ Vec target;
    /*0x048*/ Vec eye;
    /*0x054*/ f32 zoom;
    /*0x058*/ void *texHeader;
    /*0x05C*/ StadiumDrawNode nodes[2]; // one per draw buffer
    /*0x134*/ StadiumDrawNode backdropNodes[2];
    /*0x20C*/ GDCurrentDL gdl;
    /*0x21C*/ void *dlBuf;
    /*0x220*/ s32 dlSize;
    /*0x224*/ CollisionList *collision;
    /*0x228*/ s16 boxCount;
    /*0x22A*/ s16 actorCount;
    /*0x22C*/ s16 visibleCount;
    /*0x22E*/ s16 selected; // actor or collision box shown alone, -1 = all
    /*0x230*/ s8 stadium;
    /*0x231*/ s8 variant; // 0-2: game, minigame, practice
    /*0x232*/ u8 menuOpen;
    /*0x233*/ s8 tool; // index of gStadiumViewTools
    /*0x234*/ u8 _234; // only toggled
    /*0x235*/ s8 toolRunning;
    /*0x236*/ u8 pad236[2];
    /*0x238*/ s8 showCollision;
    /*0x239*/ s8 showBoxes;
    /*0x23A*/ u16 angle; // of the backdrop
    /*0x23C*/ s8 fogCursor;
    /*0x23D*/ u8 pad23D[0x3C0 - 0x23D];
} StadiumView;

void stadiumView_relocateCollision(struct DbgOffsetTable *table);
void stadiumView_drawNormals(void *dispObj, MtxPtr view);
void stadiumView_transformLights(void *arg0);
void fn_1_5540(void);
void stadiumView_setupEnvMapTev(int stage, int indStage, int indMtx, int coord, int map);
void stadiumView_drawEnvMapPreview(void);
s32 debugGetTiledTexelOffset(s32 w, s32 x, s32 y, s32 bpp, s32 flag);
void stadiumView_fillEnvMapWindow(void *arg0, s32 arg1, s32 arg2, f32 arg3);
void stadiumView_fillEnvMap(void *arg0, s32 arg1, s32 arg2, f32 arg3);
void stadiumView_initEnvMapTexture(GXTexObj *arg0, void *arg1, s32 arg2, s32 arg3);
void stadiumView_init(void);
void stadiumView_selectStadium(void);
void stadiumView_update(void);
void stadiumView_relocateStadium(struct StadiumFile *file);
void stadiumView_queueDraw(void);
void stadiumView_drawActors(void *node, u8 lightCount, ...);
void stadiumView_drawStadium(StadiumDrawNode *node);
void stadiumView_readPerfMetrics(void);
void stadiumView_applyFog(void);
void stadiumView_resetFog(void);
void stadiumView_updateCamera(void);
void stadiumView_setProjection(f32 zoom);
void stadiumView_editPerfCounters(void);
void stadiumView_editFog(void);
void stadiumView_editCollisionRay(void);
void stadiumView_selectActor(void);

#endif // !__DEBUG_STADIUM_VIEWER_STADIUM_VIEWER_H_
