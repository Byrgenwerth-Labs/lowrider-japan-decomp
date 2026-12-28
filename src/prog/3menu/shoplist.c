// shoplist.c -- the list of shops, which the options show with square: eight pictures that scroll up one below the other, with music.

#include "common.h"

static void MoveScrollY(void);
static void shoplist_jop(void);

void (*shoplist_jump[])() = { cmn_fadein_wait, shoplist_jop, cmn_fadeout_wait };
static StSL tSL;

/*
================
shoplist_init

Loads the pictures and begins below the screen
================
*/
void shoplist_init(void)
{
    Image_addPackedMPic(kFN_MPIC_SHOPLIST_P64, 38, 0, 0);
    tSL.page = 0;
    tSL.yy = 112;
}

/*
================
shoplist_end
================
*/
void shoplist_end(void)
{
    Image_deleteGroup(38);
}

/*
================
shoplist_disp

Draws the picture that scrolls and the next one below it. The seventh and the eighth, 6 and 7, are 128 lines high and stop at -32.
================
*/
void shoplist_disp(void)
{
    StSprite *spr;
    int hh;
    int yy;

    spr = CmnSprt_get();
    Sprite_initEz(spr, 38, tSL.page, 0);
    yy = tSL.yy;
    switch (tSL.page) {
    case 6:
        hh = 256;
        break;
    case 7:
        if (yy < -32) {
            yy = -32;
        }
        hh = 128;
        break;
    default:
        hh = 512;
        break;
    }
    Sprite_setRect(spr, -128, yy, 256, hh);
    Sprite_entry(spr);

    if (tSL.page + 1 < 8) {
        yy = tSL.yy + 256;
        if (tSL.page == 6) {
            if (yy < -32) {
                yy = -32;
            }
            hh = 128;
        } else {
            hh = tSL.page == 5 ? 256 : 512;
        }
        spr = CmnSprt_get();
        Sprite_initEz(spr, 38, tSL.page + 1, 0);
        Sprite_setRect(spr, -128, yy, 256, hh);
        Sprite_entry(spr);
    }
}

/*
================
MoveScrollY
================
*/
static void MoveScrollY(void)
{
    tSL.yy--;
}

/*
================
shoplist_jop

Scrolls by one line in every other frame. It ends when the last picture stands still and the music is over, or with a button.
================
*/
static void shoplist_jop(void)
{
    tSubWork.timer[0]++;
    if (pDefaultGC->fw.counter & 1) {
        if (tSL.page == 7) {
            if (tSL.yy >= -31) {
                MoveScrollY();
            } else if (IsPlayendSndStream()) {
                PauseSndStream();
                cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_CONFIG);
                return;
            }
        } else {
            MoveScrollY();
        }
    }
    if (trg1 & (SCE_PADRup | SCE_PADRright | SCE_PADRdown)) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_CONFIG);
        return;
    }
    if (tSL.yy < -368) {
        if (tSL.page != 7) {
            tSL.page++;
            tSL.yy = -113;
        }
    }
}

/*
================
Md_shoplist

The mode kMD_SHOPLIST. It waits for half a second without a picture before and after.
================
*/
void Md_shoplist(void)
{
    int mode;

    mode = tOrder.main_mode;
    SubModeWorkInit();
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 0, 0);
    shoplist_init();
    {
        int ii = 30;

        while (ii-- > 0) {
            sceGsSyncV(0);
        }
    }
    OpenPlayWaitSndStream(0x3F0C);
    sceGsSyncV(0);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        CmnSprt_frame_init();
        (*shoplist_jump[tOrder.sub_mode])();
        shoplist_disp();
        Event();
        GC_frameEnd(pDefaultGC);
    }

    shoplist_end();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    CloseAllSnd();
    {
        int ii = 30;

        while (ii-- > 0) {
            sceGsSyncV(0);
        }
    }
}
