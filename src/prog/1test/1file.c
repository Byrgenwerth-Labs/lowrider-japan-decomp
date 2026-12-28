// 1file.c -- files, and data that streams from the disc: each function tries again until it works

#include "common.h"

/*
================
RetryCdSearchFile

Finds a file on the disc
================
*/
void RetryCdSearchFile(void *CdlFILE, char *Name)
{
    sceCdlFILE *file = CdlFILE;    // our name

    while (1) {
        if (sceCdSearchFile(file, Name)) {
            break;
        }
        printf("sceCdSearchFile Error![%s]\n", Name);
    }
}

/*
================
RetryCdStStart

Begins to stream from a place on the disc
================
*/
void RetryCdStStart(u_int LocalSectorNum, void *CdRMode)
{
    sceCdRMode *mode;

    mode = CdRMode;
    while (1) {
        if (sceCdStStart(LocalSectorNum, mode)) {
            break;
        }
        printf("sceCdStStart Error!\n");
    }
}

/*
================
RetryCdStStop

Ends the streaming
================
*/
void RetryCdStStop(void)
{
    while (1) {
        if (sceCdStStop()) {
            break;
        }
        printf("sceCdStStop Error!\n");
    }
}

/*
================
RetryCdStRead

Takes the next sectors out of the stream, and returns how many there were
================
*/
int RetryCdStRead(u_int Sectors, u_int *Buffer, u_int Mode)
{
    u_int err;
    int size;

    do {
        size = sceCdStRead(Sectors, Buffer, Mode, &err);
    } while (size != Sectors && sceCdGetError());
    return size;
}

/*
================
RetryOpen

Opens a file
================
*/
int RetryOpen(char *name, int flags)
{
    int fd;    // our name

    do {
        fd = sceOpen(name, flags);
    } while (fd < 0);
    return fd;
}

/*
================
RetryClose

Closes a file, without trying again
================
*/
int RetryClose(int fd)
{
    return sceClose(fd);
}

/*
================
RetrySeek

Goes to a place in a file
================
*/
int RetrySeek(int fd, int offset, int whence)
{
    int ret;    // our name

    do {
        ret = sceLseek(fd, offset, whence);
    } while (ret < 0);
    return ret;
}

/*
================
RetryRead

Reads from a file
================
*/
int RetryRead(int fd, void *Buff, int Size)
{
    int ret;    // our name

    do {
        ret = sceRead(fd, Buff, Size);
    } while (ret < 0);
    return ret;
}

/*
================
NumberToFileName

Returns the name of a file, kFN_..., on the disc or wherever the game reads from
================
*/
char *NumberToFileName(int Number)
{
    char *nm;

    nm = FS_sysname(FS_id2name(Number), gFsDefaultMedia);
    if (!nm) {
        _ASSERT("1test/1file.c", 198);
    }
    return nm;
}

/*
================
CheckFileSize

Returns how many bytes an open file has
================
*/
int CheckFileSize(int fd)
{
    int now;
    int end;

    now = RetrySeek(fd, 0, SCE_SEEK_CUR);
    end = RetrySeek(fd, 0, SCE_SEEK_END);
    RetrySeek(fd, now, SCE_SEEK_SET);
    return end;
}

/*
================
_fprintf

Writes a text into a file, with eight values at the most. Nothing in the game calls it.
================
*/
int _fprintf(int fd, char *Form, ...)
{
    char text[128];
    long args[8];
    va_list ap;
    int ii;

    va_start(ap, Form);
    for (ii = 0; ii < 8; ii++) {
        // This is va_arg(ap, long) by hand; with the compiler's own the instructions are others
        ap = (char *) ap + sizeof(long);
        args[ii] = ((long *) ap)[-1];
    }
    sprintf(text, Form, args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7]);
    return sceWrite(fd, text, strlen(text));
}
