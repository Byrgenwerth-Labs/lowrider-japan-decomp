// fade.c -- full-screen fades to and from black or white

#include "common.h"

static void fade_setVal(StFadeEv *eve);
static void newFadeEnv(StFadeEv *eve);
static void FadeEntryVif1(StFadeEv *eve);
static void EvFadeDestroy(StFadeEv *eve);
static void EvFadeOutDestroy(StFadeEv *eve);
static void EvFadeIn(StFadeEv *eve);
static void EvFadeOut(StFadeEv *eve);
static void EvWhiteOut(StFadeEv *eve);
static void EvWhiteIn(StFadeEv *eve);
StFadeEv *pRootFadeEv = NULL;
static int fade_fid = 0;
static QWdata systemFadeEnv[2][13];

StSysFade tSysFade;

StFadeEv *ptSystemFadeEvent;

/*
================
Fade_systemInit

Clears the active fade list and resets the system fade state
================
*/
void Fade_systemInit(void)
{
    pRootFadeEv = NULL;
    tSysFade.IsWhiteOut = 0;
    tSysFade.IsWhiteFading = 0;
    tSysFade.IsBlackOut = 0;
    tSysFade.IsBlackFading = 0;
    tSysFade.bright = 32;
}

/*
================
fade_setVal

Updates the current frame's blend register and quad colour for a fade event.
Black fades dim the picture through a fixed alpha factor, while white fades add a grey level over it.
================
*/
static void fade_setVal(StFadeEv *eve)
{
    int rgba;
    QWdata *qpEnv;
    int *iFadePrim;

    iFadePrim = (int *) &eve->pMem[fade_fid][7];
    qpEnv = &eve->pMem[fade_fid][5];

    if (eve->black_out) {
        qpEnv->ul64[0] = SCE_GS_SET_ALPHA(1, 2, 2, 2, eve->val);
        rgba = 0x7F808080;
    } else {
        qpEnv->ul64[0] = SCE_GS_SET_ALPHA(1, 2, 0, 0, 0);
        rgba = eve->val | ((eve->val << 16) | (eve->val << 8)) | 0x7F000000;
    }

    iFadePrim[4] = rgba;
    iFadePrim[8] = rgba;
    iFadePrim[12] = rgba;
    iFadePrim[16] = rgba;
}

/*
================
newFadeEnv

Builds the double-buffered VIF1 packet and full-screen quad for a fade event.
System fades reuse a static buffer; other fades allocate their own pair of buffers.
================
*/
static void newFadeEnv(StFadeEv *eve)
{
    int ww = pDefaultGC->fb.ww >> 1;
    int hh = pDefaultGC->fb.hh >> 1;
    int *iFadePrim;
    int ii;
    QWdata *qpDma;
    QWdata *qpEnv;

    eve->next = NULL;

    for (ii = 0; ii < 2; ii++) {
        if (eve->system_fade) {
            eve->pMem[ii] = systemFadeEnv[ii];
        } else {
            eve->pMem[ii] = Malloc(sizeof(QWdata) * 13);
        }
        if (!eve->pMem[ii]) {
            return;
        }

        qpDma = eve->pMem[ii];
        qpEnv = &eve->pMem[ii][3];
        iFadePrim = (int *) &eve->pMem[ii][7];

        qpDma->ui32[0] = 0x30000004;
        qpDma->ui32[1] = (u_int) qpEnv;
        qpDma->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qpDma->ui32[3] = SCE_VIF1_SET_DIRECT(4, 0);
        qpDma++;

        qpDma->ui32[0] = 0x30000005;
        qpDma->ui32[1] = (u_int) iFadePrim;
        qpDma->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qpDma->ui32[3] = SCE_VIF1_SET_DIRECT(5, 0);
        qpDma++;

        qpDma->ui32[0] = DMATAG_RET;
        qpDma->ui32[1] = 0;
        qpDma->ul64[1] = 0;

        qpEnv->ul64[0] = SCE_GIF_SET_TAG(3, 1, 0, 0, SCE_GIF_PACKED, 1);
        qpEnv->ul64[1] = SCE_GIF_PACKED_AD;
        qpEnv++;

        qpEnv->ul64[0] = SCE_GS_SET_PRMODECONT(1);
        qpEnv->ul64[1] = SCE_GS_PRMODECONT;
        qpEnv++;

        qpEnv->ul64[0] = SCE_GS_SET_ALPHA(1, 0, 0, 1, 0);
        qpEnv->ul64[1] = SCE_GS_ALPHA_1;
        qpEnv++;

        qpEnv->ul64[0] = SCE_GS_SET_PRIM(4, 1, 0, 0, 1, 0, 0, 0, 0);
        qpEnv->ul64[1] = SCE_GS_PRIM;

        iFadePrim[0] = 0x8004;
        iFadePrim[1] = 0x242F4000;
        iFadePrim[2] = 0x51;
        iFadePrim[3] = 0;

        iFadePrim[6] = ((2048 - ww) << 4) | ((2048 - hh) << 20);
        iFadePrim[7] = 0x010007C8;
        iFadePrim[10] = ((2048 + ww) << 4) | ((2048 - hh) << 20);
        iFadePrim[11] = 0x010007C8;
        iFadePrim[14] = ((2048 - ww) << 4) | ((2048 + hh) << 20);
        iFadePrim[15] = 0x010007C8;
        iFadePrim[18] = ((2048 + ww) << 4) | ((2048 + hh) << 20);
        iFadePrim[19] = 0x010007C8;
    }

    fade_setVal(eve);
}

