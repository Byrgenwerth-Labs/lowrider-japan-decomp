// 1mcsave.c -- saving a part of the saved games, with all that can come up: the card isn't formatted, has no files of the game, or is missing
//
// ExMcSave(), called in every frame, goes from phase to phase. A PHASE_ function returns 0 to be called again, 8 to go on with the next phase at
// once, 4 when all is done and 2 when it has failed. The caller of EntryMcSave() hands over the functions that ask the player.

#include "common.h"

static int IsExit(void);
static int IsKakunin(void);
static int PHASE_FIND(void);
static int PHASE_FIND_END(void);
static int PHASE_WRITE_START(void);
static int PHASE_WRITE(void);
static int PHASE_WRITE_END(void);
static int PHASE_NOTEXIST_WAIT(void);
static int PHASE_WARNING_WAIT(void);
static int PHASE_COMPLETE_WAIT(void);
static int PHASE_FORMAT_CHECK(void);
static int PHASE_FORMAT(void);
static int PHASE_FORMAT_WAIT(void);
static int PHASE_MKFILE_CHECK(void);
static int PHASE_MKFILE(void);
static int PHASE_MKFILE_WAIT(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    int Type;                                       // 0xC
    void *Data;                                     // 0x10
    int IsCompleteWait;                             // 0x14
    int IsNotExistWait;                             // 0x18
    int (*IsExit)();                                // 0x1C
    int (*IsKakunin)();                             // 0x20
    void (*InitYesNo)();                            // 0x24
    int (*SelectYesNo)();                           // 0x28
} SaveWK;

/*
================
IsExit

Does the player want to leave? No, if the caller gave no function for that.
================
*/
static int IsExit(void)
{
    int (*exe)() = SaveWK.IsExit;

    return exe ? (*exe)() : 0;
}

/*
================
IsKakunin

Has the player confirmed the message? Yes, if the caller gave no function for that.
================
*/
static int IsKakunin(void)
{
    int (*exe)() = SaveWK.IsKakunin;

    return exe ? (*exe)() : 1;
}

/*
================
GetMcSaveResult

How the saving ended: 0 done, 1 the player gave up, -1 the card isn't formatted, -2 it was changed, -3 there is none, -5 it isn't one of the
PlayStation 2, -6 the files of the game are missing, -7 they are broken, -8 there is too little room for them
================
*/
int GetMcSaveResult(void)
{
    return SaveWK.Result;
}

