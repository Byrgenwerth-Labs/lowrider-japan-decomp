// event.c -- events, which are done every frame until they are over

#include "common.h"

static int eve_use_ctr;
static StEveEnv *eve_end_tag;
static StEveEnv *eve_top_tag;

/*
================
Event_init

Empties the list of events
================
*/
void Event_init(void)
{
    eve_top_tag = NULL;
    eve_end_tag = (StEveEnv *) &eve_top_tag;
    eve_use_ctr = 0;
}

/*
================
Event_request

Puts a new event at the end of the list: Event() calls Exe with it every frame. Size is that of the event's own structure, which begins with a StEveEnv.
Flag has bit 15 as long as the event goes on, and bit 0 if Exe is to be called at once. Returns NULL if there is no memory.
================
*/
StEveEnv *Event_request(u_short Size, void (*Exe)(), u_short Flag)
{
    StEveEnv *eve;

    eve = Malloc(Size);
    if (!eve) {
        return NULL;
    }

    eve->tag = eve_end_tag->tag;
    eve_end_tag->tag = eve;
    eve_end_tag = eve;
    eve->flag = Flag;
    eve->exe = Exe;
    eve->mode = 0;
    eve_use_ctr++;
    if (eve->flag & 0x0001) {
        Exe(eve);
    }
    return eve;
}

/*
================
Event

Does all events of a frame, and frees those that are over
================
*/
void Event(void)
{
    StEveEnv *Oya;
    StEveEnv *Ko;

    Oya = (StEveEnv *) &eve_top_tag;
    while (1) {
        Ko = Oya->tag;
        if (!Ko) {
            break;
        }

        if (Ko->flag & 0x8000) {
            Ko->exe(Ko);
            Oya = Ko;
        } else {
            Oya->tag = Ko->tag;
            Free(Ko);
            eve_use_ctr--;
        }
    }
    eve_end_tag = Oya;
}

/*
================
Event_forthFree

Ends all events without calling them once more
================
*/
void Event_forthFree(void)
{
    StEveEnv *Oya;
    StEveEnv *Ko;

    Oya = (StEveEnv *) &eve_top_tag;
    while ((Ko = Oya->tag)) {
        Ko->flag = 0;
        Oya = Ko;
    }
    eve_end_tag = Oya;
    Event();
}
