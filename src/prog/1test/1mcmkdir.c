// 1mcmkdir.c -- creating a directory on the memory card
//
// ExMcMkdir(), called in every frame, goes from phase to phase. A MODE_ function returns 0 to be called again, 8 to go on with the next phase at
// once, 4 when all is done and 2 when it has failed.

#include "common.h"

static int MODE_CommandMcGetInfo(void);
static int MODE_CheckMcGetInfo(void);
static int MODE_McMkDir(void);
static int MODE_CheckMcMkDir(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    char FName[128];                                // 0xA
} MkdirWK;

/*
================
GetMcMkdirResult

How creating the directory ended: 0 done, -1 the card isn't formatted, -2 it was changed, -3 there is none, -14 making the directory failed
================
*/
int GetMcMkdirResult(void)
{
    return MkdirWK.Result;
}

/*
================
MODE_CommandMcGetInfo

Asks the memory card system to check the card
================
*/
static int MODE_CommandMcGetInfo(void)
{
    CommandMcGetInfo(MkdirWK.PortNum, MkdirWK.SlotNum, 0);
    MkdirWK.PhaseNum++;
    return 0;
}

/*
================
MODE_CheckMcGetInfo

Waits until the card has been checked, and stops on an unformatted, changed or missing card
================
*/
static int MODE_CheckMcGetInfo(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        switch (GetMcResult()) {
        case sceMcResNoFormat:
            MkdirWK.Result = -1;
            return 2;
        case sceMcResChangedCard:
        default:
            MkdirWK.Result = -2;
            return 2;
        case sceMcResSucceed:
            MkdirWK.PhaseNum++;
            return 0;
        }
    case 2:
    default:
        MkdirWK.Result = -3;
        return 2;
    }
}

/*
================
MODE_McMkDir

Asks the memory card system to create the directory
================
*/
static int MODE_McMkDir(void)
{
    CommandMcMkdir(MkdirWK.PortNum, MkdirWK.SlotNum, MkdirWK.FName);
    MkdirWK.PhaseNum++;
    return 0;
}

/*
================
MODE_CheckMcMkDir

Waits until the directory is created
================
*/
static int MODE_CheckMcMkDir(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        MkdirWK.Result = 0;
        return 4;
    case -2:
        MkdirWK.Result = -14;
        return 2;
    case 2:
        MkdirWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
ExMcMkdir

Carries on with creating the directory. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcMkdir(void)
{
    static struct {
        int (*FUNC)();
        int Flag;
    } TABLE[4] = {
        { MODE_CommandMcGetInfo, 0 },
        { MODE_CheckMcGetInfo, 0 },
        { MODE_McMkDir, 0 },
        { MODE_CheckMcMkDir, 0 }
    };
    int ret;

    do {
        ret = (*TABLE[MkdirWK.PhaseNum].FUNC)();
    } while (ret == 8);

    if (ret == 2) {
        MkdirWK.IsComplete = -1;
    } else if (ret == 4) {
        MkdirWK.IsComplete = 1;
    }
    return MkdirWK.IsComplete;
}

/*
================
EntryMcMkdir

Begins to create the directory FName on the card in PortNum, SlotNum. If FName is NULL, the last name stays.
================
*/
void EntryMcMkdir(int PortNum, int SlotNum, char *FName)
{
    if (FName) {
        strcpy(MkdirWK.FName, FName);
    }
    MkdirWK.PortNum = PortNum;
    MkdirWK.SlotNum = SlotNum;
    MkdirWK.PhaseNum = 0;
    MkdirWK.IsComplete = 0;
}
