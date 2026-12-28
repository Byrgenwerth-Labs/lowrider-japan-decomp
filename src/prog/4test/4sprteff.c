// 4sprteff.c -- sprites that move, fade or pulse, each an event of its own, and sprtValue_...(), which draws a number with the digits of a picture.
// The game uses only the numbers.

#include "common.h"

/*
================
Sprt_moveRect

Puts a moving sprite to another place. It counts while the place isn't worked out by a movement.
================
*/
void Sprt_moveRect(StSPRTMOVE *sprt, int rxx, int ryy)
{
    sprt->xxRect = rxx;
    sprt->yyRect = ryy;
}

/*
================
Sprt_move

A copy of a sprite that moves from (xx, yy) to (exx, eyy). NULL when there is no memory.
================
*/
StSPRTMOVE *Sprt_move(StSprite *sprt, int xx, int yy, int exx, int eyy)
{
    StSPRTMOVE *eve;

    eve = (StSPRTMOVE *) Event_request(sizeof(StSPRTMOVE), Ev_Sprt_move, 0x8000);
    if (!eve) {
        return NULL;
    }
    eve->sprt = *sprt;
    eve->move = setObjMove(xx, yy, exx, eyy, 10);
    return eve;
}

/*
================
Ev_Sprt_move
================
*/
void Ev_Sprt_move(StSPRTMOVE *obj)
{
    StSprite *sprt;

    sprt = &obj->sprt;
    if (obj->move) {
        obj->xx = obj->move->xx;
        obj->yy = obj->move->yy;
    }
    Sprite_setRect_Ez(sprt, obj->xx, obj->yy);
    Sprite_entry(sprt);
}

/*
================
Sprt_moveDestroy
================
*/
void Sprt_moveDestroy(StSPRTMOVE *obj)
{
    obj->eve.flag = 0;
}

/*
================
sprite_vision

Draws a sprite whose opacity goes from `first_val` to `end_val` by `add_val` in each frame, and ends there. NULL when there is no memory.
================
*/
StSpriteVision *sprite_vision(StSprite *sprt, int first_val, int end_val, int add_val)
{
    StSpriteVision *vsn;

    vsn = (StSpriteVision *) Event_request(sizeof(StSpriteVision), Ev_sprite_vision, 0x8000);
    if (vsn) {
        vsn->sprt = sprt;
        vsn->first_val = first_val;
        vsn->now_val = first_val;
        vsn->add_val = add_val;
        vsn->end_val = end_val;
        if (end_val < first_val) {
            vsn->add_val = -add_val;
        }
    }
    return vsn;
}

/*
================
Ev_sprite_vision
================
*/
void Ev_sprite_vision(StSpriteVision *vsn)
{
    vsn->now_val += vsn->add_val;
    if (abs(vsn->now_val + vsn->add_val - vsn->end_val) < abs(vsn->add_val)) {
        vsn->add_val = vsn->end_val - vsn->now_val;
    }
    if (vsn->now_val + vsn->add_val == vsn->end_val) {
        vsn->eve.flag = 0;
    }

    Sprite_initEz(&vsn->sprt_vsn, vsn->sprt->grp_tex, vsn->sprt->tex, vsn->sprt->flag);
    vsn->sprt_vsn.zz = vsn->sprt->zz;
    memcpy(vsn->sprt_vsn.uv, vsn->sprt->uv, sizeof(vsn->sprt->uv));
    memcpy(vsn->sprt_vsn.xy, vsn->sprt->xy, sizeof(vsn->sprt->xy));
    memcpy(vsn->sprt_vsn.rgba, vsn->sprt->rgba, sizeof(vsn->sprt->rgba));
    Sprite_setAlpha4(&vsn->sprt_vsn, vsn->now_val, vsn->now_val, vsn->now_val, vsn->now_val);
    Sprite_entry(&vsn->sprt_vsn);
}

