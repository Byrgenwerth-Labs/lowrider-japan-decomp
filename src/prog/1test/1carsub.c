// 1carsub.c -- what the rest of the game asks of a car: its pedals, its state, and when to work the hydraulics for each kind of hopping
//
// Flag of a car: 0x0020 no forces in this cycle, 0x0200 its hits have sounds, 0x1000 the weight of its passengers pushes it.

#include "common.h"

static void OneCyclePassPowerOfCarobj(StCAROBJ *Car);
static int IsBatteryEmpty(StCAROBJ *Car);
static float GetArcadeHopLostRate(void);
static float GetArcadeHopRate(void);
static float GetScenarioHopRate(void);
static float GetLevelHopRate(void);
static float GetCpuHopPower(StCAROBJ *Car);
static float GetPlayerHopPower(StCAROBJ *Car);
static float GetHopPowerRate(StCAROBJ *Car, int Mode);

/*
================
OneCyclePassPowerOfCarobj

The forces of the next cycle don't count
================
*/
static void OneCyclePassPowerOfCarobj(StCAROBJ *Car)
{
    Car->Flag |= 0x20;
}

/*
================
PushBrakeOfCarobj

Presses the brake and lets the accelerator go
================
*/
void PushBrakeOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->PAD.IsDigBRAKE = 1;
    ((StCAROBJ *) Car)->PAD.IsDigACCEL = 0;
}

/*
================
SetBrakeOfCarobj

The same as PushBrakeOfCarobj()
================
*/
void SetBrakeOfCarobj(void *Car)
{
    PushBrakeOfCarobj(Car);
}

/*
================
PushAccelOfCarobj

Presses the accelerator and lets the brake go
================
*/
void PushAccelOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->PAD.IsDigACCEL = 1;
    ((StCAROBJ *) Car)->PAD.IsDigBRAKE = 0;
}

/*
================
FreeTractionOfCarobj

Lets both pedals go
================
*/
void FreeTractionOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->PAD.IsDigACCEL = ((StCAROBJ *) Car)->PAD.IsDigBRAKE = 0;
}

/*
================
ResetHydrauSwitchOfCarobj

Lets the buttons of the hydraulics go
================
*/
void ResetHydrauSwitchOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->PAD.IsDigHYD_FR = ((StCAROBJ *) Car)->PAD.IsDigHYD_FL = ((StCAROBJ *) Car)->PAD.IsDigHYD_RR =
        ((StCAROBJ *) Car)->PAD.IsDigHYD_RL = 0;
}

/*
================
FreeControlOfCarobj

Lets the pedals and the buttons of the hydraulics go
================
*/
void FreeControlOfCarobj(void *Car)
{
    FreeTractionOfCarobj(Car);
    ResetHydrauSwitchOfCarobj(Car);
}

/*
================
ResetOutenOfCarobj

Puts the car on its wheels again, without any movement
================
*/
void ResetOutenOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    ResetCarHydrauLength(Car);
    ResetHydrauSwitchOfCarobj(Car);
    ResetCarSsupention(Car);

    RadianXYZ2Quaternion(car->BODY.Quaternion, 0.0f, 0.0f, 0.0f);
    ResetCarBodySisei(Car);
    SetupShiseiParameter(Car);
    SetupIchiParameter(Car);

    ResetCarBody(Car);
    ResetCarTire(Car);
    OneCyclePassPowerOfCarobj(Car);
}

/*
================
CheckResetOutenOfCarobj

Puts the car on its wheels again when it leans by more than 40 degrees
================
*/
void CheckResetOutenOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (car->ANGLE.KatamukiRyou > 40.0 * M_PI / 180.0) {
        ResetOutenOfCarobj(Car);
    }
}

/*
================
InitialOmori

Sets up a weight inside of a car, such as a passenger. Position is in centimetres, seen from the car.
================
*/
void InitialOmori(StOMORI *Omori, float Mass, float *Position)
{
    Omori->Mass = Mass;
    sceVu0CopyVector(Omori->Position, Position);
    sceVu0CopyVector(Omori->Vector, VECTOR_ZERO);
}

