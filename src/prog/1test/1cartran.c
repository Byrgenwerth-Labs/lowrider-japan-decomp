// 1cartran.c -- the gears of a car: shifting on its own or by hand, and the reverse gear
//
// ShiftNum is the gear: 0 is the reverse gear, 1 to ShiftMax go forwards.

#include "common.h"

static void ContAutomaShift(StCAROBJ *Car);
static void ContManualShift(StCAROBJ *Car);
static int IsChangeBackGear(StCAROBJ *Car);
static void ExShiftEffect(StCAROBJ *Car);
static StGEARPAR DEFAULT_GEAR = { 5, { -13.212754f, 13.212754f, 7.913675f, 5.352522f, 4.111f, 3.091472f } };

/*
================
ContAutomaShift

Shifts up above 9,000 revolutions a minute with the accelerator pressed, and down below 4,000. For 30 pictures after a change it doesn't go the other
way.
================
*/
static void ContAutomaShift(StCAROBJ *Car)
{
    int shift = Car->TRANS.ShiftNum;
    float rpm = Car->TRANS.JikuRPM * Car->TRANS.GEAR[shift];

    if (Car->ENGINE.AccelRate > 0.0f && shift < Car->TRANS.ShiftMax && !Car->TRANS.ShiftDownTimer) {
        if (rpm > 9000.0f) {
            shift++;
        }
    }
    if (shift > 1 && !Car->TRANS.ShiftUpTimer) {
        if (rpm < 4000.0f) {
            shift--;
        }
    }
    Car->TRANS.ShiftNum = shift;
}

/*
================
ContManualShift

Shifts with the buttons of the pad
================
*/
static void ContManualShift(StCAROBJ *Car)
{
    if (Car->PAD.IsDigSHIFT_UP) {
        if (Car->TRANS.ShiftNum < Car->TRANS.ShiftMax) {
            Car->TRANS.ShiftNum++;
        }
    }
    if (Car->PAD.IsDigSHIFT_DOWN) {
        if (Car->TRANS.ShiftNum > 1) {
            Car->TRANS.ShiftNum--;
        }
    }
}

/*
================
IsChangeBackGear

Whether the reverse gear, when it is asked for, can be put in: from the first gear always, from the others below 60 km/h
================
*/
static int IsChangeBackGear(StCAROBJ *Car)
{
    if (!Car->TRANS.IsReqBACK) {
        return 0;
    }
    if (Car->TRANS.ShiftNum < 2) {
        return 1;
    }
    if (Car->SpeedKmH < 60.0f) {
        return 1;
    }
    return 0;
}

/*
================
ExShiftEffect

Notes whether a higher or a lower gear was put in, and lets the time after that run
================
*/
static void ExShiftEffect(StCAROBJ *Car)
{
    int old = Car->TRANS.BeforShiftNum;

    if (old < Car->TRANS.ShiftNum) {
        Car->TRANS.ShiftCond = 1;
        Car->TRANS.ShiftUpTimer = 30;
    } else if (old > Car->TRANS.ShiftNum) {
        Car->TRANS.ShiftCond = 2;
        Car->TRANS.ShiftDownTimer = 30;
    }

    if (Car->TRANS.ShiftUpTimer) {
        Car->TRANS.ShiftUpTimer--;
    }
    if (Car->TRANS.ShiftDownTimer) {
        Car->TRANS.ShiftDownTimer--;
    }
}

/*
================
ControlSHIFT

Chooses the gear for this picture
================
*/
void ControlSHIFT(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;

    car->TRANS.BeforShiftNum = car->TRANS.ShiftNum;
    if (IsChangeBackGear(Car)) {
        car->TRANS.IsBACK = 1;
        car->TRANS.ShiftNum = 0;
    } else {
        car->TRANS.IsBACK = 0;
        ContManualShift(Car);
        if (car->TRANS.IsAT) {
            ContAutomaShift(car);
        }
    }
    ExShiftEffect(car);
}

/*
================
InitCarTrans
================
*/
void InitCarTrans(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->TRANS.JikuRPM = 0.0f;
    car->TRANS.GEAR = DEFAULT_GEAR.Gear;
    car->TRANS.IsClutchOFF = 1;
    car->TRANS.IsReqClutchON = 0;
    car->TRANS.ShiftNum = 1;
    car->TRANS.ShiftMax = DEFAULT_GEAR.MaxShift;
    car->TRANS.IsAT = 1;
}
