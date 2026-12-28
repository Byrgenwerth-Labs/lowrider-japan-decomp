// 4carsel.c -- the choice of a car: for the single games for one or two players (arcadeCarSel_...) and for the start of the story (goldenCarSel_...).
// A car is read from disc while the one before it stays on the screen (StCarChang), and the plates and icons are pushed in from the sides.

#include "common.h"

static void arcade_bg_setup(void);
static void golden_bg_setup(void);
int angle = 0;
void *tmpBin = NULL;
StDirection tDirction1 = { -70, 145, 68 };
StDirection tDirction2 = { -220, 25, 68 };
StBdyClr bdyClr[] = {
    { 0, 0, 0, 255 },
    { 0, 0, 255, 255 },
    { 137, 99, 52, 255 },
    { 62, 127, 89, 255 },
    { 149, 168, 189, 255 },
    { 157, 185, 176, 255 },
    { 212, 135, 25, 255 },
    { 230, 118, 193, 255 },
    { 133, 40, 139, 255 },
    { 195, 27, 0, 255 },
    { 247, 247, 247, 255 },
    { 254, 205, 23, 255 }
};
int hopCarSel_tbl[] = {
    GT_CONTENTS_CAR_IMP61, GT_CONTENTS_CAR_IMP63, GT_CONTENTS_CAR_IMP64, GT_CONTENTS_CAR_MIMP59, GT_CONTENTS_CAR_IMP58, GT_CONTENTS_CAR_IMP59,
    GT_CONTENTS_CAR_IMP62, GT_CONTENTS_CAR_MARKV, GT_CONTENTS_CAR_DEVIL, GT_CONTENTS_CAR_TOUN, GT_CONTENTS_CAR_J_LOW, GT_CONTENTS_CAR_MONTE,
    GT_CONTENTS_CAR_GANG
};
int danceCarSel_tbl[] = {
    GT_CONTENTS_CAR_MIMP59, GT_CONTENTS_CAR_IMP58, GT_CONTENTS_CAR_IMP59, GT_CONTENTS_CAR_IMP62, GT_CONTENTS_CAR_MARKV, GT_CONTENTS_CAR_DEVIL,
    GT_CONTENTS_CAR_TOUN, GT_CONTENTS_CAR_J_LOW, GT_CONTENTS_CAR_MONTE, GT_CONTENTS_CAR_GANG
};
int radicalCarSel_tbl[] = { GT_CONTENTS_CAR_D_21, GT_CONTENTS_CAR_B_22, GT_CONTENTS_CAR_C_15, GT_CONTENTS_CAR_C_31 };
int unlimitedCarSel_tbl[] = {
    GT_CONTENTS_CAR_IMP61, GT_CONTENTS_CAR_IMP63, GT_CONTENTS_CAR_IMP64, GT_CONTENTS_CAR_MIMP59, GT_CONTENTS_CAR_IMP58, GT_CONTENTS_CAR_IMP59,
    GT_CONTENTS_CAR_IMP62, GT_CONTENTS_CAR_D_21, GT_CONTENTS_CAR_B_22, GT_CONTENTS_CAR_C_15, GT_CONTENTS_CAR_C_31, GT_CONTENTS_CAR_MARKV,
    GT_CONTENTS_CAR_DEVIL, GT_CONTENTS_CAR_TOUN, GT_CONTENTS_CAR_J_LOW, GT_CONTENTS_CAR_MONTE, GT_CONTENTS_CAR_GANG
};
int tgsCarSel_tbl[] = { GT_CONTENTS_CAR_IMP58, GT_CONTENTS_CAR_MIMP59, GT_CONTENTS_CAR_IMP63, GT_CONTENTS_CAR_DEVIL };
int defaultCarColorTbl[][2] = {
    { 12, 4 },
    { 10, 8 },
    { 5, 7 },
    { 6, 2 },
    { 0, 1 },
    { 0, 1 },
    { 0, 1 },
    { 0, 1 },
    { 0, 1 },
    { 0, 1 },
    { 1 },
    { 0, 1 },
    { 0, 1 },
    { 1 },
    { 0, 1 },
    { 0, 1 },
    { 0, 1 }
};
StTexture tPlayerPlate = { 0, 64, 96, 32, 64, 3 };
StTexture tPlayerNb[3] = {
    { 0, 96, 32, 32, 64, 3 },
    { 32, 96, 32, 32, 64, 3 },
    { 192, 0, 64, 32, 64, 3 }
};
StTexture tBatteryPlate = { 144, 32, 112, 32, 64, 3 };
StTexture tBatteryIcon[2] = {
    { 64, 96, 32, 32, 64, 3 },
    { 96, 96, 32, 32, 64, 3 }
};
StTexture tHydrPlate = { 128, 64, 158, 32, 64, 3 };
StTexture tHydrIcon[2] = {
    { 192, 96, 32, 32, 64, 3 },
    { 224, 96, 32, 32, 64, 3 }
};
StTexture tTunLvPlate = { 0, 0, 176, 32, 64, 3 };
StTexture tTunLvIcon[2] = {
    { 128, 96, 32, 32, 64, 3 },
    { 160, 96, 32, 32, 64, 3 }
};
StTexture tDrctPlate[2] = {
    { 96, 64, 32, 32, 64, 3 },
    { 96, 64, 32, 32, 64, 3 }
};
StTexture tAkingPlate = { 0, 128, 256, 64, 64, 0 };
StTexture tGldnCarSel_bg = { 0, 0, 512, 383, 64, 0 };
StTexture tCarNamePlate[] = {
    { 40, 160, 192, 24, 64, 1 },
    { 40, 184, 192, 24, 64, 1 },
    { 40, 208, 192, 24, 64, 1 },
    { 40, 232, 192, 24, 64, 1 }
};
StTexture tCarParam[] = {
    { 40, 256, 181, 50, 64, 1 },
    { 232, 256, 181, 50, 64, 1 },
    { 40, 308, 181, 50, 64, 1 },
    { 232, 308, 181, 50, 64, 1 }
};
StPoint tCarParam_pos = { 0, 65, 181, 50 };
StTexture tBuyPlate[] = {
    { 328, 66, 106, 66, 64, 1 },
    { 328, 0, 106, 66, 64, 1 }
};
StTexture tGldnCarSelPlate = { 0, 0, 328, 48, 64, 1 };
StTexture tGlDrctPlate[2] = {
    { 0, 76, 16, 15, 64, 1 },
    { 16, 76, 16, 15, 64, 1 }
};
StPoint tDrct_pos[2] = {
    { 256, -20, 32, 32 },
    { -288, -20, -32, 32 }
};
StPoint tTunLvPlt_pos = { -88, -180, 176, 32 };
StPoint tTunLvIcon_pos = { -80, 112, 32, 32 };
StPoint tAkingBg_pos = { -256, -112, 0, 64 };
StPoint tAking_pos = { 256, -108, 256, 64 };
StPoint tPlayer_pos = { -400, -80, 96, 32 };
StPoint tBattery_pos = { 256, 60, 102, 32 };
StPoint tHtdr_pos = { -412, 76, 156, 32 };
StPoint tGCarSelBg_pos = { -256, -96, 512, 383 };
StPoint tCarNamePlt_pos = { 0, 45, 192, 32 };
StPoint tBuy_pos = { -110, 55, 106, 66 };
StPoint tStatus_pos[] = {
    { 0, 65, 88, 16 },
    { 0, 73, 61, 16 },
    { 0, 81, 59, 16 }
};
StPoint tParameter_pos = { 90, 0, 19, 12 };
StPoint tGldnCarSel_pos = { -256, -80, 328, 48 };
StPoint tGlDrct_pos[2] = {
    { -18, 49, 16, 15 },
    { 195, 49, 16, 15 }
};
int carLevel[][2] = {
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 }
};
int palameterLv[][3] = {
    { 1, 2, 3 },
    { 2, 3, 1 },
    { 3, 2, 1 }
};
int switchImageGroup[2][2] = {
    { 21, 61 },
    { 22, 62 }
};
void (*arcadeCarSel_JmpTbl[])() = {
    cmn_fadein_wait, arcadeCar1P_carRead, arcadePlace_in, arcadeCarSel1P_pad, arcadePlace_carLvIn,
    arcadeLvSel1P_pad, arcadePlace_carLvOut, arcadePlace_midol, arcadeCarSel2P_pad, arcadeLvSel2P_pad,
    arcadePlace_P2toP1, arcadeCarSel_end, cmn_fadeout_wait
};
void (*arcadeCarSelDisp_JmpTbl[])() = { arcadeCarSel1P_disp, arcadeCarSel2P_disp };
void (*goldenCarSel_JmpTbl[])() = {
    loading_Tire1P, loading_Tire1P_wait, cmn_fadein_wait, goldenCarSel_pad, goldenCarEntry_pad, cmn_fadeout_wait
};
StVector4 tCamTarget;
StVector4 ydir;
StVector4 tCamPos;
int camLeng;
int glcarsel_fade;
static int isArcadeCar1Load;
static int isArcadeCar2Load;
int CpuEntoryWait;
int player1CarDisp_wait;
int arcadeCarNameId;
int aCarSelDisp_Mode;
int player_nb;
int aCarLv_mode;
int Place_mode;
int endPlace_jmpLbl;
int carSelEndJmp_lbl;
int MaxCarNum;
int BtryHydrIcon_num;
int min_carClr1P;
int min_carClr2P;
int CarSel_1P;
int CarSel_1P_old;
int bdyClrSel_1P;
int bdyClrSel_1P_old;
int CarSel_2P;
int CarSel_2P_old;
int bdyClrSel_2P;
int bdyClrSel_2P_old;
int param_old;
int param_new;
int pram_new_fade;
int pram_old_fade;
int carLv_1P;
int carLv_2P;
int select_end;
int end_wait;
char IsBuyPlate;
int scrlIn_id;
int scrlOut_id;
StDram tDram_1P;
int carSelOkTbl[18];
int Max_carSel_num;
int carSel_tbl[18];
StSprtScroll tScrl_in;
StSprtScroll tScrl_out;
StCarChang tCarChang_1P;
StCarChang tCarChang_2P;
StCarCondition tCarCdn_1P;
StCarCondition tCarCdn_2P;

