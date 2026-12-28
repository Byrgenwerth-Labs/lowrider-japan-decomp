// 4home.c -- the player's home between the games of the story: his car, his money and his fans, and four signs around the car: the map, the shop, the
// main menu and saving. The last part of the file is a lock for codes that cheat.

#include "common.h"

typedef struct tagStParts_default {
    int parts_num;                                  // 0x0
    int str_len;                                    // 0x4
    stDetParts detParts[35];                        // 0x8
    char msg[4][64];                                // 0x2D6C
} StParts_default;    // 0x2E6C bytes

static void CamInfo_set(int val);
static void CamInfo_move2(int val, float rate);
static void SelectObjCtrlInit(void);
static void SelectObjCtrl(void);

static int value_up_func = 0;
static int menuSel = 0;
int home_selobj3d[] = { 2, 7, 0, 9 };
void (*home_JmpTbl[])() = { reLoadToCar, cmn_fadein_wait, home_pad, home_leave, home_leave_return, cmn_fadeout_wait };
static int Enum_Home_JmpTbl[] = { kMD_AREAMAP, kMD_TUNESHOP, kMD_MENUSEL, kMD_FILESAVE };
StTexture tValPlateImage = { 120, 128, 256, 64, 72, 0 };
StTexture thomePlateImage = { 120, 208, 164, 40, 72, 0 };
StCamInfo camInfo[] = {
    { { 0.0f, -220.0f, -1015.0f, 0.870964f }, { -0.0877f, -0.001323f, -0.00387f, 0.997f } },
    { { 491.0f, -183.0f, -502.0f, 0.871f }, { -0.2175f, -0.29f, -0.103f, 0.927444f } },
    { { 72.0f, -2100.0f, -2618.0f, 0.221f }, { -0.31185f, -0.1005f, -0.253146f, 0.909934f } },
    { { -0.0f, -898.0f, -2012.0f, 0.276972f }, { -0.190451f, -0.046495f, -0.260037f, 0.945315f } },
    { { 318.0f, -983.0f, -714.0f, 0.568f }, { -0.412027f, -0.180607f, -0.097664f, 0.887597f } },
    { { 4.9f, -123.0f, -360.0f, 1.2134f }, { -0.092687f, -0.006071f, -0.010547f, 0.995668f } }
};
static int home_alpha;
static int home_disp_mode;
static int randam_cam;
static int leave_timer;
static float circle_leave;
StSG tSG_Home;
static float Choice_RY;
static float Choice_targetRY;
StDialLock tDLock;
int SGCar_SetEnd;
StSpriteValue stSprt_valSys;
int homePlate_fade[4];
struct {
    int mode;                                       // 0x0
    int xx;                                         // 0x4
    int yy;                                         // 0x8
    int ww;                                         // 0xC
    int hh;                                         // 0x10
} tStatusWindow;

/*
================
CamInfo_set

Puts the camera at once to the place `val` of camInfo[]
================
*/
static void CamInfo_set(int val)
{
    StCamInfo *cam;

    cam = &camInfo[val];
    cameraSetPos(&pDefaultGC->camera, cam->pos.x, cam->pos.y, cam->pos.z);
    pDefaultGC->camera.viewangle = cam->pos.w;
    pDefaultGC->camera.rot = cam->qrot;
}

/*
================
CamInfo_move2

Moves the camera from where it is towards the place `val` of camInfo[], by the part `rate` of the way in each frame
================
*/
static void CamInfo_move2(int val, float rate)
{
    StVector4 cam_tmp;
    StVector4 cam_ans;
    StCamInfo *cam;

    cam = &camInfo[val];
    cam_tmp = pDefaultGC->camera.pos;
    cam_tmp.w = pDefaultGC->camera.viewangle;
    sceVu0SubVector(&cam_ans.x, &cam->pos.x, &cam_tmp.x);
    sceVu0ScaleVector(&cam_ans.x, &cam_ans.x, rate);
    sceVu0AddVector(&cam_tmp.x, &cam_tmp.x, &cam_ans.x);
    pDefaultGC->camera.pos = cam_tmp;
    pDefaultGC->camera.pos.w = 1.0f;
    pDefaultGC->camera.viewangle = cam_tmp.w;
    pDefaultGC->camera.rot = qtSlerp(pDefaultGC->camera.rot, cam->qrot, rate);
}

/*
================
home_light

Lets the first light go round the scene
================
*/
void home_light(void)
{
    float len = 3.0f;
    static float dir = 0.0f;

    dir -= 0.012f;
    if (dir < -PI) {
        dir += PI * 2.0f;
    }
    pDefaultGC->light.fvNLight[0][0] = sinf(dir) * len;
    pDefaultGC->light.fvNLight[0][2] = cosf(dir) * len;
    pDefaultGC->light.fvNLight[0][1] = 0.5f;
}

