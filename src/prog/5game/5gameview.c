// 5gameview.c -- the cameras of the dancing game, and the bars that show the state of the cars' parts to a tester

#include "common.h"
#include "baselib/util/mathu.h"

static StQuat DistanceToTarget(StVector4 *myVector, StVector4 *trgVector);
static StVector4 CenterPosition(StVector3 pos1, StVector3 pos2, float value);
static int playerCar_status_view(int xx, int yy, StGamePlayer *pGamePlayer);
static int player_status_view(StGameMaster *pGameMaster);
static float DanceCamera_BirdCameraPath(float p1rate);
static int playerCar_parts_status_view(int xx, int yy, StGamePlayer *pGamePlayer);

static StVector4 initpos = { 0.0f, -200.0f, -1250.0f, 0.0f };
static StVector4 firstpos = { -1120.0f, -264.0f, -666.0f, 0.0f };
static StVector4 viewpos = { 0.0f, 0.0f, 100.0f, 0.0f };
static StVector4 secondpos = { 1120.0f, -264.0f, -666.0f, 0.0f };
static float value = 0.0f;
static float cammove;
static StVector4 cam_mov_speed;
static StCameraSetting *pDanceCameraSetting;

/*
================
DistanceToTarget

Returns the rotation with which a camera at one place looks at another one
================
*/
static StQuat DistanceToTarget(StVector4 *myVector, StVector4 *trgVector)
{
    StVector4 vec;
    StVector4 pos1;
    StVector4 pos2;
    StQuat qrot;
    float ylen;

    memset(&vec, 0, sizeof(vec));
    pos1 = *myVector;
    pos2 = *trgVector;
    ylen = pos2.y - pos1.y;
    pos2.y = 0.0f;
    pos1.y = 0.0f;
    vec.x = atan2f(vecDistance(&pos2, &pos1), ylen);
    vec.y = atan2f(pos2.x - pos1.x, pos2.z - pos1.z);
    vec.z = 0.0f;
    vec.x -= 1.5f;
    qrot = qtFromEuler(vec);
    return qrot;
}

/*
================
CenterPosition

Returns a point between two others: 0.0 is the first of them, 1.0 the second
================
*/
static StVector4 CenterPosition(StVector3 pos1, StVector3 pos2, float value)
{
    StVector4 apos;
    float calc;

    calc = pos2.x - pos1.x;
    apos.x = pos1.x + calc * value;
    calc = pos2.z - pos1.z;
    apos.z = pos1.z + calc * value;
    calc = pos2.y - pos1.y;
    apos.y = pos1.y + calc * value;
    apos.w = 0.0f;
    return apos;
}

static int targetKeyState = 0;
static int nowKeyState = 0;
static float rambda = 0.0f;
static float delta = 0.008f;
static int targetDuelPath = 0;
static int IsMoveCamera = 0;

