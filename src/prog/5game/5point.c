// 5point.c -- the points for what a car does in the dance

#include "common.h"

static void DancePoint_AddBonus(StDancePoint *dPoint);
static void DancePoint_HopMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus);
static void DancePoint_RotationMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus);
static void DancePoint_SequenceMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus);
static void DancePoint_ETCMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus);
static void DancePoint_TransformMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus);
StDancePointTable dancePointTable_fronthop = {
    1, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_rearhop = {
    1, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_fourwheelhop = {
    1, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_sidetoside = {
    3, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_diagonal = {
    2, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_diagonalR = {
    2, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_frontbackseesaw = {
    2, 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_fronttoback = {
    2, 1, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_bunnyhop = {
    6, 1, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_octopus = {
    8, 1, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_rtw = {
    12, 1, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_dadakko = {
    8, 1, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_transform = {
    1, 3, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_frontdance = {
    1, 3, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_beddance = {
    1, 3, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 1.0f, 1.0f
};
StDancePointTable dancePointTable_dummy = {
    0, 3, { 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.4f, 0.3f, 0.2f, 0.2f }, 0.0f, 0.0f
};
StDancePointTable *dancePoint_menu[] = {
    &dancePointTable_dummy, &dancePointTable_fronthop, &dancePointTable_rearhop, &dancePointTable_fourwheelhop,
    &dancePointTable_fourwheelhop, &dancePointTable_diagonal, &dancePointTable_diagonal,
    &dancePointTable_sidetoside, &dancePointTable_bunnyhop, &dancePointTable_bunnyhop,
    &dancePointTable_fronttoback, &dancePointTable_fronttoback, &dancePointTable_octopus, &dancePointTable_octopus,
    &dancePointTable_frontbackseesaw, &dancePointTable_frontbackseesaw, &dancePointTable_frontbackseesaw,
    &dancePointTable_rtw, &dancePointTable_dadakko, &dancePointTable_transform, &dancePointTable_transform,
    &dancePointTable_transform, &dancePointTable_fronthop, &dancePointTable_fronthop, &dancePointTable_fronthop,
    &dancePointTable_fronthop, &dancePointTable_fronthop, &dancePointTable_fronthop, &dancePointTable_fronthop,
    &dancePointTable_fronthop, &dancePointTable_fronthop, &dancePointTable_fronthop, &dancePointTable_fronthop
};
StDancePoint g_DancePoint[2];

/*
================
DancePoint_AddBonus

The time after a special trick: half as much again of all points
================
*/
static void DancePoint_AddBonus(StDancePoint *dPoint)
{
    int cnt;

    for (cnt = 0; cnt < 4; cnt++) {
        dPoint->hoppoint[cnt] += dPoint->hoppoint[cnt] / 2;
    }
    dPoint->rotation += dPoint->rotation / 2;
    dPoint->ftransform += dPoint->ftransform / 2;
    dPoint->rtransform += dPoint->rtransform / 2;
    dPoint->fspin += dPoint->fspin / 2;
    dPoint->rspin += dPoint->rspin / 2;
}

/*
================
DancePoint_HopMenu_Base

The points for a hop, for each wheel: what the dance step gives, and more the higher the wheel is and the more the car is damaged (`damage[]`, in
tenths). Only a wheel that is all the way up counts with its height for the first part as well.
================
*/
static void DancePoint_HopMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus)
{
    StDancePoint *dPoint;
    float bat;    // our name: the functions below have it. Nothing reads it here
    float dam;
    int point[4];
    int dmindex;
    int btindex;    // our name, too
    int cnt;

    dmindex = pStatus->damage * 100.0f;
    btindex = pStatus->battery * 100.0f;
    cnt = 0;
    dPoint = &g_DancePoint[pStatus->playerID];
    dam = pDPointTbl->damage[dmindex / 10];
    bat = pDPointTbl->battery[btindex / 10];

    for (cnt = 0; cnt < 4; cnt++) {
        point[cnt] = pStatus->tire[cnt] * dam;
    }
    for (cnt = 0; cnt < 4; cnt++) {
        if (pStatus->tire[cnt] < 0.999f) {
            dPoint->hoppoint[cnt] = (int) (float) pDPointTbl->base + point[cnt];
        } else {
            dPoint->hoppoint[cnt] = (int) (pDPointTbl->base * pStatus->tire[cnt]) + point[cnt];
        }
    }
}

/*
================
DancePoint_RotationMenu_Base

The same for a step in which the wheels go up one after the other. The battery counts, too: the emptier, the less.
================
*/
static void DancePoint_RotationMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus)
{
    StDancePoint *dPoint;
    float bat;
    float dam;
    int point[4];
    int dmindex;
    int btindex;

    dmindex = pStatus->damage * 100.0f;
    btindex = pStatus->battery * 100.0f;
    dPoint = &g_DancePoint[pStatus->playerID];
    dam = pDPointTbl->damage[dmindex / 10];
    bat = pDPointTbl->battery[btindex / 10];

    point[1] = pStatus->tire[1] * (dam + bat);
    point[0] = pStatus->tire[0] * (dam + bat);
    point[3] = pStatus->tire[3] * (dam + bat);
    point[2] = pStatus->tire[2] * (dam + bat);

    dPoint->hoppoint[1] = pDPointTbl->base + point[1];
    dPoint->hoppoint[0] = pDPointTbl->base + point[0];
    dPoint->hoppoint[3] = pDPointTbl->base + point[3];
    dPoint->hoppoint[2] = pDPointTbl->base + point[2];
}

/*
================
DancePoint_SequenceMenu_Base

The same as DancePoint_RotationMenu_Base()
================
*/
static void DancePoint_SequenceMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus)
{
    StDancePoint *dPoint;
    float bat;
    float dam;
    int point[4];
    int dmindex;
    int btindex;

    dmindex = pStatus->damage * 100.0f;
    btindex = pStatus->battery * 100.0f;
    dPoint = &g_DancePoint[pStatus->playerID];
    dam = pDPointTbl->damage[dmindex / 10];
    bat = pDPointTbl->battery[btindex / 10];

    point[1] = pStatus->tire[1] * (dam + bat);
    point[0] = pStatus->tire[0] * (dam + bat);
    point[3] = pStatus->tire[3] * (dam + bat);
    point[2] = pStatus->tire[2] * (dam + bat);

    dPoint->hoppoint[1] = pDPointTbl->base + point[1];
    dPoint->hoppoint[0] = pDPointTbl->base + point[0];
    dPoint->hoppoint[3] = pDPointTbl->base + point[3];
    dPoint->hoppoint[2] = pDPointTbl->base + point[2];
}

/*
================
DancePoint_ETCMenu_Base

The same, for the types that have no function of their own
================
*/
static void DancePoint_ETCMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus)
{
    StDancePoint *dPoint;
    float bat;
    float dam;
    int point[4];
    int dmindex;
    int btindex;

    dmindex = pStatus->damage * 100.0f;
    btindex = pStatus->battery * 100.0f;
    dPoint = &g_DancePoint[pStatus->playerID];
    dam = pDPointTbl->damage[dmindex / 10];
    bat = pDPointTbl->battery[btindex / 10];

    point[1] = pStatus->tire[1] * (dam + bat);
    point[0] = pStatus->tire[0] * (dam + bat);
    point[3] = pStatus->tire[3] * (dam + bat);
    point[2] = pStatus->tire[2] * (dam + bat);

    dPoint->hoppoint[1] = pDPointTbl->base + point[1];
    dPoint->hoppoint[0] = pDPointTbl->base + point[0];
    dPoint->hoppoint[3] = pDPointTbl->base + point[3];
    dPoint->hoppoint[2] = pDPointTbl->base + point[2];
}

/*
================
DancePoint_TransformMenu_Base

The points for lifting and turning the front and the rear. `frontTransform` and the others are how many stages and turns there were
================
*/
static void DancePoint_TransformMenu_Base(StDancePointTable *pDPointTbl, StDancePointCarStatus *pStatus)
{
    StDancePoint *dPoint;
    float bat;    // our name: the functions above have it. Nothing reads it here
    float dam;
    int point[4];
    int dmindex;
    int btindex;    // our name, too

    dmindex = pStatus->damage * 100.0f;
    btindex = pStatus->battery * 100.0f;
    dPoint = &g_DancePoint[pStatus->playerID];
    dam = pDPointTbl->damage[dmindex / 10];
    bat = pDPointTbl->battery[btindex / 10];

    point[0] = pStatus->frontTransform * dam;
    point[0] += pStatus->frontTransform;
    point[1] = pStatus->rearTransform * dam;
    point[1] += pStatus->rearTransform;
    point[2] = pStatus->frontSpin * dam;
    point[3] = pStatus->rearSpin * dam;

    dPoint->ftransform = pDPointTbl->base + point[0];
    dPoint->rtransform = pDPointTbl->base + point[1];
    dPoint->fspin = pDPointTbl->base + point[2];
    dPoint->rspin = pDPointTbl->base + point[3];
}

/*
================
CalcDancePoint

The points for what a player's car has done, by the dance step that was asked for. The caller has filled `pStatus` with DancePoint_SetBase() and the
others. Free dance gives none.
================
*/
StDancePoint *CalcDancePoint(StDancePointCarStatus *pStatus)
{
    StDancePointTable *pDPointTbl;
    StDancePoint *dPoint;

    dPoint = &g_DancePoint[pStatus->playerID];
    memset(dPoint, 0, sizeof(StDancePoint));
    if (pStatus->danceMenuID == PERF_DANCEEVENT_FREE) {
        return dPoint;
    }
    pDPointTbl = dancePoint_menu[pStatus->danceMenuID];
    switch (pDPointTbl->type) {
    default:
    case 0:
        DancePoint_HopMenu_Base(pDPointTbl, pStatus);
        break;
    case 1:
        DancePoint_RotationMenu_Base(pDPointTbl, pStatus);
        break;
    case 2:
        DancePoint_SequenceMenu_Base(pDPointTbl, pStatus);
        break;
    case 3:
        DancePoint_TransformMenu_Base(pDPointTbl, pStatus);
        break;
    case 4:
        DancePoint_ETCMenu_Base(pDPointTbl, pStatus);
        break;
    }
    if (BedDance_IsBonus(pStatus->playerID)) {
        DancePoint_AddBonus(dPoint);
    }
    return dPoint;
}

/*
================
DancePoint_Init
================
*/
void DancePoint_Init(void)
{
    memset(&g_DancePoint[0], 0, sizeof(StDancePoint));
    memset(&g_DancePoint[1], 0, sizeof(StDancePoint));
}

/*
================
DancePoint_SetBase

Which player, and which dance step was asked for
================
*/
void DancePoint_SetBase(StDancePointCarStatus *pStatus, int danceMenuID, int playerID)
{
    pStatus->danceMenuID = danceMenuID;
    pStatus->playerID = playerID;
}

/*
================
DancePoint_SetHeight

How high the four wheels were, 0 to 1
================
*/
void DancePoint_SetHeight(StDancePointCarStatus *pStatus, float FL, float FR, float RL, float RR)
{
    pStatus->tire[1] = FL;
    pStatus->tire[0] = FR;
    pStatus->tire[3] = RL;
    pStatus->tire[2] = RR;
}

/*
================
DancePoint_SetTransform
================
*/
void DancePoint_SetTransform(StDancePointCarStatus *pStatus, int ftrans, int rtrans)
{
    pStatus->frontTransform = ftrans;
    pStatus->rearTransform = rtrans;
}

/*
================
DancePoint_SetSpin
================
*/
void DancePoint_SetSpin(StDancePointCarStatus *pStatus, int fspin, int rspin)
{
    pStatus->frontSpin = fspin;
    pStatus->rearSpin = rspin;
}

/*
================
DancePoint_SetDamage

0 to 1
================
*/
void DancePoint_SetDamage(StDancePointCarStatus *pStatus, float damage)
{
    pStatus->damage = damage;
}

/*
================
DancePoint_SetBattery

0 to 1
================
*/
void DancePoint_SetBattery(StDancePointCarStatus *pStatus, float battery)
{
    pStatus->battery = battery;
}
