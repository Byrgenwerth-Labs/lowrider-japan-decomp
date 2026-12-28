// 3playinfo.c -- what the screen shows during a game: time, points, cars, text, help for the buttons, the street map, and the pause menu

// The original's file had no prototype for Efx_gameUp()
#define Efx_gameUp SharedEfx_gameUp
#include "common.h"
#undef Efx_gameUp

static void EvHelpEnterInit(StEvPadHelp *ev);
static void EvHelpEnter(StEvPadHelp *ev);
static void EvHelpMove(StEvPadHelp *ev);
static void EvHelpWait(StEvPadHelp *ev);

StDispInfo tDispInfo =
        { 0, 99, NULL, NULL, 1000, 1000, 0, 0, 0, 0, 0, 0, { 0 }, { 0 }, NULL, NULL, 0, 0, 0, 0, 0, 0, 0, 0 };
StLoadMap tLoadMap;
int point_blink1;
int point_blink2;
int hop_disp_in;
int sp_disp_in;
static StSprite sprbtn[880];
static int sprbtn_cnt;
static int is_anim_cnt;
static int anim_cnt;
static StSprite pause_bk;
static StSprite pause_btn[4];

/*
================
PF_reset

Nothing blinks, and the panels are off the screen. di is not used.
================
*/
void PF_reset(StDispInfo *di)
{
    point_blink1 = 0;
    point_blink2 = 0;
    hop_disp_in = 45;
    sp_disp_in = 45;
}

static float anim_r = 0.0f;
static int fc = 0;

/*
================
FP_frame_init

Begins a frame: all sprites of FP_getSpr() are free again
================
*/
void FP_frame_init(void)
{
    sprbtn_cnt = 0;
    is_anim_cnt = 0;
    fc ^= 1;
}

/*
================
FP_anim_cnt

Moves the animation of the sticks on, once in each frame however often it is called
================
*/
void FP_anim_cnt(void)
{
    if (!is_anim_cnt) {
        is_anim_cnt = 1;
        anim_cnt++;
        anim_r += PI / 20.0f;
        if (anim_r > PI * 2.0f) {
            anim_r -= PI * 2.0f;
        }
    }
}

/*
================
FP_getSpr

Returns a sprite for this frame. There are 880, which nothing checks.
================
*/
StSprite *FP_getSpr(void)
{
    StSprite *spr;    // our name

    spr = &sprbtn[sprbtn_cnt];
    sprbtn_cnt++;
    return spr;
}

/*
================
PF_print

Writes a text in capitals at (xx, yy). scale 1 makes letters of 32 by 32 pixels, space is added between them, and 128 for alpha is opaque.
More than 63 letters overflow the buffer.
================
*/
void PF_print(int xx, int yy, char *str, float scale, int rr, int gg, int bb, int alpha, int space)
{
    StSprite *spr;
    int cc;
    int px;
    int put_size;
    int alpha_flag;
    char tmp[64];
    int uu;    // our name
    int vv;    // our name

    strcpy(tmp, str);
    strupr(tmp);
    str = tmp;
    space = space * scale;
    put_size = scale * 32.0f;
    px = xx;

    while (*str) {
        spr = FP_getSpr();
        cc = *str++;
        cc -= 32;
        if (cc < 0) {
            cc = 32;
        }
        uu = (cc & 0xF) * 32;
        vv = (cc >> 4) * 32;

        if (alpha == 128) {
            alpha_flag = 0;
        } else {
            alpha_flag = 2;
        }
        Sprite_initEz(spr, 128, 5, alpha_flag);
        Sprite_setUV(spr, uu, vv, uu + 31, vv + 31);
        Sprite_setRect(spr, px, yy, put_size, put_size);
        Sprite_setRGBA(spr, rr, gg, bb, alpha);
        Sprite_setZ(spr, 0xFFFFD0);
        if (alpha_flag) {
            Sprite_entryZSort(spr);
        } else {
            Sprite_entry(spr);
        }
        px += put_size + space;
    }
}

/*
================
PF_printCenter

Writes a text like PF_print(), with its middle at (xx, yy)
================
*/
void PF_printCenter(int xx, int yy, char *str, float scale, int rr, int gg, int bb, int alpha, int space)
{
    int put_size;
    int space2;
    int len;    // our name

    len = strlen(str);
    space2 = space * scale;
    put_size = scale * 32.0f;
    xx -= (len * put_size + (len - 1) * space2) >> 1;
    put_size >>= 1;
    PF_print(xx, yy - put_size, str, scale, rr, gg, bb, alpha, space);
}

/*
================
PF_printR

Writes a text like PF_print(), with its end at xx
================
*/
void PF_printR(int xx, int yy, char *str, float scale, int rr, int gg, int bb, int alpha, int space)
{
    int put_size;
    int len;    // our name

    len = strlen(str);
    space = space * scale;    // BUG: PF_print() scales it once more
    put_size = scale * 32.0f;
    xx -= len * put_size + (len - 1) * space;
    PF_print(xx, yy, str, scale, rr, gg, bb, alpha, space);
}

StUV_MAP tUV_Msg[] = {
    { 0, 224, 288, 64 },
    { 0, 160, 320, 64 },
    { 0, 160, 64, 64 },
    { 64, 160, 64, 64 },
    { 128, 160, 64, 64 },
    { 192, 160, 64, 64 },
    { 256, 160, 64, 64 },
    { 384, 256, 128, 32 },
    { 384, 288, 128, 32 },
    { 384, 320, 128, 32 },
    { 384, 224, 128, 32 },
    { 320, 160, 192, 64 },
    { 416, 128, 32, 32 },
    { 352, 128, 32, 32 },
    { 320, 128, 32, 32 },
    { 416, 32, 32, 32 },
    { 320, 32, 32, 32 },
    { 0, 160, 192, 64 },
    { 448, 0, 32, 32 },
    { 224, 0, 32, 32 },
    { 256, 0, 32, 32 },
    { 288, 0, 32, 32 },
    { 320, 0, 32, 32 },
    { 352, 0, 32, 32 },
    { 384, 0, 32, 32 },
    { 448, 32, 32, 32 },
    { 480, 32, 32, 32 },
    { 96, 0, 32, 32 },
    { 128, 0, 32, 32 },
    { 160, 0, 32, 32 },
    { 192, 0, 32, 32 },
    { 304, 256, 80, 32 },
    { 336, 224, 24, 24 },
    { 360, 224, 24, 24 },
    { 0, 288, 328, 197 },
    { 384, 352, 32, 24 },
    { 384, 376, 32, 24 },
    { 384, 400, 32, 24 },
    { 384, 424, 32, 24 },
    { 416, 352, 32, 24 },
    { 416, 447, 32, 24 },
    { 416, 400, 32, 24 },
    { 416, 424, 32, 24 }
};

/*
================
PF_setMsgUV

Sets up a sprite that shows one of the pictures and words of tUV_Msg
================
*/
void PF_setMsgUV(StSprite *spr, int type)
{
    StUV_MAP *uv;

    uv = &tUV_Msg[type];
    Sprite_initEz(spr, 128, 5, 2);
    Sprite_setAlpha(spr, 64);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
}

/*
================
PF_Msg

Draws one of the pictures and words of tUV_Msg with its middle at (xx, yy), rate times its size
================
*/
void PF_Msg(int xx, int yy, int msg, float rate, int al)
{
    StUV_MAP *uv;
    int aw;
    int ah;
    int ww;
    int hh;
    StSprite *spr;

    uv = &tUV_Msg[msg];
    spr = FP_getSpr();
    Sprite_initEz(spr, 128, 5, 2);
    Sprite_setAlpha(spr, al);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    ww = uv->ww * rate;
    hh = uv->hh * rate;
    aw = ww >> 1;
    ah = hh >> 1;
    Sprite_setRect(spr, xx - aw, yy - ah, ww, hh);
    Sprite_setZ(spr, 0xFFFFD0);
    Sprite_entryZSort(spr);
}

