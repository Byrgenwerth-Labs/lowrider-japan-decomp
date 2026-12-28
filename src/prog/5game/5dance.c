// 5dance.c -- the dance: what the players do with the sticks, the parts of the cars that lift and turn, the points for it, and the steps of the scene

#include "common.h"
#include "baselib/sysv/sg.h"

static StCommandScript *ScriptParts_AnalyzeTwoProc(long playKey, StCommandSequencer *pCSeq);
static int ScriptParts_Analyze(long keyCode, StCommandSequencer *pCSeq, int actionPoint);
static int GetAnimationTable(StGamePlayer *pPlayer, int actionPoint, int currentParts, int type);
static void transform_job_damagerate(StGamePlayer *pPlayer, int actionPoint, int actionNo);
static void transform_job(StGamePlayer *pPlayer);
static void transform_job4(StGamePlayer *pPlayer);
static void transform_job3(StGamePlayer *pPlayer);
static void update_job(StGamePlayer *pPlayer);
static void view_Sparks_Request(StGamePlayer *pPlayer, int parts);
static int view_Sparks(StGamePlayer *pPlayer);
static void key_job_successProc2(StGamePlayer *pPlayer, StCommandSequencer *pComSeq, int actionPoint);
static void key_job2_transform_level(StGamePlayer *pPlayer, int digKey, int actionPoint);
static void key_job2_transform_rotation(StGamePlayer *pPlayer, int anaKey, int actionPoint);
static void key_job2(StGamePlayer *pPlayer, int anaKey, int digKey);
static int switch_job(StGamePlayer *pPlayer, int target);
static void switch_job_loop(StGamePlayer *pPlayer, int target);
static void anim_framework_addPower(StGamePlayer *pPlayer, int actionPoint);
static void anim_framework_addPower_loop(StGamePlayer *pPlayer, int actionPoint, int fr);
static void anim_framework_appendObject(StMKF *Mkf, StGamePlayer *pPlayer, int modelCnt, int actionPoint);
static void anim_framework_appendObject_loop(StMKF *Mkf, StGamePlayer *pPlayer, int modelCnt, int actionPoint);
static void anim_framework(StGamePlayer *pGamePlayer);
static int ord_framework(StGameMaster *pGameMaster);
static void ViewDamagetAndBattery(StGamePlayer *pPlayer);
static int AddingPointToPlayer(StGamePlayer *pPlayer, int fr);
static int AddingPointToPlayer2(StGamePlayer *pPlayer, int fr);
static void PointCounting(StGamePlayer *pGamePlayer, int fr);
static int Counting_PlayerPts(StGamePlayer *pPlayer);
static int Counting_PlayerPts2(StGamePlayer *pPlayer);
static int gameState_gamePlay_Do_frameWork(StGameMaster *pGameMaster);
static int TransformAttenuation(StGameMaster *pGameMaster);
static void EffectInner(StSpecialFeats_Table *pFeat);
static void ResetTransformRotation(void);
static void SetDispInfoData(StGamePlayer *pPlayer, StSpecialFeats_Table *pFeat, int *item);
static void BedDance_GameStart(void);
static int GamePlayer_Reset(StGamePlayer *pGamePlayer);
static int GamePlayer_Setup(StGamePlayer *pGamePlayer);
static int GamePlayer_Destroy(int playerIdx, StGamePlayer *pGamePlayer);
static int ScriptAnimation_Setup(StGamePlayer *pGamePlayer);
static int ScriptAnimation_Destroy(StGamePlayer *pGamePlayer);
static int GamePlayer_Init(StGamePlayer *pGamePlayer);
static int GamePlayer_Delete(int playerIdx, StGamePlayer *pGamePlayer);
static int GameView_Setup(StGameMaster *pGameMaster);
static int GameView_Delete(StGameMaster *pGameMaster);
static int AttachPadtoCar_Clear(StCAROBJ *pCarObj);
static int AttachPadtoCar_SimpleHopSwitch(unsigned long *padKey, StCAROBJ *pCarObj);
static int AttachPadtoCar_CombinationSwitch(unsigned long *padKey, StCAROBJ *pCarObj);
static void AttachPadtoCar(int playerID, StCAROBJ *pCarObj);
static int CalcJumpProof(StGamePlayer *pPlayer, StCAROBJ *pCar);
static void CalcWeight(StGamePlayer *pPlayer, StCAROBJ *pCar);
static int gameState_gameInit(StGameMaster *pGameMaster);
static int gameState_gameWait(StGameMaster *pGameMaster);
static int gameState_gamePlay_PreDo(StGameMaster *pGameMaster);
static int gameState_gamePlay_Do(StGameMaster *pGameMaster);
static int gameState_gamePlay_PostDo(StGameMaster *pGameMaster);
static int gameState_gameAfter(StGameMaster *pGameMaster);
static int gameState_gameReset(StGameMaster *pGameMaster);
static int gameState_gameEnd(StGameMaster *pGameMaster);

