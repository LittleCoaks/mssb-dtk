#include "main/frontend/process_code_update.h"
#include "main/frontend/game_settings_types.h"
#include "main/team_management/character_tables.h"
#include "Dolphin/os.h"
#include "main/frontend/game_set_up_step.h"

#define STEP_FLAG_ROW_COUNT 14


static inline void clearStepFlags(int port) {
    s32 i;

    for (i = 0; i < STEP_FLAG_ROW_COUNT; i++) {
        gameSetUpStep.stepFlags[i][port] = SET_UP_STEP_START;
    }
}

void updateCharacterSelectProcessCode(int port, u8 process) {
    int reportPort = g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME ? 0 : port;

    if (gameSetUpStep.preventCursorMovement[reportPort]) {
#if VERSION >= VERSION_JP // the demos don't report the step
        OSReport("パッド処理拒否中にムービー再生要求あり(%d) Step No %d \n", reportPort,
                 gameSetUpStep.currentCharacterSelectProcess[reportPort]);
#else
        OSReport("パッド処理拒否中にムービー再生要求あり(%d)\n", reportPort);
#endif
    }
    gameSetUpStep.currentCharacterSelectProcess[port] = process;
    clearStepFlags(port);
}
