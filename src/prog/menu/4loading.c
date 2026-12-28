// 4loading.c -- the scene between a menu and a game: a small picture moves while the two cars, the course and its spectators are read, one after the
// other. What is in memory already stays there. The functions at the end free what a menu or the next game doesn't need.

#include "common.h"
#include "baselib/sysv/sg.h"

void (*loading_JmpTbl[])() = {
    cmn_fadein_wait, loading_Car, loading_Car_wait, loading_Car2, loading_Car2_wait, loading_Visitor,
    loading_Visitor_wait, loading_Bg, loading_BG_wait, loading_wait, cmn_fadeout_wait, NULL
};
void (*loadingDisp_JmpTbl[])() = { loading_golden_disp, loading_arcade_disp, loading_debsel_disp };
int loadingBin_Tbl[][1] = {
    { kFN_BG_GLOAD01_BIN },
    { kFN_BG_ALOAD01_BIN }
};
StSG tLoadingSG;
StSG tSG_car1Disp;
StSG tSG_car2Disp;
int SceneJmpLabel;
int loading_cnt;
StMKF *tLodingEffMkf;
int playerID[2];
StGameTitle_TuneStatus *ptTune_1P;
StGameTitle_TuneStatus *ptTune_2P;
static int isScaleUP_1P;
static int isScaleUP_2P;
static float scale_1p;
static float scale_2p;
StLoad_sts tLoadSts;

/*
================
setFadeOutToLoading

Fades the menu out and goes on to the loading scene, which goes on to the mode `sceneJmpId`. Course and spectators are read anew.
================
*/
void setFadeOutToLoading(int sceneJmpId)
{
    loading_cnt = 0;
    tLoadSts.isStageRead = 0;
    tLoadSts.isVisiterRead = 0;
    tLoadSts.stage_old = -1;
    tLoadSts.visiter_old = -1;
    SceneJmpLabel = sceneJmpId;
    cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_LOADING);
}

/*
================
loading_status_init

Nothing is in memory, and nothing was ever chosen
================
*/
void loading_status_init(void)
{
    tLoadSts.isCar1Read = 0;
    tLoadSts.isCar2Read = 0;
    tLoadSts.isStageRead = 0;
    tLoadSts.isVisiterRead = 0;
    tLoadSts.isCar1Load = 0;
    tLoadSts.isCar2Load = 0;
    tLoadSts.isStageLoad = 0;
    tLoadSts.isEffectLoad = 0;
    tLoadSts.isVisiterLoad = 0;
    tLoadSts.isSidePaintLoad = 0;
    tLoadSts.isMuralLoad = 0;
    tLoadSts.isCar1Disp = 0;
    tLoadSts.isCar2Disp = 0;
    tLoadSts.unify_1P = 0;
    tLoadSts.unify_2P = 0;
    tLoadSts.car1_old = -1;
    tLoadSts.car1_color_old = -1;
    tLoadSts.car2_old = -1;
    tLoadSts.car2_color_old = -1;
    tLoadSts.stage_old = -1;
    tLoadSts.visiter_old = -1;
}

/*
================
loading_SGdestory_check

Frees everything that has to be read anew, and remembers what is chosen now
================
*/
void loading_SGdestory_check(void)
{
    if (!tLoadSts.isCar1Read) {
        if (tLoadSts.isCar1Load) {
            Player1SG_destroy();
        }
        tLoadSts.unify_1P = 0;
        tLoadSts.isCar1Disp = 0;
        isScaleUP_1P = 0;
    }
    if (!tLoadSts.isCar2Read) {
        if (tLoadSts.isCar2Load) {
            Player2SG_destroy();
        }
        tLoadSts.unify_2P = 0;
        tLoadSts.isCar2Disp = 0;
        isScaleUP_2P = 0;
    }
    if (!tLoadSts.isStageRead) {
        if (tLoadSts.isStageLoad) {
            Image_deleteGroup(18);
            SG_destroy(&tSG_BG);
            nbReadSg_destroy(&tNbSG_BG);
            tLoadSts.isStageLoad = 0;
        }
    }
    if (!tLoadSts.isVisiterRead) {
        if (tLoadSts.isVisiterLoad) {
            Image_deleteGroup(32);
            SG_destroy(&tSG_AA);
            nbReadSg_destroy(&tNbSG_AA);
            tLoadSts.isVisiterLoad = 0;
        }
    }
    tLoadSts.car1_old = tTitleSelect.car1;
    tLoadSts.car1_color_old = tTitleSelect.car1_color;
    tLoadSts.car2_old = tTitleSelect.car2;
    tLoadSts.car2_color_old = tTitleSelect.car2_color;
    tLoadSts.stage_old = tTitleSelect.stage;
    tLoadSts.visiter_old = tTitleSelect.visiter;
}

