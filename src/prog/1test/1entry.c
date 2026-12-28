// 1entry.c -- a car that drives by itself: it follows a path, which is the movement of an object in an animation, and works its hydraulics at random

#include "common.h"

static int IsSamePosition(float *Pos1, float *Pos2);
static void SetNewHydrauData(StCARPAD *Pad, int Bit);
static void ControlAutoHydrau(StCAROBJ *Car);
static int GetFramePosition(float *Out, StCAROBJ *Car, int Offset);
static void *GetMkfOfCarobj(StCAROBJ *Car);
static float GetHoukouDistance(StCAROBJ *Car, float *Target);
static int GetSwitchOfTraceAccel(StCAROBJ *Car, float *Target, float Speed);
static void ControlTraceAccel(StCAROBJ *Car, float *Target, float Speed);
static float GetTargetRelativeAngle(StCAROBJ *Car, float *Target);
static void ControlTraceHandring(StCAROBJ *Car);
static void AdjustAngle(StCAROBJ *Car, float *Nor);
static void GetMukiMatrix(StCAROBJ *Car);
static void AdjustPosition(StCAROBJ *Car, float *Position, float Range, float RateZ);
static sceVu0FMATRIX matMUKI;
static sceVu0FMATRIX imatMUKI;

/*
================
IsSamePosition

Whether two places are less than half a centimetre apart
================
*/
static int IsSamePosition(float *Pos1, float *Pos2)
{
    sceVu0FVECTOR vec;
    float len;    // our name

    sceVu0SubVector(vec, Pos1, Pos2);
    len = GetVectorLength(vec);
    if (len < 0.005) {
        return 1;
    }
    return 0;
}

/*
================
SetNewHydrauData

Presses the buttons of the hydraulics, one for each of the lowest four bits
================
*/
static void SetNewHydrauData(StCARPAD *Pad, int Bit)
{
    if (Bit & 1) {
        Pad->IsDigHYD_FR = 1;
    } else {
        Pad->IsDigHYD_FR = 0;
    }
    if (Bit & 2) {
        Pad->IsDigHYD_FL = 1;
    } else {
        Pad->IsDigHYD_FL = 0;
    }
    if (Bit & 4) {
        Pad->IsDigHYD_RR = 1;
    } else {
        Pad->IsDigHYD_RR = 0;
    }
    if (Bit & 8) {
        Pad->IsDigHYD_RL = 1;
    } else {
        Pad->IsDigHYD_RL = 0;
    }
}

/*
================
ControlAutoHydrau

Presses other buttons of the hydraulics at random every two to five seconds
================
*/
static void ControlAutoHydrau(StCAROBJ *Car)
{
    static int TIME_TBL[4] = { 240, 120, 300, 120 };

    Car->EFFECT.HydrauTimer--;
    if (Car->EFFECT.HydrauTimer < 0) {
        Car->EFFECT.HydrauTimer = TIME_TBL[rand() & 3];
        SetNewHydrauData(&Car->PAD, rand());
    }
}

/*
================
GetFramePosition

The place on the path, in metres, that the object has Offset pictures from now. Returns 0 at the end of the path.
================
*/
static int GetFramePosition(float *Out, StCAROBJ *Car, int Offset)
{
    StSG *sg = Car->EFFECT.SG;
    StMKF *mkf = Car->EFFECT.MKF;
    int kn = Car->EFFECT.KeyframeobjNum;
    StKfPos *pos0 = SG_get_KfaPos(sg, mkf, kn, -1);
    StKfPos *pos1 = SG_get_KfaPos(sg, mkf, kn, 0);
    StKfPos *pos2 = SG_get_KfaPos(sg, mkf, kn, 1);
    StKfPos *pos3 = SG_get_KfaPos(sg, mkf, kn, 2);
    sceVu0FVECTOR pos[4];
    int frame = mkf->frame;
    int pp = frame + Offset;
    int dd = pos2->key - pos1->key;
    int nn = pp - pos1->key;

    if (dd == 0) {
        return 0;
    }

    pos[0][0] = pos0->vx;
    pos[0][2] = pos0->vz;
    pos[1][0] = pos1->vx;
    pos[1][2] = pos1->vz;
    pos[2][0] = pos2->vx;
    pos[2][2] = pos2->vz;
    pos[3][0] = pos3->vx;
    pos[3][2] = pos3->vz;
    GetSanjiSplinePosition(MAT_B_Spline1, Out, pos, (float) nn / dd);
    sceVu0ScaleVector(Out, Out, 0.01f);
    return 1;
}

