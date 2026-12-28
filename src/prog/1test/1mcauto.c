// 1mcauto.c -- loading a part of the saved games automatically, with formatting or creating files if needed
//
// ExMcAutoLoad(), called in every frame, goes from phase to phase. Each PHASE_... function returns 0 to be called again
// in the next frame, 8 to go on with the next phase at once, 4 when all is done, or 2 when it failed.

#include "common.h"

static int IsKakunin(void);
static int PHASE_FIND(void);
static int PHASE_FIND_END(void);
static int PHASE_FORMAT_CHECK(void);
static int PHASE_FORMAT(void);
static int PHASE_FORMAT_WAIT(void);
static int PHASE_CREATE(void);
static int PHASE_CREATE_WAIT(void);
static int PHASE_READ(void);
static int PHASE_READ_END(void);
static int PHASE_WARNING_WAIT(void);
static int PHASE_NOTEXIST_WAIT(void);
static int PHASE_NOTPS2_WAIT(void);
static int PHASE_EMPTY_WAIT(void);
static int PHASE_NOTFILE_WAIT(void);
static int PHASE_LOADERROR_WAIT(void);

enum {
    PN_FIND = 0,
    PN_FIND_END = 1,
    PN_FORMAT_CHECK = 2,
    PN_FORMAT = 3,
    PN_FORMAT_WAIT = 4,
    PN_CREATE = 5,
    PN_CREATE_WAIT = 6,
    PN_READ = 7,
    PN_READ_END = 8,
    PN_WARNING_WAIT = 9,
    PN_NOTEXIST_WAIT = 10,
    PN_NOTPS2_WAIT = 11,
    PN_EMPTY_WAIT = 12,
    PN_NOTFILE_WAIT = 13,
    PN_LOADERROR_WAIT = 14
};

static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    int Type;                                       // 0xC
    void *Data;                                     // 0x10
    void (*InitYesNo)();                            // 0x14
    int (*SelectYesNo)();                           // 0x18
    int (*IsKakunin)();                             // 0x1C
} LoadWK;

/*
================
IsKakunin

Has the player confirmed the message? Returns 1 if the caller gave no function for that
================
*/
static int IsKakunin(void)
{
    int (*exe)() = LoadWK.IsKakunin;

    return exe ? (*exe)() : 1;
}

/*
================
GetMcAutoLoadResult

How the auto-load ended: 0 done, or new files were made and nothing was loaded, -1 the card isn't formatted, -2 it was changed, -3 there is none,
-5 it isn't one of the PlayStation 2, -6 the files of the game are missing, -7 they are broken, -8 there is too little room for them
================
*/
int GetMcAutoLoadResult(void)
{
    return LoadWK.Result;
}