static StCommandScript CommandScriptFront[64] = {
    {
        0, 0, 0,
        {
            { 0, 1 << EnSP_LANALOGDOWN, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGUP, 0, 45 },
            { 0, 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN, 0, 45 }
        }
    },
    {
        1, 0, 0,
        {
            { 0, 1 << EnSP_LANALOGUP, 0, 45 },
            { 0, 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGUP, 0, 45 }
        }
    },
    {
        2, 0, 0, {
            { 0, 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGRIGHT, 0, 45 }
        }
    },
    {
        3, 0, 0, {
            { 0, 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGLEFT, 0, 45 }
        }
    },
    { -1, 1 << 31, 0, { { 0 } } },
    {
        5, 0, 0,
        {
            { 0, 1 << EnSP_RANALOGDOWN, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN, 0, 45 }
        }
    },
    {
        6, 0, 0,
        {
            { 0, 1 << EnSP_RANALOGUP, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP, 0, 45 }
        }
    },
    { -1, 1 << 31, 0, { { 0 } } }
};
static StCommandScript CommandScriptRear[64] = {
    {
        5, 0, 0,
        {
            { 0, 1 << EnSP_RANALOGDOWN, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN, 0, 45 }
        }
    },
    {
        6, 0, 0,
        {
            { 0, 1 << EnSP_RANALOGUP, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGUP, 0, 45 }
        }
    },
    {
        7, 0, 0, {
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGLEFT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGRIGHT, 0, 45 }
        }
    },
    {
        8, 0, 0, {
            { 0, 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGRIGHT, 0, 45 },
            { 0, 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGLEFT, 0, 45 }
        }
    },
    { -1, 1 << 31, 0, { { 0 } } }
};
static StGamePlayer tPlayer[2] = {
    {
        0, 0, { 0 }, 0, 0, { 0 }, { 0 }, { 0 }, { 0.0f }, { 0.0f }, { 0.0f }, { 0 }, { 4, 5 }, { 0 }, { 0 }, { 0 },
        { 0 }, { 4, 5 }, { 1.0f, 1.0f }, { 0.0f }, { -250.0f }, { 0.0f, -0.17365f, 0.0f, 0.98481f }, { 0.0f },
        { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, 0.0002f, 0.0002f, 0.0002f, 0.0002f,
        { 0 }, { 0 }, { 0 }, { { 0 } },
        {
            0, 0, 0, NULL, 0, 0, { 0 }, 0, { { NULL } }, { { NULL } }, { { NULL } }, 0, NULL, 0, NULL, 0, NULL, 0,
            NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL
        },
        { { 0 } }, 0, NULL, { { 0 }, { 0 }, { 0.0f }, 0, 0, { 0 }, { 0 }, { 0 }, 0, 0, 0, 0 }
    },
    {
        1, 0, { 0 }, 0, 0, { 0 }, { 0 }, { 0 }, { 0.0f }, { 0.0f }, { 0.0f }, { 0 }, { 4, 5 }, { 0 }, { 0 }, { 0 },
        { 0 }, { 4, 5 }, { 1.0f, 1.0f }, { 0.0f }, { 250.0f }, { 0.0f, 0.17365f, 0.0f, 0.98481f }, { 0.0f },
        { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, 0.0002f, 0.0002f, 0.0002f, 0.0002f,
        { 0 }, { 0 }, { 0 }, { { 0 } },
        {
            0, 0, 0, NULL, 0, 0, { 0 }, 0, { { NULL } }, { { NULL } }, { { NULL } }, 0, NULL, 0, NULL, 0, NULL, 0,
            NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL
        },
        { { 0 } }, 0, NULL, { { 0 }, { 0 }, { 0.0f }, 0, 0, { 0 }, { 0 }, { 0 }, 0, 0, 0, 0 }
    }
};
static int tLoader = 0;
static StTransformPointIF transDisp[2];
StGameMaster tGameMaster;

/*
================
ScriptParts_AnalyzeTwoProc

Goes on with the scripts that fit so far (`activeScript`): those that don't continue with these directions of the stick are dropped.
Returns NULL when none is left.
================
*/
static StCommandScript *ScriptParts_AnalyzeTwoProc(long playKey, StCommandSequencer *pCSeq)
{
    StCommandScript *pScript = NULL;
    int count;
    int find = 0;
    int prevScrKey;
    StScriptParts *scrParts;    // our name: ScriptParts_Analyze() has it

    // BUG: a dropped script stays in the list as NULL, and the next call reads through it. The script that is returned is the last one of the list, dropped or not
    for (count = 0; count < pCSeq->activeCount; count++) {
        pScript = pCSeq->activeScript[count];
        scrParts = &pScript->scriptParts[pCSeq->currentCommand];
        if (playKey == scrParts->keyCode) {
            pCSeq->prevCommand = pCSeq->currentCommand;
            find = 1;
        } else {
            prevScrKey = pCSeq->currentCommand - 1;
            scrParts = &pScript->scriptParts[prevScrKey];
            if (playKey == scrParts->keyCode) {
                pCSeq->prevCommand = pCSeq->currentCommand;
                find = 1;
            } else {
                pCSeq->activeScript[count] = NULL;
            }
        }
    }
    if (!find) {
        pScript = NULL;
        pCSeq->prevCommand = -1;
    }
    return pScript;
}

/*
================
ScriptParts_Analyze

Compares what a stick does with the scripts of `pCSeq`, one step of a script after the other. The left stick counts for the front (`actionPoint` 0),
the right one for the rear. Returns 1 while a script is being played, 2 when one is complete (`successScript` is its number), 4 when it took too long,
6 when nothing has begun.
================
*/
static int ScriptParts_Analyze(long keyCode, StCommandSequencer *pCSeq, int actionPoint)
{
    StCommandScript *pScript;
    StCommandScript *pCurrentScript;
    StScriptParts *scrParts;
    int playKey;
    int count;
    int find;

    if (pCSeq->currentCommand == 0 && keyCode == 0) {
        pCSeq->activeCount = 0;
        return 6;
    }
    playKey = actionPoint == 1 ? keyCode & 0xF00 : keyCode & 0xF0;
    if (pCSeq->activeCount != 0) {
        pCurrentScript = ScriptParts_AnalyzeTwoProc(playKey, pCSeq);
        if (!pCurrentScript) {
            pCSeq->currentCommand = 0;
            pCSeq->currentTime = 0;
            pCSeq->scriptWait = 0;
            pCSeq->activeCount = 0;
            return 4;
        }
    } else {
        count = 0;
        find = 0;
        pCSeq->prevCommand = -1;
        pCurrentScript = NULL;
        while (!(pCSeq->script[count].suffix & 1 << 31)) {
            pScript = &pCSeq->script[count];
            scrParts = &pScript->scriptParts[pCSeq->currentCommand];
            if (scrParts->playTime == 0) {
                break;
            }
            if (playKey == scrParts->keyCode) {
                pCSeq->activeScript[find] = pScript;
                pCSeq->successScript = -1;
                pCurrentScript = pScript;
                find++;
            }
            count++;
        }
        pCSeq->activeCount = find;
        if (find == 0) {
            return 6;
        }
    }

    scrParts = &pCurrentScript->scriptParts[pCSeq->currentCommand];
    if (pCSeq->prevCommand != -1) {
        scrParts = &pCurrentScript->scriptParts[pCSeq->prevCommand];
    }
    pCSeq->currentTime++;
    if (pCSeq->currentTime < scrParts->startTime && pCSeq->scriptWait != 1) {
        pCSeq->scriptWait = 1;
        return 6;
    }
    if (playKey == scrParts->keyCode) {
        pCSeq->currentCommand++;
        pCSeq->currentTime = 0;
        pCSeq->scriptWait = 0;
        if (pCurrentScript->scriptParts[pCSeq->currentCommand].playTime == 0) {
            pCSeq->currentCommand = 0;
            pCSeq->successScript = pCurrentScript->scriptID;
            return 2;
        }
    }
    if (pCSeq->currentTime > scrParts->playTime) {
        pCSeq->currentCommand = 0;
        pCSeq->currentTime = 0;
        pCSeq->scriptWait = 0;
        pCSeq->activeCount = 0;
        return 4;
    }
    return 1;
}

/*
================
GetAnimationTable

The number of the animation that moves a part of the player's car: `actionPoint` 0 the front, 1 the rear, `currentParts` the stage of it
================
*/
static int GetAnimationTable(StGamePlayer *pPlayer, int actionPoint, int currentParts, int type)
{
    StCarAnimSet animSet;

    animSet.carID = pPlayer->carView.carID;
    animSet.actionPoint = actionPoint;
    animSet.frontEndKind = pPlayer->carView.EndCustom[0];
    animSet.rearEndKind = pPlayer->carView.EndCustom[1];
    animSet.level = currentParts;
    animSet.target = type;
    return GetAnimationCarTable(animSet);
}

/*
================
transform_job_damagerate

A stage that the player holds against its end is overloaded more and more, and then its damage grows, too. Both go up to 1.
================
*/
static void transform_job_damagerate(StGamePlayer *pPlayer, int actionPoint, int actionNo)
{
    int targetAction = actionNo;

    if (pPlayer->value[actionPoint] != 0.0f) {
        pPlayer->action_overload[targetAction] += 0.008f;
        if (pPlayer->action_overload[targetAction] < 0.001f) {
            pPlayer->action_overload[targetAction] = 0.0f;
        }
        if (pPlayer->action_overload[targetAction] > 1.0f) {
            pPlayer->action_overload[targetAction] = 1.0f;
            pPlayer->action_damage[targetAction] += 0.004f;
            if (pPlayer->action_damage[targetAction] > 1.0f) {
                pPlayer->action_damage[targetAction] = 1.0f;
            }
        }
    }
}

/*
================
transform_job

Moves the front and the rear of the car up or down by one stage until they are where the player wants them (`value`).
`action_switch` of an animation: 1 it runs, 2 backwards
================
*/
static void transform_job(StGamePlayer *pPlayer)
{
    int actionPoint = 0;

    for (actionPoint = 0; actionPoint < 2; actionPoint++) {
        int playAnim = pPlayer->value[actionPoint];

        if (playAnim != pPlayer->current_parts[actionPoint]) {
            if (pPlayer->current_parts[actionPoint] >= playAnim) {
                pPlayer->current_parts[actionPoint]--;
                if (pPlayer->current_parts[actionPoint] < 0) {
                    pPlayer->current_parts[actionPoint] = 0;
                }
                playAnim = GetAnimationTable(pPlayer, actionPoint, pPlayer->current_parts[actionPoint], 0);
                pPlayer->action_switch[playAnim] |= 1;
                pPlayer->action_switch[playAnim] |= 2;
            } else {
                playAnim = GetAnimationTable(pPlayer, actionPoint, pPlayer->current_parts[actionPoint], 0);
                pPlayer->action_switch[playAnim] |= 1;
                pPlayer->action_switch[playAnim] &= ~2;
                pPlayer->current_parts[actionPoint]++;
            }
        } else {
            playAnim = GetAnimationTable(pPlayer, actionPoint, playAnim, 0);
            transform_job_damagerate(pPlayer, actionPoint, playAnim);
        }
    }
}

/*
================
transform_job4

Does nothing. Nothing in the game calls it.
================
*/
static void transform_job4(StGamePlayer *pPlayer)
{
}

/*
================
transform_job3

Turns the part that can spin, at the front (stage 3) and at the rear (stage 4), the way that `rotvalue` says, and stops it when that is 0
================
*/
static void transform_job3(StGamePlayer *pPlayer)
{
    int actionPoint;
    int actionNo;
    float playAnim;
    int target;

    for (actionPoint = 0; actionPoint < 2; actionPoint++) {
        playAnim = pPlayer->rotvalue[actionPoint];
        switch (actionPoint) {
        case 0:
        default:
            target = 3;
            break;
        case 1:
            target = 4;
            break;
        }
        actionNo = GetAnimationTable(pPlayer, actionPoint, target, 0);
        if (playAnim != 0.0f) {
            if (playAnim > 0.01f) {
                pPlayer->action_switch[actionNo] |= 1;
                pPlayer->action_switch[actionNo] &= ~2;
            } else if (playAnim < -0.01f) {
                pPlayer->action_switch[actionNo] |= 1;
                pPlayer->action_switch[actionNo] |= 2;
            }
        } else {
            pPlayer->action_switch[actionNo] = 0;
        }
    }
}

/*
================
update_job

Remembers the stages of this picture for the next one
================
*/
static void update_job(StGamePlayer *pPlayer)
{
    int actionPoint;

    for (actionPoint = 0; actionPoint < 2; actionPoint++) {
        if (pPlayer->old_parts[actionPoint] != pPlayer->current_parts[actionPoint]) {
            pPlayer->old_parts[actionPoint] = pPlayer->current_parts[actionPoint];
        }
    }
}

/*
================
view_Sparks_Request

Sparks fly from the moving part `parts` of the car
================
*/
static void view_Sparks_Request(StGamePlayer *pPlayer, int parts)
{
    StMotionParts *pMot;
    StVector4 aPt;
    float wave;    // our name

    pMot = &pPlayer->motParts[parts];
    aPt = Obj3D_getWorldPos(&pPlayer->carView.targetCar->obj[pMot->parts_id]);
    wave = sinf(pDefaultGC->fw.counter);
    ReqSparkLauncher(aPt.x, aPt.y, aPt.z, -((wave * 0.35f + 0.55f) * PI), pDefaultGC->fw.counter * 2.0f);
}

/*
================
view_Sparks

Lets sparks fly from the parts that spin, at the front and at the rear, while they turn faster or against the stick.
Returns 0 when the car's effects are switched off (`viewFlag`, 0x01).
================
*/
static int view_Sparks(StGamePlayer *pPlayer)
{
    int actionCnt;
    int isSpark[2];
    float spark[2];
    float power[2];
    int sw[2];
    int cnt;

    if (!(pPlayer->carView.viewFlag & 0x01)) {
        return 0;
    }
    isSpark[0] = isSpark[1] = 0;
    for (cnt = 0; cnt < 2; cnt++) {
        StMKF *lmkf;
        int actionNo;
        int modCount = 0;
        int objCnt;
        int frontCnt = 0;
        int rearCnt = 0;

        spark[cnt] = InquireCarTransformRotationValue(pPlayer->playerID, cnt);
        power[cnt] = InquireCarTransformRotationPower(pPlayer->playerID, cnt);
        sw[cnt] = InquireCarTransformRotationSwitch(pPlayer->playerID, cnt);
        if (spark[cnt] > 0.0f && (sw[cnt] & 2)) {
            isSpark[cnt] = 1;
        }
        if (spark[cnt] < 0.0f && !(sw[cnt] & 2)) {
            isSpark[cnt] = 1;
        }
        if (isSpark[cnt] == 1) {
            actionNo = GetAnimationTable(pPlayer, cnt, cnt == 1 ? 4 : 3, 0);
            for (actionCnt = 0; actionCnt < pPlayer->carView.max_anim; actionCnt++) {
                if (actionCnt < GetAnimSeparator(pPlayer->carView.carID, 1)) {
                    lmkf = &pPlayer->carView.frontTargetMkf[frontCnt];
                    frontCnt++;
                } else {
                    lmkf = &pPlayer->carView.rearTargetMkf[rearCnt];
                    rearCnt++;
                }
                if (actionCnt != actionNo) {
                    modCount += lmkf->pHd->block;
                    continue;
                }
                for (objCnt = 0; objCnt < lmkf->pHd->block; objCnt++) {
                    if ((pDefaultGC->fw.counter & 60) == 60) {
                        if (!(RndGen() & lmkf->pHd->block)) {
                            view_Sparks_Request(pPlayer, modCount + objCnt);
                        }
                    }
                }
                modCount += lmkf->pHd->block;
            }
        }
    }
    return 1;
}

/*
================
view_Dragon

Does nothing. Nothing in the game calls it.
================
*/
void view_Dragon(StGamePlayer *pPlayer)
{
}

/*
================
BedDance_CarViewSetting

What of a player's car is shown and works: 0x01 sparks, 0x10 an empty battery makes it slow
================
*/
void BedDance_CarViewSetting(int playerID, int flag)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerID];
    pPlayer->carView.viewFlag = flag;
}

/*
================
key_job_successProc2

A complete script turns the front or the rear one way or the other. Only one of them can turn when the player dances with the other alone,
and none that isn't up far enough.
================
*/
static void key_job_successProc2(StGamePlayer *pPlayer, StCommandSequencer *pComSeq, int actionPoint)
{
    switch (pComSeq->successScript) {
    case 1:
    case 2:
    case 5:
    case 7:
        pPlayer->rotvalue[actionPoint] = 1.0f;
        break;
    case 0:
    case 3:
    case 6:
    case 8:
        pPlayer->rotvalue[actionPoint] = -1.0f;
        break;
    }
    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_FRONTDANCE:
        if (actionPoint == 1) {
            pPlayer->rotvalue[1] = 0.0f;
        }
        break;
    case PERF_DANCEEVENT_BEDDANCE:
        if (actionPoint == 0) {
            pPlayer->rotvalue[0] = 0.0f;
        }
        break;
    }
    if (actionPoint == 0) {
        if (pPlayer->parts_stage[0] < 4) {
            pPlayer->rotvalue[0] = 0.0f;
        }
    }
    if (actionPoint == 1) {
        if (pPlayer->parts_stage[1] < 5) {
            pPlayer->rotvalue[1] = 0.0f;
        }
    }
}

/*
================
key_job2_transform_level

Moves the stage that the player wants (`value`): L1 and L2 the front up and down, R1 and R2 the rear.
It stays between the lowest stage and the highest that the car has.
================
*/
static void key_job2_transform_level(StGamePlayer *pPlayer, int digKey, int actionPoint)
{
    int blockLevel;

    switch (actionPoint) {
    case 0:
    default:
        if (digKey & SCE_PADL1) {
            pPlayer->value[actionPoint] += pPlayer->parts_power[actionPoint];
        } else if (digKey & SCE_PADL2) {
            pPlayer->value[actionPoint] -= pPlayer->parts_power[actionPoint];
        }
        break;
    case 1:
        if (digKey & SCE_PADR1) {
            pPlayer->value[actionPoint] += pPlayer->parts_power[actionPoint];
        } else if (digKey & SCE_PADR2) {
            pPlayer->value[actionPoint] -= pPlayer->parts_power[actionPoint];
        }
        break;
    }
    blockLevel = SetCarTransformBlocking(pPlayer->playerID, actionPoint);
    if (blockLevel != 0) {
        pPlayer->value[actionPoint] = blockLevel;
    }
    if (pPlayer->value[actionPoint] > pPlayer->parts_stage[actionPoint]) {
        pPlayer->value[actionPoint] = pPlayer->parts_stage[actionPoint];
    }
    if (pPlayer->value[actionPoint] < -0.8f) {
        pPlayer->value[actionPoint] = -0.8f;
    }
    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_FRONTDANCE:
        if (actionPoint == 1) {
            pPlayer->value[1] = 0.0f;
            pPlayer->pts_method[1] = 0;
        }
        break;
    case PERF_DANCEEVENT_BEDDANCE:
        if (actionPoint == 0) {
            pPlayer->value[0] = 0.0f;
            pPlayer->pts_method[0] = 0;
        }
        break;
    }
}

/*
================
key_job2_transform_rotation

Reads a stick and turns the front or the rear with it, once that is up far enough (stage 3 at the front, 2 at the rear)
================
*/
static void key_job2_transform_rotation(StGamePlayer *pPlayer, int anaKey, int actionPoint)
{
    StCommandSequencer *pComSeq;
    int AnalyzeResult;
    char string[256];
    int isRotation;

    pComSeq = &pPlayer->commandSeq[actionPoint];
    isRotation = 0;
    AnalyzeResult = ScriptParts_Analyze(anaKey, pComSeq, actionPoint);
    memset(string, 0, sizeof(string));
    switch (actionPoint) {
    case 0:
    default:
        if (GetCarTransformLevel(pPlayer->playerID, actionPoint) >= 3) {
            isRotation = 1;
        }
        break;
    case 1:
        if (GetCarTransformLevel(pPlayer->playerID, actionPoint) >= 2) {
            isRotation = 1;
        }
        break;
    }
    if (isRotation == 1) {
        switch (AnalyzeResult) {
        case 6:
        default:
            memcpy(string, "Wait", 4);
            break;
        case 1:
            memcpy(string, "Play", 4);
            break;
        case 2:
            memcpy(string, "Success", 7);
            key_job_successProc2(pPlayer, pComSeq, actionPoint);
            break;
        case 3:
            memcpy(string, "Failure", 7);
            pPlayer->rotvalue[actionPoint] = 0.0f;
            break;
        case 4:
        case 5:
            memcpy(string, "TimeOut", 7);
            pPlayer->rotvalue[actionPoint] = 0.0f;
            break;
        }
    }
}

