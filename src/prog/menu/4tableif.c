// 4tableif.c -- the menus hand over to the games what the player has chosen: from tTitleSaveGame and tTitleSelect into the table interface of
// tableiface.c, for the story ("golden") and for the arcade game, before the first stage and before each further one

#include "common.h"

enum Enum_arcade_game {
    GT_ARCADE_HOPMODE = 0,
    GT_ARCADE_DANCEMODE = 1,
    GT_ARCADE_RADICALMODE = 2,
    GT_ARCADE_UNLIMITEDMODE = 3
};

/*
================
CarStatusToCarIf

Hands over both cars that are chosen in tTitleSelect. In the story the first one gets its parts from the player's tuning.
================
*/
void CarStatusToCarIf(void)
{
    StCARIF *ptCarIf;
    StLevelData *ptLevelIf;

    ptLevelIf = TableInterface_GetTweakData();
    ptCarIf = TableInterface_Car(0);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car1);
    if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO) {
        ptCarIf->teamName = tTitleSaveGame.club_name;
    } else {
        ptCarIf->teamName = GameTable_GetTeamName1(ptCarIf->carID);
    }
    ptCarIf->playerID = 0;
    ptCarIf->isCpu = 0;
    ptCarIf->carLevel = ptLevelIf->enmLevel;

    ptCarIf = TableInterface_Car(1);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car2);
    ptCarIf->teamName = GameTable_GetTeamName2(ptCarIf->carID);
    ptCarIf->playerID = 1;
    if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO) {
        ptCarIf->isCpu = 1;
    } else {
        ptCarIf->isCpu = tTitleSaveGame.arcade_vs_mode == 0;
    }
    ptCarIf->carLevel = ptLevelIf->enmLevel;

    if (tTitleSaveGame.main_game_mode != GT_GAMEMODE_ARCADE) {
        if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO) {
            CustomPartsToPartsIF(0, &tTitleSaveGame.tune_status);
        }
    }
}

int stageIf_tbl[] = {
    GT_RESOURCE_SCENARIO_STAGE_STREET, GT_RESOURCE_SCENARIO_STAGE_HOP, GT_RESOURCE_SCENARIO_STAGE_DANCE, GT_RESOURCE_SCENARIO_STAGE_EVENT
};

int areaIf_tbl[] = {
    GT_RESOUTCE_AREA_TRANING, GT_RESOURCE_AREA_BEGINER, GT_RESOURCE_AREA_MINOR, GT_RESOURCE_AREA_MAJOR, GT_RESOURCE_AREA_SLUM,
    GT_RESOURCE_AREA_RADICAL
};

int arcade_game_tbl[] = { GT_ARCADE_HOPMODE, GT_ARCADE_DANCEMODE, GT_ARCADE_RADICALMODE, GT_ARCADE_UNLIMITEDMODE };

/*
================
GameStatusToModeIF

Hands over the mode, and in the story the area, the stage and whether it is the event with Bob, in the arcade game which of the four games it is. Then
the table of the stage is made.
================
*/
void GameStatusToModeIF(void)
{
    StMODEIF_SCENARIO *ptGoldenIf;
    StMODEIF_ARCADE *ptArcadeIf;
    StMODEIF *ptModeIf;    // our name

    ptModeIf = TableInterface_Mode();
    ptModeIf->gameMode = tTitleSaveGame.main_game_mode;
    ptGoldenIf = TableInterface_ScenarioMode();
    ptArcadeIf = TableInterface_ArcadeMode();
    if (tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO) {
        ptGoldenIf->stage = stageIf_tbl[tTitleSaveGame.select_stage];
        ptGoldenIf->area = areaIf_tbl[tTitleSaveGame.select_area];
        if (tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] == 1) {
            ptGoldenIf->isBobEvent = 1;
        } else {
            ptGoldenIf->isBobEvent = 0;
        }
    } else {
        ptArcadeIf->mode = arcade_game_tbl[tTitleSaveGame.arcade_select_game];
    }
    TableInterface_CreateGameTable();
}

