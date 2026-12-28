// mathu.c -- mathematics: splines, angles out of matrices, planes, lines and points

#include "common.h"
#include "baselib/util/mathu.h"

/*
================
Spline_init

Empties a spline and frees its table
================
*/
void Spline_init(StSpline *ptSpline)
{
    if (ptSpline->coefficent) {
        Qfree(ptSpline->coefficent);
    }
    ptSpline->coefficent = NULL;
    ptSpline->div = 0;
}

/*
================
Spline_create

Works out the table of a spline with div steps between two points
================
*/
void Spline_create(StSpline *ptSpline, int div)
{
    Spline_init(ptSpline);
    ptSpline->div = div;
    ptSpline->coefficent = Qalloc(div * 16 + 64);
    Spline_initCoeffcient(ptSpline->coefficent, div);
}

/*
================
Spline_destroy

Frees the table of a spline
================
*/
void Spline_destroy(StSpline *ptSpline)
{
    Spline_init(ptSpline);
}

/*
================
Spline_getValue

Meant to give the value of the curve at step div_pnt between f1 and f2, from four points in a row. Nothing in the game calls it.
================
*/
float Spline_getValue(StSpline *ptSpline, int div_pnt, float f0, float f1, float f2, float f3)
{
    float *pF;

    pF = (float *) ptSpline + div_pnt;    // BUG: not the table, but the structure that has its address, and not four numbers for each step
    return pF[0] * f0 + pF[1] * f1 + pF[2] * f2 + pF[3] * f3;
}

/*
================
Spline_initCoeffcient

Fills the table of a spline: for each of div steps, how much each of four points in a row counts
================
*/
void Spline_initCoeffcient(float *pFlt, int div)
{
    int ii;
    float nn;
    float OO;
    float div3;

    OO = div;
    div3 = div * div * div;
    for (ii = 0; ii < div; ii++) {
        nn = ii;
        pFlt[0] = -nn * (nn - OO) * (nn - OO * 2.0f) / (div3 * 6.0f);
        pFlt[1] = (nn + OO) * (nn - OO) * (nn - OO * 2.0f) / (div3 * 2.0f);
        pFlt[2] = -(nn + OO) * nn * (nn - OO * 2.0f) / (div3 * 2.0f);
        pFlt[3] = (nn + OO) * nn * (nn - OO) / (div3 * 6.0f);
        pFlt += 4;
    }
}

/*
================
mat2rotXYZ

Works out the angles around x, y and z that make up a matrix. rot[1] has to have the old angle around y: the function takes its cosine.
================
*/
void mat2rotXYZ(float (*mat)[4], float *rot)
{
    float cosB;

    cosB = cosf(rot[1]);
    rot[2] = atan2f(mat[0][1], mat[0][0]);
    if (cosB == 0.0f) {
        rot[0] = 0.0f;
        rot[1] = PI / 2.0f;
    } else {
        rot[1] = -asinf(mat[0][2]);
        rot[0] = asinf(mat[1][2] / cosB);
        if (mat[2][2] < 0.0f) {
            rot[0] = PI - rot[0];
        }
    }
}

/*
================
mat2rotYXZ

The same for turns around y first, then x, then z. rot[0] has to have the old angle around x.
================
*/
void mat2rotYXZ(float (*mat)[4], float *rot)
{
    float cosB;

    cosB = cosf(rot[0]);
    rot[2] = atan2f(mat[1][0], mat[1][1]);
    rot[0] = -asinf(mat[1][2]);
    rot[1] = asinf(mat[0][2] / cosB);
    if (mat[2][2] < 0.0f) {
        rot[1] = PI - rot[1];
    }
}

/*
================
mat2rotZYX

The same for turns around z first, then y, then x. The angle around z goes into rot[0], that around x into rot[2]. guess: which axis is which rests on
the name of the function.
================
*/
void mat2rotZYX(float (*mat)[4], float *rot)
{
    float cosB;

    cosB = cosf(rot[1]);
    rot[2] = atan2f(mat[2][1], mat[2][2]);
    if (cosB == 0.0f) {
        rot[0] = 0.0f;
        rot[1] = PI / 2.0f;
    } else {
        rot[1] = -asinf(mat[2][0]);
        rot[0] = asinf(mat[1][0] / cosB);
        if (mat[0][0] < 0.0f) {
            rot[0] = PI - rot[0];
        }
    }
}