/*
================
PF_MsgBR

Like PF_Msg(), with a brightness as well
================
*/
void PF_MsgBR(int xx, int yy, int msg, float rate, int br, int aa)
{
    StUV_MAP *uv;
    int aw;
    int ah;
    int ww;
    int hh;
    StSprite *spr;

    uv = &tUV_Msg[msg];
    spr = FP_getSpr();
    Sprite_initEz(spr, 128, 5, 2);
    Sprite_setRGBA(spr, br, br, br, aa);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    ww = uv->ww * rate;
    hh = uv->hh * rate;
    aw = ww >> 1;
    ah = hh >> 1;
    Sprite_setRect(spr, xx - aw, yy - ah, ww, hh);
    Sprite_setZ(spr, 0xFFFFD0);
    Sprite_entryZSort(spr);
}

StUV_MAP tUV_Btn[] = {
    { 0, 96, 32, 32 },
    { 0, 64, 32, 32 },
    { 32, 96, 32, 32 },
    { 32, 64, 32, 32 },
    { 0, 0, 40, 32 },
    { 50, 0, 32, 32 },
    { 0, 32, 48, 32 },
    { 82, 0, 32, 32 },
    { 96, 96, 32, 32 },
    { 64, 64, 32, 32 },
    { 96, 64, 32, 8 },
    { 96, 72, 32, 8 },
    { 96, 80, 32, 8 },
    { 96, 88, 32, 8 },
    { 128, 0, 82, 42 },
    { 212, 0, 43, 33 },
    { 128, 69, 16, 14 },
    { 144, 69, 16, 14 },
    { 160, 69, 16, 14 },
    { 176, 69, 16, 14 },
    { 0, 154, 136, 53 },
    { 0, 205, 136, 53 },
    { 128, 54, 47, 14 },
    { 176, 54, 47, 14 }
};

/*
================
FP_disp_yajirushi

Draws the arrow that turns around a stick, with its middle at (xx, yy). rot is its angle, and turn_right mirrors it.
================
*/
void FP_disp_yajirushi(int xx, int yy, float rot, int turn_right)
{
    int ww;
    int hh;
    StUV_MAP *uv_yaji = &tUV_Btn[8];
    int ii;
    int aw;
    int ah;
    float rr_ofs[4] = { 0.0f, PI / 2.0f, PI * 1.5f, PI };
    float rr_ofs2[4] = { PI / 2.0f, 0.0f, PI, PI * 1.5f };
    float *pRR;
    StSprite *spr = FP_getSpr();

    pRR = turn_right ? rr_ofs2 : rr_ofs;

    ww = uv_yaji->ww;
    hh = uv_yaji->hh;
    aw = ww * 100 / 60;
    ah = hh * 100 / 60;
    aw >>= 1;
    ah >>= 1;
    xx -= aw;
    yy -= ah;

    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 48);
    Sprite_setUV(spr, uv_yaji->uu, uv_yaji->vv, uv_yaji->uu + uv_yaji->ww - 1, uv_yaji->vv + uv_yaji->hh - 1);
    Sprite_setZ(spr, 0xFFFFD0);

    for (ii = 0; ii < 4; ii++) {
        spr->xy[ii].us16[0] = (int) (aw * sinf(rot + pRR[ii]));
        spr->xy[ii].us16[1] = (int) (ah * 0.25f * cosf(rot + pRR[ii]));
        spr->xy[ii].us16[0] += pDefaultGC->fw.ofs_x + xx;
        spr->xy[ii].us16[1] += pDefaultGC->fw.ofs_y + yy;
        spr->xy[ii].us16[0] <<= 4;
        spr->xy[ii].us16[1] <<= 4;
    }

    Sprite_entryZSort(spr);
}

/*
================
FP_disp_button

Draws a button with its middle at (xx, yy), darker and a little smaller unless on is set. 10 to 13 are only the words on a button, which is drawn
below them
================
*/
void FP_disp_button(int btn, int xx, int yy, int on)
{
    int ww;
    int hh;
    int aw;
    int ah;
    StSprite *spr;
    int ox;
    int oy;

    ox = xx;
    oy = yy;

    spr = FP_getSpr();
    ww = tUV_Btn[btn].ww;
    hh = tUV_Btn[btn].hh;
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setUV(spr, tUV_Btn[btn].uu, tUV_Btn[btn].vv, tUV_Btn[btn].uu + ww - 1, tUV_Btn[btn].vv + hh - 1);
    if (!on) {
        ww--;
        hh--;
        yy -= 2;
        Sprite_setRGBA(spr, 96, 96, 96, 64);
    } else {
        Sprite_setRGBA(spr, 128, 128, 128, 64);
    }

    aw = ww >> 1;
    ah = hh >> 1;
    xx -= aw;
    yy -= ah;
    if (btn >= 10 && btn <= 13) {
        xx += 2;
        yy -= 6;
        Sprite_setRGBA(spr, 108, 108, 128, 94);
    }

    Sprite_setRect(spr, xx, yy, ww, hh);
    Sprite_setZ(spr, 0xFFFFD0);
    Sprite_entry(spr);

    if (btn >= 10 && btn <= 13) {
        FP_disp_button(9, ox, oy, on);
    }
}

static short revers3_tbl[4] = { 3, 2, 1, 0 };

static short stick_ofsX[4] = { -7, 0, -2, 0 };

/*
================
FP_disp_stick

Draws a stick at (xx, yy). With on it turns and has an arrow; lr says which way.
================
*/
void FP_disp_stick(int xx, int yy, int lr, int on)
{
    int stick;

    FP_anim_cnt();
    stick = (anim_cnt >> 3) & 3;
    if (lr == 0) {
        if (on) {
            FP_disp_yajirushi(xx + 24, yy + 3, -anim_r, 1);
        }
    } else {
        if (on) {
            FP_disp_yajirushi(xx + 24, yy + 3, anim_r, 0);
        }
        stick = revers3_tbl[stick];
    }

    if (!on) {
        stick = 1;
    }

    FP_disp_button(stick + 4, xx + stick_ofsX[stick], yy, on);
}

static u_int btns_cnt = 0;
static float anim_pi = 0.0f;

/*
================
PF_buttons_turn

Draws a centred row of num_btn button icons from btn_tbl base pixels apart, highlighting one button at a time with an animated sprite
above it and a separator sprite between buttons
================
*/
void PF_buttons_turn(int xx, int yy, int *btn_tbl, int num_btn, int base)
{
    int ii;
    int sx;
    int yofs;
    int on;
    int active;    // our name

    sx = xx - (num_btn - 1) * base / 2;
    active = (btns_cnt >> 5) % (num_btn + 1);
    for (ii = 0; ii < num_btn; ii++) {
        if (ii == active && ((btns_cnt >> 4) & 1)) {
            on = 1;
        } else {
            on = 0;
        }
        FP_disp_button(btn_tbl[ii], sx, yy, on);

        if (base >= 50 && ii == active) {
            yofs = ((btns_cnt >> 4) & 1) * 10 - 20;
            PF_Msg(sx, yy + yofs, 12, 1.0f, 62);
        }
        if (ii + 1 < num_btn) {
            PF_Msg(sx + base / 2, yy - 2, 15, 1.0f, 62);
        }
        sx += base;
    }

    btns_cnt++;
    anim_pi += 0.2f;
    if (anim_pi > PI * 2.0f) {
        anim_pi -= PI * 2.0f;
    }
}

