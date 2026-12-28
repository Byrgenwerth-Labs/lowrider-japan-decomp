// 1mcload.c -- loading a part of the saved games from the memory card, with all that can come up: no card, no files, or broken data
//
// ExMcLoad(), called in every frame, goes from phase to phase. A PHASE_ function returns 0 to be called again, 8 to go on with the next phase at
// once, 4 when all is done and 2 when it has failed. The caller of EntryMcLoad() hands over the functions that ask the player.

#include "common.h"

static int IsExit(void);
static int IsKakunin(void);
static void SetMessageNumber(int MessageNum);
static int PHASE_FIND_START(void);
static int PHASE_FIND(void);
static int PHASE_FIND_END(void);
static int PHASE_READ_START(void);
static int PHASE_READ(void);
static int PHASE_READ_END(void);
static int PHASE_NOTEXIST_WAIT(void);
static int PHASE_WARNING_WAIT(void);
static int PHASE_COMPLETE_WAIT(void);
enum {
    PN_FIND_START = 0,
    PN_FIND = 1,
    PN_FIND_END = 2,
    PN_READ_START = 3,
    PN_READ = 4,
    PN_READ_END = 5,
    PN_NOTEXIST_WAIT = 6,
    PN_WARNING_WAIT = 7,
    PN_COMPLETE_WAIT = 8
};

static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    short IsCompleteWait;                           // 0xA
    short IsSaveMode;                               // 0xC
    int Type;                                       // 0x10
    void *Data;                                     // 0x14
    int (*IsExit)();                                // 0x18
    int (*IsKakunin)();                             // 0x1C
} LoadWK;

/*
================
IsExit

Does the player want to leave? No, if the caller gave no function for that
================
*/
static int IsExit(void)
{
    int (*exe)() = LoadWK.IsExit;

    return exe ? (*exe)() : 0;
}

/*
================
IsKakunin

Has the player confirmed the message? Yes, if the caller gave no function for that
================
*/
static int IsKakunin(void)
{
    int (*exe)() = LoadWK.IsKakunin;

    return exe ? (*exe)() : 1;
}

/*
================
GetMcLoadResult

How the loading ended: 0 done, 1 the player gave up, -1 the card isn't formatted, -2 it was changed, -3 there is none, -5 it isn't one of the
PlayStation 2, -6 the files of the game are missing, -7 they are broken, -8 there is too little room for them
================
*/
int GetMcLoadResult(void)
{
    return LoadWK.Result;
}

/*
================
SetMessageNumber

Chooses the message to show, if the caller gave a confirmation function
================
*/
static void SetMessageNumber(int MessageNum)
{
    if (LoadWK.IsKakunin) {
        SetMcMessageNumber(MessageNum);
    }
}

