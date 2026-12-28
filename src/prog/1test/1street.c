// 1street.c -- the street battle: the player's car hops along a street with people at both sides, and wins those as fans who see the trick that they
// like

#include "common.h"

static void SoundTest(void);
static void OpenStreetMusic(void);
static void MuteStreetMusic(void);
static void CloseStreetMusic(void);
static void OpenCaptureScreen(void);
static void CloseCaptureScreen(void);
static void ExCaptureScreen(void);
static int IsSaveStart(void);
static int IsPause(void);
static void OpenStreetFrame(void);
static void CloseStreetFrame(void);
static void DrawStreet(void);
static void QuitCheck(void);
static void ExQuitCheck(void);
StSTRINFO StrInfo;

/*
================
SoundTest

Empty. Nothing in the game calls it.
================
*/
static void SoundTest(void)
{
}

/*
================
OpenStreetMusic

Loads the sounds of the games
================
*/
static void OpenStreetMusic(void)
{
    OpenGameSePackage();
}

/*
================
MuteStreetMusic

Stops the music for the moment
================
*/
static void MuteStreetMusic(void)
{
    PauseSndStream();
}

/*
================
CloseStreetMusic

Ends all sounds
================
*/
static void CloseStreetMusic(void)
{
    CloseAllSnd();
}

/*
================
OpenCaptureScreen

Empty
================
*/
static void OpenCaptureScreen(void)
{
}

/*
================
CloseCaptureScreen

Empty
================
*/
static void CloseCaptureScreen(void)
{
}

/*
================
ExCaptureScreen

Empty
================
*/
static void ExCaptureScreen(void)
{
}

/*
================
IsSaveStart

Returns whether a picture of the screen is to be saved: never
================
*/
static int IsSaveStart(void)
{
    return 0;
}

/*
================
IsPause

Returns whether the game stands still. The pause menu can also end it.
================
*/
static int IsPause(void)
{
    if (!StrInfo.IsPauseProtect) {
        if (pause_ctrl()) {
            RequestStreetEnd();
        }
    }
    if (!gPause) {
        return 0;
    }
    if (IsSaveStart()) {
        ExCaptureScreen();
    }
    return 1;
}

/*
================
OpenStreetFrame

Prepares the screen, the stage's light and its effects
================
*/
static void OpenStreetFrame(void)
{
    sceGsSyncV(0);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    SG_setDefaultCamera(&tSG_BG);
    SG_setDefaultLight(&tSG_BG);
    EfxStage_create(StrInfo.StageEff, &tSG_BG, &tSG_AA);
    Framework_setup(&pDefaultGC->fw);
}

/*
================
CloseStreetFrame

Frees that again
================
*/
static void CloseStreetFrame(void)
{
    EfxStage_destroy(StrInfo.StageEff);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
DrawStreet

Draws the street, the car, the people and the map
================
*/
static void DrawStreet(void)
{
    GC_makeMatrix(pDefaultGC);
    if (!StrInfo.IsBlackOut) {
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        CustomTire_disp(&tCtmTire_1P);
        SG_drawShadow2BG(&tSG_Car, &tSG_BG, pDefaultGC, 0, 450.0f, 2000.0f);
        DrawStreetGallery();
        DrawCurrentOT();
        DrawStrLoadMap();
        TableInterface_DoLensFlare();
    }
    RefreshCurrentOT();
}

/*
================
RequestStreetEnd

Ends the battle: fades out, then the mode follows that the menus have chosen
================
*/
void RequestStreetEnd(void)
{
    if (!StrInfo.IsExitReq) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
        MuteStreetMusic();
        StrInfo.IsExitReq = 1;
    }
}

/*
================
QuitCheck

Ends the battle when all four shoulder buttons are held with start and select
================
*/
static void QuitCheck(void)
{
    if ((pad1 & (SCE_PADL1 | SCE_PADL2 | SCE_PADR1 | SCE_PADR2 | SCE_PADstart | SCE_PADselect))
            == (SCE_PADL1 | SCE_PADL2 | SCE_PADR1 | SCE_PADR2 | SCE_PADstart | SCE_PADselect)) {
        RequestStreetEnd();
    }
}

/*
================
ExQuitCheck

Does what the mode's step wants: fades in, waits for the end, fades out
================
*/
static void ExQuitCheck(void)
{
    static void (*JUMP_TABLE[4])() = { cmn_fadein_wait, QuitCheck, cmn_fadeout_wait, cmn_fadeout_wait };
    (*JUMP_TABLE[tOrder.sub_mode])();
}

/*
================
StreetMode

The mode kMD_GOLDEN_STREET (and kMD_DEB_STREET for the developer): a street battle from its beginning to its end
================
*/
void StreetMode(void)
{
    int mode;

    mode = tOrder.main_mode;
    OpenStreetMusic();
    TableInterface_SetResultStatus(0);
    memset(&StrInfo, 0, sizeof(StrInfo));
    StrInfo.StageEff = &tEfx;
    StrInfo.IsPauseProtect = 1;
    SubModeWorkInit();
    OpenStreetFrame();
    OpenStrLoadMap();
    OpenIconManager();
    OpenCaptureScreen();
    ReqSmokeLauncher(128, 8);
    OpenStreetControl();
    OpenGameSndManager();
    OpenFukidashiManager();
    OpenSortingDrawSystem(300);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        if (tOrder.sub_mode <= 1 && !IsPause()) {
            ExStreetControl();
            ExIconManager();
            ExFukidashiManager();
        }
        Event();
        ExQuitCheck();
        ExGameSndManager();
        DrawStreet();
        GC_frameEnd(pDefaultGC);
    }

    printAreaGallery();
    Pad_setAct(0, 0, 0, 0);
    CloseSortingDrawSystem();
    CloseGameSndManager();
    CloseStrLoadMap();
    CloseStreetMusic();
    CloseFukidashiManager();
    CloseIconManager();
    CloseStreetControl();
    CloseCaptureScreen();
    CloseStreetFrame();
}
