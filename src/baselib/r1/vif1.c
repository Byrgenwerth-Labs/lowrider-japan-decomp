// vif1.c -- the chain of packets that vector interface 1 draws a picture from, and the settings that every picture begins with
//
// There are two of everything: while one chain is being drawn, the other one is written. Vif1_order_id says which one that is.

#include "common.h"

StVif1Test tVifTest7 = {
    { SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD },
    SCE_GS_SET_TEST(0, 7, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 7, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_2
};
StVif1Test tVifTest6 = {
    { SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD },
    SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_2
};
StVif1Test tVifTest6dest = {
    { SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD },
    SCE_GS_SET_TEST(0, 6, 0, 0, 1, 0, 1, SCE_GS_ZGREATER), SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 6, 0, 0, 1, 0, 1, SCE_GS_ZGREATER), SCE_GS_TEST_2
};
StColdInitEnvLong tEnv = {
    { SCE_GIF_SET_TAG(17, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD },
    SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1,
    SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2,
    SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1,
    SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_2,
    SCE_GS_SET_TEXA(0, 1, 64), SCE_GS_TEXA,
    SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_1,
    SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_2,
    1, SCE_GS_COLCLAMP,
    SCE_GS_SET_ALPHA(0, 1, 0, 1, 50), SCE_GS_ALPHA_1,
    SCE_GS_SET_ALPHA(0, 1, 0, 1, 50), SCE_GS_ALPHA_2,
    SCE_GS_SET_PRMODECONT(1), SCE_GS_PRMODECONT,
    255L << 56, SCE_GS_FOG,
    SCE_GS_SET_FOGCOL(0, 0, 0), SCE_GS_FOGCOL,
    0, SCE_GS_PABE,
    0, SCE_GS_DTHE,
    0, SCE_GS_FBA_1,
    0, SCE_GS_FBA_2
};
StSetREG tTex11Linear = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1 };
StSetREG tTex12Linear = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2 };
StSetREG tTex11Nearest = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_TEX1(0, 0, 0, 1, 0, 0, 0), SCE_GS_TEX1_1 };
StSetREG tTex12Nearest = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_TEX1(0, 0, 0, 1, 0, 0, 0), SCE_GS_TEX1_2 };
StSetREG tTex1RepeatON = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1 };
StSetREG tTex1RepeatOFF = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_1 };
StSetREG tTex2RepeatON = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_2 };
StSetREG tTex2RepeatOFF = { { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD }, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_2 };
StVu1NormalLight tVifLtDefault[2] = {
    { { 0, 0, SCE_VIF1_SET_STCYCL(4, 4, 0), SCE_VIF1_SET_UNPACK(15, 12, 0x0C, 0) }, { { { 0.0f } }, { { 0.0f } }, { { 0.0f } } } },
    { { 0, 0, SCE_VIF1_SET_STCYCL(4, 4, 0), SCE_VIF1_SET_UNPACK(15, 12, 0x0C, 0) }, { { { 0.0f } }, { { 0.0f } }, { { 0.0f } } } }
};
int iGsLocalBuff[4] = { -1, -1, -1, -1 };
StVif1Setup tVif1Setup;
void *ptDefaultNlightData;
StVu1NormalLight *ptVif1_DefaultNlight;
QWdata qVIF1_Order[2][4104];
QWdata *qp_order;
int Vif1_order_id;
int entry_count;
StVu1Work tVu1DefSetup[2];
static QWdata DMA_defVu1Work[2][8];
static StMoveImage moveImage[2];

/*
================
Vif1_setDefCamera

Sets the matrix from the world to the camera for this picture
================
*/
void Vif1_setDefCamera(float (*camera)[4])
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    sceVu0CopyMatrix(setup->view.fmCamera, camera);
}

/*
================
Vif1_setDefScreen

Sets the matrix from the world to the screen for this picture
================
*/
void Vif1_setDefScreen(float (*screen)[4])
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    sceVu0CopyMatrix(setup->view.fmScreen, screen);
}

