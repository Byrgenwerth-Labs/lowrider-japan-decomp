// 1carbump.c -- a car that touches the ground with more than its tyres: springs that are at their end, and the body
//
// Both push the car back out of the ground (SetImpactOfHit() in 1carimp.c).

#include "common.h"

static float GetGroundClearance(StGROUND *Ground, float *Position);
static void ExTireBump(StCAROBJ *Car);
static void GetBodyEdgeInfo(StCAROBJ *Car);
static void ExBumpBody(StCAROBJ *Car);
static void SetHanpatuInfo(StCAROBJ *Car);

/*
================
GetGroundClearance

How far a point is above the ground. Below it the distance is negative.
================
*/
static float GetGroundClearance(StGROUND *Ground, float *Position)
{
    sceVu0FVECTOR bottom;

    sceVu0SubVector(bottom, Position, Ground->Normal);
    return GetCrossGround(NULL, Position, bottom, Ground);
}

/*
================
ExTireBump

The wheels: where they would be with their springs pressed together all the way. One that is in the ground even so pushes the car up.
================
*/
static void ExTireBump(StCAROBJ *Car)
{
    StHANPATU *han = &Car->BUMP.HANPATU[0];
    float dt = Car->Sec2Cycle;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        StBUMPPOINT *tire = &Car->BUMP.TIRE[ii];
        sceVu0FVECTOR vec;
        sceVu0FVECTOR pos = { 0.0f, Car->SUS[ii].MinimamLength + Car->SUS[ii].OffsetLen };
        float dis;

        sceVu0ApplyMatrix(pos, Car->SUS[ii].WorldMatrix, pos);
        sceVu0AddVector(pos, pos, Car->SUS[ii].WorldBottomOff);
        sceVu0AddVector(pos, pos, Car->SUS[ii].WorldMountPos);
        sceVu0SubVector(vec, pos, tire->WorldPos);
        sceVu0CopyVector(tire->WorldPos, pos);
        sceVu0ScaleVector(tire->SpeedMpS, vec, dt);
        dis = GetGroundClearance(Car->SUS[ii].MountGround, pos);
        if (dis < 0.0f) {
            StHITINFO hit;

            hit.Distance = -dis > 0.3 ? 0.3f : -dis;
            hit.Type = 0x300 | IMP_NUM_BUMP_TIRE;
            sceVu0CopyVector(hit.Normal, Car->SUS[ii].MountGround->Normal);
            sceVu0CopyVector(hit.Point, pos);
            sceVu0CopyVector(hit.Vector, tire->SpeedMpS);
            SetImpactOfHit(Car, han, &hit);

            tire->IsHIT = 1;
        } else {
            tire->IsHIT = 0;
        }
    }
}

/*
================
GetBodyEdgeInfo

Where the 13 corners of the body are and how fast they move
================
*/
static void GetBodyEdgeInfo(StCAROBJ *Car)
{
    float dt = Car->Sec2Cycle;
    int ii;

    for (ii = 0; ii < 13; ii++) {
        StBUMPPOINT *edge = &Car->BUMP.EDGE[ii];    // our name
        sceVu0FVECTOR vec;                          // our name

        sceVu0SubVector(vec, Car->POS.EdgePosition[ii], edge->WorldPos);
        sceVu0CopyVector(edge->WorldPos, Car->POS.EdgePosition[ii]);
        sceVu0ScaleVector(edge->SpeedMpS, vec, dt);
        edge->IsHIT = 0;
    }
}

/*
================
ExBumpBody

The corners of the body: those that are in the ground push the car up and slow it down
================
*/
static void ExBumpBody(StCAROBJ *Car)
{
    StHANPATU *han = &Car->BUMP.HANPATU[1];
    int ii;

    GetBodyEdgeInfo(Car);
    for (ii = 0; ii < 13; ii++) {
        StBUMPPOINT *edge = &Car->BUMP.EDGE[ii];    // our name
        float dis;

        dis = GetGroundClearance(&DEFAULT_GROUND, edge->WorldPos);
        if (dis < 0.0f) {
            StHITINFO hit;

            hit.Distance = -dis > 0.15 ? 0.15f : -dis;
            hit.Type = 0xF00 | IMP_NUM_BUMP_EDGE;
            hit.MasatuRate = 0.12f;
            sceVu0CopyVector(hit.Normal, DEFAULT_GROUND.Normal);
            sceVu0CopyVector(hit.Point, edge->WorldPos);
            sceVu0CopyVector(hit.Vector, edge->SpeedMpS);
            SetImpactOfHit(Car, han, &hit);
            edge->IsHIT = 1;
        }
    }
}

/*
================
SetHanpatuInfo

How hard the wheels [0] and the body [1] are thrown back, from the car's parameters, which are for each kilogram of it
================
*/
static void SetHanpatuInfo(StCAROBJ *Car)
{
    StCARPAR *par = Car->PAR;
    float mass = Car->BODY.Mass;
    int ii;

    for (ii = 0; ii < 2; ii++) {
        Car->BUMP.HANPATU[ii].kk = mass * par->BUMP[ii]->kk;
        Car->BUMP.HANPATU[ii].dd = mass * par->BUMP[ii]->dd;
        Car->BUMP.HANPATU[ii].MaxPower = mass * par->BUMP[ii]->MaxRate;
    }
}

/*
================
ExCarBump
================
*/
void ExCarBump(void *Car)
{
    ExTireBump(Car);
    ExBumpBody(Car);
}

/*
================
InitCarBump
================
*/
void InitCarBump(void *Car)
{
    SetHanpatuInfo(Car);
    ResetCycleImpact(Car);
}
