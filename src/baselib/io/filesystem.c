// filesystem.c -- reading files, from the disc or from the computer that the console is connected to

#include "common.h"

#define WRAP(n, max) ((n) >= (max) ? (n) - (max) : (n))    // our name: goes on at 0 behind the last entry of a table

int gFsDefaultMedia = 1;
StFileInfo tFileinfo[64];
static StFName *gFileNameArray;
static int gFileNum;
static u_char filebuf[8][49152];
static StFileBuffInfo buffinfo[8];
static int nowbuff;
static StReadTagInfo readtag[65];
static int nextfile;
static int nowfile;
static StEveEnv *filesystemevent;
static int cdreadcommand;    // guess: 1 while the disc is being read, 2 if it did not take the command
static char filenamework[256];

static sceCdRMode cdvd_normalmode;
static sceCdRMode cdvd_streammode;

/*
================
FS_setDefaultMedia

Sets where files are read from when a caller asks for gFsDefaultMedia: FS_HOST or FS_CDVD
================
*/
void FS_setDefaultMedia(int mode)
{
    gFsDefaultMedia = mode;
}

/*
================
FS_getDefaultMedia

Returns where files are read from
================
*/
int FS_getDefaultMedia(void)
{
    return gFsDefaultMedia;
}

static sceCdRMode cdvd_normalmode = { 200, 1, 0, 0 };

static sceCdRMode cdvd_streammode = { 200, 0, 0, 0 };

/*
================
FSsub_newfile

Returns a free entry of the table of open files, or NULL if there is none
================
*/
StFileInfo *FSsub_newfile(void)
{
    int ii;
    int n;

    for (ii = 0; ii < 64; ii++) {
        n = WRAP(nextfile + ii, 64);
        if (!tFileinfo[n].useflag) {
            nextfile = WRAP(n + 1, 64);
            return &tFileinfo[n];
        }
    }
    return NULL;
}

/*
================
FSsub_nextfile

Goes on to the next open file, the present one included, and returns it. NULL if none is open.
================
*/
StFileInfo *FSsub_nextfile(void)
{
    int ii;
    int n;

    for (ii = 0; ii < 64; ii++) {
        n = WRAP(nowfile + ii, 64);
        if (tFileinfo[n].useflag) {
            nowfile = n;
            return &tFileinfo[n];
        }
    }
    return NULL;
}

/*
================
FSsub_buffCopySub

Copies what the buffers have of a file to where it is wanted, buffer by buffer. Returns how many bytes that were.
================
*/
int FSsub_buffCopySub(StFileInfo *fip)
{
    int readsect;
    int nx;
    int totalsize;
    int ii;
    int n;

    readsect = fip->fd.cdvd.lsn + fip->fp / 2048;
    nx = nowbuff;
    totalsize = 0;
    for (ii = 0; ii < 8; ii++) {
        n = WRAP(ii + nx, 8);
        if (fip->lastsize <= 0) {
            break;
        }

        if (readsect >= buffinfo[n].sect && readsect < buffinfo[n].sect + buffinfo[n].sectors) {
            int maxsect;
            int maxsize;
            int size;

            maxsect = buffinfo[n].sectors - (readsect - buffinfo[n].sect);
            maxsize = maxsect * 2048 - (fip->fp & 2047);
            size = maxsize < fip->lastsize ? maxsize : fip->lastsize;
            memcpy(fip->readaddr, &filebuf[n][(readsect - buffinfo[n].sect) * 2048 + (fip->fp & 2047)], size);
            fip->readaddr += size;
            fip->fp += size;
            fip->lastsize -= size;
            totalsize += size;
            readsect = fip->fd.cdvd.lsn + fip->fp / 2048;
            nowbuff = WRAP(nowbuff + 1, 8);
        }
    }
    return totalsize;
}

