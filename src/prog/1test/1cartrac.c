// 1cartrac.c -- what turns the wheels of a car: engine, gears and brakes, once for each picture

#include "common.h"

static void ResetTraction(StCAROBJ *Car);
static void SetTractionRate(StCAROBJ *Car);

/*
================
ResetTraction
================
*/
static void ResetTraction(StCAROBJ *Car)
{
    sceVu0CopyVector(Car->TRAC.Seidou, VECTOR_ZERO);
    sceVu0CopyVector(Car->TRAC.Kudou, VECTOR_ZERO);
}

/*
================
SetTractionRate

Which part of the engine's power goes to each wheel: the two at the front share FrontTractionRate, those at the rear the rest
================
*/
static void SetTractionRate(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    float ff = par->FrontTractionRate;
    float rr = 1.0f - ff;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->TRANS.Balance[ii] = ii < 2 ? ff * 0.5 : rr * 0.5;
    }
}

/*
================
ExCarTraction
================
*/
void ExCarTraction(void *Car)
{
    ResetTraction(Car);
    ControlSHIFT(Car);
    ControlENGINE(Car);
    ControlBRAKE(Car);
}

/*
================
InitCarTraction
================
*/
void InitCarTraction(void *Car)
{
    SetTractionRate(Car);
    InitCarTrans(Car);
    InitCarBrake(Car);
    InitCarEngine(Car);
}
