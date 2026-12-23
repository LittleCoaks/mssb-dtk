#include "Dolphin/os.h"
#include "C3/actor/act.h"
#include "C3/skinning/SKNControl.h"
#include "C3/skinning/GQRSetup.h"
#include "C3/geoPalette.h"
#include "C3/geoPalette/DisplayObject.h"
#include "main/graphics/shadow_map.h"
#include "C3/skinning.h"
#include "C3/actor.h"
#include "C3/anim.h"
#include "C3/control.h"
#include "C3/actor/actorAnim.h"
#include "C3/control/frustum.h"
#include "main/system/memory_stack.h"
#include "Dolphin/gx.h"
#include "stl/math.h"

Mtx lbl_80111640 = {
    {-1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, -1.0f, 0.0f},
};

void ProcessActorBonesForShadows(ActorLayoutFile* layout) {
    int i;
    DODisplayData* pal = (DODisplayData*)layout->header.geoPaletteName;
    struct DODisplayObj* obj;

    for (i = 0; i < layout->header.totalBones; i++) {
        if ((layout->bones[i].pad16 & 0x18) && layout->bones[i].geoFileID != 0xFFFF) {
            obj = (struct DODisplayObj*)pal->descriptorArray[layout->bones[i].geoFileID].layout;
            updateMemoryLocation(obj, getShadowState()->texObjs);
        }
    }
}

void fn_800B2B4C(UnkB2B4C* obj, f32 value) {
    obj->value90 = value;
}

void fn_800B2B54(UnkB2B4C* obj, u16 index, u8 value) {
    obj->entries[index]->value134 = value;
}

void Set_FUN_800b2b6c(UnkB2B4C* obj, s32 value) {
    obj->value88 = value;
}

void callDSInsertListObject(UnkB2B4C* obj, u16 index) {
    DSInsertListObject(&obj->drawPriorityList, obj->drawPriorityList.Tail, (Ptr)obj->entries[index]);
}

struct DODisplayObj* ACTShareBoneDisplayObject(Actor* actor, u16 bone, Actor* src, u16 srcBone) {
    sBone* dst = actor->boneArray[bone];
    struct DODisplayObj* prev = dst->dispObj;

    if (src != NULL) {
        dst->dispObj = src->boneArray[srcBone]->dispObj;
    } else {
        dst->dispObj = NULL;
    }
    return prev;
}

void ACTRestoreBoneDisplayObject(Actor* actor, u16 bone) {
    sBone* b = actor->boneArray[bone];

    b->dispObj = b->unk18;
}

void fn_800B2BFC(struct _StadiumModelNode* node, u16 arg1, u16 arg2) {
    Actor* actor = (Actor*)node;

    actor->unk80 = arg1;
    actor->unk82 = arg2;
}

void fn_800B2C08(Actor* actor, u16 value) {
    actor->unk84 = value;
}

void ACTTransformByBoneMtx(Actor* actor, u16 bone, Vec* vec) {
    PSMTXMultVec(((Mtx*)actor->forwardMtxArray)[bone], vec, vec);
}

/* MSSB's actor is larger than the SDK's `Actor` in C3/actor.h; the
 * per-bone forward matrix array sits at 0x60 here. */
typedef struct {
    /* 0x00 */ u8 _00[0x60];
    /* 0x60 */ Mtx* forwardMtxArray;
} ActorBoneMtxView;

void maybeTransformVectorByAnimationMatrix(void* actor, u16 boneIndex, Vec* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    PSMTXMultVec(((ActorBoneMtxView*)actor)->forwardMtxArray[boneIndex], out, out);
}

void ACTGetBoneMtx(Actor* actor, u16 bone, Mtx out) {
    PSMTXCopy(((Mtx*)actor->forwardMtxArray)[bone], out);
}

void ACTSort(Actor* actor) {
    u16 i;
    Ptr cursor;

    actor->drawPriorityList.Head = NULL;
    actor->drawPriorityList.Tail = NULL;
    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->dispObj != NULL) {
            cursor = actor->drawPriorityList.Head;
            while (cursor != NULL) {
                if (((sBone*)cursor)->drawingPriority > actor->boneArray[i]->drawingPriority) {
                    break;
                }
                cursor = ((sBone*)cursor)->drawPriorityLink.Next;
            }
            DSInsertListObject(&actor->drawPriorityList, cursor, (Ptr)actor->boneArray[i]);
        }
    }
}

