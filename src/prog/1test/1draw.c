// 1draw.c -- drawing sorted by distance: what one can see through has to be drawn from the back to the front. The distance is a number from 0 to
// 65535 and is sorted by its lower byte first, then by its upper one.

#include "common.h"

static void SortingPASS2(void);
static StOTINFO *CurrentOT = NULL;

/*
================
RefreshCurrentOT

Empties the list for the next picture
================
*/
void RefreshCurrentOT(void)
{
    CurrentOT->nUSE = 0;
    CurrentOT->OtLEFT = CurrentOT->OtTOP;
    memset(CurrentOT->OT1st, 0, 1024);
}

/*
================
EntrySortingDraw

Asks for Func(Object) to be called later. A higher Priority comes first.
================
*/
void EntrySortingDraw(int Priority, void *Object, void *Func)
{
    StOTAG *tag;
    void **ot;
    int ii;

    tag = CurrentOT->OtLEFT;
    if (CurrentOT->nUSE >= CurrentOT->nOTAG) {
        _ASSERT("1test/1draw.c", 97);
    }
    ii = Priority & 0xFF;
    ot = &CurrentOT->OT1st[ii];
    tag->Priority = Priority;
    tag->Object = Object;
    tag->Func = Func;
    tag->Next = *ot;
    *ot = tag;
    CurrentOT->nUSE++;
    CurrentOT->OtLEFT = (StOTAG *) CurrentOT->OtLEFT + 1;
}

/*
================
SortingPASS2

The second half of sorting: by the upper byte
================
*/
static void SortingPASS2(void)
{
    void **ot1;
    void **ot2;
    int cc;
    StOTAG *tag;

    ot1 = CurrentOT->OT1st;
    ot2 = CurrentOT->OT2nd;
    memset(ot2, 0, sizeof(CurrentOT->OT2nd));
    cc = 256;
    while (cc--) {
        tag = *ot1;
        while (tag) {
            void **ot = &ot2[(tag->Priority >> 8) & 0xFF];    // our name
            void *next = tag->Next;                           // our name

            tag->Next = *ot;
            *ot = tag;
            tag = next;
        }
        ot1++;
    }
}

/*
================
DrawCurrentOT

Sorts the list and draws it
================
*/
void DrawCurrentOT(void)
{
    void **ot2;
    int cc;
    StOTAG *tag;

    ot2 = &CurrentOT->OT2nd[255];
    SortingPASS2();
    cc = 256;
    while (cc--) {
        tag = *ot2;
        while (tag) {
            (*(void (*)()) tag->Func)(tag->Object);
            tag = tag->Next;
        }
        ot2--;
    }
}

/*
================
CloseSortingDrawSystem

Frees the list
================
*/
void CloseSortingDrawSystem(void)
{
    if (CurrentOT) {
        QfreeX(CurrentOT);
        CurrentOT = NULL;
    }
}

/*
================
OpenSortingDrawSystem

Makes a list for nOTAG objects at the most
================
*/
void OpenSortingDrawSystem(int nOTAG)
{
    CloseSortingDrawSystem();
    {
        int size = nOTAG * sizeof(StOTAG);    // our name

        CurrentOT = _QmallocDEB(size + sizeof(StOTINFO), "1test/1draw.c", 180);
        CurrentOT->nOTAG = nOTAG;
        CurrentOT->OtTOP = CurrentOT + 1;
        CurrentOT->OtEND = (char *) CurrentOT->OtTOP + size;
    }
    RefreshCurrentOT();
}
