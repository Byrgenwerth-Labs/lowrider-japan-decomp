// mmenu.c -- the menu of the arcade: which game, then one or two players. A photograph of the game slides in at the bottom.

#include "common.h"

extern char tmpname[128];
static void arcade_mmenu_job(void);

void (*arcade_mmenu_jump[])() = { cmn_fadein_wait, arcade_mmenu_job, cmn_fadeout_wait };
static int is_fadein;
static int menu_mode;
static int game_sel;
static int game_sel_timer;
static int pp_sel;
static int pp_sel_timer;
static int photo_timer;
static int photo_new;
static int photo_old;

/*
================
arcade_mmenu_init
================
*/
void arcade_mmenu_init(void)
{
    menu_mode = 0;
    game_sel = 0;
    game_sel_timer = 0;
    pp_sel = 0;
    pp_sel_timer = 0;
    photo_timer = -1;
    photo_old = 0;
    photo_new = -1;
}

StUV uv_arcade[] = {
    { 0, 0, 256, 32 },
    { 0, 32, 256, 32 },
    { 0, 64, 256, 32 },
    { 0, 96, 256, 32 },
    { 0, 128, 256, 64 },
    { 0, 192, 256, 32 },
    { 0, 224, 256, 32 }
};

/*
================
setUVX

Gives a sprite the part `idx` of the picture, a row of uv_arcade[], and puts it at (xx, yy) in its own size
================
*/
void setUVX(StSprite *spr, int idx, int xx, int yy)
{
    Sprite_setUV(spr, uv_arcade[idx].xx, uv_arcade[idx].yy, uv_arcade[idx].xx + uv_arcade[idx].ww - 1, uv_arcade[idx].yy + uv_arcade[idx].hh - 1);
    Sprite_setRect(spr, xx, yy, uv_arcade[idx].ww, uv_arcade[idx].hh);
}

/*
================
arcade_mmenu_disp

Draws the menu. The words fan out while their timer runs from 0 to 20. R3 on the first pad saves the screen to a file.
================
*/
void arcade_mmenu_disp(void)
{
    StSprite *spr;
    int vv;
    int aa;
    int sel_max;
    int ii;

    if (trg1 & 0x0400) {
        if (!fbsave_isWork()) {
            sprintf(tmpname, "fbtest");
            printf("%s", tmpname);
            fbsave_start(tmpname, 0);
        }
    }

    spr = CmnSprt_get();
    Sprite_initEz(spr, 64, 0, 0);
    setUVX(spr, 4, -256, -108);
    Sprite_setRGBA(spr, 128, 128, 128, 128);
    Sprite_setZ(spr, 0xFFFFCF);
    Sprite_entry(spr);

    sel_max = tTitleSaveGame.golden_clear ? 4 : 3;
    for (ii = 0; ii < sel_max; ii++) {
        if (is_fadein) {
            break;
        }
        spr = CmnSprt_get();
        Sprite_initEz(spr, 64, 0, 2);
        vv = game_sel_timer;
        setUVX(spr, ii, -128, ii * vv - 40);
        aa = game_sel_timer * 128 / 20;
        if (ii == game_sel) {
            vv = 128;
            aa = 128;
        } else {
            vv = 64;
        }
        Sprite_setRGBA(spr, vv, vv, vv, aa);
        Sprite_setZ(spr, 0xFFFFCC);
        Sprite_entryZSort(spr);
    }

    if (pp_sel_timer > 0) {
        aa = pp_sel_timer * 128 / 20;
        for (ii = 0; ii < 2; ii++) {
            spr = CmnSprt_get();
            Sprite_initEz(spr, 64, 0, 2);
            vv = pp_sel_timer;
            setUVX(spr, ii + 5, -150, ii * vv - 10);
            vv = ii == pp_sel ? 128 : 64;
            Sprite_setRGBA(spr, vv, vv, vv, aa);
            Sprite_setZ(spr, 0xFFFFD0);
            Sprite_entryZSort(spr);
        }
    }

    spr = CmnSprt_get();
    Sprite_initEz(spr, 64, 2, 2);
    vv = photo_old * 128;
    Sprite_setUV(spr, 0, vv, 511, vv + 127);
    Sprite_setRect(spr, -256, 44, 511, 127);
    if (photo_timer > 0) {
        aa = 64 - photo_timer * 2;
    } else {
        aa = 64;
    }
    Sprite_setRGBA(spr, 128, 128, 128, aa);
    Sprite_setZ(spr, 0xFFFFCB);
    Sprite_entry(spr);

    if (photo_new >= 0) {
        spr = CmnSprt_get();
        Sprite_initEz(spr, 64, 2, 2);
        vv = photo_new * 128;
        Sprite_setUV(spr, 0, vv, 511, vv + 127);
        Sprite_setRect(spr, -256, 44, 511, 127);
        Sprite_setRGBA(spr, 128, 128, 128, photo_timer * 2);
        Sprite_setZ(spr, 0xFFFFCB);
        Sprite_entry(spr);
    }

    spr = CmnSprt_get();
    Sprite_initEz(spr, -1, -1, 0);
    Sprite_setRect(spr, -256, -112, 511, 448);
    Sprite_setRGBA(spr, 0, 0, 16, 128);
    Sprite_setZ(spr, 64);
    Sprite_entry(spr);

    spr = CmnSprt_get();
    Sprite_initEz(spr, 64, 1, 2);
    Sprite_setUV(spr, 0, 0, 511, 269);
    Sprite_setRect(spr, -256, -112, 512, 270);
    Sprite_setRGBA(spr, 64, 64, 64, 128);
    Sprite_setZ(spr, 0xFFFFCC);
    Sprite_entry(spr);

    spr = CmnSprt_get();
    Sprite_initEz(spr, 64, 1, 2);
    Sprite_setUV(spr, 0, 270, 511, 383);
    Sprite_setRect(spr, -256, 23, 512, 64);
    Sprite_setRGBA(spr, 64, 64, 64, 128);
    Sprite_setAlpha4(spr, 200, 200, 0, 0);
    Sprite_setZ(spr, 0xFFFFCC);
    Sprite_entry(spr);
}

