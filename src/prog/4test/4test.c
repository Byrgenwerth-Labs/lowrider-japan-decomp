// 4test.c -- what the menus share for tests: helps that the finished game doesn't show any more, enter_wait(), and two test modes, one of which
// writes cars with new normals to the PC.

#include "common.h"

int sort = 0;
StSprite SprtHelpWindow;
StSprite SprtHelpWindow2;
char tmpname[128];
static StMouse tMouse;
StNbReadSgFile tNb_unify;

static int unifyProgress;
void (*unifysel_JmpTbl[])() = { cmn_fadein_wait, unifySel_pad, unifySel_unifyToPcSave, cmn_fadeout_wait, NULL };

/*
================
help_put

Empty in the finished game. guess: it wrote what the buttons do; the menus still hand over words such as "Decision".
================
*/
void help_put(char *str1, char *str2, char *str3)
{
}

/*
================
help_put2

Empty in the finished game. guess: it wrote what the buttons do; the menus still hand over words such as "Decision".
================
*/
void help_put2(char *str1, char *str2, char *str3)
{
}

float ang = 0.0f;

/*
================
enter_wait

Writes the sign of the button at (xx, yy), where it bobs up and down. 1 when circle or cross is among the buttons `trg`
================
*/
int enter_wait(int xx, int yy, int trg)
{
    Fix_selFont(128, 1);
    Fix_print(xx, yy + sinf(ang * PI / 180.0f) * 2.0f, "\x90");
    ang += 4.0f;
    if (trg & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        return 1;
    }
    return 0;
}

/*
================
snap_shot

Once saved the picture and answered 1 while it did. The finished game always gets 0.
================
*/
int snap_shot(void)
{
    return 0;
}

/*
================
StringLen_disp

Writes the first `len` lines of a text at (xx, yy), one below the other. `str` ends with NULL. 1 when there are more lines.
================
*/
int StringLen_disp(int xx, int yy, char **str, int len)
{
    int ii;

    for (ii = 0; ii < len; ii++) {
        if (!str[ii]) {
            return 0;
        }
        Kanji_put(xx, yy + ii * 10, str[ii]);
    }
    return str[len] != NULL;
}

/*
================
test_mode

An empty scene in which the mouse moves the camera. Nothing in the game goes there.
================
*/
void test_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    cameraSetPos(&pDefaultGC->camera, 477.97883f, 0.0f, -95.17379f);
    pDefaultGC->camera.rot.x = 0.0f;
    pDefaultGC->camera.rot.y = -0.74f;
    pDefaultGC->camera.rot.z = 0.0f;
    pDefaultGC->camera.rot.w = 0.67f;
    UsbMouse_init();
    MouseConditon_init(&tMouse);
    Framework_setup(&pDefaultGC->fw);

    while (mode == tOrder.main_mode) {
        Framework_frameStart(&pDefaultGC->fw);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        Event();
        MouseConditon_read(&tMouse, 0);
        Framework_frameEntryJob(&pDefaultGC->fw);
        Framework_frameSwap(&pDefaultGC->fw);
    }

    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
tire_chang_test

Nothing in the game calls it
================
*/
void tire_chang_test(void)
{
    if (pad1) {
        tSG_Parts.obj[0].flag |= 0x40000000;
        Obj3D_calc3D(&tSG_Parts.obj[0]);
    }
}

static int unifyProgress = 0;
static u_int unifySel = 0;
static u_int unifyModeSel = 0;

/*
================
unifySel_pad

Chooses the car, or the work, which circle begins
================
*/
void unifySel_pad(void)
{
    unifyModeSel = Pad_selUD(trg1, unifyModeSel, 0, 1);
    if (unifyModeSel == 0) {
        unifySel = Pad_selLR(trg1, unifySel, 0, 16);
        tDebSel.car1 = GameTable_GetCarIDToCDImage(unifySel);
        tDebSel.car1_color = GameTable_GetCarColorIDToCDImage(unifySel, 1);
    }
    if (trg1 & SCE_PADRright) {
        tOrder.sub_mode++;
        unifyProgress = 1;
    }
}

/*
================
unifySel_unifyToPcSave

Reads the car, one step in each frame, joins its normals and writes the file to the PC, into the folder unifycnv
================
*/
void unifySel_unifyToPcSave(void)
{
    char FileSaveName[256];

    switch (unifyProgress) {
    case 1:
        nbReadSg_read(&tNb_unify, tDebSel.car1_color, tDebSel.car1);
        unifyProgress++;
        break;
    case 2:
        if (tNb_unify.progress == 2) {
            unifyProgress++;
            nbReadSg_create(&tNb_unify, &tSG_Car, 21);
        }
        break;
    case 3:
        SG_unifyNormal(&tSG_Car);
        unifyProgress++;
        break;
    case 4:
        sprintf(FileSaveName, "host0:../unifycnv/%s", FS_id2name(tDebSel.car1));
        PC_BlockWrite(FileSaveName, tNb_unify.tNbFileBin.adrs, tNb_unify.tNbFileBin.size);
        Image_deleteGroup(21);
        SG_destroy(&tSG_Car);
        nbReadSg_destroy(&tNb_unify);
        unifyProgress = 0;
        tOrder.sub_mode--;
        break;
    }
}

char prog_str[][25] = {
    "No Progress",
    "SG read... ",
    "Unify..... ",
    "File Save  "
};

/*
================
unifySel_disp
================
*/
void unifySel_disp(void)
{
    char tmp[256];

    sprintf(tmp, "car  = %s", FS_id2name(tDebSel.car1));
    Fix_printCenter(0, -60, tmp);
    Fix_printCenter(0, 0, "CONVERT");
    Fix_printCenter(0, 60, prog_str[unifyProgress]);
    if (unifyModeSel == 0) {
        Fix_print(-100, -60, "*");
    } else {
        Fix_print(-60, 0, "*");
    }
}

/*
================
MD_unifyCnv

The test that joins the normals of a car. Nothing in the game goes there.
================
*/
void MD_unifyCnv(void)
{
    int mode;

    tOrder.sub_mode = 0;
    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        Event();
        FS_eventCall();
        (*unifysel_JmpTbl[tOrder.sub_mode])();
        unifySel_disp();
        GC_frameEnd(pDefaultGC);
    }
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}
