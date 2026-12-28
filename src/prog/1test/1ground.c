// 1ground.c -- the ground under the cars: a plane

#include "common.h"

StGROUND DEFAULT_GROUND = { { 0.0f }, { 0.0f, -1.0f } };

/*
================
SetDefaultGroundHeight

Sets the height of the plane that every car stands on
================
*/
void SetDefaultGroundHeight(float Height)
{
    DEFAULT_GROUND.Point[1] = Height;
}

/*
================
GetCrossGround

Works out where a line from ls to le goes through the ground, see GetCrossPointSurface2Line()
================
*/
float GetCrossGround(float *xp, float *ls, float *le, StGROUND *Ground)
{
    return GetCrossPointSurface2Line(xp, ls, le, Ground->Point, Ground->Normal);
}

/*
================
GetCrossGroundOffset

The same for a ground that lies higher by Offset
================
*/
float GetCrossGroundOffset(float *xp, float *ls, float *le, StGROUND *Ground, float Offset)
{
    sceVu0FVECTOR nor;

    sceVu0ScaleVector(nor, Ground->Normal, Offset);
    sceVu0AddVector(nor, Ground->Point, nor);
    return GetCrossPointSurface2Line(xp, ls, le, nor, Ground->Normal);
}
