// tableiface.c -- what is being played: the mode, the area, the stage, the course, both cars with their parts, and the result. The menus fill this
// in, the games ask for it

#include "common.h"

static void TableInterface_SetTweekData_Scenario_Car(int playerID, StLevelData *pLevel);
static void TableInterface_SetTweekData_Arcade_Car(int playerID, StLevelData *pLevel);
static int ConvertCourceIDToScenarioArea(int courseID);
static int ConvertCourceIDToScenarioStage(int courseID);
StMODEIF s_modeIF;
StCOURSEIF s_courseIF;
StCARIF s_carIF[2];
StCAROBJ s_carobj[2];
StRESULTIF s_resultIF;

/*
================
TableInterface_IsGameMode

Returns GT_GAMEMODE_SCENARIO in the story and GT_GAMEMODE_ARCADE in the arcade game
================
*/
int TableInterface_IsGameMode(void)
{
    return s_modeIF.gameMode;
}

/*
================
TableInterface_IsBobEvent

Returns whether the stage of the story is played as the extra event with Bob
================
*/
int TableInterface_IsBobEvent(void)
{
    return s_modeIF.scenario.isBobEvent;
}

static int bobEvent_area1_myCar[] = { GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_D_21, GT_CONTENTS_CAR_D_21, GT_CONTENTS_CAR_NONE };

static int bobEvent_area2_myCar[] = { GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_D_21, GT_CONTENTS_CAR_D_21, GT_CONTENTS_CAR_NONE };

static int bobEvent_area3_myCar[] = { GT_CONTENTS_CAR_TOUN, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE };

static int bobEvent_area3_myCar2[] = { GT_CONTENTS_CAR_IMP58, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE };

static int bobEvent_area4_myCar[] = { GT_CONTENTS_CAR_GANG, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE };

static int bobEvent_area5_myCar[] = { GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_NONE, GT_CONTENTS_CAR_D_21 };

/*
================
TableInterface_BobCar

Returns the car that the player drives in the event with Bob, or -1. In the third area it is another one after its stages have been won.
================
*/
int TableInterface_BobCar(int area, int stage)
{
    int *myCar;

    myCar = &bobEvent_area1_myCar[stage];
    switch (area) {
    case GT_RESOURCE_AREA_BEGINER:
    default:
        myCar = &bobEvent_area1_myCar[stage];
        break;
    case GT_RESOURCE_AREA_MINOR:
        myCar = &bobEvent_area2_myCar[stage];
        break;
    case GT_RESOURCE_AREA_MAJOR:
        if (tTitleSaveGame.stagemap_status[area].hop_clear != 0) {
            myCar = &bobEvent_area3_myCar[stage];
        }
        if (tTitleSaveGame.stagemap_status[area].dance_clear != 0) {
            myCar = &bobEvent_area3_myCar2[stage];
        }
        break;
    case GT_RESOURCE_AREA_SLUM:
        myCar = &bobEvent_area4_myCar[stage];
        break;
    case GT_RESOURCE_AREA_RADICAL:
        myCar = &bobEvent_area5_myCar[stage];
        break;
    }
    return *myCar;
}

/*
================
TableInterface_BobColor

Returns the colour of that car
================
*/
int TableInterface_BobColor(int area, int stage)
{
    int ret;

    ret = 0;
    switch (area) {
    case GT_RESOURCE_AREA_BEGINER:
        break;
    case GT_RESOURCE_AREA_MINOR:
        break;
    case GT_RESOURCE_AREA_MAJOR:
        ret = 1;
        break;
    case GT_RESOURCE_AREA_SLUM:
        break;
    case GT_RESOURCE_AREA_RADICAL:
        break;
    }
    return ret;
}

/*
================
TableInterface_IsTraningMode

Returns whether the training area of the story is being played. Nothing in the game calls it.
================
*/
int TableInterface_IsTraningMode(void)
{
    int ret;    // our name

    if (s_modeIF.gameMode != GT_GAMEMODE_SCENARIO) {
        return 0;
    }
    ret = s_modeIF.scenario.area == GT_RESOUTCE_AREA_TRANING;
    return ret;
}

/*
================
TableInterface_Mode

Returns the mode with all that belongs to it, to read or to fill in
================
*/
StMODEIF *TableInterface_Mode(void)
{
    return &s_modeIF;
}

/*
================
TableInterface_ArcadeMode

The same for the arcade game: its `mode` is one of the four games, `playCount` the number of the stage
================
*/
StMODEIF_ARCADE *TableInterface_ArcadeMode(void)
{
    return &s_modeIF.arcade;
}

/*
================
TableInterface_ScenarioMode

The same for the story: `playCount` says how often the stage has been won
================
*/
StMODEIF_SCENARIO *TableInterface_ScenarioMode(void)
{
    return &s_modeIF.scenario;
}

/*
================
TableInterface_ScenarioCurrentArea

Returns the area of the story. Nothing in the game calls it.
================
*/
int TableInterface_ScenarioCurrentArea(void)
{
    int ret;    // our name

    ret = s_modeIF.scenario.area;
    return ret;
}

