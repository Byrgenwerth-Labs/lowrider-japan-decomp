// image.c -- textures and palettes in groups, their memory on the graphics synthesizer, and the packets that load them

#include "common.h"

static StGroup *get_group(int group);
static StGroup *add_group(int group);
static StGroup *realloc_ImageArray(StGroup *ptGrp, int num);
static StGroup *realloc_Palette(StGroup *ptGrp, int num);
static int trans_Clut2Gs(StPalette *ptPalette, int num_palette, int palette_type, int *image);
static u_int trans_Bitmap2Gs(StImage *ptImage);
static int Image_addPalette(int group, int id, int num_palette, int palette_type, void *palette_data, int trans_flag);
static int Image_addMPic(StMPicHeader *mpic_hd, int group, int id, int trans_flag);

StGroup *ptGrpRoot = NULL;
static int palette_addr;
static int palette_addr_top;
static int palette_max;
static int palette_cnt;
char *pal_entry;

/*
================
get_group

Finds a group by its id, or returns NULL if there is none
================
*/
static StGroup *get_group(int group)
{
    StGroup *ptGrp = ptGrpRoot;

    if (group < 0) {
        return NULL;
    }
    while (ptGrp) {
        if (ptGrp->id == group) {
            break;
        }
        ptGrp = ptGrp->tag;
    }
    return ptGrp;
}

/*
================
Image_numGroup

How many groups exist
================
*/
int Image_numGroup(void)
{
    int num = 0;
    StGroup *ptGrp = ptGrpRoot;

    while (ptGrp) {
        ptGrp = ptGrp->tag;
        num++;
    }
    return num;
}

/*
================
Image_ffindGroup

Returns the id of the find_group-th group in the list, or -1 if there are fewer
================
*/
int Image_ffindGroup(int find_group)
{
    int num = 0;
    StGroup *ptGrp = ptGrpRoot;

    while (ptGrp) {
        if (num == find_group) {
            return ptGrp->id;
        }
        ptGrp = ptGrp->tag;
        num++;
    }
    return -1;
}

/*
================
Image_numImage

How many images are in the group, or 0 if the group doesn't exist
================
*/
int Image_numImage(int group)
{
    StGroup *ptGrp = get_group(group);

    if (ptGrp) {
        return ptGrp->num_image;
    }
    return 0;
}

/*
================
Image_IdMax

Always returns -1. The loop over the group's images has nothing in it.
================
*/
int Image_IdMax(int group)
{
    StGroup *ptGrp = get_group(group);
    int ii;

    if (!ptGrp) {
        return -1;
    }
    for (ii = 0; ii < ptGrp->num_image; ii++) {
    }
    return -1;
}

/*
================
Image_numPalette

How many palettes are in the group, or 0 if the group doesn't exist
================
*/
int Image_numPalette(int group)
{
    StGroup *ptGrp = get_group(group);

    if (ptGrp) {
        return ptGrp->num_palette;
    }
    return 0;
}

/*
================
Image_init

Sets aside room for this many palettes at the top of the graphics synthesizer's memory
================
*/
void Image_init(int palette)
{
    int ii;

    palette_cnt = 0;
    palette_max = palette;
    palette_addr_top = palette_addr = 0x3FFC;
    pal_entry = Qalloc(palette);
    for (ii = 0; ii < palette_max; ii++) {
        pal_entry[ii] = 0;
    }
}

/*
================
Image_deleteAll

Deletes every group. No palette can be reserved after it until Image_init() is called again
================
*/
void Image_deleteAll(void)
{
    StGroup *ptGrp = ptGrpRoot;

    while (ptGrp) {
        Image_deleteGroupPtr(ptGrp);
        // BUG: reads ptGrp->tag after Image_deleteGroupPtr() frees ptGrp
        ptGrp = ptGrp->tag;
    }
    ptGrpRoot = NULL;
    palette_cnt = 0;
    palette_max = 0;
    palette_addr_top = palette_addr = 0x3FFC;
}

/*
================
Image_exit

Deletes every group and frees the table of the palettes
================
*/
void Image_exit(void)
{
    Image_deleteAll();
    palette_cnt = 0;
    palette_max = 0;
    palette_addr_top = palette_addr = 0x3FFC;
    Qfree(pal_entry);
    pal_entry = NULL;
}

/*
================
Image_allocGsPalette

Reserves places for num_palette palettes that lie side by side at the top of the graphics synthesizer's memory.
Returns the address of the first in units of 256 bytes, or -1 if there is no such room.
================
*/
int Image_allocGsPalette(int num_palette)
{
    int ii;
    int kk;
    int bingo;

    for (bingo = 0, kk = 0, ii = 0; ii < palette_max; ii++) {
        if (pal_entry[ii] == 0) {
            kk++;
        } else {
            kk = 0;
        }
        if (kk == num_palette) {
            bingo = 1;
            break;
        }
    }
    if (!bingo) {
        return -1;
    }
    // BUG: kk is num_palette here, so this is the last of the free places, not the first. For one palette both are the same
    kk = ii + kk - num_palette;
    for (ii = 0; ii < num_palette; ii++) {
        pal_entry[kk + ii] = num_palette;
    }
    palette_cnt += num_palette;
    return (kk - palette_max) * 4 + 0x4000;
}

/*
================
Image_freeGsPalette

Frees the palettes that Image_allocGsPalette() reserved at the address free_gs_addr
================
*/
void Image_freeGsPalette(int free_gs_addr)
{
    int ii;
    int idx;
    int num;

    idx = (free_gs_addr + palette_max * 4 - 0x4000) / 4;
    num = pal_entry[idx];
    for (ii = idx; ii < idx + num; ii++) {
        pal_entry[ii] = 0;
    }
    palette_cnt -= num;
}

