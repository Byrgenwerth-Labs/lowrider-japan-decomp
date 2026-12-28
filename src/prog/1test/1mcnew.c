// 1mcnew.c -- creating the game's directory and files on a memory card
//
// ExMcNew(), called in every frame, goes from phase to phase. A PHASE_ function returns 0 to be called again, 8 to go on with the next phase at
// once, 4 when all is done and 2 when it has failed.

#include "common.h"

static int PHASE_MKDIR(void);
static int PHASE_MKDIR_WAIT(void);
static int PHASE_CreateFILE(void);
static int PHASE_CreateFILE_WAIT(void);
static int PHASE_WriteFILE(void);
static int PHASE_WriteFILE_WAIT(void);
static struct {
    short PhaseNum;                                 // 0x0
    short PortNum;                                  // 0x2
    short SlotNum;                                  // 0x4
    short IsComplete;                               // 0x6
    short Result;                                   // 0x8
    short FilePoint;                                // 0xA
    int Type;                                       // 0xC
    void *Data;                                     // 0x10
} NewWK;

/*
================
GetMcNewResult

How creating the files ended: 0 done, or a negative error code from making the directory, creating a file or writing it
================
*/
int GetMcNewResult(void)
{
    return NewWK.Result;
}

/*
================
PHASE_MKDIR

Begins to make the game's directory
================
*/
static int PHASE_MKDIR(void)
{
    EntryMcMkdir(NewWK.PortNum, NewWK.SlotNum, GetMcDirName());
    NewWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_MKDIR_WAIT

Waits until the directory is made
================
*/
static int PHASE_MKDIR_WAIT(void)
{
    if (ExMcMkdir()) {
        int rr = GetMcMkdirResult();

        NewWK.Result = rr;
        if (rr == 0) {
            NewWK.PhaseNum++;
        } else {
            return 2;
        }
    }
    return 0;
}

/*
================
PHASE_CreateFILE

Begins to create the next file, or ends when all files are done
================
*/
static int PHASE_CreateFILE(void)
{
    int fp = NewWK.FilePoint;

    if (fp < McSYS.INFO->Nfile) {
        EntryMcCreateFile(NewWK.PortNum, NewWK.SlotNum, GetMcCreateFileName(fp));
        NewWK.PhaseNum++;
        return 0;
    }
    return 4;
}

/*
================
PHASE_CreateFILE_WAIT

Waits until the file is created
================
*/
static int PHASE_CreateFILE_WAIT(void)
{
    if (ExMcCreateFile()) {
        int rr = GetMcCreateFileResult();

        NewWK.Result = rr;
        if (rr == 0) {
            NewWK.PhaseNum++;
        } else {
            return 2;
        }
    }
    return 0;
}

/*
================
PHASE_WriteFILE

Begins to write the data of the current file
================
*/
static int PHASE_WriteFILE(void)
{
    int fp = NewWK.FilePoint;

    EntryMcWrite(NewWK.PortNum, NewWK.SlotNum, GetMcCreateFileName(fp), CreateMcFileData(fp, NewWK.Type, NewWK.Data), 0,
            GetMcCreateFileSize(fp));
    NewWK.PhaseNum++;
    return 0;
}

/*
================
PHASE_WriteFILE_WAIT

Waits until the file is written, frees its data and goes back to create the next one
================
*/
static int PHASE_WriteFILE_WAIT(void)
{
    if (ExMcWrite()) {
        int fp = NewWK.FilePoint;
        int rr = GetMcWriteResult();

        NewWK.Result = rr;
        DestroyMcFileData(fp);
        NewWK.FilePoint++;
        if (rr == 0) {
            NewWK.PhaseNum = PN_CreateFILE;
        } else {
            return 2;
        }
    }
    return 0;
}

/*
================
ExMcNew

Carries on with creating the directory and files. Returns 0 until it is over, then 1, or -1 if it has failed.
================
*/
int ExMcNew(void)
{
    static int (*FUNC[6])() = {
        PHASE_MKDIR,
        PHASE_MKDIR_WAIT,
        PHASE_CreateFILE,
        PHASE_CreateFILE_WAIT,
        PHASE_WriteFILE,
        PHASE_WriteFILE_WAIT
    };
    int ret;

    do {
        ret = (*FUNC[NewWK.PhaseNum])();
    } while (ret == 8);

    if (ret == 2) {
        NewWK.IsComplete = -1;
    } else if (ret == 4) {
        NewWK.IsComplete = 1;
    }
    return NewWK.IsComplete;
}

/*
================
EntryMcNew

Begins to create the game's directory and files on the memory card. Data goes into the part Type of the new saved games, or none if Type is
negative.
================
*/
void EntryMcNew(int PortNum, int SlotNum, int Type, void *Data)
{
    NewWK.PortNum = PortNum;
    NewWK.SlotNum = SlotNum;
    NewWK.PhaseNum = PN_MKDIR;
    NewWK.IsComplete = 0;
    NewWK.FilePoint = 0;
    NewWK.Type = Type;
    NewWK.Data = Data;
}

