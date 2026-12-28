// 5carctl.c -- what a car has done in the dance: hops and steps by the wheels, their points; the battery, the damage and the passengers

#include "common.h"

static float IsTouchWheelGround_DanceMenuLimitHeight(int playerID, int targetTire);
static int CheckCarAction_DiagonalHop_Inner(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_DiagonalHop(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_SideHop(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_FrontBack_Inner(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_Rotation(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_FreeStyle_Inner(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_Random(int playerID, StSG *pSg, int touch, int change);
static int CheckCarAction_ReqAudience(void);
static void CheckCarAction_PushHistory(void);
static void GameCarCtrl_CalcInspecter(int playerID, int pad);
static void GameCar_Ctrl_InventBattery(void);
static void GameCar_Ctrl_RestoreBattery(void);
static void GameCar_Ctrl_InventDamage(void);
static void GameCar_Ctrl_RestoreDamage(void);
static int s_touch = 0;
static int s_change = 0;
static int carctl_debug_flag = 0;
list *Car1StateHistory;
int Car1StateHistoryNum;
list *Car2StateHistory;
int Car2StateHistoryNum;
list *Car1ActionHistory;
int Car1ActionHistoryNum;
list *Car2ActionHistory;
int Car2ActionHistoryNum;
list *Car1CommandHistory;
int Car1CommandHistoryNum;
list *Car2CommandHistory;
int Car2CommandHistoryNum;
static StCarAward carAward[2];
static list *pStateHistory;
static list *pActionHistory;
list *Car1RotationHistory;
int Car1RotationHistoryNum;
list *Car2RotationHistory;
int Car2RotationHistoryNum;
static list *pRotationHistory;
static float Change1P[4];
static float Change2P[4];
static int rotOld[2];
static int randOld[2];
static int audience_timer1;
static int audience_timer2;
static StOMORI p1_omori[2];
static StOMORI p2_omori[2];
StCarBattery s_carBattery[2];
StCarDamage s_carDamage[2];
StInspecter s_inspecter[2];

/*
================
CheckCarAction_DefiniteHop

The points for a hop, for each wheel by how high it was (`pChange`)
================
*/
int CheckCarAction_DefiniteHop(int playerID, StDancePointCarStatus *carStatus, StDancePoint *dPoint, float *pChange)
{
    StDancePoint *tempPoint;

    DancePoint_SetBase(carStatus, tDanceCtrl.play_mode, playerID);
    DancePoint_SetHeight(carStatus, pChange[1] * 10.0f, pChange[0] * 10.0f, pChange[3] * 10.0f, pChange[2] * 10.0f);
    DancePoint_SetDamage(carStatus, GameCarCtrl_GetDamageRate(playerID));
    DancePoint_SetBattery(carStatus, GameCarCtrl_GetBatteryRate(playerID));
    tempPoint = CalcDancePoint(carStatus);
    dPoint->hoppoint[1] = tempPoint->hoppoint[1];
    dPoint->hoppoint[0] = tempPoint->hoppoint[0];
    dPoint->hoppoint[3] = tempPoint->hoppoint[3];
    dPoint->hoppoint[2] = tempPoint->hoppoint[2];
    return 1;
}

/*
================
CheckCarAction_DefiniteRotation

The same for a step in which the wheels go up one after the other
================
*/
int CheckCarAction_DefiniteRotation(int playerID, StDancePointCarStatus *carStatus, StDancePoint *dPoint, float *pChange)
{
    StDancePoint *tempPoint;

    DancePoint_SetBase(carStatus, tDanceCtrl.play_mode, playerID);
    DancePoint_SetHeight(carStatus, pChange[1] * 10.0f, pChange[0] * 10.0f, pChange[3] * 10.0f, pChange[2] * 10.0f);
    DancePoint_SetDamage(carStatus, GameCarCtrl_GetDamageRate(playerID));
    DancePoint_SetBattery(carStatus, GameCarCtrl_GetBatteryRate(playerID));
    tempPoint = CalcDancePoint(carStatus);
    dPoint->hoppoint[1] = tempPoint->hoppoint[1];
    dPoint->hoppoint[0] = tempPoint->hoppoint[0];
    dPoint->hoppoint[3] = tempPoint->hoppoint[3];
    dPoint->hoppoint[2] = tempPoint->hoppoint[2];
    return 1;
}

/*
================
CheckCarAction_DefiniteFreeStyle

The same for free style: twice as many
================
*/
int CheckCarAction_DefiniteFreeStyle(int playerID, StDancePointCarStatus *carStatus, StDancePoint *dPoint, float *pChange)
{
    StDancePoint *tempPoint;

    DancePoint_SetBase(carStatus, tDanceCtrl.play_mode, playerID);
    DancePoint_SetHeight(carStatus, pChange[1] * 10.0f, pChange[0] * 10.0f, pChange[3] * 10.0f, pChange[2] * 10.0f);
    DancePoint_SetDamage(carStatus, GameCarCtrl_GetDamageRate(playerID));
    DancePoint_SetBattery(carStatus, GameCarCtrl_GetBatteryRate(playerID));
    tempPoint = CalcDancePoint(carStatus);
    dPoint->hoppoint[1] = tempPoint->hoppoint[1] * 2;
    dPoint->hoppoint[0] = tempPoint->hoppoint[0] * 2;
    dPoint->hoppoint[3] = tempPoint->hoppoint[3] * 2;
    dPoint->hoppoint[2] = tempPoint->hoppoint[2] * 2;
    return 1;
}

/*
================
CarCtrl_SetDebug
================
*/
int CarCtrl_SetDebug(int flag)
{
    carctl_debug_flag = flag;
    return 1;
}

/*
================
CarCtrl_GetDebug
================
*/
int CarCtrl_GetDebug(void)
{
    return carctl_debug_flag;
}

/*
================
IsTouchWheelGround_DanceMenuLimitHeight

How far above the ground a wheel still counts as down. In the front hop and in the seesaw that begins at the front it is more for the rear wheels.
================
*/
static float IsTouchWheelGround_DanceMenuLimitHeight(int playerID, int targetTire)
{
    float ret = 0.09f;

    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONTHOP) {
        if (targetTire == 2 || targetTire == 3) {
            ret = 0.5f;
        }
    } else if (tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONTBACKSEESAW) {
        if (targetTire == 2 || targetTire == 3) {
            ret = 0.5f;
        }
    }
    return ret;
}

static int DownCheck1[4] = { 0 };

static int DownCheck2[4] = { 0 };

/*
================
IsTouchWheelToGround

Which wheels are on the ground, a bit for each. For those the hop is over (`DownCheck1`, `DownCheck2`).
================
*/
int IsTouchWheelToGround(int playerID, StCAROBJ *pCarObj)
{
    int *pCheck;
    float limit_height;
    int ret = 0;
    int cnt;

    pCheck = DownCheck1;
    if (playerID == 1) {
        pCheck = DownCheck2;
    }
    for (cnt = 0; cnt < 4; cnt++) {
        if (pCarObj->SUS[cnt].IsSECCHI) {
            ret |= 1 << cnt;
            pCheck[cnt] = 0;
        }
        limit_height = IsTouchWheelGround_DanceMenuLimitHeight(playerID, cnt);
        if (GetTireBottom2GroundLength(pCarObj, cnt) < limit_height) {
            ret |= 1 << cnt;
            pCheck[cnt] = 0;
        }
    }
    return ret;
}

/*
================
ChangeWheelHeight

How high a wheel is in this hop
================
*/
float ChangeWheelHeight(int playerID, int tire_pos)
{
    float change;

    change = Change1P[tire_pos];
    if (playerID == 1) {
        change = Change2P[tire_pos];
    }
    return change;
}

/*
================
IsChangeWheelHeight

Which wheels are at the top of their hop and begin to come down, a bit for each. `touch` are those on the ground
================
*/
int IsChangeWheelHeight(int playerID, int touch, StCAROBJ *pCarObj)
{
    int tire = 0;
    float *Change;
    int cnt;

    Change = Change1P;
    if (playerID == 1) {
        Change = Change2P;
    }
    for (cnt = 0; cnt < 4; cnt++) {
        if (touch >> cnt & 1) {
            Change[cnt] = 0.0f;
        } else {
            if (cnt == 0 || cnt == 1) {
                if (GetTireBottom2GroundLength(pCarObj, cnt) < Change[cnt]) {
                    tire |= 1 << cnt;
                } else {
                    Change[cnt] = GetTireBottom2GroundLength(pCarObj, cnt);
                }
            } else {
                if (GetTireBottom2GroundLength(pCarObj, cnt) < Change[cnt]) {
                    tire |= 1 << cnt;
                } else {
                    Change[cnt] = GetTireBottom2GroundLength(pCarObj, cnt);
                }
            }
        }
    }
    return tire;
}

/*
================
CheckCarAction_FrontHop

Whether the front has hopped while the rear stood: both front wheels are up, one of them begins to come down, and it is the first time in this hop.
When the last two hops were one of the front and one of the rear, it is a seesaw. The hop goes into the player's list.
================
*/
int CheckCarAction_FrontHop(int playerID, StSG *pSg, int touch, int change)
{
    int listNumber;
    int *pData;
    int target;
    int *pCheck;
    int hit = 0;
    int Action;
    int rearCount;
    int frontCount;
    int IsFrontBack;

    pCheck = DownCheck1;
    if (playerID == 1) {
        pCheck = DownCheck2;
    }
    if (!(touch & 0x03) && (touch & 0x0C)) {
        if (pCheck[1] == 1 && pCheck[0] == 1) {
            return 0;
        }
        if (!(change & 0x03)) {
            return 0;
        }
        pCheck[1] = pCheck[0] = 1;
        hit = 1;
    }
    if (hit != 1) {
        return 0;
    }

    IsFrontBack = 0;
    listNumber = listLength(pActionHistory);
    frontCount = 0;
    rearCount = 0;
    for (target = listNumber - 2; target < listNumber; target++) {
        if (target < 0) {
            break;
        }
        Action = *(int *) listItemAt(pActionHistory, target);
        if (Action == PERF_DANCEEVENT_FRONTHOP) {
            frontCount++;
            CarCtrl_GetDebug();
        } else if (Action == PERF_DANCEEVENT_REARHOP) {
            rearCount++;
            CarCtrl_GetDebug();
        } else if (Action == PERF_DANCEEVENT_FRONTBACKSEESAW) {
            frontCount++;
            CarCtrl_GetDebug();
        }
    }
    if (frontCount == 1 && rearCount == 1) {
        IsFrontBack = 1;
    }
    if (IsFrontBack) {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_FRONTBACKSEESAW;
    } else {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_FRONTHOP;
    }
    Action = *pData;
    return Action;
}

/*
================
CheckCarAction_RearHop

The same for the rear
================
*/
int CheckCarAction_RearHop(int playerID, StSG *pSg, int touch, int change)
{
    int hit = 0;
    int listNumber;
    int target;
    int *pCheck;
    int *pData;
    int rearCount;
    int frontCount;
    int IsBackFront;

    pCheck = DownCheck1;
    if (playerID == 1) {
        pCheck = DownCheck2;
    }
    if (!(touch & 0x0C) && (touch & 0x03)) {
        if (pCheck[3] == 1 && pCheck[2] == 1) {
            return 0;
        }
        if (!(change & 0x0C)) {
            return 0;
        }
        pCheck[3] = pCheck[2] = 1;
        hit = 1;
    }
    if (hit != 1) {
        return 0;
    }

    IsBackFront = 0;
    listNumber = listLength(pActionHistory);
    frontCount = 0;
    rearCount = 0;
    for (target = listNumber - 2; target < listNumber; target++) {
        if (target < 0) {
            break;
        }
        pData = listItemAt(pActionHistory, target);
        if (*pData == PERF_DANCEEVENT_FRONTHOP) {
            frontCount++;
            CarCtrl_GetDebug();
        } else if (*pData == PERF_DANCEEVENT_BACKFRONTSEESAW) {
            rearCount++;
            CarCtrl_GetDebug();
        } else if (*pData == PERF_DANCEEVENT_REARHOP) {
            rearCount++;
            CarCtrl_GetDebug();
        }
    }
    if (frontCount == 1 && rearCount == 1) {
        IsBackFront = 1;
    }
    if (IsBackFront) {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_BACKFRONTSEESAW;
    } else {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_REARHOP;
    }
    return *pData;
}

/*
================
CheckCarAction_DiagonalHop_Inner
================
*/
static int CheckCarAction_DiagonalHop_Inner(int playerID, StSG *pSg, int touch, int change)
{
    int ret;    // our name

    ret = CheckCarAction_RearHop(playerID, pSg, touch, change);
    if (ret) {
        return PERF_DANCEEVENT_REARHOP;
    }
    ret = CheckCarAction_FrontHop(playerID, pSg, touch, change);
    if (ret) {
        return PERF_DANCEEVENT_FRONTHOP;
    }
    return 0;
}

/*
================
CheckCarAction_DiagonalHop

In the two diagonal steps: whether the front or the rear has hopped
================
*/
static int CheckCarAction_DiagonalHop(int playerID, StSG *pSg, int touch, int change)
{
    int actionResult;
    int ret = 0;

    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_DIAGONAL || tDanceCtrl.play_mode == PERF_DANCEEVENT_DIAGONAL2) {
        actionResult = CheckCarAction_DiagonalHop_Inner(playerID, pSg, touch, change);
        switch (actionResult) {
        case PERF_DANCEEVENT_FRONTHOP:
            ret = 1;
            break;
        case PERF_DANCEEVENT_REARHOP:
            ret = 1;
            break;
        }
    }
    return ret;
}

/*
================
CheckCarAction_FrontBack_Inner

Whether the front or the rear has hopped, and whether both have done so in the last three hops: then it is a seesaw
================
*/
static int CheckCarAction_FrontBack_Inner(int playerID, StSG *pSg, int touch, int change)
{
    int ret;
    int rearCount;
    int frontCount;
    int IsFrontBack = 0;
    int listNumber;
    int target;
    int *pItem;    // our name

    if (CheckCarAction_RearHop(playerID, pSg, touch, change)) {
        ret = PERF_DANCEEVENT_REARHOP;
    } else if (CheckCarAction_FrontHop(playerID, pSg, touch, change)) {
        ret = PERF_DANCEEVENT_FRONTHOP;
    } else {
        ret = 0;
    }
    if (!ret) {
        return 0;
    }

    listNumber = listLength(pActionHistory);
    frontCount = 0;
    rearCount = 0;
    for (target = listNumber - 3; target < listNumber; target++) {
        if (target < 0) {
            break;
        }
        pItem = listItemAt(pActionHistory, target);
        if (*pItem == PERF_DANCEEVENT_FRONTHOP) {
            frontCount++;
        } else if (*pItem == PERF_DANCEEVENT_REARHOP) {
            rearCount++;
        } else if (*pItem == PERF_DANCEEVENT_FRONTBACKSEESAW) {
            frontCount++;
            rearCount++;
        }
    }
    if (frontCount > 0 && rearCount > 0) {
        IsFrontBack = 1;
    }
    if (IsFrontBack == 1) {
        *(int *) listInsertAt(pActionHistory, listNumber, sizeof(int)) = PERF_DANCEEVENT_FRONTBACKSEESAW;
        return PERF_DANCEEVENT_FRONTBACKSEESAW;
    }
    if (ret == PERF_DANCEEVENT_REARHOP) {
        *(int *) listInsertAt(pActionHistory, listNumber, sizeof(int)) = PERF_DANCEEVENT_REARHOP;
    } else if (ret == PERF_DANCEEVENT_FRONTHOP) {
        *(int *) listInsertAt(pActionHistory, listNumber, sizeof(int)) = PERF_DANCEEVENT_FRONTHOP;
    }
    return ret;
}

/*
================
CheckCarAction_Frontback

The same, but only in the two steps that ask for it
================
*/
int CheckCarAction_Frontback(int playerID, StSG *pSg, int touch, int change)
{
    int isCheck = 0;

    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONTBACKSEESAW) {
        isCheck = 1;
    }
    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONT_TO) {
        isCheck = 1;
    }
    if (!isCheck) {
        return 0;
    }
    return CheckCarAction_FrontBack_Inner(playerID, pSg, touch, change);
}

/*
================
CheckCarAction_Rotation

Whether the car leans round in a circle: takes the direction in which it leans, one of eight, and writes down each new one.
When the last eight went on in the direction of the step, seven times at least, it counts.
================
*/
static int CheckCarAction_Rotation(int playerID, StSG *pSg, int touch, int change)
{
    int ret = 0;
    int listNumber;
    int *pData;
    int histData = -1;
    int target;
    float angle;
    int angleDomain;
    int startHistory = -1;
    int rotCount;

    angle = Vector2Angle(GetPitchAngleOfCarobj(GetCarObject(0)), GetRollAngleOfCarobj(GetCarObject(0)));
    if (playerID == 1) {
        angle = Vector2Angle(GetPitchAngleOfCarobj(GetCarObject(1)), GetRollAngleOfCarobj(GetCarObject(1)));
    }
    angleDomain = AngleDomain(angle);
    listNumber = listLength(pRotationHistory);
    for (target = listNumber - 5; target < listNumber; target++) {
    }

    rotCount = 0;
    for (target = listNumber - 8; target < listNumber; target++) {
        if (target < 0) {
            break;
        }
        pData = listItemAt(pRotationHistory, target);
        if (startHistory == -1) {
            histData = *pData;
            startHistory = 0;
        } else {
            if (tDanceCtrl.play_mode == PERF_DANCEEVENT_OCTOPUS || tDanceCtrl.play_mode == PERF_DANCEEVENT_RTW) {
                if (histData < *pData) {
                    rotCount++;
                }
                if (*pData == _ANGLE_DOMAIN_UP && histData == _ANGLE_DOMAIN_UPLEFT) {
                    rotCount++;
                }
            } else if (tDanceCtrl.play_mode == PERF_DANCEEVENT_SPIDER_CRAW || tDanceCtrl.play_mode == PERF_DANCEEVENT_RTW) {
                if (histData > *pData) {
                    rotCount++;
                }
                if (*pData == _ANGLE_DOMAIN_UPLEFT && histData == _ANGLE_DOMAIN_UP) {
                    rotCount++;
                }
            }
            histData = *pData;
        }
    }
    if (rotCount >= 7) {
        ret = tDanceCtrl.play_mode;
    }
    if (rotOld[playerID] != angleDomain) {
        pData = listInsertAt(pRotationHistory, listNumber, sizeof(int));
        *pData = rotOld[playerID] = angleDomain;
    }
    return ret;
}

/*
================
CheckCarAction_FreeStyle_Inner

The first step that fits. The hops with four wheels and with one side are looked for, but their results aren't used.
================
*/
static int CheckCarAction_FreeStyle_Inner(int playerID, StSG *pSg, int touch, int change)
{
    int ret;    // our name

    ret = CheckCarAction_Rotation(playerID, pSg, touch, change);
    if (ret) {
        return PERF_DANCEEVENT_RTW;
    }
    ret = CheckCarAction_FourHop(playerID, pSg, touch, change);
    ret = CheckCarAction_SideHop(playerID, pSg, touch, change);
    ret = CheckCarAction_RearHop(playerID, pSg, touch, change);
    if (ret) {
        return PERF_DANCEEVENT_REARHOP;
    }
    ret = CheckCarAction_FrontHop(playerID, pSg, touch, change);
    if (ret) {
        return PERF_DANCEEVENT_FRONTHOP;
    }
    return 0;
}

/*
================
CheckCarAction_Random

For the step in which the car jerks about like a naughty child: whether it has leaned into six different directions one after the other
================
*/
static int CheckCarAction_Random(int playerID, StSG *pSg, int touch, int change)
{
    int ret = 0;
    int listNumber;
    int target;
    int angleDomain;
    int cnt;
    int randomTemp[16];
    int synccnt = 0;
    int refcnt;
    int *pData;    // our name

    angleDomain = AngleDomain(Vector2Angle(GetPitchAngleOfCarobj(GetCarObject(playerID)), GetRollAngleOfCarobj(GetCarObject(playerID))));
    listNumber = listLength(pRotationHistory);
    cnt = 0;
    for (target = listNumber - 6; target < listNumber; target++) {
        if (target < 0) {
            break;
        }
        randomTemp[cnt] = *(int *) listItemAt(pRotationHistory, target);
        cnt++;
    }
    // BUG: at the beginning, with fewer than six directions, it compares what nobody has set
    for (cnt = 0; cnt < 5; cnt++) {
        for (refcnt = cnt + 1; refcnt < 6; refcnt++) {
            if (randomTemp[cnt] == randomTemp[refcnt]) {
                synccnt++;
            }
        }
    }
    if (synccnt <= 0) {
        ret = tDanceCtrl.play_mode;
    }
    if (randOld[playerID] != angleDomain) {
        pData = listInsertAt(pRotationHistory, listNumber, sizeof(int));
        *pData = randOld[playerID] = angleDomain;
    }
    return ret;
}

static int tire_disp_p1 = 0;
static int tire_disp_p2 = 0;

/*
================
CheckCarAction_ReqMoney

Shows the points of the four wheels as money that comes out of the car, once for each wheel until it is down again. The best one shows in another way
when neither player has had as many in this step.
================
*/
void CheckCarAction_ReqMoney(int playerID, int FR, int FL, int RR, int RL)
{
    int touch;
    int *tireDisp;
    int group[4];
    int maxIndex;
    int target;
    int maxOn;
    int trgPlayer = 1;

    tDispInfo.point_add_timer2 = tDispInfo.point_add_timer1 = 3;
    tireDisp = &tire_disp_p1;
    if (playerID == 1) {
        tireDisp = &tire_disp_p2;
        trgPlayer = 0;
    }
    group[0] = FR;
    group[1] = FL;
    group[2] = RR;
    group[3] = RL;
    maxIndex = MaxIntGroup(group, 4);
    if (group[maxIndex] > carAward[trgPlayer].longestCount[tDanceCtrl.play_mode]) {
        if (group[maxIndex] > carAward[playerID].longestCount[tDanceCtrl.play_mode]) {
            carAward[playerID].longestCount[tDanceCtrl.play_mode] = group[maxIndex];
        } else {
            maxIndex = -1;
        }
    } else {
        maxIndex = -1;
    }

    touch = IsTouchWheelToGround(playerID, GetCarObject(playerID));
    target = 0;
    if (touch & 0x01) {
        *tireDisp &= ~0x01;
    } else {
        maxOn = maxIndex == target;
        if (FR != 0 && !(*tireDisp & 0x01)) {
            ReqMoney(playerID, 1, FR, maxOn);
            *tireDisp |= 0x01;
        }
    }
    target++;
    if (touch & 0x02) {
        *tireDisp &= ~0x02;
    } else {
        maxOn = maxIndex == target;
        if (FL != 0 && !(*tireDisp & 0x02)) {
            ReqMoney(playerID, 0, FL, maxOn);
            *tireDisp |= 0x02;
        }
    }
    target++;
    if (touch & 0x04) {
        *tireDisp &= ~0x04;
    } else {
        maxOn = maxIndex == target;
        if (RR != 0 && !(*tireDisp & 0x04)) {
            ReqMoney(playerID, 3, RR, maxOn);
            *tireDisp |= 0x04;
        }
    }
    target++;
    if (touch & 0x08) {
        *tireDisp &= ~0x08;
    } else {
        maxOn = target == maxIndex;
        if (RL != 0 && !(*tireDisp & 0x08)) {
            ReqMoney(playerID, 2, RL, maxOn);
            *tireDisp |= 0x08;
        }
    }
}

/*
================
CheckCarAction_ReqAudience
================
*/
static int CheckCarAction_ReqAudience(void)
{
    return 1;
}

/*
================
CheckCarAction_PushHistory

Keeps the lists short: drops the oldest entry of each that has more than 16
================
*/
static void CheckCarAction_PushHistory(void)
{
    int num;    // our name

    num = listLength(pActionHistory);
    if (num > 16) {
        listDeleteAt(pActionHistory, 0);
    }
    num = listLength(pStateHistory);
    if (num > 16) {
        listDeleteAt(pStateHistory, 0);
    }
    num = listLength(pRotationHistory);
    if (num > 16) {
        listDeleteAt(pRotationHistory, 0);
    }
}

/*
================
CheckCarAction_HopFinish

The three finishes, once each time: the car stands on its end like a candle, lies on its roof like a turtle, or on its side.
They give points, cheers and an effect of the stage.
================
*/
int CheckCarAction_HopFinish(int playerID, StSG *pSg, StCAROBJ *pCarObj)
{
    int isKansei = 0;
    int specialPoint = 0;

    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_SIDEFINISH || tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONTFINISH
        || tDanceCtrl.play_mode == PERF_DANCEEVENT_REARFINISH) {
        if (IsCandleStickOfCarobj(pCarObj) && tDanceCtrl.finish[playerID] == 0) {
            tDanceCtrl.finish[playerID] = 3;
            specialPoint = 300;
            isKansei = 1;
            PlaySndVOICE(0x3F08);
            MC_req(0x63F01);
            EfxStage_LauchStageEffect(&tEfx);
        }
        if (IsKamenokoOfCarobj(pCarObj) && tDanceCtrl.finish[playerID] == 0) {
            tDanceCtrl.finish[playerID] = 1;
            specialPoint = 200;
            isKansei = 1;
            PlaySndVOICE(0x3F08);
            MC_req(0x63F02);
            EfxStage_LauchStageEffect(&tEfx);
        }
        if (IsYokodaoshiOfCarobj(pCarObj) && tDanceCtrl.finish[playerID] == 0) {
            tDanceCtrl.finish[playerID] = 2;
            specialPoint = 300;
            isKansei = 1;
            PlaySndVOICE(0x3F08);
            MC_req(0x63F03);
            EfxStage_LauchStageEffect(&tEfx);
        }
        if (isKansei == 1) {
            ReqBodyMoney(playerID, 1, specialPoint);
            RequestSndKansei(0x33F03);
            RequestSndKansei(0x33F02);
        }
    }
    return 0;
}

/*
================
CheckCarAction_FreeStyle

In free style: 1 for a hop, 2 for a step in which the wheels go up one after the other, else 0
================
*/
int CheckCarAction_FreeStyle(int playerID, StSG *pSg, StCAROBJ *pCarObj, int touch, int change)
{
    int ret = 0;

    if (tDanceCtrl.play_mode != PERF_DANCEEVENT_FREESTYLE) {
        return 0;
    }
    switch (CheckCarAction_FreeStyle_Inner(playerID, pSg, touch, change)) {
    case PERF_DANCEEVENT_RTW:
        ret = 2;
        break;
    case PERF_DANCEEVENT_SIDE_TO:
        ret = 1;
        break;
    case PERF_DANCEEVENT_FOURWHEELHOP:
        ret = 1;
        break;
    case PERF_DANCEEVENT_REARHOP:
        ret = 1;
        break;
    case PERF_DANCEEVENT_FRONTHOP:
        ret = 1;
        break;
    }
    return ret;
}

static int getPoint1P[4] = { 0 };

static int getPoint2P[4] = { 0 };

/*
================
CheckCarAction

Looks what a player's car has done, whether that is the step that is asked for, and gives points for it. A step only counts when the wheels were high
enough. Runs in every picture.
================
*/
int CheckCarAction(int playerID, StSG *pSg, StCAROBJ *pCarObj)
{
    int touch;
    int change;
    float *pChange;
    int actionResult;
    int FL = 0;
    int FR = 0;
    int RL = 0;
    int RR = 0;
    StDancePointCarStatus carStatus;
    StDancePoint dPoint;
    int isFreeRotate = 0;
    int isFreeHop = 0;
    int isPoint = 0;
    int isRotate = 0;
    int wazaRet;

    touch = IsTouchWheelToGround(playerID, pCarObj);
    change = IsChangeWheelHeight(playerID, touch, pCarObj);
    s_touch = touch;
    s_change = change;

    pActionHistory = Car1ActionHistory;
    pStateHistory = Car1StateHistory;
    pRotationHistory = Car1RotationHistory;
    pChange = Change1P;
    if (playerID == 1) {
        pActionHistory = Car2ActionHistory;
        pStateHistory = Car2StateHistory;
        pRotationHistory = Car2RotationHistory;
        pChange = Change2P;
    }

    CheckCarAction_HopFinish(playerID, pSg, pCarObj);
    wazaRet = CheckCarAction_FreeStyle(playerID, pSg, pCarObj, touch, change);
    if (wazaRet) {
        if (wazaRet == 2) {
            isFreeRotate = 1;
        } else if (wazaRet == 1) {
            isFreeHop = 1;
        }
    }

    actionResult = CheckCarAction_DiagonalHop(playerID, pSg, touch, change);
    if (actionResult) {
        if (actionResult == PERF_DANCEEVENT_DIAGONAL || tDanceCtrl.play_mode == PERF_DANCEEVENT_DIAGONAL) {
            isPoint = 1;
            pChange[0] = 0.0f;
            pChange[3] = 0.0f;
        } else if (actionResult == PERF_DANCEEVENT_DIAGONAL2 || tDanceCtrl.play_mode == PERF_DANCEEVENT_DIAGONAL2) {
            isPoint = 1;
            pChange[1] = 0.0f;
            pChange[2] = 0.0f;
        }
    }

    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_DADAKKO:
        actionResult = CheckCarAction_Random(playerID, pSg, touch, change);
        if (actionResult) {
            isRotate = 1;
            goto points;
        }
        break;
    case PERF_DANCEEVENT_SIDE_TO:
    case PERF_DANCEEVENT_SIDESEESAW:
        actionResult = CheckCarAction_SideHop(playerID, pSg, touch, change);
        if (actionResult) {
            isPoint = 1;
            goto points;
        }
        break;
    case PERF_DANCEEVENT_OCTOPUS:
    case PERF_DANCEEVENT_SPIDER_CRAW:
    case PERF_DANCEEVENT_RTW:
        actionResult = CheckCarAction_Rotation(playerID, pSg, touch, change);
        if (actionResult) {
            isRotate = 1;
            goto points;
        }
        break;
    }

    actionResult = CheckCarAction_FourHop(playerID, pSg, touch, change);
    if (actionResult) {
        switch (tDanceCtrl.play_mode) {
        case PERF_DANCEEVENT_SHRIMPBACK:
            if (pChange[1] < 0.12f && pChange[0] < 0.12f && pChange[3] < 0.16f && pChange[2] < 0.16f) {
                goto points;
            }
            isPoint = 1;
            break;
        case PERF_DANCEEVENT_BUNNYHOP:
            if (pChange[1] < 0.16f && pChange[0] < 0.16f && pChange[3] < 0.12f && pChange[2] < 0.12f) {
                goto points;
            }
            isPoint = 1;
            break;
        case PERF_DANCEEVENT_FOURWHEELHOP:
        case PERF_DANCEEVENT_PANCAKE:
            if (pChange[3] < 0.16f && pChange[2] < 0.16f && pChange[1] < 0.16f && pChange[0] < 0.16f) {
                goto points;
            }
            isPoint = 1;
            break;
        }
    }

    actionResult = CheckCarAction_Frontback(playerID, pSg, touch, change);
    if (actionResult == PERF_DANCEEVENT_FRONTBACKSEESAW) {
        if (pChange[1] < 0.06f && pChange[0] < 0.06f) {
            goto points;
        }
        pChange[3] = pChange[2] = 0.0f;
        isPoint = 1;
    }

    actionResult = CheckCarAction_FrontHop(playerID, pSg, touch, change);
    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONTHOP) {
        if (actionResult) {
            if (pChange[1] < 0.16f && pChange[0] < 0.16f) {
                goto points;
            }
            isPoint = 1;
        }
    }

    actionResult = CheckCarAction_RearHop(playerID, pSg, touch, change);
    if (tDanceCtrl.play_mode == PERF_DANCEEVENT_REARHOP) {
        if (actionResult) {
            if (pChange[3] < 0.16f && pChange[2] < 0.16f) {
                goto points;
            }
            isPoint = 1;
        }
    }