/*
================
debselPop_pad

Back to the menu for tests: L1 and the button for right or down together. It waits until both cars have been read. Nothing calls it.
================
*/
void debselPop_pad(void)
{
    if (!tSysFade.IsBlackFading) {
        if ((pad1 & SCE_PADL1) && (trg1 & (SCE_PADRright | SCE_PADRdown))) {
            tTitleSaveGame.main_game_mode = 0;
            tTitleSaveGame.game_after_return = carSelEndJmp_lbl = kMD_DEBSEL;
            if (tCarCdn_1P.flag == 4 && tCarCdn_2P.flag == 4) {
                cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_DEBSEL);
            }
        }
    }
    return;
}

/*
================
arcade_bg_setup

camera and light for the choice in the single games
================
*/
static void arcade_bg_setup(void)
{
    StVector4 e;

    cameraSetPos(&pDefaultGC->camera, 0.745833f, 0.268729f, -6000.0381f);
    e.x = 0.0f;
    e.y = 0.0f;
    e.z = 0.0f;
    pDefaultGC->camera.rot = qtFromEuler(e);
    pDefaultGC->camera.viewangle = 0.6f;
    SetNLight(&pDefaultGC->light, 0, 0.37f, 0.57f, 0.7f);
    SetNLight(&pDefaultGC->light, 1, 0.37f, 0.57f, 0.7f);
    SetNLight(&pDefaultGC->light, 2, 0.37f, 0.57f, 0.7f);
    SetNLightCol(&pDefaultGC->light, 0, 0.5f, 0.5f, 0.5f);
    SetNLightCol(&pDefaultGC->light, 1, 0.5f, 0.5f, 0.5f);
    SetNLightCol(&pDefaultGC->light, 2, 0.5f, 0.5f, 0.5f);
    SetAmbient(&pDefaultGC->light, 0.2f, 0.2f, 0.2f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
}

/*
================
getMinColorNb

The first colour that can be chosen. The first four cars have no colour 0 here: it is theirs in the story.
================
*/
int getMinColorNb(int carId)
{
    if (carId >= GT_CONTENTS_CAR_IMP61 && carId <= GT_CONTENTS_CAR_MIMP59) {
        return 1;
    }
    return 0;
}

/*
================
Dram_init

a ring of coloured squares that shows the colours of a car
================
*/
void Dram_init(StDram *tDram)
{
    tDram->xx = 0;
    tDram->yy = 0;
    tDram->angle = 0;
    tDram->leng = 30;
    tDram->addCnt = 0;
    tDram->nxtAngle = 0;
    tDram->dramNum = 0;
    tDram->bdyClr = NULL;
}

/*
================
Dram_set

where the ring stands and which colours it has
================
*/
void Dram_set(StDram *tDram, int xx, int yy, int dramNum, StBdyClr *bdyClr)
{
    tDram->xx = xx;
    tDram->yy = yy;
    tDram->dramNum = dramNum;
    tDram->bdyClr = bdyClr;
}

/*
================
Dram_pad

Up and down turn the ring by one colour, in ten steps
================
*/
void Dram_pad(StDram *tDram)
{
    int range;

    range = 360.0f / tDram->dramNum;
    if (trg1 & SCE_PADLup) {
        tDram->nxtAngle -= range;
        tDram->addCnt = -(int) (range / 10.0f);
    } else if (trg1 & SCE_PADLdown) {
        tDram->nxtAngle += range;
        tDram->addCnt = range / 10.0f;
    }
    if (tDram->nxtAngle < 0) {
        tDram->nxtAngle += 360;
    } else {
        tDram->nxtAngle %= 360;
    }
}

/*
================
Dram_disp

Turns the ring a step further and draws its squares. Nothing calls it.
================
*/
void Dram_disp(StDram *tDram)
{
    int ii;
    float rag;
    float yy;
    float xx;
    int angleCnt;

    if (tDram->addCnt > 0) {
        if (abs(tDram->addCnt) > abs(tDram->nxtAngle - tDram->angle)) {
            tDram->addCnt = tDram->nxtAngle - tDram->angle;
        }
    } else if (abs(tDram->addCnt) > abs(tDram->angle - tDram->nxtAngle)) {
        tDram->addCnt = tDram->angle - tDram->nxtAngle;
    }
    tDram->angle += tDram->addCnt;
    if (tDram->angle < 0) {
        tDram->angle += 360;
    } else {
        tDram->angle %= 360;
    }
    angleCnt = 360.0f / tDram->dramNum;
    for (ii = 0; ii < tDram->dramNum; ii++) {
        rag = (ii * angleCnt + tDram->angle) * PI / 180.0f;
        xx = tDram->leng * cosf(rag);
        yy = tDram->leng * sinf(rag);
        Sprite_initEz(&tDram->Sprt_bdyClr[ii], -1, -1, 2);
        Sprite_setRect(&tDram->Sprt_bdyClr[ii], xx, yy, 16, 16);
        Sprite_setRGBA(&tDram->Sprt_bdyClr[ii], tDram->bdyClr[ii].rr, tDram->bdyClr[ii].gg, tDram->bdyClr[ii].bb, tDram->bdyClr[ii].aa);
        Sprite_setZ(&tDram->Sprt_bdyClr[ii], 400 - tDram->angle);
        Sprite_entry(&tDram->Sprt_bdyClr[ii]);
    }
}

/*
================
arcadeCarSel_init

the camera, everything outside the screen, and the cars of the game that was chosen
================
*/
void arcadeCarSel_init(void)
{
    int ii;

    tCamPos.x = 0.0f;
    tCamPos.y = -900.0f;
    tCamPos.z = 0.0f;
    ydir.x = 0.0f;
    ydir.y = 40.0f;
    ydir.z = 0.0f;
    ydir.w = 0.0f;
    tCamTarget.x = 0.0f;
    tCamTarget.y = 0.0f;
    tCamTarget.z = 0.0f;
    camLeng = -1100;
    CarSel_2P = 0;
    CarSel_2P_old = -1;
    CarSel_1P = 0;
    CarSel_1P_old = -1;
    bdyClrSel_1P = 0;
    bdyClrSel_1P_old = 0;
    CpuEntoryWait = 0;
    player1CarDisp_wait = 1;
    end_wait = 0;
    select_end = 0;
    aCarSelDisp_Mode = 0;
    Place_mode = 0;
    BtryHydrIcon_num = 0;
    player_nb = 0;
    aCarLv_mode = 0;
    isArcadeCar1Load = 0;
    isArcadeCar2Load = 0;
    CarReadChang_init(&tCarChang_1P);
    CarReadChang_init(&tCarChang_2P);
    tAkingBg_pos.ww = -256;
    tAking_pos.xx = 256;
    tPlayer_pos.xx = -400;
    tDrct_pos[0].xx = 256;
    tDrct_pos[1].xx = -288;
    tBattery_pos.xx = 256;
    tHtdr_pos.xx = -412;
    tTunLvIcon_pos.yy = 112;
    tTunLvPlt_pos.yy = -180;
    BtryHydrIcon_num = 0;
    switch (tTitleSaveGame.arcade_select_game) {
    case GT_RESOURCE_ARCADE_GAMEPLAY_HOP:
        Max_carSel_num = 13;
        for (ii = 0; ii < 13; ii++) {
            carSel_tbl[ii] = hopCarSel_tbl[ii];
        }
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_DANCE:
        Max_carSel_num = 10;
        for (ii = 0; ii < 10; ii++) {
            carSel_tbl[ii] = danceCarSel_tbl[ii];
        }
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_RADICAL:
        Max_carSel_num = 4;
        for (ii = 0; ii < 4; ii++) {
            carSel_tbl[ii] = radicalCarSel_tbl[ii];
        }
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_UNLIMITED:
        Max_carSel_num = 17;
        for (ii = 0; ii < 17; ii++) {
            carSel_tbl[ii] = unlimitedCarSel_tbl[ii];
        }
        break;
    }
    arcadeCarNameId = carSel_tbl[0];
    for (ii = 0; ii < 18; ii++) {
        carSelOkTbl[ii] = 1;
    }
    carLv_1P = 5;
    carLv_2P = 5;
    setArcadeGamePlayerParts(&tTitleSaveGame.arcade_tune_car1);
    setArcadeGamePlayerParts(&tTitleSaveGame.arcade_tune_car2);
    bdyClrSel_1P_old = bdyClrSel_1P = defaultCarColorTbl[carSel_tbl[CarSel_1P]][0];
    bdyClrSel_2P_old = bdyClrSel_2P = defaultCarColorTbl[carSel_tbl[CarSel_2P]][1];
    Dram_init(&tDram_1P);
    Dram_set(&tDram_1P, 180, -50, 12, bdyClr);
}

/*
================
arcadeCar1P_init

the first player's car: its name, and the plate for the level out of the screen
================
*/
void arcadeCar1P_init(void)
{
    aCarLv_mode = 0;
    arcadeCarNameId = carSel_tbl[CarSel_1P];
    tTunLvIcon_pos.yy = 112;
    tTunLvPlt_pos.yy = -180;
}

/*
================
arcadeCar1P_carRead

Starts to read the first car of the list
================
*/
void arcadeCar1P_carRead(void)
{
    int carSelID_1P;    // our name

    arcadeCar1P_init();
    arcadeCarNameId = carSel_tbl[CarSel_1P];
    carSelID_1P = carSel_tbl[CarSel_1P];
    getMinColorNb(carSelID_1P);
    tTitleSelect.car1 = GameTable_GetCarIDToCDImage(carSelID_1P);
    tTitleSaveGame.arcade_tune_car1.body_color = defaultCarColorTbl[carSelID_1P][0];
    tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(carSelID_1P, tTitleSaveGame.arcade_tune_car1.body_color);
    CarReadChang_set(&tCarChang_1P, tTitleSelect.car1_color, tTitleSelect.car1, 0);
    CarSel_1P_old = CarSel_1P;
    tOrder.sub_mode++;
}

/*
================
arcadeCar2P_init

The second car: the first of the list against another player. Against the computer it is drawn by lot, and so are its colour and its parts.
================
*/
void arcadeCar2P_init(void)
{
    int ii;
    int carSelID_2P;
    int car_id;
    int color_id;

    aCarLv_mode = 0;
    carSelID_2P = carSel_tbl[CarSel_2P];
    bdyClrSel_2P_old = bdyClrSel_2P = defaultCarColorTbl[carSelID_2P][1];
    tTitleSelect.car2 = GameTable_GetCarIDToCDImage(carSelID_2P);
    tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(carSelID_2P, bdyClrSel_2P);
    if (tTitleSaveGame.arcade_vs_mode == 0) {
        car_id = CalculateRandomCar(GameTable_GetCarCDImageToID(tTitleSelect.car1));
        color_id = CalculateRandomColor(car_id);
        for (ii = 0; ii < Max_carSel_num; ii++) {
            if (carSel_tbl[ii] == car_id) {
                CarSel_2P = ii;
            }
        }
        tTitleSelect.car2 = GameTable_GetCarIDToCDImage(carSel_tbl[CarSel_2P]);
        tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(carSel_tbl[CarSel_2P], color_id);
        bdyClrSel_2P = color_id;
        tTitleSaveGame.arcade_enemy = car_id;
        bdyClrSel_2P_old = tTitleSaveGame.arcade_tune_car2.body_color = color_id;
        setArcadeGameEnemyParts();
    }
    arcadeCarNameId = carSel_tbl[CarSel_2P];
}

/*
================
arcadePlace_in

Pushes the plates and icons in one after the other, then the player may choose. The arrows (tDrct_pos) move as well, but nothing draws them.
================
*/
void arcadePlace_in(void)
{
    switch (Place_mode) {
    case kAKINGBG_SET:
        tAkingBg_pos.ww += 20;
        if (tAkingBg_pos.ww > 512) {
            tAkingBg_pos.ww = 512;
            Place_mode = kAKINGPLATE_SET;
        }
        break;
    case kAKINGPLATE_SET:
        tAking_pos.xx -= 20;
        if (tAking_pos.xx < -256) {
            tAking_pos.xx = -256;
            Place_mode = kPLAYER_SET;
        }
        break;
    case kPLAYER_SET:
        tPlayer_pos.xx += 20;
        if (tPlayer_pos.xx > -236) {
            tPlayer_pos.xx = -236;
            Place_mode = kDRCT_SET;
        }
        break;
    case kDRCT_SET:
        tDrct_pos[0].xx -= 20;
        tDrct_pos[1].xx += 20;
        if (tDrct_pos[0].xx < -200) {
            tDrct_pos[0].xx = -200;
            tDrct_pos[1].xx = 200;
            Place_mode = kBATTERY_HTDR_SET;
        }
        break;
    case kBATTERY_HTDR_SET:
        tBattery_pos.xx -= 33;
        tHtdr_pos.xx += 30;
        if (tBattery_pos.xx < -100) {
            tBattery_pos.xx = -100;
            tHtdr_pos.xx = -100;
            Place_mode = kBATTERY_HTDR_ICON_SET;
        }
        break;
    case kBATTERY_HTDR_ICON_SET:
        BtryHydrIcon_num++;
        if (BtryHydrIcon_num >= 5) {
            Place_mode = kAKINGBG_SET;
            player1CarDisp_wait = 0;
            tOrder.sub_mode++;
        }
        break;
    }
}

/*
================
arcadePlace_P2toP1

The second player went back: his plate goes out and that of the first player comes in
================
*/
void arcadePlace_P2toP1(void)
{
    switch (Place_mode) {
    case kPLAYER_OUT:
        tPlayer_pos.xx -= 20;
        if (tPlayer_pos.xx < -400) {
            tPlayer_pos.xx = -400;
            Place_mode = kPLAYER_IN;
            player_nb = 0;
        }
        break;
    case kPLAYER_IN:
        tPlayer_pos.xx += 20;
        if (tPlayer_pos.xx > -236) {
            tPlayer_pos.xx = -236;
            Place_mode = kPLAYER_OUT;
            arcadeCar1P_init();
            tOrder.sub_mode = kARCADECARSEL1P;
        }
        break;
    }
}

/*
================
arcadePlace_midol

The first player has chosen: his plate goes out, that of the second player or of the computer comes in
================
*/
void arcadePlace_midol(void)
{
    switch (Place_mode) {
    case kPLAYER_OUT:
        tPlayer_pos.xx -= 20;
        if (tPlayer_pos.xx < -400) {
            tPlayer_pos.xx = -400;
            Place_mode = kPLAYER_IN;
            if (tTitleSaveGame.arcade_vs_mode != 1) {
                player_nb = 2;
            } else {
                player_nb = 1;
            }
        }
        break;
    case kPLAYER_IN:
        tPlayer_pos.xx += 20;
        if (tPlayer_pos.xx > -236) {
            tPlayer_pos.xx = -236;
            Place_mode = kPLAYER_OUT;
            tOrder.sub_mode++;
        }
        break;
    }
}

/*
================
setPlace_carLvIn

lets the plate for the level of the car in; endJmpLbl is the step that follows
================
*/
void setPlace_carLvIn(int endJmpLbl)
{
    endPlace_jmpLbl = endJmpLbl;
    tOrder.sub_mode = kPLACE_LVIN;
}

/*
================
arcadePlace_carLvIn

the arrows go out, then the plate with the level comes in from above and its icons from below
================
*/
void arcadePlace_carLvIn(void)
{
    switch (Place_mode) {
    case kDRCT_OUT:
        tDrct_pos[0].xx -= 20;
        tDrct_pos[1].xx += 20;
        if (tDrct_pos[1].xx > 288) {
            tDrct_pos[0].xx = 256;
            tDrct_pos[1].xx = -288;
            Place_mode = kTUNLV_IN;
        }
        break;
    case kTUNLV_IN:
        tTunLvPlt_pos.yy += 20;
        tTunLvIcon_pos.yy -= 20;
        if (tTunLvIcon_pos.yy < 0) {
            tTunLvIcon_pos.yy = 0;
            tTunLvPlt_pos.yy = -60;
            Place_mode = kDRCT_OUT;
            tOrder.sub_mode = endPlace_jmpLbl;
        }
        break;
    }
}

/*
================
setPlace_carLvOut

lets the plate for the level out; endJmpLbl is the step that follows
================
*/
void setPlace_carLvOut(int endJmpLbl)
{
    endPlace_jmpLbl = endJmpLbl;
    tOrder.sub_mode = kPLACE_LVOUT;
}

/*
================
arcadePlace_carLvOut

the plate with the level goes out, then the arrows come back
================
*/
void arcadePlace_carLvOut(void)
{
    switch (Place_mode) {
    case kTUNLV_OUT:
        tTunLvPlt_pos.yy -= 20;
        tTunLvIcon_pos.yy += 20;
        if (tTunLvIcon_pos.yy > 112) {
            tTunLvIcon_pos.yy = 112;
            tTunLvPlt_pos.yy = -180;
            Place_mode = kDRCT_IN;
        }
        break;
    case kDRCT_IN:
        tDrct_pos[0].xx += 20;
        tDrct_pos[1].xx -= 20;
        if (tDrct_pos[1].xx < 200) {
            tDrct_pos[0].xx = -288;
            tDrct_pos[1].xx = 288;
            Place_mode = kTUNLV_OUT;
            aCarLv_mode = 0;
            tOrder.sub_mode = endPlace_jmpLbl;
        }
        break;
    }
}

int gameJmpTbl[] = { kMD_ARCADE_HOP, kMD_ARCADE_DANCE, kMD_ARCADE_RADICAL, kMD_ARCADE_UNLIMITED };

/*
================
arcadeCarSel1P_pad

The first player chooses: left and right the car, up and down its colour. Every change has the car read again.
================
*/
void arcadeCarSel1P_pad(void)
{
    int carSelID_1P;

    if (tCarChang_1P.flag == 0) {
        CarSel_1P = Pad_selLR(trg1, CarSel_1P, 0, Max_carSel_num - 1);
        Dram_pad(&tDram_1P);
        if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
            PlaySndVOICE(0x3F01);
        }
        carSelID_1P = carSel_tbl[CarSel_1P];
        tTitleSaveGame.arcade_car = carSelID_1P;
        tTitleSelect.car1 = GameTable_GetCarIDToCDImage(carSelID_1P);
        if (CarSel_1P != CarSel_1P_old) {
            CarSel_1P_old = CarSel_1P;
            min_carClr1P = getMinColorNb(carSelID_1P);
            tTitleSaveGame.arcade_tune_car1.body_color = defaultCarColorTbl[carSelID_1P][0];
            tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(carSelID_1P, tTitleSaveGame.arcade_tune_car1.body_color);
            CarReadChang_set(&tCarChang_1P, tTitleSelect.car1_color, tTitleSelect.car1, 0);
            bdyClrSel_1P_old = bdyClrSel_1P = defaultCarColorTbl[carSelID_1P][0];
        } else {
            min_carClr1P = getMinColorNb(carSelID_1P);
            bdyClrSel_1P = Pad_selUD(trg1, bdyClrSel_1P, min_carClr1P, GameTable_GetCarColorMax(carSelID_1P) - 1);
            if (bdyClrSel_1P != bdyClrSel_1P_old) {
                setArcadeGamePlayerParts(&tTitleSaveGame.arcade_tune_car1);
                tTitleSaveGame.arcade_tune_car1.body_color = bdyClrSel_1P;
                tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(carSelID_1P, bdyClrSel_1P);
                CarReadChang_set(&tCarChang_1P, tTitleSelect.car1_color, tTitleSelect.car1, 0);
                bdyClrSel_1P_old = bdyClrSel_1P;
            } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
                PlaySndVOICE(0x3F00);
                select_end = 99;
                tOrder.sub_mode = kARCADECARSEL_END;
            } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
                if (carSelOkTbl[carSelID_1P] == 1) {
                    arcadeCar2P_init();
                    isArcadeCar1Load = 1;
                    PlaySndVOICE(0x3F00);
                    if (tTitleSaveGame.arcade_vs_mode == 1) {
                        aCarLv_mode = 1;
                        setPlace_carLvIn(kARCADECARLV1P);
                        return;
                    } else {
                        carSelEndJmp_lbl = gameJmpTbl[tTitleSaveGame.arcade_select_game];
                        tTitleSaveGame.game_after_return = kMD_ARCADE_RESULT;
                        tOrder.sub_mode = kPLACE_MIDOL;
                        aCarSelDisp_Mode = 1;
                    }
                } else {
                    carSel_err(-256, -112, 512, 200);
                    PlaySndVOICE(0x3F06);
                }
            }
        }
    }
}

