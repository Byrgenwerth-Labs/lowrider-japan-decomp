// 1strmap.c -- the map of the street at the lower edge of the screen: where the car is, where the people stand, and how many of them are fans already

#include "common.h"

static void SetupAreaNumOfMap(void);
static void SetupKindRateOfMap(void);
static int GetMapChipType(int Rate);
static void EnableAreaDispOfMap(void);
static void DisableAreaDispOfMap(void);
static void EnableInfoDispOfMap(void);
static void DisableInfoDispOfMap(void);
struct { int IsON; int Timer; } IconInfo;

/*
================
SetupAreaNumOfMap

Chooses the picture with the name of the area
================
*/
static void SetupAreaNumOfMap(void)
{
    static int TBL[6] = { 0, 0, 1, 2, 3, 4 };
    tLoadMap.area_id = TBL[TableInterface_CurrentArea()];
}

/*
================
SetupKindRateOfMap

Works out how much of the area's people each kind makes up, in percent, see GetKindCountOfStrBlock()
================
*/
static void SetupKindRateOfMap(void)
{
    int aa;
    int cc[4];
    int ttl;
    int ii;

    aa = TableInterface_CurrentArea();
    memset(cc, 0, sizeof(cc));
    GetKindCountOfArea(cc, aa);
    ttl = cc[0] + cc[1] + cc[2] + cc[3];
    if (ttl == 0) {
        ttl = 100;
    }
    for (ii = 0; ii < 4; ii++) {
        // BUG: cc[ii] was meant. All four numbers are the share of the children.
        tLoadMap.person_per[ii] = cc[0] * 100 / ttl;
    }
}

/*
================
OpenStrLoadMap

Makes the map of the area ready. The street battle calls it at its start.
================
*/
void OpenStrLoadMap(void)
{
    FE_Street_create();
    SetupAreaNumOfMap();
    SetupKindRateOfMap();
    StrInfo.Map = &tLoadMap;
}

/*
================
CloseStrLoadMap

Frees what the map has loaded
================
*/
void CloseStrLoadMap(void)
{
    FE_Street_destroy();
}

/*
================
SetStrMapChipPosition

Puts a group of people on the map. Position is its place on the street, which runs from 0 to -200.
================
*/
void SetStrMapChipPosition(int ChipNum, float Position)
{
    ((StLoadMap *) StrInfo.Map)->person_pos[ChipNum] = -Position;
}

/*
================
GetMapChipType

Returns which picture shows a group of which Rate percent are fans: 0 all, 1 from 30, 2 fewer, 3 none
================
*/
static int GetMapChipType(int Rate)
{
    if (Rate == 0) {
        return 3;
    }
    if (Rate >= 100) {
        return 0;
    }
    return Rate < 30 ? 2 : 1;
}

/*
================
SetStrMapChipKind

Shows on the map how many percent of a group are fans
================
*/
void SetStrMapChipKind(int ChipNum, int Rate)
{
    ((StLoadMap *) StrInfo.Map)->person_type[ChipNum] = GetMapChipType(Rate);
}

/*
================
SetTotalChipOfLoadMap

Says how many groups the map shows
================
*/
void SetTotalChipOfLoadMap(int Nchips)
{
    ((StLoadMap *) StrInfo.Map)->num_person_group = Nchips;
}

/*
================
SetStreetMapPosition

Shows on the map where the car is
================
*/
void SetStreetMapPosition(void *Car)
{
    float xx;

    xx = -((StCAROBJ *) Car)->POS.ModelPosition[0];
    if (xx < 0.0f) {
        xx = 0.0f;
    }
    if (xx > 200.0f) {
        xx = 200.0f;
    }
    ((StLoadMap *) StrInfo.Map)->car_pos = xx;
}

/*
================
DrawStrLoadMap

Draws the map while the people judge
================
*/
void DrawStrLoadMap(void)
{
    if (StrInfo.IsDrawMap) {
        FE_Street_ctrl(StrInfo.Map);
    }
}

/*
================
EnableAreaDispOfMap

Shows the name of the area
================
*/
static void EnableAreaDispOfMap(void)
{
    tLoadMap.is_disp_area = 1;
}

/*
================
DisableAreaDispOfMap

Takes it away
================
*/
static void DisableAreaDispOfMap(void)
{
    tLoadMap.is_disp_area = 0;
}

/*
================
EnableInfoDispOfMap

Shows which kinds of people the area has
================
*/
static void EnableInfoDispOfMap(void)
{
    tLoadMap.is_disp_info = 1;
}

/*
================
DisableInfoDispOfMap

Takes it away
================
*/
static void DisableInfoDispOfMap(void)
{
    tLoadMap.is_disp_info = 0;
}

/*
================
OpenIconManager

Begins without them
================
*/
void OpenIconManager(void)
{
    IconInfo.IsON = 0;
    IconInfo.Timer = 0;
}

/*
================
CloseIconManager

Empty
================
*/
void CloseIconManager(void)
{
}

/*
================
ExIconManager

Shows the kinds of people a second after the name, except in the training, and takes both away after five seconds
================
*/
void ExIconManager(void)
{
    if (IconInfo.IsON) {
        IconInfo.Timer++;
        if (IconInfo.Timer > 300) {
            IconInfo.IsON = 0;
            DisableAreaDispOfMap();
            DisableInfoDispOfMap();
        }
        if (IconInfo.Timer == 60) {
            if (TableInterface_CurrentArea() > GT_RESOUTCE_AREA_TRANING) {
                EnableInfoDispOfMap();
            }
        }
    }
}

/*
================
EntryStreetIcon

Shows the name of the area now, the rest follows by itself
================
*/
void EntryStreetIcon(void)
{
    EnableAreaDispOfMap();
    IconInfo.IsON = 1;
    IconInfo.Timer = 0;
}