/*
================
loading_car_set

Builds both cars a second time, in tSG_car1Disp and tSG_car2Disp. Nothing in the game calls it.
================
*/
void loading_car_set(void)
{
    int id;    // our name

    if (tLoadSts.isCar1Load) {
        nbReadSg_create(&tNbSG_Car, &tSG_car1Disp, 21);
        CustomTire_reDef(&tCtmTire_1P, &tSG_car1Disp);
        CarsCondition1P_init(&tSG_car1Disp);
        id = GameTable_GetCarCDImageToID(tTitleSelect.car1);
        setCustomCar(&tSG_car1Disp, ptTune_1P, id);
        SG_createShadowmap(&tSG_car1Disp, 1);
        CustomTire_reDef(&tCtmTire_1P, &tSG_car1Disp);
        tLoadSts.isCar1Disp = 1;
    }
    if (tLoadSts.isCar2Load) {
        nbReadSg_create(&tNbSG_Car2, &tSG_car2Disp, 22);
        CarsCondition2P_init(&tSG_car2Disp);
        id = GameTable_GetCarCDImageToID(tTitleSelect.car2);
        setCustomCar(&tSG_car2Disp, ptTune_2P, id);
        SG_createShadowmap(&tSG_car2Disp, 1);
        tLoadSts.isCar2Disp = 1;
    }
}

/*
================
loading_carStatus_set

Puts a player's parts on his car. Nothing in the game calls it.
================
*/
void loading_carStatus_set(StSG *ptSG_Car, int car_id, int player)
{
    if (player == 0) {
        CarsCondition1P_init(ptSG_Car);
        setCustomCar(ptSG_Car, ptTune_1P, car_id);
    } else if (player == 1) {
        CarsCondition2P_init(ptSG_Car);
        setCustomCar(ptSG_Car, ptTune_2P, car_id);
    }
}

/*
================
loading_readType_set

Compares what is chosen with what was chosen before: what is the same needn't be read again (1).
A street battle of the story has no second car.
================
*/
void loading_readType_set(void)
{
    tLoadSts.isCar1Read = 0;
    tLoadSts.isCar2Read = 0;
    tLoadSts.isStageRead = 0;
    tLoadSts.isVisiterRead = 0;

    if (tTitleSelect.car1 == tLoadSts.car1_old && tTitleSelect.car1_color == tLoadSts.car1_color_old) {
        tLoadSts.isCar1Read = 1;
    }
    if (tTitleSelect.car2 == tLoadSts.car2_old && tTitleSelect.car2_color == tLoadSts.car2_color_old) {
        tLoadSts.isCar2Read = 1;
    }
    if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO && tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_STREET) {
        if (tLoadSts.isCar2Load) {
            SG_destroy(&tSG_Car2);
            nbReadSg_destroy(&tNbSG_Car2);
        }
        tLoadSts.isCar2Read = 1;
        tLoadSts.isCar2Load = 0;
        tLoadSts.unify_2P = 0;
        tLoadSts.isCar2Disp = 0;
    }
    if (tTitleSelect.stage == tLoadSts.stage_old) {
        tLoadSts.isStageRead = 1;
    }
    if (tTitleSelect.visiter == tLoadSts.visiter_old) {
        tLoadSts.isVisiterRead = 1;
    }
}

int gamePlate_Tbl[] = { 3, 2, 5, 4 };

