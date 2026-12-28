// 5dview.c -- a test of the dancing game: no rounds and no points for the result, but keys that change the dance step and the cars' parts

#include "common.h"

static StLevelData *SelectGameTable(void);
static void DanceViewDanceConsole_Display(void);
static void game_init_data(void);
static void set_gameresult(void);
static void set_game_carset(void);
static void Flash_Draw(void);
static void test_launch(void);
static void game_draw(void);
static void game_DispInfo_Init(StLevelData *pLevel);
static void debug_FinalCustomMode(void);
static void car_controll_print(void);
static void car_controll(void);
static void change_menu(void);
static void effect_play(void);
enum _gamectrl_jump_enum {
    GAME_CTRL_FADEIN = 0,
    GAME_CTRL_PREMAIN = 1,
    GAME_CTRL_MAIN = 2,
    GAME_CTRL_FADEOUT = 3
};

static void checkpremain_job(void);
static void checkmain_job(void);

static StRoundDisplay *pRndDisplay = NULL;
static int registerPlayerNum = 0;
static int ViewDanceDisplay = 0;
static void (*gamectrl_jump2[])() = { cmn_fadein_wait, checkpremain_job, checkmain_job, cmn_fadeout_wait };
static int btn_tbl3[4] = { 0, 10, 3, 12 };
static char *hop_name = "DUMMY";
static int obj_p1;
static int obj_p2;
static StEvPadHelp *pEvHelp;

/*
================
SelectGameTable

Returns the table of the stage that is being played
================
*/
static StLevelData *SelectGameTable(void)
{
    StLevelData *pLevel;
    StMODEIF *ptableMode;

    ptableMode = TableInterface_Mode();
    if (TableInterface_IsGameMode() == GT_GAMEMODE_SCENARIO) {
        pLevel = GetGameTable(TableInterface_IsGameMode(), ptableMode->gamePlay, ptableMode->scenario.area, ptableMode->scenario.stage);
    } else {
        pLevel = GetGameTable(TableInterface_IsGameMode(), ptableMode->gamePlay, ptableMode->arcade.mode, ptableMode->arcade.playCount);
    }
    return pLevel;
}

static int pointalpha = 0;

/*
================
DanceViewDanceConsole_Display

Draws the players' names, points and batteries. Triangle and cross on the first pad change how solid the points of the transform steps are.
================
*/
static void DanceViewDanceConsole_Display(void)
{
    int isSpecial;
    int temp;

    isSpecial = 0;
    if (tOrder.sub_mode != GAME_CTRL_MAIN) {
        ViewDanceDisplay = 0;
    } else {
        if (tDanceCtrl.effectStop != 1) {
            ViewDanceDisplay = 1;
        }
    }
    if (ViewDanceDisplay == 1) {
        switch (tDanceCtrl.play_mode) {
        default:
            isSpecial = 0;
            break;
        case PERF_DANCEEVENT_TRANSFORM:
        case PERF_DANCEEVENT_FRONTDANCE:
        case PERF_DANCEEVENT_BEDDANCE:
            temp = tDispInfo.item1[0] + tDispInfo.item1[1];
            temp += tDispInfo.item2[0];
            temp += tDispInfo.item2[1];
            isSpecial = temp > 0;
            break;
        }
    }
    if (trg1 & SCE_PADRup) {
        pointalpha++;
    }
    if (trg1 & SCE_PADRdown) {
        pointalpha--;
    }
    PF_DanceDisp(&tDispInfo, isSpecial, ViewDanceDisplay);
    BedDance_Transform_PointDisplay(pointalpha, 1);
}

/*
================
game_init_data

Takes the camera, the light and the players' starting places from the stage's model, and starts to load the model of the special tricks
================
*/
static void game_init_data(void)
{
    int ii;

    SG_setDefaultCamera(&tSG_BG);
    pDefaultGC->vu1_setting.specular_rate = 1.1f;
    SG_setDefaultLight(&tSG_BG);
    TableInterface_CarID(0);
    TableInterface_CarID(1);
    tSubWork.val[0] = 1;
    for (ii = 0; ii < tSG_BG.num_obj; ii++) {
        if (tSG_BG.tScnf.data[ii].game_flag & 0x01) {
            obj_p1 = ii;
        }
        if (tSG_BG.tScnf.data[ii].game_flag & 0x02) {
            obj_p2 = ii;
        }
    }
    SetPositionXZofCarobj(GetCarObject(0), tSG_BG.obj[obj_p1].pos.x, tSG_BG.obj[obj_p1].pos.z);
    SetPositionXZofCarobj(GetCarObject(1), tSG_BG.obj[obj_p2].pos.x, tSG_BG.obj[obj_p2].pos.z);
    SG_read_init(&tSG_Waza, kFN_BG_WAZA_P64, 35, kFN_BG_WAZA_BIN);
}

