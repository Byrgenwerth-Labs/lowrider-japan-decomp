// 4paint.c -- the paint program of the tuning shop: the player paints a mural for his car, on a canvas of 256 x 256 points. It has five windows: the
// whole canvas with a box around the part that is enlarged, that part, the tools, and the colours or the stamps. A pen follows the pad and the mouse.
// The last part of the file, Sample_...(), is a second screen for looking at stamps that was never finished; nothing goes there.

#include "common.h"

int stamp_texTbl[] = { 2, 3, 4 };
StTexture tPenImage[] = {
    { 38, 0, 21, 22, 64, 1 },
    { 21, 0, 17, 17, 64, 1 },
    { 22, 22, 19, 25, 64, 1 },
    { 0, 22, 22, 25, 64, 1 },
    { 0, 0, 21, 22, 64, 1 }
};
StTexture tCWindowImage = { 12, 17, 263, 290, 64, 0 };
StTexture tCWakuImage = { 224, 125, 27, 27, 64, 3 };
StPoint tCWaku_pos = { 0, 0, 27, 27 };
StTexture tCanvasImage = { 0, 0, 256, 256, 63, 0 };
StPoint tCanvas_pos = { 4, 32, 256, 256 };
StTexture tDWindowImage = { 275, 64, 223, 367, 64, 0 };
StTexture tExpanImage[] = {
    { 189, 0, 18, 14, 64, 2 },
    { 207, 0, 18, 14, 64, 2 },
    { 225, 0, 18, 14, 64, 2 }
};
StPoint tExp_pos[] = {
    { 62, 10, 20, 18 },
    { 90, 10, 20, 18 },
    { 118, 10, 20, 18 }
};
StTexture tDrawCvsImage = { 0, 0, 256, 256, 63, 0 };
StTexture tPWindowImage = { 11, 307, 265, 126, 64, 0 };
StTexture tSpnRgbImage[2] = {
    { 190, 29, 9, 11, 64, 2 },
    { 203, 29, 9, 11, 64, 2 }
};
StPoint tSpnRgb_pos[2][3][2] = {
    {
        {
            { 122, 67, 9, 11 },
            { 181, 67, 9, 11 }
        },
        {
            { 122, 87, 9, 11 },
            { 181, 87, 9, 11 }
        },
        {
            { 122, 107, 9, 11 },
            { 181, 107, 9, 11 }
        }
    },
    {
        {
            { 192, 67, 9, 11 },
            { 251, 67, 9, 11 }
        },
        {
            { 192, 87, 9, 11 },
            { 251, 87, 9, 11 }
        },
        {
            { 192, 107, 9, 11 },
            { 251, 107, 9, 11 }
        }
    }
};
StTexture tSldrRgbImage = { 199, 29, 4, 10, 64, 2 };
int sldr_defPos[2] = { 131, 203 };
StPoint tSldrRgb_pos[2][3] = {
    {
        { 154, 68, 4, 10 },
        { 154, 88, 4, 10 },
        { 154, 108, 4, 10 }
    },
    {
        { 225, 68, 4, 10 },
        { 225, 88, 4, 10 },
        { 225, 108, 4, 10 }
    }
};
StPoint tSldrCap_Search[2][3] = {
    {
        { 131, 66, 46, 14 },
        { 131, 85, 46, 14 },
        { 131, 105, 46, 14 }
    },
    {
        { 203, 66, 46, 14 },
        { 203, 85, 46, 14 },
        { 203, 105, 46, 14 }
    }
};
StTexture tRGBCapImage = { 221, 32, 35, 32, 64, 2 };
StTexture tHSBImage = { 0, 0, 100, 100, 63, 1 };
StPoint tHsb_pos = { 20, 18, 100, 100 };
StTexture tDecPltImage = { 0, 0, 24, 24, -1, -1 };
StPoint tDecPlt_pos[2] = {
    { 150, 30, 26, 26 },
    { 221, 30, 26, 26 }
};
StPoint tHsbHue_pos = { 5, 19, 13, 97 };
StTexture tTWindowImage = { 275, 16, 223, 48, 64, 0 };
StTexture tTlBoxIcon[][2] = {
    {
        { 27, 0, 27, 36, 64, 2 },
        { 27, 36, 27, 36, 64, 2 }
    },
    {
        { 54, 0, 27, 36, 64, 2 },
        { 54, 36, 27, 36, 64, 2 }
    },
    {
        { 81, 0, 27, 36, 64, 2 },
        { 81, 36, 27, 36, 64, 2 }
    },
    {
        { 108, 0, 27, 36, 64, 2 },
        { 108, 36, 27, 36, 64, 2 }
    },
    {
        { 0, 0, 27, 36, 64, 2 },
        { 0, 36, 27, 36, 64, 2 }
    },
    {
        { 162, 0, 27, 36, 64, 2 },
        { 162, 36, 27, 36, 64, 2 }
    },
    {
        { 135, 0, 27, 36, 64, 2 },
        { 135, 36, 27, 36, 64, 2 }
    }
};
StPoint tTlBox_pos[] = {
    { 5, 6, 27, 36 },
    { 32, 6, 27, 36 },
    { 59, 6, 27, 36 },
    { 86, 6, 27, 36 },
    { 113, 6, 27, 36 },
    { 140, 6, 27, 36 },
    { 187, 6, 27, 36 }
};
StTexture tCaptionImage[] = {
    { 0, 112, 56, 110, 64, 2 },
    { 56, 72, 56, 110, 64, 2 },
    { 182, 72, 56, 110, 64, 2 },
    { 112, 72, 56, 40, 64, 2 },
    { 0, 72, 56, 40, 64, 2 },
    { 56, 182, 56, 40, 64, 2 },
    { 112, 112, 70, 122, 64, 2 }
};
StPoint PenCapBox_pos[] = {
    { 3, 37, 48, 10 },
    { 3, 48, 48, 14 },
    { 3, 64, 48, 14 },
    { 3, 82, 48, 18 }
};
StPoint OptCapBox_pos[] = {
    { 3, 40, 64, 14 },
    { 3, 55, 64, 14 },
    { 3, 72, 64, 14 },
    { 3, 88, 64, 14 },
    { 11, 105, 48, 14 }
};
StTexture tSWindowImage = { 223, 0, 264, 124, 64, 3 };
StTexture tWakuImage = { 182, 182, 72, 72, 64, 2 };
StPoint tWaku_pos[3] = {
    { 34, 33, 71, 71 },
    { 99, 33, 71, 71 },
    { 164, 33, 71, 71 }
};
StTexture tStampSpnImage[2] = {
    { 189, 40, 16, 18, 64, 2 },
    { 205, 40, 16, 18, 64, 2 }
};
StPoint tStampSpn_pos[2] = {
    { 16, 55, 16, 18 },
    { 232, 55, 16, 18 }
};
StPoint tStampLRSpn_pos[2] = {
    { 13, 76, 19, 13 },
    { 232, 76, 19, 13 }
};
int smplPrevLock = 0;
int smplStampLock = 1;
StPreviewWindow tPrevWindow = { -245, -104, 263, 290 };
StTexture tPrevWndwImage = { 11, 16, 265, 292, 64, 3 };
StTexture tSmplSelBtnImage[3] = {
    { 0, 0, 224, 38, 64, 1 },
    { 0, 38, 224, 38, 64, 1 },
    { 0, 76, 224, 38, 64, 1 }
};
StPoint tSmplSelBtn_pos[3] = {
    { 0, 0, 224, 38 },
    { 0, 38, 224, 38 },
    { 0, 76, 224, 38 }
};
StSmplPrevWindow tSmplPrevWindow = { 19, -47, 224, 302, 0, 0, { 0 } };
StTexture tSmplPrevWndwImage = { 0, 0, 224, 302, 64, 3 };
StTexture tL1R1BtnImage[2] = {
    { 172, 228, 19, 13, 64, 1 },
    { 191, 228, 19, 13, 64, 1 }
};
StPoint tL1R1Btn_pos[2] = {
    { 41, 248, 19, 13 },
    { 193, 248, 19, 13 }
};
StTexture tRetPaintImage[2] = {
    { 338, 125, 95, 17, 64, 3 },
    { 338, 143, 95, 17, 64, 3 }
};
StPoint tRetPaint_pos = { 64, 8, 95, 17 };
StSmplPrevWindow tSmplPrevCover = { 19, -32, 223, 273, 0, 0, { 0 } };
StTexture tSmplPrevCoverImage = { 276, 160, 223, 273, 64, 3 };
StStampWindow tStampCover = { -245, 41, 264, 124, 400, 0, 0, { 0 }, 0 };
StTexture tStampCoverImage = { 12, 307, 264, 124, 64, 3 };
StTexture tClearPlateL = { 275, 16, 167, 49, 64, 0 };
StTexture tClearPlateR = { 441, 16, -167, 49, 64, 0 };
StPoint tCrear_pos = { 256, -24, 167, 98 };
void (*PenPad_JmpTbl[])() = { PenNormal_pad, PenLine_pad, PenBox_pad, PenFill_pad, PenStamp_pad };
void (*paint_JmpTbl[])() =
        { drawWindow_menu, compWindow_menu, paletteWindow_menu, stampWindow_guiPad, cmn_fadeout_wait };
void (*sample_JmpTbl[])() =
        { prevWindow_menu, smplSelWindow_menu, smplPrevWindow_menu, stampWindow_guiPad, cmn_fadeout_wait };
void (*paintTool_JmpTbl[])() = {
    paintTool_set, paint_slideIn, cmn_fadein_wait, paintTool_job, PenCaption_job, OptionCaption_job,
    muralClearPlateIn, muralClear_menu, muralClearPlateOut, Sample_menu_init, Sample_slideIn, Sample_menu,
    Sample_menu_end, paintTool_end, cmn_fadeout_wait
};
static int isAnalogStickOff = 1;
static int analogValOld = 0;
StImageTrans tDrawITrans;
StSG tSG_stamp;
u_int *ptDrawCanvas;
u_int undoCanvas[65536];
StImageTrans tHsbITrans;
StImageTrans tStampITrans[4];
StMouse tMouse;
int tmpCursor_x;
int tmpCursor_y;
int paintToolExitEnd;
int plt_stamp_Switch;
int paint_mode;
static int isPaintToolLock;
static int UndoLock;
static int SlderRGBLock;
static int isDrawPush;
static int isSpoitPalette;
StSpriteValue sprtSysVal;
StSpriteValue sprtSysRgbVal;
StSG tSG_Paint;
StSliderBar tSldr_rgb[2][3];
int SlideLock;
StPen tPen;
StCompWindow tCompWindow;
StDrawWindow tDrawWindow;
StPaletteWindow tPaletteWindow;
StToolWindow tToolWindow;
StCaption CmnCaption;
StStampWindow tStampWindow;
StSmplSelWindow tSmplSelWindow;
int isMyMural;
StPoint tStack[65536];
int stackCnt;
StPoint tmpPos;
int drawBox_fx;
int drawBox_fy;
int drawBox_flag;
StSprite Sprt_waku[2];
static int penThickSel;
static int penThickSel_old;
enum { kOPTION_CANSEL = 0, kOPTION_LOAD = 1, kOPTION_SAVE = 2, kOPTION_RESET = 3, kOPTION_EXIT = 4,
        kMAX_OPTION_NUM = 5 } optionSel;
int optionSel_old;
int undoLoop;
StSliderStatus tSlderSpnSts;
StRGB tRGB;
StHSB tHSB;

/*
================
Pad1_analogTrxUD

Changes `val` by one when the left stick is pushed further up or down than in the frame before, and keeps it between min and max
================
*/
int Pad1_analogTrxUD(int val, int min, int max)
{
    int analogVal;

    analogVal = Pad_getAnalogStanderd(tPort[0].tCon[0].cAna[3]);
    if (isAnalogStickOff && abs(analogValOld) < abs(analogVal)) {
        if (analogVal > 0) {
            val++;
        } else if (analogVal < 0) {
            val--;
        }
    }
    if (abs(analogValOld) < abs(analogVal)) {
        isAnalogStickOff = 0;
    } else {
        isAnalogStickOff = 1;
    }
    analogValOld = analogVal;

    if (val < min) {
        val = min;
    }
    if (val > max) {
        val = max;
    }
    return val;
}

/*
================
getBtn_ID

The button that paints: 0 circle, 1 cross, each with a colour of its own, -1 none
================
*/
int getBtn_ID(void)
{
    if (pad1 & SCE_PADRright) {
        return 0;
    }
    if (pad1 & SCE_PADRdown) {
        return 1;
    }
    return -1;
}

/*
================
MouseTrigerToPad1Triger

The buttons of the mouse count as those of the pad: left is cross, right is circle, the middle one is triangle
================
*/
void MouseTrigerToPad1Triger(StMouse *ptMouse)
{
    if (ptMouse->trg & 0x1) {
        trg1 |= SCE_PADRdown;
    }
    if (ptMouse->trg & 0x2) {
        trg1 |= SCE_PADRright;
    }
    if (ptMouse->trg & 0x4) {
        trg1 |= SCE_PADRup;
    }

    if (ptMouse->pad & 0x1) {
        pad1 |= SCE_PADRdown;
    }
    if (ptMouse->pad & 0x2) {
        pad1 |= SCE_PADRright;
    }
    if (ptMouse->pad & 0x4) {
        pad1 |= SCE_PADRup;
    }

    if (ptMouse->trx & 0x1) {
        trx1 |= SCE_PADRdown;
    }
    if (ptMouse->trx & 0x2) {
        trx1 |= SCE_PADRright;
    }
    if (ptMouse->trx & 0x4) {
        trx1 |= SCE_PADRup;
    }
}

/*
================
MouseMovementToAnalogPad

A movement of the mouse counts as one of the left stick of pad `prot_nb`
================
*/
void MouseMovementToAnalogPad(StMouse *ptMouse, int prot_nb)
{
    if (ptMouse->mx < -100) {
        ptMouse->mx = -100;
    }
    if (ptMouse->mx > 100) {
        ptMouse->mx = 100;
    }
    if (ptMouse->my < -100) {
        ptMouse->my = -100;
    }
    if (ptMouse->my > 100) {
        ptMouse->my = 100;
    }

    if (ptMouse->mx != 0) {
        tPort[prot_nb].tCon[0].cAna[2] = -ptMouse->mx;
    }
    if (ptMouse->my != 0) {
        tPort[prot_nb].tCon[0].cAna[3] = -ptMouse->my;
    }
}

/*
================
myMural_init

Puts the player's own mural in place of picture 26 of the murals
================
*/
void myMural_init(StImageTrans *ptITrans)
{
    StImage *ptImage;    // our name
    void *address;       // our name

    ImageTrans_init(ptITrans);
    ImageTrans_create(ptITrans, 33, 26, &tTitleMuralPaint);
    ptImage = Image_getImage(33, 26);
    address = Image_getImageAddress(ptImage);
    memcpy(address, &tTitleMuralPaint, sizeof(tTitleMuralPaint));
    isMyMural = 1;
}

/*
================
setCanvasAlpha

Gives every point of the canvas the same `alpha`
================
*/
void setCanvasAlpha(int *ptCanvas, char alpha)
{
    int xx;
    int yy;
    u_int rgba;

    for (yy = 0; yy < 256; yy++) {
        for (xx = 0; xx < 256; xx++) {
            rgba = ptCanvas[yy * 256 + xx];
            rgba &= 0x00FFFFFF;
            ptCanvas[yy * 256 + xx] = alpha << 24 | rgba;
        }
    }
}

/*
================
pushCanvas

Remembers the canvas, for undo
================
*/
void pushCanvas(void)
{
    memcpy(undoCanvas, ptDrawCanvas, sizeof(undoCanvas));
}

/*
================
popCanvas

Takes back what was painted since pushCanvas()
================
*/
void popCanvas(void)
{
    memcpy(ptDrawCanvas, undoCanvas, sizeof(undoCanvas));
}

/*
================
CanvasReset

Makes the whole canvas white
================
*/
void CanvasReset(void)
{
    memset(ptDrawCanvas, -1, sizeof(undoCanvas));
    ImageTrans_vif1entry(&tMuralITrans);
}

/*
================
getCanvasPoint

The point of the canvas that lies at (xx, yy) of the screen, in the enlarged part
================
*/
StPoint getCanvasPoint(int xx, int yy)
{
    StPoint tPoint;

    tPoint.xx = xx - tDrawWindow.xx - 6;
    tPoint.yy = yy - tDrawWindow.yy - 17;
    tPoint.xx = tCompWindow.drawBox_x + tPoint.xx / tDrawWindow.Expansion;
    tPoint.yy = tCompWindow.drawBox_y + tPoint.yy / (tDrawWindow.Expansion >> 1);
    return tPoint;
}

/*
================
getCanvasRGBA

The colour of a point of the canvas
================
*/
u_int getCanvasRGBA(int xx, int yy)
{
    return ptDrawCanvas[yy * 256 + xx];
}

/*
================
setCanvasRGB

Paints a point of the canvas, unless it lies outside
================
*/
void setCanvasRGB(int xx, int yy, int rgba)
{
    if (xx >= 0 && xx < 256 && yy >= 0 && yy < 256) {
        ptDrawCanvas[yy * 256 + xx] = rgba;
    }
}