/*
================
CustomPartsToPartsIF

Hands over the parts of a player's car as the shop counts them. The special tricks come later, with TableInterface_SetTweakData().
================
*/
void CustomPartsToPartsIF(int player, StGameTitle_TuneStatus *ptParts)
{
    StCARIF *ptCarIf;    // our name
    StPARTSIF *ptPartsIf;

    ptCarIf = TableInterface_Car(player);
    ptPartsIf = TableInterface_Parts(ptCarIf);
    ptPartsIf->wheelID = ptParts->wheel;
    ptPartsIf->frontCustom = ptParts->TF_level_front;
    ptPartsIf->rearCustom = ptParts->TF_level_rear;
    ptPartsIf->hydroID = ptParts->hydr;
    ptPartsIf->batteryID = ptParts->battery;
    ptPartsIf->susID = ptParts->suspension;
}

/*
================
setCarLevelToPartsIf

Gives a car the parts that belong to a level. Nothing in the game calls it.
================
*/
void setCarLevelToPartsIf(StPARTSIF *ptPartsIf, int car_level)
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
getModeIfWinCount

Returns how often the player has won: in the story the present stage, in the arcade game since its beginning
================
*/
int getModeIfWinCount(void)
{
    StMODEIF *ptModeIf;
    StMODEIF_SCENARIO *ptGoldenIf;
    StMODEIF_ARCADE *ptArcadeIf;

    ptModeIf = TableInterface_Mode();
    ptGoldenIf = TableInterface_ScenarioMode();
    ptArcadeIf = TableInterface_ArcadeMode();
    if (ptModeIf->gameMode == GT_GAMEMODE_SCENARIO) {
        return ptGoldenIf->playCount;
    }
    return ptArcadeIf->playCount;
}

/*
================
setModeIfWinCount

Sets that number, and makes the table of the stage anew, which depends on it
================
*/
void setModeIfWinCount(int winCnt)
{
    StMODEIF *ptModeIf;
    StMODEIF_SCENARIO *ptGoldenIf;
    StMODEIF_ARCADE *ptArcadeIf;

    ptModeIf = TableInterface_Mode();
    ptGoldenIf = TableInterface_ScenarioMode();
    ptArcadeIf = TableInterface_ArcadeMode();
    if (ptModeIf->gameMode == GT_GAMEMODE_SCENARIO) {
        ptGoldenIf->playCount = winCnt;
    } else {
        ptArcadeIf->playCount = winCnt;
    }
    TableInterface_CreateGameTable();
}

/*
================
getLevelDtToCpuCarId

Returns the opponent's car from the table of the stage, one of GT_CONTENTS_CAR_.
================
*/
int getLevelDtToCpuCarId(void)
{
    StLevelData *ptLevelIf = TableInterface_GetTweakData();    // our name

    return ptLevelIf->enmCar;
}

/*
================
getLevelDtToCpuCarColorId

Returns the colour of the opponent's car from the table of the stage
================
*/
int getLevelDtToCpuCarColorId(void)
{
    StLevelData *ptLevelIf = TableInterface_GetTweakData();    // our name

    return ptLevelIf->enmColor;
}

/*
================
getLevelDtToStageId

Returns the course from the table of the stage, one of GT_CONTENTS_COURSE_.
================
*/
int getLevelDtToStageId(void)
{
    StLevelData *ptLevelIf = TableInterface_GetTweakData();    // our name

    return ptLevelIf->stage;
}

/*
================
setBatteryDamage

Full batteries and no damage for both cars. Nothing in the game calls it: GameCarCtrl_SetupBatteryDamage() does that.
================
*/
void setBatteryDamage(void)
{
    StCARIF *ptCarIf;    // our name
    StPARTSIF *ptPartsIf;

    GameCarCtrl_ResetBattery(0);
    GameCarCtrl_ResetBattery(1);
    GameCarCtrl_ResetDamage(0);
    GameCarCtrl_ResetDamage(1);

    ptCarIf = TableInterface_Car(0);
    ptPartsIf = TableInterface_Parts(ptCarIf);
    TableInterface_Car(0);
    GameCarCtrl_SetupBattery(0, ptPartsIf->batteryID * 400 + 5000);
    GameCarCtrl_SetupDamage(0, 500);

    ptCarIf = TableInterface_Car(1);
    ptPartsIf = TableInterface_Parts(ptCarIf);
    GameCarCtrl_SetupBattery(1, ptPartsIf->batteryID * 400 + 5000);
    GameCarCtrl_SetupDamage(1, 500);
}

