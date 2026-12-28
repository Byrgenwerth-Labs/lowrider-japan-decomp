// 1mcfile.c -- creating a file on the memory card
//
// ExMcCreateFile(), called in every frame, goes from phase to phase. A PHASE_ function returns 0 to be called again, 8 to go on with the next phase
// at once, 4 when all is done and 2 when it has failed.

#include "common.h"

static int PHASE_McGetInfo(void);
static int PHASE_McGetInfo_WAIT(void);
static int PHASE_McOpen(void);
static int PHASE_McOpen_WAIT(void);
static int PHASE_McClose(void);
static int PHASE_McClose_WAIT(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    char FName[64];                                 // 0xA
} FileWK;

/*
================
GetMcCreateFileResult

How creating the file ended: 0 done, -1 the card isn't formatted, -2 it was changed, -3 there is none, -10 opening failed, -11 closing failed
================
*/
int GetMcCreateFileResult(void)
{
    return FileWK.Result;
}

/*
================
PHASE_McGetInfo

Begins to check that a card is present
================
*/
static int PHASE_McGetInfo(void)
{
    CommandMcGetInfo(FileWK.PortNum, FileWK.SlotNum, 0);
    FileWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McGetInfo_WAIT

Waits for the card check to finish and checks that the card is formatted and unchanged
================
*/
static int PHASE_McGetInfo_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        switch (GetMcResult()) {
        case sceMcResNoFormat:
            FileWK.Result = -1;
            return 2;
        case sceMcResChangedCard:
        default:
            FileWK.Result = -2;
            return 2;
        case sceMcResSucceed:
            FileWK.PhaseNum++;
            return 0;
        }
    case 2:
    default:
        FileWK.Result = -3;
        return 2;
    }
}

/*
================
PHASE_McOpen

Begins to create and open the file
================
*/
static int PHASE_McOpen(void)
{
    CommandMcOpen(FileWK.PortNum, FileWK.SlotNum, FileWK.FName, SCE_RDONLY | SCE_WRONLY | SCE_CREAT);
    FileWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McOpen_WAIT

Waits until the file is open and keeps its file descriptor
================
*/
static int PHASE_McOpen_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        FileWK.Result = McSYS.Result;
        FileWK.PhaseNum++;
        return 0;
    case -2:
        FileWK.Result = -10;
        return 2;
    case 2:
        FileWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McClose

Begins to close the new file
================
*/
static int PHASE_McClose(void)
{
    CommandMcClose(FileWK.Result);
    FileWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McClose_WAIT

Waits until the file is closed
================
*/
static int PHASE_McClose_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        FileWK.Result = McSYS.Result;
        return 4;
    case -2:
        FileWK.Result = -11;
        return 2;
    case 2:
        FileWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
ExMcCreateFile

Carries on with creating the file. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcCreateFile(void)
{
    static int (*FUNC[6])() = {
        PHASE_McGetInfo,
        PHASE_McGetInfo_WAIT,
        PHASE_McOpen,
        PHASE_McOpen_WAIT,
        PHASE_McClose,
        PHASE_McClose_WAIT
    };
    int ret;

    do {
        ret = (*FUNC[FileWK.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        FileWK.IsComplete = -1;
    } else if (ret == 4) {
        FileWK.IsComplete = 1;
    }
    return FileWK.IsComplete;
}

/*
================
EntryMcCreateFile

Begins to create the file FName on the memory card in PortNum, SlotNum. If FName is NULL, the previous file name is kept.
================
*/
void EntryMcCreateFile(int PortNum, int SlotNum, char *FName)
{
    if (FName) {
        strcpy(FileWK.FName, FName);
    }
    FileWK.PortNum = PortNum;
    FileWK.SlotNum = SlotNum;
    FileWK.PhaseNum = 0;
    FileWK.IsComplete = 0;
}

