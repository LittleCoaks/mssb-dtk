#include "musyx/musyx.h"
#include "musyx/musyx_priv.h"
#include "musyx/synth.h"

enum {
    EMITTER_DIRECT_FILTER = 0x80,
    EMITTER_LISTENER_FILTER = 0x100,
    EMITTER_FILTER_MASK = EMITTER_DIRECT_FILTER | EMITTER_LISTENER_FILTER,
    EMITTER_REGISTERED = 0x10000,
    EMITTER_PENDING = 0x20000,
    EMITTER_SHUTDOWN = 0x40000,
    EMITTER_PAUSED = 0x80000,
    EMITTER_FADING_IN = 0x100000
};

#define EMITTER_FX_GROUP 0x80000000u
#define EMITTER_KEY_CTRL 0x8000

int synthCheckFXRealloc(SND_FXID fid);

static u8 s3dCallCnt;
static SND_EMITTER *s3dEmitterRoot;
static SND_LISTENER *s3dListenerRoot;
#if MUSY_VERSION < MUSY_VERSION_CHECK(2, 0, 3)
static SND_ROOM *s3dRoomRoot;
static SND_DOOR *s3dDoorRoot;
#endif
static u32 snd_used_studios;
static u8 snd_base_studio;
static u8 snd_max_studios;
static u8 s3dUseMaxVoices;
static u8 s3dSumListeners;
static u8 startGroupCount;
static u8 startListCount;
static u8 runListCount;

#if MUSY_VERSION < MUSY_VERSION_CHECK(2, 0, 3)
static void UpdateRoomDistances()
{
    SND_ROOM *r;      // r30
    SND_LISTENER *li; // r31
    f32 distance;     // r63
    u32 n;            // r29
    SND_FVECTOR d;    // r1+0x8

    for (n = 0, li = s3dListenerRoot; li != NULL; li = li->next, ++n)
        ;

    if (n != 0)
    {
        for (r = s3dRoomRoot; r != NULL; r = r->next)
        {
            if (r->studio != 0xFF)
            {
                distance = 0.f;
                for (li = s3dListenerRoot; li != NULL; li = li->next)
                {
                    d.x = r->pos.x - li->pos.x;
                    d.y = r->pos.y - li->pos.y;
                    d.z = r->pos.z - li->pos.z;
                    distance += d.x * d.x + d.y * d.y + d.z * d.z;
                }

                r->distance = distance / n;
            }
        }
    }
}

static void CheckRoomStatus()
{
    SND_LISTENER *li;   // r30
    SND_EMITTER *em;    // r28
    SND_ROOM *r;        // r27
    SND_ROOM *max_room; // r29
    SND_ROOM *room;     // r31
    SND_FVECTOR d;      // r1+0x8
    f32 distance;       // r63
    f32 maxDis;         // r62
    u32 li_num;         // r25
    u32 i;              // r26
    u32 mask;           // r23
    u8 has_listener;    // r24

    UpdateRoomDistances();

    for (li_num = 0, li = s3dListenerRoot; li != NULL; li = li->next, ++li_num)
        ;

    if (li_num != 0)
    {
        for (room = s3dRoomRoot; room != NULL; room = room->next)
        {
            if (room->studio == 0xff)
            {
                distance = 0.f;
                for (li = s3dListenerRoot; li != NULL; li = li->next)
                {
                    d.x = room->pos.x - li->pos.x;
                    d.y = room->pos.y - li->pos.y;
                    d.z = room->pos.z - li->pos.z;
                    distance += d.x * d.x + d.y * d.y + d.z * d.z;
                }

                distance = distance / li_num;

                has_listener = FALSE;
                for (li = s3dListenerRoot; li != NULL; li = li->next)
                {
                    if (li->room == room)
                    {
                        has_listener = TRUE;
                        break;
                    }
                }

                mask = ~(-1 << snd_max_studios);

                if (mask != (snd_used_studios & mask))
                {
                    for (i = 0; i < snd_max_studios; ++i)
                    {
                        if (!(snd_used_studios & (1 << i)))
                        {
                            break;
                        }
                    }

                    snd_used_studios |= (1 << i);
                    room->studio = i + snd_base_studio;
                }
                else
                {
                    maxDis = -1.f;

                    for (r = s3dRoomRoot; r != NULL; r = r->next)
                    {
                        if (r->studio != 0xFF && maxDis < r->distance)
                        {
                            maxDis = r->distance;
                            max_room = r;
                        }
                    }

                    if (has_listener || maxDis > distance)
                    {

                        for (em = s3dEmitterRoot; em != NULL; em = em->next)
                        {
                            if (em->room == max_room)
                            {
                                synthSendKeyOff(em->vid);
                                em->flags |= 0x80000;
                                em->vid = -1;
                            }
                        }

                        if (max_room->deActivateReverb != NULL)
                        {
                            max_room->deActivateReverb(max_room->studio);
                        }

                        synthDeactivateStudio(max_room->studio);
                        room->studio = max_room->studio;
                        max_room->studio = 0xff;
                        max_room->flags = 0;
                    }
                    else
                    {
                        continue;
                    }
                }
                room->distance = distance;
                room->curMVol = has_listener ? 0x7f0000 : 0;

                if (room->curMVol * 1.2014794e-07f >= 0.5)
                {
                    synthActivateStudio(room->studio, TRUE, SND_STUDIO_TYPE_STD);
                }
                else
                {
                    synthActivateStudio(room->studio, FALSE, SND_STUDIO_TYPE_STD);
                }

                if (room->activateReverb != NULL)
                {
                    room->activateReverb(room->studio, room->user);
                }
            }
            else
            {
                if (room->flags & 0x80000000)
                {
                    room->curMVol += 0x40000;
                    if (room->curMVol >= 0x7F0000)
                    {
                        room->curMVol = 0x7F0000;
                        room->flags &= ~0x80000000;
                    }

                    if (room->curMVol * 1.2014794e-07f >= 0.5)
                    {
                        synthActivateStudio(room->studio, TRUE, SND_STUDIO_TYPE_STD);
                    }
                    else
                    {
                        synthActivateStudio(room->studio, FALSE, SND_STUDIO_TYPE_STD);
                    }
                }

                if ((room->flags & 0x40000000) != 0)
                {
                    room->curMVol = room->curMVol - 0x40000;
                    if ((int)room->curMVol >= 0)
                    {
                        room->curMVol = 0;
                        room->flags &= ~0x40000000;
                    }
                    if (room->curMVol * 1.2014794e-07f >= 0.5)
                    {
                        synthActivateStudio(room->studio, TRUE, SND_STUDIO_TYPE_STD);
                    }
                    else
                    {
                        synthActivateStudio(room->studio, FALSE, SND_STUDIO_TYPE_STD);
                    }
                }
            }
        }
    }
}