/*
================
FSsub_buffCopy

Copies everything that the buffers have of a file, and the ends of a reading that went past them
================
*/
void FSsub_buffCopy(StFileInfo *fip)
{
    while (fip->lastsize > 0 && FSsub_buffCopySub(fip) > 0) {
    }

    if (fip->firsttranssize > 0) {
        memcpy(fip->firstdist, fip->firstsrc, fip->firsttranssize);
        fip->lastsize -= fip->firsttranssize;    // BUG: FSsub_readWithBuff() has done that already, so it goes below 0
        fip->firsttranssize = 0;
    }
    if (fip->lasttranssize > 0) {
        memcpy(fip->lastdist, fip->lastsrc, fip->lasttranssize);
        fip->lastsize -= fip->lasttranssize;
        fip->lasttranssize = 0;
    }
}

/*
================
FSsub_readWithBuff

Reads on in a file, from the disc by way of the buffers where the address or the length don't fit its sectors of 2048 bytes. Returns 1 when all is
there, and otherwise 0: then it has to be called again.
================
*/
int FSsub_readWithBuff(StFileInfo *fip)
{
    if (fip->media == FS_HOST) {
        int size;

        size = fip->lastsize;
        if (size > 24 * 2048) {
            size = 24 * 2048;
        }
        if (fip->fp != fip->fd.host.fp) {
            if (sceLseek(fip->fd.host.fd, fip->fp, SCE_SEEK_SET) < 0) {
                return 0;
            }
            fip->fd.host.fp = fip->fp;
        }
        if (sceRead(fip->fd.host.fd, fip->readaddr, size) < 0) {
            return 0;
        }

        fip->readaddr += size;
        fip->fd.host.fp += size;
        fip->fp += size;
        fip->lastsize -= size;
        return fip->lastsize <= 0;
    } else {
        int ret;    // our name

        if (sceCdSync(1)) {
            return 0;
        }

        // once more what failed
        if (sceCdGetError() || cdreadcommand == 2) {
            if (cdreadcommand) {
                ret = sceCdReadChain(readtag, &cdvd_normalmode);
                if (ret) {
                    cdreadcommand = 1;
                } else {
                    cdreadcommand = 2;
                }
                return 0;
            }
        }

        cdreadcommand = 0;
        FSsub_buffCopy(fip);
        if (fip->lastsize <= 0) {
            return 1;
        }

        fip->lasttranssize = 0;
        fip->firsttranssize = 0;
        if (((u_int) fip->readaddr - (fip->fp & 2047)) & 63) {
            int fp;
            int lastsize;
            int nx;
            int ii;

            fp = fip->fp;
            lastsize = fip->lastsize;
            nx = nowbuff;
            ii = 0;
            do {
                int n;
                int size;

                n = WRAP(ii + nx, 8);
                size = lastsize < 24 * 2048 ? lastsize : 24 * 2048;
                readtag[ii].lsn = buffinfo[n].sect = fip->fd.cdvd.lsn + fp / 2048;
                readtag[ii].sectors = buffinfo[n].sectors = (size + 2047) / 2048;
                readtag[ii].buf = (u_int) filebuf[n];
                fp += size;
                lastsize -= size;
                nowbuff = WRAP(nowbuff + 1, 8);
                ii++;
                if (lastsize <= 0) {
                    break;
                }
            } while (ii < 8);
            readtag[ii].lsn = readtag[ii].sectors = readtag[ii].buf = -1;
            ret = sceCdReadChain(readtag, &cdvd_normalmode);
            if (ret) {
                cdreadcommand = 1;
            } else {
                cdreadcommand = 2;
            }
        } else {
            int nx;
            int ii;

            nx = nowbuff;
            ii = 0;
            if (fip->fp & 2047) {
                int n;

                n = WRAP(nx + ii, 8);
                fip->firstdist = fip->readaddr;
                fip->firstsrc = &filebuf[n][fip->fp & 2047];
                fip->firsttranssize = 2048 - (fip->fp & 2047);
                readtag[ii].lsn = buffinfo[n].sect = fip->fd.cdvd.lsn + fip->fp / 2048;
                readtag[ii].sectors = buffinfo[n].sectors = 1;
                readtag[ii].buf = (u_int) filebuf[n];
                fip->fp += fip->firsttranssize;
                fip->readaddr += fip->firsttranssize;
                fip->lastsize -= fip->firsttranssize;
                nowbuff = WRAP(nowbuff + 1, 8);
                ii++;
            }

            if (fip->lastsize >= 2048) {
                int sect;

                sect = fip->lastsize / 2048;
                readtag[ii].lsn = fip->fd.cdvd.lsn + fip->fp / 2048;
                readtag[ii].sectors = sect;
                readtag[ii].buf = (u_int) fip->readaddr;
                fip->fp += sect * 2048;
                fip->readaddr += sect * 2048;
                fip->lastsize -= sect * 2048;
                ii++;
            }

            if (fip->lastsize > 0) {
                int n;

                n = WRAP(ii + nx, 8);
                fip->lastdist = fip->readaddr;
                fip->lastsrc = filebuf[n];
                fip->lasttranssize = fip->fp & 2047;    // BUG: always 0, meant lastsize. FSsub_buffCopySub() copies the rest
                readtag[ii].lsn = buffinfo[n].sect = fip->fd.cdvd.lsn + fip->fp / 2048;
                readtag[ii].sectors = buffinfo[n].sectors = 1;
                readtag[ii].buf = (u_int) filebuf[n];
                fip->fp += fip->lasttranssize;
                fip->readaddr += fip->lasttranssize;
                fip->lastsize -= fip->lasttranssize;
                nowbuff = WRAP(nowbuff + 1, 8);
                ii++;
            }
            readtag[ii].lsn = readtag[ii].sectors = readtag[ii].buf = -1;
            ret = sceCdReadChain(readtag, &cdvd_normalmode);
            if (!ret) {
                cdreadcommand = 2;
            } else {
                cdreadcommand = 1;
            }
        }
        return 0;
    }
}