void fn_800B2D5C(Actor* actor) {
    GQRSetup5(8, 4, 8, 4);
    if (actor->skinObject->positionData->quantizeInfo == 0x40) {
        SKNIt(actor->boneArray, actor->skHeader, actor->skinObject->positionData->positionArray);
    } else {
        processModelDataRelated(actor->boneArray, actor->skHeader, actor->skinObject->positionData->positionArray);
    }
}

void fn_800B2DD0(Actor* actor, void* node) {
    Control blend;
    Mtx parentMtx;
    Mtx local;
    Mtx tmp;
    Mtx rot;
    sBone* parentBone;
    sBone* child;
    sBone* parent;
    sBone* bone = node;
    f32 weight;
    u16 flags;
    u16 i;

    flags = ((sBone*)node)->unk134;
    weight = actor->unk8C;
    switch (flags & 3) {
    case 0:
        weight = 1.0f;
        break;
    case 1:
        weight = weight;
        break;
    case 2:
        weight *= weight;
        break;
    default:
        weight = 1.0f;
        break;
    }

    if (flags & 0x20) {
        if (flags & 0x4) {
            bone->unkA4.controlParams.srt.t.x = bone->animationCtrl.controlParams.srt.t.x;
        }
        if (bone->unk134 & 0x8) {
            bone->unkA4.controlParams.srt.t.y = bone->animationCtrl.controlParams.srt.t.y;
        }
        if (bone->unk134 & 0x10) {
            bone->unkA4.controlParams.srt.t.z = bone->animationCtrl.controlParams.srt.t.z;
        }
    }

    if (bone->animationCtrl.type != 0) {
        if (actor->unk88 == NULL) {
            fn_800B84AC(&bone->animationCtrl, &bone->unkA4, &bone->animationCtrl, weight);
            CTRLBuildMatrix(&bone->animationCtrl, local);
        } else if (actor->unk94 == NULL || actor->unk94(bone, actor->boneArray[actor->unk88[0]], local, weight) == 0) {
            for (i = 0; i < actor->totalBones; i++) {
                if (bone->boneID == actor->boneArray[i]->boneID) {
                    parentBone = actor->boneArray[actor->unk88[i]];
                    break;
                }
            }
            fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
            if (bone->branch.Parent != NULL) {
                CTRLBuildMatrix_FlipY(&parentBone->animationCtrl, local);
            } else {
                CTRLBuildMatrix_FlipX(&parentBone->animationCtrl, local);
            }
            switch (bone->unk137) {
            case 1:
                PSMTXRotRad(rot, 'X', PI);
                PSMTXConcat(local, rot, local);
                break;
            case 2:
                PSMTXRotRad(rot, 'Y', PI);
                PSMTXConcat(local, rot, local);
                break;
            case 3:
                PSMTXRotRad(rot, 'Z', PI);
                PSMTXConcat(local, rot, local);
                break;
            }
        }
        if (bone->animPipe->replaceHierarchyCtrl == 0) {
            CTRLBuildMatrix(&bone->orientationCtrl, tmp);
            PSMTXConcat(tmp, local, local);
        }
    } else {
        fn_800B84AC(&blend, &bone->unkA4, &bone->orientationCtrl, weight);
        CTRLBuildMatrix(&blend, local);
    }

    parent = (sBone*)bone->branch.Parent;
    if (bone->inheritanceFlag == 1 && parent != NULL) {
        PSMTXConcat(parent->forwardMtx, local, bone->forwardMtx);
    } else {
        PSMTXConcat(parentMtx, local, bone->forwardMtx);
    }

    if (bone->dispObj != NULL) {
        DOSetWorldMatrix(bone->dispObj, bone->forwardMtx);
    }

    if (actor->skinObject != NULL) {
        PSMTXConcat(bone->forwardMtx, bone->orientationInvMtx, bone->skinMtx);
        if (actor->skinObject->lightingData != NULL) {
            PSMTXInverse(bone->skinMtx, local);
            PSMTXTranspose(local, bone->skinInvTransposeMtx);
        }
    }

    for (child = (sBone*)bone->branch.Children; child != NULL; child = (sBone*)child->branch.Next) {
        fn_800B2DD0(actor, child);
    }
}