/*
================
PHASE_FIND

Starts looking for the game's files on the memory card
================
*/
static int PHASE_FIND(void)
{
    SetMcMessageNumber(McMN_WARNING);
    EntryMcFind(LoadWK.PortNum, LoadWK.SlotNum, 0x0F, GetMcWildCard());
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_FIND_END

Waits for the card search to finish and chooses the next phase from its result
================
*/
static int PHASE_FIND_END(void)
{
    if (ExMcFind()) {
        int rr = GetMcFindResult();

        LoadWK.Result = rr;
        (*LoadWK.InitYesNo)();
        switch (rr) {
        case 0:
            if (McSYS.Result > GetMcFileCount()) {
                LoadWK.PhaseNum = PN_READ;
                return 0;
            }
            LoadWK.Result = -7;
        case -7:
            SetMcMessageNumber(McMN_BROKEN);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -3:
            LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
            return 0;
        case -2:
            LoadWK.PhaseNum = PN_FIND;
            return 0;
        case -6:
            if (McSYS.Free < GetMcUseCluster()) {
                LoadWK.Result = -8;
                LoadWK.PhaseNum = PN_EMPTY_WAIT;
                return 0;
            }
        case -1:
            LoadWK.PhaseNum = PN_NOTFILE_WAIT;
            return 0;
        case -5:
            LoadWK.PhaseNum = PN_NOTPS2_WAIT;
            return 0;
        default:
            LoadWK.PhaseNum = PN_LOADERROR_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_FORMAT_CHECK

Asks whether the memory card may be formatted
================
*/
static int PHASE_FORMAT_CHECK(void)
{
    int nn = (*LoadWK.SelectYesNo)();

    SetMcMessageNumber(McMN_FORMAT_CHECK);
    if (!IsMcardExist()) {
        (*LoadWK.InitYesNo)();
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else {
        switch (nn) {
        case 1:
            LoadWK.PhaseNum++;
            break;
        case 2:
            (*LoadWK.InitYesNo)();
            LoadWK.PhaseNum = PN_LOADERROR_WAIT;
            break;
        }
    }
    return 0;
}

/*
================
PHASE_FORMAT

Starts formatting the memory card
================
*/
static int PHASE_FORMAT(void)
{
    SetMcMessageNumber(McMN_FORMAT);
    EntryMcFormat(LoadWK.PortNum, LoadWK.SlotNum);
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_FORMAT_WAIT

Waits for formatting to finish and chooses the next phase from its result
================
*/
static int PHASE_FORMAT_WAIT(void)
{
    if (ExMcFormat()) {
        int rr = GetMcFormatResult();

        LoadWK.Result = rr;
        (*LoadWK.InitYesNo)();
        switch (rr) {
        case 0:
            LoadWK.PhaseNum = PN_CREATE;
            return 0;
        case -2:
            SetMcMessageNumber(McMN_CHANGE);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -3:
            LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
            return 0;
        case -5:
            LoadWK.PhaseNum = PN_NOTPS2_WAIT;
            return 0;
        case -7:
            SetMcMessageNumber(McMN_FORMAT_ERROR);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        default:
            SetMcMessageNumber(McMN_FORMAT_ERROR);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_CREATE

Starts creating empty save files on the memory card
================
*/
static int PHASE_CREATE(void)
{
    SetMcMessageNumber(McMN_FILE);
    EntryMcNew(LoadWK.PortNum, LoadWK.SlotNum, -1, NULL);
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_CREATE_WAIT

Waits for file creation to finish and stops on success or moves to an error phase
================
*/
static int PHASE_CREATE_WAIT(void)
{
    if (ExMcNew()) {
        int rr = GetMcNewResult();

        LoadWK.Result = rr;
        (*LoadWK.InitYesNo)();
        switch (rr) {
        case 0:
            return 2;
        case -2:
            SetMcMessageNumber(McMN_CHANGE);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -3:
            LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
            return 0;
        case -5:
            LoadWK.PhaseNum = PN_NOTPS2_WAIT;
            return 0;
        case -7:
            SetMcMessageNumber(McMN_FILE_ERROR);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        default:
            SetMcMessageNumber(McMN_FILE_ERROR);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_READ

Starts reading the requested save data from the memory card
================
*/
static int PHASE_READ(void)
{
    int type = LoadWK.Type;

    printf("AUTO=%d\n", type);
    SetMcMessageNumber(McMN_LOAD);
    EntryMcRead(LoadWK.PortNum, LoadWK.SlotNum, GetMcAccessFileName(type), LoadWK.Data, GetMcAccessOffset(type), GetMcAccessSize(type));
    LoadWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_READ_END

Waits for the read to finish, checks the data checksum, and handles any error
================
*/
static int PHASE_READ_END(void)
{
    if (ExMcRead()) {
        int rr = GetMcReadResult();

        LoadWK.Result = rr;
        (*LoadWK.InitYesNo)();
        switch (rr) {
        case 0:
            if (IsMcDataChecksumOK(LoadWK.Type, LoadWK.Data)) {
                return 4;
            }
            LoadWK.Result = -7;
        case -7:
        case -10:
        case -11:
        case -15:
        case -16:
            SetMcMessageNumber(McMN_BROKEN);
            LoadWK.PhaseNum = PN_WARNING_WAIT;
            return 0;
        case -5:
            LoadWK.PhaseNum = PN_NOTPS2_WAIT;
            return 0;
        case -6:
        case -1:
            LoadWK.PhaseNum = PN_NOTFILE_WAIT;
            return 0;
        case -3:
            LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
            return 0;
        default:
            LoadWK.PhaseNum = PN_LOADERROR_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_WARNING_WAIT

Waits for the player to confirm an error message before asking whether to retry or continue
================
*/
static int PHASE_WARNING_WAIT(void)
{
    (*LoadWK.InitYesNo)();
    if (!IsMcardExist()) {
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else if (IsKakunin()) {
        LoadWK.PhaseNum = PN_LOADERROR_WAIT;
        return 0;
    }
    return 0;
}

/*
================
PHASE_NOTEXIST_WAIT

Tells the player no card is inserted and asks whether to continue without loading or retry
================
*/
static int PHASE_NOTEXIST_WAIT(void)
{
    int nn = (*LoadWK.SelectYesNo)();

    SetMcMessageNumber(McMN_NOTEXIST_START);
    LoadWK.Result = -3;
    if (IsMcardExist()) {
        LoadWK.PhaseNum = PN_FIND;
    } else {
        switch (nn) {
        case 1:
            return 2;
        case 2:
            LoadWK.PhaseNum = PN_FIND;
            break;
        }
    }
    return 0;
}

/*
================
PHASE_NOTPS2_WAIT

Shows the no-card prompt for a non-PlayStation 2 card and asks whether to continue or retry
================
*/
static int PHASE_NOTPS2_WAIT(void)
{
    int nn = (*LoadWK.SelectYesNo)();

    SetMcMessageNumber(McMN_NOTEXIST_START);
    if (!IsMcardExist()) {
        (*LoadWK.InitYesNo)();
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else {
        switch (nn) {
        case 1:
            return 2;
        case 2:
            LoadWK.PhaseNum = PN_FIND;
            break;
        }
    }
    return 0;
}

/*
================
PHASE_EMPTY_WAIT

Tells the player the card has too little free space and asks whether to continue or retry
================
*/
static int PHASE_EMPTY_WAIT(void)
{
    int nn = (*LoadWK.SelectYesNo)();

    SetMcMessageNumber(McMN_EMPTY_START);
    if (!IsMcardExist()) {
        (*LoadWK.InitYesNo)();
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else {
        switch (nn) {
        case 1:
            return 2;
        case 2:
            LoadWK.PhaseNum = PN_FIND;
            break;
        }
    }
    return 0;
}

/*
================
PHASE_NOTFILE_WAIT

Asks whether to create save files on the card, formatting it first if needed
================
*/
static int PHASE_NOTFILE_WAIT(void)
{
    int nn = (*LoadWK.SelectYesNo)();

    SetMcMessageNumber(McMN_NOTDATA_MAKEFILE);
    if (!IsMcardExist()) {
        (*LoadWK.InitYesNo)();
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else {
        switch (nn) {
        case 1:
            (*LoadWK.InitYesNo)();
            if (LoadWK.Result == -1) {
                LoadWK.PhaseNum = PN_FORMAT_CHECK;
            } else {
                LoadWK.PhaseNum = PN_CREATE;
            }
            break;
        case 2:
            LoadWK.PhaseNum = PN_LOADERROR_WAIT;
            break;
        }
    }
    return 0;
}

/*
================
PHASE_LOADERROR_WAIT

Tells the player loading failed and asks whether to continue without loading or retry
================
*/
static int PHASE_LOADERROR_WAIT(void)
{
    int nn = (*LoadWK.SelectYesNo)();

    SetMcMessageNumber(McMN_SHIPPAI_START);
    if (!IsMcardExist()) {
        (*LoadWK.InitYesNo)();
        LoadWK.PhaseNum = PN_NOTEXIST_WAIT;
    } else {
        switch (nn) {
        case 1:
            return 2;
        case 2:
            LoadWK.PhaseNum = PN_FIND;
            break;
        }
    }
    return 0;
}

/*
================
ExMcAutoLoad

Carries on with the auto-load. Returns 0 until it is over, then 1 on success or -1 if it has failed.
================
*/
int ExMcAutoLoad(void)
{
    static int (*TABLE[15])() = {
        PHASE_FIND,
        PHASE_FIND_END,
        PHASE_FORMAT_CHECK,
        PHASE_FORMAT,
        PHASE_FORMAT_WAIT,
        PHASE_CREATE,
        PHASE_CREATE_WAIT,
        PHASE_READ,
        PHASE_READ_END,
        PHASE_WARNING_WAIT,
        PHASE_NOTEXIST_WAIT,
        PHASE_NOTPS2_WAIT,
        PHASE_EMPTY_WAIT,
        PHASE_NOTFILE_WAIT,
        PHASE_LOADERROR_WAIT
    };
    int ret;
    int (*exe)();

    do {
        exe = TABLE[LoadWK.PhaseNum];
        if (exe) {
            ret = (*exe)();
        } else {
            ret = 0;
        }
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
EntryMcAutoLoad

Starts auto-loading the part Type of the saved games into Data from the given port and slot
================
*/
void EntryMcAutoLoad(int PortNum, int SlotNum, int Type, void *Data, void (*InitYesNo)(), int (*SelectYesNo)(), int (*IsKakunin)())
{
    LoadWK.PortNum = PortNum;
    LoadWK.SlotNum = SlotNum;
    LoadWK.PhaseNum = PN_FIND;
    LoadWK.IsComplete = 0;
    LoadWK.Type = Type;
    LoadWK.Data = Data;
    LoadWK.InitYesNo = InitYesNo;
    LoadWK.SelectYesNo = SelectYesNo;
    LoadWK.IsKakunin = IsKakunin;
}
