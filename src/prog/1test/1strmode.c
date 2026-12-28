// 1strmode.c -- the steps of a street battle one after the other: the scene at the start, the way along the street, the result

#include "common.h"

static void SetAreaOffset(int Area);
static void PadRead(StCAROBJ *Car);
static void Mode_InitOpening(void);
static void Mode_BlackoutOff(void);
static void Mode_OpeningFadeWait(void);
static void Mode_OpeningDemoWait(void);
static void Mode_ChangeCarmode(void);
static void Mode_StartCheck(void);
static void Mode_JudgeStart(void);
static void Mode_StreetJudge(void);
static void Mode_EndLineWait(void);
static void Mode_DoubleExitCheck(void);
static void Mode_LastJudge(void);
static void Mode_FadeOut(void);
static void Mode_FadeOutWait(void);
static void Mode_SoundStop(void);
static void Mode_SoundReq(void);
static void Mode_InitEnddemo(void);
static void Mode_TimerWait(void);
static void Mode_FadeIn(void);
static void Mode_FadeInWait(void);
static void Mode_Window(void);
static void Mode_Result(void);
static void Mode_Exit(void);
static void ModeJump(void);
static StCAROBJ car1;

/*
================
SetAreaOffset

Moves the car a little, depending on the area
================
*/
static void SetAreaOffset(int Area)
{
    static sceVu0FVECTOR TBL[7] = {
        { 0.0f, -0.0f },
        { 0.0f, -0.0f, -0.5f },
        { 0.0f, -0.15f, -0.0f },
        { 0.0f, -0.15f, 0.9f },
        { 0.0f, -0.1f },
        { 0.0f, -0.0f },
        { 0.0f, -0.0f }
    };
    sceVu0CopyVector(StrInfo.Off, TBL[Area]);
}

/*
================
PadRead

Hands the player's buttons to the car. Each wheel has three: triangle, circle and L2 lift the front right one, and so on.
================
*/
static void PadRead(StCAROBJ *Car)
{
    StCARPAD *pad;

    pad = &Car->PAD;
    pad->Digital = pad1;
    pad->Trigger = trg1;
    if (pad1 & (SCE_PADRup | SCE_PADRright | SCE_PADL2)) {
        pad->IsDigHYD_FR = 1;
    } else {
        pad->IsDigHYD_FR = 0;
    }
    if (pad1 & (SCE_PADRup | SCE_PADRleft | SCE_PADL1)) {
        pad->IsDigHYD_FL = 1;
    } else {
        pad->IsDigHYD_FL = 0;
    }
    if (pad1 & (SCE_PADRdown | SCE_PADRright | SCE_PADR2)) {
        pad->IsDigHYD_RR = 1;
    } else {
        pad->IsDigHYD_RR = 0;
    }
    if (pad1 & (SCE_PADRdown | SCE_PADRleft | SCE_PADR1)) {
        pad->IsDigHYD_RL = 1;
    } else {
        pad->IsDigHYD_RL = 0;
    }
}

/*
================
Mode_InitOpening

Begins with the scene of the stage and its music. The car drives by itself.
================
*/
static void Mode_InitOpening(void)
{
    StrInfo.IsPauseProtect = 1;
    CheckEnableDemo();
    EntryStreetDemo(0);
    OpenPlaySndStream(0x3F12);
    InitStreetAutopilot();
    StrInfo.IsAutopilot = 1;
    StrInfo.ModeNum++;
}

/*
================
Mode_BlackoutOff

Lets the picture appear
================
*/
static void Mode_BlackoutOff(void)
{
    StrInfo.IsBlackOut = 0;
    StrInfo.ModeNum++;
}

/*
================
Mode_OpeningFadeWait

Waits until it has faded in
================
*/
static void Mode_OpeningFadeWait(void)
{
    if (!tSysFade.IsBlackFading) {
        EntryStreetAllDemo();
        StrInfo.IsPauseProtect = 0;
        StrInfo.ModeNum++;
    }
}

/*
================
Mode_OpeningDemoWait

Waits for the end of the scene. The circle button skips it.
================
*/
static void Mode_OpeningDemoWait(void)
{
    if (IsEndOfStreetDemo(0) || (trg1 & SCE_PADRright)) {
        if (!StrInfo.IsTraining) {
            PlaySndVOICE(0x23F00);
        }
        KillStreetDemo(0);
        StrInfo.IsPauseProtect = 1;
        StrInfo.IsAutopilot = 0;
        StrInfo.ModeNum++;
    }
}

