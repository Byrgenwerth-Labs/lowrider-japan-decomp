// ipu.c -- films in the format of the picture decoder: from the file through the decoder into a texture or onto the screen

#include "common.h"

// The head of a file for the picture decoder. The names are ours
typedef struct {
    char id[4];                                     // 0x0, "ipum"
    u_int size;                                     // 0x4
    short width;                                    // 0x8
    short height;                                   // 0xA
    int nframes;                                    // 0xC
} StIpuFile;

static void setFrameLoadImageTags(u_int *tags, void *image, int dbp, int mb_size, int draw_x, int draw_y, int width, int height);
static void setLoadImageTags(u_int *tags, void *image, int dbp, int pic_foramt, int mb_size, int width, int height);
static void setGIFtag(u_int *p, u_long regs, u_int nreg, u_int flg, u_int prim, u_int pre, u_int eop, u_int nloop);
static void setGIFad(u_int *p, u_int reg, u_long value);
static u_int IPU_getFlags(void);
static void makeDmaTag_toIPU(u_int *tag, u_char *p, int size);
static int stream_open(StIpuStream *ptIPU, int file_id, int posx, int posy);
static void setDMAscTag(u_int *p, u_int spr, void *addr, u_int irq, u_int id, u_int pce, u_int qwc);
static void setBITBLTBUF(u_int *p, u_int dbp, u_int dbw, u_int dpsm);
static void setTRXPOS(u_int *p, u_int dir, u_int dsax, u_int dsay);
static void setTRXREG(u_int *p, u_int rrw, u_int rrh);
static void setTRXDIR(u_int *p, u_int xdir);
static int handler(int ch);

static sceIpuDmaEnv env;
static int handlerID;

/*
================
setLoadImageTags

Builds the chain that copies a decoded picture into a texture at dbp, in blocks of 16 by 16 pixels of mb_size bytes
================
*/
static void setLoadImageTags(u_int *tags, void *image, int dbp, int pic_foramt, int mb_size, int width, int height)
{
    u_int *pp;
    u_int dbw;
    int mbx;
    int mby;
    int ii;
    int jj;
    int eop;

    mbx = width >> 4;
    mby = height >> 4;
    dbw = (width + 63) / 64;

    pp = (u_int *) ((u_int) tags | 0x20000000);
    *pp = 3 | DMATAG_CNT;
    pp += 4;
    setGIFtag(pp, SCE_GIF_PACKED_AD, 1, SCE_GIF_PACKED, 0, 0, 0, 2);
    pp += 4;
    setBITBLTBUF(pp, dbp, dbw, pic_foramt);
    pp += 4;
    setTRXREG(pp, 16, 16);
    pp += 4;

    for (jj = 0; jj < mby; jj++) {
        for (ii = 0; ii < mbx; ii++) {
            eop = jj == mby - 1 && ii == mbx - 1;
            setDMAscTag(pp, 0, NULL, 0, 1, 0, 4);
            pp += 4;
            setGIFtag(pp, SCE_GIF_PACKED_AD, 1, SCE_GIF_PACKED, 0, 0, 0, 2);
            pp += 4;
            setTRXPOS(pp, 0, ii * 16, jj * 16);
            pp += 4;
            setTRXDIR(pp, 0);
            pp += 4;
            setGIFtag(pp, 0, 0, SCE_GIF_IMAGE, 0, 0, eop, mb_size / 16);
            pp += 4;
            setDMAscTag(pp, 0, (void *) ((u_int) image & 0x0FFFFFFF), 0, 3, 0, mb_size / 16);
            pp += 4;
            image = (char *) image + mb_size;
        }
    }

    *pp = DMATAG_END;
}

/*
================
setDMAscTag

Writes a tag for the DMA controller
================
*/
static void setDMAscTag(u_int *p, u_int spr, void *addr, u_int irq, u_int id, u_int pce, u_int qwc)
{
    u_long *tag;    // our name

    tag = (u_long *) p;
    *tag = ((u_long) spr << 63) | ((u_long) ((u_int) addr & ~15) << 32) | ((u_long) irq << 31) | ((u_long) id << 28) | ((u_long) pce << 26) | qwc;
}

/*
================
setGIFtag

Writes a tag for the graphics synthesizer
================
*/
static void setGIFtag(u_int *p, u_long regs, u_int nreg, u_int flg, u_int prim, u_int pre, u_int eop, u_int nloop)
{
    p[0] = (eop << 15) | nloop;
    p[1] = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    p[2] = regs & 0xFFFFFFFF;
    p[3] = regs >> 32;
}