/*
================
loading_init

Sees what has to be read and frees the rest, then loads the scene itself: the places of the two cars, the plate with the name
of the arcade's game, and one of two objects, depending on whether a game has been won
================
*/
void loading_init(void)
{
    int bin_id;
    int ii;

    isScaleUP_1P = 0;
    scale_1p = 1.0f;
    isScaleUP_2P = 0;
    scale_2p = 1.0f;
    tLoadSts.isCar1Disp = 1;
    tLoadSts.isCar2Disp = 1;
    loading_readType_set();
    get_customCarParts();
    loading_SGdestory_check();

    bin_id = loadingBin_Tbl[tTitleSaveGame.main_game_mode][0];
    SG_read_init(&tLoadingSG, bin_id + 1, 64, bin_id);
    tLodingEffMkf = Qalloc(SG_getAnimNum(&tLoadingSG) * sizeof(StMKF));
    SG_setDefaultCamera(&tLoadingSG);
    SG_setDefaultLight(&tLoadingSG);
    for (ii = 0; ii < tLoadingSG.num_obj; ii++) {
        if (tLoadingSG.tScnf.data[ii].game_flag == 1) {
            playerID[0] = ii;
        } else if (tLoadingSG.tScnf.data[ii].game_flag == 2) {
            playerID[1] = ii;
        }
    }
    if (tLoadSts.isCar1Load) {
        carPos_set(&tSG_Car, playerID[0]);
    }
    if (tLoadSts.isCar2Load) {
        carPos_set(&tSG_Car2, playerID[1]);
    }
    for (ii = 0; ii < SG_getAnimNum(&tLoadingSG); ii++) {
        MKF_init(&tLodingEffMkf[ii], SG_getAnimFile(&tLoadingSG, ii));
    }

    if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_ARCADE) {
        tLoadingSG.obj[6].tex1_id = gamePlate_Tbl[tTitleSaveGame.arcade_select_game];
        SG_makeTexSortIdx(&tLoadingSG);
        if (getModeIfWinCount() == 0) {
            tLoadingSG.obj[3].flag |= 0x10;
            tLoadingSG.obj[7].flag &= ~0x10;
        } else {
            tLoadingSG.obj[7].flag |= 0x10;
            tLoadingSG.obj[3].flag &= ~0x10;
        }
    } else {
        if (getModeIfWinCount() == 0) {
            tLoadingSG.obj[13].flag |= 0x10;
            tLoadingSG.obj[12].flag &= ~0x10;
        } else {
            tLoadingSG.obj[12].flag |= 0x10;
            tLoadingSG.obj[13].flag &= ~0x10;
        }
    }
}

int visiter_tbl[6] = { 37, 37, 343, 331, 394, 380 };

int svisiter_tbl[6] = { 35, 35, 341, 329, 392, 378 };

/*
================
loading_visiter_set

Chooses the spectators: each area has its own, and others for its street
================
*/
void loading_visiter_set(void)
{
    int area_id;

    tTitleSelect.visiter = kFN_BIGINER_VISITOR_BIN;
    area_id = TableInterface_CurrentArea();
    if (TableInterface_CurrentStage() == GT_RESOURCE_SCENARIO_STAGE_STREET) {
        tTitleSelect.visiter = svisiter_tbl[area_id];
    } else {
        tTitleSelect.visiter = visiter_tbl[area_id];
    }
}

/*
================
get_customCarParts

Takes the parts of the two cars from the arcade's or from the story's part of the saved game
================
*/
void get_customCarParts(void)
{
    if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_ARCADE) {
        ptTune_1P = &tTitleSaveGame.arcade_tune_car1;
        ptTune_2P = &tTitleSaveGame.arcade_tune_car2;
    } else if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO) {
        ptTune_1P = &tTitleSaveGame.tune_status;
        ptTune_2P = &tTitleSaveGame.tune_enemy;
    }
}

