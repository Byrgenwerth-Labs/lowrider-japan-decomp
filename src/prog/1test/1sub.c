// 1sub.c -- vectors, planes, lines and splines, and the constant vectors and matrices for them

#include "common.h"

static void MakeAveragePosition(float *CEN, sceVu0FVECTOR *POS, int Npos);
sceVu0FVECTOR VECTOR_ZERO = { 0.0f };
sceVu0FMATRIX MATRIX_ZERO = { { 0.0f } };
sceVu0FMATRIX MATRIX_UNIT = {
    { 1.0f },
    { 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};
sceVu0FMATRIX MATRIX_Y90 = {
    { 0.0f, 0.0f, -1.0f },
    { 0.0f, 1.0f },
    { 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};
sceVu0FVECTOR VECTOR_X_NOR = { 1.0f };
sceVu0FVECTOR VECTOR_Y_NOR = { 0.0f, 1.0f };
sceVu0FVECTOR VECTOR_MY_NOR = { 0.0f, -1.0f };
sceVu0FVECTOR VECTOR_Z_NOR = { 0.0f, 0.0f, 1.0f };
sceVu0FVECTOR VECTOR_MZ_NOR = { 0.0f, 0.0f, -1.0f };

// Splines: what each of the points weighs for u * u * u, u * u, u and 1. u is the place between two points; Tangent is the direction there
sceVu0FMATRIX MAT_B_Spline1 = {
    { -1.0f / 6.0f, 0.5f, -0.5f, 1.0f / 6.0f },
    { 0.5f, -1.0f, 0.5f },
    { -0.5f, 0.0f, 0.5f },
    { 1.0f / 6.0f, 4.0f / 6.0f, 1.0f / 6.0f }
};
sceVu0FMATRIX MAT_B_Spline1_Tangent = {
    { 0.0f },
    { -0.5f, 1.5f, -1.5f, 0.5f },
    { 1.0f, 2.0f, 1.0f },    // BUG: 2.0f should be -2.0f. Nothing in the game uses this one
    { -0.5f, 0.0f, 0.5f }
};
sceVu0FMATRIX MAT_B_Spline2 = {
    { 0.0f },
    { 0.5f, -1.0f, 0.5f },
    { -1.0f, 1.0f },
    { 0.5f, 0.5f }
};
sceVu0FMATRIX MAT_CatmullRom1 = {
    { -0.5f, 1.5f, -1.5f, 0.5f },
    { 1.0f, -2.5f, 2.0f, -0.5f },
    { -0.5f, 0.0f, 0.5f },
    { 0.0f, 1.0f }
};
sceVu0FMATRIX MAT_CatmullRom1_Tangent = {
    { 0.0f },
    { -1.5f, 4.5f, -4.5f, 1.5f },
    { 2.0f, -5.0f, 4.0f, -1.0f },
    { -0.5f, 0.0f, 0.5f }
};
sceVu0FMATRIX MAT_CatmullRom2 = {
    { -1.5f, 4.5f, -4.5f, 1.5f },
    { 0.5f, 1.5f, -1.5f, 0.5f },
    { 2.0f, -5.0f, 4.0f, -1.0f },
    { -0.5f, 0.0f, 0.5f }
};
sceVu0FMATRIX MAT_CatmullRom3 = {
    { -1.0f / 6.0f, 0.5f, -0.5f, 1.0f / 6.0f },
    { 0.5f, -1.0f, 0.5f },
    { -1.0f / 3.0f, -0.5f, 1.0f, -1.0f / 6.0f },
    { 0.0f, 1.0f }
};
sceVu0FMATRIX MAT_BezierSpline = {
    { -1.0f, 3.0f, -3.0f, 1.0f },
    { 3.0f, -6.0f, 3.0f },
    { -3.0f, 3.0f },
    { 1.0f }
};

/*
================
GetVectorLength
================
*/
float GetVectorLength(float *vec)
{
    return sqrtf(sceVu0InnerProduct(vec, vec));
}

/*
================
NormalizeVector

Gives a vector the length 1. One that is 0 stays 0.
================
*/
void NormalizeVector(float *Out, float *In)
{
    float len;    // our name

    len = sceVu0InnerProduct(In, In);

    if (len > 0.0f) {
        sceVu0Normalize(Out, In);
    } else {
        sceVu0CopyVector(Out, VECTOR_ZERO);
    }
}

/*
================
VectorReflect

Throws a movement back from a surface with the normal nor. One that leads away from the surface stays as it is. Nothing in the game calls it.
================
*/
void VectorReflect(float *out, float *nor, float *in)
{
    float cq;

    cq = sceVu0InnerProduct(in, nor);

    if (cq > 0.0f) {
        sceVu0CopyVector(out, in);
    } else {
        sceVu0FVECTOR vec;

        sceVu0ScaleVector(vec, nor, cq * 2.0f);
        sceVu0SubVector(out, in, vec);
    }
}

/*
================
VectorReflectRes

Takes from a movement what leads into a surface with the normal nor, so that it goes along the surface. One that leads away from it stays as it is. Nothing in the game calls it.
================
*/
void VectorReflectRes(float *out, float *nor, float *in)
{
    float cq;

    cq = sceVu0InnerProduct(in, nor);

    if (cq > 0.0f) {
        sceVu0CopyVector(out, in);
    } else {
        sceVu0FVECTOR vec;

        sceVu0ScaleVector(vec, nor, cq);
        sceVu0SubVector(out, in, vec);
    }
}

/*
================
VectorReflectNor

The part of a movement that leads into a surface with the normal nor, turned round so that it leads out of it. 0 for a movement away from the surface
================
*/
void VectorReflectNor(float *out, float *nor, float *in)
{
    float cq;

    cq = sceVu0InnerProduct(in, nor);

    if (cq > 0.0f) {
        sceVu0CopyVector(out, VECTOR_ZERO);
    } else {
        sceVu0ScaleVector(out, nor, -cq);
    }
}

/*
================
VectorReflectNor2

The part of a movement that leads into a surface with the normal nor. 0 for a movement away from the surface. Nothing in the game calls it.
================
*/
void VectorReflectNor2(float *out, float *nor, float *in)
{
    float cq;

    cq = sceVu0InnerProduct(in, nor);

    if (cq > 0.0f) {
        sceVu0CopyVector(out, VECTOR_ZERO);
    } else {
        sceVu0ScaleVector(out, nor, cq);
    }
}

/*
================
VectorExtractNor

The part of a vector in the direction nor. 0 when it points the other way
================
*/
void VectorExtractNor(float *out, float *nor, float *in)
{
    float cq;

    cq = sceVu0InnerProduct(in, nor);

    if (cq < 0.0f) {
        sceVu0CopyVector(out, VECTOR_ZERO);
    } else {
        sceVu0ScaleVector(out, nor, cq);
    }
}

/*
================
VectorExtractLen

How far a vector reaches in the direction nor
================
*/
float VectorExtractLen(float *nor, float *in)
{
    return sceVu0InnerProduct(in, nor);
}

/*
================
VectorExtractRes

What is left of a vector without its part in the direction nor
================
*/
void VectorExtractRes(float *out, float *nor, float *in)
{
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, nor, sceVu0InnerProduct(in, nor));
    sceVu0SubVector(out, in, vec);
}

/*
================
GetInversOuterProduct

Goes back from an outer product: when op is off x F, out is F without its part along off. So it gives the force from a moment and its lever. Nothing in the game calls it.
================
*/
void GetInversOuterProduct(float *out, float *op, float *off)
{
    float len;

    len = GetVectorLength(off);

    sceVu0OuterProduct(out, op, off);
    sceVu0DivVector(out, out, len * len);
}

/*
================
GetCrossPointSurface2Line

Where the line from ls to le goes through the plane with the point mp and the normal mn. Returns the place on the line, 0.0 at ls and 1.0 at le,
and 0.0 for a line along the plane. xp gets the point itself and may be NULL.
================
*/
float GetCrossPointSurface2Line(float *xp, float *ls, float *le, float *mp, float *mn)
{
    float dd;
    float aa;
    float bb;
    float cc;
    float tt;

    dd = sceVu0InnerProduct(mn, mp);
    aa = sceVu0InnerProduct(mn, le);
    bb = sceVu0InnerProduct(mn, ls);
    cc = aa - bb;
    tt = cc != 0.0f ? (dd - bb) / cc : 0.0f;
    if (xp) {
        float ts = 1.0 - tt;    // our name
        sceVu0FVECTOR ee;
        sceVu0FVECTOR ss;

        sceVu0ScaleVector(ss, ls, ts);
        sceVu0ScaleVector(ee, le, tt);
        sceVu0AddVector(xp, ss, ee);
    }
    return tt;
}

/*
================
GetCrossPointLine2Line

Where two lines in a plane cross. Each is given by two of its points. Parallel lines aren't tested for. Nothing in the game calls it.
================
*/
void GetCrossPointLine2Line(float *POINT, float (*LINE0)[2], float (*LINE1)[2])
{
    float dx10 = LINE0[1][0] - LINE0[0][0];
    float dx20 = LINE1[0][0] - LINE0[0][0];
    float dx32 = LINE1[1][0] - LINE1[0][0];
    float dy10 = LINE0[1][1] - LINE0[0][1];
    float dy20 = LINE1[0][1] - LINE0[0][1];
    float dy32 = LINE1[1][1] - LINE1[0][1];
    float xx;
    float yy;
    float dd;    // our name

    dd = 1.0 / (dx10 * dy32 - dx32 * dy10);
    xx = dx32 * dy10 * LINE0[0][0] - dx10 * dy32 * LINE1[0][0] + dy20 * dx10 * dx32;
    yy = dx10 * dy32 * LINE0[0][1] - dx32 * dy10 * LINE1[0][1] + dx20 * dy10 * dy32;

    POINT[0] = xx * dd;
    POINT[1] = yy * dd;
}

/*
================
GetLengthSurface2Point

How far a point is from the plane with the point sp and the normal nor. Behind the plane the distance is negative. Nothing in the game calls it.
================
*/
float GetLengthSurface2Point(float *poi, float *sp, float *nor)
{
    float aa;
    float dd;
    float bb;

    aa = GetVectorLength(nor);
    dd = sceVu0InnerProduct(nor, sp);
    bb = sceVu0InnerProduct(nor, poi) - dd;
    return bb / aa;
}

/*
================
GetLengthPoint2Line

How far a point is from a line in a plane, given by two of its points. The line must not be a vertical one.
================
*/
float GetLengthPoint2Line(float *Point, float (*Line)[2])
{
    float mm;
    float nn;
    float aa;

    mm = (Line[1][1] - Line[0][1]) / (Line[1][0] - Line[0][0]);
    nn = Line[0][1] - mm * Line[0][0];

    aa = mm * Point[0] + nn - Point[1];
    aa /= sqrtf(mm * mm + 1.0f);

    return aa < 0.0f ? -aa : aa;
}

/*
================
GetSanjiSplinePosition

A point on a cubic spline: MAT is its kind (MAT_CatmullRom1 and the like), Pos its four points, UU the place between them, 0.0 to 1.0
================
*/
float *GetSanjiSplinePosition(float (*MAT)[4], float *Out, sceVu0FVECTOR *Pos, float UU)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v2;
    sceVu0FVECTOR v3;
    sceVu0FVECTOR uu = { UU * UU * UU, UU * UU, UU, 1.0f };
    sceVu0FVECTOR vec;

    sceVu0ApplyMatrix(vec, MAT, uu);

    sceVu0ScaleVector(v0, Pos[0], vec[0]);
    sceVu0ScaleVector(v1, Pos[1], vec[1]);
    sceVu0ScaleVector(v2, Pos[2], vec[2]);
    sceVu0ScaleVector(v3, Pos[3], vec[3]);
    sceVu0AddVector(vec, v0, v1);
    sceVu0AddVector(vec, vec, v2);
    sceVu0AddVector(Out, vec, v3);
    return Out;
}