void fn_800B313C(struct _StadiumModelNode* node) {
    Actor* actor = (Actor*)node;
    Control blend;
    Mtx worldMtx;
    Mtx local;
    Mtx tmp;
    Mtx rot;
    sBone* bone;
    sBone* parentBone;
    sBone* parent;
    f32 weight;
    u16 i;

    lbl_803CC1E8 = actor->unk99;
    CTRLBuildMatrix(&actor->worldControl, worldMtx);
    if (actor->unk88 != NULL) {
        PSMTXConcat(worldMtx, lbl_80111640, worldMtx);
    }

    for (i = 0; i < actor->totalBones; i++) {
        bone = actor->boneArray[i];
        weight = actor->unk8C;
        switch (bone->unk134 & 3) {
        case 0:
            weight = 1.0f;
            break;
        case 1:
            weight = weight;
            break;
        case 2:
            weight *= weight;
            break;
        default:
            weight = 1.0f;
            break;
        }

        if (bone->unk134 & 0x20) {
            if (bone->unk134 & 0x4) {
                bone->unkA4.controlParams.srt.t.x = bone->animationCtrl.controlParams.srt.t.x;
            }
            if (bone->unk134 & 0x8) {
                bone->unkA4.controlParams.srt.t.y = bone->animationCtrl.controlParams.srt.t.y;
            }
            if (bone->unk134 & 0x10) {
                bone->unkA4.controlParams.srt.t.z = bone->animationCtrl.controlParams.srt.t.z;
            }
        }

        if (bone->animationCtrl.type != 0) {
            if (actor->unk88 == NULL) {
                fn_800B84AC(&bone->animationCtrl, &bone->unkA4, &bone->animationCtrl, weight);
                CTRLBuildMatrix(&bone->animationCtrl, local);
            } else if (actor->unk94 == NULL || actor->unk94(bone, actor->boneArray[actor->unk88[i]], local, weight) == 0) {
                parentBone = actor->boneArray[actor->unk88[i]];
                fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
                if (bone->branch.Parent != NULL) {
                    CTRLBuildMatrix_FlipY(&parentBone->animationCtrl, local);
                } else {
                    CTRLBuildMatrix_FlipX(&parentBone->animationCtrl, local);
                }
                switch (bone->unk137) {
                case 1:
                    PSMTXRotRad(rot, 'X', PI);
                    PSMTXConcat(local, rot, local);
                    break;
                case 2:
                    PSMTXRotRad(rot, 'Y', PI);
                    PSMTXConcat(local, rot, local);
                    break;
                case 3:
                    PSMTXRotRad(rot, 'Z', PI);
                    PSMTXConcat(local, rot, local);
                    break;
                }
            }
            if (bone->animPipe->replaceHierarchyCtrl == 0) {
                CTRLBuildMatrix(&bone->orientationCtrl, tmp);
                PSMTXConcat(tmp, local, local);
            }
        } else {
            fn_800B84AC(&blend, &bone->unkA4, &bone->orientationCtrl, weight);
            CTRLBuildMatrix(&blend, local);
        }

        parent = (sBone*)bone->branch.Parent;
        if (bone->inheritanceFlag == 1 && parent != NULL) {
            PSMTXConcat(parent->forwardMtx, local, bone->forwardMtx);
        } else {
            PSMTXConcat(worldMtx, local, bone->forwardMtx);
        }

        if (bone->dispObj != NULL) {
            DOSetWorldMatrix(bone->dispObj, bone->forwardMtx);
        }

        if (actor->skinObject != NULL) {
            PSMTXConcat(bone->forwardMtx, bone->orientationInvMtx, bone->skinMtx);
            if (actor->skinObject->lightingData != NULL) {
                PSMTXInverse(bone->skinMtx, local);
                PSMTXTranspose(local, bone->skinInvTransposeMtx);
            }
        }
    }
}

