// 1caradj.c -- corrections of a car's movement (Hosei): they pull it to a place, a direction or an angle, so that the player needn't do it all himself
//
// SetHosei... switches a correction on, ExHosei... carries it out in every cycle. Its rate is the part of the way that it goes in a second.

#include "common.h"

static void KatamukiHosei(float *Qrt, float *Nor, float Rate);
static void ExHoseiMuki(StCAROBJ *Car);
static void ExHoseiSuihei(StCAROBJ *Car);
static void ExHoseiRoll(StCAROBJ *Car);
static void ExHoseiPitch(StCAROBJ *Car);
static void ExHoseiRightTaikaku(StCAROBJ *Car);
static void ExHoseiLeftTaikaku(StCAROBJ *Car);
static void ExHoseiStreetPositionZ(StCAROBJ *Car);
static int IsTaikakuMode(StCAROBJ *Car);
static void ExHoseiFixPositionXZ(StCAROBJ *Car);
static void SetHoseiImpact(StCAROBJ *Car, float Power);
static int IsOutenHoseiMode(StCAROBJ *Car);
static void ExHoseiOuten(StCAROBJ *Car);

/*
================
KatamukiHosei

Turns Qrt so that Nor, an axis of the car, comes nearer to the horizontal
================
*/
static void KatamukiHosei(float *Qrt, float *Nor, float Rate)
{
    sceVu0FVECTOR vec;

    sceVu0CopyVector(vec, Nor);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    AdjustMukiQuaternion(Qrt, Nor, vec, Rate);
}

/*
================
SetHoseiSpeedLimit

Above this speed the accelerator does nothing
================
*/
void SetHoseiSpeedLimit(void *Car, float KmH)
{
    ((StCAROBJ *) Car)->HOSEI.SPEED.Limit = KmH;
    ((StCAROBJ *) Car)->HOSEI.SPEED.IsHosei = 1;
}

/*
================
IsCarSpeedLimit

Whether the car is faster than its limit, if it has one
================
*/
int IsCarSpeedLimit(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (car->HOSEI.SPEED.IsHosei) {
        if (car->SpeedKmH > car->HOSEI.SPEED.Limit) {
            return 1;
        }
    }
    return 0;
}

/*
================
SetHoseiMuki

Turns the car to a direction. AngleY is its angle about the vertical axis.
================
*/
void SetHoseiMuki(void *Car, float AngleY, float Rate)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.MUKI.HoseiRate = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.MUKI.HoseiRate = rate;
    }
    sceVu0RotMatrixY(mat, MATRIX_UNIT, AngleY);
    sceVu0ApplyMatrix(vec, mat, VECTOR_MZ_NOR);
    sceVu0Normalize(((StCAROBJ *) Car)->HOSEI.MUKI.MukiNorm, vec);
    ((StCAROBJ *) Car)->HOSEI.MUKI.IsHosei = 1;
    return;
}

/*
================
SetHoseiMukiOfNowBodyMuki

Keeps the car in the direction that it has now
================
*/
void SetHoseiMukiOfNowBodyMuki(void *Car, float Rate)
{
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;
    sceVu0FVECTOR vec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.MUKI.HoseiRate = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.MUKI.HoseiRate = rate;
    }
    sceVu0ApplyMatrix(vec, ((StCAROBJ *) Car)->BODY.Matrix, VECTOR_Z_NOR);
    vec[1] = 0.0f;
    sceVu0Normalize(((StCAROBJ *) Car)->HOSEI.MUKI.MukiNorm, vec);
    ((StCAROBJ *) Car)->HOSEI.MUKI.IsHosei = 1;
    return;
}

/*
================
ExHoseiMuki

Turns the car to its direction, and stops its turning about the vertical axis
================
*/
static void ExHoseiMuki(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    Car->BODY.KakusokudoRpS[1] = 0.0f;
    sceVu0CopyVector(vec, Car->BODY.NormalZ);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    AdjustMukiQuaternion(Car->BODY.Quaternion, vec, Car->HOSEI.MUKI.MukiNorm, Car->HOSEI.MUKI.HoseiRate);
}

/*
================
SetHoseiSuihei

Pulls the car into the horizontal
================
*/
void SetHoseiSuihei(void *Car, float Rate)
{
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.SUIHEI.HoseiRate = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.SUIHEI.HoseiRate = rate;
    }
    ((StCAROBJ *) Car)->HOSEI.SUIHEI.IsHosei = 1;
}

/*
================
ExHoseiSuihei
================
*/
static void ExHoseiSuihei(StCAROBJ *Car)
{
    AdjustMukiQuaternion(Car->BODY.Quaternion, Car->BODY.NormalY, VECTOR_Y_NOR, Car->HOSEI.SUIHEI.HoseiRate);
}

/*
================
SetHoseiRoll

Holds the car level from its left to its right side
================
*/
void SetHoseiRoll(void *Car, float Rate)
{
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.ROLL.HoseiRate = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.ROLL.HoseiRate = rate;
    }
    ((StCAROBJ *) Car)->HOSEI.ROLL.IsHosei = 1;
}

