// 1carbrk.c -- the brakes of a car: how far the pedal is pressed, and the force on each wheel
//
// DEFAULT_BRAKE: the front wheels get FrontRate percent of the force, which is WeightRate percent of the car's weight. Data has pairs of a time in
// pictures and the percentage that a digital pad has pressed the pedal by then.

#include "common.h"

static int IsDigBrakeOn(StCAROBJ *Car);
static void GetDigBrakeRate(StCAROBJ *Car);
static void GetAnaBrakeRate(StCAROBJ *Car);
static void CulculateSpeedRate(StCAROBJ *Car);
static void CulcurateFootBrake(StCAROBJ *Car);
static void CulcurateSideBrake(StCAROBJ *Car);
static StBRAKEPAR DEFAULT_BRAKE = {
    60, 120, {
        { 0, 50 },
        { 20, 100 }
    }
};

/*
================
IsDigBrakeOn

Whether the button for the brake is down
================
*/
static int IsDigBrakeOn(StCAROBJ *Car)
{
    return Car->PAD.IsDigBRAKE != 0;
}

/*
================
GetDigBrakeRate

How far the brake is pressed with a digital pad: the longer the button is down, the further, as the table says
================
*/
static void GetDigBrakeRate(StCAROBJ *Car)
{
    if (IsDigBrakeOn(Car)) {
        StBRAKEPAR *table = Car->BRAKE.Table;
        float rate;
        short (*data)[2] = table->Data;
        int time = Car->BRAKE.Timer + 1;
        int tt;
        int rr;
        int ii;

        for (ii = 0;; ii++) {
            if (data[ii][0] >= time) {
                break;
            }
            if (data[ii][1] >= 100) {
                break;
            }
        }
        if (ii == 0) {
            tt = 0;
            rr = 0;
        } else {
            tt = data[ii - 1][0];
            rr = data[ii - 1][1];
        }
        rate = rr + (float) ((data[ii][1] - rr) * (time - tt)) / (data[ii][0] - tt);
        if (rate >= 100.0f) {
            rate = 100.0f;
            time = data[ii][0];
        }
        Car->BRAKE.FumiRate = rate / 100.0;
        Car->BRAKE.Timer = time;
        Car->BRAKE.IsBRAKE = 1;
    } else {
        Car->BRAKE.Timer = 0;
        Car->BRAKE.FumiRate = 0.0f;
        Car->BRAKE.IsBRAKE = 0;
    }
}

/*
================
GetAnaBrakeRate

How far the brake is pressed with an analog pad, 0 to 1
================
*/
static void GetAnaBrakeRate(StCAROBJ *Car)
{
    float rate = Car->PAD.AnaBRAKE / 256.0;    // our name

    Car->BRAKE.FumiRate = rate;
}

/*
================
GetBrakeRate

Works out how far the brake is pressed, and whether the handbrake is on
================
*/
void GetBrakeRate(void *Car)
{
    StCARPAD *pad = &((StCAROBJ *) Car)->PAD;
    StCARBRAKE *brake = &((StCAROBJ *) Car)->BRAKE;

    if (pad->BrakePadType == 0) {
        GetAnaBrakeRate(Car);
    } else {
        GetDigBrakeRate(Car);
    }
    brake->IsSIDE = pad->IsDigSIDE != 0;
}

/*
================
CulculateSpeedRate

How well the brakes grip: 0.75 up to 30 km/h, 1 from 40 km/h on
================
*/
static void CulculateSpeedRate(StCAROBJ *Car)
{
    float speed = Car->SpeedKmH;

    if (speed > 40.0) {
        speed = 40.0f;
    } else if (speed < 30.0) {
        speed = 30.0f;
    }
    Car->BRAKE.SpeedRate = speed / 40.0;
}

/*
================
CulcurateFootBrake

Adds the force of the pedal to the four wheels
================
*/
static void CulcurateFootBrake(StCAROBJ *Car)
{
    float power = Car->BRAKE.BasePower * Car->BRAKE.FumiRate * Car->BRAKE.SpeedRate;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->TRAC.Seidou[ii] += power * Car->BRAKE.Balance[ii];
    }
}

/*
================
CulcurateSideBrake

Adds the force of the handbrake to the rear wheels
================
*/
static void CulcurateSideBrake(StCAROBJ *Car)
{
    float power = Car->BRAKE.BasePower * Car->BRAKE.SpeedRate;

    if (Car->BRAKE.IsSIDE) {
        Car->TRAC.Seidou[2] += power * 2.0;
        Car->TRAC.Seidou[3] += power * 2.0;
    }
}

/*
================
ControlBRAKE

Adds the forces of the brakes for this picture
================
*/
void ControlBRAKE(void *Car)
{
    CulculateSpeedRate(Car);
    CulcurateFootBrake(Car);
    CulcurateSideBrake(Car);
}

/*
================
InitCarBrake
================
*/
void InitCarBrake(void *Car)
{
    StBRAKEPAR *brake = &DEFAULT_BRAKE;
    float rate = brake->WeightRate / 100.0;    // our name

    ((StCAROBJ *) Car)->BRAKE.Table = brake;
    ((StCAROBJ *) Car)->BRAKE.Timer = 0;
    ((StCAROBJ *) Car)->BRAKE.BasePower = ((StCAROBJ *) Car)->BODY.Mass * rate;

    {
        float ff = brake->FrontRate / 100.0;    // our name
        float rr = 1.0f - ff;                   // our name

        ((StCAROBJ *) Car)->BRAKE.Balance[0] = ((StCAROBJ *) Car)->BRAKE.Balance[1] = ff * 0.5;
        ((StCAROBJ *) Car)->BRAKE.Balance[2] = ((StCAROBJ *) Car)->BRAKE.Balance[3] = rr * 0.5;
    }
    ((StCAROBJ *) Car)->BRAKE.IsSIDE = 0;
}
