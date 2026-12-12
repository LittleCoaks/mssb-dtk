#include "Unknown/File_0x80024d2c.h"
#include "Dolphin/OS/OSCache.h"
#include <string.h>

static inline void bindTracks(ActorBindFile* file, ActorBindActor* actor) {
    u32* ptr;
    int i;
    int type;
    ActorBindTrack* track;
    u32* extraPtr;
    ActorBindNode* nodes;
    u32 subType;
    u32 val;
    u32 extraVal;
    ActorBindExtra* extra;
    ActorBindSkeleton* skel;

    if (file->tracks == NULL) {
        return;
    }

    file->actor = actor;
    extra = actor->data->extra;
    skel = actor->data->skeleton;
    if (extra == NULL) {
        extraVal = 0;
        nodes = NULL;
    } else {
        if ((extraPtr = extra->ptrA) != NULL) {
            extraPtr = &extraPtr[0x30 / 4];
            extraVal = *extraPtr;
        } else if ((extraPtr = extra->ptrB) != NULL) {
            extraPtr = &extraPtr[0x60 / 4];
            extraVal = *extraPtr;
        } else {
            extraPtr = NULL;
            extraVal = 0;
        }
        nodes = extra->nodes;
    }

    track = file->tracks;
    for (i = 0; i < file->numTracks; i++) {
        subType = track->subType;
        type = track->type;
        switch (type) {
        case 0:
            ptr = &nodes[track->index].value;
            val = *ptr;
            break;
        case 1:
            if (subType == 6) {
                ptr = extraPtr;
                val = extraVal;
            } else {
                ptr = skel->entries[track->index].targets->a;
                val = *ptr;
            }
            break;
        case 2:
            ptr = skel->entries[track->index].targets->d;
            val = *ptr;
            break;
        case 3:
            ptr = skel->entries[track->index].targets->b;
            val = *ptr;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            ptr = &skel->entries[track->index].targets->c[type - 4].value;
            val = *ptr;
            break;
        }
        track->ptr = ptr;
        track->value = val;
        track++;
    }
}

#define ACT_DESC(ctl) ((ActRelatedDesc*)((u8*)(ctl) + 0x18 + (ctl)->s0A * 8))

s32 lbl_803CBC68[2];
extern u8 drawBufferIndex;

static inline int ctlMidActive(ActRelatedCtl* ctl) {
    if (ctl != NULL) {
        return ctl->flagMid & (1 << (drawBufferIndex != 0));
    }
    return 0;
}

static inline int ctlLowActive(ActRelatedCtl* ctl) {
    if (ctl != NULL) {
        return ctl->flagLow & (1 << (drawBufferIndex != 0));
    }
    return 0;
}

u32 getHandTrackFlags(void* p) {
    ActRelatedCtl* ctl = p;
    ActRelatedDesc* desc = ACT_DESC(ctl);
    s32 i = desc->keyCount;

    while (i-- != 0) {
        if ((f32)desc->keys[i].time <= ctl->f00) {
            return ((u32*)desc->keys)[i] & 0xF0000000;
        }
    }
    return 0;
}

s32 fn_80024DB0(void* p) {
    ActRelatedCtl* ctl = p;
    u32 atRest;
    ActRelatedDesc* desc = ACT_DESC(ctl);
    ActRelatedKey* keys;
    u16 oldIdx;
    s32 done;

    if (ctl->s0E == 0) {
        return 0;
    }
    if (!ctl->active) {
        return 0;
    }
    atRest = 0.0f == ctl->f00;
    oldIdx = ctl->s0C;
    ctl->f00 = ctl->f00 + ctl->f04;
    if (ctl != NULL) {
        ctl->flagMid = 3;
    }
    done = ctl->f00 >= (f32)desc->duration;
    if (done) {
        if (ctl->s0E > 0) {
            ctl->s0E--;
        }
        if (ctl->s0E != 0) {
            ctl->f00 = ctl->f00 - (f32)desc->duration;
            ctl->s0C = desc->keyCount;
            do {
                ctl->s0C--;
                keys = desc->keys;
            } while ((f32)keys[ctl->s0C].time > ctl->f00);
        } else {
            ctl->f00 = (f32)desc->duration;
        }
    } else if (ctl->s0C < desc->keyCount - 1) {
        while (keys = desc->keys, ctl->f00 >= (f32)keys[ctl->s0C + 1].time) {
            ctl->s0C++;
        }
    }
    if (atRest != 0 || oldIdx != ctl->s0C) {
        if (ctl != NULL) {
            ctl->flagLow = 3;
        }
    }
    return done;
}