/*
================
key_job2

A player's sticks and buttons move the front and the rear of the car
================
*/
static void key_job2(StGamePlayer *pPlayer, int anaKey, int digKey)
{
    int actionPoint;

    for (actionPoint = 0; actionPoint < 2; actionPoint++) {
        key_job2_transform_rotation(pPlayer, anaKey, actionPoint);
        key_job2_transform_level(pPlayer, digKey, actionPoint);
    }
}

static int p1_value_old = 0;
static int p2_value_old = 0;

/*
================
pointDeviation

How many points more the first player has won since the last call than the second
================
*/
int pointDeviation(int p1_pts, int p2_pts)
{
    int p1_dev;
    int p2_dev;

    p1_dev = p1_pts - p1_value_old;
    p1_value_old = p1_pts;
    p2_dev = p2_pts - p2_value_old;
    p2_value_old = p2_pts;
    return p1_dev - p2_dev;
}

static float camera_spd = 0.0f;
static float pos_value = 0.5f;

/*
================
BedDance_CommonView

Moves the camera towards the player who wins points faster (`pos_value`, 0 to 1), and lets the announcer praise him now and then
================
*/
void BedDance_CommonView(void)
{
    StGameMaster *pGameMaster;
    StGameView *pGView;
    int foo;

    pGameMaster = &tGameMaster;
    pGView = &pGameMaster->gameView;
    if (tDanceCtrl.effectStop) {
        return;
    }
    if (pGameMaster->IsPlay != 1) {
        return;
    }
    if (pGView->IsActiveCamera == 0) {
        return;
    }
    foo = pointDeviation(pGameMaster->gamePlayer[0]->pts, pGameMaster->gamePlayer[1]->pts);
    if (foo != 0 && (pDefaultGC->fw.counter & 60) == 60) {
        MC_randamGood();
    }
    camera_spd += foo * 0.001f;
    if (camera_spd > 0.001f) {
        camera_spd = 0.001f;
    }
    if (camera_spd < -0.001f) {
        camera_spd = -0.001f;
    }
    pos_value += camera_spd * 2.0f;
    if (camera_spd != 0.0f) {
        if (camera_spd > 0.0001f) {
            camera_spd += -0.00001f;
        }
        if (camera_spd < -0.0001f) {
            camera_spd += 0.00001f;
        }
    }
    if (pos_value != 0.5f) {
        if (pos_value > 0.4999f) {
            camera_spd += -0.000004f;
        } else {
            camera_spd += 0.000004f;
        }
    }
    if (pos_value > 1.0f) {
        pos_value = 1.0f;
    }
    if (pos_value < 0.0f) {
        pos_value = 0.0f;
    }
    DanceCamera(pGView->targetCameraPath, pos_value);
    return;
}

/*
================
switch_job

Moves the animation `target` by its speed, as `action_switch` says. An almost empty battery makes it ten times slower. Returns always 1.
================
*/
static int switch_job(StGamePlayer *pPlayer, int target)
{
    float *targetPower;
    float *targetSpeed;    // our name: switch_job_loop() has it
    float batRate;
    float topSpeed;

    targetPower = &pPlayer->action_power[target];
    targetSpeed = &pPlayer->action_speed[target];
    topSpeed = *targetSpeed;
    batRate = GameCarCtrl_GetBatteryRate(pPlayer->playerID);
    if (pPlayer->carView.viewFlag & 0x10) {
        if (batRate < 0.05f) {
            topSpeed *= 0.1f;
        }
    }
    if (pPlayer->action_switch[target] & 1) {
        if (pPlayer->action_switch[target] & 2) {
            *targetPower -= topSpeed;
        } else {
            *targetPower += topSpeed;
        }
    }
    return 1;
}

/*
================
switch_job_loop

The same for a part that spins: it gets faster up to a limit, slower with an almost empty battery, and runs down when it is switched off
================
*/
static void switch_job_loop(StGamePlayer *pPlayer, int target)
{
    float *targetPower;
    float *targetSpeed;
    float batRate;
    float rotGain = 0.8f;
    float topSpeed = 0.04f;

    GameCarCtrl_GetCurrentDamage(pPlayer->playerID);
    GameCarCtrl_GetMaxDamage(pPlayer->playerID);
    targetPower = &pPlayer->action_lpower[target];
    targetSpeed = &pPlayer->action_speed[target];
    batRate = GameCarCtrl_GetBatteryRate(pPlayer->playerID);
    if (pPlayer->carView.viewFlag & 0x10) {
        if (batRate < 0.05f) {
            rotGain *= 0.2f;
        }
    }
    if (pPlayer->action_switch[target] & 1) {
        if (pPlayer->action_switch[target] & 2) {
            *targetPower -= *targetSpeed * rotGain;
        } else {
            *targetPower += *targetSpeed * rotGain;
        }
        if (*targetPower > topSpeed) {
            *targetPower = topSpeed;
        }
        if (*targetPower < -topSpeed) {
            *targetPower = -topSpeed;
        }
    } else {
        if (*targetPower != 0.0f) {
            if (*targetPower > 0.001f) {
                *targetPower -= 0.0001f;
            }
            if (*targetPower < -0.001f) {
                *targetPower += 0.0001f;
            }
            if (*targetPower < 0.001f && *targetPower > -0.001f) {
                *targetPower = 0.0f;
            }
        }
    }
}

/*
================
SetCarTransformFinalCustom

Which special part the car has at the front (`fr` 0) or at the rear (1)
================
*/
void SetCarTransformFinalCustom(int playerID, int fr, int type)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerID];
    pPlayer->carView.EndCustom[fr] = type;
}

static float tempPower[4] = { 0.0f };

/*
================
SetCarTransformPosition

Moves the front (`fr` 0) or the rear (1) of a car to a stage from outside, not by its player: with `active` it is lifted until `level`,
without it nothing pushes it. The last stage, 5 at the front and 6 at the rear, turns.
================
*/
void SetCarTransformPosition(int pID, int fr, int level, int type, int active)
{
    StGamePlayer *pPlayer;
    int blockLevel;

    pPlayer = tGameMaster.gamePlayer[pID];
    SetCarTransformFinalCustom(pID, fr, type);
    if (active) {
        pPlayer->IsDebugSwitch[fr] = 1;
        tempPower[fr] = level;
    } else {
        pPlayer->IsDebugSwitch[fr] = 0;
        tempPower[fr] = 0.0f;
    }
    pPlayer->targetLevel[fr] = level;
    if (fr == 0 && level >= 5) {
        if (pPlayer->IsDebugSwitch[fr]) {
            pPlayer->rotvalue[fr] += tempPower[fr];
            if (pPlayer->rotvalue[fr] > pPlayer->targetLevel[fr]) {
                pPlayer->rotvalue[fr] = pPlayer->targetLevel[fr];
            }
        }
    } else if (fr == 1 && level >= 6) {
        if (pPlayer->IsDebugSwitch[fr]) {
            pPlayer->rotvalue[fr] += tempPower[fr];
            if (pPlayer->rotvalue[fr] > pPlayer->targetLevel[fr]) {
                pPlayer->rotvalue[fr] = pPlayer->targetLevel[fr];
            }
        }
    } else {
        if (pPlayer->IsDebugSwitch[fr]) {
            pPlayer->value[fr] += tempPower[fr];
            if (pPlayer->value[fr] > pPlayer->targetLevel[fr]) {
                pPlayer->value[fr] = pPlayer->targetLevel[fr];
            }
        }
        blockLevel = SetCarTransformBlocking(pPlayer->playerID, fr);
        if (blockLevel != 0) {
            pPlayer->value[fr] = blockLevel;
        }
    }
}

/*
================
SetCarTransformRotation

Turns the front or the rear: above 0 one way, below 0 the other, 0 stops it
================
*/
void SetCarTransformRotation(int playerID, int fr, float rot)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerID];
    pPlayer->rotvalue[fr] = rot;
}

/*
================
SetCarTransFormResetRotation

Stops the part that turns, at the front or at the rear, and puts it back at once
================
*/
void SetCarTransFormResetRotation(int pID, int fr)
{
    StGamePlayer *pPlayer;
    int rotateTarget;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[pID];
    rotateTarget = 3;
    if (fr == 1) {
        rotateTarget = 4;
    }
    actionNo = GetAnimationTable(pPlayer, fr, rotateTarget, 0);
    pPlayer->rotvalue[fr] = 0.0f;
    pPlayer->rot_parts[fr] = 0;
    pPlayer->action_lpower[actionNo] = 0.0f;
    pPlayer->action_lvalue[actionNo] = 0.0f;
    pPlayer->action_value[actionNo] = 0.0f;
    pPlayer->action_switch[actionNo] = 0;
}

/*
================
GetCarTransformLevel

The stage to which the player lifts the front (`fr` 0) or the rear (1)
================
*/
int GetCarTransformLevel(int playerID, int fr)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerID];
    return pPlayer->value[fr];
}

/*
================
IsTransformActivate

Whether the front or the rear moves in this picture: 1 up, -1 down, 0 not
================
*/
int IsTransformActivate(int playerID, int fr)
{
    StGamePlayer *pPlayer;
    int currentParts;
    int ret;

    pPlayer = tGameMaster.gamePlayer[playerID];
    currentParts = pPlayer->value[fr];
    ret = 0;
    if (pPlayer->old_parts[fr] != currentParts) {
        ret = pPlayer->current_parts[fr] - pPlayer->old_parts[fr];
    }
    return ret;
}

/*
================
InquireCarTransformAction

Whether the present stage is still on its way: 1 up, -1 down, 0 when it has reached one of its ends
================
*/
int InquireCarTransformAction(int playerID, int fr, int level)
{
    StGamePlayer *pPlayer;
    int ret;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[playerID];
    actionNo = GetAnimationTable(pPlayer, fr, GetCarTransformLevel(playerID, fr), 0);
    ret = 1;
    if (pPlayer->action_switch[actionNo] & 2) {
        ret = -1;
    }
    if (pPlayer->action_value[actionNo] == 0.0f || pPlayer->action_value[actionNo] == 1.0f) {
        ret = 0;
    }
    return ret;
}

/*
================
InquireCarTransformAction2

Compares the stage with the bits of `pts_method`, one for each stage that was already reported, and sets or clears one of them.
Returns 1 for a stage more, 2 for one less, 0 when nothing has changed.
================
*/
int InquireCarTransformAction2(int playerID, int fr)
{
    StGamePlayer *pPlayer;
    int endNumber;
    int ret = 0;
    int pass = 0;
    int ptsCount = 0;
    int val;

    pPlayer = tGameMaster.gamePlayer[playerID];
    val = pPlayer->value[fr];
    endNumber = 4;
    if (fr == 1) {
        endNumber = 5;
    }
    for (ptsCount = 0; ptsCount < endNumber; ptsCount++) {
        pass += pPlayer->pts_method[fr] >> ptsCount & 1;
    }
    ret = 0;
    if (pass != val) {
        if (pass < val) {
            pPlayer->pts_method[fr] |= 1 << pass;
            ret = 1;
        } else {
            pPlayer->pts_method[fr] &= ~(1 << val);
            ret = 2;
        }
    }
    return ret;
}

static int frontRotateTarget = 3;
static int rearRotateTarget = 4;
static float frontForgiveDomain = 0.03f;
static float rearForgiveDomain = 0.03f;

/*
================
InquireCarTransformRotation

Whether the part that turns is away from its place, at the front or at the rear
================
*/
int InquireCarTransformRotation(int playerID, int fr, int level)
{
    StGamePlayer *pPlayer;
    int ret = 0;
    int rotateTarget;
    float rotateForgive;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[playerID];
    rotateTarget = frontRotateTarget;
    rotateForgive = frontForgiveDomain;
    if (fr == 1) {
        rotateTarget = rearRotateTarget;
        rotateForgive = rearForgiveDomain;
    }
    GetCarTransformLevel(playerID, fr);
    actionNo = GetAnimationTable(pPlayer, fr, rotateTarget, 0);
    if (pPlayer->action_lvalue[actionNo] < rotateForgive && pPlayer->action_lvalue[actionNo] > -rotateForgive) {
        ret = 0;
    } else {
        ret = 1;
    }
    return ret;
}

/*
================
InquireCarTransformActionNo

The number of the animation for a stage
================
*/
float InquireCarTransformActionNo(int playerID, int fr, int level)
{
    StGamePlayer *pPlayer;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[playerID];
    GetCarTransformLevel(playerID, fr);
    actionNo = GetAnimationTable(pPlayer, fr, level, 0);
    return actionNo;
}