/*
================
setGIFad

Writes a value for one register of the graphics synthesizer
================
*/
static void setGIFad(u_int *p, u_int reg, u_long value)
{
    p[0] = value & 0xFFFFFFFF;
    p[1] = value >> 32;
    p[2] = reg;
    p[3] = 0;
}

/*
================
setBITBLTBUF

Sets where pictures are copied to
================
*/
static void setBITBLTBUF(u_int *p, u_int dbp, u_int dbw, u_int dpsm)
{
    u_long value;    // our name

    value = ((u_long) dpsm << 56) | ((u_long) dbw << 48) | ((u_long) dbp << 32);
    setGIFad(p, SCE_GS_BITBLTBUF, value);
}

/*
================
setTRXPOS

Sets the corner of the part that is copied, and the direction
================
*/
static void setTRXPOS(u_int *p, u_int dir, u_int dsax, u_int dsay)
{
    u_long value;    // our name

    value = ((u_long) dir << 59) | ((u_long) dsay << 48) | ((u_long) dsax << 32);
    setGIFad(p, SCE_GS_TRXPOS, value);
}

/*
================
setTRXREG

Sets the size of the part that is copied
================
*/
static void setTRXREG(u_int *p, u_int rrw, u_int rrh)
{
    u_long value;    // our name

    value = ((u_long) rrh << 32) | rrw;
    setGIFad(p, SCE_GS_TRXREG, value);
}

/*
================
setTRXDIR

Starts the copy
================
*/
static void setTRXDIR(u_int *p, u_int xdir)
{
    setGIFad(p, SCE_GS_TRXDIR, xdir);
}

/*
================
IPU_getFlags

Reads the byte with the settings of the next picture from the stream
================
*/
static u_int IPU_getFlags(void)
{
    u_int ret;

    *IPU_CMD = 0x40000000;    // looks at the next 32 bits without taking any
    sceIpuSync(0, 0);
    ret = *IPU_CMD;
    sceIpuSync(0, 0);
    *IPU_CMD = 0x40000008;    // takes 8 bits
    ret >>= 24;
    sceIpuSync(0, 0);
    return ret;
}

/*
================
setDmaTag

Writes a tag for the DMA controller. The name is ours.
================
*/
static inline void setDmaTag(u_int *tag, void *addr, u_int qwc, u_int id)
{
    *(u_long *) tag = ((u_long) (u_int) addr << 32) | ((u_long) id << 28) | qwc;
}

/*
================
makeDmaTag_toIPU

Builds the chain that hands size bytes at p to the picture decoder. One tag can send 0xFFFF0 bytes.
================
*/
static void makeDmaTag_toIPU(u_int *tag, u_char *p, int size)
{
    int chunksize;
    u_int *unctag = (u_int *) ((u_int) tag | 0x20000000);
    u_char *dmap = (u_char *) ((u_int) p & 0x0FFFFFFF);

    while (size > 0) {
        chunksize = size <= 0xFFFF0 ? size : 0xFFFF0;
        size -= chunksize;
        setDmaTag(unctag, dmap, (chunksize + 15) / 16, size ? 3 : 0);
        dmap += chunksize;
        unctag += 4;
    }
}

static short ofm_size[2] = { 32, 16 };