/*
================
FS_id2name

Returns the name of a file, or NULL if there is no such number
================
*/
char *FS_id2name(int fileid)
{
    if (fileid < gFileNum) {
        return gFileNameArray[fileid].name;
    }
    return NULL;
}

/*
================
FS_sysname

Returns the full name of a file: on the disc in capitals, with \ for / and ;1 behind it, or on the computer that the console is connected to. The next
call overwrites it.
================
*/
char *FS_sysname(char *filename, int media)
{
    if (media == FS_CDVD) {
        static char upperwork[256];
        char *rp;
        char *wp;
        char c;

        wp = upperwork;
        rp = filename;
        do {
            c = *rp++;
            if (c >= 'a' && c <= 'z') {
                c -= 'a' - 'A';
            }
            *wp++ = c;
        } while (c != 0);

        sprintf(filenamework, "cdrom0:\\%s;1", upperwork);
        rp = filenamework;
        do {
            c = *rp++;
            if (c == '/') {
                rp[-1] = '\\';
            }
        } while (c != 0);
    } else {
        sprintf(filenamework, "host0:../cdimage/%s", filename);
    }
    return filenamework;
}

/*
================
FS_init

Empties the buffers and the table of open files. fnarray has the names of all files, fnum is their number.
================
*/
void FS_init(StFName *fnarray, int fnum)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        buffinfo[ii].sect = -1;
        buffinfo[ii].sectors = 0;
    }
    nowbuff = 0;

    for (ii = 0; ii < 64; ii++) {
        tFileinfo[ii].useflag = 0;
    }
    nowfile = 0;
    nextfile = 0;

    gFileNameArray = fnarray;
    gFileNum = fnum;
    cdreadcommand = 0;
}

/*
================
FS_eventRec

Requests the event that opens, reads and closes files for the functions FS_nb...()
================
*/
void FS_eventRec(void)
{
    filesystemevent = Event_request(16, FS_eventCall, 0x8000);
}

