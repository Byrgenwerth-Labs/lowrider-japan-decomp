// 1carsus.c -- the suspension of a car: springs, dampers, and what the wheels stand on
//
// A wheel hangs below its place at the body (Mount). From there down come the adjuster and the hydraulic cylinder, which make OffsetLen,
// and the spring, SuspentionLen. All lengths are along the direction of the spring, down to the middle of the wheel.
//
// Here MountToTireLen is how far it is to where the wheel would touch the ground, and SusToTireLen the part of it that is left for the spring.

#include "common.h"

static void GetTireBottomOffset(float *Offset, float *GNormal, float *TireNormalX, float Radius);
static void ResetSuspentionWork(StCAROBJ *Car);
static void GetMountToSusTopOffset(StCAROBJ *Car);
static void GetSuspentionMatrix(StCAROBJ *Car);
static void GetSecchiMatrix(StCAROBJ *Car);
static void GetWorldMountPosition(StCAROBJ *Car);
static int IsTireSecchi(StCARSUS *SUS);
static void GetSuspentionLength(StCAROBJ *Car);
static void MoveSuspentionLength(StCAROBJ *Car);
static void ClipSuspentionLength(StCAROBJ *Car);
static void GetTireLowerPosition(StCAROBJ *Car);
static void GetSpringPower(StCAROBJ *Car);
static void GetStabiPower(StCAROBJ *Car);
static void GetBumpStopperPower(StCAROBJ *Car);
static void GetDamperPower(StCAROBJ *Car);
static void GetMountPointPower(StCAROBJ *Car);
static void MountPointPower2Impact(StCAROBJ *Car);
static void GetSusFreeLength(StCAROBJ *Car);

/*
================
CaluculateSusMatrix

The rotations of the springs in the car, from the directions that they have (Normal)
================
*/
void CaluculateSusMatrix(void *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR qrt;    // our name

        VectorArc2Quaternion(qrt, VECTOR_Y_NOR, ((StCAROBJ *) Car)->SUS[ii].Normal);
        Quaternion2Matrix(((StCAROBJ *) Car)->SUS[ii].LocalMatrix, qrt);
    }
}

/*
================
GetTireBottomOffset

From the middle of a wheel to its lowest point, the one nearest to a ground with the normal GNormal. TireNormalX is the direction of the axle.
================
*/
static void GetTireBottomOffset(float *Offset, float *GNormal, float *TireNormalX, float Radius)
{
    sceVu0FVECTOR nor;
    sceVu0FVECTOR qrt;
    sceVu0FVECTOR base;

    // the axle as it is when the ground is even
    VectorArc2Quaternion(qrt, GNormal, VECTOR_MY_NOR);
    ApplyQuaternion(nor, qrt, TireNormalX);
    sceVu0Normalize(nor, nor);

    // how far it leans to the side
    sceVu0CopyVector(base, nor);
    base[1] = 0.0f;
    sceVu0Normalize(base, base);
    VectorArc2Quaternion(qrt, base, nor);

    nor[0] = 0.0f;
    nor[1] = Radius;
    nor[2] = 0.0f;
    ApplyQuaternion(Offset, qrt, nor);
}

/*
================
ResetSuspentionWork

Clears the forces of the springs for a new cycle and keeps the length of the last one
================
*/
static void ResetSuspentionWork(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name

        sus->BeforSusToTireLen = sus->SusToTireLen;
        sus->SpringKgf = 0.0f;
        sus->DamperKgf = 0.0f;
        sus->MountKgf = 0.0f;
    }
}

/*
================
GetMountToSusTopOffset
================
*/
static void GetMountToSusTopOffset(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->SUS[ii].OffsetLen = Car->SUS[ii].AdjusterLen + Car->HYD[ii].Length;
    }
}