/*
================
RecoveryBatteryDamege

The same between two stages: the first car keeps a part of what it has lost. Nothing in the game calls it.
================
*/
void RecoveryBatteryDamege(void)
{
    StCARIF *ptCarIf;        // our name
    StPARTSIF *ptPartsIf;    // our name

    ptCarIf = TableInterface_Car(0);
    TableInterface_Parts(ptCarIf);
    GameCarCtrl_RestoreBattery(0);
    GameCarCtrl_RestoreBattery(1);
    GameCarCtrl_ResetDamage(0);
    GameCarCtrl_ResetDamage(1);

    ptCarIf = TableInterface_Car(1);
    ptPartsIf = TableInterface_Parts(ptCarIf);
    GameCarCtrl_SetupBattery(1, ptPartsIf->batteryID * 400 + 5000);
    GameCarCtrl_SetupDamage(1, 500);
}

/*
================
setArcadeFirstGameData

Begins an arcade game: nothing won yet, the table of the first stage. The choice of the cars calls it.
================
*/
void setArcadeFirstGameData(void)
{
    GameStatusToModeIF();
    setModeIfWinCount(0);
}

/*
================
setArcadeVsComGame

Makes the first stage of an arcade game against the program ready, when both cars are chosen
================
*/
void setArcadeVsComGame(void)
{
    StCARIF *ptCarIf;
    StLevelData *ptLevelIf;

    ptLevelIf = TableInterface_GetTweakData();
    ptCarIf = TableInterface_Car(0);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car1);
    ptCarIf->teamName = GameTable_GetTeamName1(ptCarIf->carID);
    ptCarIf->playerID = 0;
    ptCarIf->isCpu = 0;
    ptCarIf->carLevel = ptLevelIf->myLevel;

    ptCarIf = TableInterface_Car(1);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car2);
    ptCarIf->teamName = GameTable_GetTeamName2(ptCarIf->carID);
    ptCarIf->playerID = 1;
    ptCarIf->isCpu = 1;
    ptCarIf->carLevel = ptLevelIf->enmLevel;

    tTitleSelect.stage = GameTable_GetCourseIDToCDImage(ptLevelIf->stage);
    loading_visiter_set();
    GameCarCtrl_SetupBatteryDamage();
    TableInterface_SetTweakData();
}

/*
================
setArcadeVs2pGame

Makes an arcade game for two players ready. The levels that they have chosen for their cars count twice in the tables.
================
*/
void setArcadeVs2pGame(int carLv_1P, int carLv_2P)
{
    StCARIF *ptCarIf;
    StLevelData *ptLevelIf;    // our name

    ptCarIf = TableInterface_Car(0);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car1);
    ptCarIf->teamName = GameTable_GetTeamName1(ptCarIf->carID);
    ptCarIf->playerID = 0;
    ptCarIf->isCpu = 0;
    ptCarIf->carLevel = carLv_1P * 2;

    ptCarIf = TableInterface_Car(1);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car2);
    ptCarIf->teamName = GameTable_GetTeamName2(ptCarIf->carID);
    ptCarIf->playerID = 1;
    ptCarIf->isCpu = 0;
    ptCarIf->carLevel = carLv_2P * 2;

    ptLevelIf = TableInterface_GetTweakData();
    tTitleSelect.stage = GameTable_GetCourseIDToCDImage(ptLevelIf->stage);
    loading_visiter_set();
    GameCarCtrl_SetupBatteryDamage();
    TableInterface_SetTweakData();
}

