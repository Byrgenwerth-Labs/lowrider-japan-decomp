// 1careng.c -- the engine of a car: the accelerator, the revolutions, and the torque that reaches the wheels
//
// RPM is the engine's true speed, EffectRPM follows it more slowly and is for what the player hears and sees. Hankura is a clutch that slips,
// Karabukashi revving with the clutch open, Enbure the engine as a brake, Kudou its drive. A gear's ratio stands in TRANS.GEAR; number 0 is the
// reverse gear.

#include "common.h"

static float GetAnaAccelRate(StCAROBJ *Car);
static int IsDigAccelOn(StCAROBJ *Car);
static float GetDigAccelRate(StCAROBJ *Car);
static float EngineRpm2EngineTorque(float *Table, float RPM);
static int IsHanClutch(StCAROBJ *Car);
static float GetRpmOfHankura(float RPM);
static float GetEngineRPM(StCAROBJ *Car);
static void ExShiftEffectReset(StCAROBJ *Car);
static float GetEffectRPM(StCAROBJ *Car);
static float GetRpmOfKarabukashi(StCAROBJ *Car);
static void ExRpmOfClutchOn(StCAROBJ *Car);
static float GetEnbureJikuTorque(StCAROBJ *Car);
static float GetKudouJikuTorque(StCAROBJ *Car);
static void SetEnbureJikuTorque(StCAROBJ *Car);
static void SetKudouJikuTorque(StCAROBJ *Car);
static void SetTireJikuTorque(StCAROBJ *Car);
static int IsClutchOff(StCAROBJ *Car);
static int IsClutchOn(StCAROBJ *Car);
static void ExClutchOff(StCAROBJ *Car);
static void ExClutchOn(StCAROBJ *Car);
static StENGINEPAR DEFAULT_ENGINE = {
    10500,
    {
        0.53f, 1.44f, 2.82f, 6.66f, 18.06f, 26.54f, 31.4f, 34.4f, 36.5f, 37.5f, 36.65f, 35.27f, 33.43f, 31.13f,
        28.7f, 25.68f, 22.0f, 16.42f, 10.05f, 3.81f, 0.46f
    }
};

/*
================
GetAnaAccelRate

How far the accelerator is pressed on an analog pad, 0 to 1. In reverse gear it is always all the way.
================
*/
static float GetAnaAccelRate(StCAROBJ *Car)
{
    if (Car->TRANS.IsBACK) {
        return 1.0f;
    }
    return Car->PAD.AnaACCEL / 256.0;
}

/*
================
IsDigAccelOn

Whether the accelerator is on with a digital pad: never above the speed limit, always in reverse gear, otherwise when its button is down
================
*/
static int IsDigAccelOn(StCAROBJ *Car)
{
    if (IsCarSpeedLimit(Car)) {
        return 0;
    }
    if (Car->TRANS.IsBACK) {
        return 1;
    }
    return Car->PAD.IsDigACCEL != 0;
}

/*
================
GetDigAccelRate

The accelerator with a digital pad: from 0.2 it rises to 1 in 25 pictures while the button is down, and is 0 at once without it
================
*/
static float GetDigAccelRate(StCAROBJ *Car)
{
    float rate;
    int timer = Car->ENGINE.AccelOnTimer;

    if (IsDigAccelOn(Car)) {
        timer += 4;
        if (timer > 100) {
            timer = 100;
        }
        rate = timer * 0.8 / 100.0 + 0.2;
    } else {
        timer -= 8;
        if (timer < 0) {
            timer = 0;
        }
        rate = 0.0f;
    }
    Car->ENGINE.AccelOnTimer = timer;
    return rate;
}

/*
================
GetAccelRate

Works out how far the accelerator is pressed
================
*/
void GetAccelRate(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;

    if (car->PAD.AccelPadType == 0) {
        car->ENGINE.AccelRate = GetAnaAccelRate(Car);
    } else {
        car->ENGINE.AccelRate = GetDigAccelRate(Car);
    }
}

/*
================
EngineRpm2EngineTorque

The torque of the engine at a speed, from a table with a value for every 500 revolutions a minute
================
*/
static float EngineRpm2EngineTorque(float *Table, float RPM)
{
    int nn = RPM / 500.0f;
    float res = RPM - nn * 500;
    float t1;
    float t2;

    if (nn < 0) {
        nn = 0;
    }
    if (nn > 26) {    // BUG: the table has 26 values, so from 12,500 revolutions on t2, and then t1 as well, comes from behind its end
        nn = 26;
    }

    t1 = Table[nn];
    t2 = Table[nn + 1];
    return t1 + (t2 - t1) * res / 500.0f;
}

