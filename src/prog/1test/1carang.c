// 1carang.c -- how a car lies: its angles, and whether it is on its roof, its side or its end
//
// The angles are above zero when the front, the right side or the corner points down. Max... and Min... are the last turning points of a movement up
// and down. The answers to yes or no are -1 and 0.

#include "common.h"

static float GetHoukou(float *Normal);
static float GetHolizonAngle(float *Normal);
static int IsKamenoko(StCAROBJ *Car);
static void CheckKamenoko(StCAROBJ *Car);
static int IsCandleStick(StCAROBJ *Car);
static void CheckCandleStick(StCAROBJ *Car);
static int IsYokodaoshi(StCAROBJ *Car);
static void CheckYokodaoshi(StCAROBJ *Car);
static void CalcuratePitch(StCAROBJ *Car);
static void CalcurateRoll(StCAROBJ *Car);
static void CalcurateRTaikaku(StCAROBJ *Car);
static void CalcurateLTaikaku(StCAROBJ *Car);

/*
================
GetHoukou

The direction of a vector seen from above, in radians, 0 along the z axis
================
*/
static float GetHoukou(float *Normal)
{
    return atan2f(Normal[0], Normal[2]);
}

/*
================
GetHolizonAngle

The angle between a direction and the horizontal, above zero when it points down
================
*/
static float GetHolizonAngle(float *Normal)
{
    sceVu0FVECTOR vec;
    float ret;

    sceVu0CopyVector(vec, Normal);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    ret = VectorArcAngle(vec, Normal);
    if (Normal[1] < 0.0f) {
        return -ret;
    }
    return ret;
}

/*
================
IsKamenoko

Whether the car lies on its roof like a turtle: it leans by more than 100 degrees
================
*/
static int IsKamenoko(StCAROBJ *Car)
{
    return Car->ANGLE.KatamukiRyou > 100.0 * M_PI / 180.0 ? -1 : 0;
}

/*
================
CheckKamenoko

Notes that the car lies on its roof when it has done so for half a second
================
*/
static void CheckKamenoko(StCAROBJ *Car)
{
    int now = IsKamenoko(Car);    // our name

    if (now) {
        if (Car->ANGLE.TimerOfKamenoko > Car->Sec2Cycle * 0.5) {
            Car->ANGLE.IsKamenoko = -1;
        } else {
            Car->ANGLE.TimerOfKamenoko++;
        }
    } else {
        Car->ANGLE.TimerOfKamenoko = 0;
        Car->ANGLE.IsKamenoko = 0;
    }
}

/*
================
IsCandleStick

Whether the car stands on its rear and no longer swings
================
*/
static int IsCandleStick(StCAROBJ *Car)
{
    float max = Car->ANGLE.MaxPitch;
    float min = Car->ANGLE.MinPitch;

    if (max - min < 2.0 * M_PI / 180.0) {
        if (Car->ANGLE.Pitch < -30.0 * M_PI / 180.0) {
            return -1;
        }
    }
    return 0;
}

/*
================
CheckCandleStick

Notes that the car stands on its rear when it has done so for a fifth of a second
================
*/
static void CheckCandleStick(StCAROBJ *Car)
{
    int now = IsCandleStick(Car);    // our name

    if (now) {
        if (Car->ANGLE.TimerOfCandleStick > Car->Sec2Cycle * 0.2) {
            Car->ANGLE.IsCandleStick = -1;
        } else {
            Car->ANGLE.TimerOfCandleStick++;
        }
    } else {
        Car->ANGLE.TimerOfCandleStick = 0;
        Car->ANGLE.IsCandleStick = 0;
    }
}

/*
================
IsYokodaoshi

Whether the car lies on its side and no longer swings
================
*/
static int IsYokodaoshi(StCAROBJ *Car)
{
    float max = Car->ANGLE.MaxRoll;
    float min = Car->ANGLE.MinRoll;
    float aa = fabsf(Car->ANGLE.Roll);

    if (max - min < 2.0 * M_PI / 180.0) {
        if (aa > 80.0 * M_PI / 180.0 && aa < 140.0 * M_PI / 180.0) {
            return -1;
        }
    }
    return 0;
}

