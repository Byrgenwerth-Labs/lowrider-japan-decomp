// 1carhyd.c -- the hydraulics of a car: four cylinders that lift it, each with a switch of its own

#include "common.h"

static float GetOnSpeedOfHydrau(StCARHYD *Hydrau, float PowerRate, float Kajyuu);
static float GetOffSpeedOfHydrau(StCARHYD *Hydrau, float Kajyuu);
static int GetHydrayRateSwitch(StCAROBJ *Car);
static float GetFreeModori(StCARHYD *Hydrau, float dt);
static void SetHydrauSpeed(StCAROBJ *Car);

/*
================
CheckHydrauSwitch

Hands the buttons of the pad on to the four cylinders
================
*/
void CheckHydrauSwitch(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;

    if (car->PAD.IsDigHYD_FR) {
        car->HYD[FRONT_RIGHT].IsON = 1;
    } else {
        car->HYD[FRONT_RIGHT].IsON = 0;
    }
    if (car->PAD.IsDigHYD_FL) {
        car->HYD[FRONT_LEFT].IsON = 1;
    } else {
        car->HYD[FRONT_LEFT].IsON = 0;
    }
    if (car->PAD.IsDigHYD_RR) {
        car->HYD[REAR_RIGHT].IsON = 1;
    } else {
        car->HYD[REAR_RIGHT].IsON = 0;
    }
    if (car->PAD.IsDigHYD_RL) {
        car->HYD[REAR_LEFT].IsON = 1;
    } else {
        car->HYD[REAR_LEFT].IsON = 0;
    }
}

/*
================
GetOnSpeedOfHydrau

How fast a cylinder rises in metres a second: at its full speed without a load, and slower the more of its force the load takes. PowerRate is what the
battery gives.
================
*/
static float GetOnSpeedOfHydrau(StCARHYD *Hydrau, float PowerRate, float Kajyuu)
{
    float power = Hydrau->Power * PowerRate;
    float tor = Hydrau->Torque * power;
    float tt = tor * power - Kajyuu;
    float nn = tor > 0.0f ? Hydrau->Speed * tt / tor : 0.0f;

    return nn;
}

/*
================
GetOffSpeedOfHydrau

How fast a load presses an open cylinder down, in metres a second
================
*/
static float GetOffSpeedOfHydrau(StCARHYD *Hydrau, float Kajyuu)
{
    float spd = -Kajyuu * Hydrau->Teikou;    // our name

    return spd;
}

/*
================
GetHydrayRateSwitch

A bit for each cylinder whose length the car's tuning changes: all four, but only the two at the rear in the modes for unlimited hopping and hopping
with the rear
================
*/
static int GetHydrayRateSwitch(StCAROBJ *Car)
{
    switch (Car->MODE.ModeNum) {
    case MODE_UNLIMITED:
    case MODE_REAR_HOP:
        return 0xC;
    default:
        return 0xF;
    }
}

/*
================
GetFreeModori

How fast an open cylinder comes down on its own, in metres a second
================
*/
static float GetFreeModori(StCARHYD *Hydrau, float dt)
{
    float spd = Hydrau->Modori + dt * (9.80665 * 10.0);    // BUG: Modori stays 0, because nothing puts this speed into it

    if (spd > 9.80665 * 100.0) {
        spd = 980.665f;
    }
    return -spd;
}

/*
================
ExCarHydrau

Moves the four cylinders on by one cycle: up while their switches are on, down otherwise, between 0 and their greatest length
================
*/
void ExCarHydrau(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    float dt = car->Cycle2Sec;
    float power_rate = GetBatteryPowerRateOfCarobj(Car);
    float len_rate = GetHydrauLengthRateOfCarobj(Car);
    int rate_switch = GetHydrayRateSwitch(Car);
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARHYD *hyd = &car->HYD[ii];    // our name
        float len = hyd->Length;
        float spd;

        if (hyd->IsON) {
            spd = GetOnSpeedOfHydrau(hyd, power_rate, car->SUS[ii].MountKgf);
            hyd->Modori = 0.0f;
        } else {
            float mm = GetOffSpeedOfHydrau(hyd, car->SUS[ii].MountKgf);
            float nn = GetFreeModori(hyd, dt);

            spd = mm < nn ? mm : nn;
        }
        len += spd * dt;

        {
            float max = hyd->MaxLength;

            if ((rate_switch >> ii) & 1) {
                max *= len_rate;
            }
            if (len > max) {
                len = max;
                hyd->IsMAX = 1;
            } else {
                hyd->IsMAX = 0;
                if (len < 0.0f) {
                    len = 0.0f;
                }
            }
        }
        hyd->Length = len;
    }
}

/*
================
ResetCarHydrauLength

Lets the car down: all cylinders are empty at once
================
*/
void ResetCarHydrauLength(void *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        ((StCAROBJ *) Car)->HYD[ii].Length = 0.0f;
    }
}

/*
================
SetHydrauSpeed

Works out what the cylinders can do. The table has litres an hour (Capacity) and kilograms for a square centimetre (Torque); a cylinder has a radius
of 1.565 cm.
================
*/
static void SetHydrauSpeed(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARHYD *hyd = &Car->HYD[ii];         // our name
        StHYDPAR *par = Car->PAR->HYD[ii / 2];    // our name

        hyd->MaxLength = par->MaxLength;
        hyd->Speed = par->Capacity / (1.565 * 1.565 * M_PI) * 1000.0 * 0.01 / 3600.0;
        hyd->Torque = par->Torque * (1.565 * 1.565 * M_PI);
        hyd->Teikou = 1.0 / par->Teikou;
        hyd->Modori = 0.0f;
    }
}

/*
================
InitCarHydrau
================
*/
void InitCarHydrau(void *Car)
{
    ResetCarHydrauLength(Car);
    SetHydrauSpeed(Car);
}