/*
================
SetOmoriKasokudoOfCarobj

Moves a weight inside of the car to Position; its movement pushes the car the other way. To be called once for each picture.
================
*/
void SetOmoriKasokudoOfCarobj(void *Car, StOMORI *Omori, float *Position)
{
    sceVu0FVECTOR speed;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR kasoku;

    sceVu0SubVector(speed, Position, Omori->Position);
    sceVu0SubVector(kasoku, speed, Omori->Vector);
    sceVu0CopyVector(Omori->Position, Position);
    sceVu0CopyVector(Omori->Vector, speed);

    sceVu0ScaleVector(pos, Position, 0.01f);
    sceVu0ScaleVector(speed, speed, ((StCAROBJ *) Car)->Sec2Frame * 0.01);
    if (((StCAROBJ *) Car)->Flag & 0x1000) {
        EntryOmoriKasokudo(Car, Omori->Mass, pos, speed);    // BUG: hands over the speed, not kasoku, the change of the speed, which nothing reads
    }
}

/*
================
EnableOmoriOfCarobj

From now on the weights inside of the car push it
================
*/
void EnableOmoriOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->Flag |= 0x1000;
}

/*
================
DisableOmoriOfCarobj

From now on the weights inside of the car don't push it
================
*/
void DisableOmoriOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->Flag &= ~0x1000;
}

/*
================
SetSgOfCarobj

Sets the scene with the car's model
================
*/
void SetSgOfCarobj(void *Car, void *SG)
{
    ((StCAROBJ *) Car)->MODEL.SG = SG;
}

/*
================
SetParameterTableOfCarobj

Sets the kind of car, an StCARPAR
================
*/
void SetParameterTableOfCarobj(void *Car, void *PAR)
{
    ((StCAROBJ *) Car)->PAR = PAR;
}

/*
================
SetFlagOfCarobj
================
*/
void SetFlagOfCarobj(void *Car, int Flag)
{
    ((StCAROBJ *) Car)->Flag = Flag;
}

/*
================
EnableSeOfCarobj

From now on the car's hits have sounds
================
*/
void EnableSeOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->Flag |= 0x200;
}

/*
================
DisableSeOfCarobj

From now on the car's hits have no sounds
================
*/
void DisableSeOfCarobj(void *Car)
{
    ((StCAROBJ *) Car)->Flag &= ~0x0200;
}

/*
================
SetModeOfCarobj

Sets the number of the mode only. RequestChangeCarModeNum() changes the mode.
================
*/
void SetModeOfCarobj(void *Car, int Mode)
{
    ((StCAROBJ *) Car)->MODE.ModeNum = Mode;
}

/*
================
SetLimitY_Carobj

Turns the car to an angle about the vertical axis and keeps it there
================
*/
void SetLimitY_Carobj(void *Car, float AngleY)
{
    SetHoseiMuki(Car, AngleY, 1.0f);
}

/*
================
SetYNormalOfCarobj

Turns the car at once so that it looks along Nor, seen from above. Its lean stays. Nor loses its height.
================
*/
void SetYNormalOfCarobj(void *Car, float *Nor)
{
    float len = GetVectorLength(Nor);    // our name
    sceVu0FVECTOR now;
    sceVu0FVECTOR trg;
    sceVu0FVECTOR qrt;

    if (len >= 0.02) {
        Nor[1] = 0.0f;
        sceVu0Normalize(trg, Nor);
        sceVu0CopyVector(now, ((StCAROBJ *) Car)->BODY.NormalZ);
        now[1] = 0.0f;
        sceVu0Normalize(now, now);
        VectorArc2Quaternion(qrt, now, trg);
        MultQuaternion(qrt, qrt, ((StCAROBJ *) Car)->BODY.Quaternion);
        NormalizeQuaternion(((StCAROBJ *) Car)->BODY.Quaternion, qrt);
        SetupShiseiParameter(Car);
    }
}

/*
================
SetYAngleOfCarobj

The same with an angle about the vertical axis
================
*/
void SetYAngleOfCarobj(void *Car, float RadianY)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR nor;
    float rad = NORMALIZE_RAD(RadianY);

    sceVu0RotMatrixY(mat, MATRIX_UNIT, rad);
    sceVu0ApplyMatrix(nor, mat, VECTOR_Z_NOR);
    SetYNormalOfCarobj(Car, nor);
}

/*
================
SetPositionXZofCarobj

Puts the car somewhere else. Its height stays.
================
*/
void SetPositionXZofCarobj(void *Car, float PosX, float PosZ)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->POS.GravityPosition[0] = PosX;
    car->POS.GravityPosition[2] = PosZ;
    SetupIchiParameter(Car);
}

/*
================
SetWallHitOfCarobj

Puts a round wall around the middle of the world, ten metres away from it
================
*/
void SetWallHitOfCarobj(void *Car)
{
    static sceVu0FVECTOR CEN = { 0.0f };

    SetCircleWallHit2(Car, CEN, 10.0f);
}