/*
================
set_gameresult

Hands the points over to the screen of the results
================
*/
static void set_gameresult(void)
{
    tGame_status.dance_point_1P = tDanceCtrl.dance_point1;
    tGame_status.dance_point_2P = tDanceCtrl.dance_point2;
    TableInterface_SetPoint(0, tDanceCtrl.dance_point1);
    TableInterface_SetPoint(1, tDanceCtrl.dance_point2);
    TableInterface_SetResultStatus(tDanceCtrl.retire);
}

/*
================
set_game_carset

Puts the cars on the stage and prepares their models and effects
================
*/
static void set_game_carset(void)
{
    reset_carobj();
    BedDance_GameInit_ExCarRoutine(0, &tSG_Car);
    BedDance_GameInit_ExCarInitAutopilot(0, &tSG_BG, obj_p1);
    BedDance_CarViewSetting(0, 27);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameInit_ExCarRoutine(1, &tSG_Car2);
        BedDance_GameInit_ExCarInitAutopilot(1, &tSG_BG, obj_p2);
    }
    BedDance_CarViewSetting(1, 27);
    SG_calcPreset(&tSG_Car);
    SG_calcPreset(&tSG_Car2);
    SG_calcPreset(&tSG_BG);
    SG_calcPreset(&tSG_Parts);
    Efx_Car_init(&tSG_Car, &tSG_Car2);
}

static int sixcount = 0;
static int sixcount_offset = 0;

/*
================
Flash_Draw

Lets a camera of the audience flash every few seconds, and some of the audience move
================
*/
static void Flash_Draw(void)
{
    if ((pDefaultGC->fw.counter & 0x3C) / 60) {
        sixcount++;
        if (sixcount > sixcount_offset + 12) {
            ReqFlashLauncher(128, 6);
            sixcount = 0;
            sixcount_offset = RndGen() & 0x0C;
        }
    }
    if ((pDefaultGC->fw.counter & 0x1E) / 30) {
        EfxStage_randamAnim(&tEfx, 0);
    }
}

static int waitTime = 0;

/*
================
sound_test

Plays four of the voices, with the four buttons on the right of the first pad
================
*/
void sound_test(void)
{
    if (trg1 & SCE_PADRup) {
        PlaySndVOICE(0xC97F03);
        waitTime = 180;    // nothing reads it
    } else if (trg1 & SCE_PADRdown) {
        PlaySndVOICE(0x897F02);
        waitTime = 180;
    } else if (trg1 & SCE_PADRleft) {
        PlaySndVOICE(0x97F00);
        waitTime = 180;
    } else if (trg1 & SCE_PADRright) {
        PlaySndVOICE(0x497F01);
        waitTime = 180;
    }
}

/*
================
test_launch

Lets the players start their special tricks and tries the voices
================
*/
static void test_launch(void)
{
    TableInterface_Parts(TableInterface_Car(0));
    BedDance_InputEffect(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_InputEffect(1);
    }
    sound_test();
}

/*
================
game_draw

Draws the stage, the cars and the points. While a special trick is shown only the car that does it is there.
================
*/
static void game_draw(void)
{
    int is1PDraw;
    int is2PDraw;

    is1PDraw = 0;
    is2PDraw = 0;
    DanceViewDanceConsole_Display();
    SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 1);
    SG_draw(&tSG_Waza, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    if (!tDanceCtrl.effectStop) {
        is1PDraw = 1;
        is2PDraw = 1;
    } else {
        if (tDanceCtrl.effectPlayer == 0) {
            is1PDraw = 1;
        } else if (tDanceCtrl.effectPlayer == 1) {
            if (BedDance_RegistPlayerNum() >= 2) {
                is2PDraw = 1;
            }
        }
    }
    if (is1PDraw) {
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
        SG_draw_shadow(&tSG_Car, &pDefaultGC->view_clip);
    }
    if (is2PDraw) {
        if (BedDance_RegistPlayerNum() >= 2) {
            SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
            SG_draw_shadow(&tSG_Car2, &pDefaultGC->view_clip);
        }
    }
    CustomTire_disp(&tCtmTire_1P);
}