/*
================
GetSuspentionMatrix

The rotations of the springs in the world. The front wheels are turned by the steering as well.
================
*/
static void GetSuspentionMatrix(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name

        if (ii < 2) {
            sceVu0FMATRIX mat;    // our name

            sceVu0MulMatrix(mat, Car->HAND.Matrix, sus->LocalMatrix);
            sceVu0MulMatrix(sus->WorldMatrix, Car->BODY.Matrix, mat);
        } else {
            sceVu0MulMatrix(sus->WorldMatrix, Car->BODY.Matrix, sus->LocalMatrix);
        }
    }
}

/*
================
GetSecchiMatrix

The rotations of the wheels as they stand on the ground: those of the springs, leaned over so that the ground is below them
================
*/
static void GetSecchiMatrix(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FMATRIX mat;    // our name
        sceVu0FVECTOR qrt;    // our name
        sceVu0FVECTOR nor;    // our name

        sceVu0ApplyMatrix(nor, Car->SUS[ii].WorldMatrix, VECTOR_MY_NOR);
        VectorArc2Quaternion(qrt, nor, Car->SUS[ii].MountGround->Normal);
        Quaternion2Matrix(mat, qrt);
        sceVu0MulMatrix(Car->SUS[ii].SecchimenMatrix, mat, Car->SUS[ii].WorldMatrix);
        sceVu0InversMatrix(Car->SUS[ii].SecchimenIMatrix, Car->SUS[ii].SecchimenMatrix);
    }
}

/*
================
GetWorldMountPosition

Where the springs begin at the body, and a second point one metre further along each of them (WorldMountDPos)
================
*/
static void GetWorldMountPosition(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;    // our name

        sceVu0CopyVector(Car->SUS[ii].WorldMountPos, Car->POS.MountPosition[ii]);
        sceVu0ApplyMatrix(vec, Car->SUS[ii].WorldMatrix, VECTOR_Y_NOR);
        sceVu0AddVector(Car->SUS[ii].WorldMountDPos, Car->SUS[ii].WorldMountPos, vec);
    }
}

/*
================
IsTireSecchi

Whether a wheel points to the ground at all: 0 when the car lies on its side or its roof
================
*/
static int IsTireSecchi(StCARSUS *SUS)
{
    sceVu0FVECTOR nor;

    sceVu0ApplyMatrix(nor, SUS->WorldMatrix, VECTOR_Y_NOR);
    if (VectorArcAngle(nor, SUS->MountGround->Normal) > M_PI / 2.0) {
        return 1;
    }
    return 0;
}

/*
================
GetSuspentionLength

How far each wheel would have to go down to touch the ground: 100 metres when it doesn't point there
================
*/
static void GetSuspentionLength(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];
        StGROUND *ground = sus->MountGround;
        sceVu0FVECTOR off;
        float len;

        GetTireBottomOffset(off, ground->Normal, Car->BODY.NormalX, Car->MODEL.TireRadius[ii]);
        sceVu0CopyVector(sus->WorldBottomOff, off);

        if (IsTireSecchi(sus)) {
            sceVu0SubVector(off, ground->Point, off);
            len = GetCrossPointSurface2Line(NULL, sus->WorldMountPos, sus->WorldMountDPos, off, ground->Normal);
        } else {
            len = 100.0f;
        }

        sus->MountToTireLen = len;
        sus->SusToTireLen = len - sus->OffsetLen;
    }
}

/*
================
MoveSuspentionLength

Lets the springs out, at 140 km/h. ClipSuspentionLength() stops them where the ground is.
================
*/
static void MoveSuspentionLength(StCAROBJ *Car)
{
    float spd = Car->KMH2MC * 140.0;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->SUS[ii].SuspentionLen += spd;
    }
}

