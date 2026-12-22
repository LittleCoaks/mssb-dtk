#include "main/team_management/z_menu.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "game/challenge/challenge_state.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/team_management/team_management_screens.h"
#include "main/frontend/mb_subfunc.h"

#define MENU_RECORD(scene, slot) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (slot)].object)

// Batter.trajectoryPushPull: the horizontal hit bias. Pull hitters get more power toward their pull side.
typedef enum _TRAJ_PUSH_PULL {
    TRAJ_PUSH_PULL_NEUTRAL,
    TRAJ_PUSH_PULL_PULL,
    TRAJ_PUSH_PULL_PUSH,
} TRAJ_PUSH_PULL;

// Batter.trajectoryHighLow: the vertical hit bias. High hitters weight the upper trajectory zones, low hitters the lower ones.
typedef enum _TRAJ_HIGH_LOW {
    TRAJ_HIGH_LOW_LEVEL,
    TRAJ_HIGH_LOW_HIGH,
    TRAJ_HIGH_LOW_LOW,
} TRAJ_HIGH_LOW;

void zMenuLoadStarMovesPageInGame(MenuScene* scene) {
    u8* loadedFlags;
    u8 pw;
    E(s32, CHAR_ID) charID;
    int swing;
    int pitch;
    E(u8, CAPTAIN_STAR_TYPE) star;
    s32 swingIcon;
    s32 pitchIcon;
    s32 starIndex;
    s8 group;
    s8 member;
    s32 slot;

    loadedFlags = g_TeamManagement.zMenuPageLoaded;
    if (loadedFlags[g_TeamManagement.playerWhoPaused] != 0) {
        return;
    }

    MENU_RECORD(scene, 302)->flags &= ~UI_FLAG_VISIBLE;
    MENU_RECORD(scene, 302)->playMode = UI_PLAY_STOP;
    MENU_RECORD(scene, 281)->playMode = UI_PLAY_BACKWARD;
    MENU_RECORD(scene, 289)->playMode = UI_PLAY_BACKWARD;
    pw = g_TeamManagement.playerWhoPaused;
    slot = g_TeamManagement.teamManagement_cursorPos[pw] - 1;
    charID = inMemRoster[pw][slot].stats.CharID;
    group = charID / CHAR_STATS_PER_ROW;
    member = charID % CHAR_STATS_PER_ROW;
    star = Static_Stats_Tables.characterStats[group][member].stats.CaptainStarHitPitch;
    if (star == CAPTAIN_STAR_TYPE_NONE) {
        swing = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarSwing);
        pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarPitch);
    } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        swing = (star - 1) & 0xFF;
        pitch = swing;
    } else {
        starIndex = translateStarPitchHitIndex(star - 1);
        if ((s8)starIndex != -1 && g_Challenge.itemOwned[(s8)starIndex] == 0) {
            swing = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarSwing);
            pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarPitch);
        } else {
            swing = (star - 1) & 0xFF;
            pitch = ((u8)star - 1) & 0xFF;
        }
    }
    swingIcon = translateStarSwing(swing);
    pitchIcon = translateStarPitch(pitch);
    MENU_RECORD(scene, 305)->elementIndex = swingIcon;
    MENU_RECORD(scene, 305)->frame = 0;
    MENU_RECORD(scene, 305)->playMode = UI_PLAY_FORWARD;
    MENU_RECORD(scene, 306)->elementIndex = pitchIcon;
    MENU_RECORD(scene, 306)->frame = 0;
    MENU_RECORD(scene, 306)->playMode = UI_PLAY_FORWARD;
    MENU_RECORD(scene, 307)->flags |= UI_FLAG_VISIBLE;
    MENU_RECORD(scene, 307)->playMode = UI_PLAY_FORWARD;
    MENU_RECORD(scene, 303)->playMode = UI_PLAY_FORWARD;
    loadedFlags[g_TeamManagement.playerWhoPaused] = TRUE;
}

static inline UIRecord* portRecord(MenuScene* scene, s32 port, s32 index) {
    return (UIRecord*)graphicsRelatedArray[index + scene->firstHandle + port].object;
}

