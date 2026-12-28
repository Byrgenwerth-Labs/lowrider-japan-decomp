// pc.c -- reading and writing files on the computer that the console is connected to

#include "common.h"

/*
================
PC_BlockWrite

Writes a file on the computer that the console is connected to
================
*/
void PC_BlockWrite(char *fname, void *buff, int size)
{
    int wfd;

    wfd = sceOpen(fname, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    sceWrite(wfd, buff, size);
    sceClose(wfd);
}

/*
================
PC_BlockWriteAppend

Writes at the end of a file that is there already
================
*/
void PC_BlockWriteAppend(char *fname, void *buff, int size)
{
    int wfd;

    wfd = sceOpen(fname, SCE_WRONLY);
    sceLseek(wfd, 0, SCE_SEEK_END);
    sceWrite(wfd, buff, size);
    sceClose(wfd);
}

/*
================
PC_GetSize

Returns the size of a file, or -1 if it can't be opened
================
*/
int PC_GetSize(char *name)
{
    int ren;
    int fd;

    ren = -1;
    fd = sceOpen(name, SCE_RDONLY);
    if (fd != -1) {
        ren = sceLseek(fd, 0, SCE_SEEK_END);
        sceClose(fd);
    }
    return ren;
}

/*
================
PC_BlockRead

Reads a whole file. Nothing looks whether it is there.
================
*/
void PC_BlockRead(char *fname, void *buff)
{
    int wfd;
    int size;

    size = PC_GetSize(fname);
    wfd = sceOpen(fname, SCE_RDONLY);
    sceRead(wfd, buff, size);
    sceClose(wfd);
}