void actorBoneRelated(void* obj, void* node, void* mtx) {
    Mtx local;
    Mtx tmp;
    Mtx rot;
    sBone* parent;
    sBone* parentBone;
    f32 weight;
    u16 index;
    MtxPtr parentMtx = mtx;
    sBone* bone = node;
    Actor* actor = obj;

    weight = actor->unk8C;
    switch (bone->unk134 & 3) {
    case 0:
        weight = 1.0f;
        break;
    case 1:
        weight = weight;
        break;
    case 2:
        weight *= weight;
        break;
    default:
        weight = 1.0f;
        break;
    }

    index = 0;
    while (index < actor->totalBones && bone->boneID != actor->boneArray[index]->boneID) {
        index++;
    }

    parent = (sBone*)bone->branch.Parent;
    if (parent != NULL) {
        actorBoneRelated(actor, parent, parentMtx);
    }

    if (bone->unk134 & 0x20) {
        if (bone->unk134 & 0x4) {
            bone->unkA4.controlParams.srt.t.x = bone->animationCtrl.controlParams.srt.t.x;
        }
        if (bone->unk134 & 0x8) {
            bone->unkA4.controlParams.srt.t.y = bone->animationCtrl.controlParams.srt.t.y;
        }
        if (bone->unk134 & 0x10) {
            bone->unkA4.controlParams.srt.t.z = bone->animationCtrl.controlParams.srt.t.z;
        }
    }

    if (bone->animationCtrl.type != 0) {
        if (actor->unk88 == NULL) {
            fn_800B84AC(&bone->animationCtrl, &bone->unkA4, &bone->animationCtrl, weight);
            CTRLBuildMatrix(&bone->animationCtrl, local);
        } else if (actor->unk94 == NULL || actor->unk94(bone, actor->boneArray[actor->unk88[index]], local, weight) == 0) {
            parentBone = actor->boneArray[actor->unk88[index]];
            fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
            if (bone->branch.Parent != NULL) {
                CTRLBuildMatrix_FlipY(&parentBone->animationCtrl, local);
            } else {
                CTRLBuildMatrix_FlipX(&parentBone->animationCtrl, local);
            }
            switch (bone->unk137) {
            case 1:
                PSMTXRotRad(rot, 'X', PI);
                PSMTXConcat(local, rot, local);
                break;
            case 2:
                PSMTXRotRad(rot, 'Y', PI);
                PSMTXConcat(local, rot, local);
                break;
            case 3:
                PSMTXRotRad(rot, 'Z', PI);
                PSMTXConcat(local, rot, local);
                break;
            }
        }
        if (bone->animPipe->replaceHierarchyCtrl == 0) {
            CTRLBuildMatrix(&bone->orientationCtrl, tmp);
            PSMTXConcat(tmp, local, local);
        }
    } else {
        CTRLBuildMatrix(&bone->orientationCtrl, local);
    }

    if (bone->inheritanceFlag == 1 && parent != NULL) {
        PSMTXConcat(parent->forwardMtx, local, bone->forwardMtx);
    } else {
        PSMTXConcat(parentMtx, local, bone->forwardMtx);
    }
}

void f_BuildBoneSkinOrientationMatrix(sBone* root, MtxPtr out) {
    Mtx local;
    Mtx world;

    for (; root != NULL; root = (sBone*)root->branch.Next) {
        if (root->inheritanceFlag == 1) {
            CTRLBuildMatrix(&root->orientationCtrl, local);
            PSMTXConcat(out, local, world);
            PSMTXInverse(world, root->orientationInvMtx);
        } else {
            CTRLBuildInverseMatrix(&root->orientationCtrl, root->orientationInvMtx);
        }
        if (root->branch.Children != NULL) {
            f_BuildBoneSkinOrientationMatrix((sBone*)root->branch.Children, world);
        }
    }
}

void ACTRender(Actor* actor, MtxPtr camera, u8 numLights, ...) {
    va_list list;
    sBone* bone;

    if (actor->unk98 & 9) {
        if (actor->skinObject != NULL) {
            fn_800B2D5C(actor);
            GXInvalidateVtxCache();
            va_start(list, numLights);
            if (actor->skHeader != NULL) {
                DOVARender(actor->skinObject, camera, numLights, &list);
            } else {
                DOVARenderSkin(actor->skinObject, camera, actor->skinMtxArray, actor->skinInvTransposeMtxArray, numLights, &list);
            }
            va_end(list);
        }

        for (bone = (sBone*)actor->drawPriorityList.Head; bone != NULL; bone = (sBone*)bone->drawPriorityLink.Next) {
            if (bone->dispObj != NULL) {
                DOSetWorldMatrix(bone->dispObj, bone->forwardMtx);
            }
            va_start(list, numLights);
            DOVARender(bone->dispObj, camera, numLights, &list);
            va_end(list);
        }
    }
}

