// dmaenv.c -- builds chains of packets for vector interface 1
//
// DmaEnv_open(), DmaEnv_entry() for each block of data, then DmaEnv_close(), which writes the chain. At most 64 blocks fit into one.

#include "common.h"

/*
================
DmaEnv_open

Begins an empty chain. Its tags are written to buff, or to memory that DmaEnv_close() allocates when buff is NULL.
================
*/
void DmaEnv_open(StDmaEnv *pEnv, void *buff)
{
    pEnv->num = 0;
    pEnv->is_alloc = 0;
    pEnv->dmatag_buff = buff;
}

/*
================
DmaEnv_close

Writes the tags of the chain, one for each block and one that returns to the caller of the chain, and gives back their address. NULL if there are no
blocks.
================
*/
void *DmaEnv_close(StDmaEnv *pEnv)
{
    int size;
    QWdata *qptr;
    int ii;

    size = (pEnv->num + 1) * 16;
    if (pEnv->num <= 0) {
        return NULL;
    }

    if (!pEnv->dmatag_buff) {
        pEnv->dmatag_buff = Qalloc(size);
        pEnv->is_alloc = 1;
    }

    qptr = pEnv->dmatag_buff;
    for (ii = 0; ii < pEnv->num; ii++) {
        qptr->ul64[0] = 0;
        size = pEnv->size[ii];
        if (pEnv->flag[ii] & DMAENV_CALL) {
            qptr->ui32[0] = DMATAG_CALL;
        } else if (pEnv->flag[ii] & DMAENV_REF) {
            qptr->ui32[0] = size | DMATAG_REF;
        }
        qptr->ui32[1] = (u_int) pEnv->addr[ii];
        if (pEnv->flag[ii] & DMAENV_MSCAL) {
            qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
            qptr->ui32[3] = SCE_VIF1_SET_MSCAL(pEnv->val[ii], 0);
        } else if (pEnv->flag[ii] & DMAENV_UNPACK) {
            qptr->ui32[2] = SCE_VIF1_SET_STCYCL(4, 4, 0);
            qptr->ui32[3] = 0x6C000000 | (size << 16) | pEnv->val[ii];
        } else if (pEnv->flag[ii] & DMAENV_DIRECT) {
            if (pEnv->flag[ii] & DMAENV_FLUSH) {
                qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
            } else {
                qptr->ui32[2] = 0;
            }
            qptr->ui32[3] = SCE_VIF1_SET_DIRECT(size, 0);
        } else {
            qptr->ul64[1] = 0;
        }
        qptr++;
    }

    qptr->ui32[0] = DMATAG_RET;
    qptr->ui32[1] = 0;
    qptr->ul64[1] = 0;
    return pEnv->dmatag_buff;
}

/*
================
DmaEnv_destroy

Frees everything that belongs to the chain, the blocks that DmaEnv_entry() allocated, too
================
*/
void DmaEnv_destroy(StDmaEnv *pEnv)
{
    int ii;

    for (ii = 0; ii < pEnv->num; ii++) {
        if ((pEnv->flag[ii] & 0x4) != 0) {
            Qfree(pEnv->addr[ii]);
        }
    }
    if (pEnv->is_alloc != 0) {
        Qfree(pEnv->dmatag_buff);
    }
    pEnv->num = 0;
    pEnv->dmatag_buff = NULL;
}

/*
================
DmaEnv_entry

Adds size quadwords at src_addr to the chain and returns their address. If that is NULL, it allocates them. flag has the bits DMAENV_REF and so on.
================
*/
void *DmaEnv_entry(StDmaEnv *pEnv, void *src_addr, int size, int flag)
{
    pEnv->flag[pEnv->num] = flag;
    if (!src_addr) {
        src_addr = Qalloc(size * 16);
        pEnv->flag[pEnv->num] |= DMAENV_ALLOC;
    }

    pEnv->addr[pEnv->num] = src_addr;
    pEnv->size[pEnv->num] = size;
    pEnv->val[pEnv->num] = 0;
    pEnv->num++;
    return src_addr;
}

/*
================
DmaEnv_entryFunc

Adds size quadwords to the chain, as DmaEnv_entry() does. With DMAENV_UNPACK, val is their address in vector unit 1, with DMAENV_MSCAL the program to
start.
================
*/
void *DmaEnv_entryFunc(StDmaEnv *pEnv, void *src_addr, int size, int flag, int val)
{
    pEnv->flag[pEnv->num] = flag;
    if (!src_addr) {
        src_addr = Qalloc(size * 16);
        pEnv->flag[pEnv->num] |= DMAENV_ALLOC;
    }

    pEnv->addr[pEnv->num] = src_addr;
    pEnv->size[pEnv->num] = size;
    pEnv->val[pEnv->num] = val;
    pEnv->num++;
    return src_addr;
}