/*
================
TableInterface_ScenarioCurrentStage

Returns the stage of the story. Nothing in the game calls it.
================
*/
int TableInterface_ScenarioCurrentStage(void)
{
    int ret;    // our name

    ret = s_modeIF.scenario.stage;
    return ret;
}

/*
================
TableInterface_ArcadeCurrentArea

Returns the area of the arcade game. Nothing in the game calls it.
================
*/
int TableInterface_ArcadeCurrentArea(void)
{
    int ret;    // our name

    ret = s_modeIF.arcade.area;
    return ret;
}

/*
================
TableInterface_ArcadeCurrentStage

Returns the stage of the arcade game. Nothing in the game calls it.
================
*/
int TableInterface_ArcadeCurrentStage(void)
{
    int ret;    // our name

    ret = s_modeIF.arcade.stage;
    return ret;
}

/*
================
TableInterface_Course

Returns the course and its music. Nothing in the game calls it.
================
*/
StCOURSEIF *TableInterface_Course(void)
{
    return &s_courseIF;
}

/*
================
TableInterface_CurrentArea

Returns the area that is being played, one of GT_RESOURCE_AREA_..., in the story and in the arcade game
================
*/
int TableInterface_CurrentArea(void)
{
    int ret;

    if (s_modeIF.gameMode != GT_GAMEMODE_SCENARIO) {
        ret = s_modeIF.arcade.area;
    } else {
        ret = s_modeIF.scenario.area;
    }
    return ret;
}

/*
================
TableInterface_CurrentStage

Returns the stage that is being played, one of GT_RESOURCE_SCENARIO_STAGE_... The arcade game sets it, too
================
*/
int TableInterface_CurrentStage(void)
{
    int ret;    // our name

    ret = s_modeIF.scenario.stage;
    return ret;
}

/*
================
TableInterface_CurrentCourseID

Returns the course that is being played, one of GT_CONTENTS_COURSE_.
================
*/
int TableInterface_CurrentCourseID(void)
{
    return s_courseIF.courseID;
}

/*
================
TableInterface_CurrentCourseCDImage

Returns the file with the model of the course. Nothing in the game calls it.
================
*/
int TableInterface_CurrentCourseCDImage(void)
{
    return GameTable_GetCourseIDToCDImage(s_courseIF.courseID);
}

/*
================
TableInterface_Arcade

Returns the number of the stage in the arcade game, 0 for the first
================
*/
int TableInterface_Arcade(void)
{
    return s_modeIF.arcade.playCount;
}

/*
================
TableInterface_ArcadePlayMax

Returns how many stages of an arcade game follow the first one
================
*/
int TableInterface_ArcadePlayMax(int gamePlay)
{
    int ret;

    switch (gamePlay) {
    case GT_RESOURCE_ARCADE_GAMEPLAY_HOP:
    default:
        ret = 4;
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_DANCE:
        ret = 4;
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_RADICAL:
        ret = 4;
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_UNLIMITED:
        ret = 5;
        break;
    }
    return ret;
}

/*
================
TableInterface_ScenarioPlayCount

Returns how often the present stage of the story has been won
================
*/
int TableInterface_ScenarioPlayCount(void)
{
    return s_modeIF.scenario.playCount;
}

/*
================
TableInterface_ScenarioEventMax

Returns how often the event of an area, its fourth stage, has to be won
================
*/
int TableInterface_ScenarioEventMax(int area)
{
    int ret;

    switch (area) {
    case GT_RESOUTCE_AREA_TRANING:
    default:
        ret = 0;
        break;
    case GT_RESOURCE_AREA_BEGINER:
    case GT_RESOURCE_AREA_MINOR:
    case GT_RESOURCE_AREA_MAJOR:
        ret = 3;
        break;
    case GT_RESOURCE_AREA_SLUM:
        ret = 4;
        break;
    case GT_RESOURCE_AREA_RADICAL:
        ret = 5;
        break;
    }
    return ret;
}

/*
================
TableInterface_ScenarioEventPlayMax

The same for the present area
================
*/
int TableInterface_ScenarioEventPlayMax(void)
{
    int area = TableInterface_CurrentArea();    // our name

    return TableInterface_ScenarioEventMax(area);
}

/*
================
TableInterface_ScenarioEventPlayNow

Returns the number of the present round of the event, 1 for the first. Nothing in the game calls it.
================
*/
int TableInterface_ScenarioEventPlayNow(void)
{
    return s_modeIF.scenario.playCount + 1;
}

/*
================
TableInterface_Car

Returns what is known of a player's car, to read or to fill in. playerID is 0 for the first player and 1 for the second
================
*/
StCARIF *TableInterface_Car(int playerID)
{
    return &s_carIF[playerID];
}

/*
================
TableInterface_Parts

Returns the parts of a car
================
*/
StPARTSIF *TableInterface_Parts(StCARIF *carIF)
{
    return &carIF->parts;
}