/*
================
Mode_ChangeCarmode

Puts the car at the start of the street and gives it to the player
================
*/
static void Mode_ChangeCarmode(void)
{
    SetHandringDigital(StrInfo.Car);
    SetPositionXZofCarobj(StrInfo.Car, 4.0f, 0.0f);
    SetYAngleOfCarobj(StrInfo.Car, 270.0 * M_PI / 180.0);
    RequestChangeCarModeNum(StrInfo.Car, MODE_STREET);
    SetHoseiStreetPositionZ(StrInfo.Car, 0.02f);
    SetHoseiSpeedLimit(StrInfo.Car, 10.0f);
    SetHoseiMukiOfNowBodyMuki(StrInfo.Car, 0.5f);
    PushAccelOfCarobj(StrInfo.Car);
    InitStreetCamera();
    EntryStreetIcon();
    PlayGameStreamAuto();
    StrInfo.IsEnableCamera = 1;
    StrInfo.ModeNum++;
}

/*
================
Mode_StartCheck

Waits until the car has passed the start
================
*/
static void Mode_StartCheck(void)
{
    if (GetCarPositionX() < 1.0f) {
        StrInfo.ModeNum++;
        StrInfo.IsPauseProtect = 0;
    }
}

/*
================
Mode_JudgeStart

Lets the people judge from here on
================
*/
static void Mode_JudgeStart(void)
{
    InitStreetJudge(StrInfo.Car);
    EnableSeOfCarobj(StrInfo.Car);
    StrInfo.IsDrawMap = 1;
    StrInfo.ModeNum++;
}

/*
================
Mode_StreetJudge

Lets the player hop and the people judge, until the goal
================
*/
static void Mode_StreetJudge(void)
{
    SetStreetMapPosition(StrInfo.Car);
    if (IsGoalStreet()) {
        StrInfo.IsPauseProtect = 1;
        EntryStreetIcon();
        StrInfo.ModeNum++;
    }
    if (StrInfo.IsPadControl) {
        ExCarPad(StrInfo.Car);
    } else {
        PadRead(StrInfo.Car);
    }
    ExStreetJudge();
    JudgeStreetGallery();
    EntryTelop(GetJudgeWazaText(), 0);
}

/*
================
Mode_EndLineWait

Waits until the car is at the end of the street
================
*/
static void Mode_EndLineWait(void)
{
    if (IsEndLine()) {
        StrInfo.ModeNum++;
    }
}

/*
================
Mode_DoubleExitCheck

Goes on only if the battle isn't being ended already
================
*/
static void Mode_DoubleExitCheck(void)
{
    if (!StrInfo.IsExitReq) {
        StrInfo.ModeNum++;
    }
}

/*
================
Mode_LastJudge

Counts the fans
================
*/
static void Mode_LastJudge(void)
{
    HanteiStreetGallery();
    StrInfo.ModeNum++;
}

/*
================
Mode_FadeOut

Fades out. Nothing in the game uses this step.
================
*/
static void Mode_FadeOut(void)
{
    StrInfo.fade = Fade_ReqFadeOut(3, 1);
    StrInfo.ModeNum++;
}

/*
================
Mode_FadeOutWait

Waits until the screen is black. Nothing in the game uses this step.
================
*/
static void Mode_FadeOutWait(void)
{
    if (tSysFade.IsBlackOut) {
        StrInfo.ModeNum++;
        StrInfo.IsBlackOut = 1;
    }
}

/*
================
Mode_SoundStop

Ends all sounds. Nothing in the game uses this step.
================
*/
static void Mode_SoundStop(void)
{
    CloseAllSnd();
    StrInfo.ModeNum++;
}

/*
================
Mode_SoundReq

Plays the music of the result. Nothing in the game uses this step.
================
*/
static void Mode_SoundReq(void)
{
    OpenPlaySndStream(0x3F03);
    StrInfo.ModeNum++;
}

/*
================
Mode_InitEnddemo

Lets the car stand at the end of the street with its fans around it. Nothing in the game uses this step.
================
*/
static void Mode_InitEnddemo(void)
{
    static StCAMCARINFO CTBL = {
        { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f, -90.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 10.0f }, { 0.0f, -6.45f, 32.0f }, { 0.0f, -4.0f }, 0.4f, 0
    };
    void *car;

    car = StrInfo.Car;
    FreeControlOfCarobj(car);
    SetPositionXZofCarobj(car, -210.0f, 0.0f);
    ResetPowerOfCarobj(car);
    PushBrakeOfCarobj(car);
    ClearAllTelop();
    EntryStreetCamera(car, &CTBL);
    StrInfo.IsEnableCamera = 0;
    EntryEnddemoStreetGallery(((StCAROBJ *) car)->POS.ModelPosition[0], ((StCAROBJ *) car)->POS.ModelPosition[2], 50);
    StrInfo.IsDrawMap = 0;
    StrInfo.Timer = 10;
    StrInfo.ModeNum++;
}

/*
================
Mode_TimerWait

Waits for some frames. Nothing in the game uses this step.
================
*/
static void Mode_TimerWait(void)
{
    StrInfo.Timer--;
    if (StrInfo.Timer <= 0) {
        StrInfo.ModeNum++;
    }
}