/*
================
ExHoseiRoll
================
*/
static void ExHoseiRoll(StCAROBJ *Car)
{
    KatamukiHosei(Car->BODY.Quaternion, Car->BODY.NormalX, Car->HOSEI.ROLL.HoseiRate);
}

/*
================
SetHoseiPitch

Holds the car level from its front to its rear
================
*/
void SetHoseiPitch(void *Car, float Rate)
{
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.PITCH.HoseiRate = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.PITCH.HoseiRate = rate;
    }
    ((StCAROBJ *) Car)->HOSEI.PITCH.IsHosei = 1;
}

/*
================
ExHoseiPitch
================
*/
static void ExHoseiPitch(StCAROBJ *Car)
{
    KatamukiHosei(Car->BODY.Quaternion, Car->BODY.NormalZ, Car->HOSEI.PITCH.HoseiRate);
}

/*
================
SetHoseiRightTaikaku

Holds the first diagonal of the car level
================
*/
void SetHoseiRightTaikaku(void *Car, float Rate)
{
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.TAIKAKU.HoseiRate[0] = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.TAIKAKU.HoseiRate[0] = rate;
    }
    ((StCAROBJ *) Car)->HOSEI.TAIKAKU.IsHosei[0] = 1;
}

/*
================
ExHoseiRightTaikaku
================
*/
static void ExHoseiRightTaikaku(StCAROBJ *Car)
{
    KatamukiHosei(Car->BODY.Quaternion, Car->BODY.NormalTaikaku[0], Car->HOSEI.TAIKAKU.HoseiRate[0]);
}

/*
================
SetHoseiLeftTaikaku

Holds the second diagonal of the car level
================
*/
void SetHoseiLeftTaikaku(void *Car, float Rate)
{
    float rate = Rate * ((StCAROBJ *) Car)->Cycle2Sec;

    if (rate > 1.0f) {
        ((StCAROBJ *) Car)->HOSEI.TAIKAKU.HoseiRate[1] = 1.0f;
    } else {
        ((StCAROBJ *) Car)->HOSEI.TAIKAKU.HoseiRate[1] = rate;
    }
    ((StCAROBJ *) Car)->HOSEI.TAIKAKU.IsHosei[1] = 1;
}

/*
================
ExHoseiLeftTaikaku
================
*/
static void ExHoseiLeftTaikaku(StCAROBJ *Car)
{
    KatamukiHosei(Car->BODY.Quaternion, Car->BODY.NormalTaikaku[1], Car->HOSEI.TAIKAKU.HoseiRate[1]);
}

/*
================
SetHoseiStreetPositionZ

Pulls the car to z = 0
================
*/
void SetHoseiStreetPositionZ(void *Car, float Rate)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HOSEI.FIXPOS.IsHoseiZ = 1;
    car->HOSEI.FIXPOS.HoseiRate = Rate;
}

/*
================
ExHoseiStreetPositionZ

Pushes the car to z = 0, with the square of its distance. Nothing happens when it leans by 80 degrees or more.
================
*/
static void ExHoseiStreetPositionZ(StCAROBJ *Car)
{
    if (Car->ANGLE.KatamukiRyou < 80.0 * M_PI / 180.0) {
        float zz = Car->POS.GravityPosition[2];
        float dd = zz * zz;

        if (zz < 0.0f) {
            dd = -dd;
        }
        Car->BODY.VectorMpS[2] -= dd * Car->HOSEI.FIXPOS.HoseiRate;
    }
}

/*
================
SetHoseiFixPositionXZ

Pulls the car to a place when it is farther from it than MinimamLength. The height doesn't count.
================
*/
void SetHoseiFixPositionXZ(void *Car, float *POS, float MinimamLength, float Rate)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HOSEI.FIXPOS.HoseiRate = Rate;
    car->HOSEI.FIXPOS.MinimamLength = MinimamLength;
    sceVu0CopyVector(car->HOSEI.FIXPOS.HoseiPos, POS);
    car->HOSEI.FIXPOS.IsHoseiXZ = 1;
}

/*
================
IsTaikakuMode

Whether the car stands on a diagonal
================
*/
static int IsTaikakuMode(StCAROBJ *Car)
{
    int nn = Car->MODE.ModeNum;

    return nn == MODE_LIFT_RTAIKAKU || nn == MODE_LIFT_LTAIKAKU;
}