/*
================
ResetPowerOfCarobj

Stops every movement of the car. It stays where it is and stands level.
================
*/
void ResetPowerOfCarobj(void *Car)
{
    ResetCarSusLength(Car);
    ResetCarBodySisei(Car);
    SetupShiseiParameter(Car);
    SetupIchiParameter(Car);
    CalcurateCarAngle(Car);
    ResetCarBody(Car);
    ResetCarSsupention(Car);
    ResetCarTire(Car);
    OneCyclePassPowerOfCarobj(Car);
}

/*
================
SetFixposHoseiOfCarobj

Pulls the car back to where it is now when it gets more than half a metre away
================
*/
void SetFixposHoseiOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    SetHoseiFixPositionXZ(Car, car->POS.ModelPosition, 0.5f, 0.01f);
}

/*
================
GetCenterOffsetOfCarpar

How far the middle of the body lies in front of the car's own zero point, for an StCARPAR
================
*/
float GetCenterOffsetOfCarpar(void *PAR)
{
    StMODELPAR *mod = ((StCARPAR *) PAR)->MODEL;
    float off = mod->EdgeOff[0][2] + mod->EdgeOff[2][2];

    return off * 0.5f;
}

/*
================
GetTireBottom2GroundLength

How far the lowest point of a tyre is above the height 0
================
*/
float GetTireBottom2GroundLength(void *Car, int TireNumber)
{
    return -((StCAROBJ *) Car)->SUS[TireNumber].WorldBottomPos[1];
}

/*
================
GetPitchAngleOfCarobj

The angle from front to rear. Below 0 the front is up.
================
*/
float GetPitchAngleOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.Pitch;
}

/*
================
GetRollAngleOfCarobj

The angle from side to side. Below 0 the right side is up.
================
*/
float GetRollAngleOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.Roll;
}

/*
================
GetMukiAngleOfCarobj

The direction that the car looks in, seen from above
================
*/
float GetMukiAngleOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.Muki;
}

/*
================
GetRTaikakuAngleOfCarobj

The angle of the first diagonal
================
*/
float GetRTaikakuAngleOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.RTaikaku;
}

/*
================
GetLTaikakuAngleOfCarobj

The angle of the second diagonal
================
*/
float GetLTaikakuAngleOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.LTaikaku;
}

/*
================
GetKatamukiRyouOfCarobj

How far the car leans, whichever way: 0 is upright, PI on its roof
================
*/
float GetKatamukiRyouOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.KatamukiRyou;
}

/*
================
GetKatamukiMukiOfCarobj

The direction in which the car leans, seen from above
================
*/
float GetKatamukiMukiOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.KatamukiMuki;
}

/*
================
GetMountToGroundSpeedOfCarobj

How fast a spring grows longer, in km/h
================
*/
float GetMountToGroundSpeedOfCarobj(void *Car, int MountNum)
{
    return ((StCAROBJ *) Car)->COND.MountToGroundSpeed[MountNum];
}

/*
================
GetTireToGroundSpeedOfCarobj

How fast a tyre moves away from the ground, in km/h
================
*/
float GetTireToGroundSpeedOfCarobj(void *Car, int TireNum)
{
    return ((StCAROBJ *) Car)->COND.TireToGroundSpeed[TireNum];
}

/*
================
GetHydrauLengthOfCarobj

How far a cylinder of the hydraulics is out, in metres
================
*/
float GetHydrauLengthOfCarobj(void *Car, int HydrauNum)
{
    return ((StCAROBJ *) Car)->HYD[HydrauNum].Length;
}

/*
================
GetEdgePositionOfCarobj

Where a point of the car is: 0 to 3 the lowest points of the tyres, from 4 on the 13 corners of the body
================
*/
sceVu0FVECTOR *GetEdgePositionOfCarobj(void *Car, int EdgeNum)
{
    if (EdgeNum < 4) {
        return &((StCAROBJ *) Car)->SUS[EdgeNum].WorldBottomPos;
    }
    return &((StCAROBJ *) Car)->BUMP.EDGE[EdgeNum - 4].WorldPos;
}

/*
================
GetModelPositionOfCarobj

Where the car is
================
*/
sceVu0FVECTOR *GetModelPositionOfCarobj(void *Car)
{
    return &((StCAROBJ *) Car)->POS.ModelPosition;
}

/*
================
GetBumpSpeedOfCarobj

How hard a point of the car hit the ground in this picture, in km/h. The points are those of GetEdgePositionOfCarobj().
================
*/
float GetBumpSpeedOfCarobj(void *Car, int BumpNum)
{
    if (BumpNum < 4) {
        return ((StCAROBJ *) Car)->EFFECT.TireHitPower[BumpNum];
    }
    return ((StCAROBJ *) Car)->EFFECT.EdgeHitPower[BumpNum - 4];
}