/*
================
loading_exit

Hides both cars and frees the scene
================
*/
void loading_exit(void)
{
    int ii;

    if (tLoadSts.isCar1Disp == 1) {
        tSG_Car.obj->flag |= 0x10;
    }
    if (tLoadSts.isCar2Disp == 1) {
        tSG_Car2.obj->flag |= 0x10;
    }
    for (ii = 0; ii < SG_getAnimNum(&tLoadingSG); ii++) {
        MKF_destroy(&tLodingEffMkf[ii]);
    }
    Qfree(tLodingEffMkf);
    SG_destroy(&tLoadingSG);
}

/*
================
loading_Bg

Begins to read the course
================
*/
void loading_Bg(void)
{
    tOrder.sub_mode++;
    if (tLoadSts.isStageLoad) {
        loading_cnt++;
    } else {
        nbReadSg_read(&tNbSG_BG, tTitleSelect.stage + 1, tTitleSelect.stage);
    }
}

/*
================
loading_BG_wait

Waits for the course and builds it
================
*/
void loading_BG_wait(void)
{
    if (tLoadSts.isStageLoad) {
        tOrder.sub_mode++;
        return;
    }

    if (tNbSG_BG.progress == 2) {
        nbReadSg_create(&tNbSG_BG, &tSG_BG, 18);
        tLoadSts.isStageLoad = 2;
        loading_cnt++;
        tOrder.sub_mode++;
    }
}

/*
================
loading_Car

Begins to read the first car
================
*/
void loading_Car(void)
{
    tOrder.sub_mode++;
    loading_cnt++;
    if (tLoadSts.isCar1Read != 1) {
        nbReadSg_read(&tNbSG_Car, tTitleSelect.car1_color, tTitleSelect.car1);
    }
}

/*
================
loading_Car_wait

Waits for the first car, builds it with its parts and lets it grow from nothing at its place in the scene
================
*/
void loading_Car_wait(void)
{
    int id;    // our name

    if (tLoadSts.isCar1Read == 1) {
        tOrder.sub_mode++;
    } else if (tNbSG_Car.progress == 2) {
        nbReadSg_create(&tNbSG_Car, &tSG_Car, 21);
        CarsCondition1P_init(&tSG_Car);
        id = GameTable_GetCarCDImageToID(tTitleSelect.car1);
        setCustomCar(&tSG_Car, ptTune_1P, id);
        SG_createShadowmap(&tSG_Car, 1);
        CustomTire_reDef(&tCtmTire_1P, &tSG_Car);
        carPos_set(&tSG_Car, playerID[0]);
        tOrder.sub_mode++;
        tLoadSts.isCar1Load = 2;
        tLoadSts.isCar1Disp = 1;
        scale_1p = 0.0f;
        isScaleUP_1P = 1;
        Obj3D_set_objScale(tSG_Car.obj, scale_1p, scale_1p, scale_1p);
    }
}

/*
================
loading_Car2

Begins to read the second car
================
*/
void loading_Car2(void)
{
    tOrder.sub_mode++;
    if (tLoadSts.isCar2Read != 1) {
        nbReadSg_read(&tNbSG_Car2, tTitleSelect.car2_color, tTitleSelect.car2);
    }
}

/*
================
loading_Car2_wait

Waits for the second car, builds it with its parts and lets it grow from nothing at its place in the scene
================
*/
void loading_Car2_wait(void)
{
    int id;    // our name

    if (tLoadSts.isCar2Read == 1) {
        tOrder.sub_mode++;
    } else if (tNbSG_Car2.progress == 2) {
        nbReadSg_create(&tNbSG_Car2, &tSG_Car2, 22);
        SG_createShadowmap(&tSG_Car2, 1);
        CarsCondition2P_init(&tSG_Car2);
        id = GameTable_GetCarCDImageToID(tTitleSelect.car2);
        setCustomCar(&tSG_Car2, ptTune_2P, id);
        carPos_set(&tSG_Car2, playerID[1]);
        tOrder.sub_mode++;
        tLoadSts.isCar2Load = 2;
        tLoadSts.isCar2Disp = 1;
        scale_2p = 0.0f;
        isScaleUP_2P = 1;
        Obj3D_set_objScale(tSG_Car2.obj, scale_2p, scale_2p, scale_2p);
    }
}