/*
================
stream_open

Loads a film, allocates the buffers for its pictures and chains, and starts the picture decoder. Returns 1.
================
*/
static int stream_open(StIpuStream *ptIPU, int file_id, int posx, int posy)
{
    int ii;
    int mbt_size;

    ptIPU->mb_size = ofm_size[ptIPU->ofm] * 32;
    ptIPU->skip_in = -1;
    ptIPU->skip_tmr = -1;
    ptIPU->posx = posx;
    ptIPU->posy = posy;
    ptIPU->skip = 0;
    ptIPU->bsTags_buf = Qalloc(129 * 16 + 64);
    ptIPU->bsTags = (u_int *) (ptIPU->bsTags_buf - ((u_int) ptIPU->bsTags_buf & 63) + 64);

    {
        StFileInfo *info = FS_fileLoad(file_id, NULL, 0, 0, gFsDefaultMedia);    // our name

        ptIPU->data_size = info->size;
        ptIPU->bsData = info->address;
    }

    ptIPU->width = ((StIpuFile *) ptIPU->bsData)->width;
    ptIPU->height = ((StIpuFile *) ptIPU->bsData)->height;
    ptIPU->nframes = ((StIpuFile *) ptIPU->bsData)->nframes;
    ptIPU->frame_no = ((StIpuFile *) ptIPU->bsData)->nframes;
    ptIPU->mbx = ptIPU->width / 16;
    ptIPU->mby = ptIPU->height / 16;
    ptIPU->mb_count = ptIPU->mbx * ptIPU->mby;

    ptIPU->buff = Qalloc(ptIPU->mb_count * sizeof(sceIpuRGB32) + 64);
    ptIPU->cscBuff = (sceIpuRGB32 *) (ptIPU->buff - ((u_int) ptIPU->buff & 63) + 64);
    mbt_size = ptIPU->mb_count * 12 * 16;
    for (ii = 0; ii < 2; ii++) {
        ptIPU->path3tag_buff[ii] = Qalloc(((mbt_size + 320 + 63) & ~63) + 192);
        ptIPU->path3tag[ii] = (u_int *) (ptIPU->path3tag_buff[ii] - ((u_int) ptIPU->path3tag_buff[ii] & 63) + 64);
    }
    if (!ptIPU->fb_play) {
        Qfree(ptIPU->path3tag_buff[1]);
    }

    sceIpuInit();
    makeDmaTag_toIPU(ptIPU->bsTags, ptIPU->bsData + sizeof(StIpuFile), ptIPU->data_size);
    return 1;
}

static short pic_format[2] = { SCE_GS_PSMCT32, SCE_GS_PSMCT16 };

/*
================
IpuStream_open

Opens a film whose pictures go into a texture. mode: 0 with 32 bits for each pixel, 1 with 16. Returns whether it worked.
================
*/
int IpuStream_open(StIpuStream *ptIPU, int file_id, int posx, int posy, int mode)
{
    StImage *ptImage;    // our name

    ptIPU->ofm = mode;
    ptIPU->fb_play = 0;
    if (!stream_open(ptIPU, file_id, posx, posy)) {
        return 0;
    }

    ptIPU->tex_grp = 129;
    ptIPU->tex_id = Image_registArea(129, -1, ptIPU->ofm ? 2 : 4, ptIPU->width, ptIPU->height);
    ptImage = Image_getImage(ptIPU->tex_grp, ptIPU->tex_id);
    setLoadImageTags(ptIPU->path3tag[0], ptIPU->cscBuff, Image_getGsAddr(ptImage), pic_format[ptIPU->ofm], ptIPU->mb_size, ptIPU->width,
            ptIPU->height);
    return 1;
}

/*
================
IpuStream_openFB

Opens a film whose pictures go onto the screen, posx, posy away from its middle. Returns whether it worked.
================
*/
int IpuStream_openFB(StIpuStream *ptIPU, int file_id, int posx, int posy, int mode)
{
    int org_x;
    int org_y;

    ptIPU->ofm = mode;
    ptIPU->fb_play = 1;
    if (!stream_open(ptIPU, file_id, posx, posy)) {
        return 0;
    }

    org_x = pDefaultGC->fb.ww / 2 + posx;
    org_y = pDefaultGC->fb.hh / 2 + posy;
    setFrameLoadImageTags(ptIPU->path3tag[0], ptIPU->cscBuff, 0, ptIPU->mb_size, org_x, org_y, ptIPU->width, ptIPU->height);
    setFrameLoadImageTags(ptIPU->path3tag[1], ptIPU->cscBuff, pDefaultGC->fb.ww * pDefaultGC->fb.hh / 64, ptIPU->mb_size, org_x, org_y,
            ptIPU->width, ptIPU->height);
    return 1;
}

/*
================
IpuStream_start

Enters the handler for the end of a picture and clears the picture decoder
================
*/
void IpuStream_start(StIpuStream *ptIPU)
{
    handlerID = AddDmacHandler(DMAC_FROM_IPU, handler, 0);
    EnableDmac(DMAC_FROM_IPU);
    *IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);
    *IPU_CMD = 0;
    sceIpuSync(0, 0);
}

