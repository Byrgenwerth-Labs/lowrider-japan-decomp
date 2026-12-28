// 4nbread.c -- files, scenes and pictures that are read while a menu goes on: one call begins it, `progress` says how far it is, and another one
// takes what has come

#include "common.h"

/*
================
nbRead_fileInit

Empties a file. Its memory isn't freed.
================
*/
void nbRead_fileInit(StNbReadFile *pNbFile)
{
    pNbFile->adrs = NULL;
    pNbFile->size = 0;
    pNbFile->progress = 0;
}

/*
================
nbRead_fileRead

Begins to read a whole file, kFN_... `progress` is 1 from now on, and 2 when the file is at `adrs`
================
*/
void nbRead_fileRead(StNbReadFile *pNbFile, int file_id, enum ENUM_MEDIA media)
{
    StEvNbRead *eve;

    pNbFile->progress = 1;
    // BUG: not tested for NULL
    eve = (StEvNbRead *) Event_request(sizeof(StEvNbRead), Ev_nbRead_fileRead, 0x8000);
    eve->file_id = file_id;
    eve->nbFile = pNbFile;
    eve->media = media;
    eve->progress = 0;
}

/*
================
Ev_nbRead_fileRead

Opens the file, reads it into memory of its own and closes it, one step after the other
================
*/
void Ev_nbRead_fileRead(StEvNbRead *eve)
{
    switch (eve->progress) {
    case 0:
        eve->file = FS_nbOpen(eve->file_id, eve->media);
        eve->progress = 1;
        break;
    case 1:
        if (eve->file->stat == FSTAT_STOP) {
            eve->progress = 2;
        }
        break;
    case 2:
        FS_nbRead(eve->file, NULL, eve->file->size);
        eve->nbFile->size = eve->file->size;
        eve->progress = 3;
        break;
    case 3:
        if (eve->file->stat == FSTAT_STOP) {
            eve->nbFile->adrs = eve->file->address;
            eve->progress = 4;
        }
        break;
    case 4:
        FS_nbClose(eve->file);
        eve->progress = 5;
        break;
    case 5:
        if (eve->file->stat == FSTAT_STOP) {
            eve->nbFile->progress = 2;
            eve->eve.flag = 0;
        }
        break;
    }
}

/*
================
nbRead_fileDestroy

Frees a file that has been read
================
*/
void nbRead_fileDestroy(StNbReadFile *nbFile)
{
    if (nbFile->adrs) {
        Qfree(nbFile->adrs);
    }
    nbRead_fileInit(nbFile);
}

/*
================
nbReadSg_init

Empties a scene that is to be read
================
*/
void nbReadSg_init(StNbReadSgFile *ptNbReadSgFile)
{
    ptNbReadSgFile->bin_id = 0;
    ptNbReadSgFile->picf = 0;
    nbRead_fileInit(&ptNbReadSgFile->tNbFileBin);
    nbRead_fileInit(&ptNbReadSgFile->tNbFileP64);
    ptNbReadSgFile->progress = 0;
}

/*
================
nbReadSg_read

Begins to read a scene: the file with its models, pack_bg (kFN_..._BIN), and the one with its pictures, picf (kFN_..._P64). `progress` is 1 from now
on, and 2 when both have come: then nbReadSg_create() makes the scene
================
*/
void nbReadSg_read(StNbReadSgFile *ptNbSG, int picf, int pack_bg)
{
    StEvNbReadSgFile *eve;

    // BUG: not tested for NULL
    eve = (StEvNbReadSgFile *) Event_request(sizeof(StEvNbReadSgFile), Ev_nbReadSg_read, 0x8000);
    ptNbSG->bin_id = pack_bg;
    ptNbSG->picf = picf;
    ptNbSG->progress = 1;
    eve->progress = 0;
    eve->pNbSG = ptNbSG;
}

