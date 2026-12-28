// framework.c -- the frame of a picture: its start, its end and the exchange of the buffers. Also how long a picture takes, and saving pictures as files
//
// Times are counted in lines of the television picture, of which there are 263 between two pictures (counter 0, `*T0_COUNT`).

// The original's file had no prototypes for these two
#define sceGsExecStoreImage SharedsceGsExecStoreImage
#define Vif1_draw SharedVif1_draw
#include "common.h"
#undef sceGsExecStoreImage
#undef Vif1_draw

static void EvFBZSave(StEvFBSave *ev);
static void EvFBSave(StEvFBSave *ev);

static int fbsave = 1;
volatile int isDelay;    // volatile: Framework_frameEntryJob, 7 of 46 instructions differ without
volatile int isDelayVu1;    // volatile: Framework_frameStart, 2 of 28 instructions differ without
static char tmpname[128];
static StFBSave tFBSave;
static volatile int hvDelayVu1;    // volatile: Framework_frameStart, 6 of 28 instructions differ without
static volatile int hvDelay;    // volatile: Framework_frameEntryJob, 6 of 46 instructions differ without
static volatile int hvRemain;    // volatile: Framework_frameEntryJob, it is loaded again behind its store, 10 of 46 instructions differ without
static volatile int hvRemainMax;    // volatile: Framework_frameEntryJob, 12 of 46 instructions differ without
static volatile int hvStart;    // volatile: Framework_frameStart, 3 of 28 instructions differ without
static volatile int hvEnd;    // volatile: Framework_frameEntryJob, it is loaded again at each use, 19 of 46 instructions differ without
static volatile int hvEndMax;    // volatile: Framework_setup, 4 of 43 instructions differ without
sceGsStoreImage store_image;
int *store_ptr;

/*
================
Framework_fbsave

Allows or forbids that pictures are saved as files
================
*/
void Framework_fbsave(int on)
{
    fbsave = on;
}

static int save_cnt = 0;

/*
================
fbsave_pad

Saves the next picture as a file when it is allowed and the buttons for it are pressed on the first pad: L1 held, 0x400 pressed anew. The name has the
date on which this file was compiled, and a number.
================
*/
void fbsave_pad(void)
{
    if (!fbsave) {
        return;
    }
    if (!(pad1 & SCE_PADL1)) {
        return;
    }
    if (!(trg1 & 0x400)) {
        return;
    }
    if (fbsave_isWork()) {
        return;
    }

    sprintf(tmpname, "fw_%s_%02d", "Oct 30 2002", save_cnt);
    save_cnt++;
    fbsave_start(tmpname, 0);

    return;
}

/*
================
fbsave_open

Allocates the memory for saving a picture of 512 by 224 pixels
================
*/
void fbsave_open(void)
{
    if (fbsave) {
        fbsave_init();
        fbsave_create(512, 224);
    }
}

/*
================
fbsave_close

Frees the memory for saving pictures
================
*/
void fbsave_close(void)
{
    if (fbsave) {
        fbsave_destroy();
    }
}

int fw_vcounter = 0;
static int vblankCount = 0;
int do_store_image = 0;

/*
================
fw_vblankHandler

Counts the pictures of the television. Nothing in the game enters this handler.
================
*/
int fw_vblankHandler(int val)
{
    vblankCount++;
    ExitHandler();
    return 0;
}

/*
================
Framework_setBGCOL

Sets the colour that the screen is cleared with
================
*/
void Framework_setBGCOL(StFramework *fw, int rr, int gg, int bb)
{
    fw->sceDB.clear1.rgbaq.R = fw->rr = rr;    // BUG: clear0 keeps its old red
    fw->sceDB.clear0.rgbaq.G = fw->sceDB.clear1.rgbaq.G = fw->gg = gg;
    fw->sceDB.clear0.rgbaq.B = fw->sceDB.clear1.rgbaq.B = fw->bb = bb;
}