/*
================
PF_buttons_same

Draws a centred row of num_btn button icons from btn_tbl base pixels apart, pulsing all of them together with an animated sprite
above each button and a separator sprite between buttons
================
*/
void PF_buttons_same(int xx, int yy, int *btn_tbl, int num_btn, int base)
{
    int ii;
    int sx;
    int yofs;
    int on;    // our name
    int active;    // our name; nothing reads it

    sx = xx - (num_btn - 1) * base / 2;
    active = (btns_cnt >> 5) % (num_btn + 1);    // nothing reads it
    for (ii = 0; ii < num_btn; ii++) {
        on = (btns_cnt >> 4) & 1;
        FP_disp_button(btn_tbl[ii], sx, yy, on);
        yofs = ((btns_cnt >> 4) & 1) * 10 - 20;
        PF_Msg(sx, yy + yofs, 12, 1.0f, 62);
        if (ii + 1 < num_btn) {
            PF_Msg(sx + base / 2, yy, 18, 1.0f, 62);
        }
        sx += base;
    }

    btns_cnt++;
    anim_pi += 0.2f;
    if (anim_pi > PI * 2.0f) {
        anim_pi -= PI * 2.0f;
    }
}

/*
================
PF_buttons_mutual

Draws a centred row of num_btn button icons from btn_tbl base pixels apart, alternating odd and even buttons with an animated sprite
above each button and a separator sprite between buttons
================
*/
void PF_buttons_mutual(int xx, int yy, int *btn_tbl, int num_btn, int base)
{
    int ii;
    int sx;
    int yofs;
    int on;
    int active;    // our name; nothing reads it

    sx = xx - (num_btn - 1) * base / 2;
    active = (btns_cnt >> 5) % (num_btn + 1);    // nothing reads it
    for (ii = 0; ii < num_btn; ii++) {
        on = (btns_cnt >> 4) & 1;
        if (ii & 1) {
            on ^= 1;
        }
        FP_disp_button(btn_tbl[ii], sx, yy, on);
        yofs = on * 10 - 20;
        PF_Msg(sx, yy + yofs, 12, 1.0f, 62);
        if (ii + 1 < num_btn) {
            PF_Msg(sx + base / 2, yy, 18, 1.0f, 62);
        }
        sx += base;
    }

    btns_cnt++;
    anim_pi += 0.2f;
    if (anim_pi > PI * 2.0f) {
        anim_pi -= PI * 2.0f;
    }
}

/*
================
PF_buttons_mutual2

Draws a centred row of num_btn button icons from btn_tbl base pixels apart, alternating the first two buttons against the rest.
Buttons 11 and 13, L2 and R2, stand higher than the others.
================
*/
void PF_buttons_mutual2(int xx, int yy, int *btn_tbl, int num_btn, int base)
{
    int ii;
    int sx;
    int yofs;
    int on;
    int yofs_lr2;
    int active;    // our name; nothing reads it

    sx = xx - (num_btn - 1) * base / 2;
    active = (btns_cnt >> 5) % (num_btn + 1);    // nothing reads it
    for (ii = 0; ii < num_btn; ii++) {
        if (btns_cnt & 0x10) {
            on = 1;
        } else {
            on = 0;
        }
        if (ii < 2) {
            on ^= 1;
        }
        if (btn_tbl[ii] == 13 || btn_tbl[ii] == 11) {
            yofs_lr2 = -16;
        } else {
            yofs_lr2 = 0;
        }

        FP_disp_button(btn_tbl[ii], sx, yy + yofs_lr2, on);
        yofs = on * 10 + yofs_lr2 - 20;
        PF_Msg(sx, yy + yofs, 12, 1.0f, 62);
        if (ii + 1 < num_btn) {
            PF_Msg(sx + base / 2, yy + (yofs_lr2 >> 1), 18, 1.0f, 62);
        }
        sx += base;
    }

    btns_cnt++;
    anim_pi += 0.2f;
    if (anim_pi > PI * 2.0f) {
        anim_pi -= PI * 2.0f;
    }
}

/*
================
PF_buttons_mutual3

Draws a centred row of num_btn button icons from btn_tbl base pixels apart, alternating buttons 1 and 2 against the outer buttons.
Buttons 11 and 13, L2 and R2, stand higher than the others.
================
*/
void PF_buttons_mutual3(int xx, int yy, int *btn_tbl, int num_btn, int base)
{
    int ii;
    int sx;
    int yofs;
    int on;
    int yofs_lr2;
    int active;    // our name; nothing reads it

    sx = xx - (num_btn - 1) * base / 2;
    active = (btns_cnt >> 5) % (num_btn + 1);    // nothing reads it
    for (ii = 0; ii < num_btn; ii++) {
        if (btns_cnt & 0x10) {
            on = 1;
        } else {
            on = 0;
        }
        if (ii == 1 || ii == 2) {
            on ^= 1;
        }
        if (btn_tbl[ii] == 13 || btn_tbl[ii] == 11) {
            yofs_lr2 = -16;
        } else {
            yofs_lr2 = 0;
        }

        FP_disp_button(btn_tbl[ii], sx, yy + yofs_lr2, on);
        yofs = on * 10 + yofs_lr2 - 20;
        PF_Msg(sx, yy + yofs, 12, 1.0f, 62);
        if (ii + 1 < num_btn) {
            PF_Msg(sx + base / 2, yy + (yofs_lr2 >> 1), 18, 1.0f, 62);
        }
        sx += base;
    }

    btns_cnt++;
    anim_pi += 0.2f;
    if (anim_pi > PI * 2.0f) {
        anim_pi -= PI * 2.0f;
    }
}

/*
================
PF_buttons_randam

Draws a centred row of num_btn button icons from btn_tbl base pixels apart, lighting a different random button every 12 frames with an
animated arrow above it and a separator between buttons
================
*/
void PF_buttons_randam(int xx, int yy, int *btn_tbl, int num_btn, int base)
{
    static int on_btn = 0;
    int ii;
    int sx;
    int yofs;
    int on;

    sx = xx - (num_btn - 1) * base / 2;
    if (btns_cnt >= 12) {
        while (1) {
            on = rand() % num_btn;
            if (on != on_btn) {
                break;
            }
        }
        on_btn = on;
        btns_cnt = 0;
    }

    for (ii = 0; ii < num_btn; ii++) {
        if (ii == on_btn) {
            on = 1;
        } else {
            on = 0;
        }
        FP_disp_button(btn_tbl[ii], sx, yy, on);
        if (ii == on_btn) {
            yofs = ((btns_cnt >> 4) & 1) * 10 - 20;
            PF_Msg(sx, yy + yofs, 12, 1.0f, 62);
        }
        if (ii + 1 < num_btn) {
            PF_Msg(sx + base / 2, yy, 18, 1.0f, 62);
        }
        sx += base;
    }

    btns_cnt++;
    anim_pi += 0.2f;
    if (anim_pi > PI * 2.0f) {
        anim_pi -= PI * 2.0f;
    }
}

/*
================
PF_DigitDisp

Draws a decimal number val of up to three digits at (xx, yy) scaled by rate in colour (rr, gg, bb), omitting leading zeroes.
A zero font selects the upper digit row and a non-zero font selects the lower row.
================
*/
void PF_DigitDisp(int xx, int yy, int val, int font, float rate, int rr, int gg, int bb)
{
    StSprite *spr;
    int no;
    int uu;
    int vv;
    int disp_sz;

    disp_sz = rate * 32.0f;
    vv = font != 0 ? 128 : 32;

    if (val >= 100) {
        spr = FP_getSpr();
        Sprite_initEz(spr, 128, 5, 2);
        no = val / 100;
        uu = no * 32;
        Sprite_setRect(spr, xx - 4, yy, disp_sz, disp_sz);
        Sprite_setUV(spr, uu, vv, uu + 31, vv + 31);
        Sprite_setRGBA(spr, rr, gg, bb, 64);
        Sprite_setZ(spr, 0xFFFFD0);
        Sprite_entry(spr);
    }

    if (val >= 10) {
        spr = FP_getSpr();
        Sprite_initEz(spr, 128, 5, 2);
        no = val / 10;
        no -= (no / 10) * 10;
        uu = no * 32;
        Sprite_setRect(spr, xx + disp_sz - 2, yy, disp_sz, disp_sz);
        Sprite_setUV(spr, uu, vv, uu + 31, vv + 31);
        Sprite_setRGBA(spr, rr, gg, bb, 64);
        Sprite_setZ(spr, 0xFFFFD0);
        Sprite_entry(spr);
    }

    spr = FP_getSpr();
    Sprite_initEz(spr, 128, 5, 2);
    no = val - (val / 10) * 10;
    uu = no * 32;
    Sprite_setRect(spr, xx + disp_sz * 2, yy, disp_sz, disp_sz);
    Sprite_setUV(spr, uu, vv, uu + 31, vv + 31);
    Sprite_setRGBA(spr, rr, gg, bb, 64);
    Sprite_setZ(spr, 0xFFFFD0);
    Sprite_entry(spr);
}

