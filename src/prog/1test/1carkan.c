// 1carkan.c -- how hard it is to turn a car: its moments of inertia

#include "common.h"

/*
================
SetShukanseiMatrix

Works out the moments of inertia about the car's own axes, from its mass, its size and what the mode of the car makes of that
================
*/
void SetShukanseiMatrix(void *Car)
{
    StCARPAR *par = ((StCAROBJ *) Car)->PAR;
    sceVu0FVECTOR vec;

    sceVu0MulVector(vec, par->KanseiSize, ((StCAROBJ *) Car)->MODE.TBL->KanseiRate);
    Scale2ShukanseiMatrix(((StCAROBJ *) Car)->BODY.ShukanseiMatrix, vec, ((StCAROBJ *) Car)->BODY.Mass);
    MakeInversShukanseiMatrix(((StCAROBJ *) Car)->BODY.ShukanseiIMatrix, ((StCAROBJ *) Car)->BODY.ShukanseiMatrix);
    return;
}

/*
================
CalculateCarTensor

Turns the moments of inertia and their inverse into the world, as the car lies at the moment
================
*/
void CalculateCarTensor(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    CalculateInertiaTensor(car->BODY.KanseiTensor, car->BODY.ShukanseiMatrix, car->BODY.Matrix);
    CalculateInertiaTensor(car->BODY.KanseiITensor, car->BODY.ShukanseiIMatrix, car->BODY.Matrix);
}
