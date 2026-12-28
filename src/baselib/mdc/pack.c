// pack.c -- files that hold several others: a table with the place of each, and their data

#include "common.h"

/*
================
Pack_init

Makes a pack empty, with nothing allocated
================
*/
void Pack_init(StPackFile *pack)
{
    pack->isAlloc = 0;
    pack->num = 0;
    pack->align_size = 0;
    pack->total_size = 0;
    pack->offset_tbl = NULL;
    pack->qalloc_data_top = NULL;
    pack->data_top = NULL;
}

/*
================
Pack_read

Reads a pack from the disc into memory of its own, which Pack_destroy() gives back. The data begins at a multiple of the pack's align_size, in the file and in memory.
Returns 0 if there is no data in it.
================
*/
int Pack_read(StPackFile *pack, int file)
{
    char *ptr64;
    StFileInfo *fip;
    int sz;
    int read_size;
    int align_mask;
    int tmp[64];

    pack->isAlloc = 1;

    fip = FS_open(file, gFsDefaultMedia);
    FS_read(fip, pack, 8);

    align_mask = pack->align_size - 1;
    if (pack->total_size == 0) {
        pack->data_top = NULL;
        FS_close(fip);
        return 0;
    }
    pack->data_top = Qalloc(pack->total_size + pack->align_size);
    ptr64 = (char *) ((int) pack->data_top & ~align_mask);

    if ((int) pack->data_top & align_mask) {
        ptr64 += pack->align_size;
    }
    pack->qalloc_data_top = ptr64;

    // The table stands behind the 8 bytes of the head, and what fills up the room behind it is read into tmp
    sz = pack->num * 4 + 8;
    read_size = sz & ~align_mask;
    if (sz & align_mask) {
        read_size += pack->align_size;
    }
    read_size -= 8;
    sz -= 8;
    pack->offset_tbl = Malloc(sz);

    FS_read(fip, pack->offset_tbl, sz);
    if (read_size != sz) {
        FS_read(fip, tmp, read_size - sz);
    }
    FS_read(fip, ptr64, pack->total_size);
    FS_close(fip);

    return 1;
}

/*
================
Pack_destroy

Gives back what Pack_read() has allocated. A pack from Pack_set() has nothing of its own.
================
*/
void Pack_destroy(StPackFile *pack)
{
    if (pack->isAlloc) {
        if (pack->offset_tbl) {
            Free(pack->offset_tbl);
        }
        if (pack->data_top) {
            Qfree(pack->data_top);
        }
    }
    Pack_init(pack);
}

/*
================
Pack_getAt

The file number idx of the pack
================
*/
void *Pack_getAt(StPackFile *pack, int idx)
{
    if (!pack->qalloc_data_top) {
        return pack->data_top + pack->offset_tbl[idx];
    }

    return pack->qalloc_data_top + pack->offset_tbl[idx];
}

/*
================
getAlignSize

The size rounded up to a multiple of align, which is a power of 2
================
*/
int getAlignSize(int align, int size)
{
    int ret;
    int align_mask;

    align_mask = align - 1;

    ret = size & ~align_mask;
    ret += align;
    if ((size & align_mask) == 0) {
        ret = size;
    }
    return ret;
}

/*
================
Pack_set

Makes a pack of a file that is in memory already
================
*/
void Pack_set(StPackFile *pack, char *data)
{
    pack->isAlloc = 0;

    pack->num = *(u_short *) data;
    pack->align_size = *(u_short *) (data + 2);
    pack->total_size = *(u_int *) (data + 4);
    pack->offset_tbl = (int *) (data + 8);
    pack->qalloc_data_top = NULL;
    pack->data_top = data + getAlignSize(pack->align_size, pack->num * 4 + 8);
}