/*
================
loading_Visitor

Begins to read the spectators
================
*/
void loading_Visitor(void)
{
    tOrder.sub_mode++;
    if (tLoadSts.isVisiterRead != 1) {
        nbReadSg_read(&tNbSG_AA, tTitleSelect.visiter + 1, tTitleSelect.visiter);
    }
}

/*
================
loading_Visitor_wait

Waits for the spectators and builds them
================
*/
void loading_Visitor_wait(void)
{
    if (tLoadSts.isVisiterRead == 1) {
        tOrder.sub_mode++;
        return;
    }

    if (tNbSG_AA.progress == 2) {
        nbReadSg_create(&tNbSG_AA, &tSG_AA, 32);
        tLoadSts.isVisiterLoad = 2;
        tOrder.sub_mode++;
        loading_cnt++;
    }
}

/*
================
loading_Tire1P

Begins to read the first kind of wheels for the first player's car
================
*/
void loading_Tire1P(void)
{
    tOrder.sub_mode++;
    if (tCtmTire_1P.flag) {
        Image_deleteGroup(tCtmTire_1P.grp_tf);
        Image_deleteGroup(tCtmTire_1P.grp_tr);
        CustomTire_destroy(&tCtmTire_1P);
    }
    CustomTire_nbRead(&tCtmTire_1P, 0, 0, 66, 67);
}

/*
================
loading_Tire1P_wait

Waits for the wheels
================
*/
void loading_Tire1P_wait(void)
{
    if (tCtmTire_1P.flag == 2) {
        tOrder.sub_mode++;
    }
}

/*
================
loading_wait

Everything is there: fades out and goes on to the mode that setFadeOutToLoading() was given
================
*/
void loading_wait(void)
{
    cmn_fadeOut_submode(tOrder.sub_mode + 1, SceneJmpLabel);
}

int lightAngle = 0;