/*
================
arcade_mmenu_game_sel_job

Reads the pad while the game is chosen. The fourth game is there once the story has been won.
================
*/
void arcade_mmenu_game_sel_job(void)
{
    int sel_max;

    sel_max = tTitleSaveGame.golden_clear ? 3 : 2;
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        menu_mode++;
    } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F00);
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_MENUSEL);
    } else {
        game_sel = Pad_selUD(trg1, game_sel, 0, sel_max);
        if (trg1 & (SCE_PADLup | SCE_PADLdown)) {
            PlaySndVOICE(0x3F01);
        }
    }
    return;
}

/*
================
arcade_mmenu_ppsel_job

Reads the pad while one or two players are chosen, `pp_sel` 0 or 1. It goes on to the choice of the cars.
================
*/
void arcade_mmenu_ppsel_job(void)
{
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_ARCADE_CARSEL);
        PlaySndVOICE(0x3F00);
    } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F00);
        menu_mode++;
    } else {
        pp_sel = Pad_selUD(trg1, pp_sel, 0, 1);
    }
    if (trg1 & (SCE_PADLup | SCE_PADLdown)) {
        PlaySndVOICE(0x3F01);
    }
}

/*
================
arcade_mmenu_job

One frame of the menu: `menu_mode` 0 the games come and are chosen, 1 they go, 2 the players come and are chosen, 3 they go. Another photograph takes
32 frames to come.
================
*/
static void arcade_mmenu_job(void)
{
    is_fadein = 0;
    switch (menu_mode) {
    case 0:
        if (game_sel_timer < 20) {
            game_sel_timer++;
        } else {
            arcade_mmenu_game_sel_job();
        }
        break;
    case 1:
        if (game_sel_timer > 0) {
            game_sel_timer--;
        } else {
            menu_mode = 2;
        }
        break;
    case 2:
        if (pp_sel_timer < 20) {
            pp_sel_timer++;
        } else {
            arcade_mmenu_ppsel_job();
        }
        break;
    case 3:
        if (pp_sel_timer > 0) {
            pp_sel_timer--;
        } else {
            menu_mode = 0;
        }
        break;
    }

    if (game_sel != photo_old && game_sel != photo_new) {
        photo_new = game_sel;
        photo_timer = 0;
    }
    if (photo_new >= 0) {
        photo_timer++;
        if (photo_timer >= 32) {
            photo_old = photo_new;
            photo_new = -1;
            photo_timer = -1;
        }
    }
}

/*
================
Md_arcade_menu

The mode kMD_PLAYSEL. It leaves the choice in tTitleSaveGame and begins a new row of games.
================
*/
void Md_arcade_menu(void)
{
    int mode;

    mode = tOrder.main_mode;
    SubModeWorkInit();
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    fbsave_init();
    fbsave_create(512, 224);
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 0, 0);
    arcade_mmenu_init();
    Image_addPackedMPic(kFN_MPIC_ARCADE_P64, 64, 0, 0);
    OpenPlayWaitSndBGM(0x3F09);
    is_fadein = 1;
    sceGsSyncV(0);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        CmnSprt_frame_init();
        (*arcade_mmenu_jump[tOrder.sub_mode])();
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        arcade_mmenu_disp();
        Event();
        GC_frameEnd(pDefaultGC);
    }

    fbsave_destroy();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    Image_deleteGroup(64);
    PauseSndBGM();
    tTitleSaveGame.arcade_select_game = game_sel;
    tTitleSaveGame.arcade_vs_mode = pp_sel;
    GameStatusToModeIF();
    setModeIfWinCount(0);
    fbsave_destroy();
}