points:
    if (isFreeRotate) {
        CheckCarAction_DefiniteFreeStyle(playerID, &carStatus, &dPoint, pChange);
        FL = dPoint.hoppoint[1];
        FR = dPoint.hoppoint[0];
        RL = dPoint.hoppoint[3];
        RR = dPoint.hoppoint[2];
    } else if (isFreeHop) {
        CheckCarAction_DefiniteFreeStyle(playerID, &carStatus, &dPoint, pChange);
        if (pChange[1] != 0.0f) {
            FL = dPoint.hoppoint[1];
        }
        if (pChange[0] != 0.0f) {
            FR = dPoint.hoppoint[0];
        }
        if (pChange[3] != 0.0f) {
            RL = dPoint.hoppoint[3];
        }
        if (pChange[2] != 0.0f) {
            RR = dPoint.hoppoint[2];
        }
    } else if (isRotate) {
        CheckCarAction_DefiniteRotation(playerID, &carStatus, &dPoint, pChange);
        FL = dPoint.hoppoint[1];
        FR = dPoint.hoppoint[0];
        RL = dPoint.hoppoint[3];
        RR = dPoint.hoppoint[2];
    } else if (isPoint) {
        CheckCarAction_DefiniteHop(playerID, &carStatus, &dPoint, pChange);
        if (pChange[1] != 0.0f) {
            FL = dPoint.hoppoint[1];
        }
        if (pChange[0] != 0.0f) {
            FR = dPoint.hoppoint[0];
        }
        if (pChange[3] != 0.0f) {
            RL = dPoint.hoppoint[3];
        }
        if (pChange[2] != 0.0f) {
            RR = dPoint.hoppoint[2];
        }
    }

    CheckCarAction_PushHistory();
    CheckCarAction_ReqMoney(playerID, FR, FL, RR, RL);
    return 0;
}

