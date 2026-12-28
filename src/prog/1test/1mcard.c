// 1mcard.c -- commands to the memory card, and the files of the game on it
//
// A command function only writes down what is wanted. ExMcard(), called in every frame, starts it and waits for its end; GetMcCondition() says how
// far it is, GetMcResult() what came out. A negative port, slot or file means the one of the last command.

#include "common.h"

static void ExENTRY(void);
static void ExFINISH(int CommandNum, int Result);
StMCSYS McSYS;

/*
================
IsMcardExist

Returns 1 when a memory card is present, 0 when none is detected
================
*/
int IsMcardExist(void)
{
    return McSYS.Condition != 2;
}

/*
================
CommandMcGetInfo

Asks for a command: look at the card. Mode says what is wanted, 1 its type, 2 its free space, 4 whether it is formatted, or a sum of them.
================
*/
void CommandMcGetInfo(int PortNum, int SlotNum, int Mode)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoCardInfo;
    McSYS.PortNum = PortNum;
    McSYS.SlotNum = SlotNum;
    McSYS.Mode = Mode;
}

/*
================
CommandMcChdir

Asks for a command: change the current directory to Holder. Nothing in the game calls it.
================
*/
void CommandMcChdir(int PortNum, int SlotNum, char *Holder)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoChDir;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    strcpy(McSYS.Name, Holder);
}

/*
================
CommandMcFormat

Asks for a command: format the card
================
*/
void CommandMcFormat(int PortNum, int SlotNum)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoFormat;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
}

/*
================
CommandMcGetDir

Asks for a command: read the directory entries matching Name into McSYS.DIR.
================
*/
void CommandMcGetDir(int PortNum, int SlotNum, char *Name)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoGetDir;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    strcpy(McSYS.Name, Name);
}

/*
================
CommandMcOpen

Asks for a command: open the file Name with the flags in Mode
================
*/
void CommandMcOpen(int PortNum, int SlotNum, char *Name, int Mode)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoOpen;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    McSYS.Mode = Mode;
    strcpy(McSYS.Name, Name);
}

/*
================
CommandMcClose

Asks for a command: close the open file descriptor FD
================
*/
void CommandMcClose(int FD)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoClose;
    McSYS.FD = FD;
}

/*
================
CommandMcSeek

Asks for a command: move the position of file descriptor FD by Offset from the origin in Mode
================
*/
void CommandMcSeek(int FD, int Offset, int Mode)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoSeek;
    if (FD >= 0) {
        McSYS.FD = FD;
    }
    McSYS.Offset = Offset;
    McSYS.Mode = Mode;
}

/*
================
CommandMcRead

Asks for a command: read Size bytes from file descriptor FD into Buffer
================
*/
void CommandMcRead(int FD, int Size, void *Buffer)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoRead;
    if (FD >= 0) {
        McSYS.FD = FD;
    }
    McSYS.Buff = Buffer;
    McSYS.Size = Size;
}

/*
================
CommandMcWrite

Asks for a command: write Size bytes from Buffer to file descriptor FD
================
*/
void CommandMcWrite(int FD, int Size, void *Buffer)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoWrite;
    if (FD >= 0) {
        McSYS.FD = FD;
    }
    McSYS.Buff = Buffer;
    McSYS.Size = Size;
}

/*
================
CommandMcDelete

Asks for a command: delete the file or directory Name. Nothing in the game calls it.
================
*/
void CommandMcDelete(int PortNum, int SlotNum, char *Name)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoDelete;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    strcpy(McSYS.Name, Name);
}

/*
================
CommandMcMkdir

Asks for a command: create the directory Name
================
*/
void CommandMcMkdir(int PortNum, int SlotNum, char *Name)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoMkdir;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    strcpy(McSYS.Name, Name);
}

/*
================
CommandMcRename

Asks for a command: rename OldName to NewName. Nothing in the game calls it.
================
*/
void CommandMcRename(int PortNum, int SlotNum, char *OldName, char *NewName)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoRename;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    strcpy(McSYS.Name, OldName);
    strcpy(McSYS.New, NewName);
}

/*
================
CommandMcFlush

Asks for a command: flush the open file descriptor FD. Nothing in the game calls it.
================
*/
void CommandMcFlush(int FD)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoFlush;
    McSYS.FD = FD;
}

/*
================
CommandMcGetEntSpace

Asks for a command: query the free entry space in directory Name. Nothing in the game calls it.
================
*/
void CommandMcGetEntSpace(int PortNum, int SlotNum, char *Name)
{
    McSYS.Condition = 0;
    McSYS.FuncNum = sceMcFuncNoGetEntSpace;
    if (PortNum >= 0) {
        McSYS.PortNum = PortNum;
    }
    if (SlotNum >= 0) {
        McSYS.SlotNum = SlotNum;
    }
    strcpy(McSYS.Name, Name);
}