/*
================
InquireCarTransformRotationValue

How far the front or the rear has turned, from -2 to 2
================
*/
float InquireCarTransformRotationValue(int playerID, int fr)
{
    StGamePlayer *pPlayer;
    int rotateTarget;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[playerID];
    rotateTarget = frontRotateTarget;
    if (fr == 1) {
        rotateTarget = rearRotateTarget;
    }
    GetCarTransformLevel(playerID, fr);
    actionNo = GetAnimationTable(pPlayer, fr, rotateTarget, 0);
    return pPlayer->action_lvalue[actionNo];
}

/*
================
InquireCarTransformRotationPower

How fast the front or the rear turns
================
*/
float InquireCarTransformRotationPower(int playerID, int fr)
{
    StGamePlayer *pPlayer;
    int rotateTarget;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[playerID];
    rotateTarget = frontRotateTarget;
    if (fr == 1) {
        rotateTarget = rearRotateTarget;
    }
    GetCarTransformLevel(playerID, fr);
    actionNo = GetAnimationTable(pPlayer, fr, rotateTarget, 0);
    return pPlayer->action_lpower[actionNo];
}

/*
================
InquireCarTransformRotationSwitch

Whether the front or the rear is being turned: 1 yes, 2 the other way
================
*/
int InquireCarTransformRotationSwitch(int playerID, int fr)
{
    StGamePlayer *pPlayer;
    int rotateTarget;
    int actionNo;    // our name

    pPlayer = tGameMaster.gamePlayer[playerID];
    rotateTarget = frontRotateTarget;
    if (fr == 1) {
        rotateTarget = rearRotateTarget;
    }
    GetCarTransformLevel(playerID, fr);
    actionNo = GetAnimationTable(pPlayer, fr, rotateTarget, 0);
    return pPlayer->action_switch[actionNo];
}

static int frontAllowDownRotate = 2;
static int rearAllowDownRotate = 3;

/*
================
SetCarTransformBlocking

While the front or the rear is turned, it can't go down below a certain stage: returns that stage when the player wants less, otherwise 0
================
*/
int SetCarTransformBlocking(int playerID, int fr)
{
    int ret;
    int isRotate;
    int currentLevel;
    int allowDown;

    allowDown = frontAllowDownRotate;
    if (fr == 1) {
        allowDown = rearAllowDownRotate;
    }
    isRotate = InquireCarTransformRotation(playerID, fr, 0);
    currentLevel = GetCarTransformLevel(playerID, fr);
    ret = 0;
    if (isRotate) {
        if (allowDown >= currentLevel) {
            ret = allowDown;
        }
    }
    return ret;
}

/*
================
anim_framework_addPower

Moves an animation by its speed. At each end it bounces back with half of it. `point_switch` becomes 1 when it is up, 0 when it is down again.
================
*/
static void anim_framework_addPower(StGamePlayer *pPlayer, int actionPoint)
{
    float *pTargetPower;
    float *pTargetValue;
    int *pPointSwitch;

    pTargetPower = &pPlayer->action_power[actionPoint];
    pTargetValue = &pPlayer->action_value[actionPoint];
    pPointSwitch = &pPlayer->point_switch[actionPoint];
    *pTargetValue += *pTargetPower;
    if (*pTargetValue > 1.0f) {
        *pTargetValue = 1.0f;
        *pTargetPower = -(*pTargetPower * 0.5f);
        if (pPlayer->IsDebugSwitch[0]) {
            *pTargetPower = 0.0f;
        }
        if (*pPointSwitch == 0 && *pTargetValue == 1.0f) {
            *pPointSwitch = 1;
        }
    } else if (*pTargetValue < 0.0f) {
        *pTargetValue = 0.0f;
        *pTargetPower = -(*pTargetPower * 0.5f);
        if (pPlayer->IsDebugSwitch[0]) {
            *pTargetPower = 0.0f;
        }
        if (*pPointSwitch == 1 && *pTargetValue == 0.0f) {
            *pPointSwitch = 0;
        }
    }
}

/*
================
anim_framework_addPower_loop

The same for the part that turns: `action_lvalue` is its angle, 2 or -2 a whole turn, which is counted. When the player lets go of it, it turns back,
and the part goes down again.
================
*/
static void anim_framework_addPower_loop(StGamePlayer *pPlayer, int actionPoint, int fr)
{
    float *pTargetPower;
    float *pTargetValue;
    float *pValue;

    pTargetPower = &pPlayer->action_lpower[actionPoint];
    pTargetValue = &pPlayer->action_lvalue[actionPoint];
    pValue = &pPlayer->action_value[actionPoint];
    *pTargetValue += *pTargetPower;
    if (*pTargetValue > 2.0f) {
        pPlayer->carAward.spinCount[fr]++;
        *pTargetValue = 0.00001f;
    }
    if (*pTargetValue < -2.0f) {
        pPlayer->carAward.spinCount[fr]++;
        *pTargetValue = -0.00001f;
    }
    *pValue += fabsf(*pTargetPower);
    if (*pValue > 1.0f) {
        *pValue = 1.0f;
    }
    if (!(pPlayer->action_switch[actionPoint] & 1)) {
        if (*pTargetValue == 0.0f) {
            if (*pValue > 0.0f) {
                *pValue -= 0.01f;
            }
            if (*pValue < 0.03f) {
                *pValue = 0.0f;
            }
        }
        if (*pTargetValue != 0.0f && *pTargetPower == 0.0f) {
            if (*pTargetValue > 0.0f) {
                *pTargetValue -= 0.016f;
            } else {
                *pTargetValue += 0.016f;
            }
            if (*pTargetValue < 0.03f && *pTargetValue > -0.03f) {
                *pTargetValue = 0.0f;
            }
        }
    }
}

/*
================
anim_framework_appendObject

Puts the parts of the car that one animation moves where they are now, between its first and its last key
================
*/
static void anim_framework_appendObject(StMKF *Mkf, StGamePlayer *pPlayer, int modelCnt, int actionPoint)
{
    StMotionParts *pMot;
    int objCnt;

    for (objCnt = 0; objCnt < Mkf->pHd->block; objCnt++) {
        float targetValue;
        StQuat sQt;
        StQuat eQt;
        StQuat aQt;
        StVector3 sPt;
        StVector3 ePt;
        StVector3 aPt;

        pMot = &pPlayer->motParts[modelCnt + objCnt];
        if (pMot->loop) {
            targetValue = pPlayer->action_lvalue[actionPoint];
        } else {
            targetValue = pPlayer->action_value[actionPoint];
        }
        sQt = pMot->start_qrot;
        eQt = pMot->end_qrot;
        aQt = qtSlerp(sQt, eQt, targetValue);
        sPt.x = pMot->start_pos[0];
        sPt.y = pMot->start_pos[1];
        sPt.z = pMot->start_pos[2];
        ePt.x = pMot->end_pos[0];
        ePt.y = pMot->end_pos[1];
        ePt.z = pMot->end_pos[2];
        aPt.x = pMot->init_pos[0] - (sPt.x - ePt.x) * targetValue;
        aPt.y = pMot->init_pos[1] - (sPt.y - ePt.y) * targetValue;
        aPt.z = pMot->init_pos[2] - (sPt.z - ePt.z) * targetValue;
        pPlayer->carView.targetCar->obj[pMot->parts_id].pos.x = aPt.x;
        pPlayer->carView.targetCar->obj[pMot->parts_id].pos.y = aPt.y;
        pPlayer->carView.targetCar->obj[pMot->parts_id].pos.z = aPt.z;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.x = aQt.x;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.y = aQt.y;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.z = aQt.z;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.w = aQt.w;
    }
}

/*
================
anim_framework_appendObject_loop

The same for an animation with parts that turn
================
*/
static void anim_framework_appendObject_loop(StMKF *Mkf, StGamePlayer *pPlayer, int modelCnt, int actionPoint)
{
    StMotionParts *pMot;
    int objCnt;

    for (objCnt = 0; objCnt < Mkf->pHd->block; objCnt++) {
        float targetValue;
        StQuat sQt;
        StQuat eQt;
        StQuat aQt;
        StVector3 sPt;
        StVector3 ePt;
        StVector3 aPt;

        pMot = &pPlayer->motParts[modelCnt + objCnt];
        if (pMot->loop) {
            targetValue = pPlayer->action_lvalue[actionPoint];
        } else {
            targetValue = fabsf(pPlayer->action_value[actionPoint]);
        }
        sQt = pMot->start_qrot;
        eQt = pMot->end_qrot;
        aQt = qtSlerp(sQt, eQt, targetValue);
        sPt.x = pMot->start_pos[0];
        sPt.y = pMot->start_pos[1];
        sPt.z = pMot->start_pos[2];
        ePt.x = pMot->end_pos[0];
        ePt.y = pMot->end_pos[1];
        ePt.z = pMot->end_pos[2];
        aPt.x = pMot->init_pos[0] - (sPt.x - ePt.x) * targetValue;
        aPt.y = pMot->init_pos[1] - (sPt.y - ePt.y) * targetValue;
        aPt.z = pMot->init_pos[2] - (sPt.z - ePt.z) * targetValue;
        pPlayer->carView.targetCar->obj[pMot->parts_id].pos.x = aPt.x;
        pPlayer->carView.targetCar->obj[pMot->parts_id].pos.y = aPt.y;
        pPlayer->carView.targetCar->obj[pMot->parts_id].pos.z = aPt.z;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.x = aQt.x;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.y = aQt.y;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.z = aQt.z;
        pPlayer->carView.targetCar->obj[pMot->parts_id].qrot.w = aQt.w;
    }
}

/*
================
anim_framework

Works out all animations of a player's car and moves its parts. The fourth of the front (or a later one) and the fifth of the rear are those that
turn.
================
*/
static void anim_framework(StGamePlayer *pGamePlayer)
{
    StMKF *Mkf;
    int actionCnt;
    int rearCnt = 0;
    int frontCnt = 0;
    int totalAnim;
    int modCount = 0;

    totalAnim = pGamePlayer->carView.max_anim;
    for (actionCnt = 0; actionCnt < totalAnim; actionCnt++) {
        int kind;
        int part = 1;

        if (actionCnt < GetAnimSeparator(pGamePlayer->carView.carID, 1)) {
            Mkf = &pGamePlayer->carView.frontTargetMkf[frontCnt];
            part = 0;
            frontCnt++;
        } else {
            Mkf = &pGamePlayer->carView.rearTargetMkf[rearCnt];
            rearCnt++;
        }
        switch_job(pGamePlayer, actionCnt);
        switch_job_loop(pGamePlayer, actionCnt);
        if ((part == 1 && rearCnt >= 5) || (part == 0 && frontCnt >= 4)) {
            anim_framework_addPower_loop(pGamePlayer, actionCnt, part);
        } else {
            anim_framework_addPower(pGamePlayer, actionCnt);
        }
        if (part == 1) {
            kind = pGamePlayer->carView.EndCustom[1];
        } else {
            kind = pGamePlayer->carView.EndCustom[0];
        }
        if (CheckCarAnimTable(actionCnt, pGamePlayer->carView.carID, part, kind) == -1) {
            modCount += Mkf->pHd->block;
            continue;
        }
        if ((part == 1 && rearCnt >= 5) || (part == 0 && frontCnt >= 4)) {
            anim_framework_appendObject_loop(Mkf, pGamePlayer, modCount, actionCnt);
        } else {
            anim_framework_appendObject(Mkf, pGamePlayer, modCount, actionCnt);
        }
        modCount += Mkf->pHd->block;
    }
}

/*
================
ord_framework

Works out who is ahead (`perf_value`, 0 the first player, 1 the second): the mean of how far the front and the rear of his car are up
================
*/
static int ord_framework(StGameMaster *pGameMaster)
{
    StGamePlayer *pPlayer;
    float fplayValue[2];
    int cnt;
    int bodycnt;
    StEvalCommunicator evalComm;

    for (cnt = 0; cnt < pGameMaster->registPlayerNum; cnt++) {
        pPlayer = pGameMaster->gamePlayer[cnt];
        fplayValue[cnt] = 0.0f;
        for (bodycnt = 0; bodycnt < 2; bodycnt++) {
            fplayValue[cnt] += pPlayer->value[bodycnt] / pPlayer->parts_stage[bodycnt];
        }
        fplayValue[cnt] *= 0.5f;
    }
    pGameMaster->gameEval.perf_value = fplayValue[1] * 0.5f - fplayValue[0] * 0.5f + 0.5f;

    // BUG: nobody gets `evalComm`, there are never three players, and the second one's values are those of the first
    evalComm.perf_value = 0;
    pPlayer = pGameMaster->gamePlayer[0];
    evalComm.perf_valueone[0] = pPlayer->value[0];
    evalComm.perf_valueone[1] = pPlayer->value[1];
    if (BedDance_RegistPlayerNum() >= 3) {
        pPlayer = pGameMaster->gamePlayer[0];
        evalComm.perf_valuetwo[0] = pPlayer->value[0];
        evalComm.perf_valuetwo[1] = pPlayer->value[1];
    }
    return 1;
}