/*
================
home_init

Loads the garage, sets the camera and the lights, and lights up the first sign
================
*/
void home_init(void)
{
    int ii;

    menuSel = 0;
    SGCar_SetEnd = 1;
    gIsGoldenGamClear = 0;
    SG_read_init(&tSG_Home, kFN_BG_HOME_P64, 72, kFN_BG_HOME_BIN);
    if (getReLoadFlag()) {
        CamInfo_set(1);
    } else {
        CamInfo_set(0);
    }
    SetNLight(&pDefaultGC->light, 0, 0.3f, 1.0f, 0.5f);
    SetNLight(&pDefaultGC->light, 1, -0.3f, -0.3f, -0.5f);
    SetNLight(&pDefaultGC->light, 2, 0.0f, 0.3f, 0.9f);
    SetNLightCol(&pDefaultGC->light, 0, 0.55f, 0.55f, 0.55f);
    SetNLightCol(&pDefaultGC->light, 1, 0.4f, 0.4f, 0.3f);
    SetNLightCol(&pDefaultGC->light, 2, 0.2f, 0.2f, 0.2f);
    SetAmbient(&pDefaultGC->light, 0.2f, 0.2f, 0.2f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;

    for (ii = 0; ii < 4; ii++) {
        homePlate_fade[ii] = 64;
    }
    homePlate_fade[menuSel] = 160;
    if (tSG_Car.num_obj) {
        CarsCondition1P_init(&tSG_Car);
    }
    Fix_addFont(72, 2, 32, 32);
    Fix_addFont(72, 0, 14, 20);
    home_alpha = 0;
    home_disp_mode = 0;
    leave_timer = 0;
    circle_leave = 0.0f;
}

/*
================
home_exit

Frees the garage, and builds the player's car anew from its files, which are in memory still
================
*/
void home_exit(void)
{
    Fix_deleteFont(72, 0);
    Fix_deleteFont(72, 2);
    SG_destroy(&tSG_Home);
    SG_destroy(&tSG_Car);
    Image_deleteGroup(tNbSG_Car.pic_group);
    CustomTire_reCreate(&tCtmTire_1P);
    Car1_ObjCreate(&tNbSG_Car, &tSG_Car, 21, &tTitleSaveGame.tune_status);
    CustomTire_reDef(&tCtmTire_1P, &tSG_Car);
    PlayerSgLoadEndSet(0);
}

/*
================
home_leave

Nobody has touched the pad for a while: the signs go away, and the camera drifts to another place. Any button ends that.
================
*/
void home_leave(void)
{
    home_disp_mode = 0;
    CamInfo_move2(randam_cam, 0.003f);
    if (trg1 != 0) {
        leave_timer = 0;
        tOrder.sub_mode++;
    }
    if (circle_leave < 500.0f) {
        circle_leave += 5.0f;
    }
}

/*
================
home_leave_return

The way back from home_leave(): camera and signs return for 100 frames, then the menu goes on
================
*/
void home_leave_return(void)
{
    CamInfo_move2(0, 0.04f);
    if (circle_leave > 0.0f) {
        circle_leave -= 5.0f;
        if (circle_leave < 0.0f) {
            circle_leave = 0.0f;
        }
    }
    leave_timer++;
    if (leave_timer > 101) {
        leave_timer = 0;
        tOrder.sub_mode -= 2;
    }
}

/*
================
home_pad

Reads the pad: left and right turn the signs, circle or cross goes to the one in front. After a minute without a button home_leave() begins.
================
*/
void home_pad(void)
{
    home_disp_mode = 1;
    CamInfo_move2(0, 0.01f);
    if (trg1) {
        leave_timer = 0;
    } else {
        leave_timer++;
        if (leave_timer > 3600) {
            randam_cam = rand() % 5 + 1;
            tOrder.sub_mode++;
        }
    }

    if (trg1 & SCE_PADLleft) {
        menuSel--;
    }
    if (trg1 & SCE_PADLright) {
        menuSel++;
    }
    if (menuSel < 0) {
        menuSel = 3;
    }
    if (menuSel > 3) {
        menuSel = 0;
    }
    if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
        PlaySndVOICE(0x3F01);
    }
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        if (Enum_Home_JmpTbl[menuSel] == kMD_MENUSEL) {
            tTitleSaveGame.continu = 1;
        } else {
            tTitleSaveGame.continu = 0;
        }
        if (Enum_Home_JmpTbl[menuSel] == kMD_FILESAVE) {
            setGoldenSaveEndToReturn(kMD_HOME);
        }
        cmn_fadeOut_submode(tOrder.sub_mode + 3, Enum_Home_JmpTbl[menuSel]);
    }
}