/*
================
GetMcCondition

How far the last command is: 0 not finished, 1 done, -2 failed, -1 couldn't be started, 2 there is no card
================
*/
int GetMcCondition(void)
{
    return McSYS.Condition;
}

/*
================
GetMcResult

Returns the result code of the last completed memory card command
================
*/
int GetMcResult(void)
{
    return McSYS.Result;
}

/*
================
ExENTRY

Starts the command that is wanted, or looks whether there is a card when none is. A command that couldn't be started is tried again in the next
frame. Only the code -200 for that isn't counted as an error.
================
*/
static void ExENTRY(void)
{
    int fn = McSYS.FuncNum;
    int ret = 0;

    McSYS.FuncNum = 0;
    McSYS.IsIDLE = 0;
    if (fn == 0) {
        McSYS.IsIDLE = -1;
        fn = sceMcFuncNoCardInfo;
    }

    switch (fn) {
    case sceMcFuncNoCardInfo: {
        int *type = (McSYS.Mode & 1) ? &McSYS.Type : NULL;        // our name
        int *free_sp = (McSYS.Mode & 2) ? &McSYS.Free : NULL;     // our name

        ret = sceMcGetInfo(McSYS.PortNum, McSYS.SlotNum, type, free_sp, (McSYS.Mode & 4) ? &McSYS.Format : NULL);
        break;
    }
    case sceMcFuncNoGetDir:
        ret = sceMcGetDir(McSYS.PortNum, McSYS.SlotNum, McSYS.Name, 0, 99, McSYS.DIR);
        break;
    case sceMcFuncNoChDir:
        ret = sceMcChdir(McSYS.PortNum, McSYS.SlotNum, McSYS.Name, NULL);
        break;
    case sceMcFuncNoFormat:
        ret = sceMcFormat(McSYS.PortNum, McSYS.SlotNum);
        break;
    case sceMcFuncNoUnformat:
        ret = sceMcUnformat(McSYS.PortNum, McSYS.SlotNum);
        break;
    case sceMcFuncNoOpen:
        ret = sceMcOpen(McSYS.PortNum, McSYS.SlotNum, McSYS.Name, McSYS.Mode);
        break;
    case sceMcFuncNoClose:
        ret = sceMcClose(McSYS.FD);
        break;
    case sceMcFuncNoSeek:
        ret = sceMcSeek(McSYS.FD, McSYS.Offset, McSYS.Mode);
        break;
    case sceMcFuncNoRead:
        ret = sceMcRead(McSYS.FD, McSYS.Buff, McSYS.Size);
        break;
    case sceMcFuncNoWrite:
        ret = sceMcWrite(McSYS.FD, McSYS.Buff, McSYS.Size);
        break;
    case sceMcFuncNoDelete:
        ret = sceMcDelete(McSYS.PortNum, McSYS.SlotNum, McSYS.Name);
        break;
    case sceMcFuncNoMkdir:
        ret = sceMcMkdir(McSYS.PortNum, McSYS.SlotNum, McSYS.Name);
        break;
    case sceMcFuncNoRename:
        ret = sceMcRename(McSYS.PortNum, McSYS.SlotNum, McSYS.Name, McSYS.New);
        break;
    case sceMcFuncNoFlush:
        ret = sceMcFlush(McSYS.FD);
        break;
    case sceMcFuncNoGetEntSpace:
        ret = sceMcGetEntSpace(McSYS.PortNum, McSYS.SlotNum, McSYS.Name);
        break;
    case sceMcFuncNoFileInfo:
        ret = sceMcSetFileInfo(McSYS.PortNum, McSYS.SlotNum, McSYS.Name, McSYS.Buff, McSYS.Mode);
        break;
    }

    if (!McSYS.IsIDLE) {
        switch (ret) {
        case 0:
            break;
        case -200:
            McSYS.FuncNum = fn;
            break;
        default:
            McSYS.FuncNum = fn;
            McSYS.Condition = -1;
            break;
        }
    }
}