/*
================
common_camera_view2

Moves the camera along one of the stage's paths, towards its beginning when the first player is ahead and towards its end when the second is, and
looks at the middle between the cars.
Returns 1.
================
*/
int common_camera_view2(StGameMaster *pGameMaster)
{
    StGamePlayer *pPlayer1;
    StGamePlayer *pPlayer2;
    StGameView *pGView;
    StCamera *pGCCamera;
    StVector3 pos;
    StVector4 pos4;
    StQuat qrot2;
    StScnPath_5 *pathLine;
    int _1_pathCenter;
    int lead;    // our name
    float xtemp2;
    float ytemp2;
    float ztemp2;

    pGView = &pGameMaster->gameView;
    pGCCamera = pGView->pTargetCamera;
    pPlayer1 = pGameMaster->gamePlayer[0];
    pPlayer2 = pGameMaster->gamePlayer[1];
    if (targetDuelPath >= 8) {
        targetDuelPath = 7;
    }
    if (targetDuelPath < 0) {
        targetDuelPath = 0;
    }
    pathLine = &pGView->campath[pGView->targetCameraPath];
    if (!IsMoveCamera) {
        lead = (pPlayer2->pts - pPlayer1->pts) / 20;
        _1_pathCenter = GetPointNum(pathLine) / 2;
        if (nowKeyState == targetKeyState) {
            if (nowKeyState < _1_pathCenter + lead) {
                rambda = 0.0f;
            } else {
                rambda = 1.0f;
            }
        }
        targetKeyState = _1_pathCenter + lead;
    }
    if (targetKeyState > GetPointNum(pathLine) - 1) {
        targetKeyState = GetPointNum(pathLine) - 1;
    }
    if (targetKeyState < 0) {
        targetKeyState = 0;
    }
    if (nowKeyState != targetKeyState) {
        IsMoveCamera = 1;
        if (nowKeyState < targetKeyState) {
            rambda += delta;
            if (rambda > 0.99999f) {
                nowKeyState = targetKeyState;
                rambda = 1.0f;
            }
            {
                StVector3 pos1 = GetPointPosition(pathLine, nowKeyState);       // our name
                StVector3 pos2 = GetPointPosition(pathLine, targetKeyState);    // our name

                xtemp2 = (pos2.x - pos1.x) * rambda;
                ytemp2 = (pos2.y - pos1.y) * rambda;
                ztemp2 = (pos2.z - pos1.z) * rambda;
                pos.x = xtemp2 + pos1.x;
                pos.y = ytemp2 + pos1.y;
                pos.z = ztemp2 + pos1.z;
            }
        } else {
            rambda -= delta;
            if (rambda < -0.00001f) {
                rambda = 0.0f;
                nowKeyState = targetKeyState;
            }
            {
                StVector3 pos1 = GetPointPosition(pathLine, nowKeyState);       // our name
                StVector3 pos2 = GetPointPosition(pathLine, targetKeyState);    // our name

                xtemp2 = (pos1.x - pos2.x) * rambda;
                ytemp2 = (pos1.y - pos2.y) * rambda;
                ztemp2 = (pos1.z - pos2.z) * rambda;
                pos.x = xtemp2 + pos2.x;
                pos.y = ytemp2 + pos2.y;
                pos.z = ztemp2 + pos2.z;
            }
        }
    } else {
        pos = GetPointPosition(pathLine, nowKeyState);
        IsMoveCamera = 0;
    }
    pos4.x = pos.x;
    pos4.y = pos.y;
    pos4.z = pos.z;
    pos4.w = 0.0f;
    pGCCamera->pos = pos4;
    viewpos = CenterPosition(pPlayer1->carView.targetCar->obj->pos, pPlayer2->carView.targetCar->obj->pos, 0.5f);
    viewpos.y += -30.0f;
    if (pGView->targetCameraPath == 0) {
        viewpos.z += 100.0f;
    }
    qrot2 = DistanceToTarget(&pGCCamera->pos, &viewpos);
    pGCCamera->rot = qrot2;
    return 1;
}

static int nowPathline = 0;
static int targetPathline = 0;

