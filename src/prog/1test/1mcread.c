// 1mcread.c -- reading a block of bytes from a file on the memory card
//
// ExMcRead(), called in every frame, goes from phase to phase: checking the card, opening, seeking, reading and closing. A PHASE_ function
// returns 0 to be called again, 8 to go on with the next phase at once, 4 when all is done and 2 when it has failed.

#include "common.h"

static int PHASE_McGetInfo(void);
static int PHASE_McGetInfo_WAIT(void);
static int PHASE_McOpen(void);
static int PHASE_McOpen_WAIT(void);
static int PHASE_McSeek(void);
static int PHASE_McSeek_WAIT(void);
static int PHASE_McRead(void);
static int PHASE_McRead_WAIT(void);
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
    void *Buff;                                     // 0x54
} ReadWK;

/*
================
IsMcReadComplete

Returns 0 while reading is under way, 1 when it is done, or -1 if it has failed
================
*/
int IsMcReadComplete(void)
{
    return ReadWK.IsComplete;
}

/*
================
GetMcReadResult

How the reading ended: 0 done, -1 the card isn't formatted, -2 it was changed, -3 there is none, or what Sony's library refused (-10 opening,
-11 closing, -15 seeking, -16 reading)
================
*/
int GetMcReadResult(void)
{
    return ReadWK.Result;
}

/*
================
PHASE_McGetInfo

Asks for the memory card's status
================
*/
static int PHASE_McGetInfo(void)
{
    CommandMcGetInfo(ReadWK.PortNum, ReadWK.SlotNum, 0);
    ReadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McGetInfo_WAIT

Waits until the card's status is back and checks that it is formatted and unchanged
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
            ReadWK.Result = -1;
            return 2;
        case sceMcResChangedCard:
        default:
            ReadWK.Result = -2;
            return 2;
        case sceMcResSucceed:
            ReadWK.PhaseNum++;
            return 0;
        }
    case 2:
    default:
        ReadWK.Result = -3;
        return 2;
    }
}

/*
================
PHASE_McOpen

Asks to open the file for reading
================
*/
static int PHASE_McOpen(void)
{
    CommandMcOpen(ReadWK.PortNum, ReadWK.SlotNum, ReadWK.FName, SCE_RDONLY);
    ReadWK.PhaseNum++;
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
        ReadWK.Result = McSYS.Result;
        ReadWK.PhaseNum++;
        return 0;
    case -2:
        ReadWK.Result = -10;
        return 2;
    case 2:
        ReadWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McSeek

Asks to move to the requested offset in the file
================
*/
static int PHASE_McSeek(void)
{
    CommandMcSeek(ReadWK.Result, ReadWK.Offset, SCE_SEEK_SET);
    ReadWK.PhaseNum++;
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
        ReadWK.PhaseNum++;
        return 0;
    case -2:
        ReadWK.Result = -15;
        return 2;
    case 2:
        ReadWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McRead

Asks to read the requested bytes into the buffer
================
*/
static int PHASE_McRead(void)
{
    CommandMcRead(ReadWK.Result, ReadWK.Size, ReadWK.Buff);
    ReadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McRead_WAIT

Waits until the read finishes
================
*/
static int PHASE_McRead_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        ReadWK.PhaseNum++;
        return 0;
    case -2:
        ReadWK.Result = -16;
        return 2;
    case 2:
        ReadWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McClose

Asks to close the file
================
*/
static int PHASE_McClose(void)
{
    CommandMcClose(ReadWK.Result);
    ReadWK.PhaseNum++;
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
        ReadWK.Result = McSYS.Result;
        return 4;
    case -2:
        ReadWK.Result = -11;
        return 2;
    case 2:
        ReadWK.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
ExMcRead

Carries on with the reading. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcRead(void)
{
    static int (*FUNC[10])() = {
        PHASE_McGetInfo,
        PHASE_McGetInfo_WAIT,
        PHASE_McOpen,
        PHASE_McOpen_WAIT,
        PHASE_McSeek,
        PHASE_McSeek_WAIT,
        PHASE_McRead,
        PHASE_McRead_WAIT,
        PHASE_McClose,
        PHASE_McClose_WAIT
    };
    int ret;
    int (*exe)();

    do {
        exe = FUNC[ReadWK.PhaseNum];
        if (exe) {
            ret = (*exe)();
        } else {
            ret = 0;
        }
    } while (ret == 8);

    if (ret == 2) {
        ReadWK.IsComplete = -1;
    } else if (ret == 4) {
        ReadWK.IsComplete = 1;
    }
    return ReadWK.IsComplete;
}

/*
================
EntryMcRead

Begins to read Size bytes from FName at Offset into Buff. Keeps the previous file name if FName is NULL.
================
*/
void EntryMcRead(int PortNum, int SlotNum, char *FName, void *Buff, int Offset, int Size)
{
    if (FName) {
        strcpy(ReadWK.FName, FName);
    }
    ReadWK.PortNum = PortNum;
    ReadWK.SlotNum = SlotNum;
    ReadWK.PhaseNum = 0;
    ReadWK.IsComplete = 0;
    ReadWK.Offset = Offset;
    ReadWK.Size = Size;
    ReadWK.Buff = Buff;
}

