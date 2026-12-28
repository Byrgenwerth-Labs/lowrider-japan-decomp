// 4debsel.c -- a menu for tests: two cars, a course and a game, on a second page the kind of game and how good the cars and the program are. The
// finished game uses only Debsel_setCarLevelToPartsIf(), for the demonstration.

#include "common.h"

static void debsel4_disp(void);
static void debsel4(void);

static int select_mode = 5;
void (*debsel_JmpTbl4[])() = { cmn_fadein_wait, debsel4, cmn_fadeout_wait, NULL };
static int DEBSEL_BG_TBL[20] = {
    kFN_BIGINER_STREET_BIN, kFN_BIGINER_HOP_BIN, kFN_BIGINER_DANCE_BIN, kFN_BIGINER_EVENT_BIN, kFN_MINER_STREET_BIN, kFN_MINER_HOP_BIN,
    kFN_MINER_DANCE_BIN, kFN_MINER_EVENT_BIN, kFN_MAJOR_STREET_BIN, kFN_MAJOR_HOP_BIN, kFN_MAJOR_DANCE_BIN, kFN_MAJOR_EVENT_BIN,
    kFN_SLUM_STREET_BIN, kFN_SLUM_HOP_BIN, kFN_SLUM_DANCE_BIN, kFN_SLUM_EVENT_BIN, kFN_RADICAL_STREET_BIN, kFN_RADICAL_HOP_BIN,
    kFN_RADICAL_DANCE_BIN, kFN_RADICAL_EVENT_BIN
};
static int select_nb[10] = { 1, 0, 5, 0, 19, 1, 2, 3, 4, 5 };
static int max_select_nb[10] = { 17, 13, 17, 13, 20 };
static char *str_prt[] = { "P-CAR", "", "E-CAR", "", "Stage" };
static char *str_prt2[] = { "Hop Test", "Bed Dance", "Stage Viewer", "Street", "Dance test viewer" };
int kLOADING_TBL_ID;
int modeSwitch;
static int modeSel[13];
int UDSel;

/*
================
debsel4_init
================
*/
void debsel4_init(void)
{
    tTitleSaveGame.money = 999999;
    tDebSel_old.car1 = 0;
    tDebSel_old.car1_color = 0;
    tDebSel_old.car2 = 0;
    tDebSel_old.car2_color = 0;
    tDebSel_old.stage = 0;
    kLOADING_TBL_ID = 6;
    modeSwitch = 0;

    tDebSel.car1 = GameTable_GetCarIDToCDImage(select_nb[0]);
    tDebSel.car2 = GameTable_GetCarIDToCDImage(select_nb[2]);
    max_select_nb[1] = GameTable_GetCarColorMax(select_nb[0]);
    max_select_nb[3] = GameTable_GetCarColorMax(select_nb[2]);
    if (select_nb[1] > max_select_nb[1]) {
        select_nb[1] = max_select_nb[1] - 1;
    }
    if (select_nb[3] > max_select_nb[3]) {
        select_nb[3] = max_select_nb[3] - 1;
    }
    tDebSel.car1_color = GameTable_GetCarColorIDToCDImage(select_nb[0], select_nb[1]);
    tDebSel.car2_color = GameTable_GetCarColorIDToCDImage(select_nb[2], select_nb[3]);

    modeSel[kGAME_MODE] = GT_GAMEMODE_ARCADE;
    modeSel[kGAME_PLAY] = GT_RESOURCE_ARCADE_GAMEPLAY_HOP;
    modeSel[kLOST_COUNT] = 0;
    Debsel_setCarLevel();
}