/*
================
common_camera_view3

Moves the camera along the stage's paths, one after the other, and looks at the middle between the cars. A new path is begun when targetPathline has
been changed and the old one is at its end.
Returns 1.
================
*/
int common_camera_view3(StGameMaster *pGameMaster)
{
    StGameView *pGView;
    StCamera *pGCCamera;
    StVector3 pos;
    StVector4 pos4;
    StQuat qrot2;
    StScnPath_5 *pathLine;
    StGamePlayer *pPlayer1;
    StGamePlayer *pPlayer2;
    float xtemp2;
    float ytemp2;
    float ztemp2;

    pGView = &pGameMaster->gameView;
    pGCCamera = pGView->pTargetCamera;
    pPlayer1 = pGameMaster->gamePlayer[0];
    pPlayer2 = pGameMaster->gamePlayer[1];
    if (targetPathline >= 9) {
        targetPathline = 0;
    }
    if (targetPathline < 0) {
        targetPathline = 8;
    }
    pathLine = &pGView->campath[targetPathline];
    if (nowPathline != targetPathline) {
        if (targetKeyState != nowKeyState) {    // BUG: pos keeps no value when they are the same
            rambda += delta;
            if (rambda > 0.99999f) {
                nowKeyState = targetKeyState;
                targetKeyState++;
                rambda = 0.0f;
                if (nowKeyState > GetPointNum(pathLine) - 2) {
                    nowPathline = targetPathline;
                    targetKeyState = nowKeyState;
                    rambda = 0.0f;
                }
            }
            {
                StVector3 pos1 = GetPointPosition(pathLine, nowKeyState);       // our name
                StVector3 pos2 = GetPointPosition(pathLine, targetKeyState);    // our name

                xtemp2 = (pos2.x - pos1.x) * rambda;
                ytemp2 = (pos2.y - pos1.y) * rambda;
                ztemp2 = (pos2.z - pos1.z) * rambda;
                pos.x = xtemp2 + pos1.x;
                pos.y = ytemp2 + pos1.y;
                pos.z = ztemp2 + pos1.z;
            }
        }
    } else {
        pos = GetPointPosition(pathLine, nowKeyState);
    }
    pos4.x = pos.x;
    pos4.y = pos.y;
    pos4.z = pos.z;
    pos4.w = 0.0f;
    pGCCamera->pos = pos4;
    viewpos = CenterPosition(pPlayer1->carView.targetCar->obj->pos, pPlayer2->carView.targetCar->obj->pos, 0.5f);
    qrot2 = DistanceToTarget(&pGCCamera->pos, &viewpos);
    pGCCamera->rot = qrot2;
    return 1;
}

/*
================
common_effect_view

Does nothing. Returns 1.
================
*/
int common_effect_view(StGameMaster *pGameMaster)
{
    return 1;
}

