// fix.c -- text on the screen in up to eight fonts whose letters are all of the same width

#include "common.h"

static int FixFrame = 0;
int iFixDraw;
StFixEnv tFixEnv;
StFont tFixFont[8];
static short fixBuff[2048];
int entryCount;
static QWdata qFixEnvBuffDB[2][8];
static QWdata qFixTexEnvDB[2][16];
static QWdata qFixDmaDB[2][32];
static StSysFont tSysFont;

/*
================
Fix_init

Sets up the text: no fonts and no text yet, and for each of two frames the packets that draw it
================
*/
void Fix_init(void)
{
    StGsAD env;
    QWdata *qptr;
    int ii;
    int jj;

    tFixEnv.sel_font = -1;
    tFixEnv.drawZ = 2;
    tFixEnv.aa = tFixEnv.rr = tFixEnv.gg = tFixEnv.bb = 128;
    tFixEnv.fontEntry = 0;
    entryCount = 0;
    fixBuff[0] = -1;

    for (ii = 0; ii < 8; ii++) {
        tFixFont[ii].grp_id = -1;
        tFixFont[ii].pic_id = -1;
    }

    for (ii = 0; ii < 2; ii++) {
        GsAD_open(&env, qFixEnvBuffDB[ii]);
        GsAD_addEnv(&env, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
        GsAD_addEnv(&env, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
        GsAD_addEnv(&env, SCE_GS_PABE, 0);
        GsAD_addEnv(&env, SCE_GS_TEXA, SCE_GS_SET_TEXA(128, 1, 0));
        GsAD_addEnv(&env, SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 0, 0));
        GsAD_addEnv(&env, SCE_GS_PRMODECONT, SCE_GS_SET_PRMODECONT(1));
        GsAD_addEnv(&env, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
        GsAD_addEnv(&env, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
        GsAD_close(&env);
    }

    for (ii = 0; ii < 2; ii++) {
        qptr = &qFixDmaDB[ii][0];
        qptr->ui32[0] = (env.num + 1) | DMATAG_REF;
        qptr->ui32[1] = (u_int) env.buff;
        qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qptr->ui32[3] = SCE_VIF1_SET_DIRECT(env.num + 1, 0);
    }

    for (ii = 0; ii < 2; ii++) {
        for (jj = 0; jj < 8; jj++) {
            qptr = &qFixDmaDB[ii][jj * 2 + 1];
            qptr->ui32[0] = DMATAG_CNT;
            qptr->ui32[1] = 0;
            qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
            qptr->ui32[3] = 0;

            qptr = &qFixDmaDB[ii][jj * 2 + 2];
            qptr->ui32[0] = DMATAG_CNT;
            qptr->ui32[1] = 0;
            qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
            qptr->ui32[3] = 0;
        }
    }

    qptr = &qFixDmaDB[0][jj * 2 + 1];
    qptr->ui32[0] = DMATAG_RET;
    qptr->ui32[1] = 0;
    qptr->ul64[1] = 0;

    qptr = &qFixDmaDB[1][jj * 2 + 1];
    qptr->ui32[0] = DMATAG_RET;
    qptr->ui32[1] = 0;
    qptr->ul64[1] = 0;
}

/*
================
Fix_getFontW

Returns the width of a letter of the selected font, in pixels
================
*/
int Fix_getFontW(void)
{
    return tFixFont[tFixEnv.sel_font].ww;
}

/*
================
Fix_getFontH

Returns the height of a letter of the selected font, in pixels
================
*/
int Fix_getFontH(void)
{
    return tFixFont[tFixEnv.sel_font].hh;
}

/*
================
Fix_initFrame

Begins a frame without text, in the normal colour
================
*/
void Fix_initFrame(void)
{
    int ii;

    Fix_setCol(128, 128, 128, 128);
    entryCount = 0;
    fixBuff[0] = -1;
    for (ii = 7; ii >= 0; ii--) {
        tFixFont[ii].entry_len = 0;
    }
}

/*
================
Fix_addFont

Adds a font: the image pic_id of the group grp_id, with 16 letters of ww by hh pixels side by side. Returns 1, or 0 when there are eight already.
================
*/
int Fix_addFont(int grp_id, int pic_id, int ww, int hh)
{
    StGsAD env;
    QWdata *qptr;    // our name
    int jj;
    int ii;

    if (tFixEnv.fontEntry == 8) {
        return 0;
    }

    for (jj = 0; jj < 8; jj++) {
        if (tFixFont[jj].grp_id == -1) {
            if (tFixFont[jj].pic_id == -1) {
                break;
            }
        }
    }

    tFixFont[jj].grp_id = grp_id;
    tFixFont[jj].pic_id = pic_id;
    tFixFont[jj].ww = ww;
    tFixFont[jj].hh = hh;
    tFixEnv.fontEntry++;

    for (ii = 0; ii < 2; ii++) {
        GsAD_open(&env, &qFixTexEnvDB[ii][jj * 2]);
        GsAD_addEnv(&env, SCE_GS_TEX0_1, Image_getTEX0(Image_getImage(grp_id, tFixFont[jj].pic_id)));
        GsAD_close(&env);

        qptr = &qFixDmaDB[ii][jj * 2 + 1];
        qptr->ui32[0] = (env.num + 1) | DMATAG_REF;
        qptr->ui32[1] = (u_int) env.buff;
        qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qptr->ui32[3] = SCE_VIF1_SET_DIRECT(env.num + 1, 0);
    }

    return 1;
}

/*
================
Fix_deleteFont

Takes out the font with the image pic_id of the group grp
================
*/
void Fix_deleteFont(int grp, int pic_id)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        if (tFixFont[ii].grp_id == grp) {
            if (tFixFont[ii].pic_id == pic_id) {
                tFixFont[ii].grp_id = -1;
                tFixFont[ii].pic_id = -1;
                tFixFont[ii].ww = 0;
                tFixFont[ii].hh = 0;
                tFixEnv.fontEntry--;
                return;
            }
        }
    }
}

/*
================
Fix_selFont

Selects the font with the image pic_id of the group grp for the text that follows. Nothing changes when there is none.
================
*/
void Fix_selFont(int grp, int pic_id)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        if (tFixFont[ii].grp_id == grp) {
            if (tFixFont[ii].pic_id == pic_id) {
                tFixEnv.sel_font = ii;
                return;
            }
        }
    }
}