/*
================
CheckCarAction_Setup

Makes the lists of what the two cars have done
================
*/
void CheckCarAction_Setup(void)
{
    Car1ActionHistory = makeNullList();
    Car2ActionHistory = makeNullList();
    Car1ActionHistoryNum = 0;
    Car2ActionHistoryNum = 0;
    Car1StateHistory = makeNullList();
    Car2StateHistory = makeNullList();
    Car1StateHistoryNum = 0;
    Car2StateHistoryNum = 0;
    Car1RotationHistory = makeNullList();
    Car2RotationHistory = makeNullList();
    Car1RotationHistoryNum = 0;
    Car2RotationHistoryNum = 0;
    memset(&carAward[0], 0, sizeof(StCarAward));
    memset(&carAward[1], 0, sizeof(StCarAward));
}

/*
================
CheckCarAction_InsertHistory

Does nothing
================
*/
void CheckCarAction_InsertHistory(void)
{
}

/*
================
CheckCarAction_Delete
================
*/
void CheckCarAction_Delete(void)
{
    listDestroy(Car1ActionHistory);
    listDestroy(Car2ActionHistory);
    Car1ActionHistoryNum = 0;
    Car2ActionHistoryNum = 0;
    listDestroy(Car1StateHistory);
    listDestroy(Car2StateHistory);
    Car1StateHistoryNum = 0;
    Car2StateHistoryNum = 0;
    listDestroy(Car1RotationHistory);
    listDestroy(Car2RotationHistory);
    Car1RotationHistoryNum = 0;
    Car2RotationHistoryNum = 0;
}