/*
================
rgbaToPs2Rgba

Mixes a colour with the point of the canvas below it, when its alpha is less than 128. Nothing in the game calls it.
================
*/
u_int rgbaToPs2Rgba(int xx, int yy, u_int rgba)
{
    u_int rr;
    u_int gg;
    u_int bb;
    u_int aa;
    u_int af;
    u_int rr1;
    u_int gg1;
    u_int bb1;
    u_int *cvsAdrs;

    // BUG: the value of the point is taken for its address
    cvsAdrs = (u_int *) ptDrawCanvas[yy * 256 + xx];
    aa = rgba >> 24;
    bb = rgba >> 16 & 0xFF;
    gg = rgba >> 8 & 0xFF;
    rr = rgba & 0xFF;
    if (aa < 128) {
        bb1 = *cvsAdrs >> 16 & 0xFF;
        gg1 = *cvsAdrs >> 8 & 0xFF;
        rr1 = *cvsAdrs & 0xFF;
        af = 128 - aa;
        rr = (rr * aa + rr1 * af) >> 7;
        gg = (gg * aa + gg1 * af) >> 7;
        bb = (bb * aa + bb1 * af) >> 7;
        if (bb > 255) {
            bb = 255;
        }
        if (gg > 255) {
            gg = 255;
        }
        if (rr > 255) {
            rr = 255;
        }
    }
    return 0xFF000000 | bb << 16 | gg << 8 | rr;
}

/*
================
getPad_Palette

The colour of the button that is down: circle has the first, cross the second one
================
*/
int getPad_Palette(void)
{
    if (pad1 & SCE_PADRright) {
        return 0x80000000 | tPaletteWindow.tRgb[0].bb << 16 | tPaletteWindow.tRgb[0].gg << 8 | tPaletteWindow.tRgb[0].rr;
    } else if (pad1 & SCE_PADRdown) {
        return 0x80000000 | tPaletteWindow.tRgb[1].bb << 16 | tPaletteWindow.tRgb[1].gg << 8 | tPaletteWindow.tRgb[1].rr;
    }
    return 0;
}

/*
================
SpoitPalette

The pipette: button `btnNb` gets the colour of a point of the canvas, and its three sliders move to it
================
*/
void SpoitPalette(int btnNb, int xx, int yy)
{
    u_int spoitRGBA;

    spoitRGBA = getCanvasRGBA(xx, yy);
    tPaletteWindow.tRgb[btnNb].aa = spoitRGBA >> 24 & 0x80;
    tPaletteWindow.tRgb[btnNb].rr = spoitRGBA & 0xFF;
    tPaletteWindow.tRgb[btnNb].gg = spoitRGBA >> 8 & 0xFF;
    tPaletteWindow.tRgb[btnNb].bb = spoitRGBA >> 16 & 0xFF;
    tPaletteWindow.tHsb = RGBtoHSB(tPaletteWindow.tRgb[btnNb].rr, tPaletteWindow.tRgb[btnNb].gg, tPaletteWindow.tRgb[btnNb].bb);

    slider_setVal(&tSldr_rgb[btnNb][0], tPaletteWindow.tRgb[btnNb].rr);
    tSldrRgb_pos[btnNb][0].xx = sldr_defPos[btnNb] + tSldr_rgb[btnNb][0].pos;
    slider_setVal(&tSldr_rgb[btnNb][1], tPaletteWindow.tRgb[btnNb].gg);
    tSldrRgb_pos[btnNb][1].xx = sldr_defPos[btnNb] + tSldr_rgb[btnNb][1].pos;
    slider_setVal(&tSldr_rgb[btnNb][2], tPaletteWindow.tRgb[btnNb].bb);
    tSldrRgb_pos[btnNb][2].xx = sldr_defPos[btnNb] + tSldr_rgb[btnNb][2].pos;
    setPaletteChart();
}

/*
================
Pen_init

The thinnest pen, in the middle of the screen
================
*/
void Pen_init(void)
{
    tPen.xx = 0;
    tPen.yy = 0;
    tPen.tmp_xx = -1;
    tPen.tmp_yy = -1;
    tPen.pen_brush = 0;
    tPen.thick = kPEN_THICK2;
    memset(&tPen.tLine, 0, sizeof(tPen.tLine));
    memset(&tPen.tBox, 0, sizeof(tPen.tBox));
    memset(&tPen.tStamp, 0, sizeof(tPen.tStamp));
}

/*
================
Pen_statusReset

Gives up a line or a box that has only its first point
================
*/
void Pen_statusReset(void)
{
    if (tPen.pen_brush == kTOOL_LINE && tPen.tLine.flag == 1) {
        tPen.tLine.flag = 0;
        popCanvas();
        ImageTrans_vif1entry(&tMuralITrans);
    } else if (tPen.pen_brush == kTOOL_BOX && tPen.tBox.flag == 1) {
        tPen.tBox.flag = 0;
        popCanvas();
        ImageTrans_vif1entry(&tMuralITrans);
    }
}

/*
================
setPenBrush

The pen works with this tool from now on; undo and the options leave the plain pen
================
*/
void setPenBrush(int toolBox_id)
{
    switch (toolBox_id) {
    case kTOOL_PEN:
        tPen.pen_brush = kTOOL_PEN;
        break;
    case kTOOL_LINE:
        tPen.pen_brush = kTOOL_LINE;
        break;
    case kTOOL_BOX:
        tPen.pen_brush = kTOOL_BOX;
        break;
    case kTOOL_FILL:
        tPen.pen_brush = kTOOL_FILL;
        break;
    case kTOOL_STAMP:
        tPen.pen_brush = kTOOL_STAMP;
        break;
    default:
        tPen.pen_brush = kTOOL_PEN;
        break;
    }
}

int icon_tbl[] = { kICON_PEN, kICON_CROSS, kICON_CROSS, kICON_FILL, kICON_STAMP };

/*
================
getPenIcon

The picture of the pen for its tool, one of kICON_PEN to kICON_STAMP
================
*/
int getPenIcon(void)
{
    return icon_tbl[tPen.pen_brush];
}

/*
================
PenNormal_pad

The plain pen: paints a line from where it was to where it is, as long as a button is down
================
*/
void PenNormal_pad(void)
{
    int rgba;
    int btn_id;
    StPoint tPos;

    btn_id = getBtn_ID();
    rgba = getPad_Palette();
    tPos = getCanvasPoint(tPen.xx, tPen.yy);
    if (btn_id == -1) {
        tPen.pushCanvasFlag = 0;
        tPen.tmp_xx = tPos.xx;
        tPen.tmp_yy = tPos.yy;
    } else {
        if (!tPen.pushCanvasFlag) {
            pushCanvas();
        }
        PenLine_draw(tPen.tmp_xx, tPen.tmp_yy, tPos.xx, tPos.yy, rgba);
        tPen.tmp_xx = tPos.xx;
        tPen.tmp_yy = tPos.yy;
        tPen.pushCanvasFlag = 1;
    }
    ImageTrans_vif1entry(&tMuralITrans);
}

/*
================
PenNormal_draw

Paints a square as thick as the pen
================
*/
void PenNormal_draw(int xx, int yy, int rgba)
{
    int ii;
    int jj;
    int mag;

    mag = tPen.thick + 1;
    for (ii = 0; ii < mag; ii++) {
        for (jj = 0; jj < mag; jj++) {
            setCanvasRGB(xx + ii, yy + jj, rgba);
        }
    }
}

/*
================
PenLine_pad

A line: the first press of a button sets one end, the second the other; triangle gives it up. In between it is painted anew
in every frame.
================
*/
void PenLine_pad(void)
{
    StPoint tPos;

    tPos = getCanvasPoint(tPen.xx, tPen.yy);
    switch (tPen.tLine.flag) {
    case 0:
        if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            tPen.tLine.rgba = getPad_Palette();
            tPen.tLine.fx = tPos.xx;
            tPen.tLine.fy = tPos.yy;
            tPen.tLine.flag = 1;
            pushCanvas();
            PenLine_draw(tPos.xx, tPos.yy, tPos.xx, tPos.yy, tPen.tLine.rgba);
        }
        break;
    case 1:
        popCanvas();
        PenLine_draw(tPen.tLine.fx, tPen.tLine.fy, tPos.xx, tPos.yy, tPen.tLine.rgba);
        if (trg1 & SCE_PADRup) {
            tPen.tLine.flag = 0;
            popCanvas();
            ImageTrans_vif1entry(&tMuralITrans);
        } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            tPen.tLine.flag = 0;
            ImageTrans_vif1entry(&tMuralITrans);
        }
        break;
    }
}

/*
================
PenLine_draw

Paints a line with the pen, point by point from its end to its beginning
================
*/
void PenLine_draw(int fx, int fy, int ex, int ey, int rgba)
{
    float xx;
    int xxx;
    float rag;
    float rang;

    xx = fx - ex;
    ey = fy - ey;
    rag = atan2((float) ey, xx);
    rang = sqrt((float) pow(xx, 2.0) + (float) pow((float) ey, 2.0));
    while (rang >= 0.0f) {
        xxx = fx - (int) (rang * cosf(rag));
        PenNormal_draw(xxx, fy - (int) (rang * sinf(rag)), rgba);
        rang -= 1.0f;
    }
    ImageTrans_vif1entry(&tMuralITrans);
}

/*
================
PenBox_pad

An empty rectangle, by two of its corners, as PenLine_pad()
================
*/
void PenBox_pad(void)
{
    StPoint tPos;

    tPos = getCanvasPoint(tPen.xx, tPen.yy);
    switch (tPen.tBox.flag) {
    case 0:
        if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            tPen.tBox.rgba = getPad_Palette();
            tPen.tBox.fx = tPos.xx;
            tPen.tBox.fy = tPos.yy;
            tPen.tBox.flag = 1;
            pushCanvas();
            PenBox_draw(tPen.tBox.fx, tPen.tBox.fy, tPos.xx, tPos.yy, tPen.tBox.rgba);
        }
        break;
    case 1:
        popCanvas();
        PenBox_draw(tPen.tBox.fx, tPen.tBox.fy, tPos.xx, tPos.yy, tPen.tBox.rgba);
        if (trg1 & SCE_PADRup) {
            tPen.tBox.flag = 0;
            popCanvas();
            ImageTrans_vif1entry(&tMuralITrans);
        } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            tPen.tBox.flag = 0;
            ImageTrans_vif1entry(&tMuralITrans);
        }
        break;
    }
}

/*
================
PenBox_draw

Paints the four sides of a rectangle with the pen
================
*/
void PenBox_draw(int fx, int fy, int ex, int ey, int rgba)
{
    int xx;
    int yy;
    int tmp;

    if (fx > ex) {
        tmp = fx;
        fx = ex;
        ex = tmp;
    }
    if (fy > ey) {
        tmp = fy;
        fy = ey;
        ey = tmp;
    }
    for (xx = fx; xx <= ex; xx++) {
        PenNormal_draw(xx, fy, tPen.tBox.rgba);
        PenNormal_draw(xx, ey, tPen.tBox.rgba);
    }
    for (yy = fy; yy <= ey; yy++) {
        PenNormal_draw(fx, yy, tPen.tBox.rgba);
        PenNormal_draw(ex, yy, tPen.tBox.rgba);
    }
    ImageTrans_vif1entry(&tMuralITrans);
}

/*
================
PenFill_pad

The bucket: fills when a button is pressed
================
*/
void PenFill_pad(void)
{
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        pushCanvas();
        PenFill_draw();
    }
}

/*
================
PenFill_draw

Fills the area around the pen that has one colour. Points where a row of it begins wait in tStack[]: each is taken, its row is
filled to both sides, and the rows above and below are searched.
================
*/
void PenFill_draw(void)
{
    StPoint tPoint;
    int left_x;
    int right_x;
    int xx;
    int rgba;
    int dyedRGBA;

    stackCnt = 0;
    tPoint = getCanvasPoint(tPen.xx, tPen.yy);
    tStack[stackCnt].xx = tPoint.xx;
    tStack[stackCnt].yy = tPoint.yy;
    rgba = getCanvasRGBA(tPoint.xx, tPoint.yy);
    dyedRGBA = getPad_Palette();
    stackCnt = 1;

    do {
        stackCnt--;
        tPoint.xx = tStack[stackCnt].xx;
        tPoint.yy = tStack[stackCnt].yy;
        if (dyedRGBA == getCanvasRGBA(tPoint.xx, tPoint.yy) || rgba != getCanvasRGBA(tPoint.xx, tPoint.yy)) {
            continue;
        }

        left_x = tPoint.xx;
        while (left_x > 0) {
            if (rgba != getCanvasRGBA(left_x - 1, tPoint.yy)) {
                break;
            }
            left_x--;
        }
        right_x = tPoint.xx;
        while (right_x < 255) {
            if (rgba != getCanvasRGBA(right_x + 1, tPoint.yy)) {
                break;
            }
            right_x++;
        }
        for (xx = left_x; xx <= right_x; xx++) {
            setCanvasRGB(xx, tPoint.yy, dyedRGBA);
        }
        if (tPoint.yy - 1 >= 0) {
            BlineSearch_Stack(left_x, right_x, tPoint.yy - 1, rgba, dyedRGBA);
        }
        if (tPoint.yy + 1 < 256) {
            BlineSearch_Stack(left_x, right_x, tPoint.yy + 1, rgba, dyedRGBA);
        }
    } while (stackCnt != 0);
    ImageTrans_vif1entry(&tMuralITrans);
}

/*
================
BlineSearch_Stack

Searches row yy from left_x to right_x for the colour that is to be filled, and puts the last point of each piece into tStack[]
================
*/
void BlineSearch_Stack(int left_x, int right_x, int yy, int rgba, int dyedRGBA)
{
    while (left_x <= right_x) {
        for (; left_x < right_x; left_x++) {
            if (rgba == getCanvasRGBA(left_x, yy)) {
                break;
            }
        }
        if (rgba != getCanvasRGBA(left_x, yy)) {
            break;
        }
        for (; left_x <= right_x; left_x++) {
            if (rgba != getCanvasRGBA(left_x, yy)) {
                break;
            }
        }
        tStack[stackCnt].xx = left_x - 1;
        tStack[stackCnt].yy = yy;
        stackCnt++;
        if (stackCnt > 65536) {
            exit(0);
        }
    }
}

/*
================
PenStamp_pad

The stamp: paints when a button is pressed
================
*/
void PenStamp_pad(void)
{
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        pushCanvas();
        PenStamp_draw();
    }
}

/*
================
PenStamp_draw

Paints the chosen stamp, 64 x 64 points, around the pen. Its points with alpha 0 leave the canvas as it is, those below 128 are
mixed with it.
================
*/
void PenStamp_draw(void)
{
    StPoint tPoint;
    u_int *stampAdrs;
    u_int *tmpStampAdrs;
    u_int *tmpBmpAdrs;
    int yy;
    int xx;
    u_int rr;
    u_int gg;
    u_int bb;
    u_int aa;
    u_int af;
    u_int rr1;
    u_int gg1;
    u_int bb1;

    stampAdrs = Image_getImageAddress(Image_getImage(73, tStampWindow.stamp_id));
    tPoint = getCanvasPoint(tPen.xx, tPen.yy);
    tPoint.xx -= 32;
    tPoint.yy -= 32;
    for (yy = 0; yy < 64; yy++) {
        if (tPoint.yy + yy >= 0 && tPoint.yy + yy < 256) {
            tmpBmpAdrs = ptDrawCanvas + (tPoint.yy + yy) * 256 + tPoint.xx;
            tmpStampAdrs = &stampAdrs[yy * 64];
            for (xx = 0; xx < 64; xx++) {
                if (tPoint.xx + xx >= 0 && tPoint.xx + xx < 256) {
                    if (tmpStampAdrs[xx] & 0xFF000000) {
                        aa = tmpStampAdrs[xx] >> 24;
                        bb = tmpStampAdrs[xx] >> 16 & 0xFF;
                        gg = tmpStampAdrs[xx] >> 8 & 0xFF;
                        rr = tmpStampAdrs[xx] & 0xFF;
                        if (aa < 128) {
                            bb1 = tmpBmpAdrs[xx] >> 16 & 0xFF;
                            gg1 = tmpBmpAdrs[xx] >> 8 & 0xFF;
                            rr1 = tmpBmpAdrs[xx] & 0xFF;
                            af = 128 - aa;
                            rr = (rr * aa + rr1 * af) >> 7;
                            gg = (gg * aa + gg1 * af) >> 7;
                            bb = (bb * aa + bb1 * af) >> 7;
                            if (bb > 255) {
                                bb = 255;
                            }
                            if (gg > 255) {
                                gg = 255;
                            }
                            if (rr > 255) {
                                rr = 255;
                            }
                        }
                        tmpBmpAdrs[xx] = 0x80000000 | bb << 16 | gg << 8 | rr;
                    }
                }
            }
        }
    }
    ImageTrans_vif1entry(&tMuralITrans);
}