/*
================
Vif1_setDefClip

Sets the distance at which triangles in front of the camera are cut off. guess: clip_mask is a factor for the edges of the screen; GC_makeMatrix()
gives it `back_clip_val`.
================
*/
void Vif1_setDefClip(float zclip, float clip_mask)
{
    StVu1Work *setup;

    setup = &tVu1DefSetup[Vif1_order_id];
    setup->view.fvNearClip[0] = zclip;
    setup->view.fvNearClip[1] = clip_mask;
}

/*
================
Vif1_setDefProjection

Sets the matrix from the camera to the screen for this picture
================
*/
void Vif1_setDefProjection(StMatrix *pm)
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    sceVu0CopyMatrix(setup->view.fmProjection, (sceVu0FVECTOR *) pm);
}

/*
================
Vif1_setDefViewportv

Sets the size and the middle of the screen for this picture. vp has two vectors.
================
*/
void Vif1_setDefViewportv(StVector4 *vp)
{
    StVu1Work *setup;

    setup = &tVu1DefSetup[Vif1_order_id];
    sceVu0CopyVector(setup->view.fvViewport[0], &vp[0].x);
    sceVu0CopyVector(setup->view.fvViewport[1], &vp[1].x);
}

/*
================
Vif1_setDefFog

Sets the fog for this picture. vf comes from vuFogpara().
================
*/
void Vif1_setDefFog(StVector4 *vf)
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    sceVu0CopyVector(&setup->light.fog.x, &vf->x);
}

/*
================
Vif1_setDefNLight

Sets the parallel lights for this picture. They are also kept as a packet of their own, for models that go back to them after others.
================
*/
void Vif1_setDefNLight(StNormalLight *nlight, StVu1Pram *vu1_setting)
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    Vu1NLight_init((StVu1NLight *) &setup->light, nlight, vu1_setting->specular_rate);
    Vu1NLight_init(&tVifLtDefault[Vif1_order_id].light, nlight, vu1_setting->specular_rate);
    ptVif1_DefaultNlight = &tVifLtDefault[Vif1_order_id];
    ptDefaultNlightData = &tVifLtDefault[Vif1_order_id].light;
}

/*
================
Vif1_getDefNLight

Returns the packet with this picture's parallel lights
================
*/
StVu1NormalLight *Vif1_getDefNLight(void)
{
    return &tVifLtDefault[Vif1_order_id];
}

/*
================
Vif1_setDefPLight

Sets point light l_num, 0 or 1, for this picture
================
*/
void Vif1_setDefPLight(int l_num, StPointLight *light)
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    setup->light.plight[l_num] = *light;
}

/*
================
Vif1_setDefScale

Sets the scale of the models for this picture, a vector
================
*/
void Vif1_setDefScale(float *scale)
{
    StVu1Work *setup;    // our name

    setup = &tVu1DefSetup[Vif1_order_id];
    sceVu0CopyVector(setup->param.fvScale, scale);
}

/*
================
Vif1_setDefFunction

Sets what vector unit 1 does with the models of this picture: its function, and which bits of their primitives are changed to what
================
*/
void Vif1_setDefFunction(u_int call_func, u_int prim_mask, u_int prim_set)
{
    StVu1Work *setup;

    setup = &tVu1DefSetup[Vif1_order_id];
    setup->param.tFunction.func_id = call_func;
    setup->param.tFunction.mask = prim_mask;
    setup->param.tFunction.set_prim = prim_set;
}

/*
================
Vif1_createTexSwap

Allocates two pieces of the graphics synthesizer's memory for textures that are loaded while a picture is drawn. A size of 0 leaves one out.
================
*/
void Vif1_createTexSwap(int size, int size2)
{
    Vif1_freeTexSwap();
    if (size > 0) {
        iGsLocalBuff[0] = GsMem_alloc(size);
    }
    if (size2 > 0) {
        iGsLocalBuff[1] = GsMem_alloc(size2);
    }
    iGsLocalBuff[2] = -1;
    iGsLocalBuff[3] = -1;
}