/*
================
GetFrontCountOfCarobj

How many times the front has hopped in a row
================
*/
int GetFrontCountOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->COND.CountFront;
}

/*
================
GetRearCountOfCarobj

How many times the rear has hopped in a row
================
*/
int GetRearCountOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->COND.CountRear;
}

/*
================
GetRightCountOfCarobj

How many times the right side has hopped in a row
================
*/
int GetRightCountOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->COND.CountRight;
}

/*
================
GetLeftCountOfCarobj

How many times the left side has hopped in a row
================
*/
int GetLeftCountOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->COND.CountLeft;
}

/*
================
GetHeightCountOfCarobj

How many times the car has jumped with all four wheels in a row
================
*/
int GetHeightCountOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->COND.CountHeight;
}

/*
================
IsSecchiOfCarobj

Whether a wheel touches the ground
================
*/
int IsSecchiOfCarobj(void *Car, int TireNum)
{
    return ((StCAROBJ *) Car)->SUS[TireNum].IsSECCHI;
}

/*
================
IsKamenokoOfCarobj

Whether the car lies on its roof
================
*/
int IsKamenokoOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.IsKamenoko;
}

/*
================
IsYokodaoshiOfCarobj

Whether the car lies on its side
================
*/
int IsYokodaoshiOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.IsYokodaoshi;
}

/*
================
IsCandleStickOfCarobj

Whether the car stands on its rear
================
*/
int IsCandleStickOfCarobj(void *Car)
{
    return ((StCAROBJ *) Car)->ANGLE.IsCandleStick;
}

/*
================
IsMaxHydrauLengthOfCarobj

Whether a cylinder of the hydraulics is out as far as it goes
================
*/
int IsMaxHydrauLengthOfCarobj(void *Car, int HydrauNum)
{
    return ((StCAROBJ *) Car)->HYD[HydrauNum].IsMAX;
}

/*
================
IsJumpOnTimingOfCarobj

Whether it is time to switch a cylinder on: its wheel is on the ground, and it is all the way in
================
*/
int IsJumpOnTimingOfCarobj(void *Car, int TireNum)
{
    if (IsSecchiOfCarobj(Car, TireNum)) {
        if (GetHydrauLengthOfCarobj(Car, TireNum) < 0.01) {
            return 1;
        }
    }
    return 0;
}

/*
================
IsJumpOffTimingOfCarobj

Whether it is time to switch a cylinder off: it is all the way out, or its wheel is in the air
================
*/
int IsJumpOffTimingOfCarobj(void *Car, int TireNum)
{
    if (IsMaxHydrauLengthOfCarobj(Car, TireNum)) {
        return 1;
    }
    return !IsSecchiOfCarobj(Car, TireNum);
}