/*
================
sprite_blink

Draws a sprite whose opacity goes back and forth between the two values, until sprite_blinkDestroy()
================
*/
StSpriteBlink *sprite_blink(StSprite *sprt, int blnkIn, int blnkOut, int add_val)
{
    StSpriteBlink *blink;

    blink = (StSpriteBlink *) Event_request(sizeof(StSpriteBlink), Ev_sprite_blink, 0x8000);    // BUG: not tested for NULL
    blink->sprt = sprt;
    blink->blnkIn = blnkIn;
    blink->blnkOut = blnkOut;
    blink->cnt = 0;
    blink->add_val = add_val;
    blink->vision = sprite_vision(sprt, blnkIn, blnkOut, add_val);
    return blink;
}

/*
================
Ev_sprite_blink

Begins the way back when the one there has ended
================
*/
void Ev_sprite_blink(StSpriteBlink *blink)
{
    if (blink->vision->eve.flag == 0) {
        blink->cnt = (blink->cnt + 1) & 1;
        if (blink->cnt) {
            blink->vision = sprite_vision(blink->sprt, blink->blnkOut, blink->blnkIn, blink->add_val);
        } else {
            blink->vision = sprite_vision(blink->sprt, blink->blnkIn, blink->blnkOut, blink->add_val);
        }
    }
}

/*
================
sprite_blinkDestroy
================
*/
void sprite_blinkDestroy(StSpriteBlink *blink)
{
    blink->vision->eve.flag = 0;
    blink->eve.flag = 0;
}

/*
================
sprtValue_initSys

Prepares numbers whose digits, each `ww` by `hh`, stand side by side in the picture `tex` from (xx, yy) on
================
*/
void sprtValue_initSys(StSpriteValue *sprt_val, int grp, int tex, int xx, int yy, int ww, int hh)
{
    sprt_val->grp_tex = grp;
    sprt_val->tex = tex;
    sprt_val->xx = xx;
    sprt_val->yy = yy;
    sprt_val->hight = hh;
    sprt_val->width = ww;
    sprt_val->zsort = 0;
    sprt_val->rr = sprt_val->gg = sprt_val->bb = sprt_val->aa = 255;
    sprt_val->rgb_use = 0;
}

/*
================
sprtValue_setZ
================
*/
void sprtValue_setZ(StSpriteValue *sys, int zsort)
{
    sys->zsort = zsort;
}

/*
================
sprtValue_setRGBA

A colour for the next number only
================
*/
void sprtValue_setRGBA(StSpriteValue *sys, int rr, int gg, int bb, int aa)
{
    sys->rr = rr;
    sys->gg = gg;
    sys->bb = bb;
    sys->aa = aa;
    sys->rgb_use = 1;
}

/*
================
sprtValue_disp

Draws `val` with at most `beam` digits, the last one at (xx, yy)
================
*/
void sprtValue_disp(StSpriteValue *sys, int val, int beam, int xx, int yy)
{
    int ii;
    int ww;
    char tmp[10];
    char one_val[5];
    StSprite *ptSprit;
    u_int len;    // our name

    sprintf(tmp, "%d", val);
    len = strlen(tmp);
    if (len < beam) {
        beam = len;
    }
    for (ii = 0; ii < beam; ii++) {
        one_val[1] = '\0';
        one_val[0] = tmp[ii];
        val = atoi(one_val);
        ww = sys->width * val;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, sys->grp_tex, sys->tex, 1);
        Sprite_setUV(ptSprit, sys->xx + ww, sys->yy, sys->xx + ww + sys->width, sys->yy + sys->hight);
        Sprite_setRect(ptSprit, xx - sys->width * (beam - ii - 1), yy, sys->width, sys->hight);
        if (sys->rgb_use == 1) {
            Sprite_setRGBA(ptSprit, sys->rr, sys->gg, sys->bb, sys->aa);
        }
        Sprite_setZ(ptSprit, sys->zsort);
        Sprite_entry(ptSprit);
    }
    sys->rgb_use = 0;
}