/*
================
GetOmoriPosition

Always NULL
================
*/
float *GetOmoriPosition(int playerID, int pos)
{
    return NULL;
}

/*
================
SetOmori

The two weights that stand for the passengers of a player's car: each in the middle between two corners of the car, 640 kilograms
================
*/
void SetOmori(int playerID, StCAROBJ *pObj)
{
    StOMORI *pOmori;
    float *vec1;
    float *vec2;
    sceVu0FVECTOR pp;
    int omoriCnt;
    int offset;

    pOmori = p1_omori;
    if (playerID == 1) {
        pOmori = p2_omori;
    }
    for (omoriCnt = 0; omoriCnt < 2; omoriCnt++) {
        offset = 2;
        if (omoriCnt == 0) {
            offset = 0;
        }
        vec1 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), offset + 4);
        vec2 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), offset + 5);
        pp[0] = (vec1[0] + vec2[0]) * 0.5f;
        pp[1] = (vec1[1] + vec2[1]) * 0.5f;
        pp[2] = (vec1[2] + vec2[2]) * 0.5f;
        InitialOmori(&pOmori[omoriCnt], 640.0f, pp);
    }
}

/*
================
StepOmori

Moves one of them in this picture
================
*/
void StepOmori(int playerID, StCAROBJ *pObj, int position, StVector4 Pos)
{
    StOMORI *pOmori;
    sceVu0FVECTOR pp;

    pOmori = &p1_omori[position];
    if (playerID == 1) {
        pOmori = &p2_omori[position];
    }
    pp[0] = Pos.x;
    pp[1] = Pos.y;
    pp[2] = Pos.z;
    SetOmoriKasokudoOfCarobj(pObj, pOmori, pp);
}