/*
================
Framework_init

Sets the frame up for the buffers of fb. vsync is kept and never used. flag: with 2 there are three buffers instead of two.
================
*/
void Framework_init(StFramework *fw, StFB *fb, int vsync, int flag)
{
    int magv;

    fw->fb = fb;
    fw->is_clear = 1;
    magv = 3;
    if (fb->ww == 512) {
        magv = 4;
    } else if (fb->ww == 448) {
        magv = 5;
    } else if (fb->ww == 320) {
        magv = 7;
    }

    fw->magv = magv;
    fw->vsync = vsync;
    fw->flag = flag | 0x8000;
    fw->disp1_dx = 0;
    fw->disp1_dy = 0;
    fw->disp2_dx = 0;
    fw->disp2_dy = 0;
    fw->ofs_x = 2048;
    fw->ofs_y = 2048;
    fw->counter = 0;
    sceGsSetDefDBuffDc(&fw->sceDB, fb->pic_fmt, fb->ww, fb->hh, SCE_GS_ZGEQUAL, fb->z_fmt, fw->is_clear);
    sceGsSetDefDispEnv(&fw->sceDB.disp[0], fb->pic_fmt, fb->ww, fb->hh, fw->ofs_x, fw->ofs_y);
    sceGsSetDefDispEnv(&fw->sceDB.disp[1], fb->pic_fmt, fb->ww, fb->hh, fw->ofs_x, fw->ofs_y);
    fw->sceDB.clear0.rgbaq.R = fw->sceDB.clear1.rgbaq.R = fw->rr;
    fw->sceDB.clear0.rgbaq.G = fw->sceDB.clear1.rgbaq.G = fw->gg;
    fw->sceDB.clear0.rgbaq.B = fw->sceDB.clear1.rgbaq.B = fw->bb;

    *(u_long *) &fw->sceDB.draw01.test1 = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    *(u_long *) &fw->sceDB.draw11.test1 = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    *(u_long *) &fw->sceDB.draw02.test2 = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    *(u_long *) &fw->sceDB.draw12.test2 = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    Cons_fb_init();
}

/*
================
Framework_setup

Prepares the first picture: empty lists for text, sprites and events, a clear screen that fades in from black, and all counters at 0
================
*/
void Framework_setup(StFramework *fw)
{
    *T0_MODE = 0x83;
    Fix_initFrame();
    Kanji_initFrame();
    Sprite_clearDraw();
    Event_init();
    sceGsSyncV(0);
    Framework_ClearFB(fw, 0, 0, 0);
    Vif1_setDefaultDma();
    Fade_ReqFadeIn(2, 1);
    gH_RemainVu1 = 0;
    gH_RemainGS = 0;
    hvDelayVu1 = 0;
    hvRemainMax = 0;
    hvEndMax = 0;
    hvDelay = 0;
    fw->odd_even = sceGsSyncV(0) ^ 1;
    fbsave_open();
}

/*
================
Framework_exit

Frees all events and the memory for saving pictures
================
*/
void Framework_exit(StFramework *fw)
{
    Event_forthFree();
    DisableIntc(INTC_VBLANK_S);
    fbsave_close();
}

/*
================
Framework_create

Empty in this release
================
*/
void Framework_create(StFramework *fw, int frame_rate)
{
}

/*
================
Framework_destroy

Empty in this release
================
*/
void Framework_destroy(StFramework *fw)
{
}

static int is_deb_menu = 1;

/*
================
Framework_debmenu

Turns the menu for debugging on or off. Nothing in this release reads it.
================
*/
void Framework_debmenu(int on)
{
    is_deb_menu = on;
}

/*
================
Framework_frameStart

Begins a picture. Finds out whether vector unit 1 needed longer than the last one lasted (`isDelayVu1`), and reads the pads.
================
*/
void Framework_frameStart(StFramework *fw)
{
    int r_vu1;

    r_vu1 = 263 - gH_RemainVu1;
    if (r_vu1 <= 0) {
        hvDelayVu1++;
        isDelayVu1 = 1;
    } else {
        isDelayVu1 = 0;
    }

    r_vu1 = gH_RemainGS;
    gH_RemainGS = 0;
    gH_RemainVu1 = 0;
    hvStart = *T0_COUNT;
    Dma_clearInterruptCnt();
    Pad_read();
    fbsave_pad();
}