/*
================
TableInterface_Parts_SpecialParts

Returns the special trick at the front (0) or at the rear (1) of a player's car, one of GT_RESOURCE_SPECIAL_..., or -1
================
*/
int TableInterface_Parts_SpecialParts(int playerID, int frontOrRear)
{
    StCARIF *cif;    // our name
    StPARTSIF *pif;
    int ret;

    cif = TableInterface_Car(playerID);
    pif = TableInterface_Parts(cif);
    ret = GT_RESOURCE_SPECIAL_NONE;
    if (frontOrRear == 0) {
        ret = pif->frontSpecial;
    } else if (frontOrRear == 1) {
        ret = pif->rearSpecial;
    }
    return ret;
}

/*
================
TableInterface_Result

Returns the result of the last game, to read or to fill in
================
*/
StRESULTIF *TableInterface_Result(void)
{
    return &s_resultIF;
}

/*
================
TableInterface_GetCarMax

Returns the list of what the cars have done in the dancing game, see StCARMAXIF
================
*/
StCARMAXIF *TableInterface_GetCarMax(void)
{
    StRESULTIF *pResult = TableInterface_Result();    // our name

    return &pResult->carMax;
}

/*
================
TableInterface_ResetResultCarMax

Empties that list
================
*/
void TableInterface_ResetResultCarMax(void)
{
    StCARMAXIF *pCarMax = TableInterface_GetCarMax();    // our name

    memset(pCarMax, 0, sizeof(StCARMAXIF));
}

/*
================
TableInterface_SetTweekData_Scenario_Car

Gives the opponent of the story the parts that belong to the level of his car. The player keeps his own.
================
*/
static void TableInterface_SetTweekData_Scenario_Car(int playerID, StLevelData *pLevel)
{
    StCARLEVELIF *pCarLev;
    StCARIF *pCarIF;
    StPARTSIF *pPartsIF;

    if (playerID == 1) {
        pCarIF = &s_carIF[playerID];
        pCarLev = TableInterface_GetEnemyCarLevel(pCarIF->carLevel);
        pPartsIF = TableInterface_Parts(pCarIF);
        pPartsIF->frontCustom = pCarLev->frontLevel;
        pPartsIF->rearCustom = pCarLev->rearLevel;
        pPartsIF->hydroID = pCarLev->hydro;
        pPartsIF->batteryID = pCarLev->battery;
        pPartsIF->susID = pCarLev->sus;
        pCarIF->playerID = playerID;
    }
}

/*
================
TableInterface_SetTweekData_Arcade_Car

Gives a car of the arcade game the parts that belong to its level
================
*/
static void TableInterface_SetTweekData_Arcade_Car(int playerID, StLevelData *pLevel)
{
    StCARLEVELIF *pCarLev;
    StCARIF *pCarIF;
    StPARTSIF *pPartsIF;

    pCarIF = &s_carIF[playerID];
    if (TableInterface_IsCPU(playerID)) {
        pCarLev = TableInterface_GetEnemyCarLevel(pCarIF->carLevel);
    } else {
        pCarLev = TableInterface_GetMyCarLevel(pCarIF->carLevel);
    }
    pPartsIF = TableInterface_Parts(pCarIF);
    pPartsIF->frontCustom = pCarLev->frontLevel;
    pPartsIF->rearCustom = pCarLev->rearLevel;
    pPartsIF->hydroID = pCarLev->hydro;
    pPartsIF->batteryID = pCarLev->battery;
    pPartsIF->susID = pCarLev->sus;
    printf("arcade ; el=%d,fl=%d,rl=%d,hy=%d,bat=%d,sus=%d\n", pCarIF->carLevel, pPartsIF->frontCustom, pPartsIF->rearCustom, pPartsIF->hydroID,
            pPartsIF->batteryID, pPartsIF->susID);
    pCarIF->playerID = playerID;
}

/*
================
TableInterface_GetTweakData

Returns the table of the present stage with what TableInterface_CreateGameTable() has drawn by lot: course, music, opponent, dance steps
================
*/
StLevelData *TableInterface_GetTweakData(void)
{
    StLevelData *pLevel;

    if (s_modeIF.gameMode == GT_GAMEMODE_SCENARIO) {
        pLevel = GetGameTable(GT_GAMEMODE_SCENARIO, s_modeIF.gamePlay, s_modeIF.scenario.area, s_modeIF.scenario.stage);
    } else {
        int gameMode = s_modeIF.gameMode;    // our name
        int gamePlay = s_modeIF.gamePlay;
        int area;
        int stage;

        if (TableInterface_IsCPU(1) == 1) {
            area = s_modeIF.arcade.mode;
            stage = RndGen() % 5;
        } else {
            area = s_modeIF.arcade.mode;
            stage = s_modeIF.arcade.playCount;
        }
        pLevel = GetGameTable(gameMode, gamePlay, area, stage);
    }
    return pLevel;
}

