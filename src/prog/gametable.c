// gametable.c -- the lists of the cars, their colours, the areas and the courses: their names, and which files on the disc they are

#include "common.h"

enum _game_enumulate_arcade_playmode {
    GT_ARCADE_NONE = -1,
    GT_ARCADE_HOPMODE = 0,
    GT_ARCADE_DANCEMODE = 1,
    GT_ARCADE_RADICALMODE = 2,
    GT_ARCADE_UNLIMITEDMODE = 3,
    GT_ARCADE_MODE_MAX = 4
};

static int _contents_statictable_car[17] = {
    kFN_CAR_IMP61_IMP61_BIN, kFN_CAR_IMP63_IMP63_BIN, kFN_CAR_IMP64_IMP64_BIN, kFN_CAR_MIMP59_MIMP59_BIN, kFN_ECAR_IMP62_IMP62_BIN,
    kFN_ECAR_IMP58_IMP58_BIN, kFN_ECAR_IMP59_IMP59_BIN, kFN_ECAR_D_21_D_21_BIN, kFN_ECAR_B_22_B_22_BIN, kFN_ECAR_C_15_C_15_BIN,
    kFN_ECAR_C_31_C_31_BIN, kFN_ECAR_MARKV_MARKV_BIN, kFN_ECAR_DEVIL_DEVIL_BIN, kFN_ECAR_TOUN_TOUN_BIN, kFN_ECAR_J_LOW_J_LOW_BIN,
    kFN_ECAR_MONTE_MONTE_BIN, kFN_ECAR_GANG_GANG_BIN
};
static int _contents_statictable_carcolorMax[17] = { 13, 13, 13, 13, 2, 2, 2, 2, 2, 2, 2, 2, 3, 2, 2, 2, 2 };
static int _contents_statictable_carcolor_imp61[] = {
    kFN_CAR_IMP61_SILVER_P64, kFN_CAR_IMP61_BLACK_P64, kFN_CAR_IMP61_BLUE_P64, kFN_CAR_IMP61_BROWN_P64, kFN_CAR_IMP61_GREEN_P64,
    kFN_CAR_IMP61_LBLUE_P64, kFN_CAR_IMP61_LIME_P64, kFN_CAR_IMP61_ORANGE_P64, kFN_CAR_IMP61_PINK_P64, kFN_CAR_IMP61_PURPLE_P64,
    kFN_CAR_IMP61_RED_P64, kFN_CAR_IMP61_WHITE_P64, kFN_CAR_IMP61_YELLOW_P64
};
static int _contents_statictable_carcolor_imp63[] = {
    kFN_CAR_IMP63_SILVER_P64, kFN_CAR_IMP63_BLACK_P64, kFN_CAR_IMP63_BLUE_P64, kFN_CAR_IMP63_BROWN_P64, kFN_CAR_IMP63_GREEN_P64,
    kFN_CAR_IMP63_LBLUE_P64, kFN_CAR_IMP63_LIME_P64, kFN_CAR_IMP63_ORANGE_P64, kFN_CAR_IMP63_PINK_P64, kFN_CAR_IMP63_PURPLE_P64,
    kFN_CAR_IMP63_RED_P64, kFN_CAR_IMP63_WHITE_P64, kFN_CAR_IMP63_YELLOW_P64
};
static int _contents_statictable_carcolor_imp64[] = {
    kFN_CAR_IMP64_SILVER_P64, kFN_CAR_IMP64_BLACK_P64, kFN_CAR_IMP64_BLUE_P64, kFN_CAR_IMP64_BROWN_P64, kFN_CAR_IMP64_GREEN_P64,
    kFN_CAR_IMP64_LBLUE_P64, kFN_CAR_IMP64_LIME_P64, kFN_CAR_IMP64_ORANGE_P64, kFN_CAR_IMP64_PINK_P64, kFN_CAR_IMP64_PURPLE_P64,
    kFN_CAR_IMP64_RED_P64, kFN_CAR_IMP64_WHITE_P64, kFN_CAR_IMP64_YELLOW_P64
};
static int _contents_statictable_carcolor_mimp59[] = {
    kFN_CAR_MIMP59_SILVER_P64, kFN_CAR_MIMP59_BLACK_P64, kFN_CAR_MIMP59_BLUE_P64, kFN_CAR_MIMP59_BROWN_P64, kFN_CAR_MIMP59_GREEN_P64,
    kFN_CAR_MIMP59_LBLUE_P64, kFN_CAR_MIMP59_LIME_P64, kFN_CAR_MIMP59_ORANGE_P64, kFN_CAR_MIMP59_PINK_P64, kFN_CAR_MIMP59_PURPLE_P64,
    kFN_CAR_MIMP59_RED_P64, kFN_CAR_MIMP59_WHITE_P64, kFN_CAR_MIMP59_YELLOW_P64
};
static int _contents_statictable_carcolor_imp62[] = { kFN_ECAR_IMP62_BLUE_P64, kFN_ECAR_IMP62_RED_P64 };
static int _contents_statictable_carcolor_imp58[] = { kFN_ECAR_IMP58_RED_P64, kFN_ECAR_IMP58_LBLUE_P64 };
static int _contents_statictable_carcolor_imp59[] = { kFN_ECAR_IMP59_BLACK_P64, kFN_ECAR_IMP59_PURPLE_P64 };
static int _contents_statictable_carcolor_d21[] = { kFN_ECAR_D_21_ORANGE_P64, kFN_ECAR_D_21_YELLOW_P64 };
static int _contents_statictable_carcolor_b22[] = { kFN_ECAR_B_22_LBLUE_P64, kFN_ECAR_B_22_PINK_P64 };
static int _contents_statictable_carcolor_c15[] = { kFN_ECAR_C_15_RED_P64, kFN_ECAR_C_15_WHITE_P64 };
static int _contents_statictable_carcolor_c31[] = { kFN_ECAR_C_31_BROWN_P64, kFN_ECAR_C_31_GOLD_P64 };
static int _contents_statictable_carcolor_devil[] = { kFN_ECAR_DEVIL_ORANGE_P64, kFN_ECAR_DEVIL_BLACK_P64, kFN_ECAR_DEVIL_BLUE_P64 };
static int _contents_statictable_carcolor_gang[] = { kFN_ECAR_GANG_BROWN_P64, kFN_ECAR_GANG_PURPLE_P64 };
static int _contents_statictable_carcolor_j_low[] = { kFN_ECAR_J_LOW_ORANGE_P64, kFN_ECAR_J_LOW_PINK_P64 };
static int _contents_statictable_carcolor_markv[] = { kFN_ECAR_MARKV_BLUE_P64, kFN_ECAR_MARKV_GREEN_P64 };
static int _contents_statictable_carcolor_monte[] = { kFN_ECAR_MONTE_GREEN_P64, kFN_ECAR_MONTE_PINK_P64 };
static int _contents_statictable_carcolor_toun[] = { kFN_ECAR_TOUN_BLACK_P64, kFN_ECAR_TOUN_WHITE_P64 };
static int *_contents_statictable_carcolor[17] = {
    _contents_statictable_carcolor_imp61, _contents_statictable_carcolor_imp63, _contents_statictable_carcolor_imp64,
    _contents_statictable_carcolor_mimp59, _contents_statictable_carcolor_imp62, _contents_statictable_carcolor_imp58,
    _contents_statictable_carcolor_imp59, _contents_statictable_carcolor_d21, _contents_statictable_carcolor_b22, _contents_statictable_carcolor_c15,
    _contents_statictable_carcolor_c31, _contents_statictable_carcolor_markv, _contents_statictable_carcolor_devil,
    _contents_statictable_carcolor_toun, _contents_statictable_carcolor_j_low, _contents_statictable_carcolor_monte,
    _contents_statictable_carcolor_gang
};
static char _contents_statictable_teamname1[][18] = {
    "LA STYLE61",
    "LOW LIFE63",
    "COOL RIDE64",
    "ROYAL LOAD59",
    "CHILL N62",
    "CANDY HOP58",
    "KING OF LOW",
    "SPINNER D21",
    "DANCER B22",
    "BASTARD C15",
    "G-BOSS C31",
    "GOD BLESS V",
    "DEVIL",
    "DEAD TOWN",
    "ZAC-J",
    "DA MEXICAN",
    "KING MAFIA"
};
static int _contents_statictable_course[20] = {
    kFN_BIGINER_STREET_BIN, kFN_BIGINER_HOP_BIN, kFN_BIGINER_DANCE_BIN, kFN_BIGINER_EVENT_BIN, kFN_MINER_STREET_BIN, kFN_MINER_HOP_BIN,
    kFN_MINER_DANCE_BIN, kFN_MINER_EVENT_BIN, kFN_MAJOR_STREET_BIN, kFN_MAJOR_HOP_BIN, kFN_MAJOR_DANCE_BIN, kFN_MAJOR_EVENT_BIN, kFN_SLUM_STREET_BIN,
    kFN_SLUM_HOP_BIN, kFN_SLUM_DANCE_BIN, kFN_SLUM_EVENT_BIN, kFN_RADICAL_STREET_BIN, kFN_RADICAL_HOP_BIN, kFN_RADICAL_DANCE_BIN,
    kFN_RADICAL_EVENT_BIN
};
static char _contents_static_table_coursename[][16] = {
    "SUNDAYSTREET",
    "SUNDAYHOP",
    "SUNDAYDANCE",
    "SUNDAYEVENT",
    "TOWNSTREET",
    "TOWNHOP",
    "TOWNDANCE",
    "TOWNEVENT",
    "BAYSIDESTREET",
    "BAYSIDEHOP",
    "BAYSIDEDANCE",
    "BAYSIDEEVENT",
    "SLUMSTREET",
    "SLUMHOP",
    "SLUMDANCE",
    "SLUMEVENT",
    "VEGASSTREET",
    "VEGASHOP",
    "VEGASDANCE",
    "VEGASEVENT"
};
static char _contents_static_table_areaname[][16] = {
    "TRAINNING",
    "SAN DIEGO",
    "LOS ANGELES",
    "SAN FRANCISCO",
    "SLUM AREA",
    "LAS VEGAS",
    "STREET",
    "RANDOM"
};