/*
================
Mode_FadeIn

Fades in. Nothing in the game uses this step.
================
*/
static void Mode_FadeIn(void)
{
    StrInfo.IsBlackOut = 0;
    Fade_ReqFadeIn(2, 1);
    StrInfo.ModeNum++;
}

/*
================
Mode_FadeInWait

Waits until it has faded in. Nothing in the game uses this step.
================
*/
static void Mode_FadeInWait(void)
{
    if (!tSysFade.IsBlackFading) {
        StrInfo.ModeNum++;
        StrInfo.Timer = 0;
    }
}

/*
================
Mode_Window

Opens the window of the result. Nothing in the game uses this step.
================
*/
static void Mode_Window(void)
{
    StrInfo.Timer++;
    {
        int rate = StrInfo.Timer * 4.0;    // our name

        StrInfo.IsDrawResultRect = 1;
        StrInfo.ResultRectRate = rate;
        if (rate == 100) {
            StrInfo.IsDrawResult = 1;
            StrInfo.Timer = 40;
            StrInfo.ModeNum++;
        }
    }
}

/*
================
Mode_Result

Shows the result with confetti until a button is pressed. Nothing in the game uses this step.
================
*/
static void Mode_Result(void)
{
    if (trg1 & (SCE_PADstart | SCE_PADRright)) {
        StrInfo.ModeNum++;
    }
    ExKamifubuki();
}

/*
================
Mode_Exit

Ends the battle
================
*/
static void Mode_Exit(void)
{
    RequestStreetEnd();
    StrInfo.ModeNum++;
}

/*
================
ModeJump

Calls the function of the step that the battle has reached
================
*/
static void ModeJump(void)
{
    static void (*TABLE[13])() = {
        Mode_InitOpening, Mode_BlackoutOff, Mode_OpeningFadeWait, Mode_OpeningDemoWait, Mode_ChangeCarmode,
        Mode_StartCheck, Mode_JudgeStart, Mode_StreetJudge, Mode_EndLineWait, Mode_DoubleExitCheck, Mode_LastJudge,
        Mode_Exit, NULL
    };
    void (*exe)();

    exe = TABLE[StrInfo.ModeNum];
    if (exe) {
        (*exe)();
    }
}

/*
================
ExStreetControl

Moves the car, the camera, the people and the texts on. The street battle calls it in every frame.
================
*/
void ExStreetControl(void)
{
    ModeJump();
    if (StrInfo.IsAutopilot) {
        AutopilotCarobj(StrInfo.Car);
    } else {
        TireSmokeCtrl(StrInfo.Car);
        HopVibeCtrl(StrInfo.Car);
    }
    ex_carobj(StrInfo.Car);
    SetCarModelParameter(StrInfo.Car);
    if (StrInfo.IsEnableCamera) {
        ExStreetCameraManager();
        ExStreetCamera(StrInfo.Car);
    }
    ExStreetGallery(StrInfo.Car->POS.ModelPosition[0]);
    ExTelopManager();
}

/*
================
OpenStreetControl

Prepares the area: the car, its people and the map
================
*/
void OpenStreetControl(void)
{
    int area;

    area = TableInterface_CurrentArea();
    area = area < 0 ? 0 : area;
    printf("AREA=%d\n", area);
    StrInfo.AreaNum = area;
    StrInfo.IsBlackOut = 1;
    StrInfo.IsTraining = area == GT_RESOUTCE_AREA_TRANING;
    StrInfo.ModeNum = 0;
    StrInfo.Car = &car1;
    StrInfo.Timer = 0;
    StrInfo.IsStreetMap = IsStreetMap();
    StrInfo.ScoreRate = GetAreaScoreRate(area);
    SetAreaOffset(area);
    if (area == GT_RESOUTCE_AREA_TRANING) {
        ResetAreaFanOfAreaNum(area);
    }
    reset_carobj();
    memset(&car1, 0, sizeof(car1));
    SetSgOfCarobj(StrInfo.Car, &tSG_Car);
    SetParameterTableOfCarobj(StrInfo.Car, GetCarParTable(TableInterface_CarID(0)));
    StrInfo.IsStreetMap = 1;
    StrInfo.IsPadControl = 0;
    SetFlagOfCarobj(StrInfo.Car, 0x0800 | 0x0400);
    init_carobj(StrInfo.Car, 0.0f, 0.0f, 270.0 * M_PI / 180.0);
    SetCarModelParameter(StrInfo.Car);
    OpenStreetGallery(area);
    OpenTelopManager();
    SetTotalChipOfLoadMap(GetTotalBlockOfGallery());
    InitCameraCar();
}

/*
================
CloseStreetControl

Frees the people and the texts
================
*/
void CloseStreetControl(void)
{
    CloseStreetGallery();
    CloseTelopManager();
}