/*
================
PF_TimeDisp

Draws the remaining-time HUD banner and countdown digits shifted off-screen by ofs, with a darker drop shadow behind the digits.
The colour changes from green above 30 to yellow-green above 10 and red below that, and negative times draw only the banner.
================
*/
void PF_TimeDisp(int time, int ofs)
{
    int px;
    int rr;
    int gg;
    int bb;

    ofs = -(ofs * 60) / 45;
    PF_Msg(0, ofs - 92, 17, 0.5f, 62);
    px = time < 10 ? -80 : -64;

    if (time >= 0) {
        if (time > 30) {
            rr = bb = 32;
            gg = 127;
        } else if (time > 10) {
            rr = 96;
            gg = 127;
            bb = 0;
        } else {
            rr = 96;
            gg = 8;
            bb = 8;
        }

        PF_DigitDisp(px, ofs - 90, time, 0, 1.0f, rr, gg, bb);
        PF_DigitDisp(px + 2, ofs - 88, time, 0, 1.0f, rr >> 1, gg >> 1, bb >> 1);
    }
}

/*
================
PF_SpDisp

Draws the special-item HUD trays and two item icons for each player shifted vertically by ofs, dimming icons whose slot is empty
================
*/
void PF_SpDisp(StDispInfo *di, int ofs)
{
    int py;
    int br;    // our name

    py = ofs * 80 / 45;
    py += 100;
    PF_MsgBR(60, py + 2, 31, 1.0f, 128, 64);
    PF_MsgBR(-60, py + 2, 31, 1.0f, 128, 64);

    if (di->item1[0]) {
        br = 128;
    } else {
        br = 64;
    }
    PF_MsgBR(-80, py, 32, 1.0f, br, 56);

    if (di->item1[1]) {
        br = 128;
    } else {
        br = 64;
    }
    PF_MsgBR(-33, py, 32, 1.0f, br, 56);

    if (di->item2[0]) {
        br = 128;
    } else {
        br = 64;
    }
    PF_MsgBR(40, py, 32, 1.0f, br, 56);

    if (di->item2[1]) {
        br = 128;
    } else {
        br = 64;
    }
    PF_MsgBR(87, py, 32, 1.0f, br, 56);
}

/*
================
DispINOUT

Slides the main HUD and special-item panels in toward 0 when sw or sp_sw is non-zero, or out toward 45 when zero
================
*/
void DispINOUT(int sw, int sp_sw)
{
    if (!sw) {
        if (hop_disp_in < 45) {
            hop_disp_in++;
        }
    } else if (hop_disp_in > 0) {
        hop_disp_in--;
    }

    if (!sp_sw) {
        if (sp_disp_in < 45) {
            sp_disp_in++;
        }
    } else if (sp_disp_in > 0) {
        sp_disp_in--;
    }
}

/*
================
PF_DanceDisp

Updates the HUD slide-in timers and score blink counters when unpaused, then draws the dance-mode timer, car status, special items
and score boxes
================
*/
void PF_DanceDisp(StDispInfo *di, int mode, int sw_ofs)
{
    if (!gPause) {
        DispINOUT(sw_ofs, mode);
        if (point_blink1 > 0) {
            point_blink1--;
        }
        if (point_blink2 > 0) {
            point_blink2--;
        }
        if (di->point_old1 < *di->point1) {
            point_blink1 = 30;
            di->point_old1 = *di->point1;
        }
        if (di->point_old2 < *di->point2) {
            point_blink2 = 30;
            di->point_old2 = *di->point2;
        }
    }

    PF_TimeDisp(di->time, hop_disp_in);
    PF_CarStatus(di, hop_disp_in);
    PF_SpDisp(di, sp_disp_in);
    PF_ScoreBox(di, 1, hop_disp_in);
}

/*
================
PF_HopDisp

Updates the HUD slide-in timer and score blink counters when unpaused, then draws both hop meters, the countdown timer, car status
and score boxes
================
*/
void PF_HopDisp(StDispInfo *di, int sw)
{
    if (!gPause) {
        DispINOUT(sw, 0);
        if (point_blink1 > 0) {
            point_blink1--;
        }
        if (point_blink2 > 0) {
            point_blink2--;
        }
        if (di->point_old1 < di->hop1) {
            point_blink1 = 40;
            di->point_old1 = di->hop1;
        }
        if (di->point_old2 < di->hop2) {
            point_blink2 = 40;
            di->point_old2 = di->hop2;
        }
    }

    PF_HopMeter(di->hop1_now, di->hop1, 0, hop_disp_in);
    PF_HopMeter(di->hop2_now, di->hop2, 1, hop_disp_in);
    PF_TimeDisp(di->time, hop_disp_in);
    PF_CarStatus(di, hop_disp_in);
    PF_ScoreBox(di, 0, hop_disp_in);
}

/*
================
EvHelpDispInit

Initialises a pad-help prompt event with its starting text position, large intro scale, colour and button list so it is ready to
animate in
================
*/
void EvHelpDispInit(StEvPadHelp *ev, char *str, int *tbl, int num)
{
    ev->timer = 0;
    ev->mode = 0;

    ev->rr = 255;
    ev->gg = 128;
    ev->bb = 96;
    ev->aa = 0;
    ev->sx = 0;
    ev->sy = -100;
    ev->space = -64;
    ev->scale = 12.0f;
    ev->str = str;

    ev->bx = 0;
    ev->by = -10;
    ev->btn_tbl = tbl;
    ev->num_btn = num;
    ev->base = 0;
    ev->b_timer = 0;
}

/*
================
EvHelpEnterInit

Waits while the pad-help event is idle, then resets its animation state, draws the first frame and advances it to the enter phase
================
*/
static void EvHelpEnterInit(StEvPadHelp *ev)
{
    if (ev->mode == 3) {
        return;
    }

    EvHelpDispInit(ev, ev->str, ev->btn_tbl, ev->num_btn);
    EvHelpDisp(ev);
    ev->eve.exe = EvHelpEnter;
    ev->mode = 1;
}

/*
================
EvHelpEnter

Animates the pad-help title zooming and fading into place and spreads out the button icons, then hands over to the hold-and-exit
phase. Removes the event when its mode is set to 2.
================
*/
static void EvHelpEnter(StEvPadHelp *ev)
{
    int end;

    end = 0;
    if (!gPause) {
        ev->aa++;
        if (ev->aa > 128) {
            ev->aa = 128;
        }
        ev->scale -= 0.18333333f;
        if (ev->scale < 1.0f) {
            ev->scale = 1.0f;
        }
        if (ev->space < -2) {
            ev->space++;
        }
        if (ev->scale == 1.0f) {
            ev->base += 4;
            if (ev->base > 50) {
                end = 1;
            }
        }
        if (ev->sy < 10) {
            ev->sy += 2;
        }
    }

    if (end) {
        ev->timer = 0;
        ev->eve.exe = EvHelpMove;
    }

    if (ev->mode == 2) {
        ev->eve.flag = 0;
    } else {
        EvHelpDisp(ev);
    }
}