/*
================
GameCarCtrl_CalcInspecter

Does nothing
================
*/
static void GameCarCtrl_CalcInspecter(int playerID, int pad)
{
}

/*
================
GameCarCtrl_ViewInspecter

Does nothing
================
*/
void GameCarCtrl_ViewInspecter(int playerID)
{
}

/*
================
GameCarCtrl_SetupBattery

A full battery for a player's car: `maxBattery`, and more by the battery that is built in
================
*/
void GameCarCtrl_SetupBattery(int playerID, int maxBattery)
{
    StCarBattery *pCarBat;
    StCARIF *pCarIF;    // our name
    StPARTSIF *pPartsIF;    // our name

    pCarBat = &s_carBattery[playerID];
    pCarIF = TableInterface_Car(0);    // BUG: always the first player's battery
    pPartsIF = TableInterface_Parts(pCarIF);
    maxBattery += pPartsIF->batteryID * 1050;
    pCarBat->curBattery = pCarBat->maxBattery = maxBattery;
}

/*
================
GameCarCtrl_RestoreBattery

Does nothing
================
*/
void GameCarCtrl_RestoreBattery(int playerID)
{
}

/*
================
GameCarCtrl_ResetBattery

The battery is full again
================
*/
void GameCarCtrl_ResetBattery(int playerID)
{
    StCarBattery *pCarBat;

    pCarBat = &s_carBattery[playerID];
    pCarBat->curBattery = pCarBat->maxBattery;
}

