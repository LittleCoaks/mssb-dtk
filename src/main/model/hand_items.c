#include "main/model/hand_items.h"
#include "main/model/model.h"
#include "main/team_management/character_tables.h"
#include "main/model/actor_object.h"
#include "C3/actor/act.h"
#include "game/animation/character_anims.h"


u16 specialBatAttachSlots[4][2] = {{2, 3}, {6, 7}, {6, 7}, {4, 5}};

void updateBowserJrHandParts(CharacterModel* a, ActorObjectEntry* entry) {
    BOOL hidden;

    if (a == NULL || a->handPose == NULL) {
        hidden = TRUE;
    } else {
        hidden = ((getHandTrackFlags(&a->handPose->effect.ctl) >> 28) & 1) ^ 1;
    }

    if (hidden) {
        if (a->partBones[75] != NO_BONE) {
            ACTRestoreBoneDisplayObject(entry->actor, a->partBones[75]);
        }
        if (a->partBones[76] != NO_BONE) {
            ACTShareBoneDisplayObject(entry->actor, a->partBones[76], NULL, 0);
        }
    } else {
        if (a->partBones[75] != NO_BONE) {
            ACTShareBoneDisplayObject(entry->actor, a->partBones[75], NULL, 0);
        }
        if (a->partBones[76] != NO_BONE) {
            ACTRestoreBoneDisplayObject(entry->actor, a->partBones[76]);
        }
    }
}

BOOL hideBowserJrSpareHandPart(CharacterModel* a, ActorObjectEntry* entry) {
    u16 bone = a->partBones[76];

    if (bone != NO_BONE) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
    }
    return FALSE;
}

void updateGoombaBatAttach(CharacterModel* a) {
    s32 i;
    BOOL flag;
    u16 slots[2];
    void* handPtrs[2];
    HandItemSet* hand;
    u32 mode;

    switch (a->charId) {
    case CHAR_ID_GOOMBA:
        i = 1;
        break;
    case CHAR_ID_PARAGOOMBA:
        i = 2;
        break;
    }

    if ((a->animId >= CHARACTER_ANIM_MENU_IDLE && a->animId < CHARACTER_ANIM_COUNT) || a->animId == -1) {
        setHandModelAttached(a->objIndex, specialBatAttachSlots[i][0], FALSE);
        setHandModelAttached(a->objIndex, specialBatAttachSlots[i][1], FALSE);
        setHandModelAttached(a->objIndex, 0, FALSE);
        setHandModelAttached(a->objIndex, 1, FALSE);
        return;
    }

    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_TOY_FIELD) {
        if (a->isBatter != 0) {
            flag = !a->battingStance;
            setHandModelAttached(a->objIndex, !flag, FALSE);
        } else {
            flag = !a->fieldingArm;
            setHandModelAttached(a->objIndex, !flag, TRUE);
        }
    } else if (mode == GAME_TYPE_MINIGAMES) {
        flag = !a->battingStance;
        setHandModelAttached(a->objIndex, !flag, FALSE);
    } else if (a->objIndex >= 9) {
        flag = !a->battingStance;
        setHandModelAttached(a->objIndex, !flag, FALSE);
    } else {
        flag = !a->fieldingArm;
        setHandModelAttached(a->objIndex, !flag, TRUE);
    }

    setHandModelAttached(a->objIndex, flag, FALSE);

    slots[flag] = specialBatAttachSlots[i][0];
    slots[!flag] = specialBatAttachSlots[i][1];

    hand = a->handItems;
    if (hand == NULL) {
        return;
    }

    if (a->isBatter == 0) {
        setHandModelAttached(a->objIndex, slots[0], FALSE);
        setHandModelAttached(a->objIndex, slots[1], FALSE);
        return;
    }

    handPtrs[flag] = &hand->blocks[0].effect.ctl;
    handPtrs[!flag] = &hand->blocks[1].effect.ctl;

    i = 1;
    do {
        if (getHandTrackFlags(handPtrs[i]) & 0x20000000) {
            setHandModelAttached(a->objIndex, slots[i], TRUE);
        } else {
            setHandModelAttached(a->objIndex, slots[i], FALSE);
        }
    } while (i-- != 0);
}