/*
================
setArcadeNextGameData

Makes the next stage of an arcade game ready, with another opponent drawn by lot. The screen with the result calls it.
================
*/
void setArcadeNextGameData(void)
{
    StLevelData *ptLevelIf;
    StCARIF *pCar1PIf;
    StCARIF *pCar2PIf;
    int enemyCar;
    int enemyColor;

    NextAracadeTable();
    GameStatusToModeIF();
    pCar1PIf = TableInterface_Car(0);
    pCar2PIf = TableInterface_Car(1);
    ptLevelIf = TableInterface_GetTweakData();
    pCar1PIf->carLevel = ptLevelIf->myLevel;

    enemyCar = CalculateRandomCar(pCar1PIf->carID);
    enemyColor = CalculateRandomColor(enemyCar);
    tTitleSelect.car2 = GameTable_GetCarIDToCDImage(enemyCar);
    tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(enemyCar, enemyColor);
    tTitleSaveGame.arcade_tune_car2.body_color = enemyColor;
    tTitleSaveGame.arcade_enemy = enemyColor;
    pCar2PIf->carID = enemyCar;
    pCar2PIf->teamName = GameTable_GetTeamName2(enemyCar);
    pCar2PIf->carLevel = ptLevelIf->enmLevel;

    tTitleSelect.stage = GameTable_GetCourseIDToCDImage(ptLevelIf->stage);
    loading_visiter_set();
    GameCarCtrl_SetupBatteryDamage();
    setArcadeGameEnemyParts();
    CustomPartsToPartsIF(1, &tTitleSaveGame.arcade_tune_car2);
    TableInterface_SetTweakData();
}

/*
================
setGoldenFirstGameData

Makes the stage of the story ready that the player has chosen on the map: both cars with their parts, the course, the audience. In the event with Bob
he drives another car than his own.
================
*/
void setGoldenFirstGameData(void)
{
    StLevelData *ptLvDt;
    int bobCar_nb;
    int bobCar_color;    // our name

    GameStatusToModeIF();
    setModeIfWinCount(0);
    if (tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] == 1) {
        bobCar_nb = TableInterface_BobCar(tTitleSaveGame.select_area, tTitleSaveGame.select_stage);
        tTitleSelect.car1 = GameTable_GetCarIDToCDImage(bobCar_nb);
        bobCar_color = TableInterface_BobColor(tTitleSaveGame.select_area, tTitleSaveGame.select_stage);
        tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(bobCar_nb, bobCar_color);
    } else {
        nonReLoadCarToLoadingMode(0);
    }
    setGoldenPlayerCarIf();
    setGoldenEnemyCarIf();
    setGoldenGameEnemyParts();

    ptLvDt = TableInterface_GetTweakData();
    tTitleSaveGame.tune_enemy.body_color = getLevelDtToCpuCarColorId();
    tTitleSelect.car2 = GameTable_GetCarIDToCDImage(ptLvDt->enmCar);
    tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(ptLvDt->enmCar, ptLvDt->enmColor);
    tTitleSelect.stage = GameTable_GetCourseIDToCDImage(ptLvDt->stage);
    loading_visiter_set();
    GameCarCtrl_SetupBatteryDamage();
    TableInterface_SetTweakData();
}

/*
================
setGoldenPlayerCarIf

Hands over the player's car of the story, with the name of his club and his tuning
================
*/
void setGoldenPlayerCarIf(void)
{
    StCARIF *ptCarIf;

    ptCarIf = TableInterface_Car(0);
    ptCarIf->carID = GameTable_GetCarCDImageToID(tTitleSelect.car1);
    ptCarIf->teamName = tTitleSaveGame.club_name;
    ptCarIf->playerID = 0;
    ptCarIf->isCpu = 0;
    CustomPartsToPartsIF(0, &tTitleSaveGame.tune_status);
}

/*
================
setGoldenEnemyCarIf

Hands over the opponent's car of the story, as the table of the stage says
================
*/
void setGoldenEnemyCarIf(void)
{
    StLevelData *ptLvDt;
    StCARIF *ptCarIf;

    ptLvDt = TableInterface_GetTweakData();
    ptCarIf = TableInterface_Car(1);
    ptCarIf->carID = ptLvDt->enmCar;
    ptCarIf->teamName = GameTable_GetTeamName2(ptCarIf->carID);
    ptCarIf->playerID = 1;
    ptCarIf->isCpu = 1;
    ptCarIf->carLevel = ptLvDt->enmLevel;
}

/*
================
setGoldenNextGameData

Makes the next round of a stage of the story ready: another opponent, and the player's car keeps a part of its damage
================
*/
void setGoldenNextGameData(void)
{
    GameStatusToModeIF();
    GameCarCtrl_RestoreBatteryDamage();
    setGoldenEnemyCarIf();
    setGoldenGameEnemyParts();
    tTitleSaveGame.tune_enemy.body_color = getLevelDtToCpuCarColorId();
    tTitleSelect.car2 = GameTable_GetCarIDToCDImage(getLevelDtToCpuCarId());
    tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(getLevelDtToCpuCarId(), getLevelDtToCpuCarColorId());
    tTitleSelect.stage = GameTable_GetCourseIDToCDImage(getLevelDtToStageId());
    loading_visiter_set();
    TableInterface_SetTweakData();
}

