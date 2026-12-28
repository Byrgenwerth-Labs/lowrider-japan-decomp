// continua.c -- gives out pieces of a range of numbers, such as addresses in a memory of its own. What is free and what is in use are two lists.

#include "common.h"

/*
================
Continua_init

Begins with the whole range free: size numbers from start on
================
*/
void Continua_init(StContinuum *pCont, int start, int size)
{
    Continua_freeAll(pCont);

    pCont->top = start;
    pCont->size = size;
    pCont->ptFree = Malloc(sizeof(StLink));
    pCont->ptFree->tag = NULL;
    pCont->ptFree->addr = start;
    pCont->ptFree->size = size;
    pCont->ptUse = NULL;
}

/*
================
Continua_print

Goes through the list of what is in use, or of what is free, and does nothing with it in this release. Returns 0xF001F001.
================
*/
int Continua_print(StContinuum *pCont, int flag)
{
    StLink *lnk;

    if (flag) {
        lnk = pCont->ptUse;
    } else {
        lnk = pCont->ptFree;
    }
    while (lnk) {
        lnk = lnk->tag;
    }
    return 0xF001F001;
}

/*
================
Continua_alloc

Takes a piece of size numbers from the first place that is large enough, and returns where it begins, or 0xF001F001 if there is none
================
*/
int Continua_alloc(StContinuum *pCont, int size)
{
    StLink *lnk;
    StLink *use;
    int left;

    lnk = pCont->ptFree;
    while (lnk) {
        left = lnk->size - size;
        if (left >= 0) {
            use = Malloc(sizeof(StLink));
            if (!use) {
                return 0xF001F001;
            }
            use->addr = lnk->addr;
            use->size = size;
            use->tag = pCont->ptUse;
            pCont->ptUse = use;
            lnk->size = left;
            lnk->addr += size;
            return use->addr;
        }

        lnk = lnk->tag;
    }
    return 0xF001F001;
}

/*
================
Continua_free

Gives back the piece that begins at addr, and joins it with what is free on both sides. Returns its size, or 0 if there is no such piece.
================
*/
int Continua_free(StContinuum *pCont, int addr)
{
    StLink *lnk;
    StLink *lnkf;
    StLink *tag;
    StLink *oya;
    int size;

    oya = NULL;
    lnk = pCont->ptUse;
    while (1) {
        if (!lnk) {
            return 0;
        }
        if (lnk->addr == addr) {
            size = lnk->size;
            if (!oya) {
                pCont->ptUse = lnk->tag;
            } else {
                oya->tag = lnk->tag;
            }
            break;
        }

        oya = lnk;
        lnk = lnk->tag;
    }
    oya = NULL;
    lnkf = pCont->ptFree;
    while (lnkf) {
        if (lnk->addr < lnkf->addr) {
            lnk->tag = lnkf;
            if (!oya) {
                pCont->ptFree = lnk;
            } else {
                oya->tag = lnk;
            }
            break;
        }

        oya = lnkf;
        lnkf = lnkf->tag;
    }

    oya = NULL;    // nothing reads it
    lnkf = pCont->ptFree;
    tag = lnkf->tag;
    while (tag) {
        if (tag->addr == lnkf->addr + lnkf->size) {
            lnkf->size += tag->size;
            lnkf->tag = tag->tag;
            Free(tag);
        } else {
            lnkf = tag;
        }
        tag = lnkf->tag;
    }
    if (pCont->size == pCont->ptFree->size) {
        pCont->ptUse = NULL;
    }
    return size;
}

/*
================
Continua_freeAll

Gives back all pieces. Returns 1.
================
*/
int Continua_freeAll(StContinuum *pCont)
{
    StLink *lnk;

    lnk = pCont->ptUse;
    while (lnk) {
        Continua_free(pCont, lnk->addr);
        lnk = lnk->tag;    // BUG: Continua_free() has put it into the other list
    }
    pCont->ptUse = NULL;
    return 1;
}