bool32 sndAddRoom(SND_ROOM *room, SND_FVECTOR *pos, void (*activateReverb)(u8 studio, void *user),
                void (*deActivateReverb)(u8 studio))
{
    if (sndActive)
    {
        hwDisableIrq();

        if ((room->next = s3dRoomRoot) != NULL)
        {
            room->next->prev = room;
        }

        room->prev = NULL;
        s3dRoomRoot = room;
        room->flags = 0;
        room->studio = 0xff;
        room->activateReverb = activateReverb;
        room->deActivateReverb = deActivateReverb;
        room->pos = *pos;

        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

bool32 sndRemoveRoom(SND_ROOM *room)
{
    if (sndActive)
    {
        hwDisableIrq();
        if (room->prev != NULL)
        {
            room->prev->next = room->next;
        }
        else
        {
            s3dRoomRoot = room->next;
        }

        if (room->next != NULL)
        {
            room->next->prev = room->prev;
        }

        if (room->studio != 0xFF)
        {
            snd_used_studios &= ~(1 << room->studio - snd_base_studio);

            if (room->deActivateReverb)
            {
                room->deActivateReverb(room->studio);
            }

            synthDeactivateStudio(room->studio);
        }

        room->flags = 0;
        hwEnableIrq();

        return TRUE;
    }

    return FALSE;
}

bool32 sndUpdateRoom(SND_ROOM *room, SND_FVECTOR *pos)
{

    if (sndActive)
    {
        hwDisableIrq();
        room->pos = *pos;
        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

static void AddListener2Room(SND_ROOM *room)
{
    if (room->flags & 0x80000000)
    {
        return;
    }

    if (room->curMVol != 0)
    {
        return;
    }

    room->flags |= 0x80000000;
}

static void RemoveListenerFromRoom(SND_ROOM *room)
{
    u32 n;            // r30
    SND_LISTENER *li; // r31

    for (n = 0, li = s3dListenerRoot; li != NULL; li = li->next)
    {
        if (li->room == room)
        {
            ++n;
        }
    }

    if (n == 1)
    {
        room->flags &= ~0x80000000;
        room->flags |= 0x40000000;
    }
}

static void CalcDoorParameters(SND_DOOR *door)
{
    f32 f; // r1+0xC
    f32 v; // r63
    v = door->open;
    f = (1.f - door->open) * door->dampen;
    door->input.volA = door->fxVol * v;
    door->input.volB = 0;
    door->input.vol = v * 127.f;
}

static void CheckDoorStatus()
{
    SND_DOOR *door; // r31

    for (door = s3dDoorRoot; door != NULL; door = door->next)
    {
        if (!(door->flags & 0x80000000))
        {
            if (door->a->studio != 0xFF)
            {
                if (door->b->studio != 0xFF)
                {
                    CalcDoorParameters(door);
                    if (door->flags & 1)
                    {
                        door->input.srcStudio = door->b->studio;
                        synthAddStudioInput(door->a->studio, &door->input);
                    }
                    else
                    {
                        door->input.srcStudio = door->a->studio;
                        synthAddStudioInput(door->b->studio, &door->input);
                    }

                    door->flags |= 0x80000000;
                }
            }
        }
        else if (door->a->studio == 0xFF || door->b->studio == 0xFF)
        {
            if ((door->a->studio != 0xFF && door->a->studio == door->destStudio) ||
                (door->b->studio != 0xFF && door->b->studio == door->destStudio))
            {
                synthRemoveStudioInput(door->destStudio, &door->input);
            }

            door->flags &= ~0x80000000;
        }
        else
        {
            CalcDoorParameters(door);
        }
    }
}

bool32 sndAddDoor(SND_DOOR *door, SND_ROOM *a, SND_ROOM *b, SND_FVECTOR *pos, f32 dampen, f32 open,
                unsigned char fxVol, s16 filterCoef[4], u32 flags)
{

    hwDisableIrq();

    if ((door->next = s3dDoorRoot) != NULL)
    {
        door->next->prev = door;
    }

    door->prev = NULL;
    s3dDoorRoot = door;
    door->pos = *pos;
    door->open = open;
    door->dampen = dampen;
    door->fxVol = fxVol;
    door->a = a;
    door->b = b;
    door->flags = flags;
    hwEnableIrq();
    return 1;
}

bool32 sndRemoveDoor(SND_DOOR *door)
{
    hwDisableIrq();
    if (door->prev != NULL)
    {
        door->prev->next = door->next;
    }
    else
    {
        s3dDoorRoot = door->next;
    }
    if (door->next != NULL)
    {
        door->next->prev = door->prev;
    }
    hwEnableIrq();
    return 1;
}

#endif

static void (*s3dFilterCallback)(SND_EMITTER *, SND_FVECTOR *, SND_FVECTOR *, SND_FVECTOR *,
                                  SND_FVECTOR *, SND_FVECTOR *, f32 *, f32 *);

static void CalcEmitter(SND_EMITTER *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan,
                        f32 *zPan, f32 *filter)
{
    SND_LISTENER *li;
    SND_FVECTOR d;
    SND_FVECTOR v;
    SND_FVECTOR p;
    f32 relspeed;
    f32 distance;
    f32 new_distance;
    f32 ft;
    f32 vd;
    SND_FVECTOR pan;
    f32 listenerFilter, directFilter;
    f32 cutoff, attenuation, contribution;
    u32 n;

    ft = 1.f / 60.f;
    *vol = 0.f;
    *doppler = 1.f;
    listenerFilter = directFilter = 1.f;

    pan.x = pan.y = pan.z = 0.f;

    for (n = 0, li = s3dListenerRoot; li != NULL; li = li->next, ++n)
    {
        d.x = em->pos.x - (li->pos.x + li->heading.x * li->volPosOff);
        d.y = em->pos.y - (li->pos.y + li->heading.y * li->volPosOff);
        d.z = em->pos.z - (li->pos.z + li->heading.z * li->volPosOff);

        distance = dolsqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

        if (em->maxDis >= distance)
        {
            vd = distance / em->maxDis;

            if (em->volPush >= 0.f)
            {
                contribution =
                    li->vol * (em->minVol + (em->maxVol - em->minVol) *
                                                (1.f - ((1.f - em->volPush) * vd + em->volPush * vd * vd)));
            }
            else
            {
                contribution =
                    li->vol * (em->minVol + (em->maxVol - em->minVol) *
                                                (1.f - ((em->volPush + 1.f) * vd -
                                                        em->volPush * (1.f - (1.f - vd) * (1.f - vd)))));
            }

            if ((em->flags & EMITTER_FILTER_MASK) && s3dFilterCallback != NULL)
            {
                s3dFilterCallback(em, &li->pos, &li->heading, &li->up, &em->pos, &em->dir,
                                  &attenuation, &cutoff);
                contribution *= 1.f - attenuation;
            }
            else
            {
                cutoff = 0.f;
            }
            if (s3dSumListeners)
            {
                *vol += contribution;
            }
            else if (*vol < contribution)
            {
                *vol = contribution;
            }

            if (!(em->flags & EMITTER_PAUSED))
            {
                if ((em->flags & SND_EMITTER_DOPPLERFX) || (li->flags & SND_LISTENER_DOPPLERFX))
                {
                    v.x = li->dir.x - em->dir.x;
                    v.y = li->dir.y - em->dir.y;
                    v.z = li->dir.z - em->dir.z;
                    relspeed = dolsqrtf(v.x * v.x + v.y * v.y + v.z * v.z);

                    if (relspeed > 0.f)
                    {
                        d.x = (em->pos.x + em->dir.x * ft) - (li->pos.x + li->dir.x * ft);
                        d.y = (em->pos.y + em->dir.y * ft) - (li->pos.y + li->dir.y * ft);
                        d.z = (em->pos.z + em->dir.z * ft) - (li->pos.z + li->dir.z * ft);

                        new_distance = dolsqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

                        if (new_distance < distance)
                        {
                            if (li->soundSpeed - relspeed >= 0.00001f)
                            {
                                *doppler = li->soundSpeed / (li->soundSpeed - relspeed);
                            }
                            else
                            {
                                *doppler = li->soundSpeed * 100000.f;
                            }
                        }
                        else
                        {
                            *doppler = li->soundSpeed / (li->soundSpeed + relspeed);
                        }
                    }
                }

                if (distance != 0.f)
                {
                    salApplyMatrix(&li->mat, &em->pos, &p);

                    if (p.z <= 0.f)
                    {
                        pan.z += -li->surroundDisFront < p.z ? -p.z / li->surroundDisFront : 1.f;
                    }
                    else
                    {
                        pan.z += li->surroundDisBack > p.z ? -p.z / li->surroundDisBack : -1.f;
                    }

                    if (p.x != 0.f || p.y != 0.f || p.z != 0.f)
                    {
                        salNormalizeVector(&p);
                    }

                    pan.x += p.x;
                    pan.y -= p.y;
                    if ((em->flags & EMITTER_DIRECT_FILTER) && directFilter > 0.f)
                    {
                        directFilter = 0.f;
                    }
                    if (listenerFilter > cutoff)
                    {
                        listenerFilter = cutoff;
                    }
                }
                else
                {
                    *filter = 0.f;
                }
            }
        }
    }

    if (n != 0)
    {
        *xPan = pan.x / n;
        *yPan = pan.y / n;
        *zPan = pan.z / n;
    }
    if (em->flags & EMITTER_DIRECT_FILTER)
    {
        if (em->flags & EMITTER_LISTENER_FILTER)
        {
            *filter = directFilter < listenerFilter ? listenerFilter : directFilter;
        }
        else
        {
            *filter = directFilter;
        }
    }
    else if (em->flags & EMITTER_LISTENER_FILTER)
    {
        *filter = listenerFilter;
    }
    else
    {
        *filter = 0.f;
    }
}

static u8 clip127(u8 v)
{
    if (v <= 0x7f)
    {
        return v;
    }
    return 0x7f;
}

static u16 clip3FFF(f32 v)
{
    if (v > 16383.f)
    {
        return 0x3fff;
    }
    return v;
}

static inline u8 emitterKey(SND_PARAMETER_INFO *info)
{
    u8 i;
    SND_PARAMETER *parameter;

    if (info == NULL)
    {
        return SND_EMITTER_DEFAULTKEY;
    }
    for (parameter = info->paraArray, i = 0; i < info->numPara; ++parameter, ++i)
    {
        if (parameter->ctrl == EMITTER_KEY_CTRL)
        {
            return parameter->paraData.value7;
        }
    }
    return SND_EMITTER_DEFAULTKEY;
}

static void SetFXParameters(SND_EMITTER *const em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler, f32 filter)
{
    SND_VOICEID vid;
    u8 i;
    SND_PARAMETER *pPtr;

    vid = em->vid;
    if ((em->flags & EMITTER_FADING_IN) != 0)
    {
        synthFXSetCtrl(vid, SND_MIDICTRL_VOLUME, clip127((em->fade * vol) * 127.f));
    }
    else
    {
        synthFXSetCtrl(vid, SND_MIDICTRL_VOLUME, clip127(vol * 127.f));
    }

    synthFXSetCtrl(vid, SND_MIDICTRL_PANNING, clip127((1.f + xPan) * 64.f));
    synthFXSetCtrl(vid, SND_MIDICTRL_SPANNING, clip127((1.f - zPan) * 64.f));
    synthFXSetCtrl14(vid, SND_MIDICTRL_DOPPLER, clip3FFF(doppler * 8192.f));
    if (em->flags & EMITTER_FILTER_MASK)
    {
        if (filter != 0.f)
        {
            synthFXSetCtrl14(vid, 31, clip3FFF(filter * 16383.f));
            synthFXSetCtrl(vid, 79, 127);
        }
        else
        {
            synthFXSetCtrl(vid, 79, 0);
        }
    }
    if (em->paraInfo != NULL)
    {
        for (pPtr = em->paraInfo->paraArray, i = 0; i < em->paraInfo->numPara; ++pPtr, ++i)
        {
            if ((pPtr->ctrl & 0xff00) == 0)
            {
                if (pPtr->ctrl < 0x40 || pPtr->ctrl == SND_MIDICTRL_PITCHBEND ||
                    pPtr->ctrl == SND_MIDICTRL_DOPPLER)
                {
                    synthFXSetCtrl14(vid, (u8)pPtr->ctrl, pPtr->paraData.value14);
                }
                else
                {
                    synthFXSetCtrl(vid, (u8)pPtr->ctrl, pPtr->paraData.value7);
                }
            }
        }
    }
}

static void EmitterShutdown(SND_EMITTER *em)
{
    if (em->next != NULL)
    {
        em->next->prev = em->prev;
    }

    if (em->prev != NULL)
    {
        em->prev->next = em->next;
    }
    else
    {
        s3dEmitterRoot = em->next;
    }

    em->flags &= 0xFFFF;
    if (em->vid != SND_ID_ERROR)
    {
        synthSendKeyOff(em->vid);
    }
}

bool32 sndUpdateEmitter(SND_EMITTER *em, SND_FVECTOR *pos, SND_FVECTOR *dir, u8 maxVol,
                      SND_ROOM *room)
{
    if (sndActive)
    {
        hwDisableIrq();

        em->pos = *pos;
        em->dir = *dir;
        em->maxVol = maxVol / 127.f;
        if (em->minVol > em->maxVol)
        {
            em->minVol = em->maxVol;
        }

        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

bool32 sndCheckEmitter(SND_EMITTER *em)
{
    if (sndActive)
    {
        return (em->flags & EMITTER_REGISTERED) != 0;
    }
    return FALSE;
}

static SND_EMITTER tmp_em;

static SND_VOICEID AddEmitter(SND_EMITTER *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                              f32 maxDis, f32 comp, u32 flags, u16 fxid, u32 groupid, u8 maxVol,
                              u8 minVol, SND_ROOM *room, SND_PARAMETER_INFO *para, u8 studio)
{
    SND_EMITTER *em;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 cvol;
    f32 pitch;
    f32 filter;

    hwDisableIrq();
    em = em_buffer == NULL ? &tmp_em : em_buffer;

    em->flags = flags;
    em->pos = *pos;
    em->dir = *dir;
    em->maxDis = maxDis;
    em->fxid = fxid;
    em->maxVol = maxVol * (1.f / 127.f);
    em->minVol = minVol * (1.f / 127.f);
    em->volPush = comp;
    em->group = groupid;
    em->studio = studio;

    if (em_buffer == NULL)
    {
        CalcEmitter(em, &cvol, &pitch, &xPan, &yPan, &zPan, &filter);
        if (cvol == 0.f)
        {
            hwEnableIrq();
            return SND_ID_ERROR;
        }
        else
        {
            em->vid = synthFXStart(em->fxid, emitterKey(em->paraInfo), 127, 64, em->studio,
                                   (em->flags & SND_EMITTER_ITD) != 0);
            if (em->vid == SND_ID_ERROR)
            {
                hwEnableIrq();
                return SND_ID_ERROR;
            }
            SetFXParameters(em, cvol, xPan, yPan, zPan, pitch, filter);
            hwEnableIrq();
            return em->vid;
        }
    }
    else
    {
        if ((em->next = s3dEmitterRoot) != NULL)
        {
            s3dEmitterRoot->prev = em;
        }

        em->prev = NULL;
        s3dEmitterRoot = em;
        em->paraInfo = para;
        em->vid = SND_ID_ERROR;
        em->VolLevelCnt = 0;
        em->flags |= EMITTER_REGISTERED | EMITTER_PENDING;
        em->maxVoices = synthFXGetMaxVoices(em->fxid);
    }

    hwEnableIrq();
    return SND_ID_ERROR;
}

unsigned long sndAddEmitter(SND_EMITTER *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir, f32 maxDis,
                            f32 comp, unsigned long flags, unsigned short fxid,
                            unsigned char maxVol, unsigned char minVol, SND_ROOM *room)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | EMITTER_FX_GROUP, maxVol,
                          minVol, room, NULL, 0);
    }

    return SND_ID_ERROR;
}

unsigned long sndAddEmitterEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                              struct SND_FVECTOR *dir, f32 maxDis, f32 comp, unsigned long flags,
                              unsigned short fxid, unsigned short groupid, unsigned char maxVol,
                              unsigned char minVol, struct SND_ROOM *room)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, room,
                          NULL, 0);
    }

    return SND_ID_ERROR;
}

