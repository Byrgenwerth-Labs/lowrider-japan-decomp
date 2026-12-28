// gsad.c -- packets that set registers of the graphics synthesizer

#include "common.h"

static int gsAlloc = 0;

/*
================
GsAD_open

Begins a packet. buff is where it goes, or NULL for memory that GsAD_close() allocates.
================
*/
void GsAD_open(StGsAD *pEnv, void *buff)
{
    pEnv->num = 0;
    pEnv->is_alloc = 0;
    pEnv->buff = buff;
}

/*
================
GsAD_close

Writes the packet, a tag and all registers with their values. Returns its address, or NULL if no register was added.
================
*/
void *GsAD_close(StGsAD *pEnv)
{
    int size;
    long *lptr;
    int ii;

    size = pEnv->num * 16 + 16;

    if (pEnv->num <= 0) {
        return NULL;
    }

    if (!pEnv->buff) {
        gsAlloc++;
        pEnv->buff = Qalloc(size);
        pEnv->is_alloc = 1;
    }

    lptr = pEnv->buff;
    *lptr++ = pEnv->num | SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    *lptr++ = SCE_GIF_PACKED_AD;

    for (ii = 0; ii < pEnv->num; ii++) {
        *lptr++ = pEnv->val[ii];
        *lptr++ = pEnv->reg[ii];
    }

    return pEnv->buff;
}

/*
================
GsAD_destroy
================
*/
void GsAD_destroy(StGsAD *pEnv)
{
    if (pEnv->is_alloc) {
        gsAlloc++;
        Qfree(pEnv->buff);
    }
    pEnv->num = 0;
    pEnv->buff = NULL;
}

/*
================
GsAD_addEnv
================
*/
int GsAD_addEnv(StGsAD *pEnv, int reg, long test)
{
    pEnv->reg[pEnv->num] = reg;
    pEnv->val[pEnv->num] = test;
    pEnv->num++;

    return 1;
}