/*
================
DmaEnv_addVu1Obj

Adds a model with its matrix, and starts the program that draws it
================
*/
void DmaEnv_addVu1Obj(StDmaEnv *pEnv, float (*mat)[4], void *pVu1Obj, int size)
{
    DmaEnv_entryFunc(pEnv, mat, 4, DMAENV_UNPACK | DMAENV_REF, 32);
    DmaEnv_entryFunc(pEnv, pVu1Obj, size, DMAENV_MSCAL | DMAENV_FLUSH | DMAENV_REF, 2);
}

/*
================
DmaEnv_addVu1Light

guess: replaces the first matrix of the lights in vector unit 1. Nothing in the game calls it.
================
*/
void DmaEnv_addVu1Light(StDmaEnv *pEnv, float (*mat)[4])
{
    DmaEnv_entryFunc(pEnv, mat, 4, DMAENV_UNPACK | DMAENV_REF, 15);
}

/*
================
DmaEnv_addFlushTex01

Adds a packet that selects a texture for the first set of registers. addr has room for three quadwords, or it is NULL. The value for TEXFLUSH isn't
set.
================
*/
void *DmaEnv_addFlushTex01(StDmaEnv *pEnv, void *addr, StImage *ptImage)
{
    long *lptr;

    lptr = DmaEnv_entry(pEnv, addr, 3, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
    lptr[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1);
    lptr[1] = SCE_GIF_PACKED_AD;
    lptr[3] = SCE_GS_TEXFLUSH;
    lptr[4] = Image_getTEX0(ptImage);
    lptr[5] = SCE_GS_TEX0_1;
    return lptr;
}

/*
================
DmaEnv_addFlushTex02

The same for the second set of registers
================
*/
void *DmaEnv_addFlushTex02(StDmaEnv *pEnv, void *addr, StImage *ptImage)
{
    long *lptr;    // our name

    lptr = DmaEnv_addFlushTex01(pEnv, addr, ptImage);
    lptr[3] = SCE_GS_TEX0_2;    // BUG: this is the place of TEXFLUSH. TEX0_1 stands in lptr[5] and stays there
    return lptr;
}

/*
================
DmaEnv_addTex01

Adds a packet that selects a texture for the first set of registers. addr has room for two quadwords, or it is NULL.
================
*/
void *DmaEnv_addTex01(StDmaEnv *pEnv, void *addr, StImage *ptImage)
{
    long *lptr;

    lptr = DmaEnv_entry(pEnv, addr, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
    lptr[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    lptr[1] = SCE_GIF_PACKED_AD;
    lptr[2] = Image_getTEX0(ptImage);
    lptr[3] = SCE_GS_TEX0_1;
    return lptr;
}

/*
================
DmaEnv_addTex02

The same for the second set of registers
================
*/
void *DmaEnv_addTex02(StDmaEnv *pEnv, void *addr, StImage *ptImage)
{
    long *lptr;

    lptr = DmaEnv_entry(pEnv, addr, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
    lptr[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    lptr[1] = SCE_GIF_PACKED_AD;
    lptr[2] = Image_getTEX0(ptImage);
    lptr[3] = SCE_GS_TEX0_2;
    return lptr;
}

/*
================
DmaEnv_addAlpha1

Adds a packet that sets how the colours of the first set of registers are blended. addr has room for two quadwords and can't be NULL.
================
*/
void *DmaEnv_addAlpha1(StDmaEnv *pEnv, void *addr, long alpha1)
{
    void *ret;             // our name
    long *lptr = addr;     // our name

    ret = DmaEnv_entry(pEnv, addr, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
    lptr[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    lptr[1] = SCE_GIF_PACKED_AD;
    lptr[2] = alpha1;
    lptr[3] = SCE_GS_ALPHA_1;
    return ret;
}

/*
================
DmaEnv_setAlpha

Changes the blending in a packet of DmaEnv_addAlpha1() or DmaEnv_addAlpha2()
================
*/
void DmaEnv_setAlpha(void *addr, long alpha1)
{
    long *lptr = addr;    // our name

    lptr[2] = alpha1;
}

/*
================
DmaEnv_addAlpha2

The same as DmaEnv_addAlpha1() for the second set of registers
================
*/
void *DmaEnv_addAlpha2(StDmaEnv *pEnv, void *addr, long alpha2)
{
    void *ret;             // our name
    long *lptr = addr;     // our name

    ret = DmaEnv_addAlpha1(pEnv, addr, alpha2);
    lptr[3] = SCE_GS_ALPHA_2;
    return ret;
}