/*
================
playerCar_status_view

Shows a tester how high a car's front and rear are lifted: a row of four and one of five boxes, and a mark on each. The end that the tester works on
is brighter.
================
*/
static int playerCar_status_view(int xx, int yy, StGamePlayer *pGamePlayer)
{
    StCarView *pCarView;
    int xpos;
    int cnt;
    int upSign;
    int downSign;

    upSign = 64;
    downSign = 64;
    pCarView = &pGamePlayer->carView;
    if (pGamePlayer->IsDebugSwitch[pGamePlayer->position]) {
        if (pGamePlayer->position == 0) {
            upSign = 128;
        } else {
            downSign = 128;
        }
    }
    if (!pGamePlayer->IsViewDebug[0]) {
        return 1;
    }
    for (cnt = 0; cnt < 4; cnt++) {
        Sprite_initEz(&pCarView->pSprFrontValue[cnt], -1, -1, 2);
        Sprite_setRGBA(&pCarView->pSprFrontValue[cnt], upSign, 96, 96, 64);
        Sprite_setRect(&pCarView->pSprFrontValue[cnt], xx + cnt * 50, 66, 50, 12);
        Sprite_setZ(&pCarView->pSprFrontValue[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprFrontValue[cnt]);
    }
    xpos = xx + pGamePlayer->value[0] / (float) pGamePlayer->parts_stage[0] * 200.0f;
    Sprite_initEz(pCarView->pSprFrontMark, -1, -1, 1);
    Sprite_setRGBA(pCarView->pSprFrontMark, 128, 128, 128, 64);
    Sprite_setRect(pCarView->pSprFrontMark, xpos, 65, 4, 16);
    Sprite_setZ(pCarView->pSprFrontMark, 0x1FFFC17);
    Sprite_entryZSort(pCarView->pSprFrontMark);

    for (cnt = 0; cnt < 5; cnt++) {
        Sprite_initEz(&pCarView->pSprRearValue[cnt], -1, -1, 2);
        Sprite_setRGBA(&pCarView->pSprRearValue[cnt], downSign, 96, 96, 64);
        Sprite_setRect(&pCarView->pSprRearValue[cnt], xx + cnt * 50, 76, 50, 12);
        Sprite_setZ(&pCarView->pSprRearValue[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprRearValue[cnt]);
    }
    xpos = xx + pGamePlayer->value[1] / (float) pGamePlayer->parts_stage[1] * 250.0f;
    Sprite_initEz(pCarView->pSprRearMark, -1, -1, 1);
    Sprite_setRGBA(pCarView->pSprRearMark, 128, 128, 128, 64);
    Sprite_setRect(pCarView->pSprRearMark, xpos, 75, 4, 16);
    Sprite_setZ(pCarView->pSprRearMark, 0x1FFFC17);
    Sprite_entryZSort(pCarView->pSprRearMark);
    return 1;
}

/*
================
player_status_view

Shows a tester the state of both cars, the first on the left. Returns 1.
================
*/
static int player_status_view(StGameMaster *pGameMaster)
{
    StGamePlayer *pGamePlayer;
    int cnt = 0;
    int xx = -240;

    for (cnt = 0; cnt < 2; cnt++) {
        pGamePlayer = pGameMaster->gamePlayer[cnt];
        if (cnt != 0) {
            xx = 20;
        }
        playerCar_status_view(xx, 0, pGamePlayer);
        playerCar_parts_status_view(xx, 0, pGamePlayer);
    }
    return 1;
}

/*
================
playerCar_parts_status_view

Shows a tester four bars for each moving part of a car, how far it is, its power, its damage and its load, and above them whether it is switched on.
Returns 1.
================
*/
static int playerCar_parts_status_view(int xx, int yy, StGamePlayer *pGamePlayer)
{
    int cnt = 0;
    int hh = 50;      // our name
    int ypos = 25;    // our name
    StCarView *pCarView;

    pCarView = &pGamePlayer->carView;
    if (!pGamePlayer->IsViewDebug[0]) {
        return 1;
    }
    for (cnt = 0; cnt < pGamePlayer->carView.max_anim; cnt++) {
        int color[3] = { 128, 16, 16 };
        int Height;
        int xpos = xx + cnt * 13;    // our name

        Sprite_initEz(&pCarView->pSprPartsVBar[cnt], -1, -1, 2);
        Height = pGamePlayer->action_lvalue[cnt] * -50.0f;
        Sprite_setRGBA(&pCarView->pSprPartsVBar[cnt], 16, 16, 128, 64);
        Sprite_setRect(&pCarView->pSprPartsVBar[cnt], xpos, ypos, 4, Height);
        Sprite_setZ(&pCarView->pSprPartsVBar[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprPartsVBar[cnt]);

        Sprite_initEz(&pCarView->pSprPartsPBar[cnt], -1, -1, 2);
        Height = pGamePlayer->action_lpower[cnt] * -50.0f;
        Sprite_setRGBA(&pCarView->pSprPartsPBar[cnt], 16, 128, 16, 64);
        Sprite_setRect(&pCarView->pSprPartsPBar[cnt], xpos + 5, ypos, 4, Height);
        Sprite_setZ(&pCarView->pSprPartsPBar[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprPartsPBar[cnt]);

        Sprite_initEz(&pCarView->pSprPartsDamageBar[cnt], -1, -1, 2);
        Height = pGamePlayer->action_damage[cnt] * -50.0f;
        if (pGamePlayer->action_damage[cnt] != 1.0f) {
            Sprite_setRGBA(&pCarView->pSprPartsDamageBar[cnt], 128, 64, 64, 64);
        } else {
            Sprite_setRGBA(&pCarView->pSprPartsDamageBar[cnt], 0, 0, 0, 64);
        }
        Sprite_setRect(&pCarView->pSprPartsDamageBar[cnt], xpos, ypos + 36, 4, Height);
        Sprite_setZ(&pCarView->pSprPartsDamageBar[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprPartsDamageBar[cnt]);

        Sprite_initEz(&pCarView->pSprPartsOverLoadBar[cnt], -1, -1, 2);
        Height = -hh * pGamePlayer->action_overload[cnt];
        Sprite_setRGBA(&pCarView->pSprPartsOverLoadBar[cnt], 128, 128, 16, 64);
        Sprite_setRect(&pCarView->pSprPartsOverLoadBar[cnt], xpos + 5, ypos + 36, 4, Height);
        Sprite_setZ(&pCarView->pSprPartsOverLoadBar[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprPartsOverLoadBar[cnt]);

        Sprite_initEz(&pCarView->pSprSwitchMark[cnt], -1, -1, 2);
        if (pGamePlayer->action_switch[cnt] & 0x01) {
            color[0] = 16;
            color[1] = 128;
            color[2] = 16;
            if (pGamePlayer->action_switch[cnt] & 0x02) {
                color[0] = 16;
                color[1] = 16;
                color[2] = 128;
            }
        }
        Sprite_setRGBA(&pCarView->pSprSwitchMark[cnt], color[0], color[1], color[2], 64);
        Sprite_setRect(&pCarView->pSprSwitchMark[cnt], xpos, 30, 12, 6);
        Sprite_setZ(&pCarView->pSprSwitchMark[cnt], 0x1FFFC17);
        Sprite_entryZSort(&pCarView->pSprSwitchMark[cnt]);
    }
    return 1;
}

/*
================
common_camera_view

Moves the camera to the left when the first player is ahead and to the right when the second is, slowly at first and faster and faster. It looks at
the last point that the other cameras worked out.
Returns 1.
================
*/
int common_camera_view(StGameMaster *pGameMaster)
{
    StGamePlayer *pPlayer1;
    StGamePlayer *pPlayer2;
    StCamera *pGCCamera;
    StVector4 pos;
    float xtemp;
    float ytemp;
    float ztemp;
    float target;
    StQuat qrot2;

    pGCCamera = pGameMaster->gameView.pTargetCamera;
    pPlayer1 = pGameMaster->gamePlayer[0];
    pPlayer2 = pGameMaster->gamePlayer[1];
    qrot2 = DistanceToTarget(&pGCCamera->pos, &viewpos);
    target = (pPlayer2->pts - pPlayer1->pts) / 10 * 0.25f;
    if (target > 1.0f) {
        target = 1.0f;
    } else if (target < -1.0f) {
        target = -1.0f;
    }
    if (value < target) {
        cammove += 0.0001f;
        value += cammove;
        if (value > target) {
            value = target;
            cammove = 0.0f;
        }
    } else if (value > target) {
        cammove -= 0.0001f;
        value += cammove;
        if (value < target) {
            value = target;
            cammove = 0.0f;
        }
    }
    if (value < 0.0f) {
        xtemp = (initpos.x - firstpos.x) * fabsf(value);
        ytemp = (initpos.y - firstpos.y) * fabsf(value);
        ztemp = (initpos.z - firstpos.z) * fabsf(value);
        pos.x = initpos.x - xtemp;
        pos.y = initpos.y - ytemp;
        pos.z = initpos.z - ztemp;
    } else {
        xtemp = (initpos.x - secondpos.x) * fabsf(value);
        ytemp = (initpos.y - secondpos.y) * fabsf(value);
        ztemp = (initpos.z - secondpos.z) * fabsf(value);
        pos.x = initpos.x - xtemp;
        pos.y = initpos.y - ytemp;
        pos.z = initpos.z - ztemp;
    }
    pGCCamera->rot = qrot2;
    pGCCamera->pos = pos;
    return 1;
}

/*
================
common_status_view

Shows a tester the state of the cars. Returns 1.
================
*/
int common_status_view(StGameMaster *pGameMaster)
{
    player_status_view(pGameMaster);
    return 1;
}

/*
================
DanceCamera_move_pos

Moves a place a fiftieth of the way towards another one. `tmp` isn't used.
================
*/
void DanceCamera_move_pos(StVector4 *pos, StVector4 *toPos, StVector4 *tmp)
{
    StVector4 sub;

    sceVu0SubVector(&sub.x, &toPos->x, &pos->x);
    sceVu0ScaleVector(&sub.x, &sub.x, 0.02f);
    sceVu0AddVector(&pos->x, &pos->x, &sub.x);
}

/*
================
DanceCameraInit

Sets the camera's speed to 0
================
*/
void DanceCameraInit(void)
{
    memset(&cam_mov_speed, 0, sizeof(cam_mov_speed));
}

static StVector4 upv = { 0.0f, 1.0f, 0.0f, 1.0f };

/*
================
DanceCamera_camera_head2pos

Turns the camera to a point that is yoff below and zoff behind the middle between the two cars. The other parameters aren't used.
================
*/
void DanceCamera_camera_head2pos(int tire_p1, int tire_p2, float rate1p, float yoff, float zoff)
{
    StVector4 target;

    sceVu0InterVector(&target.x, &tSG_Car.obj->pos.x, &tSG_Car2.obj->pos.x, 0.5f);
    target.y += yoff;
    target.z += zoff;
    cameraToTarget(&pDefaultGC->camera, pDefaultGC->camera.pos, target, upv);
}

static StCameraSetting frontType1 = { -255.0f, 300.0f, 1000.0f };

static StCameraSetting frontType2 = { -355.0f, 200.0f, 1000.0f };

static StCameraSetting frontType3 = { -255.0f, 400.0f, 1200.0f };

static StCameraSetting frontType4 = { -355.0f, 200.0f, 1000.0f };

static StCameraSetting frontType5 = { -355.0f, 300.0f, 1000.0f };

static StCameraSetting rearType1 = { -255.0f, 300.0f, 1000.0f };

static StCameraSetting rearType2 = { -355.0f, 200.0f, 1000.0f };

static StCameraSetting rearType3 = { -255.0f, 400.0f, 1200.0f };

static StCameraSetting rearType4 = { -355.0f, 200.0f, 1000.0f };

static StCameraSetting rearType5 = { -355.0f, 300.0f, 1000.0f };

static StCameraSetting *cameraSetting[] = {
    &frontType1, &frontType2, &frontType3, &frontType4, &frontType5, &rearType1, &rearType2, &rearType3,
    &rearType4, &rearType5, &frontType1, &frontType1, &frontType1, &frontType1, &frontType1
};

static int DanceCamera_FrontMode[] = {
    DANCE_CAMERA_FRONT_TYPE1, DANCE_CAMERA_FRONT_TYPE2, DANCE_CAMERA_FRONT_TYPE3, DANCE_CAMERA_FRONT_TYPE4, DANCE_CAMERA_FRONT_TYPE5
};

static int DanceCamera_RearMode[] = {
    DANCE_CAMERA_REAR_TYPE1, DANCE_CAMERA_REAR_TYPE2, DANCE_CAMERA_REAR_TYPE3, DANCE_CAMERA_REAR_TYPE4, DANCE_CAMERA_REAR_TYPE5
};

/*
================
DanceCamera_SelectSet

Draws one of the camera's settings for a dance step whose path is `mode`: for path 1 one of those for the rear, for 0 and 2 one of those for the
front, for all others the third of those for the front.
Nothing reads the setting.
================
*/
void DanceCamera_SelectSet(int mode)
{
    int target;
    int tableNo;

    tableNo = DANCE_CAMERA_FRONT_TYPE3;
    target = RndGen() & 4;    // BUG: 0 or 4, never one of the three between them
    if (target > 4) {
        EmergencyCall("DanceCamera_SelectSet", "5game/5gameview.c", 1446);
    }
    switch (mode) {
    case 1:
        tableNo = DanceCamera_RearMode[target];
        break;
    case 0:
    case 2:
        tableNo = DanceCamera_FrontMode[target];
        break;
    }
    pDanceCameraSetting = cameraSetting[tableNo];
}

/*
================
DanceCamera_RelseaseSet

Forgets the camera's setting again
================
*/
void DanceCamera_RelseaseSet(void)
{
    pDanceCameraSetting = NULL;
}

/*
================
DanceCamera_BirdCameraPath

Moves the camera for the transform steps, which looks from high above. Returns the angle of view.
================
*/
static float DanceCamera_BirdCameraPath(float p1rate)
{
    StVector4 pos;
    float rate;
    float rr;
    float yoff;
    float zoff;

    rate = fabsf(p1rate - 0.5f);
    yoff = 0.0f;
    zoff = 0.0f;
    rr = (p1rate - 0.5f) * 2.5f + PI;
    pos.y = -145.0f + rate * 50.0f;
    pos.x = sinf(rr) * 1000.0f;
    pos.z = cosf(rr) * 1000.0f;
    zoff += rate * 300.0f;
    yoff -= rate * 150.0f + 150.0f;
    DanceCamera_move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_speed);
    DanceCamera_camera_head2pos(0, 0, p1rate, yoff, zoff);
    return 0.7f - rate * 0.15f;
}

/*
================
DanceCamera

Moves the camera around the two cars. p1rate says who is ahead, 0.0 to 1.0, and mode is the path of the dance step (`camPathNo`).
The camera glides to its place, and so does its angle of view.
================
*/
void DanceCamera(int mode, float p1rate)
{
    StVector4 pos;
    float rate;
    float rr;
    float tempRate;
    float va;

    rate = fabsf(p1rate - 0.5f);
    tempRate = p1rate;
    if (tempRate > 0.82f) {
        tempRate = 0.82f;
    }
    if (tempRate < 0.18f) {
        tempRate = 0.18f;
    }
    switch (mode) {
    default:
    case 6:
        rr = (tempRate - 0.5f) * 2.5f + PI;
        pos.y = -135.0f + rate * 100.0f;
        pos.x = sinf(rr) * 1000.0f;
        pos.z = cosf(rr) * 1000.0f;
        DanceCamera_move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_speed);
        DanceCamera_camera_head2pos(0, 0, tempRate, -30.0f + rate * 190.0f, rate * 60.0f + 0.0f);
        va = 0.63f - rate * 0.06f;
        break;
    case 0:
        rr = (tempRate - 0.5f) * 2.5f + PI;
        pos.y = -135.0f + rate * 100.0f;
        pos.x = sinf(rr) * 1000.0f;
        pos.z = cosf(rr) * 1000.0f;
        DanceCamera_move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_speed);
        DanceCamera_camera_head2pos(0, 0, p1rate, -90.0f + rate * 100.0f, rate * 60.0f + 0.0f);
        va = 0.78f - rate * 0.06f;
        break;
    case 1:
        rr = (tempRate - 0.5f) * 2.5f + PI;
        pos.y = -135.0f + rate * 100.0f;
        pos.x = sinf(rr) * 1000.0f;
        pos.z = cosf(rr) * 1000.0f;
        DanceCamera_move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_speed);
        DanceCamera_camera_head2pos(0, 0, p1rate, -110.0f + rate * 100.0f, rate * 60.0f + 0.0f);
        va = 0.63f - rate * 0.06f;
        break;
    case 2:
        rr = (tempRate - 0.5f) * 2.5f + PI;
        pos.y = -135.0f + rate * 100.0f;
        pos.x = sinf(rr) * 1000.0f;
        pos.z = cosf(rr) * 1000.0f;
        DanceCamera_move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_speed);
        DanceCamera_camera_head2pos(0, 0, p1rate, -110.0f + rate * 100.0f, rate * 60.0f + 0.0f);
        va = 0.8f - rate * 0.06f;
        break;
    case 3:
    case 9:
        rr = -(tempRate * PI - PI / 2.0f);
        pos.y = -135.0f + rate * 100.0f;
        pos.x = sinf(rr) * 1000.0f;
        pos.z = cosf(rr) * 1000.0f;
        DanceCamera_move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_speed);
        DanceCamera_camera_head2pos(2, 2, tempRate, -140.0f + rate * 160.0f, 180.0f - rate * 140.0f);
        va = 0.8f - rate * 0.6f;
        break;
    case 4:
    case 5:
    case 7:
    case 8:
        va = DanceCamera_BirdCameraPath(tempRate);
        break;
    }
    pDefaultGC->camera.viewangle += (va - pDefaultGC->camera.viewangle) * 0.03f;
}