void zMenuLoadMainPageInGame(MenuScene* scene) {
    u8* loadedFlags;
    u8 pw;
    E(s32, CHAR_ID) charID;
    u32 abilities;
    u8 pushPull;
    u8 highLow;
    E(u8, BATTING_HAND) stance;
    s32 slot;

    loadedFlags = g_TeamManagement.zMenuPageLoaded;
    pw = g_TeamManagement.playerWhoPaused;
    if (loadedFlags[pw] != 0) {
        return;
    }

    slot = g_TeamManagement.teamManagement_cursorPos[pw] - 1;
    charID = inMemRoster[pw][slot].stats.CharID;
    abilities = inMemRoster[pw][slot].stats.FieldingStats;
    pushPull = inMemRoster[pw][slot].stats.HitTrajectoryPushPull;
    highLow = inMemRoster[pw][slot].stats.HitTrajectoryHighLow;
    stance = inMemRoster[pw][slot].stats.BattingStance;
    MENU_RECORD(scene, 291)->frame = charID << 16;
    MENU_RECORD(scene, 292)->frame = fn_80064918(charID) << 16;
    MENU_RECORD(scene, 301)->frame = charID << 16;
    zMenu_setAbilityIcons(scene, g_TeamManagement.playerWhoPaused, abilities);
    MENU_RECORD(scene, 295)->frame = 0;
    MENU_RECORD(scene, 296)->frame = 1 << 16;
    MENU_RECORD(scene, 297)->frame = 2 << 16;
    MENU_RECORD(scene, 298)->frame = 3 << 16;
    MENU_RECORD(scene, 299)->frame = 4 << 16;
    MENU_RECORD(scene, 300)->frame = 5 << 16;
    MENU_RECORD(scene, 283)->frame = 0;
    MENU_RECORD(scene, 284)->frame = 0;
    MENU_RECORD(scene, 285)->frame = 0;
    MENU_RECORD(scene, 286)->frame = 0;
    MENU_RECORD(scene, 287)->frame = 0;
    MENU_RECORD(scene, 288)->frame = 0;
    switch (pushPull) {
    case TRAJ_PUSH_PULL_NEUTRAL:
        MENU_RECORD(scene, 283)->playMode = UI_PLAY_FORWARD;
        MENU_RECORD(scene, 284)->playMode = UI_PLAY_STOP;
        MENU_RECORD(scene, 285)->playMode = UI_PLAY_STOP;
        break;
    case TRAJ_PUSH_PULL_PULL:
        if (stance == BATTING_HAND_RIGHT) {
            MENU_RECORD(scene, 283)->playMode = UI_PLAY_STOP;
            MENU_RECORD(scene, 284)->playMode = UI_PLAY_FORWARD;
            MENU_RECORD(scene, 285)->playMode = UI_PLAY_STOP;
        } else {
            MENU_RECORD(scene, 283)->playMode = UI_PLAY_STOP;
            MENU_RECORD(scene, 284)->playMode = UI_PLAY_STOP;
            MENU_RECORD(scene, 285)->playMode = UI_PLAY_FORWARD;
        }
        break;
    case TRAJ_PUSH_PULL_PUSH:
        if (stance == BATTING_HAND_RIGHT) {
            MENU_RECORD(scene, 283)->playMode = UI_PLAY_STOP;
            MENU_RECORD(scene, 284)->playMode = UI_PLAY_STOP;
            MENU_RECORD(scene, 285)->playMode = UI_PLAY_FORWARD;
        } else {
            MENU_RECORD(scene, 283)->playMode = UI_PLAY_STOP;
            MENU_RECORD(scene, 284)->playMode = UI_PLAY_FORWARD;
            MENU_RECORD(scene, 285)->playMode = UI_PLAY_STOP;
        }
        break;
    }
    switch (highLow) {
    case TRAJ_HIGH_LOW_LEVEL:
        MENU_RECORD(scene, 286)->playMode = UI_PLAY_FORWARD;
        MENU_RECORD(scene, 287)->playMode = UI_PLAY_STOP;
        MENU_RECORD(scene, 288)->playMode = UI_PLAY_STOP;
        break;
    case TRAJ_HIGH_LOW_HIGH:
        MENU_RECORD(scene, 286)->playMode = UI_PLAY_STOP;
        MENU_RECORD(scene, 287)->playMode = UI_PLAY_FORWARD;
        MENU_RECORD(scene, 288)->playMode = UI_PLAY_STOP;
        break;
    case TRAJ_HIGH_LOW_LOW:
        MENU_RECORD(scene, 286)->playMode = UI_PLAY_STOP;
        MENU_RECORD(scene, 287)->playMode = UI_PLAY_STOP;
        MENU_RECORD(scene, 288)->playMode = UI_PLAY_FORWARD;
        break;
    }
    MENU_RECORD(scene, 302)->flags |= UI_FLAG_VISIBLE;
    MENU_RECORD(scene, 302)->playMode = UI_PLAY_FORWARD;
    MENU_RECORD(scene, 281)->playMode = UI_PLAY_FORWARD;
    MENU_RECORD(scene, 289)->frame = 0;
    MENU_RECORD(scene, 289)->playMode = UI_PLAY_FORWARD;
    MENU_RECORD(scene, 307)->flags &= ~UI_FLAG_VISIBLE;
    MENU_RECORD(scene, 307)->playMode = UI_PLAY_STOP;
    MENU_RECORD(scene, 303)->playMode = UI_PLAY_BACKWARD;
    loadedFlags[g_TeamManagement.playerWhoPaused] = TRUE;
}