/*
================
Vif1_freeTexSwap

Frees what Vif1_createTexSwap() allocated
================
*/
void Vif1_freeTexSwap(void)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        if (iGsLocalBuff[ii] > 0) {
            GsMem_free(iGsLocalBuff[ii]);
        }
        iGsLocalBuff[ii] = -1;
    }
}

/*
================
Vif1_exit

Gives back the memory for textures
================
*/
void Vif1_exit(void)
{
    Vif1_freeTexSwap();
}

/*
================
Vif1_init

Takes the settings from `tEnv`, allocates the memory for textures, empties the chain and loads the programs of vector unit 1
================
*/
void Vif1_init(int size, int size2)
{
    tVif1Setup.tex1 = tEnv.tex11;
    tVif1Setup.test1 = tEnv.test1;
    tVif1Setup.pabe = tEnv.pabe;
    tVif1Setup.texa = tEnv.texa;
    tVif1Setup.alpha1 = tEnv.alpha1;
    tVif1Setup.fog = tEnv.fog;
    tVif1Setup.fog_color = tEnv.fog_color;
    tVif1Setup.clamp = tEnv.clamp1;
    tVif1Setup.col_clamp = tEnv.col_clamp;
    Vif1_createTexSwap(size, size2);
    Vif1_order_id = 0;
    entry_count = 0;
    qp_order = qVIF1_Order[0];
    DMA_kickCH1(DMA_VU1UNIFY);
}

/*
================
Vif1_init2

Loads the programs of vector unit 1 again
================
*/
void Vif1_init2(void)
{
    DMA_kickCH1(DMA_VU1UNIFY);
}

/*
================
Vif1_draw

Ends the chain that has been written, sends it off, and begins the other one behind its two entries with the default settings
================
*/
void Vif1_draw(void)
{
    qp_order->ui32[0] = DMATAG_END;
    qp_order->ui32[1] = 0;
    qp_order->ul64[1] = 0;
    tEnv.tex11 = tVif1Setup.tex1;
    tEnv.test1 = tVif1Setup.test1;
    tEnv.pabe = tVif1Setup.pabe;
    tEnv.texa = tVif1Setup.texa;
    tEnv.alpha1 = tVif1Setup.alpha1;
    tEnv.fog = tVif1Setup.fog;
    tEnv.fog_color = tVif1Setup.fog_color;
    tEnv.clamp1 = tVif1Setup.clamp;
    tEnv.col_clamp = tVif1Setup.col_clamp;
    FlushCache(WRITEBACK_DCACHE);
    DMA_kickCH1(qVIF1_Order[Vif1_order_id]);
    entry_count = 0;
    Vif1_order_id ^= 1;
    qp_order = qVIF1_Order[Vif1_order_id];
    qp_order += 2;
    qp_order->ui32[0] = DMATAG_END;
    qp_order->ui32[1] = 0;
    qp_order->ul64[1] = 0;
}

/*
================
Vif1_setDefaultDma

Writes the first two entries of both chains: the default settings for vector unit 1, and `tEnv` for the graphics synthesizer
================
*/
void Vif1_setDefaultDma(void)
{
    StDmaEnv env[2];
    int ii;

    for (ii = 0; ii < 2; ii++) {
        DmaEnv_open(&env[ii], DMA_defVu1Work[ii]);
        DmaEnv_entryFunc(&env[ii], &tVu1DefSetup[ii], 38, DMAENV_UNPACK | DMAENV_REF, 0);
        DmaEnv_close(&env[ii]);
    }

    entry_count = 0;
    Vif1_order_id = 0;
    qp_order = qVIF1_Order[Vif1_order_id];
    Vif1_entryDmaCall(env[0].dmatag_buff);
    Vif1_entryRefDirect(&tEnv, 18);
    qp_order->ui32[0] = DMATAG_END;
    qp_order->ui32[1] = 0;
    qp_order->ul64[1] = 0;

    Vif1_order_id ^= 1;
    qp_order = qVIF1_Order[Vif1_order_id];
    Vif1_entryDmaCall(env[1].dmatag_buff);
    Vif1_entryRefDirect(&tEnv, 18);
    qp_order->ui32[0] = DMATAG_END;
    qp_order->ui32[1] = 0;
    qp_order->ul64[1] = 0;

    DmaEnv_destroy(&env[0]);
    DmaEnv_destroy(&env[1]);
}