unsigned long sndAddEmitterPara(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                struct SND_FVECTOR *dir, f32 maxDis, f32 comp, unsigned long flags,
                                unsigned short fxid, unsigned char maxVol, unsigned char minVol,
                                struct SND_ROOM *room, struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | EMITTER_FX_GROUP, maxVol,
                          minVol, room, para, 0);
    }
    return SND_ID_ERROR;
}

unsigned long sndAddEmitterParaEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                  struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                  unsigned long flags, unsigned short fxid, unsigned short groupid,
                                  unsigned char maxVol, unsigned char minVol, struct SND_ROOM *room,
                                  struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, room,
                          para, 0);
    }

    return SND_ID_ERROR;
}

unsigned long sndAddEmitter2Studio(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                   struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                   unsigned long flags, unsigned short fxid, unsigned char maxVol,
                                   unsigned char minVol, unsigned char studio)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | EMITTER_FX_GROUP, maxVol,
                          minVol, NULL, NULL, studio);
    }
    return SND_ID_ERROR;
}

unsigned long sndAddEmitter2StudioEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                     struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                     unsigned long flags, unsigned short fxid,
                                     unsigned short groupid, unsigned char maxVol,
                                     unsigned char minVol, unsigned char studio)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, NULL,
                          NULL, studio);
    }
    return SND_ID_ERROR;
}