/*
================
TitleSaveGame_Convert_SpecialResource_Front

Turns the special part at the front as the shop counts them, kETC_..., into the special trick, GT_RESOURCE_SPECIAL_... Returns 0
================
*/
int TitleSaveGame_Convert_SpecialResource_Front(StPARTSIF *pif, int *pTarget)
{
    int ret = 0;    // our name

    pif->frontSpecial = GT_RESOURCE_SPECIAL_NONE;
    switch (*pTarget) {
    case kETC_F_NON:
    default:
        pif->frontSpecial = GT_RESOURCE_SPECIAL_NONE;
        break;
    case kETC_ITALY:
        pif->frontSpecial = GT_RESOURCE_SPECIAL_ITALY;
        break;
    case kETC_FRANCE:
        pif->frontSpecial = GT_RESOURCE_SPECIAL_FRANCE;
        break;
    case kETC_USA:
        pif->frontSpecial = GT_RESOURCE_SPECIAL_USA;
        break;
    }
    return ret;
}

/*
================
TitleSaveGame_Convert_SpecialResource_Rear

The same for the part at the rear
================
*/
int TitleSaveGame_Convert_SpecialResource_Rear(StPARTSIF *pif, int *pTarget)
{
    int ret = 0;    // our name

    pif->rearSpecial = GT_RESOURCE_SPECIAL_NONE;
    switch (*pTarget) {
    case kETC_R_NON:
    default:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_NONE;
        break;
    case kETC_FIREWORK:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_FIREWORK;
        break;
    case kETC_BALLOON:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_BALOON;
        break;
    case kETC_PSTORM_STEAM:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_STORMSTEAM;
        break;
    case kETC_GODBALLOON:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_GODBALLOON;
        break;
    case kETC_MANTA:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_MANTA;
        break;
    case kETC_PANDA:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_PANDA;
        break;
    case kETC_CLOWN:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_CLOWN;
        break;
    case kETC_PSTORM_PIGEON:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_STORM_PIGEON;
        break;
    case kETC_BALLOON_PIGEON:
        pif->rearSpecial = GT_RESOURCE_SPECIAL_BALOON_PIGEON;
        break;
    }
    return ret;
}

/*
================
ConvertCourceIDToScenarioArea

Returns the area that a course lies in, or -1
================
*/
static int ConvertCourceIDToScenarioArea(int courseID)
{
    int ret;

    ret = GT_RESOURCE_AREA_NONE;
    switch (courseID) {
    case GT_CONTENTS_COURSE_SUNDAY_STREET:
    case GT_CONTENTS_COURSE_SUNDAY_FORUM1:
    case GT_CONTENTS_COURSE_SUNDAY_FORUM2:
    case GT_CONTENTS_COURSE_COUNTRY_PARK:
        ret = GT_RESOURCE_AREA_BEGINER;
        break;
    case GT_CONTENTS_COURSE_DOWNTOWN_STREET:
    case GT_CONTENTS_COURSE_TOWN_PARK1:
    case GT_CONTENTS_COURSE_TOWN_PARK2:
    case GT_CONTENTS_COURSE_CONVENTION_HALL:
        ret = GT_RESOURCE_AREA_MINOR;
        break;
    case GT_CONTENTS_COURSE_BAYSIDE_STREET:
    case GT_CONTENTS_COURSE_MARIN_PARK1:
    case GT_CONTENTS_COURSE_MARIN_PARK2:
    case GT_CONTENTS_COURSE_MARIN_HALL:
        ret = GT_RESOURCE_AREA_MAJOR;
        break;
    case GT_CONTENTS_COURSE_SLUM_STREET:
    case GT_CONTENTS_COURSE_SLUM_PARK1:
    case GT_CONTENTS_COURSE_SLUM_PARK2:
    case GT_CONTENTS_COURSE_OUTLOW_HALL:
        ret = GT_RESOURCE_AREA_SLUM;
        break;
    case GT_CONTENTS_COURSE_RADICAL_STREET:
    case GT_CONTENTS_COURSE_SUPER_FORUM1:
    case GT_CONTENTS_COURSE_SUPER_FORUM2:
    case GT_CONTENTS_COURSE_SUPER_SHOWARENA:
        ret = GT_RESOURCE_AREA_RADICAL;
        break;
    }
    return ret;
}