/*
================
IsHanClutch

Whether the clutch slips: in first gear and in reverse, with the accelerator pressed
================
*/
static int IsHanClutch(StCAROBJ *Car)
{
    if (Car->TRANS.ShiftNum > 1) {
        return 0;
    }
    if (Car->ENGINE.AccelRate == 0.0f) {
        return 0;
    }
    return 1;
}

/*
================
GetRpmOfHankura

The engine's speed with a slipping clutch: 4,500 when the car stands, and 6,000 when the axle turns fast enough for that itself
================
*/
static float GetRpmOfHankura(float RPM)
{
    if (RPM < 0.0f) {
        RPM = 0.0f;
    }
    RPM *= 0.25f;

    return RPM + 4500.0f;
}

/*
================
GetEngineRPM

The engine's speed when the clutch is closed, from that of the axle
================
*/
static float GetEngineRPM(StCAROBJ *Car)
{
    float rpm = Car->TRANS.JikuRPM * Car->TRANS.GEAR[Car->TRANS.ShiftNum];

    if (IsHanClutch(Car)) {
        if (rpm < 6000.0f) {
            rpm = GetRpmOfHankura(rpm);
        }
    }
    return rpm;
}

/*
================
ExShiftEffectReset

Ends a change of gears when EffectRPM has come to the engine's new speed
================
*/
static void ExShiftEffectReset(StCAROBJ *Car)
{
    int rpm = Car->ENGINE.RPM;
    int eff = Car->ENGINE.EffectRPM;

    switch (Car->TRANS.ShiftCond) {
    case 0:
        break;
    case 1:
        if (rpm >= eff) {
            Car->TRANS.ShiftCond = 0;
        }
        break;
    case 2:
        if (rpm <= eff) {
            Car->TRANS.ShiftCond = 0;
        }
        break;
    }
}

/*
================
GetEffectRPM

The next EffectRPM: half of the way to the engine's speed, 400 to 600 revolutions a picture, or all that is left when that is less
================
*/
static float GetEffectRPM(StCAROBJ *Car)
{
    float rpm = Car->ENGINE.RPM;
    float eff = Car->ENGINE.EffectRPM;
    float sa;
    float move;

    if (rpm > -3.0f && rpm < 500.0f) {
        rpm = 500.0f;
    }

    sa = rpm - eff;
    move = sa * 0.5;
    if (sa < 0.0f) {
        if (sa > -400.0f) {
            move = sa;
        } else if (move > -400.0f) {
            move = -400.0f;
        } else if (move < -600.0f) {
            move = -600.0f;
        }
    } else {
        if (sa < 400.0f) {
            move = sa;
        } else if (move < 400.0f) {
            move = 400.0f;
        } else if (move > 600.0f) {
            move = 600.0f;
        }
    }
    return eff + move;
}

/*
================
GetRpmOfKarabukashi

The engine's next speed with the clutch open: a third of the way to what the accelerator asks for, 20 to 400 revolutions a picture, and never below
500
================
*/
static float GetRpmOfKarabukashi(StCAROBJ *Car)
{
    float eng_rpm = Car->ENGINE.RPM;
    float max_rpm = Car->ENGINE.MaxRPM;
    float trg_rpm = max_rpm * Car->ENGINE.AccelRate;
    float move = (trg_rpm - eng_rpm) / 3.0f;

    if (move > 0.0f) {
        if (move < 20.0f) {
            move = 20.0f;
        }
        if (move > 400.0f) {
            move = 400.0f;
        }
    } else {
        if (move > -20.0f) {
            move = -20.0f;
        }
        if (move < -400.0f) {
            move = -400.0f;
        }
    }

    eng_rpm += move;
    if (eng_rpm > max_rpm) {
        eng_rpm = max_rpm;
    }
    if (eng_rpm < 500.0f) {
        eng_rpm = 500.0f;
    }
    return eng_rpm;
}

/*
================
ExRpmOfClutchOn

The engine's speeds while the clutch is closed
================
*/
static void ExRpmOfClutchOn(StCAROBJ *Car)
{
    Car->ENGINE.RPM = GetEngineRPM(Car);
    Car->ENGINE.EffectRPM = GetEffectRPM(Car);
    ExShiftEffectReset(Car);
}