/*
================
GameCarCtrl_GetCurrentBattery
================
*/
int GameCarCtrl_GetCurrentBattery(int playerID)
{
    StCarBattery *pCarBat;    // our name: the other functions have it

    pCarBat = &s_carBattery[playerID];
    return pCarBat->curBattery;
}

/*
================
GameCarCtrl_SetCurrentBattery
================
*/
void GameCarCtrl_SetCurrentBattery(int playerID, int battery)
{
    StCarBattery *pCarBat;

    pCarBat = &s_carBattery[playerID];
    if (pCarBat->maxBattery < battery) {
        pCarBat->curBattery = pCarBat->maxBattery;
    } else {
        pCarBat->curBattery = battery;
    }
}

/*
================
GameCarCtrl_GetMaxBattery
================
*/
int GameCarCtrl_GetMaxBattery(int playerID)
{
    StCarBattery *pCarBat;    // our name: the other functions have it

    pCarBat = &s_carBattery[playerID];
    return pCarBat->maxBattery;
}

/*
================
GameCarCtrl_GetBatteryRate

How full the battery is, 0 to 1
================
*/
float GameCarCtrl_GetBatteryRate(int playerID)
{
    StCarBattery *pCarBat;

    pCarBat = &s_carBattery[playerID];
    return (float) pCarBat->curBattery / (float) pCarBat->maxBattery;
}

