// quaternion.h -- rotations as quaternions. The original has these inline functions in this header; their names are ours, and so are the macros

#ifndef QUATERNION_H
#define QUATERNION_H

// Between radians and degrees. The numbers are 180 / PI and PI / 180; worked out from the PI that the rest of the game uses, both would come out one bit
// different.
#define QT_DEGREES(angle) ((angle) * 57.29578f)
#define QT_RADIANS(angle) ((angle) * 0.017453293f)

// A turn around one axis by an angle in radians
#define QT_ROT_X(angle) ((StQuat) { sinf((angle) * 0.5f), 0.0f, 0.0f, cosf((angle) * 0.5f) })
#define QT_ROT_Y(angle) ((StQuat) { 0.0f, sinf((angle) * 0.5f), 0.0f, cosf((angle) * 0.5f) })
#define QT_ROT_Z(angle) ((StQuat) { 0.0f, 0.0f, sinf((angle) * 0.5f), cosf((angle) * 0.5f) })

/*
================
qtRotateX

The rotation q with a turn around the x axis before it, by an angle in radians
================
*/
static inline StQuat qtRotateX(StQuat q, float angle)    // our name
{
    return qtMultiply(q, QT_ROT_X(angle));
}

/*
================
qtRotateY

The same around the y axis
================
*/
static inline StQuat qtRotateY(StQuat q, float angle)    // our name
{
    return qtMultiply(q, QT_ROT_Y(angle));
}

/*
================
qtFromXYZ

The three turns one after the other: around x first, then y, then z.
================
*/
static inline StQuat qtFromXYZ(float rx, float ry, float rz)    // our name
{
    return qtMultiply(QT_ROT_Z(rz), qtMultiply(QT_ROT_Y(ry), QT_ROT_X(rx)));
}

/*
================
qtFromYXZ

The three turns one after the other: around y first, then x, then z.
================
*/
static inline StQuat qtFromYXZ(float rx, float ry, float rz)    // our name
{
    return qtMultiply(QT_ROT_Z(rz), qtMultiply(QT_ROT_X(rx), QT_ROT_Y(ry)));
}

/*
================
qtRotateVector

The vector turned by the rotation. Its w is lost.
================
*/
static inline StVector4 qtRotateVector(StQuat q, StVector4 v)    // our name
{
    StQuat r = qtMultiply(q, qtMultiply((StQuat) { v.x, v.y, v.z, 0.0f }, qtConjugate(q)));    // our name

    return (StVector4) { r.x, r.y, r.z, 0.0f };
}

#endif
