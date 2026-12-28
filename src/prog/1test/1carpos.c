// 1carpos.c -- where a car, its centre of gravity, its wheels and its corners are
//
// ...Offset is a place seen from the car, ...Position one in the world. The offsets of the wheels (Mount) and the corners (Edge) begin at the centre
// of gravity.

#include "common.h"

/*
================
SetupGravityOffset

Where the centre of gravity is: the car's own place, moved up or down and forwards or backwards by its mode
================
*/
void SetupGravityOffset(void *Car)
{
    StCARPAR *par = ((StCAROBJ *) Car)->PAR;
    StMODEPAR *tbl = ((StCAROBJ *) Car)->MODE.TBL;

    ((StCAROBJ *) Car)->POS.GravityOffset[0] = par->JyuushinOff[0];
    ((StCAROBJ *) Car)->POS.GravityOffset[1] = par->JyuushinOff[1] + tbl->JyuushinnOff[0];
    ((StCAROBJ *) Car)->POS.GravityOffset[2] = par->JyuushinOff[2] + tbl->JyuushinnOff[1];
}

/*
================
SetupOffsetParameter

Works out the offsets of the wheels and corners anew, after the centre of gravity has moved
================
*/
void SetupOffsetParameter(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    StMODELPAR *tbl = car->MODEL.TBL;
    sceVu0FVECTOR *off = &car->POS.GravityOffset;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0SubVector(car->POS.MountOffset[ii], tbl->MountOff[ii], *off);
    }
    for (ii = 0; ii < 13; ii++) {
        sceVu0SubVector(car->POS.EdgeOffset[ii], tbl->EdgeOff[ii], *off);
    }
}

/*
================
SetupIchiParameter

Works out where everything is in the world, from the centre of gravity and the way that the car lies
================
*/
void SetupIchiParameter(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    sceVu0FMATRIX *mat = &car->BODY.Matrix;
    sceVu0FVECTOR *pos = &car->POS.GravityPosition;
    sceVu0FVECTOR vec;
    int ii;

    sceVu0ApplyMatrix(vec, *mat, car->POS.GravityOffset);
    sceVu0SubVector(car->POS.ModelPosition, *pos, vec);
    for (ii = 0; ii < 4; ii++) {
        sceVu0ApplyMatrix(vec, *mat, car->POS.MountOffset[ii]);
        sceVu0AddVector(car->POS.MountPosition[ii], *pos, vec);
    }
    for (ii = 0; ii < 13; ii++) {
        sceVu0ApplyMatrix(vec, *mat, car->POS.EdgeOffset[ii]);
        sceVu0AddVector(car->POS.EdgePosition[ii], *pos, vec);
    }
}

/*
================
AdjustGravityOffset

Moves the centre of gravity inside the car, while the car stays where it is
================
*/
void AdjustGravityOffset(void *Car, float *Vector)
{
    sceVu0FVECTOR vec;

    sceVu0AddVector(((StCAROBJ *) Car)->POS.GravityOffset, ((StCAROBJ *) Car)->POS.GravityOffset, Vector);
    SetupOffsetParameter(Car);

    sceVu0ApplyMatrix(vec, ((StCAROBJ *) Car)->BODY.Matrix, Vector);
    sceVu0AddVector(((StCAROBJ *) Car)->POS.GravityPosition, ((StCAROBJ *) Car)->POS.GravityPosition, vec);
    SetupIchiParameter(Car);
}