/*
================
arcadeLvSel1P_pad

The level of the first player's car, 0 to 5. There is one only against another player.
================
*/
void arcadeLvSel1P_pad(void)
{
    if (tTitleSaveGame.arcade_vs_mode != 1) {
        carSelEndJmp_lbl = gameJmpTbl[tTitleSaveGame.arcade_select_game];
        tTitleSaveGame.game_after_return = kMD_ARCADE_RESULT;
        aCarLv_mode = 0;
        arcadeCar2P_init();
        tOrder.sub_mode = kPLACE_MIDOL;
        aCarSelDisp_Mode = 1;
        return;
    }
    carLv_1P = Pad_selLR(trg1, carLv_1P, 0, 5);
    if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
        PlaySndVOICE(0x3F01);
    } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        carSelEndJmp_lbl = gameJmpTbl[tTitleSaveGame.arcade_select_game];
        tTitleSaveGame.game_after_return = kMD_ARCADE_RESULT;
        arcadeCar2P_init();
        aCarSelDisp_Mode = 1;
        setPlace_carLvOut(kPLACE_MIDOL);
    } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        setPlace_carLvOut(kARCADECARSEL1P);
        PlaySndVOICE(0x3F00);
    }
}

/*
================
arcadeCarSel2P_pad

The second player chooses like the first one. The computer only shows its car for 90 frames.
================
*/
void arcadeCarSel2P_pad(void)
{
    int carSelID_2P;
    int max_body_color;

    if (tTitleSaveGame.arcade_vs_mode == 0) {
        carSelID_2P = carSel_tbl[CarSel_2P];
        tTitleSaveGame.arcade_enemy = carSelID_2P;
        tTitleSelect.car2 = GameTable_GetCarIDToCDImage(carSelID_2P);
        tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(carSelID_2P, bdyClrSel_2P);
        if (tCarChang_2P.flag == 0) {
            if (CarSel_2P != CarSel_2P_old) {
                CarSel_2P_old = CarSel_2P;
                CarReadChang_set(&tCarChang_2P, tTitleSelect.car2_color, tTitleSelect.car2, 1);
                bdyClrSel_2P_old = bdyClrSel_2P = min_carClr2P;
            } else if (CpuEntoryWait > 90) {
                isArcadeCar2Load = 1;
                tOrder.sub_mode = kARCADECARSEL_END;
            } else {
                CpuEntoryWait++;
            }
        }
    } else if (tTitleSaveGame.arcade_vs_mode == 1) {
        if (tCarChang_2P.flag == 0) {
            CarSel_2P = Pad_selLR(trg2, CarSel_2P, 0, Max_carSel_num - 1);
            if (trg2 & (SCE_PADLright | SCE_PADLleft)) {
                PlaySndVOICE(0x3F01);
            }
            carSelID_2P = carSel_tbl[CarSel_2P];
            tTitleSaveGame.arcade_enemy = carSelID_2P;
            if (CarSel_2P != CarSel_2P_old) {
                CarSel_2P_old = CarSel_2P;
                tTitleSelect.car2 = GameTable_GetCarIDToCDImage(carSelID_2P);
                tTitleSaveGame.arcade_tune_car2.body_color = defaultCarColorTbl[carSelID_2P][1];
                bdyClrSel_2P = defaultCarColorTbl[carSelID_2P][1];
                tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(carSelID_2P, defaultCarColorTbl[carSelID_2P][1]);
                CarReadChang_set(&tCarChang_2P, tTitleSelect.car2_color, tTitleSelect.car2, 1);
                bdyClrSel_2P_old = bdyClrSel_2P;
            } else {
                max_body_color = GameTable_GetCarColorMax(carSelID_2P);
                min_carClr2P = getMinColorNb(carSelID_2P);
                bdyClrSel_2P = Pad_selUD(trg2, bdyClrSel_2P, min_carClr2P, max_body_color - 1);
                if (bdyClrSel_2P != bdyClrSel_2P_old) {
                    setArcadeGamePlayerParts(&tTitleSaveGame.arcade_tune_car2);
                    tTitleSaveGame.arcade_tune_car2.body_color = bdyClrSel_2P;
                    tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(carSelID_2P, bdyClrSel_2P);
                    CarReadChang_set(&tCarChang_2P, tTitleSelect.car2_color, tTitleSelect.car2, 1);
                    bdyClrSel_2P_old = bdyClrSel_2P;
                } else if (trg2 & (SCE_PADRup | SCE_PADRleft)) {
                    isArcadeCar2Load = 1;
                    arcadeCar1P_init();
                    tOrder.sub_mode = kPLACE_P2TOP1;
                    aCarSelDisp_Mode = 0;
                    PlaySndVOICE(0x3F00);
                } else if (trg2 & (SCE_PADRright | SCE_PADRdown)) {
                    isArcadeCar2Load = 1;
                    if (carSelOkTbl[carSelID_2P] == 1) {
                        PlaySndVOICE(0x3F00);
                        aCarLv_mode = 1;
                        setPlace_carLvIn(kARCADECARLV2P);
                        return;
                    } else {
                        carSel_err(-256, 12, 512, 224);
                        PlaySndVOICE(0x3F06);
                    }
                }
            }
        }
    }
}