/*
================
GetNijiSplinePosition

A point on a quadratic spline: MAT is its kind (MAT_B_Spline2), Pos its three points, UU the place between them, 0.0 to 1.0. Nothing in the game calls it.
================
*/
float *GetNijiSplinePosition(float (*MAT)[4], float *Out, sceVu0FVECTOR *Pos, float UU)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v2;
    sceVu0FVECTOR uu = { 0.0f, UU * UU, UU, 1.0f };
    sceVu0FVECTOR vec;

    sceVu0ApplyMatrix(vec, MAT, uu);

    sceVu0ScaleVector(v0, Pos[0], vec[0]);
    sceVu0ScaleVector(v1, Pos[1], vec[1]);
    sceVu0ScaleVector(v2, Pos[2], vec[2]);
    sceVu0AddVector(vec, v0, v1);
    sceVu0AddVector(Out, vec, v2);
    return Out;
}

/*
================
NormalizeEulerAngle

Brings three angles into the range from -PI to PI. They may be off by one turn at most.
================
*/
void NormalizeEulerAngle(float *Out, float *Rad)
{
    Out[0] = NORMALIZE_RAD(Rad[0]);
    Out[1] = NORMALIZE_RAD(Rad[1]);
    Out[2] = NORMALIZE_RAD(Rad[2]);
}