void zMenuLoadStarMovesPage(MenuScene* scene, u8 port) {
    E(s32, CHAR_ID) charID;
    int swing;
    int pitch;
    E(u8, CAPTAIN_STAR_TYPE) star;
    s32 swingIcon;
    s32 pitchIcon;
    s32 starIndex;
    s8 group;
    s8 member;
    s32 slot;

    if (g_TeamManagement.zMenuPageLoaded[port] != 0) {
        return;
    }

    portRecord(scene, port, 0x1C6)->flags &= ~UI_FLAG_VISIBLE;
    portRecord(scene, port, 0x1C6)->playMode = UI_PLAY_STOP;
    portRecord(scene, port, 0x19C)->playMode = UI_PLAY_BACKWARD;
    portRecord(scene, port, 0x1AC)->playMode = UI_PLAY_BACKWARD;
    slot = g_TeamManagement.teamManagement_cursorPos[port] - 1;
    charID = inMemRoster[port][slot].stats.CharID;
    group = charID / CHAR_STATS_PER_ROW;
    member = charID % CHAR_STATS_PER_ROW;
    star = Static_Stats_Tables.characterStats[group][member].stats.CaptainStarHitPitch;
    if (star == CAPTAIN_STAR_TYPE_NONE) {
        swing = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarSwing);
        pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarPitch);
    } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        swing = (star - 1) & 0xFF;
        pitch = swing;
    } else {
        starIndex = translateStarPitchHitIndex(star - 1);
        if ((s8)starIndex != -1 && g_Challenge.itemOwned[(s8)starIndex] == 0) {
            swing = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarSwing);
            pitch = regularStarIconIndex(Static_Stats_Tables.characterStats[group][member].stats.NonCaptainStarPitch);
        } else {
            swing = (star - 1) & 0xFF;
            pitch = ((u8)star - 1) & 0xFF;
        }
    }
    swingIcon = translateStarSwing(swing);
    pitchIcon = translateStarPitch(pitch);
    portRecord(scene, port, 0x1CC)->elementIndex = swingIcon;
    portRecord(scene, port, 0x1CC)->frame = 0;
    portRecord(scene, port, 0x1CC)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x1CE)->elementIndex = pitchIcon;
    portRecord(scene, port, 0x1CE)->frame = 0;
    portRecord(scene, port, 0x1CE)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x1D0)->flags |= UI_FLAG_VISIBLE;
    portRecord(scene, port, 0x1D0)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x1C8)->playMode = UI_PLAY_FORWARD;
    g_TeamManagement.zMenuPageLoaded[port] = TRUE;
}

