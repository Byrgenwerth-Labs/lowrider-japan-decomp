// cons.c -- consoles: up to eight windows of text on the screen, for debugging

#include "common.h"

static int getStringLen(char *str);

static char cIndentChar[7] = "MWZmwz";    // letters that take more room than the others
StConsole tConsole[8];
int iConsoleUse;

/*
================
Cons_init

All consoles are closed, and begin at the upper left corner of the screen
================
*/
void Cons_init(void)
{
    int ii;

    iConsoleUse = 0;
    for (ii = 0; ii < 8; ii++) {
        tConsole[ii].frame_xx = -(pDefaultGC->fb.ww >> 1) + 8;
        tConsole[ii].frame_yy = -(pDefaultGC->fb.hh >> 1) + 8;
        tConsole[ii].xx = 0;
        tConsole[ii].yy = 0;
        tConsole[ii].zz = 1;
        tConsole[ii].id = -1;
        tConsole[ii].font = -1;
    }
}

/*
================
Cons_fb_init

The same corner again, for a screen that has another size now
================
*/
void Cons_fb_init(void)
{
    int ii;

    iConsoleUse = 0;
    for (ii = 0; ii < 8; ii++) {
        tConsole[ii].frame_xx = -(pDefaultGC->fb.ww >> 1) + 8;
        tConsole[ii].frame_yy = -(pDefaultGC->fb.hh >> 1) + 8;
    }
}

/*
================
Cons_selFont
================
*/
void Cons_selFont(int cons, int font)
{
    tConsole[cons].font = font;
}

/*
================
Cons_locate
================
*/
void Cons_locate(int cons, int xx, int yy)
{
    tConsole[cons].xx = xx;
    tConsole[cons].yy = yy;
}

/*
================
Cons_open

Returns the number of a free console, or -1. A position of -1 leaves it where it is.
================
*/
int Cons_open(int font, int xx, int yy)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        if (tConsole[ii].id < 0) {
            if (xx != -1) {
                tConsole[ii].frame_xx = xx - pDefaultGC->fw.ofs_x;
            }
            if (yy != -1) {
                tConsole[ii].frame_yy = yy - pDefaultGC->fw.ofs_y;
            }
            tConsole[ii].font = font;
            tConsole[ii].id = ii;
            iConsoleUse++;
            return ii;
        }
    }

    return -1;
}

/*
================
Cons_close
================
*/
void Cons_close(int cons)
{
    tConsole[cons].id = -1;
    iConsoleUse--;
}

/*
================
Cons_printf
================
*/
void Cons_printf(int cons, char *format, ...)
{
    char tmp[512];
    va_list ap;    // our name

    va_start(ap, format);
    vsprintf(tmp, format, ap);
    Cons_put(cons, tmp);
}

/*
================
getStringLen

How many characters wide a text is, with a little more for its broad letters
================
*/
static int getStringLen(char *str)
{
    int len;
    int add;
    int ii;
    int kk;

    add = 0;
    len = strlen(str);
    for (ii = 0; ii < 6; ii++) {
        for (kk = 0; kk < len; kk++) {
            if (str[kk] == cIndentChar[ii]) {
                add++;
            }
        }
    }

    add += len * 2;

    return len + add / Fix_getFontW();
}

/*
================
Cons_put

Writes a text where the last one ended, one piece for each line. Only a newline at the end of a piece moves on to the next line.
================
*/
void Cons_put(int cons, char *str)
{
    int xx;
    int yy;
    char tmp2[512];
    char *cptr;
    char *cptr_n;
    int loop;
    int px;
    int py;
    int fw;
    int fh;

    loop = 1;
    xx = tConsole[cons].xx;
    yy = tConsole[cons].yy;

    Fix_setZ(0);
    Fix_selFont(Fix_getSysFontGroup(), tConsole[cons].font);
    fh = Fix_getFontH() >> 1;
    fw = Fix_getFontW();

    strcpy(tmp2, str);

    for (cptr = tmp2; *cptr; cptr = cptr_n) {
        cptr_n = cptr;
        while (1) {
            if (*cptr_n == '\0') {
                cptr_n = NULL;
                break;
            }
            if (*cptr_n == '\n') {
                break;
            }
            cptr_n++;
        }

        px = xx + tConsole[cons].frame_xx;
        py = yy + tConsole[cons].frame_yy;

        if (cptr_n) {
            *cptr_n = '\0';
            cptr_n++;
            xx = 0;
            yy += fh;
            if (fh < 10) {
                yy++;
            }
        } else {
            loop = 0;
            xx += getStringLen(cptr) * fw + fw;
            cptr_n = cptr + strlen(cptr) + 1;
        }
        Fix_put(px, py, cptr);

        if (!loop) {
            break;
        }
    }

    tConsole[cons].xx = xx;
    tConsole[cons].yy = yy;
}