/*
================
Fix_setZ

Sets the depth of the text that follows. 0 is in front, larger numbers lie behind it
================
*/
void Fix_setZ(int zz)
{
    tFixEnv.drawZ = zz;
}

/*
================
Fix_setCol

Sets the colour of the text that follows. 128 is the normal brightness
================
*/
void Fix_setCol(int rr, int gg, int bb, int aa)
{
    tFixEnv.rr = rr;
    tFixEnv.gg = gg;
    tFixEnv.bb = bb;
    tFixEnv.aa = aa;
}

/*
================
Fix_getCol

Writes the colour of the text into col: red, green, blue, alpha
================
*/
void Fix_getCol(int *col)
{
    col[0] = tFixEnv.rr;
    col[1] = tFixEnv.gg;
    col[2] = tFixEnv.bb;
    col[3] = tFixEnv.aa;
}

/*
================
Fix_setBright

Sets the red, green, blue and alpha of the text that follows to the same value
================
*/
void Fix_setBright(int rr)
{
    tFixEnv.rr = rr;
    tFixEnv.gg = rr;
    tFixEnv.bb = rr;
    tFixEnv.aa = rr;
}

/*
================
Fix_putRGBA

Writes a text at (xx, yy) in a colour, which stays
================
*/
void Fix_putRGBA(int xx, int yy, char *str, int rr, int gg, int bb, int aa)
{
    Fix_setCol(rr, gg, bb, aa);
    Fix_put(xx, yy, str);
}