/*
================
FS_openName

Opens a file by its name and waits until that is done
================
*/
StFileInfo *FS_openName(char *filename, enum ENUM_MEDIA media)
{
    StFileInfo *fip;

    fip = FS_nbOpenName(filename, media);
    while (fip->stat != FSTAT_STOP) {
        FS_openEvent(fip);
    }
    return fip;
}

/*
================
FS_nbOpenName

Asks for a file to be opened by its name, without waiting. Returns NULL if too many are open.
================
*/
StFileInfo *FS_nbOpenName(char *filename, enum ENUM_MEDIA media)
{
    StFileInfo *fip;

    fip = FSsub_newfile();
    if (!fip) {
        return NULL;
    }

    fip->useflag = 1;
    fip->fileid = -1;
    strcpy(fip->filename, FS_sysname(filename, media));
    fip->fp = 0;
    fip->media = media;
    fip->stat = FSTAT_OPEN;
    fip->errcount = 0;
    fip->callback = NULL;
    return fip;
}

/*
================
FS_open

Opens a file by its number and waits until that is done
================
*/
StFileInfo *FS_open(int fileid, enum ENUM_MEDIA media)
{
    StFileInfo *fip;

    fip = FS_nbOpen(fileid, media);
    while (fip->stat != FSTAT_STOP) {
        FS_openEvent(fip);
    }
    return fip;
}

/*
================
FS_nbOpen

Asks for a file to be opened by its number, without waiting. Returns NULL if too many are open.
================
*/
StFileInfo *FS_nbOpen(int fileid, enum ENUM_MEDIA media)
{
    StFileInfo *fip;

    fip = FSsub_newfile();
    if (!fip) {
        return NULL;
    }

    fip->useflag = 1;
    fip->fileid = fileid;
    strcpy(fip->filename, FS_sysname(FS_id2name(fileid), media));
    fip->fp = 0;
    fip->media = media;
    fip->stat = FSTAT_OPEN;
    fip->errcount = 0;
    fip->callback = NULL;
    return fip;
}

/*
================
FS_seek

Goes to a place of a file, counted from its beginning
================
*/
void FS_seek(StFileInfo *fip, int pos)
{
    FS_nbSeek(fip, pos);
}

/*
================
FS_nbSeek

The same
================
*/
void FS_nbSeek(StFileInfo *fip, int pos)
{
    fip->fp = pos;
}

/*
================
FS_read

Reads size bytes and waits until they are there. FS_nbRead() has the rules for size and address.
================
*/
void FS_read(StFileInfo *fip, void *address, int size)
{
    FS_nbRead(fip, address, size);
    while (fip->stat != FSTAT_STOP) {
        FS_readEvent(fip);
    }
}

/*
================
FS_nbRead

Asks for size bytes of a file, without waiting. size 0 means the rest of the file, and so does a size that reaches its end. Without an address it allocates
the memory: `address` of the file has it then.
================
*/
void FS_nbRead(StFileInfo *fip, void *address, int size)
{
    fip->lastsize = size;
    if (size <= 0 || fip->fp + size >= fip->size) {
        fip->lastsize = fip->size - fip->fp;
    }

    fip->address = address;
    if (!address) {
        fip->address = Qalloc(fip->lastsize);
    }

    fip->readaddr = fip->address;
    fip->firsttranssize = 0;
    fip->lasttranssize = 0;
    fip->stat = FSTAT_READ;
    fip->errcount = 0;
}

/*
================
FS_close

Closes a file and waits until that is done
================
*/
void FS_close(StFileInfo *fip)
{
    FS_nbClose(fip);
    while (fip->stat != FSTAT_STOP) {
        FS_closeEvent(fip);
    }
}

/*
================
FS_nbClose

Asks for a file to be closed, without waiting
================
*/
void FS_nbClose(StFileInfo *fip)
{
    fip->errcount = 0;
    fip->stat = FSTAT_CLOSE;
}