/*
================
GetMkfOfCarobj

The animation with the path
================
*/
static void *GetMkfOfCarobj(StCAROBJ *Car)
{
    return EfxAnim_getMKF(Car->EFFECT.SG, Car->EFFECT.AnimationNum);
}

/*
================
GetHoukouDistance

How far Target lies ahead, in the direction that the car looks in. GetMukiMatrix() has to come first.
================
*/
static float GetHoukouDistance(StCAROBJ *Car, float *Target)
{
    sceVu0FVECTOR vec;

    sceVu0ApplyMatrix(vec, imatMUKI, Target);
    return vec[2];
}

/*
================
GetSwitchOfTraceAccel

What the car has to do to reach Target with a speed of Speed km/h: 0 roll, 1 press the accelerator, 2 brake. It should be 5 km/h faster for each metre
that it lies behind.
================
*/
static int GetSwitchOfTraceAccel(StCAROBJ *Car, float *Target, float Speed)
{
    sceVu0FVECTOR vec;
    float mspd = Car->SpeedKmH;
    float tspd = Speed;

    sceVu0SubVector(vec, Target, Car->POS.GravityPosition);
    tspd += GetHoukouDistance(Car, vec) * 5.0f;
    if (mspd < tspd) {
        return 1;
    } else if (tspd <= 0.0f) {
        return 2;
    } else {
        float over = mspd - tspd;    // our name

        return over < 2.0 ? 0 : 2;
    }
}

/*
================
ControlTraceAccel

Presses the pedals so that the car reaches Target
================
*/
static void ControlTraceAccel(StCAROBJ *Car, float *Target, float Speed)
{
    int type = GetSwitchOfTraceAccel(Car, Target, Speed);

    switch (type) {
    case 0:
        Car->PAD.IsDigACCEL = 0;
        Car->PAD.IsDigBRAKE = 0;
        break;
    case 1:
        Car->PAD.IsDigACCEL = 1;
        Car->PAD.IsDigBRAKE = 0;
        break;
    default:
        Car->PAD.IsDigACCEL = 0;
        Car->PAD.IsDigBRAKE = 1;
        break;
    }
}

/*
================
GetTargetRelativeAngle

The angle between the direction to Target and the one that the car looks in
================
*/
static float GetTargetRelativeAngle(StCAROBJ *Car, float *Target)
{
    sceVu0FVECTOR vec;
    float trg;
    float ang;

    sceVu0SubVector(vec, Target, Car->POS.GravityPosition);
    trg = atan2f(vec[0], vec[2]);
    ang = atan2f(Car->BODY.NormalZ[0], Car->BODY.NormalZ[2]);
    ang = trg - ang;
    return NORMALIZE_RAD(ang);
}

/*
================
ControlTraceHandring

Steers towards a place on the path that lies the farther ahead, the faster the car is
================
*/
static void ControlTraceHandring(StCAROBJ *Car)
{
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR nor;
    float ss = Car->SpeedKmH;

    if (ss < 2.0) {
        ss = 2.0f;
    }
    GetFramePosition(pos1, Car, ss * 5.0f);
    GetFramePosition(pos2, Car, ss * 5.0f + 1.0f);
    if (!IsSamePosition(pos1, pos2)) {
        sceVu0SubVector(nor, pos2, pos1);
        nor[1] = 0.0f;
        sceVu0Normalize(nor, nor);
        sceVu0ScaleVector(nor, nor, ss);
        sceVu0AddVector(pos, nor, pos1);
        Car->HAND.Target = GetTargetRelativeAngle(Car, pos) * 1.4;
    }
}