/*
================
Image_GsTotal

Total graphics synthesizer memory used by all groups, in units of 256 bytes
================
*/
int Image_GsTotal(void)
{
    StGroup *ptGrp = ptGrpRoot;
    int size = 0;

    while (ptGrp) {
        size += ptGrp->gs_total;
        ptGrp = ptGrp->tag;
    }
    return size;
}

/*
================
add_group

Returns the group with id group, creating and linking a new one at the head of the list if none exists
================
*/
static StGroup *add_group(int group)
{
    StGroup *ptGrp;

    ptGrp = get_group(group);
    if (ptGrp) {
        return ptGrp;
    }
    ptGrp = Qalloc(sizeof(StGroup));
    ptGrp->id = group;
    ptGrp->num_image = 0;
    ptGrp->num_palette = 0;
    ptGrp->gs_total = 0;
    ptGrp->ptImage = NULL;
    ptGrp->ptPalette = NULL;
    ptGrp->tag = ptGrpRoot;
    ptGrpRoot = ptGrp;
    return ptGrp;
}

/*
================
realloc_ImageArray

Grows a group's image array to hold at least num entries, preserving existing images and clearing new ones
================
*/
static StGroup *realloc_ImageArray(StGroup *ptGrp, int num)
{
    StImage *ptImage;
    int ii;

    if (ptGrp->num_image >= num) {
        return ptGrp;
    }
    ptImage = Qalloc(sizeof(StImage) * num);
    for (ii = 0; ii < ptGrp->num_image; ii++) {
        ptImage[ii] = ptGrp->ptImage[ii];
    }
    for (; ii < num; ii++) {
        ptImage[ii].flag = 0;
        ptImage[ii].bitmap_addr = NULL;
        ptImage[ii].qmem = NULL;
    }
    if (ptGrp->ptImage) {
        Qfree(ptGrp->ptImage);
    }
    ptGrp->ptImage = ptImage;
    ptGrp->num_image = num;
    return ptGrp;
}

/*
================
Image_entryTrans

Submits an image's DMA packet to vector interface 1
================
*/
void Image_entryTrans(StImage *ptImage)
{
    Vif1_entryDmaCall(ptImage);
}

/*
================
realloc_Palette

Grows a group's palette array to hold at least num entries, preserving existing palettes and clearing new ones
================
*/
static StGroup *realloc_Palette(StGroup *ptGrp, int num)
{
    StPalette *ptPalette;
    int ii;

    if (ptGrp->num_palette >= num) {
        return ptGrp;
    }
    ptPalette = Qalloc(sizeof(StPalette) * num);
    for (ii = 0; ii < ptGrp->num_palette; ii++) {
        ptPalette[ii] = ptGrp->ptPalette[ii];
    }
    for (; ii < num; ii++) {
        ptPalette[ii].palette_num = 0;
        ptPalette[ii].addr = NULL;
    }
    if (ptGrp->ptPalette) {
        Qfree(ptGrp->ptPalette);
    }
    ptGrp->ptPalette = ptPalette;
    ptGrp->num_palette = num;
    return ptGrp;
}

/*
================
Image_setLoadImageTex01

Builds the first texture-upload packet for ptImage at graphics synthesizer address gs_addr and updates its first TEX0 address
================
*/
void Image_setLoadImageTex01(StImage *ptImage, int gs_addr)
{
    long *lptr = (long *) ptImage->ptLoadImageTex01;
    int size = Image_getImageSize(ptImage) >> 4;

    ptImage->tTex01Env.tex0.TBP0 = gs_addr;
    sceGsSetDefLoadImage((sceGsLoadImage *) &lptr[4], gs_addr, ptImage->tTex01Env.tex0.TBW, ptImage->tTex01Env.tex0.PSM, 0, 0, ptImage->ww,
            ptImage->hh);
    ptImage->ptLoadImageTex01->giftag0.EOP = 1;
    ptImage->ptLoadImageTex01->giftag1.NLOOP = size;

    lptr[0] = lptr[4];
    lptr[1] = lptr[5];
    lptr[2] = Image_getTEX0(ptImage);
    lptr[3] = SCE_GS_TEX0_1;
    lptr[5] = SCE_GS_TEXFLUSH;

    ptImage->ptLoadImageTex01->giftag0.NLOOP = 6;
}

/*
================
ImageTrans_init

Clears an image-transfer handle, resetting its load-packet pointers, slice count, group id and texture id
================
*/
void ImageTrans_init(StImageTrans *pImageTrans)
{
    int ii;

    for (ii = 3; ii >= 0; ii--) {
        pImageTrans->ptLoadImage[ii] = NULL;
    }
    pImageTrans->slice = 0;
    pImageTrans->tex = 0;
    pImageTrans->grp = -1;
}

/*
================
ImageTrans_destroy

Frees the load-image packets of an image-transfer handle and resets it
================
*/
void ImageTrans_destroy(StImageTrans *pImageTrans)
{
    int ii;

    for (ii = 0; ii < pImageTrans->slice; ii++) {
        Qfree(pImageTrans->ptLoadImage[ii]);
    }
    ImageTrans_init(pImageTrans);
}

/*
================
ImageTrans_vif1entry

Submits an image-transfer handle's DMA packet to vector interface 1
================
*/
void ImageTrans_vif1entry(StImageTrans *pImageTrans)
{
    Vif1_entryDmaCall(pImageTrans);
}