/*
================
Fix_print

Writes a text at (xx, yy), put together like that of printf()
================
*/
void Fix_print(int xx, int yy, char *format, ...)
{
    char tmp[256];
    va_list ap;    // our name

    va_start(ap, format);
    vsprintf(tmp, format, ap);
    Fix_put(xx, yy, tmp);
}

/*
================
Fix_printCenter

Writes a text like Fix_print(), with its middle at xx
================
*/
void Fix_printCenter(int xx, int yy, char *format, ...)
{
    char tmp[256];
    int len;
    va_list ap;    // our name

    va_start(ap, format);
    vsprintf(tmp, format, ap);
    len = ((strlen(tmp) - 1) * Fix_getFontW()) >> 1;
    Fix_put(xx - len, yy, tmp);
}

/*
================
Fix_printRight

Writes a text like Fix_print(), with its end at xx
================
*/
void Fix_printRight(int xx, int yy, char *format, ...)
{
    char tmp[256];
    int len;
    va_list ap;    // our name

    va_start(ap, format);
    vsprintf(tmp, format, ap);
    len = (strlen(tmp) - 1) * Fix_getFontW();
    Fix_put(xx - len, yy, tmp);
}

/*
================
Fix_put

Writes a text at (xx, yy) in this frame, with the font, colour and depth that are set
================
*/
void Fix_put(int xx, int yy, char *str)
{
    StEntry *entry = (StEntry *) &fixBuff[entryCount];
    char *cptr = (char *) &fixBuff[entryCount + 6];
    int len = strlen(str) + 1;

    tFixFont[tFixEnv.sel_font].entry_len += len;

    entry->xx = pDefaultGC->fw.ofs_x + xx;
    entry->yy = pDefaultGC->fw.ofs_y + yy;

    entry->rr = tFixEnv.rr;
    entry->gg = tFixEnv.gg;
    entry->bb = tFixEnv.bb;
    entry->aa = tFixEnv.aa;
    entry->zz = tFixEnv.drawZ;
    entry->font = tFixEnv.sel_font;

    strcpy(cptr, str);

    entryCount += 6 + (len >> 1) + (len & 1);
    fixBuff[entryCount] = -1;
}

