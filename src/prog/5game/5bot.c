// 5bot.c -- the player whom the program plays in the dance

#include "common.h"

static int Bot_Think_SelectOperation_Transform_calcLevel(StBotState *pBot);
static int Bot_Think_SelectOperation_UseSpecial(StBotState *pBot);
static int bot_Init(int playerID, StBotState *bot);
static int Bot_Think_Check(StBotState *pBot);
static int Bot_Think_CheckTouchGround(StBotState *pBot);
static int Bot_Think_CheckDown(StBotState *pBot);
static int Bot_Think_CheckPosture(StBotState *pBot);
static int Bot_Think_StageSubject(StBotState *pBot);
static int Bot_Think_StatePlayer(StBotState *pBot);
static int Bot_Think_ThinkModify(StBotState *pBot);
static int Bot_Think_SelectOperation_Dummy(StBotState *pBot);
static int Bot_Think_SelectOperation_Fronthop(StBotState *pBot);
static int Bot_Think_SelectOperation_Rearhop(StBotState *pBot);
static int Bot_Think_SelectOperation_FourWheelhop(StBotState *pBot);
static int Bot_Think_SelectOperation_Sidehop(StBotState *pBot);
static int Bot_Think_SelectOperation_SideSeeSaw(StBotState *pBot);
static int Bot_Think_SelectOperation_SideFinish(StBotState *pBot);
static int Bot_Think_SelectOperation_DiagonalhopL(StBotState *pBot);
static int Bot_Think_SelectOperation_DiagonalhopR(StBotState *pBot);
static int Bot_Think_SelectOperation_Frontback(StBotState *pBot);
static int Bot_Think_SelectOperation_FrontbackSeeSaw(StBotState *pBot);
static int Bot_Think_SelectOperation_Rotation(StBotState *pBot);
static int Bot_Think_SelectOperation_Rotation2(StBotState *pBot);
static int Bot_Think_SelectOperation_RandomRotation(StBotState *pBot);
static int Bot_Think_SelectOperation_RtwRotation(StBotState *pBot);
static int Bot_Think_SelectOperation_Transform(StBotState *pBot);
static int Bot_Think_SelectOperation_Frontdance(StBotState *pBot);
static int Bot_Think_SelectOperation_Beddance(StBotState *pBot);
static int Bot_Think_SelectFailOperation(StBotState *pBot);
static int Bot_Think_SelectOperation(StBotState *pBot);
static int Bot_Think_DanceOperation(StBotState *pBot);
static int Bot_Think_DanceOperation_DeadLock(StBotState *pBot);
static int Bot_Think_TransformOperation(StBotState *pBot);
static int Bot_Think_ProcessEnd(StBotState *pBot);

