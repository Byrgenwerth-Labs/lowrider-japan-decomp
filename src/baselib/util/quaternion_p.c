// quaternion_p.c -- the functions of quaternion.c with pointers. They write the result to their first argument and return its address. It may be one of the
// others too, except in qtToMatrixp(), where the types differ.

#include "common.h"
#include "baselib/util/quaternion.h"

/*
================
qtNormalizep

Returns the quaternion with the length 1. One that is almost 0 stays as it is.
================
*/
StQuat *qtNormalizep(StQuat *a, StQuat *q)
{
    float square;
    float dist;

    square = q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;
    if (square > 1e-05f) {
        dist = 1.0f / sqrtf(square);
    } else {
        dist = 1.0f;
    }

    a->x = q->x * dist;
    a->y = q->y * dist;
    a->z = q->z * dist;
    a->w = q->w * dist;
    return a;
}

/*
================
qtInversep

Returns the quaternion that undoes q
================
*/
StQuat *qtInversep(StQuat *a, StQuat *q)
{
    float norm;
    float inverse;

    norm = q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;
    if (norm > 1e-05f) {
        inverse = 1.0f / norm;
    } else {
        inverse = 1.0f;
    }

    a->x = -q->x * inverse;
    a->y = -q->y * inverse;
    a->z = -q->z * inverse;
    a->w = q->w * inverse;
    return a;
}

/*
================
qtConjugatep

Returns the turn the other way. For a quaternion of the length 1 that is what qtInversep() returns too.
================
*/
StQuat *qtConjugatep(StQuat *a, StQuat *q)
{
    a->x = -q->x;
    a->y = -q->y;
    a->z = -q->z;
    a->w = q->w;
    return a;
}

/*
================
qtMultiplyp

Returns the product: first the turn q2, then the turn q1
================
*/
StQuat *qtMultiplyp(StQuat *a, StQuat *q1, StQuat *q2)
{
    StQuat a1;

    a1.x = q1->w * q2->x + q1->x * q2->w + q1->y * q2->z - q1->z * q2->y;
    a1.y = q1->w * q2->y + q1->y * q2->w + q1->z * q2->x - q1->x * q2->z;
    a1.z = q1->w * q2->z + q1->z * q2->w + q1->x * q2->y - q1->y * q2->x;
    a1.w = q1->w * q2->w - q1->x * q2->x - q1->y * q2->y - q1->z * q2->z;
    *a = a1;
    return a;
}

/*
================
qtToMatrixp

Returns the matrix of a rotation
================
*/
StMatrix *qtToMatrixp(StMatrix *m, StQuat *q)
{
    float x2;
    float y2;
    float z2;
    float xx;
    float xy;
    float xz;
    float yy;
    float yz;
    float zz;
    float wx;
    float wy;
    float wz;

    x2 = q->x + q->x;
    y2 = q->y + q->y;
    z2 = q->z + q->z;
    xx = q->x * x2;
    xy = q->x * y2;
    xz = q->x * z2;
    yy = q->y * y2;
    yz = q->y * z2;
    zz = q->z * z2;
    wx = q->w * x2;
    wy = q->w * y2;
    wz = q->w * z2;

    m->m00 = 1.0f - (yy + zz);
    m->m01 = xy + wz;
    m->m02 = xz - wy;
    m->m03 = 0.0f;

    m->m04 = xy - wz;
    m->m05 = 1.0f - (xx + zz);
    m->m06 = yz + wx;
    m->m07 = 0.0f;

    m->m08 = xz + wy;
    m->m09 = yz - wx;
    m->m10 = 1.0f - (xx + yy);
    m->m11 = 0.0f;

    m->m12 = 0.0f;
    m->m13 = 0.0f;
    m->m14 = 0.0f;
    m->m15 = 1.0f;
    return m;
}

