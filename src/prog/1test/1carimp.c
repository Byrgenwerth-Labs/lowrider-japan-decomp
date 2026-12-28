// 1carimp.c -- the forces on a car: they are collected during a cycle and added up at its end
//
// Type of a force: the lowest four bits are IMP_NUM_SUS and the like; 0x100 it turns the car, too, 0x400 with friction along the ground or the wall,
// 0x800 it is damped also while the two part.

#include "common.h"

static void EntryLocalImpact(void *Car, float *Point, float *Power);
static void GetImpactMasatu(float *Out, StHITINFO *HIT, float Power);

/*
================
TotalImpact2TotalMoment

Adds up the moments of all forces of the type 0x100
================
*/
void TotalImpact2TotalMoment(float *Out, StIMPBLK *Impact)
{
    StIMPACT *data = Impact->CycleImp;
    int max = Impact->NCycleImpact;
    int ii;

    sceVu0CopyVector(Out, VECTOR_ZERO);
    for (ii = 0; ii < max; ii++) {
        if (data->Type & 0x100) {
            sceVu0FVECTOR ww;

            sceVu0OuterProduct(ww, data->Offset, data->Power);
            sceVu0AddVector(Out, Out, ww);
        }
        data++;
    }
}

/*
================
TotalImpact2TotalPower

Adds up all forces
================
*/
void TotalImpact2TotalPower(float *Out, StIMPBLK *Impact)
{
    StIMPACT *data = Impact->CycleImp;
    int max = Impact->NCycleImpact;
    int ii;

    sceVu0CopyVector(Out, VECTOR_ZERO);
    for (ii = 0; ii < max; ii++) {
        sceVu0AddVector(Out, Out, data->Power);
        data++;
    }
}

/*
================
EntryCycleImpact

Adds a force to those of this cycle. Offset is the place that it works on, from the centre of gravity.
================
*/
StIMPACT *EntryCycleImpact(StIMPBLK *Impact, int Type, float *Offset, float *Power)
{
    StIMPACT *data = &Impact->CycleImp[Impact->NCycleImpact];

    Impact->NCycleImpact++;
    if (Impact->NCycleImpact >= 49) {
        _ASSERT("1test/1carimp.c", 97);
    }
    data->Type = Type;
    sceVu0CopyVector(data->Power, Power);
    sceVu0CopyVector(data->Offset, Offset);
    return data;
}

/*
================
ResetCycleImpact

Forgets the forces of the last cycle
================
*/
void ResetCycleImpact(void *Car)
{
    ((StCAROBJ *) Car)->IMPACT.NCycleImpact = 0;
}

/*
================
EntryLocalImpact

Adds a force whose place and direction are given as seen from the car
================
*/
static void EntryLocalImpact(void *Car, float *Point, float *Power)
{
    sceVu0FVECTOR off;
    sceVu0FVECTOR vec;

    sceVu0ApplyMatrix(vec, ((StCAROBJ *) Car)->BODY.Matrix, Power);
    sceVu0SubVector(off, Point, ((StCAROBJ *) Car)->POS.GravityOffset);
    sceVu0ApplyMatrix(off, ((StCAROBJ *) Car)->BODY.Matrix, off);
    EntryCycleImpact(&((StCAROBJ *) Car)->IMPACT, 0x300 | IMP_NUM_NONE, off, vec);
}

/*
================
EntryOmoriKasokudo

A weight inside the car that is pushed with an acceleration pushes back against the car
================
*/
void EntryOmoriKasokudo(void *Car, float Mass, float *Position, float *Kasokudo)
{
    sceVu0FVECTOR vec;
    float mass = Mass / 9.80665;    // our name

    sceVu0ScaleVector(vec, Kasokudo, -mass);
    EntryLocalImpact(Car, Position, vec);
}

/*
================
GetImpactMasatu

The friction of a hit: against the movement along the surface, for a force of 40 to 10,000 kilograms
================
*/
static void GetImpactMasatu(float *Out, StHITINFO *HIT, float Power)
{
    sceVu0FVECTOR vec;

    if (Power > 10000.0f) {
        Power = 10000.0f;
    }
    if (Power < 40.0f) {
        Power = 40.0f;
    }
    VectorExtractRes(vec, HIT->Normal, HIT->Vector);
    sceVu0ScaleVector(Out, vec, -Power * HIT->MasatuRate);
}

/*
================
SetImpactOfHit

Pushes a car back from what it has hit: a spring for how deep it is in it, a damper for how fast it comes nearer, and friction. Returns the force.
================
*/
float SetImpactOfHit(void *Car, StHANPATU *HANPATU, StHITINFO *HIT)
{
    sceVu0FVECTOR vec;
    float speed = VectorExtractLen(HIT->Normal, HIT->Vector);
    float power;

    if (HIT->Type & 0x800) {
        float bane = HANPATU->kk * HIT->Distance;
        float damp = HANPATU->dd * speed;

        power = bane - damp;
    } else {
        float ss = speed > 0.0f ? 0.0f : speed;
        float bane = HANPATU->kk * HIT->Distance;
        float damp = HANPATU->dd * ss;

        power = bane - damp;
        if (power <= 0.0f) {
            return 0.0f;
        }
    }

    sceVu0ScaleVector(vec, HIT->Normal, power);
    if (HIT->Type & 0x400) {
        if (power > 0.0f) {
            sceVu0FVECTOR masatu;

            GetImpactMasatu(masatu, HIT, power);
            sceVu0AddVector(vec, vec, masatu);
        }
    }
    EntryBodyCycleImpact(Car, HIT->Point, vec, HIT->Type);
    return power;
}