/*
================
ViewDamagetAndBattery

Does nothing. Nothing in the game calls it.
================
*/
static void ViewDamagetAndBattery(StGamePlayer *pPlayer)
{
}

/*
================
GetCarTransformLevel2

How many stages of the front (`fr` 0) or the rear (1) are all the way up
================
*/
int GetCarTransformLevel2(int playerID, int fr)
{
    StGamePlayer *pGamePlayer;
    int retLevel = 0;
    int actionCount;
    int totalAnim;

    pGamePlayer = tGameMaster.gamePlayer[playerID];
    totalAnim = pGamePlayer->carView.max_anim;
    for (actionCount = 0; actionCount < totalAnim; actionCount++) {
        if (actionCount < GetAnimSeparator(pGamePlayer->carView.carID, 1)) {
            if (fr == 0) {
                if (pGamePlayer->point_switch[actionCount] == 1) {
                    retLevel++;
                }
            }
        } else {
            if (fr == 1) {
                if (pGamePlayer->point_switch[actionCount] == 1) {
                    retLevel++;
                }
            }
        }
    }
    return retLevel;
}

/*
================
AddingPointToPlayer

The player gets money and points for a stage that is up, more of them the less damage his car has and the more its battery
================
*/
static int AddingPointToPlayer(StGamePlayer *pPlayer, int fr)
{
    StCarAward *pAward;
    StDancePointCarStatus carStatus;
    StDancePoint *dPoint;
    int point;

    pAward = BedDance_GetCarAward(pPlayer->playerID);
    DancePoint_SetBase(&carStatus, tDanceCtrl.play_mode, pPlayer->playerID);
    DancePoint_SetDamage(&carStatus, GameCarCtrl_GetDamageRate(pPlayer->playerID));
    DancePoint_SetBattery(&carStatus, GameCarCtrl_GetBatteryRate(pPlayer->playerID));
    DancePoint_SetTransform(&carStatus, GetCarTransformLevel2(pPlayer->playerID, 0), GetCarTransformLevel2(pPlayer->playerID, 1));
    printf("ftrans=%d,rtrans=%d\n", GetCarTransformLevel2(pPlayer->playerID, 0), GetCarTransformLevel2(pPlayer->playerID, 1));
    dPoint = CalcDancePoint(&carStatus);
    point = dPoint->ftransform;
    if (fr == 1) {
        point = dPoint->rtransform;
    }
    if (point > 0) {
        pAward->upCount[fr]++;
        ReqBodyMoney(pPlayer->playerID, fr, point);
        pPlayer->pts += point;
    }
    return 1;
}

/*
================
AddingPointToPlayer2

The same for a whole turn of the front or the rear
================
*/
static int AddingPointToPlayer2(StGamePlayer *pPlayer, int fr)
{
    StDancePointCarStatus carStatus;
    StDancePoint *dPoint;
    int point;
    int ff = 0;
    int rr = 0;

    if (fr == 0) {
        ff = 1;
    }
    if (fr == 1) {
        rr = 1;
    }
    DancePoint_SetBase(&carStatus, tDanceCtrl.play_mode, pPlayer->playerID);
    DancePoint_SetDamage(&carStatus, GameCarCtrl_GetDamageRate(pPlayer->playerID));
    DancePoint_SetBattery(&carStatus, GameCarCtrl_GetBatteryRate(pPlayer->playerID));
    DancePoint_SetSpin(&carStatus, ff, rr);
    dPoint = CalcDancePoint(&carStatus);
    point = dPoint->fspin;
    if (fr == 1) {
        point = dPoint->rspin;
    }
    if (point > 0) {
        ReqBodyMoney(pPlayer->playerID, fr, point);
        pPlayer->pts += point;
    }
    return 1;
}

/*
================
PointCounting

Gives a player points for each stage that has just come up
================
*/
static void PointCounting(StGamePlayer *pGamePlayer, int fr)
{
    int actionCount;
    int totalAnim;

    totalAnim = pGamePlayer->carView.max_anim;
    for (actionCount = 0; actionCount < totalAnim; actionCount++) {
        fr = 1;
        if (actionCount < GetAnimSeparator(pGamePlayer->carView.carID, 1)) {
            fr = 0;
        }
        if (pGamePlayer->point_switch[actionCount] != pGamePlayer->point_switchOld[actionCount]) {
            if (pGamePlayer->point_switch[actionCount] > pGamePlayer->point_switchOld[actionCount]) {
                AddingPointToPlayer(pGamePlayer, fr);
            }
            pGamePlayer->point_switchOld[actionCount] = pGamePlayer->point_switch[actionCount];
        }
    }
}

/*
================
Counting_PlayerPts

Counts the stages of the front and the rear that have come up or gone down, and gives the player points for them
================
*/
static int Counting_PlayerPts(StGamePlayer *pPlayer)
{
    int cnt;

    for (cnt = 0; cnt < 2; cnt++) {
        int endNumber;
        int val = pPlayer->value[cnt];
        int pass = 0;
        int ptsCount = 0;

        endNumber = 4;
        if (cnt == 1) {
            endNumber = 5;
        }
        for (ptsCount = 0; ptsCount < endNumber; ptsCount++) {
            pass += pPlayer->pts_method[cnt] >> ptsCount & 1;
        }
        if (pass < val) {
            pPlayer->pts_method[cnt] |= 1 << pass;
        } else {
            pPlayer->pts_method[cnt] &= ~(1 << val);
        }
        PointCounting(pPlayer, cnt);
    }
    ViewDamagetAndBattery(pPlayer);
    return 0;
}

static int g_rotateCount_old1p[2] = { 0 };

static int g_rotateCount_old2p[2] = { 0 };

/*
================
Counting_PlayerPts2

Gives the player points for the turns that the front and the rear have made since the last call
================
*/
static int Counting_PlayerPts2(StGamePlayer *pPlayer)
{
    int cnt;
    int *pRotateCount;

    pRotateCount = g_rotateCount_old1p;
    if (pPlayer->playerID == 1) {
        pRotateCount = g_rotateCount_old2p;
    }
    for (cnt = 0; cnt < 2; cnt++) {
        if (pPlayer->carAward.spinCount[cnt] != pRotateCount[cnt]) {
            AddingPointToPlayer2(pPlayer, cnt);
            pRotateCount[cnt] = pPlayer->carAward.spinCount[cnt];
        }
    }
    ViewDamagetAndBattery(pPlayer);
    return 0;
}

/*
================
gameState_gameInit

The first step of a dance: nothing to do, goes on with the next
================
*/
static int gameState_gameInit(StGameMaster *pGameMaster)
{
    pGameMaster->current_state++;
    return 1;
}

/*
================
gameState_gameWait

Waits until the dance begins (`IsPlay`), then sets the points and the damage of all players to 0
================
*/
static int gameState_gameWait(StGameMaster *pGameMaster)
{
    StGamePlayer *pGamePlayer;
    int cnt;
    int incnt;

    if (pGameMaster->IsPlay != 1) {
        return 1;
    }
    pGameMaster->playTime = 1140;
    pGameMaster->countDown = 240;
    pGameMaster->timetableSite = 0;
    for (cnt = 0; cnt < pGameMaster->registPlayerNum; cnt++) {
        pGamePlayer = pGameMaster->gamePlayer[cnt];
        pGamePlayer->pts = 0;
        pGamePlayer->pts_method[0] = 0;
        pGamePlayer->pts_method[1] = 0;
        // BUG: clears the same place again and again: [incnt] was meant
        for (incnt = 0; incnt < pGamePlayer->carView.max_anim; incnt++) {
            pGamePlayer->action_damage[cnt] = 0.0f;
            pGamePlayer->action_overload[cnt] = 0.0f;
        }
    }
    pGameMaster->current_state++;
    return 1;
}

static StGameTimeTable s_gametimeTable[] = {
    { 6541800, 2 },
    { -1, -1 },
    { -1, -1 }
};

/*
================
gameState_gamePlay_PreDo

Takes the time of the next part of the dance from the table
================
*/
static int gameState_gamePlay_PreDo(StGameMaster *pGameMaster)
{
    StGameTimeTable *pTable = &s_gametimeTable[pGameMaster->timetableSite];    // our name: gameState_gamePlay_Do() has it

    pGameMaster->current_state++;
    pGameMaster->playTime = pTable->actionTime;
    return 1;
}

/*
================
gameState_gamePlay_Do_frameWork

Moves the cars of all players. While a special trick is being shown (`effectStop`), only the one of the player who does it moves.
Points are counted only where the front and the rear can be moved, and for players that `viewFlag` has 0x08 for.
================
*/
static int gameState_gamePlay_Do_frameWork(StGameMaster *pGameMaster)
{
    StGamePlayer *pPlayer;
    int cnt;

    for (cnt = 0; cnt < pGameMaster->registPlayerNum; cnt++) {
        pPlayer = pGameMaster->gamePlayer[cnt];
        if (tDanceCtrl.effectStop != 1 || cnt == tDanceCtrl.effectPlayer) {
            update_job(pPlayer);
            transform_job(pPlayer);
            transform_job3(pPlayer);
            transform_job4(pPlayer);
            view_Sparks(pPlayer);
            anim_framework(pPlayer);
            if (pGameMaster->IsPlay == 1) {
                if (tDanceCtrl.play_mode >= PERF_DANCEEVENT_TRANSFORM && tDanceCtrl.play_mode <= PERF_DANCEEVENT_BEDDANCE) {
                    if (pPlayer->carView.viewFlag & 0x08) {
                        Counting_PlayerPts(pPlayer);
                        Counting_PlayerPts2(pPlayer);
                    }
                }
            }
        }
    }
    return 1;
}

/*
================
gameState_gamePlay_Do

The dance itself, for as long as the table says
================
*/
static int gameState_gamePlay_Do(StGameMaster *pGameMaster)
{
    StGameTimeTable *pTable;

    pTable = &s_gametimeTable[pGameMaster->timetableSite];
    if (pTable->action == -1 || pTable->actionTime == -1) {
        pGameMaster->IsPlay = 0;
        pGameMaster->current_state++;
        return 1;
    }
    gameState_gamePlay_Do_frameWork(pGameMaster);
    ord_framework(pGameMaster);
    if (pGameMaster->playTime < 0) {
        pGameMaster->timetableSite++;
        pGameMaster->playTime = s_gametimeTable[pGameMaster->timetableSite].actionTime;
        return 1;
    }
    pGameMaster->playTime--;
    return 1;
}

/*
================
gameState_gamePlay_PostDo

After the dance: waits until the front and the rear of every car are down again
================
*/
static int gameState_gamePlay_PostDo(StGameMaster *pGameMaster)
{
    int cnt = 0;
    int check = 0;
    StGamePlayer *pPlayer;

    for (cnt = 0; cnt < pGameMaster->registPlayerNum; cnt++) {
        pPlayer = pGameMaster->gamePlayer[cnt];
        anim_framework(pPlayer);
        key_job2(pPlayer, 0, 0);
        transform_job(pPlayer);
        view_Sparks(pPlayer);
        view_Dragon(pPlayer);
        if (pGameMaster->IsPlay == 1) {
            Counting_PlayerPts(pPlayer);
        }
        if (pPlayer->value[1] != 0.0f) {
            check++;
        }
        if (pPlayer->value[0] != 0.0f) {
            check++;
        }
    }
    if (check == 0) {
        pGameMaster->current_state++;
    }
    return 1;
}

/*
================
gameState_gameAfter

Back to waiting for the next dance
================
*/
static int gameState_gameAfter(StGameMaster *pGameMaster)
{
    pGameMaster->current_state = 1;
    return 1;
}

/*
================
gameState_gameReset

Nothing to do, goes on with the next step. No step leads here.
================
*/
static int gameState_gameReset(StGameMaster *pGameMaster)
{
    pGameMaster->current_state++;
    return 1;
}

/*
================
gameState_gameEnd

Leaves the scene
================
*/
static int gameState_gameEnd(StGameMaster *pGameMaster)
{
    cmn_fadeOut_submode(tOrder.sub_mode + 1, 0);
    return 1;
}

