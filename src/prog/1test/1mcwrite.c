// 1mcwrite.c -- writing a block of data to a file on the memory card
//
// ExMcWrite(), called in every frame, goes from phase to phase: checks the card, opens the file, seeks to the offset, writes the data and
// closes the file. A PHASE_ function returns 0 to be called again in the next frame, 8 to go on with the next phase at once, 4 when all is
// done and 2 when it has failed.

#include "common.h"

static int PHASE_McGetInfo(void);
static int PHASE_McGetInfo_WAIT(void);
static int PHASE_McOpen(void);
static int PHASE_McOpen_WAIT(void);
static int PHASE_McSeek(void);
static int PHASE_McSeek_WAIT(void);
static int PHASE_McWrite(void);
static int PHASE_McWrite_WAIT(void);
static int PHASE_McClose(void);
static int PHASE_McClose_WAIT(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    char FName[64];                                 // 0xA
    int Offset;                                     // 0x4C
    int Size;                                       // 0x50
    void *Data;                                     // 0x54
} WriteWK;

/*
================
GetMcWriteResult

How the writing ended: 0 done, -1 the card isn't formatted, -2 it was changed, -3 there is none,
and -10 opening, -11 closing, -15 seeking or -17 writing failed
================
*/
int GetMcWriteResult(void)
{
    return WriteWK.Result;
}

/*
================
PHASE_McGetInfo

Begins to check the memory card
================
*/
static int PHASE_McGetInfo(void)
{
    CommandMcGetInfo(WriteWK.PortNum, WriteWK.SlotNum, 0);
    WriteWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McGetInfo_WAIT

Waits until the card check finishes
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
            WriteWK.Result = -1;
            return 2;
        case sceMcResChangedCard:
        default:
            WriteWK.Result = -2;
            return 2;
        case sceMcResSucceed:
            WriteWK.PhaseNum++;
            return 0;
        }
    case 2:
    default:
        WriteWK.Result = -3;
        return 2;
    }
}

/*
================
PHASE_McOpen

Begins to open the file for writing
================
*/
static int PHASE_McOpen(void)
{
    CommandMcOpen(WriteWK.PortNum, WriteWK.SlotNum, WriteWK.FName, SCE_WRONLY);
    WriteWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McOpen_WAIT

Waits until the file is open
================
*/
static int PHASE_McOpen_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        WriteWK.Result = McSYS.Result;
        WriteWK.PhaseNum++;
        return 0;
    case -2:
        WriteWK.Result = -10;
        return 2;
    case 2:
        WriteWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McSeek

Begins to seek to the write offset in the file
================
*/
static int PHASE_McSeek(void)
{
    CommandMcSeek(WriteWK.Result, WriteWK.Offset, SCE_SEEK_SET);
    WriteWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McSeek_WAIT

Waits until the seek finishes
================
*/
static int PHASE_McSeek_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        WriteWK.PhaseNum++;
        return 0;
    case -2:
        WriteWK.Result = -15;
        return 2;
    case 2:
        WriteWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McWrite

Begins to write the data to the file
================
*/
static int PHASE_McWrite(void)
{
    CommandMcWrite(WriteWK.Result, WriteWK.Size, WriteWK.Data);
    WriteWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McWrite_WAIT

Waits until the write finishes
================
*/
static int PHASE_McWrite_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        WriteWK.PhaseNum++;
        return 0;
    case -2:
        WriteWK.Result = -17;
        return 2;
    case 2:
        WriteWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McClose

Begins to close the file
================
*/
static int PHASE_McClose(void)
{
    CommandMcClose(WriteWK.Result);
    WriteWK.PhaseNum++;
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
        WriteWK.Result = McSYS.Result;
        return 4;
    case -2:
        WriteWK.Result = -11;
        return 2;
    case 2:
        WriteWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
ExMcWrite

Carries on with the writing. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcWrite(void)
{
    static int (*FUNC[10])() = {
        PHASE_McGetInfo,
        PHASE_McGetInfo_WAIT,
        PHASE_McOpen,
        PHASE_McOpen_WAIT,
        PHASE_McSeek,
        PHASE_McSeek_WAIT,
        PHASE_McWrite,
        PHASE_McWrite_WAIT,
        PHASE_McClose,
        PHASE_McClose_WAIT
    };
    int ret;

    do {
        ret = (*FUNC[WriteWK.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        WriteWK.IsComplete = -1;
    } else if (ret == 4) {
        WriteWK.IsComplete = 1;
    }
    return WriteWK.IsComplete;
}

/*
================
EntryMcWrite

Begins to write Size bytes from Data at Offset in FName. If FName is NULL, the previous name stays.
================
*/
void EntryMcWrite(int PortNum, int SlotNum, char *FName, void *Data, int Offset, int Size)
{
    if (FName) {
        strcpy(WriteWK.FName, FName);
    }
    WriteWK.PortNum = PortNum;
    WriteWK.SlotNum = SlotNum;
    WriteWK.PhaseNum = 0;
    WriteWK.IsComplete = 0;
    WriteWK.Offset = Offset;
    WriteWK.Size = Size;
    WriteWK.Data = Data;
}