/*
================
debsel4_disp

Writes the first page: the cars, their colours and the course on the left, the five modes on the right, and a bar over the chosen line
================
*/
static void debsel4_disp(void)
{
    int ii;
    int hight;
    int nb;
    char tmp[256];

    Fix_selFont(128, 0);
    Fix_put(100, -70, "R1 to menu2->");

    for (ii = 0; ii < 5; ii++) {
        if (select_mode == ii) {
            Fix_put(-320, ii * 15 - 62, "*");
            hight = Fix_getFontH();
            Sprite_initEz(&tSprCmn[1], -1, -1, 2);
            Sprite_setRGBA(&tSprCmn[1], 128, 16, 16, 64);
            Sprite_setRect(&tSprCmn[1], -320, select_mode * 15 - 60, 512, hight + 2);
            Sprite_entry(&tSprCmn[1]);
        }
    }
    for (ii = 0; ii < 5; ii++) {
        if (select_mode == ii + 5) {
            Fix_put(-120, ii * 15 + 30, "Goto");
            hight = Fix_getFontH();
            Sprite_initEz(&tSprCmn[1], -1, -1, 2);
            Sprite_setRGBA(&tSprCmn[1], 128, 16, 16, 64);
            Sprite_setRect(&tSprCmn[1], -320, select_mode * 15 - 45, 512, hight + 2);
            Sprite_entry(&tSprCmn[1]);
        }
    }

    for (ii = 0; ii < 4; ii += 2) {
        sprintf(tmp, "%5s :  %2d/%2d   NAME  = %s", str_prt[ii], select_nb[ii], 16, FS_id2name(GameTable_GetCarIDToCDImage(select_nb[ii])));
        Fix_put(-310, ii * 15 - 60, tmp);
        nb = GameTable_GetCarColorIDToCDImage(select_nb[ii], select_nb[ii + 1]);
        sprintf(tmp, "%5s    %2d/%2d   COLOR = %s", "", select_nb[ii + 1], GameTable_GetCarColorMax(select_nb[ii]) - 1, FS_id2name(nb));
        Fix_put(-310, ii * 15 - 45, tmp);
    }
    sprintf(tmp, "%5s    %2d/%2d   NAME  = %s", "Stage", select_nb[4], 19, FS_id2name(DEBSEL_BG_TBL[select_nb[4]]));
    Fix_put(-310, 0, tmp);
    for (ii = 0; ii < 5; ii++) {
        Fix_put(-50, ii * 15 + 30, str_prt2[ii]);
    }
}

/*
================
debsel4

Reads the pad on the first page. Circle on one of the modes loads the files and goes there.
================
*/
static void debsel4(void)
{
    select_mode = Pad_selUD(trg1, select_mode, 0, 9);
    if (select_mode < 5) {
        select_nb[select_mode] = Pad_selLR(trg1, select_nb[select_mode], 0, max_select_nb[select_mode] - 1);
        if (select_mode == 0 || select_mode == 2) {
            max_select_nb[select_mode + 1] = GameTable_GetCarColorMax(select_nb[select_mode]);
            if (select_nb[select_mode + 1] > max_select_nb[select_mode + 1]) {
                select_nb[select_mode + 1] = max_select_nb[select_mode + 1] - 1;
            }
        }
    }
    tDebSel.car1 = GameTable_GetCarIDToCDImage(select_nb[0]);
    tDebSel.car1_color = GameTable_GetCarColorIDToCDImage(select_nb[0], select_nb[1]);
    tDebSel.car2 = GameTable_GetCarIDToCDImage(select_nb[2]);
    tDebSel.car2_color = GameTable_GetCarColorIDToCDImage(select_nb[2], select_nb[3]);
    tDebSel.stage = DEBSEL_BG_TBL[select_nb[4]];

    if (trg1 & SCE_PADR1) {
        modeSwitch = 1;
    } else if (trg1 & SCE_PADRright) {
        if (select_mode >= 5) {
            SceneJmpLabel = tOrder.main_mode + select_nb[select_mode];
            debsel_loading();
            Debsel_GameData_Switchover();
            cmn_fadeOut_submode(tOrder.sub_mode + 1, SceneJmpLabel);
        }
    }
    return;
}

int max_modeSel_num[13] = { 1, 3, 5, 10, 10, 1, 3, 3, 10, 1, 3, 3, 999 };

