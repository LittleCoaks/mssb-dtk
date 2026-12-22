#include "main/frontend/process_code.h"
#include "main/frontend/game_set_up_step.h"


s32 noActiveProcessInd(void) {
    BOOL ret = FALSE;
    if (gameSetUpStep.currentCharacterSelectProcess[0] == 0 && gameSetUpStep.currentCharacterSelectProcess[1] == 0) {
        ret = TRUE;
    }
    return ret;
}
