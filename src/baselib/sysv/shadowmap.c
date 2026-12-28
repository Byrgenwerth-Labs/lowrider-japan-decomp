// shadowmap.c -- shadow maps: rendering an object into a texture from the light's view and projecting it onto the scene

#include "common.h"
#include "baselib/util/quaternion.h"

static const StVector4 ydir = { 0.0f, 1.0f, 0.0f, 0.0f };
static StIVector4 forthprim_clear = { 0, 2040, 0, 0 };
static StIVector4 forthprim_smmake = { 12, 0, 0, 0 };
static StIVector4 forthprim_smdraw = { 13, 0, 88, 0 };
static StIVector4 forthprim_smdraw_scissor = { 14, 0, 88, 0 };

/*
================
ShadowMap_init

Sets up the GS environments and double-buffered DMA packets for a shadow map of 512 by 512 pixels.
Returns 1 on success, or 0 if allocation fails. mode is unused.
================
*/
int ShadowMap_init(StShadowMapObj *smo, int mode)
{
    int ii;

    {
        StShadowMapMakeEnv *menv = &smo->menv;    // our name

        sceGsSetDefDrawEnv(&menv->draw, SCE_GS_PSMCT16, 512, 512, 0, 0);
        menv->draw.frame1.FBP = iGsLocalBuff[0] >> 5;
        menv->draw.prmodecont.AC = 1;
        menv->draw2 = menv->draw;
        menv->draw2.prmodecont.AC = 0;

        sceGsSetDefClear(&menv->clear, 0, 2048 - 256, 2048 - 256, 512, 512, 0, 0, 0, 0, 0);

        menv->giftag.NLOOP = 22;
        menv->giftag.EOP = 1;
        menv->giftag.PRE = 0;
        menv->giftag.FLG = SCE_GIF_PACKED;
        menv->giftag.NREG = 1;
        menv->giftag.REGS0 = SCE_GIF_PACKED_AD;
    }
    {
        StShadowMapDrawEnv *denv = &smo->denv;    // our name

        sceGsSetDefTexEnv(&denv->tex, 1, iGsLocalBuff[0], 8, SCE_GS_PSMCT16, 9, 9, 0, 0, 0, 0, 1);
        sceGsSetDefAlphaEnv(&denv->alpha, 0);

        denv->alpha.alpha1.A = 2;
        denv->alpha.alpha1.B = 0;
        denv->alpha.alpha1.C = 0;
        denv->alpha.alpha1.D = 1;

        denv->alpha.texa.TA0 = 0;
        denv->alpha.texa.AEM = 1;
        denv->alpha.texa.TA1 = 0x80;

        denv->giftag.NLOOP = 8;
        denv->giftag.EOP = 1;
        denv->giftag.PRE = 0;
        denv->giftag.FLG = SCE_GIF_PACKED;
        denv->giftag.NREG = 1;
        denv->giftag.REGS0 = SCE_GIF_PACKED_AD;
    }

    for (ii = 0; ii < 2; ii++) {
        {
            StDmaEnv *dmap = ptrSprRam;
            StShadowMapWork1 *smw;    // our name

            smo->make[ii] = Qalloc(sizeof(StShadowMapWork1) + sizeof(QWdata) * 4);
            if (!smo->make[ii]) {
                return 0;
            }
            smw = smo->make[ii];
            smw->dmatag = (QWdata *) (smw + 1);
            glViewportv(smw->viewport, 512.0f, 512.0f, 16777215.0f, 2048.0f, 2048.0f);
            DmaEnv_open(dmap, smw->dmatag);
            DmaEnv_entry(dmap, &smo->menv, 23, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
            DmaEnv_entryFunc(dmap, &smw->projection, 6, DMAENV_UNPACK | DMAENV_REF, 37);
            DmaEnv_entryFunc(dmap, &forthprim_smmake, 1, DMAENV_UNPACK | DMAENV_REF, 36);
            DmaEnv_close(dmap);
        }

        {
            StDmaEnv *dmap = ptrSprRam;
            StShadowMapWork2 *smw;    // our name

            smo->draw[ii] = Qalloc(sizeof(StShadowMapWork2) + sizeof(QWdata) * 5);
            if (!smo->draw[ii]) {
                return 0;
            }
            smw = smo->draw[ii];
            smw->dmatag = (QWdata *) (smw + 1);
            DmaEnv_open(dmap, smw->dmatag);
            smw->oldenv.giftag.NLOOP = 8;
            smw->oldenv.giftag.EOP = 1;
            smw->oldenv.giftag.PRE = 0;
            smw->oldenv.giftag.FLG = SCE_GIF_PACKED;
            smw->oldenv.giftag.NREG = 1;
            smw->oldenv.giftag.REGS0 = SCE_GIF_PACKED_AD;
            DmaEnv_entry(dmap, &smw->oldenv, 9, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
            DmaEnv_entryFunc(dmap, &forthprim_smdraw_scissor, 1, DMAENV_UNPACK | DMAENV_REF, 36);
            DmaEnv_entry(dmap, envPRMODECONT_0, 2, DMAENV_DIRECT | DMAENV_REF);
            DmaEnv_entry(dmap, &smo->denv, 9, DMAENV_DIRECT | DMAENV_REF);
            DmaEnv_close(dmap);
        }

        {
            StDmaEnv *dmap = ptrSprRam;
            StShadowMapWork3 *smw;    // our name

            smo->end[ii] = Qalloc(sizeof(StShadowMapWork3) + sizeof(QWdata) * 3);
            if (!smo->end[ii]) {
                return 0;
            }
            smw = smo->end[ii];
            smw->dmatag = (QWdata *) (smw + 1);
            DmaEnv_open(dmap, smw->dmatag);
            DmaEnv_entry(dmap, envPRMODECONT_1, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
            DmaEnv_entryFunc(dmap, &forthprim_clear, 1, DMAENV_UNPACK | DMAENV_REF, 36);
            DmaEnv_close(dmap);
        }
    }

    return 1;
}

/*
================
ShadowMap_make

Builds the light-space orthographic projection and six view-clipping planes around pos,
then queues the DMA packet that starts rendering into the shadow map
================
*/
void ShadowMap_make(StShadowMapObj *smo, StVector4 lnormal, StVector4 pos, float r, float farclip)
{
    StShadowMapWork1 *smw;
    StQuat camrot;
    StMatrix m;
    StMatrix wm;
    StVector4 *xd;
    StVector4 *yd;
    StVector4 *zd;
    StVector4 *w;
    StVector4 wkv;
    float ip;    // our name

    smw = smo->make[Vif1_order_id];
    sceVu0Normalize(&lnormal.x, &lnormal.x);

    glOrtho(&smw->projection, -r, r, r, -r, 1.0f, 65536.0f);

    xd = (StVector4 *) &m.m00;
    yd = (StVector4 *) &m.m04;
    zd = (StVector4 *) &m.m08;
    w = (StVector4 *) &m.m12;

    sceVu0CopyVector(&zd->x, &lnormal.x);
    sceVu0Normalize(&yd->x, (float *) &ydir);

    ip = sceVu0InnerProduct(&yd->x, &zd->x);
    if (fabs(ip) < 0.99999f) {
        sceVu0OuterProduct(&xd->x, &yd->x, &zd->x);
    } else {
        StVector4 newydir = { -zd->y, 0.0f, 0.0f, 0.0f };

        sceVu0OuterProduct(&xd->x, &newydir.x, &zd->x);
    }
    sceVu0Normalize(&xd->x, &xd->x);
    sceVu0OuterProduct(&yd->x, &zd->x, &xd->x);
    *w = (StVector4) { 0.0f, 0.0f, 0.0f, 1.0f };

    camrot = qtFromMatrix(m);

    sceVu0TransposeMatrix((sceVu0FVECTOR *) &wm, (sceVu0FVECTOR *) &m);
    sceVu0ApplyMatrix(&wkv.x, (sceVu0FVECTOR *) &wm, &pos.x);
    wm.m12 = -wkv.x;
    wm.m13 = -wkv.y;
    wm.m14 = -wkv.z;
    sceVu0MulMatrix((sceVu0FVECTOR *) &smw->projection, (sceVu0FVECTOR *) &smw->projection, (sceVu0FVECTOR *) &wm);

    {
        StVector4 rightside = qtRotateVector(camrot, (StVector4) { 1.0f, 0.0f, 0.0f, 0.0f });      // our name
        StVector4 leftside = qtRotateVector(camrot, (StVector4) { -1.0f, 0.0f, 0.0f, 0.0f });      // our name
        StVector4 upside = qtRotateVector(camrot, (StVector4) { 0.0f, -1.0f, 0.0f, 0.0f });        // our name
        StVector4 downside = qtRotateVector(camrot, (StVector4) { 0.0f, 1.0f, 0.0f, 0.0f });       // our name
        StVector4 backside = qtRotateVector(camrot, (StVector4) { 0.0f, 0.0f, -1.0f, 0.0f });      // our name
        StVector4 frontside = qtRotateVector(camrot, (StVector4) { 0.0f, 0.0f, 1.0f, 0.0f });      // our name

        StVector4 rightpos = qtRotateVector(camrot, (StVector4) { r, 0.0f, 0.0f, 0.0f });          // our name
        StVector4 leftpos = qtRotateVector(camrot, (StVector4) { -r, 0.0f, 0.0f, 0.0f });          // our name
        StVector4 uppos = qtRotateVector(camrot, (StVector4) { 0.0f, -r, 0.0f, 0.0f });            // our name
        StVector4 downpos = qtRotateVector(camrot, (StVector4) { 0.0f, r, 0.0f, 0.0f });           // our name
        StVector4 backpos = qtRotateVector(camrot, (StVector4) { 0.0f, 0.0f, -r, 0.0f });          // our name
        StVector4 frontpos = qtRotateVector(camrot, (StVector4) { 0.0f, 0.0f, farclip, 0.0f });    // our name

        sceVu0AddVector(&rightpos.x, &rightpos.x, &pos.x);
        sceVu0AddVector(&leftpos.x, &leftpos.x, &pos.x);
        sceVu0AddVector(&uppos.x, &uppos.x, &pos.x);
        sceVu0AddVector(&downpos.x, &downpos.x, &pos.x);
        sceVu0AddVector(&backpos.x, &backpos.x, &pos.x);
        sceVu0AddVector(&frontpos.x, &frontpos.x, &pos.x);

        rightside.w = -(rightside.x * rightpos.x + rightside.y * rightpos.y + rightside.z * rightpos.z);
        leftside.w = -(leftside.x * leftpos.x + leftside.y * leftpos.y + leftside.z * leftpos.z);
        upside.w = -(upside.x * uppos.x + upside.y * uppos.y + upside.z * uppos.z);
        downside.w = -(downside.x * downpos.x + downside.y * downpos.y + downside.z * downpos.z);
        backside.w = -(backside.x * backpos.x + backside.y * backpos.y + backside.z * backpos.z);
        frontside.w = -(frontside.x * frontpos.x + frontside.y * frontpos.y + frontside.z * frontpos.z);

        smo->viewclip.n = 0;
        smo->viewclip.plane[smo->viewclip.n++] = backside;
        smo->viewclip.plane[smo->viewclip.n++] = frontside;

        smo->viewclip.plane[smo->viewclip.n++] = rightside;
        smo->viewclip.plane[smo->viewclip.n++] = leftside;
        smo->viewclip.plane[smo->viewclip.n++] = upside;
        smo->viewclip.plane[smo->viewclip.n++] = downside;
    }

    Vif1_entryDmaCall(smw->dmatag);
}

/*
================
ShadowMap_draw

Restores the active framebuffer's draw environment and queues the DMA packet that projects the shadow map onto the scene
================
*/
void ShadowMap_draw(StShadowMapObj *smo, StFramework *fw)
{
    StShadowMapWork2 *smw;

    smw = smo->draw[Vif1_order_id];
    if (fw->odd_even) {
        smw->oldenv.draw = fw->sceDB.draw01;
    } else {
        smw->oldenv.draw = fw->sceDB.draw11;
    }
    Vif1_entryDmaCall(smw->dmatag);
}

/*
================
ShadowMap_end

Queues the DMA packet that restores normal drawing state after shadow-map projection
================
*/
void ShadowMap_end(StShadowMapObj *smo)
{
    StShadowMapWork3 *smw;

    smw = smo->end[Vif1_order_id];
    Vif1_entryDmaCall(smw->dmatag);
}

/*
================
ShadowMap_destroy

Frees the double-buffered work areas allocated by ShadowMap_init()
================
*/
void ShadowMap_destroy(StShadowMapObj *smo)
{
    int ii;

    for (ii = 0; ii < 2; ii++) {
        Qfree(smo->make[ii]);
        smo->make[ii] = NULL;
        Qfree(smo->draw[ii]);
        smo->draw[ii] = NULL;
        Qfree(smo->end[ii]);
        smo->end[ii] = NULL;
    }
}