/*
================
Framework_frameEntryJob

Draws what has been collected on top of the picture: sprites, text and fades. Finds out whether the program needed longer than the picture lasts
(`isDelay`).
================
*/
void Framework_frameEntryJob(StFramework *fw)
{
    Sprite_draw();
    Fix_draw();
    Kanji_draw();
    Fade_DrawVif1();
    hvEnd = *T0_COUNT;
    hvRemain = 263 - hvEnd;
    if (hvRemainMax < hvRemain) {
        hvRemainMax = hvRemain;
    }
    if (hvEndMax < hvEnd) {
        hvEndMax = hvEnd;
    }
    if (hvEnd > 261) {
        hvDelay++;
        isDelay = 1;
    } else {
        isDelay = 0;
    }
}

/*
================
Framework_frameSwap

Waits for the next picture of the television, shows what has been drawn so far, and sends off what was prepared in the meantime
================
*/
void Framework_frameSwap(StFramework *fw)
{
    fw->counter++;
    fw->counter_e++;
    fw->odd_even = sceGsSyncV(0) ^ 1;
    *T0_COUNT = 0;
    if (do_store_image) {
        do_store_image = 0;
        if (store_ptr) {
            sceGsExecStoreImage(&store_image, (u_long128 *) store_ptr);
        }
    }

    if (fw->flag & 0x02) {
        Framework_runtime_nextTB(fw);
        Framework_runtime_presetTB(fw);
        if (fw->odd_even) {
            fw->sceDB.draw11.frame1.FBP = Framework_getDrawBuff(fw) >> 5;
            fw->sceDB.draw12.frame2.FBP = Framework_getDrawBuff(fw) >> 5;
        } else {
            fw->sceDB.draw01.frame1.FBP = Framework_getDrawBuff(fw) >> 5;
            fw->sceDB.draw02.frame2.FBP = Framework_getDrawBuff(fw) >> 5;
        }
    }

    fw->sceDB.disp[0].dispfb.FBP = fw->DBUF0;
    fw->sceDB.disp[1].dispfb.FBP = fw->DBUF1;
    sceGsSetHalfOffset(fw->odd_even ? &fw->sceDB.draw11 : &fw->sceDB.draw01, fw->ofs_x, fw->ofs_y, fw->odd_even);
    sceGsSetHalfOffset2(fw->odd_even ? &fw->sceDB.draw12 : &fw->sceDB.draw02, fw->ofs_x, fw->ofs_y, fw->odd_even);
    FlushCache(WRITEBACK_DCACHE);
    sceGsSwapDBuffDc(&fw->sceDB, fw->odd_even);
    if (fw->flag & 0x02) {
        Framework_runtime_presetTB(fw);
    } else {
        Framework_runtime_presetDB(fw);
    }

    fw_vcounter++;
    Vif1_draw();
}

/*
================
Framyyework_setCopyFB3

Sets the flags anew, if bit 0 of the present ones is set. Nothing in the game calls it.
================
*/
void Framyyework_setCopyFB3(StFramework *fw, int flag)
{
    if (fw->flag & 0x01) {
        fw->flag = flag;
    }
}

/*
================
Framework_runtime_nextTB

Goes on to the next of three buffers
================
*/
void Framework_runtime_nextTB(StFramework *fw)
{
    fw->triple_cnt++;
    if (fw->triple_cnt > 2) {
        fw->triple_cnt = 0;
    }
}