/*
================
qtFromMatrixp

Returns the rotation that a matrix does
================
*/
StQuat *qtFromMatrixp(StQuat *q, StMatrix *m)
{
    float trace;

    trace = m->m00 + m->m05 + m->m10;
    if (trace > 0.0f) {
        float root;    // our name
        float s;

        root = sqrtf(trace + 1.0f);
        s = 0.5f / root;
        q->w = root * 0.5f;
        q->x = (m->m06 - m->m09) * s;
        q->y = (m->m08 - m->m02) * s;
        q->z = (m->m01 - m->m04) * s;
    } else {
        int i;

        i = 0;
        if (m->m05 > m->m00) {
            i = 1;
            if (m->m10 > m->m05) {
                i = 2;
            }
        } else if (m->m10 > m->m00) {
            i = 2;
        }

        if (i == 0) {
            float s;

            s = sqrtf(m->m00 - (m->m05 + m->m10) + 1.0f);
            q->x = s * 0.5f;
            if (s != 0.0f) {
                s = 0.5f / s;
            }
            q->w = (m->m06 - m->m09) * s;
            q->y = (m->m01 + m->m04) * s;
            q->z = (m->m02 + m->m08) * s;
        } else if (i == 1) {
            float s;

            s = sqrtf(m->m05 - (m->m10 + m->m00) + 1.0f);
            q->y = s * 0.5f;
            if (s != 0.0f) {
                s = 0.5f / s;
            }
            q->w = (m->m08 - m->m02) * s;
            q->z = (m->m06 + m->m09) * s;
            q->x = (m->m04 + m->m01) * s;
        } else {
            float s;

            s = sqrtf(m->m10 - (m->m00 + m->m05) + 1.0f);
            q->z = s * 0.5f;
            if (s != 0.0f) {
                s = 0.5f / s;
            }
            q->w = (m->m01 - m->m04) * s;
            q->x = (m->m08 + m->m02) * s;
            q->y = (m->m09 + m->m06) * s;
        }
    }
    return q;
}

/*
================
qtFromVectorp

Returns the shortest turn from the direction v1 to the direction v2. Both have to have the length 1.
================
*/
StQuat *qtFromVectorp(StQuat *q, StVector4 *v1, StVector4 *v2)
{
    float cost;
    float tx;
    float ty;
    float tz;
    float dist;
    float ss;

    cost = v1->x * v2->x + v1->y * v2->y + v1->z * v2->z;
    if (cost > 0.99999f) {
        q->x = q->y = q->z = 0.0f;
        q->w = 1.0f;
        return q;
    }

    if (cost < -0.99999f) {
        float len;    // our name

        tx = 0.0f;
        ty = v1->x;
        tz = -v1->y;
        len = sqrtf(ty * ty + tz * tz);
        if (len < 1e-05f) {
            tx = -v1->z;
            ty = 0.0f;
            tz = v1->x;
        }

        dist = 1.0f / sqrtf(tx * tx + (ty + ty) + tz * tz);    // BUG: ty + ty instead of ty * ty
        q->x = tx * dist;
        q->y = ty * dist;
        q->z = tz * dist;
        q->w = 0.0f;
        return q;
    }

    tx = v1->y * v2->z - v1->z * v2->y;
    ty = v1->z * v2->x - v1->x * v2->z;
    tz = v1->x * v2->y - v1->y * v2->x;
    dist = 1.0f / sqrtf(tx * tx + ty * ty + tz * tz);
    ss = dist * sqrtf((1.0f - cost) * 0.5f);
    q->x = tx * ss;
    q->y = ty * ss;
    q->z = tz * ss;
    q->w = sqrtf((cost + 1.0f) * 0.5f);
    return q;
}

/*
================
qtFromEulerp

Returns the turn by three angles in radians: around x first, then y, then z
================
*/
StQuat *qtFromEulerp(StQuat *q, StVector4 *e)
{
    float cx;
    float cy;
    float cz;
    float sx;
    float sy;
    float sz;
    float cycz;
    float sysz;

    cx = cosf(e->x * 0.5f);
    cy = cosf(e->y * 0.5f);
    cz = cosf(e->z * 0.5f);
    sx = sinf(e->x * 0.5f);
    sy = sinf(e->y * 0.5f);
    sz = sinf(e->z * 0.5f);
    cycz = cy * cz;
    sysz = sy * sz;

    q->x = sx * cycz - cx * sysz;
    q->y = cx * sy * cz + sx * cy * sz;
    q->z = cx * cy * sz - sx * sy * cz;
    q->w = cx * cycz + sx * sysz;
    return q;
}

