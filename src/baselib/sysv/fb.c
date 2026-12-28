// fb.c -- the buffers of the screen in the memory of the graphics synthesizer

#include "common.h"

/*
================
FB_init

Empties the description of the buffers without freeing any
================
*/
void FB_init(StFB *fb)
{
    fb->IsInit = 0;
    fb->mode = -1;
    fb->ww = 0;
    fb->hh = 0;
    fb->pic_fmt = 0;
    fb->z_fmt = 0;
    fb->frame_buff_size = -1;
    fb->buf_addr[0] = fb->buf_addr[1] = fb->buf_addr[2] = fb->buf_addr[3] = 0xF001F001;
}

/*
================
FB_create

Allocates the buffers for a screen of ww by hh pixels: two for the picture, a third one if mode is 1, and one for the depths, `buf_addr[3]`. The formats
are those of the graphics synthesizer.
================
*/
void FB_create(StFB *fb, int mode, int pic_fmt, int z_fmt, int ww, int hh)
{
    int fsize;
    int zsize;

    if (!fb->IsInit) {
        FB_init(fb);
    }

    fb->mode = mode;
    fb->ww = ww;
    fb->hh = hh;
    fb->pic_fmt = pic_fmt;
    fb->z_fmt = z_fmt;
    fsize = zsize = (ww * hh * 4 + 255) / 256;
    if (pic_fmt >= SCE_GS_PSMCT16) {
        fsize >>= 1;
    }
    if (z_fmt >= SCE_GS_PSMZ16) {
        zsize >>= 1;
    }

    fb->frame_buff_size = fsize;
    fb->buf_addr[0] = GsMem_alloc(fsize);
    fb->buf_addr[1] = GsMem_alloc(fsize);
    if (mode == 1) {
        fb->buf_addr[2] = GsMem_alloc(fsize);
        FB_clear(fb, 2, 0, 0, 0);
    } else {
        fb->buf_addr[2] = 0xF001F001;
    }
    fb->buf_addr[3] = GsMem_alloc(zsize);
    fb->IsInit = 1;
}

/*
================
FB_destroy

Frees the buffers. Returns whether all could be freed.
================
*/
int FB_destroy(StFB *fb)
{
    int ii;
    int error;

    error = 0;
    if (fb->IsInit) {
        for (ii = 0; ii < 4; ii++) {
            if (fb->buf_addr[ii] != 0xF001F001) {
                if (!GsMem_free(fb->buf_addr[ii])) {
                    error++;
                }
            }
        }

        FB_init(fb);
        if (error == 0) {
            return 1;
        }
    }

    fb->IsInit = 0;
    return 0;
}

/*
================
FB_clear

Fills one of the buffers with a colour, 128 by 64 pixels at a time. Only for formats with 32 bits for each pixel. Does nothing before FB_create() is
done, so its own call doesn't either.
================
*/
void FB_clear(StFB *fb, int buf_id, int rr, int gg, int bb)
{
    sceGsLoadImage LI;
    StRGBA8 tRGBA;
    u_int rgba;
    int ii;
    u_int *buff;
    u_int *ptr2;
    int gs_addr;
    int gs_size;

    if (!fb->IsInit) {
        return;
    }

    tRGBA.rr = rr;
    tRGBA.gg = gg;
    tRGBA.bb = bb;
    tRGBA.alpha = 128;
    buff = Qalloc(0x10100);
    ptr2 = (u_int *) ((u_int) buff & ~63);
    if ((u_int) buff & 63) {
        ptr2 += 16;
    }

    rgba = *(u_int *) &tRGBA;
    for (ii = 0; ii < 128 * 64; ii++) {
        ptr2[ii] = rgba;
    }

    gs_size = 128;
    gs_size = fb->ww * fb->hh / 64 / gs_size;
    gs_addr = 0;
    for (ii = 0; ii < gs_size; ii++) {
        sceGsSetDefLoadImage(&LI, fb->buf_addr[buf_id] + gs_addr, 2, fb->pic_fmt, 0, 0, 128, 64);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&LI, (u_long128 *) ptr2);
        gs_addr += 128;
    }
    Qfree(buff);
}