void zMenuLoadMainPage(MenuScene* scene, u8 port) {
    E(s32, CHAR_ID) charID;
    u8 pushPull;
    u8 highLow;
    u32 abilities;
    E(u8, BATTING_HAND) stance;
    s32 slot;
    s32 iconFrame;

    if (g_TeamManagement.zMenuPageLoaded[port] != 0) {
        return;
    }

    slot = g_TeamManagement.teamManagement_cursorPos[port] - 1;
    charID = inMemRoster[port][slot].stats.CharID;
    abilities = inMemRoster[port][slot].stats.FieldingStats;
    pushPull = inMemRoster[port][slot].stats.HitTrajectoryPushPull;
    highLow = inMemRoster[port][slot].stats.HitTrajectoryHighLow;
    stance = inMemRoster[port][slot].stats.BattingStance;
    portRecord(scene, port, 0x19A)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x1B0)->frame = charID << 16;
    iconFrame = fn_80064918(charID);
    portRecord(scene, port, 0x1B2)->frame = iconFrame << 16;
    portRecord(scene, port, 0x1AC)->frame = 0;
    portRecord(scene, port, 0x1C4)->frame = charID << 16;
    zMenu_setAbilityIcons(scene, port, abilities);
    portRecord(scene, port, 0x1B8)->frame = 0;
    portRecord(scene, port, 0x1BA)->frame = 1 << 16;
    portRecord(scene, port, 0x1BC)->frame = 2 << 16;
    portRecord(scene, port, 0x1BE)->frame = 3 << 16;
    portRecord(scene, port, 0x1C0)->frame = 4 << 16;
    portRecord(scene, port, 0x1C2)->frame = 5 << 16;
    portRecord(scene, port, 0x1A0)->frame = 0;
    portRecord(scene, port, 0x1A2)->frame = 0;
    portRecord(scene, port, 0x1A4)->frame = 0;
    portRecord(scene, port, 0x1A6)->frame = 0;
    portRecord(scene, port, 0x1A8)->frame = 0;
    portRecord(scene, port, 0x1AA)->frame = 0;
    switch (pushPull) {
    case TRAJ_PUSH_PULL_NEUTRAL:
        portRecord(scene, port, 0x1A0)->playMode = UI_PLAY_FORWARD;
        portRecord(scene, port, 0x1A2)->playMode = UI_PLAY_STOP;
        portRecord(scene, port, 0x1A4)->playMode = UI_PLAY_STOP;
        break;
    case TRAJ_PUSH_PULL_PULL:
        if (stance == BATTING_HAND_RIGHT) {
            portRecord(scene, port, 0x1A0)->playMode = UI_PLAY_STOP;
            portRecord(scene, port, 0x1A2)->playMode = UI_PLAY_FORWARD;
            portRecord(scene, port, 0x1A4)->playMode = UI_PLAY_STOP;
        } else {
            portRecord(scene, port, 0x1A0)->playMode = UI_PLAY_STOP;
            portRecord(scene, port, 0x1A2)->playMode = UI_PLAY_STOP;
            portRecord(scene, port, 0x1A4)->playMode = UI_PLAY_FORWARD;
        }
        break;
    case TRAJ_PUSH_PULL_PUSH:
        if (stance == BATTING_HAND_RIGHT) {
            portRecord(scene, port, 0x1A0)->playMode = UI_PLAY_STOP;
            portRecord(scene, port, 0x1A2)->playMode = UI_PLAY_STOP;
            portRecord(scene, port, 0x1A4)->playMode = UI_PLAY_FORWARD;
        } else {
            portRecord(scene, port, 0x1A0)->playMode = UI_PLAY_STOP;
            portRecord(scene, port, 0x1A2)->playMode = UI_PLAY_FORWARD;
            portRecord(scene, port, 0x1A4)->playMode = UI_PLAY_STOP;
        }
        break;
    }
    switch (highLow) {
    case TRAJ_HIGH_LOW_LEVEL:
        portRecord(scene, port, 0x1A6)->playMode = UI_PLAY_FORWARD;
        portRecord(scene, port, 0x1A8)->playMode = UI_PLAY_STOP;
        portRecord(scene, port, 0x1AA)->playMode = UI_PLAY_STOP;
        break;
    case TRAJ_HIGH_LOW_HIGH:
        portRecord(scene, port, 0x1A6)->playMode = UI_PLAY_STOP;
        portRecord(scene, port, 0x1A8)->playMode = UI_PLAY_FORWARD;
        portRecord(scene, port, 0x1AA)->playMode = UI_PLAY_STOP;
        break;
    case TRAJ_HIGH_LOW_LOW:
        portRecord(scene, port, 0x1A6)->playMode = UI_PLAY_STOP;
        portRecord(scene, port, 0x1A8)->playMode = UI_PLAY_STOP;
        portRecord(scene, port, 0x1AA)->playMode = UI_PLAY_FORWARD;
        break;
    }
    portRecord(scene, port, 0x1C6)->flags |= UI_FLAG_VISIBLE;
    portRecord(scene, port, 0x1C6)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x19C)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x1AC)->frame = 0;
    portRecord(scene, port, 0x1AC)->playMode = UI_PLAY_FORWARD;
    portRecord(scene, port, 0x1D0)->flags &= ~UI_FLAG_VISIBLE;
    portRecord(scene, port, 0x1D0)->playMode = UI_PLAY_STOP;
    portRecord(scene, port, 0x1C8)->playMode = UI_PLAY_BACKWARD;
    g_TeamManagement.zMenuPageLoaded[port] = TRUE;
}
