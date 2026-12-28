// 1carmode.c -- changing a car from one mode to another: the length and slant of its springs and its centre of gravity move there little by little
//
// The three changes run side by side, and each notes when it is done. Then the rest of the new mode is set. The answers to yes or no are -1 and 0.

#include "common.h"

static int IsEndOfModechange(StCAROBJ *Car);
static void SetEndsignOfModechange(StCAROBJ *Car);
static void ResetEndsignOfModechange(StCAROBJ *Car);
static int IsEndOfMountoffset(StCAROBJ *Car);
static void SetEndsignOfMountoffset(StCAROBJ *Car);
static void ResetEndsignOfMountOffset(StCAROBJ *Car);
static int ExChangeMountOffset(StCAROBJ *Car);
static void SetMountOffset(StCAROBJ *Car);
static void StartSusNormal(StCAROBJ *Car);
static int IsEndOfSusNormal(StCAROBJ *Car);
static void SetEndsignOfSusNormal(StCAROBJ *Car);
static void ResetEndsignOfSusNormal(StCAROBJ *Car);
static int ExChangeSusNormal(StCAROBJ *Car);
static void SetSusNormal(StCAROBJ *Car);
static void SetBatteryRate(StCAROBJ *Car);
static int IsEndOfGravityOffset(StCAROBJ *Car);
static void SetEndsignOfGravityOffset(StCAROBJ *Car);
static void ResetEndsignOfGravityOffset(StCAROBJ *Car);
static int ExChangeGravityOffset(StCAROBJ *Car);
static void SetGravityOffset(StCAROBJ *Car);
static int IsEndOfAllchange(StCAROBJ *Car);
static void *Number2ModeTable(StCAROBJ *Car, int Number);
static void StartModeChange(StCAROBJ *Car);
static void SetHosei(StCAROBJ *Car);
static void SetCarMode(StCAROBJ *Car);
static void GetChangeSpeed(StCAROBJ *Car);

/*
================
IsEndOfModechange

Whether the car has its mode, and no change is under way
================
*/
static int IsEndOfModechange(StCAROBJ *Car)
{
    return Car->MODE.IsEndOfModechange ? -1 : 0;
}

/*
================
SetEndsignOfModechange
================
*/
static void SetEndsignOfModechange(StCAROBJ *Car)
{
    Car->MODE.IsEndOfModechange = -1;
}

/*
================
ResetEndsignOfModechange
================
*/
static void ResetEndsignOfModechange(StCAROBJ *Car)
{
    Car->MODE.IsEndOfModechange = 0;
}

/*
================
IsEndOfMountoffset

Whether the springs have their new length
================
*/
static int IsEndOfMountoffset(StCAROBJ *Car)
{
    return Car->MODE.IsEndOfMountoffset ? -1 : 0;
}

/*
================
SetEndsignOfMountoffset
================
*/
static void SetEndsignOfMountoffset(StCAROBJ *Car)
{
    Car->MODE.IsEndOfMountoffset = -1;
}

/*
================
ResetEndsignOfMountOffset
================
*/
static void ResetEndsignOfMountOffset(StCAROBJ *Car)
{
    Car->MODE.IsEndOfMountoffset = 0;
}

/*
================
ExChangeMountOffset

Lengthens the four springs by up to half a metre a second or shortens them by up to 0.8. Returns -1 when all have the length of the mode.
================
*/
static int ExChangeMountOffset(StCAROBJ *Car)
{
    StCARMODE *mode = &Car->MODE;
    StMODEPAR *tbl = mode->TBL;
    float rate = GetSusOffsetRateOfCarobj(Car);
    int nn = 0;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        float len = Car->SUS[ii].AdjusterLen;
        float trg = tbl->AdjusterLen[ii] * rate;

        if (len < trg) {
            len += mode->MountUpSpeed;
            if (len >= trg) {
                len = trg;
                nn++;
            }
        } else {
            len += mode->MountDownSpeed;
            if (len <= trg) {
                len = trg;
                nn++;
            }
        }
        Car->SUS[ii].AdjusterLen = len;
    }
    return nn == 4 ? -1 : 0;
}

/*
================
SetMountOffset

Gives the springs the length of the mode at once
================
*/
static void SetMountOffset(StCAROBJ *Car)
{
    StMODEPAR *tbl = Car->MODE.TBL;
    float rate = GetSusOffsetRateOfCarobj(Car);
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->SUS[ii].AdjusterLen = tbl->AdjusterLen[ii] * rate;
    }
}