/*
================
EvHelpMove

Holds the pad-help prompt on screen for its display time, then shrinks and shifts the title up while sliding the button icons off
the bottom before entering the wait phase. When stay_mode is non-zero the title shrinks away completely before waiting, and setting
mode to 2 removes the event.
================
*/
static void EvHelpMove(StEvPadHelp *ev)
{
    if (!gPause) {
        ev->timer++;
        if (ev->timer > ev->btn_display_time) {
            if (ev->scale > 0.5f) {
                ev->scale -= 0.0125f;
            }
            if (ev->bb > 2) {
                ev->bb -= 2;
            }
            if (ev->rr > 64) {
                ev->rr -= 3;
            }
            if (ev->sy > -62) {
                ev->sy -= 3;
            }
            if (ev->by < 180) {
                ev->by += 3;
            } else if (ev->stay_mode) {
                if (ev->scale > 0.02f) {
                    ev->scale -= 0.02f;
                } else {
                    ev->timer = 0;
                    ev->eve.exe = EvHelpWait;
                    return;
                }
            } else {
                ev->timer = 0;
                ev->eve.exe = EvHelpWait;
            }
        }
    }

    if (ev->mode == 2) {
        ev->eve.flag = 0;
    } else {
        EvHelpDisp(ev);
    }
}

/*
================
EvHelpWait

Keeps drawing the pad-help prompt while waiting for the next request, restarting the intro animation when mode is cleared to 0 or
removing the event when mode is set to 2
================
*/
static void EvHelpWait(StEvPadHelp *ev)
{
    if (!gPause) {
        if (ev->mode == 0) {
            ev->eve.exe = EvHelpEnterInit;
        }
    }

    if (ev->mode == 2) {
        ev->eve.flag = 0;
    } else {
        EvHelpDisp(ev);
    }
}

/*
================
EvHelpDisp

Draws the pad-help title text and, once the icon spacing is positive, the button sequence or animated analog-stick prompt selected
by pad_mode
================
*/
void EvHelpDisp(StEvPadHelp *ev)
{
    PF_printCenter(ev->sx, ev->sy, ev->str, ev->scale, ev->rr, ev->gg, ev->bb, ev->aa, ev->space);
    if (ev->base <= 0) {
        return;
    }

    switch (ev->pad_mode) {
    case 0:
        PF_buttons_turn(ev->bx, ev->by, ev->btn_tbl, ev->num_btn, ev->base);
        break;
    case 1:
        PF_buttons_same(ev->bx, ev->by, ev->btn_tbl, ev->num_btn, ev->base);
        break;
    case 2:
        PF_buttons_mutual(ev->bx, ev->by, ev->btn_tbl, ev->num_btn, ev->base);
        break;
    case 3:
        PF_buttons_randam(ev->bx, ev->by, ev->btn_tbl, ev->num_btn, ev->base);
        break;
    case 4:
        PF_buttons_mutual2(ev->bx, ev->by, ev->btn_tbl, ev->num_btn, ev->base);
        break;
    case 5:
        PF_buttons_mutual3(ev->bx, ev->by, ev->btn_tbl, ev->num_btn, ev->base);
        break;
    case 6:
        FP_disp_stick(-40, ev->by, 1, 1);
        FP_disp_stick(40, ev->by, 0, 1);
        break;
    case 7:
        FP_disp_stick(-40, ev->by, 1, 0);
        FP_disp_stick(40, ev->by, 0, 1);
        break;
    case 8:
        FP_disp_stick(-40, ev->by, 1, 1);
        FP_disp_stick(40, ev->by, 0, 0);
        break;
    }
}

/*
================
ReqHelpDisp

Creates a pad-help prompt event in its idle state for the given title, button table and stay mode, returning the new event or NULL
if allocation fails
================
*/
StEvPadHelp *ReqHelpDisp(char *str, int *tbl, int num, int stay_mode)
{
    StEvPadHelp *ev;

    ev = (StEvPadHelp *) Event_request(sizeof(StEvPadHelp), EvHelpEnterInit, 0x8000);
    if (ev) {
        ev->stay_mode = stay_mode;
        ev->str = str;
        ev->btn_tbl = tbl;
        ev->num_btn = num;
        ev->mode = 3;
        ev->btn_display_time = 210;
    }

    return ev;
}

/*
================
PF_HopMeter

Draws a vertical hop-height scale with current and best height markers and numeric readouts, slid off-screen by ofs_sw.
When is_right is non-zero the meter is mirrored onto the right side of the screen instead of the left.
================
*/
void PF_HopMeter(int now, int max, int is_right, int ofs_sw)
{
    StUV_MAP *uv;
    StSprite *spr;
    int ii;
    int px;
    int py;
    int ww;
    int hh;

    ofs_sw = ofs_sw * 80 / 45;

    if (is_right) {
        px = 256 + ofs_sw;
    } else {
        px = -256 - ofs_sw;
    }
    py = -50;
    for (ii = 0; ii < 11; ii++) {
        ww = 20;
        hh = 2;
        if (ii == 0 || ii == 5 || ii == 10) {
            ww = 26;
            hh = 4;
        }
        if (is_right) {
            ww = -ww;
        }

        spr = FP_getSpr();
        Sprite_initEz(spr, -1, -1, 8);
        Sprite_setRect(spr, px, py, ww, hh);
        Sprite_setRGBA(spr, 128, 128, 128, 96);
        Sprite_setZ(spr, 0xFFFFD0);
        Sprite_entryZSort(spr);
        py += 10;
    }

    Fix_selFont(128, 2);

    if (is_right) {
        px -= 40;
    } else {
        px += 24;
    }

    py = 46 - now;
    spr = FP_getSpr();
    uv = &tUV_Btn[16 + is_right];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 128);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, px, py, 15, 15);
    Sprite_setRGBA(spr, 32, 64, 198, 96);
    Sprite_setZ(spr, 0xFFFFCF);
    Sprite_entryZSort(spr);

    Fix_setCol(128, 32, 32, 96);
    ww = is_right ? -14 : 16;
    Fix_print(px + ww, py + 2, "%d", now);

    py = 46 - max;
    spr = FP_getSpr();
    uv = &tUV_Btn[18 + is_right];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 127);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, px, py, 15, 15);
    Sprite_setRGBA(spr, 16, 190, 16, 96);
    Sprite_setZ(spr, 0xFFFFCF);
    Sprite_entryZSort(spr);

    Fix_setCol(96, 64, 128, 120);
    Fix_print(px + ww, py + 2, "%d", max);
    Fix_selFont(128, 0);
}

/*
================
FE_Street_create

Resets the street-map overlay display state and loads the street HUD image file into image group 36
================
*/
void FE_Street_create(void)
{
    tLoadMap.is_disp_info = 0;
    tLoadMap.is_disp_area = 0;
    tLoadMap.area_disp = 0;
    tLoadMap.info_disp = 0;
    Image_addMPicImageFile(kFN_STREET_MPI, 36, 0, 0);
}

/*
================
FE_Street_destroy

Frees the street HUD image group loaded by FE_Street_create()
================
*/
void FE_Street_destroy(void)
{
    Image_deleteGroup(36);
}

StSprRect tSR_StreetFE[] = {
    { 0, 0, 452, 15 },
    { 0, 16, 65, 79 },
    { 66, 16, 137, 79 },
    { 138, 16, 214, 81 },
    { 215, 16, 303, 97 },
    { 0, 80, 51, 131 },
    { 304, 16, 316, 36 },
    { 317, 16, 328, 36 },
    { 329, 16, 340, 36 },
    { 341, 16, 352, 36 },
    { 0, 144, 215, 191 },
    { 216, 144, 471, 191 },
    { 56, 104, 359, 144 },
    { 0, 192, 215, 239 },
    { 216, 192, 439, 239 },
    { 352, 16, 399, 55 },
    { 400, 16, 447, 55 },
    { 352, 56, 399, 95 },
    { 400, 56, 447, 95 }
};

/*
================
FE_setUV

Shows one of the pictures of tSR_StreetFE on a sprite. Nothing comes back, although the function should return the sprite.
================
*/
StSprite *FE_setUV(StSprite *spr, int id)
{
    StSprRect *rect = &tSR_StreetFE[id];

    Sprite_setUV(spr, rect->sx, rect->sy, rect->ex, rect->ey);
    // BUG: does not return spr
}

