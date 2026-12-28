// dma.c -- starts the channels of the DMA controller, and handles the interrupts at their end

#include "common.h"

static int handler_vif0(int ch);
static int handler_vif1(int ch);
static int handler_gif(int ch);
static int handler_fromSpr(int ch);
static int handler_toSpr(int ch);
volatile int gH_RemainVu1;    // volatile: handler_vif1, 7 of 18 instructions differ without
volatile int gH_RemainGS;    // volatile: handler_gif, 7 of 18 instructions differ without
sceDmaChan *ptDmaCh[10];
sceDmaEnv tDmaEnv;
static volatile int interruptCounter[10];    // volatile: handler_vif1, 9 of 18 instructions differ without
static volatile int handlerID[10];    // volatile: Dma_InterruptClose, no load of it stands in the slot of a jump, 10 of 34 instructions differ without

/*
================
handler_vif0

Called at the end of a transfer to vector unit 0
================
*/
static int handler_vif0(int ch)
{
    interruptCounter[0]++;
    ExitHandler();
    return 1;
}

/*
================
handler_vif1

Called at the end of a transfer to vector unit 1. Keeps the line of the picture in which the last one of a frame ended.
================
*/
static int handler_vif1(int ch)
{
    interruptCounter[1]++;
    if (gH_RemainVu1 < *T0_COUNT) {
        gH_RemainVu1 = *T0_COUNT;
    }

    ExitHandler();
    return 1;
}

/*
================
handler_gif

Called at the end of a transfer to the graphics synthesizer. Keeps the line of the picture in which the last one of a frame ended.
================
*/
static int handler_gif(int ch)
{
    interruptCounter[2]++;
    if (gH_RemainGS < *T0_COUNT) {
        gH_RemainGS = *T0_COUNT;
    }

    ExitHandler();
    return 1;
}

/*
================
handler_fromSpr

Called at the end of a transfer from the scratchpad
================
*/
static int handler_fromSpr(int ch)
{
    interruptCounter[8]++;
    ExitHandler();
    return 1;
}

/*
================
handler_toSpr

Called at the end of a transfer to the scratchpad
================
*/
static int handler_toSpr(int ch)
{
    interruptCounter[9]++;
    ExitHandler();
    return 1;
}

/*
================
Dma_InterruptOpen

Enters the interrupt handlers of this file and turns their interrupts on
================
*/
void Dma_InterruptOpen(void)
{
    handlerID[0] = AddDmacHandler(DMAC_VIF0, handler_vif0, 0);
    handlerID[1] = AddDmacHandler(DMAC_VIF1, handler_vif1, 0);
    handlerID[2] = AddDmacHandler(DMAC_GIF, handler_gif, 0);
    handlerID[8] = AddDmacHandler(DMAC_FROM_SPR, handler_fromSpr, 0);
    handlerID[9] = AddDmacHandler(DMAC_TO_SPR, handler_toSpr, 0);
    EnableDmac(DMAC_VIF0);
    EnableDmac(DMAC_VIF1);
    EnableDmac(DMAC_GIF);
    EnableDmac(DMAC_FROM_SPR);
    EnableDmac(DMAC_TO_SPR);
    Dma_clearInterruptCnt();
}

/*
================
Dma_InterruptClose

Turns the interrupts off again and takes the handlers out
================
*/
void Dma_InterruptClose(void)
{
    DisableDmac(DMAC_VIF0);
    DisableDmac(DMAC_VIF1);
    DisableDmac(DMAC_GIF);
    DisableDmac(DMAC_FROM_SPR);
    DisableDmac(DMAC_TO_SPR);
    RemoveDmacHandler(DMAC_VIF0, handlerID[0]);
    RemoveDmacHandler(DMAC_VIF1, handlerID[1]);
    RemoveDmacHandler(DMAC_GIF, handlerID[2]);
    RemoveDmacHandler(DMAC_FROM_SPR, handlerID[8]);
    RemoveDmacHandler(DMAC_TO_SPR, handlerID[9]);
}

/*
================
Dma_clearInterruptCnt

Empty in this release, although Framework_frameStart() calls it for every picture
================
*/
void Dma_clearInterruptCnt(void)
{
}

