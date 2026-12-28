// game.c -- the status of the game that is saved on the memory card, tTitleSaveGame: a new game, the settings, the fans, and how often the player has
// lost

#include "common.h"

StGameTitle_Select tTitleSelect;
StGameTitle_SaveGame tTitleSaveGame;
StGameTitle_MuralPaint tTitleMuralPaint;
StImageTrans tMuralITrans;
static StArcadeLostStatus tArcadeLost;

/*
================
GameTitle_init

Sets everything that belongs to a game to its first values, when the program starts
================
*/
void GameTitle_init(void)
{
    int cnt;

    GameTitle_resetConfig();
    loading_status_init();
    GameTitle_reset();
    for (cnt = 0; cnt < GT_RESOURCE_AREA_MAX; cnt++) {
        memset(&tTitleSaveGame.stagemap_status[cnt], 0, sizeof(StGameTitle_StageStatus));
    }
    memset(&tTitleMuralPaint, -1, sizeof(tTitleMuralPaint));
    memset(&tTitleSelect, 0, sizeof(tTitleSelect));
    memset(&tSG_Car, 0, sizeof(tSG_Car));
    memset(&tSG_Car2, 0, sizeof(tSG_Car2));
}

/*
================
GameTitle_reset

Begins both the story and the arcade game anew
================
*/
void GameTitle_reset(void)
{
    GameTitle_Scenario_reset();
    GameTitle_Arcade_reset();
}

/*
================
GameTitle_Scenario_reset

Begins the story anew: 2,000 dollars, no fans, and a car without tuning. A 1 in choice_wheel, choice_bdyClr and choice_mural is a part that the shop
doesn't have until the player has won it.
================
*/
void GameTitle_Scenario_reset(void)
{
    tTitleSaveGame.select_area = 0;
    tTitleSaveGame.select_stage = 0;
    ResetAllAreaFan();
    memset(tTitleSaveGame.club_name, 0, 4);
    tTitleSaveGame.fan = 0;
    tTitleSaveGame.radical = 0;
    tTitleSaveGame.money = 2000;
    tTitleSaveGame.continu = 0;
    memset(tTitleSaveGame.bobEvent, 0, sizeof(tTitleSaveGame.bobEvent));
    memset(tTitleSaveGame.addParts, 0, sizeof(tTitleSaveGame.addParts));
    memset(&tTitleSaveGame.tune_status, 0, sizeof(tTitleSaveGame.tune_status));
    tTitleSaveGame.tune_status.hydr_limit = 2;
    tTitleSaveGame.tune_status.battery_limit = 1;
    tTitleSaveGame.tune_status.f_custom_limit = 1;
    tTitleSaveGame.tune_status.r_custom_limit = 1;
    tTitleSaveGame.tune_status.suspension_limit = 1;
    memset(tTitleSaveGame.stagemap_status, 0, sizeof(tTitleSaveGame.stagemap_status));

    tTitleSaveGame.tune_status.choice_wheel[kWHELL_04] = 1;
    tTitleSaveGame.tune_status.choice_bdyClr[kBDYCLR_LIME] = 1;
    tTitleSaveGame.tune_status.choice_bdyClr[kBDYCLR_PURPLE] = 1;

    tTitleSaveGame.tune_status.choice_mural[kMURAL_DEMON03] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_DEMON04] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL01] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL03] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL08] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_LANDSCA01] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_MARIA01] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_MEN01] = 1;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_PHOENIX01] = 1;
}

/*
================
GameTitle_Arcade_reset

Begins the arcade game anew: both cars without tuning, nothing lost
================
*/
void GameTitle_Arcade_reset(void)
{
    memset(&tTitleSaveGame.arcade_tune_car1, 0, sizeof(tTitleSaveGame.arcade_tune_car1));
    memset(&tTitleSaveGame.arcade_tune_car2, 0, sizeof(tTitleSaveGame.arcade_tune_car2));
    tTitleSaveGame.training_flag = 0;
    Arcade_LostResult_init();
}

/*
================
GameTitle_resetConfig

Sets the options of the player to their first values: stereo, vibration, volumes of 20
================
*/
void GameTitle_resetConfig(void)
{
    StGameTitle_Config *pConfig;

    pConfig = &tTitleSaveGame.config;
    memset(pConfig, 0, sizeof(StGameTitle_Config));
    pConfig->IsStereo = 1;
    pConfig->useVibe = 1;
    pConfig->useAutoAnalog = 1;
    pConfig->usePadPress = 0;
    pConfig->difficulty = 0;
    pConfig->Master_Volume = 20;
    pConfig->Music_Volume = 20;
    pConfig->SE_Volume = 20;
    pConfig->Mute = 0;
}