/*
================
FE_getStreetSprW

Returns the width in pixels of street HUD sprite rectangle id
================
*/
int FE_getStreetSprW(int id)
{
    StSprRect *rect = &tSR_StreetFE[id];

    return rect->ex - rect->sx + 1;
}

/*
================
FE_getStreetSprH

Returns the height in pixels of street HUD sprite rectangle id
================
*/
int FE_getStreetSprH(int id)
{
    StSprRect *rect = &tSR_StreetFE[id];

    return rect->ey - rect->sy + 1;
}

/*
================
FE_getStreetSpr

Allocates and configures a per-frame street HUD sprite for entry id at (xx, yy) with size (ww, hh), returning the new sprite without queuing it.
A negative ww uses the entry's full width, and a negative hh uses half its height.
================
*/
StSprite *FE_getStreetSpr(int id, int xx, int yy, int ww, int hh)
{
    StSprite *spr = FP_getSpr();
    StSprRect *rect = &tSR_StreetFE[id];

    if (ww < 0) {
        ww = rect->ex - rect->sx + 1;
    }
    if (hh < 0) {
        hh = (rect->ey - rect->sy + 1) >> 1;
    }

    Sprite_initEz(spr, 36, 0, 2);
    Sprite_setAlpha(spr, 48);
    Sprite_setUV(spr, rect->sx, rect->sy, rect->ex, rect->ey);
    Sprite_setRect(spr, xx, yy, ww, hh);
    Sprite_setZ(spr, 0xFFFFD0);
    return spr;
}

/*
================
FE_loadmap_disp

Draws the street road-map bar, the car's progress bar along it, and an icon for each crowd group at its position along the street
================
*/
void FE_loadmap_disp(StLoadMap *lmap)
{
    int ii;
    StSprite *spr;
    int sz;

    sz = lmap->car_pos * 2.25f;

    spr = FE_getStreetSpr(0, -226, 96, -1, -1);
    Sprite_entryZSort(spr);

    spr = FP_getSpr();
    Sprite_initEz(spr, -1, -1, 2);
    Sprite_setRect(spr, 225, 97, -sz, 5);
    Sprite_setRGBA(spr, 128, 64, 0, 128);
    Sprite_setZ(spr, 0xFFFFD0);
    Sprite_entryZSort(spr);

    for (ii = 0; ii < lmap->num_person_group; ii++) {
        int px = lmap->person_pos[ii] * 2.25f;    // our name

        spr = FE_getStreetSpr(lmap->person_type[ii] + 6, 218 - px, 90, -1, -1);
        Sprite_setAlpha(spr, 96);
        Sprite_entryZSort(spr);
    }
}

/*
================
FE_Street_info_ctrl

Fades the street info and area name overlays in toward 100 when their display flags are set and out toward 0 when cleared
================
*/
void FE_Street_info_ctrl(void)
{
    if (tLoadMap.is_disp_info) {
        if (tLoadMap.info_disp < 100) {
            tLoadMap.info_disp += 2;
        }
    } else {
        if (tLoadMap.info_disp > 0) {
            tLoadMap.info_disp -= 2;
        }
        if (tLoadMap.info_disp < 0) {
            tLoadMap.info_disp = 0;
        }
    }

    if (tLoadMap.is_disp_area) {
        if (tLoadMap.area_disp < 100) {
            tLoadMap.area_disp += 2;
        }
    } else {
        if (tLoadMap.area_disp > 0) {
            tLoadMap.area_disp -= 2;
        }
        if (tLoadMap.area_disp < 0) {
            tLoadMap.area_disp = 0;
        }
    }
}

StRGBA8 kind_col[4] = {
    { 127, 123, 65, 128 },
    { 127, 61, 127, 128 },
    { 24, 58, 127, 128 },
    { 48, 5, 5, 128 }
};

/*
================
FE_Street_info_disp

Draws the current street area banner in the top-left corner at 1.5x height, faded by the area display counter with a slightly
fainter bottom edge
================
*/
void FE_Street_info_disp(void)
{
    StSprite *spr;
    int hh;
    int ww;    // our name
    int al;    // our name

    hh = FE_getStreetSprH(tLoadMap.area_id + 10);
    ww = FE_getStreetSprW(tLoadMap.area_id + 10);
    al = tLoadMap.area_disp * 128 / 100;
    spr = FE_getStreetSpr(tLoadMap.area_id + 10, -234, -107, ww, hh * 3 / 2);
    Sprite_setAlpha4(spr, al, al, al * 8 / 10, al * 8 / 10);
    Sprite_entryZSort(spr);
}

/*
================
FE_Street_ctrl

Resets the per-frame HUD sprite pool, draws the street road map and updates and draws the street area overlay
================
*/
void FE_Street_ctrl(StLoadMap *lmap)
{
    FP_frame_init();
    FE_loadmap_disp(lmap);
    FE_Street_info_ctrl();
    FE_Street_info_disp();
}

/*
================
EvFukidashi

Animates a 3D street speech bubble growing to full size, holding for its duration and shrinking away before removing itself while
unpaused, then queues it for drawing
================
*/
void EvFukidashi(StEvFukidashi *ev)
{
    if (!gPause) {
        if (ev->timer == 0) {
            if (ev->spr.rate < 170.0f) {
                ev->spr.rate += 10.0f;
            } else {
                ev->timer = 1;
            }
        } else if (ev->timer == ev->timeup) {
            if (ev->spr.rate > 0.0f) {
                ev->spr.rate -= 10.0f;
            } else {
                ev->eve.flag = 0;
                return;
            }
        } else {
            ev->timer++;
        }
    }

    Sprt3D_entry(&ev->spr);
}

StSprRect tSR_StreetFE2[] = {
    { 0, 16, 65, 79 },
    { 66, 16, 137, 79 },
    { 138, 16, 214, 81 },
    { 215, 16, 303, 97 },
    { 0, 80, 51, 131 },
    { 0, 240, 55, 295 },
    { 56, 240, 111, 295 },
    { 112, 240, 167, 295 },
    { 168, 240, 223, 295 },
    { 224, 240, 279, 295 },
    { 280, 240, 335, 295 },
    { 336, 240, 391, 295 }
};

/*
================
ReqEvFukidashi

Spawns a 3D street speech-bubble event of fukidashi_type at world position (xx, yy, zz) that stays up for time frames
================
*/
void ReqEvFukidashi(int fukidashi_type, float xx, float yy, float zz, int time)
{
    StEvFukidashi *ev;
    StVector3 pos;
    StSprRect *rect = &tSR_StreetFE2[fukidashi_type];

    ev = (StEvFukidashi *) Event_request(sizeof(StEvFukidashi), EvFukidashi, 0x8000);    // BUG: not tested for NULL
    ev->timer = 0;
    ev->timeup = time;
    pos.x = xx;
    pos.y = yy;
    pos.z = zz;
    Sprt3D_init(&ev->spr, 36, 0, &pos, 0.0f, 2);

    Sprite_setUV(&ev->spr.sprite, rect->sx, rect->sy, rect->ex, rect->ey);
    Sprite_setRGBA(&ev->spr.sprite, 128, 128, 128, 128);
    return;
}