/*
================
FS_eventCall

The event of FS_eventRec(): goes on with one of the open files, and calls the function that waits for it
================
*/
void FS_eventCall(void)
{
    StFileInfo *fip;

    fip = &tFileinfo[nowfile];
    if (!fip->useflag) {
        fip = FSsub_nextfile();
    }

    if (fip && fip->useflag) {
        switch (fip->stat) {
        case FSTAT_OPEN:
            FS_openEvent(fip);
            break;
        case FSTAT_READ:
            FS_readEvent(fip);
            break;
        case FSTAT_CLOSE:
            FS_closeEvent(fip);
            break;
        }
        if (fip->callback) {
            fip->callback(fip);
        }
    }
}

/*
================
FSsub_errorcount

Counts the failures of a file. message isn't used in this release.
================
*/
void FSsub_errorcount(StFileInfo *fip, char *message)
{
    fip->errcount++;
}

/*
================
FS_openEvent

Opens a file. Returns 1 when that is done, and 0 if it failed.
================
*/
int FS_openEvent(StFileInfo *fip)
{
    int ret;    // our name

    if (fip->media == FS_HOST) {
        fip->fd.host.fd = sceOpen(fip->filename, SCE_RDONLY);
        if (fip->fd.host.fd < 0) {
            goto error;
        }
        fip->fd.host.size = sceLseek(fip->fd.host.fd, 0, SCE_SEEK_END);
        fip->size = fip->fd.host.size;
        if (fip->fd.host.size < 0) {
            sceClose(fip->fd.host.fd);
            goto error;
        }
        sceLseek(fip->fd.host.fd, 0, SCE_SEEK_SET);
        fip->fd.host.fp = 0;
    } else {
        if (fip->fileid >= 0 && gFileNameArray[fip->fileid].lsn >= 0) {
            fip->fd.cdvd.lsn = gFileNameArray[fip->fileid].lsn;
            fip->size = fip->fd.cdvd.size = gFileNameArray[fip->fileid].size;
        } else {
            ret = sceCdSearchFile(&fip->fd.cdvd, &fip->filename[7]);
            if (!ret) {
                goto error;
            }
            fip->size = fip->fd.cdvd.size;
            if (fip->fileid >= 0) {
                gFileNameArray[fip->fileid].lsn = fip->fd.cdvd.lsn;
                gFileNameArray[fip->fileid].size = fip->fd.cdvd.size;
            }
        }
    }
    fip->stat = FSTAT_STOP;
    return 1;

error:
    FSsub_errorcount(fip, "fileerror_openevent");
    return 0;
}

/*
================
FS_readEvent

Reads on in a file. Returns 1 when that is done, and 0 as long as something is left.
================
*/
int FS_readEvent(StFileInfo *fip)
{
    if (!FSsub_readWithBuff(fip)) {
        return 0;
    }

    fip->stat = FSTAT_STOP;
    return 1;
}

/*
================
FS_closeEvent

Closes a file. Returns 1 when that is done, and 0 if it failed.
================
*/
int FS_closeEvent(StFileInfo *fip)
{
    if (fip->media != FS_HOST || sceClose(fip->fd.host.fd) >= 0) {
        fip->useflag = 0;
        fip->stat = FSTAT_STOP;
        return 1;
    }
    FSsub_errorcount(fip, "fileerror_closeevent");
    return 0;
}

/*
================
FS_fileLoad

Loads size bytes of a file from offset on, and closes it again. FS_nbRead() has the rules for size and address.
================
*/
StFileInfo *FS_fileLoad(int fileid, void *address, int offset, int size, enum ENUM_MEDIA media)
{
    StFileInfo *fip;

    fip = FS_open(fileid, media);
    FS_seek(fip, offset);
    FS_read(fip, address, size);
    FS_close(fip);
    return fip;
}

/*
================
FS_fileLoadName

The same for a file by its name
================
*/
StFileInfo *FS_fileLoadName(char *filename, void *address, int offset, int size, enum ENUM_MEDIA media)
{
    StFileInfo *fip;

    fip = FS_openName(filename, media);
    FS_seek(fip, offset);
    FS_read(fip, address, size);
    FS_close(fip);
    return fip;
}
