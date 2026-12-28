// 5eval.c -- the audience of a dance: ten spectators who watch both players and vote for one of them
//
// All of them get the same news from the game, a StEvalCommunicator, and write into it how many vote for whom. The game lets them in and out, but nothing in it
// calls do_evalObject(), set_communicate() or get_communicate(): in the finished game nobody votes.

#include "common.h"

static int perform_check_evalObject(StEvalObject *pEObj);
static int seeing_evalObject(StEvalCommunicator *pEComm, StEvalObject *pEObj);
static int voting_evalObject(StEvalCommunicator *pEComm, StEvalObject *pEObj);
static int totaly_evalObject_sideRate(StEvalManager *pEManager);
static int totaly_evalObject_votingRate(StEvalManager *pEManager);
static int nextseeing_evalObject(StEvalCommunicator *pEComm, StEvalObject *pEObj);
static int modify_evalObject(StEvalObject *pEObj);
static int setup_evalObject(StEvalObject *pEObj);
static StEvalManager EvalManager;
static StEvalCommunicator EvalCommunicator;

/*
================
perform_check_evalObject

How much a spectator likes each player (`sideRate`, 0 to 1): 0.02 more in each picture in which the player's performance changes by more than 0.3,
and 0.01 less when he looks and nothing happens
================
*/
static int perform_check_evalObject(StEvalObject *pEObj)
{
    float curAvg;
    float prevAvg;

    curAvg = (pEObj->onecurPerf[0] + pEObj->onecurPerf[1]) * 0.5f;
    prevAvg = (pEObj->oneprevPerf[0] + pEObj->oneprevPerf[1]) * 0.5f;
    if (curAvg > prevAvg + 0.3f || curAvg < prevAvg - 0.3f) {
        pEObj->sideRate[0].side_rate += 0.02f;
        if (pEObj->sideRate[0].side_rate > 1.0f) {
            pEObj->sideRate[0].side_rate = 1.0f;
        }
    }
    if (pEObj->seeingCheck == 1) {
        pEObj->sideRate[0].side_rate -= 0.01f;
        if (pEObj->sideRate[0].side_rate < 0.0f) {
            pEObj->sideRate[0].side_rate = 0.0f;
        }
    }

    curAvg = (pEObj->twocurPerf[0] + pEObj->twocurPerf[1]) * 0.5f;
    prevAvg = (pEObj->twoprevPerf[0] + pEObj->twoprevPerf[1]) * 0.5f;
    if (curAvg > prevAvg + 0.3f || curAvg < prevAvg - 0.3f) {
        pEObj->sideRate[1].side_rate += 0.02f;
        if (pEObj->sideRate[1].side_rate > 1.0f) {
            pEObj->sideRate[1].side_rate = 1.0f;
        }
    }
    if (pEObj->seeingCheck == 1) {
        pEObj->sideRate[1].side_rate -= 0.01f;
        if (pEObj->sideRate[1].side_rate < 0.0f) {
            pEObj->sideRate[1].side_rate = 0.0f;
        }
    }
    return 1;
}

/*
================
seeing_evalObject

A spectator watches both players
================
*/
static int seeing_evalObject(StEvalCommunicator *pEComm, StEvalObject *pEObj)
{
    pEObj->onecurPerf[0] = pEComm->perf_valueone[0];
    pEObj->onecurPerf[1] = pEComm->perf_valueone[1];
    pEObj->twocurPerf[0] = pEComm->perf_valuetwo[0];
    pEObj->twocurPerf[1] = pEComm->perf_valuetwo[1];
    perform_check_evalObject(pEObj);
    pEObj->oneprevPerf[0] = pEObj->onecurPerf[0];
    pEObj->oneprevPerf[1] = pEObj->onecurPerf[1];
    pEObj->twoprevPerf[0] = pEObj->twocurPerf[0];
    pEObj->twoprevPerf[1] = pEObj->twocurPerf[1];
    return 1;
}

/*
================
voting_evalObject

A spectator decides for whom he votes (EVALOBJECT_ONESIDE ...). One whose liking lies between 0.3 and 0.49 is neutral.
================
*/
static int voting_evalObject(StEvalCommunicator *pEComm, StEvalObject *pEObj)
{
    float rate[2];
    int fixVote = EVALOBJECT_ONESIDE;
    int cnt = 0;

    rate[0] = pEObj->sideRate[0].side_rate;
    rate[1] = pEObj->sideRate[1].side_rate;
    for (cnt = 0; cnt < 2; cnt++) {
        if (cnt == 0) {
            fixVote = EVALOBJECT_ONESIDE;
        }
        if (rate[cnt] < 0.29f) {
            continue;
        }
        if (rate[cnt] < 0.49 && rate[cnt] > 0.3f) {
            pEObj->vote = EVALOBJECT_NEUTRAL;
        } else if (rate[cnt] < 0.79f && rate[cnt] > 0.5f) {
            pEObj->vote = fixVote;
        } else if (rate[cnt] < 0.99f && rate[cnt] > 0.8f) {
            pEObj->vote = fixVote;
        } else {
            pEObj->vote = fixVote;
        }
    }
    return 1;
}

/*
================
totaly_evalObject_stressRate

The mean of the spectators' `stress_rate`, which nothing ever changes from 0
================
*/
int totaly_evalObject_stressRate(StEvalManager *pEManager)
{
    int cnt;
    float total_stress = 0.0f;

    for (cnt = 0; cnt < EvalManager.evalObjectNum; cnt++) {
        total_stress += EvalManager.evalObject[cnt].stress_rate;
    }
    EvalManager.total_stress_rate = total_stress / EvalManager.evalObjectNum;
    return 1;
}