/*
================
Vif1_entryDmaCall

Adds a chain of its own to the picture, which has to end with a return
================
*/
void Vif1_entryDmaCall(void *dma_tag)
{
    qp_order->ui32[0] = DMATAG_CALL;
    qp_order->ui32[1] = (u_int) dma_tag;
    qp_order->ul64[1] = 0;
    qp_order++;
    entry_count++;
}

/*
================
Vif1_entryDmaRef

Adds qsize quadwords of codes for vector interface 1 to the picture. They stay where they are.
================
*/
void Vif1_entryDmaRef(void *dma_tag, int qsize)
{
    qp_order->ui32[0] = qsize | DMATAG_REF;
    qp_order->ui32[1] = (u_int) dma_tag;
    qp_order->ul64[1] = 0;
    qp_order++;
    entry_count++;
}

/*
================
Vif1_entryRefDirect

Adds qsize quadwords for the graphics synthesizer to the picture. They stay where they are and are sent when everything in front of them is drawn.
================
*/
void Vif1_entryRefDirect(void *dma_data, int qsize)
{
    qp_order->ui32[0] = qsize | DMATAG_REF;
    qp_order->ui32[1] = (u_int) dma_data;
    qp_order->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
    qp_order->ui32[3] = SCE_VIF1_SET_DIRECT(qsize, 0);
    qp_order++;
    entry_count++;
}

/*
================
Vif1_entryObj3D

Adds a model to the picture
================
*/
void Vif1_entryObj3D(StObj3D *pObj)
{
    StEntryWork *pEntryWork;

    pEntryWork = pObj->pEntryWork[Vif1_order_id];
    Vif1_entryDmaCall(pEntryWork->dma_tag);
}

/*
================
Vif1_entryObj3Dshadow

Adds the shadow of a model to the picture
================
*/
void Vif1_entryObj3Dshadow(StObj3D *pObj)
{
    StEntryWork *pEntryWork;

    pEntryWork = pObj->pShadowEntryWork[Vif1_order_id];
    Vif1_entryDmaCall(pEntryWork->dma_tag);
}

/*
================
Vif1_entryObj3Dshadowmap

Adds a model to the picture in the form that a shadow map is made from
================
*/
void Vif1_entryObj3Dshadowmap(StObj3D *pObj)
{
    StEntryWork *pEntryWork;

    pEntryWork = pObj->pEntryWork[Vif1_order_id];
    Vif1_entryDmaCall(pEntryWork->shadowmap_dma_tag);
}

/*
================
Vif1_getTexBuff

Returns where piece id of the memory for textures begins, or -1
================
*/
int Vif1_getTexBuff(int id)
{
    return iGsLocalBuff[id];
}

/*
================
Vif1_forthStop

Stops the chain that is being sent, in the middle of it. The DMA controller has to stand still meanwhile.
================
*/
void Vif1_forthStop(void)
{
    *D_ENABLEW = 0x10000;
    *D1_CHCR = 0;
    *D_ENABLEW = 0;
    SYNC();
}

