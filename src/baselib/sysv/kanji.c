// kanji.c -- Japanese text on the screen: its characters are put together in a texture every frame, and drawn from there

#include "common.h"

#define KANJI_GROUP 130    // the image group with the textures of the fonts

static int EucToJis(u_int code);
static void FntLoad(int code, u_char *pFntRom, u_int *buffer, int ww, int xx, int yy);
static int SjisToCode(u_int code);

static int KanjiFrame = 0;
int iKanjiDraw;
static StKanjiFont tKanjiFont[8];
StKanjiEnv tKanjiEnv;
short KanjiBuff[2048];
int kanjiEntryCount;
static QWdata qKanjiEnvBuff[2][16];
static QWdata qKanjiTexEnv[2][16];
static QWdata qKanjiDma[2][18];

/*
================
Kanji_init

Sets up the Japanese text: no fonts and no text yet, and for each of two frames the packets that draw it
================
*/
void Kanji_init(void)
{
    StGsAD env;
    QWdata *qptr;
    int jj;
    int ii;

    tKanjiEnv.sel_font = -1;
    tKanjiEnv.drawZ = 2;
    tKanjiEnv.rr = tKanjiEnv.gg = tKanjiEnv.bb = 128;
    tKanjiEnv.kanjiEntry = 0;
    kanjiEntryCount = 0;
    KanjiBuff[0] = -1;

    for (ii = 0; ii < 2; ii++) {
        GsAD_open(&env, qKanjiEnvBuff[ii]);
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
        qptr = &qKanjiDma[ii][0];
        qptr->ui32[0] = (env.num + 1) | DMATAG_REF;
        qptr->ui32[1] = (u_int) env.buff;
        qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qptr->ui32[3] = SCE_VIF1_SET_DIRECT(env.num + 1, 0);
    }

    for (ii = 0; ii < 2; ii++) {
        for (jj = 0; jj < 8; jj++) {
            qptr = &qKanjiDma[ii][jj * 2 + 1];
            qptr->ui32[0] = DMATAG_CNT;
            qptr->ui32[1] = 0;
            qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
            qptr->ui32[3] = 0;

            qptr = &qKanjiDma[ii][jj * 2 + 2];
            qptr->ui32[0] = DMATAG_CNT;
            qptr->ui32[1] = 0;
            qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
            qptr->ui32[3] = 0;

            tKanjiFont[jj].pBitMap = NULL;
            tKanjiFont[jj].pPattern = NULL;
        }
    }

    qptr = &qKanjiDma[0][jj * 2 + 1];
    qptr->ui32[0] = DMATAG_RET;
    qptr->ui32[1] = 0;
    qptr->ul64[1] = 0;

    qptr = &qKanjiDma[1][jj * 2 + 1];
    qptr->ui32[0] = DMATAG_RET;
    qptr->ui32[1] = 0;
    qptr->ul64[1] = 0;
}

/*
================
Kanji_getFontW

Returns the width of a character of the selected font, in pixels
================
*/
int Kanji_getFontW(void)
{
    return tKanjiFont[tKanjiEnv.sel_font].ww;
}

/*
================
Kanji_getFontH

Returns the height of a character of the selected font, in pixels
================
*/
int Kanji_getFontH(void)
{
    return tKanjiFont[tKanjiEnv.sel_font].hh;
}

/*
================
Kanji_initFrame

Begins a frame without text, in the normal colour
================
*/
void Kanji_initFrame(void)
{
    int ii;

    Kanji_setCol(128, 128, 128, 128);
    kanjiEntryCount = 0;
    KanjiBuff[0] = -1;
    for (ii = 7; ii >= 0; ii--) {
        tKanjiFont[ii].entry_len = 0;
    }
}

StPal16 sKanjiPalette = { { 0, 0x7FFF } };