/*
================
PHASE_FIND

Begins to look for the files of the game
================
*/
static int PHASE_FIND(void)
{
    EntryMcFind(SaveWK.PortNum, SaveWK.SlotNum, 0x0F, GetMcWildCard());
    SaveWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_FIND_END

Waits for the files and decides from what was found how it goes on
================
*/
static int PHASE_FIND_END(void)
{
    if (ExMcFind()) {
        int rr = GetMcFindResult();

        SaveWK.Result = rr;
        (*SaveWK.InitYesNo)();
        switch (rr) {
        case 0:
            if (McSYS.Result > GetMcFileCount()) {
                SaveWK.PhaseNum = FN_WRITE_START;
                return 0;
            }
            SaveWK.Result = -7;
        case -7:
            SetMcMessageNumber(McMN_BROKEN);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -1:
            SaveWK.PhaseNum = FN_FORMAT_CHECK;
            return 0;
        case -2:
            SetMcMessageNumber(McMN_CHANGE);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -3:
            SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
            return 0;
        case -5:
            SetMcMessageNumber(McMN_NOTEXIST);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -6:
            SaveWK.PhaseNum = FN_MKFILE_CHECK;
            return 0;
        default:
            SetMcMessageNumber(McMN_SAVE_ERROR);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_WRITE_START

Says that the game is being saved
================
*/
static int PHASE_WRITE_START(void)
{
    SetMcMessageNumber(McMN_SAVE);
    SaveWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_WRITE

Begins to write
================
*/
static int PHASE_WRITE(void)
{
    int type = SaveWK.Type;

    EntryMcWrite(SaveWK.PortNum, SaveWK.SlotNum, GetMcAccessFileName(type), SaveWK.Data, GetMcAccessOffset(type), GetMcAccessSize(type));
    SaveWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_WRITE_END

Waits until all is written
================
*/
static int PHASE_WRITE_END(void)
{
    if (ExMcWrite()) {
        int rr = GetMcWriteResult();

        SaveWK.Result = rr;
        (*SaveWK.InitYesNo)();
        switch (rr) {
        case 0:
            SaveWK.PhaseNum = FN_COMPLETE_WAIT;
            return 0;
        case -1:
            SaveWK.PhaseNum = FN_FORMAT_CHECK;
            return 0;
        case -2:
            SetMcMessageNumber(McMN_CHANGE);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -3:
            SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
            return 0;
        case -5:
            SetMcMessageNumber(McMN_NOTEXIST);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -7:
        case -10:
        case -11:
        case -15:
        case -17:
            SetMcMessageNumber(McMN_BROKEN);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        default:
            SetMcMessageNumber(McMN_SAVE_ERROR);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_NOTEXIST_WAIT

Says that there is no card. If the caller wants it, this waits for a card or for the player before the saving ends.
================
*/
static int PHASE_NOTEXIST_WAIT(void)
{
    SetMcMessageNumber(McMN_NOTEXIST);
    SaveWK.Result = -3;
    if (SaveWK.IsNotExistWait) {
        if (IsMcardExist()) {
            return 2;
        }
        if (IsExit()) {
            return 2;
        }
        if (IsKakunin()) {
            return 2;
        }
        return 0;
    }
    return 2;
}

/*
================
PHASE_WARNING_WAIT

Waits until the player has seen the message, then the saving ends
================
*/
static int PHASE_WARNING_WAIT(void)
{
    if (!IsMcardExist()) {
        SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
    } else if (IsExit()) {
        SaveWK.Result = 1;
        return 2;
    } else if (IsKakunin()) {
        return 2;
    }
    return 0;
}

/*
================
PHASE_COMPLETE_WAIT

Says that the game is saved, and waits for the player if the caller wants it
================
*/
static int PHASE_COMPLETE_WAIT(void)
{
    if (!SaveWK.IsCompleteWait || IsKakunin() || IsExit()) {
        return 4;
    }
    SetMcMessageNumber(McMN_SAVE_COMPLETE);
    return 0;
}

/*
================
PHASE_FORMAT_CHECK

Asks whether the card may be formatted
================
*/
static int PHASE_FORMAT_CHECK(void)
{
    if (!IsMcardExist()) {
        SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
        return 0;
    } else if (IsExit()) {
        SaveWK.Result = 1;
        return 2;
    }
    SetMcMessageNumber(McMN_FORMAT_CHECK);
    switch ((*SaveWK.SelectYesNo)()) {
    case 1:
        SaveWK.PhaseNum++;
        return 0;
    case 2:
        return 2;
    }
    return 0;
}

/*
================
PHASE_FORMAT

Begins to format the card
================
*/
static int PHASE_FORMAT(void)
{
    SetMcMessageNumber(McMN_FORMAT);
    EntryMcFormat(SaveWK.PortNum, SaveWK.SlotNum);
    SaveWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_FORMAT_WAIT

Waits until the card is formatted
================
*/
static int PHASE_FORMAT_WAIT(void)
{
    if (ExMcFormat()) {
        int rr = GetMcFormatResult();

        SaveWK.Result = rr;
        switch (rr) {
        case 0:
            SaveWK.PhaseNum = FN_MKFILE;
            return 0;
        case -2:
            SetMcMessageNumber(McMN_CHANGE);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -3:
            SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
            return 0;
        case -5:
            SetMcMessageNumber(McMN_NOTEXIST);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -7:
            SetMcMessageNumber(McMN_BROKEN);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        default:
            SetMcMessageNumber(McMN_FORMAT_ERROR);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
PHASE_MKFILE_CHECK

Asks whether the files of the game may be made, and looks whether there is room for them
================
*/
static int PHASE_MKFILE_CHECK(void)
{
    SetMcMessageNumber(McMN_FILE_CHECK);
    if (!IsMcardExist()) {
        SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
        return 0;
    } else if (IsExit()) {
        SaveWK.Result = 1;
        return 2;
    }
    switch ((*SaveWK.SelectYesNo)()) {
    case 1:
        if (McSYS.Free >= GetMcUseCluster()) {
            SaveWK.PhaseNum++;
        } else {
            SaveWK.Result = -8;
            SetMcMessageNumber(McMN_EMPTY);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
        }
        break;
    case 2:
        return 2;
    }
    return 0;
}

/*
================
PHASE_MKFILE

Begins to make the files, with the new data in them
================
*/
static int PHASE_MKFILE(void)
{
    SetMcMessageNumber(McMN_FILE);
    EntryMcNew(SaveWK.PortNum, SaveWK.SlotNum, SaveWK.Type, SaveWK.Data);
    SaveWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_MKFILE_WAIT

Waits until the files are there
================
*/
static int PHASE_MKFILE_WAIT(void)
{
    if (ExMcNew()) {
        int rr = GetMcNewResult();

        SaveWK.Result = rr;
        switch (rr) {
        case 0:
            SetMcMessageNumber(McMN_SAVE_COMPLETE);
            SaveWK.PhaseNum = FN_COMPLETE_WAIT;
            return 0;
        case -2:
            SetMcMessageNumber(McMN_CHANGE);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -3:
            SaveWK.PhaseNum = FN_NOTEXIST_WAIT;
            return 0;
        case -5:
            SetMcMessageNumber(McMN_NOTEXIST);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        case -7:
            SetMcMessageNumber(McMN_BROKEN);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        default:
            SetMcMessageNumber(McMN_FILE_ERROR);
            SaveWK.PhaseNum = FN_WARNING_WAIT;
            return 0;
        }
    }
    return 0;
}

/*
================
ExMcSave

Carries on with the saving. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcSave(void)
{
    static int (*TABLE[14])() = {
        PHASE_FIND,
        PHASE_FIND_END,
        PHASE_WRITE_START,
        PHASE_WRITE,
        PHASE_WRITE_END,
        PHASE_FORMAT_CHECK,
        PHASE_FORMAT,
        PHASE_FORMAT_WAIT,
        PHASE_MKFILE_CHECK,
        PHASE_MKFILE,
        PHASE_MKFILE_WAIT,
        PHASE_NOTEXIST_WAIT,
        PHASE_WARNING_WAIT,
        PHASE_COMPLETE_WAIT
    };
    int ret;

    do {
        ret = (*TABLE[SaveWK.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        SaveWK.IsComplete = -1;
    } else if (ret == 4) {
        SaveWK.IsComplete = 1;
    }
    return SaveWK.IsComplete;
}

/*
================
EntryMcSave

Begins to save Data as the part Type of the saved games
================
*/
void EntryMcSave(int PortNum, int SlotNum, int Type, void *Data, int IsCompleteWait, int IsNotExistWait,
        void (*InitYesNo)(), int (*SelectYesNo)(), int (*IsExit)(), int (*IsKakunin)())
{
    SaveWK.PortNum = PortNum;
    SaveWK.SlotNum = SlotNum;
    SaveWK.PhaseNum = FN_FIND;
    SaveWK.IsComplete = 0;
    SaveWK.Type = Type;
    SaveWK.Data = Data;
    SaveWK.IsCompleteWait = IsCompleteWait;
    SaveWK.IsNotExistWait = IsNotExistWait;
    SaveWK.InitYesNo = InitYesNo;
    SaveWK.SelectYesNo = SelectYesNo;
    SaveWK.IsExit = IsExit;
    SaveWK.IsKakunin = IsKakunin;
}
