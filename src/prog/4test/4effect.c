// 4effect.c -- values that move to a goal by themselves: a place on the screen, a number, and a number that goes back and forth. Nothing in the game
// uses them.

#include "common.h"

/*
================
setObjMove

A place that moves in a straight line from (xx, yy) to (exx, eyy), by 10 in each frame. `speed` isn't used. NULL when there is no memory.
================
*/
StOBJMOVE *setObjMove(int xx, int yy, int exx, int eyy, int speed)
{
    StOBJMOVE *eve;
    float len;    // our name

    eve = (StOBJMOVE *) Event_request(sizeof(StOBJMOVE), Ev_objMove, 0x8000);
    if (!eve) {
        return NULL;
    }
    eve->xx = xx;
    eve->yy = yy;
    eve->exx = exx;
    eve->eyy = eyy;
    len = sqrt(pow(exx - xx, 2.0) + pow(eyy - yy, 2.0));
    eve->xxsp = (exx - xx) / len * 10.0f;
    eve->yysp = (eyy - yy) / len * 10.0f;
    return eve;
}

/*
================
Ev_objMove

The last step is as long as the way that is left. The event ends one step before the goal.
================
*/
void Ev_objMove(StOBJMOVE *obj)
{
    obj->xx += obj->xxsp;
    obj->yy += obj->yysp;
    if (abs((int) (obj->exx - obj->xx)) < abs((int) obj->xxsp)) {
        obj->xxsp = obj->exx - obj->xx;
    }
    if (abs((int) (obj->eyy - obj->yy)) < abs((int) obj->yysp)) {
        obj->yysp = obj->eyy - obj->yy;
    }
    if (obj->xx + obj->xxsp == obj->exx && obj->yy + obj->yysp == obj->eyy) {
        obj->eve.flag = 0;
    }
}

/*
================
value_count

A number, `now_val`, that goes from `org_val` to `com_val` by `add_val` in each frame and stays there. NULL when there is no memory.
================
*/
StEvValue_Count *value_count(float org_val, float com_val, float add_val)
{
    StEvValue_Count *eve;

    eve = (StEvValue_Count *) Event_request(sizeof(StEvValue_Count), Ev_value_count, 0x8000);
    if (eve) {
        eve->org_val = eve->now_val = org_val;
        eve->com_val = com_val;
        if (org_val == com_val) {
            eve->add_val = 0.0f;
        }
        eve->add_val = add_val;
        if (com_val < org_val) {
            eve->add_val = -add_val;
        }
    }
    return eve;
}

/*
================
Ev_value_count
================
*/
void Ev_value_count(StEvValue_Count *value)
{
    int val;
    int val2;

    if (value->now_val != value->com_val) {
        val = (int) (value->com_val - value->now_val);
        val2 = (int) value->add_val;
        if (abs(val) < abs(val2)) {
            value->add_val = value->com_val - value->now_val;
        }
        value->now_val += value->add_val;
    }
}

/*
================
value_blinkElim

A number, `now_val`, that goes back and forth between two values by `blink` in each frame. NULL when there is no memory.
================
*/
StEvValue_Count *value_blinkElim(float first_val, float end_val, float blink)
{
    StEvValue_Count *eve;

    eve = (StEvValue_Count *) Event_request(sizeof(StEvValue_Count), Ev_value_blinkElim, 0x8000);
    if (eve) {
        eve->org_val = eve->now_val = first_val;
        eve->com_val = end_val;
        if (first_val == end_val) {
            eve->add_val = 0.0f;
        }
        eve->add_val = blink;
        if (end_val < first_val) {
            eve->add_val = -blink;
        }
    }
    return eve;
}

/*
================
Ev_value_blinkElim

At the goal the two values change places
================
*/
void Ev_value_blinkElim(StEvValue_Count *value)
{
    int tmp;

    tmp = (int) value->com_val;
    if (abs((int) (value->now_val - value->com_val)) < abs((int) value->add_val)) {
        value->add_val = value->com_val - value->now_val;
    }
    value->now_val += value->add_val;
    if (value->now_val == value->com_val) {
        value->com_val = value->org_val;
        value->org_val = (float) tmp;
        value->add_val = -value->add_val;
    }
}