/*
================
setAdvertiseParts

Gives both cars of the game that plays by itself the parts of the last area, drawn by lot
================
*/
void setAdvertiseParts(void)
{
    StViewTuning tViewParts;

    tViewParts = GameCarTable_GetEnemyTunePartsSet(GT_RESOURCE_AREA_RADICAL, rand() % 4);
    tTitleSaveGame.arcade_tune_car1.wheel = tViewParts.wheel;
    tTitleSaveGame.arcade_tune_car1.wheel_wick = tViewParts.wheel_wick;
    tTitleSaveGame.arcade_tune_car1.engin = tViewParts.engin;
    tTitleSaveGame.arcade_tune_car1.TF_lv4 = tViewParts.TF_lv4;
    tTitleSaveGame.arcade_tune_car1.TF_lv5 = tViewParts.TF_lv5;
    tTitleSaveGame.arcade_tune_car1.paint[0] = tViewParts.paint[0];
    tTitleSaveGame.arcade_tune_car1.paint[1] = tViewParts.paint[1];
    tTitleSaveGame.arcade_tune_car1.paint[2] = tViewParts.paint[2];
    tTitleSaveGame.arcade_tune_car1.fender_skirt = tViewParts.fender_skirt;
    tTitleSaveGame.arcade_tune_car1.c_kit = tViewParts.c_kit;
    tTitleSaveGame.arcade_tune_car1.antenna = tViewParts.antenna;
    tTitleSaveGame.arcade_tune_car1.choped = tViewParts.choped;
    tTitleSaveGame.arcade_tune_car1.accessary = tViewParts.accessary;
    tTitleSaveGame.arcade_tune_car1.body_color = 1;

    tViewParts = GameCarTable_GetEnemyTunePartsSet(GT_RESOURCE_AREA_RADICAL, rand() % 4);
    tTitleSaveGame.arcade_tune_car2.wheel = tViewParts.wheel;
    tTitleSaveGame.arcade_tune_car2.wheel_wick = tViewParts.wheel_wick;
    tTitleSaveGame.arcade_tune_car2.engin = tViewParts.engin;
    tTitleSaveGame.arcade_tune_car2.TF_lv4 = tViewParts.TF_lv4;
    tTitleSaveGame.arcade_tune_car2.TF_lv5 = tViewParts.TF_lv5;
    tTitleSaveGame.arcade_tune_car2.paint[0] = tViewParts.paint[0];
    tTitleSaveGame.arcade_tune_car2.paint[1] = tViewParts.paint[1];
    tTitleSaveGame.arcade_tune_car2.paint[2] = tViewParts.paint[2];
    tTitleSaveGame.arcade_tune_car2.fender_skirt = tViewParts.fender_skirt;
    tTitleSaveGame.arcade_tune_car2.c_kit = tViewParts.c_kit;
    tTitleSaveGame.arcade_tune_car2.antenna = tViewParts.antenna;
    tTitleSaveGame.arcade_tune_car2.choped = tViewParts.choped;
    tTitleSaveGame.arcade_tune_car2.accessary = tViewParts.accessary;
    tTitleSaveGame.arcade_tune_car2.body_color = 1;
}

/*
================
setArcadeGamePlayerParts

Gives a player's car of the arcade game the parts of the last area, drawn by lot
================
*/
void setArcadeGamePlayerParts(StGameTitle_TuneStatus *ptTuneStatus)
{
    StViewTuning tViewParts;

    tViewParts = GameCarTable_GetEnemyTunePartsSet(GT_RESOURCE_AREA_RADICAL, rand() % 4);
    ptTuneStatus->wheel = tViewParts.wheel;
    ptTuneStatus->wheel_wick = tViewParts.wheel_wick;
    ptTuneStatus->engin = tViewParts.engin;
    ptTuneStatus->TF_lv4 = tViewParts.TF_lv4;
    ptTuneStatus->TF_lv5 = tViewParts.TF_lv5;
    ptTuneStatus->paint[0] = tViewParts.paint[0];
    ptTuneStatus->paint[1] = tViewParts.paint[1];
    ptTuneStatus->paint[2] = tViewParts.paint[2];
    ptTuneStatus->fender_skirt = tViewParts.fender_skirt;
    ptTuneStatus->c_kit = tViewParts.c_kit;
    ptTuneStatus->antenna = tViewParts.antenna;
    ptTuneStatus->choped = tViewParts.choped;
    ptTuneStatus->accessary = tViewParts.accessary;
    ptTuneStatus->body_color = 1;
}