/*
================
GetFrontHopTimingOfCarobj

When to work the hydraulics for hopping with the front: 1 while the front ones have to be on, otherwise 0. Asked in every cycle; the car then jumps a
little higher each time.
================
*/
int GetFrontHopTimingOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int ret = 0;

    if (car->COND.FreeAngleColectTimer > 0) {
        car->COND.FreeAngleColectTimer--;
        if (!car->COND.FreeAngleColectTimer) {
            car->COND.FreeAngle = car->ANGLE.Pitch;
            car->COND.ActionWorkA = 0;
        }
    } else {
        float ff = car->ANGLE.MaxPitch - car->ANGLE.MinPitch;

        switch (car->COND.ActionWorkA) {
        case 0:
            if (IsJumpOffTimingOfCarobj(Car, FRONT_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            ret = 1;
            break;
        case 1:
            if (IsJumpOnTimingOfCarobj(Car, FRONT_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 2:
            if (car->ANGLE.DirPitch < 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 3:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.Pitch;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MaxPitch - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle + fabsf(dd) * 0.15 + 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.Pitch < trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        default:
            car->COND.ActionWorkA = 0;
            break;
        }
    }
    return ret;
}

/*
================
GetRearHopTimingOfCarobj

The same for hopping with the rear
================
*/
int GetRearHopTimingOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int ret = 0;

    if (car->COND.FreeAngleColectTimer > 0) {
        car->COND.FreeAngleColectTimer--;
        if (!car->COND.FreeAngleColectTimer) {
            car->COND.FreeAngle = car->ANGLE.Pitch;
            car->COND.ActionWorkA = 0;
        }
    } else {
        float ff = car->ANGLE.MaxPitch - car->ANGLE.MinPitch;

        switch (car->COND.ActionWorkA) {
        case 0:
            if (IsJumpOffTimingOfCarobj(Car, REAR_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            ret = 1;
            break;
        case 1:
            if (IsJumpOnTimingOfCarobj(Car, REAR_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 2:
            if (car->ANGLE.DirPitch > 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 3:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.Pitch;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MinPitch - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle - fabsf(dd) * 0.14 - 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.Pitch > trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        default:
            car->COND.ActionWorkA = 0;
            break;
        }
    }
    return ret;
}

/*
================
GetFrontBackSeesawTimingOfCarobj

When to work the hydraulics so that the car rocks from front to rear: 1 while the front ones have to be on, 2 for the rear ones, 0 for none
================
*/
int GetFrontBackSeesawTimingOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int ret = 0;

    if (car->COND.FreeAngleColectTimer > 0) {
        car->COND.FreeAngleColectTimer--;
        if (!car->COND.FreeAngleColectTimer) {
            car->COND.FreeAngle = car->ANGLE.Pitch;
            car->COND.ActionWorkA = 0;
        }
    } else {
        float ff = car->ANGLE.MaxPitch - car->ANGLE.MinPitch;

        switch (car->COND.ActionWorkA) {
        case 0:
            if (IsJumpOnTimingOfCarobj(Car, REAR_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 1:
            if (car->ANGLE.DirPitch > 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 2:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.Pitch;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MinPitch - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle - fabsf(dd) * 0.16 - 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.Pitch > trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        case 3:
            if (IsJumpOffTimingOfCarobj(Car, REAR_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            ret = 2;
            break;
        case 4:
            if (IsJumpOnTimingOfCarobj(Car, FRONT_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 5:
            if (car->ANGLE.DirPitch < 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 6:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.Pitch;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MaxPitch - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle + fabsf(dd) * 0.16 + 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.Pitch < trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        case 7:
            if (IsJumpOffTimingOfCarobj(Car, FRONT_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            ret = 1;
            break;
        default:
            car->COND.ActionWorkA = 0;
            break;
        }
    }
    return ret;
}

/*
================
GetRTaikakuSeesawTimingOfCarobj

The same for rocking over the first diagonal: 1 for the front right one, 2 for the rear left one
================
*/
int GetRTaikakuSeesawTimingOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int ret = 0;

    if (car->COND.FreeAngleColectTimer > 0) {
        car->COND.FreeAngleColectTimer--;
        if (!car->COND.FreeAngleColectTimer) {
            car->COND.FreeAngle = car->ANGLE.RTaikaku;
            car->COND.ActionWorkA = 0;
        }
    } else {
        float ff = car->ANGLE.MaxRTaikaku - car->ANGLE.MinRTaikaku;

        switch (car->COND.ActionWorkA) {
        case 0:
            if (IsJumpOnTimingOfCarobj(Car, REAR_LEFT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 1:
            if (car->ANGLE.DirRTaikaku > 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 2:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.RTaikaku;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MinRTaikaku - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle - fabsf(dd) * 0.25 - 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.RTaikaku > trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        case 3:
            if (IsJumpOffTimingOfCarobj(Car, REAR_LEFT)) {
                car->COND.ActionWorkA++;
            }
            ret = 2;
            break;
        case 4:
            if (IsJumpOnTimingOfCarobj(Car, FRONT_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 5:
            if (car->ANGLE.DirRTaikaku < 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 6:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.RTaikaku;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MaxRTaikaku - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle + fabsf(dd) * 0.25 + 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.RTaikaku < trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        case 7:
            if (IsJumpOffTimingOfCarobj(Car, FRONT_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            ret = 1;
            break;
        default:
            car->COND.ActionWorkA = 0;
            break;
        }
    }
    return ret;
}

/*
================
GetLTaikakuSeesawTimingOfCarobj

The same for rocking over the second diagonal: 1 for the front left one, 2 for the rear right one
================
*/
int GetLTaikakuSeesawTimingOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int ret = 0;

    if (car->COND.FreeAngleColectTimer > 0) {
        car->COND.FreeAngleColectTimer--;
        if (!car->COND.FreeAngleColectTimer) {
            car->COND.FreeAngle = car->ANGLE.LTaikaku;
            car->COND.ActionWorkA = 0;
        }
    } else {
        float ff = car->ANGLE.MaxLTaikaku - car->ANGLE.MinLTaikaku;

        switch (car->COND.ActionWorkA) {
        case 0:
            if (IsJumpOnTimingOfCarobj(Car, REAR_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 1:
            if (car->ANGLE.DirLTaikaku > 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 2:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.LTaikaku;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MinLTaikaku - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle - fabsf(dd) * 0.25 - 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.LTaikaku > trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        case 3:
            if (IsJumpOffTimingOfCarobj(Car, REAR_RIGHT)) {
                car->COND.ActionWorkA++;
            }
            ret = 2;
            break;
        case 4:
            if (IsJumpOnTimingOfCarobj(Car, FRONT_LEFT)) {
                car->COND.ActionWorkA++;
            }
            break;
        case 5:
            if (car->ANGLE.DirLTaikaku < 0) {
                car->COND.ActionWorkA++;
            }
            break;
        case 6:
            if (ff < 0.1 * M_PI / 180.0) {
                car->COND.FreeAngle = car->ANGLE.LTaikaku;
                car->COND.ActionWorkA++;
            } else {
                float dd = car->ANGLE.MaxLTaikaku - car->COND.FreeAngle;
                float trg = car->COND.FreeAngle + fabsf(dd) * 0.25 + 1.0 * M_PI / 180.0;    // our name

                if (car->ANGLE.LTaikaku < trg) {
                    car->COND.ActionWorkA++;
                }
            }
            break;
        case 7:
            if (IsJumpOffTimingOfCarobj(Car, FRONT_LEFT)) {
                car->COND.ActionWorkA++;
            }
            ret = 1;
            break;
        default:
            car->COND.ActionWorkA = 0;
            break;
        }
    }
    return ret;
}

/*
================
GetSideSeeaswTimingOfCarobj

The same for rocking from side to side with the rear: 1 for the right one, 2 for the left one
================
*/
int GetSideSeeaswTimingOfCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    float dd = car->ANGLE.MaxRoll - car->ANGLE.MinRoll;
    int ret = 0;

    switch (car->COND.ActionWorkA) {
    case 0:
        if (IsJumpOffTimingOfCarobj(Car, REAR_RIGHT)) {
            car->COND.ActionWorkA++;
        }
        ret = 1;
        break;
    case 1:
        if (IsJumpOnTimingOfCarobj(Car, REAR_LEFT)) {
            car->COND.ActionWorkA++;
        }
        break;
    case 2:
        if (car->ANGLE.DirRoll > 0) {
            car->COND.ActionWorkA++;
        }
        break;
    case 3:
        if (dd < 0.01 * M_PI / 180.0) {
            car->COND.ActionWorkA++;
        } else {
            float trg = fabsf(dd) * 0.17 + 1.0 * M_PI / 180.0;    // our name

            if (car->ANGLE.Roll > -trg) {
                car->COND.ActionWorkA++;
            }
        }
        break;
    case 4:
        if (IsJumpOffTimingOfCarobj(Car, REAR_LEFT)) {
            car->COND.ActionWorkA++;
        }
        ret = 2;
        break;
    case 5:
        if (IsJumpOnTimingOfCarobj(Car, REAR_RIGHT)) {
            car->COND.ActionWorkA++;
        }
        break;
    case 6:
        if (car->ANGLE.DirRoll < 0) {
            car->COND.ActionWorkA++;
        }
        break;
    case 7:
        if (dd < 0.01 * M_PI / 180.0) {
            car->COND.ActionWorkA++;
        } else {
            float trg = fabsf(dd) * 0.17 + 1.0 * M_PI / 180.0;    // our name

            if (car->ANGLE.Roll < trg) {
                car->COND.ActionWorkA++;
            }
        }
        break;
    default:
        car->COND.ActionWorkA = 0;
        break;
    }
    return ret;
}

/*
================
ChangeCarobj_NormalParameter

Changes the car to its mode for driving
================
*/
void ChangeCarobj_NormalParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_NORMAL);
}

/*
================
ChangeCarobj_DanceParameter

Changes the car to its mode for dancing
================
*/
void ChangeCarobj_DanceParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_LIFT);
}

/*
================
ChangeCarobj_LowdownParameter

Changes the car to its mode for lying low
================
*/
void ChangeCarobj_LowdownParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_NORMAL);
}

/*
================
ChangeCarobj_EntryParameter

Changes the car to its mode for driving in
================
*/
void ChangeCarobj_EntryParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_NORMAL);
}

/*
================
ChangeCarobj_FronthopParameter

Changes the car to its mode for hopping with the front
================
*/
void ChangeCarobj_FronthopParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_FLONT_HOP);
}

/*
================
ChangeCarobj_RearhopParameter

Changes the car to its mode for hopping with the rear
================
*/
void ChangeCarobj_RearhopParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_REAR_HOP);
}

/*
================
ChangeCarobj_4rinhopParameter

Changes the car to its mode for hopping with all four wheels
================
*/
void ChangeCarobj_4rinhopParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_LIFT_SUIHEI);
}

/*
================
ChangeCarobj_SidetosideParameter

Changes the car to its mode for rocking from side to side
================
*/
void ChangeCarobj_SidetosideParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_LIFT_ROLL);
}

/*
================
ChangeCarobj_FrontbackParameter

Changes the car to its mode for rocking from front to rear
================
*/
void ChangeCarobj_FrontbackParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_LIFT_PITCH);
}

/*
================
ChangeCarobj_BunnyhopParameter

Changes the car to its mode for the bunny hop
================
*/
void ChangeCarobj_BunnyhopParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_BUNNYHOP);
}

/*
================
ChangeCarobj_ShrinpbackParameter

Changes the car to its mode for the shrimp back
================
*/
void ChangeCarobj_ShrinpbackParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_SHRINPBACK);
}

/*
================
ChangeCarobj_RighttaikakuParameter

Changes the car to its mode for rocking over the first diagonal
================
*/
void ChangeCarobj_RighttaikakuParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_LIFT_RTAIKAKU);
}

/*
================
ChangeCarobj_LeftParameter

Changes the car to its mode for rocking over the second diagonal
================
*/
void ChangeCarobj_LeftParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_LIFT_LTAIKAKU);
}