void fn_80024FA4(void* actorp, void* setp, void* ctlp, s32 slot) {
    ActorBindActor* actor = actorp;
    ActMorphSet* set = setp;
    ActRelatedCtl* ctl = ctlp;
    ActRelatedDesc* desc = ACT_DESC(ctl);
    ActRelatedKey* keys;
    ActorBindExtra* extra;
    ActorBindSkeleton* skel;
    ActorBindNode* nodes;
    u32* extraPtr;
    u32 extraVal;
    u8 hold = 0;
    u32 idx;
    s32 count;
    u32 next;
    s32 mode;
    s32 slotA;
    s32 slotB;
    f32 t0;
    f32 t1;
    f32 w;
    f32 wi;
    s32 wA24;
    s32 wB24;
    s32 wA16;
    s32 wB16;
    s32 g;
    s32 groupOff;
    s32 r;
    s32 e;
    s32 off;
    s32 k;
    u32 j;
    ActMorphGroup* grp;
    ActMorphRecord* rec;
    ActMorphEntry* ent;
    ActMorphEntry* entries;
    s32 comps;
    s32 elemSize;
    u8* dst;
    u8* srcA;
    u8* srcB;
    u32 data;
    u32 size;

    if (set == NULL) {
        return;
    }
    if (set->entries == NULL) {
        return;
    }
    if (!ctlMidActive(ctl) && !ctlLowActive(ctl)) {
        return;
    }

    idx = ctl->s0C;
    count = desc->keyCount;
    if (idx == count || (hold = desc->keys[idx + 1].hold) != 0) {
        if (!ctlLowActive(ctl)) {
            return;
        }
    }

    extra = actor->data->extra;
    skel = actor->data->skeleton;
    if (extra == NULL) {
        extraVal = 0;
        nodes = NULL;
    } else {
        if ((extraPtr = extra->ptrA) != NULL) {
            extraVal = extraPtr[0x30 / 4];
        } else if ((extraPtr = extra->ptrB) != NULL) {
            extraVal = extraPtr[0x60 / 4];
        } else {
            extraVal = 0;
        }
        nodes = extra->nodes;
    }

    keys = desc->keys;
    next = idx + 1;
    t0 = (f32)keys[idx].time;
    if (next == count) {
        t1 = 0.0f;
        hold = 1;
    } else {
        t1 = (f32)keys[next].time;
    }

    if (hold) {
        mode = 0;
    } else {
        f32 wA;
        f32 wB;
        f32 f;

        if (keys[idx].hasWeight) {
            wA = 1.0f - (f32)keys[idx].weight / 100.0f;
        } else {
            wA = 0.0f;
        }
        if (keys[next].hasWeight) {
            wB = (f32)keys[idx + 1].weight / 100.0f;
        } else {
            wB = 1.0f;
        }
        f = ctl->f00;
        if (f == t0) {
            w = wA;
            mode = 0;
        } else if (f == t1) {
            w = wB;
            mode = 1;
        } else {
            mode = 2;
            w = (f - t0) / (t1 - t0) * (wB - wA) + wA;
        }
        if (1.0f != w && 0.0f != w) {
            mode = 2;
        }
        {
            f32 one = 1.0f;

            wA24 = (s32)(16777216.0f * (one - w));
            wA16 = (s32)(65536.0f * (one - w));
        }
        wB24 = 0x1000000 - wA24;
        wB16 = 0x10000 - wA16;
    }

    if (keys[idx].override && slot != -1) {
        slotA = slot;
    } else {
        slotA = keys[idx].slot;
    }
    if (hold) {
        slotB = slotA;
    } else if (keys[next].override && slot != -1) {
        slotB = slot;
    } else {
        slotB = keys[idx + 1].slot;
    }
    wi = 1.0f - w;

    groupOff = 0;
    for (g = 0; g < set->groupCount; g++) {
        grp = (ActMorphGroup*)((u8*)set->groups + groupOff);
        r = 0;
        e = 0;
        off = 0;
        rec = grp->records;
        for (; r < grp->recordCount; r++) {
            if (!ctlMidActive(ctl) || (rec->gated && !ctlLowActive(ctl))) {
                rec = (ActMorphRecord*)((u8*)rec + grp->recordStride);
                continue;
            }
            ent = NULL;
            entries = set->entries;
            do {
                if (rec->id == entries[e].index && rec->kind == entries[e].kind) {
                    ent = &entries[e];
                    break;
                }
                e++;
            } while (e < set->entryCount);
            if (ent == NULL) {
                break;
            }
            comps = rec->comps;
            elemSize = rec->elemSize;
            dst = ent->buf[ent->select];
            srcA = rec->keyData[slotA];
            srcB = rec->keyData[slotB];
            off = 0;
            if (rec->gated || hold || mode == 0) {
                s32 stride = elemSize * comps;
                for (k = 0; rec->spans[k].count != 0; k++) {
                    s32 n = rec->spans[k].count * stride;
                    memcpy(dst + rec->spans[k].start * stride, srcA + off, n);
                    off += n;
                }
            } else {
                switch (mode) {
                case 1: {
                    s32 stride = elemSize * comps;
                    for (k = 0; rec->spans[k].count != 0; k++) {
                        s32 n = rec->spans[k].count * stride;
                        memcpy(dst + rec->spans[k].start * stride, srcB + off, n);
                        off += n;
                    }
                    break;
                }
                case 2:
                    if (rec->kind == 3) {
                        s32 stride = elemSize * comps;
                        for (k = 0; rec->spans[k].count != 0; k++) {
                            u16 start = rec->spans[k].start;
                            for (j = 0; j < rec->spans[k].count; j++) {
                                u16* d = (u16*)dst + comps * (start + j);
                                u16 a = *(u16*)(srcB + off);
                                u16 b = *(u16*)(srcA + off);
                                *d = (s32)((f32)(s32)(a & 0xF) * w + (f32)(s32)(b & 0xF) * wi) & 0xF;
                                *d |= (s32)((f32)(s32)(*(u16*)(srcB + off) & 0xF0) * w + (f32)(s32)(*(u16*)(srcA + off) & 0xF0) * wi) & 0xF0;
                                *d |= (s32)((f32)(s32)(*(u16*)(srcB + off) & 0xF00) * w + (f32)(s32)(*(u16*)(srcA + off) & 0xF00) * wi) & 0xF00;
                                *d |= (s32)((f32)(s32)(*(u16*)(srcB + off) & 0xF000) * w + (f32)(s32)(*(u16*)(srcA + off) & 0xF000) * wi) & 0xF000;
                                off += stride;
                            }
                        }
                    } else if (elemSize == 1) {
                        for (k = 0; rec->spans[k].count != 0; k++) {
                            u16 start = rec->spans[k].start;
                            for (j = 0; j < rec->spans[k].count; j++) {
                                u8* d = dst + (start + j) * (comps * elemSize);
                                s32 c;
                                for (c = comps; c > 0; c--) {
                                    *d++ = (srcB[off] * wB24 + srcA[off] * wA24 + (lbl_803CBC68[0] << 24)) / 0x1000000;
                                    off += elemSize;
                                }
                            }
                        }
                    } else if (elemSize == 2) {
                        for (k = 0; rec->spans[k].count != 0; k++) {
                            u16 start = rec->spans[k].start;
                            for (j = 0; j < rec->spans[k].count; j++) {
                                s32 di = comps * (start + j);
                                s16* pb = (s16*)(srcB + off);
                                s16* pa = (s16*)(srcA + off);
                                s32 c;
                                for (c = comps; c > 0; c--) {
                                    ((s16*)dst)[di++] = (*pb++ * wB16 + *pa++ * wA16 + (lbl_803CBC68[0] << 16)) / 0x10000;
                                    off += elemSize;
                                }
                            }
                        }
                    }
                    break;
                }
            }

            size = ent->hi * ent->lo;
            rec = (ActMorphRecord*)((u8*)rec + grp->recordStride);
            switch (ent->kind) {
            case 0: {
                ActorBindNode* nd = &nodes[ent->index];
                data = nd->value;
                size *= nd->size;
                break;
            }
            case 1: {
                u32* a;
                if (ent->hi == 6) {
                    data = extraVal;
                } else {
                    a = skel->entries[ent->index].targets->a;
                    data = *a;
                }
                size *= *(u16*)((u8*)skel->entries[ent->index].targets->a + 4);
                break;
            }
            case 2: {
                u32* d = skel->entries[ent->index].targets->d;
                data = *d;
                size *= *(u16*)((u8*)d + 4);
                break;
            }
            case 3: {
                u32* b = skel->entries[ent->index].targets->b;
                data = *b;
                size *= *(u16*)((u8*)b + 4);
                break;
            }
            case 4:
            case 5:
            case 6:
            case 7: {
                ActorBindSubTarget* c = &skel->entries[ent->index].targets->c[ent->kind - 4];
                data = c->value;
                size *= c->size;
                break;
            }
            }
            DCFlushRangeNoSync((void*)data, size);
        }
        groupOff += 0xC;
    }

    if (ctl != NULL) {
        ctl->flagMid = ctl->flagMid & (1 << (drawBufferIndex == 0));
    }
    if (ctl != NULL) {
        ctl->flagLow = ctl->flagLow & (1 << (drawBufferIndex == 0));
    }
}