/*
================
game_DispInfo_Init

Fills in what the display of the two players shows at the start of a stage
================
*/
static void game_DispInfo_Init(StLevelData *pLevel)
{
    tDanceCtrl.round_max = pLevel->roundMax;
    tDanceCtrl.hop_hi_p1 = tDanceCtrl.hop_hi_p2 = 0;
    tDispInfo.name1 = TableInterface_TeamName(0);
    tDispInfo.point1 = &tDanceCtrl.dance_point1;
    tDispInfo.battery1 = GameCarCtrl_GetCurrentBattery(0);
    tDispInfo.battery_max1 = GameCarCtrl_GetMaxBattery(0);
    tDispInfo.damage1 = GameCarCtrl_GetCurrentDamage(0);
    tDispInfo.damage_max1 = GameCarCtrl_GetMaxDamage(0);
    tDispInfo.name2 = TableInterface_TeamName(1);
    tDispInfo.point2 = &tDanceCtrl.dance_point2;
    tDispInfo.battery2 = GameCarCtrl_GetCurrentBattery(1);
    tDispInfo.battery_max2 = GameCarCtrl_GetMaxBattery(1);
    tDispInfo.damage2 = GameCarCtrl_GetCurrentDamage(1);
    tDispInfo.damage_max2 = GameCarCtrl_GetMaxDamage(1);
    tDispInfo.time = (pLevel->round[tDanceCtrl.round].time - tDanceCtrl.time) / 60;
}

static int p1final[] = {};    // BUG: no room for the two numbers that are kept here; they go into the gap behind it
static int p2final[] = {};    // the same

/*
================
debug_FinalCustomMode

Steps through the three last stages of the parts, at the front with up and at the rear with down. Each player does it for his own car.
================
*/
static void debug_FinalCustomMode(void)
{
    if (trg1 & SCE_PADLup) {
        SetCarTransFormResetRotation(0, 0);
        p1final[0]++;
        if (p1final[0] >= 3) {
            p1final[0] = 0;
        }
        SetCarTransformFinalCustom(0, 0, p1final[0]);
    } else if (trg1 & SCE_PADLdown) {
        SetCarTransFormResetRotation(0, 1);
        p1final[1]++;
        if (p1final[1] >= 3) {
            p1final[1] = 0;
        }
        SetCarTransformFinalCustom(0, 1, p1final[1]);
    }
    if (trg2 & SCE_PADLup) {
        SetCarTransFormResetRotation(1, 0);
        p2final[0]++;
        if (p2final[0] >= 3) {
            p2final[0] = 0;
        }
        SetCarTransformFinalCustom(1, 0, p2final[0]);
    } else if (trg2 & SCE_PADLdown) {
        SetCarTransFormResetRotation(1, 1);
        p2final[1]++;
        if (p2final[1] >= 3) {
            p2final[1] = 0;
        }
        SetCarTransformFinalCustom(1, 1, p2final[1]);
    }
}

/*
================
checkpremain_job

Puts the cars and the camera in their places and begins with the transform step
================
*/
static void checkpremain_job(void)
{
    StSG *pSGCar;

    BedDance_Transform_PointInit();
    tDispInfo.item1[0] = tDispInfo.item1[1] = 0;
    if (TableInterface_Parts_SpecialParts(0, 0) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item1[0] = 1;
    }
    if (TableInterface_Parts_SpecialParts(0, 1) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item1[1] = 1;
    }
    tDispInfo.item2[0] = tDispInfo.item2[1] = 0;
    if (TableInterface_Parts_SpecialParts(1, 0) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item2[0] = 1;
    }
    if (TableInterface_Parts_SpecialParts(1, 1) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item2[1] = 1;
    }
    registerPlayerNum = BedDance_RegistPlayerNum();
    pRndDisplay = &roundDisplayList[tDanceCtrl.play_mode];
    Bot_ThinkStop(0);
    BedDance_SetBodyPosition(0, -250.0f, 100.0f, 165.0f);
    SetFixposHoseiOfCarobj(GetCarObject(0));
    StandingPosition(pRndDisplay->standingMode, GetCarObject(0));
    SetCircleWallHit(GetCarObject(0), GetWallHitObj());
    pSGCar = &tSG_Car;
    EnableSeOfCarobj(GetCarObject(1));    // BUG: the second car, here as below; the first was meant
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_SetBodyPosition(1, 250.0f, 100.0f, -165.0f);
        SetFixposHoseiOfCarobj(GetCarObject(1));
        StandingPosition(pRndDisplay->standingMode, GetCarObject(1));
        SetCircleWallHit(GetCarObject(1), GetWallHitObj());
        pSGCar = &tSG_Car2;
        EnableSeOfCarobj(GetCarObject(1));
    }
    Efx_Car_init(&tSG_Car, pSGCar);
    BedDance_StartInit();
    pDefaultGC->camera.pos.x = 173.47f;
    pDefaultGC->camera.pos.y = -426.7f;
    pDefaultGC->camera.pos.z = -896.16f;
    pDefaultGC->camera.rot.x = -0.149682f;
    pDefaultGC->camera.rot.y = -0.106125f;
    pDefaultGC->camera.rot.z = 0.005167f;
    pDefaultGC->camera.rot.w = 0.982975f;
    tDanceCtrl.play_mode = PERF_DANCEEVENT_TRANSFORM;
    tOrder.sub_mode++;
}

