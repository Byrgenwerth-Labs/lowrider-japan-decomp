// 1cartune.c -- what the parts that were built into a car change: the springs, the hydraulics and the battery
//
// Each kind of part has a number, and a table with its share of the best part.

#include "common.h"

static float Number2SusOffsetRate(int TuneNum);
static float GetSusOffsetRate(StCAROBJ *Car);
static float Number2HydrauLengthRate(int TuneNum);
static float GetHydrauLengthRate(StCAROBJ *Car);
static float NumberToBatteryPowerRate(int TuneNum);
static float GetBatteryPowerRate(StCAROBJ *Car);
static float SUS_LEN_TBL[] = { 0.3f, 0.4f, 0.55f, 0.7f, 0.85f, 1.0f };
static float HYDRAU_LEN_TBL[] = { 0.6f, 0.7f, 0.7f, 0.8f, 0.8f, 0.9f, 0.9f, 1.0f, 1.0f };
static float BATTRY_POWER_TBL[] = { 0.5f, 0.5714f, 0.6428f, 0.7142f, 0.7857f, 0.8571f, 0.9285f, 1.0f };

/*
================
Number2SusOffsetRate
================
*/
static float Number2SusOffsetRate(int TuneNum)
{
    float *tbl = SUS_LEN_TBL;    // our name

    if (TuneNum > 5) {
        TuneNum = 5;
    }
    return tbl[TuneNum];
}

/*
================
GetSusOffsetRate
================
*/
static float GetSusOffsetRate(StCAROBJ *Car)
{
    int num = TableInterface_SusPartsID(Car->ObjectNum);    // our name

    return Number2SusOffsetRate(num);
}

/*
================
GetSusOffsetRateOfCarobj

How long the springs of the car are, 0.3 to 1
================
*/
float GetSusOffsetRateOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->TUNE.SusOffsetRate;
}

/*
================
Number2HydrauLengthRate
================
*/
static float Number2HydrauLengthRate(int TuneNum)
{
    float *tbl = HYDRAU_LEN_TBL;    // our name

    if (TuneNum > 8) {
        TuneNum = 8;
    }
    return tbl[TuneNum];
}

/*
================
GetHydrauLengthRate
================
*/
static float GetHydrauLengthRate(StCAROBJ *Car)
{
    int num = TableInterface_HydroPartsID(Car->ObjectNum);    // our name

    return Number2HydrauLengthRate(num);
}

/*
================
GetHydrauLengthRateOfCarobj

How far the hydraulics of the car can lift it, 0.6 to 1
================
*/
float GetHydrauLengthRateOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->TUNE.HydrauLengthRate;
}

/*
================
NumberToBatteryPowerRate
================
*/
static float NumberToBatteryPowerRate(int TuneNum)
{
    float *tbl = BATTRY_POWER_TBL;    // our name

    if (TuneNum > 7) {
        TuneNum = 7;
    }
    return tbl[TuneNum];
}

/*
================
GetBatteryPowerRate
================
*/
static float GetBatteryPowerRate(StCAROBJ *Car)
{
    int num = TableInterface_BatteryPartsID(Car->ObjectNum);    // our name

    return NumberToBatteryPowerRate(num);
}

/*
================
SetBatteryPowerRateOfCarobj

Sets how strong the battery is at the moment. Rate is what is left of it, 0 to 1.
================
*/
void SetBatteryPowerRateOfCarobj(void *Car, float Rate)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->TUNE.BatteryPowerRate = GetBatteryPowerRate(Car) * Rate;
}

/*
================
GetBatteryPowerRateOfCarobj

How strong the battery is
================
*/
float GetBatteryPowerRateOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->TUNE.BatteryPowerRate;
}

/*
================
TuningCarobj

Looks up the parts of the car
================
*/
void TuningCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->TUNE.SusOffsetRate = GetSusOffsetRate(Car);
    car->TUNE.HydrauLengthRate = GetHydrauLengthRate(Car);
    car->TUNE.BatteryPowerRate = GetBatteryPowerRate(Car);
}

/*
================
SatueiSpecialTune

The best parts for the first player's car, for taking pictures. The numbers are beyond the ends of the tables, which stops at the best. Nothing in the
game calls it.
================
*/
void SatueiSpecialTune(void)
{
    StPARTSIF *tbl = TableInterface_Parts(TableInterface_Car(0));

    tbl->hydroID = 20;
    tbl->batteryID = 20;
    tbl->susID = 20;
}