/*
================
StartSusNormal

Notes the slant that the springs have and the one of the mode
================
*/
static void StartSusNormal(StCAROBJ *Car)
{
    StSUSNOR *nor = &Car->MODE.SUSNOR;
    StMODEPAR *tbl = Car->MODE.TBL;
    int ii;

    nor->tt = 0.0f;
    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;    // our name
        sceVu0FMATRIX mat;    // our name

        sceVu0RotMatrix(mat, MATRIX_UNIT, *tbl->SusNormal[ii]);
        sceVu0ApplyMatrix(vec, mat, VECTOR_Y_NOR);
        sceVu0Normalize(nor->End[ii], vec);
        sceVu0Normalize(nor->Start[ii], Car->SUS[ii].Normal);
    }
}

/*
================
IsEndOfSusNormal

Whether the springs have their new slant
================
*/
static int IsEndOfSusNormal(StCAROBJ *Car)
{
    return Car->MODE.IsEndOfSusNormal ? -1 : 0;
}

/*
================
SetEndsignOfSusNormal
================
*/
static void SetEndsignOfSusNormal(StCAROBJ *Car)
{
    Car->MODE.IsEndOfSusNormal = -1;
}

/*
================
ResetEndsignOfSusNormal
================
*/
static void ResetEndsignOfSusNormal(StCAROBJ *Car)
{
    Car->MODE.IsEndOfSusNormal = 0;
}

/*
================
ExChangeSusNormal

Slants the springs, which takes a second. Returns -1 when they have the slant of the mode.
================
*/
static int ExChangeSusNormal(StCAROBJ *Car)
{
    StSUSNOR *nor = &Car->MODE.SUSNOR;
    float tt = nor->tt;

    tt += nor->Speed;
    if (tt >= 1.0) {
        int ii;

        for (ii = 0; ii < 4; ii++) {
            sceVu0CopyVector(Car->SUS[ii].Normal, nor->End[ii]);
        }
        CaluculateSusMatrix(Car);
        return -1;
    } else {
        int ii;

        for (ii = 0; ii < 4; ii++) {
            sceVu0FVECTOR vec;    // our name

            sceVu0InterVector(vec, nor->End[ii], nor->Start[ii], tt);
            sceVu0Normalize(Car->SUS[ii].Normal, vec);
        }
        CaluculateSusMatrix(Car);
        nor->tt = tt;
        return 0;
    }
}

/*
================
SetSusNormal

Gives the springs the slant of the mode at once
================
*/
static void SetSusNormal(StCAROBJ *Car)
{
    StMODEPAR *tbl = Car->MODE.TBL;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FMATRIX mat;    // our name

        sceVu0RotMatrix(mat, MATRIX_UNIT, *tbl->SusNormal[ii]);
        sceVu0ApplyMatrix(Car->SUS[ii].Normal, mat, VECTOR_Y_NOR);
    }
    CaluculateSusMatrix(Car);
}

/*
================
SetBatteryRate

Sets the strength of the four cylinders of the hydraulics
================
*/
static void SetBatteryRate(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->HYD[ii].Power = Car->NBattery * Car->MODE.TBL->BatteryRate[ii];
    }
}

/*
================
IsEndOfGravityOffset

Whether the centre of gravity has its new place
================
*/
static int IsEndOfGravityOffset(StCAROBJ *Car)
{
    return Car->MODE.IsEndOfGravityOffset ? -1 : 0;
}

/*
================
SetEndsignOfGravityOffset
================
*/
static void SetEndsignOfGravityOffset(StCAROBJ *Car)
{
    Car->MODE.IsEndOfGravityOffset = -1;
}

/*
================
ResetEndsignOfGravityOffset
================
*/
static void ResetEndsignOfGravityOffset(StCAROBJ *Car)
{
    Car->MODE.IsEndOfGravityOffset = 0;
}

/*
================
ExChangeGravityOffset

Moves the centre of gravity towards its place in the mode, with 20 km/h along each axis. Returns -1 when it is there.
================
*/
static int ExChangeGravityOffset(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    StMODEPAR *tbl = Car->MODE.TBL;
    sceVu0FVECTOR vec;
    float spd = Car->Cycle2Sec * (20.0 * (1000.0 / 3600.0));
    int nn = 0;
    int ii;

    vec[0] = par->JyuushinOff[0];
    vec[1] = par->JyuushinOff[1] + tbl->JyuushinnOff[0];
    vec[2] = par->JyuushinOff[2] + tbl->JyuushinnOff[1];
    for (ii = 0; ii < 3; ii++) {
        float ss = vec[ii] - Car->POS.GravityOffset[ii];

        if (ss < 0.0f) {
            if (ss < -spd) {
                ss = -spd;
            } else {
                nn++;
            }
        } else {
            if (ss > spd) {
                ss = spd;
            } else {
                nn++;
            }
        }
        vec[ii] = ss;
    }
    AdjustGravityOffset(Car, vec);
    return nn == 3 ? -1 : 0;
}

/*
================
SetGravityOffset

Puts the centre of gravity to its place in the mode at once
================
*/
static void SetGravityOffset(StCAROBJ *Car)
{
    SetupGravityOffset(Car);
    SetupOffsetParameter(Car);
}

