// 1carhit.c -- hits between two cars, and between a car and a round wall

#include "common.h"

static float GetMerikomiLength(float *Nor, sceVu0FVECTOR *Square, float *Point);
static void MakeEdgeCenter(float *CEN, StCAROBJ *Car);
static void MakeCarSquareData(sceVu0FVECTOR *Data, StCAROBJ *Car);
static void *IsVsCarsHit(StHITINFO *HIT, StCAROBJ *Car1, StCAROBJ *Car2);
static void *IsEnkeiHitOfCarobj(StHITINFO *Hit, StCAROBJ *Car);
static void ExCircleWallHit(void *Car);

/*
================
MakeEdgeCenter

The middle of the car's first four corners
================
*/
static void MakeEdgeCenter(float *CEN, StCAROBJ *Car)
{
    int ii;

    sceVu0CopyVector(CEN, VECTOR_ZERO);
    for (ii = 0; ii < 4; ii++) {
        sceVu0AddVector(CEN, CEN, Car->BUMP.EDGE[ii].WorldPos);
    }
    sceVu0ScaleVector(CEN, CEN, 0.25f);
}

/*
================
MakeCarSquareData

The four corners of a car, a fifth farther out than they are, one after the other around it
================
*/
static void MakeCarSquareData(sceVu0FVECTOR *Data, StCAROBJ *Car)
{
    static short VER_NUM[2][4] = { { 0, 1, 3, 2 }, { 2, 3, 1, 0 } };
    short *tbl = Car->ANGLE.KatamukiRyou < 180.0 * M_PI / 180.0 ? VER_NUM[0] : VER_NUM[1];    // BUG: always the first. The other is for a car on its roof
    sceVu0FVECTOR cen;
    int ii;

    MakeEdgeCenter(cen, Car);
    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;    // our name

        sceVu0SubVector(vec, Car->BUMP.EDGE[tbl[ii]].WorldPos, cen);
        sceVu0ScaleVector(vec, vec, 1.2f);
        sceVu0AddVector(Data[ii], vec, cen);
    }
}

/*
================
IsVsCarsHit

Looks for a corner of Car2 inside of Car1. Returns HIT with all about it, or NULL.
================
*/
static void *IsVsCarsHit(StHITINFO *HIT, StCAROBJ *Car1, StCAROBJ *Car2)
{
    sceVu0FVECTOR sqr[4];
    int ii;

    MakeCarSquareData(sqr, Car1);
    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR poi;

        sceVu0CopyVector(poi, Car2->BUMP.EDGE[ii].WorldPos);
        if (IsPointInsideSquareXZ(sqr, poi)) {
            float dis;
            sceVu0FVECTOR spd1;
            sceVu0FVECTOR spd2;

            sceVu0CopyVector(HIT->Point, poi);
            dis = GetMerikomiLength(HIT->Normal, sqr, HIT->Point);
            if (dis < 0.0f) {
                return NULL;
            }
            if (dis > 0.2) {
                HIT->Distance = 0.2f;
            } else {
                HIT->Distance = dis;
            }
            CalculatBodySpeed(spd1, HIT->Point, Car1);
            CalculatBodySpeed(spd2, HIT->Point, Car2);
            sceVu0SubVector(HIT->Vector, spd2, spd1);
            HIT->Type = 0xB00 | IMP_NUM_BUMP_EDGE;
            return HIT;
        }
    }
    return NULL;
}