char *modeStr[256] = {
    "GameMode(0:scenario,1:arcade) ", "Game Play                     ", "Game Area                     ",
    "Gaem Play Count               ", "Player1 Car Level             ", "Player1 Cpu Control           ",
    "        Cpu level             ", "        Cpu delta             ", "Player2 Car Level             ",
    "Player2 Cpu Control           ", "        Cpu level             ", "        Cpu delta             ",
    "Game Lost Count               "
};

char *gamePlay_str[256] = { "Street", "Hop", "Dance", "Event", "Hop", "Dance", "Radical", "Unlimited" };

char *gameArea_str[256] = { "Trayning", "Beginner", "Minor", "Major", "Slum", "Radical" };

int areaModeIf_tbl[] = {
    GT_RESOUTCE_AREA_TRANING, GT_RESOURCE_AREA_BEGINER, GT_RESOURCE_AREA_MINOR, GT_RESOURCE_AREA_MAJOR, GT_RESOURCE_AREA_SLUM,
    GT_RESOURCE_AREA_RADICAL
};

int stageModeIf_tbl[] = {
    GT_RESOURCE_SCENARIO_STAGE_STREET, GT_RESOURCE_SCENARIO_STAGE_HOP, GT_RESOURCE_SCENARIO_STAGE_DANCE, GT_RESOURCE_SCENARIO_STAGE_EVENT
};

/*
================
Debsel_modeSel_menu

The second page: reads the pad and writes the thirteen numbers of modeSel[], some of them as words
================
*/
void Debsel_modeSel_menu(void)
{
    int ii;
    char tmp[256];

    if (trg1 & SCE_PADL1) {
        modeSwitch = 0;
        return;
    }
    if (pad1 & (SCE_PADLright | SCE_PADLleft)) {
        modeSel[UDSel] = Pad_selLR(trg1, modeSel[UDSel], 0, max_modeSel_num[UDSel]);
        if (UDSel < kGAME_PLAYCNT) {
            Debsel_setCarLevel();
        }
    } else {
        UDSel = Pad_selUD(trg1, UDSel, 0, kLOST_COUNT);
        if (modeSel[kCPU_1P] == 1) {
            max_modeSel_num[kCPU_1PLEVEL] = GameTable_CPULevelBaseMax();
            max_modeSel_num[kCPU_1PDELTA] = GameTable_CPULevelDeltaMax();
        }
        if (modeSel[kCPU_2P] == 1) {
            max_modeSel_num[kCPU_2PLEVEL] = GameTable_CPULevelBaseMax();
            max_modeSel_num[kCPU_2PDELTA] = GameTable_CPULevelDeltaMax();
        }
    }

    Fix_put(-230, -70, "<- L1 to menu1");
    for (ii = 0; ii < 13; ii++) {
        if (ii == kGAME_PLAY) {
            sprintf(tmp, "%s = %s", modeStr[ii], gamePlay_str[modeSel[kGAME_PLAY] + modeSel[kGAME_MODE] * 4]);
        } else if (ii == kGAME_AREA) {
            sprintf(tmp, "%s = %s", modeStr[ii], gameArea_str[modeSel[kGAME_AREA]]);
        } else {
            sprintf(tmp, "%s = %2d", modeStr[ii], modeSel[ii]);
        }
        Fix_put(-200, ii * 10 - 60, tmp);
        if (ii == UDSel) {
            Sprite_initEz(&tSprCmn[1], -1, -1, 2);
            Sprite_setRGBA(&tSprCmn[1], 128, 16, 16, 64);
            Sprite_setRect(&tSprCmn[1], -260, ii * 10 - 60, 512, 17);
            Sprite_entry(&tSprCmn[1]);
        }
    }
}