/*
================
GameTable_GetScenarioEventMax

Returns how often the event of an area has to be won. Nothing in the game calls it: TableInterface_ScenarioEventMax() does the same.
================
*/
int GameTable_GetScenarioEventMax(int area)
{
    switch (area) {
    case GT_RESOURCE_AREA_NONE:
    case GT_RESOUTCE_AREA_TRANING:
    default:
        return 0;
    case GT_RESOURCE_AREA_BEGINER:
    case GT_RESOURCE_AREA_MINOR:
    case GT_RESOURCE_AREA_MAJOR:
        return 3;
    case GT_RESOURCE_AREA_SLUM:
        return 4;
    case GT_RESOURCE_AREA_RADICAL:
        return 5;
    }
}

/*
================
GameTable_GetCarIDToCDImage

Returns the file with the model of a car, one of GT_CONTENTS_CAR_.
================
*/
int GameTable_GetCarIDToCDImage(int carID)
{
    return _contents_statictable_car[carID];
}

/*
================
GameTable_GetCarCDImageToID

Returns which car a file belongs to, or -1
================
*/
int GameTable_GetCarCDImageToID(int cdimageCarNo)
{
    int ret;
    int cnt;

    ret = GT_CONTENTS_CAR_NONE;
    for (cnt = 0; cnt < GT_CONTENTS_CAR_MAX; cnt++) {
        if (cdimageCarNo == _contents_statictable_car[cnt]) {
            ret = cnt;
            break;
        }
    }
    return ret;
}