/*
================
TransformAttenuation

Lets the front and the rear of all cars go down again when the present part of the dance isn't one in which they are moved. While no step is asked for
they are down at once.
================
*/
static int TransformAttenuation(StGameMaster *pGameMaster)
{
    StGamePlayer *pPlayer;
    int playerCount = 0;
    int actionCount;
    int cnt;

    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_NONE:
        for (playerCount = 0; playerCount < pGameMaster->registPlayerNum; playerCount++) {
            pPlayer = pGameMaster->gamePlayer[playerCount];
            for (actionCount = 0; actionCount < 2; actionCount++) {
                pPlayer->value[actionCount] = 0.0f;
                pPlayer->rotvalue[actionCount] = 0.0f;
                pPlayer->pts_method[actionCount] = 0;
                for (cnt = 0; cnt < 40; cnt++) {
                    pPlayer->action_power[cnt] = 0.0f;
                    pPlayer->action_value[cnt] = 0.0f;
                    pPlayer->action_lvalue[cnt] = 0.0f;
                    pPlayer->action_lpower[cnt] = 0.0f;
                    pPlayer->action_switch[cnt] = 0;
                }
            }
        }
        break;
    default:
        for (playerCount = 0; playerCount < pGameMaster->registPlayerNum; playerCount++) {
            pPlayer = pGameMaster->gamePlayer[playerCount];
            for (actionCount = 0; actionCount < 2; actionCount++) {
                pPlayer->value[actionCount] -= 0.32f;
                pPlayer->rotvalue[actionCount] -= 0.32f;
                pPlayer->pts_method[actionCount] = 0;
                if (pPlayer->value[actionCount] < 0.0f) {
                    pPlayer->value[actionCount] = 0.0f;
                }
                if (pPlayer->rotvalue[actionCount] < 0.0f) {
                    pPlayer->rotvalue[actionCount] = 0.0f;
                }
            }
        }
        break;
    case PERF_DANCEEVENT_TRANSFORM:
    case PERF_DANCEEVENT_FRONTDANCE:
    case PERF_DANCEEVENT_BEDDANCE:
        break;
    }
    return 1;
}

static int (*gameState_jump[])() = {
    gameState_gameInit, gameState_gameWait, gameState_gamePlay_PreDo, gameState_gamePlay_Do,
    gameState_gamePlay_PostDo, gameState_gameAfter, gameState_gameReset, gameState_gameEnd, NULL
};

/*
================
BedDance_GameState

The dance in each picture: the present step of `gameState_jump`
================
*/
void BedDance_GameState(void)
{
    StGameMaster *pGameMaster = &tGameMaster;

    gameState_jump[pGameMaster->current_state](pGameMaster);
    TransformAttenuation(pGameMaster);
    pGameMaster->gameTime++;
}

/*
================
BedDance_Input

Reads a player's pad for the front and the rear of his car
================
*/
void BedDance_Input(int playerID)
{
    StGamePlayer *pPlayer;
    int anaKey;
    int digKey;

    pPlayer = tGameMaster.gamePlayer[playerID];
    anaKey = GetAnalog_PressKey(playerID);
    GetAnalog_Pad(playerID);
    digKey = trg1;
    if (playerID == 1) {
        digKey = trg2;
    }
    key_job2(pPlayer, anaKey, digKey);
}

/*
================
EffectInner

Starts the up to four effects of a special trick, each after its own time (`wait`), with its sound, and stops the sound at its end (`play`)
================
*/
static void EffectInner(StSpecialFeats_Table *pFeat)
{
    int targetPlayer = tDanceCtrl.effectPlayer;
    int cnt;

    for (cnt = 0; cnt < 4; cnt++) {
        if (pFeat->parts.wait[cnt] > 0) {
            pFeat->parts.wait[cnt]--;
        } else {
            if (pFeat->parts.type[cnt] == -1) {
                pFeat->parts.play[cnt]--;
                if (pFeat->parts.play[cnt] <= 0 && pFeat->parts.se[cnt] != -1) {
                    PauseSndVOICE(pFeat->parts.se[cnt]);
                    pFeat->parts.se[cnt] = -1;
                }
            } else {
                ReqWaza(GetCarObject(targetPlayer), pFeat->parts.type[cnt], pFeat->parts.play[cnt]);
                PlaySndVOICE(pFeat->parts.se[cnt]);
                MC_req(0x63F01);
                pFeat->parts.type[cnt] = -1;
            }
        }
    }
}

/*
================
BedDance_InputEffectCount

The time of a special trick. While it lasts, `effectStop` keeps the rest of the game waiting.
================
*/
void BedDance_InputEffectCount(void)
{
    int targetPlayer = tDanceCtrl.effectPlayer;
    int trig = 0;
    int cnt;

    if (tDanceCtrl.effectMargin >= 0) {
        tDanceCtrl.effectMargin--;
        return;
    }
    if (tDanceCtrl.effectTrigger & 0x0200) {    // the left stick
        trig = 0;
    } else if (tDanceCtrl.effectTrigger & 0x0400) {    // the right stick
        trig = 1;
    }
    TableInterface_Parts_SpecialParts(targetPlayer, trig);
    EffectInner(&tDanceCtrl.effectFeats);
    tDanceCtrl.effectTimer--;
    if (tDanceCtrl.effectTimer < 0) {
        tDanceCtrl.effectTimer = tDanceCtrl.effectMargin = 0;
        tDanceCtrl.effectStop = 0;
        for (cnt = 0; cnt < 4; cnt++) {
            if (tDanceCtrl.effectFeats.parts.se[cnt] != -1) {
                PauseSndVOICE(tDanceCtrl.effectFeats.parts.se[cnt]);
            }
        }
    }
}

/*
================
ResetTransformRotation

Stops everything that turns at both cars
================
*/
static void ResetTransformRotation(void)
{
    SetCarTransFormResetRotation(0, 0);
    SetCarTransFormResetRotation(0, 1);
    SetCarTransFormResetRotation(1, 0);
    SetCarTransFormResetRotation(1, 1);
}

/*
================
SetDispInfoData

A special trick at the front lifts the front by one stage, one at the rear the rear, and it is used up: it goes out on the screen (`item`)
================
*/
static void SetDispInfoData(StGamePlayer *pPlayer, StSpecialFeats_Table *pFeat, int *item)
{
    pPlayer->rotvalue[0] = 0.0f;
    if (pFeat->key & 0x0200) {    // the left stick
        pPlayer->value[0] = 1.0f;
        pPlayer->value[1] = 0.0f;
        item[0] = 0;
    } else if (pFeat->key & 0x0400) {    // the right stick
        pPlayer->value[0] = 0.0f;
        pPlayer->value[1] = 1.0f;
        item[1] = 0;
    }
    pPlayer->pts_method[1] = pPlayer->pts_method[0] = 0;
}

/*
================
BedDance_InputEffect

Starts a special trick when the player presses the left stick (for the one at the front) or the right one (for the rear) and still has it.
It works once in a dance, and not while another one is being shown.
================
*/
void BedDance_InputEffect(int playerID)
{
    StSpecialFeats_Table *pFeat;
    unsigned long trgPad;
    int *item;
    int cnt;
    int special;
    int useSpecialCount;

    item = tDispInfo.item1;
    trgPad = trg1;
    if (playerID == 1) {
        trgPad = trg2;
        item = tDispInfo.item2;
    }
    for (cnt = 0; cnt < 2; cnt++) {
        if (item[cnt] != 0) {
            if (tDanceCtrl.play_mode == PERF_DANCEEVENT_FRONTDANCE) {
                trgPad &= ~0x0400;
            }
            if (tDanceCtrl.play_mode == PERF_DANCEEVENT_BEDDANCE) {
                trgPad &= ~0x0200;
            }
            special = TableInterface_Parts_SpecialParts(playerID, cnt);
            if (special != -1) {
                pFeat = GameCarTable_SpecialFeats(special);
                if ((trgPad & pFeat->key) && !tDanceCtrl.effectStop) {
                    if (item[cnt] != 0) {
                        tDanceCtrl.effectPlayer = playerID;
                        tDanceCtrl.effectTrigger = trgPad;
                        tDanceCtrl.effectTimer = pFeat->lifeTime;
                        tDanceCtrl.effectMargin = pFeat->marginTime;
                        tDanceCtrl.effectBonusTime[playerID] = pFeat->bonusTime;
                        tDanceCtrl.effectStop = 1;
                        ResetTransformRotation();
                        useSpecialCount = BedDance_Transform_GetBonusPoint(tDanceCtrl.effectPlayer);
                        if (useSpecialCount < 0) {
                            useSpecialCount = 0;
                        }
                        BedDance_Transform_SetBonusPoint(tDanceCtrl.effectPlayer, useSpecialCount + pFeat->point);
                        tDanceCtrl.effectFeats = *pFeat;
                        SetDispInfoData(tGameMaster.gamePlayer[tDanceCtrl.effectPlayer], pFeat, item);
                        Pad_setAct(0, 0, 0, 0);
                        Pad_setAct(1, 0, 0, 0);
                        MC_clear();
                    }
                }
            }
        }
    }
}

/*
================
BedDance_GameStart

Lets the dance begin
================
*/
static void BedDance_GameStart(void)
{
    tGameMaster.IsPlay = 1;
}

/*
================
GamePlayer_Reset

Puts everything of a player's car back that moves, turns, wears out or counts
================
*/
static int GamePlayer_Reset(StGamePlayer *pGamePlayer)
{
    int cnt;

    for (cnt = 0; cnt < 40; cnt++) {
        pGamePlayer->action_power[cnt] = 0.0f;
        pGamePlayer->action_value[cnt] = 0.0f;
        pGamePlayer->action_lvalue[cnt] = 0.0f;
        pGamePlayer->action_lpower[cnt] = 0.0f;
        pGamePlayer->action_switch[cnt] = 0;
        pGamePlayer->action_damage[cnt] = 0.0f;
        pGamePlayer->action_overload[cnt] = 0.0f;
    }
    for (cnt = 0; cnt < 4; cnt++) {
        pGamePlayer->value[cnt] = 0.0f;
        pGamePlayer->rotvalue[cnt] = 0.0f;
        pGamePlayer->loop_timer[cnt] = 1.0f;
        pGamePlayer->loop_eizoku[cnt] = 0;
        pGamePlayer->IsDebugSwitch[cnt] = 0;
    }
    if (pGamePlayer->playerID == 1) {
        g_rotateCount_old2p[1] = g_rotateCount_old2p[0] = 0;
    } else {
        g_rotateCount_old1p[1] = g_rotateCount_old1p[0] = 0;
    }
    memset(&pGamePlayer->carAward, 0, sizeof(pGamePlayer->carAward));
    return 1;
}

/*
================
GamePlayer_Setup

Sets up a player: the scripts for his sticks, his car with its stages and special parts, and the speed of its animations
================
*/
static int GamePlayer_Setup(StGamePlayer *pGamePlayer)
{
    int targetCar;
    int targetColor;
    int targetGroup;
    int car1ID;

    pGamePlayer->commandSeq[0].script = CommandScriptFront;
    pGamePlayer->commandSeq[1].script = CommandScriptRear;
    {
        int cnt = -1;    // our name: how many steps the second script has. Nothing reads it

        do {
            cnt++;
        } while (CommandScriptRear[1].scriptParts[cnt].playTime != 0);
    }
    pGamePlayer->commandSeq[2].script = CommandScriptFront;
    pGamePlayer->commandSeq[3].script = CommandScriptRear;

    targetGroup = pGamePlayer->playerID + 16;
    car1ID = TableInterface_CarID(0);
    targetCar = TableInterface_CarID(1);
    targetColor = tDebSel.car2_color;
    pGamePlayer->carView.targetCar = &tSG_Car2;
    if (pGamePlayer->playerID == 0) {
        targetCar = car1ID;
        targetColor = tDebSel.car1_color;
        pGamePlayer->carView.targetCar = &tSG_Car;
    }

    pGamePlayer->parts_stage[0] = TableInterface_FrontCustomLevel(pGamePlayer->playerID);
    pGamePlayer->parts_stage[1] = TableInterface_RearCustomLevel(pGamePlayer->playerID);
    pGamePlayer->carView.EndCustom[0] = TableInterface_FrontCustomFinal(pGamePlayer->playerID);
    pGamePlayer->carView.EndCustom[1] = TableInterface_RearCustomFinal(pGamePlayer->playerID);
    if (tLoader == 1) {
        SG_read_init(pGamePlayer->carView.targetCar, targetColor, targetGroup, targetCar);
    }
    pGamePlayer->carView.carID = targetCar;
    pGamePlayer->carView.colorID = targetColor;
    {
        int cnt;

        for (cnt = 0; cnt < 40; cnt++) {
            pGamePlayer->action_speed[cnt] = 0.0014f;
        }
    }
    pGamePlayer->IsViewDebug[0] = 1;
    pGamePlayer->carView.viewFlag = 0;
    pGamePlayer->carView.max_anim = SG_getAnimNum(pGamePlayer->carView.targetCar);
    return 1;
}

/*
================
GamePlayer_Destroy

Frees what GamePlayer_Setup() and ScriptAnimation_Setup() have made
================
*/
static int GamePlayer_Destroy(int playerIdx, StGamePlayer *pGamePlayer)
{
    pGamePlayer->commandSeq[0].script = NULL;
    pGamePlayer->commandSeq[1].script = NULL;
    pGamePlayer->commandSeq[2].script = NULL;
    pGamePlayer->commandSeq[3].script = NULL;
    if (tLoader == 1) {
        SG_destroy(pGamePlayer->carView.targetCar);
    }
    Qfree(pGamePlayer->motParts);
    pGamePlayer->motParts = NULL;
    return 1;
}