StPoint tPenModPos[] = {
    { 0, -21, 0, 0 },
    { -8, -8, 0, 0 },
    { 0, -24, 0, 0 },
    { 0, -25, 0, 0 },
    { 0, 0, 0, 0 }
};

/*
================
Pen_disp

Draws the pen; where its tip is depends on the picture
================
*/
void Pen_disp(void)
{
    int id = tPen.penIcon;
    StSprite *ptSprit;
    int xx;
    int yy;

    xx = tPen.xx;
    yy = tPen.yy;
    switch (id) {
    case kICON_PEN:
        yy -= tPenImage[kICON_PEN].hh >> 1;
        break;
    case kICON_CROSS:
        xx -= tPenImage[kICON_CROSS].ww >> 1;
        yy -= tPenImage[kICON_CROSS].hh >> 2;
        break;
    case kICON_FILL:
        yy -= tPenImage[kICON_FILL].hh >> 1;
        break;
    case kICON_STAMP:
        xx -= tPenImage[kICON_STAMP].ww >> 1;
        yy -= tPenImage[kICON_STAMP].hh >> 1;
        break;
    case kICON_ARROW:
        break;
    }
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tPenImage[id].pic_group, tPenImage[id].pic, 1);
    Sprite_setUV(ptSprit, tPenImage[id].xx, tPenImage[id].yy, tPenImage[id].xx + tPenImage[id].ww, tPenImage[id].yy + tPenImage[id].hh);
    Sprite_setRect(ptSprit, xx, yy, tPenImage[id].ww, tPenImage[id].hh);
    Sprite_setZ(ptSprit, 310000);
    Sprite_entry(ptSprit);
}

/*
================
paintTool_init

Loads the pictures and the stamps, and gets the pen, the windows and the canvas ready; the canvas is the mural of the saved game
================
*/
void paintTool_init(void)
{
    int ii;

    tOrder.sub_mode = kPAINTTOOL_SET;
    Image_addPackedMPic(kFN_MPIC_PAINT_P64, 64, 0, 0);
    ptDrawCanvas = tTitleMuralPaint.bitmap;
    setCanvasAlpha(tTitleMuralPaint.bitmap, -128);
    tPaletteWindow.tHsb = RGBtoHSB(255, 255, 255);
    Pen_init();
    toolWindow_init();
    paletteWindow_init();
    drawWindow_init();
    stampWindow_init();
    compWindow_init();
    MouseConditon_init(&tMouse);
    plt_stamp_Switch = 0;
    SlderRGBLock = 0;
    UndoLock = 0;
    isPaintToolLock = 0;
    sprtValue_initSys(&sprtSysVal, 64, 2, 0, 222, 8, 10);
    sprtValue_initSys(&sprtSysRgbVal, 64, 2, 0, 232, 8, 12);

    Image_addPackedMPic(kFN_MPIC_CANVAS_P64, 63, 0, 0);
    SG_read_init(&tSG_stamp, kFN_BG_STAMP_P64, 73, kFN_BG_STAMP_BIN);
    ImageTrans_destroy(&tMuralITrans);
    ImageTrans_init(&tMuralITrans);
    ImageTrans_create(&tMuralITrans, 63, 0, ptDrawCanvas);
    ImageTrans_init(&tHsbITrans);
    ImageTrans_create(&tHsbITrans, 63, 1, tPaletteWindow.hsbPalette);
    // BUG: four stamps are set up, but stamp_texTbl[] has three entries, and three are shown
    for (ii = 0; ii < 4; ii++) {
        ImageTrans_init(&tStampITrans[ii]);
        ImageTrans_create(&tStampITrans[ii], 63, stamp_texTbl[ii], Image_getImageAddress(Image_getImage(73, ii)));
    }
}

/*
================
paintTool_set

Sends the canvas, the field of colours and the first three stamps to the graphics synthesizer
================
*/
void paintTool_set(void)
{
    int ii;

    ImageTrans_vif1entry(&tHsbITrans);
    ImageTrans_vif1entry(&tMuralITrans);
    setPaletteChart();
    for (ii = 0; ii < 3; ii++) {
        ImageTrans_vif1entry(&tStampITrans[ii]);
    }
    tOrder.sub_mode++;
}

static int analog_mod = 40;

/*
================
paintTool_pad

Moves the pen with the left stick, the pad or the mouse, and the enlarged part with the right stick. With R1 held the pen is
faster.
================
*/
void paintTool_pad(void)
{
    int calVal;

    if (pad1 & SCE_PADR1) {
        analog_mod = 20;
        calVal = 4;
    } else {
        calVal = 1;
        analog_mod = 40;
    }
    if (pad1 & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)) {
        tPen.xx = Pad_LR(pad1, tPen.xx, calVal);
        tPen.yy = Pad_UD(pad1, tPen.yy, -calVal);
    } else {
        tPen.xx += Pad_getAnalogStanderd(tPort[0].tCon[0].cAna[2]) / analog_mod;
        tPen.yy += Pad_getAnalogStanderd(tPort[0].tCon[0].cAna[3]) / analog_mod;
    }
    tPen.xx += tMouse.mx;
    tPen.yy += tMouse.my;
    if (tPen.xx < -256) {
        tPen.xx = -256;
    }
    if (tPen.xx > 256) {
        tPen.xx = 256;
    }
    if (tPen.yy < -112) {
        tPen.yy = -112;
    }
    if (tPen.yy > 112) {
        tPen.yy = 112;
    }

    tCompWindow.drawBox_x += Pad_getAnalogStanderd(tPort[0].tCon[0].cAna[0]) / 30;
    tCompWindow.drawBox_y += Pad_getAnalogStanderd(tPort[0].tCon[0].cAna[1]) / 30;
    DrawWaku_setPos();
    toolWindow_pad();
}

/*
================
paintTool_end

Leaves the paint program for the shop, or for saving or loading a mural
================
*/
void paintTool_end(void)
{
    switch (paintToolExitEnd) {
    case 0:
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_TUNESHOP);
        break;
    case 1:
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_PAINT_SAVE);
        break;
    case 2:
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_PAINT_LOAD);
        break;
    }
}

/*
================
paintTool_exit

Puts the mural on the car and frees the pictures
================
*/
void paintTool_exit(void)
{
    int ii;

    setCanvasAlpha(tTitleMuralPaint.bitmap, -1);
    setCustomCar(&tSG_Car, &tTitleSaveGame.tune_status, tTitleSaveGame.car_type);
    ImageTrans_destroy(&tHsbITrans);
    Image_deleteGroup(63);
    SG_destroy(&tSG_stamp);
    ImageTrans_destroy(&tMuralITrans);
    myMural_init(&tMuralITrans);
    for (ii = 0; ii < 4; ii++) {
        ImageTrans_destroy(&tStampITrans[ii]);
    }
    Image_deleteGroup(64);
}

/*
================
paint_slideIn

The windows come in from the four sides
================
*/
void paint_slideIn(void)
{
    SlideLock = 1;
    tCompWindow.yy = -394;
    Slid_Window(&tCompWindow.xx, &tCompWindow.yy, -245, -104, 0, 20);
    tToolWindow.xx = 309;
    Slid_Window(&tToolWindow.xx, &tToolWindow.yy, 19, -104, -20, 0);
    tDrawWindow.yy = 210;
    Slid_Window(&tDrawWindow.xx, &tDrawWindow.yy, 19, -80, 0, -20);
    tPaletteWindow.xx = -535;
    Slid_Window(&tPaletteWindow.xx, &tPaletteWindow.yy, -245, 41, 20, 0);
    tOrder.sub_mode++;
}

/*
================
paint_slideOut

The windows leave, then the step jmpTbl begins
================
*/
void paint_slideOut(int jmpTbl)
{
    SlideLock = 1;
    Slid_Window(&tCompWindow.xx, &tCompWindow.yy, -245, -394, 0, -20);
    Slid_Window(&tToolWindow.xx, &tToolWindow.yy, 309, -104, 20, 0);
    Slid_Window(&tDrawWindow.xx, &tDrawWindow.yy, 19, 210, 0, 20);
    Slid_Window(&tPaletteWindow.xx, &tPaletteWindow.yy, -535, 41, -20, 0);
    SlideOut(jmpTbl);
}

/*
================
paint_windowSel

The window that the pen is in, an index for paint_JmpTbl[]; -1 is none
================
*/
int paint_windowSel(void)
{
    int mode;

    mode = -1;
    if (tCompWindow.xx < tPen.xx && tPen.xx < tCompWindow.xx + tCompWindow.ww && tCompWindow.yy < tPen.yy
            && tPen.yy < tCompWindow.yy + tCompWindow.hh / 2) {
        mode = kCompWindow_Menu;
    }
    if (tDrawWindow.xx < tPen.xx && tPen.xx < tDrawWindow.xx + tDrawWindow.ww && tDrawWindow.yy < tPen.yy
            && tPen.yy < tDrawWindow.yy + tDrawWindow.hh / 2) {
        mode = kDrawWindow_Menu;
    }
    if (!plt_stamp_Switch) {
        if (tPaletteWindow.xx < tPen.xx && tPen.xx < tPaletteWindow.xx + tPaletteWindow.ww && tPaletteWindow.yy < tPen.yy
                && tPen.yy < tPaletteWindow.yy + tPaletteWindow.hh / 2) {
            mode = kPaletteWindow_Menu;
        }
    } else {
        if (tStampWindow.xx < tPen.xx && tPen.xx < tStampWindow.xx + tStampWindow.ww && tStampWindow.yy < tPen.yy
                && tPen.yy < tStampWindow.yy + tStampWindow.hh / 2) {
            mode = kStampWindow_Menu;
        }
    }
    return mode;
}

/*
================
drawWindow_init

The enlarged part of the canvas begins in its corner, at twice its size
================
*/
void drawWindow_init(void)
{
    tDrawWindow.xx = 19;
    tDrawWindow.yy = -80;
    tDrawWindow.ww = 223;
    tDrawWindow.hh = 367;
    tDrawWindow.Expansion = 2;
    tDrawWindow.drawPos_x = 0;
    tDrawWindow.drawPos_y = 0;
    tDrawWindow.tDrawCanvas.xx = 0;
    tDrawWindow.tDrawCanvas.yy = 0;
    tDrawWindow.tDrawCanvas.ww = 1;
    tDrawWindow.tDrawCanvas.hh = 1;
    memset(undoCanvas, 255, sizeof(undoCanvas));
}

int pen_draw_tbl[] = { 0, 1, 2, 3, 4, 0, 0 };

/*
================
drawWindow_menu

The pen is in the enlarged part: paints with the chosen tool. As long as it paints it can't leave the canvas. Triangle and square
take a colour from the canvas, and the three buttons above it enlarge it 2, 4 or 8 times.
================
*/
void drawWindow_menu(void)
{
    int id;
    StPoint pos;
    int min_x;
    int max_x;
    int min_y;
    int max_y;

    min_x = tDrawWindow.tDrawCanvas.xx;
    max_x = min_x + tDrawWindow.tDrawCanvas.ww - 1;
    min_y = tDrawWindow.tDrawCanvas.yy;
    max_y = min_y + (tDrawWindow.tDrawCanvas.hh >> 1) - 1;
    if (isDrawPush) {
        if (tPen.xx < min_x) {
            tPen.xx = min_x;
        }
        if (tPen.xx >= max_x) {
            tPen.xx = max_x;
        }
        if (tPen.yy < min_y) {
            tPen.yy = min_y;
        }
        if (tPen.yy >= max_y) {
            tPen.yy = max_y;
        }
    }

    pos = getCanvasPoint(tPen.xx, tPen.yy);
    if (tPen.xx >= min_x && tPen.xx <= max_x && tPen.yy >= min_y && tPen.yy <= max_y) {
        tDrawWindow.drawPos_x = pos.xx;
        tDrawWindow.drawPos_y = pos.yy;
        tPen.penIcon = getPenIcon();
        if (tPen.tBox.flag == 1 || tPen.tLine.flag == 1) {
            isSpoitPalette = 0;
        }
        if (tPen.tBox.flag == 0 && tPen.tLine.flag == 0 && !(pad1 & (SCE_PADRup | SCE_PADRleft))) {
            isSpoitPalette = 1;
        }
        (*PenPad_JmpTbl[tPen.pen_brush])();
        if (isSpoitPalette) {
            if ((pad1 & SCE_PADRup) && tPen.tBox.flag == 0 && tPen.tLine.flag == 0) {
                SpoitPalette(0, pos.xx, pos.yy);
            }
            if ((pad1 & SCE_PADRleft) && tPen.tBox.flag == 0 && tPen.tLine.flag == 0) {
                SpoitPalette(1, pos.xx, pos.yy);
            }
        }
        if ((pad1 & (SCE_PADRright | SCE_PADRdown)) || tPen.tLine.flag == 1 || tPen.tBox.flag == 1) {
            isDrawPush = 1;
        } else {
            isDrawPush = 0;
        }
    } else {
        tPen.tmp_xx = pos.xx;
        tPen.tmp_yy = pos.yy;
    }

    if (trg1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1)) {
        id = getCapBoxID(tPen.xx, tPen.yy, tDrawWindow.xx, tDrawWindow.yy, tExp_pos, 3);
        if (id != -1) {
            id++;
            tDrawWindow.Expansion = 1 << id;
            DrawWaku_setPos();
        }
    }
}

/*
================
drawWindow_disp

Draws the enlarged part of the canvas, the pen's place in it as two numbers, and the three buttons for the size
================
*/
void drawWindow_disp(void)
{
    int ii;
    int xx;
    int yy;
    StSprite *ptSprit;
    int min_x;
    int max_x;
    int min_y;
    int max_y;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tDWindowImage.pic_group, tDWindowImage.pic, 1);
    Sprite_setUV(ptSprit, tDWindowImage.xx, tDWindowImage.yy, tDWindowImage.xx + tDWindowImage.ww - 1, tDWindowImage.yy + tDWindowImage.hh - 1);
    Sprite_setRect(ptSprit, tDrawWindow.xx, tDrawWindow.yy, tDWindowImage.ww, tDWindowImage.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    tDrawWindow.tDrawCanvas.xx = tDrawWindow.xx + 6;
    tDrawWindow.tDrawCanvas.yy = tDrawWindow.yy + 17;
    tDrawWindow.tDrawCanvas.ww = 216 / tDrawWindow.Expansion * tDrawWindow.Expansion;
    tDrawWindow.tDrawCanvas.hh = 332 / tDrawWindow.Expansion * tDrawWindow.Expansion;
    tDrawCvsImage.xx = tCompWindow.drawBox_x;
    tDrawCvsImage.yy = tCompWindow.drawBox_y;
    tDrawCvsImage.ww = tCompWindow.drawBox_x + tDrawWindow.tDrawCanvas.ww / tDrawWindow.Expansion;
    tDrawCvsImage.hh = tCompWindow.drawBox_y + tDrawWindow.tDrawCanvas.hh / tDrawWindow.Expansion;
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tDrawCvsImage.pic_group, tDrawCvsImage.pic, 2);
    Sprite_setUV(ptSprit, tDrawCvsImage.xx, tDrawCvsImage.yy, tDrawCvsImage.ww, tDrawCvsImage.hh);
    Sprite_setRect(ptSprit, tDrawWindow.tDrawCanvas.xx, tDrawWindow.tDrawCanvas.yy, tDrawWindow.tDrawCanvas.ww - 1, tDrawWindow.tDrawCanvas.hh - 1);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    min_x = tDrawWindow.tDrawCanvas.xx;
    max_x = min_x + tDrawWindow.tDrawCanvas.ww;
    min_y = tDrawWindow.tDrawCanvas.yy;
    max_y = min_y + (tDrawWindow.tDrawCanvas.hh >> 1);
    if (tPen.xx >= min_x && tPen.xx < max_x && tPen.yy >= min_y && tPen.yy < max_y) {
        xx = tDrawWindow.xx + 173;
        yy = tDrawWindow.yy + 9;
        sprtValue_setZ(&sprtSysVal, 100);
        sprtValue_disp(&sprtSysVal, tDrawWindow.drawPos_x, 3, xx, yy);
        xx = tDrawWindow.xx + 212;
        yy = tDrawWindow.yy + 9;
        sprtValue_disp(&sprtSysVal, tDrawWindow.drawPos_y, 3, xx, yy);
        drawWaku_disp();
    }

    for (ii = 0; ii < 3; ii++) {
        ptSprit = CmnSprt_get();
        xx = tDrawWindow.xx + tExp_pos[ii].xx;
        yy = tDrawWindow.yy + tExp_pos[ii].yy / 2;
        Sprite_initEz(ptSprit, tExpanImage[ii].pic_group, tExpanImage[ii].pic, 1);
        if (tDrawWindow.Expansion == 1 << (ii + 1)) {
            Sprite_setUV(ptSprit, tExpanImage[ii].xx, tExpanImage[ii].yy + 14, tExpanImage[ii].xx + tExpanImage[ii].ww - 1,
                    tExpanImage[ii].yy + tExpanImage[ii].hh + 14 - 1);
        } else {
            Sprite_setUV(ptSprit, tExpanImage[ii].xx, tExpanImage[ii].yy, tExpanImage[ii].xx + tExpanImage[ii].ww - 1,
                    tExpanImage[ii].yy + tExpanImage[ii].hh - 1);
        }
        Sprite_setRect(ptSprit, xx, yy, tExpanImage[ii].ww, tExpanImage[ii].hh);
        Sprite_setZ(ptSprit, 100);
        Sprite_entry(ptSprit);
    }
}