/*
================
Fix_makeReglist

Turns the texts of this frame into packets, one sprite for each letter, sorted by their fonts
================
*/
void Fix_makeReglist(void)
{
    QWdata *qptr;
    QWdata *qDma;    // our name
    GsRegster *greg;
    StEntry *entry;
    long *lptr;
    int xx;
    int yy;
    int ww;
    int hh;
    int half;
    short *buff = fixBuff;
    int font = -1;
    int put_num[8];
    int cc;
    int num;
    int rr;
    int gg;
    int bb;
    int aa;
    int zz;
    int ii;
    long *lpFB[8];

    qptr = Mem_getFixBuff(FixFrame);
    lptr = (long *) (qptr + 1);
    for (ii = 0; ii < 8; ii++) {
        lpFB[ii] = lptr + 2;
        lptr += (tFixFont[ii].entry_len * 3 + ii + 1) * 2;
    }

    for (ii = 7; ii >= 0; ii--) {
        put_num[ii] = 0;
    }

    ww = hh = half = 0;

    while (1) {
        if (*buff < 0) {
            break;
        }

        entry = (StEntry *) buff;
        xx = entry->xx;
        yy = entry->yy;
        zz = 0xFFFFF8 - entry->zz;
        rr = entry->rr;
        gg = entry->gg;
        bb = entry->bb;
        aa = entry->aa;

        if (font != entry->font) {
            ww = tFixFont[entry->font].ww;
            hh = tFixFont[entry->font].hh;
            half = hh >> 1;
            font = entry->font;
        }

        buff += 6;
        num = 0;
        while (1) {
            cc = *((u_char *) buff + num);
            num++;
            if (cc == 0) {
                buff += (num >> 1) + (num & 1);
                put_num[font] += num - 1;
                break;
            }

            cc -= 0x20;
            if (cc < 0) {
                cc = 0x20;
            }

            greg = (GsRegster *) lpFB[entry->font];
            greg[0].us16[0] = ((cc & 0xF) * ww) << 4;
            greg[0].us16[1] = ((cc >> 4) * hh) << 4;

            greg[2].us16[0] = xx << 4;
            greg[2].us16[1] = yy << 4;
            greg[2].ui32[1] = zz;

            greg[3].us16[0] = ((cc & 0xF) * ww + ww) << 4;
            greg[3].us16[1] = ((cc >> 4) * hh + hh) << 4;

            greg[4].uc8[0] = rr;
            greg[4].uc8[1] = gg;
            greg[4].uc8[2] = bb;
            greg[4].uc8[3] = aa;

            greg[5].us16[0] = (xx + ww - 1) << 4;
            greg[5].us16[1] = (yy + half) << 4;
            greg[5].ui32[1] = zz;

            xx = xx + ww - 2;
            lpFB[entry->font] += 6;
        }
    }

    lptr = (long *) (qptr + 1);
    for (ii = 0; ii < 8; ii++) {
        lpFB[ii] = lptr;
        lptr += (tFixFont[ii].entry_len * 3 + ii + 1) * 2;

        qptr = (QWdata *) lpFB[ii];
        qptr->ul128 = 0;
        qptr->ul64[0] = SCE_GIF_SET_TAG(put_num[ii] * 2, 1, 0, 0, SCE_GIF_REGLIST, 3);
        qptr->ul64[1] = SCE_GS_UV | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZ2 << 8);

        qDma = &qFixDmaDB[FixFrame][ii * 2 + 2];
        if (put_num[ii] == 0) {
            qDma->ui32[0] = DMATAG_CNT;
            qDma->ui32[1] = 0;
            qDma->ul64[1] = 0;
        } else {
            qDma->ui32[0] = (put_num[ii] * 3 + 1) | DMATAG_REF;
            qDma->ui32[1] = (u_int) qptr;
            qDma->ui32[2] = 0;
            qDma->ui32[3] = SCE_VIF1_SET_DIRECT(put_num[ii] * 3 + 1, 0);
        }
    }

    entryCount = 0;
    fixBuff[0] = -1;
}

/*
================
Fix_draw

Draws the texts of this frame, and begins the next one
================
*/
void Fix_draw(void)
{
    Vif1_Tex1RepeatOFF();
    Fix_makeReglist();
    Vif1_entryDmaCall(qFixDmaDB[FixFrame]);
    FixFrame ^= 1;
    Fix_initFrame();
}

/*
================
Fix_initSystemFont

Remembers the image group and the images of the three fonts of the system: small, medium and large
================
*/
void Fix_initSystemFont(int group, int cons_font_s, int cons_font_m, int cons_font_l)
{
    tSysFont.group = group;
    tSysFont.font_s = cons_font_s;
    tSysFont.font_m = cons_font_m;
    tSysFont.font_l = cons_font_l;
}

/*
================
Fix_getSysFontGroup

Returns the image group of the system fonts
================
*/
int Fix_getSysFontGroup(void)
{
    return tSysFont.group;
}

/*
================
Fix_getSysFontS

Returns the image of the small system font
================
*/
int Fix_getSysFontS(void)
{
    return tSysFont.font_s;
}

/*
================
Fix_getSysFontM

Returns the image of the medium system font
================
*/
int Fix_getSysFontM(void)
{
    return tSysFont.font_m;
}

/*
================
Fix_getSysFontL

Returns the image of the large system font
================
*/
int Fix_getSysFontL(void)
{
    return tSysFont.font_l;
}

/*
================
Fix_putBright

Writes a text at (xx, yy) with red, green, blue and alpha set to the same value, which stay
================
*/
void Fix_putBright(int xx, int yy, char *str, int bright)
{
    Fix_putRGBA(xx, yy, str, bright, bright, bright, bright);
}