/*
================
qtToEulerp

Returns the angles of a rotation in radians, for qtFromEulerp(). If y stands at 90 degrees, x and z are the same turn, and x gets all of it.
================
*/
StVector4 *qtToEulerp(StVector4 *e, StQuat *q)
{
    float x2;
    float y2;
    float z2;
    float xx;
    float xy;
    float xz;
    float yy;
    float yz;
    float zz;
    float wx;
    float wy;
    float wz;
    float m00;
    float m10;
    float m20;
    float m21;
    float m22;
    float sy;
    float cy;    // our name

    x2 = q->x + q->x;
    y2 = q->y + q->y;
    z2 = q->z + q->z;
    xx = q->x * x2;
    xy = q->x * y2;
    xz = q->x * z2;
    yy = q->y * y2;
    yz = q->y * z2;
    zz = q->z * z2;
    wx = q->w * x2;
    wy = q->w * y2;
    wz = q->w * z2;

    m00 = 1.0f - (yy + zz);
    m10 = xy + wz;
    m20 = xz - wy;
    m21 = yz + wx;
    m22 = 1.0f - (xx + yy);

    sy = -m20;
    cy = sqrtf(1.0f - sy * sy);
    e->y = atan2f(sy, cy);
    e->w = 0.0f;
    if (sy != 1.0f && sy != -1.0f) {
        e->x = atan2f(m21 / cy, m22 / cy);
        e->z = atan2f(m10 / cy, m00 / cy);
    } else {
        float m11;    // our name
        float m12;

        m11 = 1.0f - (xx + zz);
        m12 = yz - wx;
        e->x = atan2f(-m12, m11);
        e->z = atan2f(0.0f, 1.0f);
    }
    return e;
}

/*
================
qtToEulerDegreep

The same in degrees
================
*/
StVector4 *qtToEulerDegreep(StVector4 *e, StQuat *q)
{
    qtToEulerp(e, q);
    e->x = QT_DEGREES(e->x);
    e->y = QT_DEGREES(e->y);
    e->z = QT_DEGREES(e->z);
    return e;
}

/*
================
qtFromAngleAxisp

Meant to return the turn around the axis x, y, z by the angle w. That is right for an axis of the length 1 only.
================
*/
StQuat *qtFromAngleAxisp(StQuat *q, StVector4 *a)
{
    float square;
    float w;
    float dist;

    square = a->x * a->x + a->y * a->y + a->z * a->z;
    w = sinf(a->w * 0.5f);
    if (square > 1e-05f && fabs(w) > 1e-05f) {
        dist = sqrtf(square) * w;    // BUG: times the length of the axis, not divided by it
        q->x = a->x * dist;
        q->y = a->y * dist;
        q->z = a->z * dist;
        q->w = cosf(a->w * 0.5f);
    } else {
        q->x = 0.0f;
        q->y = 0.0f;
        q->z = 0.0f;
        q->w = 1.0f;
    }
    return q;
}

/*
================
qtToAngleAxisp

Meant to return the axis of a rotation and its angle. guess: `s` should be the sine of half the angle; as it is, the axis hasn't got the length 1.
================
*/
StVector4 *qtToAngleAxisp(StVector4 *a, StQuat *q)
{
    float w;
    float s;

    w = acosf(q->w) * 2.0f;
    s = sinf(w);
    if (fabs(s) > 1e-05f) {
        float scale;    // our name

        scale = 1.0f / s;
        a->x = q->x * scale;
        a->y = q->y * scale;
        a->z = q->z * scale;
        a->w = w;
    } else {
        a->x = 0.0f;
        a->y = 0.0f;
        a->z = 0.0f;
        a->w = 0.0f;
    }
    return a;
}

/*
================
qtLerpp

Returns the mixture of two rotations: q1 for t = 0, q2 for t = 1. It hasn't got the length 1.
================
*/
StQuat *qtLerpp(StQuat *a, StQuat *q1, StQuat *q2, float t)
{
    StQuat q3;
    float t0;
    float cosom;

    cosom = q1->x * q2->x + q1->y * q2->y + q1->z * q2->z + q1->w * q2->w;
    t0 = 1.0f - t;
    if (cosom < 0.0f) {
        q3.x = -q2->x;
        q3.y = -q2->y;
        q3.z = -q2->z;
        q3.w = -q2->w;
    } else {
        q3 = *q2;
    }
    a->x = t0 * q1->x + t * q3.x;
    a->y = t0 * q1->y + t * q3.y;
    a->z = t0 * q1->z + t * q3.z;
    a->w = t0 * q1->w + t * q3.w;
    return a;
}