/*
================
drawWaku_disp

Draws the red frame around the points that the pen would paint, in the enlarged part: as large as the pen, the stamp or, for the
bucket, one point. What sticks out of the window is cut off, and a side outside of it isn't drawn.
================
*/
void drawWaku_disp(void)
{
    int left_x;
    int right_x;
    int top_y;
    int botom_y;
    StSprite *ptSprit;
    StPoint tWaku;
    StPoint tScPos;
    StPoint pos;
    int xx;
    int yy;

    pos = getCanvasPoint(tPen.xx, tPen.yy);
    left_x = tDrawWindow.xx + 6;
    right_x = tDrawWindow.xx + 222;
    top_y = tDrawWindow.yy + 17;
    botom_y = tDrawWindow.yy + 183;

    xx = pos.xx - tCompWindow.drawBox_x;
    yy = pos.yy - tCompWindow.drawBox_y;
    tScPos.xx = tWaku.xx = xx = left_x + xx * tDrawWindow.Expansion;
    tScPos.yy = tWaku.yy = yy = top_y + yy * (tDrawWindow.Expansion >> 1);
    tScPos.ww = tWaku.ww = (tPen.thick + 1) * tDrawWindow.Expansion;
    tScPos.hh = tWaku.hh = (tPen.thick + 1) * tDrawWindow.Expansion;
    if (tPen.pen_brush == kTOOL_STAMP) {
        tScPos.xx = tWaku.xx = tPen.xx - tDrawWindow.Expansion * 32;
        tScPos.yy = tWaku.yy = tPen.yy - tDrawWindow.Expansion * 16;
        tScPos.ww = tWaku.ww = tDrawWindow.Expansion * 64;
        tScPos.hh = tWaku.hh = tWaku.ww;
    } else if (tPen.pen_brush == kTOOL_FILL) {
        tScPos.xx = tWaku.xx = xx;
        tScPos.yy = tWaku.yy = yy;
        tScPos.ww = tWaku.ww = tDrawWindow.Expansion;
        tScPos.hh = tWaku.hh = tWaku.ww;
    }

    if (tWaku.xx + tWaku.ww > right_x) {
        tScPos.ww = right_x - tWaku.xx;
    }
    if (tWaku.xx < left_x) {
        tScPos.xx = left_x;
        tScPos.ww = tWaku.xx + tWaku.ww - left_x;
    }
    if (tWaku.yy + (tWaku.hh >> 1) > botom_y) {
        tScPos.hh = (botom_y - tWaku.yy) * 2;
    }
    if (tWaku.yy < top_y) {
        tScPos.yy = top_y;
        tScPos.hh = tWaku.hh - (top_y - tWaku.yy) * 2;
    }

    if (tWaku.yy > top_y - 1) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, -1, -1, 2);
        Sprite_setRect(ptSprit, tScPos.xx, tScPos.yy, tScPos.ww, 2);
        Sprite_setRGBA(ptSprit, 255, 0, 0, 255);
        Sprite_setZ(ptSprit, 0);
        Sprite_entryZSort(ptSprit);
    }
    if (tWaku.yy + (tWaku.hh >> 1) < botom_y) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, -1, -1, 2);
        Sprite_setRect(ptSprit, tScPos.xx, tScPos.yy + (tScPos.hh >> 1), tScPos.ww + 2, 2);
        Sprite_setRGBA(ptSprit, 255, 0, 0, 255);
        Sprite_setZ(ptSprit, 0);
        Sprite_entryZSort(ptSprit);
    }
    if (tWaku.xx > left_x - 1) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, -1, -1, 2);
        Sprite_setRect(ptSprit, tScPos.xx, tScPos.yy, 2, tScPos.hh);
        Sprite_setRGBA(ptSprit, 255, 0, 0, 255);
        Sprite_setZ(ptSprit, 0);
        Sprite_entryZSort(ptSprit);
    }
    if (tWaku.xx + tWaku.ww < right_x) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, -1, -1, 2);
        Sprite_setRect(ptSprit, tScPos.xx + tScPos.ww, tScPos.yy, 2, tScPos.hh);
        Sprite_setRGBA(ptSprit, 255, 0, 0, 255);
        Sprite_setZ(ptSprit, 0);
        Sprite_entryZSort(ptSprit);
    }
}

/*
================
compWindow_init

Where the window with the whole canvas stands; the enlarged part is its upper left corner
================
*/
void compWindow_init(void)
{
    tCompWindow.xx = -245;
    tCompWindow.yy = -104;
    tCompWindow.ww = 263;
    tCompWindow.hh = 290;
    tCompWindow.drawBox_x = 0;
    tCompWindow.drawBox_y = 0;
}

/*
================
compWindow_menu

The pen is in the whole canvas: circle or cross takes hold of the box around the enlarged part and moves it
================
*/
void compWindow_menu(void)
{
    int xx;
    int yy;
    int ww;
    int hh;

    xx = tCompWindow.xx + tCompWindow.drawBox_x + 4;
    yy = tCompWindow.yy + tCompWindow.drawBox_y + 16;
    ww = 216 / (tDrawWindow.Expansion << 1) * (tDrawWindow.Expansion << 1);
    hh = 332 / (tDrawWindow.Expansion << 1) * (tDrawWindow.Expansion << 1);
    ww /= tDrawWindow.Expansion;
    hh /= tDrawWindow.Expansion;

    if (pad1 & (SCE_PADRright | SCE_PADRdown)) {
        if (xx < tPen.xx && tPen.xx < xx + ww && yy < tPen.yy && tPen.yy < yy + hh / 2) {
            if (!drawBox_flag) {
                drawBox_fx = tPen.xx - xx;
                drawBox_fy = tPen.yy - yy;
                drawBox_flag = 1;
            }
        }
        tCompWindow.drawBox_x = tPen.xx - drawBox_fx - tCompWindow.xx - 4;
        tCompWindow.drawBox_y = (tPen.yy - drawBox_fy - tCompWindow.yy - 16) * 2;
        DrawWaku_setPos();
        tPen.xx = tCompWindow.xx + tCompWindow.drawBox_x + 4 + drawBox_fx;
        tPen.yy = tCompWindow.yy + tCompWindow.drawBox_y / 2 + drawBox_fy + 16;
    } else {
        drawBox_fx = 0;
        drawBox_fy = 0;
        drawBox_flag = 0;
    }
}

/*
================
DrawWaku_setPos

Keeps the enlarged part inside of the canvas
================
*/
void DrawWaku_setPos(void)
{
    int ww = tDrawWindow.tDrawCanvas.ww / tDrawWindow.Expansion;    // our name
    int hh = tDrawWindow.tDrawCanvas.hh / tDrawWindow.Expansion;    // our name

    if (tCompWindow.drawBox_x < 0) {
        tCompWindow.drawBox_x = 0;
    }
    if (tCompWindow.drawBox_x + ww >= 256) {
        tCompWindow.drawBox_x = 256 - ww;
    }
    if (tCompWindow.drawBox_y < 0) {
        tCompWindow.drawBox_y = 0;
    }
    if (tCompWindow.drawBox_y + hh >= 256) {
        tCompWindow.drawBox_y = 256 - hh;
    }
}

/*
================
RangeBox_disp

Draws the four sides of a rectangle; rgba is 0xAARRGGBB
================
*/
void RangeBox_disp(int xx, int yy, int ww, int hh, int rgba)
{
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, xx, yy, ww, 2);
    Sprite_setRGBA(ptSprit, rgba >> 16 & 0xFF, rgba >> 8 & 0xFF, rgba & 0xFF, rgba >> 24 & 0xFF);
    Sprite_setZ(ptSprit, 0);
    Sprite_entryZSort(ptSprit);
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, xx, yy + (hh >> 1), ww, 2);
    Sprite_setRGBA(ptSprit, rgba >> 16 & 0xFF, rgba >> 8 & 0xFF, rgba & 0xFF, rgba >> 24 & 0xFF);
    Sprite_setZ(ptSprit, 0);
    Sprite_entryZSort(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, xx, yy, 2, hh);
    Sprite_setRGBA(ptSprit, rgba >> 16 & 0xFF, rgba >> 8 & 0xFF, rgba & 0xFF, rgba >> 24 & 0xFF);
    Sprite_setZ(ptSprit, 0);
    Sprite_entryZSort(ptSprit);
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, xx + ww, yy, 2, hh);
    Sprite_setRGBA(ptSprit, rgba >> 16 & 0xFF, rgba >> 8 & 0xFF, rgba & 0xFF, rgba >> 24 & 0xFF);
    Sprite_setZ(ptSprit, 0);
    Sprite_entryZSort(ptSprit);
}

/*
================
compWindow_disp

Draws the whole canvas, and on it the red box around the enlarged part
================
*/
void compWindow_disp(void)
{
    int xx;
    int yy;
    int ww;
    int hh;
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tCWindowImage.pic_group, tCWindowImage.pic, 2);
    Sprite_setUV(ptSprit, tCWindowImage.xx, tCWindowImage.yy, tCWindowImage.xx + tCWindowImage.ww - 1, tCWindowImage.yy + tCWindowImage.hh - 1);
    Sprite_setRect(ptSprit, tCompWindow.xx, tCompWindow.yy, tCWindowImage.ww, tCWindowImage.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    xx = tCompWindow.xx + tCompWindow.drawBox_x + 4;
    yy = tCompWindow.yy + ((tCompWindow.drawBox_y + 32) >> 1);
    ww = 216 / (tDrawWindow.Expansion << 1) * (tDrawWindow.Expansion << 1);
    hh = 332 / (tDrawWindow.Expansion << 1) * (tDrawWindow.Expansion << 1);
    ww = ww / tDrawWindow.Expansion;
    hh = hh / tDrawWindow.Expansion;
    RangeBox_disp(xx, yy, ww, hh, 0xFFFF0000);

    xx = tCompWindow.xx + tCanvas_pos.xx;
    yy = tCompWindow.yy + tCanvas_pos.yy / 2;
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tCanvasImage.pic_group, tCanvasImage.pic, 2);
    Sprite_setUV(ptSprit, tCanvasImage.xx, tCanvasImage.yy, tCanvasImage.xx + tCanvasImage.ww - 1, tCanvasImage.yy + tCanvasImage.hh - 1);
    Sprite_setRect(ptSprit, xx, yy, tCanvasImage.ww, tCanvasImage.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);
}

/*
================
toolWindow_init

Where the window with the seven tools stands; the pen is chosen
================
*/
void toolWindow_init(void)
{
    int ii;

    tToolWindow.xx = 19;
    tToolWindow.yy = -104;
    tToolWindow.ww = 223;
    tToolWindow.hh = 48;
    tToolWindow.choice_box = kTOOL_PEN;
    tToolWindow.push_box = -1;
    tToolWindow.gui_box = -1;
    tToolWindow.tmp_box = -1;
    for (ii = 0; ii < 7; ii++) {
        tToolWindow.boxFade[ii] = 128;
    }
    tToolWindow.calVal = 1;
}

/*
================
toolWindow_pad

Chooses a tool: L2 and R2 go from one to the next, and a button works on the box that the pen is in. The chosen box
comes and goes in brightness until it is pushed.
================
*/
void toolWindow_pad(void)
{
    int ii;

    tToolWindow.choice_box = Pad_sel(trg1, 2, 1, tToolWindow.choice_box);
    tToolWindow.gui_box = getToolBoxId(tPen.xx, tPen.yy);
    if (tToolWindow.choice_box >= kMAX_TOOL_BOX) {
        tToolWindow.choice_box = kTOOL_PEN;
    }
    if (tToolWindow.choice_box < kTOOL_PEN) {
        tToolWindow.choice_box = kTOOL_OPTION;
    }

    if (trg1 & (SCE_PADL2 | SCE_PADR2)) {
        PlaySndVOICE(0x3F01);
        Pen_statusReset();
        setPenBrush(tToolWindow.choice_box);
        Caption_set(tToolWindow.choice_box);
        return;
    }
    if (tToolWindow.gui_box != -1) {
        if (trg1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1)) {
            PlaySndVOICE(0x3F00);
            tToolWindow.tmp_box = tToolWindow.choice_box;
            tToolWindow.push_box = tToolWindow.gui_box;
            tToolWindow.choice_box = tToolWindow.gui_box;
            setPenBrush(tToolWindow.gui_box);
            Caption_set(tToolWindow.push_box);
        }
    } else if (trg1 & SCE_PADL1) {
        PlaySndVOICE(0x3F00);
        tToolWindow.push_box = tToolWindow.choice_box;
        tToolWindow.tmp_box = tToolWindow.choice_box;
        setPenBrush(tToolWindow.choice_box);
        Caption_set(tToolWindow.push_box);
    }
    palete_stamp_window_chang();

    for (ii = 0; ii < 7; ii++) {
        if (ii == tToolWindow.choice_box && tToolWindow.push_box != ii) {
            tToolWindow.boxFade[ii] += tToolWindow.calVal;
            if (tToolWindow.boxFade[ii] == 64 || tToolWindow.boxFade[ii] == 164) {
                tToolWindow.calVal = -tToolWindow.calVal;
            }
        } else if (tToolWindow.choice_box != ii) {
            tToolWindow.boxFade[ii] = 128;
        }
    }
}

/*
================
getToolBoxId

The tool at (xx, yy) of the screen, -1 for none
================
*/
int getToolBoxId(int xx, int yy)
{
    int ii;
    int box_x;
    int box_y;

    for (ii = 0; ii < 7; ii++) {
        box_x = tToolWindow.xx + tTlBox_pos[ii].xx;
        box_y = tToolWindow.yy + tTlBox_pos[ii].yy;
        if (box_x < xx && xx < box_x + tTlBox_pos[ii].ww && box_y < yy && yy < box_y + tTlBox_pos[ii].hh / 2) {
            return ii;
        }
    }
    return -1;
}

/*
================
getPushToolBoxId

The same, but only when a button was just pressed. Nothing in the game calls it.
================
*/
int getPushToolBoxId(int xx, int yy)
{
    int id;

    id = -1;
    if (trg1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1)) {
        id = getToolBoxId(xx, yy);
    }
    return id;
}

/*
================
palette_stamp_slideWindow

Exchanges the windows of the colours and of the stamps, 60 points in each frame, until SlideLock is 0
================
*/
void palette_stamp_slideWindow(void)
{
    if (SlideLock) {
        if (!plt_stamp_Switch) {
            tStampWindow.xx -= 60;
            if (tStampWindow.xx < -529) {
                tStampWindow.xx = -529;
            }
            tPaletteWindow.yy -= 60;
            if (tPaletteWindow.yy < 41) {
                tPaletteWindow.yy = 41;
            }
            if (tPaletteWindow.yy == 41 && tStampWindow.xx == -529) {
                SlideLock = 0;
            }
        } else {
            tStampWindow.yy -= 60;
            if (tStampWindow.yy < 41) {
                tStampWindow.yy = 41;
            }
            tPaletteWindow.xx -= 60;
            if (tPaletteWindow.xx < -529) {
                tPaletteWindow.xx = -529;
            }
            if (tPaletteWindow.xx == -529 && tStampWindow.yy == 41) {
                SlideLock = 0;
            }
        }
    }
}

/*
================
palete_stamp_window_chang

Begins to exchange them when the stamp was chosen, or another tool after it
================
*/
void palete_stamp_window_chang(void)
{
    if (tToolWindow.choice_box != kTOOL_STAMP && plt_stamp_Switch != 0) {
        tPaletteWindow.yy = 113;
        tPaletteWindow.xx = -245;
        tStampWindow.yy = 41;
        tStampWindow.xx = -245;
        plt_stamp_Switch = 0;
        SlideLock = 1;
        tStampWindow.Zbuffer = 0;
        tPaletteWindow.Zbuffer = 400;
    } else if (tToolWindow.choice_box == kTOOL_STAMP && plt_stamp_Switch != 1) {
        tStampWindow.yy = 113;
        tStampWindow.xx = -245;
        tPaletteWindow.yy = 41;
        tPaletteWindow.xx = -245;
        plt_stamp_Switch = 1;
        SlideLock = 1;
        tStampWindow.Zbuffer = 400;
        tPaletteWindow.Zbuffer = 0;
    }
}

/*
================
Caption_set

Shows the plate of a tool: with a list for the pens and the options, else only its name. Undo works at once.
================
*/
void Caption_set(int select_box)
{
    switch (select_box) {
    case kTOOL_FILL:
    case kTOOL_STAMP:
        Caption_Treatment(select_box);
        break;
    case kTOOL_PEN:
    case kTOOL_LINE:
    case kTOOL_BOX:
    case kTOOL_OPTION:
        if (pad1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1)) {
            CommonCatption_set(select_box);
        }
        break;
    case kTOOL_UNDO:
        if (pad1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1)) {
            UndoCap_Treatment(select_box);
        }
        Caption_Treatment(select_box);
        break;
    }
}

