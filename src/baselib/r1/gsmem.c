// gsmem.c -- who has which part of the graphics synthesizer's memory. Sizes and addresses count in units of 256 bytes

#include "common.h"

StContinuum tContinuumGsMem;
static int alloc_total;

/*
================
GsMem_initAlloc
================
*/
void GsMem_initAlloc(int top, int size)
{
    Continua_init(&tContinuumGsMem, top, size);
    alloc_total = 0;
}

/*
================
GsMem_alloc

Returns 0xF001F001 when there is no such piece left
================
*/
int GsMem_alloc(int size)
{
    int addr;    // our name

    addr = Continua_alloc(&tContinuumGsMem, size);
    if (addr != 0xF001F001) {
        alloc_total += size;
    }

    return addr;
}

/*
================
GsMem_free

Gives a piece back. Returns its size, or -1 for the address that GsMem_alloc() returns when there is no room.
================
*/
int GsMem_free(int addr)
{
    int size;    // our name

    if (addr == 0xF001F001) {
        return -1;
    }
    size = Continua_free(&tContinuumGsMem, addr);
    alloc_total -= size;

    return size;
}

/*
================
GsMem_getUse
================
*/
int GsMem_getUse(void)
{
    return alloc_total;
}

/*
================
GsMem_getRest

How many of the 4 MB are free, in bytes
================
*/
int GsMem_getRest(void)
{
    int rest = 0x400000 - GsMem_getUse() * 256;    // our name

    return rest;
}

/*
================
GsMem_reprot_pf

guess: it once printed how much is in use. Only the question is left, and nothing reads the answer.
================
*/
void GsMem_reprot_pf(void)
{
    GsMem_getUse();

    return;
}