/*
================
ScriptAnimation_Setup

Reads the animations of a player's car, those of the front first, then those of the rear, and writes down for each part that they move where it begins
and ends
================
*/
static int ScriptAnimation_Setup(StGamePlayer *pGamePlayer)
{
    int cnt;
    int frontCnt = 0;
    int rearCnt = 0;
    StMKF *Mkf;
    int maxAnim;
    int partsCount;
    int printCount;

    maxAnim = pGamePlayer->carView.max_anim;
    partsCount = 0;
    for (cnt = 0; cnt < maxAnim; cnt++) {
        if (cnt < GetAnimSeparator(pGamePlayer->carView.carID, 1)) {
            Mkf = &pGamePlayer->carView.frontTargetMkf[frontCnt];
            frontCnt++;
        } else {
            Mkf = &pGamePlayer->carView.rearTargetMkf[rearCnt];
            rearCnt++;
        }
        MKF_init(Mkf, SG_getAnimFile(pGamePlayer->carView.targetCar, cnt));
        partsCount += GetMotionPartsNumToMKF(Mkf);
    }
    pGamePlayer->max_parts[0] = frontCnt;
    pGamePlayer->max_parts[1] = rearCnt;

    printCount = partsCount * sizeof(StMotionParts);
    pGamePlayer->motParts = Qalloc(printCount);
    if (!pGamePlayer->motParts) {
        EmergencyCall("abort MotionParts2\n", "5game/5dance.c", 4335);
    }
    memset(pGamePlayer->motParts, 0, printCount);
    pGamePlayer->motionPartsNum = partsCount;

    partsCount = 0;
    frontCnt = 0;
    rearCnt = 0;
    for (cnt = 0; cnt < maxAnim; cnt++) {
        if (cnt < GetAnimSeparator(pGamePlayer->carView.carID, 1)) {
            Mkf = &pGamePlayer->carView.frontTargetMkf[frontCnt];
            frontCnt++;
        } else {
            Mkf = &pGamePlayer->carView.rearTargetMkf[rearCnt];
            rearCnt++;
        }
        partsCount += GetMotionPartsToMKF(pGamePlayer->carView.targetCar, Mkf, &pGamePlayer->motParts[partsCount]);
    }
    for (printCount = 0; printCount < 12; printCount++) {
        PrintMotionParts(&pGamePlayer->motParts[printCount]);
    }
    return 1;
}

/*
================
ScriptAnimation_Destroy

Frees the animations of a player's car
================
*/
static int ScriptAnimation_Destroy(StGamePlayer *pGamePlayer)
{
    int cnt;
    StMKF *Mkf;
    int frontCnt = 0;    // our name: ScriptAnimation_Setup() has it
    int rearCnt = 0;    // our name, too

    for (cnt = 0; cnt < pGamePlayer->carView.max_anim; cnt++) {
        if (cnt < GetAnimSeparator(pGamePlayer->carView.carID, 1)) {
            Mkf = &pGamePlayer->carView.frontTargetMkf[frontCnt];
            frontCnt++;
        } else {
            Mkf = &pGamePlayer->carView.rearTargetMkf[rearCnt];
            rearCnt++;
        }
        MKF_resetAnim(Mkf);
        MKF_destroy(Mkf);
    }
    return 1;
}

/*
================
BedDance_RegistPlayerNum

How many players dance
================
*/
int BedDance_RegistPlayerNum(void)
{
    return tGameMaster.registPlayerNum;
}

/*
================
BedDance_GetPartsDamage

The damage of a stage of a player's car, 0 to 1
================
*/
float BedDance_GetPartsDamage(int playerNo, int partsNo)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    return pPlayer->action_damage[partsNo];
}

/*
================
BedDance_TotalDamage

The damage of a player's car: that of all its stages together, divided by 9
================
*/
float BedDance_TotalDamage(int playerNo)
{
    StGamePlayer *pPlayer;
    float ret = 0.0f;
    int cnt;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    for (cnt = 0; cnt < pPlayer->carView.max_anim; cnt++) {
        ret += BedDance_GetPartsDamage(playerNo, cnt);
    }
    return ret / 9.0f;
}

/*
================
BedDance_SetPartsDamage

Was meant to set the damage of a stage. Nothing in the game calls it.
================
*/
float BedDance_SetPartsDamage(int playerNo, int partsNo, float damage)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    pPlayer->action_damage[playerNo] = damage;    // BUG: [partsNo] was meant
    return damage;
}

/*
================
BedDance_GetPartsOverLoad

How much a stage of a player's car is overloaded, 0 to 1
================
*/
float BedDance_GetPartsOverLoad(int playerNo, int partsNo)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    return pPlayer->action_overload[partsNo];
}

/*
================
BedDance_SetPartsOverLoad
================
*/
float BedDance_SetPartsOverLoad(int playerNo, int partsNo, float overLoad)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    pPlayer->action_overload[partsNo] = overLoad;
    return overLoad;
}

/*
================
BedDance_GetBattelyLevel

Always 0
================
*/
float BedDance_GetBattelyLevel(int playerNo)
{
    return 0.0f;
}

/*
================
BedDance_GetPoint
================
*/
int BedDance_GetPoint(int playerNo)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    return pPlayer->pts;
}

/*
================
BedDance_SetPoint
================
*/
void BedDance_SetPoint(int playerNo, int point)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerNo];
    pPlayer->pts = point;
}

/*
================
BedDance_SetActiveCamera

Whether BedDance_CommonView() moves the camera
================
*/
void BedDance_SetActiveCamera(int IsSwitch)
{
    StGameView *pGView = &tGameMaster.gameView;

    pGView->IsActiveCamera = IsSwitch;
}

/*
================
BedDance_SetCameraPath

Which path the camera follows
================
*/
void BedDance_SetCameraPath(int pathNo)
{
    StGameView *pGView = &tGameMaster.gameView;

    pGView->targetCameraPath = pathNo;
}

static int IsInitPosition = 0;

/*
================
BedDance_SetPlayerPosition

Puts the cars of all players to their places, once in a dance. What the caller gives isn't used.
================
*/
void BedDance_SetPlayerPosition(int playerNo, StVector3 pos)
{
    StGamePlayer *pGamePlayer;
    int cnt = 0;

    if (!IsInitPosition) {
        IsInitPosition = 1;
        for (cnt = 0; cnt < tGameMaster.registPlayerNum; cnt++) {
            pGamePlayer = tGameMaster.gamePlayer[cnt];
            if (pGamePlayer->playerID == cnt) {
                pGamePlayer->carView.targetCar->obj->pos.x = pGamePlayer->pos[0];
                pGamePlayer->carView.targetCar->obj->pos.y = pGamePlayer->pos[1];
                pGamePlayer->carView.targetCar->obj->pos.z = pGamePlayer->pos[2];
                pGamePlayer->carView.targetCar->obj->qrot.x = pGamePlayer->rot[0];
                pGamePlayer->carView.targetCar->obj->qrot.y = pGamePlayer->rot[1];
                pGamePlayer->carView.targetCar->obj->qrot.z = pGamePlayer->rot[2];
                pGamePlayer->carView.targetCar->obj->qrot.w = pGamePlayer->rot[3];
            }
        }
    }
}

/*
================
GamePlayer_Init
================
*/
static int GamePlayer_Init(StGamePlayer *pGamePlayer)
{
    GamePlayer_Setup(pGamePlayer);
    ScriptAnimation_Setup(pGamePlayer);
    GamePlayer_Reset(pGamePlayer);
    return 1;
}

/*
================
GamePlayer_Delete
================
*/
static int GamePlayer_Delete(int playerIdx, StGamePlayer *pGamePlayer)
{
    ScriptAnimation_Destroy(pGamePlayer);
    GamePlayer_Destroy(playerIdx, pGamePlayer);
    return 1;
}

/*
================
GameView_Setup

Allocates the paths for the camera and the cameras of the dance
================
*/
static int GameView_Setup(StGameMaster *pGameMaster)
{
    StGameView *pGView;

    pGView = &pGameMaster->gameView;
    pGView->DefaultGC = pDefaultGC;
    pGView->pTargetCamera = &pDefaultGC->camera;
    if (!pGView->pTargetCamera) {
        EmergencyCall("Nothing Camera\n", "5game/5dance.c", 4665);
    }
    pGView->campathNum = 32;
    pGView->campath = Qalloc(sizeof(StScnPath_5) * 32);
    pGView->gameCameraNum = 3;
    pGView->pGameCamera = Qalloc(sizeof(StCamera) * 3);
    memset(pGView->pGameCamera, 0, pGView->gameCameraNum * sizeof(StCamera));
    pGView->effectCameraNum = 1;
    pGView->pEffectCamera = Qalloc(sizeof(StCamera));
    memset(pGView->pEffectCamera, 0, pGView->effectCameraNum * sizeof(StCamera));
    return 1;
}

/*
================
GameView_Delete

Frees them, and the stage when this file has loaded it
================
*/
static int GameView_Delete(StGameMaster *pGameMaster)
{
    StGameView *pGView;

    pGView = &pGameMaster->gameView;
    pGView->DefaultGC = NULL;
    pGView->targetCameraPath = 0;
    pGView->pTargetCamera = NULL;
    pGView->campathNum = -1;
    Qfree(pGView->campath);
    pGView->gameCameraNum = -1;
    Qfree(pGView->pGameCamera);
    pGView->effectCameraNum = -1;
    Qfree(pGView->pEffectCamera);
    if (tLoader == 1) {
        SG_destroy(pGView->backGround);
    }
    return 1;
}

/*
================
BedDance_GameInit_PlayerRegist

Sets up the players, one or two
================
*/
void BedDance_GameInit_PlayerRegist(int memberNum)
{
    int cnt;

    tGameMaster.registPlayerNum = memberNum;
    for (cnt = 0; cnt < tGameMaster.registPlayerNum; cnt++) {
        tGameMaster.gamePlayer[cnt] = &tPlayer[cnt];
        GamePlayer_Init(tGameMaster.gamePlayer[cnt]);
    }
}

/*
================
BedDance_GameInit

Sets up the dance: its steps, its cameras, and the paths for them out of the stage. The stage has to be loaded.
================
*/
void BedDance_GameInit(void)
{
    StGameMaster *pGameMaster = &tGameMaster;
    int pointcnt;

    pGameMaster->gameLevel = 0;
    pGameMaster->gameTime = 0;
    pGameMaster->playTime = 1140;
    pGameMaster->countDown = 0;
    pGameMaster->current_state = 0;
    pGameMaster->IsPlay = 0;
    GameView_Setup(pGameMaster);
    pGameMaster->IsBot = 0;
    init_evalObject();
    pGameMaster->gameView.backGround = &tSG_BG;
    for (pointcnt = 0; pointcnt < GetPathDataNum(pGameMaster->gameView.backGround); pointcnt++) {
        GetPathData(pGameMaster->gameView.backGround, &tGameMaster.gameView.campath[pointcnt], pointcnt);
    }
}

/*
================
BedDance_StartInit
================
*/
void BedDance_StartInit(void)
{
    BedDance_GameStart();
}

/*
================
BedDance_Delete

Frees everything of the dance
================
*/
void BedDance_Delete(void)
{
    StGameMaster *pGameMaster = &tGameMaster;
    int cnt;

    IsInitPosition = 0;
    pGameMaster->gameLevel = -1;
    pGameMaster->gameTime = -1;
    for (cnt = 0; cnt < pGameMaster->registPlayerNum; cnt++) {
        GamePlayer_Delete(cnt, pGameMaster->gamePlayer[cnt]);
    }
    GameView_Delete(pGameMaster);
    delete_evalObject();
}

/*
================
BedDance_SetBodyPosition

Puts a player's car to its place, two metres beside the middle, turned a little towards the other one. What the caller gives isn't used.
================
*/
void BedDance_SetBodyPosition(int playerID, float posx, float posz, float roty)
{
    StGamePlayer *pPlayer;
    StCAROBJ *pCar;
    StVector4 euler;    // nothing reads it
    StQuat tqt;

    pPlayer = tGameMaster.gamePlayer[playerID];
    pCar = GetCarObject(playerID);
    tqt.x = pPlayer->rot[0];
    tqt.y = pPlayer->rot[1];
    tqt.z = pPlayer->rot[2];
    tqt.w = pPlayer->rot[3];
    euler = qtToEuler(tqt);
    if (playerID == 1) {
        SetYAngleOfCarobj(pCar, PI + 15.0f * (PI / 180.0f));
        SetPositionXZofCarobj(pCar, 2.0f, 0.0f);
    } else {
        SetYAngleOfCarobj(pCar, PI - 15.0f * (PI / 180.0f));
        SetPositionXZofCarobj(pCar, -2.0f, 0.0f);
    }
}

