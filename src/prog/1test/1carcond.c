// 1carcond.c -- counts what a car does: jumps, hops of its front, rear and sides, and going back and forth between two of them
//
// A hop counts when it goes at least KiteiRate as high as the one before it; one below NgRate begins the count anew. Flag has the ones that were
// counted in this cycle: 0x01 the front, 0x02 the rear, 0x04 a jump with all four wheels, 0x08 a side, 0x10 front and rear in turn, 0x20 the sides
// in turn.

#include "common.h"

static void ExDebug(StCAROBJ *Car);
static void GetSpeedOfTireBottomToGround(StCAROBJ *Car);
static void GetSpeedOfMountToGround(StCAROBJ *Car);
static void CalcurateHeight(StCAROBJ *Car);
static void ResetHeight(StCAROBJ *Car, float KiteiRate, float NgRate);
static void CheckHeight(StCAROBJ *Car);
static void ResetFront(StCAROBJ *Car, float KiteiRate, float NgRate);
static void CheckFront(StCAROBJ *Car);
static void ResetRear(StCAROBJ *Car, float KiteiRate, float NgRate);
static void CheckRear(StCAROBJ *Car);
static void ResetRight(StCAROBJ *Car, float KiteiRate, float NgRate);
static void CheckRight(StCAROBJ *Car);
static void ResetLeft(StCAROBJ *Car, float KiteiRate, float NgRate);
static void CheckLeft(StCAROBJ *Car);
static void CheckFrontBack(StCAROBJ *Car);
static void CheckSide2Side(StCAROBJ *Car);
static void CheckTotalTrick(StCAROBJ *Car);

/*
================
ExDebug

Nothing is left in it
================
*/
static void ExDebug(StCAROBJ *Car)
{
}

/*
================
GetSpeedOfTireBottomToGround

How fast each tyre moves away from the ground, in km/h
================
*/
static void GetSpeedOfTireBottomToGround(StCAROBJ *Car)
{
    float dd = Car->MC2KMH;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        float len = Car->SUS[ii].TireToGroundLen;            // our name

        Car->COND.TireToGroundSpeed[ii] = (len - Car->COND.BeforTireToGroundLen[ii]) * dd;
        Car->COND.BeforTireToGroundLen[ii] = len;
    }
}

/*
================
GetSpeedOfMountToGround

How fast each spring grows longer, in km/h
================
*/
static void GetSpeedOfMountToGround(StCAROBJ *Car)
{
    float dd = Car->MC2KMH;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        float len = Car->SUS[ii].MountToTireLen;            // our name

        Car->COND.MountToGroundSpeed[ii] = (len - Car->COND.BeforMountToTireLen[ii]) * dd;
        Car->COND.BeforMountToTireLen[ii] = len;
    }
}

/*
================
CalcurateHeight

The height of the car and its turning points. The y axis points down: MinHeight is the highest point of a jump, MaxHeight the lowest.
================
*/
static void CalcurateHeight(StCAROBJ *Car)
{
    float old = Car->COND.BodyHeight;
    float now = Car->POS.ModelPosition[1];
    float dd = now - old;

    if (Car->COND.DirHeight > 0) {
        if (dd < 0.0f) {
            Car->COND.MaxHeight = old;
            Car->COND.DirHeight = -1;
        }
    } else {
        if (dd > 0.0f) {
            Car->COND.MinHeight = old;
            Car->COND.DirHeight = 1;
        }
    }
    Car->COND.BodyHeight = now;
}

/*
================
ResetHeight

Begins to count the jumps
================
*/
static void ResetHeight(StCAROBJ *Car, float KiteiRate, float NgRate)
{
    Car->COND.CheckHeight = Car->POS.ModelPosition[1];
    Car->COND.KiteiHeightRate = KiteiRate;
    Car->COND.NgHeightRate = NgRate;
    Car->COND.CountHeight = 0;
}