/*
================
Vif1_clearFB

Adds a packet to the picture that fills the screen with one colour. clear has to stay until the picture is drawn.
================
*/
void Vif1_clearFB(StClearFB *clear, int rr, int gg, int bb)
{
    u_long *giftag;    // our name

    sceGsSetDefClear(&clear->tClear, 0, -(pDefaultGC->fb.ww / 2), -(pDefaultGC->fb.hh / 2), pDefaultGC->fb.ww, pDefaultGC->fb.hh,
            rr, gg, bb, 32, 0x20000);
    giftag = (u_long *) &clear->giftag0;
    giftag[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, SCE_GIF_PACKED, 1);
    giftag[1] = SCE_GIF_PACKED_AD;
    Vif1_entryRefDirect(clear, 7);
}

/*
================
Vif1_copyFB2TriBuff

Adds a packet to the picture that copies the screen into the third buffer
================
*/
void Vif1_copyFB2TriBuff(void)
{
    int sbw = pDefaultGC->fb.ww / 64;
    int dbp = pDefaultGC->fb.buf_addr[2];

    Vif1_setMoveImage(&moveImage[pDefaultGC->fw.odd_even], Framework_getDispBuff(&pDefaultGC->fw), dbp, sbw, pDefaultGC->fb.pic_fmt,
            pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    Vif1_entryRefDirect(&moveImage[pDefaultGC->fw.odd_even], 5);
}

/*
================
Vif1_setMoveImage

Fills image with a packet that copies ww by hh pixels from one place of the graphics synthesizer's memory to another. Both pictures have the same width
and format.
================
*/
void Vif1_setMoveImage(StMoveImage *image, int sbp, int dbp, int dbw, int psm, int ww, int hh)
{
    u_long *giftag;    // our name

    giftag = (u_long *) &image->giftag0;
    giftag[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    giftag[1] = SCE_GIF_PACKED_AD;
    *(u_long *) &image->bitbltbuf = SCE_GS_SET_BITBLTBUF(sbp, dbw, psm, dbp, dbw, psm);
    image->bitbltbufaddr = SCE_GS_BITBLTBUF;
    *(u_long *) &image->trxpos = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
    image->trxposaddr = SCE_GS_TRXPOS;
    *(u_long *) &image->trxreg = SCE_GS_SET_TRXREG(ww, hh);
    image->trxregaddr = SCE_GS_TRXREG;
    *(u_long *) &image->trxdir = SCE_GS_SET_TRXDIR(2);
    image->trxdiraddr = SCE_GS_TRXDIR;
}

/*
================
Vif1_getEntry

Returns how many entries the picture has so far
================
*/
int Vif1_getEntry(void)
{
    return entry_count;
}

/*
================
Vif1_WindowSetupInit

Fills pWin with a packet that keeps what is drawn within a window, whose place is given from the middle of the screen. With ofs_flag the origin
stays where the whole screen has it, otherwise it moves to the middle of the window.
================
*/
void Vif1_WindowSetupInit(StWindowSetup *pWin, int xx, int yy, int ww, int hh, int ofs_flag)
{
    int sx;
    int sy;
    int fw;
    int fh;
    int even;
    u_long *giftag;    // our name

    even = pDefaultGC->fw.odd_even ? 0 : 8;
    giftag = (u_long *) &pWin->giftag;
    giftag[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    giftag[1] = SCE_GIF_PACKED_AD;
    pWin->ofsXY1_addr = SCE_GS_XYOFFSET_1;
    pWin->ofsXY2_addr = SCE_GS_XYOFFSET_2;
    pWin->scissor1_addr = SCE_GS_SCISSOR_1;
    pWin->scissor2_addr = SCE_GS_SCISSOR_2;
    fw = pDefaultGC->fb.ww >> 1;
    fh = pDefaultGC->fb.hh >> 1;
    sx = xx + fw;
    sy = yy + fh;
    pWin->scissor1 = pWin->scissor2 = SCE_GS_SET_SCISSOR(sx, (u_int) (sx + ww - 1), sy, sy + hh - 1);
    if (ofs_flag) {
        sx = 2048 - (xx + ww / 2) - fw;
        sy = 2048 - (yy + hh / 2) - fh;
    } else {
        sx = 2048 - fw;
        sy = 2048 - fh;
    }

    pWin->ofsXY1 = pWin->ofsXY2 = SCE_GS_SET_XYOFFSET(sx * 16, sy * 16 + even);
}

/*
================
Vif1_WindowEntry

Adds a window's packet to the picture
================
*/
void Vif1_WindowEntry(StWindowSetup *pWin)
{
    // BUG: hands over the address of the parameter, not the window's
    Vif1_entryRefDirect(&pWin, 5);

    return;
}

/*
================
Vif1_Tex1RepeatON

From here on textures of the first set of registers are repeated beyond their edges
================
*/
void Vif1_Tex1RepeatON(void)
{
    Vif1_entryRefDirect(&tTex1RepeatON, 2);
}

/*
================
Vif1_Tex1RepeatOFF

From here on textures of the first set of registers end with their edges
================
*/
void Vif1_Tex1RepeatOFF(void)
{
    Vif1_entryRefDirect(&tTex1RepeatOFF, 2);
}

/*
================
Vif1_Tex2RepeatON

Meant for the second set of registers, but sets the first
================
*/
void Vif1_Tex2RepeatON(void)
{
    Vif1_entryRefDirect(&tTex1RepeatON, 2);    // BUG: not tTex2RepeatON
}

/*
================
Vif1_Tex2RepeatOFF

Meant for the second set of registers, but sets the first
================
*/
void Vif1_Tex2RepeatOFF(void)
{
    Vif1_entryRefDirect(&tTex1RepeatOFF, 2);    // BUG: not tTex2RepeatOFF
}

/*
================
Vif1_Tex1LinearON

Meant to mix the colours of neighbouring points of a texture, but switches to the nearest point, as Vif1_Tex1LinearOFF() does
================
*/
void Vif1_Tex1LinearON(void)
{
    Vif1_entryRefDirect(&tTex11Nearest, 2);    // BUG: not tTex11Linear
}

/*
================
Vif1_Tex1LinearOFF

From here on a pixel takes the colour of the nearest point of a texture. For the first set of registers.
================
*/
void Vif1_Tex1LinearOFF(void)
{
    Vif1_entryRefDirect(&tTex11Nearest, 2);
}

/*
================
Vif1_Tex2LinearON

Meant for the second set of registers, but does the same as Vif1_Tex1LinearOFF()
================
*/
void Vif1_Tex2LinearON(void)
{
    Vif1_entryRefDirect(&tTex11Nearest, 2);    // BUG: not tTex12Linear
}

/*
================
Vif1_Tex2LinearOFF

Meant for the second set of registers, but does the same as Vif1_Tex1LinearOFF()
================
*/
void Vif1_Tex2LinearOFF(void)
{
    Vif1_entryRefDirect(&tTex11Nearest, 2);    // BUG: not tTex12Nearest
}

/*
================
Vif1_entryTest7

From here on a pixel is drawn when its depth is not behind what is there. ATST is 7, but the test of alpha is off.
================
*/
void Vif1_entryTest7(void)
{
    Vif1_entryRefDirect(&tVifTest7, 3);
}

/*
================
Vif1_entryTest6

The same with ATST at 6. guess: they were made for a test that is switched on elsewhere.
================
*/
void Vif1_entryTest6(void)
{
    Vif1_entryRefDirect(&tVifTest6, 3);
}

/*
================
Vif1_entryTest6dest

From here on a pixel is drawn only where the screen has alpha 0, and when it is in front of what is there
================
*/
void Vif1_entryTest6dest(void)
{
    Vif1_entryRefDirect(&tVifTest6dest, 3);
}

/*
================
Vif1_debEnvDisp

Empty in this release
================
*/
void Vif1_debEnvDisp(void)
{
}
