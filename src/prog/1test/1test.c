// 1test.c -- a test for the developer: two cars on a stage, the player drives one and the other rocks by itself. Nothing in the game leads here.

#include "common.h"

static int GetFB(void *Car);
static void ExAutoPlay(StCAROBJ *Car);
static void ExDEBUG(StCAROBJ *Car);
static void OpenTestMusic(void);
static void CloseTestMusic(void);
static void InitScreenSave(void);
static void ExitScreenSave(void);
static void ExScreenSave(void);
static int IsSaveStart(void);
static int IsPauseSwitch(void);
static int IsPause(void);
static void InitTest(void);
static void DrawTest(void);
static void quit_job(void);
static void ModeJump(void);
static void OpenTestControl(void);
static void CloseTestControl(void);
static void ExTestControl(void);
static StCAMCARINFO CAMERA1 = {
    { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f }, { 0.0f, 0.0f, 0.5f }, { 0.0f, -0.35f, 8.0f }, { 0.0f, -1.0f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CAMERA2 = {
    { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 0.5f }, { 0.0f, -0.35f, 8.0f }, { 0.0f, -1.0f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CAMERA3 = {
    { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f, 180.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 0.5f }, { 0.0f, -0.35f, 8.0f }, { 0.0f, -1.0f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CAMERA4 = {
    { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f, -90.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 0.5f }, { 0.0f, -0.35f, 8.0f }, { 0.0f, -1.0f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO *CAMTBL[] = { &CAMERA1, &CAMERA2, &CAMERA3, &CAMERA4 };
static StTEST TestInfo;
static StCAROBJ car1;
static StCAROBJ car2;

/*
================
GetFB

Returns when to work the hydraulics so that a car rocks from front to rear, see GetFrontBackSeesawTimingOfCarobj()
================
*/
static int GetFB(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    float ff = car->ANGLE.MaxPitch - car->ANGLE.MinPitch;
    int ret = 0;

    switch (car->COND.ActionWorkA) {
    case 0:
        if (IsJumpOnTimingOfCarobj(car, REAR_RIGHT)) {
            car->COND.ActionWorkA++;
        }
        break;
    case 1:
        if (car->ANGLE.DirPitch > 0) {
            car->COND.ActionWorkA++;
        }
        break;
    case 2:
        if (ff < 0.01 * M_PI / 180.0) {
            car->COND.FreeAngle = car->ANGLE.Pitch;
            car->COND.ActionWorkA++;
        } else {
            float dd = car->ANGLE.MinPitch - car->COND.FreeAngle;
            float trg = car->COND.FreeAngle - fabsf(dd) * 0.16 - 1.0 * M_PI / 180.0;    // our name

            if (car->ANGLE.Pitch > trg) {
                car->COND.ActionWorkA++;
            }
        }
        break;
    case 3:
        if (IsJumpOffTimingOfCarobj(car, REAR_RIGHT)) {
            car->COND.ActionWorkA++;
        }
        ret = 2;
        break;
    case 4:
        if (IsJumpOnTimingOfCarobj(car, FRONT_RIGHT)) {
            car->COND.ActionWorkA++;
        }
        break;
    case 5:
        if (car->ANGLE.DirPitch < 0) {
            car->COND.ActionWorkA++;
        }
        break;
    case 6:
        if (ff < 0.01 * M_PI / 180.0) {
            car->COND.FreeAngle = car->ANGLE.Pitch;
            car->COND.ActionWorkA++;
        } else {
            float dd = car->ANGLE.MaxPitch - car->COND.FreeAngle;
            float trg = car->COND.FreeAngle + fabsf(dd) * 0.16 + 1.0 * M_PI / 180.0;    // our name

            if (car->ANGLE.Pitch < trg) {
                car->COND.ActionWorkA++;
            }
        }
        break;
    case 7:
        if (IsJumpOffTimingOfCarobj(car, FRONT_RIGHT)) {
            car->COND.ActionWorkA++;
        }
        ret = 1;
        break;
    default:
        car->COND.ActionWorkA = 0;
        break;
    }
    return ret;
}

/*
================
ExAutoPlay

Presses the buttons for the car that rocks by itself
================
*/
static void ExAutoPlay(StCAROBJ *Car)
{
    StCARPAD *pad;

    pad = &Car->PAD;
    switch (GetFB(Car)) {
    case 1:
        pad->IsDigHYD_FR = pad->IsDigHYD_FL = 1;
        pad->IsDigHYD_RR = pad->IsDigHYD_RL = 0;
        break;
    case 2:
        pad->IsDigHYD_FR = pad->IsDigHYD_FL = 0;
        pad->IsDigHYD_RR = pad->IsDigHYD_RL = 1;
        break;
    default:
        pad->IsDigHYD_FR = pad->IsDigHYD_FL = 0;
        pad->IsDigHYD_RR = pad->IsDigHYD_RL = 0;
        break;
    }
}

/*
================
ExDEBUG

Up goes on to the next of four cameras
================
*/
static void ExDEBUG(StCAROBJ *Car)
{
    int max = sizeof(CAMTBL) / sizeof(CAMTBL[0]);    // our name

    if (Car->PAD.Trigger & SCE_PADLup) {
        TestInfo.cam_num++;
        if (TestInfo.cam_num >= max) {
            TestInfo.cam_num = 0;
        }
        EntryStreetCamera(Car, CAMTBL[TestInfo.cam_num]);
    }
}

/*
================
OpenTestMusic

Loads the voices
================
*/
static void OpenTestMusic(void)
{
    OpenSndVOICE(1);
}

/*
================
CloseTestMusic

Ends all sounds
================
*/
static void CloseTestMusic(void)
{
    CloseAllSnd();
}

/*
================
InitScreenSave

Prepares to save pictures of the screen
================
*/
static void InitScreenSave(void)
{
    fbsave_init();
    fbsave_create(512, 224);
}

/*
================
ExitScreenSave

Frees that again
================
*/
static void ExitScreenSave(void)
{
    fbsave_destroy();
}

/*
================
ExScreenSave

Saves a picture of the screen, with a number and the day on which this was compiled
================
*/
static void ExScreenSave(void)
{
    static int save_cnt = 0;
    static char fname[128];

    sprintf(fname, "3%s_%2d", "Nov 12 2002", save_cnt);    // __DATE__
    printf("%s", fname);
    save_cnt++;
    fbsave_start(fname, 0);
}

/*
================
IsSaveStart

Returns whether a picture is to be saved: the second player pressed the right stick
================
*/
static int IsSaveStart(void)
{
    if (trg2 & 0x0400) {    // the right stick
        if (!fbsave_isWork()) {
            return 1;
        }
    }
    return 0;
}

/*
================
IsPauseSwitch

Returns whether the test is to stand still or go on: the second player pressed select
================
*/
static int IsPauseSwitch(void)
{
    if (trg2 & SCE_PADselect) {
        return 1;
    }
    return 0;
}

/*
================
IsPause

Returns whether the test stands still. Pictures are saved only then.
================
*/
static int IsPause(void)
{
    if (IsPauseSwitch()) {
        gPause ^= 1;
    }
    if (!gPause) {
        return 0;
    }
    if (IsSaveStart()) {
        ExScreenSave();
    }
    return 1;
}

/*
================
InitTest

Sets the light, the stage and its effects
================
*/
static void InitTest(void)
{
    SetNLight(&pDefaultGC->light, 0, 0.3f, 0.5f, 0.5f);
    SetNLight(&pDefaultGC->light, 1, -0.3f, -0.3f, -0.5f);
    SetNLight(&pDefaultGC->light, 2, -5.0f, 0.3f, 0.9f);
    SetNLightCol(&pDefaultGC->light, 0, 0.55f, 0.55f, 0.55f);
    SetNLightCol(&pDefaultGC->light, 1, 0.3f, 0.3f, 0.3f);
    SetNLightCol(&pDefaultGC->light, 2, 0.2f, 0.2f, 0.2f);
    SetAmbient(&pDefaultGC->light, 0.3f, 0.3f, 0.3f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    SG_setDefaultCamera(&tSG_BG);
    SG_setDefaultLight(&tSG_BG);
    EfxStage_create(&tEfx, &tSG_BG, &tSG_AA);
}

/*
================
DrawTest

Draws the stage and both cars
================
*/
static void DrawTest(void)
{
    GC_makeMatrix(pDefaultGC);
    CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
    SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    CustomTire_disp(&tCtmTire_1P);
    SG_drawShadow2BG(&tSG_Car, &tSG_BG, pDefaultGC, 0, 450.0f, 2000.0f);
    SG_drawShadow2BG(&tSG_Car2, &tSG_BG, pDefaultGC, 0, 450.0f, 2000.0f);
}

/*
================
quit_job

Ends the test when all four shoulder buttons are held with select
================
*/
static void quit_job(void)
{
    if ((pad1 & (SCE_PADL1 | SCE_PADL2 | SCE_PADR1 | SCE_PADR2 | SCE_PADselect)) == (SCE_PADL1 | SCE_PADL2 | SCE_PADR1 | SCE_PADR2 | SCE_PADselect)) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
    }
}

/*
================
ModeJump

Does what the mode's step wants: fades in, waits for the end, fades out
================
*/
static void ModeJump(void)
{
    static void (*JUMP_TABLE[4])() = { cmn_fadein_wait, quit_job, cmn_fadeout_wait, cmn_fadeout_wait };
    (*JUMP_TABLE[tOrder.sub_mode])();
}

/*
================
OpenTestControl

Puts the two cars on the stage
================
*/
static void OpenTestControl(void)
{
    TestInfo.cam_num = 0;
    reset_carobj();

    memset(&car1, 0, sizeof(car1));
    SetSgOfCarobj(&car1, &tSG_Car);
    SetParameterTableOfCarobj(&car1, GetCarParTable(TableInterface_CarID(0)));
    SetFlagOfCarobj(&car1, 0x0200 | 0x0100 | 0x0010);
    init_carobj(&car1, -1.0f, 0.0f, PI);
    SetCarModelParameter(&car1);

    memset(&car2, 0, sizeof(car2));
    SetSgOfCarobj(&car2, &tSG_Car2);
    SetParameterTableOfCarobj(&car2, GetCarParTable(TableInterface_CarID(1)));
    SetFlagOfCarobj(&car2, 0x0200 | 0x0100 | 0x0010);
    SetModeOfCarobj(&car2, 5);
    init_carobj(&car2, 1.5f, 0.0f, PI);
    SetCarModelParameter(&car2);

    EntryStreetCamera(&car1, CAMTBL[TestInfo.cam_num]);
}

/*
================
CloseTestControl

Empty
================
*/
static void CloseTestControl(void)
{
}

/*
================
ExTestControl

Moves both cars on and lets them bump into each other
================
*/
static void ExTestControl(void)
{
    ExCarPad(&car1);
    ExDEBUG(&car1);
    ex_carobj(&car1);
    SetCarModelParameter(&car1);

    ExAutoPlay(&car2);
    ex_carobj(&car2);
    SetCarModelParameter(&car2);

    {
        static StHITLIST HLIST = { 2, { &car1, &car2 } };

        ExVsCarsHit(&HLIST);
    }
    ExStreetCamera(&car1);
}

/*
================
TestMode

The test from its beginning to its end. Nothing in the game calls it.
================
*/
void TestMode(void)
{
    int mode;

    mode = tOrder.main_mode;
    SubModeWorkInit();
    sceGsSyncV(0);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    InitScreenSave();
    InitTest();
    SatueiSpecialTune();
    OpenTestControl();
    OpenTestMusic();
    OpenGameSndManager();
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        if (!IsPause()) {
            ExTestControl();
        }
        Event();
        ModeJump();
        DrawTest();
        ExGameSndManager();
        GC_frameEnd(pDefaultGC);
    }
    CloseGameSndManager();
    CloseTestMusic();
    CloseTestControl();
    EfxStage_destroy(&tEfx);
    ExitScreenSave();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}