/*
================
Kanji_addFont

Adds a font whose characters stand as bitmaps at FontImage, and a texture of vWidth by vHeight for those that are on the screen, ww by hh each.
Returns its number. There is room for eight, which nothing checks.
================
*/
int Kanji_addFont(void *FontImage, int ww, int hh, int vWidth, int vHeight)
{
    StGsAD env;
    QWdata *qptr;
    int ii;
    int tim;
    int entry;    // our name

    tim = Image_addFontImage(KANJI_GROUP, tKanjiEnv.kanjiEntry, vWidth, vHeight, NULL, &sKanjiPalette, 1);
    tKanjiFont[tKanjiEnv.kanjiEntry].pBitMap = Image_getImageAddress(Image_getImage(KANJI_GROUP, tim));
    tKanjiFont[tKanjiEnv.kanjiEntry].ww = ww;
    tKanjiFont[tKanjiEnv.kanjiEntry].hh = hh;
    tKanjiFont[tKanjiEnv.kanjiEntry].vWidth = vWidth;
    tKanjiFont[tKanjiEnv.kanjiEntry].vHeight = vHeight;
    tKanjiFont[tKanjiEnv.kanjiEntry].tim = tim;
    tKanjiFont[tKanjiEnv.kanjiEntry].pPattern = FontImage;
    entry = tKanjiEnv.kanjiEntry++;

    for (ii = 0; ii < 2; ii++) {
        GsAD_open(&env, &qKanjiTexEnv[ii][entry * 2]);
        GsAD_addEnv(&env, SCE_GS_TEX0_1, Image_getTEX0(Image_getImage(KANJI_GROUP, tKanjiFont[entry].tim)));
        GsAD_close(&env);

        qptr = &qKanjiDma[ii][entry * 2 + 1];
        qptr->ui32[0] = (env.num + 1) | DMATAG_REF;
        qptr->ui32[1] = (u_int) env.buff;
        qptr->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qptr->ui32[3] = SCE_VIF1_SET_DIRECT(env.num + 1, 0);
    }

    return entry;
}

/*
================
Kanji_selFont

Selects the font with the texture tim for the text that follows
================
*/
void Kanji_selFont(int tim)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        if (tKanjiFont[ii].tim == tim) {
            tKanjiEnv.sel_font = ii;
            return;
        }
    }
}

/*
================
Kanji_setZ

Sets the depth of the text that follows, here and in fix.c
================
*/
void Kanji_setZ(int zz)
{
    tKanjiEnv.drawZ = zz;
    Fix_setZ(zz);
}

/*
================
Kanji_setCol

Sets the colour of the text that follows, here and in fix.c. 128 is the normal brightness
================
*/
void Kanji_setCol(int rr, int gg, int bb, int aa)
{
    tKanjiEnv.rr = rr;
    tKanjiEnv.gg = gg;
    tKanjiEnv.bb = bb;
    tKanjiEnv.aa = aa;
    Fix_setCol(rr, gg, bb, aa);
}

/*
================
Kanji_getCol

Writes the colour of the text into col: red, green, blue, alpha
================
*/
void Kanji_getCol(int *col)
{
    col[0] = tKanjiEnv.rr;
    col[1] = tKanjiEnv.gg;
    col[2] = tKanjiEnv.bb;
    col[3] = tKanjiEnv.aa;
}

/*
================
Kanji_setBright

Sets the red, green, blue and alpha of the text that follows to the same value, here and in fix.c
================
*/
void Kanji_setBright(int rr)
{
    tKanjiEnv.rr = tKanjiEnv.gg = tKanjiEnv.bb = tKanjiEnv.aa = rr;
    Fix_setBright(rr);
}

/*
================
Kanji_putRGBA

Writes a text at (xx, yy) in a colour, which stays
================
*/
void Kanji_putRGBA(int xx, int yy, char *str, int rr, int gg, int bb, int aa)
{
    Kanji_setCol(rr, gg, bb, aa);
    Kanji_put(xx, yy, str);
}

/*
================
Kanji_print

Writes a text at (xx, yy), put together like that of printf()
================
*/
void Kanji_print(int xx, int yy, char *format, ...)
{
    char tmp[256];
    va_list ap;    // our name

    va_start(ap, format);
    vsprintf(tmp, format, ap);
    Kanji_put(xx, yy, tmp);
}

/*
================
Kanji_put

Writes a text at (xx, yy) in this frame, with the font, colour and depth that are set. It has to be all Japanese, two bytes for each character;
one that begins with a letter goes to Fix_put().
================
*/
void Kanji_put(int xx, int yy, char *str)
{
    StKanjiEntry *entry = (StKanjiEntry *) &KanjiBuff[kanjiEntryCount];
    char *cptr = (char *) &KanjiBuff[kanjiEntryCount + 6];
    int len;

    if ((*str & 0x80) == 0) {
        Fix_put(xx, yy, str);
        return;
    }

    len = strlen(str) + 1;

    KanjiBuff[kanjiEntryCount + (len >> 1) + 6] = 0;

    tKanjiFont[tKanjiEnv.sel_font].entry_len += len;

    entry->xx = pDefaultGC->fw.ofs_x + xx;
    entry->yy = pDefaultGC->fw.ofs_y + yy;
    entry->rr = tKanjiEnv.rr;
    entry->gg = tKanjiEnv.gg;
    entry->bb = tKanjiEnv.bb;
    entry->aa = tKanjiEnv.aa;
    entry->zz = tKanjiEnv.drawZ;
    entry->font = tKanjiEnv.sel_font;

    strcpy(cptr, str);

    kanjiEntryCount += 6 + (len >> 1) + (len & 1);
    KanjiBuff[kanjiEntryCount] = -1;
}