/*
================
CheckHeight

Counts the jumps with all four wheels in the air. A hop of the front, the rear or a side ends the count.
================
*/
static void CheckHeight(StCAROBJ *Car)
{
    float min = Car->COND.MinHeight;
    float max = Car->COND.MaxHeight;
    float chk = Car->COND.CheckHeight;
    float haba = chk - max;

    Car->COND.CheckHeight = min;
    if (max - min < 0.05 || Car->COND.CountFront > 0 || Car->COND.CountRear > 0 || Car->COND.CountRight > 0 || Car->COND.CountLeft > 0) {
        Car->COND.CountHeight = 0;
    } else if (min != chk) {
        if (min < max + haba * Car->COND.KiteiHeightRate) {
            if (!Car->NSecchi) {
                Car->COND.CountHeight++;
                Car->COND.Flag |= 0x04;
            } else {
                Car->COND.CountHeight = 0;
            }
        } else if (min > max + haba * Car->COND.NgHeightRate) {
            Car->COND.CountHeight = 0;
        }
    }
}

/*
================
ResetFront

Begins to count the hops of the front
================
*/
static void ResetFront(StCAROBJ *Car, float KiteiRate, float NgRate)
{
    Car->COND.CheckFront = Car->ANGLE.MinPitch;
    Car->COND.KiteiFrontRate = KiteiRate;
    Car->COND.NgFrontRate = NgRate;
    Car->COND.CountFront = 0;
}

/*
================
CheckFront

Counts the hops of the front, with both front wheels more than 5 cm above the ground
================
*/
static void CheckFront(StCAROBJ *Car)
{
    float min = Car->ANGLE.MinPitch;
    float max = Car->ANGLE.MaxPitch;
    float chk = Car->COND.CheckFront;
    float haba = chk - max;

    Car->COND.CheckFront = min;
    if (fabsf(min - max) < 5.0 * M_PI / 180.0) {
        Car->COND.CountFront = 0;
    } else if (min != chk) {
        if (min < max + haba * Car->COND.KiteiFrontRate) {
            if (Car->SUS[0].TireToGroundLen > 0.05 && Car->SUS[1].TireToGroundLen > 0.05) {
                Car->COND.CountFront++;
                Car->COND.Flag |= 0x01;
            } else {
                Car->COND.CountFront = 0;
            }
        } else if (min > max + haba * Car->COND.NgFrontRate) {
            Car->COND.CountFront = 0;
        }
    }
}

/*
================
ResetRear

Begins to count the hops of the rear. It takes the wrong end of the swing, so the first hop counts whatever its size.
================
*/
static void ResetRear(StCAROBJ *Car, float KiteiRate, float NgRate)
{
    Car->COND.CheckRear = Car->ANGLE.MinPitch;
    Car->COND.KiteiRearRate = KiteiRate;
    Car->COND.NgRearRate = NgRate;
    Car->COND.CountRear = 0;
}

/*
================
CheckRear

Counts the hops of the rear, with both rear wheels more than 5 cm above the ground
================
*/
static void CheckRear(StCAROBJ *Car)
{
    float min = Car->ANGLE.MinPitch;
    float max = Car->ANGLE.MaxPitch;
    float chk = Car->COND.CheckRear;
    float haba = chk - min;

    Car->COND.CheckRear = max;
    if (fabsf(min - max) < 5.0 * M_PI / 180.0) {
        Car->COND.CountRear = 0;
    } else if (max != chk) {
        if (max > min + haba * Car->COND.KiteiRearRate) {
            if (Car->SUS[2].TireToGroundLen > 0.05 && Car->SUS[3].TireToGroundLen > 0.05) {
                Car->COND.CountRear++;
                Car->COND.Flag |= 0x02;
            } else {
                Car->COND.CountRear = 0;
            }
        } else if (max < min + haba * Car->COND.NgRearRate) {
            Car->COND.CountRear = 0;
        }
    }
}