/*
================
Caption_Treatment

Lets the name of a tool appear below its box, unless it is there already
================
*/
void Caption_Treatment(int tool_id)
{
    StEvCaption *ev;

    if (tToolWindow.popBox[tool_id] != 1) {
        ev = (StEvCaption *) Event_request(sizeof(StEvCaption), Ev_Caption_Treatment, 0x8000);    // BUG: not tested for NULL
        tToolWindow.popBox[tool_id] = 1;
        ev->tool_id = tool_id;
        ev->xx = tToolWindow.xx + tTlBox_pos[tool_id].xx + tTlBoxIcon[tool_id][0].ww / 2 - tCaptionImage[tool_id].ww / 3;
        if (tool_id == kTOOL_UNDO) {
            ev->xx = tToolWindow.xx + tTlBox_pos[tool_id].xx - tCaptionImage[tool_id].ww / 3;
        }
        ev->yy = tToolWindow.yy + tTlBox_pos[tool_id].yy / 2 + tTlBoxIcon[tool_id][0].hh / 2;
        ev->hh = tCaptionImage[tool_id].hh;
        ev->add = 2;
        ev->caption_place = kCAPTION_OPEN;
        ev->capWait = 0;
        ev->alpha = 0;
    }
}

/*
================
Ev_Caption_Treatment

The name of a tool: appears, stays for 41 frames and fades away
================
*/
void Ev_Caption_Treatment(StEvCaption *ptCap)
{
    int id;
    StSprite *ptSprit;

    id = ptCap->tool_id;
    switch (ptCap->caption_place) {
    case kCAPTION_OPEN:
        ptCap->alpha += 5;
        if (ptCap->alpha > 128) {
            ptCap->alpha = 128;
            ptCap->caption_place = KCAPTION_WAIT;
        }
        break;
    case KCAPTION_WAIT:
        ptCap->capWait++;
        if (ptCap->capWait > 40) {
            ptCap->caption_place = kCAPTION_CLOSE;
            ptCap->add = -ptCap->add;
            ptCap->end_hh = tCaptionImage[id].hh / 2;
        }
        break;
    case kCAPTION_CLOSE:
        ptCap->alpha -= 5;
        if (ptCap->alpha < 0) {
            ptCap->alpha = 0;
            ptCap->eve.flag = 0;
            tToolWindow.push_box = -1;
            tToolWindow.popBox[id] = 0;
        }
        break;
    }
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tCaptionImage[id].pic_group, tCaptionImage[id].pic, 2);
    Sprite_setUV(ptSprit, tCaptionImage[id].xx, tCaptionImage[id].yy, tCaptionImage[id].xx + tCaptionImage[id].ww,
            tCaptionImage[id].yy + tCaptionImage[id].hh);
    Sprite_setRect(ptSprit, ptCap->xx, ptCap->yy, tCaptionImage[id].ww, ptCap->hh);
    Sprite_setZ(ptSprit, 300);
    Sprite_setAlpha(ptSprit, ptCap->alpha);
    Sprite_entryZSort(ptSprit);
}

/*
================
CommonCatption_set

Opens the list of a tool, and goes on to the step that reads it: PenCaption_job() or OptionCaption_job()
================
*/
void CommonCatption_set(int box_id)
{
    tToolWindow.popBox[box_id] = 1;
    CmnCaption.box_id = box_id;
    CmnCaption.xx = tToolWindow.xx + tTlBox_pos[box_id].xx + tTlBoxIcon[box_id][0].ww / 2 - tCaptionImage[box_id].ww / 3;
    if (box_id == kTOOL_OPTION) {
        CmnCaption.xx = tToolWindow.xx + tTlBox_pos[box_id].xx - tCaptionImage[box_id].ww / 2;
    }
    CmnCaption.yy = tToolWindow.yy + tTlBox_pos[box_id].yy / 2 + tTlBoxIcon[box_id][0].hh / 2;
    CmnCaption.hh = tCaptionImage[box_id].hh;
    CmnCaption.add = 2;
    CmnCaption.caption_place = kOPTCAP_OPEN;
    CmnCaption.alpha = 0;
    if (box_id == kTOOL_PEN || box_id == kTOOL_LINE || box_id == kTOOL_BOX) {
        tOrder.sub_mode = kPENCAPTION_JOB;
    } else if (box_id == kTOOL_OPTION) {
        tOrder.sub_mode = kOPTIONCAPTION_JOB;
    }
}

StTexture tPenCapImage[] = {
    { 4, 145, 48, 18, 64, 2 },
    { 4, 158, 48, 18, 64, 2 },
    { 4, 174, 48, 18, 64, 2 },
    { 4, 194, 48, 18, 64, 2 }
};

/*
================
PenCaption_job

The list with the four sizes of the pen. It is open as long as the button is held; up and down choose, and letting go takes the
size. The arrow stands on the choice meanwhile.
================
*/
void PenCaption_job(void)
{
    int xx;
    int yy;
    StSprite *ptSprit;
    int box_id;

    box_id = CmnCaption.box_id;
    switch (CmnCaption.caption_place) {
    case kOPTCAP_OPEN:
        if (!(pad1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1))) {
            CmnCaption.caption_place = kOPTCAP_WAIT;
        }
        tPen.penIcon = kICON_ARROW;
        penThickSel_old = penThickSel = tPen.thick;
        tmpCursor_x = tPen.xx;
        tmpCursor_y = tPen.yy;
        CmnCaption.alpha += 10;
        if (CmnCaption.alpha > 128) {
            CmnCaption.alpha = 128;
            CmnCaption.caption_place = kOPTCAP_WAIT;
        }
        break;
    case kOPTCAP_WAIT:
        MouseMovementToAnalogPad(&tMouse, 0);
        if (trg1 & (SCE_PADLup | SCE_PADLdown)) {
            penThickSel = Pad_selUD(trg1, penThickSel, 0, kMAX_THICK_NUM - 1);
        } else {
            penThickSel = Pad1_analogTrxUD(penThickSel, 0, kMAX_THICK_NUM - 1);
        }
        if (penThickSel_old != penThickSel) {
            PlaySndVOICE(0x3F00);
            penThickSel_old = penThickSel;
        }
        if (!(pad1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1))) {
            tPen.thick = penThickSel;
            CmnCaption.caption_place = kOPTCAP_CLOSE;
            CmnCaption.add = -CmnCaption.add;
            tPen.xx = tmpCursor_x;
            tPen.yy = tmpCursor_y;
        }
        break;
    case kOPTCAP_CLOSE:
        CmnCaption.alpha -= 10;
        if (CmnCaption.alpha < 0) {
            CmnCaption.alpha = 0;
            tToolWindow.push_box = -1;
            tToolWindow.popBox[box_id] = 0;
            tOrder.sub_mode = kPAINTTOOL_JOB;
        }
        break;
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tCaptionImage[box_id].pic_group, tCaptionImage[box_id].pic, 2);
    Sprite_setUV(ptSprit, tCaptionImage[box_id].xx, tCaptionImage[box_id].yy, tCaptionImage[box_id].xx + tCaptionImage[box_id].ww + 1,
            tCaptionImage[box_id].yy + tCaptionImage[box_id].hh + 1);
    Sprite_setRect(ptSprit, CmnCaption.xx, CmnCaption.yy, tCaptionImage[box_id].ww, tCaptionImage[box_id].hh);
    Sprite_setZ(ptSprit, 100);
    Sprite_setAlpha(ptSprit, CmnCaption.alpha);
    Sprite_entryZSort(ptSprit);

    xx = CmnCaption.xx + PenCapBox_pos[penThickSel].xx;
    yy = CmnCaption.yy + (PenCapBox_pos[penThickSel].yy >> 1);
    if (CmnCaption.caption_place == kOPTCAP_WAIT) {
        tPen.xx = xx + (PenCapBox_pos[penThickSel].ww >> 1);
        tPen.yy = yy + (PenCapBox_pos[penThickSel].hh >> 1);
    }
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRGBA(ptSprit, 120, 120, 120, 64);
    Sprite_setRect(ptSprit, xx, yy, PenCapBox_pos[penThickSel].ww, PenCapBox_pos[penThickSel].hh);
    Sprite_setZ(ptSprit, 110);
    Sprite_entryZSort(ptSprit);
}

/*
================
OptionCaption_job

The list of the options, held open in the same way: back, load, save, empty the canvas, leave. Load, save and leave let the windows
slide out first.
================
*/
void OptionCaption_job(void)
{
    int xx;
    int yy;
    int hh;
    StSprite *ptSprit;

    switch (CmnCaption.caption_place) {
    case kOPTCAP_OPEN:
        if (!(pad1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1))) {
            CmnCaption.caption_place = kOPTCAP_WAIT;
        }
        tPen.penIcon = kICON_ARROW;
        optionSel_old = optionSel = kOPTION_CANSEL;
        tmpCursor_x = tPen.xx;
        tmpCursor_y = tPen.yy;
        CmnCaption.alpha += 10;
        if (CmnCaption.alpha > 128) {
            CmnCaption.alpha = 128;
            CmnCaption.caption_place = kOPTCAP_WAIT;
        }
        break;
    case kOPTCAP_WAIT:
        MouseMovementToAnalogPad(&tMouse, 0);
        if (trg1 & (SCE_PADLup | SCE_PADLdown)) {
            optionSel = Pad_selUD(trg1, optionSel, 0, kMAX_OPTION_NUM - 1);
        } else {
            optionSel = Pad1_analogTrxUD(optionSel, 0, kMAX_OPTION_NUM - 1);
        }
        if (optionSel_old != optionSel) {
            optionSel_old = optionSel;
            PlaySndVOICE(0x3F00);
        }
        if (!(pad1 & (SCE_PADRright | SCE_PADRdown | SCE_PADL1))) {
            CmnCaption.caption_place = kOPTCAP_CLOSE;
            CmnCaption.add = -CmnCaption.add;
            tPen.xx = tmpCursor_x;
            tPen.yy = tmpCursor_y;
        }
        break;
    case kOPTCAP_CLOSE:
        CmnCaption.alpha -= 5;
        if (CmnCaption.alpha < 0) {
            tToolWindow.push_box = -1;
            CmnCaption.alpha = 0;
            tToolWindow.popBox[kTOOL_OPTION] = 0;
            tOrder.sub_mode = kPAINTTOOL_JOB;
        }
        if (CmnCaption.alpha == 0) {
            tToolWindow.popBox[kTOOL_OPTION] = 0;
            switch (optionSel) {
            case kOPTION_LOAD:
                PlaySndVOICE(0x3F00);
                paintToolExitEnd = 2;
                paint_slideOut(kPAINTTOOL_END);
                CmnCaption.caption_place = kOPTCAP_CLOSE;
                break;
            case kOPTION_SAVE:
                PlaySndVOICE(0x3F00);
                paintToolExitEnd = 1;
                paint_slideOut(kPAINTTOOL_END);
                CmnCaption.caption_place = kOPTCAP_CLOSE;
                break;
            case kOPTION_RESET:
                PlaySndVOICE(0x3F00);
                tOrder.sub_mode = kMURALCLEAR_IN;
                CmnCaption.caption_place = kOPTCAP_CLOSE;
                break;
            case kOPTION_EXIT:
                PlaySndVOICE(0x3F00);
                paintToolExitEnd = 0;
                paint_slideOut(kPAINTTOOL_END);
                CmnCaption.caption_place = kOPTCAP_CLOSE;
                break;
            case kOPTION_CANSEL:
                PlaySndVOICE(0x3F02);
                tOrder.sub_mode = kPAINTTOOL_JOB;
                break;
            case kMAX_OPTION_NUM:
                break;
            }
        }
        break;
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tCaptionImage[kTOOL_OPTION].pic_group, tCaptionImage[kTOOL_OPTION].pic, 2);
    Sprite_setUV(ptSprit, tCaptionImage[kTOOL_OPTION].xx, tCaptionImage[kTOOL_OPTION].yy,
            tCaptionImage[kTOOL_OPTION].xx + tCaptionImage[kTOOL_OPTION].ww, tCaptionImage[kTOOL_OPTION].yy + tCaptionImage[kTOOL_OPTION].hh);
    Sprite_setRect(ptSprit, CmnCaption.xx, CmnCaption.yy, tCaptionImage[kTOOL_OPTION].ww, CmnCaption.hh);
    Sprite_setAlpha(ptSprit, CmnCaption.alpha);
    Sprite_setZ(ptSprit, 300);
    Sprite_entryZSort(ptSprit);

    xx = CmnCaption.xx + OptCapBox_pos[optionSel].xx;
    yy = CmnCaption.yy + (OptCapBox_pos[optionSel].yy >> 1);
    hh = OptCapBox_pos[optionSel].hh;
    if (CmnCaption.caption_place == kOPTCAP_WAIT) {
        tPen.xx = xx + (OptCapBox_pos[optionSel].ww >> 1);
        tPen.yy = yy + (hh >> 1);
    }
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRGBA(ptSprit, 120, 120, 120, 64);
    Sprite_setRect(ptSprit, xx, yy, OptCapBox_pos[optionSel].ww, hh);
    Sprite_setZ(ptSprit, 310);
    Sprite_entryZSort(ptSprit);
}

/*
================
UndoCap_Treatment

Begins to undo
================
*/
void UndoCap_Treatment(int tool_id)
{
    StEvCaption *ev;    // our name

    ev = (StEvCaption *) Event_request(sizeof(StEvCaption), Ev_UndoCap_Treatment, 0x8000);    // BUG: not tested for NULL
    ev->mode = 0;
    isPaintToolLock = UndoLock = 1;
}

/*
================
Ev_UndoCap_Treatment

Undo: takes the canvas back, and half a second later the tool that was chosen before
================
*/
void Ev_UndoCap_Treatment(StEvCaption *ptUndoCap)
{
    switch (ptUndoCap->mode) {
    case 0:
        ptUndoCap->mode = 1;
        undoLoop = 0;
        break;
    case 1:
        popCanvas();
        ImageTrans_vif1entry(&tMuralITrans);
        ptUndoCap->mode = 2;
        break;
    case 2:
        if (undoLoop++ >= 30) {
            tToolWindow.choice_box = tToolWindow.tmp_box;
            setPenBrush(tToolWindow.tmp_box);
            ptUndoCap->eve.flag = 0;
            isPaintToolLock = UndoLock = 0;
        }
        break;
    }
}

/*
================
getCapBoxID

Which of `num` boxes the point (px, py) is in, -1 for none. The boxes lie relative to (fx, fy).
================
*/
int getCapBoxID(int px, int py, int fx, int fy, StPoint *ptSearch, int num)
{
    int ii;
    int xx;
    int yy;

    for (ii = 0; ii < num; ii++) {
        xx = fx + ptSearch[ii].xx;
        yy = fy + ptSearch[ii].yy / 2;
        if (px >= xx && px <= xx + ptSearch[ii].ww && py >= yy && py <= yy + ptSearch[ii].hh / 2) {
            return ii;
        }
    }
    return -1;
}

/*
================
toolWindow_disp

Draws the tools; the one that was pushed has another picture
================
*/
void toolWindow_disp(void)
{
    int ii;
    StSprite *ptSprit;
    int push;    // our name
    int xx;      // our name
    int yy;      // our name

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tTWindowImage.pic_group, tTWindowImage.pic, 1);
    Sprite_setUV(ptSprit, tTWindowImage.xx, tTWindowImage.yy, tTWindowImage.xx + tTWindowImage.ww - 1, tTWindowImage.yy + tTWindowImage.hh - 1);
    Sprite_setRect(ptSprit, tToolWindow.xx, tToolWindow.yy, tTWindowImage.ww, tTWindowImage.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    for (ii = 0; ii < 7; ii++) {
        push = tToolWindow.push_box == ii;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tTlBoxIcon[ii][push].pic_group, tTlBoxIcon[ii][push].pic, 1);
        Sprite_setUV(ptSprit, tTlBoxIcon[ii][push].xx, tTlBoxIcon[ii][push].yy, tTlBoxIcon[ii][push].xx + tTlBoxIcon[ii][push].ww - 1,
                tTlBoxIcon[ii][push].yy + tTlBoxIcon[ii][push].hh - 1);
        xx = tToolWindow.xx + tTlBox_pos[ii].xx;
        yy = tToolWindow.yy + tTlBox_pos[ii].yy / 2;
        Sprite_setRect(ptSprit, xx, yy, tTlBox_pos[ii].ww, tTlBox_pos[ii].hh);
        if (tToolWindow.choice_box != tToolWindow.push_box) {
            Sprite_setRGBA(ptSprit, tToolWindow.boxFade[ii], tToolWindow.boxFade[ii], tToolWindow.boxFade[ii], tToolWindow.boxFade[ii]);
        }
        Sprite_setZ(ptSprit, 100);
        Sprite_entry(ptSprit);
    }
}