/*
================
Dma_dispInterruptCnt

Empty in this release
================
*/
void Dma_dispInterruptCnt(void)
{
}

/*
================
DMA_init

Gets the addresses of all channels and the settings of the DMA controller
================
*/
void DMA_init(void)
{
    int ii;

    for (ii = 0; ii < 10; ii++) {
        ptDmaCh[ii] = sceDmaGetChan(ii);
    }
    sceDmaGetEnv(&tDmaEnv);
}

/*
================
DMA_kickCH0

Sends a chain to vector unit 0. Neither the cache nor the channel is looked after.
================
*/
void DMA_kickCH0(void *pDmaTag)
{
    *D0_QWC = 0;
    *D0_TADR = (u_int) pDmaTag & 0x0FFFFFFF;
    *D_STAT = 1 << DMAC_VIF0;
    *D0_CHCR = CHCR_START | CHCR_TAG | CHCR_CHAIN | CHCR_FROM_MEM;
}

/*
================
DMA_kickCH1

Sends a chain to vector unit 1, as soon as the one before is through
================
*/
void DMA_kickCH1(void *pDmaTag)
{
    FlushCache(WRITEBACK_DCACHE);
    while (*D1_CHCR & CHCR_START) {
    }

    *D1_QWC = 0;
    *D1_TADR = (u_int) pDmaTag & 0x0FFFFFFF;
    *D_STAT = 1 << DMAC_VIF1;
    *D1_CHCR = CHCR_START | CHCR_TAG | CHCR_CHAIN | CHCR_FROM_MEM;
}

/*
================
DMA_kickCH2

Sends a chain to the graphics synthesizer, as soon as the one before is through. Its tags are not sent.
================
*/
void DMA_kickCH2(void *pDmaTag)
{
    FlushCache(WRITEBACK_DCACHE);
    while (*D2_CHCR & CHCR_START) {
    }

    *D2_QWC = 0;
    *D2_TADR = pDmaTag;
    *D_STAT = 1 << DMAC_GIF;
    *D2_CHCR = CHCR_START | CHCR_CHAIN | CHCR_FROM_MEM;
}

/*
================
DMA_kickToSpr

Copies data_num quadwords from the memory to the scratchpad, and doesn't wait for the end
================
*/
void DMA_kickToSpr(void *mem_addr, int spr_addr, int data_num)
{
    FlushCache(WRITEBACK_DCACHE);
    while (*D9_CHCR & CHCR_START) {
    }

    *D9_MADR = (u_int) mem_addr;
    *D9_SADR = spr_addr;
    *D9_QWC = data_num;
    *D_STAT = 1 << DMAC_TO_SPR;
    *D9_CHCR = CHCR_START | CHCR_TAG | CHCR_FROM_MEM;
}

/*
================
DMA_kickFromSpr

Copies data_size quadwords from the scratchpad to the memory, and doesn't wait for the end
================
*/
void DMA_kickFromSpr(void *mem_addr, int spr_addr, int data_size)
{
    FlushCache(WRITEBACK_DCACHE);
    while (*D8_CHCR & CHCR_START) {
    }

    *D8_MADR = (u_int) mem_addr;
    *D8_SADR = spr_addr;
    *D8_QWC = data_size;
    ((tD_CHCR *) D8_CHCR)->STR = 1;
}

/*
================
DMA_kickToIPU

Sends a chain to the picture decoder
================
*/
void DMA_kickToIPU(u_int *tag)
{
    *D4_TADR = (u_int) tag & 0x0FFFFFFF;
    *D4_QWC = 0;
    *D4_CHCR = CHCR_START | CHCR_CHAIN | CHCR_FROM_MEM;
}

/*
================
DMA_kickFromIPU

Lets the picture decoder write count blocks of 16 by 16 pixels, of 1,024 bytes each
================
*/
void DMA_kickFromIPU(sceIpuRGB32 *rgb32, int count)
{
    *D3_MADR = (u_int) rgb32 & 0x0FFFFFFF;
    *D3_QWC = count * 64;
    *D3_CHCR = CHCR_START;
}
