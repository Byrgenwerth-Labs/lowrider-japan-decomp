// 1cartire.c -- the tyres of a car: how they slip, grip, push and turn
//
// Vectors with Local in their name belong to the wheel as it stands on the ground: x to the side, z ahead. RPS are turns a second.

#include "common.h"

static int IsCarTraction(StCAROBJ *Car);
static float SlipRate2Mu(float SlipRate);
static void GetRomenMu(StCAROBJ *Car);
static void GetTireKajyuu(StCAROBJ *Car);
static void GetTireInputVector(StCAROBJ *Car);
static void GetTireSlipRate(StCAROBJ *Car);
static void GetTireSlipMu(StCAROBJ *Car);
static void GetTireMasatuen(StCAROBJ *Car);
static void GetMechanicalTeikou(StCAROBJ *Car);
static void GetTireChouryou(StCAROBJ *Car);
static void GetDentatuHoseiRate(StCAROBJ *Car);
static void GetDentatuPower(StCAROBJ *Car);
static void CaluculateTireKaiten(StCAROBJ *Car);
static void GetTransRPM(StCAROBJ *Car);
static void TirePower2ImpactPower(StCAROBJ *Car);
static void ResetAllJikuRPS(StCAROBJ *Car);

/*
================
IsCarTraction

Whether the car accelerates or brakes
================
*/
static int IsCarTraction(StCAROBJ *Car)
{
    if (Car->ENGINE.AccelRate > 0.0f || Car->BRAKE.FumiRate > 0.0f) {
        return 1;
    }
    return 0;
}

/*
================
EngineRpm2JikuRps

Makes the wheels that the engine drives turn as fast as an engine with EgRPM turns a minute turns them in the present gear
================
*/
void EngineRpm2JikuRps(void *Car, float EgRPM)
{
    float rps;
    int ii;

    rps = EgRPM / ((StCAROBJ *) Car)->TRANS.GEAR[((StCAROBJ *) Car)->TRANS.ShiftNum];
    rps = rps * (1.0 / 60.0);

    for (ii = 0; ii < 4; ii++) {
        if (((StCAROBJ *) Car)->TRANS.Balance[ii] > 0.0f) {
            ((StCAROBJ *) Car)->TIRE[ii].JikuRPS = rps;
        }
    }
}

/*
================
SlipRate2Mu

How well a tyre grips that slips by SlipRate, 0.0 to 1.0: from a table with a step for every 0.05, and in between on a straight line
================
*/
static float SlipRate2Mu(float SlipRate)
{
    static float SlipRate2MuTBL[22] = {
        0.0f, 0.0f, 0.390625f, 0.6640625f, 0.859375f, 0.9375f, 0.9765625f, 1.0f, 1.0f, 0.9921875f, 0.96875f,
        0.953125f, 0.9375f, 0.93046874f, 0.91953123f, 0.90859372f, 0.9f, 0.8859375f, 0.875f, 0.8640625f, 0.6f, 0.796875f
    };
    float m1;
    float m2;
    float dd;
    int ii = SlipRate * 20.0;           // our name
    float rr = SlipRate * 20.0 - ii;    // our name

    m1 = SlipRate2MuTBL[ii];
    m2 = SlipRate2MuTBL[ii + 1];
    dd = m2 - m1;
    dd *= rr;
    return m1 + dd;
}

/*
================
GetRomenMu

How much the road grips: the same everywhere
================
*/
static void GetRomenMu(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->TIRE[ii].RomenMu = 1.3f;
    }
}

/*
================
GetTireKajyuu

How much weight each wheel presses onto the ground. A wheel that touches it has 10 kilograms at least.
================
*/
static void GetTireKajyuu(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name

        if (sus->IsSECCHI) {
            float power;
            float max = Car->TIRE[ii].MaxWeight;
            sceVu0FVECTOR vec = { 0.0f, sus->MountKgf };

            sceVu0ApplyMatrix(vec, sus->WorldMatrix, vec);
            VectorReflectNor(vec, sus->MountGround->Normal, vec);
            power = GetVectorLength(vec);

            if (power < 10.0) {
                power = 10.0f;
            } else if (power < max) {
                power = max;    // BUG: makes the greatest load that the tyre can carry the least one
            }
            Car->TIRE[ii].Kajyuu = power;
        } else {
            Car->TIRE[ii].Kajyuu = 0.0f;
        }
    }
}