/*
================
CheckYokodaoshi

Notes that the car lies on its side when it has done so for a second
================
*/
static void CheckYokodaoshi(StCAROBJ *Car)
{
    int now = IsYokodaoshi(Car);    // our name

    if (now) {
        if (Car->ANGLE.TimerOfYokodaoshi > Car->Sec2Cycle) {
            Car->ANGLE.IsYokodaoshi = -1;
        } else {
            Car->ANGLE.TimerOfYokodaoshi++;
        }
    } else {
        Car->ANGLE.TimerOfYokodaoshi = 0;
        Car->ANGLE.IsYokodaoshi = 0;
    }
}

/*
================
CalcuratePitch

The angle from front to rear, and its turning points
================
*/
static void CalcuratePitch(StCAROBJ *Car)
{
    float old = Car->ANGLE.Pitch;
    float now = GetHolizonAngle(Car->BODY.NormalZ);
    float dd = now - old;

    if (Car->ANGLE.DirPitch > 0) {
        if (dd <= 0.0f) {
            Car->ANGLE.MaxPitch = old;
            Car->ANGLE.DirPitch = -1;
        }
    } else {
        if (dd >= 0.0f) {
            Car->ANGLE.MinPitch = old;
            Car->ANGLE.DirPitch = 1;
        }
    }
    Car->ANGLE.Pitch = now;
}

/*
================
CalcurateRoll

The angle from side to side, and its turning points
================
*/
static void CalcurateRoll(StCAROBJ *Car)
{
    float old = Car->ANGLE.Roll;
    float now = GetHolizonAngle(Car->BODY.NormalX);
    float dd = now - old;

    if (Car->ANGLE.DirRoll > 0) {
        if (dd <= 0.0f) {
            Car->ANGLE.MaxRoll = old;
            Car->ANGLE.DirRoll = -1;
        }
    } else {
        if (dd >= 0.0f) {
            Car->ANGLE.MinRoll = old;
            Car->ANGLE.DirRoll = 1;
        }
    }
    Car->ANGLE.Roll = now;
}

/*
================
CalcurateRTaikaku

The angle of the first diagonal, and its turning points
================
*/
static void CalcurateRTaikaku(StCAROBJ *Car)
{
    float old = Car->ANGLE.RTaikaku;
    float now = GetHolizonAngle(Car->BODY.NormalTaikaku[0]);
    float dd = now - old;

    if (Car->ANGLE.DirRTaikaku > 0) {
        if (dd <= 0.0f) {
            Car->ANGLE.MaxRTaikaku = old;
            Car->ANGLE.DirRTaikaku = -1;
        }
    } else {
        if (dd >= 0.0f) {
            Car->ANGLE.MinRTaikaku = old;
            Car->ANGLE.DirRTaikaku = 1;
        }
    }
    Car->ANGLE.RTaikaku = now;
}

/*
================
CalcurateLTaikaku

The angle of the second diagonal, and its turning points
================
*/
static void CalcurateLTaikaku(StCAROBJ *Car)
{
    float old = Car->ANGLE.LTaikaku;
    float now = GetHolizonAngle(Car->BODY.NormalTaikaku[1]);
    float dd = now - old;

    if (Car->ANGLE.DirLTaikaku > 0) {
        if (dd <= 0.0f) {
            Car->ANGLE.MaxLTaikaku = old;
            Car->ANGLE.DirLTaikaku = -1;
        }
    } else {
        if (dd >= 0.0f) {
            Car->ANGLE.MinLTaikaku = old;
            Car->ANGLE.DirLTaikaku = 1;
        }
    }
    Car->ANGLE.LTaikaku = now;
}

/*
================
CalcurateCarAngle

Works out everything about how the car lies, in every cycle. Above 150 degrees it counts as upside down.
================
*/
void CalcurateCarAngle(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->ANGLE.KatamukiRyou = VectorArcAngle(car->BODY.NormalY, VECTOR_Y_NOR);
    car->ANGLE.Muki = GetHoukou(car->BODY.NormalZ);
    car->ANGLE.KatamukiMuki = GetHoukou(car->BODY.NormalY);
    car->ANGLE.IsBodyUra = car->ANGLE.KatamukiRyou > 150.0 * M_PI / 180.0 ? -1 : 0;

    CalcuratePitch(Car);
    CalcurateRoll(Car);
    CalcurateRTaikaku(Car);
    CalcurateLTaikaku(Car);

    CheckKamenoko(Car);
    CheckCandleStick(Car);
    CheckYokodaoshi(Car);
}