/*
================
ConvertCourceIDToScenarioStage

Returns which stage of its area a course is, or -1
================
*/
static int ConvertCourceIDToScenarioStage(int courseID)
{
    int ret;

    ret = GT_RESOURCE_SCENARIO_STAGE_NONE;
    switch (courseID) {
    case GT_CONTENTS_COURSE_SUNDAY_STREET:
    case GT_CONTENTS_COURSE_DOWNTOWN_STREET:
    case GT_CONTENTS_COURSE_BAYSIDE_STREET:
    case GT_CONTENTS_COURSE_SLUM_STREET:
    case GT_CONTENTS_COURSE_RADICAL_STREET:
        ret = GT_RESOURCE_SCENARIO_STAGE_STREET;
        break;
    case GT_CONTENTS_COURSE_SUNDAY_FORUM1:
    case GT_CONTENTS_COURSE_TOWN_PARK1:
    case GT_CONTENTS_COURSE_MARIN_PARK1:
    case GT_CONTENTS_COURSE_SLUM_PARK1:
    case GT_CONTENTS_COURSE_SUPER_FORUM1:
        ret = GT_RESOURCE_SCENARIO_STAGE_HOP;
        break;
    case GT_CONTENTS_COURSE_SUNDAY_FORUM2:
    case GT_CONTENTS_COURSE_TOWN_PARK2:
    case GT_CONTENTS_COURSE_MARIN_PARK2:
    case GT_CONTENTS_COURSE_SLUM_PARK2:
    case GT_CONTENTS_COURSE_SUPER_FORUM2:
        ret = GT_RESOURCE_SCENARIO_STAGE_DANCE;
        break;
    case GT_CONTENTS_COURSE_COUNTRY_PARK:
    case GT_CONTENTS_COURSE_CONVENTION_HALL:
    case GT_CONTENTS_COURSE_MARIN_HALL:
    case GT_CONTENTS_COURSE_OUTLOW_HALL:
    case GT_CONTENTS_COURSE_SUPER_SHOWARENA:
        ret = GT_RESOURCE_SCENARIO_STAGE_EVENT;
        break;
    }
    return ret;
}

/*
================
TableInterface_SetTweakData

Makes a game ready: takes the time, the course, the music and the prize from the table of the stage and gives both cars their parts. The menus call it
as the last thing before the game is loaded.
================
*/
void TableInterface_SetTweakData(void)
{
    StLevelData *pLevel;
    StCARIF *cif;
    StPARTSIF *pif;

    TableInterface_Mode();
    pLevel = TableInterface_GetTweakData();
    tTitleSaveGame.play_time = pLevel->round[0].time;
    s_courseIF.courseID = pLevel->stage;
    s_courseIF.bgmID = pLevel->stgMusic;
    s_resultIF.money = 0;

    if (s_modeIF.gameMode == GT_GAMEMODE_SCENARIO) {
        cif = s_carIF;
        pif = TableInterface_Parts(cif);
        TitleSaveGame_Convert_SpecialResource_Front(pif, &tTitleSaveGame.tune_status.etc_front);
        TitleSaveGame_Convert_SpecialResource_Rear(pif, &tTitleSaveGame.tune_status.etc_rear);
        pif->frontEndCustom = tTitleSaveGame.tune_status.TF_lv4;
        pif->rearEndCustom = tTitleSaveGame.tune_status.TF_lv5;
        if (tGame_status.main_game_mode == 2) {
            TableInterface_SetTweekData_Scenario_Car(0, pLevel);
        }

        pif = TableInterface_Parts(&cif[1]);
        TitleSaveGame_Convert_SpecialResource_Front(pif, &tTitleSaveGame.tune_enemy.etc_front);
        TitleSaveGame_Convert_SpecialResource_Rear(pif, &tTitleSaveGame.tune_enemy.etc_rear);
        TableInterface_SetTweekData_Scenario_Car(1, pLevel);
        s_resultIF.money = pLevel->price;
        s_modeIF.scenario.mode = s_modeIF.scenario.stage;
    } else {
        s_modeIF.arcade.area = GameTable_GetCourseIDToArea(s_courseIF.courseID);
        s_modeIF.arcade.stage = GameTable_GetCourseIDToStage(s_courseIF.courseID);
        s_modeIF.scenario.area = ConvertCourceIDToScenarioArea(s_courseIF.courseID);
        s_modeIF.scenario.stage = ConvertCourceIDToScenarioStage(s_courseIF.courseID);

        cif = s_carIF;
        pif = TableInterface_Parts(cif);
        TitleSaveGame_Convert_SpecialResource_Front(pif, &tTitleSaveGame.arcade_tune_car1.etc_front);
        TitleSaveGame_Convert_SpecialResource_Rear(pif, &tTitleSaveGame.arcade_tune_car1.etc_rear);
        TableInterface_SetTweekData_Arcade_Car(0, pLevel);

        pif = TableInterface_Parts(&cif[1]);
        TitleSaveGame_Convert_SpecialResource_Front(pif, &tTitleSaveGame.arcade_tune_car2.etc_front);
        TitleSaveGame_Convert_SpecialResource_Rear(pif, &tTitleSaveGame.arcade_tune_car2.etc_rear);
        TableInterface_SetTweekData_Arcade_Car(1, pLevel);
    }
    s_carIF[0].pCarObj = &s_carobj[0];
    s_carIF[1].pCarObj = &s_carobj[1];
}

/*
================
TableInterface_CreateGameTable

Makes the table of the present stage anew and draws what it leaves to chance. The mode has to be filled in before. The loops over the rounds have
nothing in them.
================
*/
void TableInterface_CreateGameTable(void)
{
    int cnt;
    StLevelData *pLevel;    // our name

    ReflashWorkTable();
    if (s_modeIF.gameMode == GT_GAMEMODE_SCENARIO) {
        s_modeIF.gamePlay = s_modeIF.scenario.stage;
        CreateGameTable(GT_GAMEMODE_SCENARIO, s_modeIF.gamePlay, s_modeIF.scenario.area, s_modeIF.scenario.stage);
        pLevel = TableInterface_GetTweakData();
        for (cnt = 0; cnt < pLevel->roundMax; cnt++) {
        }
    } else {
        s_modeIF.gamePlay = s_modeIF.arcade.mode;
        CreateGameTable(s_modeIF.gameMode, s_modeIF.gamePlay, s_modeIF.arcade.mode, s_modeIF.arcade.playCount);
        pLevel = TableInterface_GetTweakData();
        for (cnt = 0; cnt < pLevel->roundMax; cnt++) {
        }
    }
}