void ACTActorRelated(void* file, void* actor) {
    bindTracks(file, actor);
}

extern u8 lbl_803CB7E8[8];
ActRelatedDesc lbl_803CB7F0 = { 100, 2, (ActRelatedKey*)lbl_803CB7E8 };

static inline void initActRelatedCtl(ActRelatedCtl* ctl) {
    f32 defaultA;
    f32 defaultB;

    if (ctl != NULL) {
        defaultA = 0.0f;
        defaultB = 0.5f;
        ctl->f00 = defaultA;
        ctl->f04 = defaultB;
        ctl->s08 = 1;
        ctl->s0A = 0;
        ctl->s0C = 0;
        ctl->s0E = -1;
        ctl->b10 = 1;
        ctl->w14 = 0;
    }
}

void adjustInternalPointers(void* file) {
    RelocSub* sub;
    RelocSeq* seq;
    s32 i;
    s32 j;
    RelocFile* f = file;
    s32 k;

    f->_10 = 0;
    if (f->entries != NULL) {
        f->entries = (RelocEntry*)((u32)file + (u32)f->entries);
    }
    if (f->seqs != NULL) {
        f->seqs = (RelocSeq*)((u32)file + (u32)f->seqs);
    }
    if (f->seqs != NULL) {
        for (i = 0; i < f->seqCount; i++) {
            seq = &f->seqs[i];
            seq->subs = (RelocSub*)((u32)file + (u32)seq->subs);
            sub = seq->subs;
            for (j = 0; j < seq->subCount; j++) {
                sub->ptr08 = (void*)((u32)file + (u32)sub->ptr08);
                for (k = 0; k < seq->linkCount; k++) {
                    sub->links[k] = (u32)file + sub->links[k];
                }
                sub = (RelocSub*)((u8*)sub + seq->subStride);
            }
        }
    }
    if (f->entries != NULL) {
        for (i = 0; i < f->entryCount; i++) {
            f->entries[i].value0C = (u32)file + f->entries[i].value0C;
        }
    }
}