/*
================
paletteWindow_init

The window of the colours: white for the first button and black for the second, and the sliders where these colours are
================
*/
void paletteWindow_init(void)
{
    int ii;
    int jj;

    tPaletteWindow.xx = -245;
    tPaletteWindow.yy = 41;
    tPaletteWindow.ww = 264;
    tPaletteWindow.hh = 124;
    tPaletteWindow.Zbuffer = 400;
    tPaletteWindow.isPaletteLock = 0;
    tPaletteWindow.isSldrLock = 0;
    ImageTrans_init(&tHsbITrans);
    ImageTrans_create(&tHsbITrans, 63, 1, tPaletteWindow.hsbPalette);
    tPaletteWindow.tHsb = RGBtoHSB(255, 255, 255);
    setPaletteChart();
    tPaletteWindow.tRgb[0].rr = 255;
    tPaletteWindow.tRgb[0].gg = 255;
    tPaletteWindow.tRgb[0].bb = 255;
    tPaletteWindow.tRgb[1].rr = 0;
    tPaletteWindow.tRgb[1].gg = 0;
    tPaletteWindow.tRgb[1].bb = 0;

    for (jj = 0; jj < 2; jj++) {
        for (ii = 0; ii < 3; ii++) {
            sliderBar_init(&tSldr_rgb[jj][ii]);
            sliderBar_setRange(&tSldr_rgb[jj][ii], 0, 46 - tSldrRgbImage.ww, 255);
        }
        slider_setVal(&tSldr_rgb[jj][0], tPaletteWindow.tRgb[jj].rr);
        tSldrRgb_pos[jj][0].xx = sldr_defPos[jj] + tSldr_rgb[jj][0].pos;
        slider_setVal(&tSldr_rgb[jj][1], tPaletteWindow.tRgb[jj].gg);
        tSldrRgb_pos[jj][1].xx = sldr_defPos[jj] + tSldr_rgb[jj][1].pos;
        slider_setVal(&tSldr_rgb[jj][2], tPaletteWindow.tRgb[jj].bb);
        tSldrRgb_pos[jj][2].xx = sldr_defPos[jj] + tSldr_rgb[jj][2].pos;
    }
}

/*
================
sliderSpen_check

Finds the slider under the pen, or the small button at one of its ends; not while a slider is being moved
================
*/
void sliderSpen_check(StSliderStatus *ptSlderSts)
{
    int btn_id;
    int spn_id;
    int sldr_id;
    int spn_lr;

    if (!tSlderSpnSts.isSliderPush) {
        ptSlderSts->sldr_id = -1;
        ptSlderSts->btn_id = -1;
        ptSlderSts->spn_lr = -1;
        for (btn_id = 0; btn_id < 2; btn_id++) {
            sldr_id = getCapBoxID(tPen.xx, tPen.yy, tPaletteWindow.xx, tPaletteWindow.yy, tSldrCap_Search[btn_id], 3);
            if (sldr_id != -1) {
                ptSlderSts->sldr_id = sldr_id;
                ptSlderSts->btn_id = btn_id;
            }
            for (spn_id = 0; spn_id < 3; spn_id++) {
                spn_lr = getCapBoxID(tPen.xx, tPen.yy, tPaletteWindow.xx, tPaletteWindow.yy, tSpnRgb_pos[btn_id][spn_id], 2);
                if (spn_lr != -1) {
                    ptSlderSts->spn_lr = spn_lr;
                    ptSlderSts->btn_id = btn_id;
                    ptSlderSts->sldr_id = spn_id;
                }
            }
        }
    }
}

/*
================
paletteWindow_menu

The pen is in the window of the colours. Circle works on the first colour and cross on the second: in the field a point of
the present hue is taken, in the bar beside it the hue itself. Below them each colour has three sliders for red, green and blue, with a small
button at each end.
================
*/
void paletteWindow_menu(void)
{
    int id;
    int spn_id;
    int spn_lr;
    int sldr_id;
    int yy;
    int btn_id;
    int min_x;
    int max_x;
    int min_y;
    int max_y;

    id = getCapBoxID(tPen.xx, tPen.yy, tPaletteWindow.xx, tPaletteWindow.yy, &tHsb_pos, 1);
    btn_id = getBtn_ID();
    if (tPaletteWindow.isPaletteLock) {
        min_x = tPaletteWindow.xx + tHsb_pos.xx;
        max_x = min_x + tHsb_pos.ww;
        min_y = tPaletteWindow.yy + (tHsb_pos.yy >> 1);
        max_y = min_y + (tHsb_pos.hh >> 1);
        if (tPen.xx < min_x) {
            tPen.xx = min_x;
        }
        if (tPen.xx > max_x) {
            tPen.xx = max_x;
        }
        if (tPen.yy < min_y) {
            tPen.yy = min_y;
        }
        if (tPen.yy > max_y) {
            tPen.yy = max_y;
        }
        id = getCapBoxID(tPen.xx, tPen.yy, tPaletteWindow.xx, tPaletteWindow.yy, &tHsb_pos, 1);
    }
    if (id != -1 && btn_id != -1) {
        tPaletteWindow.isPaletteLock = 1;
    } else if (btn_id == -1) {
        tPaletteWindow.isPaletteLock = 0;
    }
    if (id != -1 && btn_id != -1) {
        tPaletteWindow.isPaletteLock = 1;
        tPaletteWindow.tHsb.sat = tPen.xx - (tPaletteWindow.xx + tHsb_pos.xx);
        tPaletteWindow.tHsb.bri = 100 - (tPen.yy - (tPaletteWindow.yy + (tHsb_pos.yy >> 1))) * 2;
        tPaletteWindow.tRgb[btn_id] = HSBtoRGB(tPaletteWindow.tHsb.hue, tPaletteWindow.tHsb.sat, tPaletteWindow.tHsb.bri);
        slider_setVal(&tSldr_rgb[btn_id][0], tPaletteWindow.tRgb[btn_id].rr);
        tSldrRgb_pos[btn_id][0].xx = sldr_defPos[btn_id] + tSldr_rgb[btn_id][0].pos;
        slider_setVal(&tSldr_rgb[btn_id][1], tPaletteWindow.tRgb[btn_id].gg);
        tSldrRgb_pos[btn_id][1].xx = sldr_defPos[btn_id] + tSldr_rgb[btn_id][1].pos;
        slider_setVal(&tSldr_rgb[btn_id][2], tPaletteWindow.tRgb[btn_id].bb);
        tSldrRgb_pos[btn_id][2].xx = sldr_defPos[btn_id] + tSldr_rgb[btn_id][2].pos;
    }

    id = getCapBoxID(tPen.xx, tPen.yy, tPaletteWindow.xx, tPaletteWindow.yy, &tHsbHue_pos, 1);
    if (id != -1 && btn_id != -1) {
        yy = tPen.yy - (tPaletteWindow.yy + (tHsbHue_pos.yy >> 1));
        tPaletteWindow.tHsb.hue = (360 - (int) (yy * (360.0f / (tHsbHue_pos.hh / 2)))) % 360;
        setPaletteChart();
    }

    sliderSpen_check(&tSlderSpnSts);
    if (tSlderSpnSts.isSliderPush) {
        btn_id = tSlderSpnSts.btn_id;
        sldr_id = tSlderSpnSts.sldr_id;
        tPen.xx = tPaletteWindow.xx + tSldrRgb_pos[btn_id][sldr_id].xx + (tSldrRgbImage.ww >> 1);
        tPen.yy = tPaletteWindow.yy + ((tSldrRgb_pos[btn_id][sldr_id].yy + tSldrRgbImage.ww) >> 1);
    }
    if (pad1 & (SCE_PADRright | SCE_PADRdown)) {
        if (tSlderSpnSts.sldr_id != -1 && tSlderSpnSts.spn_lr == -1) {
            MouseMovementToAnalogPad(&tMouse, 0);
            tSlderSpnSts.isSliderPush = 1;
            btn_id = tSlderSpnSts.btn_id;
            sldr_id = tSlderSpnSts.sldr_id;
            sliderBar_pad(&tSldr_rgb[btn_id][sldr_id]);
            tSldrRgb_pos[btn_id][sldr_id].xx = sldr_defPos[btn_id] + tSldr_rgb[btn_id][sldr_id].pos;
            tPen.xx = tPaletteWindow.xx + tSldrRgb_pos[btn_id][sldr_id].xx + (tSldrRgbImage.ww >> 1);
            tPaletteWindow.tRgb[btn_id].rr = tSldr_rgb[btn_id][0].val;
            tPaletteWindow.tRgb[btn_id].gg = tSldr_rgb[btn_id][1].val;
            tPaletteWindow.tRgb[btn_id].bb = tSldr_rgb[btn_id][2].val;
        }
    } else {
        tSlderSpnSts.isSliderPush = 0;
    }
    if (trx1 & (SCE_PADRright | SCE_PADRdown)) {
        if (tSlderSpnSts.spn_lr != -1) {
            PlaySndVOICE(0x3F00);
            btn_id = tSlderSpnSts.btn_id;
            spn_id = tSlderSpnSts.sldr_id;
            spn_lr = tSlderSpnSts.spn_lr;
            if (spn_lr == 0) {
                sliderSpn_add(&tSldr_rgb[btn_id][spn_id], -1);
            } else {
                sliderSpn_add(&tSldr_rgb[btn_id][spn_id], 1);
            }
            tSldrRgb_pos[btn_id][spn_id].xx = sldr_defPos[btn_id] + tSldr_rgb[btn_id][spn_id].pos;
            tPaletteWindow.tRgb[btn_id].rr = tSldr_rgb[btn_id][0].val;
            tPaletteWindow.tRgb[btn_id].gg = tSldr_rgb[btn_id][1].val;
            tPaletteWindow.tRgb[btn_id].bb = tSldr_rgb[btn_id][2].val;
        }
    }
    if (tSlderSpnSts.sldr_id != -1) {
        RGBCaption_Treatment(tSlderSpnSts.btn_id, tSlderSpnSts.sldr_id);
    }
}

/*
================
setPaletteChart

Paints the field of colours anew for the present hue: more saturation to the right, more brightness upwards, two points for each step
================
*/
void setPaletteChart(void)
{
    int sat;
    int bri;
    StRGB tRGB;
    int rgba;

    for (bri = 100; bri > 0; bri -= 2) {
        for (sat = 0; sat < 100; sat += 2) {
            tRGB = HSBtoRGB(tPaletteWindow.tHsb.hue, sat, bri);
            rgba = 0xFF000000 | tRGB.bb << 16 | tRGB.gg << 8 | tRGB.rr;
            tPaletteWindow.hsbPalette[(100 - bri) * 128 + sat] = rgba;
            tPaletteWindow.hsbPalette[(100 - bri) * 128 + sat + 128] = rgba;
            tPaletteWindow.hsbPalette[(100 - bri) * 128 + sat + 1] = rgba;
            tPaletteWindow.hsbPalette[(100 - bri) * 128 + sat + 129] = rgba;
        }
    }
    ImageTrans_vif1entry(&tHsbITrans);
}

/*
================
paletteWindow_disp

Draws the window of the colours: the small buttons and the sliders of both colours, the colours themselves and the field
================
*/
void paletteWindow_disp(void)
{
    int plate;
    int rgblen;
    int spnlr;
    int jj;
    int xx;
    int yy;
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tPWindowImage.pic_group, tPWindowImage.pic, 1);
    Sprite_setUV(ptSprit, tPWindowImage.xx, tPWindowImage.yy, tPWindowImage.xx + tPWindowImage.ww - 1, tPWindowImage.yy + tPWindowImage.hh - 1);
    Sprite_setRect(ptSprit, tPaletteWindow.xx, tPaletteWindow.yy, tPWindowImage.ww, tPWindowImage.hh);
    Sprite_setZ(ptSprit, tPaletteWindow.Zbuffer);
    Sprite_entry(ptSprit);

    for (plate = 0; plate < 2; plate++) {
        for (rgblen = 0; rgblen < 3; rgblen++) {
            for (spnlr = 0; spnlr < 2; spnlr++) {
                xx = tPaletteWindow.xx + tSpnRgb_pos[plate][rgblen][spnlr].xx;
                yy = tPaletteWindow.yy + tSpnRgb_pos[plate][rgblen][spnlr].yy / 2;
                ptSprit = CmnSprt_get();
                Sprite_initEz(ptSprit, tSpnRgbImage[spnlr].pic_group, tSpnRgbImage[spnlr].pic, 1);
                Sprite_setUV(ptSprit, tSpnRgbImage[spnlr].xx, tSpnRgbImage[spnlr].yy, tSpnRgbImage[spnlr].xx + tSpnRgbImage[spnlr].ww - 1,
                        tSpnRgbImage[spnlr].yy + tSpnRgbImage[spnlr].hh - 1);
                Sprite_setRect(ptSprit, xx, yy, tSpnRgbImage[spnlr].ww, tSpnRgbImage[spnlr].hh);
                if (tPaletteWindow.spnBtnFlag[plate][rgblen][spnlr] == 1) {
                    Sprite_setRGBA(ptSprit, 64, 64, 64, 64);
                }
                Sprite_setZ(ptSprit, tPaletteWindow.Zbuffer + 10);
                Sprite_entry(ptSprit);
            }
        }
    }

    for (plate = 0; plate < 2; plate++) {
        for (rgblen = 0; rgblen < 3; rgblen++) {
            xx = tPaletteWindow.xx + tSldrRgb_pos[plate][rgblen].xx;
            yy = tPaletteWindow.yy + tSldrRgb_pos[plate][rgblen].yy / 2;
            ptSprit = CmnSprt_get();
            Sprite_initEz(ptSprit, tSldrRgbImage.pic_group, tSldrRgbImage.pic, 1);
            Sprite_setUV(ptSprit, tSldrRgbImage.xx, tSldrRgbImage.yy, tSldrRgbImage.xx + tSldrRgbImage.ww - 1,
                    tSldrRgbImage.yy + tSldrRgbImage.hh - 1);
            Sprite_setRect(ptSprit, xx, yy, tSldrRgbImage.ww, tSldrRgbImage.hh);
            Sprite_setZ(ptSprit, tPaletteWindow.Zbuffer + 20);
            Sprite_entry(ptSprit);
        }
    }

    for (jj = 0; jj < 2; jj++) {
        xx = tPaletteWindow.xx + tDecPlt_pos[jj].xx;
        yy = tPaletteWindow.yy + tDecPlt_pos[jj].yy / 2;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, -1, -1, 2);
        Sprite_setRect(ptSprit, xx, yy, tDecPltImage.ww, tDecPltImage.hh);
        Sprite_setRGBA(ptSprit, tPaletteWindow.tRgb[jj].rr, tPaletteWindow.tRgb[jj].gg, tPaletteWindow.tRgb[jj].bb, 128);
        Sprite_setZ(ptSprit, tPaletteWindow.Zbuffer + 10);
        Sprite_entryZSort(ptSprit);
    }

    xx = tPaletteWindow.xx + tHsb_pos.xx;
    yy = tPaletteWindow.yy + tHsb_pos.yy / 2;
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tHSBImage.pic_group, tHSBImage.pic, 1);
    Sprite_setUV(ptSprit, tHSBImage.xx, tHSBImage.yy, tHSBImage.xx + tHSBImage.ww - 1, tHSBImage.yy + tHSBImage.hh - 1);
    Sprite_setRect(ptSprit, xx, yy, tHSBImage.ww, tHSBImage.hh);
    Sprite_setZ(ptSprit, tPaletteWindow.Zbuffer + 10);
    Sprite_entry(ptSprit);
}

/*
================
RGBtoHSB

The hue in degrees, 0 to 359, and saturation and brightness in hundredths
================
*/
StHSB RGBtoHSB(int rr, int gg, int bb)
{
    StHSB hsb;

    hsb.hue = getHue(rr, gg, bb);
    hsb.sat = getSaturation(rr, gg, bb);
    hsb.bri = getBrightness(rr, gg, bb);
    return hsb;
}

/*
================
maxRGB

The largest of the three
================
*/
int maxRGB(int rr, int gg, int bb)
{
    if (rr >= gg && rr >= bb) {
        return rr;
    }
    if (gg >= rr && gg >= bb) {
        return gg;
    }
    if (bb >= rr && bb >= gg) {
        return bb;
    }
    return 0;
}

/*
================
minRGB

The smallest of the three
================
*/
int minRGB(int rr, int gg, int bb)
{
    if (rr <= gg && rr <= bb) {
        return rr;
    }
    if (gg <= rr && gg <= bb) {
        return gg;
    }
    if (bb <= rr && bb <= gg) {
        return bb;
    }
    return 0;
}

/*
================
getHue

The hue in degrees, as RGBtoHSB(); 0 for a grey
================
*/
int getHue(int rr, int gg, int bb)
{
    int max;
    int hue;
    int ans;

    max = maxRGB(rr, gg, bb);
    ans = max - minRGB(rr, gg, bb);
    if (ans == 0) {
        return 0;
    }

    if (gg == max) {
        hue = (float) (bb - rr) / ans * 60.0f + 120.0f;
    } else if (bb == max) {
        hue = (float) (rr - gg) / ans * 60.0f + 240.0f;
    } else if (gg < bb) {
        hue = (float) (gg - bb) / ans * 60.0f + 360.0f;
    } else {
        hue = (float) (gg - bb) / ans * 60.0f;
    }
    return hue;
}

