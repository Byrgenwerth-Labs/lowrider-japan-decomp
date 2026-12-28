// 5utils.c -- 

#include "common.h"

/*
================
RegardCountIntGroup

Returns how many pairs among `num` numbers are equal
================
*/
int RegardCountIntGroup(int *group, unsigned int num)
{
    int regardCount = 0;
    int refcnt;
    int cnt = 0;

    for (cnt = 0; cnt < num - 1; cnt++) {
        for (refcnt = cnt + 1; refcnt < num; refcnt++) {
            if (group[cnt] == group[refcnt]) {
                regardCount++;
            }
        }
    }
    return regardCount;
}

/*
================
MaxIntGroup

Returns the index of the largest of `num` numbers, the first one if several are equal
================
*/
int MaxIntGroup(int *group, unsigned int num)
{
    int maxTarget = 0;
    int cnt;

    for (cnt = 1; cnt < num; cnt++) {
        if (group[maxTarget] < group[cnt]) {
            maxTarget = cnt;
        }
    }
    return maxTarget;
}

/*
================
MinIntGroup

Returns the index of the smallest of `num` numbers, the first one if several are equal
================
*/
int MinIntGroup(int *group, unsigned int num)
{
    int minTarget = 0;
    int cnt;

    for (cnt = 1; cnt < num; cnt++) {
        if (group[cnt] < group[minTarget]) {
            minTarget = cnt;
        }
    }
    return minTarget;
}

/*
================
MaxFloatGroup

Returns the index of the largest of `num` numbers, the first one if several are equal
================
*/
int MaxFloatGroup(float *group, unsigned int num)
{
    int maxTarget = 0;
    int cnt;

    for (cnt = 1; cnt < num; cnt++) {
        if (group[maxTarget] < group[cnt]) {
            maxTarget = cnt;
        }
    }
    return maxTarget;
}

/*
================
MinFloatGroup

Returns the index of the smallest of `num` numbers, the first one if several are equal
================
*/
int MinFloatGroup(float *group, unsigned int num)
{
    int minTarget = 0;
    int cnt;

    for (cnt = 1; cnt < num; cnt++) {
        if (group[cnt] < group[minTarget]) {
            minTarget = cnt;
        }
    }
    return minTarget;
}

/*
================
EmergencyCall

For mistakes that must not happen: goes on when the circle button is down, and ends the program when select is.
The text, the file and the line that the caller gives aren't shown.
================
*/
void EmergencyCall(char *string, char *filename, int num)
{
    FlushCache(WRITEBACK_DCACHE);
    // BUG: nothing reads the pad in this loop, so without one of the buttons the game stops for ever
    while (1) {
        if (pad1 & SCE_PADRright) {
            break;
        }
        if (pad1 & SCE_PADselect) {
            abort();
        }
    }
}

/*
================
CentiToInch
================
*/
float CentiToInch(float in_centi)
{
    return in_centi / 2.54f;
}

/*
================
Vector2AngleAllowable

The angle of a direction, as Vector2Angle() gives it. A part that is smaller than its limit counts as 0.
================
*/
float Vector2AngleAllowable(float pitch, float roll, float pitchAllow, float rollAllow)
{
    float pitchRevice = pitch;
    float rollRevice = roll;

    if (pitch > -pitchAllow && pitch < pitchAllow) {
        pitchRevice = 0.0f;
    }
    if (roll > -rollAllow && roll < rollAllow) {
        rollRevice = 0.0f;
    }
    return atan2f(pitchRevice, rollRevice);
}

/*
================
Vector2Angle

The angle of a direction: 0 to the right (`roll`), PI / 2 downwards (`pitch`)
================
*/
float Vector2Angle(float pitch, float roll)
{
    return atan2f(pitch, roll);
}

static char angle_domain_string[][16] = {
    "wait",
    "up",
    "up-right",
    "right",
    "down-right",
    "down",
    "down-left",
    "left",
    "up-left"
};

/*
================
AngleDomainString

The name of one of the eight directions of a stick (_ANGLE_DOMAIN_UP ...)
================
*/
char *AngleDomainString(int angleDomain)
{
    return angle_domain_string[angleDomain];
}

/*
================
AngleDomain

Returns into which of the eight directions (_ANGLE_DOMAIN_UP ...) an angle of Vector2Angle() points. Each of them is 45 degrees wide.
================
*/
int AngleDomain(float angle)
{
    int ret = _ANGLE_DOMAIN_UP;

    if (angle > -PI / 2.0f - PI / 8.0f && angle < -PI / 2.0f + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_DOWN;
    } else if (angle > PI / 2.0f - PI / 8.0f && angle < PI / 2.0f + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_UP;
    } else if (angle > -PI / 8.0f && angle < PI / 8.0f) {
        ret = _ANGLE_DOMAIN_RIGHT;
    } else if (angle > -PI / 4.0f - PI / 8.0f && angle < -PI / 4.0f + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_DOWNRIGHT;
    } else if (angle > PI / 4.0f - PI / 8.0f && angle < PI / 4.0f + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_UPRIGHT;
    } else if (angle > -PI * 3.0f / 4.0f - PI / 8.0f && angle < -PI * 3.0f / 4.0f + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_DOWNLEFT;
    } else if (angle > PI * 3.0f / 4.0f - PI / 8.0f && angle < PI * 3.0f / 4.0f + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_UPLEFT;
    } else if (angle < PI + PI / 8.0f) {
        ret = _ANGLE_DOMAIN_LEFT;
    }
    return ret;
}

/*
================
RndGen

A random number from 0 to RAND_MAX
================
*/
int RndGen(void)
{
    return rand();
}