/*
================
GameCarCtrl_ModCurrentBattery
================
*/
void GameCarCtrl_ModCurrentBattery(int playerID, int battery)
{
    StCarBattery *pBattery;

    pBattery = &s_carBattery[playerID];
    pBattery->curBattery += battery;
    if (pBattery->maxBattery < pBattery->curBattery) {
        pBattery->curBattery = pBattery->maxBattery;
    }
}

/*
================
GameCarCtrl_CalcBattery

What a player uses of his battery: 2 in every picture with one of the hydraulics' buttons pressed; in the steps in which the front and the rear are
moved, 2 for each of them that turns, in some of the pictures
================
*/
void GameCarCtrl_CalcBattery(int playerID)
{
    StCarBattery *pBattery;
    int isDec;
    int pad;

    pad = pad1;
    pBattery = &s_carBattery[playerID];
    if (playerID == 1) {
        pad = pad2;
    }
    GameCarCtrl_CalcInspecter(playerID, pad);
    isDec = 0;
    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_TRANSFORM:
    case PERF_DANCEEVENT_FRONTDANCE:
    case PERF_DANCEEVENT_BEDDANCE: {
        int isRotate;    // our name

        isRotate = InquireCarTransformRotation(playerID, 0, 0);
        if (isRotate) {
            if ((pDefaultGC->fw.counter & 6) / 6) {
                pBattery->curBattery -= 2;
                isDec = 1;
            }
        }
        isRotate = InquireCarTransformRotation(playerID, 1, 0);
        if (isRotate) {
            if ((pDefaultGC->fw.counter & 6) / 6) {
                pBattery->curBattery -= 2;
                isDec = 1;
            }
        }
        break;
    }
    default:
        if (pad & 0xFF) {
            pBattery->curBattery -= 2;
            isDec = 1;
        }
        break;
    }
    if (isDec == 1) {
        if (pBattery->curBattery < 0) {
            pBattery->curBattery = 0;
        }
    }
}

/*
================
GameCarCtrl_SetupDamage

A new car that breaks at `maxDamage`
================
*/
void GameCarCtrl_SetupDamage(int playerID, int maxDamage)
{
    StCarDamage *pCarDam;

    pCarDam = &s_carDamage[playerID];
    pCarDam->maxDamage = maxDamage;
    pCarDam->curDamage = 0;
}

/*
================
GameCarCtrl_RestoreDamage

Does nothing
================
*/
void GameCarCtrl_RestoreDamage(int playerID)
{
}

/*
================
GameCarCtrl_ResetDamage
================
*/
void GameCarCtrl_ResetDamage(int playerID)
{
    StCarDamage *pCarDam;    // our name: the other functions have it

    pCarDam = &s_carDamage[playerID];
    pCarDam->curDamage = 0;
}

/*
================
GameCarCtrl_GetCurrentDamage
================
*/
int GameCarCtrl_GetCurrentDamage(int playerID)
{
    StCarDamage *pCarDam;    // our name: the other functions have it

    pCarDam = &s_carDamage[playerID];
    return pCarDam->curDamage;
}

/*
================
GameCarCtrl_GetMaxDamage
================
*/
int GameCarCtrl_GetMaxDamage(int playerID)
{
    StCarDamage *pCarDam;    // our name: the other functions have it

    pCarDam = &s_carDamage[playerID];
    return pCarDam->maxDamage;
}

/*
================
GameCarCtrl_GetDamageRate

How damaged the car is, 0 to 1
================
*/
float GameCarCtrl_GetDamageRate(int playerID)
{
    StCarDamage *pCarDam;

    pCarDam = &s_carDamage[playerID];
    return (float) pCarDam->curDamage / (float) pCarDam->maxDamage;
}

/*
================
GameCarCtrl_ModCurrentDamage
================
*/
void GameCarCtrl_ModCurrentDamage(int playerID, int damage)
{
    StCarDamage *pDamage;

    pDamage = &s_carDamage[playerID];
    pDamage->curDamage += damage;
    if (pDamage->maxDamage < pDamage->curDamage) {
        pDamage->curDamage = pDamage->maxDamage;
    }
}