/*
================
ExHoseiFixPositionXZ

Gives the car a speed towards its place. Nothing happens when it leans by more than 45 degrees or stands on a diagonal.
================
*/
static void ExHoseiFixPositionXZ(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    if (Car->ANGLE.KatamukiRyou > 45.0 * M_PI / 180.0) {
        return;
    }
    if (IsTaikakuMode(Car)) {
        return;
    }

    sceVu0SubVector(vec, Car->HOSEI.FIXPOS.HoseiPos, Car->POS.ModelPosition);
    vec[1] = 0.0f;
    if (GetVectorLength(vec) > Car->HOSEI.FIXPOS.MinimamLength) {
        sceVu0FVECTOR dam;
        float rate = Car->HOSEI.FIXPOS.HoseiRate;

        sceVu0ScaleVector(dam, Car->BODY.VectorMpS, rate * -1.0);
        sceVu0ScaleVector(vec, vec, rate);
        sceVu0AddVector(vec, vec, dam);
        vec[1] = 0.0f;
        sceVu0AddVector(Car->BODY.VectorMpS, Car->BODY.VectorMpS, vec);
    }
}

/*
================
SetHoseiImpact

A force on a point five metres along the car's vertical axis, which turns the car upright. Power is its size for each kilogram of the car.
================
*/
static void SetHoseiImpact(StCAROBJ *Car, float Power)
{
    sceVu0FVECTOR qrt;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR off;

    VectorArc2Quaternion(qrt, Car->BODY.NormalY, VECTOR_Y_NOR);
    SlerpQuaternion(qrt, UNIT_QUATERNION, qrt, 0.1f);
    NormalizeQuaternion(qrt, qrt);
    ApplyQuaternion(vec, qrt, Car->BODY.NormalY);
    sceVu0SubVector(vec, vec, Car->BODY.NormalY);
    sceVu0ScaleVector(off, Car->BODY.NormalY, 5.0f);
    sceVu0ScaleVector(vec, vec, Car->BODY.Mass * Power);
    EntryCycleImpact(&Car->IMPACT, 0x300 | IMP_NUM_HOSEI, off, vec);
}

/*
================
IsOutenHoseiMode

Whether the car may be kept from tipping over: not in the modes that lay it on its side or stand it on its end
================
*/
static int IsOutenHoseiMode(StCAROBJ *Car)
{
    int nn = Car->MODE.ModeNum;

    return nn < MODE_SIDEKOKE;
}

/*
================
SetHoseiOuten

Keeps the car from tipping over. Nothing reads the rate.
================
*/
void SetHoseiOuten(void *Car, float Rate)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HOSEI.OUTEN.HoseiRate = Rate;
    car->HOSEI.OUTEN.HoseiSwitch = 0;
    car->HOSEI.OUTEN.IsHosei = 1;
}

/*
================
ExHoseiOuten

Pushes the car upright once it leans by more than 55 degrees, until it is below 45 again
================
*/
static void ExHoseiOuten(StCAROBJ *Car)
{
    if (IsOutenHoseiMode(Car)) {
        if (Car->HOSEI.OUTEN.HoseiSwitch) {
            SetHoseiImpact(Car, 1.2f);
            if (Car->ANGLE.KatamukiRyou < 45.0 * M_PI / 180.0) {
                Car->HOSEI.OUTEN.HoseiSwitch = 0;
            }
        } else if (Car->ANGLE.KatamukiRyou > 55.0 * M_PI / 180.0) {
            Car->HOSEI.OUTEN.HoseiSwitch = 1;
        }
    }
}

/*
================
ResetAllHosei

Switches the corrections of the car's angles off. Those of its place, its speed and against tipping over stay.
================
*/
void ResetAllHosei(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HOSEI.MUKI.IsHosei = car->HOSEI.SUIHEI.IsHosei = car->HOSEI.ROLL.IsHosei = car->HOSEI.PITCH.IsHosei = car->HOSEI.TAIKAKU.IsHosei[0] =
            car->HOSEI.TAIKAKU.IsHosei[1] = 0;
}

/*
================
CarShiseiAdjuster1

Carries out the correction that is a force
================
*/
void CarShiseiAdjuster1(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (car->HOSEI.OUTEN.IsHosei) {
        ExHoseiOuten(Car);
    }
}

/*
================
CarShiseiAdjuster2

Carries out the corrections that turn the car
================
*/
void CarShiseiAdjuster2(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (car->HOSEI.MUKI.IsHosei) {
        ExHoseiMuki(Car);
    }
    if (car->HOSEI.SUIHEI.IsHosei) {
        ExHoseiSuihei(Car);
    }
    if (car->HOSEI.ROLL.IsHosei) {
        ExHoseiRoll(Car);
    }
    if (car->HOSEI.PITCH.IsHosei) {
        ExHoseiPitch(Car);
    }
    if (car->HOSEI.TAIKAKU.IsHosei[0]) {
        ExHoseiRightTaikaku(Car);
    }
    if (car->HOSEI.TAIKAKU.IsHosei[1]) {
        ExHoseiLeftTaikaku(Car);
    }
}

/*
================
CarVectorAdjuster

Carries out the corrections of the car's place
================
*/
void CarVectorAdjuster(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (car->HOSEI.FIXPOS.IsHoseiZ) {
        ExHoseiStreetPositionZ(Car);
    }
    if (car->HOSEI.FIXPOS.IsHoseiXZ) {
        ExHoseiFixPositionXZ(Car);
    }
}