/*
================
Framework_runtime_presetTB

Sets the television's registers for a screen with three buffers
================
*/
void Framework_runtime_presetTB(StFramework *fw)
{
    u_char disp_buf[3][2] = { { 2, 1 }, { 0, 2 }, { 1, 0 } };
    int dispheight;
    int fbw;    // our name

    dispheight = fw->fb->hh << 1;
    fbw = fw->fb->ww / 64;
    fw->DBUF0 = fw->fb->buf_addr[disp_buf[fw->triple_cnt][1]] >> 5;
    fw->DBUF1 = fw->fb->buf_addr[disp_buf[fw->triple_cnt][0]] >> 5;
    *GS_PMODE = SCE_GS_SET_PMODE(1, 1, 2, 1, 0, 0, 127);
    *GS_SMODE2 = 3;
    *GS_BGCOLOR = (fw->bb << 16) | (fw->gg << 8) | fw->rr;
    *GS_DISPFB1 = SCE_GS_SET_DISPFB(fw->DBUF0, fbw, 0, 0, 0);
    *GS_DISPFB2 = SCE_GS_SET_DISPFB(fw->DBUF1, fbw, 0, 0, 0);
    *GS_DISPLAY1 = SCE_GS_SET_DISPLAY(fw->disp1_dx + 636, fw->disp1_dy + 51, fw->magv, 0, 2559, dispheight - 1);
    *GS_DISPLAY2 = SCE_GS_SET_DISPLAY(fw->disp2_dx + 636, fw->disp2_dy + 50, fw->magv, 0, 2559, dispheight - 1);
    *GS_EXTWRITE = 0;
}

/*
================
Framework_runtime_presetDB

Sets the television's registers for a screen with two buffers
================
*/
void Framework_runtime_presetDB(StFramework *fw)
{
    int frm;
    int dispheight;
    int fbw;    // our name

    frm = fw->odd_even;
    dispheight = fw->fb->hh * 2;
    fbw = fw->fb->ww / 64;
    fw->DBUF0 = fw->fb->buf_addr[0] >> 5;
    fw->DBUF1 = fw->fb->buf_addr[1] >> 5;
    *GS_PMODE = SCE_GS_SET_PMODE(1, 1, 2, 1, 0, 0, 127);
    *GS_SMODE2 = 3;
    *GS_DISPFB1 = SCE_GS_SET_DISPFB((frm & 1) ? fw->DBUF1 : fw->DBUF0, fbw, 0, 0, 0);
    *GS_DISPFB2 = SCE_GS_SET_DISPFB((frm & 1) ? fw->DBUF1 : fw->DBUF0, fbw, 0, 0, 0);
    *GS_DISPLAY1 = SCE_GS_SET_DISPLAY(fw->disp1_dx + 636, fw->disp1_dy + 50, fw->magv, 0, 2559, dispheight - 1);
    *GS_DISPLAY2 = SCE_GS_SET_DISPLAY(fw->disp2_dx + 636, fw->disp2_dy + 50, fw->magv, 0, 2559, dispheight - 1);
    *GS_EXTWRITE = 0;
}

/*
================
Framework_getDrawBuff

Returns the address of the buffer that is being drawn, in the memory of the graphics synthesizer
================
*/
int Framework_getDrawBuff(StFramework *fw)
{
    if (fw->flag & 0x02) {
        return fw->fb->buf_addr[fw->triple_cnt];
    } else {
        return fw->fb->buf_addr[fw->odd_even ^ 1];
    }
}

/*
================
Framework_getDispBuff

Returns the address of the buffer that is being shown. With three buffers it is `DBUF0`, which is already divided by 32.
================
*/
int Framework_getDispBuff(StFramework *fw)
{
    if (fw->flag & 0x02) {
        return fw->DBUF0;
    } else {
        return fw->fb->buf_addr[fw->odd_even];
    }
}

/*
================
fbsave_init

Forgets everything about saving pictures
================
*/
void fbsave_init(void)
{
    memset(&tFBSave, 0, sizeof(tFBSave));
}