/*
================
TableInterface_ModeReset

Empties the mode
================
*/
void TableInterface_ModeReset(void)
{
    memset(&s_modeIF, 0, sizeof(s_modeIF));
}

/*
================
TableInterface_CourseReset

Empties the course
================
*/
void TableInterface_CourseReset(void)
{
    memset(&s_courseIF, 0, sizeof(s_courseIF));
}

/*
================
TableInterface_CarReset

Empties what is known of the first player's car, whatever playerID is
================
*/
void TableInterface_CarReset(int playerID)
{
    // BUG: &s_carIF[playerID] was meant
    memset(s_carIF, 0, sizeof(StCARIF));
}

/*
================
TableInterface_ResultReset

Empties the result
================
*/
void TableInterface_ResultReset(void)
{
    memset(&s_resultIF, 0, sizeof(s_resultIF));
}

/*
================
TableInterface_DataReset

Empties everything, when the program starts
================
*/
void TableInterface_DataReset(void)
{
    TableInterface_ModeReset();
    TableInterface_CarReset(0);
    TableInterface_CarReset(1);
    TableInterface_CourseReset();
    TableInterface_ResultReset();
    ReflashWorkTable();
}

/*
================
TableInterface_CarID

Returns which car a player has, one of GT_CONTENTS_CAR_.
================
*/
int TableInterface_CarID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->carID;
}

/*
================
TableInterface_CarObj

Returns the car of a player for the physics, a StCAROBJ
================
*/
void *TableInterface_CarObj(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->pCarObj;
}

/*
================
TableInterface_CarName

Returns the name of a player's car. Nothing in the game calls it.
================
*/
char *TableInterface_CarName(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->carName;
}

/*
================
TableInterface_TeamName

Returns the name of a player's team
================
*/
char *TableInterface_TeamName(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->teamName;
}

/*
================
TableInterface_IsCPU

Returns whether the program drives this car
================
*/
int TableInterface_IsCPU(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->isCpu;
}

/*
================
TableInterface_SetCPU

Says whether the program drives this car. Returns `on`.
================
*/
int TableInterface_SetCPU(int playerID, int on)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    cif->isCpu = on;
    return on;
}

/*
================
TableInterface_CPULevel

Returns `level`, which the menu for tests sets for a car that the program drives. Nothing in the game calls it.
================
*/
int TableInterface_CPULevel(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->level;
}

/*
================
TableInterface_CarLevelDelta

Returns `delta`, the second setting of that menu. Nothing in the game calls it.
================
*/
int TableInterface_CarLevelDelta(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->delta;
}

/*
================
TableInterface_CarLevelBase

The same as TableInterface_CPULevel(). Nothing in the game calls it.
================
*/
int TableInterface_CarLevelBase(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->level;
}

/*
================
TableInterface_Wheel

Returns the kind of wheels. Nothing in the game calls it.
================
*/
int TableInterface_Wheel(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.wheelID;
}

/*
================
TableInterface_FrontPicID

Returns the member frontPicID of the parts. Nothing in the game calls it.
================
*/
int TableInterface_FrontPicID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.frontPicID;
}

/*
================
TableInterface_RearPicID

Returns the member rearPicID of the parts. Nothing in the game calls it.
================
*/
int TableInterface_RearPicID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.rearPicID;
}

/*
================
TableInterface_RadicalRate

Returns the member radicalRate of the parts. Nothing in the game calls it.
================
*/
int TableInterface_RadicalRate(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.radicalRate;
}

/*
================
TableInterface_SusPartsID

Returns which springs the car has
================
*/
int TableInterface_SusPartsID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.susID;
}

/*
================
TableInterface_HydroPartsID

Returns which hydraulics the car has
================
*/
int TableInterface_HydroPartsID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.hydroID;
}

/*
================
TableInterface_BatteryPartsID

Returns which battery the car has
================
*/
int TableInterface_BatteryPartsID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.batteryID;
}

/*
================
TableInterface_FrontCustomLevel

Returns the highest stage to which the front of the car can be lifted
================
*/
int TableInterface_FrontCustomLevel(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.frontCustom;
}

/*
================
TableInterface_FrontCustomFinal

Returns the kind of the last stage at the front, TF_lv4 of the tuning
================
*/
int TableInterface_FrontCustomFinal(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.frontEndCustom;
}

/*
================
TableInterface_RearCustomLevel

Returns the highest stage to which the rear of the car can be lifted
================
*/
int TableInterface_RearCustomLevel(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.rearCustom;
}