/*
================
ClipSuspentionLength

Keeps the springs between their shortest and their longest length and above the ground. Says which wheels touch the ground (IsSECCHI),
how many (NSecchi), and which springs are pressed together as far as they go (IsBUMP).
================
*/
static void ClipSuspentionLength(StCAROBJ *Car)
{
    int count = 0;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        float s_t;
        float t_g;
        float slen;
        float smax;
        float smin;

        s_t = Car->SUS[ii].SusToTireLen;
        slen = Car->SUS[ii].SuspentionLen;
        smax = Car->SUS[ii].MaximamLength;
        smin = Car->SUS[ii].MinimamLength;

        if (slen > s_t) {
            slen = s_t;
        }
        if (slen > smax) {
            slen = smax;
        }
        if (slen < smin) {
            slen = smin;
        }
        t_g = s_t - slen;

        if (s_t < smin) {
            Car->SUS[ii].IsBUMP = 1;
        } else {
            Car->SUS[ii].IsBUMP = 0;
        }

        if (t_g <= 0.0) {
            Car->SUS[ii].IsSECCHI = 1;
            count++;
        } else {
            Car->SUS[ii].IsSECCHI = 0;
        }

        Car->SUS[ii].SuspentionLen = slen;
        Car->SUS[ii].MountToTireLenLIM = slen + Car->SUS[ii].OffsetLen;
        Car->SUS[ii].TireToGroundLen = t_g;
    }

    Car->NSecchi = count;
}

/*
================
GetTireLowerPosition

The lowest points of the wheels in the world, and those of the last cycle
================
*/
static void GetTireLowerPosition(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec = { 0.0f, Car->SUS[ii].MountToTireLenLIM };    // our name

        sceVu0CopyVector(Car->SUS[ii].BeforWorldBottomPos, Car->SUS[ii].WorldBottomPos);
        sceVu0ApplyMatrix(vec, Car->SUS[ii].WorldMatrix, vec);
        sceVu0AddVector(vec, vec, Car->SUS[ii].WorldMountPos);
        sceVu0AddVector(Car->SUS[ii].WorldBottomPos, vec, Car->SUS[ii].WorldBottomOff);
    }
}

/*
================
GetSpringPower

The force of the springs: the more, the shorter they are than without a load
================
*/
static void GetSpringPower(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];     // our name
        float len = sus->SuspentionLen;    // our name

        sus->SpringKgf += (sus->SpringFreeLength - len) * par->SpringRate[ii >> 1];
    }
}

/*
================
GetStabiPower

The stabilisers, one for the front and one for the rear wheels: they push against a difference between left and right
================
*/
static void GetStabiPower(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    StCARSUS *sus = Car->SUS;
    float len;

    len = sus[0].SuspentionLen - sus[1].SuspentionLen;
    sus[0].SpringKgf -= len * par->StabiRate[0];
    sus[1].SpringKgf += len * par->StabiRate[0];

    len = sus[2].SuspentionLen - sus[3].SuspentionLen;
    sus[2].SpringKgf -= len * par->StabiRate[1];
    sus[3].SpringKgf += len * par->StabiRate[1];
}

/*
================
GetBumpStopperPower

Empty
================
*/
static void GetBumpStopperPower(StCAROBJ *Car)
{
}

/*
================
GetDamperPower

The force of the dampers, which grows with the speed of the spring, up to 0.6 metres a second. They have one strength for springs that get shorter
and one for those that get longer.
================
*/
static void GetDamperPower(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    float s2c = Car->Sec2Cycle;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name
        StDAMPER *dam = par->DAMP[ii / 2];
        float ms = (sus->SusToTireLen - sus->BeforSusToTireLen) * s2c;
        float ams = ms < 0.0f ? -ms : ms;
        float ff;

        sus->DamperSpeedMpS = ms;
        if (ams > 0.6) {
            ams = 0.6f;
        }
        ff = powf(ams, 2.0f / 3.0f);

        if (ms < 0.0f) {
            sus->DamperKgf = dam->Compression * ff;
        } else {
            sus->DamperKgf = dam->Tension * -ff;
        }
    }
}

