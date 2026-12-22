#include "main/frontend/stadium_select_dol.h"
#include "main/ui/File_0x800204cc.h"
#include "main/frontend/File_0x80049878.h"
#include "main/frontend/menu_numbers.h"
#include "main/frontend/process_code_update.h"
#include "static/UnknownHomes_Static.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"

extern GameSetUpStep gameSetUpStep;

extern u8 sceneTransition[0x1C];

void stadiumSelect(void) {
    if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && sceneTransition[0x12] == 0) {
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
    }
    g_MatchInfo.unk36 = 1;
    g_MatchInfo.unk37 = g_MatchInfo.unk38;
    g_MatchInfo.unk38 = 3;
    possiblyTransferDataBetweenDifferentRels();
    memset(&lbl_803C5EE0, 0, sizeof(lbl_803C5EE0));
    updateMenuNumbers();
    updateCharacterSelectProcessCode(0, 0x29);
}
