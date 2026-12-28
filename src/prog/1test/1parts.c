// 1parts.c -- how much the people at the street like the player's car: points for each part, one column of the tables for each of eight kinds of
// people

#include "common.h"

static int GetPointCar(void);
static int GetPointWheel(int Kind);
static int GetPointEngine(int Kind);
static int GetPointHydrau(int Kind);
static int GetPointBattery(int Kind);
static int GetPointFCustom(int Kind);
static int GetPointRCustom(int Kind);
static int GetPointFrontPaint(int Kind);
static int GetPointSidePaint(int Kind);
static int GetPointRearPaint(int Kind);
static int GetPointFenderKit(int Kind);
static int GetPointBodyColor(int Kind);
static int GetPointContiKit(int Kind);
static int GetPointSuspention(int Kind);
static int GetPointAntenna(int Kind);
static int GetPointAccessary(int Kind);
static int GetPointChoped(int Kind);
static short PT_WHEEL[][8] = {
    { 0 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 }
};
static short PT_ENGINE[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_HYDRAU[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_BATTERY[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_FCUSTOM[][8] = {
    { 0 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 }
};
static short PT_RCUSTOM[][8] = {
    { 0 },
    { 10, 10 },
    { 10, 10 },
    { 10, 10 }
};
static short PT_FR_PAINT[][8] = {
    { 0 },
    { 10, 10, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 10 },
    { 10, 10, 10 },
    { 10, 0, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 10 },
    { 10, 0, 0, 10, 10 },
    { 10, 10, 10 },
    { 10, 10, 0, 10 },
    { 10, 0, 0, 10, 10 },
    { 10 },
    { 10, 10, 10 },
    { 10, 0, 0, 10, 10 },
    { 10, 0, 0, 10, 10 },
    { 10, 10, 10, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 0, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 0, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 }
};
static short PT_SIDE_PAINT[][8] = {
    { 0 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 },
    { 10, 10, 0, 10, 10 }
};
static short PT_FENDER[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_BODY_COLOR[][8] = {
    { 0 },
    { 0, 0, 10 },
    { 0, 10 },
    { 0, 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 10 },
    { 0, 0, 0, 10, 10 },
    { 0, 0, 0, 10, 10 },
    { 0, 0, 10 },
    { 0, 0, 0, 10, 10 },
    { 0, 0, 10 },
    { 0, 0, 0, 10, 10 }
};
static short PT_CONTI_KIT[][8] = {
    { 0 },
    { 10, 0, 10 }
};
static short PT_SUSPENTION[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_ANTENNA[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_ACCESSARY[][8] = {
    { 0 },
    { 10, 0, 10 },
    { 10, 0, 10 }
};
static short PT_CHOPED[][8] = {
    { 0 },
    { 10, 10 }
};

/*
================
GetPointCar

Returns the points for the car itself
================
*/
static int GetPointCar(void)
{
    int nn;
    int pt;

    nn = TableInterface_CarID(0);
    pt = 0;
    switch (nn) {
    case GT_CONTENTS_CAR_IMP58:
    case GT_CONTENTS_CAR_TOUN:
        pt = 20;
        break;
    case GT_CONTENTS_CAR_GANG:
        pt = 30;
        break;
    }
    return pt;
}

/*
================
GetPointWheel

Returns the points for the wheels
================
*/
static int GetPointWheel(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.wheel;
    return PT_WHEEL[nn < sizeof(PT_WHEEL) / sizeof(PT_WHEEL[0]) ? nn : sizeof(PT_WHEEL) / sizeof(PT_WHEEL[0]) - 1][Kind];
}

/*
================
GetPointEngine

Returns the points for the engine
================
*/
static int GetPointEngine(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.engin;
    return PT_ENGINE[nn < sizeof(PT_ENGINE) / sizeof(PT_ENGINE[0]) ? nn : sizeof(PT_ENGINE) / sizeof(PT_ENGINE[0]) - 1][Kind];
}

/*
================
GetPointHydrau

Returns the points for the hydraulics
================
*/
static int GetPointHydrau(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.hydr;
    return PT_HYDRAU[nn < sizeof(PT_HYDRAU) / sizeof(PT_HYDRAU[0]) ? nn : sizeof(PT_HYDRAU) / sizeof(PT_HYDRAU[0]) - 1][Kind];
}

/*
================
GetPointBattery

Returns the points for the batteries
================
*/
static int GetPointBattery(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.battery;
    return PT_BATTERY[nn < sizeof(PT_BATTERY) / sizeof(PT_BATTERY[0]) ? nn : sizeof(PT_BATTERY) / sizeof(PT_BATTERY[0]) - 1][Kind];
}

/*
================
GetPointFCustom

Returns the points for the front trunk, or whatever else can open there
================
*/
static int GetPointFCustom(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.TF_level_front;
    return PT_FCUSTOM[nn < sizeof(PT_FCUSTOM) / sizeof(PT_FCUSTOM[0]) ? nn : sizeof(PT_FCUSTOM) / sizeof(PT_FCUSTOM[0]) - 1][Kind];
}

/*
================
GetPointRCustom

Returns the points for the rear trunk
================
*/
static int GetPointRCustom(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.TF_level_rear;
    return PT_RCUSTOM[nn < sizeof(PT_RCUSTOM) / sizeof(PT_RCUSTOM[0]) ? nn : sizeof(PT_RCUSTOM) / sizeof(PT_RCUSTOM[0]) - 1][Kind];
}

/*
================
GetPointSidePaint

Returns the points for the picture on the sides
================
*/
static int GetPointSidePaint(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.paint[1];
    return PT_SIDE_PAINT[nn < sizeof(PT_SIDE_PAINT) / sizeof(PT_SIDE_PAINT[0]) ? nn : sizeof(PT_SIDE_PAINT) / sizeof(PT_SIDE_PAINT[0]) - 1][Kind];
}

/*
================
GetPointFenderKit

Returns the points for the covers over the rear wheels
================
*/
static int GetPointFenderKit(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.fender_skirt;
    return PT_FENDER[nn < sizeof(PT_FENDER) / sizeof(PT_FENDER[0]) ? nn : sizeof(PT_FENDER) / sizeof(PT_FENDER[0]) - 1][Kind];
}

/*
================
GetPointBodyColor

Returns the points for the colour
================
*/
static int GetPointBodyColor(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.body_color;
    return PT_BODY_COLOR[nn < sizeof(PT_BODY_COLOR) / sizeof(PT_BODY_COLOR[0]) ? nn : sizeof(PT_BODY_COLOR) / sizeof(PT_BODY_COLOR[0]) - 1][Kind];
}

/*
================
GetPointContiKit

Returns the points for the spare wheel at the rear
================
*/
static int GetPointContiKit(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.c_kit;
    return PT_CONTI_KIT[nn < sizeof(PT_CONTI_KIT) / sizeof(PT_CONTI_KIT[0]) ? nn : sizeof(PT_CONTI_KIT) / sizeof(PT_CONTI_KIT[0]) - 1][Kind];
}

/*
================
GetPointSuspention

Returns the points for the suspension
================
*/
static int GetPointSuspention(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.suspension;
    return PT_SUSPENTION[nn < sizeof(PT_SUSPENTION) / sizeof(PT_SUSPENTION[0]) ? nn : sizeof(PT_SUSPENTION) / sizeof(PT_SUSPENTION[0]) - 1][Kind];
}

/*
================
GetPointAntenna

Returns the points for the aerial
================
*/
static int GetPointAntenna(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.antenna;
    return PT_ANTENNA[nn < sizeof(PT_ANTENNA) / sizeof(PT_ANTENNA[0]) ? nn : sizeof(PT_ANTENNA) / sizeof(PT_ANTENNA[0]) - 1][Kind];
}

/*
================
GetPointAccessary

Returns the points for the special part
================
*/
static int GetPointAccessary(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.accessary;
    return PT_ACCESSARY[nn < sizeof(PT_ACCESSARY) / sizeof(PT_ACCESSARY[0]) ? nn : sizeof(PT_ACCESSARY) / sizeof(PT_ACCESSARY[0]) - 1][Kind];
}

/*
================
GetPointChoped

Returns the points for a lowered roof
================
*/
static int GetPointChoped(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.choped;
    return PT_CHOPED[nn < sizeof(PT_CHOPED) / sizeof(PT_CHOPED[0]) ? nn : sizeof(PT_CHOPED) / sizeof(PT_CHOPED[0]) - 1][Kind];
}

/*
================
GetRacialPoint

Returns how many points a kind of people gives for the whole car
================
*/
int GetRacialPoint(int RacialNum)
{
    int point;

    point = GetPointCar();
    point += GetPointWheel(RacialNum);
    point += GetPointEngine(RacialNum);
    point += GetPointHydrau(RacialNum);
    point += GetPointBattery(RacialNum);
    point += GetPointFCustom(RacialNum);
    point += GetPointRCustom(RacialNum);
    point += GetPointFrontPaint(RacialNum);
    point += GetPointSidePaint(RacialNum);
    point += GetPointRearPaint(RacialNum);
    point += GetPointFenderKit(RacialNum);
    point += GetPointBodyColor(RacialNum);
    point += GetPointContiKit(RacialNum);
    point += GetPointSuspention(RacialNum);
    point += GetPointAntenna(RacialNum);
    point += GetPointAccessary(RacialNum);
    point += GetPointChoped(RacialNum);
    return point;
}