/*
================
ChangeCarobj_UnlimitedParameter

Changes the car to its mode for unlimited hopping
================
*/
void ChangeCarobj_UnlimitedParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_UNLIMITED);
}

/*
================
ChangeCarobj_TransformParameter

Changes the car to its mode for the transformation
================
*/
void ChangeCarobj_TransformParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_TRANSFORM);
}

/*
================
ChangeCarobj_RoundTheWorldParameter

Changes the car to its mode for the round the world
================
*/
void ChangeCarobj_RoundTheWorldParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_ROWND);
}

/*
================
ChangeCarobj_FreeStyleParameter

Changes the car to its mode for the free style
================
*/
void ChangeCarobj_FreeStyleParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_STREET);
}

/*
================
ChangeCarobj_DadakkoParameter

Changes the car to its mode for the dadakko (a child in a rage)
================
*/
void ChangeCarobj_DadakkoParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_ROWND);
}

/*
================
ChangeCarobj_SideFinishParameter

Changes the car to its mode for ending on the side
================
*/
void ChangeCarobj_SideFinishParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_SIDEKOKE);
}

/*
================
ChangeCarobj_CandleStickParameter

Changes the car to its mode for standing on the rear
================
*/
void ChangeCarobj_CandleStickParameter(void *Car)
{
    RequestChangeCarModeNum(Car, MODE_CANDLESTICK);
}

