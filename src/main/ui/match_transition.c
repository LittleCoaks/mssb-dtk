#include "main/ui/match_transition.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/memory_stack.h"
#include "Dolphin/rand.h"
#include "static/UnknownHomes_Static.h"

extern s8 loadingScreenWeights[][3];
extern SceneChangeState lbl_8037169C;

int calledWhenStartingMatch(void) {
    s16 candidates[10][2];
    s32 count;
    s32 total;
    s32 i;
    int r;

    if (g_d_GameSettings._00 == 0) {
        g_d_GameSettings._00 |= 1;
        return 0;
    }

    for (i = 0; i < 10; i++) {
        candidates[i][0] = 0;
        candidates[i][1] = -1;
    }

    for (i = 0, count = 0, total = 0; i < 0x11; i++) {
        s8 *entry = loadingScreenWeights[i];

        if ((entry[0] < 0 || g_d_GameSettings.StadiumID == entry[0]) && lbl_8037169C.textureFileLast != i) {
            if (g_d_GameSettings._00 & (1 << i)) {
                candidates[count][0] = entry[2];
            } else {
                candidates[count][0] = entry[1];
            }
            total += candidates[count][0];
            count++;
            candidates[count - 1][1] = i;
        }
    }

    r = rand() % total;
    for (i = 0; i < count; i++) {
        r -= candidates[i][0];
        if (r < 0) {
            g_d_GameSettings._00 |= 1 << candidates[i][1];
            return candidates[i][1];
        }
    }
    return 0;
}

BOOL fn_80020218(void) {
    if (lbl_8037169C.state == SCENE_TRANSITION_LOADING_IN || lbl_8037169C.state == SCENE_TRANSITION_LOADING_HOLD ||
        lbl_8037169C.state == SCENE_TRANSITION_LOADING_OUT) {
        return TRUE;
    }
    return FALSE;
}

void freeSceneTransitionTexture(void) {
    freeAlignedMemoryBlock(lbl_8037169C.texture);
}