/*
================
GameTable_GetCarName

Returns the name of the team that drives a car: the cars have none of their own
================
*/
char *GameTable_GetCarName(int carID)
{
    return GameTable_GetTeamName1(carID);
}

/*
================
GameTable_GetTeamName1

Returns the name of the team that drives a car, for the first player
================
*/
char *GameTable_GetTeamName1(int carID)
{
    return _contents_statictable_teamname1[carID];
}

/*
================
GameTable_GetTeamName2

The same for the second player
================
*/
char *GameTable_GetTeamName2(int carID)
{
    return _contents_statictable_teamname1[carID];
}

/*
================
GameTable_GetCarColorMax

Returns how many colours a car has
================
*/
int GameTable_GetCarColorMax(int carID)
{
    return _contents_statictable_carcolorMax[carID];
}

/*
================
GameTable_GetCarColorIDToCDImage

Returns the file with the pictures of a car in one of its colours
================
*/
int GameTable_GetCarColorIDToCDImage(int carID, int colorNo)
{
    int *ptr;

    // BUG: GT_CONTENTS_CAR_MAX itself isn't a car either
    if (carID > GT_CONTENTS_CAR_MAX) {
        EmergencyCall("carID out of NO.\n", "gametable.c", 738);
    }
    GameTable_GetCarColorMax(carID);

    ptr = _contents_statictable_carcolor[carID];
    return ptr[colorNo];
}

/*
================
GameTable_GetCarColorCDImageToID

Returns which colour of a car a file has, or -1. Nothing in the game calls it.
================
*/
int GameTable_GetCarColorCDImageToID(int carID, int cdimageColorNo)
{
    int maxColor;
    int cnt;
    int ret;
    int *ptr;

    ret = -1;
    // BUG: GT_CONTENTS_CAR_MAX itself isn't a car either
    if (carID > GT_CONTENTS_CAR_MAX) {
        EmergencyCall("carID out of NO.\n", "gametable.c", 765);
    }
    ptr = _contents_statictable_carcolor[carID];
    maxColor = GameTable_GetCarColorMax(carID);

    for (cnt = 0; cnt < maxColor; cnt++) {
        if (cdimageColorNo == ptr[cnt]) {
            ret = cnt;
            break;
        }
    }
    return ret;
}

