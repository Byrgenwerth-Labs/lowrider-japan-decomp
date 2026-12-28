// cursor.inc -- arrows that drift to the side and fade out. 4tuneshop.c includes it

/*
================
EvCursor

An arrow of cursor.inc for one frame: it drifts to the side and fades out
================
*/
static void EvCursor(StEvCursor *ev)
{
    StSprite *spr = &ev->spr;
    int xx;
    int yy;

    ev->aa -= 6;
    if (ev->aa <= 0) {
        ev->eve.flag = 0;
        return;
    }
    ev->xx += ev->ax;
    xx = ev->xx;
    yy = ev->yy;
    Sprite_initEz(spr, ev->tex->pic_group, ev->tex->pic, 2);
    Sprite_setUV(spr, ev->tex->xx, ev->tex->yy, ev->tex->xx + ev->tex->ww - 1, ev->tex->yy + ev->tex->hh - 1);
    Sprite_setRect(spr, xx, yy, 24, 24);
    Sprite_setRGBA(spr, 91, 120, 13, ev->aa);
    Sprite_setZ(spr, 0x1FFFFFF - 7);
    Sprite_entryZSort(spr);
}

/*
================
ReqCursor

Starts a fading copy of the arrow `tex` at a place; `ax` is its speed to the side
================
*/
void ReqCursor(StTexture *tex, int xx, int yy, float ax)
{
    StEvCursor *ev;

    ev = (StEvCursor *) Event_request(sizeof(StEvCursor), EvCursor, 0x8000);
    ev->tex = tex;
    ev->xx = xx;
    ev->yy = yy;
    ev->ax = ax;
    ev->aa = 120;
}