/*
================
ResetRight

Begins to count the hops of the right side. It takes the wrong end of the swing, so the first hop counts whatever its size.
================
*/
static void ResetRight(StCAROBJ *Car, float KiteiRate, float NgRate)
{
    Car->COND.CheckRight = Car->ANGLE.MaxRoll;
    Car->COND.KiteiRightRate = KiteiRate;
    Car->COND.NgRightRate = NgRate;
    Car->COND.CountRight = 0;
}

/*
================
CheckRight

Counts the hops of the right side, with both right wheels more than 5 cm above the ground
================
*/
static void CheckRight(StCAROBJ *Car)
{
    float min = Car->ANGLE.MinRoll;
    float max = Car->ANGLE.MaxRoll;
    float chk = Car->COND.CheckRight;
    float haba = chk - max;

    Car->COND.CheckRight = min;
    if (fabsf(min - max) < 5.0 * M_PI / 180.0) {
        Car->COND.CountRight = 0;
    } else if (min != chk) {
        if (min < max + haba * Car->COND.KiteiRightRate) {
            if (Car->SUS[0].TireToGroundLen > 0.05 && Car->SUS[2].TireToGroundLen > 0.05) {
                Car->COND.CountRight++;
                Car->COND.Flag |= 0x08;
            } else {
                Car->COND.CountRight = 0;
            }
        } else if (min > max + haba * Car->COND.NgRightRate) {
            Car->COND.CountRight = 0;
        }
    }
}

/*
================
ResetLeft

Begins to count the hops of the left side
================
*/
static void ResetLeft(StCAROBJ *Car, float KiteiRate, float NgRate)
{
    Car->COND.CheckLeft = Car->ANGLE.MaxRoll;
    Car->COND.KiteiLeftRate = KiteiRate;
    Car->COND.NgLeftRate = NgRate;
    Car->COND.CountLeft = 0;
}

/*
================
CheckLeft

Counts the hops of the left side, with both left wheels more than 5 cm above the ground
================
*/
static void CheckLeft(StCAROBJ *Car)
{
    float min = Car->ANGLE.MinRoll;
    float max = Car->ANGLE.MaxRoll;
    float chk = Car->COND.CheckLeft;
    float haba = chk - min;

    Car->COND.CheckLeft = max;
    if (fabsf(min - max) < 5.0 * M_PI / 180.0) {
        Car->COND.CountLeft = 0;
    } else if (max != chk) {
        if (max > min + haba * Car->COND.KiteiLeftRate) {
            if (Car->SUS[1].TireToGroundLen > 0.05 && Car->SUS[3].TireToGroundLen > 0.05) {
                Car->COND.CountLeft++;
                Car->COND.Flag |= 0x08;    // BUG: that is the bit of the right side
            } else {
                Car->COND.CountLeft = 0;
            }
        } else if (max < min + haba * Car->COND.NgLeftRate) {
            Car->COND.CountLeft = 0;
        }
    }
}

/*
================
CheckFrontBack

Counts the hops of the front and the rear in turn
================
*/
static void CheckFrontBack(StCAROBJ *Car)
{
    int flag = Car->COND.Flag;

    if (Car->COND.CountFront > 0 && Car->COND.CountRear > 0) {
        if (((flag & 0x01) && Car->COND.CountRear >= Car->COND.CountFront) || ((flag & 0x02) && Car->COND.CountFront >= Car->COND.CountRear)) {
            Car->COND.Flag = flag | 0x10;
            Car->COND.CountFrontBack++;
        }
    } else {
        Car->COND.CountFrontBack = 0;
    }
}

/*
================
CheckSide2Side

Counts the hops of the two sides in turn
================
*/
static void CheckSide2Side(StCAROBJ *Car)
{
    int flag = Car->COND.Flag;

    if (Car->COND.CountRight > 0 && Car->COND.CountLeft > 0) {
        if (((flag & 0x08) && Car->COND.CountLeft >= Car->COND.CountRight) || ((flag & 0x08) && Car->COND.CountRight >= Car->COND.CountLeft)) {
            Car->COND.Flag = flag | 0x20;
            Car->COND.CountSide2Side++;
        }
    } else {
        Car->COND.CountSide2Side = 0;
    }
}