/*
================
debsel_mode4

The mode kMD_DEBSEL. tTitleSelect gets the cars and the course at its end
================
*/
void debsel_mode4(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Framework_setup(&pDefaultGC->fw);
    debsel_SgDestroy();
    debsel4_init();
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        Event();
        if (modeSwitch == 0) {
            (*debsel_JmpTbl4[tOrder.sub_mode])();
            debsel4_disp();
            debsel_result_disp();
        } else {
            Debsel_modeSel_menu();
        }
        FS_eventCall();
        Fix_selFont(128, 0);
        GC_frameEnd(pDefaultGC);
    }
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    tTitleSelect.car1 = tDebSel.car1;
    tTitleSelect.car1_color = tDebSel.car1_color;
    tTitleSelect.car2 = tDebSel.car2;
    tTitleSelect.car2_color = tDebSel.car2_color;
    tTitleSelect.stage = tDebSel.stage;
}

/*
================
Debsel_setCarLevel

Gives both cars the levels that belong to the chosen game
================
*/
void Debsel_setCarLevel(void)
{
    StLevelData *ptLevelIf;
    StMODEIF *ptModeIf;
    StMODEIF_ARCADE *ptModeIF_Arcade;
    StMODEIF_SCENARIO *ptModeIF_Scnario;

    ptModeIf = TableInterface_Mode();
    ptModeIf->gameMode = modeSel[kGAME_MODE];
    ptModeIf->gamePlay = modeSel[kGAME_PLAY];
    if (modeSel[kGAME_MODE] == GT_GAMEMODE_SCENARIO) {
        ptModeIF_Scnario = TableInterface_ScenarioMode();
        ptModeIF_Scnario->area = areaModeIf_tbl[modeSel[kGAME_AREA]];
        ptModeIF_Scnario->stage = stageModeIf_tbl[modeSel[kGAME_PLAY]];
        ptModeIF_Scnario->playCount = modeSel[kGAME_PLAYCNT];
    } else {
        ptModeIF_Arcade = TableInterface_ArcadeMode();
        ptModeIF_Arcade->mode = stageModeIf_tbl[modeSel[kGAME_PLAY]];
        ptModeIF_Arcade->playCount = modeSel[kGAME_PLAYCNT];
    }
    TableInterface_CreateGameTable();
    ptLevelIf = TableInterface_GetTweakData();
    modeSel[kCAR1_LEVEL] = ptLevelIf->myLevel;
    modeSel[kCAR2_LEVEL] = ptLevelIf->enmLevel;
}

/*
================
Debsel_GameData_Switchover

Hands everything that was chosen over to the game
================
*/
void Debsel_GameData_Switchover(void)
{
    StCARIF *ptCarIf;
    StMODEIF_ARCADE *ptModeIF_Arcade;
    StMODEIF_SCENARIO *ptModeIF_Scnario;

    TableInterface_Mode()->gameMode = modeSel[kGAME_MODE];
    if (modeSel[kGAME_MODE] == GT_GAMEMODE_SCENARIO) {
        ptModeIF_Scnario = TableInterface_ScenarioMode();
        ptModeIF_Scnario->area = areaModeIf_tbl[modeSel[kGAME_AREA]];
        ptModeIF_Scnario->stage = stageModeIf_tbl[modeSel[kGAME_PLAY]];
    } else {
        ptModeIF_Arcade = TableInterface_ArcadeMode();
        ptModeIF_Arcade->mode = stageModeIf_tbl[modeSel[kGAME_PLAY]];
        ptModeIF_Arcade->playCount = modeSel[kGAME_PLAYCNT];
    }
    setArcadeLostCnt(modeSel[kLOST_COUNT]);
    ptCarIf = TableInterface_Car(0);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tDebSel.car1);
    ptCarIf->teamName = GameTable_GetCarName(ptCarIf->carID);
    ptCarIf->isCpu = modeSel[kCPU_1P];
    ptCarIf->carLevel = modeSel[kCAR1_LEVEL];
    ptCarIf->level = modeSel[kCPU_1PLEVEL];
    ptCarIf->delta = modeSel[kCPU_1PDELTA];
    Debsel_setCarLevelToPartsIf(TableInterface_Parts(ptCarIf), modeSel[kCAR1_LEVEL]);
    ptCarIf = TableInterface_Car(1);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tDebSel.car2);
    ptCarIf->teamName = GameTable_GetCarName(ptCarIf->carID);
    ptCarIf->carLevel = modeSel[kCAR2_LEVEL];
    ptCarIf->isCpu = modeSel[kCPU_2P];
    ptCarIf->level = modeSel[kCPU_2PLEVEL];
    ptCarIf->delta = modeSel[kCPU_2PDELTA];
    Debsel_setCarLevelToPartsIf(TableInterface_Parts(ptCarIf), modeSel[kCAR2_LEVEL]);
    GameCarCtrl_SetupBatteryDamage();
    TableInterface_SetTweakData();
}