int angl = 0;
int leng = 2500;

/*
================
home_disp

Draws the garage with the car that turns, and over it, while `home_disp_mode` is 1, the signs, the money, how radical the car is, the fans and the
team's name
================
*/
void home_disp(int mode)
{
    StSprite *ptSprit;
    int ii;
    StVector4 eu;
    char tmp[16];
    static float home_ry = 0.0f;

    if (home_disp_mode) {
        if (home_alpha < 100) {
            home_alpha += 2;
        }
    } else {
        if (home_alpha > 0) {
            home_alpha -= 2;
        }
    }

    for (ii = 0; ii < 4; ii++) {
        if (menuSel == ii) {
            homePlate_fade[ii] += 8;
            if (homePlate_fade[ii] > 130) {
                homePlate_fade[ii] = 130;
            }
        } else {
            homePlate_fade[ii] -= 8;
            if (homePlate_fade[ii] < 64) {
                homePlate_fade[ii] = 64;
            }
        }
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tValPlateImage.pic_group, tValPlateImage.pic, 2);
    Sprite_setUV(ptSprit, tValPlateImage.xx, tValPlateImage.yy, tValPlateImage.xx + tValPlateImage.ww - 1,
            tValPlateImage.yy + tValPlateImage.hh - 1);
    Sprite_setRect(ptSprit, -30, -108, tValPlateImage.ww, tValPlateImage.hh);
    Sprite_setAlpha(ptSprit, home_alpha * 56 / 100);
    Sprite_setZ(ptSprit, 310000);
    Sprite_entryZSort(ptSprit);

    Fix_selFont(72, 0);
    Fix_setCol(127, 123, 0, home_alpha * 64 / 100);
    sprintf(tmp, "$%d", tTitleSaveGame.money);
    Fix_print(40 - strlen(tmp) * 12, -76, "%s", tmp);
    Fix_setCol(30, 112, 107, home_alpha * 64 / 100);
    Fix_print(75, -76, "%3d%%", tTitleSaveGame.radical);
    Fix_setCol(75, 11, 78, home_alpha * 64 / 100);
    Fix_print(160, -76, "%5d", tTitleSaveGame.fan);
    Fix_setCol(128, 128, 128, 32);
    Fix_selFont(128, 0);

    Fix_selFont(72, 2);
    Fix_setCol(128, 128, 128, home_alpha);
    Fix_putCenter(0, -30, tTitleSaveGame.club_name);
    Fix_setCol(16, 16, 16, home_alpha * 64 / 100);
    Fix_setZ(32);
    Fix_putCenter(2, -29, tTitleSaveGame.club_name);
    Fix_selFont(128, 0);
    Fix_setZ(2);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, thomePlateImage.pic_group, thomePlateImage.pic, 1);
    Sprite_setUV(ptSprit, thomePlateImage.xx, thomePlateImage.yy, thomePlateImage.xx + thomePlateImage.ww - 1,
            thomePlateImage.yy + thomePlateImage.hh - 1);
    Sprite_setRect(ptSprit, -250, -110, thomePlateImage.ww, thomePlateImage.hh);
    Sprite_setZ(ptSprit, 310000);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, 72, 1, 1);
    Sprite_setUV(ptSprit, 0, 0, 511, 448);
    Sprite_setRect(ptSprit, -256, -112, 512, 448);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    home_ry += 0.01f;
    if (home_ry > PI) {
        home_ry -= PI * 2.0f;
    }
    eu.y = home_ry;
    eu.x = 0.0f;
    eu.z = 0.0f;
    tSG_Home.obj[6].qrot = qtFromEuler(eu);
    SG_draw(&tSG_Home, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);

    if (SGCar_SetEnd == 1) {
        SetYAngleOfCarobj(&tCarCon_1P, home_ry);
        SetPositionXZofCarobj(&tCarCon_1P, 0.0f, 0.0f);
        ex_carobj(&tCarCon_1P);
        SetCarModelParameter(&tCarCon_1P);
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        CustomTire_disp(&tCtmTire_1P);
        SG_drawShadow2BG(&tSG_Car, &tSG_Home, pDefaultGC, 0, 550.0f, 2000.0f);
    }
}

