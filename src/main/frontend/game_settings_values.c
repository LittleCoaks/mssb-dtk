#include "main/frontend/game_settings_values.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/process_code_update.h"
#include "main/team_management/orderchange.h"
#include "static/UnknownHomes_Static.h"

/* Byte at offset off of gameSettings, whose fields past 0x33 are not yet named. */
#define GS(off) gameSettings.unk33[(off) - 0x33]

// Common .bss owned by this TU (0x803C5F04): the first unit after
// File_0x80049878.c that uses it, and its main reader before character_select.c.
// Its slot is its own size, so it is the only common of its object.
GameSettingsScreenState gameSettings;

void gameSettings_noOp(void) {
    int i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        return;
    }
    if (GS(0x36) == 0) {
        return;
    }
    for (i = 0; i < (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ? 4 : 2); i++) {
    }
}

void gameSettingsLeftRightPressed(u8 direction, int idx) {
    s8 value;
    s32 limit = 0;
    int port = idx & 0xFF;

    GS(0x69 + port) = GS(0x65 + port);
    value = GS(0x65 + port);
    if (value == 0 && GS(0x36) == 0) {
        return;
    }
    GS(0x37 + port) = direction;
    if (direction == 0) {
        if (GS(0x36) == 0) {
            if (value == 2 || value == 4) {
                goto inc;
            }
        dec:
            GS(0x40 + value) = GS(0x3B + value);
            GS(0x3B + value)--;
            switch (value) {
            case 3:
                limit = 5;
                break;
            case 1:
            case 2:
            case 4:
                limit = 2;
                break;
            }
            if ((s8)GS(0x3B + value) < 0) {
                GS(0x3B + value) = limit - 1;
            }
            if ((s8)GS(0x40 + value) != (s8)GS(0x3B + value)) {
                updateCharacterSelectProcessCode((u8)idx, 0x30);
                playMenuInputSound(0x2);
            }
        } else {
            GS(0x55 + (port << 2) + value) = GS(0x45 + (port << 2) + value);
            switch (value) {
            case 0:
                if ((s8)GS(0x45 + (port << 2)) != 0) {
                    GS(0x45 + (port << 2)) = 0;
                }
                break;
            case 1:
                if ((s8)GS(0x45 + (port << 2) + 1) != 0) {
                    GS(0x45 + (port << 2) + 1) = 0;
                }
                break;
            case 2:
                if ((s8)GS(0x45 + (port << 2) + 2) != 0) {
                    GS(0x45 + (port << 2) + 2) = 0;
                }
                break;
            case 3:
                if ((s8)GS(0x45 + (port << 2) + 3) == 0) {
                    GS(0x45 + (port << 2) + 3) = 1;
                }
                break;
            }
            if ((s8)GS(0x55 + (port << 2) + value) != (s8)GS(0x45 + (port << 2) + value)) {
                updateCharacterSelectProcessCode((u8)idx, 0x30);
                playMenuInputSound(0x2);
            }
        }
    } else {
        if (GS(0x36) == 0) {
            if (value == 2 || value == 4) {
                goto dec;
            }
        inc:
            GS(0x40 + value) = GS(0x3B + value);
            GS(0x3B + value)++;
            switch (value) {
            case 3:
                limit = 5;
                break;
            case 1:
            case 2:
            case 4:
                limit = 2;
                break;
            }
            if ((s8)GS(0x3B + value) == limit) {
                GS(0x3B + value) = 0;
            }
            if ((s8)GS(0x40 + value) != (s8)GS(0x3B + value)) {
                updateCharacterSelectProcessCode((u8)idx, 0x30);
                playMenuInputSound(0x2);
            }
        } else {
            GS(0x55 + (port << 2) + value) = GS(0x45 + (port << 2) + value);
            switch (value) {
            case 0:
                if ((s8)GS(0x45 + (port << 2)) == 0) {
                    GS(0x45 + (port << 2)) = 1;
                }
                break;
            case 1:
                if ((s8)GS(0x45 + (port << 2) + 1) == 0) {
                    GS(0x45 + (port << 2) + 1) = 1;
                }
                break;
            case 2:
                if ((s8)GS(0x45 + (port << 2) + 2) == 0) {
                    GS(0x45 + (port << 2) + 2) = 1;
                }
                break;
            case 3:
                if ((s8)GS(0x45 + (port << 2) + 3) != 0) {
                    GS(0x45 + (port << 2) + 3) = 0;
                }
                break;
            }
            if ((s8)GS(0x55 + (port << 2) + value) != (s8)GS(0x45 + (port << 2) + value)) {
                updateCharacterSelectProcessCode((u8)idx, 0x30);
                playMenuInputSound(0x2);
            }
        }
    }
}

void resetGameSettingsToDefaults(void) {
    int i;

    GS(0x3B) = 0;
    GS(0x40) = 0;
    GS(0x3C) = 1;
    GS(0x3D) = 1;
    GS(0x3E) = 2;
    GS(0x3F) = 0;
    GS(0x41) = 1;
    GS(0x42) = 1;
    GS(0x43) = 2;
    GS(0x44) = 0;
    for (i = 0; i < 4; i++) {
        GS(0x45 + (i << 2)) = 0;
        GS(0x46 + (i << 2)) = 0;
        GS(0x47 + (i << 2)) = 0;
        GS(0x48 + (i << 2)) = 1;
        GS(0x55 + (i << 2)) = 0;
        GS(0x56 + (i << 2)) = 0;
        GS(0x57 + (i << 2)) = 0;
        GS(0x58 + (i << 2)) = 1;
    }
}