/*
================
qtLerpNormalizep

Returns the mixture of two rotations with the length 1
================
*/
StQuat *qtLerpNormalizep(StQuat *a, StQuat *q1, StQuat *q2, float t)
{
    return qtNormalizep(a, qtLerpp(a, q1, q2, t));
}

/*
================
qtSlerpp

Returns the rotation between two others, evenly over the angle: q1 for t = 0, q2 for t = 1
================
*/
StQuat *qtSlerpp(StQuat *a, StQuat *q1, StQuat *q2, float t)
{
    float omega;
    float cosom;
    float sinom;
    float scale0;
    float scale1;
    StQuat q3;

    cosom = q1->x * q2->x + q1->y * q2->y + q1->z * q2->z + q1->w * q2->w;
    if (cosom < 0.0f) {
        cosom = -cosom;
        q3.x = -q2->x;
        q3.y = -q2->y;
        q3.z = -q2->z;
        q3.w = -q2->w;
    } else {
        q3 = *q2;
    }

    if (1.0f - cosom > 1e-05f) {
        omega = acosf(cosom);
        sinom = 1.0f / sinf(omega);
        scale0 = sinf((1.0f - t) * omega) * sinom;
        scale1 = sinf(t * omega) * sinom;
        a->x = scale0 * q1->x + scale1 * q3.x;
        a->y = scale0 * q1->y + scale1 * q3.y;
        a->z = scale0 * q1->z + scale1 * q3.z;
        a->w = scale0 * q1->w + scale1 * q3.w;
    } else {
        scale0 = 1.0f - t;
        scale1 = t;
        a->x = scale0 * q1->x + scale1 * q3.x;
        a->y = scale0 * q1->y + scale1 * q3.y;
        a->z = scale0 * q1->z + scale1 * q3.z;
        a->w = scale0 * q1->w + scale1 * q3.w;
        qtNormalizep(a, a);
    }
    return a;
}

/*
================
qtLogp

Returns the logarithm of a rotation: its axis times half its angle, and 0 as w
================
*/
StQuat *qtLogp(StQuat *a, StQuat *q)
{
    float angle;
    float sinangle;

    angle = acosf(q->w);
    sinangle = sinf(angle);
    a->w = 0.0f;
    if (fabsf(sinangle) > 1e-05f) {
        float scale;    // our name

        scale = angle / sinangle;
        a->x = q->x * scale;
        a->y = q->y * scale;
        a->z = q->z * scale;
    } else {
        a->x = q->x;
        a->y = q->y;
        a->z = q->z;
    }
    return a;
}

/*
================
qtExpp

Undoes qtLogp()
================
*/
StQuat *qtExpp(StQuat *a, StQuat *q)
{
    float angle;    // our name
    float sinangle;

    angle = sqrtf(q->x * q->x + q->y * q->y + q->z * q->z);
    sinangle = sinf(angle);
    a->w = cosf(angle);
    if (fabsf(angle) > 1e-05f) {
        float scale;    // our name

        scale = sinangle / angle;
        a->x = q->x * scale;
        a->y = q->y * scale;
        a->z = q->z * scale;
    } else {
        a->x = q->x;
        a->y = q->y;
        a->z = q->z;
    }
    return a;
}

/*
================
qtSquadp

Returns a point of the smooth curve between the rotations q0 and q1. s0 and s1 come from qtSquadSubp().
================
*/
StQuat *qtSquadp(StQuat *a, StQuat *q0, StQuat *q1, StQuat *s0, StQuat *s1, float t)
{
    StQuat nq0;
    StQuat nq1;

    qtSlerpp(&nq0, q0, q1, t);
    qtSlerpp(&nq1, s0, s1, t);
    qtSlerpp(a, &nq0, &nq1, 2.0f * t * (1.0f - t));
    return a;
}