/*
================
getSaturation

The saturation, 0 to 100
================
*/
int getSaturation(int rr, int gg, int bb)
{
    int max;
    int min;

    max = maxRGB(rr, gg, bb);
    min = minRGB(rr, gg, bb);
    if (max == 0) {
        return 0;
    }
    return (float) (max - min) / max * 100.0f;
}

/*
================
getBrightness

The brightness, 0 to 100
================
*/
int getBrightness(int rr, int gg, int bb)
{
    int bri;    // our name

    bri = maxRGB(rr, gg, bb) / 2.55;
    return bri;
}

/*
================
getLuminance

How light a colour looks, 0 to 255. Nothing in the game calls it.
================
*/
int getLuminance(int rr, int gg, int bb)
{
    int lum;    // our name

    lum = rr * 0.298912 + gg * 0.586611 + bb * 0.114478;
    return lum;
}

/*
================
HSBtoRGB

The colour for a hue of 0 to 359 degrees and a saturation and brightness of 0 to 100; black for any other hue
================
*/
StRGB HSBtoRGB(int hue, int sat, int bri)
{
    int ss;
    int vv;
    int rr;
    int gg;
    int bb;
    StRGB tRGB;
    int low;    // our name
    int step;    // our name

    ss = sat * 2.55f;
    vv = bri * 2.55f;
    if (ss == 0) {
        gg = vv;
        rr = gg;
        bb = gg;
    } else {
        low = (255 - ss) * vv / 255;
        step = (vv - low) * (hue % 60) / 60;

        if (hue < 60) {
            rr = vv;
            bb = low;
            gg = bb + step;
        } else if (hue < 120) {
            gg = vv;
            bb = low;
            rr = gg - step;
        } else if (hue < 180) {
            gg = vv;
            rr = low;
            bb = rr + step;
        } else if (hue < 240) {
            bb = vv;
            rr = low;
            gg = bb - step;
        } else if (hue < 300) {
            bb = vv;
            gg = low;
            rr = gg + step;
        } else if (hue < 360) {
            rr = vv;
            gg = low;
            bb = rr - step;
        } else {
            rr = 0;
            gg = 0;
            bb = 0;
        }
    }
    tRGB.rr = rr;
    tRGB.gg = gg;
    tRGB.bb = bb;
    return tRGB;
}

/*
================
RGBCaption_Treatment

Shows the value of a slider beside it
================
*/
void RGBCaption_Treatment(int btnSldr, int rgbSldr)
{
    int lineSize;
    StEvRGBCaption *eve;

    lineSize = sldr_defPos[btnSldr];
    if (btnSldr == 1) {
        lineSize = 203;
    }
    eve = (StEvRGBCaption *) Event_request(sizeof(StEvRGBCaption), Ev_RGBCaption_Treatment, 0x8000);    // BUG: not tested for NULL
    eve->xx = tPaletteWindow.xx + lineSize + 23;
    eve->yy = tPaletteWindow.yy + (tSldrCap_Search[btnSldr] + rgbSldr)->yy / 2 - tRGBCapImage.hh / 2;
    eve->btnSldr = btnSldr;
    eve->rgbSldr = rgbSldr;
    eve->alpha = 128;
}

/*
================
Ev_RGBCaption_Treatment

The value of a slider: a small plate that fades away
================
*/
void Ev_RGBCaption_Treatment(StEvRGBCaption *rgbCap)
{
    int rgb;
    int xx;
    int yy;
    StSprite *ptSprit;

    rgbCap->alpha -= 10;
    if (rgbCap->alpha < 0) {
        rgbCap->alpha = 0;
        rgbCap->eve.flag = 0;
    }
    rgb = tSldr_rgb[rgbCap->btnSldr][rgbCap->rgbSldr].val;
    xx = rgbCap->xx + 17;
    yy = rgbCap->yy + 4;
    Fix_setBright(rgbCap->alpha);
    Fix_selFont(128, 1);
    Fix_printCenter(xx, yy, "%d", rgb);
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tRGBCapImage.pic_group, tRGBCapImage.pic, 2);
    Sprite_setUV(ptSprit, tRGBCapImage.xx, tRGBCapImage.yy, tRGBCapImage.xx + tRGBCapImage.ww - 1, tRGBCapImage.yy + tRGBCapImage.hh - 1);
    Sprite_setRect(ptSprit, rgbCap->xx, rgbCap->yy, tRGBCapImage.ww + 10, tRGBCapImage.hh + 5);
    Sprite_setAlpha(ptSprit, rgbCap->alpha);
    Sprite_setZ(ptSprit, 900);
    Sprite_entryZSort(ptSprit);
}

/*
================
stampWindow_init

The window with the stamps waits outside of the screen
================
*/
void stampWindow_init(void)
{
    tStampWindow.xx = -645;
    tStampWindow.yy = 41;
    tStampWindow.ww = 264;
    tStampWindow.hh = 124;
    tStampWindow.waku_id = 0;
    tStampWindow.prev_id = 0;
    tStampWindow.stamp_id = 0;
    tStampWindow.l1r1_btn[0] = 0;
    tStampWindow.l1r1_btn[1] = 0;
    tStampWindow.Zbuffer = 0;
}

/*
================
stampWindow_guiPad

The pen is in the window of the stamps: chooses one of the three that are shown, or goes on to the next or the last one with
the two small buttons
================
*/
void stampWindow_guiPad(void)
{
    int id;

    if (trx1 & (SCE_PADRright | SCE_PADRdown)) {
        id = getCapBoxID(tPen.xx, tPen.yy, tStampWindow.xx, tStampWindow.yy, tWaku_pos, 3);
        if (id != -1) {
            tStampWindow.waku_id = id;
        }
        id = getCapBoxID(tPen.xx, tPen.yy, tStampWindow.xx, tStampWindow.yy, tStampSpn_pos, 2);
        if (id == 0) {
            tStampWindow.prev_id--;
            if (tStampWindow.prev_id < 0) {
                tStampWindow.prev_id = 30;
            }
        } else if (id == 1) {
            tStampWindow.prev_id++;
            if (tStampWindow.prev_id > 30) {
                tStampWindow.prev_id = 0;
            }
        }
        // BUG: there are 31 stamps. stampWindow_pad(), which runs behind this function, puts it right
        tStampWindow.stamp_id = (tStampWindow.prev_id + tStampWindow.waku_id) % 30;
        stampTex_chang();
    }
}

/*
================
stampWindow_pad

The stamp that is painted: the one in the chosen of the three frames
================
*/
void stampWindow_pad(void)
{
    tStampWindow.stamp_id = (tStampWindow.prev_id + tStampWindow.waku_id) % 31;
}

/*
================
stampTex_chang

Sends the three stamps that are shown to the graphics synthesizer
================
*/
void stampTex_chang(void)
{
    int ii;
    int id;    // our name

    for (ii = 0; ii < 3; ii++) {
        id = (tStampWindow.prev_id + ii) % 31;
        ImageTrans_destroy(&tStampITrans[ii]);
        ImageTrans_init(&tStampITrans[ii]);
        ImageTrans_create(&tStampITrans[ii], 63, stamp_texTbl[ii], Image_getImageAddress(Image_getImage(73, id)));
        ImageTrans_vif1entry(&tStampITrans[ii]);
    }
}

/*
================
stampWindow_disp

Draws three stamps, the frame around the chosen one, and the buttons beside them
================
*/
void stampWindow_disp(void)
{
    int xx;
    int yy;
    int ii;
    int id;
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tSWindowImage.pic_group, tSWindowImage.pic, 1);
    Sprite_setUV(ptSprit, tSWindowImage.xx, tSWindowImage.yy, tSWindowImage.xx + tSWindowImage.ww - 1, tSWindowImage.yy + tSWindowImage.hh - 1);
    Sprite_setRect(ptSprit, tStampWindow.xx, tStampWindow.yy, tSWindowImage.ww, tSWindowImage.hh);
    Sprite_setZ(ptSprit, tStampWindow.Zbuffer);
    Sprite_entry(ptSprit);

    id = tStampWindow.waku_id;
    xx = tStampWindow.xx + tWaku_pos[id].xx - 4;
    yy = tStampWindow.yy + tWaku_pos[id].yy / 2 - 2;
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tWakuImage.pic_group, tWakuImage.pic, 1);
    Sprite_setUV(ptSprit, tWakuImage.xx, tWakuImage.yy, tWakuImage.xx + tWakuImage.ww - 1, tWakuImage.yy + tWakuImage.hh - 1);
    Sprite_setRect(ptSprit, xx, yy, tWakuImage.ww, tWakuImage.hh);
    Sprite_setZ(ptSprit, tStampWindow.Zbuffer + 10000);
    Sprite_entry(ptSprit);

    for (ii = 0; ii < 3; ii++) {
        xx = tStampWindow.xx + tWaku_pos[ii].xx + 2;
        yy = tStampWindow.yy + tWaku_pos[ii].yy / 2 + 2;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, 63, stamp_texTbl[ii], 2);
        Sprite_setUV(ptSprit, 0, 0, 64, 64);
        Sprite_setRect(ptSprit, xx, yy, 63, 63);
        Sprite_setZ(ptSprit, tStampWindow.Zbuffer + 100);
        Sprite_entry(ptSprit);
    }

    for (ii = 0; ii < 2; ii++) {
        xx = tStampWindow.xx + tStampSpn_pos[ii].xx;
        yy = tStampWindow.yy + tStampSpn_pos[ii].yy / 2;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tStampSpnImage[ii].pic_group, tStampSpnImage[ii].pic, 1);
        Sprite_setUV(ptSprit, tStampSpnImage[ii].xx, tStampSpnImage[ii].yy, tStampSpnImage[ii].xx + tStampSpnImage[ii].ww - 1,
                tStampSpnImage[ii].yy + tStampSpnImage[ii].hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tStampSpnImage[ii].ww, tStampSpnImage[ii].hh);
        Sprite_setZ(ptSprit, tStampWindow.Zbuffer + 100);
        Sprite_entry(ptSprit);
    }

    for (ii = 0; ii < 2; ii++) {
        xx = tStampWindow.xx + tStampLRSpn_pos[ii].xx;
        yy = tStampWindow.yy + tStampLRSpn_pos[ii].yy / 2;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tL1R1BtnImage[ii].pic_group, tL1R1BtnImage[ii].pic, 1);
        Sprite_setUV(ptSprit, tL1R1BtnImage[ii].xx, tL1R1BtnImage[ii].yy, tL1R1BtnImage[ii].xx + tL1R1BtnImage[ii].ww,
                tL1R1BtnImage[ii].yy + tL1R1BtnImage[ii].hh);
        if (tStampWindow.l1r1_btn[ii] == 1) {
            Sprite_setRGBA(ptSprit, 64, 64, 64, 64);
        }
        Sprite_setRect(ptSprit, xx, yy, tL1R1BtnImage[ii].ww, tL1R1BtnImage[ii].hh);
        Sprite_setZ(ptSprit, tStampWindow.Zbuffer + 100);
        Sprite_entry(ptSprit);
    }
}

/*
================
Slid_Window

Moves a window, whose place is *xx and *yy, by add_xx and add_yy in each frame until it has reached end_xx and end_yy
================
*/
void Slid_Window(int *xx, int *yy, int end_xx, int end_yy, int add_xx, int add_yy)
{
    StEvSlidWindow *eve;

    eve = (StEvSlidWindow *) Event_request(sizeof(StEvSlidWindow), Ev_Slid_Window, 0x8000);    // BUG: not tested for NULL
    eve->pxx = xx;
    eve->pyy = yy;
    eve->end_xx = end_xx;
    eve->end_yy = end_yy;
    eve->add_xx = add_xx;
    eve->add_yy = add_yy;
}

/*
================
Ev_Slid_Window

Moves the window. The first one that arrives sets SlideLock to 0.
================
*/
void Ev_Slid_Window(StEvSlidWindow *ptSlid)
{
    *ptSlid->pxx += ptSlid->add_xx;
    *ptSlid->pyy += ptSlid->add_yy;
    if (abs(ptSlid->end_xx - *ptSlid->pxx) < abs(ptSlid->add_xx)) {
        ptSlid->add_xx = ptSlid->end_xx - *ptSlid->pxx;
    }
    if (abs(ptSlid->end_yy - *ptSlid->pyy) < abs(ptSlid->add_yy)) {
        ptSlid->add_yy = ptSlid->end_yy - *ptSlid->pyy;
    }
    if (*ptSlid->pxx == ptSlid->end_xx && *ptSlid->pyy == ptSlid->end_yy) {
        ptSlid->eve.flag = 0;
        SlideLock = 0;
    }
}

/*
================
SlideOut

Goes on to the step jmpTbl when SlideLock is 0
================
*/
void SlideOut(int jmpTbl)
{
    StEvSlideOut *slide;    // our name

    slide = (StEvSlideOut *) Event_request(sizeof(StEvSlideOut), Ev_SlideOut, 0x8000);    // BUG: not tested for NULL
    slide->jmpTbl = jmpTbl;
}

/*
================
Ev_SlideOut

Waits for the windows, then goes on to the next step
================
*/
void Ev_SlideOut(StEvSlideOut *slide)
{
    if (SlideLock != 1) {
        tOrder.sub_mode = slide->jmpTbl;
        slide->eve.flag = 0;
    }
}

int hh = 0;
int ss = 0;
int bb = 0;

/*
================
paintTool_job

One frame of painting: moves the pen and works the window that it is in; while a line is being painted the window stays the same
================
*/
void paintTool_job(void)
{
    paintTool_pad();
    if (!isDrawPush) {
        paint_mode = paint_windowSel();
    }
    tPen.penIcon = kICON_ARROW;
    if (paint_mode != -1 && !SlideLock) {
        (*paint_JmpTbl[paint_mode])();
    }
    if (plt_stamp_Switch == 1) {
        stampWindow_pad();
    }
}

/*
================
Sample_menu

One frame of the unfinished screen for the stamps: L2 and R2 choose one of four things and square takes it, the last one leaves;
L1 and R1 go through ten pictures. Nothing goes to this step.
================
*/
void Sample_menu(void)
{
    sample_windowSel();
    tSmplSelWindow.choice_box = Pad_sel(trg1, 2, 1, tSmplSelWindow.choice_box);
    if (tSmplSelWindow.choice_box >= kMAX_SAMPLE_NUM) {
        tSmplSelWindow.choice_box = kSAMPLE_GROUND;
    }
    if (trg1 & SCE_PADRleft) {
        tSmplSelWindow.push_box = tSmplSelWindow.choice_box;
        switch (tSmplSelWindow.push_box) {
        case kSAMPLE_GROUND:
        case kSAMPLE_BACKGTOUND:
        case kSAMPLE_STAMP:
            break;
        case kSAMPLE_RETURN:
            tSmplPrevWindow.retpaint = 1;
            Sample_slideOut(kSAMPLE_END);
            break;
        }
    }
    if (!SlideLock) {
        (*sample_JmpTbl[tSmplSelWindow.push_box])();
    }

    tSmplPrevWindow.l1r1_btn[0] = 0;
    tSmplPrevWindow.l1r1_btn[1] = 0;
    if (!smplPrevLock) {
        tSmplPrevWindow.prev_id = Pad_sel(trg1, 8, 4, tSmplPrevWindow.prev_id);
        if (tSmplPrevWindow.prev_id < 0) {
            tSmplPrevWindow.prev_id = 9;
        }
        if (tSmplPrevWindow.prev_id > 9) {
            tSmplPrevWindow.prev_id = 0;
        }
        if (pad1 & SCE_PADL1) {
            tSmplPrevWindow.l1r1_btn[0] = 1;
        }
        if (pad1 & SCE_PADR1) {
            tSmplPrevWindow.l1r1_btn[1] = 1;
        }
    }
    if (!smplStampLock) {
        stampWindow_pad();
    }
    sample_disp();
}

/*
================
paintTool_mode

The paint program as a mode of the game
================
*/
void paintTool_mode(void)
{
    int mode = tOrder.main_mode;

    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    OpenPlayWaitSndBGM(0x3F02);
    paintTool_init();
    UsbMouse_init();
    pushCanvas();
    Framework_setup(&pDefaultGC->fw);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        CmnSprt_frame_init();
        MouseConditon_read(&tMouse, 0);
        MouseTrigerToPad1Triger(&tMouse);
        (*paintTool_JmpTbl[tOrder.sub_mode])();
        Event();
        palette_stamp_slideWindow();
        Pen_disp();
        drawWindow_disp();
        compWindow_disp();
        toolWindow_disp();
        stampWindow_disp();
        paletteWindow_disp();
        muralClear_disp();
        GC_frameEnd(pDefaultGC);
    }

    paintTool_exit();
    PauseSndBGM();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
sliderBar_init

An empty slider
================
*/
void sliderBar_init(StSliderBar *sldr)
{
    sldr->min = 0;
    sldr->max = 0;
    sldr->pos = 0.0f;
    sldr->val = 0;
    sldr->range = 0;
}