/*
================
arcadeLvSel2P_pad

the level of the second player's car
================
*/
void arcadeLvSel2P_pad(void)
{
    if (tTitleSaveGame.arcade_vs_mode != 1) {
        return;
    }
    carLv_2P = Pad_selLR(trg2, carLv_2P, 0, 5);
    if (trg2 & (SCE_PADLright | SCE_PADLleft)) {
        PlaySndVOICE(0x3F01);
    } else if (trg2 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        setPlace_carLvOut(kARCADECARSEL_END);
    } else if (trg2 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F00);
        setPlace_carLvOut(kARCADECARSEL2P);
    }
}

/*
================
arcadeCarSel_end

back to the menu before, or on to the game
================
*/
void arcadeCarSel_end(void)
{
    if (select_end == 99) {
        tTitleSaveGame.from_mode = kMD_ARCADE_CARSEL;
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_PLAYSEL);
    } else {
        setFadeOutToLoading(carSelEndJmp_lbl);
    }
}

/*
================
arcadeCarSel1P_disp

the first player's car and the name of its team
================
*/
void arcadeCarSel1P_disp(void)
{
    StSprite *ptSprit;

    CarReadChang_treatment(&tCarChang_1P, &tTitleSaveGame.arcade_tune_car1);
    if (tCarChang_1P.ptNbSG_disp->progress != 0 && player1CarDisp_wait == 0) {
        SG_draw(tCarChang_1P.ptSG_disp, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
    if (tCarChang_1P.flag == 5) {
        arcadeCarNameId = carSel_tbl[CarSel_1P];
    }
    if (aCarLv_mode == 1) {
        arcadeTunLv_disp(carLv_1P);
    }
    Fix_selFont(128, 1);
    Fix_printRight(50, 45, GameTable_GetTeamName1(arcadeCarNameId));
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, 50, 50, -strlen(GameTable_GetTeamName1(arcadeCarNameId)) * 16, 8);
    Sprite_setRGBA(ptSprit, 128, 0, 0, 255);
    Sprite_setAlpha4(ptSprit, 128, 32, 64, 32);
    Sprite_setZ(ptSprit, 0x493E0);
    Sprite_entry(ptSprit);
}

/*
================
arcadeCarSel2P_disp

the second player's car and the name of its team
================
*/
void arcadeCarSel2P_disp(void)
{
    StSprite *ptSprit;

    CarReadChang_treatment(&tCarChang_2P, &tTitleSaveGame.arcade_tune_car2);
    if (tCarChang_2P.ptNbSG_disp->progress != 0) {
        SG_draw(tCarChang_2P.ptSG_disp, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
    if (aCarLv_mode == 1) {
        arcadeTunLv_disp(carLv_2P);
    }
    if (tCarChang_2P.flag == 5) {
        arcadeCarNameId = carSel_tbl[CarSel_2P];
    }
    Fix_selFont(128, 1);
    Fix_printRight(50, 45, GameTable_GetTeamName2(arcadeCarNameId));
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, 50, 50, -strlen(GameTable_GetTeamName2(arcadeCarNameId)) * 16, 8);
    Sprite_setRGBA(ptSprit, 128, 0, 0, 255);
    Sprite_setAlpha4(ptSprit, 128, 32, 64, 32);
    Sprite_setZ(ptSprit, 0x493E0);
    Sprite_entry(ptSprit);
}

/*
================
arcadeTunLv_disp

the plate for the level and five icons, of which level are lit
================
*/
void arcadeTunLv_disp(int level)
{
    int ii;
    int nb;
    StSprite *ptSprit;

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tTunLvPlate.pic_group, tTunLvPlate.pic, 1);
    Sprite_setUV(ptSprit, tTunLvPlate.xx, tTunLvPlate.yy, tTunLvPlate.xx + tTunLvPlate.ww, tTunLvPlate.yy + tTunLvPlate.hh);
    Sprite_setRect(ptSprit, tTunLvPlt_pos.xx, tTunLvPlt_pos.yy, tTunLvPlt_pos.ww, tTunLvPlt_pos.hh);
    Sprite_setZ(ptSprit, 0x4BAF0);
    Sprite_entry(ptSprit);
    for (ii = 0; ii < 5; ii++) {
        if (ii < level) {
            nb = 1;
        } else {
            nb = 0;
        }
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tTunLvIcon[nb].pic_group, tTunLvIcon[nb].pic, 1);
        Sprite_setUV(ptSprit, tTunLvIcon[nb].xx, tTunLvIcon[nb].yy, tTunLvIcon[nb].xx + tTunLvIcon[nb].ww, tTunLvIcon[nb].yy + tTunLvIcon[nb].hh);
        Sprite_setRect(ptSprit, tTunLvIcon_pos.xx + ii * tTunLvIcon_pos.ww, tTunLvIcon_pos.yy, tTunLvIcon_pos.ww, tTunLvIcon_pos.hh);
        Sprite_setZ(ptSprit, 0x4BAF0);
        Sprite_entry(ptSprit);
    }
}

