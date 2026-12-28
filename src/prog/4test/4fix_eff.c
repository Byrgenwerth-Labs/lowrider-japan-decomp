// 4fix_eff.c -- texts that fade in, fade out or pulse. Each is an event of its own that writes its text in every frame. The game uses only
// Fix_putCenter().

#include "common.h"

/*
================
fix_initAllFadeIn

Fades in all texts, by one step in each frame. 0 when there is no memory
================
*/
int fix_initAllFadeIn(void)
{
    StFIX_FADE *eve;

    eve = (StFIX_FADE *) Event_request(sizeof(StFIX_FADE), Ev_fix_AllFadeIn, 0x8000);
    if (!eve) {
        return 0;
    }
    eve->bright = 0;
    return 1;
}

/*
================
Ev_fix_AllFadeIn
================
*/
void Ev_fix_AllFadeIn(StFIX_FADE *fix)
{
    if (fix->bright++ >= 124) {
        fix->eve.flag = 0;
    }
    Fix_setBright(fix->bright);
}

/*
================
fix_initAllFadeOut

Fades out all texts. 0 when there is no memory
================
*/
int fix_initAllFadeOut(void)
{
    StFIX_FADE *eve;

    eve = (StFIX_FADE *) Event_request(sizeof(StFIX_FADE), Ev_fix_AllFadeOut, 0x8000);
    if (!eve) {
        return 0;
    }
    eve->bright = 128;
    eve->fade = 1;
    return 1;
}

/*
================
Ev_fix_AllFadeOut
================
*/
void Ev_fix_AllFadeOut(StFIX_FADE *fix)
{
    if (fix->bright-- <= 0) {
        fix->eve.flag = 0;
    }
    Fix_setBright(fix->bright);
}

/*
================
fix_fadeDestroy

Ends a text that one of these functions began
================
*/
void fix_fadeDestroy(StFIX_FADE *fix)
{
    fix->eve.flag = 0;
}

/*
================
fix_setFadeRGBA
================
*/
void fix_setFadeRGBA(StFIX_FADE *fix, int rr, int gg, int bb, int aa)
{
    fix->rr = rr;
    fix->gg = gg;
    fix->bb = bb;
    fix->aa = aa;
}

/*
================
fix_setFadeFont
================
*/
void fix_setFadeFont(StFIX_FADE *fix, int font_ID)
{
    fix->font = font_ID;
}

/*
================
fix_initLoopFade

A text that grows brighter and darker, by `speed` in each frame, until fix_fadeDestroy(). NULL when there is no memory.
================
*/
StFIX_FADE *fix_initLoopFade(int xx, int yy, char *str, int speed)
{
    StFIX_FADE *eve;

    eve = (StFIX_FADE *) Event_request(sizeof(StFIX_FADE), Ev_fix_loopFade, 0x8000);
    if (!eve) {
        return NULL;
    }
    strcpy(eve->str, str);
    eve->xx = xx;
    eve->yy = yy;
    fix_setFadeRGBA(eve, 255, 255, 255, 255);
    eve->bright = 0;
    eve->loop_speed = speed;
    eve->fade = 1;
    fix_setFadeFont(eve, 0);
    return eve;
}

/*
================
Ev_fix_loopFade
================
*/
void Ev_fix_loopFade(StFIX_FADE *fix)
{
    if (fix->fade == 1) {
        fix->bright += fix->loop_speed;
        if (fix->bright >= 128) {
            fix->bright = 128;
            fix->fade = 0;
        }
    } else {
        fix->bright -= fix->loop_speed;
        if (fix->bright <= 0) {
            fix->bright = 0;
            fix->fade = 1;
        }
    }
    Fix_selFont(128, fix->font);
    Fix_putBright(fix->xx, fix->yy, fix->str, fix->bright);
    Fix_setBright(127);
}

/*
================
fix_initFadeIn

A text that fades in and then stays, until fix_fadeDestroy(). NULL when there is no memory.
================
*/
StFIX_FADE *fix_initFadeIn(int xx, int yy, char *str)
{
    StFIX_FADE *eve;

    eve = (StFIX_FADE *) Event_request(sizeof(StFIX_FADE), Ev_Fix_FadeIn, 0x8000);
    if (!eve) {
        return NULL;
    }
    strcpy(eve->str, str);
    eve->xx = xx;
    eve->yy = yy;
    fix_setFadeRGBA(eve, 255, 255, 255, 255);
    eve->bright = 0;
    fix_setFadeFont(eve, 0);
    return eve;
}

/*
================
Ev_Fix_FadeIn
================
*/
void Ev_Fix_FadeIn(StFIX_FADE *fix)
{
    if (fix->bright++ >= 128) {
        fix->bright = 128;
    }
    Fix_selFont(128, fix->font);
    Fix_setCol(fix->rr, fix->gg, fix->bb, fix->aa);
    Fix_putBright(fix->xx, fix->yy, fix->str, fix->bright);
    Fix_setBright(128);
}

/*
================
fix_initFadeOut

A text that fades out and is gone. NULL when there is no memory.
================
*/
StFIX_FADE *fix_initFadeOut(int xx, int yy, char *str)
{
    StFIX_FADE *eve;

    eve = (StFIX_FADE *) Event_request(sizeof(StFIX_FADE), Ev_Fix_FadeOut, 0x8000);
    if (!eve) {
        return NULL;
    }
    strcpy(eve->str, str);
    eve->xx = xx;
    eve->yy = yy;
    fix_setFadeRGBA(eve, 255, 255, 255, 255);
    eve->bright = 128;
    fix_setFadeFont(eve, 1);
    return eve;
}

/*
================
Ev_Fix_FadeOut
================
*/
void Ev_Fix_FadeOut(StFIX_FADE *fix)
{
    if (fix->bright-- < 2) {
        fix->eve.flag = 0;
    }
    Fix_selFont(128, fix->font);
    Fix_setCol(fix->rr, fix->gg, fix->bb, fix->aa);
    Fix_putBright(fix->xx, fix->yy, fix->str, fix->bright);
    Fix_setBright(127);
}

/*
================
Fix_putCenter

Writes a text with (xx, yy) in its middle
================
*/
void Fix_putCenter(int xx, int yy, char *str)
{
    int len;
    int ww;
    int hh;    // our name

    len = strlen(str) - 1;
    ww = Fix_getFontW();
    hh = Fix_getFontH();
    Fix_put(xx - ww * len / 2, yy - hh / 2, str);
}