/*
================
getReLoadFlag

1 when the car has to be read from the disc first: the game was loaded or goes on, or the event with Bob is over
================
*/
int getReLoadFlag(void)
{
    int reload = 0;

    if (TableInterface_IsBobEvent() == 1) {
        reload = 1;
    }
    if (tTitleSaveGame.continu == 1) {
        reload = 1;
    }
    return reload;
}

int carReadWait_mode = 0;

/*
================
reLoadToCar

The first step of the mode. When getReLoadFlag() says so it reads the player's car, wheels first, one stage after the other while the garage is drawn
already.
================
*/
void reLoadToCar(void)
{
    StGameTitle_TuneStatus *ptCustom;
    StMODEIF_SCENARIO *ptGoldenIf;

    ptCustom = &tTitleSaveGame.tune_status;
    ptGoldenIf = TableInterface_ScenarioMode();
    if (!getReLoadFlag()) {
        tOrder.sub_mode++;
        SGCar_SetEnd = 1;
        return;
    }

    SGCar_SetEnd = 0;
    switch (carReadWait_mode) {
    case 0:
        SetDefaultGroundHeight(-5.0f);
        Player2SG_destroy();
        Player1SG_destroy();
        tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(tTitleSaveGame.car_type, ptCustom->body_color);
        tTitleSelect.car1 = GameTable_GetCarIDToCDImage(tTitleSaveGame.car_type);
        carReadWait_mode++;
        break;
    case 1:
        CustomTire_nbRead(&tCtmTire_1P, 0, getWheel_number(ptCustom->wheel, ptCustom->wheel_wick), 66, 67);
        carReadWait_mode++;
        break;
    case 2:
        if (tCtmTire_1P.flag == 2) {
            carReadWait_mode++;
        }
        break;
    case 3:
        nbReadSg_read(&tNbSG_Car, tTitleSelect.car1_color, tTitleSelect.car1);
        carReadWait_mode++;
        break;
    case 4:
        if (tNbSG_Car.progress == 2) {
            carReadWait_mode++;
        }
        break;
    case 5:
        nbReadSg_create(&tNbSG_Car, &tSG_Car, 21);
        CarStatusToCarIf();
        CarsCondition1P_init(&tSG_Car);
        setCustomCar(&tSG_Car, ptCustom, tTitleSaveGame.car_type);
        SG_createShadowmap(&tSG_Car, 1);
        CustomTire_reDef(&tCtmTire_1P, &tSG_Car);
        tTitleSaveGame.now_mode = 0;
        carReadWait_mode = 0;
        tTitleSaveGame.continu = 0;
        ptGoldenIf->isBobEvent = 0;
        SGCar_SetEnd = 1;
        tOrder.sub_mode++;
        SetDefaultGroundHeight(0.0f);
        PlayerSgLoadEndSet(0);
        tLoadSts.isCar1Load = 2;
        break;
    }
}

/*
================
debug_value_up

A cheat: with L1 and R1 held, square adds 100 to the money for each frame, up to a million
================
*/
void debug_value_up(void)
{
    if ((pad1 & (SCE_PADL1 | SCE_PADR1)) == (SCE_PADL1 | SCE_PADR1)) {
        if (pad1 & SCE_PADRleft) {
            if (tTitleSaveGame.money < 999999) {
                tTitleSaveGame.money += 100;
            }
        }
    }
}

/*
================
home_mode

The mode kMD_HOME
================
*/
void home_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    home_init();
    OpenPlayWaitSndBGM(0x3F05);
    SelectObjCtrlInit();
    DialLock_init0(&tDLock);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        CmnSprt_frame_init();
        Event();
        FS_eventCall();
        (*home_JmpTbl[tOrder.sub_mode])();
        SelectObjCtrl();
        home_light();
        home_disp(home_disp_mode);
        DialLock_pad(&tDLock);
        if (value_up_func != 0) {
            debug_value_up();
        }
        GC_frameEnd(pDefaultGC);
    }
    PauseSndBGM();
    home_exit();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
SelectObjCtrlInit
================
*/
static void SelectObjCtrlInit(void)
{
    Choice_RY = Choice_targetRY = 0.0f;
}