/*
================
ImageTrans_create

Prepares a sliced DMA transfer from image_addr to graphics synthesizer memory for texture tex in group grp, using 1, 2 or 4 slices.
Returns 1 on success, or 0 if the group does not exist.
================
*/
int ImageTrans_create(StImageTrans *pImageTrans, int grp, int tex, void *image_addr)
{
    StGroup *ptGrp;
    StImage *ptImage;
    int size;
    int qsize;
    int ii;
    int gs_addr;
    StDmaEnv *ptDma = ptrSprRam;
    int slice_qsize;    // our name
    int slice_hh;    // our name

    pImageTrans->grp = grp;
    pImageTrans->tex = tex;
    ptGrp = get_group(grp);
    if (!ptGrp) {
        return 0;
    }

    ptImage = &ptGrp->ptImage[pImageTrans->tex];
    size = Image_getImageSize(ptImage);
    gs_addr = Image_getGsAddr(ptImage);
    qsize = size >> 4;

    // BUG: these limits are bytes, as in trans_Bitmap2Gs(), but qsize counts 16 of them, so an image of less than 4 MB is one slice
    if (qsize > 0x7FFFF) {
        pImageTrans->slice = 4;
    } else if (qsize > 0x3FFFF) {
        pImageTrans->slice = 2;
    } else {
        pImageTrans->slice = 1;
    }

    slice_qsize = qsize / pImageTrans->slice;
    slice_hh = ptImage->hh / pImageTrans->slice;
    for (ii = 0; ii < pImageTrans->slice; ii++) {
        pImageTrans->ptLoadImage[ii] = Qalloc(sizeof(sceGsLoadImage));
        ptImage->tTex01Env.tex0.TBP0 = gs_addr;
        sceGsSetDefLoadImage(pImageTrans->ptLoadImage[ii], gs_addr, ptImage->tTex01Env.tex0.TBW, ptImage->tTex01Env.tex0.PSM, 0, 0,
                ptImage->ww, slice_hh);
        pImageTrans->ptLoadImage[ii]->giftag0.EOP = 1;
        pImageTrans->ptLoadImage[ii]->giftag1.NLOOP = slice_qsize;
        gs_addr += slice_qsize;    // BUG: an address counts 256 bytes, slice_qsize only 16
    }

    DmaEnv_open(ptDma, pImageTrans);
    for (ii = 0; ii < pImageTrans->slice; ii++) {
        DmaEnv_entry(ptDma, pImageTrans->ptLoadImage[ii], 6, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
        DmaEnv_entry(ptDma, (char *) image_addr + (qsize / pImageTrans->slice) * ii, slice_qsize, DMAENV_DIRECT | DMAENV_REF);
    }
    DmaEnv_close(ptDma);

    return 1;
}

/*
================
Image_setLoadImageTex02

Builds the second texture-upload packet for ptImage at graphics synthesizer address gs_addr and updates its second TEX0 address
================
*/
void Image_setLoadImageTex02(StImage *ptImage, int gs_addr)
{
    long *lptr = (long *) ptImage->ptLoadImageTex02;
    int size = Image_getImageSize(ptImage) >> 4;

    ptImage->tTex02Env.tex0.TBP0 = gs_addr;
    sceGsSetDefLoadImage((sceGsLoadImage *) &lptr[4], gs_addr, ptImage->tTex02Env.tex0.TBW, ptImage->tTex02Env.tex0.PSM, 0, 0, ptImage->ww,
            ptImage->hh);
    ptImage->ptLoadImageTex02->giftag0.EOP = 1;
    ptImage->ptLoadImageTex02->giftag1.NLOOP = size;

    lptr[0] = lptr[4];
    lptr[1] = lptr[5];
    lptr[2] = Image_getTEX0(ptImage);
    lptr[3] = SCE_GS_TEX0_1;
    lptr[5] = SCE_GS_TEXFLUSH;

    ptImage->ptLoadImageTex02->giftag0.NLOOP = 6;
}

/*
================
Image_createDMAENV

Builds ptImage's DMA chain, queuing upload and pixel data before the TEX0 packet when flag bit 0 is set, or only the TEX0 packet otherwise
================
*/
void Image_createDMAENV(StImage *ptImage)
{
    StDmaEnv *ptDma = ptrSprRam;
    int size;

    DmaEnv_open(ptDma, ptImage);
    if (ptImage->flag & 1) {
        DmaEnv_entry(ptDma, ptImage->ptLoadImageTex01, 8, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
        size = Image_getImageSize(ptImage) >> 4;
        DmaEnv_entry(ptDma, Image_getImageAddress(ptImage), size, DMAENV_DIRECT | DMAENV_REF);
        DmaEnv_entry(ptDma, &ptImage->tTex01Env, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
    } else {
        DmaEnv_entry(ptDma, &ptImage->tTex01Env, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
    }
    DmaEnv_close(ptDma);
}

/*
================
Image_vif1entry

Submits an image's DMA packet to vector interface 1
================
*/
void Image_vif1entry(StImage *ptImage)
{
    Vif1_entryDmaCall(ptImage);
}

/*
================
Image_linkPalette

Links palette ptPal with index pal_id to both TEX0 environments of ptImage and enables RGBA texture colour for 32-bit palettes
================
*/
void Image_linkPalette(StImage *ptImage, StPalette *ptPal, int pal_id)
{
    ptImage->palette_id = pal_id;
    ptImage->flag |= 2;

    ptImage->tTex01Env.tex0.CBP = ptPal->cbp;
    ptImage->tTex01Env.tex0.CPSM = ptPal->cpsm;
    ptImage->tTex01Env.tex0.CSM = 0;
    ptImage->tTex01Env.tex0.CSA = 0;
    ptImage->tTex01Env.tex0.CLD = 1;
    if (ptImage->tTex01Env.tex0.CPSM == SCE_GS_PSMCT32) {
        ptImage->tTex01Env.tex0.TCC = 1;
    }

    ptImage->tTex02Env.tex0.CBP = ptPal->cbp;
    ptImage->tTex02Env.tex0.CPSM = ptPal->cpsm;
    ptImage->tTex02Env.tex0.CSM = 0;
    ptImage->tTex02Env.tex0.CSA = 0;
    ptImage->tTex02Env.tex0.CLD = 1;
    if (ptImage->tTex02Env.tex0.CPSM == SCE_GS_PSMCT32) {
        ptImage->tTex02Env.tex0.TCC = 1;
    }
}

/*
================
Image_deleteGroup

Deletes the group with id group and always returns 1
================
*/
int Image_deleteGroup(int group)
{
    StGroup *ptGrp = get_group(group);    // our name

    Image_deleteGroupPtr(ptGrp);
    GsMem_reprot_pf();
    return 1;
}

/*
================
Image_deleteGroupPtr

Frees all images, palettes and memory belonging to ptGrp and unlinks it from the group list.
Returns 1 on success, or 0 if ptGrp or its image array is NULL.
================
*/
int Image_deleteGroupPtr(StGroup *ptGrp)
{
    StGroup *ptOya;
    int ii;

    if (!ptGrp) {
        return 0;
    }
    if (!ptGrp->ptImage) {
        return 0;
    }

    for (ii = 0; ii < ptGrp->num_image; ii++) {
        if (!(ptGrp->ptImage[ii].flag & 1)) {
            if (!(ptGrp->ptImage[ii].flag & 0x20)) {
                if (ptGrp->ptImage[ii].tTex01Env.tex0.TBP0 != 0x3FFF) {
                    ptGrp->gs_total -= GsMem_free(ptGrp->ptImage[ii].tTex01Env.tex0.TBP0);
                }
            }
        }
        if (ptGrp->ptImage[ii].qmem) {
            Qfree(ptGrp->ptImage[ii].ptLoadImageTex01);
            Qfree(ptGrp->ptImage[ii].ptLoadImageTex02);
            Qfree(ptGrp->ptImage[ii].qmem);
            ptGrp->ptImage[ii].bitmap_addr = NULL;
            ptGrp->ptImage[ii].qmem = NULL;
        }
    }

    if (ptGrp->ptImage) {
        Qfree(ptGrp->ptImage);
    }
    ptGrp->ptImage = NULL;
    ptGrp->num_image = 0;

    for (ii = 0; ii < ptGrp->num_palette; ii++) {
        if (ptGrp->ptPalette[ii].cbp > 0) {
            Image_freeGsPalette(ptGrp->ptPalette[ii].cbp);
        }
        if (ptGrp->ptPalette[ii].addr) {
            Qfree(ptGrp->ptPalette[ii].addr);
            ptGrp->ptPalette[ii].addr = NULL;
        }
    }

    if (ptGrp->ptPalette) {
        Qfree(ptGrp->ptPalette);
    }
    ptGrp->ptPalette = NULL;
    ptGrp->num_palette = 0;

    if (ptGrpRoot == ptGrp) {
        ptGrpRoot = ptGrp->tag;
    } else {
        ptOya = ptGrpRoot;
        while (ptOya->tag) {
            if (ptOya->tag == ptGrp) {
                ptOya->tag = ptGrp->tag;
                break;
            }
            ptOya = ptOya->tag;
        }
    }

    Qfree(ptGrp);
    GsMem_getUse();
    return 1;
}

/*
================
Image_deleteImage

Frees image id in group, deletes the group if no images or palettes remain, and always returns 1
================
*/
int Image_deleteImage(int group, int id)
{
    StGroup *ptGrp;
    StImage *ptImage;

    ptImage = Image_getImage(group, id);
    ptGrp = get_group(group);
    ptGrp->num_image--;
    if (!(ptImage->flag & 1)) {
        if (!(ptImage->flag & 0x20)) {
            if (ptImage->tTex01Env.tex0.TBP0 != 0x3FFF) {
                ptGrp->gs_total -= GsMem_free(ptImage->tTex01Env.tex0.TBP0);
            }
        }
    }
    if (ptImage->qmem) {
        Qfree(ptImage->qmem);
        Qfree(ptImage->ptLoadImageTex01);
        Qfree(ptImage->ptLoadImageTex02);
        ptImage->qmem = NULL;
        ptImage->bitmap_addr = NULL;
        ptImage->ptLoadImageTex01 = NULL;
        ptImage->ptLoadImageTex02 = NULL;
    }
    if (ptGrp->num_image == 0 && ptGrp->num_palette == 0) {
        Image_deleteGroup(group);
    }
    return 1;
}

/*
================
Image_deletePalette

Frees palette id in group, deletes the group if no images or palettes remain, and always returns 1
================
*/
int Image_deletePalette(int group, int id)
{
    StGroup *ptGrp;

    ptGrp = get_group(group);
    ptGrp->num_palette--;
    if (ptGrp->ptPalette[id].cbp > 0) {
        Image_freeGsPalette(ptGrp->ptPalette[id].cbp);
        ptGrp->ptPalette[id].cbp = -1;
    }
    if (ptGrp->ptPalette[id].addr) {
        Qfree(ptGrp->ptPalette[id].addr);
        ptGrp->ptPalette[id].addr = NULL;
    }
    if (ptGrp->num_image == 0 && ptGrp->num_palette == 0) {
        Image_deleteGroup(group);
    }
    return 1;
}

/*
================
Image_getTEX0

Returns ptImage's first TEX0 register value as a 64-bit integer
================
*/
long Image_getTEX0(StImage *ptImage)
{
    return *(long *) &ptImage->tTex01Env.tex0;
}

/*
================
Image_setTEX0

Sets ptImage's first TEX0 register from the 64-bit value tex0
================
*/
void Image_setTEX0(StImage *ptImage, long tex0)
{
    *(long *) &ptImage->tTex01Env.tex0 = tex0;
}

/*
================
Image_getImage

Returns image id in group grp, or NULL if the group does not exist or id is out of range
================
*/
StImage *Image_getImage(int grp, int id)
{
    StGroup *ptGrp;

    ptGrp = get_group(grp);
    if (!ptGrp) {
        return NULL;
    }
    if (id >= ptGrp->num_image) {
        return NULL;
    }
    return &ptGrp->ptImage[id];
}

/*
================
Image_getImageAddress

Returns the address of ptImage's bitmap data
================
*/
void *Image_getImageAddress(StImage *ptImage)
{
    return ptImage->bitmap_addr;
}

/*
================
Image_getImageSize

Size in bytes of ptImage's texture data in graphics synthesizer memory, based on its TEX0 pixel format
================
*/
int Image_getImageSize(StImage *ptImage)
{
    int size = ptImage->ww * ptImage->hh;

    switch (ptImage->tTex01Env.tex0.PSM) {
    case SCE_GS_PSMT4:
        size >>= 1;
        break;
    case SCE_GS_PSMT8:
        break;
    case SCE_GS_PSMCT16:
        size *= 2;
        break;
    case SCE_GS_PSMCT24:
        size *= 3;
        break;
    case SCE_GS_PSMCT32:
        size *= 4;
        break;
    }
    return size;
}

/*
================
Image_getBitmapSize

Size in bytes of ptImage's source bitmap in main memory, based on its bitmap type, or 0 if the type is unknown
================
*/
int Image_getBitmapSize(StImage *ptImage)
{
    switch (ptImage->bitmap_type & 7) {
    case 0:
        return ptImage->ww * ptImage->hh / 2;
    case 1:
        return ptImage->ww * ptImage->hh;
    case 2:
        return ptImage->ww * ptImage->hh * 2;
    case 3:
    case 4:
        return ptImage->ww * ptImage->hh * 4;
    }
    return 0;
}

/*
================
Image_initTex0

Initialises ptImage's dimensions, pixel format, bitmap pointer and both TEX0 GIF packets for the given bitmap_type
================
*/
void Image_initTex0(StImage *ptImage, int bitmap_type, int ww, int hh, void *bitmap)
{
    int tbw;
    int tw;
    int th;
    int psm;
    int ii;
    int sz;

    psm = 0;
    tw = th = 0;
    ptImage->bitmap_addr = bitmap;

    tbw = (ww + 63) / 64;
    switch (bitmap_type & 7) {
    case 0:
        psm = SCE_GS_PSMT4;
        break;
    case 1:
        psm = SCE_GS_PSMT8;
        break;
    case 2:
        psm = SCE_GS_PSMCT16;
        break;
    case 3:
        psm = SCE_GS_PSMCT24;
        break;
    case 4:
        psm = SCE_GS_PSMCT32;
        break;
    }

    ptImage->bitmap_type = bitmap_type;
    ptImage->ww = ww;
    ptImage->hh = hh;

    sz = 2;
    for (ii = 1; ii < 13; ii++, sz *= 2) {
        if (ww <= sz && tw == 0) {
            tw = ii;
        }
        if (th == 0 && hh <= sz) {
            th = ii;
        }
    }

    ptImage->tTex01Env.tex0.TBP0 = 0;
    ptImage->tTex01Env.tex0.TBW = tbw;
    ptImage->tTex01Env.tex0.PSM = psm;
    ptImage->tTex01Env.tex0.TW = tw;
    ptImage->tTex01Env.tex0.TH = th;
    ptImage->tTex01Env.tex0.TFX = 0;
    ptImage->tTex01Env.tex0.TCC = 1;

    ptImage->tTex02Env.tex0.TBP0 = 0;
    ptImage->tTex02Env.tex0.TBW = tbw;
    ptImage->tTex02Env.tex0.PSM = psm;
    ptImage->tTex02Env.tex0.TW = tw;
    ptImage->tTex02Env.tex0.TH = th;
    ptImage->tTex02Env.tex0.TFX = 0;
    ptImage->tTex02Env.tex0.TCC = 1;

    ptImage->tTex01Env.giftag[0] = ptImage->tTex02Env.giftag[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    ptImage->tTex01Env.giftag[1] = ptImage->tTex02Env.giftag[1] = SCE_GIF_PACKED_AD;
    ptImage->tTex01Env.dmaret = ptImage->tTex02Env.dmaret = SCE_GS_TEX0_1;
}

/*
================
Image_registArea

Allocates a texture area of size ww by hh in graphics synthesizer memory and registers it in group at id (or appends it when id is negative).
Returns the registered image id.
================
*/
int Image_registArea(int group, int id, int pic_mode, int ww, int hh)
{
    StGroup *ptGrp = get_group(group);
    StImage *ptImage;
    int size;    // our name

    if (!ptGrp) {
        ptGrp = add_group(group);
    }
    if (id < 0) {
        id = ptGrp->num_image;
        realloc_ImageArray(ptGrp, id + 1);
    }
    if (id + 1 >= ptGrp->num_image) {
        realloc_ImageArray(ptGrp, id + 1);
    }
    ptImage = Image_getImage(group, id);
    Image_initTex0(ptImage, pic_mode, ww, hh, NULL);
    size = (Image_getImageSize(ptImage) + 255) >> 8;
    ptImage->tTex01Env.tex0.TBP0 = GsMem_alloc(size);
    Image_createDMAENV(ptImage);
    return id;
}

/*
================
pic_format2pic_mode

Converts a graphics synthesizer pixel storage format (SCE_GS_PSM*) to the library's bitmap type index (0 to 4), or 0 for unknown formats
================
*/
int pic_format2pic_mode(int format)
{
    int ret = 0;

    switch (format) {
    case SCE_GS_PSMT4:
        ret = 0;
        break;
    case SCE_GS_PSMT8:
        ret = 1;
        break;
    case SCE_GS_PSMCT16:
        ret = 2;
        break;
    case SCE_GS_PSMCT24:
        ret = 3;
        break;
    case SCE_GS_PSMCT32:
        ret = 4;
        break;
    }
    return ret;
}

/*
================
Image_registDummy

Appends a dummy image entry to group pointing at existing graphics synthesizer memory at block address sbp without allocating GS memory.
Returns the new image id.
================
*/
int Image_registDummy(int group, int format, int sbp, int ww, int hh)
{
    StGroup *ptGrp = get_group(group);
    int id;
    int mode = pic_format2pic_mode(format);
    StImage *ptImage;

    if (!ptGrp) {
        ptGrp = add_group(group);
    }
    id = ptGrp->num_image;
    realloc_ImageArray(ptGrp, id + 1);
    ptImage = Image_getImage(group, id);
    Image_initTex0(ptImage, mode, ww, hh, NULL);
    ptImage->tTex01Env.tex0.TBP0 = sbp;
    ptImage->tTex02Env.tex0.TBP0 = sbp;
    ptImage->flag |= 0x20;
    return id;
}

/*
================
Image_getGsAddr

Returns ptImage's texture base pointer in graphics synthesizer memory
================
*/
int Image_getGsAddr(StImage *ptImage)
{
    return ptImage->tTex01Env.tex0.TBP0;
}

/*
================
Image_getFlag

Returns ptImage's flags
================
*/
int Image_getFlag(StImage *ptImage)
{
    return ptImage->flag;
}

/*
================
Image_getH

Returns ptImage's height in pixels
================
*/
int Image_getH(StImage *ptImage)
{
    return ptImage->hh;
}

/*
================
Image_getW

Returns ptImage's width in pixels
================
*/
int Image_getW(StImage *ptImage)
{
    return ptImage->ww;
}

/*
================
Image_reportForm

Does nothing.
guess: it once printed the format of texture tex in group grp, as the name and parameters suggest, though nothing of the body remains.
================
*/
void Image_reportForm(int grp, int tex)
{
}

/*
================
Image_reportAlloc

Does nothing.
guess: it once printed the allocated graphics synthesizer memory, as the name suggests, though nothing of the body remains.
================
*/
void Image_reportAlloc(void)
{
}

/*
================
trans_Clut2Gs

Allocates a palette slot in graphics synthesizer memory and uploads a 16-bit, 24-bit or swizzled 32-bit CLUT from image.
Sets ptPalette's block address and pixel format, and returns 4 (the size in 256-byte blocks).
================
*/
static int trans_Clut2Gs(StPalette *ptPalette, int num_palette, int palette_type, int *image)
{
    sceGsLoadImage gs_limage;
    u_int pal[512];
    int ii;
    int ofs;
    int kk;
    int gs_addr;

    gs_addr = Image_allocGsPalette(1);
    ptPalette->cbp = gs_addr;

    switch (palette_type) {
    case 0:
        sceGsSetDefLoadImage(&gs_limage, gs_addr, 1, SCE_GS_PSMCT16, 0, 0, 8, 2);
        ptPalette->cpsm = SCE_GS_PSMCT16;
        break;
    case 1:
        sceGsSetDefLoadImage(&gs_limage, gs_addr, 1, SCE_GS_PSMCT24, 0, 8, 8, 2);
        ptPalette->cpsm = SCE_GS_PSMCT24;
        break;
    case 2:
        sceGsSetDefLoadImage(&gs_limage, gs_addr, 1, SCE_GS_PSMCT32, 0, 0, 16, 16);
        ptPalette->cpsm = SCE_GS_PSMCT32;
        for (ii = 0; ii < 256; ii++) {
            kk = ii & 0x1F;
            if (kk < 8) {
                ofs = kk;
            } else if (kk < 16) {
                ofs = kk + 8;
            } else if (kk < 24) {
                ofs = kk - 8;
            } else {
                ofs = kk;
            }
            ofs += ii - kk;
            pal[ii] = image[ofs];
        }
        image = (int *) pal;
        break;
    }

    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&gs_limage, (u_long128 *) image);
    sceGsSyncPath(0, 0);

    return 4;
}

char bitmap_type[5][16] = {
    "4bit palette",
    "8bit palette",
    "16bit-direct",
    "24bit-direct",
    "32bit-direct"
};

/*
================
trans_Bitmap2Gs

Allocates graphics synthesizer memory for ptImage's bitmap and uploads it, splitting bitmaps over 256 KB into two halves.
Updates both TEX0 base pointers and returns the allocated size in 256-byte blocks, or 0 if allocation fails.
================
*/
static u_int trans_Bitmap2Gs(StImage *ptImage)
{
    sceGsLoadImage gs_limage;
    u_int image_size;
    u_int gs_size;
    int gs_addr;

    image_size = Image_getBitmapSize(ptImage);
    gs_size = (image_size + 255) >> 8;
    gs_addr = GsMem_alloc(gs_size);
    if (gs_addr == 0xF001F001) {
        ptImage->tTex01Env.tex0.TBP0 = 0x3FFF;
        return 0;
    }

    ptImage->tTex01Env.tex0.TBP0 = gs_addr;
    ptImage->tTex02Env.tex0.TBP0 = gs_addr;

    if (image_size > 0x3FFFF) {
        sceGsSetDefLoadImage(&gs_limage, gs_addr, ptImage->tTex01Env.tex0.TBW, ptImage->tTex01Env.tex0.PSM, 0, 0, ptImage->ww,
                ptImage->hh / 2);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&gs_limage, ptImage->bitmap_addr);
        sceGsSyncPath(0, 0);
        sceGsSetDefLoadImage(&gs_limage, gs_addr + ((image_size + 255) >> 9), ptImage->tTex01Env.tex0.TBW, ptImage->tTex01Env.tex0.PSM, 0, 0,
                ptImage->ww, ptImage->hh / 2);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&gs_limage, (u_long128 *) ((char *) ptImage->bitmap_addr + image_size / 2));
    } else {
        sceGsSetDefLoadImage(&gs_limage, gs_addr, ptImage->tTex01Env.tex0.TBW, ptImage->tTex01Env.tex0.PSM, 0, 0, ptImage->ww, ptImage->hh);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&gs_limage, ptImage->bitmap_addr);
    }
    sceGsSyncPath(0, 0);
    return gs_size;
}

/*
================
Image_setupImage

Sets up ptImage for dynamic upload when trans_flag bit 0 is set (keeping a 128-byte aligned copy in main memory), or uploads it to GS memory.
Builds its DMA chain and returns the graphics synthesizer memory allocated in 256-byte blocks, or 0 for dynamic upload.
================
*/
u_int Image_setupImage(StImage *ptImage, int bitmap_type, int ww, int hh, void *bitmap_addr, int trans_flag)
{
    u_int size = 0;
    void *ptr2;
    int bitmap_size;

    ptImage->flag = trans_flag;
    ptImage->qmem = NULL;
    if (trans_flag & 1) {
        Image_initTex0(ptImage, bitmap_type, ww, hh, NULL);
        bitmap_size = Image_getBitmapSize(ptImage);
        ptImage->qmem = Qalloc(bitmap_size + 128);
        ptr2 = (void *) ((int) ptImage->qmem & ~0x7F);
        if ((int) ptImage->qmem & 0x7F) {
            ptr2 = (char *) ptr2 + 128;
        }
        ptImage->bitmap_addr = ptr2;
        if (bitmap_addr) {
            memcpy(ptr2, bitmap_addr, bitmap_size);
        }
        ptImage->ptLoadImageTex01 = Qalloc(sizeof(StGsLoadImageTex0));
        Image_setLoadImageTex01(ptImage, Vif1_getTexBuff(0));
        ptImage->ptLoadImageTex02 = Qalloc(sizeof(StGsLoadImageTex0));
        Image_setLoadImageTex02(ptImage, Vif1_getTexBuff(1));
    } else {
        Image_initTex0(ptImage, bitmap_type, ww, hh, bitmap_addr);
        size = trans_Bitmap2Gs(ptImage);
    }
    Image_createDMAENV(ptImage);
    return size;
}

/*
================
Image_setupPalette

Uploads a palette to graphics synthesizer memory and returns its size in 256-byte blocks.
trans_flag is ignored.
================
*/
int Image_setupPalette(StPalette *ptPalette, int num_palette, int palette_type, void *palette_ptr, int trans_flag)
{
    int size = trans_Clut2Gs(ptPalette, num_palette, palette_type, palette_ptr);    // our name

    return size;
}

/*
================
Image_addImage

Adds a bitmap image to group at id (or appends it when id is negative), creating the group if needed.
Returns the registered image id.
================
*/
int Image_addImage(int group, int id, int bitmap_type, int ww, int hh, void *image_data, int flag)
{
    StGroup *ptGrp = get_group(group);

    if (!ptGrp) {
        ptGrp = add_group(group);
    }
    if (id < 0) {
        id = ptGrp->num_image;
        realloc_ImageArray(ptGrp, id + 1);
    }
    if (id + 1 >= ptGrp->num_image) {
        realloc_ImageArray(ptGrp, id + 1);
    }
    ptGrp->gs_total += Image_setupImage(&ptGrp->ptImage[id], bitmap_type, ww, hh, image_data, flag);
    return id;
}

/*
================
Image_addPalette

Adds a palette to group at id (or appends it when id is negative), creating the group if needed.
Returns the registered palette id, or -1 if num_palette is 0.
================
*/
static int Image_addPalette(int group, int id, int num_palette, int palette_type, void *palette_data, int trans_flag)
{
    StGroup *ptGrp = get_group(group);

    if (num_palette == 0) {
        return -1;
    }
    if (!ptGrp) {
        ptGrp = add_group(group);
    }
    if (id < 0) {
        id = ptGrp->num_palette;
    }
    if (id + 1 >= ptGrp->num_palette) {
        realloc_Palette(ptGrp, id + 1);
    }
    ptGrp->gs_total += Image_setupPalette(&ptGrp->ptPalette[id], num_palette, palette_type, palette_data, trans_flag);
    return id;
}

/*
================
Image_addFontImage

Adds a 4-bit font bitmap with a 16-bit palette to group at id (or appends it when id is negative) and links them.
Returns the registered image id.
================
*/
int Image_addFontImage(int group, int id, int ww, int hh, void *bitmap_data, void *palette_data, int trans_flag)
{
    StGroup *ptGrp = get_group(group);
    int img_id;
    int pal;
    StImage *ptImage;
    StPalette *ptPal;    // our name

    if (!ptGrp) {
        ptGrp = add_group(group);
    }
    img_id = Image_addImage(group, id, 0, ww, hh, bitmap_data, trans_flag);
    pal = Image_addPalette(group, -1, 1, 0, palette_data, trans_flag);
    ptImage = Image_getImage(group, img_id);
    if (pal >= 0) {
        ptPal = &ptGrp->ptPalette[pal];
        Image_linkPalette(ptImage, ptPal, pal);
        if (trans_flag & 1) {
            Image_setLoadImageTex01(ptImage, Vif1_getTexBuff(0));
            Image_setLoadImageTex02(ptImage, Vif1_getTexBuff(1));
        }
    }
    return img_id;
}

/*
================
Image_addMPic

Registers an MPic image and its palette from memory in group at id (or appends it when id is negative), linking the palette if present.
Returns the registered image id.
================
*/
static int Image_addMPic(StMPicHeader *mpic_hd, int group, int id, int trans_flag)
{
    StGroup *ptGrp;
    StImage *ptImage;
    int img_id;
    int pal;
    StPalette *ptPal;    // our name

    trans_flag |= mpic_hd->flag & 1;
    img_id = Image_addImage(group, id, mpic_hd->bitmap_type, mpic_hd->ww, mpic_hd->hh, mpic_hd + 1, trans_flag);
    pal = Image_addPalette(group, -1, mpic_hd->num_palette, mpic_hd->palette_type,
            (char *) (mpic_hd + 1) + mpic_hd->bitmap_size, trans_flag);
    if (pal >= 0) {
        ptGrp = get_group(group);
        ptImage = Image_getImage(group, img_id);
        ptPal = &ptGrp->ptPalette[pal];
        Image_linkPalette(ptImage, ptPal, pal);
        if (trans_flag) {
            Image_setLoadImageTex01(ptImage, Vif1_getTexBuff(0));
            Image_setLoadImageTex02(ptImage, Vif1_getTexBuff(1));
        }
    }
    return img_id;
}

/*
================
Image_addMPicImageFile

Loads a single MPic file into a 128-byte aligned temporary buffer, registers it in group at id and frees the buffer.
Returns the registered image id.
================
*/
int Image_addMPicImageFile(int file, int group, int id, int trans_flag)
{
    char *ptr = Qalloc(0x80200);
    char *ptr2;
    int img_id;

    ptr2 = (char *) ((int) ptr & ~0x7F);
    if ((int) ptr & 0x7F) {
        ptr2 += 128;
    }

    FS_fileLoad(file, ptr2, 0, 0, gFsDefaultMedia);
    img_id = Image_addMPic((StMPicHeader *) ptr2, group, id, (((StMPicHeader *) ptr2)->flag & 1) | trans_flag);
    Qfree(ptr);

    return img_id;
}

/*
================
Image_addPackedMPic

Reads a packed MPic archive from file and registers all of its images in group starting at offset id past the current end.
Returns the first registered image id, or -1 if the pack could not be read or is empty.
================
*/
int Image_addPackedMPic(int file, int group, int id, int trans_flag)
{
    StPackFile tPack;
    int ret;

    Pack_init(&tPack);
    if (!Pack_read(&tPack, file)) {
        return -1;
    }
    ret = Image_addPackData(&tPack, group, id, trans_flag);
    Pack_destroy(&tPack);
    GsMem_getUse();
    return ret;
}

/*
================
Image_addPackData

Registers all MPic images from an already-loaded pack in group starting at offset id past the current end.
Destroys the pack and returns -1 if it is empty; otherwise returns the first registered image id.
================
*/
int Image_addPackData(StPackFile *pack_data, int group, int id, int trans_flag)
{
    char *ptr;
    int ii;
    StGroup *ptGrp = get_group(group);
    int img_tail;

    if (!ptGrp) {
        ptGrp = add_group(group);
    }
    if (pack_data->num == 0) {
        Pack_destroy(pack_data);
        return -1;
    }
    img_tail = ptGrp->num_image;
    realloc_ImageArray(ptGrp, img_tail + pack_data->num);
    for (ii = 0; ii < pack_data->num; ii++) {
        ptr = Pack_getAt(pack_data, ii);
        Image_addMPic((StMPicHeader *) ptr, group, img_tail + id + ii, (((StMPicHeader *) ptr)->flag & 1) | trans_flag);
    }
    GsMem_reprot_pf();
    return img_tail + id;
}

/*
================
Image_getImages

How many images are in the group, or 0 if the group doesn't exist
================
*/
int Image_getImages(int group)
{
    StGroup *ptGrp = get_group(group);

    if (ptGrp) {
        return ptGrp->num_image;
    }
    return 0;
}

/*
================
WriteMpic32

Writes a 32-bit direct-colour MPic file to host0:../image/<name>.mpic from the ww by hh pixel buffer bit_map
================
*/
void WriteMpic32(char *name, void *bit_map, int ww, int hh)
{
    StMPicHeader hd;
    int fd;
    char tmp[256];

    hd.bitmap_type = 4;
    hd.palette_type = 99;
    hd.ww = ww;
    hd.hh = hh;
    hd.num_palette = hd.palette_size = 0;
    hd.bitmap_size = ww * hh * 4;
    hd.group = 0;
    hd.flag = 0;
    hd.num_use = 0;
    sprintf(tmp, "host0:../image/%s.mpic", name);
    fd = sceOpen(tmp, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fd >= 0) {
        sceWrite(fd, &hd, sizeof(StMPicHeader));
        sceWrite(fd, bit_map, hd.bitmap_size);
    }
    sceClose(fd);

    return;
}

/*
================
WriteTGA32

Writes a 32-bit uncompressed TGA file to host0:../image/<name>.tga from the ww by hh RGBA buffer bit_map.
Swaps the red and blue channels of bit_map in place before writing.
================
*/
void WriteTGA32(char *name, void *bit_map, int ww, int hh)
{
    StTgaHeader hd;
    int fd;
    char tmp[256];
    int ii;
    int val;
    StRGBA8 *rgba8;
    u_char rr;    // our name

    hd.No_ID = 0;
    hd.palette_Type = 0;
    hd.Pixel_Type = 2;
    hd.xx = 0;
    hd.yy = 0;
    hd.width = ww;
    hd.hight = hh;
    hd.pixel_bit = 32;
    hd.IDesc_Type = 32;
    sprintf(tmp, "host0:../image/%s.tga", name);
    val = ww * hh;
    rgba8 = bit_map;
    for (ii = 0; ii < val; ii++, rgba8++) {
        rr = rgba8->rr;
        rgba8->rr = rgba8->bb;
        rgba8->bb = rr;
    }
    fd = sceOpen(tmp, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fd >= 0) {
        sceWrite(fd, &hd, sizeof(StTgaHeader));
        sceWrite(fd, bit_map, ww * hh * 4);
    }
    sceClose(fd);

    return;
}