/*
================
VectorArcAngle

The angle between two vectors of the length 1
================
*/
float VectorArcAngle(float *VEC1, float *VEC2)
{
    float aa;

    aa = sceVu0InnerProduct(VEC1, VEC2);
    aa = acosf(aa);
    if (aa > 1000.0f) {
        aa = 0.0f;
    }
    return aa;
}

/*
================
MakeAveragePosition
================
*/
static void MakeAveragePosition(float *CEN, sceVu0FVECTOR *POS, int Npos)
{
    int ii;

    sceVu0CopyVector(CEN, VECTOR_ZERO);
    for (ii = 0; ii < Npos; ii++) {
        sceVu0AddVector(CEN, CEN, POS[ii]);
    }

    sceVu0DivVector(CEN, CEN, Npos);
}

/*
================
GetHoukouNumberXZ

Which side of a polygon a point lies behind, seen from the polygon's middle and from above. Returns the number of the corner with which the side ends, or -1.
The corners stand in the order of their angles.
================
*/
int GetHoukouNumberXZ(sceVu0FVECTOR *Edge, float *Point, int Nedge)
{
    sceVu0FVECTOR cen;
    sceVu0FVECTOR vec;
    float ang;
    int old = 0;
    int cc = 0;
    int nn;

    MakeAveragePosition(cen, Edge, Nedge);
    sceVu0SubVector(vec, Point, cen);
    ang = atan2f(vec[0], vec[2]);

    for (nn = 0; cc < Nedge; ) {
        float dir;

        sceVu0SubVector(vec, Edge[nn], cen);
        dir = atan2f(vec[0], vec[2]);
        dir = ang - dir;
        dir = NORMALIZE_RAD(dir);
        if (dir < 0.0f) {
            if (old > 0) {
                break;
            }
            old = -1;
            nn++;
            if (nn >= Nedge) {
                nn = 0;
            }
        } else {
            nn--;
            if (nn < 0) {
                nn = Nedge - 1;
            }
            if (old < 0) {
                break;
            }
            old = 1;
        }
        cc++;
    }
    return cc < Nedge ? nn : -1;
}
