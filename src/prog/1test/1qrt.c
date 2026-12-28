// 1qrt.c -- rotations as quaternions, x, y, z, w: from and to matrices, angles and pairs of directions

#include "common.h"

static void Quaternion2LeftMatrix(float (*MAT)[4], float *Qrt);
static void Quaternion2RightMatrix(float (*MAT)[4], float *Qrt);
static float DotProductQuaternion(float *Qrt1, float *Qrt2);
static float AbsoluteQuaternion(float *Qrt);
sceVu0FVECTOR UNIT_QUATERNION = { 0.0f, 0.0f, 0.0f, 1.0f };
sceVu0FVECTOR X180_QUATERNION = { 1.0f };
sceVu0FVECTOR Y180_QUATERNION = { 0.0f, 1.0f };
sceVu0FVECTOR Z180_QUATERNION = { 0.0f, 0.0f, 1.0f };

/*
================
Quaternion2LeftMatrix

The matrix that multiplies with a quaternion from the left: MAT applied to q is Qrt * q. Nothing in the game calls it.
================
*/
static void Quaternion2LeftMatrix(float (*MAT)[4], float *Qrt)
{
    MAT[0][0] = MAT[1][1] = MAT[2][2] = MAT[3][3] = Qrt[3];
    MAT[1][2] = MAT[3][0] = Qrt[0];
    MAT[2][1] = MAT[0][3] = -Qrt[0];
    MAT[2][0] = MAT[3][1] = Qrt[1];
    MAT[0][2] = MAT[1][3] = -Qrt[1];
    MAT[0][1] = MAT[3][2] = Qrt[2];
    MAT[1][0] = MAT[2][3] = -Qrt[2];
}

/*
================
Quaternion2RightMatrix

The matrix that multiplies with a quaternion from the right: MAT applied to q is q * Qrt
================
*/
static void Quaternion2RightMatrix(float (*MAT)[4], float *Qrt)
{
    MAT[0][0] = MAT[1][1] = MAT[2][2] = MAT[3][3] = Qrt[3];
    MAT[2][1] = MAT[3][0] = Qrt[0];
    MAT[1][2] = MAT[0][3] = -Qrt[0];
    MAT[0][2] = MAT[3][1] = Qrt[1];
    MAT[2][0] = MAT[1][3] = -Qrt[1];
    MAT[1][0] = MAT[3][2] = Qrt[2];
    MAT[0][1] = MAT[2][3] = -Qrt[2];
}

/*
================
ChangeLRInvQrtMatrix

Makes of the left matrix of a quaternion the right matrix of its inverse, and the other way round. Nothing in the game calls it.
================
*/
void ChangeLRInvQrtMatrix(float (*MAT)[4])
{
    MAT[0][3] = MAT[3][0];
    MAT[1][3] = MAT[3][1];
    MAT[2][3] = MAT[3][2];

    MAT[3][0] = -MAT[3][0];
    MAT[3][1] = -MAT[3][1];
    MAT[3][2] = -MAT[3][2];
}

/*
================
DotProductQuaternion
================
*/
static float DotProductQuaternion(float *Qrt1, float *Qrt2)
{
    return Qrt1[0] * Qrt2[0] + Qrt1[1] * Qrt2[1] + Qrt1[2] * Qrt2[2] + Qrt1[3] * Qrt2[3];
}

/*
================
AbsoluteQuaternion

The length of a quaternion
================
*/
static float AbsoluteQuaternion(float *Qrt)
{
    return sqrtf(DotProductQuaternion(Qrt, Qrt));
}

/*
================
InversQuaternion

The quaternion that turns back what Qrt turns, with the length 1
================
*/
void InversQuaternion(float *Inv, float *Qrt)
{
    float abs = AbsoluteQuaternion(Qrt);
    float _abs = abs > 0.0f ? 1.0 / abs : 1.0;

    sceVu0ScaleVector(Inv, Qrt, -_abs);
    Inv[3] = -Inv[3];
}