/*
================
FadeEntryVif1

Adds a fade event to the list drawn on this frame
================
*/
static void FadeEntryVif1(StFadeEv *eve)
{
    eve->next = pRootFadeEv;
    pRootFadeEv = eve;
}

/*
================
EvFadeDestroy

Frees a non-system fade's packet buffers and ends the event
================
*/
static void EvFadeDestroy(StFadeEv *eve)
{
    if (!eve->system_fade) {
        Free(eve->pMem[0]);
        Free(eve->pMem[1]);
    }
    eve->eve.flag = 0;
}

/*
================
EvFadeOutDestroy

Ends a fade-out event, freeing its packet buffers or marking the screen blacked out for a system fade
================
*/
static void EvFadeOutDestroy(StFadeEv *eve)
{
    if (!eve->system_fade) {
        Free(eve->pMem[0]);
        Free(eve->pMem[1]);
    } else {
        tSysFade.IsBlackOut = 1;
        tSysFade.IsBlackFading = 0;
    }
    eve->eve.flag = 0;
}

/*
================
EvFadeIn

Steps a fade-in from black towards full brightness, retiring the event once the screen is fully visible
================
*/
static void EvFadeIn(StFadeEv *eve)
{
    eve->val += eve->fade_spd;
    if (eve->val > 128) {
        eve->val = 128;
    }
    if (eve->val == 128) {
        eve->eve.exe = EvFadeDestroy;
        if (eve->system_fade) {
            tSysFade.IsBlackFading = 0;
        }
        return;
    }

    if (eve->system_fade) {
        tSysFade.bright = eve->val;
        tSysFade.IsBlackOut = 0;
        tSysFade.IsBlackFading = 1;
    } else {
        FadeEntryVif1(eve);
    }

    fade_setVal(eve);
}

/*
================
EvFadeOut

Steps a fade-out towards black, retiring the event once its brightness drops below zero
================
*/
static void EvFadeOut(StFadeEv *eve)
{
    eve->val -= eve->fade_spd;
    if (eve->val < 0) {
        if (eve->val < eve->fade_spd * 2) {
            eve->eve.exe = EvFadeOutDestroy;
        }
        return;
    }

    if (eve->system_fade) {
        tSysFade.IsBlackFading = 1;
        tSysFade.bright = eve->val;
    } else {
        FadeEntryVif1(eve);
    }

    fade_setVal(eve);
}

/*
================
EvWhiteOut

Steps a fade-out towards white, retiring the event once the screen is completely white
================
*/
static void EvWhiteOut(StFadeEv *eve)
{
    eve->val += eve->fade_spd;
    if (eve->val > 255) {
        eve->val = 255;
    }
    if (eve->val == 255) {
        eve->eve.exe = EvFadeDestroy;
        if (eve->system_fade) {
            tSysFade.IsWhiteFading = 0;
            tSysFade.IsWhiteOut = 1;
        }
        return;
    }

    if (eve->system_fade) {
        tSysFade.IsWhiteFading = 1;
        tSysFade.bright = eve->val;
    } else {
        FadeEntryVif1(eve);
    }

    fade_setVal(eve);
}

/*
================
EvWhiteIn

Steps a fade-in from white back to the normal picture, retiring the event once the overlay clears
================
*/
static void EvWhiteIn(StFadeEv *eve)
{
    eve->val -= eve->fade_spd;
    if (eve->val < 0) {
        eve->val = 0;
    }
    if (eve->val == 0) {
        eve->eve.exe = EvFadeDestroy;
        tSysFade.IsWhiteFading = 0;
        return;
    }

    if (eve->system_fade) {
        tSysFade.IsWhiteOut = 0;
        tSysFade.IsWhiteFading = 1;
        tSysFade.bright = eve->val;
    } else {
        FadeEntryVif1(eve);
    }

    fade_setVal(eve);
}