/*
================
GetEnbureJikuTorque

The torque with which the engine brakes: the faster it turns, the more, but 0.4 to 1 times EnburePower
================
*/
static float GetEnbureJikuTorque(StCAROBJ *Car)
{
    float rate = Car->ENGINE.RPM / 8000.0f;

    if (rate < 0.4) {
        rate = 0.4f;
    }
    if (rate > 1.0) {
        rate = 1.0f;
    }
    return Car->ENGINE.EnburePower * rate;
}

/*
================
GetKudouJikuTorque

The torque with which the engine drives the axle. There is none while a higher gear is put in.
================
*/
static float GetKudouJikuTorque(StCAROBJ *Car)
{
    float torque = EngineRpm2EngineTorque(Car->ENGINE.Torque, Car->ENGINE.RPM);    // our name
    float jiku = torque * Car->TRANS.GEAR[Car->TRANS.ShiftNum];

    if (Car->TRANS.ShiftCond == 1) {
        return 0.0f;
    }
    return jiku * Car->ENGINE.AccelRate;
}

/*
================
SetEnbureJikuTorque

Lets the engine brake the wheels
================
*/
static void SetEnbureJikuTorque(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, Car->TRANS.Balance, GetEnbureJikuTorque(Car));
    sceVu0AddVector(Car->TRAC.Seidou, Car->TRAC.Seidou, vec);
    return;
}

/*
================
SetKudouJikuTorque

Lets the engine drive the wheels
================
*/
static void SetKudouJikuTorque(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, Car->TRANS.Balance, GetKudouJikuTorque(Car));
    sceVu0AddVector(Car->TRAC.Kudou, Car->TRAC.Kudou, vec);
    return;
}

/*
================
SetTireJikuTorque

The engine drives the wheels when the accelerator is pressed by a fifth or more, and brakes them otherwise
================
*/
static void SetTireJikuTorque(StCAROBJ *Car)
{
    if (Car->ENGINE.AccelRate < 0.2) {
        SetEnbureJikuTorque(Car);
    } else {
        SetKudouJikuTorque(Car);
    }
}

/*
================
IsClutchOff

Whether the clutch opens: when the car brakes at up to 30 km/h
================
*/
static int IsClutchOff(StCAROBJ *Car)
{
    if (Car->SpeedKmH <= 30.0 && Car->BRAKE.FumiRate != 0.0f) {
        return 1;
    }
    return 0;
}

/*
================
IsClutchOn

Whether the clutch closes again: when that was asked for, or the brake is let go
================
*/
static int IsClutchOn(StCAROBJ *Car)
{
    if (Car->TRANS.IsReqClutchON) {
        return 1;
    }
    if (Car->BRAKE.FumiRate == 0.0f) {
        return 1;
    }
    return 0;
}

/*
================
ExClutchOff

With the clutch open the engine turns on its own. When it closes, the axle gets the engine's speed, or stands still below 1,000 revolutions.
================
*/
static void ExClutchOff(StCAROBJ *Car)
{
    Car->ENGINE.EffectRPM = Car->ENGINE.RPM = GetRpmOfKarabukashi(Car);
    if (IsClutchOn(Car)) {
        float rpm = Car->ENGINE.RPM;

        if (rpm < 1000.0f) {
            rpm = 0.0f;
        }
        EngineRpm2JikuRps(Car, rpm);
        Car->TRANS.IsClutchOFF = 0;
        Car->TRANS.IsReqClutchON = 0;
    }
}

/*
================
ExClutchOn

With the clutch closed the engine and the wheels turn together
================
*/
static void ExClutchOn(StCAROBJ *Car)
{
    if (IsClutchOff(Car)) {
        Car->TRANS.IsClutchOFF = 1;
        Car->TRANS.IsReqClutchON = 0;
    }
    ExRpmOfClutchOn(Car);
    SetTireJikuTorque(Car);
}

/*
================
ControlENGINE

Moves the engine on by one picture
================
*/
void ControlENGINE(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (car->TRANS.IsClutchOFF) {
        ExClutchOff(Car);
    } else {
        ExClutchOn(Car);
    }
}

/*
================
InitCarEngine
================
*/
void InitCarEngine(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->ENGINE.AccelOnTimer = 0;
    car->ENGINE.EnburePower = 300.0f;
    car->ENGINE.MaxRPM = DEFAULT_ENGINE.MaxRPM;
    car->ENGINE.Torque = DEFAULT_ENGINE.Torque;
}