/*
================
arcadeCarSel_disp

Draws the choice: the camera goes round the car, and the plates lie over it
================
*/
void arcadeCarSel_disp(void)
{
    int ii;
    StSprite *ptSprit;
    int xx;
    int car_id;
    int btLv;
    int hdrLv;
    int nb;
    float rag;

    (*arcadeCarSelDisp_JmpTbl[aCarSelDisp_Mode])();
    angle++;
    rag = angle * PI / 180.0f;
    tCamPos.x = camLeng * sinf(rag);
    tCamPos.y = -390.0f;
    tCamPos.z = camLeng * cosf(rag);
    cameraToTarget(&pDefaultGC->camera, tCamPos, tCamTarget, ydir);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, -1, -1, 2);
    Sprite_setRect(ptSprit, tAkingBg_pos.xx, tAkingBg_pos.yy, tAkingBg_pos.ww, tAkingBg_pos.hh);
    Sprite_setRGBA(ptSprit, 63, 82, 172, 255);
    Sprite_setAlpha4(ptSprit, 255, 64, 128, 32);
    Sprite_setZ(ptSprit, 310000);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAkingPlate.pic_group, tAkingPlate.pic, 1);
    Sprite_setUV(ptSprit, tAkingPlate.xx, tAkingPlate.yy, tAkingPlate.xx + tAkingPlate.ww, tAkingPlate.yy + tAkingPlate.hh);
    Sprite_setRect(ptSprit, tAking_pos.xx, tAking_pos.yy, tAking_pos.ww, tAking_pos.hh);
    Sprite_setZ(ptSprit, 310010);
    Sprite_entry(ptSprit);

    if (player_nb == 2) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tPlayerNb[player_nb].pic_group, tPlayerNb[player_nb].pic, 1);
        Sprite_setUV(ptSprit, tPlayerNb[player_nb].xx, tPlayerNb[player_nb].yy, tPlayerNb[player_nb].xx + tPlayerNb[player_nb].ww,
                tPlayerNb[player_nb].yy + tPlayerNb[player_nb].hh);
        Sprite_setRect(ptSprit, tPlayer_pos.xx + 10, tPlayer_pos.yy, tPlayerNb[player_nb].ww, tPlayerNb[player_nb].hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);
    } else {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tPlayerPlate.pic_group, tPlayerPlate.pic, 1);
        Sprite_setUV(ptSprit, tPlayerPlate.xx, tPlayerPlate.yy, tPlayerPlate.xx + tPlayerPlate.ww, tPlayerPlate.yy + tPlayerPlate.hh);
        Sprite_setRect(ptSprit, tPlayer_pos.xx, tPlayer_pos.yy, tPlayer_pos.ww, tPlayer_pos.hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);

        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tPlayerNb[player_nb].pic_group, tPlayerNb[player_nb].pic, 1);
        Sprite_setUV(ptSprit, tPlayerNb[player_nb].xx, tPlayerNb[player_nb].yy, tPlayerNb[player_nb].xx + tPlayerNb[player_nb].ww,
                tPlayerNb[player_nb].yy + tPlayerNb[player_nb].hh);
        xx = tPlayer_pos.xx + tPlayerPlate.ww;
        Sprite_setRect(ptSprit, xx, tPlayer_pos.yy, tPlayerNb[player_nb].ww, tPlayerNb[player_nb].hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tBatteryPlate.pic_group, tBatteryPlate.pic, 1);
    Sprite_setUV(ptSprit, tBatteryPlate.xx, tBatteryPlate.yy, tBatteryPlate.xx + tBatteryPlate.ww, tBatteryPlate.yy + tBatteryPlate.hh);
    Sprite_setRect(ptSprit, tBattery_pos.xx, tBattery_pos.yy, tBattery_pos.ww, tBattery_pos.hh);
    Sprite_setZ(ptSprit, 310000);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tHydrPlate.pic_group, tHydrPlate.pic, 1);
    Sprite_setUV(ptSprit, tHydrPlate.xx, tHydrPlate.yy, tHydrPlate.xx + tHydrPlate.ww, tHydrPlate.yy + tHydrPlate.hh);
    Sprite_setRect(ptSprit, tHtdr_pos.xx, tHtdr_pos.yy, tHtdr_pos.ww, tHtdr_pos.hh);
    Sprite_setZ(ptSprit, 310000);
    Sprite_entry(ptSprit);

    if (aCarSelDisp_Mode == 0) {
        car_id = carSel_tbl[CarSel_1P];
    } else {
        car_id = carSel_tbl[CarSel_2P];
    }
    btLv = carLevel[car_id][0];
    hdrLv = carLevel[car_id][1];
    for (ii = 0; ii < BtryHydrIcon_num; ii++) {
        if (ii < btLv) {
            nb = 1;
        } else {
            nb = 0;
        }
        xx = 30 + ii * tBatteryIcon[nb].ww;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tBatteryIcon[nb].pic_group, tBatteryIcon[nb].pic, 1);
        Sprite_setUV(ptSprit, tBatteryIcon[nb].xx, tBatteryIcon[nb].yy, tBatteryIcon[nb].xx + tBatteryIcon[nb].ww,
                tBatteryIcon[nb].yy + tBatteryIcon[nb].hh);
        Sprite_setRect(ptSprit, xx, 60, tBatteryIcon[nb].ww, tBatteryIcon[nb].hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);
    }
    for (ii = 0; ii < BtryHydrIcon_num; ii++) {
        if (ii < hdrLv) {
            nb = 1;
        } else {
            nb = 0;
        }
        xx = 30 + ii * tHydrIcon[nb].ww;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tHydrIcon[nb].pic_group, tHydrIcon[nb].pic, 1);
        Sprite_setUV(ptSprit, tHydrIcon[nb].xx, tHydrIcon[nb].yy, tHydrIcon[nb].xx + tHydrIcon[nb].ww, tHydrIcon[nb].yy + tHydrIcon[nb].hh);
        Sprite_setRect(ptSprit, xx, 76, tHydrIcon[nb].ww, tHydrIcon[nb].hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, 64, 1, 1);
    Sprite_setUV(ptSprit, 0, 0, 511, 383);
    Sprite_setRGBA(ptSprit, 64, 64, 64, 64);
    Sprite_setRect(ptSprit, -256, -112, 512, 448);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    help_put("Left,Right -> Car Select", "Decision", NULL);
    Fix_selFont(128, 0);
}