static inline void selectTrack(ActRelatedCtl* ctl, ActRelatedEffect* act, s32 id) {
    if ((ctl->active = id > -1)) {
        EffectTrack* track = act->tracks[id];
        ctl->s0A = 0;
        ctl->track.duration = track->duration;
        ctl->track.keyCount = track->keyCount;
        ctl->track.keys = track->keys;
    } else {
        ctl->track = lbl_803CB7F0;
    }
}

void actorRelated(void* effect, int category, int animation) {
    ActRelatedEffect* act = effect;
    s8 id;
    ActRelatedCtl* ctl = &act->ctl;

    id = act->seqTables[category][animation];
    if (act->cur != -0x80 && id == act->cur) {
        return;
    }
    selectTrack(ctl, act, id);
    initActRelatedCtl(ctl);
    if (ctl != NULL) {
        ctl->flagMid = 3;
    }
    if (ctl != NULL) {
        ctl->flagLow = 3;
    }
    act->cur = id;
}

void actRelated(void* file, void* effect) {
    ActRelatedEffect* act = effect;
    ActRelatedCtl* ctl;
    u32 i;

    if (file == NULL || effect == NULL) {
        return;
    }
    if (act->header == NULL) {
        return;
    }

    act->file = file;
    act->header->tracks = (EffectTrack**)((u8*)act->header + (u32)act->header->tracks);
    act->header->categories = (s8**)((u8*)act->header + (u32)act->header->categories);
    act->tracks = act->header->tracks;
    for (i = 0; i < act->header->trackCount; i++) {
        act->tracks[i] = (EffectTrack*)((u8*)act->header + (u32)act->tracks[i]);
    }
    act->categories = act->header->categories;
    for (i = 0; i < act->header->categoryCount; i++) {
        act->categories[i] = (s8*)((u8*)act->header + (u32)act->categories[i]);
        act->seqTables[i] = act->categories[i];
    }

    ctl = &act->ctl;
    initActRelatedCtl(ctl);
    ctl->track = lbl_803CB7F0;
    act->cur = -0x80;
    act->enabled = TRUE;
}

void fn_80026130(void) {
    return;
}
