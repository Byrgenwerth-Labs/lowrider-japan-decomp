// 3evread.c -- reads a file while the program goes on

#include "common.h"

/*
================
EvNBRead

Opens the file, reads it and closes it, one step after the other. job_mode is 4 when all is done
================
*/
void EvNBRead(StEvNBRead *ev)
{
    StNBReadIF *read_if;

    read_if = ev->read_if;
    switch (read_if->job_mode) {
    case 0:
        ev->file_info = FS_nbOpen(read_if->fid, gFsDefaultMedia);
        read_if->job_mode = 1;
        break;
    case 1:
        if (ev->file_info->stat == FSTAT_STOP) {
            void *buff;    // our name

            FS_nbRead(ev->file_info, NULL, ev->file_info->size);
            buff = ev->file_info->address;
            read_if->job_mode = 2;
            read_if->read_buff = buff;
        }
        break;
    case 2:
        if (ev->file_info->stat == FSTAT_STOP) {
            read_if->job_mode = 3;
            FS_nbClose(ev->file_info);
        }
        read_if->retry = ev->file_info->errcount;
        break;
    case 3:
        if (ev->file_info->stat == FSTAT_STOP) {
            read_if->job_mode = 4;
        }
        break;
    case 4:
        ev->eve.flag = 0;
        break;
    }
}

/*
================
EvNBReadInit

Waits for one frame
================
*/
void EvNBReadInit(StEvNBRead *ev)
{
    ev->eve.exe = EvNBRead;
}

/*
================
ReqASyncRead

Begins to read a file into memory of its own: read_buff is its address later, `buff` isn't used. read_if->job_mode tells how far it is, 4 at the end
================
*/
void ReqASyncRead(int file, void *buff, StNBReadIF *read_if)
{
    StEvNBRead *ev;

    ev = (StEvNBRead *) Event_request(sizeof(StEvNBRead), EvNBReadInit, 0x8000);
    if (ev) {
        ev->read_if = read_if;
        memset(read_if, 0, sizeof(StNBReadIF));
        read_if->fid = file;
        read_if->read_buff = buff;
        read_if->job_mode = 0;
        read_if->retry = 0;
    }
}
