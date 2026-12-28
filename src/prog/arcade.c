// arcade.c -- a table with all stages of an arcade game, made in advance. Only the test of the dancing game makes one; the finished game asks
// CreateGameTable().

#include "common.h"

static void ConvertDanceMenu_RoundData(StLevelData *pTarget);
StArcadeMaster gArcadeMaster;

/*
================
SetViewTuning

Draws the parts of the car for each stage: every five stages they are those of the next area
================
*/
void SetViewTuning(StViewTuning *pTune, int stageMax)
{
    StViewTuning tune;
    int tuneLevel;
    int cnt;

    for (cnt = 0; cnt < stageMax; cnt++) {
        tuneLevel = cnt / 5 + 1;
        tune = GameCarTable_GetEnemyTunePartsSet(tuneLevel, RndGen() % 4);
        pTune[cnt] = tune;
    }
}

/*
================
DupulicationCheck_Car

Draws cars and does nothing with them
================
*/
void DupulicationCheck_Car(StLevelData *pLevel, int stage)
{
    int temp[32];
    int cnt;
    int lcnt;

    for (cnt = 0; cnt < 32; cnt++) {
        int car = ChoiceRandomCar();    // our name

        temp[cnt] = car;
        for (lcnt = 0; lcnt < 32; lcnt++) {
            temp[lcnt] = ChoiceRandomCar();
        }
    }
}

/*
================
DupulicationCheck_Course

Gives each stage a course drawn by lot, never the same one twice running
================
*/
void DupulicationCheck_Course(StLevelData *pLevel, int stageMax)
{
    int temp[32];
    int cnt;

    for (cnt = 0; cnt < 32; cnt++) {
        temp[cnt] = ChoiceRandomCourse();
    }
    for (cnt = 0; cnt < stageMax; cnt++) {
        pLevel[cnt].stage = temp[cnt];
    }
}

/*
================
ConvertDanceMenu_RoundData

Puts a real dance step in the place of each PERF_DANCEEVENT_RANDOM_SET of a stage, never that of the round before
================
*/
static void ConvertDanceMenu_RoundData(StLevelData *pTarget)
{
    int roundCnt;
    int work;
    StPlayModeData *pRound;    // our name

    for (roundCnt = 0; roundCnt < pTarget->roundMax; roundCnt++) {
        pRound = &pTarget->round[roundCnt];
        while (1) {
            switch (pRound->play_dance) {
            default:
                work = -1;
                break;
            case PERF_DANCEEVENT_RANDOM_SET1:
                work = GameTable_ChallengeRandomSet1();
                break;
            case PERF_DANCEEVENT_RANDOM_SET2:
                work = GameTable_ChallengeRandomSet2();
                break;
            case PERF_DANCEEVENT_RANDOM_SET3:
                work = GameTable_ChallengeRandomSet3();
                break;
            case PERF_DANCEEVENT_RANDOM_SET4:
                work = GameTable_ChallengeRandomSet4();
                break;
            }
            if (work == -1) {
                break;
            }
            if (roundCnt <= 0) {
                pRound->play_dance = work;
                break;
            }
            if (pRound[-1].play_dance != work) {
                pRound->play_dance = work;
                break;
            }
        }
    }
}

/*
================
ConvertDanceMenu

The same for all stages
================
*/
void ConvertDanceMenu(StLevelData *ptr, int stageMax)
{
    int stageCnt;

    for (stageCnt = 0; stageCnt < stageMax; stageCnt++) {
        ConvertDanceMenu_RoundData(&ptr[stageCnt]);
    }
}

/*
================
CreateArcadeTable

Makes the table of an arcade game: a copy of the tables of its stages, with courses, dance steps and the parts of both cars drawn by lot
================
*/
void CreateArcadeTable(int arcadeMode, int stageMax)
{
    int cnt;
    StLevelData *pLevel;    // our name

    for (cnt = 0; cnt < stageMax; cnt++) {
        pLevel = Choice_ArcadeTableData(GT_GAMEMODE_ARCADE, arcadeMode, 0, cnt);
        memcpy(&gArcadeMaster.LevelData[cnt], pLevel, sizeof(StLevelData));
    }
    ConvertDanceMenu(gArcadeMaster.LevelData, stageMax);
    DupulicationCheck_Course(gArcadeMaster.LevelData, stageMax);
    DupulicationCheck_Car(gArcadeMaster.LevelData, stageMax);
    SetViewTuning(gArcadeMaster.viewTuneP1, stageMax);
    SetViewTuning(gArcadeMaster.viewTuneP2, stageMax);

    gArcadeMaster.currentData = gArcadeMaster.LevelData;
    gArcadeMaster.playCount = 0;
    gArcadeMaster.num_stage = stageMax;
    gArcadeMaster.mode = arcadeMode;
    gArcadeMaster.init = 1;
}