/*
================
dist_face2pnt

Returns the distance of a point from a plane, always positive. 0 if the plane has no direction
================
*/
float dist_face2pnt(StFaceParam *face, StVector4 *pos)
{
    StVector4 v4;
    StVector4 facePos;
    float tt;
    float len;    // our name

    sceVu0MulVector(&facePos.x, &face->a, &pos->x);
    tt = facePos.x + facePos.y + facePos.z + face->d;
    sceVu0MulVector(&v4.x, &face->a, &face->a);
    len = sqrtf(v4.x + v4.y + v4.z);
    tt = fabsf(tt);
    if (len <= 1e-05f) {
        return 0.0f;
    }

    return tt / len;
}

/*
================
cross_pnt_face2line

Finds the point where the line through p1 and p2 goes through a plane. Returns 0 if they are parallel.
================
*/
int cross_pnt_face2line(StFaceParam *face, StVector4 *p1, StVector4 *p2, StVector4 *pos)
{
    StVector4 lv;
    StVector4 lv2;
    StVector4 ttmp;
    StVector4 btmp;
    float tt;
    float bb;

    sceVu0SubVector(&lv.x, &p2->x, &p1->x);
    sceVu0SubVector(&lv2.x, &p1->x, &p2->x);
    sceVu0MulVector(&ttmp.x, &face->a, &p1->x);
    sceVu0MulVector(&btmp.x, &face->a, &lv2.x);
    tt = ttmp.x + ttmp.y + ttmp.z + face->d;
    bb = btmp.x + btmp.y + btmp.z;
    if (fabsf(bb) <= 1e-05f) {
        return 0;
    }

    sceVu0ScaleVector(&pos->x, &lv.x, tt / bb);
    sceVu0AddVector(&pos->x, &pos->x, &p1->x);
    return 1;
}

/*
================
faceFromVecPos

Returns the plane through pos that stands at right angles to vec
================
*/
StFaceParam faceFromVecPos(StVector4 *pos, StVector4 *vec)
{
    StFaceParam param;
    StVector4 tmp;

    sceVu0MulVector(&tmp.x, &pos->x, &vec->x);
    param.a = vec->x;
    param.b = vec->y;
    param.c = vec->z;
    param.d = -(tmp.x + tmp.y + tmp.z);
    return param;
}

/*
================
faceFromPoly

Returns the plane of a triangle. pos isn't used, and `d` has the other sign than in faceFromVecPos().
================
*/
StFaceParam faceFromPoly(StVector4 *pos, StVector4 *vec1, StVector4 *vec2, StVector4 *vec3)
{
    StFaceParam param;
    StVector4 nor;
    StVector4 sub1;
    StVector4 sub2;
    StVector4 tmp;

    sceVu0SubVector(&sub1.x, &vec2->x, &vec1->x);
    sceVu0SubVector(&sub2.x, &vec3->x, &vec1->x);
    sceVu0OuterProduct(&nor.x, &sub1.x, &sub2.x);
    sceVu0Normalize(&nor.x, &nor.x);
    sceVu0MulVector(&tmp.x, &nor.x, &vec1->x);
    param.d = tmp.x + tmp.y + tmp.z;
    param.a = nor.x;
    param.b = nor.y;
    param.c = nor.z;
    return param;
}

/*
================
Face_Coli

Returns how far a point lies in front of a plane whose direction has the length 1, negative behind it
================
*/
float Face_Coli(StFaceParam *face, StVector4 *pos)
{
    float crossing;
    StVector4 vec;

    sceVu0MulVector(&vec.x, &face->a, &pos->x);
    crossing = vec.x + vec.y + vec.z + face->d;
    sceVu0InnerProduct(&face->a, &pos->x);
    return crossing;
}

/*
================
dist_line2pnt

Meant to give the point between pos1 and pos2 that is nearest to pnt
================
*/
StVector4 dist_line2pnt(StVector4 *pos1, StVector4 *pos2, StVector4 *pnt)
{
    StVector4 lv;
    StVector4 lv2;
    float f2;
    float ft;
    StVector4 near_pnt;

    sceVu0SubVector(&lv.x, &pos2->x, &pos1->x);
    f2 = vecLength(&lv);
    f2 *= f2;
    sceVu0SubVector(&lv2.x, &pnt->x, &pos1->x);
    ft = sceVu0InnerProduct(&lv2.x, &lv.x) / f2;
    if (ft < 0.0f) {
        ft = 0.0f;
    }
    if (ft > 1.0f) {
        ft = 1.0f;
    }
    sceVu0ScaleVector(&near_pnt.x, &lv.x, ft);
    sceVu0AddVector(&near_pnt.x, &near_pnt.x, (float *) &pos1);    // BUG: the address of the parameter, not of the point
    return near_pnt;
}

