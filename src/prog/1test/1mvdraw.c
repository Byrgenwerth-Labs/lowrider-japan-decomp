// 1mvdraw.c -- shows the pictures of a film: the packets that draw them, and what is done at the beginning of each picture of the screen

#include "common.h"

static void ClearGsMemory(int rr, int gg, int bb, int disp_width, int disp_height);
static int HandlerOfVblank(int val);
static int HandlerOfDmaTransferEnd(int val);
static StMVDRAW mvdraw;
static sceGsDBuff db;

/*
================
ClearGsMemory

Fills the memory of the graphics synthesizer with one colour, both the screen's part and the one for the film. The size is only used for the drawing
area; the rectangle is always as large as can be needed.
================
*/
static void ClearGsMemory(int rr, int gg, int bb, int disp_width, int disp_height)
{
    sceGifPacket packet;
    u_long128 *packetBase = memalign(64, 768);
    StGIFTAG giftag_clear = { SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD };

    *(u_long128 *) &db.giftag0 = 0;
    SYNC();
    db.giftag0.NLOOP = 8;
    db.giftag0.EOP = 1;
    db.giftag0.NREG = 1;
    db.giftag0.REGS0 = SCE_GIF_PACKED_AD;
    sceGsSetDefDrawEnv(&db.draw0, SCE_GS_PSMCT32, disp_width, ((disp_height / 2 + 31) / 32 + (disp_height + 31) / 32) * 64, 0, 0);
    *(u_long *) &db.draw0.xyoffset1 = 0;

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(&db.giftag0);

    sceGifPkInit(&packet, packetBase);
    sceGifPkReset(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkOpenGifTag(&packet, *(u_long128 *) &giftag_clear);
    sceGifPkAddGsAD(&packet, SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(rr, gg, bb, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(0, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(512 << 4, 2240 << 4, 0));
    sceGifPkCloseGifTag(&packet);
    sceGifPkTerminate(&packet);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    sceDmaSend(sceDmaGetChan(DMAC_GIF), packet.pBase);
    sceGsSyncPath(0, 0);
    free(packetBase);
}

/*
================
SetPacketOfTexturImage

Builds a packet that draws a picture of a film on the screen. The one with index 0 also loads the picture first, in blocks of 16 x 16; index 1 is for
the other half of the lines and draws what is there.
================
*/
void SetPacketOfTexturImage(u_int *tags, void *image, int index, int image_w, int image_h)
{
    sceGifPacket packet;
    StGIFTAG giftag_image = { SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD };
    StGIFTAG giftag_eop = { SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD };

    sceGifPkInit(&packet, (u_long128 *) UNCACHED(tags));
    sceGifPkReset(&packet);
    if (index == 0) {
        u_int dsax = 0;    // our name
        u_int dsay = 0;    // our name
        u_int xdir = 0;    // our name

        sceGifPkCnt(&packet, 0, 0, 0);
        sceGifPkOpenGifTag(&packet, *(u_long128 *) &giftag_image);
        sceGifPkAddGsAD(&packet, SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, 0xE00, 8, SCE_GS_PSMCT32));
        sceGifPkAddGsAD(&packet, SCE_GS_TRXREG, SCE_GS_SET_TRXREG(16, 16));
        sceGifPkCloseGifTag(&packet);

        {
            int mbx;
            int mby;
            int ii;
            int jj;

            mbx = image_w >> 4;
            mby = image_h >> 4;
            for (ii = 0; ii < mbx; ii++) {
                for (jj = 0; jj < mby; jj++) {
                    sceGifPkCnt(&packet, 0, 0, 0);
                    sceGifPkOpenGifTag(&packet, *(u_long128 *) &giftag_image);
                    sceGifPkAddGsAD(&packet, SCE_GS_TRXPOS, SCE_GS_SET_TRXPOS(0, 0, dsax + ii * 16, dsay + jj * 16, 0));
                    sceGifPkAddGsAD(&packet, SCE_GS_TRXDIR, SCE_GS_SET_TRXDIR(xdir));
                    sceGifPkCloseGifTag(&packet);

                    {
                        u_long *tag = sceGifPkReserve(&packet, 4);    // our name

                        tag[0] = SCE_GIF_SET_TAG(64, 0, 0, 0, SCE_GIF_IMAGE, 0);
                        tag[1] = 0;
                    }
                    sceGifPkRef(&packet, (void *) DMA_ADDRESS(image), 1024 / 16, 0, 0, 0);
                    image = (u_char *) image + 1024;
                }
            }
        }
    }

    sceGifPkEnd(&packet, 0, 0, 0);
    {
        StRECT tex = { 8, 8, image_w << 4, image_h << 4 };    // our name; 8 is the middle of a pixel
        StRECT poly = { (2048 - 512 / 2) << 4, (2048 - 224 / 2) << 4, 512 << 4, 224 << 4 };    // our name

        sceGifPkOpenGifTag(&packet, *(u_long128 *) &giftag_eop);
        sceGifPkAddGsAD(&packet, SCE_GS_TEXFLUSH, 0);
        sceGifPkAddGsAD(&packet, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
        sceGifPkAddGsAD(&packet, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0xE00, 8, SCE_GS_PSMCT32, 10, 10, 0, 1, 0, 0, 0, 0, 0));
        sceGifPkAddGsAD(&packet, SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 0, 0));
        sceGifPkAddGsAD(&packet, SCE_GS_UV, SCE_GS_SET_UV(tex.x, tex.y));
        sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(poly.x, poly.y, 0));
        sceGifPkAddGsAD(&packet, SCE_GS_UV, SCE_GS_SET_UV(tex.x + tex.w, tex.y + tex.h));
        sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(poly.x + poly.w, poly.y + poly.h, 0));
        sceGifPkCloseGifTag(&packet);
    }
    sceGifPkTerminate(&packet);
}