/*
================
loading_arcade_disp

Draws the scene before a game of the arcade; the light goes round, and a new car grows for ten frames
================
*/
void loading_arcade_disp(void)
{
    lightAngle += 5;
    lightAngle %= 360;
    SetNLight(&pDefaultGC->light, 0, sinf(lightAngle * PI / 180.0f), -0.642767f, cosf(lightAngle * PI / 180.0f));
    SG_play_kf(&tLoadingSG, tLodingEffMkf, 0, 0);
    if (tLoadSts.isCar1Disp == 1) {
        if (isScaleUP_1P) {
            scale_1p += 0.1f;
        }
        if (scale_1p > 1.0f) {
            scale_1p = 1.0f;
        }
        Obj3D_set_objScale(tSG_Car.obj, scale_1p, scale_1p, scale_1p);
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
    if (tLoadSts.isCar2Disp == 1) {
        if (isScaleUP_2P) {
            scale_2p += 0.1f;
        }
        if (scale_2p > 1.0f) {
            scale_2p = 1.0f;
        }
        Obj3D_set_objScale(tSG_Car2.obj, scale_2p, scale_2p, scale_2p);
        SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
    SG_draw(&tLoadingSG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
}

/*
================
loading_golden_disp

Draws the scene before a game of the story
================
*/
void loading_golden_disp(void)
{
    SG_play_kf(&tLoadingSG, tLodingEffMkf, 1, 0);
    if (tLoadSts.isCar1Disp == 1) {
        if (isScaleUP_1P) {
            scale_1p += 0.1f;
        }
        if (scale_1p > 1.0f) {
            scale_1p = 1.0f;
        }
        Obj3D_set_objScale(tSG_Car.obj, scale_1p, scale_1p, scale_1p);
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        CustomTire_disp(&tCtmTire_1P);
    }
    if (tLoadSts.isCar2Disp == 1) {
        if (isScaleUP_2P) {
            scale_2p += 0.1f;
        }
        if (scale_2p > 1.0f) {
            scale_2p = 1.0f;
        }
        Obj3D_set_objScale(tSG_Car2.obj, scale_2p, scale_2p, scale_2p);
        SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
    SG_draw(&tLoadingSG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
}

/*
================
loading_debsel_disp

Only a line of text with one more point for each file that has been read
================
*/
void loading_debsel_disp(void)
{
    int ii;

    Fix_put(0, 0, "loading..");
    for (ii = 0; ii < loading_cnt; ii++) {
        Fix_put(ii * 16 + 84, 0, ".");
    }
}

/*
================
loading_unifySet

Smooths the reflections of the cars that haven't been smoothed yet. Nothing in the game calls it.
================
*/
void loading_unifySet(void)
{
    if (tLoadSts.isCar1Load) {
        if (!tLoadSts.unify_1P) {
            SG_unifyNormal(&tSG_Car);
        }
    }
    if (tLoadSts.isCar2Load) {
        if (!tLoadSts.unify_2P) {
            SG_unifyNormal(&tSG_Car2);
        }
    }
}

/*
================
Loading_data_mode

The loading scene as a mode of the game
================
*/
void Loading_data_mode(void)
{
    int mode = tOrder.main_mode;

    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    loading_init();
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    OpenPlayWaitSndBGM(0x3F01);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        (*loading_JmpTbl[tOrder.sub_mode])();
        Event();
        FS_eventCall();
        (*loadingDisp_JmpTbl[tTitleSaveGame.main_game_mode])();
        GC_frameEnd(pDefaultGC);
    }
    PauseSndBGM();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    loading_exit();
}

/*
================
carPos_set

Puts a car where object `obj_id` of the scene stands
================
*/
void carPos_set(StSG *ptSg_disp, int obj_id)
{
    ptSg_disp->obj->pos.x = tLoadingSG.obj[obj_id].pos.x;
    ptSg_disp->obj->pos.y = tLoadingSG.obj[obj_id].pos.y;
    ptSg_disp->obj->pos.z = tLoadingSG.obj[obj_id].pos.z;
    ptSg_disp->obj->qrot.x = tLoadingSG.obj[obj_id].qrot.x;
    ptSg_disp->obj->qrot.y = tLoadingSG.obj[obj_id].qrot.y;
    ptSg_disp->obj->qrot.z = tLoadingSG.obj[obj_id].qrot.z;
    ptSg_disp->obj->qrot.w = tLoadingSG.obj[obj_id].qrot.w;
}

/*
================
nonReLoadCarToLoadingMode

A menu has read this player's car itself: the loading scene needn't read it again
================
*/
void nonReLoadCarToLoadingMode(int player)
{
    if (player == 0) {
        tLoadSts.car1_old = tTitleSelect.car1;
        tLoadSts.car1_color_old = tTitleSelect.car1_color;
        tLoadSts.isCar1Load = 2;
    } else if (player == 1) {
        tLoadSts.car2_old = tTitleSelect.car2;
        tLoadSts.car2_color_old = tTitleSelect.car2_color;
        tLoadSts.isCar2Load = 2;
    }
}

/*
================
loading_all_destory

Frees the course, the spectators and both cars
================
*/
void loading_all_destory(void)
{
    SG_destroy(&tSG_BG);
    SG_destroy(&tSG_AA);
    Image_deleteGroup(18);
    Image_deleteGroup(32);
    nbReadSg_destroy(&tNbSG_BG);
    nbReadSg_destroy(&tNbSG_AA);
    Player1SG_destroy();
    Player2SG_destroy();
    tLoadSts.isCar1Load = 0;
    tLoadSts.isCar2Load = 0;
    tLoadSts.isVisiterLoad = 0;
    tLoadSts.isStageLoad = 0;
    tLoadSts.visiter_old = -1;
    tLoadSts.car1_old = -1;
    tLoadSts.car2_old = -1;
    tLoadSts.stage_old = -1;
}

/*
================
Player1SG_destroy

Frees the first player's car and its wheels
================
*/
void Player1SG_destroy(void)
{
    if (tLoadSts.isCar1Load) {
        Image_deleteGroup(21);
        SG_destroy(&tSG_Car);
        nbReadSg_destroy(&tNbSG_Car);
    }
    tLoadSts.car1_old = -1;
    tLoadSts.isCar1Load = 0;
    if (tCtmTire_1P.flag) {
        Image_deleteGroup(tCtmTire_1P.grp_tf);
        Image_deleteGroup(tCtmTire_1P.grp_tr);
        CustomTire_destroy(&tCtmTire_1P);
    }
}

/*
================
Player2SG_destroy

Frees the second player's car
================
*/
void Player2SG_destroy(void)
{
    if (tLoadSts.isCar2Load) {
        Image_deleteGroup(22);
        SG_destroy(&tSG_Car2);
        nbReadSg_destroy(&tNbSG_Car2);
    }
    tLoadSts.isCar2Load = 0;
    tLoadSts.car2_old = -1;
}

/*
================
ArcadePlayerCarSG_destroy

Frees both cars
================
*/
void ArcadePlayerCarSG_destroy(void)
{
    Player1SG_destroy();
    Player2SG_destroy();
}

/*
================
ArcadeGameEndCarSG_destroy

Frees both cars after a game of the arcade, but not the first one's wheels
================
*/
void ArcadeGameEndCarSG_destroy(void)
{
    if (tLoadSts.isCar1Load) {
        Image_deleteGroup(21);
        SG_destroy(&tSG_Car);
        nbReadSg_destroy(&tNbSG_Car);
    }
    tLoadSts.car1_old = -1;
    tLoadSts.isCar1Load = 0;
    Player2SG_destroy();
}

/*
================
PlayerSgLoadEndSet

Says that this player's car is in memory
================
*/
void PlayerSgLoadEndSet(int player)
{
    if (player == 0) {
        tLoadSts.isCar1Load = 2;
    } else {
        tLoadSts.isCar2Load = 2;
    }
}

/*
================
ArcadeGameEndToUnNnecessitySG

Frees the course and the spectators after a game of the arcade
================
*/
void ArcadeGameEndToUnNnecessitySG(void)
{
    Image_deleteGroup(18);
    SG_destroy(&tSG_BG);
    nbReadSg_destroy(&tNbSG_BG);
    Image_deleteGroup(32);
    SG_destroy(&tSG_AA);
    nbReadSg_destroy(&tNbSG_AA);
    tLoadSts.isStageLoad = 0;
    tLoadSts.isVisiterLoad = 0;
    tLoadSts.stage_old = -1;
    tLoadSts.visiter_old = -1;
}

/*
================
GoldenGameEndToUnNnecessitySG

Frees the course, the spectators and the opponent's car after a game of the story
================
*/
void GoldenGameEndToUnNnecessitySG(void)
{
    Image_deleteGroup(18);
    SG_destroy(&tSG_BG);
    nbReadSg_destroy(&tNbSG_BG);
    Image_deleteGroup(32);
    SG_destroy(&tSG_AA);
    nbReadSg_destroy(&tNbSG_AA);
    Player2SG_destroy();
    tLoadSts.isStageLoad = 0;
    tLoadSts.isVisiterLoad = 0;
    tLoadSts.isCar2Load = 0;
    tLoadSts.car2_old = -1;
    tLoadSts.car2_color_old = -1;
    tLoadSts.stage_old = -1;
    tLoadSts.visiter_old = -1;
}

/*
================
loading_mural_sidepaint

Loads the patterns for the sides of a car and the murals, unless they are there
================
*/
void loading_mural_sidepaint(void)
{
    if (!tLoadSts.isSidePaintLoad) {
        SG_read_init(&tSG_SidePnt, kFN_CAR_SIDEPNT_P64, 37, kFN_CAR_SIDEPNT_BIN);
    }
    if (!tLoadSts.isMuralLoad) {
        SG_read_init(&tSG_Mural, kFN_CAR_MURAL_P64, 33, kFN_CAR_MURAL_BIN);
    }
    tLoadSts.isSidePaintLoad = 1;
    tLoadSts.isMuralLoad = 1;
}

/*
================
loading_mural_sidepaint_destroy

Frees both again
================
*/
void loading_mural_sidepaint_destroy(void)
{
    SG_destroy(&tSG_SidePnt);
    SG_destroy(&tSG_Mural);
    tLoadSts.isSidePaintLoad = 0;
    tLoadSts.isMuralLoad = 0;
}
