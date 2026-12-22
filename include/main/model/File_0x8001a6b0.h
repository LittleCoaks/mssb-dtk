#ifndef __MODEL_FILE_0X8001A6B0_H_
#define __MODEL_FILE_0X8001A6B0_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/stadium/stadium_framework.h"

struct ActorObjectTable;
struct _ShadowState;

void lineupModelLoadTask(void);

BOOL practice_loadAllGraphics(int team);
void loadBallModelsTask(void);
void shadowMapBeginCallback(struct ActorObjectTable** table, struct _ShadowState* state);
void drawActorShadow(StadiumModel *model, Mtx m);
void initBallModels(void);

#endif // !__MODEL_FILE_0X8001A6B0_H_