/*
================
GetTireInputVector

How fast the place where each wheel touches the ground moves, in the world and seen from the wheel
================
*/
static void GetTireInputVector(StCAROBJ *Car)
{
    float dt = Car->Sec2Cycle;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;    // our name

        sceVu0SubVector(vec, Car->SUS[ii].WorldBottomPos, Car->SUS[ii].BeforWorldBottomPos);
        sceVu0ScaleVector(Car->TIRE[ii].WorldInputVectorMpS, vec, dt);
        sceVu0ApplyMatrix(Car->TIRE[ii].LocalInputVectorMpS, Car->SUS[ii].SecchimenIMatrix, Car->TIRE[ii].WorldInputVectorMpS);
        Car->TIRE[ii].SecchimenSpeedKmH = GetVectorLength(Car->TIRE[ii].LocalInputVectorMpS) * 3.6;
    }
}

/*
================
GetTireSlipRate

How much each tyre slips, 0.0 to 1.0: the difference between the speed of the ground below it and that of its tread, against the greater of the two.
Below 0.02 km/h it is always 0.05.
================
*/
static void GetTireSlipRate(StCAROBJ *Car)
{
    float mini = 0.02f / 3.6f;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name
        float rate;

        if (Car->SUS[ii].IsSECCHI) {
            float spd = tire->JikuRPS * tire->Enshuu;
            float xx = tire->LocalInputVectorMpS[0];
            float zz = tire->LocalInputVectorMpS[2];
            float z2 = zz - spd;
            float slip = sqrtf(xx * xx + z2 * z2);    // our name
            float vv = sqrtf(xx * xx + zz * zz);      // our name
            float ks = fabsf(spd);
            float bunbo = vv < ks ? ks : vv;

            if (bunbo < mini && slip < mini) {
                rate = 0.05f;
            } else if (bunbo < slip) {
                rate = 1.0f;
            } else {
                rate = slip / bunbo;
            }
        } else {
            rate = 0.0f;
        }

        tire->SlipRate = rate;
    }
}

/*
================
GetTireSlipMu
================
*/
static void GetTireSlipMu(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name

        tire->SlipMu = SlipRate2Mu(tire->SlipRate);
    }
}

/*
================
GetTireMasatuen

The greatest force with which each tyre holds on to the road, in any direction (the circle of friction)
================
*/
static void GetTireMasatuen(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name

        tire->Masatuen = tire->Kajyuu * tire->SlipMu * tire->RomenMu;
    }
}

/*
================
GetMechanicalTeikou

Adds to the brakes what slows a wheel down by itself: more when the car only rolls, little for a wheel in the air
================
*/
static void GetMechanicalTeikou(StCAROBJ *Car)
{
    int is_trac = IsCarTraction(Car);
    int ii;

    for (ii = 0; ii < 4; ii++) {
        float tei;

        if (is_trac) {
            tei = 1.0f;
        } else if (Car->SUS[ii].IsSECCHI) {
            tei = 30.0f;
        } else {
            tei = 0.5f;
        }
        Car->TRAC.Seidou[ii] += tei;
    }
}

/*
================
GetTireChouryou

In which direction each tyre pushes, seen from the wheel: against the movement of its tread over the road
================
*/
static void GetTireChouryou(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name

        tire->Chouryou[0] = -tire->LocalInputVectorMpS[0];
        tire->Chouryou[1] = 0.0f;
        tire->Chouryou[2] = tire->JikuRPS * tire->Enshuu - tire->LocalInputVectorMpS[2];
        tire->Chouryou[3] = 0.0f;
        tire->ChouryouSpeedKmH = GetVectorLength(tire->Chouryou) * 3.6;
    }
}

/*
================
GetDentatuHoseiRate

The part of its force that each tyre passes on: all of it
================
*/
static void GetDentatuHoseiRate(StCAROBJ *Car)
{
    Car->TIRE[0].DentatuRate = Car->TIRE[1].DentatuRate = Car->TIRE[2].DentatuRate = Car->TIRE[3].DentatuRate = 1.0f;
}

/*
================
GetDentatuPower

The force of each tyre on the car, seen from the wheel. Half of it is kept back for the next cycle, so that it changes softly.
================
*/
static void GetDentatuPower(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name
        sceVu0FVECTOR vec;

        if (Car->SUS[ii].IsSECCHI) {
            NormalizeVector(vec, tire->Chouryou);
            sceVu0ScaleVector(vec, vec, tire->Masatuen * tire->DentatuRate);
            sceVu0AddVector(vec, vec, tire->DentatuDamper);
            sceVu0ScaleVector(tire->DentatuPower, vec, 0.5f);
            sceVu0ScaleVector(tire->DentatuDamper, vec, 0.5f);
        } else {
            sceVu0CopyVector(tire->DentatuPower, VECTOR_ZERO);
            sceVu0CopyVector(tire->DentatuDamper, VECTOR_ZERO);
        }
    }
}