/*
================
HandlerOfVblank

Called at the beginning of each picture of the screen: draws the next picture of the film, if it is ready, first the one half of its lines and then
the other, and calls the game's function
================
*/
static int HandlerOfVblank(int val)
{
    if (mvdraw.EnableVblankHandler) {
        int ret = sceGsSyncPath(1, 0);    // our name

        if (!(ret & 0x1F)) {
            int oddeven = (*GS_CSR >> 13) & 1;
            StVO_TAG *tag = GetTagOfVoSystem(mvdraw.Vout);
            sceDmaChan *chan = sceDmaGetChan(DMAC_GIF);

            if (!tag) {
                mvdraw.frd++;
                ExitHandler();
                return 0;
            }
            sceGsSetHalfOffset((sceGsDrawEnv1 *) UNCACHED((oddeven & 1) ? &db.draw1 : &db.draw0), 2048, 2048, oddeven ^ 1);

            if (oddeven == 0 && tag->status == 2) {
                sceGsSwapDBuff(&db, 0);
                sceGsSyncPath(0, 0);
                sceDmaSend(chan, tag->v[0]);
                tag->status = 1;
            } else if (oddeven == 1 && tag->status == 1) {
                sceGsSwapDBuff(&db, 1);
                sceGsSyncPath(0, 0);
                sceDmaSend(chan, tag->v[1]);
                tag->status = 0;
                mvdraw.IsFrameEnd = 1;
            }
        }
        mvdraw.VblankCount++;
    }
    if (mvdraw.UserCallback) {
        (*mvdraw.UserCallback)();
    }
    ExitHandler();
    return 0;
}

/*
================
HandlerOfDmaTransferEnd

Called when a packet has gone to the graphics synthesizer: after the second half of a picture its place is free for another
================
*/
static int HandlerOfDmaTransferEnd(int val)
{
    if (mvdraw.IsFrameEnd) {
        DecCountOfVoSystem(mvdraw.Vout);
        mvdraw.IsFrameEnd = 0;
    }
    ExitHandler();
    return 0;
}

/*
================
OpenHandlerOfDmaTransferEnd

Has HandlerOfDmaTransferEnd() called
================
*/
void OpenHandlerOfDmaTransferEnd(void)
{
    mvdraw.hid_endimage = AddDmacHandler(DMAC_GIF, HandlerOfDmaTransferEnd, 0);
    EnableDmac(DMAC_GIF);
}

/*
================
CloseHandlerOfDmaTransferEnd

Ends that
================
*/
void CloseHandlerOfDmaTransferEnd(void)
{
    DisableDmac(DMAC_GIF);
    RemoveDmacHandler(DMAC_GIF, mvdraw.hid_endimage);
}

/*
================
OpenHandlerOfVblank

Has HandlerOfVblank() called, which takes the pictures from Vout and calls UserCallback
================
*/
void OpenHandlerOfVblank(void *Vout, void (*UserCallback)())
{
    mvdraw.EnableVblankHandler = 0;
    mvdraw.VblankCount = 0;
    mvdraw.Vout = Vout;
    mvdraw.UserCallback = UserCallback;
    mvdraw.IsFrameEnd = 0;
    mvdraw.hid_vblank = AddIntcHandler(INTC_VBLANK_S, HandlerOfVblank, 0);
    EnableIntc(INTC_VBLANK_S);
}

/*
================
CloseHandlerOfVblank

Ends that
================
*/
void CloseHandlerOfVblank(void)
{
    DisableIntc(INTC_VBLANK_S);
    RemoveIntcHandler(INTC_VBLANK_S, mvdraw.hid_vblank);
}

/*
================
InitialMvDraw

Sets the screen for films, 512 x 224 with two buffers, and clears it
================
*/
void InitialMvDraw(void)
{
    sceDmaReset(1);
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    ClearGsMemory(0, 0, 0, 512, 224);
    sceGsSetDefDBuff(&db, SCE_GS_PSMCT32, 512, 224, 0, 0, 1);
}

/*
================
StartMvDraw

Begins to show pictures, behind the next one of the screen that is not EvenOdd
================
*/
void StartMvDraw(int EvenOdd)
{
    while (sceGsSyncV(0) == EvenOdd) {
    }
    mvdraw.frd = 0;
    mvdraw.EnableVblankHandler = 1;
    mvdraw.VblankCount = 0;
}

/*
================
EndMvDraw

Shows no more pictures
================
*/
void EndMvDraw(void)
{
    mvdraw.EnableVblankHandler = 0;
    mvdraw.frd = 0;
}