/*
================
InitialAutopilotCarobj

Prepares a car that drives by itself along a path of a scene. It doesn't when the scene has fewer than four animations or Object is below 0.
================
*/
void InitialAutopilotCarobj(void *Car, void *SG, int Anime, int Object)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    if (((StSG *) SG)->tPackKF.num < 4 || Object < 0) {
        car->EFFECT.IsEnableAP = 0;
    } else {
        car->EFFECT.IsEnableAP = 1;
    }
    car->EFFECT.ModeAP = 0;
    SetPathlineOfCarobj(Car, SG, Anime, Object);
}

/*
================
AutopilotCarobj

Lets the car drive along its path: first it is put on it, then it follows it to the end
================
*/
void AutopilotCarobj(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;

    if (car->EFFECT.IsEnableAP) {
        switch (car->EFFECT.ModeAP) {
        case 0:
            if (InitialEntryCar(Car)) {
                car->EFFECT.ModeAP++;
                car->EFFECT.AutopilotTimer = 0;
            }
            break;
        case 1:
            if (!ExEntryCar(Car)) {
                car->EFFECT.ModeAP++;
            }
            break;
        }
    }
}

/*
================
ExitAutopilotCarobj

The player drives the car again
================
*/
void ExitAutopilotCarobj(void *Car)
{
    SetHandringDigital(Car);
    FreeControlOfCarobj(Car);
}

/*
================
IsBatteryEmpty

Whether the battery of the car's player is empty
================
*/
static int IsBatteryEmpty(StCAROBJ *Car)
{
    return GameCarCtrl_GetCurrentBattery(Car->ObjectNum) <= 0;
}

