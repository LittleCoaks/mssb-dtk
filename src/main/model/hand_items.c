#include "main/model/hand_items.h"
#include "main/model/File_0x8001d180.h"
#include "static/UnknownHomes_Static.h"
#include "main/model/File_0x800bdd74.h"
#include "C3/actor/act.h"

extern struct DODisplayObj* ACTShareBoneDisplayObject(Actor* actor, u16 bone, Actor* src, u16 srcBone);
extern void ACTRestoreBoneDisplayObject(Actor* actor, u16 bone);

u16 specialBatAttachSlots[4][2] = {{2, 3}, {6, 7}, {6, 7}, {4, 5}};

void updateBowserJrHandParts(CharacterStateActor* a, ActorObjectEntry* entry) {
    BOOL hidden;

    if (a == NULL || a->_02C == NULL) {
        hidden = TRUE;
    } else {
        hidden = ((getHandTrackFlags(a->_02C + 0x10) >> 28) & 1) ^ 1;
    }

    if (hidden) {
        if (a->partIdx[75] != 0xFFFF) {
            ACTRestoreBoneDisplayObject(entry->actor, a->partIdx[75]);
        }
        if (a->partIdx[76] != 0xFFFF) {
            ACTShareBoneDisplayObject(entry->actor, a->partIdx[76], NULL, 0);
        }
    } else {
        if (a->partIdx[75] != 0xFFFF) {
            ACTShareBoneDisplayObject(entry->actor, a->partIdx[75], NULL, 0);
        }
        if (a->partIdx[76] != 0xFFFF) {
            ACTRestoreBoneDisplayObject(entry->actor, a->partIdx[76]);
        }
    }
}

BOOL hideBowserJrSpareHandPart(CharacterStateActor* a, ActorObjectEntry* entry) {
    u16 bone = a->partIdx[76];

    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
    }
    return FALSE;
}

void updateGoombaBatAttach(CharacterStateActor* a) {
    s32 i;
    BOOL flag;
    u16 slots[2];
    void* handPtrs[2];
    void* hand;
    u32 mode;

    switch (a->_252) {
    case CHAR_ID_GOOMBA:
        i = 1;
        break;
    case CHAR_ID_PARAGOOMBA:
        i = 2;
        break;
    }

    if ((a->_062 >= 0x69 && a->_062 < 0x75) || a->_062 == -1) {
        setHandModelAttached(a->_254, specialBatAttachSlots[i][0], FALSE);
        setHandModelAttached(a->_254, specialBatAttachSlots[i][1], FALSE);
        setHandModelAttached(a->_254, 0, FALSE);
        setHandModelAttached(a->_254, 1, FALSE);
        return;
    }

    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_TOY_FIELD) {
        if (a->_278 != 0) {
            flag = !a->_25B;
            setHandModelAttached(a->_254, !flag, FALSE);
        } else {
            flag = !a->_25A;
            setHandModelAttached(a->_254, !flag, TRUE);
        }
    } else if (mode == GAME_TYPE_MINIGAMES) {
        flag = !a->_25B;
        setHandModelAttached(a->_254, !flag, FALSE);
    } else if (a->_254 >= 9) {
        flag = !a->_25B;
        setHandModelAttached(a->_254, !flag, FALSE);
    } else {
        flag = !a->_25A;
        setHandModelAttached(a->_254, !flag, TRUE);
    }

    setHandModelAttached(a->_254, flag, FALSE);

    slots[flag] = specialBatAttachSlots[i][0];
    slots[!flag] = specialBatAttachSlots[i][1];

    hand = a->_030;
    if (hand == NULL) {
        return;
    }

    if (a->_278 == 0) {
        setHandModelAttached(a->_254, slots[0], FALSE);
        setHandModelAttached(a->_254, slots[1], FALSE);
        return;
    }

    handPtrs[flag] = (u8*)hand + 0x10;
    handPtrs[!flag] = (u8*)hand + 0x74;

    i = 1;
    do {
        if (getHandTrackFlags(handPtrs[i]) & 0x20000000) {
            setHandModelAttached(a->_254, slots[i], TRUE);
        } else {
            setHandModelAttached(a->_254, slots[i], FALSE);
        }
    } while (i-- != 0);
}

void updateSpecialBatAttach(CharacterStateActor* a) {
    s32 i;
    BOOL flag;
    u16 slots[2];
    void* handPtrs[2];
    u32 mode;

    if (a == NULL) {
        return;
    }

    setHandModelAttached(a->_254, 0, FALSE);
    setHandModelAttached(a->_254, 1, FALSE);

    switch (a->_252) {
    case CHAR_ID_PETEY:
        i = 0;
        break;
    case CHAR_ID_MONTY:
        i = 3;
        break;
    }

    if ((a->_062 >= 0x69 && a->_062 < 0x75) || a->_062 == -1) {
        setHandModelAttached(a->_254, specialBatAttachSlots[i][0], FALSE);
        setHandModelAttached(a->_254, specialBatAttachSlots[i][1], FALSE);
        return;
    }

    if (a->_030 == NULL) {
        return;
    }

    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_TOY_FIELD || mode == GAME_TYPE_MINIGAMES) {
        if (a->_278 != 0) {
            flag = !a->_25B;
        } else {
            flag = !a->_25A;
        }
    } else if (a->_254 >= 9) {
        flag = !a->_25B;
    } else {
        flag = !a->_25A;
    }

    handPtrs[flag] = a->_030[0x5D] != 0 ? a->_030 + 0x10 : NULL;
    handPtrs[!flag] = a->_030[0xC1] != 0 ? a->_030 + 0x74 : NULL;
    slots[flag] = specialBatAttachSlots[i][0];
    slots[!flag] = specialBatAttachSlots[i][1];

    for (i = 0; i < 2; i++) {
        u32 trackFlags = handPtrs[i] != NULL ? getHandTrackFlags(handPtrs[i]) : 0;
        if ((trackFlags & 0x20000000) && (a->_274 != 0 || a->_278 != 0)) {
            setHandModelAttached(a->_254, slots[i], TRUE);
        } else {
            setHandModelAttached(a->_254, slots[i], FALSE);
        }
    }
}

s32 initSpecialHandBones(CharacterStateActor* a, ActorObjectEntry* entry) {
    u16 bone0;
    u16 bone1;
    s32 slot0;
    s32 slot1;

    switch (a->_252) {
    case CHAR_ID_PETEY:
        bone0 = a->partIdx[20];
        slot0 = 2;
        bone1 = a->partIdx[26];
        slot1 = 3;
        break;
    case CHAR_ID_MONTY:
        bone0 = a->partIdx[74];
        slot0 = 4;
        bone1 = a->partIdx[75];
        slot1 = 5;
        break;
    case CHAR_ID_GOOMBA:
        bone0 = a->partIdx[60];
        slot0 = 6;
        bone1 = a->partIdx[61];
        slot1 = 7;
        break;
    case CHAR_ID_PARAGOOMBA:
        bone0 = a->partIdx[60];
        slot0 = 6;
        bone1 = a->partIdx[61];
        slot1 = 7;
        break;
    default:
        return 0;
    }

    setHandModelAttached(a->_254, 0, FALSE);
    setHandModelAttached(a->_254, 1, FALSE);
    setHandModelAttached(a->_254, slot0, FALSE);
    setHandModelAttached(a->_254, slot1, FALSE);

    if (bone0 != 0xFFFF) {
        callDSInsertListObject((UnkB2B4C*)entry->actor, bone0);
    }
    if (bone1 != 0xFFFF) {
        callDSInsertListObject((UnkB2B4C*)entry->actor, bone1);
    }
    return 0;
}