void updateSpecialBatAttach(CharacterModel* a, void* unused) {
    s32 i;
    BOOL flag;
    u16 slots[2];
    void* handPtrs[2];
    u32 mode;

#if VERSION >= VERSION_JP // the demos don't check for a missing character
    if (a == NULL) {
        return;
    }
#endif

    setHandModelAttached(a->objIndex, 0, FALSE);
    setHandModelAttached(a->objIndex, 1, FALSE);

#if VERSION >= VERSION_JP // the demos leave the special bat as it is in the menu animations
    switch (a->charId) {
    case CHAR_ID_PETEY:
        i = 0;
        break;
    case CHAR_ID_MONTY:
        i = 3;
        break;
    }
#endif

    if ((a->animId >= CHARACTER_ANIM_MENU_IDLE && a->animId < CHARACTER_ANIM_COUNT) || a->animId == -1) {
#if VERSION >= VERSION_JP // the demos leave the special bat as it is
        setHandModelAttached(a->objIndex, specialBatAttachSlots[i][0], FALSE);
        setHandModelAttached(a->objIndex, specialBatAttachSlots[i][1], FALSE);
#endif
        return;
    }

    if (a->handItems == NULL) {
        return;
    }

    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_TOY_FIELD || mode == GAME_TYPE_MINIGAMES) {
        if (a->isBatter != 0) {
            flag = !a->battingStance;
        } else {
            flag = !a->fieldingArm;
        }
    } else if (a->objIndex >= 9) {
        flag = !a->battingStance;
    } else {
        flag = !a->fieldingArm;
    }

#if VERSION < VERSION_JP // the demos pick the special bat here
    switch (a->charId) {
    case CHAR_ID_PETEY:
        i = 0;
        break;
    case CHAR_ID_MONTY:
        i = 3;
        break;
    }
#endif

    handPtrs[flag] = a->handItems->blocks[0].effect.enabled != 0 ? &a->handItems->blocks[0].effect.ctl : NULL;
    handPtrs[!flag] = a->handItems->blocks[1].effect.enabled != 0 ? &a->handItems->blocks[1].effect.ctl : NULL;
    slots[flag] = specialBatAttachSlots[i][0];
    slots[!flag] = specialBatAttachSlots[i][1];

    for (i = 0; i < 2; i++) {
        u32 trackFlags = handPtrs[i] != NULL ? getHandTrackFlags(handPtrs[i]) : 0;
        if ((trackFlags & 0x20000000) && (a->isHoldingBall != 0 || a->isBatter != 0)) {
            setHandModelAttached(a->objIndex, slots[i], TRUE);
        } else {
            setHandModelAttached(a->objIndex, slots[i], FALSE);
        }
    }
}

s32 initSpecialHandBones(CharacterModel* a, ActorObjectEntry* entry) {
    u16 bone0;
    u16 bone1;
    s32 slot0;
    s32 slot1;

    switch (a->charId) {
    case CHAR_ID_PETEY:
        bone0 = a->partBones[20];
        slot0 = 2;
        bone1 = a->partBones[26];
        slot1 = 3;
        break;
    case CHAR_ID_MONTY:
        bone0 = a->partBones[74];
        slot0 = 4;
        bone1 = a->partBones[75];
        slot1 = 5;
        break;
    case CHAR_ID_GOOMBA:
        bone0 = a->partBones[60];
        slot0 = 6;
        bone1 = a->partBones[61];
        slot1 = 7;
        break;
    case CHAR_ID_PARAGOOMBA:
        bone0 = a->partBones[60];
        slot0 = 6;
        bone1 = a->partBones[61];
        slot1 = 7;
        break;
    default:
        return 0;
    }

    setHandModelAttached(a->objIndex, 0, FALSE);
    setHandModelAttached(a->objIndex, 1, FALSE);
    setHandModelAttached(a->objIndex, slot0, FALSE);
    setHandModelAttached(a->objIndex, slot1, FALSE);

    if (bone0 != NO_BONE) {
        ACTAppendToDrawList(entry->actor, bone0);
    }
    if (bone1 != NO_BONE) {
        ACTAppendToDrawList(entry->actor, bone1);
    }
    return 0;
}
