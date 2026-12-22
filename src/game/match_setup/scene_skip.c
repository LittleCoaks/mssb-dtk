#define SQRT2_LINKAGE static
#include "game/match_setup/scene_skip.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/system_state.h"

extern u8 rumbleFramesByStrength[];
extern void startRumble(int arg0, int arg1, int arg2);

// inputKind for isSkipButtonPressedForPlayer and checkForButtonPressToSkip: which pad field the mask is read from.
typedef enum _SKIP_INPUT_KIND {
    SKIP_INPUT_HELD = 0,    // buttonInput
    SKIP_INPUT_PRESSED = 1, // newButtonInput
    SKIP_INPUT_REPEAT = 2,  // repeatButtonInput, and any other value
} SKIP_INPUT_KIND;

// .text:0x0006CC30 size:0x158 mapped:0x806ABCC4
BOOL isSkipButtonPressedForPlayer(int player, int inputKind, int mask) {
    if (g_d_GameSettings.minigamesEnabled) {
        int i;
        for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
            if (g_Minigame.minigameControlStruct[0].aiControlledInd[i] == 0 &&
                g_Minigame.minigameControlStruct[0].characterIndex[i] == player) {
                goto pressCheck; // neither a break and test nor an inline helper gives the same code
            }
        }
        return 0;
    } else {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && player == 1) {
            return 0;
        }
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_CPU_VS_1_PLAYER && player == 0) {
            return 0;
        }
    }
pressCheck:
    if (inputKind == SKIP_INPUT_HELD) {
        if (g_Controls[player].buttonInput & mask) {
            return 1;
        }
    } else if (inputKind == SKIP_INPUT_PRESSED) {
        if (g_Controls[player].newButtonInput & mask) {
            return 1;
        }
    } else {
        if (g_Controls[player].repeatButtonInput & mask) {
            return 1;
        }
    }
    return 0;
}

// .text:0x0006C938 size:0x2F8 mapped:0x806AB9CC
BOOL checkForButtonPressToSkip(int inputKind, int mask) {
    int i;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO) {
        return 0;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
            if (isSkipButtonPressedForPlayer(i, inputKind, mask)) {
                return i + 1;
            }
        }
    } else {
        for (i = 0; i < TEAMS_PER_GAME; i++) {
            if (isSkipButtonPressedForPlayer(g_GameLogic.teamPort[i], inputKind, mask)) {
                return i + 1;
            }
        }
    }
    return 0;
}

// .text:0x0006C854 size:0xE4 mapped:0x806AB8E8
void rumblePlayer(int player, int strength) {
    int i;
    if (g_System.rumbleOn != 0 && g_Stats.replayInd == 0) {
        if (g_d_GameSettings.minigamesEnabled) {
            for (i = 0; i < MINIGAME_PLAYER_COUNT; i++) {
                if (g_Minigame.minigameControlStruct[0].characterIndex[i] == player) {
                    if (g_Minigame.minigameControlStruct[0].aiControlledInd[g_Minigame.minigameControlStruct[0].characterIndex[i]] != 0) {
                        return;
                    }
                    break;
                }
            }
        } else {
            player = g_GameLogic.teamPort[player];
        }
        startRumble(player, rumbleFramesByStrength[strength * 2], rumbleFramesByStrength[strength * 2 + 1]);
    }
}