/*
================
setArcadeGameEnemyParts

Gives the opponent's car of the arcade game parts drawn by lot, those of a higher area the more the player has won
================
*/
void setArcadeGameEnemyParts(void)
{
    StViewTuning tViewParts;
    int partsLv;

    partsLv = getModeIfWinCount();
    if (partsLv > GT_RESOURCE_AREA_RADICAL) {
        partsLv = GT_RESOURCE_AREA_RADICAL;
    }
    tViewParts = GameCarTable_GetEnemyTunePartsSet(partsLv, rand() % 4);
    tTitleSaveGame.arcade_tune_car2.wheel = tViewParts.wheel;
    tTitleSaveGame.arcade_tune_car2.wheel_wick = tViewParts.wheel_wick;
    tTitleSaveGame.arcade_tune_car2.engin = tViewParts.engin;
    tTitleSaveGame.arcade_tune_car2.TF_lv4 = tViewParts.TF_lv4;
    tTitleSaveGame.arcade_tune_car2.TF_lv5 = tViewParts.TF_lv5;
    tTitleSaveGame.arcade_tune_car2.paint[0] = tViewParts.paint[0];
    tTitleSaveGame.arcade_tune_car2.paint[1] = tViewParts.paint[1];
    tTitleSaveGame.arcade_tune_car2.paint[2] = tViewParts.paint[2];
    tTitleSaveGame.arcade_tune_car2.fender_skirt = tViewParts.fender_skirt;
    tTitleSaveGame.arcade_tune_car2.c_kit = tViewParts.c_kit;
    tTitleSaveGame.arcade_tune_car2.antenna = tViewParts.antenna;
    tTitleSaveGame.arcade_tune_car2.choped = tViewParts.choped;
    tTitleSaveGame.arcade_tune_car2.accessary = tViewParts.accessary;
    tTitleSaveGame.arcade_tune_car2.body_color = 1;
}

/*
================
setGoldenGameEnemyParts

Gives the opponent's car of the story parts of its area, drawn by lot, special tricks included
================
*/
void setGoldenGameEnemyParts(void)
{
    StViewTuning tViewParts;

    tViewParts = GameCarTable_GetEnemyTunePartsSet(tTitleSaveGame.select_area, rand() % 4);
    tTitleSaveGame.tune_enemy.wheel = tViewParts.wheel;
    tTitleSaveGame.tune_enemy.wheel_wick = tViewParts.wheel_wick;
    tTitleSaveGame.tune_enemy.engin = tViewParts.engin;
    tTitleSaveGame.tune_enemy.TF_lv4 = tViewParts.TF_lv4;
    tTitleSaveGame.tune_enemy.TF_lv5 = tViewParts.TF_lv5;
    tTitleSaveGame.tune_enemy.paint[0] = tViewParts.paint[0];
    tTitleSaveGame.tune_enemy.paint[1] = tViewParts.paint[1];
    tTitleSaveGame.tune_enemy.paint[2] = tViewParts.paint[2];
    tTitleSaveGame.tune_enemy.fender_skirt = tViewParts.fender_skirt;
    tTitleSaveGame.tune_enemy.c_kit = tViewParts.c_kit;
    tTitleSaveGame.tune_enemy.antenna = tViewParts.antenna;
    tTitleSaveGame.tune_enemy.choped = tViewParts.choped;
    tTitleSaveGame.tune_enemy.accessary = tViewParts.accessary;
    tTitleSaveGame.tune_enemy.body_color = 1;
    tTitleSaveGame.tune_enemy.etc_front = tViewParts.frontSpecial;
    tTitleSaveGame.tune_enemy.etc_rear = tViewParts.rearSpecial;
}