/*
================
LinePolyCrossPoint

Finds the point where the line from pos1 along vec1 goes through the plane through pos2 at right angles to vec2. Returns 0 if they are parallel.
================
*/
int LinePolyCrossPoint(StVector4 *pos, StVector4 *pos1, StVector4 *vec1, StVector4 *pos2, StVector4 *vec2)
{
    float a;
    float b;
    float t;
    StVector4 vec;

    sceVu0SubVector(&vec.x, &pos2->x, &pos1->x);
    a = sceVu0InnerProduct(&vec.x, &vec2->x);
    b = sceVu0InnerProduct(&vec1->x, &vec2->x);
    if (b == 0.0) {
        return 0;
    }

    t = a / b;
    pos->x = pos1->x + vec1->x * t;
    pos->y = pos1->y + vec1->y * t;
    pos->z = pos1->z + vec1->z * t;
    return 1;
}

/*
================
PointPolyDistance

Returns the distance of pos1 from the plane through pos2 with the direction normal, always positive
================
*/
float PointPolyDistance(StVector4 *pos1, StVector4 *pos2, StVector4 *normal)
{
    StVector4 vec;

    sceVu0SubVector(&vec.x, &pos1->x, &pos2->x);
    return fabsf(sceVu0InnerProduct(&normal->x, &vec.x));
}

/*
================
qtInner3Point

Returns the turn at pos3 from the direction of pos1 to that of pos2
================
*/
StQuat qtInner3Point(StVector4 *pos1, StVector4 *pos2, StVector4 *pos3)
{
    StVector4 vec1;
    StVector4 vec2;
    StQuat qt;

    sceVu0SubVector(&vec1.x, &pos1->x, &pos3->x);
    sceVu0SubVector(&vec2.x, &pos2->x, &pos3->x);
    sceVu0Normalize(&vec1.x, &vec1.x);
    sceVu0Normalize(&vec2.x, &vec2.x);
    qt = qtFromVector(vec1, vec2);
    qt = qtNormalize(qt);
    return qt;
}

/*
================
PointLineDistance

Meant to give the distance of a point from a line through two others
================
*/
float PointLineDistance(StVector4 *pos1, StVector4 *pos2, StVector4 *pnt)
{
    StVector4 line_vec;
    StVector4 pnt_vec;
    StVector4 nearest;

    sceVu0SubVector(&line_vec.x, &pos1->x, &pos2->x);
    sceVu0SubVector(&pnt_vec.x, &pnt->x, &pos1->x);
    sceVu0ScaleVector(&nearest.x, &line_vec.x, sceVu0InnerProduct(&pnt_vec.x, &line_vec.x));
    sceVu0AddVector(&nearest.x, &nearest.x, (float *) &pos1);    // BUG: the address of the parameter, not of the point
    return vecDistance(pnt, &nearest);
}

/*
================
PolyNormal

Works out the direction that a triangle faces, with the length 1
================
*/
void PolyNormal(StVector4 *normal, StVector4 *p1, StVector4 *p2, StVector4 *p3)
{
    StVector4 sub1;
    StVector4 sub2;

    sceVu0SubVector(&sub1.x, &p1->x, &p3->x);
    sceVu0SubVector(&sub2.x, &p2->x, &p3->x);
    sceVu0OuterProduct(&normal->x, &sub1.x, &sub2.x);
    sceVu0Normalize(&normal->x, &normal->x);

    return;
}

/*
================
rotFromVectors

Returns the angle between two vectors
================
*/
float rotFromVectors(StVector4 *p1, StVector4 *p2)
{
    StVector4 v1;
    StVector4 v2;

    sceVu0Normalize(&v1.x, &p1->x);
    sceVu0Normalize(&v2.x, &p2->x);
    return acosf(sceVu0InnerProduct(&v1.x, &v2.x));
}

/*
================
dist_Point2Face

Returns how far tar_pos lies in front of the plane through face_pos with the direction face_normal, negative behind it
================
*/
float dist_Point2Face(StVector4 *face_normal, StVector4 *face_pos, StVector4 *tar_pos)
{
    StVector4 vec;

    sceVu0SubVector(&vec.x, &tar_pos->x, &face_pos->x);
    return sceVu0InnerProduct(&vec.x, &face_normal->x);
}

/*
================
vec_reflection

Mirrors a vector at a plane, as a ball that bounces off
================
*/
void vec_reflection(StFaceParam *face_normal, StVector4 *in_vec, StVector4 *out_vec)
{
    StVector4 in_rev;

    sceVu0ScaleVector(&in_rev.x, &in_vec->x, -1.0f);
    in_rev.w = 0.0f;
    sceVu0ScaleVector(&out_vec->x, &face_normal->a, sceVu0InnerProduct(&in_rev.x, &face_normal->a) * 2.0f);
    sceVu0AddVector(&out_vec->x, &out_vec->x, &in_vec->x);

    return;
}