/*
================
arcade_carSel_exit

Makes the cars that were chosen the cars of the game: the one that was read last goes on being used, with its parts fitted
================
*/
void arcade_carSel_exit(void)
{
    int nb;

    isArcadeCar1Load = 1;
    Image_deleteGroup(64);
    if (isArcadeCar1Load) {
        nb = tCarChang_1P.swNb;
        SG_destroy(&tCarChang_1P.tSG_read[nb]);
        Image_deleteGroup(switchImageGroup[0][nb]);
        memcpy(&tNbSG_Car, &tCarChang_1P.tNbReadSg[nb], sizeof(tNbSG_Car));
        Car1_ObjCreate(&tNbSG_Car, &tSG_Car, 21, &tTitleSaveGame.arcade_tune_car1);
        nonReLoadCarToLoadingMode(0);
    }
    if (isArcadeCar2Load) {
        nb = tCarChang_2P.swNb;
        SG_destroy(&tCarChang_2P.tSG_read[nb]);
        Image_deleteGroup(switchImageGroup[1][nb]);
        memcpy(&tNbSG_Car2, &tCarChang_2P.tNbReadSg[nb], sizeof(tNbSG_Car2));
        nbReadSg_create(&tNbSG_Car2, &tSG_Car2, 22);
        SG_createShadowmap(&tSG_Car2, 1);
        setCustomCar(&tSG_Car2, &tTitleSaveGame.arcade_tune_car2, GameTable_GetCarCDImageToID(tTitleSelect.car2));
        CarsCondition2P_init(&tSG_Car2);
        PlayerSgLoadEndSet(1);
        nonReLoadCarToLoadingMode(1);
    }
    if (carSelEndJmp_lbl == kMD_DEBSEL) {
        ArcadePlayerCarSG_destroy();
    } else if (tTitleSaveGame.arcade_vs_mode == 1) {
        setArcadeVs2pGame(carLv_1P, carLv_2P);
    } else {
        setArcadeVsComGame();
    }
}

/*
================
arcade_carSel_mode

the choice of the cars for the single games
================
*/
void arcade_carSel_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    GameTitle_Arcade_reset();
    ArcadePlayerCarSG_destroy();
    arcade_bg_setup();
    setArcadeFirstGameData();
    arcadeCarSel_init();
    Image_addPackedMPic(kFN_MPIC_ARCADE_P64, 64, 0, 0);
    OpenPlayWaitSndBGM(0x3F03);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 8000.0f);
        CmnSprt_frame_init();
        (*arcadeCarSel_JmpTbl[tOrder.sub_mode])();
        FS_eventCall();
        Event();
        arcadeCarSel_disp();
        GC_frameEnd(pDefaultGC);
    }
    arcade_carSel_exit();
    PauseSndBGM();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
golden_bg_setup

camera and light for the choice in the story
================
*/
static void golden_bg_setup(void)
{
    cameraSetPos(&pDefaultGC->camera, -379.0889f, -524.0617f, -1350.4933f);
    pDefaultGC->camera.rot.x = -0.168979f;
    pDefaultGC->camera.rot.y = 0.076435f;
    pDefaultGC->camera.rot.z = 0.008214f;
    pDefaultGC->camera.rot.w = 0.982569f;
    pDefaultGC->camera.viewangle = 0.5f;
    SetNLight(&pDefaultGC->light, 0, -0.722f, 1.03f, 0.2f);
    SetNLight(&pDefaultGC->light, 1, -0.722f, 1.03f, 0.2f);
    SetNLight(&pDefaultGC->light, 2, -0.722f, 1.03f, 0.2f);
    SetNLightCol(&pDefaultGC->light, 0, 0.4f, 0.4f, 0.4f);
    SetNLightCol(&pDefaultGC->light, 1, 0.4f, 0.4f, 0.4f);
    SetNLightCol(&pDefaultGC->light, 2, 0.4f, 0.4f, 0.4f);
    SetAmbient(&pDefaultGC->light, 0.3f, 0.3f, 0.3f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
}

/*
================
goldenCarSel_init

Three cars to choose from, and a fourth one when the story has been finished once
================
*/
void goldenCarSel_init(void)
{
    CarSel_1P = 0;
    CarSel_1P_old = -1;
    tDirction1.left_x = 4;
    tDirction1.right_x = 216;
    CarReadChang_init(&tCarChang_1P);
    GameTitle_Scenario_reset();
    param_old = -1;
    param_new = -1;
    pram_new_fade = 0;
    pram_old_fade = 0;
    glcarsel_fade = 100;
    IsBuyPlate = 0;
    if (tTitleSaveGame.golden_clear == 0) {
        MaxCarNum = 3;
    } else {
        MaxCarNum = 4;
    }
    SpritePlateScroll_init(&tScrl_in);
    SpritePlateScroll_init(&tScrl_out);
    SpritePlateScroll_set(&tScrl_in, tCarNamePlate[0].pic_group, tCarNamePlate[0].pic, tCarNamePlate[0].xx, tCarNamePlate[0].yy, tCarNamePlate[0].ww,
            tCarNamePlate[0].hh, tCarNamePlt_pos.xx, tCarNamePlt_pos.yy, 0);
}

/*
================
goldenCarSel_pad

Left and right choose the car: it is read, its name scrolls in and the values of the one before fade out
================
*/
void goldenCarSel_pad(void)
{
    int scrl_in;
    int scrl_out;

    tDirction1.left_x = 4;
    tDirction1.right_x = 216;
    tDirction1.yy = 68;
    tGlDrct_pos[0].xx = -18;
    tGlDrct_pos[1].xx = 195;
    if (snap_shot() == 0) {
        if (tCarChang_1P.flag == 0) {
            CarSel_1P = Pad_sel(trg1, SCE_PADLright, SCE_PADLleft, CarSel_1P);
            if (CarSel_1P < 0) {
                CarSel_1P = MaxCarNum - 1;
            } else if (CarSel_1P > MaxCarNum - 1) {
                CarSel_1P = 0;
            }
            if (CarSel_1P != CarSel_1P_old) {
                tTitleSelect.car1 = GameTable_GetCarIDToCDImage(CarSel_1P);
                tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(CarSel_1P, 0);
                CarReadChang_set(&tCarChang_1P, tTitleSelect.car1_color, tTitleSelect.car1, 0);
                param_old = CarSel_1P_old;
                param_new = CarSel_1P;
                pram_old_fade = 128;
                pram_new_fade = 0;
                if (trg1 & SCE_PADLleft) {
                    tGlDrct_pos[0].xx = -23;
                    PlaySndVOICE(0x3F01);
                    scrl_in = CarSel_1P;
                    scrl_out = scrl_in + 1;
                    if (scrl_out > MaxCarNum - 1) {
                        scrl_out = 0;
                    }
                    SpritePlateScroll_set(&tScrl_in, tCarNamePlate[scrl_in].pic_group, tCarNamePlate[scrl_in].pic, tCarNamePlate[scrl_in].xx,
                            tCarNamePlate[scrl_in].yy, tCarNamePlate[scrl_in].ww, tCarNamePlate[scrl_in].hh, tCarNamePlt_pos.xx, tCarNamePlt_pos.yy,
                            2);
                    SpritePlateScroll_set(&tScrl_out, tCarNamePlate[scrl_out].pic_group, tCarNamePlate[scrl_out].pic, tCarNamePlate[scrl_out].xx,
                            tCarNamePlate[scrl_out].yy, tCarNamePlate[scrl_out].ww, tCarNamePlate[scrl_out].hh, tCarNamePlt_pos.xx,
                            tCarNamePlt_pos.yy, 1);
                } else if (trg1 & SCE_PADLright) {
                    tGlDrct_pos[1].xx = 200;
                    PlaySndVOICE(0x3F01);
                    scrl_in = CarSel_1P;
                    scrl_out = scrl_in - 1;
                    if (scrl_out < 0) {
                        scrl_out = MaxCarNum - 1;
                    }
                    SpritePlateScroll_set(&tScrl_in, tCarNamePlate[scrl_in].pic_group, tCarNamePlate[scrl_in].pic, tCarNamePlate[scrl_in].xx,
                            tCarNamePlate[scrl_in].yy, tCarNamePlate[scrl_in].ww, tCarNamePlate[scrl_in].hh, 0, 45, 0);
                    SpritePlateScroll_set(&tScrl_out, tCarNamePlate[scrl_out].pic_group, tCarNamePlate[scrl_out].pic, tCarNamePlate[scrl_out].xx,
                            tCarNamePlate[scrl_out].yy, tCarNamePlate[scrl_out].ww, tCarNamePlate[scrl_out].hh, 0, 45, 3);
                }
                CarSel_1P_old = CarSel_1P;
            } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
                PlaySndVOICE(0x3F00);
                IsBuyPlate = 1;
                tDirction1.left_x = 520;
                tDirction1.right_x = 520;
                tOrder.sub_mode++;
            }
        }
    }
}

int glCarSelWait = 0;