int fn_800B3C04(s32 slot, struct _StadiumModelNode* node, Mtx camera) {
    Actor* actor = (Actor*)node;
    struct DODisplayObj* dispObj;
    sBone* bone = (sBone*)actor->drawPriorityList.Head;
    int result = 0;
    Vec pos = {0.0f, 0.0f, 0.0f};
    Vec box[8];
    Mtx m;

    if (actor->skinObject != NULL) {
        PSMTXCopy(((Mtx*)actor->forwardMtxArray)[actor->unk84], m);
        PSMTXMultVec(m, &pos, &pos);
        PSMTXConcat(camera, m, m);
        box[0].x = 1.2f * actor->skinObject->unk58;
        box[0].y = actor->skinObject->unk60 - pos.y;
        box[0].z = 1.2f * actor->skinObject->unk64;
        box[1].x = 1.2f * actor->skinObject->unk54;
        box[1].y = box[0].y;
        box[1].z = box[0].z;
        box[2].x = box[1].x;
        box[2].y = box[0].y;
        box[2].z = 1.2f * actor->skinObject->unk68;
        box[3].x = box[0].x;
        box[3].y = box[0].y;
        box[3].z = box[2].z;
        box[4].x = box[0].x;
        box[4].y = actor->skinObject->unk5C - pos.y;
        box[4].z = box[0].z;
        box[5].x = box[1].x;
        box[5].y = box[4].y;
        box[5].z = box[0].z;
        box[6].x = box[1].x;
        box[6].y = box[4].y;
        box[6].z = box[2].z;
        box[7].x = box[0].x;
        box[7].y = box[4].y;
        box[7].z = box[2].z;
        if (checkObjectVisibility(slot, box, m)) {
            if (actor->unk98 & 0x24) {
                addShadowBoundsPoint(pos);
            }
            return 3;
        }
        box[0].x = -2.0f;
        box[0].z = 2.0f;
        box[1].x = 2.0f;
        box[1].z = 2.0f;
        box[2].x = 2.0f;
        box[2].z = -2.0f;
        box[3].x = -2.0f;
        box[3].z = -2.0f;
        box[4].x = -2.0f;
        box[4].z = 2.0f;
        box[5].x = 2.0f;
        box[5].z = 2.0f;
        box[6].x = 2.0f;
        box[6].z = -2.0f;
        box[7].x = -2.0f;
        box[7].z = -2.0f;
        if (checkObjectVisibility(slot, box, m)) {
            result = 2;
        }
    }

    for (; bone != NULL; bone = (sBone*)bone->drawPriorityLink.Next) {
        dispObj = bone->dispObj;
        if (dispObj != NULL) {
            box[0].x = dispObj->unk58;
            box[0].y = dispObj->unk60;
            box[0].z = dispObj->unk64;
            box[1].x = dispObj->unk54;
            box[1].y = dispObj->unk60;
            box[1].z = dispObj->unk64;
            box[2].x = dispObj->unk54;
            box[2].y = dispObj->unk60;
            box[2].z = dispObj->unk68;
            box[3].x = dispObj->unk58;
            box[3].y = dispObj->unk60;
            box[3].z = dispObj->unk68;
            box[4].x = dispObj->unk58;
            box[4].y = dispObj->unk5C;
            box[4].z = dispObj->unk64;
            box[5].x = dispObj->unk54;
            box[5].y = dispObj->unk5C;
            box[5].z = dispObj->unk64;
            box[6].x = dispObj->unk54;
            box[6].y = dispObj->unk5C;
            box[6].z = dispObj->unk68;
            box[7].x = dispObj->unk58;
            box[7].y = dispObj->unk5C;
            box[7].z = dispObj->unk68;
            PSMTXConcat(camera, dispObj->worldMatrix, m);
            if (checkObjectVisibility(slot, box, m)) {
                if (actor->unk98 & 0x24) {
                    PSMTXMultVec(dispObj->worldMatrix, &pos, &pos);
                    addShadowBoundsPoint(pos);
                }
                return 3;
            }
        }
    }

    if ((u8)result && (actor->unk98 & 4)) {
        addShadowBoundsPoint(pos);
    }
    return result;
}

void fn_800B3F20(struct _StadiumModelNode* node) {
    Actor* actor = (Actor*)node;
    Mtx worldMtx;
    Vec b;
    Vec a;

    if (actor->unk80 != actor->unk82) {
        CTRLBuildMatrix(&actor->worldControl, worldMtx);
        if (actor->unk88 != NULL) {
            PSMTXConcat(worldMtx, lbl_80111640, worldMtx);
        }
        actorBoneRelated(actor, actor->boneArray[actor->unk80], worldMtx);
        actorBoneRelated(actor, actor->boneArray[actor->unk82], worldMtx);
        maybeTransformVectorByAnimationMatrix(actor, actor->unk82, &a);
        maybeTransformVectorByAnimationMatrix(actor, actor->unk80, &b);
        b.x = b.x - (a.x - b.x);
        b.z = b.z - (a.z - b.z);
        CTRLSetTranslation(&actor->worldControl, b.x, b.y, b.z);
    }
}