/*
================
NormalizeQuaternion

Gives a quaternion the length 1
================
*/
void NormalizeQuaternion(float *Out, float *In)
{
    float abs = AbsoluteQuaternion(In);
    float _abs = abs > 0.0f ? 1.0 / abs : 1.0;

    sceVu0ScaleVector(Out, In, _abs);
}

/*
================
LerpQuaternion

A rotation between two others, on the straight line between them: Rate 0.0 is Qrt1, 1.0 is Qrt2. Nothing in the game calls it.
================
*/
void LerpQuaternion(float *Out, float *Qrt1, float *Qrt2, float Rate)
{
    sceVu0FVECTOR qrt;

    sceVu0SubVector(qrt, Qrt2, Qrt1);
    sceVu0ScaleVector(qrt, qrt, Rate);
    sceVu0AddVector(qrt, Qrt1, qrt);
    NormalizeQuaternion(Out, qrt);
}

/*
================
SlerpQuaternion

A rotation between two others: Rate 0.0 is Qrt1, 1.0 is Qrt2. The result doesn't have the length 1.
================
*/
void SlerpQuaternion(float *Out, float *Qrt1, float *Qrt2, float Rate)
{
    sceVu0FVECTOR qrt;
    float theta;

    theta = DotProductQuaternion(Qrt1, Qrt2);    // BUG: this is the cosine of the angle, not the angle

    if (theta == 0.0f) {
        sceVu0CopyVector(Out, Qrt1);
        return;
    }
    if (theta < 0.0) {
        InversQuaternion(qrt, Qrt2);             // BUG: this turns the other way. -Qrt2 would be the same rotation
        theta = DotProductQuaternion(qrt, Qrt1);
    } else {
        sceVu0CopyVector(qrt, Qrt2);
    }

    {
        sceVu0FVECTOR qrt1;
        sceVu0FVECTOR qrt2;

        sceVu0ScaleVector(qrt1, Qrt1, sinf((1.0 - Rate) * theta));
        sceVu0ScaleVector(qrt2, qrt, sinf(Rate * theta));
        sceVu0AddVector(qrt, qrt1, qrt2);
        sceVu0ScaleVector(Out, qrt, 1.0 / sinf(theta));
    }
}

/*
================
MultQuaternion

Out = Qrt1 * Qrt2: turns by Qrt2 first, then by Qrt1
================
*/
void MultQuaternion(float *Out, float *Qrt1, float *Qrt2)
{
    sceVu0FMATRIX mat;

    Quaternion2RightMatrix(mat, Qrt2);
    sceVu0ApplyMatrix(Out, mat, Qrt1);
}

/*
================
MultQuaternionNor

MultQuaternion() with a result of the length 1
================
*/
void MultQuaternionNor(float *Out, float *Qrt1, float *Qrt2)
{
    sceVu0FVECTOR qrt;

    MultQuaternion(qrt, Qrt1, Qrt2);
    NormalizeQuaternion(Out, qrt);
}

/*
================
ApplyQuaternion

Turns a vector. Vec[3] must be 0.
================
*/
void ApplyQuaternion(float *Out, float *Qrt, float *Vec)
{
    sceVu0FVECTOR inv;
    sceVu0FVECTOR tmp;

    inv[0] = -Qrt[0];
    inv[1] = -Qrt[1];
    inv[2] = -Qrt[2];
    inv[3] = Qrt[3];
    MultQuaternion(tmp, Qrt, Vec);
    MultQuaternion(Out, tmp, inv);
}