/*
================
fbsave_create

Allocates room for two pictures of ww by hh pixels, one for each half of the lines. Returns 0 if there is no memory.
================
*/
int fbsave_create(int ww, int hh)
{
    if (tFBSave.store_buff) {
        Qfree(tFBSave.store_buff);
    }

    tFBSave.is_create = 1;
    tFBSave.store_buff = Qalloc(ww * hh * 4 * 2 + 64);
    if (!tFBSave.store_buff) {
        return 0;
    }

    tFBSave.store_buff64 = (char *) ((int) tFBSave.store_buff & ~63);
    if ((int) tFBSave.store_buff & 63) {
        tFBSave.store_buff64 += 64;
    }

    tFBSave.store_buff64now = tFBSave.store_buff64;
    {
        int ii;

        for (ii = 0; ii < ww * hh; ii++) {
            ((int *) tFBSave.store_buff64)[ii] = 0xFFFFF0F0;
        }
    }

    tFBSave.ww = ww;
    tFBSave.hh = hh;
    tFBSave.slice = hh / 224;
    return 1;
}

/*
================
fbsave_destroy

Frees the memory for saving pictures
================
*/
void fbsave_destroy(void)
{
    if (tFBSave.is_create) {
        Qfree(tFBSave.store_buff);
        fbsave_init();
    }
}

/*
================
fbsave_start

Starts to save the next picture as file_name. type 0 takes all lines, others half the size.
================
*/
void fbsave_start(char *file_name, int type)
{
    tFBSave.ev = (StEvFBSave *) Event_request(sizeof(StEvFBSave), EvFBSave, 0x8000);
    tFBSave.ev->timer = 0;    // BUG: not tested for NULL
    tFBSave.store_buff64now = tFBSave.store_buff64;
    tFBSave.fb = 0;
    tFBSave.is_end = 0;
    tFBSave.save_counter = 0;
    tFBSave.store_cnt = 0;
    tFBSave.is_work = 1;
    tFBSave.name = file_name;
    tFBSave.type = type;
}

/*
================
fbsave_isEnd

Returns whether the picture is saved
================
*/
int fbsave_isEnd(void)
{
    return tFBSave.is_end;
}

/*
================
fbsave_isWork

Returns whether a picture is being saved
================
*/
int fbsave_isWork(void)
{
    return tFBSave.is_work;
}

/*
================
EvFBSave

Event: copies the next two pictures out of the graphics synthesizer's memory, 224 lines at a time, then writes a file. The first has the even lines, the
second the odd ones. With type 0 they are put together, otherwise each four pixels become one.
================
*/
static void EvFBSave(StEvFBSave *ev)
{
    int yy;
    char *savebuf;
    int cw;
    int ch;
    int size;
    u_char *buf1;
    u_char *buf2;
    u_char *tmp;
    int kk;
    int ii;
    int save_ww;
    int save_hh;
    u_char col[4];
    int sbw;

    if (tFBSave.fb == 0 && tFBSave.save_counter == tFBSave.slice) {
        ev->eve.flag = 0;
        savebuf = Qalloc(tFBSave.ww * tFBSave.hh * 4 * 2);
        tmp = savebuf;
        buf1 = tFBSave.store_buff64;
        sbw = tFBSave.ww * tFBSave.hh * 4;
        size = tFBSave.ww * 4;
        save_ww = tFBSave.ww;
        save_hh = tFBSave.hh;
        buf2 = &buf1[sbw];
        if (tFBSave.type == 0) {
            for (kk = 0; kk < tFBSave.hh; kk++) {
                memcpy(tmp, buf1, size);
                tmp += size;
                buf1 += size;
                memcpy(tmp, buf2, size);
                tmp += size;
                buf2 += size;
            }
            save_hh *= 2;
        } else {
            for (ch = 0; ch < tFBSave.hh; ch++) {
                for (cw = 0; cw < tFBSave.ww; cw += 2) {
                    for (ii = 0; ii < 4; ii++) {
                        col[ii] = (*buf1 + *buf2) / 2u;
                        buf1++;
                        buf2++;
                    }
                    for (ii = 0; ii < 4; ii++) {
                        col[ii] = (col[ii] + (*buf1 + *buf2) / 2u) / 2u;
                        buf1++;
                        buf2++;
                    }
                    for (ii = 0; ii < 4; ii++) {
                        *tmp = col[ii];
                        tmp++;
                    }
                }
            }
            save_ww /= 2;
        }

        WriteTGA32(tFBSave.name, savebuf, save_ww, save_hh);
        tFBSave.is_end = 1;
        tFBSave.is_work = 0;
        Qfree(savebuf);
    } else {
        sbw = tFBSave.ww / 64;
        yy = tFBSave.save_counter * 224;
        if (tFBSave.fb != 0) {
            sceGsSetDefStoreImage(&store_image, 0, sbw, SCE_GS_PSMCT32, 0, yy, tFBSave.ww, 224);
        } else {
            sceGsSetDefStoreImage(&store_image, 0, sbw, SCE_GS_PSMCT32, 0, yy + 224, tFBSave.ww, 224);
        }
        if (tFBSave.fb == 1) {
            tFBSave.save_counter++;
        }

        store_ptr = (int *) tFBSave.store_buff64now;
        tFBSave.store_buff64now += tFBSave.ww * 224 * 4;
        tFBSave.fb ^= 1;
        do_store_image = 1;
    }
}