/*
================
TableInterface_RearCustomFinal

Returns the kind of the last stage at the rear, TF_lv5 of the tuning
================
*/
int TableInterface_RearCustomFinal(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.rearEndCustom;
}

/*
================
TableInterface_EffectCustomID

Returns the member effectCustom of the parts. Nothing in the game calls it.
================
*/
int TableInterface_EffectCustomID(int playerID)
{
    StCARIF *cif = TableInterface_Car(playerID);    // our name

    return cif->parts.effectCustom;
}

/*
================
TableInterface_SetResultStatus

Says who has won. Returns `status`.
================
*/
int TableInterface_SetResultStatus(int status)
{
    s_resultIF.result = status;
    return status;
}

/*
================
TableInterface_GetResultStatus

Returns who has won
================
*/
int TableInterface_GetResultStatus(void)
{
    return s_resultIF.result;
}

/*
================
TableInterface_SetPoint

Writes down the points of a player
================
*/
void TableInterface_SetPoint(int playerID, int point)
{
    if (playerID == 1) {
        s_resultIF.point2 = point;
    } else {
        s_resultIF.point1 = point;
    }
}

/*
================
TableInterface_GetPoint

Returns the points of a player
================
*/
int TableInterface_GetPoint(int playerID)
{
    int ret;

    ret = s_resultIF.point1;
    if (playerID == 1) {
        ret = s_resultIF.point2;
    }
    return ret;
}

/*
================
TableInterface_SetMoney

Sets the prize. Nothing in the game calls it.
================
*/
void TableInterface_SetMoney(int money)
{
    s_resultIF.money = money;
}

/*
================
TableInterface_GetMoney

Returns the prize of the stage, 0 in the arcade game
================
*/
int TableInterface_GetMoney(void)
{
    return s_resultIF.money;
}

// for each level of a car the stages of its front and rear, its springs, hydraulics and battery; nothing reads the last three numbers
static StCARLEVELIF MyCarLevel0Set = { 0, 0, 0, 0, 1, 0, 0, 0 };

static StCARLEVELIF MyCarLevel1Set = { 1, 1, 1, 1, 2, 0, 0, 0 };

static StCARLEVELIF MyCarLevel2Set = { 1, 2, 1, 2, 2, 0, 0, 0 };

static StCARLEVELIF MyCarLevel3Set = { 2, 2, 2, 3, 3, 0, 0, 0 };

static StCARLEVELIF MyCarLevel4Set = { 3, 4, 2, 4, 4, 0, 0, 0 };

static StCARLEVELIF MyCarLevel5Set = { 4, 5, 3, 4, 5, 0, 0, 0 };

static StCARLEVELIF MyCarLevel6Set = { 4, 5, 3, 5, 6, 0, 0, 0 };

static StCARLEVELIF MyCarLevel7Set = { 4, 5, 4, 6, 6, 0, 0, 0 };

static StCARLEVELIF MyCarLevel8Set = { 4, 5, 4, 6, 7, 0, 0, 0 };

static StCARLEVELIF MyCarLevel9Set = { 4, 5, 5, 7, 7, 0, 0, 0 };

static StCARLEVELIF MyCarLevel10Set = { 4, 5, 5, 7, 8, 0, 0, 0 };

static StCARLEVELIF *MyCarLevelSet[] = {
    &MyCarLevel0Set, &MyCarLevel1Set, &MyCarLevel2Set, &MyCarLevel3Set, &MyCarLevel4Set, &MyCarLevel5Set,
    &MyCarLevel6Set, &MyCarLevel7Set, &MyCarLevel8Set, &MyCarLevel9Set, &MyCarLevel10Set, &MyCarLevel10Set,
    &MyCarLevel10Set, &MyCarLevel10Set
};