/*
================
Kanji_makeReglist

Turns the texts of this frame into packets, one sprite for each character, and draws their characters into the textures of their fonts
================
*/
void Kanji_makeReglist(void)
{
    QWdata *qptr;
    GsRegster *greg;
    StKanjiEntry *entry;
    long *lptr;
    int xx;
    int yy;
    int ww;
    int hh;
    int half;
    short *buff = KanjiBuff;
    int font = -1;
    int put_num[8];
    u_int ccU;
    int num;
    int nPut = -1;
    int rr;
    int gg;
    int bb;
    int aa;
    int zz;
    int py;
    int ii;
    int vWidth;
    long *lpFB[8];
    QWdata *dma;    // our name

    qptr = Mem_getKanjiBuff(KanjiFrame);
    lptr = (long *) (qptr + 1);

    for (ii = 0; ii < 8; ii++) {
        lpFB[ii] = lptr + 2;
        lptr += tKanjiFont[ii].entry_len * 6 + ii * 2 + 2;
    }

    for (ii = 7; ii >= 0; ii--) {
        put_num[ii] = 0;
    }

    ww = hh = half = 0;
    vWidth = 0;

    while (1) {
        if (*buff < 0) {
            break;
        }

        entry = (StKanjiEntry *) buff;
        if (entry->font >= 8) {
            entry->font = 0;
            break;
        }

        xx = entry->xx;
        yy = entry->yy;
        zz = 0xFFFFF8 - entry->zz;
        rr = entry->rr;
        gg = entry->gg;
        bb = entry->bb;
        aa = entry->aa;

        if (font != entry->font) {
            ww = tKanjiFont[entry->font].ww;
            hh = tKanjiFont[entry->font].hh;
            half = hh >> 1;
            vWidth = tKanjiFont[entry->font].vWidth / ww;
            font = entry->font;
            nPut = 0;
        }

        buff += 6;
        num = 0;
        py = yy + 1;
        while (1) {
            ccU = ((u_char *) buff)[num * 2];
            num++;
            nPut++;
            if (ccU == 0 && ((u_char *) buff)[(num - 1) * 2 + 1] == 0) {
                buff += ((num * 2) >> 1) + ((num * 2) & 1);
                put_num[font] += num - 1;
                break;
            }

            ccU = (ccU << 8) | ((u_char *) buff)[(num - 1) * 2 + 1];
            greg = (GsRegster *) lpFB[entry->font];

            greg[0].us16[0] = (((nPut - 1) & (vWidth - 1)) * ww) << 4;
            greg[0].us16[1] = (((nPut - 1) / vWidth) * hh) << 4;

            greg[2].us16[0] = xx << 4;
            greg[2].us16[1] = py << 4;
            greg[2].ui32[1] = zz;

            greg[3].us16[0] = (((nPut - 1) & (vWidth - 1)) * ww + ww) << 4;
            greg[3].us16[1] = (((nPut - 1) / vWidth) * hh + hh) << 4;

            greg[4].uc8[0] = rr;
            greg[4].uc8[1] = gg;
            greg[4].uc8[2] = bb;
            greg[4].uc8[3] = aa;

            greg[5].us16[0] = (xx + ww) << 4;
            greg[5].us16[1] = (py + half) << 4;
            greg[5].ui32[1] = zz;

            xx += ww;
            lpFB[entry->font] += 6;
            FntLoad(ccU, (u_char *) tKanjiFont[entry->font].pPattern, (u_int *) tKanjiFont[entry->font].pBitMap,
                    tKanjiFont[entry->font].vWidth / 16, (nPut - 1) % 32, (nPut - 1) / 32);
        }
    }

    lptr = (long *) (qptr + 1);
    for (ii = 0; ii < 8; ii++) {
        lpFB[ii] = lptr;
        lptr += tKanjiFont[ii].entry_len * 6 + ii * 2 + 2;

        qptr = (QWdata *) lpFB[ii];
        qptr->ul128 = 0;
        qptr->ul64[0] = SCE_GIF_SET_TAG(put_num[ii] * 2, 1, 0, 0, SCE_GIF_REGLIST, 3);
        qptr->ul64[1] = SCE_GS_UV | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZ2 << 8);

        dma = &qKanjiDma[KanjiFrame][ii * 2 + 2];
        if (put_num[ii] == 0) {
            dma->ui32[0] = DMATAG_CNT;
            dma->ui32[1] = 0;
            dma->ul64[1] = 0;
        } else {
            dma->ui32[0] = (put_num[ii] * 3 + 1) | DMATAG_REF;
            dma->ui32[1] = (u_int) qptr;
            dma->ui32[2] = 0;
            dma->ui32[3] = SCE_VIF1_SET_DIRECT(put_num[ii] * 3 + 1, 0);
        }
    }

    kanjiEntryCount = 0;
    KanjiBuff[0] = -1;
}