/*
================
BedDance_GameInit_ExCarRoutine

Sets up the car itself, its model, its parameters and the passengers, for a player
================
*/
void BedDance_GameInit_ExCarRoutine(int playerID, StSG *pSGCar)
{
    StCAROBJ *pCar;
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerID];
    pCar = GetCarObject(playerID);
    memset(pCar, 0, sizeof(StCAROBJ));
    SetFlagOfCarobj(pCar, 0);
    SetSgOfCarobj(pCar, pSGCar);
    SetParameterTableOfCarobj(pCar, GetCarParTable(pPlayer->carView.carID));
    SetOmori(playerID, pCar);
    SetOmori(playerID, pCar);
    qtToEuler((StQuat) { pPlayer->rot[0], pPlayer->rot[1], pPlayer->rot[2], pPlayer->rot[3] });
    init_carobj(pCar, 100.0f, 0.0f, 0.0f);
    SetCarModelParameter(pCar);
    ChangeCarobj_EntryParameter(pCar);
}

/*
================
BedDance_GameInit_ExCarInitAutopilot

The car follows a path of the scene `pSG` by itself, that of the object `objid`
================
*/
void BedDance_GameInit_ExCarInitAutopilot(int playerID, StSG *pSG, int objid)
{
    StCAROBJ *pCar;    // our name: the functions around this one have it

    pCar = GetCarObject(playerID);
    InitialAutopilotCarobj(pCar, pSG, 0, objid);
}

/*
================
AttachPadtoCar_Clear

No pedal, no steering and no hydraulics
================
*/
static int AttachPadtoCar_Clear(StCAROBJ *pCarObj)
{
    pCarObj->PAD.IsDigACCEL = pCarObj->PAD.IsDigBRAKE = pCarObj->PAD.IsDigLEFT = pCarObj->PAD.IsDigRIGHT = pCarObj->PAD.IsDigHYD_RL
        = pCarObj->PAD.IsDigHYD_RR = pCarObj->PAD.IsDigHYD_FL = pCarObj->PAD.IsDigHYD_FR = 0;
    return 1;
}

/*
================
AttachPadtoCar_SimpleHopSwitch

One button for each wheel: L1 and L2 the front, R1 and R2 the rear
================
*/
static int AttachPadtoCar_SimpleHopSwitch(unsigned long *padKey, StCAROBJ *pCarObj)
{
    if (*padKey & SCE_PADL1) {
        pCarObj->PAD.IsDigHYD_FL = 1;
    }
    if (*padKey & SCE_PADL2) {
        pCarObj->PAD.IsDigHYD_FR = 1;
    }
    if (*padKey & SCE_PADR1) {
        pCarObj->PAD.IsDigHYD_RL = 1;
    }
    if (*padKey & SCE_PADR2) {
        pCarObj->PAD.IsDigHYD_RR = 1;
    }
    return 1;
}

/*
================
AttachPadtoCar_CombinationSwitch

One button for two wheels: triangle the front, cross the rear, circle the right side, square the left one
================
*/
static int AttachPadtoCar_CombinationSwitch(unsigned long *padKey, StCAROBJ *pCarObj)
{
    if (*padKey & SCE_PADRup) {
        pCarObj->PAD.IsDigHYD_FL = 1;
        pCarObj->PAD.IsDigHYD_FR = 1;
    }
    if (*padKey & SCE_PADRdown) {
        pCarObj->PAD.IsDigHYD_RL = 1;
        pCarObj->PAD.IsDigHYD_RR = 1;
    }
    if (*padKey & SCE_PADRright) {
        pCarObj->PAD.IsDigHYD_FR = 1;
        pCarObj->PAD.IsDigHYD_RR = 1;
    }
    if (*padKey & SCE_PADRleft) {
        pCarObj->PAD.IsDigHYD_FL = 1;
        pCarObj->PAD.IsDigHYD_RL = 1;
    }
    return 1;
}

/*
================
AttachPadtoCar

A player's buttons work the hydraulics of his car, as far as the present part of the dance allows them
================
*/
static void AttachPadtoCar(int playerID, StCAROBJ *pCarObj)
{
    unsigned long padKey;

    padKey = pad1;
    if (playerID == 1) {
        padKey = pad2;
    }
    AttachPadtoCar_Clear(pCarObj);
    if (!TableInterface_IsCPU(playerID)) {
        if (!CheckDancePermission_Pushdown(tDanceCtrl.play_mode, padKey)) {
            return;
        }
        padKey = MaskDancePermission_Pushdown(tDanceCtrl.play_mode, padKey);
    }
    AttachPadtoCar_SimpleHopSwitch(&padKey, pCarObj);
    AttachPadtoCar_CombinationSwitch(&padKey, pCarObj);
    return;
}

/*
================
BedDance_ExInput

Reads a player's pad for the hydraulics
================
*/
void BedDance_ExInput(int playerID)
{
    AttachPadtoCar(playerID, GetCarObject(playerID));
}

static float POWER[] = { 0.8f, 0.9f, 0.9f, 0.95f, 0.95f, 1.0f, 1.0f, 1.0f };

static float POWER_CPU[] = { 0.75f, 0.8f, 0.8f, 0.85f, 0.9f, 0.95f, 1.0f, 1.0f, 1.1f, 0.0f };

/*
================
CalcJumpProof

How strong the battery is: the more often the front has hopped in a row, the stronger, up to a limit. The program's cars have another table.
With an almost empty battery it is weaker.
================
*/
static int CalcJumpProof(StGamePlayer *pPlayer, StCAROBJ *pCar)
{
    int ii;
    float pp;
    float *target;
    int size;

    ii = GetFrontCountOfCarobj(pCar);
    target = POWER;
    size = sizeof(POWER) / sizeof(POWER[0]);
    if (TableInterface_IsCPU(pPlayer->playerID) == 1) {
        target = POWER_CPU;
        size = sizeof(POWER_CPU) / sizeof(POWER_CPU[0]);
    }
    if (ii >= size) {
        ii = size - 1;
    }
    pp = target[ii];
    if (GameCarCtrl_GetBatteryRate(pPlayer->playerID) < 0.1f) {
        pp -= 0.1f;
    }
    SetBatteryPowerRateOfCarobj(pCar, pp);
    // BUG: no value is returned. The caller doesn't read one
}

static StVector4 omoriVPos = { 0.0f };

/*
================
CalcWeight

The passengers lean over with the parts of the car that are lifted: moves the weight in front and the one behind, the further the higher that part is
and the more it has turned
================
*/
static void CalcWeight(StGamePlayer *pPlayer, StCAROBJ *pCar)
{
    float rotx;    // our name
    float roty;
    float rotz;
    float transx;
    float transy;
    float transz;
    float anax;
    float anay;    // our name
    float anaz;    // our name
    float value;    // our name

    GetAnalog_Data(pPlayer->playerID);
    anax = 0.0f;
    anay = 0.0f;
    anaz = 0.0f;

    value = InquireCarTransformRotationValue(pPlayer->playerID, 0);
    rotx = 0.0f;
    rotz = fabsf(value) * 40.0f;
    roty = fabsf(value) * 20.0f;
    transx = pPlayer->current_parts[0] * 60.0f * 5.0f;
    transz = pPlayer->current_parts[0] * 50.0f * 5.0f + 250.0f;
    transy = pPlayer->current_parts[0] * 50.0f + -130.0f;
    omoriVPos.x = rotx + transx + anax;
    omoriVPos.z = rotz + transz + anaz;
    omoriVPos.y = roty + transy + anay;
    StepOmori(pPlayer->playerID, pCar, 0, omoriVPos);

    value = InquireCarTransformRotationValue(pPlayer->playerID, 1);
    rotx = 0.0f;
    rotz = fabsf(value) * 40.0f;
    roty = fabsf(value) * 20.0f;
    transx = pPlayer->current_parts[1] * 60.0f * 5.0f;
    transz = pPlayer->current_parts[1] * 50.0f * 5.0f + -250.0f;
    transy = pPlayer->current_parts[1] * 50.0f + -130.0f;
    omoriVPos.x = rotx + transx + anax;
    omoriVPos.z = rotz + transz + anaz;
    omoriVPos.y = roty + transy + anay;
    StepOmori(pPlayer->playerID, pCar, 1, omoriVPos);
}

/*
================
BedDance_GameState_ExCarRoutine

A player's car in each picture: the weight of the passengers, the battery, the physics and the model
================
*/
void BedDance_GameState_ExCarRoutine(int playerID)
{
    StGamePlayer *pPlayer;
    StCAROBJ *pCar;

    pPlayer = tGameMaster.gamePlayer[playerID];
    pCar = GetCarObject(playerID);
    CalcWeight(pPlayer, pCar);
    CalcJumpProof(pPlayer, pCar);
    ex_carobj(pCar);
    SetCarModelParameter(pCar);
}

/*
================
BedDance_GameState_AutoPilot

The same while the car follows a path by itself
================
*/
void BedDance_GameState_AutoPilot(int playerID)
{
    AutopilotCarobj(GetCarObject(playerID));
}

/*
================
BedDance_TuneShopSettingOpen
================
*/
void BedDance_TuneShopSettingOpen(void)
{
    tDanceCtrl.play_mode = PERF_DANCEEVENT_FREE;
}

/*
================
BedDance_TuneShopSettingClose
================
*/
void BedDance_TuneShopSettingClose(void)
{
    tDanceCtrl.play_mode = PERF_DANCEEVENT_NONE;
}

/*
================
BedDance_Transform_PointInit

The points for the parts of the car that move: none yet. -1 for the bonus and the total keeps them from being shown
================
*/
void BedDance_Transform_PointInit(void)
{
    int cnt;

    for (cnt = 0; cnt < 2; cnt++) {
        memset(transDisp + cnt, 0, sizeof(StTransformPointIF));
        (transDisp + cnt)->bonus_pnt = -1;
        (transDisp + cnt)->total_pnt = -1;
    }
}

/*
================
BedDance_Transform_PointDisplay

Shows both players' points for the parts of the car that move
================
*/
void BedDance_Transform_PointDisplay(int alpha, int flag)
{
    int p1Point;
    int p2Point;    // our name

    p1Point = BedDance_Transform_GetBonusPoint(0);
    p2Point = BedDance_Transform_GetBonusPoint(1);
    if (p2Point != 0) {
        if (p1Point < 0) {
            BedDance_Transform_SetBonusPoint(0, 0);
        }
    }
    Trasnform_PoitnDisp(&transDisp[0], &transDisp[1], alpha, flag);
}

/*
================
BedDance_Transform_GetElevetionPoint
================
*/
int BedDance_Transform_GetElevetionPoint(int playerID)
{
    return (transDisp + playerID)->trans_pnt;
}

/*
================
BedDance_Transform_SetElevetionPoint
================
*/
int BedDance_Transform_SetElevetionPoint(int playerID, int point)
{
    (transDisp + playerID)->trans_pnt = point;
    return point;
}

/*
================
BedDance_Transform_GetSpinPoint
================
*/
int BedDance_Transform_GetSpinPoint(int playerID)
{
    return (transDisp + playerID)->rot_pnt;
}

/*
================
BedDance_Transform_SetSpinPoint
================
*/
int BedDance_Transform_SetSpinPoint(int playerID, int point)
{
    (transDisp + playerID)->rot_pnt = point;
    return point;
}

/*
================
BedDance_Transform_GetBonusPoint
================
*/
int BedDance_Transform_GetBonusPoint(int playerID)
{
    return (transDisp + playerID)->bonus_pnt;
}

/*
================
BedDance_Transform_SetBonusPoint
================
*/
int BedDance_Transform_SetBonusPoint(int playerID, int point)
{
    (transDisp + playerID)->bonus_pnt = point;
    return point;
}

/*
================
BedDance_Transform_GetTotalPoint
================
*/
int BedDance_Transform_GetTotalPoint(int playerID)
{
    return (transDisp + playerID)->total_pnt;
}

/*
================
BedDance_Transform_SetTotalPoint
================
*/
int BedDance_Transform_SetTotalPoint(int playerID, int point)
{
    (transDisp + playerID)->total_pnt = point;
    return point;
}

/*
================
BedDance_BonusTimeCount

The time after a special trick in which a player gets more points
================
*/
void BedDance_BonusTimeCount(int playerID)
{
    tDanceCtrl.effectBonusTime[playerID]--;
    if (tDanceCtrl.effectBonusTime[playerID] < 0) {
        tDanceCtrl.effectBonusTime[playerID] = 0;
    }
}

/*
================
BedDance_IsBonus
================
*/
int BedDance_IsBonus(int playerID)
{
    return tDanceCtrl.effectBonusTime[playerID] > 0;
}

/*
================
BedDance_GetCarAward

What a player's car has done in this dance
================
*/
StCarAward *BedDance_GetCarAward(int playerID)
{
    StGamePlayer *pPlayer;

    pPlayer = tGameMaster.gamePlayer[playerID];
    return &pPlayer->carAward;
}