BOOL maybeBallRelated(Actor** actor, ActorLayout* layout, u16 actorID) {
    layout->actorID = actorID;
    *actor = maybeProcessActLayout(layout);
    return TRUE;
}

void InitBone(sBone* parent, ActorBone* node, Actor* actor, u16* index, sBone* bones) {
    sBone* bone;

    while (node != NULL) {
        bone = &bones[*index];
        bone->branch.Children = NULL;
        DSInsertBranchBelow(&actor->hierarchy, (Ptr)parent, (Ptr)bone);
        actor->boneArray[*index] = bone;

        bone->boneID = node->boneID;
        bone->inheritanceFlag = node->inheritanceFlag;
        bone->drawingPriority = node->drawingPriority;
        bone->orientationCtrl.type = 0;
        if (node->orientationCtrl != NULL) {
            bone->orientationCtrl = *node->orientationCtrl;
        }

        bone->dispObj = NULL;
        if (node->geoFileID != 0xFFFF) {
            DOGet(&bone->dispObj, actor->pal, node->geoFileID);
        }
        bone->unk18 = bone->dispObj;
        bone->animPipe = NULL;
        bone->animationCtrl.type = 0;
        bone->unkA4.type = 0;
        bone->unk134 = 1;
        bone->unk136 = 0;
        bone->unk137 = 0;

        bone->forwardMtx = ((Mtx*)actor->forwardMtxArray)[*index];
        PSMTXIdentity(bone->forwardMtx);
        if (actor->skinObject != NULL) {
            bone->skinMtx = ((Mtx*)actor->skinMtxArray)[*index];
            PSMTXIdentity(bone->skinMtx);
            bone->orientationInvMtx = ((Mtx*)actor->orientationInvMtxArray)[*index];
            PSMTXIdentity(bone->orientationInvMtx);
            if (actor->skinObject->lightingData != NULL) {
                bone->skinInvTransposeMtx = ((Mtx*)actor->skinInvTransposeMtxArray)[*index];
                PSMTXIdentity(bone->skinInvTransposeMtx);
            } else {
                bone->skinInvTransposeMtx = NULL;
            }
        } else {
            bone->skinMtx = NULL;
            bone->orientationInvMtx = NULL;
            bone->skinInvTransposeMtx = NULL;
        }

        (*index)++;
        if (node->branch.Children != NULL) {
            InitBone(bone, (ActorBone*)node->branch.Children, actor, index, bones);
        }
        node = (ActorBone*)node->branch.Next;
    }
}

static inline void ReleaseDisplayObj(struct DODisplayObj* dispObj) {
    if (dispObj->displayData != NULL) {
        freeMemoryBlock(dispObj->displayData);
    }
    if (dispObj->lightingData != NULL) {
        freeMemoryBlock(dispObj->lightingData);
    }
    if (dispObj->textureData != NULL) {
        freeMemoryBlock(dispObj->textureData);
    }
    if (dispObj->colorData != NULL) {
        freeMemoryBlock(dispObj->colorData);
    }
    if (dispObj->positionData != NULL) {
        freeMemoryBlock(dispObj->positionData);
    }
    freeMemoryBlock(dispObj);
}

void fn_800B4278(void* obj) {
    struct DODisplayObj* dispObj;
    s32 i;
    struct DODisplayObj* skin;
    Actor* actor;

    actor = obj;
    skin = actor->skinObject;

    ACTFreeAnimPipes(actor);
    for (i = actor->totalBones - 1; i >= 0; i--) {
        dispObj = actor->boneArray[i]->dispObj;
        if (dispObj != NULL) {
            ReleaseDisplayObj(dispObj);
        }
    }
    freeMemoryBlock(actor);
    if (skin != NULL) {
        ReleaseDisplayObj(actor->skinObject);
    }
}

static inline u16 GetCompSize(u8 type) {
    switch (type) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
        return 2;
    case 4:
        return 4;
    default:
        return 0;
    }
}