/*
================
Kanji_entryFontTrans

Sends the textures of all fonts to the graphics synthesizer
================
*/
void Kanji_entryFontTrans(void)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        if (tKanjiFont[ii].pBitMap) {
            Image_entryTrans(Image_getImage(KANJI_GROUP, tKanjiFont[ii].tim));
        }
    }
}

/*
================
Kanji_draw

Draws the texts of this frame, and begins the next one
================
*/
void Kanji_draw(void)
{
    Kanji_makeReglist();
    Kanji_entryFontTrans();
    Vif1_entryDmaCall(qKanjiDma[KanjiFrame]);
    KanjiFrame ^= 1;
    Kanji_initFrame();
}

/*
================
kanji_destroy

Deletes the textures of the fonts
================
*/
void kanji_destroy(void)
{
    Image_deleteGroup(KANJI_GROUP);
}

/*
================
Kanji_dropEntry

Takes out all texts of this frame. No font is selected afterwards.
================
*/
void Kanji_dropEntry(void)
{
    int ii;

    kanjiEntryCount = 0;
    tKanjiEnv.sel_font = -1;
    for (ii = 7; ii >= 0; ii--) {
        tKanjiFont[ii].entry_len = 0;
    }
    KanjiBuff[0] = -1;
}

/*
================
FntLoad

Draws the character code into a texture of 4 bits: 15 by 15 pixels, two bytes a line, into a field of 16 by 16. xx and yy count such fields, and ww is
how many of them the texture has side by side.
================
*/
static void FntLoad(int code, u_char *pFntRom, u_int *buffer, int ww, int xx, int yy)
{
    int ii;
    int jj;
    int base;
    u_int bufferTmp;
    u_char romTmp;

    code = SjisToCode(code);
    code *= 30;

    for (ii = 0, pFntRom += code; ii < 15; pFntRom += 2, ii++) {
        base = ii * ww * 2;
        base += xx * 2;
        base += yy * ww * 32;
        bufferTmp = 0;
        romTmp = *pFntRom;

        for (jj = 0; jj < 8; jj++) {
            bufferTmp |= ((romTmp >> (7 - jj)) & 1) << (jj * 4);
        }

        buffer[base] = bufferTmp;
        bufferTmp = 0;
        romTmp = pFntRom[1];

        for (jj = 0; jj < 7; jj++) {
            bufferTmp |= ((romTmp >> (7 - jj)) & 1) << (jj * 4);
        }

        buffer[++base] = bufferTmp;
    }

    base = 15 * ww * 2;
    base += xx * 2;
    base += yy * ww * 32;

    *(u_long *) &buffer[base] = 0;
}

/*
================
EucToJis

Turns the EUC code of a character into its JIS code
================
*/
static int EucToJis(u_int code)
{
    int jis = code & 0x7F7F;    // our name

    return jis;
}

/*
================
SjisToCode

Turns the EUC code of a character, not one of Shift-JIS, into its place in the font, which leaves out the gaps of the JIS table
================
*/
static int SjisToCode(u_int code)
{
    u_int low;
    u_int jis;    // our name

    jis = EucToJis(code);
    low = (jis & 0xFF) - 0x21;
    code = ((jis >> 8) - 0x21) * 94 + low;

    if (jis < 0x3000) {
        if (jis >= 0x222F) {
            code -= 11;
        }
        if (jis >= 0x2242) {
            code -= 8;
        }
        if (jis >= 0x2251) {
            code -= 11;
        }
        if (jis >= 0x226B) {
            code -= 7;
        }
        if (jis >= 0x227A) {
            code -= 5;
        }
        if (jis >= 0x2322) {
            code -= 14;
        }
        if (jis >= 0x2340) {
            code -= 7;
        }
        if (jis >= 0x2361) {
            code -= 6;
        }
        if (jis >= 0x237B) {
            code -= 4;
        }
        if (jis >= 0x2474) {
            code -= 11;
        }
        if (jis >= 0x2577) {
            code -= 8;
        }
        if (jis >= 0x2639) {
            code -= 8;
        }
        if (jis >= 0x2659) {
            code -= 35;
        }
        if (jis >= 0x2742) {
            code -= 15;
        }
        if (jis >= 0x2772) {
            code -= 16;
        }
    } else {
        code -= 886;
    }

    return code;
}

/*
================
Kanji_putBright

Writes a text at (xx, yy) with red, green, blue and alpha set to the same value, which stay
================
*/
void Kanji_putBright(int xx, int yy, char *str, int bright)
{
    Kanji_putRGBA(xx, yy, str, bright, bright, bright, bright);
}