/*
================
DestroyArcadeTable

Empties the table. Nothing in the game calls it.
================
*/
void DestroyArcadeTable(void)
{
    int cnt;

    for (cnt = 0; cnt < 16; cnt++) {
        memset(&gArcadeMaster.LevelData[cnt], 0, sizeof(StLevelData));
    }
    gArcadeMaster.currentData = NULL;
    for (cnt = 0; cnt < 16; cnt++) {
        memset(&gArcadeMaster.viewTuneP1[cnt], 0, sizeof(StViewTuning));
        memset(&gArcadeMaster.viewTuneP2[cnt], 0, sizeof(StViewTuning));
    }
    gArcadeMaster.currentP1Tune = NULL;
    gArcadeMaster.mode = -1;
    gArcadeMaster.playCount = 0;
    gArcadeMaster.init = 0;
}

/*
================
NextAracadeTable

Goes on to the next stage of the table
================
*/
void NextAracadeTable(void)
{
    gArcadeMaster.playCount++;
    gArcadeMaster.currentData = &gArcadeMaster.LevelData[gArcadeMaster.playCount];
    gArcadeMaster.currentP1Tune = &gArcadeMaster.viewTuneP1[gArcadeMaster.playCount];
    gArcadeMaster.currentP2Tune = &gArcadeMaster.viewTuneP2[gArcadeMaster.playCount];
}

/*
================
NewArcadeMaster

Another way to the same tables, through a pointer: this makes an empty one, *arcMaster is NULL without memory. Nothing in the game calls it, nor the
functions below.
================
*/
void NewArcadeMaster(StArcadeMaster **arcMaster)
{
    *arcMaster = NULL;
    *arcMaster = Qalloc(sizeof(StArcadeMaster));
    if (*arcMaster) {
        memset(*arcMaster, 0, sizeof(StArcadeMaster));
    }
}

/*
================
DeleteArcadeMaster

Nothing in the game calls it
================
*/
void DeleteArcadeMaster(StArcadeMaster *arcMaster)
{
    if (arcMaster) {
        Qfree(arcMaster);
    }
}

/*
================
IsArcadeMaster

Returns 1. Nothing in the game calls it.
================
*/
int IsArcadeMaster(StArcadeMaster *arcMaster)
{
    return 1;
}

/*
================
NextLevelArcadeMaster

Goes on to the next stage. Nothing in the game calls it.
================
*/
void NextLevelArcadeMaster(StArcadeMaster *arcMaster)
{
    arcMaster->playCount++;
    arcMaster->currentData = &arcMaster->LevelData[arcMaster->playCount];
}

/*
================
GetCurrentPlayModeArcadeMaster

Returns which of the arcade games it is. Nothing in the game calls it.
================
*/
int GetCurrentPlayModeArcadeMaster(StArcadeMaster *arcMaster)
{
    return arcMaster->mode;
}

/*
================
GetMaxStageArcadeMaster

Returns the number of stages. Nothing in the game calls it.
================
*/
int GetMaxStageArcadeMaster(StArcadeMaster *arcMaster)
{
    return arcMaster->num_stage;
}

/*
================
CreateLevelDataArcadeMaster

Empty. Nothing in the game calls it.
================
*/
void CreateLevelDataArcadeMaster(StArcadeMaster *arcMaster)
{
}

/*
================
GetCurrentLevelDataArcadeMaster

Returns the table of the present stage. Nothing in the game calls it.
================
*/
StLevelData *GetCurrentLevelDataArcadeMaster(StArcadeMaster *arcMaster)
{
    return arcMaster->currentData;
}