/*
================
Debsel_setCarLevelToPartsIf

Gives a car the parts that belong to its level
================
*/
void Debsel_setCarLevelToPartsIf(StPARTSIF *ptPartsIf, int car_level)
{
    StCARLEVELIF *ptLevelIf;

    ptLevelIf = TableInterface_GetMyCarLevel(car_level);
    ptPartsIf->frontCustom = ptLevelIf->frontLevel;
    ptPartsIf->rearCustom = ptLevelIf->rearLevel;
    ptPartsIf->hydroID = ptLevelIf->hydro;
    ptPartsIf->susID = ptLevelIf->sus;
    ptPartsIf->batteryID = ptLevelIf->battery;
}

/*
================
debsel_SgDestroy

Frees what the last test loaded
================
*/
void debsel_SgDestroy(void)
{
    if (tLoadSts.isCar1Load == 1) {
        SG_destroy(&tSG_Car);
    }
    if (tLoadSts.isCar2Load == 1) {
        SG_destroy(&tSG_Car2);
    }
    if (tLoadSts.isStageLoad == 1) {
        SG_destroy(&tSG_BG);
    }
    if (tLoadSts.isVisiterLoad == 1) {
        SG_destroy(&tSG_AA);
    }
    if (tLoadSts.isEffectLoad == 1) {
        SG_destroy(&tSG_Parts);
    }
}

/*
================
debsel_loading

Loads both cars, the course, the people there and the effects
================
*/
void debsel_loading(void)
{
    tTitleSelect.car1 = tDebSel.car1;
    tTitleSelect.car1_color = tDebSel.car1_color;
    tTitleSelect.car2 = tDebSel.car2;
    tTitleSelect.car2_color = tDebSel.car2_color;
    tTitleSelect.stage = tDebSel.stage;
    loading_visiter_set();
    SG_read_init(&tSG_Car, tTitleSelect.car1_color, 21, tTitleSelect.car1);
    SG_createShadowmap(&tSG_Car, 1);
    SG_read_init(&tSG_Car2, tTitleSelect.car2_color, 22, tTitleSelect.car2);
    SG_createShadowmap(&tSG_Car2, 1);
    SG_read_init(&tSG_BG, tTitleSelect.stage + 1, 18, tTitleSelect.stage);
    SG_read_init(&tSG_AA, tTitleSelect.visiter + 1, 32, tTitleSelect.visiter);
    SG_read_init(&tSG_Parts, kFN_BG_EFFECT_P64, 28, kFN_BG_EFFECT_BIN);
    tLoadSts.isCar1Load = 1;
    tLoadSts.isCar2Load = 1;
    tLoadSts.isStageLoad = 1;
    tLoadSts.isVisiterLoad = 1;
    tLoadSts.isEffectLoad = 1;
}

/*
================
debsel_result_disp
================
*/
void debsel_result_disp(void)
{
    StRESULTIF *ptResIf;

    ptResIf = TableInterface_Result();
    Fix_selFont(128, 1);
    Fix_printCenter(0, -90, "PLAYER1 RESULT %4d", ptResIf->point1);
    Fix_printCenter(0, -80, "PLAYER2 RESULT %4d", ptResIf->point2);
    Fix_selFont(128, 0);
}