static StBotState gBotState[2];
/*
================
Bot_Think_Check

The first step of what the program thinks for a player: nothing to do
================
*/
static int Bot_Think_Check(StBotState *pBot)
{
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_CheckTouchGround

Which wheels are on the ground
================
*/
static int Bot_Think_CheckTouchGround(StBotState *pBot)
{
    pBot->touchGround = IsTouchWheelToGround(pBot->ID, pBot->p_Car);
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_CheckDown

Which wheels come down. The three checks behind this one are left out.
================
*/
static int Bot_Think_CheckDown(StBotState *pBot)
{
    pBot->downFall = IsChangeWheelHeight(pBot->ID, pBot->touchGround, pBot->p_Car);
    pBot->think_state = THINK_JUMP_BOT_STAGESUBJECT;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_CheckPosture

How the car leans
================
*/
static int Bot_Think_CheckPosture(StBotState *pBot)
{
    pBot->pitch = GetPitchAngleOfCarobj(pBot->p_Car);
    if (pBot->pitch > 0.0f) {
        pBot->pitchFlag = 0;
    } else {
        pBot->pitchFlag = 1;
    }
    pBot->abs_pitch = fabs(pBot->pitch);

    pBot->roll = GetRollAngleOfCarobj(pBot->p_Car);
    if (pBot->roll > 0.0f) {
        pBot->rollFlag = 0;
    } else {
        pBot->rollFlag = 1;
    }
    pBot->abs_roll = fabs(pBot->roll);

    pBot->yaw = GetMukiAngleOfCarobj(pBot->p_Car);
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_CheckTransform

Left out: Bot_Think_CheckDown() goes past it
================
*/
int Bot_Think_CheckTransform(StBotState *pBot)
{
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_CheckDamage

Left out, too. It would go no further once the car is broken.
================
*/
int Bot_Think_CheckDamage(StBotState *pBot)
{
    int damage;    // our name

    damage = GameCarCtrl_GetCurrentDamage(1);
    Fix_print(0, 0, "damage=%d", damage);
    if (GameCarCtrl_GetCurrentDamage(1) != GameCarCtrl_GetMaxDamage(1)) {
        pBot->think_state++;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_CheckBattery

Left out, too
================
*/
int Bot_Think_CheckBattery(StBotState *pBot)
{
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_StageSubject

Which dance step is asked for. With `thinkStop` the program does nothing in this picture.
================
*/
static int Bot_Think_StageSubject(StBotState *pBot)
{
    pBot->subject = pBot->target_subject = *pBot->mode;
    if (pBot->thinkStop == 0) {
        pBot->think_state++;
    } else {
        pBot->think_state = THINK_JUMP_BOT_PROCESSEND;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_StatePlayer

Nothing to do
================
*/
static int Bot_Think_StatePlayer(StBotState *pBot)
{
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_ThinkModify

Nothing to do
================
*/
static int Bot_Think_ThinkModify(StBotState *pBot)
{
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Dummy

No dance step
================
*/
static int Bot_Think_SelectOperation_Dummy(StBotState *pBot)
{
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Fronthop

Hops with the front: presses when the wheel lands, lets go when it leaves the ground
================
*/
static int Bot_Think_SelectOperation_Fronthop(StBotState *pBot)
{
    if (IsJumpOnTimingOfCarobj(pBot->p_Car, 0)) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_FRONTHOP;
    } else if (IsJumpOffTimingOfCarobj(pBot->p_Car, 0)) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_NONE;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Rearhop

The same with the rear
================
*/
static int Bot_Think_SelectOperation_Rearhop(StBotState *pBot)
{
    if (IsJumpOnTimingOfCarobj(pBot->p_Car, 3)) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_REARHOP;
    } else if (IsJumpOffTimingOfCarobj(pBot->p_Car, 3)) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_NONE;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_FourWheelhop

The same with all four wheels
================
*/
static int Bot_Think_SelectOperation_FourWheelhop(StBotState *pBot)
{
    if (IsJumpOnTimingOfCarobj(pBot->p_Car, 0) && IsJumpOnTimingOfCarobj(pBot->p_Car, 3)) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_FOURHOP;
    } else if (IsJumpOffTimingOfCarobj(pBot->p_Car, 0) && IsJumpOffTimingOfCarobj(pBot->p_Car, 3)) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_NONE;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Sidehop

Hops with one side after the other, that on which the car comes down (`isDown`). When it has leaned to neither side for half a second, it begins with
one by chance.
================
*/
static int Bot_Think_SelectOperation_Sidehop(StBotState *pBot)
{
    pBot->isDown = 0;
    if (pBot->roll < -0.05f) {
        if (pBot->maxRoll > pBot->roll) {
            pBot->maxRoll = pBot->roll;
            pBot->isDown = 1;
        }
    } else if (pBot->roll > 0.05f) {
        if (pBot->maxRoll < pBot->roll) {
            pBot->maxRoll = pBot->roll;
            pBot->isDown = -1;
        }
    }

    if (pBot->isDown == 1) {
        if (IsJumpOffTimingOfCarobj(pBot->p_Car, 3)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_NONE;
            pBot->sidehop_lockTime = 0;
        } else if (IsJumpOnTimingOfCarobj(pBot->p_Car, 3)) {
            pBot->botDance.command = DANCE_COMMAND_LEFTHOP;
            pBot->botDance.command_wait = 0;
            pBot->sidehop_lockTime = 0;
        }
    } else if (pBot->isDown == -1) {
        if (IsJumpOffTimingOfCarobj(pBot->p_Car, 2)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_NONE;
            pBot->sidehop_lockTime = 0;
        } else if (IsJumpOnTimingOfCarobj(pBot->p_Car, 2)) {
            pBot->botDance.command = DANCE_COMMAND_RIGHTHOP;
            pBot->botDance.command_wait = 0;
            pBot->sidehop_lockTime = 0;
        }
    } else {
        pBot->sidehop_lockTime++;
        if (pBot->sidehop_lockTime > 30) {
            pBot->botDance.command_wait = 0;
            if (rand() & 1) {
                pBot->botDance.command = DANCE_COMMAND_RIGHTHOP;
            } else {
                pBot->botDance.command = DANCE_COMMAND_LEFTHOP;
            }
        }
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_SideSeeSaw

Rocks from side to side; the car says when
================
*/
static int Bot_Think_SelectOperation_SideSeeSaw(StBotState *pBot)
{
    int isSide;

    isSide = GetSideSeeaswTimingOfCarobj(pBot->p_Car);
    if (isSide == 2) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_LEFTHOP;
    } else if (isSide == 1) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_RIGHTHOP;
    } else {
        pBot->botDance.command = DANCE_COMMAND_NONE;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_SideFinish

One of the two by chance, two times of three rocking
================
*/
static int Bot_Think_SelectOperation_SideFinish(StBotState *pBot)
{
    if (RndGen() % 3) {
        Bot_Think_SelectOperation_SideSeeSaw(pBot);
    } else {
        Bot_Think_SelectOperation_Sidehop(pBot);
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_DiagonalhopL

Hops with a front wheel and the rear one across from it in turn
================
*/
static int Bot_Think_SelectOperation_DiagonalhopL(StBotState *pBot)
{
    int isDiag;

    isDiag = GetLTaikakuSeesawTimingOfCarobj(pBot->p_Car);
    switch (isDiag) {
    default:
        pBot->botDance.command = DANCE_COMMAND_NONE;
        break;
    case 1:
        pBot->botDance.command = DANCE_COMMAND_FRONTLEFT;
        break;
    case 2:
        pBot->botDance.command = DANCE_COMMAND_REARRIGHT;
        break;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_DiagonalhopR

The same with the other two
================
*/
static int Bot_Think_SelectOperation_DiagonalhopR(StBotState *pBot)
{
    int isDiag;

    isDiag = GetRTaikakuSeesawTimingOfCarobj(pBot->p_Car);
    switch (isDiag) {
    default:
        pBot->botDance.command = DANCE_COMMAND_NONE;
        break;
    case 1:
        pBot->botDance.command = DANCE_COMMAND_FRONTRIGHT;
        break;
    case 2:
        pBot->botDance.command = DANCE_COMMAND_REARLEFT;
        break;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Frontback

Hops with the front and the rear in turn, like Bot_Think_SelectOperation_Sidehop() with the sides
================
*/
static int Bot_Think_SelectOperation_Frontback(StBotState *pBot)
{
    pBot->isDown = 0;
    if (pBot->pitch < -0.06f) {
        if (pBot->maxPitch > pBot->pitch) {
            pBot->maxPitch = pBot->pitch;
            pBot->isDown = 1;
        }
    } else if (pBot->pitch > 0.06f) {
        if (pBot->maxPitch < pBot->pitch) {
            pBot->maxPitch = pBot->pitch;
            pBot->isDown = 2;
        }
    }

    if (pBot->isDown == 1) {
        if (IsJumpOffTimingOfCarobj(pBot->p_Car, 3)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_NONE;
            pBot->frontback_lockTime = 0;
        } else if (IsJumpOnTimingOfCarobj(pBot->p_Car, 3)) {
            pBot->botDance.command = DANCE_COMMAND_REARHOP;
            pBot->botDance.command_wait = 0;
            pBot->frontback_lockTime = 0;
        }
    } else if (pBot->isDown == 2) {
        if (IsJumpOffTimingOfCarobj(pBot->p_Car, 0)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_NONE;
            pBot->frontback_lockTime = 0;
        } else if (IsJumpOnTimingOfCarobj(pBot->p_Car, 0)) {
            pBot->botDance.command = DANCE_COMMAND_FRONTHOP;
            pBot->botDance.command_wait = 0;
            pBot->frontback_lockTime = 0;
        }
    } else {
        pBot->frontback_lockTime++;
        if (pBot->frontback_lockTime > 30) {
            pBot->botDance.command_wait = 0;
            if (rand() & 1) {
                pBot->botDance.command = DANCE_COMMAND_REARHOP;
            } else {
                pBot->botDance.command = DANCE_COMMAND_FRONTHOP;
            }
            pBot->frontback_lockTime = 0;
        }
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_FrontbackSeeSaw

Rocks forwards and backwards; the car says when
================
*/
static int Bot_Think_SelectOperation_FrontbackSeeSaw(StBotState *pBot)
{
    int isFb;

    isFb = GetFrontBackSeesawTimingOfCarobj(pBot->p_Car);
    if (isFb == 2) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_REARHOP;
    } else if (isFb == 1) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_FRONTHOP;
    } else if (isFb == 0) {
        pBot->botDance.command_wait = 0;
        pBot->botDance.command = DANCE_COMMAND_NONE;
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Rotation

Lets the car lean round in a circle: hops with the side that comes next after the one to which it leans
================
*/
static int Bot_Think_SelectOperation_Rotation(StBotState *pBot)
{
    int push = 0;

    switch (AngleDomain(Vector2Angle(GetPitchAngleOfCarobj(pBot->p_Car), GetRollAngleOfCarobj(pBot->p_Car)))) {
    case _ANGLE_DOMAIN_UP:
        push = 0;
        break;
    case _ANGLE_DOMAIN_UPRIGHT:
    case _ANGLE_DOMAIN_RIGHT:
    case _ANGLE_DOMAIN_DOWNRIGHT:
        push = 1;
        break;
    case _ANGLE_DOMAIN_DOWNLEFT:
    case _ANGLE_DOMAIN_LEFT:
    case _ANGLE_DOMAIN_UPLEFT:
        push = 3;
        break;
    case _ANGLE_DOMAIN_DOWN:
        push = 2;
        break;
    }

    if (push == 0) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 1)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_LEFTHOP;
        }
    } else if (push == 1) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 0)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_FRONTHOP;
        }
    } else if (push == 2) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 2)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_RIGHTHOP;
        }
    } else if (push == 3) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 3)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_REARHOP;
        }
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Rotation2

The same the other way round
================
*/
static int Bot_Think_SelectOperation_Rotation2(StBotState *pBot)
{
    int push = 0;

    switch (AngleDomain(Vector2Angle(GetPitchAngleOfCarobj(pBot->p_Car), GetRollAngleOfCarobj(pBot->p_Car)))) {
    case _ANGLE_DOMAIN_UP:
        push = 0;
        break;
    case _ANGLE_DOMAIN_UPRIGHT:
    case _ANGLE_DOMAIN_RIGHT:
    case _ANGLE_DOMAIN_DOWNRIGHT:
        push = 1;
        break;
    case _ANGLE_DOMAIN_DOWNLEFT:
    case _ANGLE_DOMAIN_LEFT:
    case _ANGLE_DOMAIN_UPLEFT:
        push = 3;
        break;
    case _ANGLE_DOMAIN_DOWN:
        push = 2;
        break;
    }

    if (push == 0) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 0)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_RIGHTHOP;
        }
    } else if (push == 1) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 2)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_REARHOP;
        }
    } else if (push == 2) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 3)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_LEFTHOP;
        }
    } else if (push == 3) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, 1)) {
            pBot->botDance.command_wait = 0;
            pBot->botDance.command = DANCE_COMMAND_FRONTHOP;
        }
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_RandomRotation

Jerks about: every picture by chance one way round, the other way or a hop with all four wheels
================
*/
static int Bot_Think_SelectOperation_RandomRotation(StBotState *pBot)
{
    if (RndGen() & 1) {
        if (RndGen() & 1) {
            Bot_Think_SelectOperation_Rotation(pBot);
        } else {
            Bot_Think_SelectOperation_FourWheelhop(pBot);
        }
    } else {
        if (RndGen() & 1) {
            Bot_Think_SelectOperation_Rotation2(pBot);
        } else {
            Bot_Think_SelectOperation_FourWheelhop(pBot);
        }
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_RtwRotation
================
*/
static int Bot_Think_SelectOperation_RtwRotation(StBotState *pBot)
{
    Bot_Think_SelectOperation_Rotation(pBot);
    return BOT_STATUS_CONTINUE;
}

static int base[2] = { 25, 25 };

static int realtime[2] = { 6, 6 };

static int realTimeMaxA[2] = { 15, 15 };

static int realTimeMaxB[2] = { 25, 25 };

static int realTimeMaxC[2] = { 35, 35 };

int realtimeMin[2] = { 3, 3 };

/*
================
Bot_Think_SelectOperation_Transform_calcLevel

In the steps in which the front and the rear are moved: from time to time each goes one stage up or down by chance, and sometimes they turn.
When the program is ahead by more than `widthRate` points, it takes longer (`realtime`), otherwise it gets quicker again.
================
*/
static int Bot_Think_SelectOperation_Transform_calcLevel(StBotState *pBot)
{
    int *realtimeMax;
    int widthRate;
    int width;
    int rotChallenge;

    if (TableInterface_CurrentArea() == GT_RESOURCE_AREA_RADICAL) {
        realtimeMax = realTimeMaxA;
        widthRate = 100;
    } else if (TableInterface_CurrentArea() == GT_RESOURCE_AREA_SLUM) {
        realtimeMax = realTimeMaxB;
        widthRate = 50;
    } else {
        realtimeMax = realTimeMaxC;
        widthRate = 1;
    }

    pBot->botTransform.timer--;
    if (pBot->botTransform.timer < 0) {
        pBot->botTransform.valiablesFront += RndGen() % 3 - 1;
        pBot->botTransform.valiablesRear += RndGen() % 3 - 1;
        if (pBot->botTransform.valiablesFront < 0.0f) {
            pBot->botTransform.valiablesFront = 0.0f;
        }
        if (pBot->botTransform.valiablesFront > 5.0f) {
            pBot->botTransform.valiablesFront = 5.0f;
        }
        if (pBot->botTransform.valiablesRear < 0.0f) {
            pBot->botTransform.valiablesRear = 0.0f;
        }
        if (pBot->botTransform.valiablesRear > 6.0f) {
            pBot->botTransform.valiablesRear = 6.0f;
        }

        width = *gBotState[1].p_point - *gBotState[0].p_point;
        if (width > widthRate) {
            realtime[pBot->ID]++;
            if (realtime[pBot->ID] > realtimeMax[pBot->ID]) {
                realtime[pBot->ID] = realtimeMax[pBot->ID];
            }
        } else {
            realtime[pBot->ID]--;
            if (realtime[pBot->ID] < realtimeMin[pBot->ID]) {
                realtime[pBot->ID] = realtimeMin[pBot->ID];
            }
        }
        pBot->botTransform.timer = RndGen() % base[pBot->ID] + realtime[pBot->ID];

        rotChallenge = 0;
        pBot->botTransform.rottimer--;
        if (pBot->botTransform.rottimer <= 0) {
            rotChallenge = 1;
            pBot->botTransform.rottimer = 10;
        }
        if (rotChallenge == 1) {
            pBot->botTransform.rotActF = RndGen() % 2;
            if (pBot->botTransform.valiablesFront < 2.0f) {
                pBot->botTransform.rotActF = 0;
            }
            pBot->botTransform.rotActR = RndGen() % 2;
            if (pBot->botTransform.valiablesRear < 1.0f) {
                pBot->botTransform.rotActR = 0;
            }
        }
    }
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_UseSpecial

Uses one of its special tricks when it is behind by 200 points: which one, or DANCE_COMMAND_NONE. Not again for ten seconds.
================
*/
static int Bot_Think_SelectOperation_UseSpecial(StBotState *pBot)
{
    int *pItem;
    int cnt;
    int use = 0;
    int width;
    int ret = DANCE_COMMAND_NONE;

    pBot->botTransform.useSpecialTime--;
    if (pBot->botTransform.useSpecialTime > 0) {
        return DANCE_COMMAND_NONE;
    }

    pItem = tDispInfo.item1;
    if (pBot->ID == 1) {
        pItem = tDispInfo.item2;
    }
    for (cnt = 0; cnt < 2; cnt++) {
        if (pItem[cnt] != 0) {
            use = cnt + 1;
            break;
        }
    }

    width = *gBotState[0].p_point - *gBotState[1].p_point;
    if (width < 200) {
        return DANCE_COMMAND_NONE;
    }
    if (use == 1) {
        ret = DANCE_COMMAND_USESPECIAL_FRONT;
        pBot->botTransform.useSpecialTime = 600;
    } else if (use == 2) {
        ret = DANCE_COMMAND_USESPECIAL_REAR;
        pBot->botTransform.useSpecialTime = 600;
    }
    return ret;
}

/*
================
Bot_Think_SelectOperation_Transform

Lifts and turns the front and the rear
================
*/
static int Bot_Think_SelectOperation_Transform(StBotState *pBot)
{
    int use;

    Bot_Think_SelectOperation_Transform_calcLevel(pBot);
    pBot->botDance.command = DANCE_COMMAND_TRANSFORM;
    use = Bot_Think_SelectOperation_UseSpecial(pBot);
    if (use != DANCE_COMMAND_NONE) {
        pBot->botTransform.useSpecial = use;
    }
    pBot->think_state = THINK_JUMP_BOT_DANCEOPERATION;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Frontdance

Only the front
================
*/
static int Bot_Think_SelectOperation_Frontdance(StBotState *pBot)
{
    int use;

    Bot_Think_SelectOperation_Transform_calcLevel(pBot);
    pBot->botDance.command = DANCE_COMMAND_FRONTDANCE;
    use = Bot_Think_SelectOperation_UseSpecial(pBot);
    if (use != DANCE_COMMAND_NONE) {
        pBot->botTransform.useSpecial = use;
    }
    pBot->think_state = THINK_JUMP_BOT_DANCEOPERATION;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_SelectOperation_Beddance

Only the rear. Here it forgets a special trick again unless one is still giving more points.
================
*/
static int Bot_Think_SelectOperation_Beddance(StBotState *pBot)
{
    int use;

    Bot_Think_SelectOperation_Transform_calcLevel(pBot);
    pBot->botDance.command = DANCE_COMMAND_BEDDANCE;
    use = Bot_Think_SelectOperation_UseSpecial(pBot);
    if (use != DANCE_COMMAND_NONE) {
        pBot->botTransform.useSpecial = use;
    }
    if (!BedDance_IsBonus(pBot->ID)) {
        pBot->botTransform.useSpecial = 0;
    }
    pBot->think_state = THINK_JUMP_BOT_DANCEOPERATION;
    return BOT_STATUS_CONTINUE;
}

static int RecoverTime = 30;

/*
================
Bot_Think_SelectFailOperation

Lets the program make mistakes: about once in six tries it fails for half a second, in one of three ways (`failFlag`). As long as two or more wheels
would have to hop just now, the time runs.
================
*/
static int Bot_Think_SelectFailOperation(StBotState *pBot)
{
    int failType = 0;
    int cnt = 0;
    int jumpOn = 0;

    for (cnt = 0; cnt < 4; cnt++) {
        if (IsJumpOnTimingOfCarobj(pBot->p_Car, cnt)) {
            jumpOn++;
        }
    }
    if (pBot->failTime && jumpOn >= 2) {
        pBot->failTime--;
        if (pBot->failTime <= 0) {
            pBot->failTime = 0;
            pBot->failFlag = 0;
            pBot->think_state++;
            return BOT_STATUS_CONTINUE;
        }
    } else {
        if ((pDefaultGC->fw.counter & 60) / 60) {
            if (RndGen() % 6 == 0) {
                failType = 1 << RndGen() % 3;
                pBot->failTime = 30;
            }
        }
    }
    if (failType & 0x01) {
        pBot->failFlag |= 0x01;
    }
    if (failType & 0x02) {
        pBot->failFlag |= 0x02;
    }
    if (failType & 0x04) {
        pBot->failFlag |= 0x04;
    }
    if (pBot->failTime <= 0) {
        if (jumpOn >= 3) {
            pBot->failFlag = 0;
        }
    }
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

static int (*selectOperation_jump[])() = {
    Bot_Think_SelectOperation_Dummy, Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Rearhop,
    Bot_Think_SelectOperation_FourWheelhop, Bot_Think_SelectOperation_FourWheelhop,
    Bot_Think_SelectOperation_DiagonalhopL, Bot_Think_SelectOperation_DiagonalhopR,
    Bot_Think_SelectOperation_Sidehop, Bot_Think_SelectOperation_Frontback, Bot_Think_SelectOperation_Frontback,
    Bot_Think_SelectOperation_Frontback, Bot_Think_SelectOperation_Frontback, Bot_Think_SelectOperation_Rotation,
    Bot_Think_SelectOperation_Rotation2, Bot_Think_SelectOperation_FrontbackSeeSaw,
    Bot_Think_SelectOperation_FrontbackSeeSaw, Bot_Think_SelectOperation_SideSeeSaw,
    Bot_Think_SelectOperation_RtwRotation, Bot_Think_SelectOperation_RandomRotation,
    Bot_Think_SelectOperation_Transform, Bot_Think_SelectOperation_Frontdance, Bot_Think_SelectOperation_Beddance,
    Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Fronthop,
    Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Fronthop,
    Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Rearhop,
    Bot_Think_SelectOperation_SideFinish, Bot_Think_SelectOperation_Fronthop, Bot_Think_SelectOperation_Fronthop,
    NULL
};

/*
================
Bot_Think_SelectOperation

What to do in the dance step that is asked for
================
*/
static int Bot_Think_SelectOperation(StBotState *pBot)
{
    selectOperation_jump[pBot->target_subject](pBot);
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_DanceOperation

Turns the command into the buttons that a player would press. A mistake presses none.
================
*/
static int Bot_Think_DanceOperation(StBotState *pBot)
{
    long switchButton = 0;

    switch (pBot->botDance.command) {
    case DANCE_COMMAND_FRONTHOP:
        switchButton |= SCE_PADRup;
        break;
    case DANCE_COMMAND_REARHOP:
        switchButton |= SCE_PADRdown;
        break;
    case DANCE_COMMAND_FOURHOP:
        if (pBot->target_subject == PERF_DANCEEVENT_FOURWHEELHOP) {
            switchButton |= SCE_PADRup | SCE_PADRdown;
        }
        if (pBot->target_subject == PERF_DANCEEVENT_PANCAKE) {
            switchButton |= SCE_PADL1 | SCE_PADL2 | SCE_PADR1 | SCE_PADR2;
        }
        break;
    case DANCE_COMMAND_RIGHTHOP:
        switchButton |= SCE_PADRright;
        break;
    case DANCE_COMMAND_LEFTHOP:
        switchButton |= SCE_PADRleft;
        break;
    case DANCE_COMMAND_FRONTRIGHT:
        switchButton |= SCE_PADL2;
        break;
    case DANCE_COMMAND_FRONTLEFT:
        switchButton |= SCE_PADL1;
        break;
    case DANCE_COMMAND_REARRIGHT:
        switchButton |= SCE_PADR2;
        break;
    case DANCE_COMMAND_REARLEFT:
        switchButton |= SCE_PADR1;
        break;
    }
    if (pBot->failFlag & 0x04) {
        RndGen();    // nothing reads the number
        pBot->failFlag = 0;
        switchButton = 0;
    }
    if (pBot->failFlag & 0x02) {
        switchButton = 0;
    }
    pBot->botDance.pad_state = switchButton;
    pBot->think_state = THINK_JUMP_BOT_PROCESSEND;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_DanceOperation_DeadLock

Nothing to do
================
*/
static int Bot_Think_DanceOperation_DeadLock(StBotState *pBot)
{
    pBot->think_state++;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_TransformOperation

The same for the steps in which the front and the rear are moved: puts both to the stages that it wants, no further than its car can, and lets them
turn. A stick is pressed for a special trick.
================
*/
static int Bot_Think_TransformOperation(StBotState *pBot)
{
    int switchButton = 0;
    int flevel;
    int rlevel;
    int fenableRot = 0;
    int renableRot = 0;
    StPARTSIF *pPartsIf;
    int ret;    // our name

    switch (pBot->botTransform.useSpecial) {
    case DANCE_COMMAND_USESPECIAL_FRONT:
        switchButton = 0x0200;    // the left stick
        break;
    case DANCE_COMMAND_USESPECIAL_REAR:
        switchButton = 0x0400;    // the right stick
        break;
    }
    switch (pBot->botDance.command) {
    case DANCE_COMMAND_TRANSFORM:
        renableRot = 1;
        fenableRot = 1;
        break;
    case DANCE_COMMAND_FRONTDANCE:
        pBot->botTransform.valiablesRear = 0.0f;
        fenableRot = 1;
        break;
    case DANCE_COMMAND_BEDDANCE:
        pBot->botTransform.valiablesFront = 0.0f;
        renableRot = 1;
        break;
    }

    rlevel = 0;
    flevel = 0;
    if (pBot->isCpu) {
        pPartsIf = TableInterface_Parts(TableInterface_Car(pBot->ID));
        flevel = pBot->botTransform.valiablesFront;
        if (flevel > pPartsIf->frontCustom) {
            flevel = pPartsIf->frontCustom;
        }
        rlevel = pBot->botTransform.valiablesRear;
        if (rlevel > pPartsIf->rearCustom) {
            rlevel = pPartsIf->rearCustom;
        }
        ret = SetCarTransformBlocking(pBot->ID, 0);
        if (ret) {
            flevel = ret;
        }
        SetCarTransformPosition(pBot->ID, 0, flevel, pPartsIf->frontEndCustom, 1);
        ret = SetCarTransformBlocking(pBot->ID, 1);
        if (ret) {
            rlevel = ret;
        }
        SetCarTransformPosition(pBot->ID, 1, rlevel, pPartsIf->rearEndCustom, 1);
        if (fenableRot == 1) {
            SetCarTransformRotation(pBot->ID, 0, pBot->botTransform.rotActF);
        }
        if (renableRot == 1) {
            SetCarTransformRotation(pBot->ID, 1, pBot->botTransform.rotActR);
        }
    }
    pBot->botTransform.valiablesFront = flevel;
    pBot->botTransform.valiablesRear = rlevel;
    pBot->botDance.pad_state = switchButton;
    pBot->think_state = THINK_JUMP_BOT_PROCESSEND;
    return BOT_STATUS_CONTINUE;
}

/*
================
Bot_Think_ProcessEnd

The last step. In those in which the front and the rear are moved, it lets go of them again: the push of this picture has already moved them.
================
*/
static int Bot_Think_ProcessEnd(StBotState *pBot)
{
    StPARTSIF *pPartsIf;

    pPartsIf = TableInterface_Parts(TableInterface_Car(pBot->ID));
    switch (pBot->target_subject) {
    case PERF_DANCEEVENT_TRANSFORM:
    case PERF_DANCEEVENT_FRONTDANCE:
    case PERF_DANCEEVENT_BEDDANCE:
        SetCarTransformPosition(pBot->ID, 0, 0, pPartsIf->frontEndCustom, 0);
        SetCarTransformPosition(pBot->ID, 1, 0, pPartsIf->rearEndCustom, 0);
        break;
    }
    pBot->think_state = THINK_JUMP_BOT_CHECK;
    return BOT_STATUS_END;
}

/*
================
bot_Init

How the program plays a player: by the level of the opponent in this part of the game
================
*/
static int bot_Init(int playerID, StBotState *bot)
{
    StMODEIF *mif;
    StLevelData *pLevel;

    mif = TableInterface_Mode();
    memset(bot, 0, sizeof(StBotState));
    bot->isCpu = TableInterface_IsCPU(playerID);
    if (mif->gameMode == GT_GAMEMODE_SCENARIO) {
        pLevel = GetGameTable(mif->gameMode, mif->gamePlay, mif->scenario.area, mif->scenario.stage);
    } else {
        pLevel = GetGameTable(mif->gameMode, mif->gamePlay, mif->arcade.mode, mif->arcade.playCount);
    }
    if (playerID == 1) {    // both arms are the same in the original
        bot->pCarLev = TableInterface_GetEnemyCarLevel(pLevel->enmLevel);
    } else {
        bot->pCarLev = TableInterface_GetEnemyCarLevel(pLevel->enmLevel);
    }
    return 1;
}

/*
================
Bot_StateReset

No button pressed
================
*/
int Bot_StateReset(StBotState *pBot)
{
    pBot->botDance.pad_state = 0;
    return 1;
}

static int (*think_jump[])() = {
    Bot_Think_Check, Bot_Think_CheckPosture, Bot_Think_CheckTouchGround, Bot_Think_CheckDown,
    Bot_Think_CheckTransform, Bot_Think_CheckDamage, Bot_Think_CheckBattery, Bot_Think_StageSubject,
    Bot_Think_StatePlayer, Bot_Think_ThinkModify, Bot_Think_SelectFailOperation, Bot_Think_SelectOperation,
    Bot_Think_DanceOperation_DeadLock, Bot_Think_DanceOperation, Bot_Think_TransformOperation,
    Bot_Think_ProcessEnd, NULL
};

/*
================
Bot_Think_IsBot

Whether the program plays this player
================
*/
int Bot_Think_IsBot(StBotState *pBot)
{
    return pBot->isCpu;
}

/*
================
Bot_Think_StartWait

1 as long as it has to wait at the beginning
================
*/
int Bot_Think_StartWait(StBotState *pBot)
{
    int wait = 0;

    pBot->startWait--;
    if (pBot->startWait > 0) {
        Bot_StateReset(pBot);
        wait = 1;
    }
    if (!wait) {
        pBot->startWait = 0;
    }
    return wait;
}

/*
================
Bot_Think

Thinks for each player that the program plays: all steps of `think_jump` in every picture
================
*/
int Bot_Think(void)
{
    int cnt;

    for (cnt = 0; cnt < 2; cnt++) {
        if (!Bot_Think_IsBot(&gBotState[cnt])) {
            continue;
        }
        if (Bot_Think_StartWait(&gBotState[cnt]) == 1) {
            continue;
        }
        while (think_jump[gBotState[cnt].think_state](&gBotState[cnt]) != BOT_STATUS_END) {
        }
    }
    return 1;
}

/*
================
bot_GetPad
================
*/
int bot_GetPad(void)
{
    return 1;
}

/*
================
Bot_GetPad

The buttons that the program presses for a player
================
*/
int Bot_GetPad(int playerID)
{
    StBotState *pBot;    // our name: the functions around this one have it

    pBot = &gBotState[playerID];
    return pBot->botDance.pad_state;
}

/*
================
Bot_Create
================
*/
void Bot_Create(StBotState **ppBot)
{
    StBotState *ptr;

    ptr = Qalloc(sizeof(StBotState));
    memset(ptr, 0, sizeof(StBotState));
    *ppBot = ptr;
}

/*
================
Bot_Destroy
================
*/
void Bot_Destroy(StBotState *pBot)
{
    if (pBot) {
        Qfree(pBot);
    }
}

/*
================
Bot_Init
================
*/
int Bot_Init(void)
{
    int cnt;

    for (cnt = 0; cnt < 2; cnt++) {
        bot_Init(cnt, &gBotState[cnt]);
        gBotState[cnt].ID = cnt;
    }
    return 1;
}

/*
================
Bot_Delete

Nothing to free
================
*/
int Bot_Delete(void)
{
    return 1;
}

/*
================
Bot_Target

Where the program finds the dance step that is asked for, both cars and both players' points
================
*/
int Bot_Target(int *mode, StCAROBJ *p1_Car, int *p1_point, StCAROBJ *p2_Car, int *p2_point)
{
    gBotState[0].mode = mode;
    gBotState[0].p_point = p1_point;
    gBotState[0].p_Car = p1_Car;
    gBotState[1].mode = mode;
    gBotState[1].p_point = p2_point;
    gBotState[1].p_Car = p2_Car;
    return 1;
}

/*
================
Bot_ThinkStop

Stops the program's thinking, or lets it begin again, after a bit more than a second
================
*/
int Bot_ThinkStop(int on)
{
    int cnt;
    StBotState *pBot;    // our name: the functions above have it

    for (cnt = 0; cnt < 2; cnt++) {
        pBot = &gBotState[cnt];
        pBot->thinkStop = on;
        if (!on) {
            memset(&pBot->botDance, 0, sizeof(StBotState_Dance));
            pBot->maxPitch = pBot->maxRoll = 0.0f;
            pBot->startWait = 70;
        }
    }
    return 1;
}
