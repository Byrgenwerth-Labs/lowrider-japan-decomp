// 1mvread.c -- reads a film from the disc into a ring buffer and hands it to the demultiplexer

#include "common.h"

static int GetReadAddr_SizeOfRdSystem(StMvREAD *RD, u_char **Address);
static int ProceedReadPointerOfRdSystem(StMvREAD *RD, int Size);
static int GetWriteAddrss_SizeOfRdSystem(StMvREAD *RD, u_char **Address);
static int ProceedWritePointerOfRdSystem(StMvREAD *RD, int Size);
static void OpenPssReadSystem(StMvREAD *RD, char *FName);
static void ClosePssReadSystem(StMvREAD *RD);
static StMvREAD ReadSystem;

/*
================
GetFileSizeOfRdSystem

The size of the film in bytes
================
*/
int GetFileSizeOfRdSystem(StMvREAD *RD)
{
    return RD->FileSize;
}

/*
================
GetReadAddr_SizeOfRdSystem

Returns how much room is left in the ring buffer. If there is some, *Address says where the next piece of the file goes.
================
*/
static int GetReadAddr_SizeOfRdSystem(StMvREAD *RD, u_char **Address)
{
    int size;

    size = RD->ReadBuffSize - RD->ReadSize;
    if (size != 0) {
        *Address = RD->ReadBuff + RD->ReadPoint;
    }
    return size;
}

/*
================
ProceedReadPointerOfRdSystem

Notes that Size bytes more have been read, or as many as there was room for. Returns their number.
================
*/
static int ProceedReadPointerOfRdSystem(StMvREAD *RD, int Size)
{
    int real_size;

    real_size = RD->ReadBuffSize - RD->ReadSize;
    real_size = MIN(real_size, Size);
    RD->ReadPoint = (RD->ReadPoint + real_size) % RD->ReadBuffSize;
    RD->ReadSize += real_size;
    return real_size;
}

/*
================
GetWriteAddrss_SizeOfRdSystem

Returns how much of the ring buffer waits for the demultiplexer. If there is something, *Address says where it begins.
================
*/
static int GetWriteAddrss_SizeOfRdSystem(StMvREAD *RD, u_char **Address)
{
    if (RD->ReadSize != 0) {
        *Address = RD->ReadBuff + RD->DecPoint;
    }
    return RD->ReadSize;
}

/*
================
ProceedWritePointerOfRdSystem

Notes that the demultiplexer has taken Size bytes, or as many as there were. Returns their number.
================
*/
static int ProceedWritePointerOfRdSystem(StMvREAD *RD, int Size)
{
    int real_size;

    real_size = RD->ReadSize;
    real_size = MIN(real_size, Size);
    RD->DecPoint = (RD->DecPoint + real_size) % RD->ReadBuffSize;
    RD->ReadSize -= real_size;
    return real_size;
}

/*
================
ReadOneUnitOfRdSystem

Reads the next 64 KB of the film if there is room for them. Returns the number of bytes.
================
*/
int ReadOneUnitOfRdSystem(StMvREAD *RD)
{
    int size = 0;
    u_char *addr;

    if (GetReadAddr_SizeOfRdSystem(RD, &addr) >= 0x10000) {
        if (RD->IsCD) {
            size = RetryCdStRead(32, (u_int *) addr, 1) * 2048;
        } else {
            size = RetryRead(RD->fd, addr, 0x10000);
        }
        ProceedReadPointerOfRdSystem(RD, size);
    }
    return size;
}

/*
================
DemuxOfRdSystem

Hands what has been read to the demultiplexer, which calls a function for the picture and for the sound. Returns how many bytes it took.
================
*/
int DemuxOfRdSystem(StMvREAD *RD, void *Mpeg)
{
    u_char *addr;
    int left;
    int real_size;

    left = GetWriteAddrss_SizeOfRdSystem(RD, &addr);
    real_size = 0;
    if (left > 0) {
        real_size = sceMpegDemuxPssRing(Mpeg, addr, left, RD->ReadBuff, RD->ReadBuffSize);
        ProceedWritePointerOfRdSystem(RD, real_size);
    }
    return real_size;
}

/*
================
OpenPssReadSystem

Opens a film, on the disc if its name begins with "cdrom", otherwise on the computer of the developers, and gets a ring buffer of 320 KB for it
================
*/
static void OpenPssReadSystem(StMvREAD *RD, char *FName)
{
    RD->fd = RD->DecPoint = RD->ReadPoint = RD->ReadSize = 0;

    RD->ReadBuffSize = 0x50000;
    RD->UaReadBuff = _QmemalignDEB(64, RD->ReadBuffSize, "1test/1mvread.c", 194);
    RD->ReadBuff = (void *) ROUND_UP((int) RD->UaReadBuff, 64);

    if (strstr(FName, "cdrom")) {
        RD->IsCD = 1;
    } else {
        RD->IsCD = 0;
    }

    if (RD->IsCD) {
        char *p;            // our name
        sceCdlFILE fp;      // our name
        sceCdRMode mode;    // our name

        p = strchr(FName, ':');
        if (p) {
            FName = p + 1;
        }

        RD->IopBuff = sceSifAllocIopHeap(80 * 2048 + 16);
        sceCdStInit(80, 5, (u_int) RD->IopBuff);

        RetryCdSearchFile(&fp, FName);
        RD->FileSize = fp.size;

        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        RetryCdStStart(fp.lsn, &mode);
    } else {
        RD->fd = RetryOpen(FName, SCE_RDONLY);
        RD->FileSize = CheckFileSize(RD->fd);
    }
}

/*
================
ClosePssReadSystem

Closes the film and frees the buffers
================
*/
static void ClosePssReadSystem(StMvREAD *RD)
{
    if (RD->IsCD) {
        RetryCdStStop();
        sceSifFreeIopHeap(RD->IopBuff);
    } else {
        RetryClose(RD->fd);
    }
    QfreeX(RD->UaReadBuff);
}

/*
================
OpenMvReadSystem

Opens the film Name. Returns the reading system, which the other functions take.
================
*/
void *OpenMvReadSystem(char *Name)
{
    OpenPssReadSystem(&ReadSystem, Name);
    return &ReadSystem;
}

/*
================
CloseMvReadSystem

Closes the film
================
*/
void CloseMvReadSystem(void)
{
    ClosePssReadSystem(&ReadSystem);
}