/*
================
totaly_evalObject_sideRate

The same as totaly_evalObject_stressRate()
================
*/
static int totaly_evalObject_sideRate(StEvalManager *pEManager)
{
    int cnt;
    float total_stress = 0.0f;

    // BUG: copied from totaly_evalObject_stressRate(), so nothing adds up `sideRate`
    for (cnt = 0; cnt < EvalManager.evalObjectNum; cnt++) {
        total_stress += EvalManager.evalObject[cnt].stress_rate;
    }
    EvalManager.total_stress_rate = total_stress / EvalManager.evalObjectNum;
    return 1;
}

/*
================
totaly_evalObject_votingRate

Counts the votes for each player and tells the game
================
*/
static int totaly_evalObject_votingRate(StEvalManager *pEManager)
{
    StEvalObject *pEObj;
    int cnt;
    float voting_oneside = 0.0f;
    float voting_twoside = 0.0f;
    float total_stress = 0.0f;

    for (cnt = 0; cnt < EvalManager.evalObjectNum; cnt++) {
        pEObj = &EvalManager.evalObject[cnt];
        switch (pEObj->vote) {
        case EVALOBJECT_NEUTRAL:
            break;
        case EVALOBJECT_ONESIDE:
        case EVALOBJECT_ONEFAVORITE:
            voting_oneside += 1.0f;
            break;
        case EVALOBJECT_TWOSIDE:
        case EVALOBJECT_TWOFAVORITE:
            voting_twoside += 1.0f;
            break;
        }
    }
    EvalManager.total_stress_rate = total_stress / EvalManager.evalObjectNum;
    EvalManager.evalComm->oneside_vote = voting_oneside;
    EvalManager.evalComm->twoside_vote = voting_twoside;
    EvalManager.evalComm->voter_max = 10;
    EvalManager.evalComm->voting_max = voting_oneside + voting_twoside;
    return 1;
}

/*
================
nextseeing_evalObject

A spectator looks for one picture (`seeingCheck`), then not again for up to 128 pictures
================
*/
static int nextseeing_evalObject(StEvalCommunicator *pEComm, StEvalObject *pEObj)
{
    if (pEObj->seeingCheck == 1) {
        pEObj->nextSeeing = abs((rand() & 0xFF) - 128);
        pEObj->seeingCheck = 0;
    } else {
        pEObj->nextSeeing--;
        if (pEObj->nextSeeing < 0) {
            pEObj->seeingCheck = 1;
        }
    }
    return 1;
}

/*
================
totaly_evalObject

Works out what all spectators together think
================
*/
int totaly_evalObject(StEvalManager *pEManager)
{
    totaly_evalObject_stressRate(pEManager);
    totaly_evalObject_sideRate(pEManager);
    totaly_evalObject_votingRate(pEManager);
    return 1;
}

/*
================
do_evalObject

The spectators' work in each picture: they watch and vote. Nothing in the game calls it.
================
*/
int do_evalObject(void)
{
    StEvalCommunicator *pEComm = EvalManager.evalComm;
    StEvalObject *pEObj;
    int cnt;

    for (cnt = 0; cnt < EvalManager.evalObjectNum; cnt++) {
        pEObj = &EvalManager.evalObject[cnt];
        seeing_evalObject(pEComm, pEObj);
        voting_evalObject(pEComm, pEObj);
        nextseeing_evalObject(pEComm, pEObj);
    }
    totaly_evalObject(&EvalManager);
    return 1;
}

/*
================
modify_evalObject

Does nothing. Nothing in the game calls it.
================
*/
static int modify_evalObject(StEvalObject *pEObj)
{
    return 1;
}

/*
================
setup_evalObject

Sets up a spectator who has seen nothing yet
================
*/
static int setup_evalObject(StEvalObject *pEObj)
{
    pEObj->vote = EVALOBJECT_ONESIDE;
    pEObj->side = 0;
    pEObj->nextSeeing = 0;
    pEObj->seeingCheck = 0;
    pEObj->sideRate[0].side_rate = 0.0f;
    pEObj->sideRate[1].side_rate = 0.0f;
    pEObj->vote_rate = 0.0f;
    pEObj->stress_rate = 0.0f;
    pEObj->favoriteType = OBJECTFAVORITE_DYNAMICS;
    pEObj->perf_list = makeNullList();
    if (!pEObj->perf_list) {
        abort();
    }
    return 1;
}

/*
================
init_evalObject

Lets the ten spectators in
================
*/
int init_evalObject(void)
{
    int cnt = 0;

    EvalManager.evalObjectNum = 10;
    EvalManager.evalComm = &EvalCommunicator;
    EvalManager.evalComm->voter_max = 10;
    EvalManager.evalObject = Malloc(sizeof(StEvalObject) * 10);
    for (cnt = 0; cnt < EvalManager.evalObjectNum; cnt++) {
        setup_evalObject(&EvalManager.evalObject[cnt]);
    }
    return 1;
}

/*
================
delete_evalObject

Frees the spectators
================
*/
int delete_evalObject(void)
{
    StEvalObject *pEObj;
    int cnt;

    for (cnt = 0; cnt < EvalManager.evalObjectNum; cnt++) {
        pEObj = &EvalManager.evalObject[cnt];
        listDestroy(pEObj->perf_list);
    }
    Free(EvalManager.evalObject);
    EvalManager.evalObjectNum = -1;
    return 1;
}

/*
================
get_communicate

What the spectators and the game tell each other. Nothing in the game calls it.
================
*/
StEvalCommunicator get_communicate(void)
{
    StEvalCommunicator comm;

    comm = *EvalManager.evalComm;
    return comm;
}

/*
================
set_communicate

Tells the spectators how the players do. Nothing in the game calls it.
================
*/
int set_communicate(StEvalCommunicator comm)
{
    *EvalManager.evalComm = comm;
    return 1;
}