/*
================
Matrix2Quaternion
================
*/
void Matrix2Quaternion(float *Qrt, float (*MAT)[4])
{
    float tr = MAT[0][0] + MAT[1][1] + MAT[2][2];
    float ww;

    if (tr >= 0.0) {
        ww = sqrtf(tr + 1.0f);
        Qrt[3] = ww * 0.5f;
        ww = 0.5f / ww;
        Qrt[0] = (MAT[1][2] - MAT[2][1]) * ww;
        Qrt[1] = (MAT[2][0] - MAT[0][2]) * ww;
        Qrt[2] = (MAT[0][1] - MAT[1][0]) * ww;
    } else {
        int ii = 0;
        float max = MAT[0][0];

        if (max < MAT[1][1]) {
            ii = 1;
            max = MAT[1][1];
        }
        if (max < MAT[2][2]) {
            ii = 2;
        }

        switch (ii) {
        case 0:
            ww = sqrtf(MAT[0][0] - MAT[1][1] - MAT[2][2] + 1.0f);
            Qrt[0] = ww * 0.5f;
            ww = 0.5f / ww;
            Qrt[1] = (MAT[1][0] + MAT[0][1]) * ww;
            Qrt[2] = (MAT[0][2] + MAT[2][0]) * ww;
            Qrt[3] = (MAT[1][2] - MAT[2][1]) * ww;
            break;
        case 1:
            ww = sqrtf(MAT[1][1] - MAT[2][2] - MAT[0][0] + 1.0f);
            Qrt[1] = ww * 0.5f;
            ww = 0.5f / ww;
            Qrt[2] = (MAT[2][1] + MAT[1][2]) * ww;
            Qrt[0] = (MAT[1][0] + MAT[0][1]) * ww;
            Qrt[3] = (MAT[2][0] - MAT[0][2]) * ww;
            break;
        default:
            ww = sqrtf(MAT[2][2] - MAT[0][0] - MAT[1][1] + 1.0f);
            Qrt[2] = ww * 0.5f;
            ww = 0.5f / ww;
            Qrt[0] = (MAT[0][2] + MAT[2][0]) * ww;
            Qrt[1] = (MAT[2][1] + MAT[1][2]) * ww;
            Qrt[3] = (MAT[0][1] - MAT[1][0]) * ww;
            break;
        }
    }
}

/*
================
Quaternion2Matrix
================
*/
void Quaternion2Matrix(float (*MAT)[4], float *Qrt)
{
    float _xz = Qrt[0] * Qrt[2];
    float _wy = Qrt[3] * Qrt[1];
    sceVu0FVECTOR shift = { Qrt[1], Qrt[2], Qrt[3], Qrt[0] };
    sceVu0FVECTOR dbl;
    sceVu0FVECTOR mul;

    sceVu0MulVector(dbl, Qrt, Qrt);
    sceVu0MulVector(mul, Qrt, shift);

    MAT[0][0] = 1.0 - (dbl[1] + dbl[2]) * 2.0;
    MAT[0][1] = (mul[0] + mul[2]) * 2.0;
    MAT[0][2] = (_xz - _wy) * 2.0;
    MAT[0][3] = 0.0f;
    MAT[1][0] = (mul[0] - mul[2]) * 2.0;
    MAT[1][1] = 1.0 - (dbl[0] + dbl[2]) * 2.0;
    MAT[1][2] = (mul[1] + mul[3]) * 2.0;
    MAT[1][3] = 0.0f;
    MAT[2][0] = (_xz + _wy) * 2.0;
    MAT[2][1] = (mul[1] - mul[3]) * 2.0;
    MAT[2][2] = 1.0 - (dbl[0] + dbl[1]) * 2.0;
    MAT[2][3] = 0.0f;
    MAT[3][0] = 0.0f;
    MAT[3][1] = 0.0f;
    MAT[3][2] = 0.0f;
    MAT[3][3] = 1.0f;
}

/*
================
Matrix2EulerXYZ

The angles around x, y and z of a rotation. Where the one around y is a quarter turn, the other two can't be told apart, and z is 0.
================
*/
void Matrix2EulerXYZ(float *Eul, float (*MAT)[4])
{
    Eul[1] = asinf(MAT[2][0]);
    if (Eul[1] < M_PI / 2.0) {
        if (Eul[1] > -M_PI / 2.0) {
            Eul[0] = atan2f(-MAT[2][1], MAT[2][2]);
            Eul[2] = atan2f(-MAT[1][0], MAT[0][0]);
        } else {
            Eul[0] = -atan2f(MAT[0][1], MAT[1][1]);
            Eul[2] = 0.0f;
        }
    } else {
        Eul[0] = atan2f(MAT[0][1], MAT[1][1]);
        Eul[2] = 0.0f;
    }
}