/*
================
CheckTotalTrick

The trick of this cycle, CAR_TRICK_FLONT and so on, or 0. A side is only looked at while front and rear are being counted in turn, and the left one is never told from
the right one.
================
*/
static void CheckTotalTrick(StCAROBJ *Car)
{
    int flag = Car->COND.Flag;
    int trick = 0;

    if (flag & 0x04) {
        trick = CAR_TRICK_HEIGHT;
    } else if (flag & 0x10) {
        trick = CAR_TRICK_FLONTBACK;
    } else if (flag & 0x20) {
        trick = CAR_TRICK_SIDE2SIDE;
    } else if (!Car->COND.CountFrontBack) {
        if (flag & 0x01) {
            trick = CAR_TRICK_FLONT;
        } else if (flag & 0x02) {
            trick = CAR_TRICK_REAR;
        }
    } else if (!Car->COND.CountSide2Side) {
        if (flag & 0x08) {
            trick = CAR_TRICK_RIGHT;
        } else if (flag & 0x08) {    // BUG: the same bit again, so never reached. CheckLeft() sets it for the left side, too
            trick = CAR_TRICK_LEFT;    // guess: the only trick that nothing else uses. Any value gives the same code
        }
    }
    Car->COND.TrickNum = trick;
}

/*
================
ResetHeightCountOfCarobj
================
*/
void ResetHeightCountOfCarobj(void *Car, float KiteiRate, float NgRate)
{
    ResetHeight(Car, KiteiRate, NgRate);
}

/*
================
ResetFrontCountOfCarobj
================
*/
void ResetFrontCountOfCarobj(void *Car, float KiteiRate, float NgRate)
{
    ResetFront(Car, KiteiRate, NgRate);
}

/*
================
ResetRearCountOfCarobj
================
*/
void ResetRearCountOfCarobj(void *Car, float KiteiRate, float NgRate)
{
    ResetRear(Car, KiteiRate, NgRate);
}

/*
================
ResetRightCountOfCarobj
================
*/
void ResetRightCountOfCarobj(void *Car, float KiteiRate, float NgRate)
{
    ResetRight(Car, KiteiRate, NgRate);
}

/*
================
ResetLeftCountOfCarobj
================
*/
void ResetLeftCountOfCarobj(void *Car, float KiteiRate, float NgRate)
{
    ResetLeft(Car, KiteiRate, NgRate);
}

/*
================
SetCollectAngleTiming

Sets FreeAngleColectTimer
================
*/
void SetCollectAngleTiming(void *Car, int Time)
{
    ((StCAROBJ *) Car)->COND.FreeAngleColectTimer = Time;
}

/*
================
ExCarCond

Counts for this cycle
================
*/
void ExCarCond(void *Car)
{
    ((StCAROBJ *) Car)->COND.Flag = 0;
    GetSpeedOfTireBottomToGround(Car);
    GetSpeedOfMountToGround(Car);
    CalcurateHeight(Car);
    CheckFront(Car);
    CheckRear(Car);
    CheckRight(Car);
    CheckLeft(Car);
    CheckHeight(Car);
    CheckFrontBack(Car);
    CheckSide2Side(Car);
    CheckTotalTrick(Car);
    ExDebug(Car);
}

/*
================
InitCarCond
================
*/
void InitCarCond(void *Car)
{
    SetCollectAngleTiming(Car, 1);
    ResetHeight(Car, 1.0f, 0.8f);
    ResetFront(Car, 0.7f, 0.4f);
    ResetRear(Car, 0.7f, 0.4f);
    ResetRight(Car, 0.7f, 0.4f);
    ResetLeft(Car, 0.7f, 0.4f);
}