/*
================
ExVsCarsHit

Pushes all cars of the list apart that have run into each other
================
*/
void ExVsCarsHit(StHITLIST *List)
{
    int max = List->Ncar;
    int ii;

    for (ii = 0; ii < max - 1; ii++) {
        StCAROBJ *car1 = List->Cars[ii];
        int jj;

        for (jj = ii + 1; jj < max; jj++) {
            StCAROBJ *car2 = List->Cars[jj];
            StHITINFO hit;

            if (IsVsCarsHit(&hit, car1, car2)) {
                SetImpactOfHit(car2, &car2->HIT.VS.HANPATU, &hit);
                sceVu0ScaleVector(hit.Normal, hit.Normal, -1.0f);
                sceVu0ScaleVector(hit.Vector, hit.Vector, -1.0f);
                SetImpactOfHit(car1, &car1->HIT.VS.HANPATU, &hit);
            }
            if (IsVsCarsHit(&hit, car2, car1)) {
                SetImpactOfHit(car1, &car1->HIT.VS.HANPATU, &hit);
                sceVu0ScaleVector(hit.Normal, hit.Normal, -1.0f);
                sceVu0ScaleVector(hit.Vector, hit.Vector, -1.0f);
                SetImpactOfHit(car2, &car2->HIT.VS.HANPATU, &hit);
            }
        }
    }
}

/*
================
SetCircleWallHit2

Puts a round wall around the car, which it can't leave
================
*/
void SetCircleWallHit2(void *Car, float *Center, float Radius)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HIT.WALL.IsHitCheck = 1;
    sceVu0CopyVector(car->HIT.WALL.CIRCLE.Center, Center);
    car->HIT.WALL.CIRCLE.Radius = Radius;
}

/*
================
SetCircleWallHit

The same with a wall that is a structure already
================
*/
void SetCircleWallHit(void *Car, StCIRCLEWALL *CIRCLE)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HIT.WALL.IsHitCheck = 1;
    car->HIT.WALL.CIRCLE = *CIRCLE;
}

/*
================
IsEnkeiHitOfCarobj

Looks for a corner of the car that is outside of its round wall. Returns Hit with all about it, or NULL.
================
*/
static void *IsEnkeiHitOfCarobj(StHITINFO *Hit, StCAROBJ *Car)
{
    sceVu0FVECTOR *cen = &Car->HIT.WALL.CIRCLE.Center;
    float rad = Car->HIT.WALL.CIRCLE.Radius;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;
        float dis;

        sceVu0CopyVector(Hit->Point, Car->BUMP.EDGE[ii].WorldPos);
        Hit->Point[1] = 0.0f;
        sceVu0SubVector(vec, Hit->Point, *cen);
        dis = GetVectorLength(vec) - rad;
        if (dis > 0.0f) {
            CalculatBodySpeed(Hit->Vector, Hit->Point, Car);
            sceVu0ScaleVector(Hit->Normal, vec, -1.0f);
            sceVu0Normalize(Hit->Normal, Hit->Normal);
            Hit->Distance = dis;
            Hit->Type = 0xB00 | IMP_NUM_BUMP_EDGE;
            return Hit;
        }
    }
    return NULL;
}

/*
================
ExCircleWallHit

Pushes the car back into its round wall
================
*/
static void ExCircleWallHit(void *Car)
{
    StHITINFO hit;

    if (IsEnkeiHitOfCarobj(&hit, Car)) {
        SetImpactOfHit(Car, &((StCAROBJ *) Car)->HIT.WALL.HANPATU, &hit);
    }
}

/*
================
ExCarHit
================
*/
void ExCarHit(void *Car)
{
    if (((StCAROBJ *) Car)->HIT.WALL.IsHitCheck) {
        ExCircleWallHit(Car);
    }
}

/*
================
InitCarHit

Sets how hard the car is pushed back from walls and other cars. Nothing reads MaxPower.
================
*/
void InitCarHit(void *Car)
{
    StCARHIT *hit = &((StCAROBJ *) Car)->HIT;
    float mass = ((StCAROBJ *) Car)->BODY.Mass;

    hit->WALL.HANPATU.kk = mass * 50.0;
    hit->WALL.HANPATU.dd = mass;
    hit->WALL.HANPATU.MaxPower = mass * 500.0f;

    hit->VS.HANPATU.kk = mass * 50.0;
    hit->VS.HANPATU.dd = mass;
    hit->VS.HANPATU.MaxPower = mass * 200.0f;
}
