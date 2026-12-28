// 1mcforma.c -- formatting a memory card
//
// ExMcFormat(), called in every frame, goes from phase to phase. A PHASE_ function returns 0 to be called again in the next frame, 8 to go on with
// the next phase at once, 4 when all is done and 2 when it has failed.

#include "common.h"

static int PHASE_McGetInfo(void);
static int PHASE_McGetInfo_WAIT(void);
static int PHASE_McFormat(void);
static int PHASE_McFormat_WAIT(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
} FormatWK;

/*
================
GetMcFormatResult

How the formatting ended: 0 done, -2 the card was changed, -3 there is none, -13 formatting failed
================
*/
int GetMcFormatResult(void)
{
    return FormatWK.Result;
}

/*
================
PHASE_McGetInfo

Checks whether the card is there
================
*/
static int PHASE_McGetInfo(void)
{
    CommandMcGetInfo(FormatWK.PortNum, FormatWK.SlotNum, 0);
    FormatWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McGetInfo_WAIT

Waits for the check on the card
================
*/
static int PHASE_McGetInfo_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        switch (GetMcResult()) {
        case sceMcResChangedCard:
        default:
            FormatWK.Result = -2;
            return 2;
        case sceMcResSucceed:
        case sceMcResNoFormat:
            FormatWK.PhaseNum++;
            return 0;
        }
    case 2:
    default:
        FormatWK.Result = -3;
        return 2;
    }
}

/*
================
PHASE_McFormat

Starts to format the card
================
*/
static int PHASE_McFormat(void)
{
    CommandMcFormat(FormatWK.PortNum, FormatWK.SlotNum);
    FormatWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_McFormat_WAIT

Waits until the card is formatted
================
*/
static int PHASE_McFormat_WAIT(void)
{
    switch (GetMcCondition()) {
    case 0:
        return 0;
    case 1:
        FormatWK.Result = 0;
        return 4;
    case -2:
    default:
        FormatWK.Result = -13;
        return 2;
    case 2:
        FormatWK.Result = -3;
        return 2;
    }
}

/*
================
ExMcFormat

Carries on with the formatting. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcFormat(void)
{
    static int (*FUNC[4])() = {
        PHASE_McGetInfo,
        PHASE_McGetInfo_WAIT,
        PHASE_McFormat,
        PHASE_McFormat_WAIT
    };
    int ret;

    do {
        ret = (*FUNC[FormatWK.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        FormatWK.IsComplete = -1;
    } else if (ret == 4) {
        FormatWK.IsComplete = 1;
    }
    return FormatWK.IsComplete;
}

/*
================
EntryMcFormat

Begins to format the memory card in PortNum and SlotNum
================
*/
void EntryMcFormat(int PortNum, int SlotNum)
{
    FormatWK.PortNum = PortNum;
    FormatWK.SlotNum = SlotNum;
    FormatWK.PhaseNum = 0;
    FormatWK.IsComplete = 0;
}