/*
================
Fade_ReqFadeIn

Starts a fade-in from black at the given speed per frame, returning the new fade event.
When is_sys is non-zero, it drives the global system fade state.
================
*/
StFadeEv *Fade_ReqFadeIn(int spd, int is_sys)
{
    StFadeEv *eve;

    // guess: which member was asked, and what followed
    if (tSysFade.IsBlackFading) {
        // nothing under this test in the release
    }

    eve = (StFadeEv *) Event_request(sizeof(StFadeEv), EvFadeIn, 0x8000);
    eve->system_fade = is_sys;
    if (is_sys) {
        ptSystemFadeEvent = eve;
        tSysFade.IsWhiteOut = 0;
        tSysFade.IsWhiteFading = 0;
        tSysFade.IsBlackOut = 1;
        tSysFade.IsBlackFading = 1;
        tSysFade.bright = 0;
    }

    eve->fade_spd = spd;
    eve->val = 0;
    eve->black_out = 1;
    newFadeEnv(eve);
    return eve;
}

/*
================
Fade_ReqFadeOut

Starts a fade-out to black at the given speed per frame, returning the new fade event.
When is_sys is non-zero, it drives the global system fade state.
================
*/
StFadeEv *Fade_ReqFadeOut(int spd, int is_sys)
{
    StFadeEv *eve;

    eve = (StFadeEv *) Event_request(sizeof(StFadeEv), EvFadeOut, 0x8000);
    eve->system_fade = is_sys;
    if (is_sys) {
        ptSystemFadeEvent = eve;
        tSysFade.IsWhiteOut = 0;
        tSysFade.IsWhiteFading = 0;
        tSysFade.IsBlackOut = 0;
        tSysFade.IsBlackFading = 1;
        tSysFade.bright = 128;
    }

    eve->fade_spd = spd;
    eve->val = 128;
    eve->black_out = 1;
    newFadeEnv(eve);
    return eve;
}

/*
================
Fade_ReqWhiteIn

Starts a fade-in from white at the given speed per frame, returning the new fade event.
When is_sys is non-zero, it drives the global system fade state.
================
*/
StFadeEv *Fade_ReqWhiteIn(int spd, int is_sys)
{
    StFadeEv *eve;

    eve = (StFadeEv *) Event_request(sizeof(StFadeEv), EvWhiteIn, 0x8000);
    eve->system_fade = is_sys;
    if (eve->system_fade) {
        ptSystemFadeEvent = eve;
        tSysFade.IsWhiteOut = 1;
        tSysFade.IsWhiteFading = 1;
        tSysFade.IsBlackOut = 0;
        tSysFade.IsBlackFading = 0;
        tSysFade.bright = 255;
    }

    eve->fade_spd = spd;
    eve->val = 255;
    eve->black_out = 0;
    newFadeEnv(eve);
    return eve;
}

/*
================
Fade_ReqWhiteOut

Starts a fade-out to white at the given speed per frame, returning the new fade event.
When is_sys is non-zero, it drives the global system fade state.
================
*/
StFadeEv *Fade_ReqWhiteOut(int spd, int is_sys)
{
    StFadeEv *eve;

    eve = (StFadeEv *) Event_request(sizeof(StFadeEv), EvWhiteOut, 0x8000);
    eve->system_fade = is_sys;
    eve->fade_spd = spd;
    if (eve->system_fade) {
        ptSystemFadeEvent = eve;
        tSysFade.IsWhiteOut = 0;
        tSysFade.IsWhiteFading = 1;
        tSysFade.IsBlackOut = 0;
        tSysFade.IsBlackFading = 0;
        tSysFade.bright = 0;
    }

    eve->val = 0;
    eve->black_out = 0;
    newFadeEnv(eve);
    return eve;
}

/*
================
Fade_isSystemFading

Returns non-zero while a system fade is in progress or the screen is held blacked out.
IsWhiteFading is asked twice, and IsWhiteOut, which Fade_DrawVif1() asks as well, not at all.
================
*/
int Fade_isSystemFading(void)
{
    return (tSysFade.IsWhiteFading | tSysFade.IsBlackOut) | (tSysFade.IsWhiteFading | tSysFade.IsBlackFading);
}

/*
================
Fade_DrawVif1

Queues the current frame's active fade overlays and system fade for VIF1 drawing, then flips the double-buffer index
================
*/
void Fade_DrawVif1(void)
{
    StFadeEv *pOya;

    pOya = pRootFadeEv;
    while (pOya) {
        Vif1_entryDmaCall(pOya->pMem[fade_fid]);
        pOya = pOya->next;
    }
    pRootFadeEv = NULL;

    if ((tSysFade.IsBlackOut | tSysFade.IsWhiteOut) | (tSysFade.IsWhiteFading | tSysFade.IsBlackFading)) {
        Vif1_entryDmaCall(systemFadeEnv[fade_fid]);
    }
    fade_fid ^= 1;
}

/*
================
IsEndFadeOut

Returns non-zero when the screen is held blacked out, such as after a system fade-out finishes
================
*/
int IsEndFadeOut(void)
{
    return tSysFade.IsBlackOut;
}