/*
================
CaluculateTireKaiten

Makes the wheels turn faster or slower: by the engine (Kudou), by the force from the road, and by the brakes (Seidou), which stop them but never turn them round
================
*/
static void CaluculateTireKaiten(StCAROBJ *Car)
{
    float dt = Car->Cycle2Sec * (1.0 / (M_PI * 2.0));
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name
        float rps = tire->JikuRPS;
        float fback = -tire->DentatuPower[2];
        float seidou = Car->TRAC.Seidou[ii];
        float kudou = Car->TRAC.Kudou[ii];
        float kk = (kudou + fback) * tire->_Tensor * dt;
        float ss = seidou * tire->_Tensor * dt;

        rps += kk;
        if (rps < 0.0f) {
            rps += ss;
            if (rps > 0.0f) {
                rps = 0.0f;
            }
        } else {
            rps -= ss;
            if (rps < 0.0f) {
                rps = 0.0f;
            }
        }
        tire->JikuRPS = rps;
    }
}

/*
================
GetTransRPM

Turns the wheels on, and works out how many turns a minute the driven ones have on average
================
*/
static void GetTransRPM(StCAROBJ *Car)
{
    float total_rps = 0.0f;
    float dt = Car->Cycle2Sec * (M_PI * 2.0);
    int count = 0;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name
        float rps = tire->JikuRPS;
        float rr = tire->Rotate + rps * dt;

        tire->Rotate = NORMALIZE_RAD(rr);
        if (Car->TRANS.Balance[ii] > 0.0f) {
            total_rps += rps;
            count++;
        }
    }

    Car->TRANS.JikuRPM = total_rps * 60.0f / count;
}

/*
================
TirePower2ImpactPower

Enters the forces of the wheels on the car for this cycle: what their tyres push along the ground, and what their springs carry
================
*/
static void TirePower2ImpactPower(StCAROBJ *Car)
{
    sceVu0FVECTOR *bpos = &Car->POS.GravityPosition;
    StIMPBLK *imp = &Car->IMPACT;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &Car->SUS[ii];    // our name

        if (sus->IsSECCHI) {
            sceVu0FVECTOR off;
            sceVu0FVECTOR vec;
            sceVu0FVECTOR trac;
            sceVu0FVECTOR bump;

            sceVu0ApplyMatrix(trac, sus->SecchimenMatrix, Car->TIRE[ii].DentatuPower);
            sceVu0SubVector(off, sus->WorldBottomPos, *bpos);

            VectorExtractRes(trac, DEFAULT_GROUND.Normal, trac);
            VectorExtractNor(bump, DEFAULT_GROUND.Normal, sus->WorldMountPower);
            sceVu0AddVector(vec, trac, bump);
            EntryCycleImpact(imp, 0x300 | IMP_NUM_TIRE, off, vec);
        }
    }
}

/*
================
ResetAllJikuRPS

Stops the wheels
================
*/
static void ResetAllJikuRPS(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &Car->TIRE[ii];    // our name

        tire->JikuRPS = 0.0f;
        sceVu0CopyVector(tire->DentatuDamper, VECTOR_ZERO);
    }
}

/*
================
ExCarTire

One cycle: how the tyres slip, what they push, and how the wheels turn
================
*/
void ExCarTire(void *Car)
{
    GetRomenMu(Car);
    GetTireKajyuu(Car);
    GetTireInputVector(Car);
    GetTireSlipRate(Car);
    GetTireSlipMu(Car);
    GetTireMasatuen(Car);
    GetMechanicalTeikou(Car);
    GetTireChouryou(Car);
    GetDentatuPower(Car);
    GetDentatuHoseiRate(Car);
    CaluculateTireKaiten(Car);
    GetTransRPM(Car);
    TirePower2ImpactPower(Car);
}

/*
================
ResetCarTire
================
*/
void ResetCarTire(void *Car)
{
    ResetAllJikuRPS(Car);
}

/*
================
InitCarTire

Sets the tyres up. A wheel counts as a disc of 40 kilograms, whatever its size.
================
*/
void InitCarTire(void *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StCARTIRE *tire = &((StCAROBJ *) Car)->TIRE[ii];           // our name
        StTIREPAR *par = ((StCAROBJ *) Car)->PAR->TIRE[ii / 2];    // our name
        float rr = ((StCAROBJ *) Car)->MODEL.TireRadius[ii];       // our name
        float dd = rr * 2.0f;                                      // our name

        tire->Tensor = rr * rr * 0.5f * 40.0;
        tire->_Tensor = 1.0 / tire->Tensor;
        tire->MaxWeight = par->MaxWeight;
        tire->Enshuu = dd * M_PI;
    }

    ResetCarTire(Car);
}