/*
================
SelectObjCtrl

Turns the circle of the four signs so that the chosen one comes to the front, the shorter way round. They move outwards while nobody touches the pad.
================
*/
static void SelectObjCtrl(void)
{
    float rr;
    int ii;
    int obj;
    StVector4 eu;
    float sr;
    float cir_rrr;

    Choice_targetRY = menuSel * (PI / 2.0f);
    if (Choice_targetRY > PI) {
        Choice_targetRY -= PI * 2.0f;
    }
    sr = Choice_targetRY - Choice_RY;
    if (fabsf(sr) > PI) {
        if (sr > PI * 1.5f) {
            sr = Choice_RY + Choice_targetRY;
        }
        if (sr < -PI * 1.5f) {
            sr = Choice_RY + Choice_targetRY;
        }
        Choice_RY -= sr * 0.08f;
    } else {
        Choice_RY += sr * 0.08f;
    }
    if (Choice_RY > PI) {
        Choice_RY -= PI * 2.0f;
    }
    if (Choice_RY < -PI) {
        Choice_RY += PI * 2.0f;
    }

    eu.x = 0.0f;
    eu.z = 0.0f;
    for (ii = 0; ii < 4; ii++) {
        rr = Choice_RY + ii * (PI / 2.0f) + PI;
        if (rr > PI) {
            rr -= PI * 2.0f;
        }
        if (rr < -PI) {
            rr += PI * 2.0f;
        }
        eu.y = rr - PI;
        cir_rrr = circle_leave + 510.0f;
        if (cir_rrr > 870.0f) {
            cir_rrr = 870.0f;
        }
        obj = home_selobj3d[ii];
        tSG_Home.obj[obj].qrot = qtFromEuler(eu);
        tSG_Home.obj[obj].pos.x = sinf(rr) * cir_rrr;
        tSG_Home.obj[obj].pos.z = cosf(rr) * (cir_rrr + 200.0f) + 180.0f;
        tSG_Home.obj[obj].pos.y = -10.0f + circle_leave * 1.5f;
    }
}

/*
================
DialLock_init0
================
*/
void DialLock_init0(StDialLock *dl)
{
    memset(dl, 0, sizeof(*dl));
}

/*
================
DialLock_reset

Begins a new code
================
*/
void DialLock_reset(StDialLock *dl)
{
    dl->idx = 0;
    dl->locked = 1;
}

/*
================
DialLock_unlock_exe

1 when the buttons that were pressed are those of `data`, whose first number says how many there are
================
*/
int DialLock_unlock_exe(StDialLock *dl, u_short *data)
{
    int ii;
    int dnum;

    dnum = *data;
    if (dl->idx == dnum) {
        for (ii = 0; ii < dnum && data[ii + 1] == dl->key_rec[ii]; ii++) {
            if (ii == dnum - 1) {
                dl->locked = 0;
                return 1;
            }
        }
    }
    return 0;
}

u_short rec_key1[] = {
    10,
    SCE_PADLleft, SCE_PADLleft, SCE_PADLleft, SCE_PADLright, SCE_PADLright,
    SCE_PADLright, SCE_PADLright, SCE_PADLright, SCE_PADLright, SCE_PADLright
};

u_short rec_key2[] = {
    10,
    SCE_PADLright, SCE_PADLright, SCE_PADLright, SCE_PADLright, SCE_PADLright,
    SCE_PADLright, SCE_PADLright, SCE_PADLright, SCE_PADLright, SCE_PADLright
};

u_short rec_key3[] = {
    9,
    SCE_PADLright, SCE_PADLleft, SCE_PADLleft, SCE_PADLleft, SCE_PADLleft,
    SCE_PADLleft, SCE_PADLleft, SCE_PADLleft, SCE_PADLleft
};

/*
================
DialLock_pad

Listens for the codes while the map's sign is in front. L1, L2, R1 and R2 held with SELECT begin one, left and right are its digits, SELECT ends it.
The first one opens what winning the story opens, the second allows debug_value_up(), the third gives all parts.
================
*/
void DialLock_pad(StDialLock *dl)
{
    if (menuSel == 0) {
        if ((pad1 & (SCE_PADL1 | SCE_PADR1 | SCE_PADL2 | SCE_PADR2)) == (SCE_PADL1 | SCE_PADR1 | SCE_PADL2 | SCE_PADR2)
                && (trg1 & SCE_PADselect)) {
            DialLock_reset(dl);
            PlaySndVOICE(0x3F01);
        }
    }

    if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
        if (dl->idx < 32) {
            dl->key_rec[dl->idx] = trg1;
            dl->idx++;
        }
    } else if (trg1 & SCE_PADselect) {
        if (DialLock_unlock_exe(dl, rec_key1)) {
            tTitleSaveGame.golden_clear = 1;
            PlaySndVOICE(0x3F07);
        } else if (DialLock_unlock_exe(dl, rec_key2)) {
            value_up_func = 1;
            PlaySndVOICE(0x3F07);
        } else if (DialLock_unlock_exe(dl, rec_key3)) {
            debug_FullPartsSel();
            PlaySndVOICE(0x3F07);
        }
        dl->idx = 0;
    }
}