/*
================
PF_CarStatus

Draws the left and right car-status gauges with their battery and damage bars and warning icons, slid down by ofs.
Zero damage maximums are defaulted to 100, and the battery or damage half of an icon flashes red when empty or at full damage.
================
*/
void PF_CarStatus(StDispInfo *di, int ofs)
{
    StUV_MAP *uv;
    StSprite *spr;
    int py;
    int sz;
    int per;
    int rrr;
    int ggg;

    py = ofs * 80 / 45 + 85;

    spr = FP_getSpr();
    uv = &tUV_Btn[14];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 48);
    Sprite_setUV(spr, uv->uu + uv->ww - 1, uv->vv, uv->uu, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, -185, py, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFFCF);
    Sprite_entryZSort(spr);

    spr = FP_getSpr();
    uv = &tUV_Btn[15];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 64);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, -225, ofs + 84, uv->ww, uv->hh);
    if (di->battery1 == 0) {
        if ((pDefaultGC->fw.counter >> 2) & 1) {
            Sprite_setVertCol(spr, 96, 32, 32, 64, 0);
            Sprite_setVertCol(spr, 96, 32, 32, 64, 1);
        }
    }
    if (di->damage1 == di->damage_max1) {
        if ((pDefaultGC->fw.counter >> 2) & 1) {
            Sprite_setVertCol(spr, 96, 32, 32, 64, 2);
            Sprite_setVertCol(spr, 96, 32, 32, 64, 3);
        }
    }
    Sprite_setZ(spr, 0xFFFFCF);
    Sprite_entryZSort(spr);

    if (di->damage_max1 == 0) {
        di->damage_max1 = 100;
    }
    if (di->damage_max2 == 0) {
        di->damage_max2 = 100;
    }

    sz = di->damage1 * 78 / di->damage_max1;
    spr = FP_getSpr();
    Sprite_initEz(spr, -1, -1, 2);
    Sprite_setRect(spr, -183, py + 13, sz, 4);
    Sprite_setRGBA(spr, 255, 100, 64, 64);
    Sprite_setZ(spr, 0xFFFFCE);
    Sprite_entryZSort(spr);

    per = di->battery1 * 100 / di->battery_max1;
    rrr = per * 150 / 100 + 100;
    ggg = per * 130 / 100 + 40;
    sz = per * 78 / 100;
    spr = FP_getSpr();
    Sprite_initEz(spr, -1, -1, 2);
    Sprite_setRect(spr, -181, py + 3, sz, 9);
    Sprite_setRGBA(spr, rrr, ggg, 0, 64);
    Sprite_setZ(spr, 0xFFFFCE);
    Sprite_entryZSort(spr);

    py = ofs + 85;
    spr = FP_getSpr();
    uv = &tUV_Btn[14];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 48);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, 104, py, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFFCF);
    Sprite_entryZSort(spr);

    spr = FP_getSpr();
    uv = &tUV_Btn[15];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 64);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, 191, ofs + 84, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFFCF);
    if (di->battery2 == 0) {
        if ((pDefaultGC->fw.counter >> 2) & 1) {
            Sprite_setVertCol(spr, 96, 32, 32, 64, 0);
            Sprite_setVertCol(spr, 96, 32, 32, 64, 1);
        }
    }
    if (di->damage2 == di->damage_max2) {
        if ((pDefaultGC->fw.counter >> 2) & 1) {
            Sprite_setVertCol(spr, 96, 32, 32, 64, 2);
            Sprite_setVertCol(spr, 96, 32, 32, 64, 3);
        }
    }
    Sprite_entryZSort(spr);

    sz = di->damage2 * 78 / di->damage_max2;
    spr = FP_getSpr();
    Sprite_initEz(spr, -1, -1, 2);
    Sprite_setRect(spr, 183, py + 13, -sz, 4);
    Sprite_setRGBA(spr, 255, 100, 64, 64);
    Sprite_setZ(spr, 0xFFFFCE);
    Sprite_entryZSort(spr);

    per = di->battery2 * 100 / di->battery_max2;
    rrr = per * 150 / 100 + 100;
    ggg = per * 130 / 100 + 40;
    sz = per * 78 / 100;
    spr = FP_getSpr();
    Sprite_initEz(spr, -1, -1, 2);
    Sprite_setRect(spr, 183, py + 3, -sz, 9);
    Sprite_setRGBA(spr, rrr, ggg, 0, 64);
    Sprite_setZ(spr, 0xFFFFCE);
    Sprite_entryZSort(spr);
}

/*
================
PF_ScoreBox

Draws both players' score boxes, club names and scores slid off the top by ofs, blinking the score text when it rises.
A zero mode shows hop height in inches and a non-zero mode shows dance points.
================
*/
void PF_ScoreBox(StDispInfo *di, int mode, int ofs)
{
    StUV_MAP *uv;
    StSprite *spr;
    int py;
    char tmp[32];
    int pnt;
    int len;    // our name

    ofs = -(ofs * 80) / 45;

    py = ofs - 100;
    spr = FP_getSpr();
    uv = &tUV_Btn[20];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 64);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, -235, py, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFF6C);

    spr = FP_getSpr();
    if (mode != 0) {
        uv = &tUV_Btn[22];
    } else {
        uv = &tUV_Btn[23];
    }
    Sprite_initEz(spr, 128, 3, 0);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, -225, py + 14, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFF6C);

    Fix_setCol(128, 128, 128, 128);
    if (mode != 0) {
        pnt = *di->point1;
    } else {
        pnt = di->hop1;
    }

    Fix_selFont(128, 1);
    Sprite_setZ(spr, 0xFFFF6C);

    Fix_selFont(128, 1);
    if (di->name1) {
        Fix_setCol(90, 90, 118, 120);
        Fix_print(-235, ofs - 101, di->name1);
    }
    if (di->name2) {
        Fix_setCol(110, 90, 90, 120);
        len = (strlen(di->name2) - 1) * 16;
        Fix_print(238 - len, ofs - 101, di->name2);
    }
    Fix_setCol(128, 128, 128, 128);

    if (mode != 0) {
        sprintf(tmp, "%d POINT", pnt);
    } else {
        sprintf(tmp, "%d INCH", pnt);
    }
    if (point_blink1 & 8) {
        PF_printCenter(-153, py + 18, tmp, 0.6f, 30, 10, 10, 96, -1);
        PF_printCenter(-155, py + 17, tmp, 0.6f, 108, 16, 16, 96, -1);
    } else {
        PF_printCenter(-153, py + 17, tmp, 0.5f, 30, 30, 30, 96, -1);
        PF_printCenter(-155, py + 16, tmp, 0.5f, 120, 64, 64, 96, -1);
    }

    py = ofs - 100;
    spr = FP_getSpr();
    uv = &tUV_Btn[21];
    Sprite_initEz(spr, 128, 3, 2);
    Sprite_setAlpha(spr, 40);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, 101, py, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFF6C);

    spr = FP_getSpr();
    if (mode != 0) {
        uv = &tUV_Btn[22];
    } else {
        uv = &tUV_Btn[23];
    }
    Sprite_initEz(spr, 128, 3, 0);
    Sprite_setUV(spr, uv->uu, uv->vv, uv->uu + uv->ww - 1, uv->vv + uv->hh - 1);
    Sprite_setRect(spr, 183, py + 14, uv->ww, uv->hh);
    Sprite_setZ(spr, 0xFFFF6C);

    if (mode != 0) {
        pnt = *di->point2;
    } else {
        pnt = di->hop2;
    }
    if (mode != 0) {
        sprintf(tmp, "%d POINT", pnt);
    } else {
        sprintf(tmp, "%d INCH", pnt);
    }
    if (point_blink2 & 8) {
        PF_printCenter(153, py + 17, tmp, 0.6f, 30, 30, 30, 96, -1);
        PF_printCenter(151, py + 16, tmp, 0.6f, 108, 16, 16, 96, -1);
    } else {
        PF_printCenter(153, py + 17, tmp, 0.5f, 30, 30, 30, 96, -1);
        PF_printCenter(151, py + 16, tmp, 0.5f, 120, 64, 64, 96, -1);
    }
}

static short btn_pos[4][2] = {
    { -130, 21 },
    { -130, 34 },
    { 106, 21 },
    { 106, 34 }
};