Actor* maybeProcessActLayout(ActorLayout* layout) {
    Actor* actor;
    u32 boneArraySize;
    u32 bonesSize;
    u32 mtxSize;
    u32 skinMtxSize = 0;
    u32 orientationInvSize = 0;
    u32 skinInvTransposeSize = 0;
    u32 positionSize = 0;
    PositionData* positionData;
    s32 normalOffset;
    u16 boneCount = 0;
    Mtx worldMtx;
    Actor temp; // only skinObject is used
    sBone* bones;

    boneArraySize = OSRoundUp32B(layout->totalBones * sizeof(sBone*));
    mtxSize = OSRoundUp32B(layout->totalBones * sizeof(Mtx));
    if (layout->skinFileID != 0xFFFF) {
        DOGet(&temp.skinObject, (DODisplayDataPtr)layout->geoPaletteName, layout->skinFileID);
        skinMtxSize = OSRoundUp32B(layout->totalBones * sizeof(Mtx));
        orientationInvSize = OSRoundUp32B(layout->totalBones * sizeof(Mtx));
        if (temp.skinObject->lightingData != NULL) {
            skinInvTransposeSize = OSRoundUp32B(layout->totalBones * sizeof(Mtx));
        }
        positionData = temp.skinObject->positionData;
        positionSize = OSRoundUp32B(positionData->numPositions * (positionData->compCount * GetCompSize(positionData->quantizeInfo >> 4)));
    }

    bonesSize = OSRoundUp32B(layout->totalBones * sizeof(sBone));
    actor = _OSAllocFromHeap(0x20, sizeof(Actor) + boneArraySize + mtxSize + skinMtxSize + orientationInvSize + positionSize + skinInvTransposeSize + bonesSize);
    actor->boneArray = (sBone**)(actor + 1);
    actor->forwardMtxArray = (MtxPtr)((u8*)actor->boneArray + boneArraySize);
    actor->skinObject = temp.skinObject;
    actor->skHeader = NULL;
    PSMTXIdentity(worldMtx);
    actor->actorID = layout->actorID;
    actor->layout = layout;
    actor->totalBones = layout->totalBones;
    DSInitTree(&actor->hierarchy, NULL, &((sBone*)NULL)->branch);
    DSInitList(&actor->drawPriorityList, NULL, &((sBone*)NULL)->drawPriorityLink);
    actor->pal = NULL;
    if (layout->geoPaletteName != NULL) {
        actor->pal = (DODisplayDataPtr)layout->geoPaletteName;
    }

    if (layout->skinFileID != 0xFFFF) {
        DOSetWorldMatrix(actor->skinObject, worldMtx);
        actor->skinMtxArray = (MtxPtr)((u8*)actor->forwardMtxArray + mtxSize);
        actor->orientationInvMtxArray = (MtxPtr)((u8*)actor->skinMtxArray + skinMtxSize);
        normalOffset = actor->skinObject->lightingData->normalArray - actor->skinObject->positionData->positionArray;
        actor->skinObject->positionData->positionArray = (char*)actor->orientationInvMtxArray + orientationInvSize;
        actor->skinObject->lightingData->normalArray = actor->skinObject->positionData->positionArray + normalOffset;
        if (actor->skinObject->lightingData != NULL) {
            actor->skinInvTransposeMtxArray = (MtxPtr)(actor->skinObject->positionData->positionArray + positionSize);
        } else {
            actor->skinInvTransposeMtxArray = NULL;
        }
    } else {
        actor->skinObject = NULL;
        actor->skinMtxArray = NULL;
        actor->orientationInvMtxArray = NULL;
        actor->skinInvTransposeMtxArray = NULL;
    }

    bones = (sBone*)((u8*)actor->forwardMtxArray + mtxSize + skinMtxSize + orientationInvSize + positionSize + skinInvTransposeSize);
    actor->worldControl.type = 0;
    if (layout->hierarchy.Root != NULL) {
        InitBone(NULL, (ActorBone*)layout->hierarchy.Root, actor, &boneCount, bones);
    }
    if (boneCount != actor->totalBones) {
        OSPanic("act.c", 496, "Incorrect number of bones in actor");
    }
    if (actor->skinObject != NULL) {
        f_BuildBoneSkinOrientationMatrix((sBone*)actor->hierarchy.Root, worldMtx);
    }

    ACTSort(actor);
    actor->unk80 = 0;
    actor->unk82 = 0;
    actor->unk84 = 0;
    actor->unk88 = NULL;
    actor->unk8C = 1.0f;
    actor->unk90 = 0.0f;
    actor->unk99 = 0;
    actor->unk98 = 0;
    actor->unk94 = NULL;
    return actor;
}

void ACTSetSkinHeader(Actor* actor, int value) {
    actor->skHeader = (sHdr*)value;
}