/*
================
ExFINISH

Writes down how a command ended. Of the looks at the card in between only those count that find it put in or taken out.
================
*/
static void ExFINISH(int CommandNum, int Result)
{
    int newcond = 0;

    switch (CommandNum) {
    case sceMcFuncNoCardInfo:
        switch (Result) {
        case sceMcResSucceed:
        case sceMcResChangedCard:
        case sceMcResNoFormat:
            newcond = 1;
            break;
        default:
            newcond = 2;
            break;
        }
        break;
    case sceMcFuncNoOpen:
        McSYS.FD = Result;
    case sceMcFuncNoClose:
    case sceMcFuncNoSeek:
    case sceMcFuncNoRead:
    case sceMcFuncNoWrite:
    case sceMcFuncNoFlush:
    case sceMcFuncNoMkdir:
    case sceMcFuncNoChDir:
    case sceMcFuncNoGetDir:
    case sceMcFuncNoFileInfo:
    case sceMcFuncNoDelete:
    case sceMcFuncNoFormat:
    case sceMcFuncNoUnformat:
    case sceMcFuncNoGetEntSpace:
    case sceMcFuncNoRename:
    case sceMcFuncNoChgPrior:
        if (Result >= 0) {
            newcond = 1;
        } else if (Result < -10) {
            newcond = 2;
        } else {
            newcond = -2;
        }
        break;
    }

    if (McSYS.IsIDLE) {
        if (McSYS.Condition == 2) {
            if (newcond == 1) {
                McSYS.Result = Result;
                McSYS.Condition = newcond;
            }
        } else if (newcond == 2) {
            McSYS.Result = Result;
            McSYS.Condition = newcond;
        }
    } else {
        McSYS.Result = Result;
        McSYS.Condition = newcond;
    }
}

/*
================
ExMcard

To be called in every frame: ends the command that is done, and starts the next one
================
*/
void ExMcard(void)
{
    int command;
    int result;

    switch (sceMcSync(1, &command, &result)) {
    case sceMcExecRun:
        break;
    case sceMcExecFinish:
        ExFINISH(command, result);
        break;
    case sceMcExecIdle:
        ExENTRY();
        break;
    }
}

/*
================
OpenMemoryCardSystem

Starts Sony's memory card library. Always returns -1.
================
*/
int OpenMemoryCardSystem(void)
{
    sceMcInit();
    McSYS.FuncNum = 0;
    McSYS.Name[0] = 0;
    CreateMcInfo();
    return -1;
}

/*
================
GetMcDirName

Returns the name of the game's save directory on the memory card
================
*/
void *GetMcDirName(void)
{
    return McSYS.INFO->DirName;
}

/*
================
GetMcWildCard

A name that stands for all files of the game's directory, in a buffer that the next call overwrites
================
*/
void *GetMcWildCard(void)
{
    static char fname[128];

    strcpy(fname, GetMcDirName());
    strcat(fname, "/*.*");
    return fname;
}

/*
================
GetMcCreateFileName

The name of a file with that of the directory in front, in a buffer that the next call overwrites
================
*/
void *GetMcCreateFileName(int FileNumber)
{
    static char fname[128];

    strcpy(fname, GetMcDirName());
    strcat(fname, "/");
    strcat(fname, McSYS.INFO->FILE[FileNumber].Name);
    return fname;
}

/*
================
CreateMcFileData

Makes what a file has to hold and returns its address. Type and Data are a part of the saved game that goes into it at once.
================
*/
void *CreateMcFileData(int FileNumber, int Type, void *Data)
{
    void *data = McSYS.INFO->FILE[FileNumber].CreateData(Type, Data);    // our name

    return data;
}

/*
================
DestroyMcFileData

Frees what CreateMcFileData() made
================
*/
void DestroyMcFileData(int FileNumber)
{
    void (*exe)() = McSYS.INFO->FILE[FileNumber].DestroyData;

    if (exe) {
        exe();
    }
}

/*
================
GetMcCreateFileSize

Returns the size in bytes of save file FileNumber
================
*/
int GetMcCreateFileSize(int FileNumber)
{
    return McSYS.INFO->FILE[FileNumber].Size;
}

/*
================
GetMcFileCount

Returns the number of files in the game's save directory
================
*/
int GetMcFileCount(void)
{
    return McSYS.INFO->Nfile;
}

/*
================
GetMcUseCluster

Returns the number of memory card clusters needed for the game's save data
================
*/
int GetMcUseCluster(void)
{
    return McSYS.INFO->UseCluster;
}

/*
================
GetMcAccessFileName

The name of the file that has the part Type of the saved game, with that of the directory in front, in a buffer that the next call overwrites
================
*/
char *GetMcAccessFileName(int Type)
{
    static char fname[128];

    strcpy(fname, GetMcDirName());
    strcat(fname, "/");
    strcat(fname, McSYS.INFO->ACCESS[Type].Name);
    return fname;
}

/*
================
GetMcAccessOffset

Where the part Type begins in its file
================
*/
int GetMcAccessOffset(int Type)
{
    return McSYS.INFO->ACCESS[Type].Offset;
}

/*
================
GetMcAccessSize
================
*/
int GetMcAccessSize(int Type)
{
    return McSYS.INFO->ACCESS[Type].Size;
}