/*
================
AdjustAngle

Turns the car itself a little towards Nor
================
*/
static void AdjustAngle(StCAROBJ *Car, float *Nor)
{
    sceVu0FVECTOR vec;

    sceVu0CopyVector(vec, Car->BODY.NormalZ);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    AdjustMukiQuaternion(Car->BODY.Quaternion, vec, Nor, 0.05f);
    SetupShiseiParameter(Car);
}

/*
================
GetMukiMatrix

The rotation for the direction that the car looks in, and its inverse
================
*/
static void GetMukiMatrix(StCAROBJ *Car)
{
    sceVu0RotMatrixY(matMUKI, MATRIX_UNIT, Car->ANGLE.Muki);
    sceVu0InversMatrix(imatMUKI, matMUKI);
}

/*
================
AdjustPosition

Keeps the car within Range metres of a place. Nothing reads RateZ.
================
*/
static void AdjustPosition(StCAROBJ *Car, float *Position, float Range, float RateZ)
{
    sceVu0FVECTOR off;
    float len;    // our name

    sceVu0SubVector(off, Car->POS.GravityPosition, Position);
    off[1] = 0.0f;
    len = GetVectorLength(off);
    if (len > Range) {
        sceVu0Normalize(off, off);
        sceVu0ScaleVector(off, off, Range);
        sceVu0AddVector(off, off, Position);
        SetPositionXZofCarobj(Car, off[0], off[2]);
    }
}

/*
================
InitialEntryCar

Puts the car at the beginning of its path. Returns 0 as long as the animation with the path isn't there.
================
*/
int InitialEntryCar(void *Car)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR nex;
    StMKF *mkf = GetMkfOfCarobj(Car);

    if (!mkf) {
        return 0;
    }

    ((StCAROBJ *) Car)->EFFECT.MKF = mkf;
    GetFramePosition(pos, Car, 0);
    GetFramePosition(nex, Car, 1);
    sceVu0SubVector(nex, nex, pos);
    nex[1] = 0.0f;
    SetYNormalOfCarobj(Car, nex);
    SetPositionXZofCarobj(Car, pos[0], pos[2]);
    SetHandringDirect(Car);
    ((StCAROBJ *) Car)->EFFECT.AutopilotTimer = 0;
    ((StCAROBJ *) Car)->EFFECT.HydrauTimer = 0;
    return 1;
}

/*
================
ExEntryCar

Lets the car follow its path for one picture. After two seconds it works its hydraulics as well. At the end of the path it brakes and the player may
steer, unless it has the flag 0x0800. Returns 0 at the end.
================
*/
int ExEntryCar(void *Car)
{
    sceVu0FVECTOR pos;
    int ret = GetFramePosition(pos, Car, 0);

    if (ret) {
        sceVu0FVECTOR trg;

        GetFramePosition(trg, Car, 1);
        if (IsSamePosition(pos, trg)) {
            ((StCAROBJ *) Car)->Flag |= 0x0040;
        } else {
            sceVu0FVECTOR off;
            sceVu0FVECTOR nor;
            float speed;

            sceVu0SubVector(off, trg, pos);
            off[1] = 0.0f;
            sceVu0Normalize(nor, off);
            GetMukiMatrix(Car);

            speed = GetVectorLength(off) * 60.0f * 3.6;
            AdjustPosition(Car, pos, 3.0f, 1.0f);
            if (speed > 2.0) {
                AdjustAngle(Car, nor);
            }
            ControlTraceAccel(Car, pos, speed);
            if (speed > 2.0) {
                ControlTraceHandring(Car);
            }
        }

        ((StCAROBJ *) Car)->EFFECT.AutopilotTimer++;
        if (((StCAROBJ *) Car)->EFFECT.AutopilotTimer > 120) {
            ControlAutoHydrau(Car);
        }
    } else if (!(((StCAROBJ *) Car)->Flag & 0x0800)) {
        ((StCAROBJ *) Car)->PAD.IsDigACCEL = 0;
        ((StCAROBJ *) Car)->PAD.IsDigBRAKE = 1;
        ResetHydrauSwitchOfCarobj(Car);
        SetHandringDigital(Car);
    }
    return ret;
}