unsigned long sndAddEmitter2StudioPara(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                       struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                       unsigned long flags, unsigned short fxid,
                                       unsigned char maxVol, unsigned char minVol,
                                       unsigned char studio, struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | EMITTER_FX_GROUP, maxVol,
                          minVol, NULL, para, studio);
    }
    return SND_ID_ERROR;
}

unsigned long sndAddEmitter2StudioParaEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                         struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                         unsigned long flags, unsigned short fxid,
                                         unsigned short groupid, unsigned char maxVol,
                                         unsigned char minVol, unsigned char studio,
                                         struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, NULL,
                          para, studio);
    }
    return SND_ID_ERROR;
}

unsigned long sndRemoveEmitter(SND_EMITTER *em)
{
    if (sndActive)
    {
        hwDisableIrq();
        if (em->flags & EMITTER_REGISTERED)
        {
            EmitterShutdown(em);
        }

        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

SND_VOICEID sndEmitterVoiceID(SND_EMITTER *em)
{
    unsigned long ret;

    ret = 0xffffffff;
    if (sndActive != FALSE)
    {
        hwDisableIrq();
        if ((em->flags & EMITTER_REGISTERED) != 0)
        {
            ret = em->vid;
        }
        hwEnableIrq();
    }
    return ret;
}

void s3dKillAllEmitter()
{
    struct SND_EMITTER *em;
    struct SND_EMITTER *nem;

    em = s3dEmitterRoot;
    while (em != NULL)
    {
        nem = em->next;
        sndRemoveEmitter(em);
        em = nem;
    }
}

void s3dKillEmitterByFXID(FX_TAB *fxTab, unsigned long num)
{
    struct SND_EMITTER *em;
    struct SND_EMITTER *nem;
    unsigned long j;

    for (em = s3dEmitterRoot; em != NULL; em = nem)
    {
        nem = em->next;
        for (j = 0; j < num; ++j)
        {
            if (em->fxid == fxTab[j].id)
            {
                sndRemoveEmitter(em);
                break;
            }
        }
    }
}

static void MakeListenerMatrix(SND_LISTENER *li)
{
    struct SND_FMATRIX mat;
    salCrossProduct(&li->right, &li->heading, &li->up);
    mat.m[0][0] = li->right.x;
    mat.m[1][0] = li->right.y;
    mat.m[2][0] = li->right.z;
    mat.m[0][1] = li->up.x;
    mat.m[1][1] = li->up.y;
    mat.m[2][1] = li->up.z;
    mat.m[0][2] = -li->heading.x;
    mat.m[1][2] = -li->heading.y;
    mat.m[2][2] = -li->heading.z;
    mat.t[0] = li->pos.x;
    mat.t[1] = li->pos.y;
    mat.t[2] = li->pos.z;
    salInvertMatrix(&li->mat, &mat);
}

unsigned long sndUpdateListener(SND_LISTENER *li, SND_FVECTOR *pos, SND_FVECTOR *dir,
                                SND_FVECTOR *heading, SND_FVECTOR *up, u8 vol, SND_ROOM *room)
{
    if (sndActive)
    {
        hwDisableIrq();
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up = *up;

        MakeListenerMatrix(li);
        li->vol = vol / 127.f;

#if MUSY_VERSION < MUSY_VERSION_CHECK(2, 0, 3)
        if (room != li->room)
        {
            if (li->room != NULL)
            {
                RemoveListenerFromRoom(li->room);
            }

            li->room = room;
            if (room != NULL)
            {
                AddListener2Room(li->room);
            }
        }
#endif
        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

unsigned long sndAddListenerEx(SND_LISTENER *li, SND_FVECTOR *pos, SND_FVECTOR *dir,
                               SND_FVECTOR *heading, SND_FVECTOR *up, f32 front_sur, f32 back_sur,
                               f32 soundSpeed, f32 volPosOffset, unsigned long flags,
                               unsigned char vol, SND_ROOM *option)
{
    if (sndActive)
    {
        hwDisableIrq();
        if ((li->next = s3dListenerRoot) != NULL)
        {
            s3dListenerRoot->prev = li;
        }

        li->prev = NULL;
        s3dListenerRoot = li;
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up = *up;
        li->surroundDisFront = front_sur;
        li->surroundDisBack = back_sur;
        li->soundSpeed = soundSpeed;
        li->volPosOff = volPosOffset;
        MakeListenerMatrix(li);
        li->flags = flags;
        li->vol = vol / 127.f;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 3)
        if (option != NULL)
        {
            // This version reads a single float through the legacy room argument.
            li->scale = *(const f32 *)option;
        }
        else
        {
            li->scale = 1.f;
        }
#else
        li->room = option;
        if (option != NULL)
        {
            AddListener2Room(option);
        }
#endif
        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

unsigned long sndAddListener(SND_LISTENER *li, SND_FVECTOR *pos, SND_FVECTOR *dir,
                             SND_FVECTOR *heading, SND_FVECTOR *up, f32 front_sur, f32 back_sur,
                             f32 soundSpeed, unsigned long flags, unsigned char vol,
                             SND_ROOM *option)
{
    return sndAddListenerEx(li, pos, dir, heading, up, front_sur, back_sur, soundSpeed, 0.f, flags,
                            vol, option);
}

unsigned long sndRemoveListener(SND_LISTENER *li)
{
    if (sndActive)
    {
        hwDisableIrq();

        if (li->next != NULL)
        {
            li->next->prev = li->prev;
        }

        if (li->prev != NULL)
        {
            li->prev->next = li->next;
        }
        else
        {
            s3dListenerRoot = li->next;
        }
        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

typedef struct START_LIST
{
    struct START_LIST *next; // offset 0x0, size 0x4
    f32 vol;                 // offset 0x4, size 0x4
    f32 xPan;                // offset 0x8, size 0x4
    f32 yPan;                // offset 0xC, size 0x4
    f32 zPan;                // offset 0x10, size 0x4
    f32 pitch;               // offset 0x14, size 0x4
    f32 filter;              // offset 0x18, size 0x4
    SND_EMITTER *em;         // offset 0x1C, size 0x4
} START_LIST;

typedef struct RUN_LIST
{
    struct RUN_LIST *next; // offset 0x0, size 0x4
    f32 vol;               // offset 0x4, size 0x4
    SND_EMITTER *em;       // offset 0x8, size 0x4
} RUN_LIST;

typedef struct START_GROUP
{
    unsigned long id;          // offset 0x0, size 0x4
    struct START_LIST *list;   // offset 0x4, size 0x4
    struct RUN_LIST *running;  // offset 0x8, size 0x4
    unsigned short numRunning; // offset 0xC, size 0x2
} START_GROUP;

static START_GROUP startGroup[64];  // size: 0x400
static START_LIST startList[64];    // size: 0x800
static RUN_LIST runList[128];

void ClearStartList()
{
    startGroupCount = 0;
    startListCount = 0;
    runListCount = 0;
}

void AddRunningEmitter(SND_EMITTER *em, f32 vol)
{
    long i;
    RUN_LIST *rl;
    RUN_LIST *lrl;

    for (i = 0; i < startGroupCount; ++i)
    {
        if (em->group == startGroup[i].id)
        {
            break;
        }
    }

    if (i == startGroupCount)
    {
        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroup[i].numRunning = 0;
        startGroup[i].id = em->group;
        ++startGroupCount;
    }

    ++startGroup[i].numRunning;

    lrl = NULL;
    for (rl = startGroup[i].running; rl != NULL; rl = rl->next)
    {
        if (rl->vol > vol)
        {
            break;
        }
        lrl = rl;
    }

    if (lrl == NULL)
    {
        startGroup[i].running = &runList[runListCount];
    }
    else
    {
        lrl->next = &runList[runListCount];
    }

    runList[runListCount].next = rl;
    runList[runListCount].em = em;
    runList[runListCount++].vol = vol;
}

bool32 AddStartingEmitter(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan,
                          f32 pitch, f32 filter)
{
    long i;
    START_LIST *sl;

    for (i = 0; i < startGroupCount; ++i)
    {
        if (em->group == startGroup[i].id)
        {
            break;
        }
    }

    if (i == startGroupCount)
    {
        if (startGroupCount == 64)
        {
            return FALSE;
        }

        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroup[i].numRunning = 0;
        startGroup[i].id = em->group;
        ++startGroupCount;
    }

    if (startListCount == 64)
    {
        return FALSE;
    }

    sl = startGroup[i].list;

    if (sl != NULL)
    {
        for (; sl->next != NULL; sl = sl->next)
        {
            if (sl->vol < vol)
            {
                break;
            }
        }
        startList[startListCount].next = sl->next;
        sl->next = &startList[startListCount];
    }
    else
    {
        startList[startListCount].next = startGroup[i].list;
        startGroup[i].list = &startList[startListCount];
    }

    startList[startListCount].em = em;
    startList[startListCount].pitch = pitch;
    startList[startListCount].filter = filter;
    startList[startListCount].xPan = xPan;
    startList[startListCount].yPan = yPan;
    startList[startListCount].zPan = zPan;
    startList[startListCount++].vol = vol;

    return TRUE;
}

static inline void ApplyStartParameters(SND_EMITTER *em, START_LIST *sl)
{
    if (!(em->flags & SND_EMITTER_HARDSTART))
    {
        em->flags |= EMITTER_FADING_IN;
        em->fade = 0.f;
    }
    else
    {
        em->fade = 1.f;
    }
    SetFXParameters(em, sl->vol, sl->xPan, sl->yPan, sl->zPan, sl->pitch, sl->filter);
}

static inline void EmitterStartFailed(SND_EMITTER *em)
{
    if (!(em->flags & SND_EMITTER_RESTARTABLE))
    {
        em->flags |= EMITTER_SHUTDOWN;
        em->flags &= ~EMITTER_PENDING;
    }
}

void StartContinousEmitters(void)
{
    RUN_LIST *rl;
    f32 dv;

    if (s3dSumListeners)
    {
        long i;
        START_LIST *sl;
        SND_EMITTER *em;

        for (i = 0; i < startGroupCount; ++i)
        {
            for (sl = startGroup[i].list; sl != NULL; sl = sl->next)
            {
                if (startGroup[i].running != NULL &&
                    (!s3dUseMaxVoices ||
                     !(startGroup[i].id & EMITTER_FX_GROUP) ||
                     startGroup[i].numRunning >= startGroup[i].list->em->maxVoices))
                {
                    dv = sl->vol - startGroup[i].running->vol;
                    if (dv <= 0.08f)
                    {
                        continue;
                    }
                    else if (dv <= 0.15f)
                    {
                        if (++sl->em->VolLevelCnt < 20)
                        {
                            continue;
                        }
                    }
                    else
                    {
                        sl->em->VolLevelCnt = 0;
                    }
                }
                em = sl->em;
                if ((em->vid =
                         synthFXStart(em->fxid, emitterKey(em->paraInfo), 127, 64, em->studio,
                                      (em->flags & SND_EMITTER_ITD) != 0)) == SND_ID_ERROR)
                {
                    EmitterStartFailed(em);
                }
                else
                {
                    ApplyStartParameters(em, sl);
                    em->flags &= ~EMITTER_PENDING;
                    ++startGroup[i].numRunning;
                    if (startGroup[i].running != NULL)
                    {
                        startGroup[i].running = startGroup[i].running->next;
                    }
                }
            }
        }
    }
    else
    {
        long i;
        START_LIST *sl;
        SND_EMITTER *em;

        for (i = 0; i < startGroupCount; ++i)
        {
            for (sl = startGroup[i].list; sl != NULL; sl = sl->next)
            {
                if (startGroup[i].running != NULL &&
                    (!s3dUseMaxVoices ||
                     synthCheckFXRealloc(startGroup[i].list->em->fxid)))
                {
                    dv = sl->vol - startGroup[i].running->vol;
                    if (dv <= 0.08f)
                    {
                        continue;
                    }
                    else if (dv <= 0.15f)
                    {
                        if (++sl->em->VolLevelCnt < 20)
                        {
                            continue;
                        }
                    }
                    else
                    {
                        sl->em->VolLevelCnt = 0;
                    }

                    voiceKillSound(startGroup[i].running->em->vid);
                    startGroup[i].running = startGroup[i].running->next;
                    --startGroup[i].numRunning;
                }
                em = sl->em;
                if ((em->vid =
                         synthFXStart(em->fxid, emitterKey(em->paraInfo), 127, 64, em->studio,
                                      (em->flags & SND_EMITTER_ITD) != 0)) == SND_ID_ERROR)
                {
                    EmitterStartFailed(em);
                }
                else
                {
                    ApplyStartParameters(em, sl);
                    em->flags &= ~EMITTER_PENDING;
                    for (rl = startGroup[i].running; rl != NULL; rl = rl->next)
                    {
                        if (rl->vol >= sl->vol)
                        {
                            runList[runListCount].em = em;
                            runList[runListCount].vol = sl->vol;
                            runList[runListCount].next = rl;
                            startGroup[i].running = &runList[runListCount];
                            ++startGroup[i].numRunning;
                            ++runListCount;
                            break;
                        }
                    }
                }
            }
        }
    }
}

void s3dHandle()
{
    SND_EMITTER *em;
    SND_EMITTER *nem;
    f32 vol;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 pitch;
    f32 filter;

    if (s3dCallCnt != 0)
    {
        --s3dCallCnt;
        return;
    }
    s3dCallCnt = 3;
    ClearStartList();
    em = s3dEmitterRoot;
    for (; em != NULL; em = nem)
    {
        nem = em->next;
        if ((em->flags & EMITTER_SHUTDOWN) != 0)
        {
            EmitterShutdown(em);
            continue;
        }
        if ((em->flags & (EMITTER_PENDING | SND_EMITTER_CONTINUOUS)) != 0)
        {
            CalcEmitter(em, &vol, &pitch, &xPan, &yPan, &zPan, &filter);
        }

        if (!(em->flags & EMITTER_PAUSED))
        {
            if (em->flags & EMITTER_PENDING)
            {
                if (vol == 0.f && (em->flags & SND_EMITTER_PAUSABLE))
                {
                    em->flags |= EMITTER_PAUSED;
                    em->flags &= ~EMITTER_PENDING;
                }
                else if (vol == 0.f && (em->flags & SND_EMITTER_NOSILENTSTART))
                {
                    EmitterShutdown(em);
                    continue;
                }
                else if (em->flags & SND_EMITTER_CONTINUOUS)
                {
                    if (AddStartingEmitter(em, vol, xPan, yPan, zPan, pitch, filter))
                    {
                        continue;
                    }
                }
                else
                {
                    if ((em->vid =
                             synthFXStart(em->fxid, emitterKey(em->paraInfo), 127, 64, em->studio,
                                          (em->flags & SND_EMITTER_ITD) != 0)) == SND_ID_ERROR)
                    {
                        if (!(em->flags & SND_EMITTER_RESTARTABLE))
                        {
                            em->flags |= EMITTER_SHUTDOWN;
                            em->flags &= ~EMITTER_PENDING;
                        }
                        else
                        {
                            continue;
                        }
                    }
                }
            }
            else if ((em->vid = sndFXCheck(em->vid)) == SND_ID_ERROR)
            {
                if (em->flags & SND_EMITTER_RESTARTABLE)
                {
                    em->flags |= EMITTER_PENDING;
                }
                else
                {
                    em->flags |= EMITTER_SHUTDOWN;
                }
            }

            if (em->vid != SND_ID_ERROR)
            {
                if ((em->flags & SND_EMITTER_CONTINUOUS) != 0)
                {
                    AddRunningEmitter(em, vol);
                }
                if ((vol == 0.f) && ((em->flags & SND_EMITTER_PAUSABLE) != 0))
                {
                    synthSendKeyOff(em->vid);
                    em->vid = SND_ID_ERROR;
                    if (em->flags & SND_EMITTER_RESTARTABLE)
                    {
                        em->flags |= EMITTER_PAUSED;
                    }
                    else
                    {
                        em->flags |= EMITTER_SHUTDOWN;
                    }
                }
                else
                {
                    SetFXParameters(em, vol, xPan, yPan, zPan, pitch, filter);
                }
            }
            if ((em->flags & EMITTER_FADING_IN) != 0)
            {
                em->fade += .3f;
                if (em->fade >= 1.f)
                {
                    em->flags &= ~EMITTER_FADING_IN;
                }
            }
        }
        else if (vol != 0.f)
        {
            em->flags &= ~EMITTER_PAUSED;
            em->flags |= EMITTER_PENDING;
        }
    }
    StartContinousEmitters();
#if MUSY_VERSION < MUSY_VERSION_CHECK(2, 0, 3)
    CheckRoomStatus();
    CheckDoorStatus();
#endif
}

void sndSetup3DStudios(unsigned char first, unsigned char num)
{
    snd_base_studio = first;
    snd_max_studios = num;
}

void sndGet3DParameters(SND_3DINFO *info, SND_FVECTOR *pos, SND_FVECTOR *dir, f32 maxDis, f32 comp,
                        u8 maxVol, u8 minVol, SND_ROOM *room)
{
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 cvol;
    f32 filter;
    f32 pitch;
    static SND_EMITTER em;
    hwDisableIrq();

    em.flags = 8;
    em.pos = *pos;
    em.dir = *dir;
    em.maxDis = maxDis;
    em.maxVol = maxVol / 127.f;
    em.minVol = minVol / 127.f;
    em.volPush = comp;
    em.paraInfo = NULL;

    CalcEmitter(&em, &cvol, &pitch, &xPan, &yPan, &zPan, &filter);
    info->vol = clip127(cvol * 127.f);
    info->pan = clip127((xPan + 1.f) * 64.f);
    info->span = clip127((1.f - zPan) * 64.f);
    info->doppler = clip3FFF(pitch * 8192.f);

    hwEnableIrq();
}

void s3dInit(u32 flags)
{
    s3dEmitterRoot = NULL;
    s3dListenerRoot = NULL;
    snd_used_studios = 0;
    snd_base_studio = 1;
    snd_max_studios = 3;
    s3dCallCnt = 0;
    s3dUseMaxVoices = ((flags & 2) != 0);
    s3dSumListeners = ((flags & 4) != 0);
}

void s3dExit() {}