static StCARLEVELIF arcade_MyCarLevel0Set = { 0, 0, 0, 0, 1, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel1Set = { 4, 5, 1, 1, 1, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel2Set = { 4, 5, 1, 2, 2, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel3Set = { 4, 5, 2, 3, 3, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel4Set = { 4, 5, 2, 4, 4, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel5Set = { 4, 5, 3, 3, 5, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel6Set = { 4, 5, 3, 4, 6, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel7Set = { 4, 5, 4, 5, 6, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel8Set = { 4, 5, 4, 6, 7, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel9Set = { 4, 5, 5, 7, 8, 0, 0, 0 };

static StCARLEVELIF arcade_MyCarLevel10Set = { 4, 5, 5, 7, 8, 0, 0, 0 };

static StCARLEVELIF *arcade_MyCarLevelSet[] = {
    &arcade_MyCarLevel0Set, &arcade_MyCarLevel1Set, &arcade_MyCarLevel2Set, &arcade_MyCarLevel3Set,
    &arcade_MyCarLevel4Set, &arcade_MyCarLevel5Set, &arcade_MyCarLevel6Set, &arcade_MyCarLevel7Set,
    &arcade_MyCarLevel8Set, &arcade_MyCarLevel9Set, &arcade_MyCarLevel10Set, &arcade_MyCarLevel10Set,
    &arcade_MyCarLevel10Set, &arcade_MyCarLevel10Set
};

/*
================
TableInterface_GetMyCarLevel

Returns the parts that belong to a level of the player's car, 0 to 10
================
*/
StCARLEVELIF *TableInterface_GetMyCarLevel(int carLevel)
{
    StCARLEVELIF *pLevel;

    if (TableInterface_IsGameMode() == GT_GAMEMODE_SCENARIO) {
        pLevel = MyCarLevelSet[carLevel];
    } else {
        pLevel = arcade_MyCarLevelSet[carLevel];
    }
    return pLevel;
}

static StCARLEVELIF EnemyCarLevel0Set = { 0 };

static StCARLEVELIF EnemyCarLevel1Set = { 1, 1, 1, 0, 1, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel2Set = { 1, 1, 1, 1, 1, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel3Set = { 2, 2, 2, 2, 2, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel4Set = { 2, 3, 2, 3, 3, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel5Set = { 2, 3, 3, 3, 4, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel6Set = { 3, 3, 3, 4, 5, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel7Set = { 4, 5, 4, 5, 6, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel8Set = { 4, 5, 4, 6, 6, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel9Set = { 4, 5, 5, 6, 7, 0, 0, 0 };

static StCARLEVELIF EnemyCarLevel10Set = { 4, 5, 5, 7, 7, 0, 0, 0 };

static StCARLEVELIF *EnemyCarLevelSet[] = {
    &EnemyCarLevel0Set, &EnemyCarLevel1Set, &EnemyCarLevel2Set, &EnemyCarLevel3Set, &EnemyCarLevel4Set,
    &EnemyCarLevel5Set, &EnemyCarLevel6Set, &EnemyCarLevel7Set, &EnemyCarLevel8Set, &EnemyCarLevel9Set,
    &EnemyCarLevel10Set, &EnemyCarLevel10Set, &EnemyCarLevel10Set, &EnemyCarLevel10Set
};

static StCARLEVELIF arcade_EnemyCarLevel0Set = { 4, 5, 0, 0, 0, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel1Set = { 4, 5, 1, 0, 0, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel2Set = { 4, 5, 1, 1, 1, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel3Set = { 4, 5, 2, 2, 2, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel4Set = { 4, 5, 2, 3, 3, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel5Set = { 4, 5, 3, 3, 4, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel6Set = { 4, 5, 3, 4, 5, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel7Set = { 4, 5, 4, 5, 6, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel8Set = { 4, 5, 4, 6, 6, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel9Set = { 4, 5, 5, 6, 7, 0, 0, 0 };

static StCARLEVELIF arcade_EnemyCarLevel10Set = { 4, 5, 5, 7, 7, 0, 0, 0 };

static StCARLEVELIF *arcade_EnemyCarLevelSet[] = {
    &arcade_EnemyCarLevel0Set, &arcade_EnemyCarLevel1Set, &arcade_EnemyCarLevel2Set, &arcade_EnemyCarLevel3Set,
    &arcade_EnemyCarLevel4Set, &arcade_EnemyCarLevel5Set, &arcade_EnemyCarLevel6Set, &arcade_EnemyCarLevel7Set,
    &arcade_EnemyCarLevel8Set, &arcade_EnemyCarLevel9Set, &arcade_EnemyCarLevel10Set, &arcade_EnemyCarLevel10Set,
    &arcade_EnemyCarLevel10Set, &arcade_EnemyCarLevel10Set
};

/*
================
TableInterface_GetEnemyCarLevel

The same for the opponent's car. The hopping game of the arcade gives it the player's parts.
================
*/
StCARLEVELIF *TableInterface_GetEnemyCarLevel(int carLevel)
{
    StCARLEVELIF *pLevel;
    StMODEIF_ARCADE *arc;

    arc = TableInterface_ArcadeMode();
    if (TableInterface_IsGameMode() == GT_GAMEMODE_SCENARIO) {
        pLevel = EnemyCarLevelSet[carLevel];
    } else if (arc->mode == GT_RESOURCE_ARCADE_GAMEPLAY_HOP) {
        pLevel = arcade_MyCarLevelSet[carLevel];
    } else {
        pLevel = arcade_EnemyCarLevelSet[carLevel];
    }
    return pLevel;
}

// whether the four courses of each area have it, and the kind that LensFlare() draws
static StLensFlareTable stage_lenzflare[] = {
    { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 },
    { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 },
    { 1, 0 }, { 1, 0 }, { 1, 0 }, { 1, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }
};

/*
================
TableInterface_DoLensFlare

Draws the sun's reflections in the lens when the course has some. Returns whether it has. The games call it in every frame.
================
*/
int TableInterface_DoLensFlare(void)
{
    int courseID;
    int isLensflare;
    int color;

    courseID = s_courseIF.courseID;
    isLensflare = stage_lenzflare[courseID].on;
    color = stage_lenzflare[courseID].color;
    if (isLensflare == 1) {
        LensFlare(0, color);
    }
    return isLensflare;
}