/*
================
GameCarCtrl_SetCurrentDamage
================
*/
void GameCarCtrl_SetCurrentDamage(int playerID, int damage)
{
    StCarDamage *pDamage;

    pDamage = &s_carDamage[playerID];
    if (pDamage->maxDamage < damage) {
        pDamage->curDamage = pDamage->maxDamage;
    } else {
        pDamage->curDamage = damage;
    }
}

/*
================
GameCarCtrl_CalcDamage

The car takes damage when a wheel leaves the ground while the player presses one of the hydraulics' buttons and the wheel isn't at the top of a hop
================
*/
void GameCarCtrl_CalcDamage(int playerID, StCAROBJ *pCarObj)
{
    int pad;
    int cnt = 0;
    int downFall;
    int isDamage;

    pad = pad1;
    if (playerID == 1) {
        pad = pad2;
    }
    isDamage = 0;
    downFall = IsChangeWheelHeight(playerID, IsTouchWheelToGround(playerID, pCarObj), pCarObj);
    if ((pDefaultGC->fw.counter & 6) / 6) {
        for (cnt = 0; cnt < 4; cnt++) {
            float height = GetTireBottom2GroundLength(pCarObj, cnt);    // our name

            if (height >= 0.25) {
                if (IsJumpOffTimingOfCarobj(pCarObj, cnt) == 1) {
                    if (!(downFall >> cnt & 1) && (pad & 0xFF)) {
                        isDamage = 1;
                    }
                }
            }
        }
        if (isDamage) {
            GameCarCtrl_ModCurrentDamage(playerID, 1);
        }
        GameCarCtrl_CalcInspecter(playerID, pad);
    }
}

/*
================
GameCarCtrl_SetupBatteryDamage

Full batteries and new cars for both players
================
*/
void GameCarCtrl_SetupBatteryDamage(void)
{
    StCARIF *pCarIF;    // our name
    StPARTSIF *pPartsIF;    // our name

    pCarIF = TableInterface_Car(0);
    pPartsIF = TableInterface_Parts(pCarIF);
    GameCarCtrl_SetupBattery(0, pPartsIF->batteryID * 400 + 5000);
    GameCarCtrl_SetupDamage(0, 500);

    pCarIF = TableInterface_Car(1);
    pPartsIF = TableInterface_Parts(pCarIF);
    GameCarCtrl_SetupBattery(1, pPartsIF->batteryID * 400 + 5000);
    GameCarCtrl_SetupDamage(1, 500);
}

/*
================
GameCar_Ctrl_InventBattery

The opponent's battery between two dances: about as full as the player's, but never below 40 %
================
*/
static void GameCar_Ctrl_InventBattery(void)
{
    StCARIF *pCarIF;    // our name
    StPARTSIF *pParts2PIf;
    float p1rate;
    int p1bat;
    float maxbat;
    float curbat;

    pCarIF = TableInterface_Car(0);
    TableInterface_Parts(pCarIF);
    pCarIF = TableInterface_Car(1);
    pParts2PIf = TableInterface_Parts(pCarIF);
    GameCarCtrl_SetupBattery(1, pParts2PIf->batteryID * 400 + 5000);
    p1rate = GameCarCtrl_GetBatteryRate(0);
    p1bat = GameCarCtrl_GetCurrentBattery(0);
    if (p1rate < 0.4f) {
        maxbat = GameCarCtrl_GetMaxBattery(1);
        curbat = maxbat * 0.4f;
        GameCarCtrl_SetCurrentBattery(1, curbat);
    } else {
        maxbat = GameCarCtrl_GetMaxBattery(1);
        curbat = p1bat + pParts2PIf->batteryID * 200;
        GameCarCtrl_SetCurrentBattery(1, curbat);
    }
}

/*
================
GameCar_Ctrl_RestoreBattery

The player's battery between two dances: 40 % at least
================
*/
static void GameCar_Ctrl_RestoreBattery(void)
{
    StCARIF *pCarIF;    // our name
    float maxbat;
    float curbat;

    pCarIF = TableInterface_Car(0);
    TableInterface_Parts(pCarIF);
    if (GameCarCtrl_GetBatteryRate(0) < 0.4f) {
        maxbat = GameCarCtrl_GetMaxBattery(0);
        curbat = maxbat * 0.4f;
        GameCarCtrl_SetCurrentBattery(0, curbat);
    }
}

/*
================
GameCar_Ctrl_InventDamage

The opponent's damage between two dances: a little less than the player's, 60 % at most
================
*/
static void GameCar_Ctrl_InventDamage(void)
{
    StCARIF *pCarIF;    // our name
    float p1rate;
    int p1Dam;
    float maxDam;
    float curDam;

    pCarIF = TableInterface_Car(0);
    TableInterface_Parts(pCarIF);
    pCarIF = TableInterface_Car(1);
    TableInterface_Parts(pCarIF);
    p1rate = GameCarCtrl_GetDamageRate(0);
    p1Dam = GameCarCtrl_GetCurrentDamage(0);
    maxDam = GameCarCtrl_GetMaxDamage(1);
    if (p1rate > 0.6f) {
        curDam = maxDam * 0.6f;
        GameCarCtrl_SetCurrentDamage(1, curDam);
    } else {
        curDam = p1Dam - 20;
        GameCarCtrl_SetCurrentDamage(1, curDam);
    }
}

/*
================
GameCar_Ctrl_RestoreDamage

The player's damage between two dances: 60 % at most
================
*/
static void GameCar_Ctrl_RestoreDamage(void)
{
    float p1rate;
    float maxDam;
    float curDam;

    p1rate = GameCarCtrl_GetDamageRate(0);
    maxDam = GameCarCtrl_GetMaxDamage(0);
    if (p1rate > 0.6f) {
        curDam = maxDam * 0.6f;
        GameCarCtrl_SetCurrentDamage(0, curDam);
    }
}

/*
================
GameCarCtrl_RestoreBatteryDamage

Batteries and damage between two dances
================
*/
void GameCarCtrl_RestoreBatteryDamage(void)
{
    GameCar_Ctrl_RestoreBattery();
    GameCar_Ctrl_RestoreDamage();
    GameCar_Ctrl_InventBattery();
    GameCar_Ctrl_InventDamage();
}