/*
================
qtIntermediatep

Returns the helping point of qtSquadp() for the rotation q1, which stands between q0 and q2
================
*/
StQuat *qtIntermediatep(StQuat *a, StQuat *q0, StQuat *q1, StQuat *q2)
{
    StQuat qi;
    StQuat nq0;
    StQuat nq1;
    StQuat eq;

    qtInversep(&qi, q1);
    qtMultiplyp(&nq0, &qi, q0);
    qtMultiplyp(&nq1, &qi, q2);
    qtLogp(&nq0, &nq0);
    qtLogp(&nq1, &nq1);
    eq.x = (nq0.x + nq1.x) * -0.25f;
    eq.y = (nq0.y + nq1.y) * -0.25f;
    eq.z = (nq0.z + nq1.z) * -0.25f;
    eq.w = (nq0.w + nq1.w) * -0.25f;
    qtExpp(&eq, &eq);
    qtMultiplyp(a, q1, &eq);
    return a;
}

/*
================
qtSquadSubp

Works out the helping points sa of qtSquadp() for n rotations. The first and the last are the rotations themselves.
================
*/
void qtSquadSubp(StQuat *sa, StQuat *qa, int n)
{
    int i;

    for (i = 1; i < n - 1; i++) {
        qtIntermediatep(&sa[i], &qa[i - 1], &qa[i], &qa[i + 1]);
    }
    sa[0] = qa[0];
    sa[n - 1] = qa[n - 1];
}

/*
================
qtArcballp

Returns the turn of a ball that fills the window, xw by yw pixels, when the pointer drags it from x0, y0 to x, y. With centerflag the turn begins in the
middle of the window.
================
*/
StQuat *qtArcballp(StQuat *qa, int centerflag, int x0, int y0, int x, int y, int xw, int yw)
{
    float xwidth2;
    float ywidth2;
    float rad;
    float radsq;
    float sx;
    float sy;
    float sr2;
    float nx;
    float ny;
    float nr2;
    StVector4 p;
    StVector4 q;

    xwidth2 = xw * 0.5f;
    ywidth2 = yw * 0.5f;
    if (xwidth2 < ywidth2) {
        rad = xwidth2;
    } else {
        rad = ywidth2;
    }
    radsq = rad * rad;

    if (centerflag == 0) {
        sx = x0 - xwidth2;
        sy = y0 - ywidth2;
    } else {
        sx = 0.0f;
        sy = 0.0f;
    }
    sr2 = sx * sx + sy * sy;
    if (sr2 > radsq) {
        float sr2div;

        sr2div = 1.0f / sqrtf(sr2);
        p.x = sx * sr2div;
        p.y = sy * sr2div;
        p.z = 0.0f;
    } else {
        float raddiv;

        raddiv = 1.0f / rad;
        p.x = sx * raddiv;
        p.y = sy * raddiv;
        p.z = -sqrtf(1.0f - p.x * p.x - p.y * p.y);
    }

    if (centerflag == 0) {
        nx = x - xwidth2;
        ny = y - ywidth2;
    } else {
        nx = x - x0;
        ny = y - y0;
    }
    nr2 = nx * nx + ny * ny;
    if (nr2 > radsq) {
        float nr2div;

        nr2div = 1.0f / sqrtf(nr2);
        q.x = nx * nr2div;
        q.y = ny * nr2div;
        q.z = 0.0f;
    } else {
        float raddiv;

        raddiv = 1.0f / rad;
        q.x = nx * raddiv;
        q.y = ny * raddiv;
        q.z = -sqrtf(1.0f - q.x * q.x - q.y * q.y);
    }
    qtFromVectorp(qa, &p, &q);
    return qa;
}

/*
================
qtArcballDSp

Returns the turn for the place x, y of an analog stick, 0 to 255 each: up to 90 degrees both ways
================
*/
StQuat *qtArcballDSp(StQuat *qa, int x, int y)
{
    StVector4 rot;

    rot.x = QT_RADIANS(y * (180.0f / 256.0f) - 90.0f);
    rot.y = QT_RADIANS((255 - x) * (180.0f / 256.0f) - 90.0f);
    rot.z = 0.0f;
    rot.w = 0.0f;
    qtFromEulerp(qa, &rot);
    return qa;
}