/*
================
PHASE_FIND_START

Warns not to remove the memory card
================
*/
static int PHASE_FIND_START(void)
{
    SetMessageNumber(McMN_WARNING);
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_FIND

Begins to look for the files of the game
================
*/
static int PHASE_FIND(void)
{
    EntryMcFind(LoadWK.PortNum, LoadWK.SlotNum, 0x0F, GetMcWildCard());
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_FIND_END

Waits for the files and decides from what was found how it goes on. When loading for a save screen, an unformatted card or missing files with enough
room end loading at once so saving can take over.
================
*/
static int PHASE_FIND_END(void)
{
    if (ExMcFind()) {
        int rr = GetMcFindResult();

        LoadWK.Result = rr;
        switch (rr) {
        case 0:
            if (McSYS.Result > GetMcFileCount()) {
                LoadWK.PhaseNum = PN_READ_START;
                return 0;
            }
            LoadWK.Result = -7;
        case -7:
            SetMessageNumber(McMN_BROKEN);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -2:
            SetMessageNumber(McMN_CHANGE);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -3:
            LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
            return 0;
        case -5:
            SetMessageNumber(McMN_NOTEXIST);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -6:
            if (LoadWK.IsSaveMode) {
                if (McSYS.Free < GetMcUseCluster()) {
                    LoadWK.Result = -8;
                    SetMessageNumber(McMN_EMPTY);
                    LoadWK.PhaseNum = PN_WARNING_WAIT;
                    return 0;
                }
            }
        case -1:
            if (LoadWK.IsSaveMode) {
                return 2;
            }
            SetMessageNumber(McMN_NOTFILE);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        default:
            SetMessageNumber(McMN_LOAD_ERROR);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_READ_START

Says that the game is being loaded
================
*/
static int PHASE_READ_START(void)
{
    SetMessageNumber(McMN_LOAD);
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_READ

Begins to read
================
*/
static int PHASE_READ(void)
{
    int type = LoadWK.Type;

    printf("LOAD=%d\n", type);
    EntryMcRead(LoadWK.PortNum, LoadWK.SlotNum, GetMcAccessFileName(type), LoadWK.Data, GetMcAccessOffset(type), GetMcAccessSize(type));
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_READ_END

Waits until the read is over and checks the checksum
================
*/
static int PHASE_READ_END(void)
{
    if (ExMcRead()) {
        int rr = GetMcReadResult();

        LoadWK.Result = rr;
        switch (rr) {
        case 0:
            if (IsMcDataChecksumOK(LoadWK.Type, LoadWK.Data)) {
                LoadWK.PhaseNum = PN_COMPLETE_WAIT;
                return 0;
            }
            LoadWK.Result = -7;
        case -7:
        case -10:
        case -11:
        case -15:
        case -16:
            SetMessageNumber(McMN_BROKEN);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -5:
            SetMessageNumber(McMN_NOTEXIST);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -1:
        case -6:
            SetMessageNumber(McMN_NOTFILE);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -2:
            SetMessageNumber(McMN_CHANGE);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -3:
            LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
            return 0;
        default:
            SetMessageNumber(McMN_LOAD_ERROR);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_NOTEXIST_WAIT

Says that there is no card. Starts over when one is inserted, or ends loading when the player confirms or leaves.
================
*/
static int PHASE_NOTEXIST_WAIT(void)
{
    SetMessageNumber(McMN_NOTEXIST);
    LoadWK.Result = -3;
    if (IsMcardExist()) {
        LoadWK.PhaseNum = PN_FIND_START;
        return 0;
    } else if (IsKakunin()) {
        return 2;
    } else if (IsExit()) {
        return 2;
    }
    return 0;
}

/*
================
PHASE_WARNING_WAIT

Waits until the player has seen the message, then loading ends
================
*/
static int PHASE_WARNING_WAIT(void)
{
    if (!IsMcardExist()) {
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else if (IsKakunin()) {
        return 2;
    } else if (IsExit()) {
        LoadWK.Result = 1;
        return 2;
    }
    return 0;
}

/*
================
PHASE_COMPLETE_WAIT

Says that loading is done, and waits for the player if the caller wants it
================
*/
static int PHASE_COMPLETE_WAIT(void)
{
    SetMessageNumber(McMN_LOAD_COMPLETE);
    if (LoadWK.IsCompleteWait) {
        if (IsKakunin()) {
            return 4;
        } else if (IsExit()) {
            LoadWK.Result = 1;
            return 4;
        }
        return 0;
    }
    return 4;
}

/*
================
ExMcLoad

Carries on with loading. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcLoad(void)
{
    static int (*TABLE[9])() = {
        PHASE_FIND_START,
        PHASE_FIND,
        PHASE_FIND_END,
        PHASE_READ_START,
        PHASE_READ,
        PHASE_READ_END,
        PHASE_NOTEXIST_WAIT,
        PHASE_WARNING_WAIT,
        PHASE_COMPLETE_WAIT
    };
    int ret;

    do {
        ret = (*TABLE[LoadWK.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        LoadWK.IsComplete = -1;
    } else if (ret == 4) {
        LoadWK.IsComplete = 1;
    }
    return LoadWK.IsComplete;
}

/*
================
EntryMcLoad

Begins to load the part Type of the saved games into Data. When IsSaveMode is set, an unformatted card or missing files with enough room end loading
so saving can take over.
================
*/
void EntryMcLoad(int PortNum, int SlotNum, int Type, void *Data, int IsCompleteWait, int IsSaveMode,
        int (*IsExit)(), int (*IsKakunin)())
{
    LoadWK.PortNum = PortNum;
    LoadWK.SlotNum = SlotNum;
    LoadWK.PhaseNum = PN_FIND_START;
    LoadWK.IsComplete = 0;
    LoadWK.Type = Type;
    LoadWK.Data = Data;
    LoadWK.IsCompleteWait = IsCompleteWait;
    LoadWK.IsSaveMode = IsSaveMode;
    LoadWK.IsExit = IsExit;
    LoadWK.IsKakunin = IsKakunin;
}