/*
================
sliderBar_setRange

A slider with values from min to `range`, which goes from min to max on the screen, and stands at its beginning
================
*/
void sliderBar_setRange(StSliderBar *sldr, int min, int max, int range)
{
    sldr->min = min;
    sldr->val = min;
    sldr->pos = (float) min;
    sldr->max = max;
    sldr->range = range;
}

/*
================
sliderBar_pad

Moves a slider with the left stick or the pad
================
*/
void sliderBar_pad(StSliderBar *sldr)
{
    if (pad1 & (SCE_PADLright | SCE_PADLleft)) {
        sldr->val = Pad_LR(pad1, sldr->val, 1);
    } else {
        sldr->val += Pad_getAnalogStanderd(tPort[0].tCon[0].cAna[2]) / 30;
    }
    if (sldr->val < sldr->min) {
        sldr->val = sldr->min;
    }
    if (sldr->val >= sldr->range) {
        sldr->val = sldr->range;
    }
    slider_setPos(sldr);
}

/*
================
sliderSpn_add

Changes the value of a slider by `add`
================
*/
void sliderSpn_add(StSliderBar *sldr, int add)
{
    sldr->val += add;
    if (sldr->val < sldr->min) {
        sldr->val = sldr->min;
    }
    if (sldr->val >= sldr->range) {
        sldr->val = sldr->range;
    }
    slider_setPos(sldr);
}

/*
================
slider_setPos

Where the slider stands on the screen for its value
================
*/
void slider_setPos(StSliderBar *sldr)
{
    float lineSize;

    lineSize = (float) (sldr->max - sldr->min) / sldr->range;
    sldr->pos = lineSize * sldr->val;
}

/*
================
slider_setVal

Gives a slider a value
================
*/
void slider_setVal(StSliderBar *sldr, int val)
{
    sldr->val = val;
    if (sldr->val < sldr->min) {
        sldr->val = sldr->min;
    }
    if (sldr->val >= sldr->range) {
        sldr->val = sldr->range;
    }
    slider_setPos(sldr);
}

/*
================
muralClearPlateIn

The question whether the canvas is to be emptied comes in from the right
================
*/
void muralClearPlateIn(void)
{
    tCrear_pos.xx -= 20;
    if (tCrear_pos.xx < -167) {
        tCrear_pos.xx = -167;
        tOrder.sub_mode++;
    }
}

/*
================
muralClear_menu

Circle empties the canvas, cross leaves it as it is
================
*/
void muralClear_menu(void)
{
    if (trg1 & SCE_PADRright) {
        CanvasReset();
        pushCanvas();
        tOrder.sub_mode++;
    } else if (trg1 & SCE_PADRdown) {
        tOrder.sub_mode++;
    }
}

/*
================
muralClear_disp

Draws the question "May the mural be emptied?", on a plate of two halves, with circle for yes and cross for no
================
*/
void muralClear_disp(void)
{
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tClearPlateL.pic_group, tClearPlateL.pic, 1);
    Sprite_setUV(ptSprit, tClearPlateL.xx, tClearPlateL.yy, tClearPlateL.xx + tClearPlateL.ww, tClearPlateL.yy + tClearPlateL.hh);
    Sprite_setRect(ptSprit, tCrear_pos.xx + 1, tCrear_pos.yy, tCrear_pos.ww - 1, tCrear_pos.hh - 1);
    Sprite_setZ(ptSprit, 0x1FFF05F);
    Sprite_entry(ptSprit);
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tClearPlateR.pic_group, tClearPlateR.pic, 1);
    Sprite_setUV(ptSprit, tClearPlateR.xx, tClearPlateR.yy, tClearPlateR.xx + tClearPlateR.ww, tClearPlateR.yy + tClearPlateR.hh);
    Sprite_setRect(ptSprit, tCrear_pos.xx + tCrear_pos.ww, tCrear_pos.yy, tCrear_pos.ww - 1, tCrear_pos.hh - 1);
    Sprite_setZ(ptSprit, 0x1FFF05F);
    Sprite_entry(ptSprit);
    Kanji_put(tCrear_pos.xx + 17, -10, "ミューラルを初期化してよろしいですか？");
    Kanji_setZ(0);
    Fix_selFont(128, 1);
    Fix_printCenter(tCrear_pos.xx + tCrear_pos.ww, 5, "\x80:YES \x83:NO");
    Fix_setZ(0);
}

/*
================
muralClearPlateOut

The question leaves to the left, and painting goes on
================
*/
void muralClearPlateOut(void)
{
    tCrear_pos.xx -= 20;
    if (tCrear_pos.xx < -590) {
        tCrear_pos.xx = 256;
        tOrder.sub_mode = kPAINTTOOL_JOB;
    }
}

/*
================
Sample_menu_init

Gets the screen for the stamps ready
================
*/
void Sample_menu_init(void)
{
    tStampWindow.xx = -245;
    tStampWindow.yy = 41;
    tStampWindow.Zbuffer = 0;
    tSmplPrevCover.yy = 147;    // guess: the member. A 147 is set here and once more below
    tSmplSelWindow.sample_mode = 1;
    tSmplSelWindow.choice_box = kSAMPLE_GROUND;
    tSmplPrevWindow.prev_id = 0;
    tSmplPrevWindow.retpaint = 0;
    tSmplPrevWindow.l1r1_btn[0] = 0;
    tSmplPrevWindow.l1r1_btn[1] = 0;
    tSmplPrevCover.xx = 19;
    tSmplPrevCover.yy = 147;
    tOrder.sub_mode++;
}

/*
================
Sample_slideIn

Its windows come in from the sides
================
*/
void Sample_slideIn(void)
{
    SlideLock = 1;
    tPrevWindow.xx = -535;
    Slid_Window(&tPrevWindow.xx, &tPrevWindow.yy, -245, -104, 20, 0);
    tSmplSelWindow.yy = -394;
    Slid_Window(&tSmplSelWindow.xx, &tSmplSelWindow.yy, 19, -104, 0, 20);
    tSmplPrevWindow.xx = 309;
    Slid_Window(&tSmplPrevWindow.xx, &tSmplPrevWindow.yy, 19, -47, -20, 0);
    tStampCover.xx = -245;
    tStampCover.yy = 331;
    Slid_Window(&tStampCover.xx, &tStampCover.yy, -245, 41, 0, -20);
    tStampWindow.yy = 331;
    Slid_Window(&tStampWindow.xx, &tStampWindow.yy, -245, 41, 0, -20);
    tOrder.sub_mode++;
}

/*
================
Sample_slideOut

They leave, then the step jmpTbl begins
================
*/
void Sample_slideOut(int jmpTbl)
{
    SlideLock = 1;
    Slid_Window(&tPrevWindow.xx, &tPrevWindow.yy, -535, -104, -20, 0);
    Slid_Window(&tSmplSelWindow.xx, &tSmplSelWindow.yy, 19, -394, 0, -20);
    Slid_Window(&tSmplPrevWindow.xx, &tSmplPrevWindow.yy, 309, -47, 20, 0);
    if (smplPrevLock == 1) {
        Slid_Window(&tSmplPrevCover.xx, &tSmplPrevCover.yy, 309, 147, 20, 0);
    }
    Slid_Window(&tStampWindow.xx, &tStampWindow.yy, -245, 331, 0, 20);
    if (smplStampLock == 1) {
        Slid_Window(&tStampCover.xx, &tStampCover.yy, -245, 331, 0, 20);
    }
    SlideOut(jmpTbl);
}

/*
================
Sample_menu_end

Back to painting
================
*/
void Sample_menu_end(void)
{
    Fix_printCenter(0, 0, "sample end\n");
    tOrder.sub_mode = kPAINTTOOL_SET;
}

/*
================
sample_windowSel

The window that the pen is in, an index for sample_JmpTbl[]; -1 is none
================
*/
int sample_windowSel(void)
{
    int mode;

    mode = -1;
    if (tPrevWindow.xx < tPen.xx && tPen.xx < tPrevWindow.xx + tPrevWindow.ww && tPrevWindow.yy < tPen.yy
            && tPen.yy < tPrevWindow.yy + tPrevWindow.hh / 2) {
        mode = 0;
    }
    if (tSmplSelWindow.xx < tPen.xx && tPen.xx < tSmplSelWindow.xx + tSmplSelWindow.ww && tSmplSelWindow.yy < tPen.yy
            && tPen.yy < tSmplSelWindow.yy + tSmplSelWindow.hh / 2) {
        mode = 1;
    }
    if (tSmplPrevWindow.xx < tPen.xx && tPen.xx < tSmplPrevWindow.xx + tSmplPrevWindow.ww && tSmplPrevWindow.yy < tPen.yy
            && tPen.yy < tSmplPrevWindow.yy + tSmplPrevWindow.hh / 2) {
        mode = 2;
    }
    if (tStampWindow.xx < tPen.xx && tPen.xx < tStampWindow.xx + tStampWindow.ww && tStampWindow.yy < tPen.yy
            && tPen.yy < tStampWindow.yy + tStampWindow.hh / 2) {
        mode = 3;
    }
    return mode;
}

/*
================
sample_disp

Draws the screen for the stamps
================
*/
void sample_disp(void)
{
    Pen_disp();
    smplPrevWindow_disp();
    sample_cover_disp();
    smplSelWindow_disp();
    stampWindow_disp();
}

/*
================
smplSelWindow_menu

The pen is in the window with the three kinds of samples: chooses one. The third has a picture of its own to look at, and the
covers of the two windows below change places.
================
*/
void smplSelWindow_menu(void)
{
    int id;

    if ((trg1 & (SCE_PADRright | SCE_PADRdown)) && !SlideLock) {
        id = getCapBoxID(tPen.xx, tPen.yy, tSmplSelWindow.xx, tSmplSelWindow.yy, tSmplSelBtn_pos, 3);
        if (id != -1) {
            if (id == 2) {
                if (tSmplSelWindow.sample_mode != id) {
                    smplPrevLock = 1;
                    smplStampLock = 0;
                    Slid_Window(&tStampCover.xx, &tStampCover.yy, -545, tStampCover.yy, -60, 0);
                    tSmplPrevCover.yy = 147;
                    Slid_Window(&tSmplPrevCover.xx, &tSmplPrevCover.yy, 19, -32, 0, -20);
                }
            } else if (tSmplSelWindow.sample_mode == 2) {
                smplStampLock = 1;
                smplPrevLock = 0;
                Slid_Window(&tSmplPrevCover.xx, &tSmplPrevCover.yy, 19, 147, 0, 20);
                tStampCover.xx = -545;
                Slid_Window(&tStampCover.xx, &tStampCover.yy, -245, tStampCover.yy, 60, 0);
            }
            tSmplSelWindow.sample_mode = id;
        }
    }
}

/*
================
smplSelWindow_disp

Draws the three kinds of samples; the chosen one has another picture
================
*/
void smplSelWindow_disp(void)
{
    int ii;
    int xx;
    int yy;
    StSprite *ptSprit;

    for (ii = 0; ii < 3; ii++) {
        xx = tSmplSelWindow.xx + tSmplSelBtn_pos[ii].xx;
        yy = tSmplSelWindow.yy + tSmplSelBtn_pos[ii].yy / 2;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tSmplSelBtnImage[ii].pic_group, tSmplSelBtnImage[ii].pic, 1);
        if (tSmplSelWindow.sample_mode == ii) {
            Sprite_setUV(ptSprit, tSmplSelBtnImage[ii].xx, tSmplSelBtnImage[ii].yy + tSmplSelBtnImage[ii].hh * 3,
                    tSmplSelBtnImage[ii].xx + tSmplSelBtnImage[ii].ww,
                    tSmplSelBtnImage[ii].yy + tSmplSelBtnImage[ii].hh + tSmplSelBtnImage[ii].hh * 3);
        } else {
            Sprite_setUV(ptSprit, tSmplSelBtnImage[ii].xx, tSmplSelBtnImage[ii].yy, tSmplSelBtnImage[ii].xx + tSmplSelBtnImage[ii].ww,
                    tSmplSelBtnImage[ii].yy + tSmplSelBtnImage[ii].hh);
        }
        Sprite_setRect(ptSprit, xx, yy, tSmplSelBtnImage[ii].ww, tSmplSelBtnImage[ii].hh);
        Sprite_setZ(ptSprit, 0);
        Sprite_entry(ptSprit);
    }
}

/*
================
smplPrevWindow_menu

Nothing yet
================
*/
void smplPrevWindow_menu(void)
{
}

/*
================
smplPrevWindow_disp

Draws the window with the sample, the buttons L1 and R1, and the plate "back to painting"
================
*/
void smplPrevWindow_disp(void)
{
    int ii;
    int xx;
    int yy;
    int id;
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tSmplPrevWndwImage.pic_group, tSmplPrevWndwImage.pic, 1);
    Sprite_setUV(ptSprit, tSmplPrevWndwImage.xx, tSmplPrevWndwImage.yy, tSmplPrevWndwImage.xx + tSmplPrevWndwImage.ww - 1,
            tSmplPrevWndwImage.yy + tSmplPrevWndwImage.hh - 1);
    Sprite_setRect(ptSprit, tSmplPrevWindow.xx, tSmplPrevWindow.yy, tSmplPrevWndwImage.ww, tSmplPrevWndwImage.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    for (ii = 0; ii < 2; ii++) {
        xx = tSmplPrevWindow.xx + tL1R1Btn_pos[ii].xx;
        yy = tSmplPrevWindow.yy + tL1R1Btn_pos[ii].yy / 2;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tL1R1BtnImage[ii].pic_group, tL1R1BtnImage[ii].pic, 1);
        Sprite_setUV(ptSprit, tL1R1BtnImage[ii].xx, tL1R1BtnImage[ii].yy, tL1R1BtnImage[ii].xx + tL1R1BtnImage[ii].ww,
                tL1R1BtnImage[ii].yy + tL1R1BtnImage[ii].hh);
        if (tSmplPrevWindow.l1r1_btn[ii] == 1) {
            Sprite_setRGBA(ptSprit, 64, 64, 64, 64);
        }
        Sprite_setRect(ptSprit, xx, yy, tL1R1BtnImage[ii].ww, tL1R1BtnImage[ii].hh);
        Sprite_setZ(ptSprit, 0);
        Sprite_entry(ptSprit);
    }

    id = tSmplPrevWindow.retpaint;
    xx = tSmplPrevWindow.xx + tRetPaint_pos.xx;
    yy = tSmplPrevWindow.yy + tRetPaint_pos.yy / 2;
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tRetPaintImage[id].pic_group, tRetPaintImage[id].pic, 1);
    Sprite_setUV(ptSprit, tRetPaintImage[id].xx, tRetPaintImage[id].yy, tRetPaintImage[id].xx + tRetPaintImage[id].ww - 1,
            tRetPaintImage[id].yy + tRetPaintImage[id].hh - 1);
    Sprite_setRect(ptSprit, xx, yy, tRetPaintImage[id].ww, tRetPaintImage[id].hh);
    Sprite_setZ(ptSprit, 10);
    Sprite_entry(ptSprit);
}

/*
================
sample_cover_disp

Draws the covers of the window with the sample and of the one with the stamps
================
*/
void sample_cover_disp(void)
{
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tSmplPrevCoverImage.pic_group, tSmplPrevCoverImage.pic, 1);
    Sprite_setUV(ptSprit, tSmplPrevCoverImage.xx, tSmplPrevCoverImage.yy, tSmplPrevCoverImage.xx + tSmplPrevCoverImage.ww - 1,
            tSmplPrevCoverImage.yy + tSmplPrevCoverImage.hh - 1);
    Sprite_setRect(ptSprit, tSmplPrevCover.xx, tSmplPrevCover.yy, tSmplPrevCoverImage.ww, tSmplPrevCoverImage.hh);
    Sprite_setZ(ptSprit, 400);
    Sprite_entry(ptSprit);
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tStampCoverImage.pic_group, tStampCoverImage.pic, 1);
    Sprite_setUV(ptSprit, tStampCoverImage.xx, tStampCoverImage.yy, tStampCoverImage.xx + tStampCoverImage.ww - 1,
            tStampCoverImage.yy + tStampCoverImage.hh - 1);
    Sprite_setRect(ptSprit, tStampCover.xx, tStampCover.yy, tStampCoverImage.ww, tStampCoverImage.hh);
    Sprite_setZ(ptSprit, 400);
    Sprite_entry(ptSprit);
}

/*
================
prevWindow_menu

Nothing yet
================
*/
void prevWindow_menu(void)
{
}

/*
================
prevWindow_disp

Draws the window for a preview. Nothing in the game calls it.
================
*/
void prevWindow_disp(void)
{
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tPrevWndwImage.pic_group, tPrevWndwImage.pic, 1);
    Sprite_setUV(ptSprit, tPrevWndwImage.xx, tPrevWndwImage.yy, tPrevWndwImage.xx + tPrevWndwImage.ww - 1, tPrevWndwImage.yy + tPrevWndwImage.hh - 1);
    Sprite_setRect(ptSprit, tPrevWindow.xx, tPrevWindow.yy, tPrevWndwImage.ww, tPrevWndwImage.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);
}