/*
================
car_controll_print

Works out which way the first car leans, and does nothing with it
================
*/
static void car_controll_print(void)
{
    AngleDomain(Vector2Angle(GetPitchAngleOfCarobj(GetCarObject(0)), GetRollAngleOfCarobj(GetCarObject(0))));
}

/*
================
car_controll

Lets the players and the computer work their cars
================
*/
static void car_controll(void)
{
    TireSmokeCtrl(GetCarObject(0));
    TireSmokeCtrl(GetCarObject(1));
    ExVsCarsHit(GetCarHitList());
    CheckCarAction(0, &tSG_Car, GetCarObject(0));
    BedDance_Input(0);
    BedDance_ExInput(0);
    if (registerPlayerNum >= 2) {
        BedDance_Input(1);
        BedDance_ExInput(1);
        CheckCarAction(1, &tSG_Car2, GetCarObject(1));
    }
    Bot_Think();
    if (TableInterface_IsCPU(0) == 1) {
        pad1 += Bot_GetPad(0);
    }
    if (TableInterface_IsCPU(1) == 1) {
        pad2 += Bot_GetPad(1);
    }
    car_controll_print();
}

/*
================
change_menu

Changes the dance step: select together with down goes to the next one, with up to the one before.
================
*/
static void change_menu(void)
{
    int isActive;
    int isMC;

    isActive = 0;
    if (pad1 & SCE_PADLdown) {
        isActive = 1;
    }
    if (pad1 & SCE_PADLup) {
        isActive = -1;
    }
    isMC = 0;
    if (isActive != 0) {
        if (trg1 & SCE_PADselect) {
            if (isActive == 1) {
                tDanceCtrl.play_mode++;
                isMC = 1;
            } else if (isActive == -1) {
                tDanceCtrl.play_mode--;
                isMC = 1;
            }
            if (tDanceCtrl.play_mode >= PERF_DANCEEVENT_MAX) {
                tDanceCtrl.play_mode = PERF_DANCEEVENT_NONE;
            }
            if (tDanceCtrl.play_mode < 0) {
                tDanceCtrl.play_mode = PERF_DANCEEVENT_CANDLESTICK;
            }
            pRndDisplay = &roundDisplayList[tDanceCtrl.play_mode];
            StandingPosition(pRndDisplay->standingMode, GetCarObject(0));
            if (registerPlayerNum >= 2) {
                StandingPosition(pRndDisplay->standingMode, GetCarObject(1));
            }
            if (isMC) {
                MC_req(tDanceCtrl.play_mode);
            }
        }
    }
    return;
}

/*
================
effect_play

Moves the camera while a special trick is shown
================
*/
static void effect_play(void)
{
    int trig;
    int target;

    trig = 0;
    if (tDanceCtrl.effectTrigger & 0x0200) {           // the left stick
        trig = 0;
    } else if (tDanceCtrl.effectTrigger & 0x0400) {    // the right stick
        trig = 1;
    }
    if (tDanceCtrl.effectMargin < 0) {
        target = tDanceCtrl.effectFeats.playCameraNo;
    } else {
        target = tDanceCtrl.effectFeats.marginCameraNo;
    }
    play_cameraEffect(tDanceCtrl.effectPlayer, trig, target);
}

static int sampleFlag = 0;