/*
================
GameTitle_ScenarioEventPlayMax

Returns how often the event of the present area has to be won, see TableInterface_ScenarioEventMax()
================
*/
int GameTitle_ScenarioEventPlayMax(void)
{
    return TableInterface_ScenarioEventMax(tTitleSaveGame.select_area);
}

/*
================
GameTitle_ScenarioEventPlayNow

Returns how often the event of the present area has been won
================
*/
int GameTitle_ScenarioEventPlayNow(void)
{
    StMODEIF_SCENARIO *pScenario = TableInterface_ScenarioMode();    // our name

    return pScenario->playCount;
}

/*
================
GameTitle_BaseFan

Returns how many fans the player needs to get into the present area
================
*/
int GameTitle_BaseFan(void)
{
    int area = TableInterface_CurrentArea();    // our name

    return GetClearFansOfBackArea(area);
}

/*
================
GameTitle_TotalFan

Returns how many fans the player has in the areas up to the present one
================
*/
int GameTitle_TotalFan(void)
{
    int area = TableInterface_CurrentArea();    // our name

    return GetTotalFansOfBackArea(area);
}

/*
================
GameTitle_TotalEnemyFan

Returns how many fans the opponent has: of the people whom the player needs besides those of the area's beginning, as large a part as there are rounds
of the event left, all of them in the last round
================
*/
int GameTitle_TotalEnemyFan(void)
{
    int area;
    int baseFan;
    int decFan;
    int scenarioCount;

    area = TableInterface_CurrentArea();
    GameTitle_ScenarioEventPlayNow();
    baseFan = GetClearFansOfBackArea(area);
    decFan = GetTotalGalleryOfBackArea(area) - baseFan;
    scenarioCount = TableInterface_ScenarioEventPlayMax() - TableInterface_ScenarioPlayCount();
    if (scenarioCount == 0) {
        printf("divide Error !! \n playCount=%d,EventMaxCount=%d\n", TableInterface_ScenarioEventPlayMax(), TableInterface_ScenarioPlayCount());
        scenarioCount = 1;
    }
    decFan /= scenarioCount;
    return decFan + baseFan;
}

/*
================
Arcade_LostResult_init

Forgets how often the player has lost in the arcade game
================
*/
void Arcade_LostResult_init(void)
{
    memset(&tArcadeLost, 0, sizeof(tArcadeLost));
}

/*
================
ArcadeLostAddCnt

Counts a lost game of the arcade: the hopping game by itself, the three dancing games together
================
*/
void ArcadeLostAddCnt(int gameMode)
{
    switch (gameMode) {
    case GT_RESOURCE_ARCADE_GAMEPLAY_HOP:
        tArcadeLost.HopLostCnt++;
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_DANCE:
    case GT_RESOURCE_ARCADE_GAMEPLAY_RADICAL:
    case GT_RESOURCE_ARCADE_GAMEPLAY_UNLIMITED:
        tArcadeLost.DanceLostCnt++;
        break;
    }
    printf("hop lost %d\n", tArcadeLost.HopLostCnt);
    printf("dance lost %d\n", tArcadeLost.DanceLostCnt);
}

/*
================
getArcade_HopLostCnt

Returns how often the player has lost in the hopping game of the arcade
================
*/
int getArcade_HopLostCnt(void)
{
    return tArcadeLost.HopLostCnt;
}

/*
================
getArcade_DanceLostCnt

The same for the dancing games. Nothing in the game calls it.
================
*/
int getArcade_DanceLostCnt(void)
{
    return tArcadeLost.DanceLostCnt;
}

/*
================
setArcadeLostCnt

Sets both numbers. Only the menu for tests does that.
================
*/
void setArcadeLostCnt(int cnt)
{
    tArcadeLost.HopLostCnt = cnt;
    tArcadeLost.DanceLostCnt = cnt;
}

/*
================
debug_FullPartsSel

Puts all parts into the shop that the player would have to win first. A secret code in the home menu does that.
================
*/
void debug_FullPartsSel(void)
{
    tTitleSaveGame.tune_status.choice_wheel[kWHELL_04] = 0;
    tTitleSaveGame.tune_status.choice_bdyClr[kBDYCLR_LIME] = 0;
    tTitleSaveGame.tune_status.choice_bdyClr[kBDYCLR_PURPLE] = 0;

    tTitleSaveGame.tune_status.choice_mural[kMURAL_DEMON03] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_DEMON04] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL01] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL03] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL08] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_LANDSCA01] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_MARIA01] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_MEN01] = 0;
    tTitleSaveGame.tune_status.choice_mural[kMURAL_PHOENIX01] = 0;
}
