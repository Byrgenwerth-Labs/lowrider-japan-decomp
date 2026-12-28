// mc_disp.c -- the pictures behind the messages of the memory card: a small scene, the choice of yes and no, and the card with a saved game's data.

#include "common.h"

static int mc_disp_init = 0;
StSG tSG_MCARD;

/*
================
McDisp_create
================
*/
void McDisp_create(void)
{
    mc_disp_init = 1;
    SG_read_init(&tSG_MCARD, kFN_BG_MEMORY_P64, 71, kFN_BG_MEMORY_BIN);
    SG_setDefaultCamera(&tSG_MCARD);
}

/*
================
McDisp_destroy
================
*/
void McDisp_destroy(void)
{
    mc_disp_init = 0;
    SG_destroy(&tSG_MCARD);
}

/*
================
McDisp_put

Draws the scene with only two of its objects: `id`, and 31. `alpha` and `alha_mode` aren't used
================
*/
void McDisp_put(int alpha, int alha_mode, int id)
{
    int ii;

    GC_makeMatrix(pDefaultGC);
    CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
    for (ii = 0; ii < tSG_MCARD.num_obj; ii++) {
        tSG_MCARD.obj[ii].flag |= 0x10;
    }
    tSG_MCARD.obj[id].flag &= -17;
    tSG_MCARD.obj[31].flag &= -17;
    SG_draw(&tSG_MCARD, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
}

/*
================
McDisp_yesno

Draws the two words for yes and no with (xx, yy) in their middle. The picture has them twice, and `yes_val` says which of the two is marked.
================
*/
void McDisp_yesno(int xx, int yy, int alpha, int alha_mode, int yes_val)
{
    StSprite *spr;
    int vv;

    spr = CmnSprt_get();
    Sprite_initEz(spr, 71, 10, alha_mode);
    if (yes_val) {
        vv = 0;
    } else {
        vv = 28;
    }
    Sprite_setUV(spr, 0, vv, 127, vv + 28);
    Sprite_setRect(spr, xx - 64, yy - 16, 128, 28);
    Sprite_setRGBA(spr, 128, 128, 128, alpha);
    Sprite_setZ(spr, 0xFFFFEE);
    Sprite_entryZSort(spr);
}

/*
================
McDisp_card

Draws the plate for one of the four saved games, `card` 0 to 3, with its team's name, its fans, how radical his car is, and his money. Without
a `name` it says that nothing is saved there. `xx` is for the texts only.
================
*/
void McDisp_card(int xx, int yy, int card, char *name, int fan, int radical, int money)
{
    static float aaa = 0.0f;
    StSprite *spr;
    char tmp[32];

    aaa += 1.0f;
    if (aaa > 100.0f) {
        aaa = 0.0f;
    }
    Fix_selFont(128, 0);
    spr = CmnSprt_get();
    Sprite_initEz(spr, 71, 9, 0);
    Sprite_setUV(spr, 0, 0, 271, 119);
    Sprite_setRect(spr, -136, yy, 272, 127);
    Sprite_setRGBA(spr, 128, 128, 128, 126);
    Sprite_setZ(spr, 0xFFFF8A);
    Sprite_entry(spr);
    Fix_setCol(16, 16, 80, 128);
    sprintf(tmp, "(%d/4)", card + 1);
    Fix_print(xx + 30, yy + 4, tmp);
    if (!name) {
        spr = CmnSprt_get();
        Sprite_initEz(spr, 71, 9, 2);
        Sprite_setUV(spr, 272, 0, 359, 23);
        Sprite_setRect(spr, -44, yy + 28, 88, 24);
        Sprite_setRGBA(spr, 128, 128, 128, 126);
        Sprite_setZ(spr, 0xFFFFEE);
        Sprite_entryZSort(spr);
    } else {
        spr = CmnSprt_get();
        Sprite_initEz(spr, 71, 9, 2);
        Sprite_setUV(spr, 272, 24, 359, 108);
        Sprite_setRect(spr, -124, yy + 16, 88, 88);
        Sprite_setRGBA(spr, 128, 128, 128, 126);
        Sprite_setZ(spr, 0xFFFFEE);
        Sprite_entryZSort(spr);
        Fix_setCol(32, 120, 32, 120);
        Fix_print(xx, yy + 18, name);
        sprintf(tmp, "%d", fan);
        Fix_print(xx, yy + 28, tmp);
        sprintf(tmp, "%d%%", radical);
        Fix_print(xx, yy + 38, tmp);
        sprintf(tmp, "%d", money);
        Fix_print(xx, yy + 48, tmp);
        Fix_setCol(128, 128, 128, 128);
    }
}