/*
================
IpuStream_decode

First step of a picture: the decoder gets the stream and room for a picture. Begins the film again behind its last picture. Returns 0 if this
picture is left out.
================
*/
int IpuStream_decode(StIpuStream *ptIPU)
{
    int num;    // our name

    if (ptIPU->skip_tmr >= 0) {
        return 0;
    }

    if (ptIPU->frame_no == ptIPU->nframes) {
        *IPU_CTRL = 0x40000000;
        sceIpuSync(0, 0);
        *IPU_CMD = 0;
        sceIpuSync(0, 0);
        DMA_kickToIPU(ptIPU->bsTags);
        *IPU_CTRL = 0;
        sceIpuStopDMA(&env);
        ptIPU->frame_no = 0;
    }

    sceIpuRestartDMA(&env);
    num = ptIPU->ofm ? ptIPU->mb_count / 2 : ptIPU->mb_count;
    DMA_kickFromIPU(ptIPU->cscBuff, num);
    return 1;
}

/*
================
handler

Called when a picture is decoded. Takes the 32 bits behind it from the stream and stops the transfers until the next one.
================
*/
static int handler(int ch)
{
    *IPU_CMD = 0x40000020;
    sceIpuSync(0, 0);
    sceIpuStopDMA(&env);
    return 0;
}

/*
================
IpuStream_decode_step2

Second step: reads the settings of the picture and starts to decode it. Returns 0 if this picture is left out.
================
*/
int IpuStream_decode_step2(StIpuStream *ptIPU)
{
    u_int flag;

    if (ptIPU->skip_tmr >= 0) {
        return 0;
    }

    flag = IPU_getFlags();
    *IPU_CTRL = (flag & ~4) << 16;
    *IPU_CMD = 0x10000000 | (ptIPU->ofm << 27) | (((flag >> 2) & 1) << 24) | (1 << 16);
    ptIPU->frame_no++;
    return 1;
}

/*
================
IpuStream_draw

Copies the last picture to its place when it is decoded, and counts the pictures that are left out
================
*/
void IpuStream_draw(StIpuStream *ptIPU)
{
    sceIpuSync(0, 0);
    if (!ptIPU->fb_play) {
        while ((*D3_CHCR >> 8) & 1) {
        }
        DMA_kickCH2(ptIPU->path3tag[0]);
    } else {
        DMA_kickCH2(ptIPU->path3tag[ptIPU->draw_id]);
        ptIPU->draw_id ^= 1;
    }

    if (ptIPU->skip_in >= 0) {
        ptIPU->skip = ptIPU->skip_in;
        ptIPU->skip_in = -1;
    }
    if (ptIPU->skip_tmr < 0) {
        ptIPU->skip_tmr = ptIPU->skip;
    }
    ptIPU->skip_tmr--;
}

/*
================
IpuStream_close

Closes a film and frees its memory. Returns 1.
================
*/
int IpuStream_close(StIpuStream *ptIPU)
{
    *IPU_CTRL = 0x40000000;
    Qfree(ptIPU->bsTags_buf);
    Qfree(ptIPU->bsData);
    Qfree(ptIPU->buff);
    Qfree(ptIPU->path3tag_buff[0]);
    if (ptIPU->fb_play == 1) {
        Qfree(ptIPU->path3tag_buff[1]);
    } else {
        Image_deleteImage(ptIPU->tex_grp, ptIPU->tex_id);
    }
    DisableDmac(DMAC_FROM_IPU);
    RemoveDmacHandler(DMAC_FROM_IPU, handlerID);
    return 1;
}

/*
================
IpuFrame_setSkip

Sets how many pictures are left out behind each one that is shown, from the next one on
================
*/
void IpuFrame_setSkip(StIpuStream *ptIPU, int ss)
{
    ptIPU->skip_in = ss;
}

/*
================
ReadIPUHeader

Works out sizes from the width and the height of a film: in blocks, and as powers of two for a texture. Nothing in the game calls it. The powers
begin where the call before ended, so they are right only for the first film. fileData isn't used.
================
*/
void ReadIPUHeader(StIpuStream *ptIPU, u_char *fileData, u_int texbp)
{
    ptIPU->frame_no = ptIPU->nframes;
    ptIPU->mbx = ptIPU->width / 16;
    ptIPU->mby = ptIPU->height / 16;
    ptIPU->texbp = texbp;
    ptIPU->texbw = ptIPU->width / 64;
    {
        static int half = 512;
        static int tw = 10;

        while (1) {
            if (half < ptIPU->width) {
                ptIPU->tw = tw;
                break;
            }

            half >>= 1;
            tw--;
        }
    }
    {
        static int half = 256;
        static int th = 9;

        while (1) {
            if (half < ptIPU->height) {
                ptIPU->th = th;
                break;
            }

            half >>= 1;
            th--;
        }
    }
}