/*
================
GameTable_GetCarPicIDToCDImage

Returns 1. Nothing in the game calls it.
================
*/
int GameTable_GetCarPicIDToCDImage(int carPicNo)
{
    return 1;
}

/*
================
GameTable_GetCarPicCDImageToID

Returns 1. Nothing in the game calls it.
================
*/
int GameTable_GetCarPicCDImageToID(int cdimagePicNo)
{
    return 1;
}

/*
================
GameTable_GetCourseName

Returns the name of a course, one of GT_CONTENTS_COURSE_.
================
*/
char *GameTable_GetCourseName(int courseID)
{
    return _contents_static_table_coursename[courseID];
}

/*
================
GameTable_GetAreaName

Returns the name of an area, one of GT_RESOURCE_AREA_.
================
*/
char *GameTable_GetAreaName(int areaID)
{
    return _contents_static_table_areaname[areaID];
}

/*
================
GameTable_GetCourseIDToCDImage

Returns the file with the model of a course
================
*/
int GameTable_GetCourseIDToCDImage(int courseID)
{
    return _contents_statictable_course[courseID];
}

/*
================
GameTable_GetCourseCDImageToID

Returns which course a file belongs to, or -1. Nothing in the game calls it.
================
*/
int GameTable_GetCourseCDImageToID(int cdimageCourseNo)
{
    int ret;
    int cnt;

    ret = GT_CONTENTS_COURSE_NONE;
    for (cnt = 0; cnt < GT_CONTENTS_COURSE_MAX; cnt++) {
        if (cdimageCourseNo == _contents_statictable_course[cnt]) {
            ret = cnt;
            break;
        }
    }
    return ret;
}

/*
================
GameTable_GetCourseIDToArea

Returns the area that a course lies in: each has four
================
*/
int GameTable_GetCourseIDToArea(int courseID)
{
    int ret;

    if (courseID >= GT_CONTENTS_COURSE_RADICAL_STREET) {
        ret = GT_RESOURCE_AREA_RADICAL;
    } else if (courseID >= GT_CONTENTS_COURSE_SLUM_STREET) {
        ret = GT_RESOURCE_AREA_SLUM;
    } else if (courseID >= GT_CONTENTS_COURSE_BAYSIDE_STREET) {
        ret = GT_RESOURCE_AREA_MAJOR;
    } else if (courseID >= GT_CONTENTS_COURSE_DOWNTOWN_STREET) {
        ret = GT_RESOURCE_AREA_MINOR;
    } else {
        ret = GT_RESOURCE_AREA_BEGINER;
    }
    return ret;
}

/*
================
GameTable_GetCourseIDToStage

Returns which of the four stages of its area a course is, 1 to 4. For the last two areas the result is too large, 9 to 15; nothing in the game reads
what becomes of it.
================
*/
int GameTable_GetCourseIDToStage(int courseID)
{
    int ret;

    // BUG: 15 and 11 were meant for the last two areas
    if (courseID >= GT_CONTENTS_COURSE_RADICAL_STREET) {
        ret = courseID - 4;
    } else if (courseID >= GT_CONTENTS_COURSE_SLUM_STREET) {
        ret = courseID - 3;
    } else if (courseID >= GT_CONTENTS_COURSE_BAYSIDE_STREET) {
        ret = courseID - 7;
    } else if (courseID >= GT_CONTENTS_COURSE_DOWNTOWN_STREET) {
        ret = courseID - 3;
    } else {
        ret = courseID + 1;
    }
    return ret;
}

/*
================
GameTable_GetBGMIDToEntity

Returns 1. Nothing in the game calls it.
================
*/
int GameTable_GetBGMIDToEntity(int bgmID)
{
    return 1;
}

/*
================
GameTable_GetBGMCDImageToID

Returns 1. Nothing in the game calls it.
================
*/
int GameTable_GetBGMCDImageToID(int cdimageBgmNo)
{
    return 1;
}

/*
================
GameTable_CPULevelBaseMax

Returns the highest level that the menu for tests can give to a car of the program
================
*/
int GameTable_CPULevelBaseMax(void)
{
    return 9;
}

/*
================
GameTable_CPULevelDeltaMax

Returns the highest value of its second setting there
================
*/
int GameTable_CPULevelDeltaMax(void)
{
    return 9;
}