/*
================
goldenCarEntry_pad

"Buy it?" The button for right or down says yes, and the player goes on to his name when the plate has faded
================
*/
void goldenCarEntry_pad(void)
{
    switch (glCarSelWait) {
    case 0:
        if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            PlaySndVOICE(0x3F00);
            glcarsel_fade = 148;
            IsBuyPlate = 2;
            tTitleSaveGame.car_type = CarSel_1P;
            glCarSelWait++;
        } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
            PlaySndVOICE(0x3F00);
            IsBuyPlate = 0;
            tOrder.sub_mode--;
        }
        break;
    case 1:
        if (glcarsel_fade <= 64) {
            glCarSelWait = 0;
            nonReLoadCarToLoadingMode(0);
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_NAMEENTRY);
        }
        break;
    }
}

float carRot_y = 0.0f;

/*
================
goldenCarSel_disp

Draws the choice in the story: the car turns, its name and its values stand beside it
================
*/
void goldenCarSel_disp(void)
{
    StSprite *ptSprit;
    int ii;

    CarReadChang_treatment(&tCarChang_1P, &tTitleSaveGame.tune_status);
    if (tCarChang_1P.disp_mode == 1) {
        carRot_y += 0.01f;
        if (carRot_y > PI) {
            carRot_y -= PI * 2.0f;
        }
        SetYAngleOfCarobj(&tCarCon_1P, carRot_y);
        CarsCondition1P_ex();
        SG_draw(tCarChang_1P.ptSG_disp, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        CustomTire_disp(&tCtmTire_1P);
    }
    SpritePlateScroll_Treatment(&tScrl_in);
    SpritePlateScroll_Treatment(&tScrl_out);

    if (IsBuyPlate) {
        if (IsBuyPlate == 2) {
            glcarsel_fade -= 3;
            if (glcarsel_fade < 64) {
                glcarsel_fade = 64;
            }
        }
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tBuyPlate[1].pic_group, tBuyPlate[1].pic, 2);
        Sprite_setUV(ptSprit, tBuyPlate[1].xx, tBuyPlate[1].yy, tBuyPlate[1].xx + tBuyPlate[1].ww, tBuyPlate[1].yy + tBuyPlate[1].hh);
        Sprite_setRect(ptSprit, tBuy_pos.xx, tBuy_pos.yy, tBuy_pos.ww, tBuy_pos.hh);
        Sprite_setZ(ptSprit, 311000);
        Sprite_setAlpha(ptSprit, glcarsel_fade);
        Sprite_entryZSort(ptSprit);

        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tBuyPlate[0].pic_group, tBuyPlate[0].pic, 1);
        Sprite_setUV(ptSprit, tBuyPlate[0].xx, tBuyPlate[0].yy, tBuyPlate[0].xx + tBuyPlate[0].ww, tBuyPlate[0].yy + tBuyPlate[0].hh);
        Sprite_setRect(ptSprit, tBuy_pos.xx, tBuy_pos.yy, tBuy_pos.ww, tBuy_pos.hh);
        Sprite_setZ(ptSprit, 311000);
        Sprite_entryZSort(ptSprit);
    }

    if (pram_old_fade == 0) {
        pram_new_fade += 5;
        if (pram_new_fade > 128) {
            pram_new_fade = 128;
        }
    } else {
        pram_old_fade -= 5;
        if (pram_old_fade < 0) {
            pram_old_fade = 0;
        }
    }
    if (param_new != -1) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tCarParam[param_new].pic_group, tCarParam[param_new].pic, 1);
        Sprite_setUV(ptSprit, tCarParam[param_new].xx, tCarParam[param_new].yy, tCarParam[param_new].xx + tCarParam[param_new].ww,
                tCarParam[param_new].yy + tCarParam[param_new].hh);
        Sprite_setRect(ptSprit, tCarParam_pos.xx, tCarParam_pos.yy, tCarParam_pos.ww, tCarParam_pos.hh);
        Sprite_setRGBA(ptSprit, pram_new_fade, pram_new_fade, pram_new_fade, pram_new_fade);
        Sprite_setZ(ptSprit, 310000 + pram_new_fade);
        Sprite_entry(ptSprit);
    }
    if (pram_old_fade != 0 && param_old != -1) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tCarParam[param_old].pic_group, tCarParam[param_old].pic, 1);
        Sprite_setUV(ptSprit, tCarParam[param_old].xx, tCarParam[param_old].yy, tCarParam[param_old].xx + tCarParam[param_old].ww,
                tCarParam[param_old].yy + tCarParam[param_old].hh);
        Sprite_setRect(ptSprit, tCarParam_pos.xx, tCarParam_pos.yy, tCarParam_pos.ww, tCarParam_pos.hh);
        Sprite_setRGBA(ptSprit, pram_old_fade, pram_old_fade, pram_old_fade, pram_old_fade);
        Sprite_setZ(ptSprit, 310000 + pram_old_fade);
        Sprite_entry(ptSprit);
    }

    for (ii = 0; ii < 2; ii++) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tGlDrctPlate[ii].pic_group, tGlDrctPlate[ii].pic, 1);
        Sprite_setUV(ptSprit, tGlDrctPlate[ii].xx, tGlDrctPlate[ii].yy, tGlDrctPlate[ii].xx + tGlDrctPlate[ii].ww,
                tGlDrctPlate[ii].yy + tGlDrctPlate[ii].hh);
        Sprite_setRect(ptSprit, tGlDrct_pos[ii].xx, tGlDrct_pos[ii].yy, tGlDrct_pos[ii].ww, tGlDrct_pos[ii].hh);
        Sprite_setZ(ptSprit, 310100);
        Sprite_entry(ptSprit);
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tGldnCarSelPlate.pic_group, tGldnCarSelPlate.pic, 1);
    Sprite_setUV(ptSprit, tGldnCarSelPlate.xx, tGldnCarSelPlate.yy, tGldnCarSelPlate.xx + tGldnCarSelPlate.ww,
            tGldnCarSelPlate.yy + tGldnCarSelPlate.hh);
    Sprite_setRect(ptSprit, tGldnCarSel_pos.xx, tGldnCarSel_pos.yy, tGldnCarSel_pos.ww, tGldnCarSel_pos.hh);
    Sprite_setZ(ptSprit, 100);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tGldnCarSel_bg.pic_group, tGldnCarSel_bg.pic, 1);
    Sprite_setUV(ptSprit, tGldnCarSel_bg.xx, tGldnCarSel_bg.yy, tGldnCarSel_bg.xx + tGldnCarSel_bg.ww, tGldnCarSel_bg.yy + tGldnCarSel_bg.hh);
    Sprite_setRect(ptSprit, tGCarSelBg_pos.xx, tGCarSelBg_pos.yy, tGCarSelBg_pos.ww, tGCarSelBg_pos.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);
    help_put("Left,Right -> Car Select", "Decision", NULL);
}

/*
================
golden_carSel_exit

the car that was chosen becomes the player's, with its wheels
================
*/
void golden_carSel_exit(void)
{
    int nb;

    Image_deleteGroup(64);
    nb = tCarChang_1P.swNb;
    SG_destroy(&tCarChang_1P.tSG_read[nb]);
    Image_deleteGroup(switchImageGroup[0][nb]);
    memcpy(&tNbSG_Car, &tCarChang_1P.tNbReadSg[nb], sizeof(tNbSG_Car));
    CustomTire_reCreate(&tCtmTire_1P);
    Car1_ObjCreate(&tNbSG_Car, &tSG_Car, 21, &tTitleSaveGame.tune_status);
    CustomTire_reDef(&tCtmTire_1P, &tSG_Car);
}

/*
================
golden_carSel_mode

the choice of the first car in the story
================
*/
void golden_carSel_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Player2SG_destroy();
    Player1SG_destroy();
    Image_addPackedMPic(kFN_MPIC_GLCARSEL_P64, 64, 0, 0);
    golden_bg_setup();
    goldenCarSel_init();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    OpenPlayWaitSndBGM(0x3F03);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 2000.0f);
        CmnSprt_frame_init();
        (*goldenCarSel_JmpTbl[tOrder.sub_mode])();
        FS_eventCall();
        Event();
        goldenCarSel_disp();
        GC_frameEnd(pDefaultGC);
    }
    PauseSndBGM();
    golden_carSel_exit();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
SpritePlateScroll_init

a picture that scrolls in or out of a frame of its own size
================
*/
void SpritePlateScroll_init(StSprtScroll *ptScrl)
{
    ptScrl->grp = -1;
    ptScrl->tex = -1;
    ptScrl->su = 0;
    ptScrl->sv = 0;
    ptScrl->eu = 0;
    ptScrl->ev = 0;
    ptScrl->xx = 0;
    ptScrl->yy = 0;
    ptScrl->ww = 0;
    ptScrl->hh = 0;
    ptScrl->flag = 0;
}

/*
================
SpritePlateScroll_set

Starts the scrolling. scrl_type: 0 in from the right, 1 out to the right, 2 in from the left, 3 out to the left; su, sv, ww and hh are its place in
the texture
================
*/
void SpritePlateScroll_set(StSprtScroll *ptScrl, int grp, int tex, int su, int sv, int ww, int hh, int xx, int yy, int scrl_type)
{
    ptScrl->grp = grp;
    ptScrl->tex = tex;
    ptScrl->su = su;
    ptScrl->sv = sv;
    ptScrl->eu = su + ww;
    ptScrl->ev = sv + hh;
    ptScrl->xx = xx;
    ptScrl->yy = yy;
    ptScrl->ww = ww;
    ptScrl->hh = hh;
    ptScrl->scrl_type = scrl_type;
    ptScrl->flag = 1;
    switch (scrl_type) {
    case 0:
        ptScrl->eu = ptScrl->su;
        break;
    case 1:
        break;
    case 2:
        ptScrl->su = ptScrl->eu;
        break;
    case 3:
        break;
    }
}

