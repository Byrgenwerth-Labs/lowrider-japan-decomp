// 1carobj.c -- a car and its physics: setting it up and moving it on
//
// A car is worked out four times in each picture (a "cycle" is 1/240 of a second), its hits and its state once.
// Lengths are in metres, angles in radians, masses in kilograms, forces in kilograms (KGF); RpS, MpS and KmH in a name say
// radians or turns a second, metres a second and kilometres an hour. The y axis points down.
// The wheels are FRONT_RIGHT, FRONT_LEFT, REAR_RIGHT and REAR_LEFT.

// The original's file had no prototype for ResetCarHydrauLength()
#define ResetCarHydrauLength SharedResetCarHydrauLength
#include "common.h"
#undef ResetCarHydrauLength

static void ExDEBUG(StCAROBJ *Car);
static void SetCarAngle_Pos(StCAROBJ *Car, float Xpos, float Zpos, float Angle);
static void GetCarSpeed(StCAROBJ *Car);
static int CarobjNum = 0;

/*
================
ExDEBUG

Empty
================
*/
static void ExDEBUG(StCAROBJ *Car)
{
}

/*
================
SetCarAngle_Pos

Puts a car to a place and turns it around the y axis
================
*/
static void SetCarAngle_Pos(StCAROBJ *Car, float Xpos, float Zpos, float Angle)
{
    Car->POS.GravityPosition[0] = Xpos;
    Car->POS.GravityPosition[2] = Zpos;
    RadianXYZ2Quaternion(Car->BODY.Quaternion, 0.0f, Angle, 0.0f);
    SetupShiseiParameter(Car);
}

/*
================
GetCarSpeed
================
*/
static void GetCarSpeed(StCAROBJ *Car)
{
    Car->SpeedKmH = GetVectorLength(Car->BODY.VectorMpS) * 3.6;
}

/*
================
DecodeCarFlag

Switches on what the flags of a car ask for: a wall around it, a limit of its speed, and the corrections that keep its direction or its place
================
*/
void DecodeCarFlag(StCAROBJ *Car)
{
    int flag;

    flag = Car->Flag;

    if (flag & 0x04) {
        SetHoseiSpeedLimit(Car, 10.0f);
    }
    if (flag & 0x10) {
        SetWallHitOfCarobj(Car);
    }
    if (flag & 0x02) {
        SetHoseiMukiOfNowBodyMuki(Car, 0.5f);
    }
    if (flag & 0x80) {
        SetHoseiStreetPositionZ(Car, 0.02f);
    }
    if (flag & 0x100) {
        SetHoseiFixPositionXZ(Car, Car->POS.ModelPosition, 0.5f, 0.01f);
    }
    if (flag & 0x2000) {
        SetHoseiFixPositionXZ(Car, Car->POS.ModelPosition, 0.0f, 0.1f);
    }
    if (flag & 0x400) {
        SetHoseiOuten(Car, 0.005f);
    }
}

/*
================
ex_carobj

Moves a car on by one picture. With flag 0x40 it stands still for this one.
================
*/
void ex_carobj(StCAROBJ *Car)
{
    int cycle = Car->Frame2Cycle;
    int ii;

    if (Car->Flag & 0x40) {
        Car->Flag ^= 0x40;
        ResetCycleImpact(Car);
        return;
    }

    Car->BODY.ShizumiFlag = 0;
    GetCarSpeed(Car);

    ExCarHandring(Car);
    GetBrakeRate(Car);
    GetAccelRate(Car);
    ExCarTraction(Car);
    CheckHydrauSwitch(Car);

    for (ii = 0; ii < cycle; ii++) {
        Car->Cycle = ii;
        ExChangeCarMode(Car);
        ExCarHydrau(Car);
        ExCarSuspention(Car);
        ExCarTire(Car);
        ExCarBump(Car);
        ExCarBody(Car);
        ExDEBUG(Car);
        ResetCycleImpact(Car);
        ExBumpSound(Car);
    }

    CalcurateCarAngle(Car);
    ExCarHit(Car);
    ExCarCond(Car);
    Car->Flag &= ~0x20;
}

/*
================
init_carobj

Sets up a car whose parameters (PAR) and flags are set already, at a place and with an angle around the y axis
================
*/
void init_carobj(StCAROBJ *Car, float Xpos, float Zpos, float Angle)
{
    if (!Car) {
        _ASSERT("1test/1carobj.c", 423);
    }
    if (!Car->PAR) {
        _ASSERT("1test/1carobj.c", 424);
    }
    if (Car->PAR == (StCARPAR *) -1) {
        _ASSERT("1test/1carobj.c", 425);
    }

    Car->ObjectNum = CarobjNum++;
    Car->SpeedKmH = 0.0f;
    Car->Sec2Frame = 60;
    Car->Frame2Cycle = 4;
    Car->Sec2Cycle = 60 * 4;

    Car->Cycle2Sec = 1.0f / (60 * 4);
    Car->Minute2Cycle = 60 * 60 * 4;
    Car->Cycle2Minute = 1.0f / (60 * 60 * 4);
    Car->KMH2MC = 1000.0f / (60 * 60 * 60 * 4);    // metres in a cycle
    Car->MC2KMH = 60 * 60 * 60 * 4 / 1000.0f;
    Car->BODY._Mass = 1.0 / Car->PAR->Mass;
    Car->BODY.Mass = Car->PAR->Mass;
    Car->MODEL.TBL = Car->PAR->MODEL;
    Car->NBattery = Car->PAR->NBattery;

    InitCarobjModel(Car);
    TuningCarobj(Car);
    InitChangeCarMode(Car);

    ResetCarSusLength(Car);
    ResetCarHydrauLength(Car);
    SetCarAngle_Pos(Car, Xpos, Zpos, Angle);
    ResetCarBodySisei(Car);
    SetupShiseiParameter(Car);
    SetupIchiParameter(Car);
    CalcurateCarAngle(Car);

    InitCarHydrau(Car);
    InitCarHandring(Car);
    InitCarTraction(Car);
    InitCarSuspention(Car);
    InitCarBump(Car);
    InitCarTire(Car);
    InitCarBody(Car);
    InitCarPad(Car);
    InitCarHit(Car);
    InitCarCond(Car);
    DecodeCarFlag(Car);
}

/*
================
reset_carobj

Counts the cars from 0 again
================
*/
void reset_carobj(void)
{
    CarobjNum = 0;
}
