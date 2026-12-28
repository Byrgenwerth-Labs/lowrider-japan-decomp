// 1vout.c -- the pictures of a film that are decoded and not yet shown: a ring of two
//
// The status of a picture is 2 when it is complete, 1 when the first half of its lines has been drawn, and 0 when both have.

#include "common.h"

static int IsEmptyOfVoSystem(StVideoOut *Vo);
static void OpenVideoOutSystem(StVideoOut *Vo, int size);
static void CloseVideoOutSystem(StVideoOut *Vo);
static StVideoOut voBuf;

/*
================
IsEmptyOfVoSystem

Whether there is no picture to be shown
================
*/
static int IsEmptyOfVoSystem(StVideoOut *Vo)
{
    return Vo->count == 0;
}

/*
================
IsFullOfVoSystem

Whether there is no room for another picture
================
*/
int IsFullOfVoSystem(StVideoOut *Vo)
{
    return Vo->count == Vo->size;
}

/*
================
GetTagOfVoSystem

Returns the picture that is to be shown next, or NULL if there is none
================
*/
StVO_TAG *GetTagOfVoSystem(StVideoOut *Vo)
{
    StVO_TAG *tag;

    tag = IsEmptyOfVoSystem(Vo) ? NULL : &Vo->Tag[(Vo->WritePoint - Vo->count + Vo->size) % Vo->size];
    return tag;
}

/*
================
GetDataOfVoSystem

Returns where the next picture can be decoded to, or NULL as long as there is no room
================
*/
StVO_DATA *GetDataOfVoSystem(StVideoOut *Vo)
{
    return IsFullOfVoSystem(Vo) ? NULL : &Vo->Data[Vo->WritePoint];
}

/*
================
DecCountOfVoSystem

The oldest picture has been shown and its place is free
================
*/
void DecCountOfVoSystem(StVideoOut *Vo)
{
    if (Vo->count > 0) {
        Vo->count--;
    }
}

/*
================
IncCountOfVoSystem

The picture at GetDataOfVoSystem() is complete and can be shown
================
*/
void IncCountOfVoSystem(StVideoOut *Vo)
{
    DIntr();
    Vo->Tag[Vo->WritePoint].status = 2;
    Vo->count++;
    Vo->WritePoint = (Vo->WritePoint + 1) % Vo->size;
    EIntr();
}

/*
================
ResetOfVoSystem

Forgets all pictures
================
*/
void ResetOfVoSystem(StVideoOut *Vo)
{
    Vo->count = 0;
    Vo->WritePoint = 0;
}

/*
================
OpenVideoOutSystem

Gets the memory for size pictures and for the packets that draw them
================
*/
static void OpenVideoOutSystem(StVideoOut *Vo, int size)
{
    void *data;
    void *tag;
    int ii;

    data = _QmemalignDEB(64, size * sizeof(StVO_DATA), "1test/1vout.c", 143);
    tag = _QmemalignDEB(64, size * sizeof(StVO_TAG), "1test/1vout.c", 144);

    Vo->UaData = data;
    Vo->UaTag = tag;
    Vo->Data = (StVO_DATA *) UNCACHED(ROUND_UP((int) data, 64));
    Vo->Tag = (StVO_TAG *) ROUND_UP((int) tag, 64);

    Vo->size = size;
    Vo->count = 0;
    Vo->WritePoint = 0;
    for (ii = 0; ii < size; ii++) {
        Vo->Tag[ii].status = 0;
    }
}

/*
================
CloseVideoOutSystem

Frees that memory
================
*/
static void CloseVideoOutSystem(StVideoOut *Vo)
{
    QfreeX(Vo->UaData);
    QfreeX(Vo->UaTag);
}

/*
================
OpenVoSystem

Gets the output system, with room for two pictures. Returns it.
================
*/
void *OpenVoSystem(void)
{
    OpenVideoOutSystem(&voBuf, 2);
    return &voBuf;
}

/*
================
CloseVoSystem

Frees it
================
*/
void CloseVoSystem(void)
{
    CloseVideoOutSystem(&voBuf);
}