/*
================
SpritePlateScroll_Treatment

Scrolls by 3 pixels and draws the part that can be seen. A picture that is out is no longer drawn.
================
*/
void SpritePlateScroll_Treatment(StSprtScroll *scrl)
{
    StSprite *ptSprit;
    int xxx;
    int yyy;
    int size_ww;
    int size_hh;

    xxx = yyy = size_ww = size_hh = 0;
    if (scrl->flag != 0) {
        switch (scrl->scrl_type) {
        case 0:
            scrl->eu += 3;
            if (scrl->eu - scrl->su > scrl->ww) {
                scrl->eu = scrl->su + scrl->ww;
                scrl->flag = 2;
            }
            size_ww = scrl->eu - scrl->su;
            size_hh = scrl->ev - scrl->sv;
            xxx = scrl->xx + scrl->ww - size_ww;
            yyy = scrl->yy;
            break;
        case 1:
            scrl->eu -= 3;
            if (scrl->eu < scrl->su) {
                scrl->eu = scrl->su;
                scrl->flag = 0;
            }
            size_ww = scrl->eu - scrl->su;
            size_hh = scrl->ev - scrl->sv;
            xxx = scrl->xx + scrl->ww - size_ww;
            yyy = scrl->yy;
            break;
        case 2:
            scrl->su -= 3;
            if (scrl->eu - scrl->su > scrl->ww) {
                scrl->su = scrl->eu - scrl->ww;
                scrl->flag = 2;
            }
            size_ww = scrl->eu - scrl->su;
            size_hh = scrl->ev - scrl->sv;
            xxx = scrl->xx;
            yyy = scrl->yy;
            break;
        case 3:
            scrl->su += 3;
            if (scrl->su > scrl->eu) {
                scrl->su = scrl->eu;
                scrl->flag = 0;
            }
            size_ww = scrl->eu - scrl->su;
            size_hh = scrl->ev - scrl->sv;
            xxx = scrl->xx;
            yyy = scrl->yy;
            break;
        }
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, scrl->grp, scrl->tex, 1);
        Sprite_setUV(ptSprit, scrl->su, scrl->sv, scrl->eu, scrl->ev);
        Sprite_setRect(ptSprit, xxx, yyy, size_ww, size_hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);
    }
}

/*
================
carSel_err

A red flash over a part of the screen: this car can't be chosen
================
*/
void carSel_err(int xx, int yy, int ww, int hh)
{
    StEvSpetErr *eve;

    eve = (StEvSpetErr *) Event_request(sizeof(StEvSpetErr), Ev_carSel_err, 0x8000);
    eve->xx = xx;
    eve->yy = yy;
    eve->ww = ww;
    eve->hh = hh;
    eve->alpha = 128;
}

/*
================
Ev_carSel_err

the event that draws the flash until it has faded
================
*/
void Ev_carSel_err(StEvSpetErr *sptErr)
{
    Sprite_initEz(&sptErr->sprt, -1, -1, 2);
    Sprite_setRect(&sptErr->sprt, sptErr->xx, sptErr->yy, sptErr->ww, sptErr->hh);
    Sprite_setRGBA(&sptErr->sprt, 255, 0, 0, 255);
    Sprite_setAlpha(&sptErr->sprt, sptErr->alpha);
    Sprite_setZ(&sptErr->sprt, 0x4BAF0);
    Sprite_entryZSort(&sptErr->sprt);
    sptErr->alpha -= 2;
    if (sptErr->alpha == 32) {
        sptErr->eve.flag = 0;
    }
}

/*
================
CarReadChang_init

Two places for a car: one is shown while the other is read
================
*/
void CarReadChang_init(StCarChang *pCarChg)
{
    nbReadSg_init(&pCarChg->tNbReadSg[0]);
    nbReadSg_init(&pCarChg->tNbReadSg[1]);
    pCarChg->ptNbSG_disp = &pCarChg->tNbReadSg[0];
    pCarChg->player = 0;
    pCarChg->flag = 0;
    pCarChg->swNb = 0;
    pCarChg->pic_group = 0;
    pCarChg->disp_mode = 0;
}

/*
================
CarReadChang_set

Starts to read another car into the place that isn't shown; p64_id are its pictures, bin_id its model
================
*/
void CarReadChang_set(StCarChang *pCarChg, int p64_id, int bin_id, int player)
{
    int nb;    // our name

    pCarChg->player = player;
    pCarChg->flag = 1;
    pCarChg->swNb = (pCarChg->swNb + 1) & 1;
    nb = pCarChg->swNb;
    pCarChg->pic_group = switchImageGroup[player][nb];
    nbReadSg_read(&pCarChg->tNbReadSg[nb], p64_id, bin_id);
}

/*
================
bdyClrReadChang_set

The same for another colour: the model is copied, and only the pictures are read. Nothing calls it.
================
*/
void bdyClrReadChang_set(StCarChang *pCarChg, StNbReadSgFile *pNbSG, StSG *ptSG, int p64_id, int player)
{
    int disp_nb;
    int nb;    // our name

    pCarChg->player = player;
    disp_nb = pCarChg->swNb;
    pCarChg->swNb = (pCarChg->swNb + 1) & 1;
    nb = pCarChg->swNb;
    pCarChg->tNbReadSg[nb].tNbFileBin.adrs = Qalloc(pCarChg->tNbReadSg[disp_nb].tNbFileBin.size);
    memcpy(pCarChg->tNbReadSg[nb].tNbFileBin.adrs, pCarChg->tNbReadSg[disp_nb].tNbFileBin.adrs, pCarChg->tNbReadSg[disp_nb].tNbFileBin.size);
    pCarChg->tNbReadSg[nb].tNbFileBin.progress = 2;
    pCarChg->tNbReadSg[nb].tNbFileBin.size = pCarChg->tNbReadSg[disp_nb].tNbFileBin.size;
    pCarChg->tNbReadSg[nb].progress = 2;
    pCarChg->tNbReadSg[nb].bin_id = pCarChg->tNbReadSg[disp_nb].bin_id;
    pCarChg->tNbReadSg[nb].picf = p64_id;
    nbRead_fileRead(&pCarChg->tNbReadSg[nb].tNbFileP64, p64_id, gFsDefaultMedia);
    pCarChg->ptNbSG_disp = pNbSG;
    pCarChg->ptSG_disp = ptSG;
    pCarChg->flag = 6;
}

int chgWait = 0;
StNbReadSgFile *tmpNbSG = NULL;
StSG *pTmpSG = NULL;

/*
================
CarReadChang_treatment

The steps of a change: wait for the disc, build the car, fit its parts, show it, and ten frames later throw the old one away
================
*/
void CarReadChang_treatment(StCarChang *pCarChg, StGameTitle_TuneStatus *ptCustom)
{
    int nb;
    int player;

    nb = pCarChg->swNb;
    player = pCarChg->player;
    switch (pCarChg->flag) {
    case 1:
        if (pCarChg->tNbReadSg[nb].progress == 2) {
            chgWait = 0;
            nbReadSg_create(&pCarChg->tNbReadSg[nb], &pCarChg->tSG_read[nb], switchImageGroup[player][nb]);
            pCarChg->flag = 2;
        }
        break;
    case 6:
        if (pCarChg->tNbReadSg[nb].tNbFileP64.progress == 2) {
            nbReadSg_create(&pCarChg->tNbReadSg[nb], &pCarChg->tSG_read[nb], switchImageGroup[player][nb]);
            pCarChg->flag = 2;
        }
        break;
    case 2:
        CarStatusToCarIf();
        if (pCarChg->player == 0) {
            CarsCondition1P_init(&pCarChg->tSG_read[nb]);
        } else {
            CarsCondition2P_init(&pCarChg->tSG_read[nb]);
        }
        pCarChg->flag = 3;
        break;
    case 3:
        pCarChg->flag = 4;
        break;
    case 4:
        tmpNbSG = pCarChg->ptNbSG_disp;
        pTmpSG = pCarChg->ptSG_disp;
        setCustomCar(&pCarChg->tSG_read[nb], ptCustom, GameTable_GetCarCDImageToID(pCarChg->tNbReadSg[nb].bin_id));
        SG_createShadowmap(&pCarChg->tSG_read[nb], 1);
        CustomTire_reDef(&tCtmTire_1P, &pCarChg->tSG_read[nb]);
        pCarChg->ptNbSG_disp = &pCarChg->tNbReadSg[nb];
        pCarChg->ptSG_disp = &pCarChg->tSG_read[nb];
        pCarChg->disp_mode = 1;
        pCarChg->flag = 5;
        break;
    case 5:
        chgWait++;
        if (chgWait >= 10) {
            chgWait = 0;
            if (tmpNbSG->progress != 0) {
                if (pTmpSG != NULL) {
                    SG_destroy(pTmpSG);
                    Image_deleteGroup(switchImageGroup[player][(nb + 1) & 1]);
                }
                nbReadSg_destroy(tmpNbSG);
            }
            pCarChg->flag = 0;
            PlayerSgLoadEndSet(pCarChg->player);
        }
        break;
    }
}