/*
================
Ev_nbReadSg_read

Reads the models, then the pictures
================
*/
void Ev_nbReadSg_read(StEvNbReadSgFile *evNbSG)
{
    StNbReadSgFile *pNbSG;

    pNbSG = evNbSG->pNbSG;
    switch (evNbSG->progress) {
    case 0:
        nbRead_fileRead(&pNbSG->tNbFileBin, pNbSG->bin_id, gFsDefaultMedia);
        evNbSG->progress = 1;
        break;
    case 1:
        if (pNbSG->tNbFileBin.progress == 2) {
            evNbSG->progress = 2;
        }
        break;
    case 2:
        nbRead_fileRead(&pNbSG->tNbFileP64, pNbSG->picf, gFsDefaultMedia);
        evNbSG->progress = 3;
        break;
    case 3:
        if (pNbSG->tNbFileP64.progress == 2) {
            pNbSG->progress = 2;
            evNbSG->eve.flag = 0;
        }
        break;
    }
}

/*
================
nbReadSg_create

Makes the scene when its files have come, with its pictures as the group picGrp. Does nothing before that.
================
*/
void nbReadSg_create(StNbReadSgFile *ptNbSG, StSG *ptSG, int picGrp)
{
    StPackFile pack;

    if (ptNbSG->progress == 2) {
        ptNbSG->pic_group = picGrp;
        Pack_init(&pack);
        Pack_set(&pack, ptNbSG->tNbFileP64.adrs);
        Image_addPackData(&pack, picGrp, 0, 0);
        Pack_destroy(&pack);
        SG_init(ptSG, ptNbSG->tNbFileBin.adrs, picGrp);
    }
}

/*
================
nbReadSg_destroy

Frees both files. The scene that was made from them can't be used any more.
================
*/
void nbReadSg_destroy(StNbReadSgFile *pNbSG)
{
    if (pNbSG->progress != 0) {
        nbRead_fileDestroy(&pNbSG->tNbFileBin);
        nbRead_fileDestroy(&pNbSG->tNbFileP64);
        nbReadSg_init(pNbSG);
    }
}

/*
================
nbReadImage_init

Empties a picture that is to be read
================
*/
void nbReadImage_init(StNbReadImage *nbImage)
{
    nbRead_fileInit(&nbImage->tNbFileP64);
    nbImage->group = 0;
    nbImage->id = 0;
    nbImage->progress = 0;
}

/*
================
nbReadImage_readToSg

Begins to read a file with pictures, which are added to a group by themselves when it has come. `progress` is 1 from now on, and 3 at the end
================
*/
void nbReadImage_readToSg(StNbReadImage *nbImage, int picf, int group, int id, int trans_flag)
{
    StEvNbReadImage *eve;

    // BUG: not tested for NULL
    eve = (StEvNbReadImage *) Event_request(sizeof(StEvNbReadImage), Ev_nbReadImage_readToSg, 0x8000);
    nbRead_fileRead(&nbImage->tNbFileP64, picf, gFsDefaultMedia);
    nbImage->group = group;
    nbImage->id = id;
    nbImage->trans_flag = trans_flag;
    nbImage->progress = 1;
    eve->pNbRImage = nbImage;
}

/*
================
Ev_nbReadImage_readToSg

Waits for the file and adds its pictures to the group
================
*/
void Ev_nbReadImage_readToSg(StEvNbReadImage *pEvNbImage)
{
    StPackFile pack;
    StNbReadImage *pImage;

    pImage = pEvNbImage->pNbRImage;
    if (pImage->tNbFileP64.progress == 2) {
        Pack_set(&pack, pImage->tNbFileP64.adrs);
        Image_addPackData(&pack, pImage->group, pImage->id, pImage->trans_flag);
        Pack_destroy(&pack);
        pImage->progress = 3;
        pEvNbImage->eve.flag = 0;
    }
}

/*
================
nbReadImage_destroy

Deletes the group of pictures and frees the file
================
*/
void nbReadImage_destroy(StNbReadImage *nbImage)
{
    if (nbImage->progress != 0) {
        Image_deleteGroup(nbImage->group);
        nbRead_fileDestroy(&nbImage->tNbFileP64);
        nbReadImage_init(nbImage);
    }
}