/*
================
GetArcadeHopLostRate

The more often the player has lost, the weaker his opponent
================
*/
static float GetArcadeHopLostRate(void)
{
    static float TBL[] = { 1.0f, 0.93f, 0.89f, 0.87f, 0.85f };
    int nn = getArcade_HopLostCnt();

    return TBL[nn < sizeof(TBL) / sizeof(TBL[0]) ? nn : sizeof(TBL) / sizeof(TBL[0]) - 1];
}

/*
================
GetArcadeHopRate

How strongly the program's car hops in the arcade mode, by the number of games
================
*/
static float GetArcadeHopRate(void)
{
    static float TBL[] = { 0.9f, 0.8f, 0.85f, 0.9f, 0.94f, 0.97f };
    int nn = TableInterface_ArcadeMode()->playCount;

    return TBL[nn < sizeof(TBL) / sizeof(TBL[0]) ? nn : sizeof(TBL) / sizeof(TBL[0]) - 1] * GetArcadeHopLostRate();
}

/*
================
GetScenarioHopRate

How strongly the program's car hops in the scenario mode, by the area
================
*/
static float GetScenarioHopRate(void)
{
    static float TBL[] = { 0.8f, 0.79f, 0.87f, 1.0f, 1.0f, 0.95f };
    int nn = TableInterface_CurrentArea();

    return TBL[nn < sizeof(TBL) / sizeof(TBL[0]) ? nn : sizeof(TBL) / sizeof(TBL[0]) - 1];
}

/*
================
GetLevelHopRate

How strongly the program's car hops
================
*/
static float GetLevelHopRate(void)
{
    if (TableInterface_IsGameMode() == GT_GAMEMODE_ARCADE) {
        return GetArcadeHopRate();
    }
    return GetScenarioHopRate();
}

/*
================
GetCpuHopPower

The power of the hydraulics of a car that the program plays: it grows with the number of hops
================
*/
static float GetCpuHopPower(StCAROBJ *Car)
{
    static float POWER[] = { 0.7f, 0.7f, 0.7f, 0.75f, 0.8f, 0.85f, 0.9f, 0.95f, 1.0f };
    int nn = GetFrontCountOfCarobj(Car);

    return POWER[nn < sizeof(POWER) / sizeof(POWER[0]) ? nn : sizeof(POWER) / sizeof(POWER[0]) - 1] * GetLevelHopRate();
}

/*
================
GetPlayerHopPower

The power of the hydraulics of a player's car: it grows with the number of hops, and falls again from the 20th on
================
*/
static float GetPlayerHopPower(StCAROBJ *Car)
{
    static float POWER[] = {
        0.7f, 0.7f, 0.7f, 0.75f, 0.8f, 0.85f, 0.9f, 0.95f, 0.95f, 0.96f, 0.97f,
        0.98f, 0.98f, 0.98f, 0.99f, 0.99f, 1.0f, 1.0f, 1.0f, 0.98f, 0.94f, 0.9f
    };
    int nn = GetFrontCountOfCarobj(Car);

    return POWER[nn < sizeof(POWER) / sizeof(POWER[0]) ? nn : sizeof(POWER) / sizeof(POWER[0]) - 1];
}

/*
================
GetHopPowerRate

Mode is 0 for a player's car
================
*/
static float GetHopPowerRate(StCAROBJ *Car, int Mode)
{
    if (Mode != 0) {
        return GetCpuHopPower(Car);
    }
    return GetPlayerHopPower(Car);
}

/*
================
SetHopBatteryPowerOfCarobj

Sets the power of the hydraulics in the hopping game, 0.4 at least. An empty battery leaves three tenths of it. Mode is 0 for a player's car.
================
*/
void SetHopBatteryPowerOfCarobj(void *Car, int Mode)
{
    float pp = GetHopPowerRate(Car, Mode);

    if (IsBatteryEmpty(Car)) {
        pp *= 0.3;
    }
    if (pp < 0.4) {
        pp = 0.4f;
    }
    SetBatteryPowerRateOfCarobj(Car, pp);
}

/*
================
SetCarobjAngleY

The same as SetYNormalOfCarobj()
================
*/
void SetCarobjAngleY(void *Car, float *Nor)
{
    SetYNormalOfCarobj(Car, Nor);
}

/*
================
SetCarobjPostionXZ

The same as SetPositionXZofCarobj()
================
*/
void SetCarobjPostionXZ(void *Car, float PosX, float PosZ)
{
    SetPositionXZofCarobj(Car, PosX, PosZ);
}

/*
================
PrintCarobj

Nothing is left in it
================
*/
void PrintCarobj(void *Car, char *Fname)
{
}
