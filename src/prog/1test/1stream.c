// 1stream.c -- the files inside of stream.bin: music, sounds, and the icon for the memory card. It begins with their number and their places

#include "common.h"

static void OpenStreamFile(void);
static void CreateStreamLocationTable(void);
static StSTREAM Stream;

/*
================
GetStreemFileSize

The size of a file in stream.bin
================
*/
int GetStreemFileSize(int FileNum)
{
    return Stream.Location[FileNum + 1] - Stream.Location[FileNum];
}

/*
================
GetStreemFileLocation

The place of a file in stream.bin
================
*/
int GetStreemFileLocation(int FileNum)
{
    return Stream.Location[FileNum];
}

/*
================
StreamRead

Reads a file of stream.bin and returns its size
================
*/
int StreamRead(int StreamNum, void *Buffer)
{
    int loc = Stream.Location[StreamNum];
    int size = Stream.Location[StreamNum + 1] - loc;
    int fd = Stream.fd;

    RetrySeek(fd, loc, SCE_SEEK_SET);
    RetryRead(fd, Buffer, size);
    Stream.FileSize = size;
    return size;
}

/*
================
MallocStreamRead

Reads a file of stream.bin into memory that the caller frees
================
*/
void *MallocStreamRead(int StreamNum)
{
    void *buff = _QmallocDEB(GetStreemFileSize(StreamNum), "1test/1stream.c", 112);

    StreamRead(StreamNum, buff);
    return buff;
}

/*
================
OpenStreamFile

Opens stream.bin
================
*/
static void OpenStreamFile(void)
{
    char fname[128];

    MakeFileName(fname, "stream.bin", gFsDefaultMedia);
    Stream.fd = RetryOpen(fname, SCE_RDONLY);
}

/*
================
CreateStreamLocationTable

Reads the places of all files
================
*/
static void CreateStreamLocationTable(void)
{
    int fd = Stream.fd;
    int size;

    RetrySeek(fd, 0, SCE_SEEK_SET);
    RetryRead(fd, &Stream.MaxFile, sizeof(int));

    size = (Stream.MaxFile + 1) * sizeof(int);
    Stream.Location = _QmallocDEB(size, "1test/1stream.c", 144);
    RetryRead(fd, Stream.Location, size);
}

/*
================
OpenStreamFileSystem

Opens stream.bin and reads the places of its files
================
*/
void OpenStreamFileSystem(void)
{
    OpenStreamFile();
    CreateStreamLocationTable();
}