/*
================
checkmain_job

One picture of the test. The pause ends it.
================
*/
static void checkmain_job(void)
{
    if (tDanceCtrl.effectStop) {
        effect_play();
        BedDance_InputEffectCount();
        Pad_setAct(0, 0, 0, 0);
        Pad_setAct(1, 0, 0, 0);
        sampleFlag = 1;    // nothing reads it
        return;
    }
    if (pause_ctrl()) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, 0);
        ViewDanceDisplay = 0;
        tSubWork.timer[0] = 0;
        gPause = 0;
    }
    if (BedDance_IsBonus(0)) {
        BedDance_BonusTimeCount(0);
    }
    if (BedDance_IsBonus(1)) {
        BedDance_BonusTimeCount(1);
    }
    car_controll();
    change_menu();
    debug_FinalCustomMode();
    tDanceCtrl.dance_point1 = BedDance_GetPoint(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        tDanceCtrl.dance_point2 = BedDance_GetPoint(1);
    }
    test_launch();
    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_TRANSFORM:
    case PERF_DANCEEVENT_FRONTDANCE:
    case PERF_DANCEEVENT_BEDDANCE:
        BedDance_Transform_PointDisplay(128, 0);
        break;
    }
    return;
}

/*
================
Dance_GameCheckMode_Test

Runs the test: sets everything up, draws one picture after another until the main mode changes, and clears everything away.
================
*/
void Dance_GameCheckMode_Test(void)
{
    StLevelData *pLevel;
    int mode;

    mode = tOrder.main_mode;
    CheckCarAction_Setup();
    SubModeWorkInit();
    sceGsSyncV(0);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    EfxStage_create(&tEfx, &tSG_BG, &tSG_AA);
    game_init_data();
    pDefaultGC->camera.viewangle = 1.1f;
    memset(&tDanceCtrl, 0, sizeof(tDanceCtrl));
    DanceCameraInit();
    BedDance_GameInit();
    BedDance_GameInit_PlayerRegist(2);
    set_game_carset();
    Bot_Init();
    Dragon_init();
    Waza_init();
    pLevel = SelectGameTable();
    tDanceCtrl.round_max = pLevel->roundMax;
    tDispInfo.time = (pLevel->round[tDanceCtrl.round].time - tDanceCtrl.time) / 60 + 1;
    game_DispInfo_Init(pLevel);
    CarCtrl_SetDebug(1);
    PF_reset(&tDispInfo);
    OpenGameSePachage();
    OpenGameSndManager();
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 45, 0);
    pEvHelp = ReqHelpDisp(hop_name, btn_tbl3, 4, 0);
    pEvHelp->pad_mode = 0;
    Bot_Target(&tDanceCtrl.play_mode, GetCarObject(0), &tDanceCtrl.dance_point1, GetCarObject(1), &tDanceCtrl.dance_point2);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        FP_frame_init();
        Monitor_CarStatus(0);
        Monitor_CarStatus(1);
        (*gamectrl_jump2[tOrder.sub_mode])();
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        if (!gPause) {
            BedDance_GameState_ExCarRoutine(0);
            if (BedDance_RegistPlayerNum() >= 2) {
                BedDance_GameState_ExCarRoutine(1);
            }
            BedDance_GameState();
            BedDance_CommonView();
        }
        PF_DanceDisp(&tDispInfo, 1, ViewDanceDisplay);
        MC_main();
        ExGameSndManager();
        Flash_Draw();
        game_draw();
        Event();
        GC_frameEnd(pDefaultGC);
    }
    CloseAllSnd();
    CloseGameSndManager();
    EfxStage_destroy(&tEfx);
    Bot_Delete();
    set_gameresult();
    SG_destroy(&tSG_Waza);
    BedDance_Delete();
    CheckCarAction_Delete();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
Dance_GameCheckMode

Gives both cars certain parts, makes an arcade game of the dance and runs the test
================
*/
void Dance_GameCheckMode(void)
{
    StPARTSIF *pif;
    int rnd;    // our name

    pif = TableInterface_Parts(TableInterface_Car(0));
    pif->frontCustom = 4;
    pif->rearCustom = 5;
    pif->frontEndCustom = 0;
    pif->rearEndCustom = 0;
    pif->frontSpecial = GT_RESOURCE_SPECIAL_NONE;
    pif->rearSpecial = GT_RESOURCE_SPECIAL_STORMSTEAM;
    pif = TableInterface_Parts(TableInterface_Car(1));
    pif->frontCustom = 4;
    pif->rearCustom = 5;
    pif->frontEndCustom = 0;
    pif->rearEndCustom = 0;
    pif->frontSpecial = GT_RESOURCE_SPECIAL_NONE;
    pif->rearSpecial = GT_RESOURCE_SPECIAL_BALOON_PIGEON;
    TableInterface_SetResultStatus(0);
    TableInterface_BobCar(1, 1);
    CreateAdvertiseSet();
    rnd = RndGen() % 6;    // nothing reads it
    CreateArcadeTable(1, 5);
    Dance_GameCheckMode_Test();
}