void renderingRelated(UnkLayoutDrawArg* arg) {
    Vec box[8];
    Mtx m;
    MtxPtr worldMtx = arg->worldMtx;
    MtxPtr camera = arg->camera;
    s32 i;
    ActorLayoutFile* layout = arg->layout;
    struct DODisplayObj* dispObj;
    DODisplayDataPtr pal = (DODisplayDataPtr)layout->header.geoPaletteName;

    for (i = 0; i < layout->header.totalBones; i++) {
        if (layout->bones[i].geoFileID != 0xFFFF) {
            dispObj = (struct DODisplayObj*)pal->descriptorArray[layout->bones[i].geoFileID].layout;
            CTRLBuildMatrix(layout->bones[i].orientationCtrl, dispObj->worldMatrix);
            PSMTXConcat(worldMtx, dispObj->worldMatrix, dispObj->worldMatrix);
            PSMTXConcat(camera, dispObj->worldMatrix, m);
            box[0].x = dispObj->unk58;
            box[0].y = dispObj->unk60;
            box[0].z = dispObj->unk64;
            box[1].x = dispObj->unk54;
            box[1].y = dispObj->unk60;
            box[1].z = dispObj->unk64;
            box[2].x = dispObj->unk54;
            box[2].y = dispObj->unk60;
            box[2].z = dispObj->unk68;
            box[3].x = dispObj->unk58;
            box[3].y = dispObj->unk60;
            box[3].z = dispObj->unk68;
            box[4].x = dispObj->unk58;
            box[4].y = dispObj->unk5C;
            box[4].z = dispObj->unk64;
            box[5].x = dispObj->unk54;
            box[5].y = dispObj->unk5C;
            box[5].z = dispObj->unk64;
            box[6].x = dispObj->unk54;
            box[6].y = dispObj->unk5C;
            box[6].z = dispObj->unk68;
            box[7].x = dispObj->unk58;
            box[7].y = dispObj->unk5C;
            box[7].z = dispObj->unk68;
            if (checkObjectVisibility(0, box, m)) {
                if (layout->bones[i].pad16 & 1) {
                    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
                } else {
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                }
                switch (layout->bones[i].pad16 & 6) {
                case 2:
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
                    break;
                case 4:
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCOL, GX_BL_ZERO, GX_LO_CLEAR);
                    break;
                default:
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                    break;
                }
                DOVARender(dispObj, camera, 0, NULL);
            }
        }
    }
}

void haveActLayoutPointToGeoHeader(void* layout, void* geo) {
    ((ActorLayout*)layout)->geoPaletteName = geo;
}

void LoadActorLayout(void* data) {
    ActorLayoutFile* layout = data;
    ActorBone* bones;
    u32 i;

    if (layout->header.userDataSize && layout->header.userData) {
        layout->header.userData = (char*)((u32)layout->header.userData + (u32)layout);
    }
    if (layout->header.hierarchy.Root) {
        layout->header.hierarchy.Root = (Ptr)((u32)layout->header.hierarchy.Root + (u32)layout);
    }
    if (layout->header.geoPaletteName) {
        layout->header.geoPaletteName = (char*)((u32)layout->header.geoPaletteName + (u32)layout);
    }
    bones = (ActorBone*)((u32)layout + sizeof(ActorLayout));
    for (i = 0; i < layout->header.totalBones; i++) {
        if (bones[i].orientationCtrl) {
            bones[i].orientationCtrl = (Control*)((u32)layout + (u32)bones[i].orientationCtrl);
        }
        if (bones[i].branch.Prev) {
            bones[i].branch.Prev = (Ptr)((u32)layout + (u32)bones[i].branch.Prev);
        }
        if (bones[i].branch.Next) {
            bones[i].branch.Next = (Ptr)((u32)layout + (u32)bones[i].branch.Next);
        }
        if (bones[i].branch.Parent) {
            bones[i].branch.Parent = (Ptr)((u32)layout + (u32)bones[i].branch.Parent);
        }
        if (bones[i].branch.Children) {
            bones[i].branch.Children = (Ptr)((u32)layout + (u32)bones[i].branch.Children);
        }
    }
}

void AdjustActorPointers(void* data) {
    ActorLayoutFile* layout = data;
    int i;

    layout->header.hierarchy.Offset = (u32)layout + layout->header.hierarchy.Offset;
    layout->header.hierarchy.Root = (Ptr)((u32)layout + (u32)layout->header.hierarchy.Root);
    layout->header.geoPaletteName = (char*)((u32)layout + (u32)layout->header.geoPaletteName);
    layout->header.userData = (char*)((u32)layout + (u32)layout->header.userData);
    for (i = 0; i < layout->header.totalBones; i++) {
        layout->bones[i].orientationCtrl = (Control*)((u32)layout + (u32)layout->bones[i].orientationCtrl);
    }
}
