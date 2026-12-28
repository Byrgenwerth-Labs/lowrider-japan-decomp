// 1coli.c -- whether a point lies inside a square or a triangle

#include "common.h"

/*
================
IsPointInsideSquareXZ

Returns whether a point lies inside a square, both seen from above. For each side it asks whether the point and the middle of the square lie on the
same side of the line.
================
*/
int IsPointInsideSquareXZ(sceVu0FVECTOR *Square, float *Point)
{
    static int NUM[4][2] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 } };
    float cx;
    float cz;
    float px;
    float pz;
    int ii;

    cx = (Square[0][0] + Square[1][0] + Square[2][0] + Square[3][0]) * 0.25f;
    cz = (Square[0][2] + Square[1][2] + Square[2][2] + Square[3][2]) * 0.25f;
    px = Point[0];
    pz = Point[2];

    for (ii = 0; ii < 4; ii++) {
        int aa;
        int bb;
        float x1;
        float z1;
        float x2;
        float z2;

        aa = NUM[ii][0];
        bb = NUM[ii][1];
        x1 = Square[aa][0];
        z1 = Square[aa][2];
        x2 = Square[bb][0];
        z2 = Square[bb][2];
        if (x2 - x1 == 0.0f) {
            if (cx < x1) {
                if (x1 < px) {
                    return 0;
                }
            } else {
                if (px < x1) {
                    return 0;
                }
            }
        } else {
            float dd;
            float bb;

            dd = (z2 - z1) / (x2 - x1);
            bb = z1 - x1 * dd;
            if (cz <= cx * dd + bb) {
                if (px * dd + bb < pz) {
                    return 0;
                }
            } else {
                if (pz < px * dd + bb) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/*
================
Is2dPointInsideSquare

The same for points with two numbers. Nothing in the game calls it.
================
*/
int Is2dPointInsideSquare(float (*Square)[2], float *Point)
{
    static int NUM[4][2] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 } };
    float cx;
    float cy;
    float px;
    float py;
    int ii;

    cx = (Square[0][0] + Square[1][0] + Square[2][0] + Square[3][0]) * 0.25f;
    cy = (Square[0][1] + Square[1][1] + Square[2][1] + Square[3][1]) * 0.25f;
    px = Point[0];
    py = Point[1];

    for (ii = 0; ii < 4; ii++) {
        int aa;
        int bb;
        float x1;
        float y1;
        float x2;
        float y2;

        aa = NUM[ii][0];
        bb = NUM[ii][1];
        x1 = Square[aa][0];
        y1 = Square[aa][1];
        x2 = Square[bb][0];
        y2 = Square[bb][1];
        if (x2 - x1 == 0.0f) {
            if (cx < x1) {
                if (x1 < px) {
                    return 0;
                }
            } else {
                if (px < x1) {
                    return 0;
                }
            }
        } else {
            float dd;
            float bb;

            dd = (y2 - y1) / (x2 - x1);
            bb = y1 - x1 * dd;
            if (cy <= cx * dd + bb) {
                if (px * dd + bb < py) {
                    return 0;
                }
            } else {
                if (py < px * dd + bb) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/*
================
Is2dPointInsideTriangle

The same for a triangle, but it mixes up the numbers of the corners. Nothing in the game calls it.
================
*/
int Is2dPointInsideTriangle(float (*Triangle)[2], float *Point)
{
    static int NUM[3][2] = { { 0, 1 }, { 1, 2 }, { 2, 0 } };
    float cx;
    float cy;
    float px;
    float py;
    int ii;

    // BUG: a triangle has three corners, so 1.0f / 3.0f was meant
    cx = (Triangle[0][0] + Triangle[1][0] + Triangle[2][0]) * 0.25f;
    cy = (Triangle[0][1] + Triangle[1][1] + Triangle[2][1]) * 0.25f;
    px = Point[0];
    py = Point[1];

    for (ii = 0; ii < 3; ii++) {
        int aa;
        int bb;
        float x1;
        float y1;    // our name
        float x2;
        float y2;    // our name

        aa = NUM[ii][0];
        bb = NUM[ii][1];
        // BUG: y1 was to be [aa][1], and x2 [bb][0]
        x1 = Triangle[aa][0];
        y1 = Triangle[aa][0];
        x2 = Triangle[bb][1];
        y2 = Triangle[bb][1];
        if (x2 - x1 == 0.0f) {
            if (px > x1 && cx > x1) {
                continue;
            }
            if (px < x1 && cx < x1) {
                continue;
            }
            break;
        } else {
            float dd;
            float bb;

            dd = (y2 - y1) / (x2 - x1);
            bb = y1 - dd * x1;
            if (cy <= dd * cx + bb) {
                if (py <= dd * px + bb) {
                    continue;
                }
                break;
            } else {
                if (dd * px + bb <= py) {
                    continue;
                }
                break;
            }
        }
    }
    return ii == 3;
}