/*
================
EvFBZSave

The same for the depths, which begin 448 lines further down. Nothing in the game calls it.
================
*/
static void EvFBZSave(StEvFBSave *ev)
{
    int yy;
    char *savebuf;
    int cw;
    int ch;
    int size;
    u_char *buf1;
    u_char *buf2;
    u_char *tmp;
    int kk;
    int ii;
    int save_ww;
    int save_hh;
    u_char col[4];
    int sbw;

    if (tFBSave.fb == 0 && tFBSave.save_counter == tFBSave.slice) {
        ev->eve.flag = 0;
        savebuf = Qalloc(tFBSave.ww * tFBSave.hh * 4 * 2);
        tmp = savebuf;
        buf1 = tFBSave.store_buff64;
        yy = tFBSave.ww * tFBSave.hh * 4;
        size = tFBSave.ww * 4;
        save_ww = tFBSave.ww;
        save_hh = tFBSave.hh;
        buf2 = &buf1[yy];
        if (tFBSave.type == 0) {
            for (kk = 0; kk < tFBSave.hh; kk++) {
                memcpy(tmp, buf1, size);
                tmp += size;
                buf1 += size;
                memcpy(tmp, buf2, size);
                tmp += size;
                buf2 += size;
            }
            save_hh *= 2;
        } else {
            for (ch = 0; ch < tFBSave.hh; ch++) {
                for (cw = 0; cw < tFBSave.ww; cw += 2) {
                    for (ii = 0; ii < 4; ii++) {
                        col[ii] = (*buf1 + *buf2) / 2u;
                        buf1++;
                        buf2++;
                    }
                    for (ii = 0; ii < 4; ii++) {
                        col[ii] = (col[ii] + (*buf1 + *buf2) / 2u) / 2u;
                        buf1++;
                        buf2++;
                    }
                    for (ii = 0; ii < 4; ii++) {
                        *tmp = col[ii];
                        tmp++;
                    }
                }
            }
            save_ww /= 2;
        }

        WriteTGA32(tFBSave.name, savebuf, save_ww, save_hh);
        tFBSave.is_end = 1;
        tFBSave.is_work = 0;
        Qfree(savebuf);
    } else {
        sbw = tFBSave.ww / 64;
        yy = tFBSave.save_counter * 224;
        if (tFBSave.fb != 0) {
            sceGsSetDefStoreImage(&store_image, 0, sbw, SCE_GS_PSMCT32, 0, yy + 448, tFBSave.ww, 224);
        } else {
            sceGsSetDefStoreImage(&store_image, 0, sbw, SCE_GS_PSMCT32, 0, yy + 448, tFBSave.ww, 224);
        }
        if (tFBSave.fb == 1) {
            tFBSave.save_counter++;
        }

        store_ptr = (int *) tFBSave.store_buff64now;
        tFBSave.store_buff64now += tFBSave.ww * 224 * 4;
        tFBSave.fb ^= 1;
        do_store_image = 1;
    }
}