/*
================
GetMountPointPower

What each wheel presses against the body: its spring and its damper, never less than 0, and nothing while it is in the air
================
*/
static void GetMountPointPower(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name
        float pp;

        if (sus->IsSECCHI) {
            pp = sus->DamperKgf + sus->SpringKgf;
            if (pp < 0.0f) {
                pp = 0.0f;
            }
        } else {
            pp = 0.0f;
        }
        sus->MountKgf = pp;
    }
}

/*
================
MountPointPower2Impact

Gives the forces of GetMountPointPower() their direction in the world
================
*/
static void MountPointPower2Impact(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name

        if (sus->IsSECCHI) {
            sceVu0FVECTOR vec = { 0.0f, -sus->MountKgf };    // our name

            sceVu0ApplyMatrix(sus->WorldMountPower, sus->WorldMatrix, vec);
        } else {
            sceVu0CopyVector(sus->WorldMountPower, VECTOR_ZERO);
        }
    }
}

/*
================
GetSusFreeLength

How long the springs are without a load, so that under the weight of the car they have the length of its parameters. The front and the rear
carry as much of the weight as the centre of gravity gives them.
================
*/
static void GetSusFreeLength(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    float mass = Car->BODY.Mass * (9.80665 * 1.3);
    float hh = Car->POS.MountOffset[0][2] - Car->POS.MountOffset[2][2];
    float ff = (hh - Car->POS.MountOffset[0][2]) / hh;
    float rr = 1.0 - ff;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        float len;
        float rate;
        float pp;    // our name

        len = par->SUS[ii >> 1].FreeLength;
        rate = par->SpringRate[ii >> 1] * 9.80665;
        pp = ii & 2 ? mass * rr * 0.5 : mass * ff * 0.5;

        len += pp / rate;
        if (len > 1000.0) {
            len = 1000.0f;
        }
        Car->SUS[ii].SpringFreeLength = len;
    }
}

/*
================
ResetCarSusLength

Gives the springs the length of the car's parameters and the limits around it, and puts all wheels on the even ground
================
*/
void ResetCarSusLength(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StSUSPAR *par = &car->PAR->SUS[ii / 2];    // our name

        car->SUS[ii].SuspentionLen = par->FreeLength;
        car->SUS[ii].MinimamLength = car->SUS[ii].SuspentionLen - par->CompLength;
        car->SUS[ii].MaximamLength = car->SUS[ii].SuspentionLen + par->TensLength;
        car->SUS[ii].MountGround = &DEFAULT_GROUND;
    }
}

/*
================
ResetCarSsupention

Works out where the wheels are, without forces
================
*/
void ResetCarSsupention(void *Car)
{
    GetMountToSusTopOffset(Car);
    GetSuspentionMatrix(Car);
    GetWorldMountPosition(Car);
    GetSuspentionLength(Car);
    MoveSuspentionLength(Car);
    ClipSuspentionLength(Car);
    GetTireLowerPosition(Car);
    GetSecchiMatrix(Car);
}

/*
================
InitCarSuspention
================
*/
void InitCarSuspention(void *Car)
{
    ResetCarSusLength(Car);
    GetSusFreeLength(Car);
    ResetCarSsupention(Car);
}

/*
================
ExCarSuspention

One cycle: where the wheels are, and with which forces they carry the car
================
*/
void ExCarSuspention(void *Car)
{
    ResetSuspentionWork(Car);
    GetMountToSusTopOffset(Car);
    GetSuspentionMatrix(Car);
    GetWorldMountPosition(Car);
    GetSuspentionLength(Car);
    MoveSuspentionLength(Car);
    ClipSuspentionLength(Car);
    GetTireLowerPosition(Car);
    GetSecchiMatrix(Car);

    GetSpringPower(Car);
    GetStabiPower(Car);
    GetBumpStopperPower(Car);
    GetDamperPower(Car);
    GetMountPointPower(Car);
    MountPointPower2Impact(Car);
}