/*
================
EulerXYZ2Quaternion

Brings the angles of Eul into the range from -PI to PI, too. Nothing in the game calls it.
================
*/
void EulerXYZ2Quaternion(float *Qrt, float *Eul)
{
    sceVu0FMATRIX mat;

    sceVu0UnitMatrix(mat);
    NormalizeEulerAngle(Eul, Eul);
    sceVu0RotMatrix(mat, mat, Eul);
    Matrix2Quaternion(Qrt, mat);
}

/*
================
Quaternion2EulerXYZ

Nothing in the game calls it
================
*/
void Quaternion2EulerXYZ(float *Eul, float *Qrt)
{
    sceVu0FMATRIX mat;

    Quaternion2Matrix(mat, Qrt);
    Matrix2EulerXYZ(Eul, mat);
}

/*
================
Quaternion2Vector

The axis of a rotation, as long as its angle in radians. Nothing in the game calls it.
================
*/
void Quaternion2Vector(float *VEC, float *Qrt)
{
    float len;

    len = acosf(Qrt[3]);
    len = len * 2.0f / sinf(len);

    sceVu0ScaleVectorXYZ(VEC, Qrt, len);
}

/*
================
Radian2Quaternion

A rotation around the axis VEC by as many radians as VEC is long
================
*/
void Radian2Quaternion(float *Qrt, float *VEC)
{
    sceVu0FVECTOR qrt;
    float len;
    float ww;
    float nn;

    len = GetVectorLength(VEC);
    ww = cosf(len * 0.5);
    nn = len != 0.0 ? sinf(len * 0.5) / len : 0.0f;

    sceVu0ScaleVectorXYZ(qrt, VEC, nn);
    qrt[3] = ww;
    NormalizeQuaternion(Qrt, qrt);
}

/*
================
RadianXYZ2Quaternion

Radian2Quaternion() with the three parts of the vector by themselves
================
*/
void RadianXYZ2Quaternion(float *Qrt, float X, float Y, float Z)
{
    sceVu0FVECTOR vec = { X, Y, Z, 0.0f };

    Radian2Quaternion(Qrt, vec);
}

/*
================
VectorArc2Quaternion

The rotation that turns the direction VEC1 into the direction VEC2. Both have the length 1.
================
*/
void VectorArc2Quaternion(float *Out, float *VEC1, float *VEC2)
{
    sceVu0FVECTOR op;
    sceVu0FVECTOR qrt;
    float ss;    // our name
    float _ss;

    sceVu0OuterProduct(op, VEC1, VEC2);

    ss = sqrtf((sceVu0InnerProduct(VEC1, VEC2) + 1.0f) * 2.0f);
    _ss = ss > 0.0f ? 1.0 / ss : 1.0;

    sceVu0ScaleVectorXYZ(qrt, op, _ss);
    qrt[3] = ss * 0.5;
    NormalizeQuaternion(Out, qrt);
}

/*
================
VectorArc2QuaternionY_XZ

The same as VectorArc2Quaternion(), but in two steps: first around the y axis, then up or down
================
*/
void VectorArc2QuaternionY_XZ(float *Out, float *VEC1, float *VEC2)
{
    sceVu0FVECTOR qrtY;
    sceVu0FVECTOR qrtX;
    sceVu0FVECTOR vec;

    sceVu0CopyVector(vec, VEC2);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    VectorArc2Quaternion(qrtY, VEC1, vec);
    ApplyQuaternion(vec, qrtY, VEC1);
    VectorArc2Quaternion(qrtX, vec, VEC2);
    MultQuaternionNor(Out, qrtX, qrtY);
}

/*
================
AdjustMukiQuaternion

Turns Qrt a part of the way that leads from the direction Now to the direction Trg: Rate 0.0 is nothing, 1.0 all of it
================
*/
void AdjustMukiQuaternion(float *Qrt, float *Now, float *Trg, float Rate)
{
    sceVu0FVECTOR qrt;

    VectorArc2Quaternion(qrt, Now, Trg);
    MultQuaternionNor(qrt, qrt, Qrt);

    SlerpQuaternion(Qrt, Qrt, qrt, Rate);
    NormalizeQuaternion(Qrt, Qrt);
}
