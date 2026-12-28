// 1mcfind.c -- checking a memory card and looking for files on it
//
// ExMcFind(), called in every frame, goes from phase to phase. A PHASE_ function returns 0 to be called again, 8 to go on with the next phase at
// once, 4 when all is done and 2 when it has failed.

#include "common.h"

static int PHASE_McGetInfo(void);
static int PHASE_McGetInfo_WAIT(void);
static int PHASE_McGetDir(void);
static int PHASE_McGetDir_WAIT(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short Mode;                                     // 0x6
    short IsComplete;                               // 0x8
    short Result;                                   // 0xA
    char FName[128];                                // 0xC
} FindINFO;

/*
================
GetMcFindResult

How the search ended: 0 done, -1 the card isn't formatted, -3 there is none, -5 it isn't one of the PlayStation 2, -6 no matching file was found,
-12 reading the directory failed
================
*/
int GetMcFindResult(void)
{
    return FindINFO.Result;
}

/*
================
PHASE_McGetInfo

Asks for the memory card's information
================
*/
static int PHASE_McGetInfo(void)
{
    CommandMcGetInfo(FindINFO.PortNum, FindINFO.SlotNum, FindINFO.Mode);
    FindINFO.PhaseNum++;
    return 8;
}

/*
================
PHASE_McGetInfo_WAIT

Waits for the card's information and checks its type and format
================
*/
static int PHASE_McGetInfo_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        if ((FindINFO.Mode & 1) && McSYS.Type != 2) {    // 2: a card of the PlayStation 2
            FindINFO.Result = -5;
            return 2;
        }
        if ((FindINFO.Mode & 4) && !McSYS.Format) {
            FindINFO.Result = -1;
            return 2;
        }
        if (FindINFO.Mode & 8) {
            FindINFO.PhaseNum++;
            return 0;
        }
        FindINFO.Result = 0;
        return 4;
    case 2:
        FindINFO.Result = -3;
        return 2;
    }
    return 0;
}

/*
================
PHASE_McGetDir

Asks for the directory entries matching the requested name
================
*/
static int PHASE_McGetDir(void)
{
    CommandMcGetDir(FindINFO.PortNum, FindINFO.SlotNum, FindINFO.FName);
    FindINFO.PhaseNum++;
    return 8;
}

/*
================
PHASE_McGetDir_WAIT

Waits for the directory search and records whether matching files were found
================
*/
static int PHASE_McGetDir_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        if (McSYS.Result > 0) {
            FindINFO.Result = 0;
            return 4;
        }
        FindINFO.Result = -6;
        return 2;
    case 2:
        FindINFO.Result = -3;
        return 2;
    case -2:
    default:
        switch (McSYS.Result) {
        case sceMcResNoFormat:
            FindINFO.Result = -1;
            return 2;
        case sceMcResNoEntry:
            FindINFO.Result = -6;
            return 2;
        default:
            FindINFO.Result = -12;
            return 2;
        }
    }
}

/*
================
ExMcFind

Carries on with the search. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcFind(void)
{
    static int (*FUNC[4])() = {
        PHASE_McGetInfo,
        PHASE_McGetInfo_WAIT,
        PHASE_McGetDir,
        PHASE_McGetDir_WAIT
    };
    int ret;

    do {
        ret = (*FUNC[FindINFO.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        FindINFO.IsComplete = -1;
    } else if (ret == 4) {
        FindINFO.IsComplete = 1;
    }
    return FindINFO.IsComplete;
}

/*
================
EntryMcFind

Begins to check the card and look for FName. Mode says what is wanted: 1 its type, 2 its free space, 4 whether it is formatted, 8 a directory
search, or a sum of them.
================
*/
void EntryMcFind(int PortNum, int SlotNum, int Mode, char *FName)
{
    if (FName) {
        strcpy(FindINFO.FName, FName);
    }
    FindINFO.PortNum = PortNum;
    FindINFO.SlotNum = SlotNum;
    FindINFO.PhaseNum = 0;
    FindINFO.Mode = Mode;
    FindINFO.IsComplete = 0;
}