/*
================
pause_disp

Draws the pause menu window, button icons, pulsing selection between CONTINUE and RETIRE GAME, and the vibration and volume
settings
================
*/
void pause_disp(int select_mode)
{
    StUV_MAP *uv = &tUV_Msg[34];
    int ii;
    StSprite *spr;
    char pasue_str[2][13] = {
        "CONTINUE",
        "RETIRE GAME"
    };
    static float fff = 0.0f;
    int col;

    fff += 0.1f;
    if (fff > PI) {
        fff -= PI * 2.0f;
    }
    col = abs(sinf(fff) * 128.0f);

    spr = &pause_bk;
    PF_setMsgUV(spr, 34);
    Sprite_setRect(spr, -164, -50, uv->ww, uv->hh);
    Sprite_setRGBA(spr, 96, 96, 96, 64);
    Sprite_setZ(spr, 0xFFFFD5);
    Sprite_entryZSort(spr);

    for (ii = 0; ii < 4; ii++) {
        spr = &pause_btn[ii];
        PF_setMsgUV(spr, ii + 35);
        Sprite_setRect(spr, btn_pos[ii][0], btn_pos[ii][1], 24, 16);
        Sprite_setRGBA(spr, 96, 96, 96, 64);
        Sprite_setZ(spr, 0xFFFFD5);
        Sprite_entryZSort(spr);
    }

    Fix_selFont(128, 1);
    Fix_setZ(0);

    for (ii = 0; ii < 2; ii++) {
        if (ii == select_mode) {
            Fix_setCol(64, col, 64, 128);
        } else {
            Fix_setCol(32, 32, 32, 64);
        }
        Fix_printCenter(0, ii * 12 - 15, pasue_str[ii]);
    }

    Fix_setCol(30, 30, 30, 128);
    if (tTitleSaveGame.config.useVibe) {
        Fix_printCenter(1, 22, " Viberation ON ");
    } else {
        Fix_printCenter(1, 22, " Viberation OFF");
    }
    Fix_printCenter(1, 34, " Volume %3d", tTitleSaveGame.config.Master_Volume);

    Fix_setCol(80, 90, 20, 96);
    if (tTitleSaveGame.config.useVibe) {
        Fix_printCenter(0, 21, " Viberation ON ");
    } else {
        Fix_printCenter(0, 21, " Viberation OFF");
    }
    Fix_printCenter(0, 33, " Volume %3d", tTitleSaveGame.config.Master_Volume);

    Fix_setCol(128, 128, 128, 128);
}

static int pause_mode = 0;
static int pause_player = 0;

/*
================
pause_ctrl

Handles pausing and unpausing by either non-CPU player, pause menu navigation, vibration toggling, volume adjustment and pause
menu display. Returns 2 when the pausing player chooses to retire and 0 otherwise.
================
*/
int pause_ctrl(void)
{
    int trg;
    int trx;

    if (!gPause) {
        if ((trg1 & SCE_PADstart) && !TableInterface_IsCPU(0)) {
            gPause = 1;
            pause_player = 0;
            StartGameSndPause();
            Pad_setAct(0, 0, 0, 0);
            Pad_setAct(1, 0, 0, 0);
            return 0;
        } else if ((trg2 & SCE_PADstart) && !TableInterface_IsCPU(1)) {
            gPause = 1;
            pause_player = 1;
            StartGameSndPause();
            Pad_setAct(0, 0, 0, 0);
            Pad_setAct(1, 0, 0, 0);
        }
        return 0;
    }

    if (pause_player == 0 && (trg1 & SCE_PADstart)) {
        PlaySndVOICE(0x3F00);
        gPause = 0;
        pause_player = 0;
        ExitGameSndPause();
        return 0;
    }
    if (pause_player == 1 && (trg2 & SCE_PADstart)) {
        PlaySndVOICE(0x3F00);
        gPause = 0;
        pause_player = 0;
        ExitGameSndPause();
        return 0;
    }

    if (pause_player != 0) {
        trg = trg2;
        trx = trx2;
    } else {
        trg = trg1;
        trx = trx1;
    }

    pause_mode = Pad_selUD(trg, pause_mode, 0, 1);
    if (trg & (SCE_PADLup | SCE_PADLdown)) {
        PlaySndVOICE(0x3F00);
    }

    if (trg & SCE_PADRright) {
        PlaySndVOICE(0x3F00);
        if (pause_mode == 0) {
            gPause = 0;
            ExitGameSndPause();
            pause_player = 0;
            return 0;
        }
        if (pause_mode == 1) {
            if (pause_player != 0) {
                TableInterface_SetResultStatus(2);
            } else {
                TableInterface_SetResultStatus(1);
            }
            gPause = 0;
            pause_mode = 0;
            pause_player = 0;
            Efx_gameUp();
            return 2;
        }
    }

    if (trg & (SCE_PADL1 | SCE_PADR1)) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.config.useVibe ^= 1;
    }

    if ((trx & SCE_PADL2) && tTitleSaveGame.config.Master_Volume > 0) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.config.Master_Volume--;
        SetMasterVolume(tTitleSaveGame.config.Master_Volume * 0x3FFF / 20);
    } else if ((trx & SCE_PADR2) && tTitleSaveGame.config.Master_Volume < 20) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.config.Master_Volume++;
        SetMasterVolume(tTitleSaveGame.config.Master_Volume * 0x3FFF / 20);
    }

    pause_disp(pause_mode);
    return 0;
}

/*
================
Trasnform_PoitnDisp

Draws the transform bonus breakdown for both players (up bonus, turn bonus, optional special bonus and total score) at opacity al,
using rows of icons extending outward from the centre. Draws the total scores in red when flag is non-zero and in blue-grey otherwise.
================
*/
void Trasnform_PoitnDisp(StTransformPointIF *if1p, StTransformPointIF *if2p, int al, int flag)
{
    char tmp[64];
    int ii;
    static u_int rot_time = 0;
    int yy;

    rot_time++;    // nothing reads it

    PF_printCenter(0, -65, "UP BONUS", 0.4f, 64, 64, 128, al, -1);
    PF_printCenter(1, -64, "UP BONUS", 0.4f, 32, 32, 64, al, -1);
    for (ii = 0; ii < if1p->trans_pnt; ii++) {
        PF_Msg(-74 - ii * 8, -65, 30, 0.5f, 64);
    }
    for (ii = 0; ii < if2p->trans_pnt; ii++) {
        PF_Msg(74 + ii * 8, -65, 30, 0.5f, 64);
    }

    PF_printCenter(0, -57, "TURN BONUS", 0.4f, 74, 74, 128, al, -1);
    PF_printCenter(1, -56, "TURN BONUS", 0.4f, 37, 37, 64, al, -1);
    for (ii = 0; ii < if1p->rot_pnt; ii++) {
        PF_Msg(-74 - ii * 8, -57, 30, 0.5f, 64);
    }
    for (ii = 0; ii < if2p->rot_pnt; ii++) {
        PF_Msg(74 + ii * 8, -57, 30, 0.5f, 64);
    }

    if (if1p->bonus_pnt >= 0) {
        PF_printCenter(0, -49, "SPECIAL", 0.4f, 84, 84, 128, al, -1);
        PF_printCenter(1, -48, "SPECIAL", 0.4f, 42, 42, 64, al, -1);
        for (ii = 0; ii < if1p->bonus_pnt; ii++) {
            PF_Msg(-74 - ii * 8, -49, 30, 0.5f, 64);
        }
        for (ii = 0; ii < if2p->bonus_pnt; ii++) {
            PF_Msg(74 + ii * 8, -49, 30, 0.5f, 64);
        }
    }

    if (if1p->total_pnt >= 0) {
        yy = 0;
        if (if1p->bonus_pnt < 0) {
            yy = -9;
        }
        PF_printCenter(0, yy - 40, "TOTAL", 0.42f, 120, 120, 42, al, -1);
        PF_printCenter(1, yy - 39, "TOTAL", 0.42f, 48, 48, 64, al, -1);

        sprintf(tmp, "%d", if1p->total_pnt);
        if (flag) {
            PF_printR(-75, yy - 44, tmp, 0.43f, 138, 32, 32, al, -1);
        } else {
            PF_printR(-75, yy - 44, tmp, 0.43f, 96, 96, 138, al, -1);
        }

        sprintf(tmp, "%d", if2p->total_pnt);
        if (flag) {
            PF_print(75, yy - 44, tmp, 0.43f, 138, 32, 32, al, -1);
        } else {
            PF_print(75, yy - 44, tmp, 0.43f, 96, 96, 138, al, -1);
        }
    }
}