/*
================
IsEndOfAllchange

Whether all three changes are done
================
*/
static int IsEndOfAllchange(StCAROBJ *Car)
{
    if (!IsEndOfMountoffset(Car)) {
        return 0;
    }
    if (!IsEndOfSusNormal(Car)) {
        return 0;
    }
    if (!IsEndOfGravityOffset(Car)) {
        return 0;
    }
    return -1;
}

/*
================
Number2ModeTable

The table of a mode (MODE_NORMAL ...) for the kind of car
================
*/
static void *Number2ModeTable(StCAROBJ *Car, int Number)
{
    StCARPAR *par = Car->PAR;

    return par->MODE[Number];
}

/*
================
StartModeChange
================
*/
static void StartModeChange(StCAROBJ *Car)
{
    ResetEndsignOfModechange(Car);
    ResetEndsignOfGravityOffset(Car);
    ResetEndsignOfMountOffset(Car);
    StartSusNormal(Car);
    ResetEndsignOfSusNormal(Car);
}

/*
================
RequestChangeCarMode

Begins the change to a mode that is given by its table
================
*/
void RequestChangeCarMode(void *Car, StMODEPAR *Table)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->MODE.TBL = Table;
    StartModeChange(Car);
}

/*
================
SetHosei

Switches on the corrections of the mode. HoseiBit has a bit for each: 0x02 direction, 0x04 level, 0x08 roll, 0x10 pitch, 0x20 and 0x40 the two
diagonals.
================
*/
static void SetHosei(StCAROBJ *Car)
{
    StMODEPAR *tbl = Car->MODE.TBL;
    float rate = tbl->HoseiRate;
    int bit = tbl->HoseiBit;

    if (bit & 0x02) {
        SetHoseiMukiOfNowBodyMuki(Car, rate);
    }
    if (bit & 0x04) {
        SetHoseiSuihei(Car, rate);
    }
    if (bit & 0x08) {
        SetHoseiRoll(Car, rate);
    }
    if (bit & 0x10) {
        SetHoseiPitch(Car, rate);
    }
    if (bit & 0x20) {
        SetHoseiRightTaikaku(Car, rate);
    }
    if (bit & 0x40) {
        SetHoseiLeftTaikaku(Car, rate);
    }
}

/*
================
SetCarMode

Sets everything that belongs to the mode at once
================
*/
static void SetCarMode(StCAROBJ *Car)
{
    SetMountOffset(Car);
    SetGravityOffset(Car);
    SetSusNormal(Car);
    SetBatteryRate(Car);
    SetShukanseiMatrix(Car);
    SetHosei(Car);
}

/*
================
RequestChangeCarModeNum

Begins the change to a mode, MODE_NORMAL and so on. The pedals, the hydraulics and the corrections are let go.
================
*/
void RequestChangeCarModeNum(void *Car, int Number)
{
    FreeControlOfCarobj(Car);
    ResetAllHosei(Car);
    RequestChangeCarMode(Car, Number2ModeTable(Car, Number));
}

/*
================
GetChangeSpeed

How far the changes go in a cycle
================
*/
static void GetChangeSpeed(StCAROBJ *Car)
{
    StCARMODE *mode = &Car->MODE;
    float dt = Car->Cycle2Sec;

    mode->MountUpSpeed = dt * 0.5;
    mode->MountDownSpeed = dt * -0.8;
    mode->SUSNOR.Speed = dt;
}

/*
================
InitChangeCarMode

Gives a new car the mode MODE.ModeNum at once
================
*/
void InitChangeCarMode(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    GetChangeSpeed(Car);
    SetEndsignOfModechange(Car);
    car->MODE.TBL = Number2ModeTable(Car, car->MODE.ModeNum);
    SetCollectAngleTiming(Car, 20);
    SetCarMode(Car);
}

/*
================
ExChangeCarMode

Moves a change of the mode on by one cycle
================
*/
void ExChangeCarMode(void *Car)
{
    if (!IsEndOfModechange(Car)) {
        if (!IsEndOfMountoffset(Car)) {
            if (ExChangeMountOffset(Car)) {
                SetEndsignOfMountoffset(Car);
            }
        }
        if (!IsEndOfGravityOffset(Car)) {
            if (ExChangeGravityOffset(Car)) {
                SetEndsignOfGravityOffset(Car);
            }
        }
        if (!IsEndOfSusNormal(Car)) {
            if (ExChangeSusNormal(Car)) {
                SetEndsignOfSusNormal(Car);
            }
        }
        if (IsEndOfAllchange(Car)) {
            SetEndsignOfModechange(Car);
            SetCarMode(Car);
            SetCollectAngleTiming(Car, 30);
        }
    }
}
