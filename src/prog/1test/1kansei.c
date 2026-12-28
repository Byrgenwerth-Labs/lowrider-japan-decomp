// 1kansei.c -- inertia: how hard a body is to turn

#include "common.h"

/*
================
Scale2ShukanseiMatrix

The moments of inertia of a box around its own axes. Scale is the length of its sides.
================
*/
void Scale2ShukanseiMatrix(float (*Moment)[4], float *Scale, float Mass)
{
    float mass = Mass / 12.0;    // our name
    float xx = Scale[0];
    float yy = Scale[1];
    float zz = Scale[2];

    sceVu0CopyMatrix(Moment, MATRIX_ZERO);
    Moment[0][0] = mass * (yy * yy + zz * zz);
    Moment[1][1] = mass * (xx * xx + zz * zz);
    Moment[2][2] = mass * (xx * xx + yy * yy);
}

/*
================
MakeInversShukanseiMatrix

The inverse of a matrix from Scale2ShukanseiMatrix(), which has numbers in its diagonal only
================
*/
void MakeInversShukanseiMatrix(float (*Invers)[4], float (*Moment)[4])
{
    sceVu0CopyMatrix(Invers, MATRIX_ZERO);
    Invers[0][0] = 1.0 / Moment[0][0];
    Invers[1][1] = 1.0 / Moment[1][1];
    Invers[2][2] = 1.0 / Moment[2][2];
}

/*
================
CalculateInertiaTensor

Turns the moments of inertia, which belong to the axes of the body, into the axes of the world. Shisei is the rotation of the body.
================
*/
void CalculateInertiaTensor(float (*Tensor)[4], float (*Moment)[4], float (*Shisei)[4])
{
    sceVu0FMATRIX mat;
    sceVu0FMATRIX inv;

    sceVu0InversMatrix(inv, Shisei);
    sceVu0MulMatrix(mat, Shisei, Moment);
    sceVu0MulMatrix(Tensor, mat, inv);
}

/*
================
CalculateInertiaTensor2

The same as CalculateInertiaTensor(), written out. It leaves the fourth row and column as they were. Nothing in the game calls it.
================
*/
void CalculateInertiaTensor2(float (*Tensor)[4], float (*Moment)[4], float (*Shisei)[4])
{
    Tensor[0][0] = Moment[0][0] * Shisei[0][0] * Shisei[0][0]
            + Moment[1][1] * Shisei[1][0] * Shisei[1][0]
            + Moment[2][2] * Shisei[2][0] * Shisei[2][0];
    Tensor[1][1] = Moment[0][0] * Shisei[0][1] * Shisei[0][1]
            + Moment[1][1] * Shisei[1][1] * Shisei[1][1]
            + Moment[2][2] * Shisei[2][1] * Shisei[2][1];
    Tensor[2][2] = Moment[0][0] * Shisei[0][2] * Shisei[0][2]
            + Moment[1][1] * Shisei[1][2] * Shisei[1][2]
            + Moment[2][2] * Shisei[2][2] * Shisei[2][2];
    Tensor[0][1] = Tensor[1][0] = Moment[0][0] * Shisei[0][0] * Shisei[0][1]
            + Moment[1][1] * Shisei[1][0] * Shisei[1][1]
            + Moment[2][2] * Shisei[2][0] * Shisei[2][1];
    Tensor[0][2] = Tensor[2][0] = Moment[0][0] * Shisei[0][0] * Shisei[0][2]
            + Moment[1][1] * Shisei[1][0] * Shisei[1][2]
            + Moment[2][2] * Shisei[2][0] * Shisei[2][2];
    Tensor[2][1] = Tensor[1][2] = Moment[0][0] * Shisei[0][1] * Shisei[0][2]
            + Moment[1][1] * Shisei[1][1] * Shisei[1][2]
            + Moment[2][2] * Shisei[2][1] * Shisei[2][2];
}
